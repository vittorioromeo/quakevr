// vr_disarmhull_test.cpp -- the game code of QuakeC's vr_disarmhull_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_util.h"
#include "gview/vr_disarmhull_test.h"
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
constexpr int classname = 28;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_DHT_Wid = 21273;
constexpr int VR_DHT_WName = 21274;
constexpr int VR_DHT_Shot = 21275;
constexpr int VR_DHT_Blow = 21276;
constexpr int VR_DHT_Measure = 21278;
constexpr int VR_DHT_Frame = 21279;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm axe {59883}; // "axe"
constexpr game::StrImm chainsaw {55232}; // "chainsaw"
constexpr game::StrImm disarmhull_grunt_dual_nail_pistols_the {73927}; // "disarmhull Grunt dual nail pistols, the %s one"
constexpr game::StrImm disarmhull_hunt_the_drawn_grip_on {73933}; // "disarmhull hunt: the drawn grip on the drawn hand hull (m..."
constexpr game::StrImm disarmhull_hunt_the_drawn_hand_hull {73932}; // "disarmhull hunt: the drawn hand hull from the drawn rig w..."
constexpr game::StrImm disarmhull_hunt_timed_out_no_hand {73931}; // "disarmhull hunt: timed out (no hand hull drawn)"
constexpr game::StrImm disarmhull_s_s {73928}; // "disarmhull %s %s"
constexpr game::StrImm left {60612}; // "left"
constexpr game::StrImm mjolnir {57741}; // "mjolnir"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm nail_pistol {72223}; // "nail pistol"
constexpr game::StrImm right {60611}; // "right"
constexpr game::StrImm rocket_launcher {72231}; // "rocket launcher"
constexpr game::StrImm s_a_blow_2f_units_off {73925}; // "%s: a blow %.2f units off its hand and weapon keeps it"
constexpr game::StrImm s_a_shot_2f_units_off {73923}; // "%s: a shot %.2f units off its hull does not count (part %g)"
constexpr game::StrImm s_a_shot_across_its_far {73922}; // "%s: a shot across its far half meets its hull (gap %.2f) ..."
constexpr game::StrImm s_held_in_its_s_hand {73930}; // "%s: held in its %s hand (left %g)"
constexpr game::StrImm s_its_hand_s_hulls_hold {73917}; // "%s: its hand's hulls hold its drawn hand (%g vertices) an..."
constexpr game::StrImm s_its_hand_s_hulls_hold_2 {73918}; // "%s: its hand's hulls hold none of its upper arm (%g of it..."
constexpr game::StrImm s_its_line_1f_degrees_off {73920}; // "%s: its line %.1f degrees off the hull's longest span, %...."
constexpr game::StrImm s_its_weapon_s_hull_holds {73916}; // "%s: its weapon's hull holds its drawn vertices (most %.3f..."
constexpr game::StrImm s_the_hull_1f_long_1f {73919}; // "%s: the hull %.1f long, %.1f off its axis; the line %.1f ..."
constexpr game::StrImm s_timed_out_its_weapon_never {73929}; // "%s: timed out (its weapon never drawn and still)"
constexpr game::StrImm shotgun {58864}; // "shotgun"
constexpr game::StrImm sword {59838}; // "sword"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm vr_agrunt_disarm {51261}; // "vr_agrunt_disarm"
constexpr game::StrImm vr_agrunt_freeze {51281}; // "vr_agrunt_freeze"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm vr_agrunt_test_kind {51443}; // "vr_agrunt_test_kind"
constexpr game::StrImm vr_debug_disarm {51810}; // "vr_debug_disarm"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_disarmhull_test.qc:39
float VR_DHT_Wid (float w)
{
	const FnFrame frame (fnum::VR_DHT_Wid);
	// if(w == 0) { return WID_AXE; }
	if (w == 0.0f)
	{
		return 2.0f;
	}
	// if(w == 1) { return WID_SWORD; }
	if (w == 1.0f)
	{
		return 13.0f;
	}
	// if(w == 2) { return WID_MJOLNIR; }
	if (w == 2.0f)
	{
		return 3.0f;
	}
	// if(w == 3) { return WID_CHAINSAW; }
	if (w == 3.0f)
	{
		return 14.0f;
	}
	// if(w == 4) { return WID_SHOTGUN; }
	if (w == 4.0f)
	{
		return 4.0f;
	}
	// if(w == 5) { return WID_ROCKET_LAUNCHER; }
	if (w == 5.0f)
	{
		return 10.0f;
	}
	// return WID_NAILPISTOL;
	return 29.0f;
}

