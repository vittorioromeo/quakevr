// vr_decap_test.cpp -- the game code of QuakeC's vr_decap_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/hip.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_decap_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int QVR_DECAP_SHOTGUN_ = 619;
constexpr int QVR_DECAP_SSG_ = 634;
constexpr int QVR_DECAP_LIGHTNING_ = 635;
constexpr int parm0 = 4;
constexpr int parm1 = 7;
constexpr int parm2 = 10;
constexpr int return_ = 1;
constexpr int VR_DECAP_PLAYER_LENGTH_ = 720;
constexpr int TRUE_ = 617;
constexpr int world = 30;
constexpr int v_forward = 59;
constexpr int xHeadForward = 12252;
constexpr int xHeadUp = 12253;
constexpr int cvarh_vr_decap_poptest_dist = 2202;
constexpr int self = 28;
constexpr int FALSE_ = 616;
constexpr int parm3 = 13;
constexpr int trace_startsolid = 69;
constexpr int trace_ent = 78;
constexpr int trace_fraction = 70;
constexpr int cvarh_vr_decap_poptest_body = 2201;
constexpr int cvarh_vr_decap_poptest_wid = 2204;
constexpr int parm4 = 16;
constexpr int parm5 = 19;
constexpr int parm6 = 22;
constexpr int parm7 = 25;
constexpr int time = 31;
constexpr int cvarh_vr_carry_throw_damage = 2040;
constexpr int vr_decap_pops = 14711;
constexpr int other = 29;
constexpr int vr_decap_rolls = 14777;
constexpr int cvarh_vr_decap_poptest_n = 2203;
constexpr int vr_poptest_spread = 14786;
constexpr int vr_decap_ent = 14695;
constexpr int vr_decap_time = 14697;
constexpr int vr_sgib_blastserial = 9241;
constexpr int vr_decap_chance = 14698;
} // namespace g
namespace fld
{
constexpr int angles_y = 20;
constexpr int origin = 10;
constexpr int view_ofs = 62;
constexpr int health = 48;
constexpr int takedamage = 59;
constexpr int velocity = 16;
constexpr int owner = 95;
constexpr int throwhit = 612;
constexpr int carry_thrown = 1107;
constexpr int throwdmgspeed = 617;
constexpr int classname = 28;
constexpr int netname = 74;
constexpr int vr_headless = 1043;
constexpr int vr_gib = 554;
constexpr int angles = 19;
constexpr int frame = 30;
constexpr int vr_decap_bserial = 2239;
constexpr int vr_decap_bn = 2245;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Decap_TestTarget = 3390;
constexpr int VR_Decap_TestBlow = 3391;
constexpr int VR_Decap_TestSweep = 3392;
constexpr int VR_Decap_TestShot = 3393;
constexpr int VR_Decap_TestBlastDamage = 3394;
constexpr int VR_Decap_TestHeads = 3395;
constexpr int VR_Decap_TestBluntBlow = 3397;
constexpr int VR_Decap_BluntTest = 3398;
constexpr int VR_Decap_Test = 3399;
constexpr int VR_Decap_TestFrame = 3400;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_blunt_body_blow {57823}; // "a blunt body blow"
constexpr game::StrImm a_blunt_head_blow {57723}; // "a blunt head blow"
constexpr game::StrImm a_grenade {54726}; // "a grenade"
constexpr game::StrImm a_hard_s_blow_0f_damage {57810}; // "a hard %s blow (%.0f damage, chance %.4f)"
constexpr game::StrImm a_headshot_on_a_corpse {57822}; // "a headshot on a corpse"
constexpr game::StrImm a_lightning_bolt_at_the_body {57831}; // "a lightning bolt at the body"
constexpr game::StrImm a_lightning_bolt_at_the_head {57828}; // "a lightning bolt at the head"
constexpr game::StrImm a_nail {57811}; // "a nail"
constexpr game::StrImm a_pommel_strike {57833}; // "a pommel strike"
constexpr game::StrImm a_rocket {54724}; // "a rocket"
constexpr game::StrImm a_shotgun_body_shot {57829}; // "a shotgun body shot"
constexpr game::StrImm a_shotgun_headshot {57825}; // "a shotgun headshot"
constexpr game::StrImm a_shotgun_headshot_not_killing {57830}; // "a shotgun headshot not killing"
constexpr game::StrImm a_slash_at_a_corpse_s {57820}; // "a slash at a corpse's head"
constexpr game::StrImm a_slash_at_full_health {57835}; // "a slash at full health"
constexpr game::StrImm a_slow_slash {57834}; // "a slow slash"
constexpr game::StrImm a_stab {57732}; // "a stab"
constexpr game::StrImm a_super_shotgun_headshot {57826}; // "a super shotgun headshot"
constexpr game::StrImm a_super_shotgun_headshot_overkill {57827}; // "a super shotgun headshot, overkill"
constexpr game::StrImm a_sword_s_slash {57839}; // "a sword's slash"
constexpr game::StrImm an_axe_s_chop_swept_into {57837}; // "an axe's chop swept into the upper chest"
constexpr game::StrImm an_axe_s_slash {57838}; // "an axe's slash"
constexpr game::StrImm an_axe_s_slash_swept_through {57836}; // "an axe's slash swept through the neck"
constexpr game::StrImm beheaded {57842}; // "beheaded"
constexpr game::StrImm body {57788}; // "body"
constexpr game::StrImm bodyshocktest_target_s_health_g_corpse {57816}; // "bodyshocktest: target=%s health=%g corpse=%g\n"
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm buttongibtest_small_rejected_g_large {57815}; // "buttongibtest: small_rejected=%g large_allowed=%g\n"
constexpr game::StrImm dead {54776}; // "dead"
constexpr game::StrImm decaptest_11_s_at_health_1 {57818}; // "decaptest: 11 %s at health 1\n"
constexpr game::StrImm decaptest_61_the_sweep_s_s {57840}; // "decaptest: 61 the sweep %s %s%s at %v\n"
constexpr game::StrImm decaptest_g_at_health_g_nl {57832}; // "decaptest: %g at health %g\n"
constexpr game::StrImm decaptest_g_no_s_monster_near {57817}; // "decaptest: %g: no %s monster near\n"
constexpr game::StrImm decaptest_g_s_on_s_s {57841}; // "decaptest: %g %s on %s: %s, health %g, headless %g"
constexpr game::StrImm decaptest_head_s_at_v_the {57845}; // "decaptest: head %s at %v (the neck %v), %.0f u/s %v"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm gib {54301}; // "gib"
constexpr game::StrImm gibbed {57819}; // "gibbed"
constexpr game::StrImm gremlingrabtest_held_g_nl {57814}; // "gremlingrabtest: held=%g\n"
constexpr game::StrImm grenade {53559}; // "grenade"
constexpr game::StrImm hard {57809}; // "hard"
constexpr game::StrImm headless_g_gibbed_g_health_g {57813}; // ", headless %g, gibbed %g, health %g\n"
constexpr game::StrImm knocked_down {53749}; // " (knocked down)"
constexpr game::StrImm live {57501}; // "live"
constexpr game::StrImm medium {55819}; // "medium"
constexpr game::StrImm misses {53853}; // "misses"
constexpr game::StrImm missile {55215}; // "missile"
constexpr game::StrImm mjolnir_s_head_blow {57824}; // "Mjolnir's head blow"
constexpr game::StrImm monster_gremlin {53518}; // "monster_gremlin"
constexpr game::StrImm monster_zombie {53635}; // "monster_zombie"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm nl {11808}; // "\n"
constexpr game::StrImm nl_2 {53510}; // "\n"
constexpr game::StrImm not_beheaded {57843}; // "not beheaded"
constexpr game::StrImm not_popped {57791}; // "not popped"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm popped {57770}; // "popped"
constexpr game::StrImm poptest_49_s_on_s_quad {57806}; // "poptest: 49 %s on %s (quad %g):"
constexpr game::StrImm poptest_g_no_live_monster_near {57785}; // "poptest: %g: no live monster near\n"
constexpr game::StrImm poptest_g_s_at_the_head {57812}; // "poptest: %g %s at the head of %s (quad %g): %s, rolled %g"
constexpr game::StrImm ragdoll_g_heads_g_g_popped {57844}; // ", ragdoll %g, heads %g -> %g, popped %g, gibbed %g\n"
constexpr game::StrImm s_0fm_s_0fdmg_chance_4f {57807}; // " %s %.0fm/s %.0fdmg chance %.4f armed %g popped %g rate %..."
constexpr game::StrImm soft {57808}; // "soft"
constexpr game::StrImm spike {55218}; // "spike"
constexpr game::StrImm spin_1f_rad_s_v_gib {57846}; // ", spin %.1f rad/s %v (gib %g, rigid %g)\n"
constexpr game::StrImm strikes {54456}; // "strikes"
constexpr game::StrImm the_chainsaw {57718}; // "the chainsaw"
constexpr game::StrImm the_chainsaw_at_a_corpse_s {57821}; // "the chainsaw at a corpse's head"
constexpr game::StrImm vr_decap_test {51872}; // "vr_decap_test"
constexpr game::StrImm vr_smallgib {55205}; // "vr_smallgib"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_decap_test.qc:165
void ArrayGet_lengths (float __indexg)
{
	QCPP_ENTERF (24867);
	constexpr int l_lengths = 77500;
	// float lengths[12] = {1, 2, 3, 3.5, 5, 7, 9, 11, 13, 14.5, 15, 25};
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 7.0f)
		{
			if (__indexg < 4.0f)
			{
				if (__indexg < 1.0f)
				{
					QCPP_RETURNG (l_lengths);
					return;
				}
				if (__indexg < 2.0f)
				{
					QCPP_RETURNG (l_lengths + 1);
					return;
				}
				if (__indexg < 3.0f)
				{
					QCPP_RETURNG (l_lengths + 2);
					return;
				}
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (l_lengths + 3);
				return;
			}
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG (l_lengths + 4);
				return;
			}
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG (l_lengths + 5);
				return;
			}
		}
		if (__indexg < 10.0f)
		{
			if (__indexg < 7.0f)
			{
				QCPP_RETURNG (l_lengths + 6);
				return;
			}
			if (__indexg < 8.0f)
			{
				QCPP_RETURNG (l_lengths + 7);
				return;
			}
			if (__indexg < 9.0f)
			{
				QCPP_RETURNG (l_lengths + 8);
				return;
			}
		}
		if (__indexg < 10.0f)
		{
			QCPP_RETURNG (l_lengths + 9);
			return;
		}
		if (__indexg < 11.0f)
		{
			QCPP_RETURNG (l_lengths + 10);
			return;
		}
		if (__indexg < 12.0f)
		{
			QCPP_RETURNG (l_lengths + 11);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 12.0f));
	QCPP_RETURNG (l_lengths + 11);
	return;
}


// vr_decap_test.qc:7
Ent VR_Decap_TestTarget (Ent self, float xLive)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_TestTarget);
	float bestDist, ternary, d, t0, t1;
	int ternary_77504 = I (77504); // (read before written on a path: the VM's slot)
	int best, e;
	// entity best = world;
	best = G->world.ofs ();
	// float bestDist = vr_gore_test_only != world ? 999999 : 400;
	if (G->vr_gore_test_only != G->world)
	{
		ternary = 999999.0f;
	}
	else
	{
		ternary = 400.0f;
	}
	bestDist = ternary;
	// for(entity e = nextent(world); e; e = nextent(e))
	e = bi::nextent (G->world).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(!(e.flags & FL_MONSTER) || e.vr_gib || e.vr_headless || (xLive ? e.health <= 0 : e.health > 0) ||
		t0 = (!(float)((int)E (e)->flags & (int)G->FL_MONSTER_)) || E (e)->vr_gib;
		t1 = E (e)->vr_headless;
		t0 = t0 || t1;
		if (!QI (t0))
		{
			if (xLive != 0.0f)
			{
				t1 = E (e)->health;
				ternary_77504 = QI (t1 <= 0.0f);
			}
			else
			{
				t1 = E (e)->health;
				ternary_77504 = QI (t1 > 0.0f);
			}
		}
		t0 = t0 || QF (ternary_77504);
		if (!QI (t0))
		{
			// (vr_gore_test_only != world && e != vr_gore_test_only))
			t1 = (G->vr_gore_test_only != G->world) && (e != G->vr_gore_test_only.ofs ());
		}
		if (t0 || t1)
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

// vr_decap_test.qc:30
void VR_Decap_TestBlow (Ent self, glm::vec3 xAt, float xThing, float xKind, float xF, float xAlong, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_TestBlow);
	float len;
	int b, t6;
	glm::vec3 toward, axis, eye, way, v, v0;
	// entity b = VR_Blow(cVR_MainHand);
	b = qc::VR_Blow (self, G->TRUE_).ofs ();
	// vector toward = xAt - self.origin;
	toward = xAt - self->origin;
	// toward_z = 0;
	toward.z = 0.0f;
	// toward = normalize(toward);
	toward = qbi::normalize (toward);
	// axis_x = -toward_y;
	axis.x = 0.0f - toward.y;
	// axis_y = toward_x;
	axis.y = toward.x;
	// axis_z = 0;
	axis.z = 0.0f;
	// float len = 30;
	len = 30.0f;
	// b.mh_thing = xThing;
	Ent (b).set (&qfields::mh_thing, xThing);
	// b.mh_wid = WID_SWORD;
	Ent (b).set (&qfields::mh_wid, 13.0f);
	// if(xThing == VR_MTHING_AXE)
	if (xThing == G->VR_ATT_DAGGER_)
	{
		// b.mh_wid = WID_AXE;
		Ent (b).set (&qfields::mh_wid, 2.0f);
		// else if(xThing == VR_MTHING_SAW)
	}
	else if (xThing == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// b.mh_wid = WID_CHAINSAW;
		Ent (b).set (&qfields::mh_wid, 14.0f);
	}
	// b.mh_kind = xKind;
	Ent (b).set (&qfields::mh_kind, xKind);
	// b.mh_speed = xSpeed;
	Ent (b).set (&qfields::mh_speed, xSpeed);
	// b.mh_free = 0;
	Ent (b).set (&qfields::mh_free, 0.0f);
	// b.mh_grip = xAt - axis * (len * xF);
	v0 = xAt - (axis * (len * xF));
	Ent (b).set (&qfields::mh_grip, v0);
	// b.mh_far = b.mh_grip + axis * len;
	Ent (b).set (&qfields::mh_far, E (b)->mh_grip + (axis * len));
	// b.mh_near = b.mh_grip - axis * 6;
	Ent (b).set (&qfields::mh_near, E (b)->mh_grip - (axis * 6.0f));
	// vector eye = self.origin + self.view_ofs;
	eye = self->origin + self->view_ofs;
	// b.mh_rgrip = VR_Blow_ToPlaySpace(b.mh_grip - eye) * (1 / VRMetersToUnits());
	v0 = qc::VR_Blow_ToPlaySpace (self, E (b)->mh_grip - eye);
	t6 = QI (1.0f / qc::VRMetersToUnits ());
	v0 = v0 * QF (t6);
	Ent (b).set (&qfields::mh_rgrip, v0);
	// b.mh_rfar = VR_Blow_ToPlaySpace(b.mh_far - eye) * (1 / VRMetersToUnits());
	v0 = qc::VR_Blow_ToPlaySpace (self, E (b)->mh_far - eye);
	t6 = QI (1.0f / qc::VRMetersToUnits ());
	v0 = v0 * QF (t6);
	Ent (b).set (&qfields::mh_rfar, v0);
	// b.mh_rnear = VR_Blow_ToPlaySpace(b.mh_near - eye) * (1 / VRMetersToUnits());
	v0 = qc::VR_Blow_ToPlaySpace (self, E (b)->mh_near - eye);
	t6 = QI (1.0f / qc::VRMetersToUnits ());
	v0 = v0 * QF (t6);
	Ent (b).set (&qfields::mh_rnear, v0);
	// vector way = normalize(toward * (1 - xAlong) + axis * xAlong);
	way = qbi::normalize ((toward * (1.0f - xAlong)) + (axis * xAlong));
	// vector v = VR_Blow_ToPlaySpace(way) * xSpeed;
	v = qc::VR_Blow_ToPlaySpace (self, way) * xSpeed;
	// b.mh_vgrip = v;
	Ent (b).set (&qfields::mh_vgrip, v);
	// b.mh_vfar = v;
	Ent (b).set (&qfields::mh_vfar, v);
	// b.mh_vnear = v;
	Ent (b).set (&qfields::mh_vnear, v);
	// b.mh_c_pos = xAt;
	Ent (b).set (&qfields::mh_c_pos, xAt);
	// b.mh_c_dir = way;
	Ent (b).set (&qfields::mh_c_dir, way);
	// b.mh_c_ent = world;
	Ent (b).set (&qfields::mh_c_ent, G->world);
	// b.mh_c_f = xF;
	Ent (b).set (&qfields::mh_c_f, xF);
	// b.mh_bfrom = 0;
	Ent (b).set (&qfields::mh_bfrom, 0.0f);
	// };
}

