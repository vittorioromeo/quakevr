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
#include "game_globals.h"
#include "game_fields.h"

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
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int health = 48;
constexpr int pain_finished = 476;
constexpr int vr_ag_act = 4037;
constexpr int enemy = 75;
constexpr int vr_agpar_ready = 912;
constexpr int vr_agpar_w = 906;
constexpr int vr_agpar_seen = 911;
constexpr int vr_agpar_tby = 913;
constexpr int mh_thing = 1181;
constexpr int mh_time = 1178;
constexpr int mh_fast = 1329;
constexpr int mh_fresh = 1382;
constexpr int mh_dt = 1180;
constexpr int mh_lenient = 1333;
constexpr int mh_vfar_last = 1301;
constexpr int mh_vgrip_last = 1298;
constexpr int mh_n = 1183;
constexpr int mh_pp = 1184;
constexpr int mh_cp = 1211;
constexpr int handpos = 219;
constexpr int handvel = 225;
constexpr int velocity = 16;
constexpr int vrbits0 = 343;
constexpr int vr_ag_knock_at = 4111;
constexpr int flags = 76;
constexpr int weapon = 50;
constexpr int classname = 28;
constexpr int movetype = 8;
constexpr int owner = 95;
} // namespace fld
namespace qb
{
constexpr int sprintf = 65;
constexpr int localcmd = 39;
constexpr int ftos = 23;
constexpr int cvar_set = 49;
constexpr int spawn = 13;
constexpr int setsize = 5;
constexpr int setorigin = 3;
constexpr int remove = 14;
constexpr int disarmhull = 235;
} // namespace qb
} // namespace