// vr_disarmhull_test.qc:50
Str VR_DHT_WName (float w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DHT_WName);
	// if(w == 0) { return "axe"; }
	if (w == 0.0f)
	{
		return qstr::axe;
	}
	// if(w == 1) { return "sword"; }
	if (w == 1.0f)
	{
		return qstr::sword;
	}
	// if(w == 2) { return "mjolnir"; }
	if (w == 2.0f)
	{
		return qstr::mjolnir;
	}
	// if(w == 3) { return "chainsaw"; }
	if (w == 3.0f)
	{
		return qstr::chainsaw;
	}
	// if(w == 4) { return "shotgun"; }
	if (w == 4.0f)
	{
		return qstr::shotgun;
	}
	// if(w == 5) { return "rocket launcher"; }
	if (w == 5.0f)
	{
		return qstr::rocket_launcher;
	}
	// return "nail pistol";
	return qstr::nail_pistol;
}

// vr_disarmhull_test.qc:63
float VR_DHT_Shot (Ent g_, Ent p, glm::vec3 a, glm::vec3 b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DHT_Shot);
	// vr_ags_mp = world;
	G->vr_ags_mp = G->world;
	// vr_ags_ms = 2;
	G->vr_ags_ms = 2.0f;
	// vr_ags_exact = TRUE; // (the hulls themselves: no grow, no near misses)
	G->vr_ags_exact = G->TRUE_;
	// VR_AGS_MeetOne(g, p, a, b);
	qc::VR_AGS_MeetOne (g_, p, a, b);
	// vr_ags_exact = FALSE;
	G->vr_ags_exact = G->cVR_OffHand;
	// return vr_ags_mp == p;
	return G->vr_ags_mp == p;
}

// vr_disarmhull_test.qc:75
float VR_DHT_Blow (Ent g_, Ent p, glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DHT_Blow);
	int t1 = I (87717); // (read before written on a path: the VM's slot)
	int pl, t0;
	// entity pl = vr_agt_player;
	pl = G->vr_agt_player.ofs ();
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
	// return (g.vr_ag_prop == p || g.vr_ag_prop2 == p) && p != world;
	t0 = QI (E (g_)->vr_ag_prop == p);
	if (!t0)
	{
		t1 = QI (E (g_)->vr_ag_prop2 == p);
	}
	t0 = QI (QF (t0) || QF (t1));
	return QF (t0) && (p != G->world);
}

// vr_disarmhull_test.qc:87
float VR_DHT_Gap (Ent p, glm::vec3 c, glm::vec3 u, glm::vec3 w, float s)
{
	QCPP_ENTERF (21277);
	glm::vec3 v, v0;
	// vector v = disarmhull(p, 0, c + u * s - w * 30, c + u * s + w * 30, 0);
	v0 = (c + (u * s)) - (w * 30.0f);
	v = bi::disarmhull (p, 0.0f, v0, (c + (u * s)) + (w * 30.0f), 0.0f);
	// return v_x;
	QSETV (OFS_RETURN, v);
	QCPP_LEAVE ();
	return F (OFS_RETURN);
}

