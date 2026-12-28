// vr_limbs_test.cpp -- the game code of QuakeC's vr_limbs_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/orig_mon_enforcer.h"
#include "decls/vr_melee.h"
#include "decls/vr_smallgibs.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_limbs_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"
#include "../vr/vr_box3d.hpp"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int movetype = 8;
constexpr int velocity = 16;
constexpr int vr_rigid = 348;
constexpr int vr_spin = 351;
constexpr int nextthink = 46;
constexpr int vr_gib = 554;
constexpr int frame = 30;
constexpr int think = 44;
constexpr int health = 48;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Limb_TestCount = 3513;
constexpr int VR_Limb_TestSmallGibs = 3514;
constexpr int VR_Limb_TestFountains = 3515;
constexpr int VR_Limb_TestTarget = 3516;
constexpr int VR_Limb_TestBone = 3517;
constexpr int VR_Limb_TestLookAtCut = 3518;
constexpr int VR_Limb_TestReport = 3519;
constexpr int VR_TestCut_Frame = 3521;
constexpr int VR_TestCut = 3522;
constexpr int VR_Limb_TestFrame = 3523;
constexpr int VR_Gore_TestCrowd = 3524;
constexpr int SUB_Null = 879;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_fist_at_a_limb {58085}; // "a fist at a limb"
constexpr game::StrImm a_lightning_bolt_at_a_limb {58084}; // "a lightning bolt at a limb"
constexpr game::StrImm a_shotgun_blast_at_a_limb {58083}; // "a shotgun blast at a limb"
constexpr game::StrImm a_slash_at_a_limb_at {58086}; // "a slash at a limb at full health"
constexpr game::StrImm a_sword_s_slash_at_a {58087}; // "a sword's slash at a limb"
constexpr game::StrImm an_explosion_by_a_limb {58082}; // "an explosion by a limb"
constexpr game::StrImm and_g {58092}; // " and %g"
constexpr game::StrImm born_2f_from_the_stump_s {58044}; // ", born %.2f from the stump's joint; piece at %v %.0f u/s,..."
constexpr game::StrImm clear {58064}; // "clear"
constexpr game::StrImm corpse_impact {58055}; // "corpse impact"
constexpr game::StrImm cut {54499}; // "cut"
constexpr game::StrImm dead {54776}; // "dead"
constexpr game::StrImm dismembered {58081}; // "dismembered"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm fail {53507}; // "FAIL"
constexpr game::StrImm g_s_1f_kg_1f {58047}; // ", %g%s %.1f kg %.1f%%"
constexpr game::StrImm gibbed {57819}; // "gibbed"
constexpr game::StrImm goretest_crowd_s_g_on_g {58094}; // "goretest: crowd %s %g on %g monsters within %g: limbs cut..."
constexpr game::StrImm head {57789}; // "head"
constexpr game::StrImm head_popped_g_limbs_popped_g {58067}; // ", head popped %g, limbs popped %g, rolls %g\n"
constexpr game::StrImm health_g_ragdoll_g_parts_g {58039}; // ", health %g ragdoll %g parts %g cut %g gib %g small gibs ..."
constexpr game::StrImm in_the_world_s_solid {58068}; // " (in the world's solid)"
constexpr game::StrImm limb {58042}; // "limb"
constexpr game::StrImm limb_joint_animated_g_standing_g {58062}; // "; limb joint: animated %g, standing %g (head bone %g)\n"
constexpr game::StrImm limbtest_11_no_monster_near_nl {58074}; // "limbtest: 11: no monster near\n"
constexpr game::StrImm limbtest_11_threw_g_limbs_most {58075}; // "limbtest: 11 threw %g limbs, Most Limbs %g: %g lie about\n"
constexpr game::StrImm limbtest_13_s_limb_g_middle {58078}; // "limbtest: 13 %s limb %g middle %v maps to %g\n"
constexpr game::StrImm limbtest_14_s_brought_before_you {58072}; // "limbtest: 14 %s brought before you at %v (you at %v)\n"
constexpr game::StrImm limbtest_15_s_held_g_by {58073}; // "limbtest: 15 %s held %g (by %s), at %v, a hand %.1f units..."
constexpr game::StrImm limbtest_16_s_s_body_at {58070}; // "limbtest: 16 %s's body at %.0f u/s (ragdoll %g)\n"
constexpr game::StrImm limbtest_17_s_at_v_0f {58069}; // "limbtest: 17 %s at %v, %.0f u/s%s\n"
constexpr game::StrImm limbtest_18_fountain_of_s_joint {58043}; // "limbtest: 18 fountain of %s (joint %g) age %.2f of %.2f: ..."
constexpr game::StrImm limbtest_18_g_fountains_g_drops {58045}; // "limbtest: 18 %g fountains, %g drops thrown in all\n"
constexpr game::StrImm limbtest_19_s_ragdoll_0f_kg {58046}; // "limbtest: 19 %s (ragdoll %.0f kg, x%g): head %.1f kg %.1f%%"
constexpr game::StrImm limbtest_1_s_limb_g_s {58077}; // "limbtest: 1 %s limb %g: %s\n"
constexpr game::StrImm limbtest_22_s_held_in_frame {58058}; // "limbtest: 22 %s held in frame %g\n"
constexpr game::StrImm limbtest_23_melee_beheading_zone {58061}; // "limbtest: 23 melee beheading zone: animated %g, standing ..."
constexpr game::StrImm limbtest_23_s_frame_g_its {58060}; // "limbtest: 23 %s frame %g: its head as animated %v, its st..."
constexpr game::StrImm limbtest_23_s_has_no_head {58059}; // "limbtest: 23 %s has no head zone\n"
constexpr game::StrImm limbtest_27_axe_corpse_slash_g {58052}; // "limbtest: 27 axe corpse slash %g\n"
constexpr game::StrImm limbtest_29_no_corpse_with_limbs {58049}; // "limbtest: 29: no corpse with limbs near\n"
constexpr game::StrImm limbtest_29_s_joint_g_stored {58050}; // "limbtest: 29 %s joint %g stored worn damage %.1f (joint 0..."
constexpr game::StrImm limbtest_39_look_at_s_s {58035}; // "limbtest: 39 look at %s's stump (joint %g) at %v, facing ..."
constexpr game::StrImm limbtest_39_look_no_corpse_with {58034}; // "limbtest: 39 look: no corpse with a stump near\n"
constexpr game::StrImm limbtest_40_look_at_s_s {58037}; // "limbtest: 40 look at %s's cap at %v (%.2f to the view)\n"
constexpr game::StrImm limbtest_40_look_no_limb_thrown {58036}; // "limbtest: 40 look: no limb thrown\n"
constexpr game::StrImm limbtest_8_s_at_chance_0 {58041}; // "limbtest: 8 %s at chance 0.5 x scale %g: %g of 2000 (%.3f)\n"
constexpr game::StrImm limbtest_corpse_impact_no_corpse_with {58051}; // "limbtest: corpse impact: no corpse with limbs near\n"
constexpr game::StrImm limbtest_g_at_limb_g_maps {58088}; // "limbtest: %g at limb %g (maps to %g)\n"
constexpr game::StrImm limbtest_g_bolt_going_v_s {58063}; // "limbtest: %g bolt going %v (%s): its line meets %s at %v ..."
constexpr game::StrImm limbtest_g_corpse_hp_1f_1f {58054}; // "limbtest: %g corpse hp %.1f -> %.1f, joint %g\n"
constexpr game::StrImm limbtest_g_corpse_impact_s_cut {58056}; // "limbtest: %g corpse impact %s (cut %g popped %g, hp %.1f ..."
constexpr game::StrImm limbtest_g_cut_limb_g_g {58079}; // "limbtest: %g cut limb %g: %g, parts left %g, cut bones %g..."
constexpr game::StrImm limbtest_g_done_head_g_parts {58080}; // "limbtest: %g done: head %g, parts left %g (the torso), li..."
constexpr game::StrImm limbtest_g_laser_at_s_s {58066}; // "limbtest: %g laser at %s's %s (joint %g, maps to %g): hea..."
constexpr game::StrImm limbtest_g_no_living_monster_with {58057}; // "limbtest: %g: no living monster with limbs near\n"
constexpr game::StrImm limbtest_g_no_monster_with_limbs {58076}; // "limbtest: %g: no monster with limbs near\n"
constexpr game::StrImm limbtest_limb_s_at_v_0f {58040}; // "limbtest: limb %s at %v, %.0f u/s, spin %.1f, gib %g rigi..."
constexpr game::StrImm limbtest_no_limb_thrown_nl {58071}; // "limbtest: no limb thrown\n"
constexpr game::StrImm limbtest_s_on_s_cut_g {58038}; // "limbtest: %s on %s: cut %g popped %g, limbs %g -> %g, fou..."
constexpr game::StrImm live {57501}; // "live"
constexpr game::StrImm monster_enforcer {53646}; // "monster_enforcer"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm no_clear_line {58065}; // "no clear line"
constexpr game::StrImm not_cut {58093}; // "NOT cut"
constexpr game::StrImm pass {53506}; // "PASS"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm popped_g_limbs_lying_g_nl {58095}; // " popped %g; limbs lying %g\n"
constexpr game::StrImm s_whole_limbs_and_head_1f {58048}; // "%s; whole limbs (*) and head %.1f%% of it\n"
constexpr game::StrImm star {55122}; // "*"
constexpr game::StrImm test {54850}; // "test"
constexpr game::StrImm test_cut_no_s_monster_with {58089}; // "test cut: no %s monster with limbs near\n"
constexpr game::StrImm test_cut_s_has_no_such {58090}; // "test cut: %s has no such limb (%g)\n"
constexpr game::StrImm test_cut_s_s_at_v {58091}; // "test cut: %s (%s) at %v: %g joint %g%s: %s\n"
constexpr game::StrImm vr_decap_fountain {51828}; // "vr_decap_fountain"
constexpr game::StrImm vr_decap_test {51872}; // "vr_decap_test"
constexpr game::StrImm vr_limb {57281}; // "vr_limb"
constexpr game::StrImm vr_limb_fountain {57848}; // "vr_limb_fountain"
constexpr game::StrImm vr_limb_test {52611}; // "vr_limb_test"
constexpr game::StrImm vr_limbtest_prop {58053}; // "vr_limbtest_prop"
constexpr game::StrImm vr_smallgib {55205}; // "vr_smallgib"
constexpr game::StrImm vr_test_cut {53286}; // "vr_test_cut"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_limbs_test.qc:25
float VR_Limb_TestCount ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_TestCount);
	float n;
	int e;
	// float n = 0;
	n = 0.0f;
	// for(entity e = find(world, classname, "vr_limb"); e; e = find(e, classname, "vr_limb"))
	e = bi::find (G->world, fld::classname, qstr::vr_limb).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// n++;
		n = n + 1.0f;
		// }
		e = bi::find (Ent (e), fld::classname, qstr::vr_limb).ofs ();
	}
	// return n;
	return n;
}

// vr_limbs_test.qc:35
float VR_Limb_TestSmallGibs ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_TestSmallGibs);
	float n;
	int e;
	// float n = 0;
	n = 0.0f;
	// for(entity e = find(world, classname, "vr_smallgib"); e; e = find(e, classname, "vr_smallgib"))
	e = bi::find (G->world, fld::classname, qstr::vr_smallgib).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// n++;
		n = n + 1.0f;
		// }
		e = bi::find (Ent (e), fld::classname, qstr::vr_smallgib).ofs ();
	}
	// return n;
	return n;
}

