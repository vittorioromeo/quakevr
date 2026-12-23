// vr_stalepose_test.cpp -- the game code of QuakeC's vr_stalepose_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_armedgrunt_pose.h"
#include "decls/weapons.h"
#include "gview/vr_stalepose_test.h"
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
constexpr int flags = 76;
constexpr int enemy = 75;
constexpr int vr_ag_act_kind = 4038;
constexpr int vr_ag_act_hand = 903;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_SPT_Name = 21268;
constexpr int VR_SPT_Blow = 21269;
constexpr int VR_SPT_Zone = 21270;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm guard {61308}; // "guard"
constexpr game::StrImm its_back {73904}; // "its back"
constexpr game::StrImm its_hand {73902}; // "its hand"
constexpr game::StrImm its_head_from_above {73905}; // "its head (from above)"
constexpr game::StrImm its_upper_arm_from_its_right {73903}; // "its upper arm (from its right)"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm s_2f_s_in_its_drawn {73911}; // "%s: %.2f s in, its drawn grip %v, the server's weapon %v ..."
constexpr game::StrImm s_a_blow_at_its_drawn {73913}; // "%s: a blow at its drawn grip disarms it"
constexpr game::StrImm s_a_blow_at_the_server {73912}; // "%s: a blow at the server's weapon place (%.1f from the dr..."
constexpr game::StrImm s_a_shot_across_its_drawn {73901}; // "%s: a shot across its drawn forearm hits (t %.2f) %.1f un..."
constexpr game::StrImm s_a_shot_at_s_hits {73897}; // "%s: a shot at %s hits (t %.2f) %.1f from it, zone %g (wan..."
constexpr game::StrImm s_its_drawn_forearm_g_units {73915}; // "%s: its drawn forearm %g units from its frame's in its gu..."
constexpr game::StrImm s_its_drawn_grip_g_units {73914}; // "%s: its drawn grip %g units from the server's weapon plac..."
constexpr game::StrImm s_its_forearm_drawn_v_and {73899}; // "%s: its forearm drawn (%v) and in its frame (%v), %.1f apart"
constexpr game::StrImm s_its_frame_s_forearm_1f {73906}; // "%s: its frame's forearm %.1f from the drawn one (under %g..."
constexpr game::StrImm stalepose_s_guard_timed_out_its {73908}; // "stalepose %s guard: timed out (its drawn forearm never st..."
constexpr game::StrImm stalepose_s_s {73898}; // "stalepose %s %s"
constexpr game::StrImm stalepose_s_swing {73910}; // "stalepose %s swing"
constexpr game::StrImm stalepose_s_swing_timed_out_its {73909}; // "stalepose %s swing: timed out (its sword never drawn)"
constexpr game::StrImm swing {54501}; // "swing"
constexpr game::StrImm vr_agrunt_disarm {51261}; // "vr_agrunt_disarm"
constexpr game::StrImm vr_agrunt_freeze {51281}; // "vr_agrunt_freeze"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm vr_agrunt_test_kind {51443}; // "vr_agrunt_test_kind"
constexpr game::StrImm want_g_an_arm_hit_1f {73900}; // " (want %g: an arm hit), %.1f from its standing forearm (w..."
} // namespace qstr
using game::FnFrame;
namespace bi = game::bi;
using game::Ent;
using game::Str;
} // namespace

namespace qc
{

// vr_stalepose_test.qc:33
Str VR_SPT_Name (float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SPT_Name);
	// VR_AM_Row(k);
	qc::VR_AM_Row (k);
	// return vr_am_name;
	return G->vr_am_name;
}

// vr_stalepose_test.qc:40
float VR_SPT_Blow (Ent g_, glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SPT_Blow);
	int pl, p;
	// entity pl = vr_agt_player;
	pl = G->vr_agt_player.ofs ();
	// entity p = g.vr_ag_prop;
	p = E (g_)->vr_ag_prop.ofs ();
	// VR_Hit_Begin(QVR_HITKIND_MELEE, cVR_MainHand, '0 0 0', '0 0 0');
	qc::VR_Hit_Begin (G->TRUE_, G->TRUE_, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// hit_blast = 0;
	G->hit_blast = 0.0f;
	// VR_Hit_SetZone(g, 0, at);
	qc::VR_Hit_SetZone (g_, 0.0f, at);
	// VR_AG_Hit(g, pl, pl, 1000);
	qc::VR_AG_Hit (g_, Ent (pl), Ent (pl), 1000.0f);
	// VR_Hit_End();
	qc::VR_Hit_End ();
	// return g.vr_ag_prop == p && p != world;
	return (E (g_)->vr_ag_prop.ofs () == p) && (p != G->world.ofs ());
}