// vr_disarmhull_test.qc:94
void VR_DHT_Measure (Ent g_, Ent p, float side, Str wn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DHT_Measure);
	float ang, s, g2, k, through, part, off, ternary, ternary_77556, gk, kept, gf, dis, t0, t1, t17;
	glm::vec3 m, mh, up, ax, ext, ld, ga, gb, gl, c, to, u, w, gc, f, side_77557, at, v0;
	// vector m = disarmhull(p, 10, '0 0 0', '0 0 0', 0);
	m = bi::disarmhull (p, 10.0f, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f);
	// wn, m_x, m_y, m_z), m_z >= 0 && m_x <= 0.05 && m_y >= 0.97 && m_y <= 1.03);
	bi::sprintf (qstr::s_its_weapon_s_hull_holds, wn, m.x, m.y, m.z);
	t0 = (m.z >= 0.0f) && (m.x <= 0.0500000007f);
	t0 = t0 && (m.y >= 0.970000029f);
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (t0 && (m.y <= 1.02999997f)));
	// vector mh = disarmhull(g, 11 + side, '0 0 0', '0 0 0', 0);
	mh = bi::disarmhull (g_, 11.0f + side, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f);
	// mh_z, mh_x), mh_y > 0 && mh_z > 0 && mh_x <= 0.05);
	bi::sprintf (qstr::s_its_hand_s_hulls_hold, wn, mh.y, mh.z, mh.x);
	t0 = (mh.y > 0.0f) && (mh.z > 0.0f);
	t17 = mh.x <= 0.0500000007f;
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (t0 && t17));
	// vector up = disarmhull(g, 17 + side, '0 0 0', '0 0 0', 0);
	up = bi::disarmhull (g_, 17.0f + side, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f);
	// "region had %g of %g off the hand and forearm)", wn, up_x, up_y, up_z), up_x == 0);
	bi::sprintf (qstr::s_its_hand_s_hulls_hold_2, wn, up.x, up.y, up.z);
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (up.x == 0.0f));
	// vector ax = disarmhull(p, 13, '0 0 0', '0 0 0', 0);
	ax = bi::disarmhull (p, 13.0f, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f);
	// vector ext = disarmhull(p, 14, '0 0 0', '0 0 0', 0);
	ext = bi::disarmhull (p, 14.0f, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f);
	// VR_AG_WeaponLine(p);
	qc::VR_AG_WeaponLine (p);
	// vector ld = vr_ag_wb - vr_ag_wa;
	ld = G->vr_ag_wb - G->vr_ag_wa;
	// float ang = vlen(VR_Cross(normalize(ld), ax)) * 57.2958; // (degrees: sin, near enough under 10)
	ang = qbi::vlen (qc::VR_Cross (qbi::normalize (ld), ax)) * 57.2957993f;
	// vlen(ld), vr_ag_wr));
	F (OFS_RETURN) = qbi::vlen (ld);
	qc::VR_AGT_Print (
	    Str (QI (bi::sprintf (qstr::s_the_hull_1f_long_1f, wn, ext.x, ext.y, F (OFS_RETURN), G->vr_ag_wr).bits ())));
	// vector ga = disarmhull(p, 0, vr_ag_wa, vr_ag_wa, 0);
	ga = bi::disarmhull (p, 0.0f, G->vr_ag_wa, G->vr_ag_wa, 0.0f);
	// vector gb = disarmhull(p, 0, vr_ag_wb, vr_ag_wb, 0);
	gb = bi::disarmhull (p, 0.0f, G->vr_ag_wb, G->vr_ag_wb, 0.0f);
	// vector gl = disarmhull(p, 0, vr_ag_wa, vr_ag_wb, 0);
	gl = bi::disarmhull (p, 0.0f, G->vr_ag_wa, G->vr_ag_wb, 0.0f);
	// "its ends %.2f and %.2f off it", wn, ang, vlen(ld), ext_x, gl_x, ga_x, gb_x),
	F (OFS_RETURN) = qbi::vlen (ld);
	bi::sprintf (qstr::s_its_line_1f_degrees_off, wn, ang, F (OFS_RETURN), ext.x, gl.x, ga.x, gb.x);
	// vlen(ld) >= 0.85 * ext_x && vlen(ld) <= 1.02 * ext_x && gl_x <= 0 && ga_x <= 3 && gb_x <= 3);
	t0 = F (OFS_RETURN);
	t1 = qbi::vlen (ld) >= (0.850000024f * ext.x);
	if (QI (t1))
	{
		t17 = qbi::vlen (ld) <= (1.01999998f * ext.x);
	}
	t1 = t1 && t17;
	t1 = t1 && (gl.x <= 0.0f);
	t1 = t1 && (ga.x <= 3.0f);
	qc::VR_AGT_Check (Str (QI (t0)), float (t1 && (gb.x <= 3.0f)));
	// vector c = (vr_ag_wa + vr_ag_wb) * 0.5 + ax * (ext_x * 0.25);
	c = ((G->vr_ag_wa + G->vr_ag_wb) * 0.5f) + (ax * (ext.x * 0.25f));
	// vector to = vr_agt_player.origin + vr_agt_player.view_ofs - c;
	to = (E (G->vr_agt_player)->origin + E (G->vr_agt_player)->view_ofs) - c;
	// vector u = normalize(to - ax * (to * ax));
	u = qbi::normalize (to - (ax * qdot (to, ax)));
	// vector w = normalize(VR_Cross(ax, u));
	w = qbi::normalize (qc::VR_Cross (ax, u));
	// float s = 20;
	s = 20.0f;
	// float g2 = VR_DHT_Gap(p, c, w, u, s);
	g2 = qc::VR_DHT_Gap (p, c, w, u, s);
	// for(k = 0; k < 4; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < 4.0f))
			break;
		// s = s - (g2 - 2);
		s = s - (g2 - 2.0f);
		// g2 = VR_DHT_Gap(p, c, w, u, s);
		g2 = qc::VR_DHT_Gap (p, c, w, u, s);
		// }
		k = k + 1.0f;
	}
	// float through = VR_DHT_Shot(g, p, c - u * 30, c + u * 30);
	through = qc::VR_DHT_Shot (g_, p, c - (u * 30.0f), c + (u * 30.0f));
	// float part = vr_ags_mpart;
	part = G->vr_ags_mpart;
	// vector gc = disarmhull(p, 0, c - u * 30, c + u * 30, 0);
	gc = bi::disarmhull (p, 0.0f, c - (u * 30.0f), c + (u * 30.0f), 0.0f);
	// wn, gc_x, part), through && gc_x <= 0);
	t0 = bi::sprintf (qstr::s_a_shot_across_its_far, wn, gc.x, part).bits ();
	qc::VR_AGT_Check (Str (QI (t0)), float (through && (gc.x <= 0.0f)));
	// float off = VR_DHT_Shot(g, p, c + w * s - u * 30, c + w * s + u * 30);
	v0 = (c + (w * s)) - (u * 30.0f);
	off = qc::VR_DHT_Shot (g_, p, v0, (c + (w * s)) + (u * 30.0f));
	// VR_AGT_Check(sprintf("%s: a shot %.2f units off its hull does not count (part %g)", wn, g2, off ? vr_ags_mpart : 0),
	if (off != 0.0f)
	{
		ternary = G->vr_ags_mpart;
	}
	else
	{
		ternary = 0.0f;
	}
	bi::sprintf (qstr::s_a_shot_2f_units_off, wn, g2, ternary);
	// !off && g2 >= 1.8 && g2 <= 2.2);
	t0 = (!off) && (g2 >= 1.79999995f);
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (t0 && (g2 <= 2.20000005f)));
	// vector f = weapondrawnpose(g, side, 37);
	f = bi::weapondrawnpose (g_, side, 41.0f);
	// through = VR_DHT_Shot(g, p, f + '0 0 30', f - '0 0 30');
	through = qc::VR_DHT_Shot (g_, p, f + glm::vec3 (0.0f, 0.0f, 30.0f), f - glm::vec3 (0.0f, 0.0f, 30.0f));
	// VR_AGT_Check(sprintf("%s: a shot down through its drawn forearm counts (part %g)", wn, through ? vr_ags_mpart : 0),
	if (through != 0.0f)
	{
		ternary_77556 = G->vr_ags_mpart;
	}
	else
	{
		ternary_77556 = 0.0f;
	}
	// through);
	qc::VR_AGT_Check (Str (QI (bi::sprintf (Str (PR_SetEngineString ("%s: a shot down through its drawn hand counts (part %g)")),
	                                        wn,
	                                        ternary_77556)
	                               .bits ())),
	                  through);
	// vector side = normalize(VR_Cross(normalize(to), '0 0 1'));
	side_77557 = qbi::normalize (qc::VR_Cross (qbi::normalize (to), glm::vec3 (0.0f, 0.0f, 1.0f)));
	// float gk = VR_AG_BlowGap(g, p, f);
	gk = qc::VR_AG_BlowGap (g_, p, f);
	// vector at = f;
	at = f;
	// for(k = 0; k < 4; k++)
	// (agrunt3fix: up to 16 steps, until within 0.05 of 3 units: the gap is not linear in the step on every hull, and
	// four steps left the enforcer's rocket launcher at 2.43 after the 2026-11-30 pose keys, 1.65 with the old grips)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < 16.0f) || qbi::fabs (gk - 3.0f) < 0.05f)
			break;
		// at = at + side * (3 - gk);
		at = at + (side_77557 * (3.0f - gk));
		// gk = VR_AG_BlowGap(g, p, at);
		gk = qc::VR_AG_BlowGap (g_, p, at);
		// }
		k = k + 1.0f;
	}
	// cvar_set("vr_agrunt_freeze", "0"); // (held still: no blow disarms, VR_AG_Still)
	bi::cvar_set (qstr::vr_agrunt_freeze, qstr::n0);
	// float kept = VR_DHT_Blow(g, p, at);
	kept = qc::VR_DHT_Blow (g_, p, at);
	// VR_AGT_Check(sprintf("%s: a blow %.2f units off its hand and weapon keeps it", wn, gk), kept && gk >= 2.5);
	t0 = bi::sprintf (qstr::s_a_blow_2f_units_off, wn, gk).bits ();
	qc::VR_AGT_Check (Str (QI (t0)), float (kept && (gk >= 2.5f)));
	// if(kept)
	if (kept != 0.0f)
	{
		// float gf = VR_AG_BlowGap(g, p, f);
		gf = qc::VR_AG_BlowGap (g_, p, f);
		// float dis = !VR_DHT_Blow(g, p, f);
		dis = !qc::VR_DHT_Blow (g_, p, f);
		// vr_hr_at, vlen(vr_hr_at - f)), dis);
		F (OFS_RETURN) = qbi::vlen (G->vr_hr_at - f);
		qc::VR_AGT_Check (Str (QI (bi::sprintf (Str (PR_SetEngineString (
		                                            "%s: a blow on its drawn hand (gap %.2f; struck at %v, %.1f off) disarms it")),
		                                        wn,
		                                        gf,
		                                        G->vr_hr_at,
		                                        F (OFS_RETURN))
		                               .bits ())),
		                  dis);
	}
	// };
}

