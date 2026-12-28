// vr_decap_test.cpp -- the game code of QuakeC's vr_decap_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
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
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int VR_DECAP_TEST_SPEED_ = 14833;
constexpr int VR_DECAP_TEST_STRENGTH_ = 14836;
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
constexpr int gremlin_flip8 = 6929;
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


// vr_decap_test.qc:7
Ent VR_Decap_TestTarget (Ent self, float xLive)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_TestTarget);
	int ternary_77504;
	int best = G->world.ofs ();
	float bestDist = G->vr_gore_test_only != G->world ? 999999.0f : 400.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		float t0 = (!(float)((int)E (e)->flags & (int)qk::FL_MONSTER)) || E (e)->vr_gib || E (e)->vr_headless;
		if (!QI (t0))
		{
			ternary_77504 = xLive != 0.0f ? QI (E (e)->health <= 0.0f) : QI (E (e)->health > 0.0f);
		}
		if (t0 || QF (ternary_77504) || ((G->vr_gore_test_only != G->world) && (e != G->vr_gore_test_only.ofs ())))
		{
		}
		else
		{
			float d = qbi::vlen (E (e)->origin - self->origin);
			if (d < bestDist)
			{
				best = e;
				bestDist = d;
			}
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	return Ent (best);
}

// vr_decap_test.qc:30
void VR_Decap_TestBlow (Ent self, glm::vec3 xAt, float xThing, float xKind, float xF, float xAlong, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_TestBlow);
	glm::vec3 axis;
	int b = qc::VR_Blow (self, qk::cVR_MainHand).ofs ();
	glm::vec3 toward = xAt - self->origin;
	toward.z = 0.0f;
	toward = qbi::normalize (toward);
	axis.x = 0.0f - toward.y;
	axis.y = toward.x;
	axis.z = 0.0f;
	float len = 30.0f;
	Ent (b).set (&qfields::mh_thing, xThing);
	Ent (b).set (&qfields::mh_wid, WID_SWORD);
	if (xThing == qk::VR_MTHING_AXE)
	{
		Ent (b).set (&qfields::mh_wid, WID_AXE);
	}
	else if (xThing == qk::VR_MTHING_SAW)
	{
		Ent (b).set (&qfields::mh_wid, WID_CHAINSAW);
	}
	Ent (b).set (&qfields::mh_kind, xKind);
	Ent (b).set (&qfields::mh_speed, xSpeed);
	Ent (b).set (&qfields::mh_free, 0.0f);
	Ent (b).set (&qfields::mh_grip, xAt - (axis * (len * xF)));
	Ent (b).set (&qfields::mh_far, E (b)->mh_grip + (axis * len));
	Ent (b).set (&qfields::mh_near, E (b)->mh_grip - (axis * 6.0f));
	glm::vec3 eye = self->origin + self->view_ofs;
	glm::vec3 v0 = qc::VR_Blow_ToPlaySpace (self, E (b)->mh_grip - eye);
	int t6 = QI (1.0f / qc::VRMetersToUnits ());
	Ent (b).set (&qfields::mh_rgrip, v0 * QF (t6));
	v0 = qc::VR_Blow_ToPlaySpace (self, E (b)->mh_far - eye);
	t6 = QI (1.0f / qc::VRMetersToUnits ());
	Ent (b).set (&qfields::mh_rfar, v0 * QF (t6));
	v0 = qc::VR_Blow_ToPlaySpace (self, E (b)->mh_near - eye);
	t6 = QI (1.0f / qc::VRMetersToUnits ());
	Ent (b).set (&qfields::mh_rnear, v0 * QF (t6));
	glm::vec3 way = qbi::normalize ((toward * (1.0f - xAlong)) + (axis * xAlong));
	glm::vec3 v = qc::VR_Blow_ToPlaySpace (self, way) * xSpeed;
	Ent (b).set (&qfields::mh_vgrip, v);
	Ent (b).set (&qfields::mh_vfar, v);
	Ent (b).set (&qfields::mh_vnear, v);
	Ent (b).set (&qfields::mh_c_pos, xAt);
	Ent (b).set (&qfields::mh_c_dir, way);
	Ent (b).set (&qfields::mh_c_ent, G->world);
	Ent (b).set (&qfields::mh_c_f, xF);
	Ent (b).set (&qfields::mh_bfrom, 0.0f);
}

// vr_decap_test.qc:79
float VR_Decap_TestSweep (Ent self, Ent m, glm::vec3)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_TestSweep);
	int b = qc::VR_Blow (self, qk::cVR_MainHand).ofs ();
	qc::VR_Melee_LayoutOf (Ent (b));
	glm::vec3 way = E (b)->mh_c_dir;
	if (!qc::VR_Blow_Strikable (self, m) || !qc::VR_Melee_BoxTarget (m))
	{
		return 0.0f;
	}
	float best = 2.0f;
	float k = 0.0f;
	while (frame.turn () && (k < G->vr_mpt_n))
	{
		glm::vec3 v0 = E (b)->mh_grip;
		glm::vec3 v1 = E (b)->mh_far - E (b)->mh_grip;
		v1 = v1 * game::at (G->vr_mpt_f, k);
		glm::vec3 p = v0 + v1;
		float t = bi::hitmodel_target (m) != 0.0f
		              ? bi::hitmodel_segment (m, p - (way * 10.0f), p + (way * 10.0f), qk::VR_MELEE_RADIUS, qk::HITCLASS_MELEE)
		              : 0.0f;
		float t0 = (t >= 0.0f) && (t < best);
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_Melee_Strikes ((F (OFS_RETURN) = game::at (G->vr_mpt_kind, k)));
		}
		if (t0 && F (OFS_RETURN))
		{
			best = t;
			Ent (b).set (&qfields::mh_c_pos, (p - (way * 10.0f)) + (way * (20.0f * t)));
		}
		k = k + 1.0f;
	}
	return best <= 1.0f;
}

// vr_decap_test.qc:104
void VR_Decap_TestShot (float xWeapon, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_TestShot);
	float ternary, ternary_77516;
	glm::vec3 ternary_77513, v0;
	glm::vec3 src = E (G->self)->origin + E (G->self)->view_ofs;
	if (G->vr_gore_test_only != G->world)
	{
		// (a crowd's: from just before it, not through the others)
		v0 = qbi::normalize (src - xAt) * 24.0f;
		src = xAt + v0;
	}
	glm::vec3 dir = qbi::normalize (xAt - src);
	qc::VR_Hit_Begin (qk::QVR_HITKIND_SHOT, qk::cVR_MainHand, glm::vec3 (0.0f, 0.0f, 0.0f), dir);
	G->vr_decap_weapon = xWeapon;
	if (xWeapon == qk::QVR_DECAP_LIGHTNING)
	{
		game::self ().set (&qfields::damage_weapon, qk::IT_LIGHTNING);
		v0 = xAt + (dir * 40.0f);
		qc::LightningDamage (src, v0, G->self, qbi::cvar_hget (G->cvarh_vr_dmg_lightning));
	}
	else
	{
		game::self ().set (&qfields::damage_weapon, qk::IT_SHOTGUN);
		if (xWeapon == qk::QVR_DECAP_SSG)
		{
			ternary = G->cvarh_vr_dmg_super_shotgun;
		}
		else
		{
			ternary = G->cvarh_vr_dmg_shotgun;
		}
		G->vr_pellet_damage = qbi::cvar_hget (ternary);
		G->vr_tracer_hand = qk::cVR_MainHand;
		G->vr_tracer_from = src;
		glm::vec3 spread = glm::vec3 (0.0f, 0.0f, 0.0f);
		if (G->vr_poptest_spread != 0.0f)
		{
			// (W_FireSuperShotgun's, W_FireShotgun's)
			if (xWeapon == qk::QVR_DECAP_SSG)
			{
				ternary_77513 = glm::vec3 (0.0350000001f, 0.0250000004f, 0.0f);
			}
			else
			{
				ternary_77513 = glm::vec3 (0.00999999978f, 0.00999999978f, 0.0f);
			}
			spread = ternary_77513;
		}
		if (xWeapon == qk::QVR_DECAP_SSG)
		{
			ternary_77516 = 14.0f;
		}
		else
		{
			ternary_77516 = 6.0f;
		}
		qc::FireBulletsImpl (ternary_77516, dir, spread, src, 4096.0f, 0.0f);
		G->vr_pellet_damage = 0.0f;
	}
	G->vr_decap_weapon = 0.0f;
	qc::VR_Hit_End ();
}