// vr_decap_test.qc:79
float VR_Decap_TestSweep (Ent self, Ent m, glm::vec3)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_TestSweep);
	float t1 = F (82770); // (read before written on a path: the VM's slot)
	float best, k, t, ternary, t0;
	int b;
	glm::vec3 way, p, v0, v1;
	// entity b = VR_Blow(cVR_MainHand);
	b = qc::VR_Blow (self, G->TRUE_).ofs ();
	// VR_Melee_LayoutOf(b);
	qc::VR_Melee_LayoutOf (Ent (b));
	// vector way = b.mh_c_dir;
	way = E (b)->mh_c_dir;
	// if(!VR_Blow_Strikable(m) || !VR_Melee_BoxTarget(m))
	t0 = !qc::VR_Blow_Strikable (self, m);
	if (!QI (t0))
	{
		t1 = !qc::VR_Melee_BoxTarget (m);
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// float best = 2;
	best = 2.0f;
	// for(float k = 0; k < vr_mpt_n; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < G->vr_mpt_n))
			break;
		// vector p = b.mh_grip + (b.mh_far - b.mh_grip) * vr_mpt_f[k];
		v0 = E (b)->mh_grip;
		v1 = E (b)->mh_far - E (b)->mh_grip;
		v1 = v1 * (qc::ArrayGet_vr_mpt_f (k), F (OFS_RETURN));
		p = v0 + v1;
		// float t = hitmodel_target(m) ? hitmodel_segment(m, p - way * 10, p + way * 10, VR_MELEE_RADIUS, HITCLASS_MELEE) : 0;
		t0 = bi::hitmodel_target (m) != 0.0f;
		if (QI (t0))
		{
			t0 = bi::hitmodel_segment (m, p - (way * 10.0f), p + (way * 10.0f), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, G->VR_ATT_DAGGER_);
			ternary = t0;
		}
		else
		{
			ternary = 0.0f;
		}
		t = ternary;
		// if(t >= 0 && t < best && VR_Melee_Strikes(vr_mpt_kind[k]))
		t0 = (t >= 0.0f) && (t < best);
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_Melee_Strikes ((qc::ArrayGet_vr_mpt_kind (k), F (OFS_RETURN)));
		}
		if (t0 && F (OFS_RETURN))
		{
			// best = t;
			best = t;
			// b.mh_c_pos = p - way * 10 + way * (20 * t);
			v0 = (p - (way * 10.0f)) + (way * (20.0f * t));
			Ent (b).set (&qfields::mh_c_pos, v0);
		}
		// }
		k = k + 1.0f;
	}
	// return best <= 1;
	return best <= 1.0f;
}

// vr_decap_test.qc:104
void VR_Decap_TestShot (float xWeapon, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_TestShot);
	float ternary, ternary_77516;
	glm::vec3 src, dir, spread, ternary_77513, v0;
	// vector src = self.origin + self.view_ofs;
	src = E (G->self)->origin + E (G->self)->view_ofs;
	// if(vr_gore_test_only != world)
	if (G->vr_gore_test_only != G->world)
	{
		// src = xAt + normalize(src - xAt) * 24; // (a crowd's: from just before it, not through the others)
		v0 = qbi::normalize (src - xAt) * 24.0f;
		src = xAt + v0;
	}
	// vector dir = normalize(xAt - src);
	dir = qbi::normalize (xAt - src);
	// VR_Hit_Begin(QVR_HITKIND_SHOT, cVR_MainHand, '0 0 0', dir);
	qc::VR_Hit_Begin (G->AID_LAVA_NAILS_, G->TRUE_, glm::vec3 (0.0f, 0.0f, 0.0f), dir);
	// vr_decap_weapon = xWeapon;
	G->vr_decap_weapon = xWeapon;
	// if(xWeapon == QVR_DECAP_LIGHTNING)
	if (xWeapon == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// self.damage_weapon = IT_LIGHTNING;
		game::self ().set (&qfields::damage_weapon, G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// LightningDamage(src, xAt + dir * 40, self, cvar_hget(cvarh_vr_dmg_lightning));
		v0 = xAt + (dir * 40.0f);
		qc::LightningDamage (src, v0, G->self, qbi::cvar_hget (G->cvarh_vr_dmg_lightning));
		// else
		// self.damage_weapon = IT_SHOTGUN;
	}
	else
	{
		game::self ().set (&qfields::damage_weapon, G->TRUE_);
		// vr_pellet_damage = cvar_hget(xWeapon == QVR_DECAP_SSG ? cvarh_vr_dmg_super_shotgun : cvarh_vr_dmg_shotgun);
		if (xWeapon == G->AID_LAVA_NAILS_)
		{
			ternary = G->cvarh_vr_dmg_super_shotgun;
		}
		else
		{
			ternary = G->cvarh_vr_dmg_shotgun;
		}
		G->vr_pellet_damage = qbi::cvar_hget (ternary);
		// vr_tracer_hand = cVR_MainHand;
		G->vr_tracer_hand = G->TRUE_;
		// vr_tracer_from = src;
		G->vr_tracer_from = src;
		// vector spread = '0 0 0';
		spread = glm::vec3 (0.0f, 0.0f, 0.0f);
		// if(vr_poptest_spread)
		if (G->vr_poptest_spread != 0.0f)
		{
			// spread = (xWeapon == QVR_DECAP_SSG) ? '0.035 0.025 0' : '0.01 0.01 0'; // (W_FireSuperShotgun's, W_FireShotgun's)
			if (xWeapon == G->AID_LAVA_NAILS_)
			{
				ternary_77513 = glm::vec3 (0.0350000001f, 0.0250000004f, 0.0f);
			}
			else
			{
				ternary_77513 = glm::vec3 (0.00999999978f, 0.00999999978f, 0.0f);
			}
			spread = ternary_77513;
		}
		// FireBulletsImpl(xWeapon == QVR_DECAP_SSG ? 14 : 6, dir, spread, src, 4096, FALSE);
		if (xWeapon == G->AID_LAVA_NAILS_)
		{
			ternary_77516 = 14.0f;
		}
		else
		{
			ternary_77516 = 6.0f;
		}
		qc::FireBulletsImpl (ternary_77516, dir, spread, src, 4096.0f, G->cVR_OffHand);
		// vr_pellet_damage = 0;
		G->vr_pellet_damage = 0.0f;
		// vr_decap_weapon = 0;
	}
	G->vr_decap_weapon = 0.0f;
	// VR_Hit_End();
	qc::VR_Hit_End ();
	// };
}

// vr_decap_test.qc:138
float VR_Decap_TestBlastDamage (float xWeapon)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_TestBlastDamage);
	float head, ternary, t0;
	// float head = cvar_hget(cvarh_vr_positional_damage) ? PositionalDamageFactor(1) : 1;
	t0 = qbi::cvar_hget (G->cvarh_vr_positional_damage) != 0.0f;
	if (QI (t0))
	{
		t0 = qc::PositionalDamageFactor (1.0f);
		ternary = t0;
	}
	else
	{
		ternary = 1.0f;
	}
	head = ternary;
	// if(xWeapon == QVR_DECAP_SSG)
	if (xWeapon == G->AID_LAVA_NAILS_)
	{
		// return 14 * cvar_hget(cvarh_vr_dmg_super_shotgun) * head;
		t0 = 14.0f * qbi::cvar_hget (G->cvarh_vr_dmg_super_shotgun);
		return t0 * head;
	}
	// return 6 * cvar_hget(cvarh_vr_dmg_shotgun) * head;
	t0 = 6.0f * qbi::cvar_hget (G->cvarh_vr_dmg_shotgun);
	return t0 * head;
}

// vr_decap_test.qc:149
float VR_Decap_TestHeads ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_TestHeads);
	float n, t0;
	int e;
	// float n = 0;
	n = 0.0f;
	// for(entity e = nextent(world); e; e = nextent(e))
	e = bi::nextent (G->world).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.vr_gib && e.gorging) // (a head: ThrowHead's, VR_Decap_ThrowHead's)
		t0 = E (e)->vr_gib;
		if (t0 && E (e)->gorging)
		{
			// n++;
			n = n + 1.0f;
		}
		// }
		e = bi::nextent (Ent (e)).ofs ();
	}
	// return n;
	return n;
}