// vr_limbs_test.qc:47
float VR_Limb_TestFountains ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_TestFountains);
	float n, ternary;
	int e;
	// float n = 0;
	n = 0.0f;
	// for(entity e = find(world, classname, "vr_decap_fountain"); e; e = find(e, classname, "vr_decap_fountain"))
	e = bi::find (G->world, fld::classname, qstr::vr_decap_fountain).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// n = n + (e.vr_limb_bone >= 0 ? 1 : 0);
		if (E (e)->vr_limb_bone >= 0.0f)
		{
			ternary = 1.0f;
		}
		else
		{
			ternary = 0.0f;
		}
		n = n + ternary;
		// }
		e = bi::find (Ent (e), fld::classname, qstr::vr_decap_fountain).ofs ();
	}
	// return n;
	return n;
}

// vr_limbs_test.qc:58
Ent VR_Limb_TestTarget (Ent self, float xLive)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_TestTarget);
	float bestDist, d, t1;
	int best, e;
	// entity best = world;
	best = G->world.ofs ();
	// float bestDist = (vr_gore_test_only != world || vr_test_only != world) ? 999999 : 400;
	bestDist = (G->vr_gore_test_only != G->world) || (G->vr_test_only != G->world) ? 999999.0f : 400.0f;
	// for(entity e = nextent(world); e; e = nextent(e))
	e = bi::nextent (G->world).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(!(e.flags & FL_MONSTER) || e.vr_gib || (xLive == 1 && e.health <= 0) || (xLive == 0 && e.health > 0) ||
		t1 = E (e)->vr_gib;
		// (vr_gore_test_only != world && e != vr_gore_test_only) || VR_TestSkips(e) || ragdolllimbs(e, 0) == 0)
		if (((!(float)((int)E (e)->flags & (int)qk::FL_MONSTER)) || t1 ||
		     ((xLive == 1.0f) && (E (e)->health <= 0.0f)) || ((xLive == 0.0f) && (E (e)->health > 0.0f)) ||
		     ((G->vr_gore_test_only != G->world) && (e != G->vr_gore_test_only.ofs ()))) ||
		    qc::VR_TestSkips (Ent (e)) || (bi::ragdolllimbs (Ent (e), 0.0f) == 0.0f))
		{
			// continue;
			// float d = vlen(e.origin - self.origin);
		}
		else
		{
			d = qbi::vlen (E (e)->origin - self->origin);
			// if(d < bestDist)
			if (d < bestDist)
			{
				// best = e;
				best = e;
				// bestDist = d;
				bestDist = d;
			}
			// }
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	// return best;
	return Ent (best);
}

// vr_limbs_test.qc:81
float VR_Limb_TestBone (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_TestBone);
	float top, all, b, c;
	// float top = VR_Limb_TopJoints(m);
	top = qc::VR_Limb_TopJoints (m);
	// float all = ragdolllimbs(m, 0);
	all = bi::ragdolllimbs (m, 0.0f);
	// for(float b = 1; b < VR_LIMB_JOINTS; b++)
	b = 1.0f;
	for (;;)
	{
		frame.loop ();
		if (!(b < 24.0f))
			break;
		// if(top & VR_Limb_Bit(b))
		if ((float)((int)top & (int)qc::VR_Limb_Bit (b)))
		{
			// for(float c = b + 1; c < VR_LIMB_JOINTS; c++)
			c = b + 1.0f;
			for (;;)
			{
				frame.loop ();
				if (!(c < 24.0f))
					break;
				// if((all & VR_Limb_Bit(c)) && ragdolllimbs(m, 5, c) == b)
				if ((float)((int)all & (int)qc::VR_Limb_Bit (c)) && (bi::ragdolllimbs (m, 5.0f, c) == b))
				{
					// return c;
					return c;
				}
				// }
				c = c + 1.0f;
			}
			// return b;
			return b;
		}
		// }
		b = b + 1.0f;
	}
	// return -1;
	return -1.0f;
}

// vr_limbs_test.qc:106
void VR_Limb_TestLookAtCut (Ent self, float xTest)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_TestLookAtCut);
	float stumps, b, k, bestDot, d, t0;
	int m, h;
	glm::vec3 fwd, eye, at, out, face, best, ang, v0;
	// makevectors(self.headpos != '0 0 0' ? self.v_viewangle : self.v_angle); // (where you look: your head, not your aim)
	bi::makevectors (qvne (self->headpos, glm::vec3 (0.0f, 0.0f, 0.0f)) ? self->v_viewangle : self->v_angle);
	// vector fwd = v_forward;
	fwd = G->v_forward;
	// vector eye = self.headpos != '0 0 0' ? self.headpos : self.origin + self.view_ofs;
	eye = qvne (self->headpos, glm::vec3 (0.0f, 0.0f, 0.0f)) ? self->headpos : self->origin + self->view_ofs;
	// if(xTest == 39)
	if (xTest == 39.0f)
	{
		// entity m = VR_Limb_TestTarget(0);
		m = qc::VR_Limb_TestTarget (self, 0.0f).ofs ();
		// float stumps = (m != world && isragdoll(m)) ? ragdolllimbs(m, 2) : 0;
		t0 = m != G->world.ofs ();
		if (QI (t0))
		{
			bi::isragdoll (Ent (m));
		}
		stumps = t0 && F (OFS_RETURN) ? bi::ragdolllimbs (Ent (m), 2.0f) : 0.0f;
		// float b = -1;
		b = -1.0f;
		// for(float k = 1; k < VR_LIMB_JOINTS && b < 0; k++)
		k = 1.0f;
		for (;;)
		{
			frame.loop ();
			if (!((k < 24.0f) && (b < 0.0f)))
				break;
			// b = (stumps & VR_Limb_Bit(k)) ? k : -1;
			b = (float)((int)stumps & (int)qc::VR_Limb_Bit (k)) ? k : -1.0f;
			// }
			k = k + 1.0f;
		}
		// if(b < 0)
		if (b < 0.0f)
		{
			// VR_Gore_Print("limbtest: 39 look: no corpse with a stump near\n");
			qc::VR_Gore_Print (qstr::limbtest_39_look_no_corpse_with);
			// return;
			return;
		}
		// vector at = ragdollcut(m, 4, b);
		at = bi::ragdollcut (Ent (m), 4.0f, b);
		// vector out = ragdollcut(m, 5, b);
		out = bi::ragdollcut (Ent (m), 5.0f, b);
		// vector face = '0 0 0';
		face = glm::vec3 (0.0f, 0.0f, 0.0f);
		// face_x = (self.headpos != '0 0 0') ? self.v_viewangle_x : self.v_angle_x;
		face.x = qvne (self->headpos, glm::vec3 (0.0f, 0.0f, 0.0f)) ? self->v_viewangle.x : self->v_angle.x;
		// face_y = (fabs(out_x) + fabs(out_y) > 0.05) ? vectoyaw(out * -1) : self.v_angle_y;
		face.y = (qbi::fabs (out.x) + qbi::fabs (out.y)) > 0.0500000007f ? bi::vectoyaw (out * -1.0f) : self->v_angle.y;
		// self.angles = '0 1 0' * face_y;
		self.set (&qfields::angles, glm::vec3 (0.0f, 1.0f, 0.0f) * face.y);
		// self.fixangle = TRUE;
		self.set (&qfields::fixangle, 1.0f);
		// makevectors(face);
		bi::makevectors (face);
		// fwd = v_forward;
		fwd = G->v_forward;
		// self.movetype = MOVETYPE_NOCLIP;
		self.set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
		// self.velocity = '0 0 0';
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// setorigin(self, at - fwd * 14 - (eye - self.origin));
		bi::setorigin (self, (at - (fwd * 14.0f)) - (eye - self->origin));
		// b, at, ragdollcut(m, 5, b), ragdollcut(m, 5, b) * fwd * -1));
		v0 = bi::ragdollcut (Ent (m), 5.0f, b);
		t0 = qdot (bi::ragdollcut (Ent (m), 5.0f, b), fwd);
		qc::VR_Gore_Print (Str (
		    QI (bi::sprintf (qstr::limbtest_39_look_at_s_s, E (m)->classname.bits (), b, at, v0, t0 * -1.0f).bits ())));
		// return;
		return;
	}
	// entity h = vr_limb_last;
	h = G->vr_limb_last.ofs ();
	// if(h == world || h.classname != "vr_limb" || h.model == "" || h.vr_limb_end == '0 0 0')
	if ((h == G->world.ofs ()) || QCPP_SNE (E (h)->classname, qstr::vr_limb) || QCPP_SEQ (E (h)->model, qstr::empty) ||
	    qveq (E (h)->vr_limb_end, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// VR_Gore_Print("limbtest: 40 look: no limb thrown\n");
		qc::VR_Gore_Print (qstr::limbtest_40_look_no_limb_thrown);
		// return;
		return;
	}
	// vector best = '0 0 0';
	best = glm::vec3 (0.0f, 0.0f, 0.0f);
	// float bestDot = -2;
	bestDot = -2.0f;
	// vector ang = '0 0 0';
	ang = glm::vec3 (0.0f, 0.0f, 0.0f);
	// for(ang_x = -90; ang_x <= 90; ang_x = ang_x + 15)
	ang.x = -90.0f;
	for (;;)
	{
		frame.loop ();
		if (!(ang.x <= 90.0f))
			break;
		// for(ang_y = 0; ang_y < 360; ang_y = ang_y + 15)
		ang.y = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(ang.y < 360.0f))
				break;
			// float d = normalize(modelpoint(h, ang, h.vr_limb_end)) * fwd * -1;
			t0 = qdot (qbi::normalize (
			               bi::modelpoint (Ent (h), ang, qvr::box3d::limbEnd (PROG_TO_EDICT (h), E (h)->vr_limb_end))),
			           fwd);
			d = t0 * -1.0f;
			// if(d > bestDot)
			if (d > bestDot)
			{
				// bestDot = d;
				bestDot = d;
				// best = ang;
				best = ang;
			}
			// }
			ang.y = ang.y + 15.0f;
		}
		// }
		ang.x = ang.x + 15.0f;
	}
	// h.movetype = MOVETYPE_NONE;
	Ent (h).set (&qfields::movetype, qk::MOVETYPE_NONE);
	// h.velocity = '0 0 0';
	Ent (h).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// h.avelocity = '0 0 0';
	Ent (h).set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// h.vr_rigid = 0;
	Ent (h).set (&qfields::vr_rigid, 0.0f);
	// h.vr_spin = '0 0 0';
	Ent (h).set (&qfields::vr_spin, glm::vec3 (0.0f, 0.0f, 0.0f));
	// h.nextthink = time + 120;
	Ent (h).set (&qfields::nextthink, G->time + 120.0f);
	// h.angles = best;
	Ent (h).set (&qfields::angles, best);
	// setorigin(h, eye + fwd * 10 - modelpoint(h, best, h.vr_limb_end));
	v0 = eye + (fwd * 10.0f);
	bi::setorigin (Ent (h),
	               v0 - bi::modelpoint (Ent (h), best, qvr::box3d::limbEnd (PROG_TO_EDICT (h), E (h)->vr_limb_end)));
	// VR_Gore_Print(sprintf("limbtest: 40 look at %s's cap at %v (%.2f to the view)\n", h.model, eye + fwd * 10, bestDot));
	qc::VR_Gore_Print (Str (
	    QI (bi::sprintf (qstr::limbtest_40_look_at_s_s, E (h)->model.bits (), eye + (fwd * 10.0f), bestDot).bits ())));
	// };
}