// vr_decap_test.qc:138
float VR_Decap_TestBlastDamage (float xWeapon)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_TestBlastDamage);
	float head = qbi::cvar_hget (G->cvarh_vr_positional_damage) != 0.0f ? qc::PositionalDamageFactor (1.0f) : 1.0f;
	if (xWeapon == qk::QVR_DECAP_SSG)
	{
		return (14.0f * qbi::cvar_hget (G->cvarh_vr_dmg_super_shotgun)) * head;
	}
	return (6.0f * qbi::cvar_hget (G->cvarh_vr_dmg_shotgun)) * head;
}

// vr_decap_test.qc:149
float VR_Decap_TestHeads ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_TestHeads);
	float n = 0.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		// (a head: ThrowHead's, VR_Decap_ThrowHead's)
		if (E (e)->vr_gib && E (e)->gorging)
		{
			n = n + 1.0f;
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	return n;
}

// vr_decap_test.qc:162
void VR_Decap_PopTest (float p0)
{
	qcvm_t* const vm = qcvm;
	float* const qg = vm->globals;
	QG_VIEW* const G = (QG_VIEW*)qg;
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
	F (l_locked_4905) = F (l_xTest) == 40.0f;
	if (I (l_locked_4905))
	{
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
			F (l_sh) = 0.0f;
			for (;;)
			{
				F (l_locked_4905) = F (l_sh) < 3.0f;
				if (!I (l_locked_4905))
					break;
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
				I (g::parm0) = I (l_how);
				QCPP_CALL (230892, 1, game::entry<qc::VR_Decap_HowName>);
				I (g::parm0) = PR_SetEngineString ("poptest: table %s share %.1f:");
				I (g::parm1) = I (l_return);
				I (g::parm2) = I (l_share);
				QCPP_BUILTIN (230896, 3, 65); // sprintf
				I (l_line) = I (l_return);
				F (l_i) = 0.0f;
				for (;;)
				{
					F (l_locked_4905) = F (l_i) < 12.0f;
					if (!I (l_locked_4905))
						break;
					I (g::parm0) = I (l_i);
					I (OFS_RETURN) = I (l_lengths + game::arrayIndex (F (OFS_PARM0), 12));
					// VR_Decap_PopChance(how, lengths[i] * VR_DECAP_PLAYER_LENGTH, share)));
					I (g::parm0) = I (l_i);
					I (l_locked_4905) = I (g::return_);
					I (OFS_RETURN) = I (l_lengths + game::arrayIndex (F (OFS_PARM0), 12));
					F (l_locked_4906) = F (l_return) * F (g::VR_DECAP_PLAYER_LENGTH_);
					I (g::parm0) = I (l_how);
					I (g::parm1) = I (l_locked_4906);
					I (g::parm2) = I (l_share);
					QCPP_CALL (230910, 3, game::entry<qc::VR_Decap_PopChance>);
					I (g::parm0) = PR_SetEngineString (" %g=%.2f");
					I (g::parm1) = I (l_locked_4905);
					I (g::parm2) = I (l_return);
					QCPP_BUILTIN (230914, 3, 65); // sprintf
					I (g::parm0) = I (l_line);
					I (g::parm1) = I (l_return);
					QCPP_BUILTIN (230917, 2, 9630); // strcat
					I (l_line) = I (l_return);
					F (l_i) = F (l_i) + 1.0f;
				}
				I (g::parm0) = I (l_line);
				I (g::parm1) = qstr::nl.id ();
				QCPP_BUILTIN (230923, 2, 9630); // strcat
				I (g::parm0) = I (l_return);
				QCPP_BUILTIN (230925, 1, 21); // bprint
				F (l_sh) = F (l_sh) + 1.0f;
			}
			F (l_w) = F (l_w) + 1.0f;
		}
		QCPP_RETURN (0, 230930);
		return;
	}
	I (g::parm0) = I (g::TRUE_);
	QCPP_CALL (230932, 1, game::entrySelf<qc::VR_Decap_TestTarget>);
	I (l_m) = I (l_return);
	F (l_locked_4905) = I (l_m) == I (g::world);
	if (I (l_locked_4905))
	{
		I (g::parm0) = qstr::poptest_g_no_live_monster_near.id ();
		I (g::parm1) = I (l_xTest);
		QCPP_BUILTIN (230938, 2, 65); // sprintf
		I (g::parm0) = I (l_return);
		QCPP_BUILTIN (230940, 1, 21); // bprint
		QCPP_RETURN (0, 230941);
		return;
	}
	I (g::parm0) = I (l_m);
	QCPP_CALL (230943, 1, game::entry<qc::VR_Decap_HeadZone>);
	I (l_locked_4905) = QCPP_LOAD (I (l_m), fld::angles_y);
	QCPP_MULVF (g::parm0, 53614, l_locked_4905);
	QCPP_BUILTIN (230946, 1, 2); // makevectors
	QCPP_LOADV (l_locked_4919, I (l_m), fld::origin);
	QCPP_MULVF (l_locked_4928, g::v_forward, g::xHeadForward);
	QCPP_VADD (l_locked_4919, l_locked_4919, l_locked_4928);
	QCPP_VSTORE (g::parm0, g::v_forward);
	QCPP_CALL (230951, 1, game::entry<qc::VR_HeadSide>);
	QCPP_VADD (l_locked_4919, l_locked_4919, l_return);
	QCPP_MULVF (l_locked_4928, 47852, g::xHeadUp);
	QCPP_VADD (l_at, l_locked_4919, l_locked_4928);
	QCPP_VSTORE (l_aim, l_at);
	F (l_locked_4905) = F (l_xTest) == 44.0f;
	if (I (l_locked_4905))
	{
		QCPP_LOADV (l_locked_4919, I (l_m), fld::origin);
		QCPP_VADD (l_aim, l_locked_4919, 53756);
	}
	// float dist = cvar_hget(cvarh_vr_decap_poptest_dist) * VR_DECAP_PLAYER_LENGTH;
	I (g::parm0) = I (g::cvarh_vr_decap_poptest_dist);
	QCPP_BUILTIN (230961, 1, 241); // cvar_hget
	F (l_dist) = F (l_return) * F (g::VR_DECAP_PLAYER_LENGTH_);
	QCPP_LOADV (l_locked_4919, I (g::self), fld::origin);
	QCPP_VSUB (l_away, l_locked_4919, l_at);
	F (l_away_z) = 0.0f;
	QCPP_VSTORE (g::parm0, l_away);
	QCPP_BUILTIN (230967, 1, 12); // vectoyaw
	I (l_yaw0) = I (l_return);
	QCPP_VSTORE (l_eye, 654); // '0 0 0'
	F (l_clear) = 0.0f;
	F (l_k) = 0.0f;
	for (;;)
	{
		F (l_locked_4905) = F (l_k) < 16.0f;
		if (!I (l_locked_4905))
			break;
		F (l_locked_4905) = F (l_k) * 22.5f;
		F (l_locked_4905) = F (l_yaw0) + F (l_locked_4905);
		QCPP_MULVF (g::parm0, 53614, l_locked_4905);
		QCPP_BUILTIN (230977, 1, 2); // makevectors
		QCPP_MULVF (l_locked_4919, g::v_forward, l_dist);
		QCPP_VADD (l_eye, l_aim, l_locked_4919);
		// (nothing in the way: no wall, no other monster, no training dummy)
		QCPP_VSTORE (g::parm0, l_eye);
		QCPP_VSTORE (g::parm1, l_aim);
		I (g::parm2) = I (g::FALSE_);
		I (g::parm3) = I (g::self);
		QCPP_BUILTIN (230984, 4, 15); // traceline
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
			I (l_clear) = I (g::TRUE_);
			break;
		}
		F (l_k) = F (l_k) + 1.0f;
	}
	if (!I (l_clear))
	{
		I (g::parm0) = PR_SetEngineString ("poptest: %g: no clear line %.0f units from it\n");
		I (g::parm1) = I (l_xTest);
		I (g::parm2) = I (l_dist);
		QCPP_BUILTIN (231000, 3, 65); // sprintf
		I (g::parm0) = I (l_return);
		QCPP_BUILTIN (231002, 1, 21); // bprint
		QCPP_RETURN (0, 231003);
		return;
	}
	QCPP_LOADV (l_old, I (g::self), fld::origin);
	QCPP_LOADV (l_locked_4919, I (g::self), fld::view_ofs);
	QCPP_VSUB (l_locked_4919, l_eye, l_locked_4919);
	I (g::parm0) = I (g::self);
	QCPP_VSTORE (g::parm1, l_locked_4919);
	QCPP_BUILTIN (231009, 2, 3); // setorigin
	QCPP_VSUB (g::parm0, l_at, l_eye);
	QCPP_BUILTIN (231011, 1, 11); // vlen
	I (l_range) = I (l_return);
	F (l_locked_4905) = F (l_xTest) == 47.0f;
	F (l_locked_4906) = F (l_xTest) == 48.0f;
	F (l_locked_4905) = F (l_locked_4905) || F (l_locked_4906);
	if (I (l_locked_4905))
	{
		QCPP_VSTORE (l_to, l_at);
		I (g::parm0) = I (g::cvarh_vr_decap_poptest_body);
		QCPP_BUILTIN (231019, 1, 241); // cvar_hget
		F (l_locked_4905) = F (l_return) != 0.0f;
		if (I (l_locked_4905))
		{
			QCPP_LOADV (l_locked_4919, I (l_m), fld::origin);
			QCPP_VADD (l_to, l_locked_4919, 53756);
		}
		QCPP_VSUB (g::parm0, l_to, l_eye);
		QCPP_BUILTIN (231025, 1, 8); // normalize
		QCPP_VSTORE (l_dir, l_return);
		QCPP_MULVF (l_locked_4919, l_dir, 621);
		QCPP_CALL (231028, 0, game::entry<qc::VRMetersToUnits>);
		QCPP_MULVF (l_vel, l_locked_4919, l_return);
		I (l_thing) = I (g::world);
		I (l_locked_4905) = QCPP_ADDRESS (I (l_m), fld::health, 231031);
		QCPP_STOREP (I (l_locked_4905), I (617));
		F (l_locked_4905) = F (l_xTest) == 47.0f;
		if (I (l_locked_4905))
		{
			I (g::parm0) = I (g::cvarh_vr_decap_poptest_wid);
			QCPP_BUILTIN (231036, 1, 241); // cvar_hget
			I (l_wid) = I (l_return);
			F (g::parm0) = 0.0f;
			QCPP_CALL (231039, 1, game::entry<qc::WeaponInst_New>);
			QCPP_MULVF (l_locked_4919, l_dir, 618);
			QCPP_VSUB (l_locked_4919, l_to, l_locked_4919);
			QCPP_VSTORE (g::parm0, l_dir);
			I (l_locked_4905) = I (g::return_);
			QCPP_BUILTIN (231044, 1, 44); // vectoangles
			I (g::parm0) = I (l_wid);
			QCPP_VSTORE (l_locked_4928, g::return_);
			QCPP_CALL (231047, 1, game::entry<qc::WeaponIdToThrowDamage>);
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
		}
		else
		{
			I (l_oldSelf) = I (g::self);
			QCPP_BUILTIN (231063, 0, 13); // spawn
			I (g::self) = I (l_return);
			QCPP_MULVF (l_locked_4919, l_dir, 618);
			QCPP_VSUB (l_locked_4919, l_to, l_locked_4919);
			I (g::parm0) = I (g::self);
			QCPP_VSTORE (g::parm1, l_locked_4919);
			QCPP_BUILTIN (231069, 2, 3); // setorigin
			QCPP_CALL (231070, 0, game::entrySelf<qc::misc_explobox>);
			I (l_thing) = I (g::self);
			I (g::self) = I (l_oldSelf);
			// thing.takedamage = DAMAGE_NO; // (never blows up)
			I (l_locked_4905) = QCPP_ADDRESS (I (l_thing), fld::takedamage, 231073);
			QCPP_STOREP (I (l_locked_4905), I (616));
			QCPP_MULVF (l_locked_4919, l_dir, 618);
			QCPP_VSUB (l_locked_4919, l_to, l_locked_4919);
			I (g::parm0) = I (l_thing);
			QCPP_VSTORE (g::parm1, l_locked_4919);
			QCPP_BUILTIN (231079, 2, 3); // setorigin
			I (l_locked_4905) = QCPP_ADDRESS (I (l_thing), fld::velocity, 231080);
			QCPP_STOREPV (I (l_locked_4905), l_vel);
			I (l_locked_4905) = QCPP_ADDRESS (I (l_thing), fld::owner, 231082);
			QCPP_STOREP (I (l_locked_4905), I (g::self));
			// thing.throwhit = QVR_THROWHIT_NEVER_HIT;
			I (l_locked_4905) = QCPP_ADDRESS (I (l_thing), fld::throwhit, 231084);
			QCPP_STOREP (I (l_locked_4905), I (616));
			I (l_locked_4905) = QCPP_ADDRESS (I (l_thing), fld::carry_thrown, 231086);
			QCPP_STOREP (I (l_locked_4905), I (g::time));
			// (as VR_Carry_Release throws it)
			QCPP_CALL (231088, 0, game::entry<qc::VRMetersToUnits>);
			F (l_locked_4905) = 700.0f * F (l_return);
			F (l_locked_4905) = F (l_locked_4905) / 120.0f;
			I (l_locked_4906) = QCPP_ADDRESS (I (l_thing), fld::throwdmgspeed, 231091);
			QCPP_STOREP (I (l_locked_4906), I (l_locked_4905));
			I (g::parm0) = I (g::cvarh_vr_carry_throw_damage);
			QCPP_BUILTIN (231094, 1, 241); // cvar_hget
			I (g::parm0) = I (l_thing);
			I (g::parm1) = I (l_return);
			QCPP_CALL (231097, 2, game::entry<qc::SetThrownWeaponBaseDamage>);
		}
		I (l_pops0) = I (g::vr_decap_pops);
		I (l_me) = I (g::self);
		I (g::self) = I (l_thing);
		I (g::other) = I (l_m);
		F (l_locked_4905) = F (l_xTest) == 47.0f;
		if (I (l_locked_4905))
		{
			QCPP_CALL (231104, 0, game::entry<qc::forcegrabbable_touch>);
		}
		else
		{
			F (g::parm0) = 16.0f;
			QCPP_CALL (231107, 1, game::entry<qc::VR_SolidProp_Impact>);
		}
		I (g::self) = I (l_me);
		I (g::parm0) = I (l_thing);
		QCPP_CALL (231110, 1, game::entry<qc::VR_Thrown_Mass>);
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
		F (l_locked_4905) = F (g::vr_decap_pops) > F (l_pops0);
		if (I (l_locked_4905))
		{
			I (l_ternary_77558) = qstr::popped.id ();
		}
		else
		{
			I (l_ternary_77558) = I (57791); // "not popped"
		}
		I (g::parm2) = QCPP_LOAD (I (l_m), fld::vr_headless);
		I (g::parm3) = QCPP_LOAD (I (l_m), fld::vr_gib);
		I (g::parm4) = QCPP_LOAD (I (l_m), fld::health);
		I (g::parm0) = PR_SetEngineString ("%s, headless %g, gibbed %g, health %g\n");
		I (g::parm1) = I (l_ternary_77558);
		QCPP_BUILTIN (231139, 5, 65); // sprintf
		I (g::parm0) = I (l_return);
		QCPP_BUILTIN (231141, 1, 21); // bprint
		I (g::parm0) = I (l_thing);
		QCPP_BUILTIN (231143, 1, 14); // remove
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
			I (l_locked_4905) = QCPP_ADDRESS (I (l_m), fld::health, 231160);
			QCPP_STOREP (I (l_locked_4905), I (617));
			I (l_pops) = I (g::vr_decap_pops);
			I (l_rolls) = I (g::vr_decap_rolls);
			I (g::parm0) = I (l_weapon);
			QCPP_VSTORE (g::parm1, l_aim);
			QCPP_CALL (231166, 2, game::entry<qc::VR_Decap_TestShot>);
			I (g::parm0) = I (l_weapon);
			QCPP_CALL (231168, 1, game::entry<qc::VR_Decap_HowName>);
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
			F (l_locked_4905) = F (g::vr_decap_pops) > F (l_pops);
			if (I (l_locked_4905))
			{
				I (l_ternary_77565) = qstr::popped.id ();
			}
			else
			{
				I (l_ternary_77565) = I (57791); // "not popped"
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
				I (g::parm0) = I (g::cvarh_vr_decap_poptest_n);
				QCPP_BUILTIN (231213, 1, 241); // cvar_hget
				F (g::parm0) = 1.0f;
				I (g::parm1) = I (l_return);
				QCPP_BUILTIN (231216, 2, 58); // max
				I (l_n) = I (l_return);
				F (l_b) = 0.0f;
				for (;;)
				{
					F (l_locked_4905) = F (l_b) < 15.0f;
					if (!I (l_locked_4905))
						break;
					I (g::parm0) = I (l_b);
					F (g::parm1) = 0.0f;
					game::ref (G->vr_poptest_bn, F (OFS_PARM0)) = F (OFS_PARM1);
					I (g::parm0) = I (l_b);
					F (g::parm1) = 0.0f;
					game::ref (G->vr_poptest_bpop, F (OFS_PARM0)) = F (OFS_PARM1);
					I (g::parm0) = I (l_b);
					F (g::parm1) = 0.0f;
					game::ref (G->vr_poptest_bsum, F (OFS_PARM0)) = F (OFS_PARM1);
					F (l_b) = F (l_b) + 1.0f;
				}
				F (l_armed) = 0.0f;
				F (l_popped) = 0.0f;
				F (l_sum) = 0.0f;
				I (g::vr_poptest_spread) = I (g::TRUE_);
				QCPP_LOADV (l_morg, I (l_m), fld::origin);
				QCPP_LOADV (l_mang, I (l_m), fld::angles);
				I (l_mframe) = QCPP_LOAD (I (l_m), fld::frame);
				F (l_t) = 0.0f;
				for (;;)
				{
					F (l_locked_4905) = F (l_t) < F (l_n);
					if (!I (l_locked_4905))
						break;
					I (g::parm0) = I (l_m);
					QCPP_VSTORE (g::parm1, l_morg);
					QCPP_BUILTIN (231244, 2, 3); // setorigin
					I (l_locked_4905) = QCPP_ADDRESS (I (l_m), fld::angles, 231245);
					QCPP_STOREPV (I (l_locked_4905), l_mang);
					I (l_locked_4905) = QCPP_ADDRESS (I (l_m), fld::frame, 231247);
					QCPP_STOREP (I (l_locked_4905), I (l_mframe));
					I (l_locked_4905) = QCPP_ADDRESS (I (l_m), fld::velocity, 231249);
					QCPP_STOREPV (I (l_locked_4905), 654); // '0 0 0'
					I (l_locked_4905) = QCPP_ADDRESS (I (l_m), fld::health, 231251);
					QCPP_STOREP (I (l_locked_4905), I (53838));
					I (g::vr_decap_ent) = I (g::world);
					F (g::vr_decap_time) = -1.0f;
					I (g::parm0) = I (l_wpn);
					QCPP_VSTORE (g::parm1, l_at);
					QCPP_CALL (231257, 2, game::entry<qc::VR_Decap_TestShot>);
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
					F (l_locked_4905) = F (g::vr_decap_time) != F (g::time);
					if (I (l_locked_4905))
					{
						// (not armed: no headshot, under the Head Share)
						// (not killed: VR_Decap_After let it go; the chance it would have rolled kept)
					}
					else
					{
						I (g::vr_decap_ent) = I (g::world);
						I (l_c) = I (g::vr_decap_chance);
						// (its roll: random, vr_decap_pop_roll; Quad Damage pops all)
						I (g::parm0) = I (l_m);
						QCPP_CALL (231271, 1, game::entry<qc::VR_Decap_Roll>);
						I (l_won) = I (l_return);
						F (l_armed) = F (l_armed) + 1.0f;
						F (l_sum) = F (l_sum) + F (l_c);
						F (l_popped) = F (l_popped) + F (l_won);
						F (g::parm0) = 14.0f;
						I (g::parm1) = I (l_hp);
						QCPP_BUILTIN (231278, 2, 57); // min
						I (l_hp) = I (l_return);
						I (g::parm0) = I (l_hp);
						F (OFS_RETURN) = game::at (G->vr_poptest_bn, F (OFS_PARM0));
						F (l_locked_4905) = F (l_return) + 1.0f;
						I (g::parm0) = I (l_hp);
						I (g::parm1) = I (l_locked_4905);
						game::ref (G->vr_poptest_bn, F (OFS_PARM0)) = F (OFS_PARM1);
						I (g::parm0) = I (l_hp);
						F (OFS_RETURN) = game::at (G->vr_poptest_bpop, F (OFS_PARM0));
						F (l_locked_4905) = F (l_return) + F (l_won);
						I (g::parm0) = I (l_hp);
						I (g::parm1) = I (l_locked_4905);
						game::ref (G->vr_poptest_bpop, F (OFS_PARM0)) = F (OFS_PARM1);
						I (g::parm0) = I (l_hp);
						F (OFS_RETURN) = game::at (G->vr_poptest_bsum, F (OFS_PARM0));
						F (l_locked_4905) = F (l_return) + F (l_c);
						I (g::parm0) = I (l_hp);
						I (g::parm1) = I (l_locked_4905);
						game::ref (G->vr_poptest_bsum, F (OFS_PARM0)) = F (OFS_PARM1);
					}
					F (l_t) = F (l_t) + 1.0f;
				}
				I (g::vr_poptest_spread) = I (g::FALSE_);
				I (l_locked_4905) = QCPP_ADDRESS (I (l_m), fld::health, 231301);
				QCPP_STOREP (I (l_locked_4905), I (737));
				I (g::parm0) = I (l_wpn);
				QCPP_CALL (231304, 1, game::entry<qc::VR_Decap_HowName>);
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
				F (g::parm0) = 1.0f;
				I (g::parm1) = I (l_armed);
				QCPP_BUILTIN (231317, 2, 58); // max
				F (l_locked_4905) = F (l_sum) / F (l_return);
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
				I (l_byp) = I (57802); // "poptest: by pellets at the head (n chance rate):"
				F (l_q) = 0.0f;
				for (;;)
				{
					F (l_locked_4905) = F (l_q) < 15.0f;
					if (!I (l_locked_4905))
						break;
					I (g::parm0) = I (l_q);
					F (OFS_RETURN) = game::at (G->vr_poptest_bn, F (OFS_PARM0));
					F (l_locked_4905) = F (l_return) > 0.0f;
					if (I (l_locked_4905))
					{
						I (g::parm0) = I (l_q);
						F (OFS_RETURN) = game::at (G->vr_poptest_bn, F (OFS_PARM0));
						I (g::parm0) = I (l_q);
						I (l_locked_4905) = I (g::return_);
						F (OFS_RETURN) = game::at (G->vr_poptest_bsum, F (OFS_PARM0));
						I (g::parm0) = I (l_q);
						I (l_locked_4906) = I (g::return_);
						F (OFS_RETURN) = game::at (G->vr_poptest_bn, F (OFS_PARM0));
						F (l_locked_4906) = F (l_locked_4906) / F (l_return);
						I (g::parm0) = I (l_q);
						F (OFS_RETURN) = game::at (G->vr_poptest_bpop, F (OFS_PARM0));
						I (g::parm0) = I (l_q);
						I (l_locked_4937) = I (g::return_);
						F (OFS_RETURN) = game::at (G->vr_poptest_bn, F (OFS_PARM0));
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
					F (l_q) = F (l_q) + 1.0f;
				}
				I (g::parm0) = I (l_byp);
				I (g::parm1) = qstr::nl.id ();
				QCPP_BUILTIN (231369, 2, 9630); // strcat
				I (g::parm0) = I (l_return);
				QCPP_BUILTIN (231371, 1, 21); // bprint
			}
		}
	}
	I (g::parm0) = I (g::self);
	QCPP_VSTORE (g::parm1, l_old);
	QCPP_BUILTIN (231374, 2, 3); // setorigin
	QCPP_RETURN (0, 231375);
	return;
}