// vr_stalepose_test.qc:56
void VR_SPT_Zone (Ent g_, Str wn, Str what, glm::vec3 p, glm::vec3 from, float want, float near_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SPT_Zone);
	float t2 = F (87718); // (read before written on a path: the VM's slot)
	float t, ternary, region, ternary_77522, ternary_77523, t0, t1;
	glm::vec3 a, b, at, v0;
	// vector a = p + from * 40;
	a = p + (from * 40.0f);
	// vector b = p - from * 8;
	b = p - (from * 8.0f);
	// float t = (p != '0 0 0') ? hitmodel_segment(g, a, b, 0, 0) : -1;
	if (qvne (p, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		t0 = bi::hitmodel_segment (g_, a, b, 0.0f, 0.0f);
		ternary = t0;
	}
	else
	{
		ternary = -1.0f;
	}
	t = ternary;
	// vector at = a + (b - a) * max(0, t);
	v0 = b - a;
	v0 = v0 * qbi::max_ (0.0f, t);
	at = a + v0;
	// float region = t >= 0 ? PositionalRegion(g, at, b - a) : -1;
	if (t >= 0.0f)
	{
		t0 = qc::PositionalRegion (g_, at, b - a);
		ternary_77522 = t0;
	}
	else
	{
		ternary_77522 = -1.0f;
	}
	region = ternary_77522;
	// vlen(at - p), region, want, t >= 0 ? hitmodel_part(g, at) : -1), t >= 0 && vlen(at - p) < near && region == want);
	t1 = qbi::vlen (at - p);
	if (t >= 0.0f)
	{
		t0 = bi::hitmodel_part (g_, at);
		ternary_77523 = t0;
	}
	else
	{
		ternary_77523 = -1.0f;
	}
	bi::sprintf (qstr::s_a_shot_at_s_hits, wn, what, t, t1, region, want, ternary_77523);
	t0 = t >= 0.0f;
	t1 = F (OFS_RETURN);
	if (QI (t0))
	{
		t2 = qbi::vlen (at - p) < near_;
	}
	t0 = t0 && t2;
	qc::VR_AGT_Check (Str (QI (t1)), float (t0 && (region == want)));
	// };
}