namespace qc
{

// vr_armedgrunt_strike_test.qc:34
int VR_AGST_Name (float c)
{
	QCPP_ENTERF(21010, 2);
	// if(c == 0) { return "fist on its barrel, unaware"; }
	if (c == 0.0f)
	{
		return QRET(QSTR(73034, "fist on its barrel, unaware"));
	}
	// if(c == 1) { return "fist on its barrel, caught out"; }
	if (c == 1.0f)
	{
		return QRET(QSTR(73035, "fist on its barrel, caught out"));
	}
	// if(c == 2) { return "fist into its raised parry, beat 0"; }
	if (c == 2.0f)
	{
		return QRET(QSTR(73036, "fist into its raised parry, beat 0"));
	}
	// if(c == 3) { return "fist into its raised parry, beat 1"; }
	if (c == 3.0f)
	{
		return QRET(QSTR(73037, "fist into its raised parry, beat 1"));
	}
	// if(c == 4) { return "fist on its forearm, caught out"; }
	if (c == 4.0f)
	{
		return QRET(QSTR(73038, "fist on its forearm, caught out"));
	}
	// if(c == 5) { return "open hand reaching for its barrel, caught out"; }
	if (c == 5.0f)
	{
		return QRET(QSTR(73039, "open hand reaching for its barrel, caught out"));
	}
	// if(c == 6) { return "a 2 m/s push on its barrel, unaware"; }
	if (c == 6.0f)
	{
		return QRET(QSTR(73040, "a 2 m/s push on its barrel, unaware"));
	}
	// if(c == 7) { return "a held shotgun bashed through its barrel, caught out"; }
	if (c == 7.0f)
	{
		return QRET(QSTR(73041, "a held shotgun bashed through its barrel, caught out"));
	}
	// if(c == 8) { return "a carried crate swung into its barrel, caught out"; }
	if (c == 8.0f)
	{
		return QRET(QSTR(73042, "a carried crate swung into its barrel, caught out"));
	}
	// if(c == 9) { return "a gun thrown across its barrel"; }
	if (c == 9.0f)
	{
		return QRET(QSTR(73043, "a gun thrown across its barrel"));
	}
	// if(c == 10) { return "a gun thrown at its gun hand, bounced off its body"; }
	if (c == 10.0f)
	{
		return QRET(QSTR(73044, "a gun thrown at its gun hand, bounced off its body"));
	}
	// if(c == 11) { return "the melee's punch on its legs, caught out"; }
	if (c == 11.0f)
	{
		return QRET(QSTR(73045, "the melee's punch on its legs, caught out"));
	}
	// if(c == 12) { return "the melee's punch through its barrel into its chest, caught out"; }
	if (c == 12.0f)
	{
		return QRET(QSTR(73046, "the melee's punch through its barrel into its chest, caught ..."));
	}
	// if(c == 13) { return "the melee's punch through its barrel into its raised parry, beat 0"; }
	if (c == 13.0f)
	{
		return QRET(QSTR(73047, "the melee's punch through its barrel into its raised parry, ..."));
	}
	// return "fist on its barrel, caught out, slow motion (vr_timescale 0.3)";
	return QRET(QSTR(73048, "fist on its barrel, caught out, slow motion (vr_timescale 0...."));
}

// vr_armedgrunt_strike_test.qc:54
void VR_AGST_Hold (int g_, float state)
{
	QCPP_ENTERF(21011, 12);
	float ternary_77502, ternary_77503;
	int ternary;
	// g.think = SUB_Null;
	QSETI(g_, fld::think, 719534, G->SUB_Null);
	// g.nextthink = -1;
	QSETF(g_, fld::nextthink, 719536, -1.0f);
	// g.health = 1000;
	QSETF(g_, fld::health, 719538, 1000.0f);
	// g.pain_finished = 0;
	QSETF(g_, fld::pain_finished, 719540, 0.0f);
	// g.vr_ag_act = 0;
	QSETF(g_, fld::vr_ag_act, 719542, 0.0f);
	// g.enemy = state > 0 ? vr_agt_player : world;
	if (state > 0.0f)
	{
		ternary = G->vr_agt_player;
	}
	else
	{
		ternary = G->world;
	}
	QSETI(g_, fld::enemy, 719549, ternary);
	// g.vr_agpar_ready = state == 2 ? time - 0.2 : -1;
	if (state == 2.0f)
	{
		ternary_77502 = G->time - 0.200000003f;
	}
	else
	{
		ternary_77502 = -1.0f;
	}
	QSETF(g_, fld::vr_agpar_ready, 719556, ternary_77502);
	// g.vr_agpar_w = state == 2 ? 1 : 0;
	if (state == 2.0f)
	{
		ternary_77503 = 1.0f;
	}
	else
	{
		ternary_77503 = 0.0f;
	}
	QSETF(g_, fld::vr_agpar_w, 719563, ternary_77503);
	// g.vr_agpar_seen = time;
	QSETF(g_, fld::vr_agpar_seen, 719565, G->time);
	// g.vr_agpar_tby = vr_agt_player;
	QSETI(g_, fld::vr_agpar_tby, 719567, G->vr_agt_player);
	// VR_AgArmor_Give(g, 0, 0);
	qc::VR_AgArmor_Give(g_, 0.0f, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// vr_armedgrunt_strike_test.qc:73
void VR_AGST_Blow ()
{
	QCPP_ENTERF(21012, 6);
	float n = F(OFS_PARM4);
	float sp = F(OFS_PARM6);
	float closed = F(OFS_PARM7);
	float thing, ternary;
	int pl, was, b, t0;
	glm::vec3 a0 = QV(OFS_PARM0);
	glm::vec3 a1 = QV(OFS_PARM1);
	glm::vec3 b0 = QV(OFS_PARM2);
	glm::vec3 b1 = QV(OFS_PARM3);
	glm::vec3 dir = QV(OFS_PARM5);
	glm::vec3 v0;
	// void(vector a0, vector a1, vector b0, vector b1, float n, vector dir, float sp, float closed, float thing) VR_AGST_Blow =
	thing = F(54559);
	// entity pl = vr_agt_player;
	pl = G->vr_agt_player;
	// entity was = self;
	was = G->self;
	// self = pl;
	G->self = pl;
	// entity b = VR_Blow(cVR_MainHand);
	b = qc::VR_Blow(G->TRUE_);
	// self = was;
	G->self = was;
	// b.mh_thing = thing;
	QSETF(b, fld::mh_thing, 719582, thing);
	// b.mh_time = time;
	QSETF(b, fld::mh_time, 719584, G->time);
	// b.mh_fast = sp;
	QSETF(b, fld::mh_fast, 719586, sp);
	// b.mh_fresh = TRUE;
	QSETF(b, fld::mh_fresh, 719588, G->TRUE_);
	// b.mh_dt = 1 / 72;
	QSETF(b, fld::mh_dt, 719590, 0.013888889f);
	// b.mh_lenient = 1;
	QSETF(b, fld::mh_lenient, 719592, 1.0f);
	// b.mh_vfar_last = dir * sp;
	QSETV3(b, fld::mh_vfar_last, 719595, dir * sp);
	// b.mh_vgrip_last = dir * sp;
	QSETV3(b, fld::mh_vgrip_last, 719598, dir * sp);
	// b.mh_n = n;
	QSETF(b, fld::mh_n, 719600, n);
	// b.mh_pp[0] = a0;
	QSETV3(b, fld::mh_pp, 719602, a0);
	// b.mh_pp[1] = a1;
	QSETV3(b, I(g::mh_pp + 3), 719604, a1);
	// b.mh_cp[0] = b0;
	QSETV3(b, fld::mh_cp, 719606, b0);
	// b.mh_cp[1] = b1;
	QSETV3(b, I(g::mh_cp + 3), 719608, b1);
	// pl.handpos = b0;
	QSETV3(pl, fld::handpos, 719610, b0);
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
	QSETV3(pl, fld::handvel, 719620, v0);
	// pl.velocity = '0 0 0';
	QSETV3(pl, fld::velocity, 719622, glm::vec3(0.0f, 0.0f, 0.0f));
	// pl.vrbits0 = pl.vrbits0 - (pl.vrbits0 & QVR_VRBITS0_MAINHAND_GRABBING);
	t0 = QI(E(pl)->vrbits0 - (float)((int)E(pl)->vrbits0 & (int)G->FL_CLIENT_));
	QSETF(pl, fld::vrbits0, 719628, QF(t0));
	// if(closed)
	if (closed != 0.0f)
	{
		// pl.vrbits0 = pl.vrbits0 | QVR_VRBITS0_MAINHAND_GRABBING;
		QSETF(pl, fld::vrbits0, 719634, (float)((int)E(pl)->vrbits0 | (int)G->FL_CLIENT_));
	}
	// pl.vr_ag_knock_at = 0;
	QSETF(pl, fld::vr_ag_knock_at, 719636, 0.0f);
	// };
	QCPP_DONE(); return;
}

// vr_armedgrunt_strike_test.qc:107
float VR_AGST_Melee (int g_, glm::vec3 at, glm::vec3 dir)
{
	QCPP_ENTERF(21013, 5);
	float mult, h0;
	int p, was;
	// entity p = vr_agt_player;
	p = G->vr_agt_player;
	// float mult = VR_Melee_Positional(g, at, dir);
	mult = qc::VR_Melee_Positional(g_, at, dir);
	// vr_agpt2_expect = VR_Melee_CapDamage(20 * mult, mult);
	G->vr_agpt2_expect = qc::VR_Melee_CapDamage(20.0f * mult, mult);
	// float h0 = g.health;
	h0 = E(g_)->health;
	// entity was = self;
	was = G->self;
	// self = p;
	G->self = p;
	// VR_Hit_Begin(QVR_HITKIND_MELEE, cVR_MainHand, at, dir);
	qc::VR_Hit_Begin(G->TRUE_, G->TRUE_, at, dir);
	// T_Damage_VRMelee(g, p, p, 20);
	qc::T_Damage_VRMelee(g_, p, p, 20.0f);
	// VR_Hit_End();
	qc::VR_Hit_End();
	// self = was;
	G->self = was;
	// return h0 - g.health;
	return QRET(h0 - E(g_)->health);
}

// vr_armedgrunt_strike_test.qc:122
void VR_AGST_End ()
{
	QCPP_ENTERF(21014, 4);
	float t0;
	int p;
	// entity p = vr_agt_player;
	p = G->vr_agt_player;
	// localcmd(sprintf("tune vr_agrunt_strike_beat %g\n", vr_agst_keep_beat)); // (a tunable: set by `tune`)
	QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(73049, "tune vr_agrunt_strike_beat %g\n"), G->vr_agst_keep_beat));
	// cvar_set("vr_agrunt_parry", ftos(vr_agst_keep_parry));
	QBUILTIN(qb::ftos, G->vr_agst_keep_parry);
	QBUILTIN(qb::cvar_set, QSTR(51302, "vr_agrunt_parry"), F(OFS_RETURN));
	// cvar_set("vr_timescale", ftos(vr_agst_keep_scale));
	QBUILTIN(qb::ftos, G->vr_agst_keep_scale);
	QBUILTIN(qb::cvar_set, QSTR(53366, "vr_timescale"), F(OFS_RETURN));
	// cvar_set("vr_agarmor_rule", ftos(vr_agst_keep_armor));
	QBUILTIN(qb::ftos, G->vr_agst_keep_armor);
	QBUILTIN(qb::cvar_set, QSTR(51196, "vr_agarmor_rule"), F(OFS_RETURN));
	// VR_AGPT_Clear();
	qc::VR_AGPT_Clear();
	// p.flags = p.flags - (p.flags & FL_NOTARGET);
	t0 = E(p)->flags - (float)((int)E(p)->flags & (int)G->VR_HANDGUARD_MAIN_);
	QSETF(p, fld::flags, 719693, t0);
	// p.vrbits0 = p.vrbits0 - (p.vrbits0 & QVR_VRBITS0_MAINHAND_GRABBING);
	t0 = E(p)->vrbits0 - (float)((int)E(p)->vrbits0 & (int)G->FL_CLIENT_);
	QSETF(p, fld::vrbits0, 719699, t0);
	// vr_agst_case = 0;
	G->vr_agst_case = 0.0f;
	// cvar_set("vr_agrunt_test", "0");
	QBUILTIN(qb::cvar_set, QSTR(51441, "vr_agrunt_test"), QSTR(53525, "0"));
	// };
	QCPP_LEAVE(); return;
}

// vr_armedgrunt_strike_test.qc:137
void VR_AGST_Strike (int g_, float c)
{
	QCPP_ENTERF(21015, 4);
	float step, n0, d0, fb, sp, state, expectDis, expectParry, dmg, okExtra, alone, hs, ternary_77554, h0, kept, disarmed, parried, okDis, okParry, ok, t0, t1, t2_77585;
	int p, w, extra, ternary, t, t2, was, want, ternary_77577, got, ternary_77579;
	glm::vec3 wa, wb, along, side, up, bar, at, g0, g1, f, toBody, c11, hq, a, b, bodyAt, v0, v1;
	// entity p = vr_agt_player;
	p = G->vr_agt_player;
	// entity w = g.vr_ag_prop;
	w = E(g_)->vr_ag_prop;
	// VR_AG_WeaponLine(w);
	qc::VR_AG_WeaponLine(w);
	// vector wa = vr_ag_wa;
	wa = G->vr_ag_wa;
	// vector wb = vr_ag_wb;
	wb = G->vr_ag_wb;
	// vector along = normalize(wb - wa);
	along = qbi::normalize(wb - wa);
	// vector side = normalize(VR_Cross(along, '0 0 1'));
	side = qbi::normalize(qc::VR_Cross(along, glm::vec3(0.0f, 0.0f, 1.0f)));
	// vector up = normalize(VR_Cross(side, along));
	up = qbi::normalize(qc::VR_Cross(side, along));
	// vector bar = wa + (wb - wa) * 0.75; // (on its barrel, away from its hand)
	bar = wa + ((wb - wa) * 0.75f);
	// float step = 6 * VRMetersToUnits() / 72; // (a 6 m/s blow's way in a frame: 3.3 units)
	t0 = 6.0f * qc::VRMetersToUnits();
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
	qc::VR_AGST_Hold(g_, state);
	// float expectDis = TRUE;
	expectDis = G->TRUE_;
	// float expectParry = FALSE;
	expectParry = 0.0f;
	// float dmg = -1;
	dmg = -1.0f;
	// string extra = "";
	extra = QSTR(53425, "");
	// float okExtra = TRUE;
	okExtra = G->TRUE_;
	// vr_ag_strike_where = 0;
	G->vr_ag_strike_where = 0.0f;
	// p.weapon = WID_FIST;
	QSETF(p, fld::weapon, 719763, 0.0f);
	// if((c <= 6) || (c == 14))
	if ((c <= 6.0f) || (c == 14.0f))
	{
		// vector at = bar;
		at = bar;
		// if(c == 4)
		if (c == 4.0f)
		{
			// VR_AGS_HandLine(g, w);
			qc::VR_AGS_HandLine(g_, w);
			// at = vr_ags_hb;
			at = G->vr_ags_hb;
			// extra = sprintf(", %.1f units off its weapon's line", VR_AG_SegDist(at, at, wa, wb));
			F(OFS_RETURN) = qc::VR_AG_SegDist(at, at, wa, wb);
			extra = QBUILTINI(qb::sprintf, QSTR(73050, ", %.1f units off its weapon's line"), F(OFS_RETURN));
		}
		// if(c == 6) { sp = 2; step = 2 * VRMetersToUnits() / 72; }
		if (c == 6.0f)
		{
			sp = 2.0f;
			t0 = 2.0f * qc::VRMetersToUnits();
			step = t0 / 72.0f;
		}
		// VR_AGST_Blow(at + side * step * 0.5, '0 0 0', at - side * step * 0.5, '0 0 0', 1, side * -1, sp, c != 5, VR_MTHING_FIST);
		F(54559) = G->cVR_OffHand;
		QCALL(qc::VR_AGST_Blow, at + ((side * step) * 0.5f), glm::vec3(0.0f, 0.0f, 0.0f), at - ((side * step) * 0.5f), glm::vec3(0.0f, 0.0f, 0.0f), 1.0f, side * -1.0f, sp, float(c != 5.0f));
		// expectDis = (c != 2 && c != 5 && c != 6);
		t0 = (c != 2.0f) && (c != 5.0f);
		expectDis = t0 && (c != 6.0f);
		// expectParry = (c == 2);
		expectParry = c == 2.0f;
		// VR_AG_WeaponStruck(g, w);
		qc::VR_AG_WeaponStruck(g_, w);
		// else if(c == 7)
	}
	else if (c == 7.0f)
	{
		// p.weapon = WID_SHOTGUN;
		QSETF(p, fld::weapon, 719821, 4.0f);
		// vector g0 = bar + side * 22;
		g0 = bar + (side * 22.0f);
		// vector g1 = bar - side * 2;
		g1 = bar - (side * 2.0f);
		// VR_AGST_Blow(g0 + up * (step + 1.5), g1 + up * (step + 1.5), g0 + up * 1.5, g1 + up * 1.5, 2, up * -1, sp, TRUE, VR_MTHING_GUN);
		v0 = g0 + (up * (step + 1.5f));
		F(54559) = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		QCALL(qc::VR_AGST_Blow, v0, g1 + (up * (step + 1.5f)), g0 + (up * 1.5f), g1 + (up * 1.5f), 2.0f, up * -1.0f, sp, G->TRUE_);
		// VR_AG_WeaponStruck(g, w);
		qc::VR_AG_WeaponStruck(g_, w);
		// p.weapon = WID_FIST;
		QSETF(p, fld::weapon, 719851, 0.0f);
		// else if(c == 8)
	}
	else if (c == 8.0f)
	{
		// vector f = bar + up * 13;
		f = bar + (up * 13.0f);
		// VR_AGST_Blow(f + side * step * 0.5, '0 0 0', f - side * step * 0.5, '0 0 0', 1, side * -1, sp, TRUE, VR_MTHING_FIST);
		F(54559) = G->cVR_OffHand;
		QCALL(qc::VR_AGST_Blow, f + ((side * step) * 0.5f), glm::vec3(0.0f, 0.0f, 0.0f), f - ((side * step) * 0.5f), glm::vec3(0.0f, 0.0f, 0.0f), 1.0f, side * -1.0f, sp, G->TRUE_);
		// float alone = VR_AG_StrikeMeets(g, w, p, cVR_MainHand);
		alone = qc::VR_AG_StrikeMeets(g_, w, p, G->TRUE_);
		// vr_agst_crate = spawn();
		G->vr_agst_crate = QBUILTINI(qb::spawn);
		// vr_agst_crate.classname = "vr_agst_crate";
		QSETI(G->vr_agst_crate, fld::classname, 719883, QSTR(73051, "vr_agst_crate"));
		// vr_agst_crate.flags = FL_FORCEGRABBABLE;
		QSETF(G->vr_agst_crate, fld::flags, 719885, G->FL_FORCEGRABBABLE_);
		// setsize(vr_agst_crate, '-12 -12 -12', '12 12 12');
		QBUILTIN(qb::setsize, G->vr_agst_crate, glm::vec3(-12.0f, -12.0f, -12.0f), glm::vec3(12.0f, 12.0f, 12.0f));
		// setorigin(vr_agst_crate, bar - side * step * 0.5 + up * 1);
		QBUILTIN(qb::setorigin, G->vr_agst_crate, (bar - ((side * step) * 0.5f)) + (up * 1.0f));
		// VR_Hand_Take(p, cVR_MainHand, vr_agst_crate);
		qc::VR_Hand_Take(p, G->TRUE_, G->vr_agst_crate);
		// extra = sprintf(", the fist alone met it: %s", alone >= 0 ? "yes" : "no");
		if (alone >= 0.0f)
		{
			ternary = QSTR(58128, "yes");
		}
		else
		{
			ternary = QSTR(58129, "no");
		}
		extra = QBUILTINI(qb::sprintf, QSTR(73052, ", the fist alone met it: %s"), ternary);
		// VR_AG_WeaponStruck(g, w);
		qc::VR_AG_WeaponStruck(g_, w);
		// VR_Hand_Release(p, cVR_MainHand, "test");
		qc::VR_Hand_Release(p, G->TRUE_, QSTR(54850, "test"));
		// remove(vr_agst_crate);
		QBUILTIN(qb::remove, G->vr_agst_crate);
		// vr_agst_crate = world;
		G->vr_agst_crate = G->world;
		// expectDis = alone < 0;
		expectDis = alone < 0.0f;
		// else if(c == 9)
	}
	else if (c == 9.0f)
	{
		// entity t = VR_AGPT_Weapon(WID_NAILGUN, bar + side * 4, FALSE);
		t = qc::VR_AGPT_Weapon(6.0f, bar + (side * 4.0f), G->cVR_OffHand);
		// setorigin(t, bar + side * 4);
		QBUILTIN(qb::setorigin, t, bar + (side * 4.0f));
		// t.velocity = side * -14 * VRMetersToUnits();
		v0 = side * -14.0f;
		v0 = v0 * qc::VRMetersToUnits();
		QSETV3(t, fld::velocity, 719941, v0);
		// t.movetype = MOVETYPE_FLY;
		QSETF(t, fld::movetype, 719943, G->AID_LAVA_NAILS_);
		// VR_AG_WeaponStruck(g, w);
		qc::VR_AG_WeaponStruck(g_, w);
		// extra = sprintf(", %.1f kg", VR_Thrown_Mass(t));
		F(OFS_RETURN) = qc::VR_Thrown_Mass(t);
		extra = QBUILTINI(qb::sprintf, QSTR(73053, ", %.1f kg"), F(OFS_RETURN));
		// else if(c == 10)
	}
	else if (c == 10.0f)
	{
		// VR_AGS_HandLine(g, w);
		qc::VR_AGS_HandLine(g_, w);
		// vector toBody = (g.absmin + g.absmax) * 0.5 - vr_ags_ha;
		toBody = ((E(g_)->absmin + E(g_)->absmax) * 0.5f) - G->vr_ags_ha;
		// toBody_z = 0;
		toBody.z = 0.0f;
		// vector c11 = vr_ags_ha + normalize(vr_ags_hb - vr_ags_ha) * 6 - normalize(toBody) * 6;
		v0 = qbi::normalize(G->vr_ags_hb - G->vr_ags_ha) * 6.0f;
		v0 = G->vr_ags_ha + v0;
		v1 = qbi::normalize(toBody) * 6.0f;
		c11 = v0 - v1;
		// float hs = w.vr_ag_left ? 2 : 1;
		if (E(w)->vr_ag_left != 0.0f)
		{
			ternary_77554 = 2.0f;
		}
		else
		{
			ternary_77554 = 1.0f;
		}
		hs = ternary_77554;
		// vector hq = disarmhull(g, hs, c11, c11, 0);
		hq = QBUILTINV(qb::disarmhull, g_, hs, c11, c11, 0.0f);
		// if(hq_z > 0)
		if (hq.z > 0.0f)
		{
			// c11 = disarmhull(g, hs + 20, '0 0 0', '0 0 0', 0);
			c11 = QBUILTINV(qb::disarmhull, g_, hs + 20.0f, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f), 0.0f);
		}
		// entity t2 = VR_AGPT_Weapon(WID_NAILGUN, c11, FALSE);
		t2 = qc::VR_AGPT_Weapon(6.0f, c11, G->cVR_OffHand);
		// setorigin(t2, c11);
		QBUILTIN(qb::setorigin, t2, c11);
		// t2.velocity = normalize(toBody) * -14 * VRMetersToUnits();
		v0 = qbi::normalize(toBody) * -14.0f;
		v0 = v0 * qc::VRMetersToUnits();
		QSETV3(t2, fld::velocity, 720011, v0);
		// t2.movetype = MOVETYPE_FLY;
		QSETF(t2, fld::movetype, 720013, G->AID_LAVA_NAILS_);
		// t2.owner = p;
		QSETI(t2, fld::owner, 720015, p);
		// float h0 = g.health;
		h0 = E(g_)->health;
		// entity was = self;
		was = G->self;
		// self = t2;
		G->self = t2;
		// PositionalDamage(g, t2.origin, normalize(toBody));
		QSETV(OFS_RETURN, qbi::normalize(toBody));
		qc::PositionalDamage(g_, E(t2)->origin, QV(OFS_RETURN));
		// T_Damage(g, t2, p, 5);
		qc::T_Damage(g_, t2, p, 5.0f);
		// self = was;
		G->self = was;
		// extra = sprintf(", %g damage, %.1f kg, aimed %.2f off its hand, struck %.2f off (hand hull %g)", h0 - g.health,
		t0 = h0 - E(g_)->health;
		// VR_Thrown_Mass(t2), VR_AG_BlowGap(g, w, c11), VR_AG_BlowGap(g, w, vr_hr_at), hq_z);
		F(OFS_RETURN) = qc::VR_Thrown_Mass(t2);
		t1 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VR_AG_BlowGap(g_, w, c11);
		t2_77585 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VR_AG_BlowGap(g_, w, G->vr_hr_at);
		extra = QBUILTINI(qb::sprintf, QSTR(73054, ", %g damage, %.1f kg, aimed %.2f off its hand, struck %.2f o..."), t0, t1, t2_77585, F(OFS_RETURN), hq.z);
		// else
		// if(c == 11)
	}
	else
	{
		if (c == 11.0f)
		{
			// a = VR_AGPT2_At(g, [6, -14, -16]);
			a = qc::VR_AGPT2_At(g_, glm::vec3(6.0f, -14.0f, -16.0f));
			// b = VR_AGPT2_At(g, [6, 14, -16]);
			b = qc::VR_AGPT2_At(g_, glm::vec3(6.0f, 14.0f, -16.0f));
			// bodyAt = VR_AGPT2_At(g, [2, 0, -16]);
			bodyAt = qc::VR_AGPT2_At(g_, glm::vec3(2.0f, 0.0f, -16.0f));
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
			QSETV(OFS_RETURN, qc::VR_AGPar_Chest(g_));
			bodyAt = qc::VR_AGPT2_At(g_, QV(OFS_RETURN));
			// expectDis = c == 12;
			expectDis = c == 12.0f;
			// expectParry = c == 13;
			expectParry = c == 13.0f;
			// VR_AGST_Blow(a, '0 0 0', b, '0 0 0', 1, normalize(b - a), sp, TRUE, VR_MTHING_FIST);
		}
		QSETV(OFS_RETURN, qbi::normalize(b - a));
		F(54559) = G->cVR_OffHand;
		QCALL(qc::VR_AGST_Blow, a, glm::vec3(0.0f, 0.0f, 0.0f), b, glm::vec3(0.0f, 0.0f, 0.0f), 1.0f, QV(OFS_RETURN), sp, G->TRUE_);
		// dmg = VR_AGST_Melee(g, bodyAt, normalize(b - a));
		QSETV(OFS_RETURN, qbi::normalize(b - a));
		dmg = qc::VR_AGST_Melee(g_, bodyAt, QV(OFS_RETURN));
		// float kept = 20 * cvar_hget(cvarh_vr_agrunt_parry_damage);
		kept = 20.0f * qbi::cvar_hget(G->cvarh_vr_agrunt_parry_damage);
		// extra = sprintf(", %g damage (unparried %g, parried %g)", dmg, vr_agpt2_expect, kept);
		extra = QBUILTINI(qb::sprintf, QSTR(73055, ", %g damage (unparried %g, parried %g)"), dmg, G->vr_agpt2_expect, kept);
		// if(expectParry)
		if (expectParry != 0.0f)
		{
			// okExtra = fabs(dmg - kept) < 0.01;
			okExtra = qbi::fabs(dmg - kept) < 0.00999999978f;
			// else if(c == 11)
		}
		else if (c == 11.0f)
		{
			// okExtra = (fabs(dmg - vr_agpt2_expect) < 0.01 && dmg > 0);
			t0 = qbi::fabs(dmg - G->vr_agpt2_expect) < 0.00999999978f;
			okExtra = t0 && (dmg > 0.0f);
			// else
			// okExtra = dmg > kept + 0.01;
		}
		else
		{
			okExtra = dmg > (kept + 0.00999999978f);
			// float disarmed = !g.vr_ag_prop;
		}
	}
	disarmed = QCPP_ENOT(E(g_)->vr_ag_prop);
	// float parried = vr_agpar_n - n0;
	parried = G->vr_agpar_n - n0;
	// float okDis = disarmed == expectDis;
	okDis = disarmed == expectDis;
	// float okParry = (parried > 0) == expectParry;
	okParry = (parried > 0.0f) == expectParry;
	// if(c == 4)
	if (c == 4.0f)
	{
		// okExtra = vr_ag_strike_where == 2; // (its forearm, not its weapon, met)
		okExtra = G->vr_ag_strike_where == 2.0f;
	}
	// float ok = okDis && okParry && okExtra;
	ok = (okDis && okParry) && okExtra;
	// extra = sprintf("%s [%g%g%g]", extra, okDis, okParry, okExtra);
	extra = QBUILTINI(qb::sprintf, QSTR(73056, "%s [%g%g%g]"), extra, okDis, okParry, okExtra);
	// string want = expectParry ? "parried" : "neither";
	if (expectParry != 0.0f)
	{
		ternary_77577 = QSTR(61263, "parried");
	}
	else
	{
		ternary_77577 = QSTR(73057, "neither");
	}
	want = ternary_77577;
	// if(expectDis)
	if (expectDis != 0.0f)
	{
		// want = "disarmed";
		want = QSTR(72801, "disarmed");
	}
	// string got = sprintf("%s, parried %g, strikes disarmed %g, %g clatter", disarmed ? "disarmed" : "armed", parried,
	if (disarmed != 0.0f)
	{
		ternary_77579 = QSTR(72801, "disarmed");
	}
	else
	{
		ternary_77579 = QSTR(57471, "armed");
		// vr_ag_strike_dis - d0, vr_ag_feedbacks - fb);
	}
	got = QBUILTINI(qb::sprintf, QSTR(73058, "%s, parried %g, strikes disarmed %g, %g clatter"), ternary_77579, parried, G->vr_ag_strike_dis - d0, G->vr_ag_feedbacks - fb);
	// VR_AGT_Check(sprintf("strike %s: %s%s; expected %s (%s)", VR_AGST_Name(c), got, extra, want, vr_ag_strike_why), ok);
	I(OFS_RETURN) = qc::VR_AGST_Name(c);
	qc::VR_AGT_Check(QI(QBUILTINF(qb::sprintf, QSTR(73059, "strike %s: %s%s; expected %s (%s)"), F(OFS_RETURN), got, extra, want, G->vr_ag_strike_why)), ok);
	// };
	QCPP_LEAVE(); return;
}