// vr_decap_test.qc:355
float VR_Decap_TestBluntBlow (Ent self, glm::vec3 xAt, float xClass, float xLevel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_TestBluntBlow);
	float thing = qk::VR_MTHING_FIST;
	float kind = qk::VR_MKIND_PUNCH;
	float f = 0.699999988f;
	float base = qbi::cvar_hget (G->cvarh_vr_dmg_fist);
	if (xClass == qk::VR_DECAP_BCLASS_GUN)
	{
		thing = qk::VR_MTHING_GUN;
		kind = qk::VR_MKIND_SLASH;
		base = qbi::cvar_hget (G->cvarh_vr_dmg_gun_bash);
	}
	else if (xClass == qk::VR_DECAP_BCLASS_CROWBAR)
	{
		thing = qk::VR_MTHING_CROWBAR;
		kind = qk::VR_MKIND_SLASH;
		base = qbi::cvar_hget (G->cvarh_vr_crowbar_damage);
	}
	else if (xClass == qk::VR_DECAP_BCLASS_POMMEL)
	{
		thing = qk::VR_MTHING_SWORD;
		kind = qk::VR_MKIND_POMMEL;
		f = -0.150000006f;
		base = 20.0f;
	}
	else if (xClass == qk::VR_DECAP_BCLASS_CLUB)
	{
		thing = qk::VR_MTHING_CLUB;
		kind = qk::VR_MKIND_SLASH;
		base = qbi::cvar_hget (G->cvarh_vr_walltorch_damage);
	}
	else if (xClass == qk::VR_DECAP_BCLASS_MJOLNIR)
	{
		thing = qk::VR_MTHING_AXE;
		kind = qk::VR_MKIND_SLASH;
		base = qbi::cvar_hget (G->cvarh_vr_dmg_mjolnir);
	}
	// VR_Decap_TestBlow(xAt, thing, kind, f, 0, VR_DECAP_TEST_SPEED[xLevel]);
	int t90 = I (g::VR_DECAP_TEST_SPEED_ + game::arrayIndex (xLevel, 3));
	qc::VR_Decap_TestBlow (self, xAt, thing, kind, f, 0.0f, QF (t90));
	if (xClass == qk::VR_DECAP_BCLASS_MJOLNIR)
	{
		int t91 = qc::VR_Blow (self, qk::cVR_MainHand).ofs ();
		Ent (t91).set (&qfields::mh_wid, WID_MJOLNIR);
	}
	// return base * VR_DECAP_TEST_STRENGTH[xLevel];
	return base * F (g::VR_DECAP_TEST_STRENGTH_ + game::arrayIndex (xLevel, 3));
}