// vr_stalepose_test.qc:69
float VR_SPT_Arm (Ent g_, Str what)
{
	QCPP_ENTERF (21271);
	float t, region, ternary, zoned, t0, t1;
	int wn, want;
	glm::vec3 f, m, fw, a, b, at, rst, ternary_77528, up, lf, v0;
	bool t7;
	// string wn = sprintf("stalepose %s %s", VR_SPT_Name(vr_spt_k), what);
	I (OFS_RETURN) = qc::VR_SPT_Name (G->vr_spt_k).id ();
	wn = bi::sprintf (qstr::stalepose_s_s, F (OFS_RETURN), what).id ();
	// vector f = weapondrawnpose(g, 0, 37);
	f = bi::weapondrawnpose (g_, 0.0f, 37.0f);
	// vector m = weapondrawnpose(g, 0, 38);
	m = bi::weapondrawnpose (g_, 0.0f, 38.0f);
	// vector fw = vr_agt_player.origin - g.origin;
	fw = E (G->vr_agt_player)->origin - E (g_)->origin;
	// fw_z = 0;
	fw.z = 0.0f;
	// fw = normalize(fw);
	fw = qbi::normalize (fw);
	// VR_AGT_Check(sprintf("%s: its forearm drawn (%v) and in its frame (%v), %.1f apart", wn, f, m, vlen(f - m)),
	F (OFS_RETURN) = qbi::vlen (f - m);
	bi::sprintf (qstr::s_its_forearm_drawn_v_and, wn, f, m, F (OFS_RETURN));
	// f != '0 0 0' && m != '0 0 0');
	t1 = F (OFS_RETURN);
	t7 = qvne (m, glm::vec3 (0.0f, 0.0f, 0.0f));
	qc::VR_AGT_Check (Str (QI (t1)), float (qvne (f, glm::vec3 (0.0f, 0.0f, 0.0f)) && t7));
	// (testbisect, 2026-11-30: the shot goes square across the drawn forearm (its hand 41 to its elbow 58), from in front
	// and, if that misses, from above. Straight along fw through the middle of its vertices it could slip past a forearm
	// pointing half at you: the knight's swing on his promoted sword grip (retarget2) and arm tunables (armseams2's
	// "tunables: promote his values") missed from in front, 7 behind its middle, but hit 3 from it from above and from
	// either side: the hit model has that forearm, the shot's line missed it.)
	{
		const glm::vec3 hand = bi::weapondrawnpose (g_, 0.0f, 41.0f);
		const glm::vec3 elbow = bi::weapondrawnpose (g_, 0.0f, 58.0f);
		const glm::vec3 axis = qvne (elbow, glm::vec3 (0.0f, 0.0f, 0.0f)) ? qbi::normalize (hand - elbow)
		                                                                  : glm::vec3 (0.0f, 0.0f, 0.0f);
		const glm::vec3 ups (0.0f, 0.0f, 1.0f);
		const glm::vec3 from[2] = {fw - axis * qdot (axis, fw), ups - axis * qdot (axis, ups)};
		for (const glm::vec3& d0 : from)
		{
			const glm::vec3 d = qbi::vlen (d0) > 0.1f ? qbi::normalize (d0) : fw;
			a = f + (d * 40.0f);
			b = f - (d * 8.0f);
			t = bi::hitmodel_segment (g_, a, b, 0.0f, 0.0f);
			if (t >= 0.0f)
			{
				break;
			}
		}
	}
	// vector at = a + (b - a) * max(0, t);
	v0 = b - a;
	v0 = v0 * qbi::max_ (0.0f, t);
	at = a + v0;
	// float region = t >= 0 ? PositionalRegion(g, at, b - a) : -1;
	if (t >= 0.0f)
	{
		t0 = qc::PositionalRegion (g_, at, b - a);
		ternary = t0;
	}
	else
	{
		ternary = -1.0f;
	}
	region = ternary;
	// float zoned = TRUE;
	zoned = G->TRUE_;
	// string want = "";
	want = qstr::empty.id ();
	// if(what == "guard")
	if (QCPP_SEQ (what, qstr::guard))
	{
		// vector rst = (t >= 0) ? hitmodel_rest(g, at) : '0 0 0';
		if (t >= 0.0f)
		{
			v0 = bi::hitmodel_rest (g_, at);
			ternary_77528 = v0;
		}
		else
		{
			ternary_77528 = glm::vec3 (0.0f, 0.0f, 0.0f);
		}
		rst = ternary_77528;
		// zoned = (region == VR_REGION_ARM && vlen(rst - m) < 6);
		zoned = region == 2.0f && qbi::vlen (rst - m) < 6.0f;
		// vlen(rst - m));
		F (OFS_RETURN) = qbi::vlen (rst - m);
		want = bi::sprintf (qstr::want_g_an_arm_hit_1f, 2.0f, F (OFS_RETURN)).id ();
	}
	// vlen(at - f), region, want), t >= 0 && vlen(at - f) < 10 && zoned);
	F (OFS_RETURN) = qbi::vlen (at - f);
	bi::sprintf (qstr::s_a_shot_across_its_drawn, wn, t, F (OFS_RETURN), region, want);
	t0 = t >= 0.0f;
	t1 = F (OFS_RETURN);
	if (QI (t0))
	{
		t7 = qbi::vlen (at - f) < 10.0f;
	}
	qc::VR_AGT_Check (Str (QI (t1)), float ((t0 && t7) && zoned));
	// if(what == "guard")
	if (QCPP_SEQ (what, qstr::guard))
	{
		// vector up = weapondrawnpose(g, 0, 42);
		up = bi::weapondrawnpose (g_, 0.0f, 42.0f);
		// vector lf = '0 0 0'; // (its left: it faces you)
		lf = glm::vec3 (0.0f, 0.0f, 0.0f);
		// lf_x = -fw_y;
		lf.x = 0.0f - fw.y;
		// lf_y = fw_x;
		lf.y = fw.x;
		// PositionalHead(g);
		qc::PositionalHead (g_);
		// VR_SPT_Zone(g, wn, "its hand", weapondrawnpose(g, 0, 41), fw, VR_REGION_ARM, 10);
		qc::VR_SPT_Zone (g_, Str (wn), qstr::its_hand, bi::weapondrawnpose (g_, 0.0f, 41.0f), fw, 2.0f, 10.0f);
		// VR_SPT_Zone(g, wn, "its upper arm (from its right)", (up + f) * 0.5, -lf, VR_REGION_ARM, 10);
		qc::VR_SPT_Zone (g_,
		                 Str (wn),
		                 qstr::its_upper_arm_from_its_right,
		                 (up + f) * 0.5f,
		                 glm::vec3 (0.0f, 0.0f, 0.0f) - lf,
		                 2.0f,
		                 10.0f);
		// VR_SPT_Zone(g, wn, "its back", g.origin + '0 0 12', -fw, VR_REGION_BODY, 30);
		qc::VR_SPT_Zone (g_,
		                 Str (wn),
		                 qstr::its_back,
		                 E (g_)->origin + glm::vec3 (0.0f, 0.0f, 12.0f),
		                 glm::vec3 (0.0f, 0.0f, 0.0f) - fw,
		                 0.0f,
		                 30.0f);
		// VR_SPT_Zone(g, wn, "its head (from above)", VR_HeadCentre(g), '0 0 1', VR_REGION_HEAD, 10);
		QSETV (OFS_RETURN, qc::VR_HeadCentre (g_));
		qc::VR_SPT_Zone (g_, Str (wn), qstr::its_head_from_above, QV (OFS_RETURN), glm::vec3 (0.0f, 0.0f, 1.0f), 1.0f, 10.0f);
	}
	// if(vlen(f - m) < VR_SPT_ARM_APART)
	if (qbi::vlen (f - m) < G->QVR_HS_RIGHT_UPPER_HOLSTER_)
	{
		// vlen(f - m), VR_SPT_ARM_APART));
		F (OFS_RETURN) = qbi::vlen (f - m);
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (qstr::s_its_frame_s_forearm_1f, wn, F (OFS_RETURN), G->QVR_HS_RIGHT_UPPER_HOLSTER_).bits ())));
		// return FALSE;
		return QRET (0.0f);
	}
	// (testbisect, 2026-11-30: 6 units up to the frame's forearm's middle from in front, from above and from either side:
	// one of them misses. A hit model that had the frame's forearm would meet it from every side. From in front alone
	// the drawn body can stand in the way: the enforcer's guard on his promoted arm tunables (armseams2's "tunables:
	// promote his values": vr_agarms_relax 1.15, vr_agarms_stretch_base 0.15, vr_agarms_soft 0.15) draws a surface 7 in
	// front of it, its back met first from 6 (t 0, a start inside), while the shot from its right misses.)
	{
		const glm::vec3 lf2 (0.0f - fw.y, fw.x, 0.0f);
		const glm::vec3 sides[4] = {fw, glm::vec3 (0.0f, 0.0f, 1.0f), lf2, glm::vec3 (0.0f, 0.0f, 0.0f) - lf2};
		float ts[4];
		bool missed = false;
		for (int k = 0; k < 4; k++)
		{
			ts[k] = bi::hitmodel_segment (g_, m + (sides[k] * 6.0f), m, 0.0f, 0.0f);
			missed = missed || ts[k] == -1.0f;
		}
		bi::sprintf (Str (PR_SetEngineString (
		                 "%s: a shot up to its frame's forearm alone misses from a side (t in front %.2f, above %.2f, left %.2f, right %.2f)")),
		             wn,
		             ts[0],
		             ts[1],
		             ts[2],
		             ts[3]);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (missed));
	}
	// return TRUE;
	return QRET (G->TRUE_);
}