// vr_decap_test.qc:162
void VR_Decap_PopTest (float p0)
{
	qcvm_t* const vm = qcvm;
	float* const qg = vm->globals;
	qcpp_parm (qg, OFS_PARM0, p0);
	QCCpp_EnterFn (vm, 3396);
	constexpr int l_locked_4905 = 77587;
	constexpr int l_xTest = 77499;
	constexpr int l_lengths = 77500;
	constexpr int l_w = 77512;
	constexpr int l_ternary = 77514;
	constexpr int l_ternary_77515 = 77515;
	constexpr int l_how = 77513;
	constexpr int l_sh = 77516;
	constexpr int l_ternary_77518 = 77518;
	constexpr int l_ternary_77519 = 77519;
	constexpr int l_share = 77517;
	constexpr int l_return = 1;
	constexpr int l_line = 77520;
	constexpr int l_i = 77521;
	constexpr int l_locked_4906 = 77588;
	constexpr int l_m = 77522;
	constexpr int l_locked_4919 = 77589;
	constexpr int l_locked_4928 = 77592;
	constexpr int l_at = 77523;
	constexpr int l_aim = 77526;
	constexpr int l_dist = 77529;
	constexpr int l_away = 77530;
	constexpr int l_away_z = 77532;
	constexpr int l_yaw0 = 77533;
	constexpr int l_eye = 77534;
	constexpr int l_clear = 77537;
	constexpr int l_k = 77538;
	constexpr int l_locked_4937 = 77595;
	constexpr int l_old = 77539;
	constexpr int l_range = 77542;
	constexpr int l_to = 77543;
	constexpr int l_dir = 77546;
	constexpr int l_vel = 77549;
	constexpr int l_thing = 77552;
	constexpr int l_wid = 77553;
	constexpr int l_oldSelf = 77554;
	constexpr int l_pops0 = 77555;
	constexpr int l_me = 77556;
	constexpr int l_ternary_77557 = 77557;
	constexpr int l_ternary_77558 = 77558;
	constexpr int l_ternary_77560 = 77560;
	constexpr int l_ternary_77561 = 77561;
	constexpr int l_weapon = 77559;
	constexpr int l_pops = 77562;
	constexpr int l_rolls = 77563;
	constexpr int l_ternary_77564 = 77564;
	constexpr int l_ternary_77565 = 77565;
	constexpr int l_ternary_77567 = 77567;
	constexpr int l_wpn = 77566;
	constexpr int l_n = 77568;
	constexpr int l_b = 77569;
	constexpr int l_armed = 77570;
	constexpr int l_popped = 77571;
	constexpr int l_sum = 77572;
	constexpr int l_morg = 77573;
	constexpr int l_mang = 77576;
	constexpr int l_mframe = 77579;
	constexpr int l_t = 77580;
	constexpr int l_ternary_77582 = 77582;
	constexpr int l_hp = 77581;
	constexpr int l_c = 77583;
	constexpr int l_won = 77584;
	constexpr int l_byp = 77585;
	constexpr int l_q = 77586;
	// if(xTest == 40)
	F (l_locked_4905) = F (l_xTest) == 40.0f;
	if (I (l_locked_4905))
	{
		// float lengths[12] = {1, 2, 3, 3.5, 5, 7, 9, 11, 13, 14.5, 15, 25};
		F (l_lengths) = 1.0f;
		F (l_lengths + 1) = 2.0f;
		F (l_lengths + 2) = 3.0f;
		F (l_lengths + 3) = 3.5f;
		F (l_lengths + 4) = 5.0f;
		F (l_lengths + 5) = 7.0f;
		F (l_lengths + 6) = 9.0f;
		F (l_lengths + 7) = 11.0f;
		F (l_lengths + 8) = 13.0f;
		F (l_lengths + 9) = 14.5f;
		F (l_lengths + 10) = 15.0f;
		F (l_lengths + 11) = 25.0f;
		// for(float w = 0; w < 3; ++w)
		F (l_w) = 0.0f;
		for (;;)
		{
			F (l_locked_4905) = F (l_w) < 3.0f;
			if (!I (l_locked_4905))
				break;
			// float how = (w == 0) ? QVR_DECAP_SHOTGUN : (w == 1) ? QVR_DECAP_SSG : QVR_DECAP_LIGHTNING;
			F (l_locked_4905) = F (l_w) == 0.0f;
			if (I (l_locked_4905))
			{
				I (l_ternary) = I (g::QVR_DECAP_SHOTGUN_);
			}
			else
			{
				F (l_locked_4905) = F (l_w) == 1.0f;
				if (I (l_locked_4905))
				{
					I (l_ternary_77515) = I (g::QVR_DECAP_SSG_);
				}
				else
				{
					I (l_ternary_77515) = I (g::QVR_DECAP_LIGHTNING_);
				}
				I (l_ternary) = I (l_ternary_77515);
			}
			I (l_how) = I (l_ternary);
			// for(float sh = 0; sh < 3; ++sh)
			F (l_sh) = 0.0f;
			for (;;)
			{
				F (l_locked_4905) = F (l_sh) < 3.0f;
				if (!I (l_locked_4905))
					break;
				// float share = (sh == 0) ? 1 : (sh == 1) ? 0.5 : 0.2;
				F (l_locked_4905) = F (l_sh) == 0.0f;
				if (I (l_locked_4905))
				{
					F (l_ternary_77518) = 1.0f;
				}
				else
				{
					F (l_locked_4905) = F (l_sh) == 1.0f;
					if (I (l_locked_4905))
					{
						F (l_ternary_77519) = 0.5f;
					}
					else
					{
						F (l_ternary_77519) = 0.200000003f;
					}
					I (l_ternary_77518) = I (l_ternary_77519);
				}
				I (l_share) = I (l_ternary_77518);
				// string line = sprintf("poptest: table %s share %.1f:", VR_Decap_HowName(how), share);
				I (g::parm0) = I (l_how);
				QCPP_CALL (230892, 1, qct::VR_Decap_HowName);
				I (g::parm0) = PR_SetEngineString ("poptest: table %s share %.1f:");
				I (g::parm1) = I (l_return);
				I (g::parm2) = I (l_share);
				QCPP_BUILTIN (230896, 3, 65); // sprintf
				I (l_line) = I (l_return);
				// for(float i = 0; i < 12; ++i)
				F (l_i) = 0.0f;
				for (;;)
				{
					F (l_locked_4905) = F (l_i) < 12.0f;
					if (!I (l_locked_4905))
						break;
					// line = strcat(line, sprintf(" %g=%.2f", lengths[i],
					I (g::parm0) = I (l_i);
					QCPP_CALL (230902, 1, qct::ArrayGet_lengths);
					// VR_Decap_PopChance(how, lengths[i] * VR_DECAP_PLAYER_LENGTH, share)));
					I (g::parm0) = I (l_i);
					I (l_locked_4905) = I (g::return_);
					QCPP_CALL (230905, 1, qct::ArrayGet_lengths);
					F (l_locked_4906) = F (l_return) * F (g::VR_DECAP_PLAYER_LENGTH_);
					I (g::parm0) = I (l_how);
					I (g::parm1) = I (l_locked_4906);
					I (g::parm2) = I (l_share);
					QCPP_CALL (230910, 3, qct::VR_Decap_PopChance);
					I (g::parm0) = PR_SetEngineString (" %g=%.2f");
					I (g::parm1) = I (l_locked_4905);
					I (g::parm2) = I (l_return);
					QCPP_BUILTIN (230914, 3, 65); // sprintf
					I (g::parm0) = I (l_line);
					I (g::parm1) = I (l_return);
					QCPP_BUILTIN (230917, 2, 9630); // strcat
					I (l_line) = I (l_return);
					// }
					F (l_i) = F (l_i) + 1.0f;
				}
				// bprint(strcat(line, "\n"));
				I (g::parm0) = I (l_line);
				I (g::parm1) = qstr::nl.id ();
				QCPP_BUILTIN (230923, 2, 9630); // strcat
				I (g::parm0) = I (l_return);
				QCPP_BUILTIN (230925, 1, 21); // bprint
				// }
				F (l_sh) = F (l_sh) + 1.0f;
			}
			// }
			F (l_w) = F (l_w) + 1.0f;
		}
		// return;
		QCPP_RETURN (0, 230930);
		return;
	}
	// entity m = VR_Decap_TestTarget(TRUE);
	I (g::parm0) = I (g::TRUE_);
	QCPP_CALL (230932, 1, qct::VR_Decap_TestTarget);
	I (l_m) = I (l_return);
	// if(m == world)
	F (l_locked_4905) = I (l_m) == I (g::world);
	if (I (l_locked_4905))
	{
		// bprint(sprintf("poptest: %g: no live monster near\n", xTest));
		I (g::parm0) = qstr::poptest_g_no_live_monster_near.id ();
		I (g::parm1) = I (l_xTest);
		QCPP_BUILTIN (230938, 2, 65); // sprintf
		I (g::parm0) = I (l_return);
		QCPP_BUILTIN (230940, 1, 21); // bprint
		// return;
		QCPP_RETURN (0, 230941);
		return;
	}
	// VR_Decap_HeadZone(m);
	I (g::parm0) = I (l_m);
	QCPP_CALL (230943, 1, qct::VR_Decap_HeadZone);
	// makevectors('0 1 0' * m.angles_y);
	I (l_locked_4905) = QCPP_LOAD (I (l_m), fld::angles_y);
	QCPP_MULVF (g::parm0, 53614, l_locked_4905);
	QCPP_BUILTIN (230946, 1, 2); // makevectors
	// vector at = m.origin + v_forward * xHeadForward + VR_HeadSide(v_forward) + '0 0 1' * xHeadUp;
	QCPP_LOADV (l_locked_4919, I (l_m), fld::origin);
	QCPP_MULVF (l_locked_4928, g::v_forward, g::xHeadForward);
	QCPP_VADD (l_locked_4919, l_locked_4919, l_locked_4928);
	QCPP_VSTORE (g::parm0, g::v_forward);
	QCPP_CALL (230951, 1, qct::VR_HeadSide);
	QCPP_VADD (l_locked_4919, l_locked_4919, l_return);
	QCPP_MULVF (l_locked_4928, 47852, g::xHeadUp);
	QCPP_VADD (l_at, l_locked_4919, l_locked_4928);
	// vector aim = at;
	QCPP_VSTORE (l_aim, l_at);
	// if(xTest == 44)
	F (l_locked_4905) = F (l_xTest) == 44.0f;
	if (I (l_locked_4905))
	{
		// aim = m.origin + '0 0 4';
		QCPP_LOADV (l_locked_4919, I (l_m), fld::origin);
		QCPP_VADD (l_aim, l_locked_4919, 53756);
	}
	// float dist = cvar_hget(cvarh_vr_decap_poptest_dist) * VR_DECAP_PLAYER_LENGTH;
	I (g::parm0) = I (g::cvarh_vr_decap_poptest_dist);
	QCPP_BUILTIN (230961, 1, 241); // cvar_hget
	F (l_dist) = F (l_return) * F (g::VR_DECAP_PLAYER_LENGTH_);
	// vector away = self.origin - at;
	QCPP_LOADV (l_locked_4919, I (g::self), fld::origin);
	QCPP_VSUB (l_away, l_locked_4919, l_at);
	// away_z = 0;
	F (l_away_z) = 0.0f;
	// float yaw0 = vectoyaw(away);
	QCPP_VSTORE (g::parm0, l_away);
	QCPP_BUILTIN (230967, 1, 12); // vectoyaw
	I (l_yaw0) = I (l_return);
	// vector eye = '0 0 0';
	QCPP_VSTORE (l_eye, 654); // '0 0 0'
	// float clear = FALSE;
	F (l_clear) = 0.0f;
	// for(float k = 0; k < 16; ++k)
	F (l_k) = 0.0f;
	for (;;)
	{
		F (l_locked_4905) = F (l_k) < 16.0f;
		if (!I (l_locked_4905))
			break;
		// makevectors('0 1 0' * (yaw0 + k * 22.5));
		F (l_locked_4905) = F (l_k) * 22.5f;
		F (l_locked_4905) = F (l_yaw0) + F (l_locked_4905);
		QCPP_MULVF (g::parm0, 53614, l_locked_4905);
		QCPP_BUILTIN (230977, 1, 2); // makevectors
		// eye = aim + v_forward * dist;
		QCPP_MULVF (l_locked_4919, g::v_forward, l_dist);
		QCPP_VADD (l_eye, l_aim, l_locked_4919);
		// traceline(eye, aim, FALSE, self); // (nothing in the way: no wall, no other monster, no training dummy)
		QCPP_VSTORE (g::parm0, l_eye);
		QCPP_VSTORE (g::parm1, l_aim);
		I (g::parm2) = I (g::FALSE_);
		I (g::parm3) = I (g::self);
		QCPP_BUILTIN (230984, 4, 15); // traceline
		// if(!trace_startsolid && (trace_ent == m || trace_fraction == 1))
		F (l_locked_4905) = !F (g::trace_startsolid);
		if (I (l_locked_4905))
		{
			F (l_locked_4906) = I (g::trace_ent) == I (l_m);
			F (l_locked_4937) = F (g::trace_fraction) == 1.0f;
			F (l_locked_4906) = F (l_locked_4906) || F (l_locked_4937);
		}
		F (l_locked_4905) = F (l_locked_4905) && F (l_locked_4906);
		if (I (l_locked_4905))
		{
			// clear = TRUE;
			I (l_clear) = I (g::TRUE_);
			// break;
			break;
		}
		// }
		F (l_k) = F (l_k) + 1.0f;
	}
	// if(!clear)
	if (!I (l_clear))
	{
		// bprint(sprintf("poptest: %g: no clear line %.0f units from it\n", xTest, dist));
		I (g::parm0) = PR_SetEngineString ("poptest: %g: no clear line %.0f units from it\n");
		I (g::parm1) = I (l_xTest);
		I (g::parm2) = I (l_dist);
		QCPP_BUILTIN (231000, 3, 65); // sprintf
		I (g::parm0) = I (l_return);
		QCPP_BUILTIN (231002, 1, 21); // bprint
		// return;
		QCPP_RETURN (0, 231003);
		return;
	}
	// vector old = self.origin;
	QCPP_LOADV (l_old, I (g::self), fld::origin);
	// setorigin(self, eye - self.view_ofs);
	QCPP_LOADV (l_locked_4919, I (g::self), fld::view_ofs);
	QCPP_VSUB (l_locked_4919, l_eye, l_locked_4919);
	I (g::parm0) = I (g::self);
	QCPP_VSTORE (g::parm1, l_locked_4919);
	QCPP_BUILTIN (231009, 2, 3); // setorigin
	// float range = vlen(at - eye);
	QCPP_VSUB (g::parm0, l_at, l_eye);
	QCPP_BUILTIN (231011, 1, 11); // vlen
	I (l_range) = I (l_return);
	// if(xTest == 47 || xTest == 48)
	F (l_locked_4905) = F (l_xTest) == 47.0f;
	F (l_locked_4906) = F (l_xTest) == 48.0f;
	F (l_locked_4905) = F (l_locked_4905) || F (l_locked_4906);
	if (I (l_locked_4905))
	{
		// vector to = at;
		QCPP_VSTORE (l_to, l_at);
		// if(cvar_hget(cvarh_vr_decap_poptest_body))
		I (g::parm0) = I (g::cvarh_vr_decap_poptest_body);
		QCPP_BUILTIN (231019, 1, 241); // cvar_hget
		F (l_locked_4905) = F (l_return) != 0.0f;
		if (I (l_locked_4905))
		{
			// to = m.origin + '0 0 4';
			QCPP_LOADV (l_locked_4919, I (l_m), fld::origin);
			QCPP_VADD (l_to, l_locked_4919, 53756);
		}
		// vector dir = normalize(to - eye);
		QCPP_VSUB (g::parm0, l_to, l_eye);
		QCPP_BUILTIN (231025, 1, 8); // normalize
		QCPP_VSTORE (l_dir, l_return);
		// vector vel = dir * 16 * VRMetersToUnits();
		QCPP_MULVF (l_locked_4919, l_dir, 621);
		QCPP_CALL (231028, 0, qct::VRMetersToUnits);
		QCPP_MULVF (l_vel, l_locked_4919, l_return);
		// entity thing = world;
		I (l_thing) = I (g::world);
		// m.health = 1;
		I (l_locked_4905) = QCPP_ADDRESS (I (l_m), fld::health, 231031);
		QCPP_STOREP (I (l_locked_4905), I (617));
		// if(xTest == 47)
		F (l_locked_4905) = F (l_xTest) == 47.0f;
		if (I (l_locked_4905))
		{
			// float wid = cvar_hget(cvarh_vr_decap_poptest_wid);
			I (g::parm0) = I (g::cvarh_vr_decap_poptest_wid);
			QCPP_BUILTIN (231036, 1, 241); // cvar_hget
			I (l_wid) = I (l_return);
			// thing = CreateThrownWeapon(self, wid, 0, WeaponInst_New(0), to - dir * 2, vectoangles(dir), vel, '0 0 0',
			F (g::parm0) = 0.0f;
			QCPP_CALL (231039, 1, qct::WeaponInst_New);
			QCPP_MULVF (l_locked_4919, l_dir, 618);
			QCPP_VSUB (l_locked_4919, l_to, l_locked_4919);
			QCPP_VSTORE (g::parm0, l_dir);
			I (l_locked_4905) = I (g::return_);
			QCPP_BUILTIN (231044, 1, 44); // vectoangles
			// FALSE, TRUE, WeaponIdToThrowDamage(wid));
			I (g::parm0) = I (l_wid);
			QCPP_VSTORE (l_locked_4928, g::return_);
			QCPP_CALL (231047, 1, qct::WeaponIdToThrowDamage);
			I (g::parm0) = I (g::self);
			I (g::parm1) = I (l_wid);
			F (g::parm2) = 0.0f;
			I (g::parm3) = I (l_locked_4905);
			QCPP_VSTORE (g::parm4, l_locked_4919);
			QCPP_VSTORE (g::parm5, l_locked_4928);
			QCPP_VSTORE (g::parm6, l_vel);
			QCPP_VSTORE (g::parm7, 654); // '0 0 0'
			I (54559) = I (g::FALSE_);
			I (54562) = I (g::TRUE_);
			I (54605) = I (l_return);
			QCPP_CALL (231059, 8, qc::CreateThrownWeapon);
			I (l_thing) = I (l_return);
			// else
			// entity oldSelf = self;
		}
		else
		{
			I (l_oldSelf) = I (g::self);
			// self = spawn();
			QCPP_BUILTIN (231063, 0, 13); // spawn
			I (g::self) = I (l_return);
			// setorigin(self, to - dir * 2);
			QCPP_MULVF (l_locked_4919, l_dir, 618);
			QCPP_VSUB (l_locked_4919, l_to, l_locked_4919);
			I (g::parm0) = I (g::self);
			QCPP_VSTORE (g::parm1, l_locked_4919);
			QCPP_BUILTIN (231069, 2, 3); // setorigin
			// misc_explobox();
			QCPP_CALL (231070, 0, qct::misc_explobox);
			// thing = self;
			I (l_thing) = I (g::self);
			// self = oldSelf;
			I (g::self) = I (l_oldSelf);
			// thing.takedamage = DAMAGE_NO; // (never blows up)
			I (l_locked_4905) = QCPP_ADDRESS (I (l_thing), fld::takedamage, 231073);
			QCPP_STOREP (I (l_locked_4905), I (616));
			// setorigin(thing, to - dir * 2);
			QCPP_MULVF (l_locked_4919, l_dir, 618);
			QCPP_VSUB (l_locked_4919, l_to, l_locked_4919);
			I (g::parm0) = I (l_thing);
			QCPP_VSTORE (g::parm1, l_locked_4919);
			QCPP_BUILTIN (231079, 2, 3); // setorigin
			// thing.velocity = vel;
			I (l_locked_4905) = QCPP_ADDRESS (I (l_thing), fld::velocity, 231080);
			QCPP_STOREPV (I (l_locked_4905), l_vel);
			// thing.owner = self;
			I (l_locked_4905) = QCPP_ADDRESS (I (l_thing), fld::owner, 231082);
			QCPP_STOREP (I (l_locked_4905), I (g::self));
			// thing.throwhit = QVR_THROWHIT_NEVER_HIT;
			I (l_locked_4905) = QCPP_ADDRESS (I (l_thing), fld::throwhit, 231084);
			QCPP_STOREP (I (l_locked_4905), I (616));
			// thing.carry_thrown = time;
			I (l_locked_4905) = QCPP_ADDRESS (I (l_thing), fld::carry_thrown, 231086);
			QCPP_STOREP (I (l_locked_4905), I (g::time));
			// thing.throwdmgspeed = 700 * VRMetersToUnits() / 120; // (as VR_Carry_Release throws it)
			QCPP_CALL (231088, 0, qct::VRMetersToUnits);
			F (l_locked_4905) = 700.0f * F (l_return);
			F (l_locked_4905) = F (l_locked_4905) / 120.0f;
			I (l_locked_4906) = QCPP_ADDRESS (I (l_thing), fld::throwdmgspeed, 231091);
			QCPP_STOREP (I (l_locked_4906), I (l_locked_4905));
			// SetThrownWeaponBaseDamage(thing, cvar_hget(cvarh_vr_carry_throw_damage));
			I (g::parm0) = I (g::cvarh_vr_carry_throw_damage);
			QCPP_BUILTIN (231094, 1, 241); // cvar_hget
			I (g::parm0) = I (l_thing);
			I (g::parm1) = I (l_return);
			QCPP_CALL (231097, 2, qct::SetThrownWeaponBaseDamage);
			// float pops0 = vr_decap_pops;
		}
		I (l_pops0) = I (g::vr_decap_pops);
		// entity me = self;
		I (l_me) = I (g::self);
		// self = thing;
		I (g::self) = I (l_thing);
		// other = m;
		I (g::other) = I (l_m);
		// if(xTest == 47)
		F (l_locked_4905) = F (l_xTest) == 47.0f;
		if (I (l_locked_4905))
		{
			// forcegrabbable_touch();
			QCPP_CALL (231104, 0, qct::forcegrabbable_touch);
			// else
			// VR_SolidProp_Impact(16);
		}
		else
		{
			F (g::parm0) = 16.0f;
			QCPP_CALL (231107, 1, qct::VR_SolidProp_Impact);
			// self = me;
		}
		I (g::self) = I (l_me);
		// VR_Thrown_Mass(thing), cvar_hget(cvarh_vr_decap_poptest_body) ? "body" : "head", m.classname));
		I (g::parm0) = I (l_thing);
		QCPP_CALL (231110, 1, qct::VR_Thrown_Mass);
		I (g::parm0) = I (g::cvarh_vr_decap_poptest_body);
		I (l_locked_4905) = I (g::return_);
		QCPP_BUILTIN (231113, 1, 241); // cvar_hget
		F (l_locked_4906) = F (l_return) != 0.0f;
		if (I (l_locked_4906))
		{
			I (l_ternary_77557) = qstr::body.id ();
		}
		else
		{
			I (l_ternary_77557) = I (57789); // "head"
		}
		I (g::parm2) = QCPP_LOAD (I (l_thing), fld::classname);
		I (g::parm3) = QCPP_LOAD (I (l_thing), fld::netname);
		I (g::parm6) = QCPP_LOAD (I (l_m), fld::classname);
		I (g::parm0) = PR_SetEngineString ("poptest: %g %s (%s, %.1f kg) thrown at the %s of %s: ");
		I (g::parm1) = I (l_xTest);
		I (g::parm4) = I (l_locked_4905);
		I (g::parm5) = I (l_ternary_77557);
		QCPP_BUILTIN (231126, 7, 65); // sprintf
		I (g::parm0) = I (l_return);
		QCPP_BUILTIN (231128, 1, 21); // bprint
		// bprint(sprintf("%s, headless %g, gibbed %g, health %g\n", (vr_decap_pops > pops0) ? "popped" : "not popped",
		F (l_locked_4905) = F (g::vr_decap_pops) > F (l_pops0);
		if (I (l_locked_4905))
		{
			I (l_ternary_77558) = qstr::popped.id ();
		}
		else
		{
			I (l_ternary_77558) = I (57791); // "not popped"
			// m.vr_headless, m.vr_gib, m.health));
		}
		I (g::parm2) = QCPP_LOAD (I (l_m), fld::vr_headless);
		I (g::parm3) = QCPP_LOAD (I (l_m), fld::vr_gib);
		I (g::parm4) = QCPP_LOAD (I (l_m), fld::health);
		I (g::parm0) = PR_SetEngineString ("%s, headless %g, gibbed %g, health %g\n");
		I (g::parm1) = I (l_ternary_77558);
		QCPP_BUILTIN (231139, 5, 65); // sprintf
		I (g::parm0) = I (l_return);
		QCPP_BUILTIN (231141, 1, 21); // bprint
		// remove(thing);
		I (g::parm0) = I (l_thing);
		QCPP_BUILTIN (231143, 1, 14); // remove
		// else if(xTest >= 41 && xTest <= 44)
	}
	else
	{
		F (l_locked_4905) = F (l_xTest) >= 41.0f;
		F (l_locked_4906) = F (l_xTest) <= 44.0f;
		F (l_locked_4905) = F (l_locked_4905) && F (l_locked_4906);
		if (I (l_locked_4905))
		{
			// float weapon = (xTest == 41) ? QVR_DECAP_SHOTGUN : (xTest == 43) ? QVR_DECAP_LIGHTNING : QVR_DECAP_SSG;
			F (l_locked_4905) = F (l_xTest) == 41.0f;
			if (I (l_locked_4905))
			{
				I (l_ternary_77560) = I (g::QVR_DECAP_SHOTGUN_);
			}
			else
			{
				F (l_locked_4905) = F (l_xTest) == 43.0f;
				if (I (l_locked_4905))
				{
					I (l_ternary_77561) = I (g::QVR_DECAP_LIGHTNING_);
				}
				else
				{
					I (l_ternary_77561) = I (g::QVR_DECAP_SSG_);
				}
				I (l_ternary_77560) = I (l_ternary_77561);
			}
			I (l_weapon) = I (l_ternary_77560);
			// m.health = 1;
			I (l_locked_4905) = QCPP_ADDRESS (I (l_m), fld::health, 231160);
			QCPP_STOREP (I (l_locked_4905), I (617));
			// float pops = vr_decap_pops;
			I (l_pops) = I (g::vr_decap_pops);
			// float rolls = vr_decap_rolls;
			I (l_rolls) = I (g::vr_decap_rolls);
			// VR_Decap_TestShot(weapon, aim);
			I (g::parm0) = I (l_weapon);
			QCPP_VSTORE (g::parm1, l_aim);
			QCPP_CALL (231166, 2, qct::VR_Decap_TestShot);
			// bprint(sprintf("poptest: %g %s at the %s of %s from %.0f units (%.1f lengths): ", xTest, VR_Decap_HowName(weapon),
			I (g::parm0) = I (l_weapon);
			QCPP_CALL (231168, 1, qct::VR_Decap_HowName);
			// (xTest == 44) ? "body" : "head", m.classname, range, range / VR_DECAP_PLAYER_LENGTH));
			F (l_locked_4905) = F (l_xTest) == 44.0f;
			I (l_locked_4906) = I (g::return_);
			if (I (l_locked_4905))
			{
				I (l_ternary_77564) = qstr::body.id ();
			}
			else
			{
				I (l_ternary_77564) = I (57789); // "head"
			}
			F (l_locked_4905) = F (l_range) / F (g::VR_DECAP_PLAYER_LENGTH_);
			I (g::parm4) = QCPP_LOAD (I (l_m), fld::classname);
			I (g::parm0) = PR_SetEngineString ("poptest: %g %s at the %s of %s from %.0f units (%.1f lengths): ");
			I (g::parm1) = I (l_xTest);
			I (g::parm2) = I (l_locked_4906);
			I (g::parm3) = I (l_ternary_77564);
			I (g::parm5) = I (l_range);
			I (g::parm6) = I (l_locked_4905);
			QCPP_BUILTIN (231183, 7, 65); // sprintf
			I (g::parm0) = I (l_return);
			QCPP_BUILTIN (231185, 1, 21); // bprint
			// bprint(sprintf("%s, rolled %g, headless %g, gibbed %g, health %g\n", (vr_decap_pops > pops) ? "popped" : "not popped",
			F (l_locked_4905) = F (g::vr_decap_pops) > F (l_pops);
			if (I (l_locked_4905))
			{
				I (l_ternary_77565) = qstr::popped.id ();
			}
			else
			{
				I (l_ternary_77565) = I (57791); // "not popped"
				// vr_decap_rolls - rolls, m.vr_headless, m.vr_gib, m.health));
			}
			F (l_locked_4905) = F (g::vr_decap_rolls) - F (l_rolls);
			I (g::parm3) = QCPP_LOAD (I (l_m), fld::vr_headless);
			I (g::parm4) = QCPP_LOAD (I (l_m), fld::vr_gib);
			I (g::parm5) = QCPP_LOAD (I (l_m), fld::health);
			I (g::parm0) = PR_SetEngineString ("%s, rolled %g, headless %g, gibbed %g, health %g\n");
			I (g::parm1) = I (l_ternary_77565);
			I (g::parm2) = I (l_locked_4905);
			QCPP_BUILTIN (231198, 6, 65); // sprintf
			I (g::parm0) = I (l_return);
			QCPP_BUILTIN (231200, 1, 21); // bprint
			// else if(xTest == 45 || xTest == 46)
		}
		else
		{
			F (l_locked_4905) = F (l_xTest) == 45.0f;
			F (l_locked_4906) = F (l_xTest) == 46.0f;
			F (l_locked_4905) = F (l_locked_4905) || F (l_locked_4906);
			if (I (l_locked_4905))
			{
				// float wpn = (xTest == 46) ? QVR_DECAP_SSG : QVR_DECAP_SHOTGUN;
				F (l_locked_4905) = F (l_xTest) == 46.0f;
				if (I (l_locked_4905))
				{
					I (l_ternary_77567) = I (g::QVR_DECAP_SSG_);
				}
				else
				{
					I (l_ternary_77567) = I (g::QVR_DECAP_SHOTGUN_);
				}
				I (l_wpn) = I (l_ternary_77567);
				// float n = max(1, cvar_hget(cvarh_vr_decap_poptest_n));
				I (g::parm0) = I (g::cvarh_vr_decap_poptest_n);
				QCPP_BUILTIN (231213, 1, 241); // cvar_hget
				F (g::parm0) = 1.0f;
				I (g::parm1) = I (l_return);
				QCPP_BUILTIN (231216, 2, 58); // max
				I (l_n) = I (l_return);
				// for(float b = 0; b < 15; ++b)
				F (l_b) = 0.0f;
				for (;;)
				{
					F (l_locked_4905) = F (l_b) < 15.0f;
					if (!I (l_locked_4905))
						break;
					// vr_poptest_bn[b] = 0;
					I (g::parm0) = I (l_b);
					F (g::parm1) = 0.0f;
					QCPP_CALL (231223, 2, qct::ArraySet_vr_poptest_bn);
					// vr_poptest_bpop[b] = 0;
					I (g::parm0) = I (l_b);
					F (g::parm1) = 0.0f;
					QCPP_CALL (231226, 2, qct::ArraySet_vr_poptest_bpop);
					// vr_poptest_bsum[b] = 0;
					I (g::parm0) = I (l_b);
					F (g::parm1) = 0.0f;
					QCPP_CALL (231229, 2, qct::ArraySet_vr_poptest_bsum);
					// }
					F (l_b) = F (l_b) + 1.0f;
				}
				// float armed = 0, popped = 0, sum = 0;
				F (l_armed) = 0.0f;
				F (l_popped) = 0.0f;
				F (l_sum) = 0.0f;
				// vr_poptest_spread = TRUE;
				I (g::vr_poptest_spread) = I (g::TRUE_);
				// vector morg = m.origin, mang = m.angles;
				QCPP_LOADV (l_morg, I (l_m), fld::origin);
				QCPP_LOADV (l_mang, I (l_m), fld::angles);
				// float mframe = m.frame;
				I (l_mframe) = QCPP_LOAD (I (l_m), fld::frame);
				// for(float t = 0; t < n; ++t)
				F (l_t) = 0.0f;
				for (;;)
				{
					F (l_locked_4905) = F (l_t) < F (l_n);
					if (!I (l_locked_4905))
						break;
					// setorigin(m, morg);
					I (g::parm0) = I (l_m);
					QCPP_VSTORE (g::parm1, l_morg);
					QCPP_BUILTIN (231244, 2, 3); // setorigin
					// m.angles = mang;
					I (l_locked_4905) = QCPP_ADDRESS (I (l_m), fld::angles, 231245);
					QCPP_STOREPV (I (l_locked_4905), l_mang);
					// m.frame = mframe;
					I (l_locked_4905) = QCPP_ADDRESS (I (l_m), fld::frame, 231247);
					QCPP_STOREP (I (l_locked_4905), I (l_mframe));
					// m.velocity = '0 0 0';
					I (l_locked_4905) = QCPP_ADDRESS (I (l_m), fld::velocity, 231249);
					QCPP_STOREPV (I (l_locked_4905), 654); // '0 0 0'
					// m.health = 100000;
					I (l_locked_4905) = QCPP_ADDRESS (I (l_m), fld::health, 231251);
					QCPP_STOREP (I (l_locked_4905), I (53838));
					// vr_decap_ent = world;
					I (g::vr_decap_ent) = I (g::world);
					// vr_decap_time = -1;
					F (g::vr_decap_time) = -1.0f;
					// VR_Decap_TestShot(wpn, at);
					I (g::parm0) = I (l_wpn);
					QCPP_VSTORE (g::parm1, l_at);
					QCPP_CALL (231257, 2, qct::VR_Decap_TestShot);
					// float hp = (m.vr_decap_bserial == vr_sgib_blastserial) ? m.vr_decap_bn : 0;
					I (l_locked_4905) = QCPP_LOAD (I (l_m), fld::vr_decap_bserial);
					F (l_locked_4905) = F (l_locked_4905) == F (g::vr_sgib_blastserial);
					if (I (l_locked_4905))
					{
						I (l_ternary_77582) = QCPP_LOAD (I (l_m), fld::vr_decap_bn);
					}
					else
					{
						F (l_ternary_77582) = 0.0f;
					}
					I (l_hp) = I (l_ternary_77582);
					// if(vr_decap_time != time)
					F (l_locked_4905) = F (g::vr_decap_time) != F (g::time);
					if (I (l_locked_4905))
					{
						// continue; // (not armed: no headshot, under the Head Share)
						// vr_decap_ent = world; // (not killed: VR_Decap_After let it go; the chance it would have rolled kept)
					}
					else
					{
						I (g::vr_decap_ent) = I (g::world);
						// float c = vr_decap_chance;
						I (l_c) = I (g::vr_decap_chance);
						// float won = VR_Decap_Roll(m); // (its roll: random, vr_decap_pop_roll; Quad Damage pops all)
						I (g::parm0) = I (l_m);
						QCPP_CALL (231271, 1, qct::VR_Decap_Roll);
						I (l_won) = I (l_return);
						// armed++;
						F (l_armed) = F (l_armed) + 1.0f;
						// sum += c;
						F (l_sum) = F (l_sum) + F (l_c);
						// popped += won;
						F (l_popped) = F (l_popped) + F (l_won);
						// hp = min(14, hp);
						F (g::parm0) = 14.0f;
						I (g::parm1) = I (l_hp);
						QCPP_BUILTIN (231278, 2, 57); // min
						I (l_hp) = I (l_return);
						// vr_poptest_bn[hp] += 1;
						I (g::parm0) = I (l_hp);
						QCPP_CALL (231281, 1, qct::ArrayGet_vr_poptest_bn);
						F (l_locked_4905) = F (l_return) + 1.0f;
						I (g::parm0) = I (l_hp);
						I (g::parm1) = I (l_locked_4905);
						QCPP_CALL (231285, 2, qct::ArraySet_vr_poptest_bn);
						// vr_poptest_bpop[hp] += won;
						I (g::parm0) = I (l_hp);
						QCPP_CALL (231287, 1, qct::ArrayGet_vr_poptest_bpop);
						F (l_locked_4905) = F (l_return) + F (l_won);
						I (g::parm0) = I (l_hp);
						I (g::parm1) = I (l_locked_4905);
						QCPP_CALL (231291, 2, qct::ArraySet_vr_poptest_bpop);
						// vr_poptest_bsum[hp] += c;
						I (g::parm0) = I (l_hp);
						QCPP_CALL (231293, 1, qct::ArrayGet_vr_poptest_bsum);
						F (l_locked_4905) = F (l_return) + F (l_c);
						I (g::parm0) = I (l_hp);
						I (g::parm1) = I (l_locked_4905);
						QCPP_CALL (231297, 2, qct::ArraySet_vr_poptest_bsum);
						// }
					}
					F (l_t) = F (l_t) + 1.0f;
				}
				// vr_poptest_spread = FALSE;
				I (g::vr_poptest_spread) = I (g::FALSE_);
				// m.health = 100;
				I (l_locked_4905) = QCPP_ADDRESS (I (l_m), fld::health, 231301);
				QCPP_STOREP (I (l_locked_4905), I (737));
				// bprint(sprintf("poptest: %g %s at %s's head from %.0f units (%.1f lengths): ", xTest, VR_Decap_HowName(wpn),
				I (g::parm0) = I (l_wpn);
				QCPP_CALL (231304, 1, qct::VR_Decap_HowName);
				// m.classname, range, range / VR_DECAP_PLAYER_LENGTH));
				F (l_locked_4905) = F (l_range) / F (g::VR_DECAP_PLAYER_LENGTH_);
				I (g::parm3) = QCPP_LOAD (I (l_m), fld::classname);
				I (g::parm0) = PR_SetEngineString ("poptest: %g %s at %s's head from %.0f units (%.1f lengths): ");
				I (g::parm1) = I (l_xTest);
				I (g::parm2) = I (l_return);
				I (g::parm4) = I (l_range);
				I (g::parm5) = I (l_locked_4905);
				QCPP_BUILTIN (231312, 6, 65); // sprintf
				I (g::parm0) = I (l_return);
				QCPP_BUILTIN (231314, 1, 21); // bprint
				// bprint(sprintf("%g blasts, %g headshots, mean chance %.3f, popped %g (rate %.3f)\n", n, armed, sum / max(1, armed),
				F (g::parm0) = 1.0f;
				I (g::parm1) = I (l_armed);
				QCPP_BUILTIN (231317, 2, 58); // max
				F (l_locked_4905) = F (l_sum) / F (l_return);
				// popped, popped / max(1, armed)));
				F (g::parm0) = 1.0f;
				I (g::parm1) = I (l_armed);
				QCPP_BUILTIN (231321, 2, 58); // max
				F (l_locked_4906) = F (l_popped) / F (l_return);
				I (g::parm0) = PR_SetEngineString ("%g blasts, %g headshots, mean chance %.3f, popped %g (rate %.3f)\n");
				I (g::parm1) = I (l_n);
				I (g::parm2) = I (l_armed);
				I (g::parm3) = I (l_locked_4905);
				I (g::parm4) = I (l_popped);
				I (g::parm5) = I (l_locked_4906);
				QCPP_BUILTIN (231329, 6, 65); // sprintf
				I (g::parm0) = I (l_return);
				QCPP_BUILTIN (231331, 1, 21); // bprint
				// string byp = "poptest: by pellets at the head (n chance rate):";
				I (l_byp) = I (57802); // "poptest: by pellets at the head (n chance rate):"
				// for(float q = 0; q < 15; ++q)
				F (l_q) = 0.0f;
				for (;;)
				{
					F (l_locked_4905) = F (l_q) < 15.0f;
					if (!I (l_locked_4905))
						break;
					// if(vr_poptest_bn[q] > 0)
					I (g::parm0) = I (l_q);
					QCPP_CALL (231337, 1, qct::ArrayGet_vr_poptest_bn);
					F (l_locked_4905) = F (l_return) > 0.0f;
					if (I (l_locked_4905))
					{
						// byp = strcat(byp, sprintf(" %g:%g %.2f %.2f", q, vr_poptest_bn[q], vr_poptest_bsum[q] / vr_poptest_bn[q],
						I (g::parm0) = I (l_q);
						QCPP_CALL (231341, 1, qct::ArrayGet_vr_poptest_bn);
						I (g::parm0) = I (l_q);
						I (l_locked_4905) = I (g::return_);
						QCPP_CALL (231344, 1, qct::ArrayGet_vr_poptest_bsum);
						I (g::parm0) = I (l_q);
						I (l_locked_4906) = I (g::return_);
						QCPP_CALL (231347, 1, qct::ArrayGet_vr_poptest_bn);
						F (l_locked_4906) = F (l_locked_4906) / F (l_return);
						// vr_poptest_bpop[q] / vr_poptest_bn[q]));
						I (g::parm0) = I (l_q);
						QCPP_CALL (231350, 1, qct::ArrayGet_vr_poptest_bpop);
						I (g::parm0) = I (l_q);
						I (l_locked_4937) = I (g::return_);
						QCPP_CALL (231353, 1, qct::ArrayGet_vr_poptest_bn);
						F (l_locked_4937) = F (l_locked_4937) / F (l_return);
						I (g::parm0) = PR_SetEngineString (" %g:%g %.2f %.2f");
						I (g::parm1) = I (l_q);
						I (g::parm2) = I (l_locked_4905);
						I (g::parm3) = I (l_locked_4906);
						I (g::parm4) = I (l_locked_4937);
						QCPP_BUILTIN (231360, 5, 65); // sprintf
						I (g::parm0) = I (l_byp);
						I (g::parm1) = I (l_return);
						QCPP_BUILTIN (231363, 2, 9630); // strcat
						I (l_byp) = I (l_return);
					}
					// }
					F (l_q) = F (l_q) + 1.0f;
				}
				// bprint(strcat(byp, "\n"));
				I (g::parm0) = I (l_byp);
				I (g::parm1) = qstr::nl.id ();
				QCPP_BUILTIN (231369, 2, 9630); // strcat
				I (g::parm0) = I (l_return);
				QCPP_BUILTIN (231371, 1, 21); // bprint
			}
			// setorigin(self, old);
		}
	}
	I (g::parm0) = I (g::self);
	QCPP_VSTORE (g::parm1, l_old);
	QCPP_BUILTIN (231374, 2, 3); // setorigin
	// };
	QCPP_RETURN (0, 231375);
	return;
}