// vr_disarmhull_test.qc:173
void VR_DHT_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DHT_Frame);
	float t, dual, ternary, ternary_77504, ternary_77505, ternary_77517, ternary_77519, ternary_77520, t0, t7;
	int pl, g_, p, ternary_77507, wn, ternary_77509, ternary_77510, ternary_77518, hp, t6;
	glm::vec3 o, ternary_77514, r, ternary_77525, gr, sq, gs, v0;
	// entity pl = vr_agt_player;
	pl = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// float t = time - vr_dht_t0;
	t = G->time - G->vr_dht_t0;
	// pl.flags = pl.flags | FL_GODMODE | FL_NOTARGET;
	t6 = QCPP_ADDRESS (pl, fld::flags, 744865);
	QCPP_STOREP (t6,
	             QI ((float)((int)(float)((int)E (pl)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) |
	                         (int)G->VR_HANDGUARD_MAIN_)));
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// vr_dht_kind = cvar_hget(cvarh_vr_agrunt_test_kind);
		G->vr_dht_kind = qbi::cvar_hget (G->cvarh_vr_agrunt_test_kind);
		// vr_dht_disarm = cvar_hget(cvarh_vr_agrunt_disarm);
		G->vr_dht_disarm = qbi::cvar_hget (G->cvarh_vr_agrunt_disarm);
		// cvar_set("vr_agrunt_disarm", "1");
		bi::cvar_set (qstr::vr_agrunt_disarm, qstr::n1);
		// vr_dht_k = 0;
		G->vr_dht_k = 0.0f;
		// vr_dht_w = 0;
		G->vr_dht_w = 0.0f;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// return;
		return;
	}
	// float dual = vr_dht_k >= VR_AM_COUNT;
	dual = G->vr_dht_k >= G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// cvar_set("vr_agrunt_test_kind", ftos(dual ? 0 : vr_dht_k));
		if (dual != 0.0f)
		{
			ternary = 0.0f;
		}
		else
		{
			ternary = G->vr_dht_k;
		}
		bi::cvar_set (qstr::vr_agrunt_test_kind, Str (QI (bi::ftos (ternary).bits ())));
		// cvar_set("vr_agrunt_freeze", "1");
		bi::cvar_set (qstr::vr_agrunt_freeze, qstr::n1);
		// vr_agk_test_hold = VR_AGK_AIM + 1;
		G->vr_agk_test_hold = 2.0f;
		// vr_agt_weapon2 = dual ? WID_NAILPISTOL : 0;
		if (dual != 0.0f)
		{
			ternary_77504 = 29.0f;
		}
		else
		{
			ternary_77504 = 0.0f;
		}
		G->vr_agt_weapon2 = ternary_77504;
		// vr_agt_grunt = g = VR_AGT_Spawn(dual ? WID_NAILPISTOL : VR_DHT_Wid(vr_dht_w), 60);
		if (dual != 0.0f)
		{
			ternary_77505 = 29.0f;
		}
		else
		{
			ternary_77505 = qc::VR_DHT_Wid (G->vr_dht_w);
		}
		I (OFS_RETURN) = qc::VR_AGT_Spawn (ternary_77505, 60.0f).ofs ();
		g_ = I (OFS_RETURN);
		G->vr_agt_grunt = Ent (I (OFS_RETURN));
		// vr_agt_weapon2 = 0;
		G->vr_agt_weapon2 = 0.0f;
		// vr_dht_still = 0;
		G->vr_dht_still = 0.0f;
		// vr_dht_last = '0 0 0';
		G->vr_dht_last = glm::vec3 (0.0f, 0.0f, 0.0f);
		// vr_dht_t0 = time;
		G->vr_dht_t0 = G->time;
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// entity p = (dual && vr_dht_w == 1) ? g.vr_ag_prop2 : g.vr_ag_prop;
		if (dual && (G->vr_dht_w == 1.0f))
		{
			ternary_77507 = E (g_)->vr_ag_prop2.ofs ();
		}
		else
		{
			ternary_77507 = E (g_)->vr_ag_prop.ofs ();
		}
		p = ternary_77507;
		// string wn = dual ? sprintf("disarmhull Grunt dual nail pistols, the %s one", vr_dht_w ? "left" : "right")
		if (dual != 0.0f)
		{
			if (G->vr_dht_w != 0.0f)
			{
				ternary_77509 = qstr::left.id ();
			}
			else
			{
				ternary_77509 = qstr::right.id ();
			}
			t0 = bi::sprintf (qstr::disarmhull_grunt_dual_nail_pistols_the, ternary_77509).bits ();
			ternary_77510 = QI (t0);
			// : sprintf("disarmhull %s %s", VR_SPT_Name(vr_dht_k), VR_DHT_WName(vr_dht_w));
		}
		else
		{
			I (OFS_RETURN) = qc::VR_SPT_Name (G->vr_dht_k).id ();
			t0 = F (OFS_RETURN);
			I (OFS_RETURN) = qc::VR_DHT_WName (G->vr_dht_w).id ();
			ternary_77510 = bi::sprintf (qstr::disarmhull_s_s, t0, F (OFS_RETURN)).id ();
		}
		wn = ternary_77510;
		// vector o = p ? weapondrawnpose(p, 0, 30) : '0 0 0';
		if (p)
		{
			v0 = bi::weapondrawnpose (Ent (p), 0.0f, 30.0f);
			ternary_77514 = v0;
		}
		else
		{
			ternary_77514 = glm::vec3 (0.0f, 0.0f, 0.0f);
		}
		o = ternary_77514;
		// vr_dht_still = (o != '0 0 0' && vlen(o - vr_dht_last) < 0.05) ? vr_dht_still + 1 : 0;
		t0 = qvne (o, glm::vec3 (0.0f, 0.0f, 0.0f));
		if (QI (t0))
		{
			t6 = QI (qbi::vlen (o - G->vr_dht_last) < 0.0500000007f);
		}
		if (t0 && QF (t6))
		{
			ternary_77517 = G->vr_dht_still + 1.0f;
		}
		else
		{
			ternary_77517 = 0.0f;
		}
		G->vr_dht_still = ternary_77517;
		// vr_dht_last = o;
		G->vr_dht_last = o;
		// if(vr_dht_still < 10)
		if (G->vr_dht_still < 10.0f)
		{
			// if(t > 10)
			if (t > 10.0f)
			{
				// VR_AGT_Check(sprintf("%s: timed out (its weapon never drawn and still)", wn), FALSE);
				F (OFS_PARM0) = bi::sprintf (qstr::s_timed_out_its_weapon_never, wn).bits ();
				F (OFS_PARM1) = G->cVR_OffHand;
				QCPP_CALL (744988, 2, qct::VR_AGT_Check);
				// vr_agt_step = 3;
				G->vr_agt_step = 3.0f;
			}
			// return;
			return;
		}
		// if(dual)
		if (dual != 0.0f)
		{
			// VR_AGT_Check(sprintf("%s: held in its %s hand (left %g)", wn, vr_dht_w ? "left" : "right", p.vr_ag_left),
			if (G->vr_dht_w != 0.0f)
			{
				ternary_77518 = qstr::left.id ();
			}
			else
			{
				ternary_77518 = qstr::right.id ();
			}
			bi::sprintf (qstr::s_held_in_its_s_hand, wn, ternary_77518, E (p)->vr_ag_left);
			// p.vr_ag_left == vr_dht_w);
			qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (E (p)->vr_ag_left == G->vr_dht_w));
		}
		// VR_DHT_Measure(g, p, p.vr_ag_left, wn);
		qc::VR_DHT_Measure (Ent (g_), Ent (p), E (p)->vr_ag_left, Str (wn));
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 3)
	if (G->vr_agt_step == 3.0f)
	{
		// cvar_set("vr_agrunt_freeze", "0");
		bi::cvar_set (qstr::vr_agrunt_freeze, qstr::n0);
		// vr_agk_test_hold = 0;
		G->vr_agk_test_hold = 0.0f;
		// VR_AGT_Remove(g);
		qc::VR_AGT_Remove (Ent (g_));
		// (agrunt3fix: the weapons this case's blows disarmed go too: still flying, one knocked the next case's dual
		// grunt's right nail pistol out of its hand (its left one then its vr_ag_prop: "held in its right hand (left 1)"))
		for (Ent w = bi::find (G->world, fld::classname, qstr::thrown_weapon); w;)
		{
			const Ent next = bi::find (w, fld::classname, qstr::thrown_weapon);
			w.set (&qfields::weaponinst, G->world);
			bi::remove (w);
			w = next;
		}
		// vr_agt_grunt = world;
		G->vr_agt_grunt = G->world;
		// vr_dht_w = vr_dht_w + 1;
		G->vr_dht_w = G->vr_dht_w + 1.0f;
		// if(vr_dht_w >= (dual ? 2 : VR_DHT_WEAPONS))
		if (dual != 0.0f)
		{
			ternary_77519 = 2.0f;
		}
		else
		{
			ternary_77519 = G->AID_PLASMA_;
		}
		if (G->vr_dht_w >= ternary_77519)
		{
			// vr_dht_w = 0;
			G->vr_dht_w = 0.0f;
			// vr_dht_k = vr_dht_k + 1;
			G->vr_dht_k = G->vr_dht_k + 1.0f;
		}
		// vr_agt_step = vr_dht_k <= VR_AM_COUNT ? 1 : 5;
		if (G->vr_dht_k <= G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			ternary_77520 = 1.0f;
		}
		else
		{
			ternary_77520 = 5.0f;
		}
		G->vr_agt_step = ternary_77520;
		// return;
		return;
	}
	// if(vr_agt_step == 5)
	if (G->vr_agt_step == 5.0f)
	{
		// vr_dht_debug = cvar_hget(cvarh_vr_debug_disarm);
		G->vr_dht_debug = qbi::cvar_hget (G->cvarh_vr_debug_disarm);
		// cvar_set("vr_debug_disarm", "1");
		bi::cvar_set (qstr::vr_debug_disarm, qstr::n1);
		// vr_agt_grunt = g = VR_AGT_Spawn(WID_SHOTGUN, 200);
		I (OFS_RETURN) = qc::VR_AGT_Spawn (4.0f, 200.0f).ofs ();
		g_ = I (OFS_RETURN);
		G->vr_agt_grunt = Ent (I (OFS_RETURN));
		// vr_dht_n = vr_dht_bad = vr_dht_gmax = vr_dht_srv = vr_dht_gsum = 0;
		G->vr_dht_gsum = 0.0f;
		G->vr_dht_srv = 0.0f;
		G->vr_dht_gmax = 0.0f;
		G->vr_dht_bad = 0.0f;
		G->vr_dht_n = 0.0f;
		// vr_dht_t0 = time;
		G->vr_dht_t0 = G->time;
		// vr_agt_step = 6;
		G->vr_agt_step = 6.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 6)
	if (G->vr_agt_step == 6.0f)
	{
		// entity hp = g.vr_ag_prop;
		hp = E (g_)->vr_ag_prop.ofs ();
		// vector r = hp ? disarmhull(g, 23 + hp.vr_ag_left, '0 0 0', '0 0 0', 0) : '0 0 -1';
		if (hp)
		{
			v0 = bi::disarmhull (Ent (g_),
			                     23.0f + E (hp)->vr_ag_left,
			                     glm::vec3 (0.0f, 0.0f, 0.0f),
			                     glm::vec3 (0.0f, 0.0f, 0.0f),
			                     0.0f);
			ternary_77525 = v0;
		}
		else
		{
			ternary_77525 = glm::vec3 (0.0f, 0.0f, -1.0f);
		}
		r = ternary_77525;
		// if(r_z < 0 || r_z > 2)
		if ((r.z < 0.0f) || (r.z > 2.0f))
		{
			// if(t > 10)
			if (t > 10.0f)
			{
				// VR_AGT_Check("disarmhull hunt: timed out (no hand hull drawn)", FALSE);
				qc::VR_AGT_Check (qstr::disarmhull_hunt_timed_out_no_hand, G->cVR_OffHand);
				// vr_agt_step = 7;
				G->vr_agt_step = 7.0f;
			}
			// return;
			return;
		}
		// VR_AG_DrawnFrame(hp);
		qc::VR_AG_DrawnFrame (Ent (hp));
		// vector gr = disarmhull(g, 23 + hp.vr_ag_left, vr_ag_df_o, vr_ag_df_o, 0);
		gr = bi::disarmhull (Ent (g_), 23.0f + E (hp)->vr_ag_left, G->vr_ag_df_o, G->vr_ag_df_o, 0.0f);
		// vr_dht_n = vr_dht_n + 1;
		G->vr_dht_n = G->vr_dht_n + 1.0f;
		// vr_dht_bad = vr_dht_bad + (gr_y != 11);
		G->vr_dht_bad = G->vr_dht_bad + (gr.y != 11.0f);
		// vr_dht_gmax = max(vr_dht_gmax, gr_x);
		G->vr_dht_gmax = qbi::max_ (G->vr_dht_gmax, gr.x);
		// vr_dht_gsum = vr_dht_gsum + max(0, gr_x);
		G->vr_dht_gsum = G->vr_dht_gsum + qbi::max_ (0.0f, gr.x);
		// if(vr_dht_n < 72)
		if (G->vr_dht_n < 72.0f)
		{
			// return;
			return;
		}
		// vector sq = disarmhull(g, 15 + hp.vr_ag_left, '0 0 0', '0 0 0', 0);
		sq = bi::disarmhull (Ent (g_), 15.0f + E (hp)->vr_ag_left, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f);
		// vr_dht_srv = sq_x != 1;
		G->vr_dht_srv = sq.x != 1.0f;
		// vector gs = disarmhull(g, 1 + hp.vr_ag_left, vr_ag_df_o, vr_ag_df_o, 0);
		gs = bi::disarmhull (Ent (g_), 1.0f + E (hp)->vr_ag_left, G->vr_ag_df_o, G->vr_ag_df_o, 0.0f);
		// "frames not: source+10 last %g), the server's query from the rig too (source %g)", vr_dht_bad, vr_dht_n, gr_y, sq_x),
		bi::sprintf (qstr::disarmhull_hunt_the_drawn_hand_hull, G->vr_dht_bad, G->vr_dht_n, gr.y, sq.x);
		// vr_dht_bad == 0 && vr_dht_srv == 0);
		t7 = G->vr_dht_srv == 0.0f;
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float ((G->vr_dht_bad == 0.0f) && t7));
		// "frames; the server's hull now %.2f; %.0f from you)", vr_dht_gmax, vr_dht_gsum / vr_dht_n, vr_dht_n, gs_x,
		t0 = G->vr_dht_gsum / G->vr_dht_n;
		// vlen(g.origin - vr_agt_player.origin)), vr_dht_gmax <= 3.5 && vr_dht_gsum / vr_dht_n <= 2.5);
		F (OFS_RETURN) = qbi::vlen (E (g_)->origin - E (G->vr_agt_player)->origin);
		bi::sprintf (qstr::disarmhull_hunt_the_drawn_grip_on, G->vr_dht_gmax, t0, G->vr_dht_n, gs.x, F (OFS_RETURN));
		t0 = G->vr_dht_gmax <= 3.5f;
		t6 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t7 = (G->vr_dht_gsum / G->vr_dht_n) <= 2.5f;
		}
		qc::VR_AGT_Check (Str (t6), float (t0 && t7));
		// vr_agt_step = 7;
		G->vr_agt_step = 7.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 7)
	if (G->vr_agt_step == 7.0f)
	{
		// cvar_set("vr_debug_disarm", ftos(vr_dht_debug));
		bi::cvar_set (qstr::vr_debug_disarm, Str (QI (bi::ftos (G->vr_dht_debug).bits ())));
		// VR_AGT_Remove(g);
		qc::VR_AGT_Remove (Ent (g_));
		// vr_agt_grunt = world;
		G->vr_agt_grunt = G->world;
		// vr_agt_step = 4;
		G->vr_agt_step = 4.0f;
		// return;
		return;
	}
	// cvar_set("vr_agrunt_test_kind", ftos(vr_dht_kind));
	bi::cvar_set (qstr::vr_agrunt_test_kind, Str (QI (bi::ftos (G->vr_dht_kind).bits ())));
	// cvar_set("vr_agrunt_disarm", ftos(vr_dht_disarm));
	bi::cvar_set (qstr::vr_agrunt_disarm, Str (QI (bi::ftos (G->vr_dht_disarm).bits ())));
	// pl.flags = pl.flags - (pl.flags & (FL_GODMODE | FL_NOTARGET));
	t0 = E (pl)->flags - (float)((int)E (pl)->flags & (int)192.0f);
	Ent (pl).set (&qfields::flags, t0);
	// vr_agt_step = 0;
	G->vr_agt_step = 0.0f;
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_DHT_Wid ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_DHT_Wid (F (OFS_PARM0));
}
void VR_DHT_WName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_DHT_WName (F (OFS_PARM0)).id ();
}
void VR_DHT_Shot ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_DHT_Shot (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), QV (OFS_PARM2), QV (OFS_PARM3));
}
void VR_DHT_Blow ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_DHT_Blow (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), QV (OFS_PARM2));
}
void VR_DHT_Gap ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_DHT_Gap (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2), QV (OFS_PARM3), F (OFS_PARM4));
}
void VR_DHT_Measure ()
{
	float* const qg = qcvm->globals;
	qc::VR_DHT_Measure (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2), Str (I (OFS_PARM3)));
	QCPP_DONEG ();
}
void VR_DHT_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_DHT_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
