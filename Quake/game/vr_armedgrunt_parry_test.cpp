// vr_armedgrunt_parry_test.cpp -- the game code of QuakeC's vr_armedgrunt_parry_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_armedgrunt.h"
#include "decls/combat.h"
#include "decls/orig_mon_ogre.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_armedgrunt_pose.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_armedgrunt_parry_test.h"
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
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGPT2_Print = 21001;
constexpr int VR_AGPT2_Check = 21002;
constexpr int VR_AGPT2_Hold = 21003;
constexpr int VR_AGPT2_Miss = 21004;
constexpr int VR_AGPT2_Blow = 21005;
constexpr int VR_AGPT2_At = 21006;
constexpr int VR_AGPT2_WeaponBlow = 21007;
constexpr int VR_AGPT2_End = 21008;
constexpr int VR_AGPar_Test = 21009;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_blade_through_its_weapon_1f {73015}; // "(a blade through its weapon: %.1f units from it, %g damag..."
constexpr game::StrImm agparry {73014}; // "agparry"
constexpr game::StrImm agparry_s_nl {73013}; // "agparry: %s\n"
constexpr game::StrImm behind_parried_g_g_damage_unparried {73028}; // "behind: parried %g, %g damage (unparried %g), why '%s' (a..."
constexpr game::StrImm from_behind {71907}; // "from behind"
constexpr game::StrImm head {57789}; // "head"
constexpr game::StrImm its_parry_down_able_g_s {73030}; // "(its parry down: able %g '%s', ready in %.2f, seen %.2f a..."
constexpr game::StrImm its_parry_s_pose_its_weapon {73031}; // "(its parry's pose: its weapon's middle %v, its line %v, b..."
constexpr game::StrImm legs {61226}; // "legs"
constexpr game::StrImm missed_its_weapon {71943}; // "missed its weapon"
constexpr game::StrImm monster_ogre {53624}; // "monster_ogre"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm ogre_its_parry_up_2f_parried {73033}; // "ogre: its parry up %.2f, parried %g, %g damage (kept %g o..."
constexpr game::StrImm s_1f_units_from_its_weapon {73027}; // "%s: %.1f units from its weapon, parried %g, %g damage (un..."
constexpr game::StrImm second_parried_g_in_all_g {73017}; // "second: parried %g in all, %g damage, disarmed %g, lying ..."
constexpr game::StrImm the_chainsaw_s_way_meets_its {73029}; // "(the chainsaw's way meets its weapon held ready: %g, its ..."
constexpr game::StrImm the_ogre_at_v_the_blow {73032}; // "(the ogre at %v, the blow's point %v, body space)"
constexpr game::StrImm vr_agrunt_dual_pickup {51271}; // "vr_agrunt_dual_pickup"
constexpr game::StrImm vr_agrunt_parry {51302}; // "vr_agrunt_parry"
constexpr game::StrImm vr_agrunt_parry_chance {51303}; // "vr_agrunt_parry_chance"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm weapon_parried_g_g_damage_kept {73016}; // "weapon: parried %g, %g damage (kept %g of 20), still arme..."
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_armedgrunt_parry_test.qc:24
void VR_AGPT2_Print (Str s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT2_Print);
	// void(string s) VR_AGPT2_Print = { bprint(sprintf("agparry: %s\n", s)); };
	bi::bprint (bi::sprintf (qstr::agparry_s_nl, s));
}

// vr_armedgrunt_parry_test.qc:27
void VR_AGPT2_Check (Str what, float ok)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT2_Check);
	int tag;
	// string tag = vr_test_tag;
	tag = G->vr_test_tag.id ();
	// vr_test_tag = "agparry";
	G->vr_test_tag = qstr::agparry;
	// VR_Test_Check(ok, what);
	qc::VR_Test_Check (ok, what);
	// vr_test_tag = tag;
	G->vr_test_tag = game::Str (tag);
	// };
}

// vr_armedgrunt_parry_test.qc:36
void VR_AGPT2_Hold (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT2_Hold);
	// g.think = SUB_Null;
	g_.set (&qfields::think, G->SUB_Null);
	// g.nextthink = -1;
	g_.set (&qfields::nextthink, -1.0f);
	// g.enemy = vr_agt_player;
	g_.set (&qfields::enemy, G->vr_agt_player);
	// g.health = 1000;
	g_.set (&qfields::health, 1000.0f);
	// g.pain_finished = 0;
	g_.set (&qfields::pain_finished, 0.0f);
	// g.vr_ag_act = 0;
	g_.set (&qfields::vr_ag_act, 0.0f);
	// g.vr_ar_type = 0;
	g_.set (&qfields::vr_ar_type, 0.0f);
	// g.vr_ar_mask = 0;
	g_.set (&qfields::vr_ar_mask, 0.0f);
	// };
}