// vr_decap_test.qc:355
float VR_Decap_TestBluntBlow (Ent self, glm::vec3 xAt, float xClass, float xLevel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_TestBluntBlow);
	float thing, kind, f, base, t0;
	// float thing = VR_MTHING_FIST, kind = VR_MKIND_PUNCH, f = 0.7, base = cvar_hget(cvarh_vr_dmg_fist);
	thing = 0.0f;
	kind = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	f = 0.699999988f;
	base = qbi::cvar_hget (G->cvarh_vr_dmg_fist);
	// if(xClass == VR_DECAP_BCLASS_GUN) { thing = VR_MTHING_GUN; kind = VR_MKIND_SLASH; base = cvar_hget(cvarh_vr_dmg_gun_bash); }
	if (xClass == G->TRUE_)
	{
		thing = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		kind = G->cVR_OffHand;
		base = qbi::cvar_hget (G->cvarh_vr_dmg_gun_bash);
		// else if(xClass == VR_DECAP_BCLASS_CROWBAR) { thing = VR_MTHING_CROWBAR; kind = VR_MKIND_SLASH; base = cvar_hget(cvarh_vr_crowbar_damage); }
	}
	else if (xClass == G->VR_ATT_DAGGER_)
	{
		thing = G->AID_PLASMA_;
		kind = G->cVR_OffHand;
		base = qbi::cvar_hget (G->cvarh_vr_crowbar_damage);
		// else if(xClass == VR_DECAP_BCLASS_POMMEL) { thing = VR_MTHING_SWORD; kind = VR_MKIND_POMMEL; f = -0.15; base = 20; }
	}
	else if (xClass == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		thing = G->TRUE_;
		kind = G->VR_ATT_DAGGER_;
		f = -0.150000006f;
		base = 20.0f;
		// else if(xClass == VR_DECAP_BCLASS_CLUB) { thing = VR_MTHING_CLUB; kind = VR_MKIND_SLASH; base = cvar_hget(cvarh_vr_walltorch_damage); }
	}
	else if (xClass == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		thing = G->AID_LAVA_NAILS_;
		kind = G->cVR_OffHand;
		base = qbi::cvar_hget (G->cvarh_vr_walltorch_damage);
		// else if(xClass == VR_DECAP_BCLASS_MJOLNIR) { thing = VR_MTHING_AXE; kind = VR_MKIND_SLASH; base = cvar_hget(cvarh_vr_dmg_mjolnir); }
	}
	else if (xClass == G->AID_LAVA_NAILS_)
	{
		thing = G->VR_ATT_DAGGER_;
		kind = G->cVR_OffHand;
		base = qbi::cvar_hget (G->cvarh_vr_dmg_mjolnir);
	}
	// VR_Decap_TestBlow(xAt, thing, kind, f, 0, VR_DECAP_TEST_SPEED[xLevel]);
	qc::ArrayGet_VR_DECAP_TEST_SPEED (xLevel);
	qc::VR_Decap_TestBlow (self, xAt, thing, kind, f, 0.0f, F (OFS_RETURN));
	// if(xClass == VR_DECAP_BCLASS_MJOLNIR)
	if (xClass == G->AID_LAVA_NAILS_)
	{
		// VR_Blow(cVR_MainHand).mh_wid = WID_MJOLNIR;
		I (OFS_RETURN) = qc::VR_Blow (self, G->TRUE_).ofs ();
		Ent (I (OFS_RETURN)).set (&qfields::mh_wid, 3.0f);
	}
	// return base * VR_DECAP_TEST_STRENGTH[xLevel];
	t0 = base * (qc::ArrayGet_VR_DECAP_TEST_STRENGTH (xLevel), F (OFS_RETURN));
	return t0;
}