// vr_stalepose_test.qc:131
void VR_SPT_Frame ()
{
	QCPP_ENTERF (21272);
	float t, ternary, gap, line, ternary_77514, t0;
	int pl, g_, p, was, wn, t1;
	glm::vec3 f, dg, v0;
	// entity pl = vr_agt_player;
	pl = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// float t = time - vr_spt_t0;
	t = G->time - G->vr_spt_t0;
	// pl.flags = pl.flags | FL_GODMODE | FL_NOTARGET;
	t1 = QCPP_ADDRESS (pl, fld::flags, 744106);
	QCPP_STOREP (t1,
	             QI ((float)((int)(float)((int)E (pl)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) |
	                         (int)G->VR_HANDGUARD_MAIN_)));
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// vr_spt_disarm = cvar_hget(cvarh_vr_agrunt_disarm);
		G->vr_spt_disarm = qbi::cvar_hget (G->cvarh_vr_agrunt_disarm);
		// vr_spt_kind = cvar_hget(cvarh_vr_agrunt_test_kind);
		G->vr_spt_kind = qbi::cvar_hget (G->cvarh_vr_agrunt_test_kind);
		// cvar_set("vr_agrunt_disarm", "1");
		bi::cvar_set (qstr::vr_agrunt_disarm, qstr::n1);
		// vr_spt_k = 0;
		// (vr_agrunt_test_kind asked for a kind past the ones this test goes through: that one alone)
		G->vr_spt_k = G->vr_spt_kind > 3.0f ? G->vr_spt_kind : 0.0f;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// cvar_set("vr_agrunt_test_kind", ftos(vr_spt_k));
		bi::cvar_set (qstr::vr_agrunt_test_kind, Str (QI (bi::ftos (G->vr_spt_k).bits ())));
		// cvar_set("vr_agrunt_freeze", "1");
		bi::cvar_set (qstr::vr_agrunt_freeze, qstr::n1);
		// vr_agk_test_hold = VR_AGK_AIM + 1;
		G->vr_agk_test_hold = 2.0f;
		// vr_agt_grunt = g = VR_AGT_Spawn(-1, 60);
		I (OFS_RETURN) = qc::VR_AGT_Spawn (-1.0f, 60.0f).ofs ();
		g_ = I (OFS_RETURN);
		G->vr_agt_grunt = game::Ent (I (OFS_RETURN));
		// vr_spt_still = 0;
		G->vr_spt_still = 0.0f;
		// vr_spt_last = '0 0 0';
		G->vr_spt_last = glm::vec3 (0.0f, 0.0f, 0.0f);
		// vr_spt_t0 = time;
		G->vr_spt_t0 = G->time;
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// vector f = weapondrawnpose(g, 0, 37);
		f = bi::weapondrawnpose (Ent (g_), 0.0f, 37.0f);
		// vr_spt_still = (f != '0 0 0' && vlen(f - vr_spt_last) < 0.25) ? vr_spt_still + 1 : 0; // (its guard's breath)
		t0 = qvne (f, glm::vec3 (0.0f, 0.0f, 0.0f));
		if (QI (t0))
		{
			t1 = QI (qbi::vlen (f - G->vr_spt_last) < 0.25f);
		}
		if (t0 && QF (t1))
		{
			ternary = G->vr_spt_still + 1.0f;
		}
		else
		{
			ternary = 0.0f;
		}
		G->vr_spt_still = ternary;
		// vr_spt_last = f;
		G->vr_spt_last = f;
		// vr_spt_armdone = FALSE;
		G->vr_spt_armdone = G->cVR_OffHand;
		// if(vr_spt_still < 10)
		if (G->vr_spt_still < 10.0f)
		{
			// if(t > 10)
			if (t > 10.0f)
			{
				// VR_AGT_Check(sprintf("stalepose %s guard: timed out (its drawn forearm never still)", VR_SPT_Name(vr_spt_k)),
				I (OFS_RETURN) = qc::VR_SPT_Name (G->vr_spt_k).id ();
				// FALSE);
				F (OFS_PARM0) = bi::sprintf (qstr::stalepose_s_guard_timed_out_its, F (OFS_RETURN)).bits ();
				F (OFS_PARM1) = G->cVR_OffHand;
				QCPP_CALL (744174, 2, qct::VR_AGT_Check);
				// vr_spt_still = 10; // (the next part)
				G->vr_spt_still = 10.0f;
				// else
				goto s744183;
			}
			// return;
			QCPP_LEAVE ();
			return;
		}
		// vr_spt_armdone = VR_SPT_Arm(g, "guard");
		G->vr_spt_armdone = qc::VR_SPT_Arm (Ent (g_), qstr::guard);
		// cvar_set("vr_agrunt_freeze", "0");
	s744183:
		bi::cvar_set (qstr::vr_agrunt_freeze, qstr::n0);
		// vr_agk_test_hold = 0;
		G->vr_agk_test_hold = 0.0f;
		// VR_AGT_Remove(g);
		qc::VR_AGT_Remove (Ent (g_));
		// vr_agt_grunt = g = VR_AGT_Spawn(WID_SWORD, 60);
		I (OFS_RETURN) = qc::VR_AGT_Spawn (13.0f, 60.0f).ofs ();
		g_ = I (OFS_RETURN);
		G->vr_agt_grunt = game::Ent (I (OFS_RETURN));
		// vr_spt_done = FALSE;
		G->vr_spt_done = G->cVR_OffHand;
		// vr_spt_gap = 0;
		G->vr_spt_gap = 0.0f;
		// vr_spt_swing = 0;
		G->vr_spt_swing = 0.0f;
		// vr_spt_t0 = time;
		G->vr_spt_t0 = G->time;
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// entity p = g.vr_ag_prop;
	p = E (g_)->vr_ag_prop.ofs ();
	// if(vr_agt_step == 3)
	if (G->vr_agt_step == 3.0f)
	{
		// if(!(g.takedamage && p && p.vr_ag_was_n >= 1 && weapondrawnpose(p, 0, 31) != '0 0 0'))
		t0 = E (g_)->takedamage;
		t1 = QI (t0 != 0.0f);
		t0 = t0 && QF (p);
		if (QI (t0))
		{
			t1 = QI (E (p)->vr_ag_was_n >= 1.0f);
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI (qvne (bi::weapondrawnpose (Ent (p), 0.0f, 31.0f), glm::vec3 (0.0f, 0.0f, 0.0f)));
		}
		if (!(t0 && QF (t1)))
		{
			// if(t > 10)
			if (t > 10.0f)
			{
				// VR_AGT_Check(sprintf("stalepose %s swing: timed out (its sword never drawn)", VR_SPT_Name(vr_spt_k)), FALSE);
				I (OFS_RETURN) = qc::VR_SPT_Name (G->vr_spt_k).id ();
				F (OFS_PARM0) = bi::sprintf (qstr::stalepose_s_swing_timed_out_its, F (OFS_RETURN)).bits ();
				F (OFS_PARM1) = G->cVR_OffHand;
				QCPP_CALL (744227, 2, qct::VR_AGT_Check);
				// vr_agt_step = 5;
				G->vr_agt_step = 5.0f;
			}
			// return;
			QCPP_LEAVE ();
			return;
		}
		// VR_AGST_Hold(g, 0);
		qc::VR_AGST_Hold (Ent (g_), 0.0f);
		// entity was = self;
		was = G->self.ofs ();
		// self = g;
		G->self = game::Ent (g_);
		// g.enemy = pl;
		QSETI (g_, fld::enemy, 744235, pl);
		// VR_AGP_Begin(VR_AGP_SWING);
		qc::VR_AGP_Begin (G->VR_ATT_DAGGER_);
		// g.vr_ag_act_kind = vr_spt_swing; // (each kind in turn until the test's gaps are met: not its random pick)
		QSETF (g_, fld::vr_ag_act_kind, 744239, G->vr_spt_swing);
		// g.vr_ag_act_hand = 0;
		QSETF (g_, fld::vr_ag_act_hand, 744241, 0.0f);
		// self = was;
		G->self = game::Ent (was);
		// vr_spt_t0 = time;
		G->vr_spt_t0 = G->time;
		// vr_agt_step = 4;
		G->vr_agt_step = 4.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(vr_agt_step == 4)
	if (G->vr_agt_step == 4.0f)
	{
		// string wn = sprintf("stalepose %s swing", VR_SPT_Name(vr_spt_k));
		I (OFS_RETURN) = qc::VR_SPT_Name (G->vr_spt_k).id ();
		wn = bi::sprintf (qstr::stalepose_s_swing, F (OFS_RETURN)).id ();
		// if(!vr_spt_armdone && vlen(weapondrawnpose(g, 0, 37) - weapondrawnpose(g, 0, 38)) >= VR_SPT_ARM_APART)
		t0 = !G->vr_spt_armdone;
		if (QI (t0))
		{
			v0 = bi::weapondrawnpose (Ent (g_), 0.0f, 37.0f);
			F (OFS_RETURN) = qbi::vlen (v0 - bi::weapondrawnpose (Ent (g_), 0.0f, 38.0f));
			t1 = QI (F (OFS_RETURN) >= G->QVR_HS_RIGHT_UPPER_HOLSTER_);
		}
		if (t0 && QF (t1))
		{
			// vr_spt_armdone = VR_SPT_Arm(g, "swing"); // (its guard's arm too near its frame's: the swing's)
			G->vr_spt_armdone = qc::VR_SPT_Arm (Ent (g_), qstr::swing);
		}
		// if(!vr_spt_done && p)
		if ((!G->vr_spt_done) && QF (p))
		{
			// VR_AG_DrawnFrame(p);
			qc::VR_AG_DrawnFrame (Ent (p));
			// vector dg = vr_ag_df_o;
			dg = G->vr_ag_df_o;
			// float gap = vlen(p.origin - dg);
			gap = qbi::vlen (E (p)->origin - dg);
			// vr_spt_gap = max(vr_spt_gap, gap);
			G->vr_spt_gap = qbi::max_ (G->vr_spt_gap, gap);
			// float line = VR_AG_HandLineDist(g, p, p.origin);
			line = qc::VR_AG_HandLineDist (Ent (g_), Ent (p), E (p)->origin);
			// if(gap >= VR_SPT_GRIP_APART && line >= 10)
			if ((gap >= G->IID_EMPATHY_SHIELDS_) && (line >= 10.0f))
			{
				// vr_spt_done = TRUE;
				G->vr_spt_done = G->TRUE_;
				// "drawn forearm line)", wn, t, dg, p.origin, gap, line));
				qc::VR_AGT_Print (
				    Str (QI (bi::sprintf (qstr::s_2f_s_in_its_drawn, wn, t, dg, E (p)->origin, gap, line).bits ())));
				// gap), VR_SPT_Blow(g, p.origin));
				bi::sprintf (qstr::s_a_blow_at_the_server, wn, gap);
				t0 = F (OFS_RETURN);
				F (OFS_RETURN) = qc::VR_SPT_Blow (Ent (g_), E (p)->origin);
				qc::VR_AGT_Check (Str (QI (t0)), F (OFS_RETURN));
				// VR_AG_DrawnFrame(p);
				qc::VR_AG_DrawnFrame (Ent (p));
				// VR_AGT_Check(sprintf("%s: a blow at its drawn grip disarms it", wn), !VR_SPT_Blow(g, vr_ag_df_o));
				bi::sprintf (qstr::s_a_blow_at_its_drawn, wn);
				t0 = F (OFS_RETURN);
				t1 = QI (!qc::VR_SPT_Blow (Ent (g_), G->vr_ag_df_o));
				qc::VR_AGT_Check (Str (QI (t0)), QF (t1));
			}
			// if((!vr_spt_done || !vr_spt_armdone) && t < VR_AGP_Length(g) + 0.05)
		}
		t1 = QI (!G->vr_spt_armdone);
		t0 = (!G->vr_spt_done) || QF (t1);
		if (QI (t0))
		{
			t1 = QI (qc::VR_AGP_Length (Ent (g_)) + 0.0500000007f);
			t1 = QI (t < QF (t1));
		}
		if (t0 && QF (t1))
		{
			// return; // (its swing's whole length: wind-up, strike, recovery)
			QCPP_LEAVE ();
			return;
		}
		// if((!vr_spt_done || !vr_spt_armdone) && vr_spt_swing < 3 && g.vr_ag_prop)
		t0 = (!G->vr_spt_done) || (!G->vr_spt_armdone);
		t0 = t0 && (G->vr_spt_swing < 3.0f);
		if (t0 && E (g_)->vr_ag_prop.bits ())
		{
			// vr_spt_swing = vr_spt_swing + 1; // (its next kind of swing: overhead, its other, horizontal, its other)
			G->vr_spt_swing = G->vr_spt_swing + 1.0f;
			// vr_spt_t0 = time;
			G->vr_spt_t0 = G->time;
			// vr_agt_step = 3;
			G->vr_agt_step = 3.0f;
			// return;
			QCPP_LEAVE ();
			return;
		}
		// if(!vr_spt_done)
		if (!QI (G->vr_spt_done))
		{
			// VR_SPT_GRIP_APART, vr_spt_gap, vr_spt_swing + 1), FALSE);
			F (OFS_PARM0) = bi::sprintf (qstr::s_its_drawn_grip_g_units,
			                             wn,
			                             G->IID_EMPATHY_SHIELDS_,
			                             G->vr_spt_gap,
			                             G->vr_spt_swing + 1.0f)
			                    .bits ();
			F (OFS_PARM1) = G->cVR_OffHand;
			QCPP_CALL (744366, 2, qct::VR_AGT_Check);
		}
		// if(!vr_spt_armdone)
		if (!QI (G->vr_spt_armdone))
		{
			// VR_SPT_ARM_APART), FALSE);
			F (OFS_PARM0) = bi::sprintf (qstr::s_its_drawn_forearm_g_units, wn, G->QVR_HS_RIGHT_UPPER_HOLSTER_).bits ();
			F (OFS_PARM1) = G->cVR_OffHand;
			QCPP_CALL (744374, 2, qct::VR_AGT_Check);
		}
		// vr_agt_step = 5;
		G->vr_agt_step = 5.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(vr_agt_step == 5)
	if (G->vr_agt_step == 5.0f)
	{
		// VR_AGT_Remove(g);
		qc::VR_AGT_Remove (Ent (g_));
		// vr_agt_grunt = world;
		G->vr_agt_grunt = G->world;
		// vr_spt_k = vr_spt_k + 1;
		G->vr_spt_k = G->vr_spt_k + 1.0f;
		// vr_agt_step = vr_spt_k < VR_AM_COUNT ? 1 : 6;
		if (G->vr_spt_k < G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			ternary_77514 = 1.0f;
		}
		else
		{
			ternary_77514 = 6.0f;
		}
		G->vr_agt_step = ternary_77514;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// cvar_set("vr_agrunt_disarm", ftos(vr_spt_disarm));
	bi::cvar_set (qstr::vr_agrunt_disarm, Str (QI (bi::ftos (G->vr_spt_disarm).bits ())));
	// cvar_set("vr_agrunt_test_kind", ftos(vr_spt_kind));
	bi::cvar_set (qstr::vr_agrunt_test_kind, Str (QI (bi::ftos (G->vr_spt_kind).bits ())));
	// pl.flags = pl.flags - (pl.flags & (FL_GODMODE | FL_NOTARGET));
	t0 = E (pl)->flags - (float)((int)E (pl)->flags & (int)192.0f);
	QSETF (pl, fld::flags, 744404, t0);
	// vr_agt_step = 0;
	G->vr_agt_step = 0.0f;
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
	QCPP_LEAVE ();
	return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_SPT_Name ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_SPT_Name (F (OFS_PARM0)).id ();
}
void VR_SPT_Blow ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_SPT_Blow (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
}
void VR_SPT_Zone ()
{
	float* const qg = qcvm->globals;
	qc::VR_SPT_Zone (Ent (I (OFS_PARM0)),
	                 Str (I (OFS_PARM1)),
	                 Str (I (OFS_PARM2)),
	                 QV (OFS_PARM3),
	                 QV (OFS_PARM4),
	                 F (OFS_PARM5),
	                 F (OFS_PARM6));
	QCPP_DONEG ();
}
void VR_SPT_Arm ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_SPT_Arm (Ent (I (OFS_PARM0)), Str (I (OFS_PARM1)));
}
void VR_SPT_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_SPT_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