// vr_armedgrunt_parry_test.qc:52
float VR_AGPT2_Miss (Ent g_, glm::vec3 c0, glm::vec3 c1, glm::vec3 along)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT2_Miss);
	float best, k;
	glm::vec3 c;
	// VR_AG_WeaponLine(g.vr_ag_prop);
	qc::VR_AG_WeaponLine (E (g_)->vr_ag_prop);
	// float best = 100000;
	best = 100000.0f;
	// for(k = 0; k <= 8; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k <= 8.0f))
			break;
		// vector c = c0 + (c1 - c0) * (k / 8);
		c = c0 + ((c1 - c0) * (k / 8.0f));
		// best = min(best, VR_AG_SegDist(c - along * 26, c + along * 6, vr_ag_wa, vr_ag_wb));
		best = qbi::min_ (best, qc::VR_AG_SegDist (c - (along * 26.0f), c + (along * 6.0f), G->vr_ag_wa, G->vr_ag_wb));
		// }
		k = k + 1.0f;
	}
	// return best;
	return best;
}

// vr_armedgrunt_parry_test.qc:68
float VR_AGPT2_Blow (Ent g_, glm::vec3 c0, glm::vec3 c1, glm::vec3 along, glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT2_Blow);
	float mult, h0;
	int p, b;
	glm::vec3 dir;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity oldself = self;
	// self = p;
	{
		const SelfScope selfScope {Ent (p)};
		// p.weapon = WID_SWORD;
		Ent (p).set (&qfields::weapon, 13.0f);
		// entity b = VR_Blow(cVR_MainHand);
		b = qc::VR_Blow (game::self (), qk::cVR_MainHand).ofs ();
		// b.mh_n = 2;
		Ent (b).set (&qfields::mh_n, 2.0f);
		// b.mh_pp[0] = c0 - along * 26;
		QSETV3 (b, fld::mh_pp, 718842, c0 - (along * 26.0f));
		// b.mh_pp[1] = c0 + along * 6;
		QSETV3 (b, I (g::mh_pp + 3), 718846, c0 + (along * 6.0f));
		// b.mh_cp[0] = c1 - along * 26;
		QSETV3 (b, fld::mh_cp, 718850, c1 - (along * 26.0f));
		// b.mh_cp[1] = c1 + along * 6;
		QSETV3 (b, I (g::mh_cp + 3), 718854, c1 + (along * 6.0f));
		// vector dir = normalize(c1 - c0);
		dir = qbi::normalize (c1 - c0);
		// float mult = VR_Melee_Positional(g, at, dir);
		mult = qc::VR_Melee_Positional (g_, at, dir);
		// vr_agpt2_expect = VR_Melee_CapDamage(20 * mult, mult);
		G->vr_agpt2_expect = qc::VR_Melee_CapDamage (20.0f * mult, mult);
		// float h0 = g.health;
		h0 = E (g_)->health;
		// VR_Hit_Begin(QVR_HITKIND_MELEE, cVR_MainHand, at, dir);
		qc::VR_Hit_Begin (qk::QVR_HITKIND_MELEE, qk::cVR_MainHand, at, dir);
		// T_Damage_VRMelee(g, p, p, 20);
		qc::T_Damage_VRMelee (g_, Ent (p), Ent (p), 20.0f);
		// VR_Hit_End();
		qc::VR_Hit_End ();
		// b.mh_n = 0;
		Ent (b).set (&qfields::mh_n, 0.0f);
		// self = oldself;
	}
	// return h0 - g.health;
	return h0 - E (g_)->health;
}

// vr_armedgrunt_parry_test.qc:92
glm::vec3 VR_AGPT2_At (Ent g_, glm::vec3 l)
{
	const FnFrame frame (fnum::VR_AGPT2_At);
	glm::vec3 v0;
	// vector(entity g, vector l) VR_AGPT2_At = { VR_AGP_Body(g); return g.origin + VR_AGP_ToWorld(l); };
	qc::VR_AGP_Body (g_);
	v0 = E (g_)->origin;
	v0 = v0 + qc::VR_AGP_ToWorld (l);
	return v0;
}