// vr_decap_test.qc:371
void VR_Decap_BluntTest (float xTest)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_BluntTest);
	float quad, n, oldHealth, hm, cls_, lvl, armed, popped, c, dmg, yes, t, player, pops, rolls, ternary_77526, k, d,
	    ternary_77530, t0, t1;
	int m, line, ternary, ternary_77521, what, p, old, ternary_77532;
	glm::vec3 at, dir, v0;
	// entity m = VR_Decap_TestTarget(TRUE);
	m = qc::VR_Decap_TestTarget (game::self (), G->TRUE_).ofs ();
	// if(m == world)
	if (m == G->world.ofs ())
	{
		// bprint(sprintf("poptest: %g: no live monster near\n", xTest));
		bi::bprint (bi::sprintf (qstr::poptest_g_no_live_monster_near, xTest));
		// return;
		return;
	}
	// VR_Decap_HeadZone(m);
	qc::VR_Decap_HeadZone (Ent (m));
	// makevectors('0 1 0' * m.angles_y);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (m)->angles.y);
	// vector at = m.origin + v_forward * xHeadForward + VR_HeadSide(v_forward) + '0 0 1' * xHeadUp;
	v0 = E (m)->origin + (G->v_forward * G->xHeadForward);
	v0 = v0 + qc::VR_HeadSide (G->v_forward);
	at = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * G->xHeadUp);
	// vector dir = normalize(at - (self.origin + self.view_ofs));
	dir = qbi::normalize (at - (E (G->self)->origin + E (G->self)->view_ofs));
	// float quad = VR_Decap_QuadPops(self);
	quad = qc::VR_Decap_QuadPops (G->self);
	// m.frame = 0; // (standing: the head zone's middle is its head's, not where a pain or run frame put it)
	Ent (m).set (&qfields::frame, 0.0f);
	// if(xTest == 49)
	if (xTest == 49.0f)
	{
		// float n = max(1, cvar_hget(cvarh_vr_decap_poptest_n));
		n = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_decap_poptest_n));
		// float oldHealth = m.health;
		oldHealth = E (m)->health;
		// float hm = max(1, cvar_hget(cvarh_vr_headshot_mult));
		hm = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_headshot_mult));
		// for(float cls = 0; cls < 6; ++cls)
		cls_ = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(cls_ < 6.0f))
				break;
			// string line = sprintf("poptest: 49 %s on %s (quad %g):", VR_Decap_BluntName(cls), m.classname, quad);
			I (OFS_RETURN) = qc::VR_Decap_BluntName (cls_).id ();
			line = bi::sprintf (qstr::poptest_49_s_on_s_quad, F (OFS_RETURN), E (m)->classname.bits (), quad).id ();
			// for(float lvl = 0; lvl < 3; ++lvl)
			lvl = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(lvl < 3.0f))
					break;
				// float armed = 0, popped = 0, c = 0;
				armed = 0.0f;
				popped = 0.0f;
				c = 0.0f;
				// float dmg = VR_Decap_TestBluntBlow(at, cls, lvl) * hm;
				dmg = qc::VR_Decap_TestBluntBlow (game::self (), at, cls_, lvl) * hm;
				// m.health = 100000;
				Ent (m).set (&qfields::health, 100000.0f);
				// vr_decap_ent = world;
				G->vr_decap_ent = G->world;
				// vr_decap_time = -1;
				G->vr_decap_time = -1.0f;
				// VR_Hit_Begin(QVR_HITKIND_MELEE, cVR_MainHand, at, dir);
				qc::VR_Hit_Begin (G->TRUE_, G->TRUE_, at, dir);
				// float yes = VR_Decap_Blow(m, self, dmg);
				yes = qc::VR_Decap_Blow (game::self (), Ent (m), G->self, dmg);
				// VR_Hit_End();
				qc::VR_Hit_End ();
				// vr_decap_ent = world;
				G->vr_decap_ent = G->world;
				// c = vr_decap_chance;
				c = G->vr_decap_chance;
				// for(float t = 0; yes && t < n; ++t)
				t = 0.0f;
				for (;;)
				{
					frame.loop ();
					if (!(yes && (t < n)))
						break;
					// vr_decap_chance = c;
					G->vr_decap_chance = c;
					// armed++;
					armed = armed + 1.0f;
					// popped += VR_Decap_Roll(m);
					popped = popped + qc::VR_Decap_Roll (Ent (m));
					// }
					t = t + 1.0f;
				}
				// (lvl == 0) ? "soft" : (lvl == 1) ? "medium" : "hard", VR_DECAP_TEST_SPEED[lvl], dmg, c, armed, popped,
				if (lvl == 0.0f)
				{
					ternary = qstr::soft.id ();
				}
				else
				{
					if (lvl == 1.0f)
					{
						ternary_77521 = qstr::medium.id ();
					}
					else
					{
						ternary_77521 = qstr::hard.id ();
					}
					ternary = ternary_77521;
				}
				qc::ArrayGet_VR_DECAP_TEST_SPEED (lvl);
				// popped / max(1, armed)));
				t0 = F (OFS_RETURN);
				t1 = popped / qbi::max_ (1.0f, armed);
				bi::sprintf (qstr::s_0fm_s_0fdmg_chance_4f, ternary, t0, dmg, c, armed, popped, t1);
				line = bi::strcat (Str (line), Str (QI (F (OFS_RETURN)))).id ();
				// }
				lvl = lvl + 1.0f;
			}
			// bprint(strcat(line, "\n"));
			bi::bprint (bi::strcat (Str (line), qstr::nl_2));
			// }
			cls_ = cls_ + 1.0f;
		}
		// m.health = oldHealth;
		Ent (m).set (&qfields::health, oldHealth);
		// return;
		return;
	}
	// float player = self.takedamage;
	player = E (G->self)->takedamage;
	// float pops = vr_decap_pops;
	pops = G->vr_decap_pops;
	// float rolls = vr_decap_rolls;
	rolls = G->vr_decap_rolls;
	// m.health = (m.classname == "monster_zombie") ? 60 : 1;
	if (QCPP_SEQ (E (m)->classname, qstr::monster_zombie))
	{
		ternary_77526 = 60.0f;
	}
	else
	{
		ternary_77526 = 1.0f;
	}
	Ent (m).set (&qfields::health, ternary_77526);
	// if(xTest >= 50 && xTest <= 55)
	if ((xTest >= 50.0f) && (xTest <= 55.0f))
	{
		// float k = xTest - 50;
		k = xTest - 50.0f;
		// float d = VR_Decap_TestBluntBlow(at, k, 2);
		d = qc::VR_Decap_TestBluntBlow (game::self (), at, k, 2.0f);
		// what = sprintf("a hard %s blow (%.0f damage, chance %.4f)", VR_Decap_BluntName(k), d,
		I (OFS_RETURN) = qc::VR_Decap_BluntName (k).id ();
		// VR_Decap_BluntChance(k, VR_DECAP_TEST_SPEED[2], d * max(1, cvar_hget(cvarh_vr_headshot_mult))));
		t0 = F (OFS_RETURN);
		t1 = d * qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_headshot_mult));
		F (OFS_RETURN) = qc::VR_Decap_BluntChance (k, G->VR_DECAP_TEST_SPEED_[2], t1);
		what = bi::sprintf (qstr::a_hard_s_blow_0f_damage, t0, d, F (OFS_RETURN)).id ();
		// if(m.classname == "monster_zombie") { d = max(d, 30); }
		if (QCPP_SEQ (E (m)->classname, qstr::monster_zombie))
		{
			d = qbi::max_ (d, 30.0f);
		}
		// VR_Hit_Begin(QVR_HITKIND_MELEE, cVR_MainHand, at, dir);
		qc::VR_Hit_Begin (G->TRUE_, G->TRUE_, at, dir);
		// T_Damage_VRMelee(m, self, self, d);
		qc::T_Damage_VRMelee (Ent (m), G->self, G->self, d);
		// VR_Hit_End();
		qc::VR_Hit_End ();
		// else
		// entity p = spawn();
	}
	else
	{
		p = bi::spawn ().ofs ();
		// p.owner = self;
		Ent (p).set (&qfields::owner, G->self);
		// p.movetype = MOVETYPE_FLYMISSILE;
		Ent (p).set (&qfields::movetype, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
		// p.solid = SOLID_BBOX;
		Ent (p).set (&qfields::solid, G->VR_ATT_DAGGER_);
		// p.angles = vectoangles(dir);
		Ent (p).set (&qfields::angles, bi::vectoangles (dir));
		// p.velocity = dir * ((xTest == 58) ? 600 : 1000);
		if (xTest == 58.0f)
		{
			ternary_77530 = 600.0f;
		}
		else
		{
			ternary_77530 = 1000.0f;
		}
		Ent (p).set (&qfields::velocity, dir * ternary_77530);
		// setorigin(p, at - dir * 6);
		bi::setorigin (Ent (p), at - (dir * 6.0f));
		// entity old = self;
		old = G->self.ofs ();
		// self.takedamage = DAMAGE_NO; // (the blast spares you)
		game::self ().set (&qfields::takedamage, 0.0f);
		// self = p;
		G->self = Ent (p);
		// other = m;
		G->other = Ent (m);
		// if(xTest == 56) { what = "a nail"; p.classname = "spike"; spike_touch(); }
		if (xTest == 56.0f)
		{
			what = qstr::a_nail.id ();
			Ent (p).set (&qfields::classname, qstr::spike);
			qc::spike_touch ();
			// else if(xTest == 57) { what = "a rocket"; p.classname = "missile"; T_MissileTouch(); }
		}
		else if (xTest == 57.0f)
		{
			what = qstr::a_rocket.id ();
			Ent (p).set (&qfields::classname, qstr::missile);
			qc::T_MissileTouch ();
			// else { what = "a grenade"; p.classname = "grenade"; GrenadeTouch(); }
		}
		else
		{
			what = qstr::a_grenade.id ();
			Ent (p).set (&qfields::classname, qstr::grenade);
			qc::GrenadeTouch ();
			// self = old;
		}
		G->self = Ent (old);
		// self.takedamage = player;
		game::self ().set (&qfields::takedamage, player);
		// (vr_decap_pops > pops) ? "popped" : "not popped", vr_decap_rolls - rolls));
	}
	if (G->vr_decap_pops > pops)
	{
		ternary_77532 = qstr::popped.id ();
	}
	else
	{
		ternary_77532 = qstr::not_popped.id ();
	}
	bi::bprint (bi::sprintf (qstr::poptest_g_s_at_the_head,
	                         xTest,
	                         what,
	                         E (m)->classname.bits (),
	                         quad,
	                         ternary_77532,
	                         G->vr_decap_rolls - rolls));
	// bprint(sprintf(", headless %g, gibbed %g, health %g\n", m.vr_headless, m.vr_gib, m.health));
	bi::bprint (bi::sprintf (qstr::headless_g_gibbed_g_health_g, E (m)->vr_headless, E (m)->vr_gib, E (m)->health));
	// };
}

