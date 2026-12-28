// vr_armedgrunt_blade_test.cpp -- the game code of QuakeC's vr_armedgrunt_blade_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_armedgrunt_blade_test.h"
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
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGBL_Name = 21030;
constexpr int VR_AGBL_End = 21031;
constexpr int VR_AGBL_Strike = 21032;
constexpr int VR_AGBL_Frame = 21033;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_blade_contact {73098}; // "a blade contact"
constexpr game::StrImm armed {57471}; // "armed"
constexpr game::StrImm blade_s_s_expected_s_s {73103}; // "blade %s: %s; expected %s (%s%s)"
constexpr game::StrImm blade_s_timed_out_takedamage_g {73104}; // "blade %s: timed out (takedamage %g, weapon %g)"
constexpr game::StrImm disarmed {72801}; // "disarmed"
constexpr game::StrImm fist_on_its_blade_s_middle {73091}; // "fist on its blade's middle, 5 m/s, caught out"
constexpr game::StrImm its_full_damage {73099}; // "its full damage"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm parried {61263}; // "parried"
constexpr game::StrImm s_dealt_g_of_g {73102}; // "%s, dealt %g of %g"
constexpr game::StrImm s_parried_g_blade_contacts_g {73101}; // "%s, parried %g, blade contacts %g (sparks %g), staggered ..."
constexpr game::StrImm staggered_its_arm_knocked {73100}; // ", staggered, its arm knocked"
constexpr game::StrImm sword_on_a_shotgun_grunt_s {73096}; // "sword on a shotgun grunt's barrel, 5 m/s, caught out"
constexpr game::StrImm sword_on_its_blade_s_middle {73086}; // "sword on its blade's middle, 3 m/s, unaware"
constexpr game::StrImm sword_on_its_blade_s_middle_2 {73087}; // "sword on its blade's middle, 5 m/s, caught out"
constexpr game::StrImm sword_on_its_blade_s_middle_3 {73090}; // "sword on its blade's middle, 8 m/s, caught out"
constexpr game::StrImm sword_on_its_blade_s_middle_4 {73093}; // "sword on its blade's middle, 5 m/s, into its raised parry..."
constexpr game::StrImm sword_on_its_blade_s_middle_5 {73097}; // "sword on its blade's middle, 4 m/s, aware and facing you"
constexpr game::StrImm sword_on_its_blade_s_tip {73088}; // "sword on its blade's tip, 3 m/s, unaware"
constexpr game::StrImm sword_on_its_blade_s_tip_2 {73089}; // "sword on its blade's tip, 5 m/s, caught out"
constexpr game::StrImm sword_on_its_sword_hand_5 {73092}; // "sword on its sword hand, 5 m/s, caught out"
constexpr game::StrImm the_melee_s_cut_across_its {73095}; // "the melee's cut across its legs, 5 m/s, caught out"
constexpr game::StrImm the_melee_s_cut_through_its {73094}; // "the melee's cut through its blade into its chest, 5 m/s, ..."
constexpr game::StrImm tune_vr_agrunt_strike_beat_g {73049}; // "tune vr_agrunt_strike_beat %g\n"
constexpr game::StrImm vr_agarmor_rule {51196}; // "vr_agarmor_rule"
constexpr game::StrImm vr_agrunt_parry {51302}; // "vr_agrunt_parry"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_armedgrunt_blade_test.qc:31
Str VR_AGBL_Name (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGBL_Name);
	// if(c == 0) { return "sword on its blade's middle, 3 m/s, unaware"; }
	if (c == 0.0f)
	{
		return qstr::sword_on_its_blade_s_middle;
	}
	// if(c == 1) { return "sword on its blade's middle, 5 m/s, caught out"; }
	if (c == 1.0f)
	{
		return qstr::sword_on_its_blade_s_middle_2;
	}
	// if(c == 2) { return "sword on its blade's tip, 3 m/s, unaware"; }
	if (c == 2.0f)
	{
		return qstr::sword_on_its_blade_s_tip;
	}
	// if(c == 3) { return "sword on its blade's tip, 5 m/s, caught out"; }
	if (c == 3.0f)
	{
		return qstr::sword_on_its_blade_s_tip_2;
	}
	// if(c == 4) { return "sword on its blade's middle, 8 m/s, caught out"; }
	if (c == 4.0f)
	{
		return qstr::sword_on_its_blade_s_middle_3;
	}
	// if(c == 5) { return "fist on its blade's middle, 5 m/s, caught out"; }
	if (c == 5.0f)
	{
		return qstr::fist_on_its_blade_s_middle;
	}
	// if(c == 6) { return "sword on its sword hand, 5 m/s, caught out"; }
	if (c == 6.0f)
	{
		return qstr::sword_on_its_sword_hand_5;
	}
	// if(c == 7) { return "sword on its blade's middle, 5 m/s, into its raised parry, beat 1"; }
	if (c == 7.0f)
	{
		return qstr::sword_on_its_blade_s_middle_4;
	}
	// if(c == 8) { return "the melee's cut through its blade into its chest, 5 m/s, caught out"; }
	if (c == 8.0f)
	{
		return qstr::the_melee_s_cut_through_its;
	}
	// if(c == 9) { return "the melee's cut across its legs, 5 m/s, caught out"; }
	if (c == 9.0f)
	{
		return qstr::the_melee_s_cut_across_its;
	}
	// if(c == 10) { return "sword on a shotgun grunt's barrel, 5 m/s, caught out"; }
	if (c == 10.0f)
	{
		return qstr::sword_on_a_shotgun_grunt_s;
	}
	// return "sword on its blade's middle, 4 m/s, aware and facing you";
	return qstr::sword_on_its_blade_s_middle_5;
}