// vr_armedgrunt_strike_test.qc:309
void VR_AGST_Frame ()
{
	QCPP_ENTERF(21016, 4);
	float beat, scaled, t0;
	int p, g_, ternary, ternary_77504, t1;
	// entity p = vr_agt_player;
	p = G->vr_agt_player;
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt;
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// if(vr_agst_case == 0)
		if (G->vr_agst_case == 0.0f)
		{
			// vr_agst_keep_beat = cvar_hget(cvarh_vr_agrunt_strike_beat);
			G->vr_agst_keep_beat = qbi::cvar_hget(G->cvarh_vr_agrunt_strike_beat);
			// vr_agst_keep_parry = cvar_hget(cvarh_vr_agrunt_parry);
			G->vr_agst_keep_parry = qbi::cvar_hget(G->cvarh_vr_agrunt_parry);
			// vr_agst_keep_scale = cvar_hget(cvarh_vr_timescale);
			G->vr_agst_keep_scale = qbi::cvar_hget(G->cvarh_vr_timescale);
			// vr_agst_keep_armor = cvar_hget(cvarh_vr_agarmor_rule);
			G->vr_agst_keep_armor = qbi::cvar_hget(G->cvarh_vr_agarmor_rule);
			// cvar_set("vr_agrunt_parry", "1");
			QBUILTIN(qb::cvar_set, QSTR(51302, "vr_agrunt_parry"), QSTR(54853, "1"));
			// cvar_set("vr_agarmor_rule", "0");
			QBUILTIN(qb::cvar_set, QSTR(51196, "vr_agarmor_rule"), QSTR(53525, "0"));
			// p.flags = p.flags | FL_NOTARGET;
			QSETF(p, fld::flags, 720210, (float)((int)E(p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		}
		// if(vr_agst_case >= VR_AGST_CASES)
		if (G->vr_agst_case >= G->VR_GRAB_AMMO_POUCH_)
		{
			// VR_AGST_End();
			qc::VR_AGST_End();
			// return;
			QCPP_LEAVE(); return;
		}
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear();
		// VR_AGPT_EmptyHand(p);
		qc::VR_AGPT_EmptyHand(p);
		// cvar_set("vr_timescale", vr_agst_case == 14 ? "0.3" : "1");
		if (G->vr_agst_case == 14.0f)
		{
			ternary = QSTR(73060, "0.3");
		}
		else
		{
			ternary = QSTR(54853, "1");
		}
		QBUILTIN(qb::cvar_set, QSTR(53366, "vr_timescale"), ternary);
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
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(73049, "tune vr_agrunt_strike_beat %g\n"), beat));
		// vr_agt_grunt = VR_AGT_Spawn(WID_SHOTGUN, 60);
		G->vr_agt_grunt = qc::VR_AGT_Spawn(4.0f, 60.0f);
		// vr_agst_until = time + 5;
		G->vr_agst_until = G->time + 5.0f;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// float scaled = vr_agst_case == 14 ? vr_hand_time_scale > 0 && vr_hand_time_scale <= 0.31 : vr_hand_time_scale >= 0.99 || vr_hand_time_scale <= 0;
		if (G->vr_agst_case == 14.0f)
		{
			ternary_77504 = QI((G->vr_hand_time_scale > 0.0f) && (G->vr_hand_time_scale <= 0.310000002f));
		}
		else
		{
			ternary_77504 = QI((G->vr_hand_time_scale >= 0.99000001f) || (G->vr_hand_time_scale <= 0.0f));
		}
		scaled = QF(ternary_77504);
		// if(!(g.takedamage && g.vr_ag_prop && g.vr_ag_prop.vr_ag_was_n >= 1 && scaled))
		t0 = E(g_)->takedamage;
		t1 = E(g_)->vr_ag_prop;
		t0 = t0 && QF(t1);
		if (QI(t0))
		{
			t1 = QI(E(E(g_)->vr_ag_prop)->vr_ag_was_n >= 1.0f);
		}
		if (!((t0 && QF(t1)) && scaled))
		{
			// if(time > vr_agst_until)
			if (G->time > G->vr_agst_until)
			{
				// VR_AGT_Check(sprintf("strike %s: timed out (takedamage %g, weapon %g, hand time scale %g)", VR_AGST_Name(vr_agst_case),
				I(OFS_RETURN) = qc::VR_AGST_Name(G->vr_agst_case);
				// g.takedamage, g.vr_ag_prop != world, vr_hand_time_scale), FALSE);
				F(OFS_PARM0) = QBUILTINF(qb::sprintf, QSTR(73061, "strike %s: timed out (takedamage %g, weapon %g, hand time sc..."), F(OFS_RETURN), E(g_)->takedamage, float(E(g_)->vr_ag_prop != G->world), G->vr_hand_time_scale);
				F(OFS_PARM1) = G->cVR_OffHand;
				QCPP_CALL(720286, 2, qct::VR_AGT_Check);
				// vr_agt_step = 2;
				G->vr_agt_step = 2.0f;
			}
			// return;
			QCPP_LEAVE(); return;
		}
		// VR_AGST_Strike(g, vr_agst_case);
		qc::VR_AGST_Strike(g_, G->vr_agst_case);
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// VR_AGT_Remove(g);
	qc::VR_AGT_Remove(g_);
	// vr_agt_grunt = world;
	G->vr_agt_grunt = G->world;
	// vr_agst_case = vr_agst_case + 1;
	G->vr_agst_case = G->vr_agst_case + 1.0f;
	// vr_agt_step = 0;
	G->vr_agt_step = 0.0f;
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AGST_Name ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_AGST_Name (F(OFS_PARM0));
}
void VR_AGST_Hold ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGST_Hold (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_AGST_Melee ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AGST_Melee (I(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2));
}
void VR_AGST_End ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGST_End ();
	QCPP_DONEG();
}
void VR_AGST_Strike ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGST_Strike (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_AGST_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGST_Frame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