// vr_decap_test.qc:461
void VR_Decap_Test (float xTest)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_Test);
	float rejected, heads, before, pops, ternary_77513, dmg, saw, ternary_77524, ternary_77525, weapon, thing,
	    ternary_77532, kind, f, along, speed, ternary_77538, struck, headsNow, rag, t0, t2;
	int small_, g_, m, hl, ternary, what, ternary_77516, b, ternary_77537, cb, ternary_77544, ternary_77545,
	    ternary_77548, h;
	glm::vec3 at, playerOrigin, away, aim, down, neck, v0;
	// if(xTest >= 49 && xTest <= 58)
	if ((xTest >= 49.0f) && (xTest <= 58.0f))
	{
		// VR_Decap_BluntTest(xTest);
		qc::VR_Decap_BluntTest (xTest);
		// return;
		return;
	}
	// if(xTest >= 40 && xTest <= 48)
	t2 = xTest <= 48.0f;
	if ((xTest >= 40.0f) && t2)
	{
		// VR_Decap_PopTest(xTest);
		qc::VR_Decap_PopTest (xTest);
		// return;
		return;
	}
	// if(xTest == 32)
	if (xTest == 32.0f)
	{
		// VR_Gore_Print(sprintf("gremlingrabtest: held=%g\n", ragdollheld(self, cVR_MainHand)));
		bi::ragdollheld (G->self, G->TRUE_);
		qc::VR_Gore_Print (Str (QI (bi::sprintf (qstr::gremlingrabtest_held_g_nl, F (OFS_RETURN)).bits ())));
		// return;
		return;
	}
	// if(xTest == 30)
	if (xTest == 30.0f)
	{
		// entity small = spawn(); small.vr_rigid = 1; small.classname = "vr_smallgib"; small.vr_sgib = time;
		small_ = bi::spawn ().ofs ();
		Ent (small_).set (&qfields::vr_rigid, 1.0f);
		Ent (small_).set (&qfields::classname, qstr::vr_smallgib);
		Ent (small_).set (&qfields::vr_sgib, G->time);
		// float rejected = !VR_Button_Thrown(small);
		rejected = !qc::VR_Button_Thrown (Ent (small_));
		// small.classname = "gib"; small.vr_sgib = 0;
		Ent (small_).set (&qfields::classname, qstr::gib);
		Ent (small_).set (&qfields::vr_sgib, 0.0f);
		// VR_Gore_Print(sprintf("buttongibtest: small_rejected=%g large_allowed=%g\n", rejected, VR_Button_Thrown(small)));
		F (OFS_RETURN) = qc::VR_Button_Thrown (Ent (small_));
		qc::VR_Gore_Print (
		    Str (QI (bi::sprintf (qstr::buttongibtest_small_rejected_g_large, rejected, F (OFS_RETURN)).bits ())));
		// remove(small);
		bi::remove (Ent (small_));
		// return;
		return;
	}
	// if(xTest == 31)
	if (xTest == 31.0f)
	{
		// entity g = find(world, classname, "monster_gremlin");
		g_ = bi::find (G->world, fld::classname, qstr::monster_gremlin).ofs ();
		// if(g != world && g.health <= 0)
		if (g_ != G->world.ofs () && E (g_)->health <= 0.0f)
		{
			// entity player = self; self = g;
			const SelfScope selfScope {Ent (g_)};
			// self.solid = SOLID_NOT;
			game::self ().set (&qfields::solid, 0.0f);
			// gremlin_flip8();
			qc::gremlin_flip8 (game::self ());
			// VR_Corpse_Watch(g);
			qc::VR_Corpse_Watch (Ent (g_));
			// self = player;
		}
		// return;
		return;
	}
	// float heads = VR_Decap_TestHeads();
	heads = qc::VR_Decap_TestHeads ();
	// float before = vr_decap_count;
	before = G->vr_decap_count;
	// float pops = vr_decap_pops;
	pops = G->vr_decap_pops;
	// entity m = VR_Decap_TestTarget((xTest != 5 && xTest != 8 && xTest != 10 && (xTest < 20 || xTest >= 24)));
	t0 = (xTest != 5.0f) && (xTest != 8.0f);
	t2 = xTest != 10.0f;
	t0 = t0 && t2;
	if (QI (t0))
	{
		t2 = (xTest < 20.0f) || (xTest >= 24.0f);
	}
	m = qc::VR_Decap_TestTarget (game::self (), float (t0 && t2)).ofs ();
	// if(xTest == 33 && m != world)
	if ((xTest == 33.0f) && (m != G->world.ofs ()))
	{
		// LightningDamage(self.origin + self.view_ofs, m.origin + 0.5 * (m.mins + m.maxs), self, 1);
		v0 = E (G->self)->origin + E (G->self)->view_ofs;
		qc::LightningDamage (v0, E (m)->origin + (0.5f * (E (m)->mins + E (m)->maxs)), G->self, 1.0f);
		// VR_Gore_Print(sprintf("bodyshocktest: target=%s health=%g corpse=%g\n", m.classname, m.health, m.vr_corpse));
		qc::VR_Gore_Print (Str (QI (
		    bi::sprintf (qstr::bodyshocktest_target_s_health_g_corpse, E (m)->classname.bits (), E (m)->health, E (m)->vr_corpse)
		        .bits ())));
		// return;
		return;
	}
	// if(xTest == 8)
	if (xTest == 8.0f)
	{
		// for(entity hl = nextent(world); hl; hl = nextent(hl))
		hl = bi::nextent (G->world).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!hl)
				break;
			// if(hl.vr_headless && !hl.vr_gib && hl.health <= 0 && vlen(hl.origin - self.origin) < 400)
			t0 = E (hl)->vr_headless;
			t2 = t0 != 0.0f;
			if (QI (t2))
			{
				t2 = !E (hl)->vr_gib;
			}
			t0 = t0 && t2;
			if (QI (t0))
			{
				t2 = E (hl)->health <= 0.0f;
			}
			t0 = t0 && t2;
			if (QI (t0))
			{
				t2 = qbi::vlen (E (hl)->origin - E (G->self)->origin) < 400.0f;
			}
			if (t0 && t2)
			{
				// m = hl;
				m = hl;
			}
			// }
			hl = bi::nextent (Ent (hl)).ofs ();
		}
	}
	// if(m == world)
	if (m == G->world.ofs ())
	{
		// VR_Gore_Print(sprintf("decaptest: %g: no %s monster near\n", xTest, (xTest == 5 || xTest == 8 || xTest == 10) ? "dead" : "live"));
		t0 = (xTest == 5.0f) || (xTest == 8.0f);
		if (t0 || (xTest == 10.0f))
		{
			ternary = qstr::dead.id ();
		}
		else
		{
			ternary = qstr::live.id ();
		}
		qc::VR_Gore_Print (Str (QI (bi::sprintf (qstr::decaptest_g_no_s_monster_near, xTest, ternary).bits ())));
		// return;
		return;
	}
	// if(isragdoll(m))
	t0 = bi::isragdoll (Ent (m)) != 0.0f;
	if (QI (t0))
	{
		// at = ragdollcut(m, 6);
		at = bi::ragdollcut (Ent (m), 6.0f);
		// else
		// VR_Decap_HeadZone(m);
	}
	else
	{
		qc::VR_Decap_HeadZone (Ent (m));
		// makevectors('0 1 0' * m.angles_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (m)->angles.y);
		// at = m.origin + v_forward * xHeadForward + VR_HeadSide(v_forward) + '0 0 1' * xHeadUp;
		v0 = E (m)->origin + (G->v_forward * G->xHeadForward);
		v0 = v0 + qc::VR_HeadSide (G->v_forward);
		at = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * G->xHeadUp);
		// if(xTest == 19 || xTest == 28)
	}
	if ((xTest == 19.0f) || (xTest == 28.0f))
	{
		// VR_Decap_Sweep(m, xTest == 28 ? 45 : 0);
		if (xTest == 28.0f)
		{
			ternary_77513 = 45.0f;
		}
		else
		{
			ternary_77513 = 0.0f;
		}
		qc::VR_Decap_Sweep (Ent (m), ternary_77513);
		// return;
		return;
	}
	// if(xTest == 11)
	if (xTest == 11.0f)
	{
		// m.health = 1; // (no blow: the next one kills it, a thrown axe's)
		Ent (m).set (&qfields::health, 1.0f);
		// VR_Gore_Print(sprintf("decaptest: 11 %s at health 1\n", m.classname));
		qc::VR_Gore_Print (Str (QI (bi::sprintf (qstr::decaptest_11_s_at_health_1, E (m)->classname.bits ()).bits ())));
		// return;
		return;
	}
	// float dmg = 30;
	dmg = 30.0f;
	// string what = "";
	what = qstr::empty.id ();
	// if(xTest == 8)
	if (xTest == 8.0f)
	{
		// what = "gibbed";
		what = qstr::gibbed.id ();
		// T_Damage(m, self, self, 1000);
		qc::T_Damage (Ent (m), G->self, G->self, 1000.0f);
		// else if(xTest == 5)
	}
	else if (xTest == 5.0f)
	{
		// what = "a slash at a corpse's head";
		what = qstr::a_slash_at_a_corpse_s.id ();
		// VR_Decap_TestBlow(at, VR_MTHING_SWORD, VR_MKIND_SLASH, 0.7, 0, 8);
		qc::VR_Decap_TestBlow (game::self (), at, G->TRUE_, G->cVR_OffHand, 0.699999988f, 0.0f, 8.0f);
		// if(!VR_Decap_CorpseBlow(m, cVR_MainHand, at))
		t0 = qc::VR_Decap_CorpseBlow (Ent (m), G->TRUE_, at);
		if (!QI (t0))
		{
			// VR_Hit_Begin(QVR_HITKIND_MELEE, cVR_MainHand, at, normalize(at - self.origin));
			qc::VR_Hit_Begin (G->TRUE_, G->TRUE_, at, qbi::normalize (at - E (G->self)->origin));
			// T_Damage(m, self, self, dmg);
			qc::T_Damage (Ent (m), G->self, G->self, dmg);
			// VR_Hit_End();
			qc::VR_Hit_End ();
		}
		// else if(xTest == 6 || xTest == 10)
	}
	else if ((xTest == 6.0f) || (xTest == 10.0f))
	{
		// what = (xTest == 6) ? "the chainsaw" : "the chainsaw at a corpse's head";
		if (xTest == 6.0f)
		{
			ternary_77516 = qstr::the_chainsaw.id ();
		}
		else
		{
			ternary_77516 = qstr::the_chainsaw_at_a_corpse_s.id ();
		}
		what = ternary_77516;
		// if(xTest == 6)
		if (xTest == 6.0f)
		{
			// m.health = 1;
			Ent (m).set (&qfields::health, 1.0f);
		}
		// VR_Decap_TestBlow(at, VR_MTHING_SAW, VR_MKIND_SLASH, 0.8, 0, 0.5);
		qc::VR_Decap_TestBlow (game::self (), at, G->QVR_HS_RIGHT_HIP_HOLSTER_, G->cVR_OffHand, 0.800000012f, 0.0f, 0.5f);
		// float saw = VR_Decap_Saw(m, cVR_MainHand, at);
		saw = qc::VR_Decap_Saw (Ent (m), G->TRUE_, at);
		// VR_Hit_Begin(QVR_HITKIND_MELEE, cVR_MainHand, at, normalize(at - self.origin));
		qc::VR_Hit_Begin (G->TRUE_, G->TRUE_, at, qbi::normalize (at - E (G->self)->origin));
		// VR_DamageCredit_SetWeapon(self, WID_CHAINSAW);
		qc::VR_DamageCredit_SetWeapon (G->self, 14.0f);
		// if(saw != 2)
		if (saw != 2.0f)
		{
			// vr_dmg_dealonly = TRUE; // (a chainsaw's tick: VR_Chainsaw_Cut)
			G->vr_dmg_dealonly = G->TRUE_;
			// T_Damage(m, self, self, 8);
			qc::T_Damage (Ent (m), G->self, G->self, 8.0f);
		}
		// VR_Hit_End();
		qc::VR_Hit_End ();
		// if(saw == 1)
		if (saw == 1.0f)
		{
			// VR_Decap_After(m);
			qc::VR_Decap_After (Ent (m));
		}
		// else if(xTest >= 20 && xTest <= 22)
	}
	else if ((xTest >= 20.0f) && (xTest <= 22.0f))
	{
		// what = "a headshot on a corpse";
		what = qstr::a_headshot_on_a_corpse.id ();
		// vector playerOrigin = self.origin;
		playerOrigin = E (G->self)->origin;
		// vector away = at - m.origin;
		away = at - E (m)->origin;
		// away_z = 0;
		away.z = 0.0f;
		// setorigin(self, at + normalize(away) * 64 + '0 0 24' - self.view_ofs);
		v0 = qbi::normalize (away) * 64.0f;
		bi::setorigin (G->self, ((at + v0) + glm::vec3 (0.0f, 0.0f, 24.0f)) - E (G->self)->view_ofs);
		// VR_Decap_TestShot(xTest == 22 ? QVR_DECAP_LIGHTNING : xTest == 21 ? QVR_DECAP_SSG : QVR_DECAP_SHOTGUN, at);
		if (xTest == 22.0f)
		{
			ternary_77524 = G->QVR_HS_RIGHT_HIP_HOLSTER_;
		}
		else
		{
			if (xTest == 21.0f)
			{
				ternary_77525 = G->AID_LAVA_NAILS_;
			}
			else
			{
				ternary_77525 = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
			}
			ternary_77524 = ternary_77525;
		}
		qc::VR_Decap_TestShot (ternary_77524, at);
		// setorigin(self, playerOrigin);
		bi::setorigin (G->self, playerOrigin);
		// else if(xTest >= 23 && xTest <= 27)
	}
	else if ((xTest >= 23.0f) && (xTest <= 27.0f))
	{
		// what = "a blunt head blow";
		what = qstr::a_blunt_head_blow.id ();
		// if(xTest == 24 || xTest == 26 || xTest == 27) { m.health = 1; }
		t0 = (xTest == 24.0f) || (xTest == 26.0f);
		if (t0 || (xTest == 27.0f))
		{
			Ent (m).set (&qfields::health, 1.0f);
		}
		// if(xTest == 25) { m.health = 500; }
		if (xTest == 25.0f)
		{
			Ent (m).set (&qfields::health, 500.0f);
		}
		// if(xTest == 26) { at = m.origin; what = "a blunt body blow"; }
		if (xTest == 26.0f)
		{
			at = E (m)->origin;
			what = qstr::a_blunt_body_blow.id ();
		}
		// VR_Decap_TestBlow(at, VR_MTHING_FIST, VR_MKIND_POMMEL, 0.7, 0, 8);
		qc::VR_Decap_TestBlow (game::self (), at, G->cVR_OffHand, G->VR_ATT_DAGGER_, 0.699999988f, 0.0f, 8.0f);
		// if(xTest == 27)
		if (xTest == 27.0f)
		{
			// entity b = VR_Blow(cVR_MainHand);
			b = qc::VR_Blow (game::self (), G->TRUE_).ofs ();
			// b.mh_thing = VR_MTHING_AXE;
			Ent (b).set (&qfields::mh_thing, G->VR_ATT_DAGGER_);
			// b.mh_kind = VR_MKIND_SLASH;
			Ent (b).set (&qfields::mh_kind, 0.0f);
			// b.mh_wid = WID_MJOLNIR;
			Ent (b).set (&qfields::mh_wid, 3.0f);
			// what = "Mjolnir's head blow";
			what = qstr::mjolnir_s_head_blow.id ();
		}
		// if(xTest == 23)
		if (xTest == 23.0f)
		{
			// if(!VR_Decap_CorpseBlow(m, cVR_MainHand, at)) { T_Damage(m, self, self, dmg); }
			t0 = qc::VR_Decap_CorpseBlow (Ent (m), G->TRUE_, at);
			if (!QI (t0))
			{
				qc::T_Damage (Ent (m), G->self, G->self, dmg);
			}
			// else
			// VR_Hit_Begin(QVR_HITKIND_MELEE, cVR_MainHand, at, normalize(at - self.origin));
		}
		else
		{
			qc::VR_Hit_Begin (G->TRUE_, G->TRUE_, at, qbi::normalize (at - E (G->self)->origin));
			// T_Damage_VRMelee(m, self, self, dmg);
			qc::T_Damage_VRMelee (Ent (m), G->self, G->self, dmg);
			// VR_Hit_End();
			qc::VR_Hit_End ();
			// else if(xTest >= 12 && xTest <= 18)
		}
	}
	else if ((xTest >= 12.0f) && (xTest <= 18.0f))
	{
		// float weapon = QVR_DECAP_SHOTGUN;
		weapon = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		// vector aim = at;
		aim = at;
		// if(xTest == 12) { what = "a shotgun headshot"; m.health = VR_Decap_TestBlastDamage(weapon) - 1; }
		switch (qcpp_case (xTest))
		{
			case 12:
				what = qstr::a_shotgun_headshot.id ();
				t0 = qc::VR_Decap_TestBlastDamage (weapon) - 1.0f;
				Ent (m).set (&qfields::health, t0);
				// else if(xTest == 13) { weapon = QVR_DECAP_SSG; what = "a super shotgun headshot"; m.health = VR_Decap_TestBlastDamage(weapon) - 1; }
				break;
			case 13:
				weapon = G->AID_LAVA_NAILS_;
				what = qstr::a_super_shotgun_headshot.id ();
				t0 = qc::VR_Decap_TestBlastDamage (weapon) - 1.0f;
				Ent (m).set (&qfields::health, t0);
				// else if(xTest == 14) { weapon = QVR_DECAP_SSG; what = "a super shotgun headshot, overkill"; m.health = 1; }
				break;
			case 14:
				weapon = G->AID_LAVA_NAILS_;
				what = qstr::a_super_shotgun_headshot_overkill.id ();
				Ent (m).set (&qfields::health, 1.0f);
				// else if(xTest == 15) { weapon = QVR_DECAP_LIGHTNING; what = "a lightning bolt at the head"; m.health = 1; }
				break;
			case 15:
				weapon = G->QVR_HS_RIGHT_HIP_HOLSTER_;
				what = qstr::a_lightning_bolt_at_the_head.id ();
				Ent (m).set (&qfields::health, 1.0f);
				// else if(xTest == 16) { what = "a shotgun body shot"; m.health = 1; aim = m.origin + '0 0 4'; }
				break;
			case 16:
				what = qstr::a_shotgun_body_shot.id ();
				Ent (m).set (&qfields::health, 1.0f);
				aim = E (m)->origin + glm::vec3 (0.0f, 0.0f, 4.0f);
				// else if(xTest == 17) { what = "a shotgun headshot not killing"; m.health = max(m.health, 500); }
				break;
			case 17:
				what = qstr::a_shotgun_headshot_not_killing.id ();
				Ent (m).set (&qfields::health, qbi::max_ (E (m)->health, 500.0f));
				// else { weapon = QVR_DECAP_LIGHTNING; what = "a lightning bolt at the body"; m.health = 1; aim = m.origin + '0 0 4'; }
				break;
			default:
				weapon = G->QVR_HS_RIGHT_HIP_HOLSTER_;
				what = qstr::a_lightning_bolt_at_the_body.id ();
				Ent (m).set (&qfields::health, 1.0f);
				aim = E (m)->origin + glm::vec3 (0.0f, 0.0f, 4.0f);
				// if(m.classname == "monster_zombie")
				break;
		}
		if (QCPP_SEQ (E (m)->classname, qstr::monster_zombie))
		{
			// m.health = 60; // (a zombie: its own health, as it always is)
			Ent (m).set (&qfields::health, 60.0f);
		}
		// VR_Gore_Print(sprintf("decaptest: %g at health %g\n", xTest, m.health));
		qc::VR_Gore_Print (Str (QI (bi::sprintf (qstr::decaptest_g_at_health_g_nl, xTest, E (m)->health).bits ())));
		// VR_Decap_TestShot(weapon, aim);
		qc::VR_Decap_TestShot (weapon, aim);
		// else
		// float thing = (xTest == 9 || xTest == 61 || xTest == 29) ? VR_MTHING_AXE : VR_MTHING_SWORD;
	}
	else
	{
		t0 = (xTest == 9.0f) || (xTest == 61.0f);
		if (t0 || (xTest == 29.0f))
		{
			ternary_77532 = G->VR_ATT_DAGGER_;
		}
		else
		{
			ternary_77532 = G->TRUE_;
		}
		thing = ternary_77532;
		// float kind = VR_MKIND_SLASH;
		kind = 0.0f;
		// float f = 0.7;
		f = 0.699999988f;
		// float along = 0;
		along = 0.0f;
		// float speed = 8;
		speed = 8.0f;
		// if(xTest == 2) { what = "a stab"; along = 1; }
		switch (qcpp_case (xTest))
		{
			case 2:
				what = qstr::a_stab.id ();
				along = 1.0f;
				// else if(xTest == 3) { what = "a pommel strike"; f = -0.15; kind = VR_MKIND_POMMEL; }
				break;
			case 3:
				what = qstr::a_pommel_strike.id ();
				f = -0.150000006f;
				kind = G->VR_ATT_DAGGER_;
				// else if(xTest == 4) { what = "a slow slash"; speed = max(0.2, cvar_hget(cvarh_vr_decap_speed) * 0.5); }
				break;
			case 4:
				what = qstr::a_slow_slash.id ();
				t0 = qbi::cvar_hget (G->cvarh_vr_decap_speed) * 0.5f;
				speed = qbi::max_ (0.200000003f, t0);
				// else if(xTest == 7) { what = "a slash at full health"; dmg = 10; }
				break;
			case 7:
				what = qstr::a_slash_at_full_health.id ();
				dmg = 10.0f;
				// else if(xTest == 61) { what = "an axe's slash swept through the neck"; f = 0.85; }
				break;
			case 61:
				what = qstr::an_axe_s_slash_swept_through.id ();
				f = 0.850000024f;
				// else if(xTest == 29)
				break;
			case 29:
				// what = "an axe's chop swept into the upper chest";
				what = qstr::an_axe_s_chop_swept_into.id ();
				// f = 0.85;
				f = 0.850000024f;
				// at = at - '0 0 16';
				at = at - glm::vec3 (0.0f, 0.0f, 16.0f);
				// else { what = (xTest == 9) ? "an axe's slash" : "a sword's slash"; f = (xTest == 9) ? 0.85 : 0.7; }
				break;
			default:
				if (xTest == 9.0f)
				{
					ternary_77537 = qstr::an_axe_s_slash.id ();
				}
				else
				{
					ternary_77537 = qstr::a_sword_s_slash.id ();
				}
				what = ternary_77537;
				if (xTest == 9.0f)
				{
					ternary_77538 = 0.850000024f;
				}
				else
				{
					ternary_77538 = 0.699999988f;
				}
				f = ternary_77538;
				// if(xTest != 7)
				break;
		}
		if (xTest != 7.0f)
		{
			// m.health = 1;
			Ent (m).set (&qfields::health, 1.0f);
		}
		// VR_Decap_TestBlow(at, thing, kind, f, along, speed);
		qc::VR_Decap_TestBlow (game::self (), at, thing, kind, f, along, speed);
		// if(xTest == 29)
		if (xTest == 29.0f)
		{
			// entity cb = VR_Blow(cVR_MainHand);
			cb = qc::VR_Blow (game::self (), G->TRUE_).ofs ();
			// vector down = normalize(cb.mh_c_dir + '0 0 -1');
			down = qbi::normalize (E (cb)->mh_c_dir + glm::vec3 (0.0f, 0.0f, -1.0f));
			// cb.mh_c_dir = down;
			Ent (cb).set (&qfields::mh_c_dir, down);
			// cb.mh_vgrip = VR_Blow_ToPlaySpace(down) * speed;
			v0 = qc::VR_Blow_ToPlaySpace (game::self (), down) * speed;
			Ent (cb).set (&qfields::mh_vgrip, v0);
			// cb.mh_vfar = cb.mh_vgrip;
			Ent (cb).set (&qfields::mh_vfar, E (cb)->mh_vgrip);
			// cb.mh_vnear = cb.mh_vgrip;
			Ent (cb).set (&qfields::mh_vnear, E (cb)->mh_vgrip);
		}
		// if(xTest == 61 || xTest == 29)
		if ((xTest == 61.0f) || (xTest == 29.0f))
		{
			// float struck = VR_Decap_TestSweep(m, at);
			struck = qc::VR_Decap_TestSweep (game::self (), Ent (m), at);
			// VR_Gore_Print(sprintf("decaptest: 61 the sweep %s %s%s at %v\n", struck ? "strikes" : "misses", m.classname,
			if (struck != 0.0f)
			{
				ternary_77544 = qstr::strikes.id ();
			}
			else
			{
				ternary_77544 = qstr::misses.id ();
				// m.vr_knockdown == 1 ? " (knocked down)" : "", VR_Blow(cVR_MainHand).mh_c_pos));
			}
			if (E (m)->vr_knockdown == 1.0f)
			{
				ternary_77545 = qstr::knocked_down.id ();
			}
			else
			{
				ternary_77545 = qstr::empty.id ();
			}
			I (OFS_RETURN) = qc::VR_Blow (game::self (), G->TRUE_).ofs ();
			qc::VR_Gore_Print (Str (
			    QI (bi::sprintf (qstr::decaptest_61_the_sweep_s_s,
			                     ternary_77544,
			                     E (m)->classname.bits (),
			                     ternary_77545,
			                     E (I (OFS_RETURN))->mh_c_pos)
			            .bits ())));
			// if(!struck)
			if (!QI (struck))
			{
				// m = world;
				m = G->world.ofs ();
				// else
				// at = VR_Blow(cVR_MainHand).mh_c_pos;
			}
			else
			{
				at = E (qc::VR_Blow (game::self (), G->TRUE_))->mh_c_pos;
				// if(m != world)
			}
		}
		if (m != G->world.ofs ())
		{
			// VR_Hit_Begin(QVR_HITKIND_MELEE, cVR_MainHand, at, normalize(at - self.origin));
			qc::VR_Hit_Begin (G->TRUE_, G->TRUE_, at, qbi::normalize (at - E (G->self)->origin));
			// T_Damage_VRMelee(m, self, self, dmg);
			qc::T_Damage_VRMelee (Ent (m), G->self, G->self, dmg);
			// VR_Hit_End();
			qc::VR_Hit_End ();
		}
		// float headsNow = VR_Decap_TestHeads(); // (not in the call's arguments: a call there overwrites the ones before it)
	}
	headsNow = qc::VR_Decap_TestHeads ();
	// float rag = isragdoll(m);
	rag = bi::isragdoll (Ent (m));
	// (vr_decap_count > before) ? "beheaded" : "not beheaded", m.health, m.vr_headless));
	if (G->vr_decap_count > before)
	{
		ternary_77548 = qstr::beheaded.id ();
	}
	else
	{
		ternary_77548 = qstr::not_beheaded.id ();
	}
	qc::VR_Gore_Print (Str (QI (
	    bi::sprintf (qstr::decaptest_g_s_on_s_s,
	                 xTest,
	                 what,
	                 E (m)->classname.bits (),
	                 ternary_77548,
	                 E (m)->health,
	                 E (m)->vr_headless)
	        .bits ())));
	// VR_Gore_Print(sprintf(", ragdoll %g, heads %g -> %g, popped %g, gibbed %g\n", rag, heads, headsNow, vr_decap_pops - pops,
	// m.vr_gib));
	qc::VR_Gore_Print (Str (QI (
	    bi::sprintf (qstr::ragdoll_g_heads_g_g_popped, rag, heads, headsNow, G->vr_decap_pops - pops, E (m)->vr_gib).bits ())));
	// if(vr_decap_count > before && vr_decap_lasthead != world)
	if ((G->vr_decap_count > before) && (G->vr_decap_lasthead != G->world))
	{
		// entity h = vr_decap_lasthead;
		h = G->vr_decap_lasthead.ofs ();
		// vector neck = ragdollcut(m, 4);
		neck = bi::ragdollcut (Ent (m), 4.0f);
		// VR_Gore_Print(sprintf("decaptest: head %s at %v (the neck %v), %.0f u/s %v", h.model, h.origin, neck, vlen(h.velocity),
		F (OFS_RETURN) = qbi::vlen (E (h)->velocity);
		// h.velocity));
		qc::VR_Gore_Print (Str (QI (
		    bi::sprintf (qstr::decaptest_head_s_at_v_the,
		                 E (h)->model.bits (),
		                 E (h)->origin,
		                 neck,
		                 F (OFS_RETURN),
		                 E (h)->velocity)
		        .bits ())));
		// VR_Gore_Print(sprintf(", spin %.1f rad/s %v (gib %g, rigid %g)\n", vlen(h.vr_spin), h.vr_spin, h.vr_gib, h.vr_rigid));
		F (OFS_RETURN) = qbi::vlen (E (h)->vr_spin);
		qc::VR_Gore_Print (Str (QI (
		    bi::sprintf (qstr::spin_1f_rad_s_v_gib, F (OFS_RETURN), E (h)->vr_spin, E (h)->vr_gib, E (h)->vr_rigid).bits ())));
	}
	// };
}