// vr_armedgrunt_parry_test.qc:96
float VR_AGPT2_WeaponBlow (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT2_WeaponBlow);
	float miss, d;
	glm::vec3 mid, along, side, at;
	// VR_AG_WeaponLine(g.vr_ag_prop);
	qc::VR_AG_WeaponLine (E (g_)->vr_ag_prop);
	// vector mid = (vr_ag_wa + vr_ag_wb) * 0.5;
	mid = (G->vr_ag_wa + G->vr_ag_wb) * 0.5f;
	// vector along = g.origin - vr_agt_player.origin;
	along = E (g_)->origin - E (G->vr_agt_player)->origin;
	// along_z = 0;
	along.z = 0.0f;
	// along = normalize(along);
	along = qbi::normalize (along);
	// vector side = VR_Cross(along, '0 0 1');
	side = qc::VR_Cross (along, glm::vec3 (0.0f, 0.0f, 1.0f));
	// float miss = VR_AGPT2_Miss(g, mid - side * 14, mid + side * 14, along);
	miss = qc::VR_AGPT2_Miss (g_, mid - (side * 14.0f), mid + (side * 14.0f), along);
	// vector at = VR_AGPT2_At(g, VR_AGPar_Chest(g));
	at = qc::VR_AGPT2_At (g_, qc::VR_AGPar_Chest (g_));
	// if((at - mid) * along < 0)
	if (qdot (at - mid, along) < 0.0f)
	{
		// at = mid + along * 4;
		at = mid + (along * 4.0f);
	}
	// float d = VR_AGPT2_Blow(g, mid - side * 14, mid + side * 14, along, at);
	d = qc::VR_AGPT2_Blow (g_, mid - (side * 14.0f), mid + (side * 14.0f), along, at);
	// vr_agpt2_expect, vr_agpar_why));
	qc::VR_AGPT2_Print (Str (
	    QI (bi::sprintf (qstr::a_blade_through_its_weapon_1f, miss, d, G->vr_agpt2_expect, G->vr_agpar_why).bits ())));
	// return d;
	return d;
}

// vr_armedgrunt_parry_test.qc:118
void VR_AGPT2_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT2_End);
	float t0;
	int p, tag;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// cvar_set("vr_agrunt_parry_chance", ftos(vr_agpt2_chance));
	bi::cvar_set (qstr::vr_agrunt_parry_chance, Str (QI (bi::ftos (G->vr_agpt2_chance).bits ())));
	// cvar_set("vr_agrunt_parry", ftos(vr_agpt2_parry));
	bi::cvar_set (qstr::vr_agrunt_parry, Str (QI (bi::ftos (G->vr_agpt2_parry).bits ())));
	// cvar_set("vr_agrunt_dual_pickup", ftos(vr_agpt2_dual));
	bi::cvar_set (qstr::vr_agrunt_dual_pickup, Str (QI (bi::ftos (G->vr_agpt2_dual).bits ())));
	// if(vr_agpt2_ogre)
	if (G->vr_agpt2_ogre)
	{
		// remove(vr_agpt2_ogre);
		bi::remove (G->vr_agpt2_ogre);
		// vr_agpt2_ogre = world;
		G->vr_agpt2_ogre = G->world;
	}
	// string tag = vr_test_tag;
	tag = G->vr_test_tag.id ();
	// vr_test_tag = "agparry"; // (its checks' prefix: VR_AGPT2_Check; agtest's again for its "test N over")
	G->vr_test_tag = qstr::agparry;
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// vr_test_tag = tag;
	G->vr_test_tag = game::Str (tag);
	// p.flags = p.flags - (p.flags & FL_NOTARGET);
	t0 = E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET);
	Ent (p).set (&qfields::flags, t0);
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
}