// vr_limbs_test.qc:176
void VR_Limb_TestReport (Ent m, Str xWhat, float xCuts, float xPops, float xLimbs, float xFountains)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_TestReport);
	float t90;
	float t0, t1, t2, t5;
	int h;
	glm::vec3 parts;
	// vector parts = isragdoll(m) ? ragdollcut(m, 7) : '0 0 0';
	parts = bi::isragdoll (m) != 0.0f ? bi::ragdollcut (m, 7.0f) : glm::vec3 (0.0f, 0.0f, 0.0f);
	// vr_limb_cuts - xCuts, vr_limb_pops - xPops, xLimbs, VR_Limb_TestCount(), VR_Limb_TestFountains() - xFountains));
	t0 = G->vr_limb_cuts - xCuts;
	t1 = G->vr_limb_pops - xPops;
	t2 = qc::VR_Limb_TestCount ();
	t5 = qc::VR_Limb_TestFountains () - xFountains;
	qc::VR_Gore_Print (Str (
	    QI (bi::sprintf (qstr::limbtest_s_on_s_cut_g, xWhat, E (m)->classname.bits (), t0, t1, xLimbs, t2, t5).bits ())));
	// VR_Gore_Print(sprintf(", health %g ragdoll %g parts %g cut %g gib %g small gibs +%g\n", m.health, isragdoll(m), parts_z, parts_x,
	// m.vr_gib, VR_Limb_TestSmallGibs() - vr_limb_test_sgibs));
	t0 = bi::isragdoll (m);
	t90 = qc::VR_Limb_TestSmallGibs ();
	qc::VR_Gore_Print (Str (QI (
	    bi::sprintf (qstr::health_g_ragdoll_g_parts_g, E (m)->health, t0, parts.z, parts.x, E (m)->vr_gib, t90 - G->vr_limb_test_sgibs)
	        .bits ())));
	// if(vr_limb_cuts > xCuts && vr_limb_last != world)
	if ((G->vr_limb_cuts > xCuts) && (G->vr_limb_last != G->world))
	{
		// entity h = vr_limb_last;
		h = G->vr_limb_last.ofs ();
		// vlen(h.velocity), vlen(h.vr_spin), h.vr_gib, h.vr_rigid, h.solid));
		qc::VR_Gore_Print (Str (QI (
		    bi::sprintf (qstr::limbtest_limb_s_at_v_0f,
		                 E (h)->model.bits (),
		                 E (h)->origin,
		                 qbi::vlen (E (h)->velocity),
		                 qbi::vlen (E (h)->vr_spin),
		                 E (h)->vr_gib,
		                 E (h)->vr_rigid,
		                 E (h)->solid)
		        .bits ())));
	}
	// };
}

// vr_limbs_test.qc:191
// vr_limb_test 47: the nearest loose limb, 48: head, put on the main hand's weapon as a stab puts it on a blade, or a cut
// on an axe's edge (limbblade_test.py's; the hand is the mock headset's, so the client draws the blade where the server has
// it). 49: each piece on a blade in the player's hands: how far the blade runs from the flesh it went through.
static void limbBladeTest (int test)
{
	QCPP_VM ();
	const Ent p = game::self ();
	int best = 0;
	float bestD = 1e9f;
	for (int e = bi::findflags (G->world, fld::vr_gib, 1.0f).ofs (); e;
	     e = bi::findflags (Ent (e), fld::vr_gib, 1.0f).ofs ())
	{
		const glm::vec3 mid = E (e)->origin + bi::modelpoint (Ent (e),
		                                                      E (e)->angles,
		                                                      qvr::box3d::limbMid (PROG_TO_EDICT (e)) /
		                                                          qbi::max_ (E (e)->model_scale.x, 0.01f));
		if (test == 49)
		{
			if (E (e)->vr_skewer_p != p)
			{
				continue;
			}
			const float hand = E (e)->vr_skewer_hand;
			(void)qc::VR_Melee_Line (p, hand, qc::VR_Melee_Thing (p, hand));
			const glm::vec3 line = G->vr_mline_far - G->vr_mline_grip;
			const float along = qdot (E (e)->vr_skewer_c - G->vr_mline_grip, line) / qdot (line, line);
			const float off = qbi::vlen (E (e)->vr_skewer_c - (G->vr_mline_grip + line * along));
			glm::vec3 flesh = E (e)->vr_skewer_c;
			(void)qvr::box3d::limbFlesh (PROG_TO_EDICT (e), flesh);
			Con_Printf ("limbblade: %d on the blade in hand %d%s: its flesh %.2f units from its place there, that %.2f off the blade's line, %.2f along it\n",
			            NUM_FOR_EDICT (PROG_TO_EDICT (e)),
			            static_cast<int> (hand),
			            E (e)->vr_skewer_cut != 0.0f ? " (cut)" : "",
			            qbi::vlen (flesh - E (e)->vr_skewer_c),
			            off,
			            along);
			continue;
		}
		const bool limb = E (e)->vr_prop_mass > 0.0f && E (e)->vr_gib_healthmult < 1.5f && E (e)->model.id () &&
		                  QCPP_SEQ (E (e)->classname, qstr::vr_limb);
		const bool head = E (e)->vr_gib_healthmult >= 1.5f;
		const float d = qbi::vlen (mid - E (p)->origin);
		if ((test == 47 ? limb : head) && E (e)->vr_skewer_p == G->world && E (e)->carry_player == G->world && d < bestD)
		{
			best = e;
			bestD = d;
		}
	}
	if (test == 49)
	{
		return;
	}
	if (!best || !qc::VR_Melee_Line (p, 1.0f, qc::VR_Melee_Thing (p, 1.0f)))
	{
		Con_Printf ("limbblade: no %s lying about, or no blade in the main hand\n", test == 47 ? "limb" : "head");
		return;
	}
	const glm::vec3 grip = G->vr_mline_grip, tip = G->vr_mline_far, way = qbi::normalize (tip - grip);
	p.set (&qfields::mh_far, tip);
	p.set (&qfields::mh_grip, grip);
	const glm::vec3 at = tip - way * 2.0f;
	glm::vec3 flesh = E (best)->origin;
	(void)qvr::box3d::limbFlesh (PROG_TO_EDICT (best), flesh);
	bi::setorigin (Ent (best), E (best)->origin + at - flesh);
	const bool sword = qc::VR_Skewer_HasBlade (p, 1.0f) != 0.0f;
	const float on = sword ? qc::VR_Skewer_Blow (p, 1.0f, p, Ent (best), at, way, 10.0f, -1.0f)
	                       : qc::VR_Skewer_CutOn (Ent (best), G->world, p, 1.0f, at);
	Con_Printf ("limbblade: %s %d %s the %s\n",
	            test == 47 ? "limb" : "head",
	            NUM_FOR_EDICT (PROG_TO_EDICT (best)),
	            on != 0.0f ? "on" : "NOT on",
	            sword ? "blade" : "edge");
}