// vr_decap_test.qc:722
void VR_Decap_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_TestFrame);
	float ask;
	int p, oself;
	bool t0;
	// float ask = cvar_hget(cvarh_vr_decap_test);
	ask = qbi::cvar_hget (G->cvarh_vr_decap_test);
	// if(!ask)
	if (!QI (ask))
	{
		// return;
		return;
	}
	// cvar_set("vr_decap_test", "0");
	bi::cvar_set (qstr::vr_decap_test, qstr::n0);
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
	t0 = qbi::cvar_hget (G->cvarh_vr_gore_test_crowd) > 0.0f;
	if (t0)
	{
		// VR_Gore_TestCrowd(ask, TRUE);
		qc::VR_Gore_TestCrowd (ask, G->TRUE_);
		// self = oself;
		G->self = Ent (oself);
		// return;
		return;
	}
	// VR_Decap_Test(ask);
	qc::VR_Decap_Test (ask);
	// self = oself;
	G->self = Ent (oself);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_lengths ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_lengths (F (OFS_PARM0));
}
void VR_Decap_TestTarget ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Decap_TestTarget (game::self (), F (OFS_PARM0)).ofs ();
}
void VR_Decap_TestBlow ()
{
	float* const qg = qcvm->globals;
	qc::VR_Decap_TestBlow (game::self (), QV (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4), F (OFS_PARM5));
	QCPP_DONEG ();
}
void VR_Decap_TestSweep ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Decap_TestSweep (game::self (), Ent (I (OFS_PARM0)), QV (OFS_PARM1));
}
void VR_Decap_TestShot ()
{
	float* const qg = qcvm->globals;
	qc::VR_Decap_TestShot (F (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Decap_TestBlastDamage ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Decap_TestBlastDamage (F (OFS_PARM0));
}
void VR_Decap_TestHeads ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Decap_TestHeads ();
}
void VR_Decap_PopTest ()
{
	float* const qg = qcvm->globals;
	qc::VR_Decap_PopTest (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Decap_TestBluntBlow ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Decap_TestBluntBlow (game::self (), QV (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_Decap_BluntTest ()
{
	float* const qg = qcvm->globals;
	qc::VR_Decap_BluntTest (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Decap_Test ()
{
	float* const qg = qcvm->globals;
	qc::VR_Decap_Test (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Decap_TestFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Decap_TestFrame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