// vr_decap_test.qc:371
void VR_Decap_BluntTest (float xTest)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_BluntTest);
	int what;
	int m = qc::VR_Decap_TestTarget (game::self (), 1.0f).ofs ();
	if (m == G->world.ofs ())
	{
		bi::bprint (bi::sprintf (qstr::poptest_g_no_live_monster_near, xTest));
		return;
	}
	qc::VR_Decap_HeadZone (Ent (m));
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (m)->angles.y);
	glm::vec3 v0 = E (m)->origin + (G->v_forward * G->xHeadForward);
	v0 = v0 + qc::VR_HeadSide (G->v_forward);
	glm::vec3 at = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * G->xHeadUp);
	glm::vec3 dir = qbi::normalize (at - (E (G->self)->origin + E (G->self)->view_ofs));
	float quad = qc::VR_Decap_QuadPops (G->self);
	// (standing: the head zone's middle is its head's, not where a pain or run frame put it)
	Ent (m).set (&qfields::frame, 0.0f);
	if (xTest == 49.0f)
	{
		float n = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_decap_poptest_n));
		float oldHealth = E (m)->health;
		float hm = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_headshot_mult));
		float cls_ = 0.0f;
		while (frame.turn () && (cls_ < 6.0f))
		{
			int t90 = qc::VR_Decap_BluntName (cls_).id ();
			int line = bi::sprintf (qstr::poptest_49_s_on_s_quad, QF (t90), E (m)->classname.bits (), quad).id ();
			float lvl = 0.0f;
			while (frame.turn () && (lvl < 3.0f))
			{
				float armed = 0.0f;
				float popped = 0.0f;
				float c = 0.0f;
				float dmg = qc::VR_Decap_TestBluntBlow (game::self (), at, cls_, lvl) * hm;
				Ent (m).set (&qfields::health, 100000.0f);
				G->vr_decap_ent = G->world;
				G->vr_decap_time = -1.0f;
				qc::VR_Hit_Begin (qk::QVR_HITKIND_MELEE, qk::cVR_MainHand, at, dir);
				float yes = qc::VR_Decap_Blow (game::self (), Ent (m), G->self, dmg);
				qc::VR_Hit_End ();
				G->vr_decap_ent = G->world;
				c = G->vr_decap_chance;
				float t = 0.0f;
				while (frame.turn () && yes && (t < n))
				{
					G->vr_decap_chance = c;
					armed = armed + 1.0f;
					popped = popped + qc::VR_Decap_Roll (Ent (m));
					t = t + 1.0f;
				}
				// (lvl == 0) ? "soft" : (lvl == 1) ? "medium" : "hard", VR_DECAP_TEST_SPEED[lvl], dmg, c, armed, popped,
				int ternary = lvl == 0.0f ? qstr::soft.id () : (lvl == 1.0f ? qstr::medium.id () : qstr::hard.id ());
				I (OFS_RETURN) = I (g::VR_DECAP_TEST_SPEED_ + game::arrayIndex (lvl, 3));
				bi::sprintf (qstr::s_0fm_s_0fdmg_chance_4f,
				             ternary,
				             F (OFS_RETURN),
				             dmg,
				             c,
				             armed,
				             popped,
				             popped / qbi::max_ (1.0f, armed));
				line = bi::strcat (Str (line), Str (QI (F (OFS_RETURN)))).id ();
				lvl = lvl + 1.0f;
			}
			bi::bprint (bi::strcat (Str (line), qstr::nl_2));
			cls_ = cls_ + 1.0f;
		}
		Ent (m).set (&qfields::health, oldHealth);
		return;
	}
	float player = E (G->self)->takedamage;
	float pops = G->vr_decap_pops;
	float rolls = G->vr_decap_rolls;
	Ent (m).set (&qfields::health, QCPP_SEQ (E (m)->classname, qstr::monster_zombie) ? 60.0f : 1.0f);
	if ((xTest >= 50.0f) && (xTest <= 55.0f))
	{
		float k = xTest - 50.0f;
		float d = qc::VR_Decap_TestBluntBlow (game::self (), at, k, 2.0f);
		int t91 = qc::VR_Decap_BluntName (k).id ();
		// VR_Decap_BluntChance(k, VR_DECAP_TEST_SPEED[2], d * max(1, cvar_hget(cvarh_vr_headshot_mult))));
		float t0 = QF (t91);
		float t92 = qc::VR_Decap_BluntChance (k,
		                                      G->VR_DECAP_TEST_SPEED_[2],
		                                      d * qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_headshot_mult)));
		what = bi::sprintf (qstr::a_hard_s_blow_0f_damage, t0, d, t92).id ();
		if (QCPP_SEQ (E (m)->classname, qstr::monster_zombie))
		{
			d = qbi::max_ (d, 30.0f);
		}
		qc::VR_Hit_Begin (qk::QVR_HITKIND_MELEE, qk::cVR_MainHand, at, dir);
		qc::T_Damage_VRMelee (Ent (m), G->self, G->self, d);
		qc::VR_Hit_End ();
	}
	else
	{
		int p = bi::spawn ().ofs ();
		Ent (p).set (&qfields::owner, G->self);
		Ent (p).set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
		Ent (p).set (&qfields::solid, qk::SOLID_BBOX);
		Ent (p).set (&qfields::angles, bi::vectoangles (dir));
		Ent (p).set (&qfields::velocity, dir * (xTest == 58.0f ? 600.0f : 1000.0f));
		bi::setorigin (Ent (p), at - (dir * 6.0f));
		int old = G->self.ofs ();
		// (the blast spares you)
		game::self ().set (&qfields::takedamage, qk::DAMAGE_NO);
		G->self = Ent (p);
		G->other = Ent (m);
		if (xTest == 56.0f)
		{
			what = qstr::a_nail.id ();
			Ent (p).set (&qfields::classname, qstr::spike);
			qc::spike_touch ();
		}
		else if (xTest == 57.0f)
		{
			what = qstr::a_rocket.id ();
			Ent (p).set (&qfields::classname, qstr::missile);
			qc::T_MissileTouch ();
		}
		else
		{
			what = qstr::a_grenade.id ();
			Ent (p).set (&qfields::classname, qstr::grenade);
			qc::GrenadeTouch ();
		}
		G->self = Ent (old);
		game::self ().set (&qfields::takedamage, player);
	}
	bi::bprint (bi::sprintf (qstr::poptest_g_s_at_the_head,
	                         xTest,
	                         what,
	                         E (m)->classname.bits (),
	                         quad,
	                         G->vr_decap_pops > pops ? qstr::popped.id () : qstr::not_popped.id (),
	                         G->vr_decap_rolls - rolls));
	bi::bprint (bi::sprintf (qstr::headless_g_gibbed_g_health_g, E (m)->vr_headless, E (m)->vr_gib, E (m)->health));
}