void VR_Limb_Test (float xTest)
{
	float t90, t95, t100, t101;
	int t93;
	QCPP_ENTERF (3520);
	float t3;
	float t4;
	float cuts, pops, limbs, fountains, b, all, oldLimb, k, won, i, nf, dup, top, topShare, wb, wp, hpBefore, gibBefore,
	    oldWeapon, cutOk, kind, mult, hp_77553, hit, ternary_77555, damage, cutN, popN, bodyKept, ok, hb, hyaw, lb,
	    ternary_77573, lpops, lrolls, clear, w, wa, most, j, n, step, pick, pool, ternary_77617, ok_77618, headOk,
	    ternary_77620, mapped, t0, t1;
	int m, ternary_77515, f, pc, e, o, line, ternary_77539, impact, shooter, oself, bolt, ternary_77596, ternary_77597,
	    e_77598, inSolid, h, lm, t, what, blast, t2;
	glm::vec3 parts, sp, hp, lp, at, animated, standing, la, bd, p, vel, at_77621, v0, v6;
	// float cuts = vr_limb_cuts;
	cuts = G->vr_limb_cuts;
	// float pops = vr_limb_pops;
	pops = G->vr_limb_pops;
	// float limbs = VR_Limb_TestCount();
	limbs = qc::VR_Limb_TestCount ();
	// float fountains = VR_Limb_TestFountains();
	fountains = qc::VR_Limb_TestFountains ();
	// vr_limb_test_sgibs = VR_Limb_TestSmallGibs();
	G->vr_limb_test_sgibs = qc::VR_Limb_TestSmallGibs ();
	// makevectors('0 1 0' * self.v_angle_y);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (G->self)->v_angle.y);
	// if(xTest == 8)
	if (xTest == 8.0f)
	{
		// float oldLimb = vr_decap_limb;
		oldLimb = G->vr_decap_limb;
		// vr_decap_by = world;
		G->vr_decap_by = G->world;
		// for(float k = 0; k < 2; k++)
		k = 0.0f;
		for (;;)
		{
			QCPP_LOOP ();
			if (!(k < 2.0f))
				break;
			// float won = 0;
			won = 0.0f;
			// for(float i = 0; i < 2000; i++)
			i = 0.0f;
			for (;;)
			{
				QCPP_LOOP ();
				if (!(i < 2000.0f))
					break;
				// vr_decap_limb = k ? 3 : -1;
				G->vr_decap_limb = k != 0.0f ? 3.0f : -1.0f;
				// vr_decap_chance = 0.5;
				G->vr_decap_chance = 0.5f;
				// vr_decap_why = "test";
				G->vr_decap_why = qstr::test;
				// won = won + VR_Decap_Roll(self);
				won = won + qc::VR_Decap_Roll (G->self);
				// }
				i = i + 1.0f;
			}
			// VR_Gore_Print(sprintf("limbtest: 8 %s at chance 0.5 x scale %g: %g of 2000 (%.3f)\n", k ? "limb" : "head",
			// cvar_hget(k ? cvarh_vr_limbs_chance_scale : cvarh_vr_decap_chance_scale), won, won / 2000));
			ternary_77515 = k != 0.0f ? qstr::limb.id () : qstr::head.id ();
			t90 = qbi::cvar_hget (k != 0.0f ? G->cvarh_vr_limbs_chance_scale : G->cvarh_vr_decap_chance_scale);
			qc::VR_Gore_Print (
			    Str (QI (bi::sprintf (qstr::limbtest_8_s_at_chance_0, ternary_77515, t90, won, won / 2000.0f).bits ())));
			// }
			k = k + 1.0f;
		}
		// vr_decap_limb = oldLimb;
		G->vr_decap_limb = oldLimb;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(xTest == 18)
	if (xTest == 18.0f)
	{
		// float nf = 0;
		nf = 0.0f;
		// for(entity f = find(world, classname, "vr_limb_fountain"); f; f = find(f, classname, "vr_limb_fountain"))
		f = bi::find (G->world, fld::classname, qstr::vr_limb_fountain).ofs ();
		for (;;)
		{
			QCPP_LOOP ();
			if (!f)
				break;
			// entity pc = f.owner;
			pc = E (f)->owner.ofs ();
			// vector sp = pc.origin + modelpoint(pc, pc.angles, f.vr_limb_end);
			v0 = E (pc)->origin;
			sp = v0 +
			     bi::modelpoint (Ent (pc), E (pc)->angles, qvr::box3d::limbEnd (PROG_TO_EDICT (pc), E (f)->vr_limb_end));
			// f.vr_limb_bone, time - f.ltime, f.wait, sp, vlen(sp - pc.origin)));
			bi::bprint (bi::sprintf (qstr::limbtest_18_fountain_of_s_joint,
			                         E (pc)->model.bits (),
			                         E (f)->vr_limb_bone,
			                         G->time - E (f)->ltime,
			                         E (f)->wait,
			                         sp,
			                         qbi::vlen (sp - E (pc)->origin)));
			// vlen(pc.velocity), pc.vr_prop_mass));
			bi::bprint (bi::sprintf (qstr::born_2f_from_the_stump_s,
			                         E (f)->dmg,
			                         E (pc)->origin,
			                         qbi::vlen (E (pc)->velocity),
			                         E (pc)->vr_prop_mass));
			// nf++;
			nf = nf + 1.0f;
			// }
			f = bi::find (Ent (f), fld::classname, qstr::vr_limb_fountain).ofs ();
		}
		// bprint(sprintf("limbtest: 18 %g fountains, %g drops thrown in all\n", nf, vr_limb_endspurts));
		bi::bprint (bi::sprintf (qstr::limbtest_18_g_fountains_g_drops, nf, G->vr_limb_endspurts));
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(xTest == 39 || xTest == 40)
	if ((xTest == 39.0f) || (xTest == 40.0f))
	{
		// VR_Limb_TestLookAtCut(xTest);
		qc::VR_Limb_TestLookAtCut (game::self (), xTest);
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(xTest == 19)
	if (xTest == 19.0f)
	{
		// for(entity e = nextent(world); e; e = nextent(e))
		e = bi::nextent (G->world).ofs ();
		for (;;)
		{
			QCPP_LOOP ();
			if (!e)
				break;
			// if(!(e.flags & FL_MONSTER) || e.vr_gib || ragdolllimbs(e, 0) == 0)
			t1 = E (e)->vr_gib;
			if ((!(float)((int)E (e)->flags & (int)qk::FL_MONSTER)) || t1 || (bi::ragdolllimbs (Ent (e), 0.0f) == 0.0f))
			{
				// continue;
				// float dup = FALSE;
			}
			else
			{
				dup = 0.0f;
				// for(entity o = nextent(world); o != e && !dup; o = nextent(o))
				o = bi::nextent (G->world).ofs ();
				for (;;)
				{
					QCPP_LOOP ();
					if (!((o != e) && (!dup)))
						break;
					// dup = ((o.flags & FL_MONSTER) && !o.vr_gib && (o.classname == e.classname) && (ragdolllimbs(o, 0) != 0));
					dup = (float)((int)E (o)->flags & (int)qk::FL_MONSTER) && !E (o)->vr_gib &&
					      QCPP_SEQ (E (o)->classname, E (e)->classname) && (bi::ragdolllimbs (Ent (o), 0.0f) != 0.0f);
					// }
					o = bi::nextent (Ent (o)).ofs ();
				}
				// if(dup)
				if (dup != 0.0f)
				{
					// continue;
					// vector hp = limbpiece(e, -1, 0);
				}
				else
				{
					hp = bi::limbpiece (Ent (e), -1.0f, 0.0f);
					// float top = VR_Limb_TopJoints(e);
					top = qc::VR_Limb_TopJoints (Ent (e));
					// float topShare = 0;
					topShare = 0.0f;
					// cvar_hget(cvarh_vr_limbs_mass_scale), hp_x, hp_z * 100);
					F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_limbs_mass_scale);
					line = bi::sprintf (qstr::limbtest_19_s_ragdoll_0f_kg,
					                    E (e)->classname.bits (),
					                    hp.y,
					                    F (OFS_RETURN),
					                    hp.x,
					                    hp.z * 100.0f)
					           .id ();
					// all = ragdolllimbs(e, 0);
					all = bi::ragdolllimbs (Ent (e), 0.0f);
					// for(b = 1; b < VR_LIMB_JOINTS; b++)
					b = 1.0f;
					for (;;)
					{
						QCPP_LOOP ();
						if (!(b < 24.0f))
							break;
						// if(all & VR_Limb_Bit(b))
						if ((float)((int)all & (int)qc::VR_Limb_Bit (b)))
						{
							// vector lp = limbpiece(e, b, 0);
							lp = bi::limbpiece (Ent (e), b, 0.0f);
							// line = strcat(line, sprintf(", %g%s %.1f kg %.1f%%", b, (top & VR_Limb_Bit(b)) ? "*" : "", lp_x, lp_z * 100));
							bi::sprintf (qstr::g_s_1f_kg_1f,
							             b,
							             (float)((int)top & (int)qc::VR_Limb_Bit (b)) ? qstr::star.id () : qstr::empty.id (),
							             lp.x,
							             lp.z * 100.0f);
							line = bi::strcat (Str (line), Str (QI (F (OFS_RETURN)))).id ();
							// topShare = topShare + ((top & VR_Limb_Bit(b)) ? lp_z : 0);
							topShare = topShare + ((float)((int)top & (int)qc::VR_Limb_Bit (b)) ? lp.z : 0.0f);
						}
						// }
						b = b + 1.0f;
					}
					// bprint(sprintf("%s; whole limbs (*) and head %.1f%% of it\n", line, (topShare + hp_z) * 100));
					bi::bprint (bi::sprintf (qstr::s_whole_limbs_and_head_1f, line, (topShare + hp.z) * 100.0f));
					// }
				}
			}
			e = bi::nextent (Ent (e)).ofs ();
		}
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(xTest >= 47 && xTest <= 49)
	if ((xTest >= 47.0f) && (xTest <= 49.0f))
	{
		limbBladeTest (static_cast<int> (xTest));
		QCPP_LEAVE ();
		return;
	}
	// if((xTest >= 30 && xTest <= 38) || (xTest >= 41 && xTest <= 46))
	if (((xTest >= 30.0f) && (xTest <= 38.0f)) || ((xTest >= 41.0f) && (xTest <= 46.0f)))
	{
		// VR_Limb_WearTest(xTest);
		qc::VR_Limb_WearTest (xTest);
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(xTest == 29)
	if (xTest == 29.0f)
	{
		// m = VR_Limb_TestTarget(0);
		m = qc::VR_Limb_TestTarget (game::self (), 0.0f).ofs ();
		// if(m == world)
		if (m == G->world.ofs ())
		{
			// bprint("limbtest: 29: no corpse with limbs near\n");
			bi::bprint (qstr::limbtest_29_no_corpse_with_limbs);
			// return;
			QCPP_LEAVE ();
			return;
		}
		// b = VR_Limb_TestBone(m);
		b = qc::VR_Limb_TestBone (Ent (m));
		// float wb = VR_Limb_WearPiece(m, limbplace(m, b, 3));
		wb = qc::VR_Limb_WearPiece (Ent (m), bi::limbplace (Ent (m), b, 3.0f));
		// b = wb > 0 ? wb : b;
		b = wb > 0.0f ? wb : b;
		// m.vr_limb_corpse_dmg[b], m.vr_limb_corpse_dmg[0], m.vr_limb_corpse_dmg[b] > 0 ? "PASS" : "FAIL"));
		t93 = game::at (G->vr_limb_corpse_dmg, b);
		t0 = QF (t93);
		t1 = QCPP_LOADF (m, game::at (G->vr_limb_corpse_dmg, b));
		ternary_77539 = t1 > 0.0f ? qstr::pass.id () : qstr::fail.id ();
		bi::bprint (bi::sprintf (qstr::limbtest_29_s_joint_g_stored,
		                         E (m)->classname.bits (),
		                         b,
		                         QCPP_LOADF (m, QI (t0)),
		                         E (m)->vr_limb_corpse_dmg_0_,
		                         ternary_77539));
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(xTest >= 24 && xTest <= 28)
	if ((xTest >= 24.0f) && (xTest <= 28.0f))
	{
		// m = VR_Limb_TestTarget(0);
		m = qc::VR_Limb_TestTarget (game::self (), 0.0f).ofs ();
		// if(m == world)
		if (m == G->world.ofs ())
		{
			// bprint("limbtest: corpse impact: no corpse with limbs near\n");
			bi::bprint (qstr::limbtest_corpse_impact_no_corpse_with);
			// return;
			QCPP_LEAVE ();
			return;
		}
		// b = VR_Limb_TestBone(m);
		b = qc::VR_Limb_TestBone (Ent (m));
		// vector at = limbplace(m, b, 3);
		at = bi::limbplace (Ent (m), b, 3.0f);
		// if(xTest == 28)
		if (xTest == 28.0f)
		{
			// float wp = VR_Limb_WearPiece(m, at);
			wp = qc::VR_Limb_WearPiece (Ent (m), at);
			// b = wp > 0 ? wp : b;
			b = wp > 0.0f ? wp : b;
		}
		// float hpBefore = m.vr_corpse_hp;
		hpBefore = E (m)->vr_corpse_hp;
		// float gibBefore = m.vr_gib;
		gibBefore = E (m)->vr_gib;
		// if(xTest == 27)
		if (xTest == 27.0f)
		{
			// float oldWeapon = VRGetEntWeapon(self, cVR_MainHand);
			oldWeapon = E (G->self)->weapon + (E (G->self)->weapon2 * 0.0f);
			// VRSetEntWeapon(self, cVR_MainHand, WID_AXE);
			qc::VRSetEntWeapon (G->self, qk::cVR_MainHand, WID_AXE);
			// VR_Decap_TestBlow(at, VR_MTHING_AXE, VR_MKIND_SLASH, 0.85, 0, 8);
			qc::VR_Decap_TestBlow (game::self (), at, qk::VR_MTHING_AXE, qk::VR_MKIND_SLASH, 0.850000024f, 0.0f, 8.0f);
			// float cutOk = VR_Limb_CorpseBlow(m, cVR_MainHand, at);
			cutOk = qc::VR_Limb_CorpseBlow (Ent (m), qk::cVR_MainHand, at);
			// VRSetEntWeapon(self, cVR_MainHand, oldWeapon);
			qc::VRSetEntWeapon (G->self, qk::cVR_MainHand, oldWeapon);
			// VR_Gore_Print(sprintf("limbtest: 27 axe corpse slash %g\n", cutOk));
			qc::VR_Gore_Print (Str (QI (bi::sprintf (qstr::limbtest_27_axe_corpse_slash_g, cutOk).bits ())));
			// else
			// entity impact = self;
		}
		else
		{
			impact = G->self.ofs ();
			// if(xTest == 26)
			if (xTest == 26.0f)
			{
				// impact = spawn();
				impact = bi::spawn ().ofs ();
				// impact.classname = "vr_limbtest_prop";
				QSETI (impact, fld::classname, 239515, qstr::vr_limbtest_prop.id ());
				// impact.vr_gib = TRUE; // a physical thing: QVR_CDMG_PROPS, as a thrown brick
				QSETF (impact, fld::vr_gib, 239517, 1.0f);
				// setorigin(impact, at);
				bi::setorigin (Ent (impact), at);
				// impact.velocity = v_forward * 300;
				QSETV3 (impact, fld::velocity, 239523, G->v_forward * 300.0f);
			}
			// float kind = xTest == 26 ? QVR_CDMG_PROPS : QVR_CDMG_BLUNT;
			kind = xTest == 26.0f ? qk::QVR_CDMG_PROPS : qk::QVR_CDMG_BLUNT;
			// float mult = VR_Corpse_DamageKindMult(kind);
			mult = qc::VR_Corpse_DamageKindMult (kind);
			// VR_Corpse_Parts(m);
			qc::VR_Corpse_Parts (Ent (m));
			// float hp = VR_Corpse_Health();
			hp_77553 = qc::VR_Corpse_Health ();
			// if(xTest == 25)
			if (xTest == 25.0f)
			{
				// at = limbplace(m, 0, 3); // pelvis surface: a torso hit, even with ten times the body's health
				at = bi::limbplace (Ent (m), 0.0f, 3.0f);
			}
			// for(float hit = 0; hit < ((xTest == 25 || xTest == 28) ? 1 : 2); hit++)
			hit = 0.0f;
			for (;;)
			{
				QCPP_LOOP ();
				ternary_77555 = (xTest == 25.0f) || float (xTest == 28.0f) ? 1.0f : 2.0f;
				if (!(hit < ternary_77555))
					break;
				// VR_Hit_Begin(xTest == 26 ? QVR_HITKIND_NONE : QVR_HITKIND_MELEE, -1, at, v_forward);
				qc::VR_Hit_Begin (xTest == 26.0f ? qk::QVR_HITKIND_NONE : qk::QVR_HITKIND_MELEE, -1.0f, at, G->v_forward);
				// float damage = hp * (xTest == 25 ? 10 : 0.6) * VR_Corpse_PositionalFactor(m) / max(0.001, mult);
				t2 = QI (hp_77553 * (xTest == 25.0f ? 10.0f : 0.600000024f));
				t2 = QI (QF (t2) * qc::VR_Corpse_PositionalFactor (Ent (m)));
				damage = QF (t2) / qbi::max_ (0.00100000005f, mult);
				// T_Damage(m, impact, self, damage);
				qc::T_Damage (Ent (m), Ent (impact), G->self, damage);
				// VR_Hit_End();
				qc::VR_Hit_End ();
				// }
				hit = hit + 1.0f;
			}
			// if(impact != self)
			if (impact != G->self.ofs ())
			{
				// remove(impact);
				bi::remove (Ent (impact));
			}
			// VR_Gore_Print(sprintf("limbtest: %g corpse hp %.1f -> %.1f, joint %g\n", xTest, hpBefore, m.vr_corpse_hp, b));
		}
		qc::VR_Gore_Print (
		    Str (QI (bi::sprintf (qstr::limbtest_g_corpse_hp_1f_1f, xTest, hpBefore, E (m)->vr_corpse_hp, b).bits ())));
		// VR_Limb_TestReport(m, "corpse impact", cuts, pops, limbs, fountains);
		qc::VR_Limb_TestReport (Ent (m), qstr::corpse_impact, cuts, pops, limbs, fountains);
		// float cutN = vr_limb_cuts - cuts;
		cutN = G->vr_limb_cuts - cuts;
		// float popN = vr_limb_pops - pops;
		popN = G->vr_limb_pops - pops;
		// float bodyKept = (m.vr_corpse_hp == hpBefore && m.vr_gib == gibBefore);
		bodyKept = (E (m)->vr_corpse_hp == hpBefore) && (E (m)->vr_gib == gibBefore);
		// if(xTest == 25)
		switch (qcpp_case (xTest))
		{
			case 25:
				// ok = m.vr_corpse_hp <= 0;
				ok = E (m)->vr_corpse_hp <= 0.0f;
				// else if(xTest == 27)
				break;
			case 27:
				// ok = (cutN == 1 && popN == 0 && bodyKept);
				ok = ((cutN == 1.0f) && (popN == 0.0f)) && bodyKept;
				// else if(xTest == 28)
				break;
			case 28:
				// ok = (cutN == 0 && popN == 0 && bodyKept && m.vr_limb_corpse_dmg[b] > 0);
				t3 = popN == 0.0f;
				t2 = QI (((cutN == 0.0f) && t3) && bodyKept);
				if (t2)
				{
					t3 = QCPP_LOADF (m, game::at (G->vr_limb_corpse_dmg, b));
					t3 = t3 > 0.0f;
				}
				ok = QF (t2) && t3;
				// else
				// ok = (popN == 1 && cutN == 0 && bodyKept);
				break;
			default:
				ok = ((popN == 1.0f) && (cutN == 0.0f)) && bodyKept;
				// bprint(sprintf("limbtest: %g corpse impact %s (cut %g popped %g, hp %.1f -> %.1f)\n", xTest, ok ? "PASS" : "FAIL",
				break;
		}
		// cutN, popN, hpBefore, m.vr_corpse_hp));
		bi::bprint (bi::sprintf (qstr::limbtest_g_corpse_impact_s_cut,
		                         xTest,
		                         ok != 0.0f ? qstr::pass.id () : qstr::fail.id (),
		                         cutN,
		                         popN,
		                         hpBefore,
		                         E (m)->vr_corpse_hp));
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(xTest == 22 || xTest == 23)
	if ((xTest == 22.0f) || (xTest == 23.0f))
	{
		// m = VR_Limb_TestTarget(1);
		m = qc::VR_Limb_TestTarget (game::self (), 1.0f).ofs ();
		// if(m == world)
		if (m == G->world.ofs ())
		{
			// bprint(sprintf("limbtest: %g: no living monster with limbs near\n", xTest));
			bi::bprint (bi::sprintf (qstr::limbtest_g_no_living_monster_with, xTest));
			// return;
			QCPP_LEAVE ();
			return;
		}
		// if(xTest == 22)
		if (xTest == 22.0f)
		{
			// m.frame = 17;
			QSETF (m, fld::frame, 239675, 17.0f);
			// m.think = SUB_Null;
			QSETI (m, fld::think, 239677, game::Fn (fnum::SUB_Null));
			// m.nextthink = 0;
			QSETF (m, fld::nextthink, 239679, 0.0f);
			// m.velocity = '0 0 0';
			QSETV3 (m, fld::velocity, 239681, glm::vec3 (0.0f, 0.0f, 0.0f));
			// bprint(sprintf("limbtest: 22 %s held in frame %g\n", m.classname, m.frame));
			bi::bprint (bi::sprintf (qstr::limbtest_22_s_held_in_frame, E (m)->classname.bits (), E (m)->frame));
			// return;
			QCPP_LEAVE ();
			return;
		}
		// float hb = ragdolllimbs(m, 3);
		hb = bi::ragdolllimbs (Ent (m), 3.0f);
		// vector animated = limbplace(m, hb, 3); // (a point on its head bone's surface, as its frame has it)
		animated = bi::limbplace (Ent (m), hb, 3.0f);
		// if(!VR_Decap_HeadZone(m))
		if (!QI (qc::VR_Decap_HeadZone (Ent (m))))
		{
			// bprint(sprintf("limbtest: 23 %s has no head zone\n", m.classname));
			bi::bprint (bi::sprintf (qstr::limbtest_23_s_has_no_head, E (m)->classname.bits ()));
			// return;
			QCPP_LEAVE ();
			return;
		}
		// float hyaw = m.angles_y * (3.14159265 / 180);
		hyaw = E (m)->angles.y * 0.0174532924f;
		// vector standing = m.origin + '1 0 0' * (cos(hyaw) * xHeadForward) + '0 1 0' * (sin(hyaw) * xHeadForward) +
		v0 = E (m)->origin;
		v0 = v0 + (glm::vec3 (1.0f, 0.0f, 0.0f) * (qbi::cos (hyaw) * G->xHeadForward));
		v0 = v0 + (glm::vec3 (0.0f, 1.0f, 0.0f) * (qbi::sin (hyaw) * G->xHeadForward));
		// VR_HeadSide('1 0 0' * cos(hyaw) + '0 1 0' * sin(hyaw)) + '0 0 1' * xHeadUp;
		v0 = v0 + qc::VR_HeadSide ((glm::vec3 (1.0f, 0.0f, 0.0f) * qbi::cos (hyaw)) +
		                           (glm::vec3 (0.0f, 1.0f, 0.0f) * qbi::sin (hyaw)));
		standing = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * G->xHeadUp);
		// m.classname, m.frame, animated, standing, vlen(animated - standing)));
		bi::bprint (bi::sprintf (qstr::limbtest_23_s_frame_g_its,
		                         E (m)->classname.bits (),
		                         E (m)->frame,
		                         animated,
		                         standing,
		                         qbi::vlen (animated - standing)));
		// VR_Decap_OnMeleeHead(m, animated, '0 0 0'), VR_Decap_OnMeleeHead(m, standing, '0 0 0'),
		t95 = qc::VR_Decap_OnMeleeHead (Ent (m), animated, glm::vec3 (0.0f, 0.0f, 0.0f));
		t2 = QI (t95);
		// VR_Decap_OnHead(m, animated, '0 0 0'), VR_Decap_OnHead(m, standing, '0 0 0')));
		t3 = qc::VR_Decap_OnMeleeHead (Ent (m), standing, glm::vec3 (0.0f, 0.0f, 0.0f));
		t4 = qc::VR_Decap_OnHead (Ent (m), animated, glm::vec3 (0.0f, 0.0f, 0.0f));
		F (OFS_RETURN) = qc::VR_Decap_OnHead (Ent (m), standing, glm::vec3 (0.0f, 0.0f, 0.0f));
		bi::bprint (bi::sprintf (qstr::limbtest_23_melee_beheading_zone, t2, t3, t4, F (OFS_RETURN)));
		// bprint(sprintf("; limb joint: animated %g, standing %g (head bone %g)\n", ragdolllimb(m, animated),
		// ragdolllimb(m, standing), hb));
		t2 = QI (bi::ragdolllimb (Ent (m), animated));
		bi::ragdolllimb (Ent (m), standing);
		bi::bprint (bi::sprintf (qstr::limb_joint_animated_g_standing_g, t2, F (OFS_RETURN), hb));
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(xTest == 20 || xTest == 21)
	if ((xTest == 20.0f) || (xTest == 21.0f))
	{
		// m = VR_Limb_TestTarget(1);
		m = qc::VR_Limb_TestTarget (game::self (), 1.0f).ofs ();
		// if(m == world)
		if (m == G->world.ofs ())
		{
			// bprint(sprintf("limbtest: %g: no living monster with limbs near\n", xTest));
			bi::bprint (bi::sprintf (qstr::limbtest_g_no_living_monster_with, xTest));
			// return;
			QCPP_LEAVE ();
			return;
		}
		// float lb = (xTest == 20) ? ragdolllimbs(m, 3) : VR_Limb_TestBone(m);
		if (xTest == 20.0f)
		{
			t2 = QI (bi::ragdolllimbs (Ent (m), 3.0f));
			ternary_77573 = QF (t2);
		}
		else
		{
			ternary_77573 = qc::VR_Limb_TestBone (Ent (m));
		}
		lb = ternary_77573;
		// vector la = (xTest == 20) ? limbplace(m, lb, 3) : limbplace(m, lb, 0);
		la = xTest == 20.0f ? bi::limbplace (Ent (m), lb, 3.0f) : bi::limbplace (Ent (m), lb, 0.0f);
		// float lpops = vr_decap_pops;
		lpops = G->vr_decap_pops;
		// float lrolls = vr_decap_rolls;
		lrolls = G->vr_decap_rolls;
		// m.health = 1;
		QSETF (m, fld::health, 239830, 1.0f);
		// entity shooter = spawn();
		shooter = bi::spawn ().ofs ();
		// shooter.classname = "monster_enforcer";
		QSETI (shooter, fld::classname, 239834, qstr::monster_enforcer.id ());
		// setorigin(shooter, la);
		bi::setorigin (Ent (shooter), la);
		// entity oself = self;
		oself = G->self.ofs ();
		// self = shooter;
		G->self = Ent (shooter);
		// entity bolt = LaunchLaser(shooter.origin, '1 0 0');
		bolt = qc::LaunchLaser (game::self (), E (shooter)->origin, glm::vec3 (1.0f, 0.0f, 0.0f)).ofs ();
		// self = bolt;
		G->self = Ent (bolt);
		// vector bd = '1 0 0';
		bd = glm::vec3 (1.0f, 0.0f, 0.0f);
		// float clear = FALSE;
		clear = 0.0f;
		// for(float w = 0; w < 10 && !clear; w++)
		w = 0.0f;
		for (;;)
		{
			QCPP_LOOP ();
			if (!((w < 10.0f) && (!clear)))
				break;
			// float wa = w * 0.785398;
			wa = w * 0.785398006f;
			// bd_x = (w < 8) ? cos(wa) : 0;
			bd.x = w < 8.0f ? qbi::cos (wa) : 0.0f;
			// bd_y = (w < 8) ? sin(wa) : 0;
			bd.y = w < 8.0f ? qbi::sin (wa) : 0.0f;
			// bd_z = (w < 8) ? 0 : ((w == 8) ? -1 : 1);
			bd.z = w < 8.0f ? 0.0f : (w == 8.0f ? -1.0f : 1.0f);
			// VR_TouchTrace(la - bd * 64, la + bd * 16);
			qc::VR_TouchTrace (game::self (), la - (bd * 64.0f), la + (bd * 16.0f));
			// clear = ((trace_ent == m) && ((xTest == 20) ? VR_Decap_OnHead(m, trace_endpos, bd) : (VR_Limb_At(m, trace_endpos) == lb && !VR_Decap_OnHead(m, trace_endpos, bd)
			clear = (G->trace_ent.ofs () == m) &&
			        (xTest == 20.0f ? qc::VR_Decap_OnHead (Ent (m), G->trace_endpos, bd)
			                        : ((qc::VR_Limb_At (Ent (m), G->trace_endpos) == lb) &&
			                           !qc::VR_Decap_OnHead (Ent (m), G->trace_endpos, bd)));
			// }
			w = w + 1.0f;
		}
		// setorigin(shooter, la - bd * 64);
		bi::setorigin (Ent (shooter), la - (bd * 64.0f));
		// setorigin(bolt, trace_endpos - bd * 2);
		bi::setorigin (Ent (bolt), G->trace_endpos - (bd * 2.0f));
		// bolt.velocity = bd * 600;
		QSETV3 (bolt, fld::velocity, 239926, bd * 600.0f);
		// other = m;
		G->other = Ent (m);
		// dprint(sprintf("limbtest: %g bolt going %v (%s): its line meets %s at %v (limb %g)\n", xTest, bd, clear ? "clear" : "no clear line",
		// trace_ent.classname, trace_endpos, ragdolllimb(m, trace_endpos)));
		ternary_77596 = clear != 0.0f ? qstr::clear.id () : qstr::no_clear_line.id ();
		bi::ragdolllimb (Ent (m), G->trace_endpos);
		bi::dprint (bi::sprintf (qstr::limbtest_g_bolt_going_v_s,
		                         xTest,
		                         bd,
		                         ternary_77596,
		                         E (G->trace_ent)->classname.bits (),
		                         G->trace_endpos,
		                         F (OFS_RETURN)));
		// Laser_Touch();
		qc::Laser_Touch ();
		// self = oself;
		G->self = Ent (oself);
		// remove(shooter);
		bi::remove (Ent (shooter));
		// (xTest == 20) ? "head" : "limb", lb, ragdolllimb(m, la), m.health));
		ternary_77597 = xTest == 20.0f ? qstr::head.id () : qstr::limb.id ();
		bi::ragdolllimb (Ent (m), la);
		bi::bprint (bi::sprintf (qstr::limbtest_g_laser_at_s_s,
		                         xTest,
		                         E (m)->classname.bits (),
		                         ternary_77597,
		                         lb,
		                         F (OFS_RETURN),
		                         E (m)->health));
		// bprint(sprintf(", head popped %g, limbs popped %g, rolls %g\n", vr_decap_pops - lpops, vr_limb_pops - pops,
		// vr_decap_rolls - lrolls));
		bi::bprint (bi::sprintf (qstr::head_popped_g_limbs_popped_g,
		                         G->vr_decap_pops - lpops,
		                         G->vr_limb_pops - pops,
		                         G->vr_decap_rolls - lrolls));
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(xTest == 17)
	if (xTest == 17.0f)
	{
		// for(entity e = find(world, classname, "vr_limb"); e; e = find(e, classname, "vr_limb"))
		e_77598 = bi::find (G->world, fld::classname, qstr::vr_limb).ofs ();
		for (;;)
		{
			QCPP_LOOP ();
			if (!e_77598)
				break;
			// string inSolid = "";
			inSolid = qstr::empty.id ();
			// if(pointcontents(e.origin) == CONTENT_SOLID)
			if (bi::pointcontents (E (e_77598)->origin) == qk::CONTENT_SOLID)
			{
				// inSolid = " (in the world's solid)";
				inSolid = qstr::in_the_world_s_solid.id ();
			}
			// VR_Gore_Print(sprintf("limbtest: 17 %s at %v, %.0f u/s%s\n", e.model, e.origin, vlen(e.velocity), inSolid));
			qc::VR_Gore_Print (Str (
			    QI (bi::sprintf (qstr::limbtest_17_s_at_v_0f,
			                     E (e_77598)->model.bits (),
			                     E (e_77598)->origin,
			                     qbi::vlen (E (e_77598)->velocity),
			                     inSolid)
			            .bits ())));
			// }
			e_77598 = bi::find (Ent (e_77598), fld::classname, qstr::vr_limb).ofs ();
		}
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(xTest == 16)
	if (xTest == 16.0f)
	{
		// m = VR_Limb_TestTarget(0);
		m = qc::VR_Limb_TestTarget (game::self (), 0.0f).ofs ();
		// if(m == world)
		if (m == G->world.ofs ())
		{
			// m = VR_Decap_TestTarget(FALSE);
			m = qc::VR_Decap_TestTarget (game::self (), 0.0f).ofs ();
		}
		// VR_Gore_Print(sprintf("limbtest: 16 %s's body at %.0f u/s (ragdoll %g)\n", m.classname, vlen(limbplace(m, 0, 2)), isragdoll(m)));
		F (OFS_RETURN) = qbi::vlen (bi::limbplace (Ent (m), 0.0f, 2.0f));
		t2 = QI (F (OFS_RETURN));
		bi::isragdoll (Ent (m));
		qc::VR_Gore_Print (
		    Str (QI (bi::sprintf (qstr::limbtest_16_s_s_body_at, E (m)->classname.bits (), t2, F (OFS_RETURN)).bits ())));
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(xTest == 14 || xTest == 15)
	if ((xTest == 14.0f) || (xTest == 15.0f))
	{
		// entity h = vr_limb_last;
		h = G->vr_limb_last.ofs ();
		// if(h == world || h.classname != "vr_limb")
		if ((h == G->world.ofs ()) || QCPP_SNE (E (h)->classname, qstr::vr_limb))
		{
			// VR_Gore_Print("limbtest: no limb thrown\n");
			qc::VR_Gore_Print (qstr::limbtest_no_limb_thrown_nl);
			// return;
			QCPP_LEAVE ();
			return;
		}
		// if(xTest == 14)
		if (xTest == 14.0f)
		{
			// setorigin(h, self.origin + v_forward * 16 + '0 0 8');
			bi::setorigin (Ent (h), (E (G->self)->origin + (G->v_forward * 16.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f));
			// h.velocity = '0 0 0';
			QSETV3 (h, fld::velocity, 240061, glm::vec3 (0.0f, 0.0f, 0.0f));
			// h.vr_spin = '0 0 0';
			QSETV3 (h, fld::vr_spin, 240063, glm::vec3 (0.0f, 0.0f, 0.0f));
			// h.movetype = MOVETYPE_NONE;
			QSETF (h, fld::movetype, 240065, qk::MOVETYPE_NONE);
			// h.vr_rigid = 0;
			QSETF (h, fld::vr_rigid, 240067, 0.0f);
			// VR_Gore_Print(sprintf("limbtest: 14 %s brought before you at %v (you at %v)\n", h.model, h.origin, self.origin));
			qc::VR_Gore_Print (Str (QI (
			    bi::sprintf (qstr::limbtest_14_s_brought_before_you, E (h)->model.bits (), E (h)->origin, E (G->self)->origin)
			        .bits ())));
			// return;
			QCPP_LEAVE ();
			return;
		}
		// h.carry_player != world, h.carry_player.classname, h.origin, min(vlen(VRGetHandPos(cVR_MainHand) - h.origin),
		t2 = QI (E (h)->carry_player != G->world);
		t3 = E (h)->carry_player.bits ();
		// vlen(VRGetHandPos(cVR_OffHand) - h.origin))));
		t4 = qbi::vlen (((E (G->self)->handpos * 1.0f) + (E (G->self)->offhandpos * 0.0f)) - E (h)->origin);
		t100 = qbi::min_ (t4,
		                  qbi::vlen (((E (G->self)->handpos * 0.0f) + (E (G->self)->offhandpos * 1.0f)) - E (h)->origin));
		qc::VR_Gore_Print (Str (QI (
		    bi::sprintf (qstr::limbtest_15_s_held_g_by, E (h)->model.bits (), t2, E (QI (t3))->classname.bits (), E (h)->origin, t100)
		        .bits ())));
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(xTest == 11)
	if (xTest == 11.0f)
	{
		// float most = cvar_hget(cvarh_vr_limbs_max);
		most = qbi::cvar_hget (G->cvarh_vr_limbs_max);
		// m = VR_Limb_TestTarget(-1);
		m = qc::VR_Limb_TestTarget (game::self (), -1.0f).ofs ();
		// if(m == world)
		if (m == G->world.ofs ())
		{
			// VR_Gore_Print("limbtest: 11: no monster near\n");
			qc::VR_Gore_Print (qstr::limbtest_11_no_monster_near_nl);
			// return;
			QCPP_LEAVE ();
			return;
		}
		// b = VR_Limb_TestBone(m);
		b = qc::VR_Limb_TestBone (Ent (m));
		// for(float j = 0; j < most * 2; j++)
		j = 0.0f;
		for (;;)
		{
			QCPP_LOOP ();
			if (!(j < (most * 2.0f)))
				break;
			// VR_Limb_Throw(m, limbmodel(m, b), b, self.origin + v_forward * 64 + '0 0 40' + v_right * (j * 4 - most * 4), '0 0 0',
			bi::limbmodel (Ent (m), b);
			v6 = (E (G->self)->origin + (G->v_forward * 64.0f)) + glm::vec3 (0.0f, 0.0f, 40.0f);
			// '0 0 50', '0 0 0');
			qc::VR_Limb_Throw (Ent (m),
			                   Str (QI (F (OFS_RETURN))),
			                   b,
			                   v6 + (G->v_right * ((j * 4.0f) - (most * 4.0f))),
			                   glm::vec3 (0.0f, 0.0f, 0.0f),
			                   glm::vec3 (0.0f, 0.0f, 50.0f),
			                   glm::vec3 (0.0f, 0.0f, 0.0f));
			// }
			j = j + 1.0f;
		}
		// VR_Gore_Print(sprintf("limbtest: 11 threw %g limbs, Most Limbs %g: %g lie about\n", most * 2, most, VR_Limb_TestCount()));
		t2 = QI (most * 2.0f);
		t101 = qc::VR_Limb_TestCount ();
		qc::VR_Gore_Print (Str (QI (bi::sprintf (qstr::limbtest_11_threw_g_limbs_most, t2, most, t101).bits ())));
		// return;
		QCPP_LEAVE ();
		return;
	}
	// m = VR_Limb_TestTarget((xTest == 2 || xTest == 3) ? 0 : ((xTest == 1 || xTest == 13) ? -1 : 1));
	m = qc::VR_Limb_TestTarget (game::self (),
	                            (xTest == 2.0f) || (xTest == 3.0f) ? 0.0f : ((xTest == 1.0f) || (xTest == 13.0f) ? -1.0f : 1.0f))
	        .ofs ();
	// if(m == world)
	if (m == G->world.ofs ())
	{
		// VR_Gore_Print(sprintf("limbtest: %g: no monster with limbs near\n", xTest));
		qc::VR_Gore_Print (Str (QI (bi::sprintf (qstr::limbtest_g_no_monster_with_limbs, xTest).bits ())));
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(xTest == 1)
	if (xTest == 1.0f)
	{
		// all = ragdolllimbs(m, 0);
		all = bi::ragdolllimbs (Ent (m), 0.0f);
		// float n = 0;
		n = 0.0f;
		// for(b = 1; b < VR_LIMB_JOINTS; b++)
		b = 1.0f;
		for (;;)
		{
			QCPP_LOOP ();
			if (!(b < 24.0f))
				break;
			// if(!(all & VR_Limb_Bit(b)))
			if (!((float)((int)all & (int)qc::VR_Limb_Bit (b))))
			{
				// continue;
				// string lm = limbmodel(m, b);
			}
			else
			{
				lm = bi::limbmodel (Ent (m), b).id ();
				// VR_Gore_Print(sprintf("limbtest: 1 %s limb %g: %s\n", m.classname, b, lm));
				qc::VR_Gore_Print (
				    Str (QI (bi::sprintf (qstr::limbtest_1_s_limb_g_s, E (m)->classname.bits (), b, lm).bits ())));
				// if(lm != "")
				if (QI (QCPP_SNE (lm, qstr::empty)))
				{
					// entity t = VR_Limb_Throw(m, lm, b, self.origin + self.view_ofs + v_forward * 48 + v_right * (n * 12 - 50) - '0 0 6', '0 0 0',
					v6 = E (G->self)->origin + E (G->self)->view_ofs;
					// '0 0 0', '0 0 0');
					t = qc::VR_Limb_Throw (Ent (m),
					                       Str (lm),
					                       b,
					                       ((v6 + (G->v_forward * 48.0f)) + (G->v_right * ((n * 12.0f) - 50.0f))) -
					                           glm::vec3 (0.0f, 0.0f, 6.0f),
					                       glm::vec3 (0.0f, 0.0f, 0.0f),
					                       glm::vec3 (0.0f, 0.0f, 0.0f),
					                       glm::vec3 (0.0f, 0.0f, 0.0f))
					        .ofs ();
					// t.movetype = MOVETYPE_NONE; // (they hang there to be looked at)
					QSETF (t, fld::movetype, 240234, qk::MOVETYPE_NONE);
					// t.vr_rigid = 0;
					QSETF (t, fld::vr_rigid, 240236, 0.0f);
					// n++;
					n = n + 1.0f;
				}
				// }
			}
			b = b + 1.0f;
		}
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(xTest == 13)
	if (xTest == 13.0f)
	{
		// all = ragdolllimbs(m, 0);
		all = bi::ragdolllimbs (Ent (m), 0.0f);
		// for(b = 1; b < VR_LIMB_JOINTS; b++)
		b = 1.0f;
		for (;;)
		{
			QCPP_LOOP ();
			if (!(b < 24.0f))
				break;
			// if(all & VR_Limb_Bit(b))
			t2 = QI ((float)((int)all & (int)qc::VR_Limb_Bit (b)));
			if (QF (t2) != 0.0f)
			{
				// vector p = limbplace(m, b, 3);
				p = bi::limbplace (Ent (m), b, 3.0f);
				// VR_Gore_Print(sprintf("limbtest: 13 %s limb %g middle %v maps to %g\n", m.classname, b, p, ragdolllimb(m, p)));
				bi::ragdolllimb (Ent (m), p);
				qc::VR_Gore_Print (Str (QI (
				    bi::sprintf (qstr::limbtest_13_s_limb_g_middle, E (m)->classname.bits (), b, p, F (OFS_RETURN)).bits ())));
			}
			// }
			b = b + 1.0f;
		}
		// return;
		QCPP_LEAVE ();
		return;
	}
	// vector vel = v_forward * 300;
	vel = G->v_forward * 300.0f;
	// if(xTest == 2 || xTest == 3)
	if ((xTest == 2.0f) || (xTest == 3.0f))
	{
		// for(float step = 0; step < 16; step++)
		step = 0.0f;
		for (;;)
		{
			QCPP_LOOP ();
			if (!(step < 16.0f))
				break;
			// all = ragdolllimbs(m, 0);
			all = bi::ragdolllimbs (Ent (m), 0.0f);
			// if(!all)
			if (!QI (all))
			{
				// break;
				break;
			}
			// float pick = -1;
			pick = -1.0f;
			// float pool = (xTest == 3) ? VR_Limb_TopJoints(m) : all;
			if (xTest == 3.0f)
			{
				t2 = QI (qc::VR_Limb_TopJoints (Ent (m)));
				ternary_77617 = QF (t2);
			}
			else
			{
				ternary_77617 = all;
			}
			pool = ternary_77617;
			// for(b = 1; b < VR_LIMB_JOINTS; b++)
			b = 1.0f;
			for (;;)
			{
				QCPP_LOOP ();
				if (!(b < 24.0f))
					break;
				// if(pool & VR_Limb_Bit(b))
				t2 = QI ((float)((int)pool & (int)qc::VR_Limb_Bit (b)));
				if (QF (t2) != 0.0f)
				{
					// pick = b;
					pick = b;
					// if(xTest == 3)
					if (xTest == 3.0f)
					{
						// break;
						break;
					}
					// }
				}
				b = b + 1.0f;
			}
			// float ok = VR_Limb_Cut(m, self, vel, QVR_DECAP_SWING, pick, FALSE);
			ok_77618 = qc::VR_Limb_Cut (Ent (m), G->self, vel, qk::QVR_DECAP_SWING, pick, 0.0f);
			// parts = ragdollcut(m, 7);
			parts = bi::ragdollcut (Ent (m), 7.0f);
			// parts_x, vr_limb_last.model));
			qc::VR_Gore_Print (Str (QI (
			    bi::sprintf (qstr::limbtest_g_cut_limb_g_g,
			                 xTest,
			                 pick,
			                 ok_77618,
			                 parts.z,
			                 parts.x,
			                 E (G->vr_limb_last)->model.bits ())
			        .bits ())));
			// if(!ok)
			if (!QI (ok_77618))
			{
				// break;
				break;
			}
			// }
			step = step + 1.0f;
		}
		// float headOk = VR_Decap_Allowed(m) ? VR_Decap_Cut(m, self, vel, QVR_DECAP_SWING) : 0;
		if (qc::VR_Decap_Allowed (Ent (m)) != 0.0f)
		{
			t2 = QI (qc::VR_Decap_Cut (Ent (m), G->self, vel, qk::QVR_DECAP_SWING));
			ternary_77620 = QF (t2);
		}
		else
		{
			ternary_77620 = 0.0f;
		}
		headOk = ternary_77620;
		// parts = ragdollcut(m, 7);
		parts = bi::ragdollcut (Ent (m), 7.0f);
		// ragdolllimbs(m, 0)));
		bi::ragdolllimbs (Ent (m), 0.0f);
		qc::VR_Gore_Print (
		    Str (QI (bi::sprintf (qstr::limbtest_g_done_head_g_parts, xTest, headOk, parts.z, F (OFS_RETURN)).bits ())));
		// VR_Limb_TestReport(m, "dismembered", cuts, pops, limbs, fountains);
		qc::VR_Limb_TestReport (Ent (m), qstr::dismembered, cuts, pops, limbs, fountains);
		// return;
		QCPP_LEAVE ();
		return;
	}
	// b = VR_Limb_TestBone(m);
	b = qc::VR_Limb_TestBone (Ent (m));
	// vector at = limbplace(m, b, 3); // (a point on its surface)
	at_77621 = bi::limbplace (Ent (m), b, 3.0f);
	// float mapped = ragdolllimb(m, at);
	mapped = bi::ragdolllimb (Ent (m), at_77621);
	// string what = "";
	what = qstr::empty.id ();
	// if(xTest == 10)
	if (xTest == 10.0f)
	{
		// what = "gibbed";
		what = qstr::gibbed.id ();
		// T_Damage(m, self, self, 1000);
		qc::T_Damage (Ent (m), G->self, G->self, 1000.0f);
		// else if(xTest == 9)
	}
	else if (xTest == 9.0f)
	{
		// what = "an explosion by a limb";
		what = qstr::an_explosion_by_a_limb.id ();
		// m.health = 1;
		QSETF (m, fld::health, 240401, 1.0f);
		// entity blast = spawn();
		blast = bi::spawn ().ofs ();
		// setorigin(blast, at + normalize(at - (m.origin + '0 0 8')) * 12);
		bi::setorigin (Ent (blast),
		               at_77621 + (qbi::normalize (at_77621 - (E (m)->origin + glm::vec3 (0.0f, 0.0f, 8.0f))) * 12.0f));
		// T_RadiusDamage(blast, self, 60, world);
		qc::T_RadiusDamage (Ent (blast), G->self, 60.0f, G->world);
		// remove(blast);
		bi::remove (Ent (blast));
		// else if(xTest == 6 || xTest == 7)
	}
	else if ((xTest == 6.0f) || (xTest == 7.0f))
	{
		// what = (xTest == 6) ? "a shotgun blast at a limb" : "a lightning bolt at a limb";
		what = xTest == 6.0f ? qstr::a_shotgun_blast_at_a_limb.id () : qstr::a_lightning_bolt_at_a_limb.id ();
		// m.health = 1;
		QSETF (m, fld::health, 240432, 1.0f);
		// if(VR_Limb_IsZombie(m))
		if (qc::VR_Limb_IsZombie (Ent (m)) != 0.0f)
		{
			// m.health = 60;
			QSETF (m, fld::health, 240438, 60.0f);
		}
		// VR_Decap_TestShot(xTest == 6 ? QVR_DECAP_SHOTGUN : QVR_DECAP_LIGHTNING, at);
		qc::VR_Decap_TestShot (xTest == 6.0f ? qk::QVR_DECAP_SHOTGUN : qk::QVR_DECAP_LIGHTNING, at_77621);
		// else if(xTest == 5)
	}
	else if (xTest == 5.0f)
	{
		// what = "a fist at a limb";
		what = qstr::a_fist_at_a_limb.id ();
		// m.health = 1;
		QSETF (m, fld::health, 240452, 1.0f);
		// VR_Decap_TestBlow(at, VR_MTHING_FIST, VR_MKIND_POMMEL, 0.7, 0, 8);
		qc::VR_Decap_TestBlow (game::self (), at_77621, qk::VR_MTHING_FIST, qk::VR_MKIND_POMMEL, 0.699999988f, 0.0f, 8.0f);
		// VR_Hit_Begin(QVR_HITKIND_MELEE, cVR_MainHand, at, normalize(at - self.origin));
		QSETV (OFS_RETURN, qbi::normalize (at_77621 - E (G->self)->origin));
		qc::VR_Hit_Begin (qk::QVR_HITKIND_MELEE, qk::cVR_MainHand, at_77621, QV (OFS_RETURN));
		// T_Damage_VRMelee(m, self, self, 30);
		qc::T_Damage_VRMelee (Ent (m), G->self, G->self, 30.0f);
		// VR_Hit_End();
		qc::VR_Hit_End ();
		// else
		// what = (xTest == 12) ? "a slash at a limb at full health" : "a sword's slash at a limb";
	}
	else
	{
		what = xTest == 12.0f ? qstr::a_slash_at_a_limb_at.id () : qstr::a_sword_s_slash_at_a.id ();
		// if(xTest != 12)
		if (xTest != 12.0f)
		{
			// m.health = 1;
			QSETF (m, fld::health, 240484, 1.0f);
		}
		// VR_Decap_TestBlow(at, VR_MTHING_SWORD, VR_MKIND_SLASH, 0.7, 0, 8);
		qc::VR_Decap_TestBlow (game::self (), at_77621, qk::VR_MTHING_SWORD, qk::VR_MKIND_SLASH, 0.699999988f, 0.0f, 8.0f);
		// VR_Hit_Begin(QVR_HITKIND_MELEE, cVR_MainHand, at, normalize(at - self.origin));
		QSETV (OFS_RETURN, qbi::normalize (at_77621 - E (G->self)->origin));
		qc::VR_Hit_Begin (qk::QVR_HITKIND_MELEE, qk::cVR_MainHand, at_77621, QV (OFS_RETURN));
		// T_Damage_VRMelee(m, self, self, (xTest == 12) ? 10 : 30);
		qc::T_Damage_VRMelee (Ent (m), G->self, G->self, xTest == 12.0f ? 10.0f : 30.0f);
		// VR_Hit_End();
		qc::VR_Hit_End ();
		// VR_Gore_Print(sprintf("limbtest: %g at limb %g (maps to %g)\n", xTest, b, mapped));
	}
	qc::VR_Gore_Print (Str (QI (bi::sprintf (qstr::limbtest_g_at_limb_g_maps, xTest, b, mapped).bits ())));
	// VR_Limb_TestReport(m, what, cuts, pops, limbs, fountains);
	qc::VR_Limb_TestReport (Ent (m), Str (what), cuts, pops, limbs, fountains);
	// };
	QCPP_LEAVE ();
	return;
}

// vr_limbs_test.qc:688
void VR_TestCut_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TestCut_Frame);
	float want;
	int pl;
	// float want = cvar_hget(cvarh_vr_test_cut);
	want = qbi::cvar_hget (G->cvarh_vr_test_cut);
	// if(want < 1)
	if (want < 1.0f)
	{
		// return;
		return;
	}
	// cvar_set("vr_test_cut", "0");
	bi::cvar_set (qstr::vr_test_cut, qstr::n0);
	// entity pl = VR_Player();
	pl = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(pl == world)
	if (pl == G->world.ofs ())
	{
		// return;
		return;
	}
	// entity oself = self;
	// self = pl;
	const SelfScope selfScope {Ent (pl)};
	// VR_TestCut(want);
	qc::VR_TestCut (want);
	// self = oself;
	// };
}

// vr_limbs_test.qc:707
void VR_TestCut (float want)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TestCut);
	float dead, n, b, b2, ok, t0;
	int m, ternary_77518, ternary_77519;
	glm::vec3 vel, at;
	// float dead = (want > 10);
	dead = want > 10.0f;
	// float n = dead ? (want - 10) : want;
	n = dead != 0.0f ? want - 10.0f : want;
	// entity m = VR_Limb_TestTarget(dead ? 0 : 1);
	m = qc::VR_Limb_TestTarget (game::self (), dead != 0.0f ? 0.0f : 1.0f).ofs ();
	// if(m == world)
	if (m == G->world.ofs ())
	{
		// bprint(sprintf("test cut: no %s monster with limbs near\n", dead ? "dead" : "live"));
		bi::bprint (bi::sprintf (qstr::test_cut_no_s_monster_with, dead != 0.0f ? qstr::dead.id () : qstr::live.id ()));
		// return;
		return;
	}
	// float b = -1;
	b = -1.0f;
	// float b2 = -1;
	b2 = -1.0f;
	// if(n == 8)
	if (n == 8.0f)
	{
		// b = ragdolllimbs(m, 3);
		b = bi::ragdolllimbs (Ent (m), 3.0f);
		// else if(n == 5)
	}
	else if (n == 5.0f)
	{
		// b = ragdolllimbs(m, 6, 2);
		b = bi::ragdolllimbs (Ent (m), 6.0f, 2.0f);
		// b2 = ragdolllimbs(m, 6, 3);
		b2 = bi::ragdolllimbs (Ent (m), 6.0f, 3.0f);
		// else
		// b = ragdolllimbs(m, 6, (n <= 4) ? (n - 1) : ((n == 6) ? 4 : 6));
	}
	else
	{
		b = bi::ragdolllimbs (Ent (m), 6.0f, n <= 4.0f ? n - 1.0f : (n == 6.0f ? 4.0f : 6.0f));
		// if(b <= 0)
	}
	if (b <= 0.0f)
	{
		// bprint(sprintf("test cut: %s has no such limb (%g)\n", m.classname, n));
		bi::bprint (bi::sprintf (qstr::test_cut_s_has_no_such, E (m)->classname.bits (), n));
		// return;
		return;
	}
	// makevectors('0 1 0' * self.v_angle_y);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (G->self)->v_angle.y);
	// vector vel = v_forward * 300;
	vel = G->v_forward * 300.0f;
	// if(dead)
	if (dead != 0.0f)
	{
		// ok = (n == 8) ? VR_Decap_Cut(m, self, vel, QVR_DECAP_SWING) : VR_Limb_Cut(m, self, vel, QVR_DECAP_SWING, b, FALSE);
		ok = n == 8.0f ? qc::VR_Decap_Cut (Ent (m), G->self, vel, qk::QVR_DECAP_SWING)
		               : qc::VR_Limb_Cut (Ent (m), G->self, vel, qk::QVR_DECAP_SWING, b, 0.0f);
		// else
		// vector at = limbplace(m, b, 3);
	}
	else
	{
		at = bi::limbplace (Ent (m), b, 3.0f);
		// m.health = 1;
		Ent (m).set (&qfields::health, 1.0f);
		// if(n == 8)
		if (n == 8.0f)
		{
			// ok = VR_Decap_Arm(m, self, at, vel, QVR_DECAP_SWING);
			ok = qc::VR_Decap_Arm (Ent (m), G->self, at, vel, qk::QVR_DECAP_SWING);
			// else
			// ok = VR_Limb_Arm(m, self, at, vel, QVR_DECAP_SWING, b);
		}
		else
		{
			ok = qc::VR_Limb_Arm (Ent (m), G->self, at, vel, qk::QVR_DECAP_SWING, b);
			// T_Damage(m, self, self, 20);
		}
		qc::T_Damage (Ent (m), G->self, G->self, 20.0f);
		// ok = (ok && (m.health <= 0) && isragdoll(m));
		t0 = ok && (E (m)->health <= 0.0f);
		if (QI (t0))
		{
			bi::isragdoll (Ent (m));
		}
		ok = t0 && F (OFS_RETURN);
		// if(ok && b2 > 0)
	}
	if (ok && (b2 > 0.0f))
	{
		// ok = VR_Limb_Cut(m, self, vel, QVR_DECAP_SWING, b2, FALSE);
		ok = qc::VR_Limb_Cut (Ent (m), G->self, vel, qk::QVR_DECAP_SWING, b2, 0.0f);
	}
	// bprint(sprintf("test cut: %s (%s) at %v: %g joint %g%s: %s\n", m.classname, dead ? "dead" : "live",
	// m.origin, n, b, (b2 > 0) ? sprintf(" and %g", b2) : "", ok ? "cut" : "NOT cut"));
	ternary_77518 = dead != 0.0f ? qstr::dead.id () : qstr::live.id ();
	if (b2 > 0.0f)
	{
		t0 = bi::sprintf (qstr::and_g, b2).bits ();
		ternary_77519 = QI (t0);
	}
	else
	{
		ternary_77519 = qstr::empty.id ();
	}
	bi::bprint (bi::sprintf (qstr::test_cut_s_s_at_v,
	                         E (m)->classname.bits (),
	                         ternary_77518,
	                         E (m)->origin,
	                         n,
	                         b,
	                         ternary_77519,
	                         ok != 0.0f ? qstr::cut.id () : qstr::not_cut.id ()));
	// };
}

// vr_limbs_test.qc:768
void VR_Limb_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_TestFrame);
	float ask;
	int p, oself;
	// VR_TestCut_Frame(); // (the active ragdolls' dismemberment tests: vr_test_cut)
	qc::VR_TestCut_Frame ();
	// float ask = cvar_hget(cvarh_vr_limb_test);
	ask = qbi::cvar_hget (G->cvarh_vr_limb_test);
	// if(!ask)
	if (!QI (ask))
	{
		// return;
		return;
	}
	// cvar_set("vr_limb_test", "0");
	bi::cvar_set (qstr::vr_limb_test, qstr::n0);
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(p == world)
	if (p == G->world.ofs ())
	{
		// return;
		return;
	}
	// entity oself = self;
	oself = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// if(cvar_hget(cvarh_vr_gore_test_crowd) > 0)
	if (qbi::cvar_hget (G->cvarh_vr_gore_test_crowd) > 0.0f)
	{
		// VR_Gore_TestCrowd(ask, FALSE);
		qc::VR_Gore_TestCrowd (ask, 0.0f);
		// self = oself;
		G->self = Ent (oself);
		// return;
		return;
	}
	// VR_Limb_Test(ask);
	qc::VR_Limb_Test (ask);
	// self = oself;
	G->self = Ent (oself);
	// };
}

// vr_limbs_test.qc:797
void VR_Gore_TestCrowd (float xTest, float xDecap)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gore_TestCrowd);
	float t1 = F (82835); // (read before written on a path: the VM's slot)
	float radius, cuts, pops, heads, headPops, n, t0;
	int m;
	// float radius = cvar_hget(cvarh_vr_gore_test_crowd);
	radius = qbi::cvar_hget (G->cvarh_vr_gore_test_crowd);
	// float cuts = vr_limb_cuts;
	cuts = G->vr_limb_cuts;
	// float pops = vr_limb_pops;
	pops = G->vr_limb_pops;
	// float heads = vr_decap_count;
	heads = G->vr_decap_count;
	// float headPops = vr_decap_pops;
	headPops = G->vr_decap_pops;
	// float n = 0;
	n = 0.0f;
	// vr_gore_test_quiet = TRUE;
	G->vr_gore_test_quiet = 1.0f;
	// for(entity m = nextent(world); m; m = nextent(m))
	m = bi::nextent (G->world).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!m)
			break;
		// if(!(m.flags & FL_MONSTER) || vlen(m.origin - self.origin) > radius)
		t0 = !(float)((int)E (m)->flags & (int)qk::FL_MONSTER);
		if (!QI (t0))
		{
			t1 = qbi::vlen (E (m)->origin - E (G->self)->origin) > radius;
		}
		if (t0 || t1)
		{
			// continue;
			// vr_gore_test_only = m;
		}
		else
		{
			G->vr_gore_test_only = Ent (m);
			// if(xDecap)
			if (xDecap != 0.0f)
			{
				// VR_Decap_Test(xTest);
				qc::VR_Decap_Test (xTest);
				// else
				// VR_Limb_Test(xTest);
			}
			else
			{
				qc::VR_Limb_Test (xTest);
				// n++;
			}
			n = n + 1.0f;
			// }
		}
		m = bi::nextent (Ent (m)).ofs ();
	}
	// vr_gore_test_only = world;
	G->vr_gore_test_only = G->world;
	// vr_gore_test_quiet = FALSE;
	G->vr_gore_test_quiet = 0.0f;
	// xDecap ? "vr_decap_test" : "vr_limb_test", xTest, n, radius, vr_limb_cuts - cuts, vr_limb_pops - pops,
	// vr_decap_count - heads));
	bi::bprint (bi::sprintf (qstr::goretest_crowd_s_g_on_g,
	                         xDecap != 0.0f ? qstr::vr_decap_test.id () : qstr::vr_limb_test.id (),
	                         xTest,
	                         n,
	                         radius,
	                         G->vr_limb_cuts - cuts,
	                         G->vr_limb_pops - pops,
	                         G->vr_decap_count - heads));
	// bprint(sprintf(" popped %g; limbs lying %g\n", vr_decap_pops - headPops, VR_Limb_TestCount()));
	t0 = G->vr_decap_pops - headPops;
	bi::bprint (bi::sprintf (qstr::popped_g_limbs_lying_g_nl, t0, qc::VR_Limb_TestCount ()));
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