// vr_armedgrunt_blade_test.qc:47
void VR_AGBL_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGBL_End);
	float t0;
	int p;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// localcmd(sprintf("tune vr_agrunt_strike_beat %g\n", vr_agbl_keep_beat)); // (a tunable: set by `tune`)
	bi::localcmd (bi::sprintf (qstr::tune_vr_agrunt_strike_beat_g, G->vr_agbl_keep_beat));
	// cvar_set("vr_agrunt_parry", ftos(vr_agbl_keep_parry));
	bi::cvar_set (qstr::vr_agrunt_parry, Str (QI (bi::ftos (G->vr_agbl_keep_parry).bits ())));
	// cvar_set("vr_agarmor_rule", ftos(vr_agbl_keep_armor));
	bi::cvar_set (qstr::vr_agarmor_rule, Str (QI (bi::ftos (G->vr_agbl_keep_armor).bits ())));
	// VR_AGPT_Clear();
	qc::VR_AGPT_Clear ();
	// p.flags = p.flags - (p.flags & FL_NOTARGET);
	t0 = E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET);
	Ent (p).set (&qfields::flags, t0);
	// p.vrbits0 = p.vrbits0 - (p.vrbits0 & QVR_VRBITS0_MAINHAND_GRABBING);
	t0 = E (p)->vrbits0 - (float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING);
	Ent (p).set (&qfields::vrbits0, t0);
	// p.weapon = WID_FIST;
	Ent (p).set (&qfields::weapon, 0.0f);
	// vr_agbl_case = 0;
	G->vr_agbl_case = 0.0f;
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
}