// vr_armedgrunt_parry_test.qc:139
void VR_AGPar_Test ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPar_Test);
	float t6 = F (87702); // (read before written on a path: the VM's slot)
	float d1, kept, d2, hz, ternary, y, off, ternary_77287, miss, d, d5, able, h0, d7, kept7, t0;
	int p, g_, lying, what, oldself, o, t1;
	glm::vec3 c0 = QV (77270); // (read before written on a path: the VM's slot)
	glm::vec3 c1 = QV (77273); // (read before written on a path: the VM's slot)
	glm::vec3 along, at, wl, to, toP, v0, v1;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// p.flags = p.flags | FL_NOTARGET;
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
		// vr_agpt2_chance = cvar_hget(cvarh_vr_agrunt_parry_chance);
		G->vr_agpt2_chance = qbi::cvar_hget (G->cvarh_vr_agrunt_parry_chance);
		// vr_agpt2_parry = cvar_hget(cvarh_vr_agrunt_parry);
		G->vr_agpt2_parry = qbi::cvar_hget (G->cvarh_vr_agrunt_parry);
		// cvar_set("vr_agrunt_parry_chance", "1");
		bi::cvar_set (qstr::vr_agrunt_parry_chance, qstr::n1);
		// cvar_set("vr_agrunt_parry", "1");
		bi::cvar_set (qstr::vr_agrunt_parry, qstr::n1);
		// vr_agpt2_dual = cvar_hget(cvarh_vr_agrunt_dual_pickup);
		G->vr_agpt2_dual = qbi::cvar_hget (G->cvarh_vr_agrunt_dual_pickup);
		// cvar_set("vr_agrunt_dual_pickup", "0");
		bi::cvar_set (qstr::vr_agrunt_dual_pickup, qstr::n0);
		// vr_agt_grunt = VR_AGT_Spawn(WID_SWORD, 70);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (13.0f, 70.0f);
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// vr_agt_until = time + 0.5;
		G->vr_agt_until = G->time + 0.5f;
		// return;
		return;
	}
	// if(time < vr_agt_until)
	if (G->time < G->vr_agt_until)
	{
		// if(vr_agpt2_ogre)
		if (G->vr_agpt2_ogre)
		{
			// vr_agpt2_ogre.vr_melee_begun = time; // (its chainsaw's attack under way: the grunt sees it coming)
			G->vr_agpt2_ogre.set (&qfields::vr_melee_begun, G->time);
			// vr_melee_begun_last = time;
			G->vr_melee_begun_last = G->time;
		}
		// return;
		return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// VR_AGPT2_Hold(g);
		qc::VR_AGPT2_Hold (Ent (g_));
		// vr_agpt2_n0 = vr_agpar_n;
		G->vr_agpt2_n0 = G->vr_agpar_n;
		// float d1 = VR_AGPT2_WeaponBlow(g);
		d1 = qc::VR_AGPT2_WeaponBlow (Ent (g_));
		// float kept = 20 * cvar_hget(cvarh_vr_agrunt_parry_damage);
		kept = 20.0f * qbi::cvar_hget (G->cvarh_vr_agrunt_parry_damage);
		// VR_AGPT2_Check(sprintf("weapon: parried %g, %g damage (kept %g of 20), still armed %g:", vr_agpar_n - vr_agpt2_n0, d1,
		// kept, g.vr_ag_prop != world), vr_agpar_n == vr_agpt2_n0 + 1 && fabs(d1 - kept) < 0.01 && g.vr_ag_prop != world);
		bi::sprintf (qstr::weapon_parried_g_g_damage_kept,
		             G->vr_agpar_n - G->vr_agpt2_n0,
		             d1,
		             kept,
		             float (E (g_)->vr_ag_prop != G->world));
		t0 = G->vr_agpar_n == (G->vr_agpt2_n0 + 1.0f);
		t1 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t6 = qbi::fabs (d1 - kept) < 0.00999999978f;
		}
		t0 = t0 && t6;
		if (QI (t0))
		{
			t6 = E (g_)->vr_ag_prop != G->world;
		}
		qc::VR_AGPT2_Check (Str (t1), float (t0 && t6));
		// VR_AGPT2_Hold(g);
		qc::VR_AGPT2_Hold (Ent (g_));
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// vr_agt_until = time + 0.6;
		G->vr_agt_until = G->time + 0.600000024f;
		// return;
		return;
	}
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// VR_AGPT2_Hold(g);
		qc::VR_AGPT2_Hold (Ent (g_));
		// vr_agpt2_fb0 = vr_ag_feedbacks;
		G->vr_agpt2_fb0 = G->vr_ag_feedbacks;
		// float d2 = VR_AGPT2_WeaponBlow(g);
		d2 = qc::VR_AGPT2_WeaponBlow (Ent (g_));
		// entity lying = VR_AGT_LyingNear(g.origin);
		lying = qc::VR_AGT_LyingNear (E (g_)->origin).ofs ();
		// vr_agpar_n - vr_agpt2_n0, d2, g.vr_ag_prop == world, lying.netname, vr_ag_feedbacks - vr_agpt2_fb0),
		t6 = G->vr_ag_feedbacks - G->vr_agpt2_fb0;
		bi::sprintf (qstr::second_parried_g_in_all_g,
		             G->vr_agpar_n - G->vr_agpt2_n0,
		             d2,
		             float (E (g_)->vr_ag_prop == G->world),
		             E (lying)->netname.bits (),
		             t6);
		// vr_agpar_n == vr_agpt2_n0 + 2 && g.vr_ag_prop == world && lying != world && vr_ag_feedbacks == vr_agpt2_fb0 + 1);
		t0 = G->vr_agpar_n == (G->vr_agpt2_n0 + 2.0f);
		t1 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t6 = E (g_)->vr_ag_prop == G->world;
		}
		t0 = t0 && t6;
		t6 = lying != G->world.ofs ();
		t0 = t0 && t6;
		if (QI (t0))
		{
			t6 = G->vr_ag_feedbacks == (G->vr_agpt2_fb0 + 1.0f);
		}
		qc::VR_AGPT2_Check (Str (t1), float (t0 && t6));
		// VR_AGT_Remove(g);
		qc::VR_AGT_Remove (Ent (g_));
		// VR_AGT_ClearWeapons();
		qc::VR_AGT_ClearWeapons ();
		// vr_agt_grunt = VR_AGT_Spawn(WID_SWORD, 70);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (13.0f, 70.0f);
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// vr_agt_until = time + 0.5;
		G->vr_agt_until = G->time + 0.5f;
		// return;
		return;
	}
	// if(vr_agt_step == 3 || vr_agt_step == 4)
	if ((G->vr_agt_step == 3.0f) || (G->vr_agt_step == 4.0f))
	{
		// VR_AGPT2_Hold(g);
		qc::VR_AGPT2_Hold (Ent (g_));
		// vr_agpt2_n0 = vr_agpar_n;
		G->vr_agpt2_n0 = G->vr_agpar_n;
		// VR_AG_WeaponLine(g.vr_ag_prop);
		qc::VR_AG_WeaponLine (E (g_)->vr_ag_prop);
		// VR_AGP_Body(g);
		qc::VR_AGP_Body (Ent (g_));
		// vector along = g.origin - p.origin;
		along = E (g_)->origin - E (p)->origin;
		// along_z = 0;
		along.z = 0.0f;
		// along = normalize(along);
		along = qbi::normalize (along);
		// if(vr_agt_step == 3)
		if (G->vr_agt_step == 3.0f)
		{
			// vector wl = VR_AGP_ToLocal((vr_ag_wa + vr_ag_wb) * 0.5 - g.origin);
			wl = qc::VR_AGP_ToLocal (((G->vr_ag_wa + G->vr_ag_wb) * 0.5f) - E (g_)->origin);
			// float hz = g.view_ofs_z > 0 ? g.view_ofs_z : 22;
			if (E (g_)->view_ofs.z > 0.0f)
			{
				ternary = E (g_)->view_ofs.z;
			}
			else
			{
				ternary = 22.0f;
			}
			hz = ternary;
			// float y = 0;
			y = 0.0f;
			// for(off = 6; off <= 10; off += 2)
			off = 6.0f;
			for (;;)
			{
				frame.loop ();
				if (!(off <= 10.0f))
					break;
				// y = wl_y < 0 ? off : -off;
				if (wl.y < 0.0f)
				{
					ternary_77287 = off;
				}
				else
				{
					ternary_77287 = 0.0f - off;
				}
				y = ternary_77287;
				// c0 = VR_AGPT2_At(g, [2, y, hz + 16]);
				v0.x = 2.0f;
				v0.y = y;
				v0.z = hz + 16.0f;
				c0 = qc::VR_AGPT2_At (Ent (g_), v0);
				// c1 = VR_AGPT2_At(g, [2, y, hz - 4]);
				v0.x = 2.0f;
				v0.y = y;
				v0.z = hz - 4.0f;
				c1 = qc::VR_AGPT2_At (Ent (g_), v0);
				// if(VR_AGPT2_Miss(g, c0 - along * 4, c1 - along * 4, along) >= 8)
				t0 = qc::VR_AGPT2_Miss (Ent (g_), c0 - (along * 4.0f), c1 - (along * 4.0f), along) >= 8.0f;
				if (QI (t0))
				{
					// break;
					break;
				}
				// }
				off = off + 2.0f;
			}
			// at = VR_AGPT2_At(g, [2, y * 0.5, hz]);
			v0.x = 2.0f;
			v0.y = y * 0.5f;
			v0.z = hz;
			at = qc::VR_AGPT2_At (Ent (g_), v0);
			// what = "head";
			what = qstr::head.id ();
			// else
			// c0 = VR_AGPT2_At(g, [6, -14, -16]);
		}
		else
		{
			c0 = qc::VR_AGPT2_At (Ent (g_), glm::vec3 (6.0f, -14.0f, -16.0f));
			// c1 = VR_AGPT2_At(g, [6, 14, -16]);
			c1 = qc::VR_AGPT2_At (Ent (g_), glm::vec3 (6.0f, 14.0f, -16.0f));
			// at = VR_AGPT2_At(g, [2, 0, -16]);
			at = qc::VR_AGPT2_At (Ent (g_), glm::vec3 (2.0f, 0.0f, -16.0f));
			// what = "legs";
			what = qstr::legs.id ();
			// float miss = VR_AGPT2_Miss(g, c0 - along * 4, c1 - along * 4, along);
		}
		miss = qc::VR_AGPT2_Miss (Ent (g_), c0 - (along * 4.0f), c1 - (along * 4.0f), along);
		// float d = VR_AGPT2_Blow(g, c0 - along * 4, c1 - along * 4, along, at);
		d = qc::VR_AGPT2_Blow (Ent (g_), c0 - (along * 4.0f), c1 - (along * 4.0f), along, at);
		// vr_agpar_n - vr_agpt2_n0, d, vr_agpt2_expect, vr_agpar_why),
		bi::sprintf (qstr::s_1f_units_from_its_weapon, what, miss, G->vr_agpar_n - G->vr_agpt2_n0, d, G->vr_agpt2_expect, G->vr_agpar_why);
		// vr_agpar_n == vr_agpt2_n0 && fabs(d - vr_agpt2_expect) < 0.01 && d > 0 && vr_agpar_why == "missed its weapon");
		t0 = G->vr_agpar_n == G->vr_agpt2_n0;
		t1 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t6 = qbi::fabs (d - G->vr_agpt2_expect) < 0.00999999978f;
		}
		t0 = t0 && t6;
		t0 = t0 && (d > 0.0f);
		qc::VR_AGPT2_Check (Str (t1), float (t0 && QCPP_SEQ (G->vr_agpar_why, qstr::missed_its_weapon)));
		// VR_AGT_Remove(g);
		qc::VR_AGT_Remove (Ent (g_));
		// vr_agt_grunt = VR_AGT_Spawn(WID_SWORD, 70);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (13.0f, 70.0f);
		// if(vr_agt_step == 4)
		if (G->vr_agt_step == 4.0f)
		{
			// vr_agt_grunt.angles_y = vr_agt_grunt.angles_y + 180; // (its back to you)
			QSETF (G->vr_agt_grunt, fld::angles_y, 719263, E (G->vr_agt_grunt)->angles.y + 180.0f);
		}
		// vr_agt_step = vr_agt_step + 1;
		G->vr_agt_step = G->vr_agt_step + 1.0f;
		// vr_agt_until = time + 0.5;
		G->vr_agt_until = G->time + 0.5f;
		// return;
		return;
	}
	// if(vr_agt_step == 5)
	if (G->vr_agt_step == 5.0f)
	{
		// VR_AGPT2_Hold(g);
		qc::VR_AGPT2_Hold (Ent (g_));
		// vr_agpt2_n0 = vr_agpar_n;
		G->vr_agpt2_n0 = G->vr_agpar_n;
		// float d5 = VR_AGPT2_WeaponBlow(g);
		d5 = qc::VR_AGPT2_WeaponBlow (Ent (g_));
		// vr_agpar_n - vr_agpt2_n0, d5, vr_agpt2_expect, vr_agpar_why, g.vr_ag_prop != world, g.vr_ag_took_at > 0,
		t6 = E (g_)->vr_ag_took_at > 0.0f;
		// g.vr_ag_tug_pl != world),
		bi::sprintf (qstr::behind_parried_g_g_damage_unparried,
		             G->vr_agpar_n - G->vr_agpt2_n0,
		             d5,
		             G->vr_agpt2_expect,
		             G->vr_agpar_why,
		             float (E (g_)->vr_ag_prop != G->world),
		             t6,
		             float (E (g_)->vr_ag_tug_pl != G->world));
		// vr_agpar_n == vr_agpt2_n0 && fabs(d5 - vr_agpt2_expect) < 0.01 && vr_agpar_why == "from behind");
		t0 = G->vr_agpar_n == G->vr_agpt2_n0;
		t1 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t6 = qbi::fabs (d5 - G->vr_agpt2_expect) < 0.00999999978f;
		}
		t0 = t0 && t6;
		qc::VR_AGPT2_Check (Str (t1), float (t0 && QCPP_SEQ (G->vr_agpar_why, qstr::from_behind)));
		// VR_AGT_Remove(g);
		qc::VR_AGT_Remove (Ent (g_));
		// vr_agt_grunt = VR_AGT_Spawn(WID_SWORD, 110);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (13.0f, 110.0f);
		// g = vr_agt_grunt;
		g_ = G->vr_agt_grunt.ofs ();
		// vector to = p.origin - g.origin;
		to = E (p)->origin - E (g_)->origin;
		// to_z = 0;
		to.z = 0.0f;
		// entity oldself = self;
		oldself = G->self.ofs ();
		// self = spawn();
		G->self = Ent (bi::spawn ().ofs ());
		// setorigin(self, g.origin + normalize(to) * 56);
		v0 = E (g_)->origin;
		v1 = qbi::normalize (to) * 56.0f;
		bi::setorigin (G->self, v0 + v1);
		// self.classname = "monster_ogre";
		game::self ().set (&qfields::classname, qstr::monster_ogre);
		// monster_ogre();
		qc::VR_AGR_StockOgre (game::self ());
		// self.angles_y = vectoyaw(g.origin - self.origin);
		bi::vectoyaw (E (g_)->origin - E (G->self)->origin);
		QSETF (G->self, fld::angles_y, 719333, F (OFS_RETURN));
		// vr_agpt2_ogre = self;
		G->vr_agpt2_ogre = G->self;
		// self = oldself;
		G->self = Ent (oldself);
		// vr_agt_step = 6;
		G->vr_agt_step = 6.0f;
		// vr_agt_until = time + 1; // (its start: walkmonster_start_go, up to 0.6 s on)
		G->vr_agt_until = G->time + 1.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 6)
	if (G->vr_agt_step == 6.0f)
	{
		// VR_AGPT2_Hold(g);
		qc::VR_AGPT2_Hold (Ent (g_));
		// g.enemy = vr_agpt2_ogre;
		Ent (g_).set (&qfields::enemy, G->vr_agpt2_ogre);
		// vector toP = p.origin - g.origin;
		toP = E (p)->origin - E (g_)->origin;
		// toP_z = 0;
		toP.z = 0.0f;
		// setorigin(vr_agpt2_ogre, g.origin + normalize(toP) * 56 + '0 0 1' * (vr_agpt2_ogre.origin_z - g.origin_z));
		v0 = E (g_)->origin;
		v1 = qbi::normalize (toP) * 56.0f;
		v0 = v0 + v1;
		bi::setorigin (G->vr_agpt2_ogre,
		               v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * (E (G->vr_agpt2_ogre)->origin.z - E (g_)->origin.z)));
		// vr_agpt2_ogre.velocity = '0 0 0';
		G->vr_agpt2_ogre.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// vr_agpt2_ogre.angles_y = vectoyaw(g.origin - vr_agpt2_ogre.origin);
		bi::vectoyaw (E (g_)->origin - E (G->vr_agpt2_ogre)->origin);
		QSETF (G->vr_agpt2_ogre, fld::angles_y, 719369, F (OFS_RETURN));
		// g.angles_y = vectoyaw(vr_agpt2_ogre.origin - g.origin);
		bi::vectoyaw (E (G->vr_agpt2_ogre)->origin - E (g_)->origin);
		QSETF (g_, fld::angles_y, 719375, F (OFS_RETURN));
		// vr_agpt2_ogre.think = SUB_Null;
		G->vr_agpt2_ogre.set (&qfields::think, G->SUB_Null);
		// vr_agpt2_ogre.nextthink = -1;
		G->vr_agpt2_ogre.set (&qfields::nextthink, -1.0f);
		// vr_agpt2_ogre.enemy = g;
		G->vr_agpt2_ogre.set (&qfields::enemy, Ent (g_));
		// vr_agpt2_ogre.vr_melee_begun = time;
		G->vr_agpt2_ogre.set (&qfields::vr_melee_begun, G->time);
		// vr_melee_begun_last = time;
		G->vr_melee_begun_last = G->time;
		// VR_AGPar_MonsterMeets(g, vr_agpt2_ogre), g.vr_agpar_w));
		F (OFS_RETURN) = qc::VR_AGPar_MonsterMeets (Ent (g_), G->vr_agpt2_ogre);
		qc::VR_AGPT2_Print (
		    Str (QI (bi::sprintf (qstr::the_chainsaw_s_way_meets_its, F (OFS_RETURN), E (g_)->vr_agpar_w).bits ())));
		// vr_agt_step = 7;
		G->vr_agt_step = 7.0f;
		// vr_agt_until = time + 0.6;
		G->vr_agt_until = G->time + 0.600000024f;
		// return;
		return;
	}
	// if(vr_agt_step == 7)
	if (G->vr_agt_step == 7.0f)
	{
		// entity o = vr_agpt2_ogre;
		o = G->vr_agpt2_ogre.ofs ();
		// if(g.vr_agpar_w < 0.5)
		if (E (g_)->vr_agpar_w < 0.5f)
		{
			// float able = VR_AGPar_Able(g, o);
			able = qc::VR_AGPar_Able (Ent (g_), Ent (o));
			// vr_agpar_why, g.vr_agpar_ready - time, time - g.vr_agpar_seen, g.vr_agg_state));
			qc::VR_AGPT2_Print (Str (QI (
			    bi::sprintf (qstr::its_parry_down_able_g_s,
			                 able,
			                 G->vr_agpar_why,
			                 E (g_)->vr_agpar_ready - G->time,
			                 G->time - E (g_)->vr_agpar_seen,
			                 E (g_)->vr_agg_state)
			        .bits ())));
		}
		// vr_agpt2_n0 = vr_agpar_n;
		G->vr_agpt2_n0 = G->vr_agpar_n;
		// float h0 = g.health;
		h0 = E (g_)->health;
		// entity oldself2 = self;
		// self = o;
		{
			const SelfScope selfScope {Ent (o)};
			// T_Damage(g, o, o, 10);
			qc::T_Damage (Ent (g_), Ent (o), Ent (o), 10.0f);
			// self = oldself2;
		}
		// float d7 = h0 - g.health;
		d7 = h0 - E (g_)->health;
		// VR_AG_WeaponLine(g.vr_ag_prop);
		qc::VR_AG_WeaponLine (E (g_)->vr_ag_prop);
		// VR_AGP_Body(g);
		qc::VR_AGP_Body (Ent (g_));
		// VR_AGP_ToLocal((vr_ag_wa + vr_ag_wb) * 0.5 - g.origin), VR_AGP_ToLocal(normalize(vr_ag_wb - vr_ag_wa))));
		v0 = qc::VR_AGP_ToLocal (((G->vr_ag_wa + G->vr_ag_wb) * 0.5f) - E (g_)->origin);
		QSETV (OFS_RETURN, qc::VR_AGP_ToLocal (qbi::normalize (G->vr_ag_wb - G->vr_ag_wa)));
		qc::VR_AGPT2_Print (Str (QI (bi::sprintf (qstr::its_parry_s_pose_its_weapon, v0, QV (OFS_RETURN)).bits ())));
		// VR_AGPT2_Print(sprintf("(the ogre at %v, the blow's point %v, body space)", VR_AGP_ToLocal(o.origin - g.origin),
		QSETV (OFS_RETURN, qc::VR_AGP_ToLocal (E (o)->origin - E (g_)->origin));
		// g.vr_agpar_t));
		qc::VR_AGPT2_Print (
		    Str (QI (bi::sprintf (qstr::the_ogre_at_v_the_blow, QV (OFS_RETURN), E (g_)->vr_agpar_t).bits ())));
		// float kept7 = 10 * cvar_hget(cvarh_vr_agrunt_parry_damage);
		kept7 = 10.0f * qbi::cvar_hget (G->cvarh_vr_agrunt_parry_damage);
		// vr_agpar_n - vr_agpt2_n0, d7, kept7, vr_agpar_why),
		bi::sprintf (qstr::ogre_its_parry_up_2f_parried, E (g_)->vr_agpar_w, G->vr_agpar_n - G->vr_agpt2_n0, d7, kept7, G->vr_agpar_why);
		// vr_agpar_n == vr_agpt2_n0 + 1 && fabs(d7 - ceil(kept7)) < 0.01); // (T_Damage rounds up)
		t0 = G->vr_agpar_n == (G->vr_agpt2_n0 + 1.0f);
		t1 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t6 = qbi::fabs (d7 - qbi::ceil (kept7)) < 0.00999999978f;
		}
		qc::VR_AGPT2_Check (Str (t1), float (t0 && t6));
		// VR_AGT_Remove(g);
		qc::VR_AGT_Remove (Ent (g_));
		// VR_AGPT2_End();
		qc::VR_AGPT2_End ();
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AGPT2_Print ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGPT2_Print (Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AGPT2_Check ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGPT2_Check (Str (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AGPT2_Hold ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGPT2_Hold (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AGPT2_Miss ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGPT2_Miss (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2), QV (OFS_PARM3));
}
void VR_AGPT2_Blow ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGPT2_Blow (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2), QV (OFS_PARM3), QV (OFS_PARM4));
}
void VR_AGPT2_At ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AGPT2_At (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void VR_AGPT2_WeaponBlow ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGPT2_WeaponBlow (Ent (I (OFS_PARM0)));
}
void VR_AGPT2_End ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGPT2_End ();
	QCPP_DONEG ();
}
void VR_AGPar_Test ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGPar_Test ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