// vr_decap_test.qc:461
void VR_Decap_Test (float xTest)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_Test);
	float t2;
	glm::vec3 at;
	if ((xTest >= 49.0f) && (xTest <= 58.0f))
	{
		qc::VR_Decap_BluntTest (xTest);
		return;
	}
	if ((xTest >= 40.0f) && (xTest <= 48.0f))
	{
		qc::VR_Decap_PopTest (xTest);
		return;
	}
	if (xTest == 32.0f)
	{
		bi::ragdollheld (G->self, qk::cVR_MainHand);
		qc::VR_Gore_Print (Str (QI (bi::sprintf (qstr::gremlingrabtest_held_g_nl, F (OFS_RETURN)).bits ())));
		return;
	}
	if (xTest == 30.0f)
	{
		int small_ = bi::spawn ().ofs ();
		Ent (small_).set (&qfields::vr_rigid, 1.0f);
		Ent (small_).set (&qfields::classname, qstr::vr_smallgib);
		Ent (small_).set (&qfields::vr_sgib, G->time);
		float rejected = !qc::VR_Button_Thrown (Ent (small_));
		Ent (small_).set (&qfields::classname, qstr::gib);
		Ent (small_).set (&qfields::vr_sgib, 0.0f);
		float t90 = qc::VR_Button_Thrown (Ent (small_));
		qc::VR_Gore_Print (Str (QI (bi::sprintf (qstr::buttongibtest_small_rejected_g_large, rejected, t90).bits ())));
		bi::remove (Ent (small_));
		return;
	}
	if (xTest == 31.0f)
	{
		int g_ = bi::find (G->world, fld::classname, qstr::monster_gremlin).ofs ();
		if (g_ != G->world.ofs () && E (g_)->health <= 0.0f)
		{
			const SelfScope selfScope {Ent (g_)};
			game::self ().set (&qfields::solid, qk::SOLID_NOT);
			game::playFrame (game::Fn (fnum::gremlin_flip8));
			qc::VR_Corpse_Watch (Ent (g_));
		}
		return;
	}
	float heads = qc::VR_Decap_TestHeads ();
	float before = G->vr_decap_count;
	float pops = G->vr_decap_pops;
	float t0 = (xTest != 5.0f) && (xTest != 8.0f) && float (xTest != 10.0f);
	if (QI (t0))
	{
		t2 = (xTest < 20.0f) || (xTest >= 24.0f);
	}
	int m = qc::VR_Decap_TestTarget (game::self (), float (t0 && t2)).ofs ();
	if ((xTest == 33.0f) && (m != G->world.ofs ()))
	{
		qc::LightningDamage (E (G->self)->origin + E (G->self)->view_ofs,
		                     E (m)->origin + (0.5f * (E (m)->mins + E (m)->maxs)),
		                     G->self,
		                     1.0f);
		qc::VR_Gore_Print (Str (QI (
		    bi::sprintf (qstr::bodyshocktest_target_s_health_g_corpse, E (m)->classname.bits (), E (m)->health, E (m)->vr_corpse)
		        .bits ())));
		return;
	}
	if (xTest == 8.0f)
	{
		int hl = bi::nextent (G->world).ofs ();
		while (frame.turn () && hl)
		{
			if (E (hl)->vr_headless && !E (hl)->vr_gib && (E (hl)->health <= 0.0f) &&
			    (qbi::vlen (E (hl)->origin - E (G->self)->origin) < 400.0f))
			{
				m = hl;
			}
			hl = bi::nextent (Ent (hl)).ofs ();
		}
	}
	if (m == G->world.ofs ())
	{
		qc::VR_Gore_Print (Str (QI (
		    bi::sprintf (qstr::decaptest_g_no_s_monster_near,
		                 xTest,
		                 (xTest == 5.0f) || (xTest == 8.0f) || (xTest == 10.0f) ? qstr::dead.id () : qstr::live.id ())
		        .bits ())));
		return;
	}
	if (bi::isragdoll (Ent (m)) != 0.0f)
	{
		at = bi::ragdollcut (Ent (m), 6.0f);
	}
	else
	{
		qc::VR_Decap_HeadZone (Ent (m));
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (m)->angles.y);
		glm::vec3 v0 = E (m)->origin + (G->v_forward * G->xHeadForward);
		v0 = v0 + qc::VR_HeadSide (G->v_forward);
		at = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * G->xHeadUp);
	}
	if ((xTest == 19.0f) || (xTest == 28.0f))
	{
		qc::VR_Decap_Sweep (Ent (m), xTest == 28.0f ? 45.0f : 0.0f);
		return;
	}
	if (xTest == 11.0f)
	{
		// (no blow: the next one kills it, a thrown axe's)
		Ent (m).set (&qfields::health, 1.0f);
		qc::VR_Gore_Print (Str (QI (bi::sprintf (qstr::decaptest_11_s_at_health_1, E (m)->classname.bits ()).bits ())));
		return;
	}
	float dmg = 30.0f;
	int what = qstr::empty.id ();
	if (xTest == 8.0f)
	{
		what = qstr::gibbed.id ();
		qc::T_Damage (Ent (m), G->self, G->self, 1000.0f);
	}
	else if (xTest == 5.0f)
	{
		what = qstr::a_slash_at_a_corpse_s.id ();
		qc::VR_Decap_TestBlow (game::self (), at, qk::VR_MTHING_SWORD, qk::VR_MKIND_SLASH, 0.699999988f, 0.0f, 8.0f);
		if (!QI (qc::VR_Decap_CorpseBlow (Ent (m), qk::cVR_MainHand, at)))
		{
			qc::VR_Hit_Begin (qk::QVR_HITKIND_MELEE, qk::cVR_MainHand, at, qbi::normalize (at - E (G->self)->origin));
			qc::T_Damage (Ent (m), G->self, G->self, dmg);
			qc::VR_Hit_End ();
		}
	}
	else if ((xTest == 6.0f) || (xTest == 10.0f))
	{
		what = xTest == 6.0f ? qstr::the_chainsaw.id () : qstr::the_chainsaw_at_a_corpse_s.id ();
		if (xTest == 6.0f)
		{
			Ent (m).set (&qfields::health, 1.0f);
		}
		qc::VR_Decap_TestBlow (game::self (), at, qk::VR_MTHING_SAW, qk::VR_MKIND_SLASH, 0.800000012f, 0.0f, 0.5f);
		float saw = qc::VR_Decap_Saw (Ent (m), qk::cVR_MainHand, at);
		qc::VR_Hit_Begin (qk::QVR_HITKIND_MELEE, qk::cVR_MainHand, at, qbi::normalize (at - E (G->self)->origin));
		qc::VR_DamageCredit_SetWeapon (G->self, WID_CHAINSAW);
		if (saw != 2.0f)
		{
			// (a chainsaw's tick: VR_Chainsaw_Cut)
			G->vr_dmg_dealonly = 1.0f;
			qc::T_Damage (Ent (m), G->self, G->self, 8.0f);
		}
		qc::VR_Hit_End ();
		if (saw == 1.0f)
		{
			qc::VR_Decap_After (Ent (m));
		}
	}
	else if ((xTest >= 20.0f) && (xTest <= 22.0f))
	{
		what = qstr::a_headshot_on_a_corpse.id ();
		glm::vec3 playerOrigin = E (G->self)->origin;
		glm::vec3 away = at - E (m)->origin;
		away.z = 0.0f;
		bi::setorigin (G->self,
		               ((at + (qbi::normalize (away) * 64.0f)) + glm::vec3 (0.0f, 0.0f, 24.0f)) - E (G->self)->view_ofs);
		qc::VR_Decap_TestShot (xTest == 22.0f ? qk::QVR_DECAP_LIGHTNING
		                                      : (xTest == 21.0f ? qk::QVR_DECAP_SSG : qk::QVR_DECAP_SHOTGUN),
		                       at);
		bi::setorigin (G->self, playerOrigin);
	}
	else if ((xTest >= 23.0f) && (xTest <= 27.0f))
	{
		what = qstr::a_blunt_head_blow.id ();
		if ((xTest == 24.0f) || (xTest == 26.0f) || (xTest == 27.0f))
		{
			Ent (m).set (&qfields::health, 1.0f);
		}
		if (xTest == 25.0f)
		{
			Ent (m).set (&qfields::health, 500.0f);
		}
		if (xTest == 26.0f)
		{
			at = E (m)->origin;
			what = qstr::a_blunt_body_blow.id ();
		}
		qc::VR_Decap_TestBlow (game::self (), at, qk::VR_MTHING_FIST, qk::VR_MKIND_POMMEL, 0.699999988f, 0.0f, 8.0f);
		if (xTest == 27.0f)
		{
			int b = qc::VR_Blow (game::self (), qk::cVR_MainHand).ofs ();
			Ent (b).set (&qfields::mh_thing, qk::VR_MTHING_AXE);
			Ent (b).set (&qfields::mh_kind, qk::VR_MKIND_SLASH);
			Ent (b).set (&qfields::mh_wid, WID_MJOLNIR);
			what = qstr::mjolnir_s_head_blow.id ();
		}
		if (xTest == 23.0f)
		{
			if (!QI (qc::VR_Decap_CorpseBlow (Ent (m), qk::cVR_MainHand, at)))
			{
				qc::T_Damage (Ent (m), G->self, G->self, dmg);
			}
		}
		else
		{
			qc::VR_Hit_Begin (qk::QVR_HITKIND_MELEE, qk::cVR_MainHand, at, qbi::normalize (at - E (G->self)->origin));
			qc::T_Damage_VRMelee (Ent (m), G->self, G->self, dmg);
			qc::VR_Hit_End ();
		}
	}
	else if ((xTest >= 12.0f) && (xTest <= 18.0f))
	{
		float weapon = qk::QVR_DECAP_SHOTGUN;
		glm::vec3 aim = at;
		switch (qcpp_case (xTest))
		{
			case 12:
				what = qstr::a_shotgun_headshot.id ();
				Ent (m).set (&qfields::health, qc::VR_Decap_TestBlastDamage (weapon) - 1.0f);
				break;
			case 13:
				weapon = qk::QVR_DECAP_SSG;
				what = qstr::a_super_shotgun_headshot.id ();
				Ent (m).set (&qfields::health, qc::VR_Decap_TestBlastDamage (weapon) - 1.0f);
				break;
			case 14:
				weapon = qk::QVR_DECAP_SSG;
				what = qstr::a_super_shotgun_headshot_overkill.id ();
				Ent (m).set (&qfields::health, 1.0f);
				break;
			case 15:
				weapon = qk::QVR_DECAP_LIGHTNING;
				what = qstr::a_lightning_bolt_at_the_head.id ();
				Ent (m).set (&qfields::health, 1.0f);
				break;
			case 16:
				what = qstr::a_shotgun_body_shot.id ();
				Ent (m).set (&qfields::health, 1.0f);
				aim = E (m)->origin + glm::vec3 (0.0f, 0.0f, 4.0f);
				break;
			case 17:
				what = qstr::a_shotgun_headshot_not_killing.id ();
				Ent (m).set (&qfields::health, qbi::max_ (E (m)->health, 500.0f));
				break;
			default:
				weapon = qk::QVR_DECAP_LIGHTNING;
				what = qstr::a_lightning_bolt_at_the_body.id ();
				Ent (m).set (&qfields::health, 1.0f);
				aim = E (m)->origin + glm::vec3 (0.0f, 0.0f, 4.0f);
				break;
		}
		if (QCPP_SEQ (E (m)->classname, qstr::monster_zombie))
		{
			// (a zombie: its own health, as it always is)
			Ent (m).set (&qfields::health, 60.0f);
		}
		qc::VR_Gore_Print (Str (QI (bi::sprintf (qstr::decaptest_g_at_health_g_nl, xTest, E (m)->health).bits ())));
		qc::VR_Decap_TestShot (weapon, aim);
	}
	else
	{
		float thing = (xTest == 9.0f) || (xTest == 61.0f) || (xTest == 29.0f) ? qk::VR_MTHING_AXE : qk::VR_MTHING_SWORD;
		float kind = qk::VR_MKIND_SLASH;
		float f = 0.699999988f;
		float along = 0.0f;
		float speed = 8.0f;
		switch (qcpp_case (xTest))
		{
			case 2:
				what = qstr::a_stab.id ();
				along = 1.0f;
				break;
			case 3:
				what = qstr::a_pommel_strike.id ();
				f = -0.150000006f;
				kind = qk::VR_MKIND_POMMEL;
				break;
			case 4:
				what = qstr::a_slow_slash.id ();
				speed = qbi::max_ (0.200000003f, qbi::cvar_hget (G->cvarh_vr_decap_speed) * 0.5f);
				break;
			case 7:
				what = qstr::a_slash_at_full_health.id ();
				dmg = 10.0f;
				break;
			case 61:
				what = qstr::an_axe_s_slash_swept_through.id ();
				f = 0.850000024f;
				break;
			case 29:
				what = qstr::an_axe_s_chop_swept_into.id ();
				f = 0.850000024f;
				at = at - glm::vec3 (0.0f, 0.0f, 16.0f);
				break;
			default:
				what = xTest == 9.0f ? qstr::an_axe_s_slash.id () : qstr::a_sword_s_slash.id ();
				f = xTest == 9.0f ? 0.850000024f : 0.699999988f;
				break;
		}
		if (xTest != 7.0f)
		{
			Ent (m).set (&qfields::health, 1.0f);
		}
		qc::VR_Decap_TestBlow (game::self (), at, thing, kind, f, along, speed);
		if (xTest == 29.0f)
		{
			int cb = qc::VR_Blow (game::self (), qk::cVR_MainHand).ofs ();
			glm::vec3 down = qbi::normalize (E (cb)->mh_c_dir + glm::vec3 (0.0f, 0.0f, -1.0f));
			Ent (cb).set (&qfields::mh_c_dir, down);
			Ent (cb).set (&qfields::mh_vgrip, qc::VR_Blow_ToPlaySpace (game::self (), down) * speed);
			Ent (cb).set (&qfields::mh_vfar, E (cb)->mh_vgrip);
			Ent (cb).set (&qfields::mh_vnear, E (cb)->mh_vgrip);
		}
		if ((xTest == 61.0f) || (xTest == 29.0f))
		{
			float struck = qc::VR_Decap_TestSweep (game::self (), Ent (m), at);
			int ternary_77544 = struck != 0.0f ? qstr::strikes.id () : qstr::misses.id ();
			int ternary_77545 = E (m)->vr_knockdown == 1.0f ? qstr::knocked_down.id () : qstr::empty.id ();
			int t91 = qc::VR_Blow (game::self (), qk::cVR_MainHand).ofs ();
			qc::VR_Gore_Print (Str (
			    QI (bi::sprintf (qstr::decaptest_61_the_sweep_s_s,
			                     ternary_77544,
			                     E (m)->classname.bits (),
			                     ternary_77545,
			                     E (t91)->mh_c_pos)
			            .bits ())));
			if (!QI (struck))
			{
				m = G->world.ofs ();
			}
			else
			{
				at = E (qc::VR_Blow (game::self (), qk::cVR_MainHand))->mh_c_pos;
			}
		}
		if (m != G->world.ofs ())
		{
			qc::VR_Hit_Begin (qk::QVR_HITKIND_MELEE, qk::cVR_MainHand, at, qbi::normalize (at - E (G->self)->origin));
			qc::T_Damage_VRMelee (Ent (m), G->self, G->self, dmg);
			qc::VR_Hit_End ();
		}
		// (not in the call's arguments: a call there overwrites the ones before it)
	}
	float headsNow = qc::VR_Decap_TestHeads ();
	float rag = bi::isragdoll (Ent (m));
	int ternary_77548 = G->vr_decap_count > before ? qstr::beheaded.id () : qstr::not_beheaded.id ();
	qc::VR_Gore_Print (Str (QI (
	    bi::sprintf (qstr::decaptest_g_s_on_s_s,
	                 xTest,
	                 what,
	                 E (m)->classname.bits (),
	                 ternary_77548,
	                 E (m)->health,
	                 E (m)->vr_headless)
	        .bits ())));
	qc::VR_Gore_Print (Str (QI (
	    bi::sprintf (qstr::ragdoll_g_heads_g_g_popped, rag, heads, headsNow, G->vr_decap_pops - pops, E (m)->vr_gib).bits ())));
	if ((G->vr_decap_count > before) && (G->vr_decap_lasthead != G->world))
	{
		int h = G->vr_decap_lasthead.ofs ();
		glm::vec3 neck = bi::ragdollcut (Ent (m), 4.0f);
		qc::VR_Gore_Print (Str (QI (
		    bi::sprintf (qstr::decaptest_head_s_at_v_the,
		                 E (h)->model.bits (),
		                 E (h)->origin,
		                 neck,
		                 qbi::vlen (E (h)->velocity),
		                 E (h)->velocity)
		        .bits ())));
		qc::VR_Gore_Print (Str (QI (
		    bi::sprintf (qstr::spin_1f_rad_s_v_gib, qbi::vlen (E (h)->vr_spin), E (h)->vr_spin, E (h)->vr_gib, E (h)->vr_rigid)
		        .bits ())));
	}
}

// vr_decap_test.qc:722
void VR_Decap_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_TestFrame);
	float ask = qbi::cvar_hget (G->cvarh_vr_decap_test);
	if (!QI (ask))
	{
		return;
	}
	bi::cvar_set (qstr::vr_decap_test, qstr::n0);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (p == G->world.ofs ())
	{
		return;
	}
	int oself = G->self.ofs ();
	G->self = Ent (p);
	if (qbi::cvar_hget (G->cvarh_vr_gore_test_crowd) > 0.0f)
	{
		qc::VR_Gore_TestCrowd (ask, 1.0f);
		G->self = Ent (oself);
		return;
	}
	qc::VR_Decap_Test (ask);
	G->self = Ent (oself);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