// vr_armedgrunt_blade_test.qc:62
void VR_AGBL_Strike (Ent g_, float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGBL_Strike);
	float sp, step, state, n0, b0, s0, k0, h0, dmg, ternary, disarmed, parried, blade, sparks, kicks, staggered, hurt,
	    wantDis, wantParry, wantBlade, wantStagger, ok, t0, t1;
	int p, w, want, ternary_77562, ternary_77563, ternary_77564, got, ternary_77566;
	glm::vec3 wa, wb, along, side, up, at, go, a0, b0p, bodyAt, la, lb, v0;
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
	// float sp = 5;
	sp = 5.0f;
	// if(c == 0 || c == 2) { sp = 3; }
	if ((c == 0.0f) || (c == 2.0f))
	{
		sp = 3.0f;
	}
	// if(c == 4) { sp = 8; }
	if (c == 4.0f)
	{
		sp = 8.0f;
	}
	// if(c == 11) { sp = 4; }
	if (c == 11.0f)
	{
		sp = 4.0f;
	}
	// float step = sp * VRMetersToUnits() / 72; // (the blow's way in a frame)
	t0 = sp * qc::VRMetersToUnits ();
	step = t0 / 72.0f;
	// float state = 1;
	state = 1.0f;
	// if(c == 0 || c == 2) { state = 0; }
	if ((c == 0.0f) || (c == 2.0f))
	{
		state = 0.0f;
	}
	// if(c == 7) { state = 2; }
	if (c == 7.0f)
	{
		state = 2.0f;
	}
	// VR_AGST_Hold(g, state);
	qc::VR_AGST_Hold (g_, state);
	// vector at = wa + (wb - wa) * 0.55; // (its blade's middle)
	at = wa + ((wb - wa) * 0.550000012f);
	// if(c == 2 || c == 3) { at = wa + (wb - wa) * 0.92; } // (near its tip)
	if ((c == 2.0f) || (c == 3.0f))
	{
		at = wa + ((wb - wa) * 0.920000017f);
	}
	// if(c == 10) { at = wa + (wb - wa) * 0.75; } // (a shotgun's barrel)
	if (c == 10.0f)
	{
		at = wa + ((wb - wa) * 0.75f);
	}
	// if(c == 6)
	if (c == 6.0f)
	{
		// VR_AGS_HandLine(g, w);
		qc::VR_AGS_HandLine (g_, Ent (w));
		// at = vr_ags_ha + normalize(vr_ags_hb - vr_ags_ha) * 2; // (its hand)
		v0 = qbi::normalize (G->vr_ags_hb - G->vr_ags_ha) * 2.0f;
		at = G->vr_ags_ha + v0;
	}
	// float n0 = vr_agpar_n;
	n0 = G->vr_agpar_n;
	// float b0 = vr_agbc_n;
	b0 = G->vr_agbc_n;
	// float s0 = vr_agbc_sparks;
	s0 = G->vr_agbc_sparks;
	// float k0 = vr_agbc_kicks;
	k0 = G->vr_agbc_kicks;
	// float h0 = g.health;
	h0 = E (g_)->health;
	// float dmg = -1;
	dmg = -1.0f;
	// vector go = side * -1;
	go = side * -1.0f;
	// vector a0 = at + side * step * 0.5;
	a0 = at + ((side * step) * 0.5f);
	// vector b0p = at - side * step * 0.5;
	b0p = at - ((side * step) * 0.5f);
	// p.weapon = c == 5 ? WID_FIST : WID_SWORD;
	if (c == 5.0f)
	{
		ternary = 0.0f;
	}
	else
	{
		ternary = 13.0f;
	}
	Ent (p).set (&qfields::weapon, ternary);
	// if(c == 5)
	if (c == 5.0f)
	{
		// VR_AGST_Blow(a0, '0 0 0', b0p, '0 0 0', 1, go, sp, TRUE, VR_MTHING_FIST);
		F (54559) = 0.0f;
		QCALL (qc::VR_AGST_Blow, a0, glm::vec3 (0.0f, 0.0f, 0.0f), b0p, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f, go, sp, 1.0f);
		// else
		// VR_AGST_Blow(a0 - up * 16, a0 + up * 16, b0p - up * 16, b0p + up * 16, 2, go, sp, TRUE, VR_MTHING_SWORD);
	}
	else
	{
		F (54559) = 1.0f;
		QCALL (qc::VR_AGST_Blow,
		       a0 - (up * 16.0f),
		       a0 + (up * 16.0f),
		       b0p - (up * 16.0f),
		       b0p + (up * 16.0f),
		       2.0f,
		       go,
		       sp,
		       qk::VR_MTHING_SWORD);
		// if(c == 8 || c == 9)
	}
	if ((c == 8.0f) || (c == 9.0f))
	{
		// vector bodyAt = VR_AGPT2_At(g, VR_AGPar_Chest(g));
		bodyAt = qc::VR_AGPT2_At (g_, qc::VR_AGPar_Chest (g_));
		// if(c == 9)
		if (c == 9.0f)
		{
			// vector la = VR_AGPT2_At(g, [6, -14, -16]);
			la = qc::VR_AGPT2_At (g_, glm::vec3 (6.0f, -14.0f, -16.0f));
			// vector lb = VR_AGPT2_At(g, [6, 14, -16]);
			lb = qc::VR_AGPT2_At (g_, glm::vec3 (6.0f, 14.0f, -16.0f));
			// bodyAt = VR_AGPT2_At(g, [2, 0, -16]);
			bodyAt = qc::VR_AGPT2_At (g_, glm::vec3 (2.0f, 0.0f, -16.0f));
			// go = normalize(lb - la);
			go = qbi::normalize (lb - la);
			// VR_AGST_Blow(la, '0 0 0', lb, '0 0 0', 1, go, sp, TRUE, VR_MTHING_SWORD);
			F (54559) = 1.0f;
			QCALL (qc::VR_AGST_Blow, la, glm::vec3 (0.0f, 0.0f, 0.0f), lb, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f, go, sp, qk::VR_MTHING_SWORD);
		}
		// dmg = VR_AGST_Melee(g, bodyAt, go);
		dmg = qc::VR_AGST_Melee (g_, bodyAt, go);
		// else
		// VR_AG_WeaponStruck(g, w);
	}
	else
	{
		qc::VR_AG_WeaponStruck (g_, Ent (w));
		// float disarmed = !g.vr_ag_prop;
	}
	disarmed = QCPP_ENOT (E (g_)->vr_ag_prop);
	// float parried = vr_agpar_n - n0;
	parried = G->vr_agpar_n - n0;
	// float blade = vr_agbc_n - b0;
	blade = G->vr_agbc_n - b0;
	// float sparks = vr_agbc_sparks - s0;
	sparks = G->vr_agbc_sparks - s0;
	// float kicks = vr_agbc_kicks - k0;
	kicks = G->vr_agbc_kicks - k0;
	// float staggered = g.vr_parry_stagger_until > time;
	staggered = E (g_)->vr_parry_stagger_until > G->time;
	// float hurt = h0 - g.health;
	hurt = h0 - E (g_)->health;
	// float wantDis = c == 6 || c == 10;
	wantDis = (c == 6.0f) || (c == 10.0f);
	// float wantParry = c == 7 || c == 11;
	wantParry = (c == 7.0f) || (c == 11.0f);
	// float wantBlade = (!wantDis && !wantParry && (c != 9));
	t0 = (!wantDis) && (!wantParry);
	t1 = c != 9.0f;
	wantBlade = t0 && t1;
	// float wantStagger = c == 4;
	wantStagger = c == 4.0f;
	// float ok = ((disarmed == wantDis) && ((parried > 0) == wantParry) && ((blade > 0) == wantBlade) &&
	t0 = disarmed == wantDis;
	if (QI (t0))
	{
		t1 = (parried > 0.0f) == wantParry;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = (blade > 0.0f) == wantBlade;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// (staggered == (wantStagger || wantDis)) && ((kicks > 0) == wantStagger));
		t1 = staggered == (wantStagger || wantDis);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = (kicks > 0.0f) == wantStagger;
	}
	ok = t0 && t1;
	// if(wantBlade)
	if (wantBlade != 0.0f)
	{
		// ok = (ok && (hurt < 0.01) && (blade == 1) && ((sparks > 0) == (c != 5)));
		t1 = blade == 1.0f;
		t0 = (ok && (hurt < 0.00999999978f)) && t1;
		if (QI (t0))
		{
			t1 = (sparks > 0.0f) == (c != 5.0f);
		}
		ok = t0 && t1;
	}
	// if(c == 9)
	if (c == 9.0f)
	{
		// ok = (ok && (fabs(dmg - vr_agpt2_expect) < 0.01) && (dmg > 0));
		t0 = ok != 0.0f;
		if (QI (t0))
		{
			t0 = qbi::fabs (dmg - G->vr_agpt2_expect) < 0.00999999978f;
		}
		ok = (ok && t0) && (dmg > 0.0f);
	}
	// string want = wantDis ? "disarmed" : wantParry ? "parried" : wantBlade ? "a blade contact" : "its full damage";
	if (wantDis != 0.0f)
	{
		ternary_77562 = qstr::disarmed.id ();
	}
	else
	{
		if (wantParry != 0.0f)
		{
			ternary_77563 = qstr::parried.id ();
		}
		else
		{
			if (wantBlade != 0.0f)
			{
				ternary_77564 = qstr::a_blade_contact.id ();
			}
			else
			{
				ternary_77564 = qstr::its_full_damage.id ();
			}
			ternary_77563 = ternary_77564;
		}
		ternary_77562 = ternary_77563;
	}
	want = ternary_77562;
	// if(wantStagger)
	if (wantStagger != 0.0f)
	{
		// want = strcat(want, ", staggered, its arm knocked");
		want = bi::strcat (Str (want), qstr::staggered_its_arm_knocked).id ();
	}
	// string got = sprintf("%s, parried %g, blade contacts %g (sparks %g), staggered %g, arm kicks %g, hurt %g", disarmed ?
	if (disarmed != 0.0f)
	{
		// "disarmed" : "armed", parried, blade, sparks, staggered, kicks, hurt);
		ternary_77566 = qstr::disarmed.id ();
	}
	else
	{
		ternary_77566 = qstr::armed.id ();
	}
	got = bi::sprintf (qstr::s_parried_g_blade_contacts_g, ternary_77566, parried, blade, sparks, staggered, kicks, hurt)
	          .id ();
	// if(dmg >= 0)
	if (dmg >= 0.0f)
	{
		// got = sprintf("%s, dealt %g of %g", got, dmg, vr_agpt2_expect);
		got = bi::sprintf (qstr::s_dealt_g_of_g, got, dmg, G->vr_agpt2_expect).id ();
	}
	// VR_AGT_Check(sprintf("blade %s: %s; expected %s (%s%s)", VR_AGBL_Name(c), got, want, vr_ag_strike_why, vr_agbc_why), ok);
	I (OFS_RETURN) = qc::VR_AGBL_Name (c).id ();
	qc::VR_AGT_Check (Str (QI (bi::sprintf (qstr::blade_s_s_expected_s_s, F (OFS_RETURN), got, want, G->vr_ag_strike_why, G->vr_agbc_why)
	                               .bits ())),
	                  ok);
	// };
}

// vr_armedgrunt_blade_test.qc:162
void VR_AGBL_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGBL_Frame);
	float ternary, ternary_77502, t0;
	int p, g_, t1;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// if(vr_agbl_case == 0)
		if (G->vr_agbl_case == 0.0f)
		{
			// vr_agbl_keep_beat = cvar_hget(cvarh_vr_agrunt_strike_beat);
			G->vr_agbl_keep_beat = qbi::cvar_hget (G->cvarh_vr_agrunt_strike_beat);
			// vr_agbl_keep_parry = cvar_hget(cvarh_vr_agrunt_parry);
			G->vr_agbl_keep_parry = qbi::cvar_hget (G->cvarh_vr_agrunt_parry);
			// vr_agbl_keep_armor = cvar_hget(cvarh_vr_agarmor_rule);
			G->vr_agbl_keep_armor = qbi::cvar_hget (G->cvarh_vr_agarmor_rule);
			// cvar_set("vr_agrunt_parry", "1");
			bi::cvar_set (qstr::vr_agrunt_parry, qstr::n1);
			// cvar_set("vr_agarmor_rule", "0"); // (the armour rule's plates stay out of the damage cases: test 94's)
			bi::cvar_set (qstr::vr_agarmor_rule, qstr::n0);
			// p.flags = p.flags | FL_NOTARGET;
			Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
		}
		// if(vr_agbl_case >= VR_AGBL_CASES)
		if (G->vr_agbl_case >= qk::VR_AGBL_CASES)
		{
			// VR_AGBL_End();
			qc::VR_AGBL_End ();
			// return;
			return;
		}
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// VR_AGPT_EmptyHand(p);
		qc::VR_AGPT_EmptyHand (Ent (p));
		// localcmd(sprintf("tune vr_agrunt_strike_beat %g\n", vr_agbl_case == 7 ? 1 : vr_agbl_keep_beat));
		if (G->vr_agbl_case == 7.0f)
		{
			ternary = 1.0f;
		}
		else
		{
			ternary = G->vr_agbl_keep_beat;
		}
		bi::localcmd (bi::sprintf (qstr::tune_vr_agrunt_strike_beat_g, ternary));
		// vr_agt_grunt = VR_AGT_Spawn(vr_agbl_case == 10 ? WID_SHOTGUN : WID_SWORD, 60);
		if (G->vr_agbl_case == 10.0f)
		{
			ternary_77502 = 4.0f;
		}
		else
		{
			ternary_77502 = 13.0f;
		}
		G->vr_agt_grunt = qc::VR_AGT_Spawn (ternary_77502, 60.0f);
		// vr_agbl_until = time + 5;
		G->vr_agbl_until = G->time + 5.0f;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// if(!(g.takedamage && g.vr_ag_prop && g.vr_ag_prop.vr_ag_was_n >= 1 && weapondrawnpose(g.vr_ag_prop, 0, 31) != '0 0 0'))
		t0 = E (g_)->takedamage;
		t1 = E (g_)->vr_ag_prop.ofs ();
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI (E (E (g_)->vr_ag_prop)->vr_ag_was_n >= 1.0f);
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI (qvne (bi::weapondrawnpose (E (g_)->vr_ag_prop, 0.0f, 31.0f), glm::vec3 (0.0f, 0.0f, 0.0f)));
		}
		if (!(t0 && QF (t1)))
		{
			// if(time > vr_agbl_until)
			if (G->time > G->vr_agbl_until)
			{
				// VR_AGT_Check(sprintf("blade %s: timed out (takedamage %g, weapon %g)", VR_AGBL_Name(vr_agbl_case),
				I (OFS_RETURN) = qc::VR_AGBL_Name (G->vr_agbl_case).id ();
				// g.takedamage, g.vr_ag_prop != world), FALSE);
				F (OFS_PARM0) = bi::sprintf (qstr::blade_s_timed_out_takedamage_g,
				                             F (OFS_RETURN),
				                             E (g_)->takedamage,
				                             float (E (g_)->vr_ag_prop != G->world))
				                    .bits ();
				F (OFS_PARM1) = 0.0f;
				QCPP_CALL (721702, 2, qct::VR_AGT_Check);
				// vr_agt_step = 2;
				G->vr_agt_step = 2.0f;
			}
			// return;
			return;
		}
		// VR_AGBL_Strike(g, vr_agbl_case);
		qc::VR_AGBL_Strike (Ent (g_), G->vr_agbl_case);
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// return;
		return;
	}
	// VR_AGT_Remove(g);
	qc::VR_AGT_Remove (Ent (g_));
	// vr_agt_grunt = world;
	G->vr_agt_grunt = G->world;
	// vr_agbl_case = vr_agbl_case + 1;
	G->vr_agbl_case = G->vr_agbl_case + 1.0f;
	// vr_agt_step = 0;
	G->vr_agt_step = 0.0f;
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AGBL_Name ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGBL_Name (F (OFS_PARM0)).id ();
}
void VR_AGBL_End ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGBL_End ();
	QCPP_DONEG ();
}
void VR_AGBL_Strike ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGBL_Strike (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AGBL_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGBL_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
