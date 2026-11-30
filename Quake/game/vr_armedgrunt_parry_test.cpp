// vr_armedgrunt_parry_test.cpp -- the game code of QuakeC's vr_armedgrunt_parry_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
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
constexpr int sprintf = 65;
constexpr int bprint = 21;
constexpr int ftos = 23;
constexpr int cvar_set = 49;
constexpr int remove = 14;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int vectoyaw = 12;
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_armedgrunt_parry_test.qc:24
void VR_AGPT2_Print (int s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT2_Print, 3);
	// void(string s) VR_AGPT2_Print = { bprint(sprintf("agparry: %s\n", s)); };
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(73013, "agparry: %s\n"), s));
}

// vr_armedgrunt_parry_test.qc:27
void VR_AGPT2_Check (int what, float ok)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT2_Check, 5);
	int tag;
	// string tag = vr_test_tag;
	tag = G->vr_test_tag.id ();
	// vr_test_tag = "agparry";
	G->vr_test_tag = game::Str (QSTR(73014, "agparry"));
	// VR_Test_Check(ok, what);
	qc::VR_Test_Check(ok, what);
	// vr_test_tag = tag;
	G->vr_test_tag = game::Str (tag);
	// };
}

// vr_armedgrunt_parry_test.qc:36
void VR_AGPT2_Hold (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT2_Hold, 17);
	// g.think = SUB_Null;
	Ent (g_).set (&qfields::think, G->SUB_Null);
	// g.nextthink = -1;
	Ent (g_).set (&qfields::nextthink, -1.0f);
	// g.enemy = vr_agt_player;
	Ent (g_).set (&qfields::enemy, G->vr_agt_player);
	// g.health = 1000;
	Ent (g_).set (&qfields::health, 1000.0f);
	// g.pain_finished = 0;
	Ent (g_).set (&qfields::pain_finished, 0.0f);
	// g.vr_ag_act = 0;
	Ent (g_).set (&qfields::vr_ag_act, 0.0f);
	// g.vr_ar_type = 0;
	Ent (g_).set (&qfields::vr_ar_type, 0.0f);
	// g.vr_ar_mask = 0;
	Ent (g_).set (&qfields::vr_ar_mask, 0.0f);
	// };
}

// vr_armedgrunt_parry_test.qc:52
float VR_AGPT2_Miss (int g_, glm::vec3 c0, glm::vec3 c1, glm::vec3 along)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT2_Miss, 2);
	float best, k;
	glm::vec3 c;
	// VR_AG_WeaponLine(g.vr_ag_prop);
	qc::VR_AG_WeaponLine(QI(E(g_)->vr_ag_prop.bits ()));
	// float best = 100000;
	best = 100000.0f;
	// for(k = 0; k <= 8; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(k <= 8.0f)) break;
		// vector c = c0 + (c1 - c0) * (k / 8);
		c = c0 + ((c1 - c0) * (k / 8.0f));
		// best = min(best, VR_AG_SegDist(c - along * 26, c + along * 6, vr_ag_wa, vr_ag_wb));
		F(OFS_RETURN) = qc::VR_AG_SegDist(c - (along * 26.0f), c + (along * 6.0f), G->vr_ag_wa, G->vr_ag_wb);
		best = qbi::min_(best, F(OFS_RETURN));
		// }
		k = k + 1.0f;
	}
	// return best;
	return best;
}

// vr_armedgrunt_parry_test.qc:68
float VR_AGPT2_Blow (int g_, glm::vec3 c0, glm::vec3 c1, glm::vec3 along, glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT2_Blow, 7);
	float mult, h0;
	int p, oldself, b;
	glm::vec3 dir;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity oldself = self;
	oldself = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// p.weapon = WID_SWORD;
	Ent (p).set (&qfields::weapon, 13.0f);
	// entity b = VR_Blow(cVR_MainHand);
	b = qc::VR_Blow(G->TRUE_);
	// b.mh_n = 2;
	Ent (b).set (&qfields::mh_n, 2.0f);
	// b.mh_pp[0] = c0 - along * 26;
	QSETV3(b, fld::mh_pp, 718842, c0 - (along * 26.0f));
	// b.mh_pp[1] = c0 + along * 6;
	QSETV3(b, I(g::mh_pp + 3), 718846, c0 + (along * 6.0f));
	// b.mh_cp[0] = c1 - along * 26;
	QSETV3(b, fld::mh_cp, 718850, c1 - (along * 26.0f));
	// b.mh_cp[1] = c1 + along * 6;
	QSETV3(b, I(g::mh_cp + 3), 718854, c1 + (along * 6.0f));
	// vector dir = normalize(c1 - c0);
	dir = qbi::normalize(c1 - c0);
	// float mult = VR_Melee_Positional(g, at, dir);
	mult = qc::VR_Melee_Positional(g_, at, dir);
	// vr_agpt2_expect = VR_Melee_CapDamage(20 * mult, mult);
	G->vr_agpt2_expect = qc::VR_Melee_CapDamage(20.0f * mult, mult);
	// float h0 = g.health;
	h0 = E(g_)->health;
	// VR_Hit_Begin(QVR_HITKIND_MELEE, cVR_MainHand, at, dir);
	qc::VR_Hit_Begin(G->TRUE_, G->TRUE_, at, dir);
	// T_Damage_VRMelee(g, p, p, 20);
	qc::T_Damage_VRMelee(g_, p, p, 20.0f);
	// VR_Hit_End();
	qc::VR_Hit_End();
	// b.mh_n = 0;
	Ent (b).set (&qfields::mh_n, 0.0f);
	// self = oldself;
	G->self = Ent (oldself);
	// return h0 - g.health;
	return h0 - E(g_)->health;
}

// vr_armedgrunt_parry_test.qc:92
glm::vec3 VR_AGPT2_At (int g_, glm::vec3 l)
{
	const FnFrame frame (fnum::VR_AGPT2_At, 2);
	glm::vec3 v0;
	// vector(entity g, vector l) VR_AGPT2_At = { VR_AGP_Body(g); return g.origin + VR_AGP_ToWorld(l); };
	qc::VR_AGP_Body(g_);
	v0 = E(g_)->origin;
	v0 = v0 + qc::VR_AGP_ToWorld(l);
	return v0;
}

// vr_armedgrunt_parry_test.qc:96
float VR_AGPT2_WeaponBlow (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT2_WeaponBlow, 2);
	float miss, d;
	glm::vec3 mid, along, side, at;
	// VR_AG_WeaponLine(g.vr_ag_prop);
	qc::VR_AG_WeaponLine(QI(E(g_)->vr_ag_prop.bits ()));
	// vector mid = (vr_ag_wa + vr_ag_wb) * 0.5;
	mid = (G->vr_ag_wa + G->vr_ag_wb) * 0.5f;
	// vector along = g.origin - vr_agt_player.origin;
	along = E(g_)->origin - E(G->vr_agt_player)->origin;
	// along_z = 0;
	along.z = 0.0f;
	// along = normalize(along);
	along = qbi::normalize(along);
	// vector side = VR_Cross(along, '0 0 1');
	side = qc::VR_Cross(along, glm::vec3(0.0f, 0.0f, 1.0f));
	// float miss = VR_AGPT2_Miss(g, mid - side * 14, mid + side * 14, along);
	miss = qc::VR_AGPT2_Miss(g_, mid - (side * 14.0f), mid + (side * 14.0f), along);
	// vector at = VR_AGPT2_At(g, VR_AGPar_Chest(g));
	QSETV(OFS_RETURN, qc::VR_AGPar_Chest(g_));
	at = qc::VR_AGPT2_At(g_, QV(OFS_RETURN));
	// if((at - mid) * along < 0)
	if (qdot(at - mid, along) < 0.0f)
	{
		// at = mid + along * 4;
		at = mid + (along * 4.0f);
	}
	// float d = VR_AGPT2_Blow(g, mid - side * 14, mid + side * 14, along, at);
	d = qc::VR_AGPT2_Blow(g_, mid - (side * 14.0f), mid + (side * 14.0f), along, at);
	// vr_agpt2_expect, vr_agpar_why));
	qc::VR_AGPT2_Print(QI(QBUILTINF(qb::sprintf, QSTR(73015, "(a blade through its weapon: %.1f units from it, %g damage, ..."), miss, d, G->vr_agpt2_expect, G->vr_agpar_why)));
	// return d;
	return d;
}

// vr_armedgrunt_parry_test.qc:118
void VR_AGPT2_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT2_End, 3);
	float t0;
	int p, tag;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// cvar_set("vr_agrunt_parry_chance", ftos(vr_agpt2_chance));
	QBUILTIN(qb::ftos, G->vr_agpt2_chance);
	QBUILTIN(qb::cvar_set, QSTR(51303, "vr_agrunt_parry_chance"), F(OFS_RETURN));
	// cvar_set("vr_agrunt_parry", ftos(vr_agpt2_parry));
	QBUILTIN(qb::ftos, G->vr_agpt2_parry);
	QBUILTIN(qb::cvar_set, QSTR(51302, "vr_agrunt_parry"), F(OFS_RETURN));
	// cvar_set("vr_agrunt_dual_pickup", ftos(vr_agpt2_dual));
	QBUILTIN(qb::ftos, G->vr_agpt2_dual);
	QBUILTIN(qb::cvar_set, QSTR(51271, "vr_agrunt_dual_pickup"), F(OFS_RETURN));
	// if(vr_agpt2_ogre)
	if (G->vr_agpt2_ogre)
	{
		// remove(vr_agpt2_ogre);
		QBUILTIN(qb::remove, G->vr_agpt2_ogre);
		// vr_agpt2_ogre = world;
		G->vr_agpt2_ogre = G->world;
	}
	// string tag = vr_test_tag;
	tag = G->vr_test_tag.id ();
	// vr_test_tag = "agparry"; // (its checks' prefix: VR_AGPT2_Check; agtest's again for its "test N over")
	G->vr_test_tag = game::Str (QSTR(73014, "agparry"));
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// vr_test_tag = tag;
	G->vr_test_tag = game::Str (tag);
	// p.flags = p.flags - (p.flags & FL_NOTARGET);
	t0 = E(p)->flags - (float)((int)E(p)->flags & (int)G->VR_HANDGUARD_MAIN_);
	Ent (p).set (&qfields::flags, t0);
	// cvar_set("vr_agrunt_test", "0");
	QBUILTIN(qb::cvar_set, QSTR(51441, "vr_agrunt_test"), QSTR(53525, "0"));
	// };
}

// vr_armedgrunt_parry_test.qc:139
void VR_AGPar_Test ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPar_Test, 4);
	float t6 = F(87702); // (read before written on a path: the VM's slot)
	float d1, kept, d2, hz, ternary, y, off, ternary_77287, miss, d, d5, able, h0, d7, kept7, t0;
	int p, g_, lying, what, oldself, o, oldself2, t1;
	glm::vec3 c0 = QV(77270); // (read before written on a path: the VM's slot)
	glm::vec3 c1 = QV(77273); // (read before written on a path: the VM's slot)
	glm::vec3 along, at, wl, to, toP, v0, v1;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear();
		// p.flags = p.flags | FL_NOTARGET;
		Ent (p).set (&qfields::flags, (float)((int)E(p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// vr_agpt2_chance = cvar_hget(cvarh_vr_agrunt_parry_chance);
		G->vr_agpt2_chance = qbi::cvar_hget(G->cvarh_vr_agrunt_parry_chance);
		// vr_agpt2_parry = cvar_hget(cvarh_vr_agrunt_parry);
		G->vr_agpt2_parry = qbi::cvar_hget(G->cvarh_vr_agrunt_parry);
		// cvar_set("vr_agrunt_parry_chance", "1");
		QBUILTIN(qb::cvar_set, QSTR(51303, "vr_agrunt_parry_chance"), QSTR(54853, "1"));
		// cvar_set("vr_agrunt_parry", "1");
		QBUILTIN(qb::cvar_set, QSTR(51302, "vr_agrunt_parry"), QSTR(54853, "1"));
		// vr_agpt2_dual = cvar_hget(cvarh_vr_agrunt_dual_pickup);
		G->vr_agpt2_dual = qbi::cvar_hget(G->cvarh_vr_agrunt_dual_pickup);
		// cvar_set("vr_agrunt_dual_pickup", "0");
		QBUILTIN(qb::cvar_set, QSTR(51271, "vr_agrunt_dual_pickup"), QSTR(53525, "0"));
		// vr_agt_grunt = VR_AGT_Spawn(WID_SWORD, 70);
		G->vr_agt_grunt = Ent (qc::VR_AGT_Spawn(13.0f, 70.0f));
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
			Ent (G->vr_agpt2_ogre).set (&qfields::vr_melee_begun, G->time);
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
		qc::VR_AGPT2_Hold(g_);
		// vr_agpt2_n0 = vr_agpar_n;
		G->vr_agpt2_n0 = G->vr_agpar_n;
		// float d1 = VR_AGPT2_WeaponBlow(g);
		d1 = qc::VR_AGPT2_WeaponBlow(g_);
		// float kept = 20 * cvar_hget(cvarh_vr_agrunt_parry_damage);
		kept = 20.0f * qbi::cvar_hget(G->cvarh_vr_agrunt_parry_damage);
		// VR_AGPT2_Check(sprintf("weapon: parried %g, %g damage (kept %g of 20), still armed %g:", vr_agpar_n - vr_agpt2_n0, d1,
		// kept, g.vr_ag_prop != world), vr_agpar_n == vr_agpt2_n0 + 1 && fabs(d1 - kept) < 0.01 && g.vr_ag_prop != world);
		QBUILTIN(qb::sprintf, QSTR(73016, "weapon: parried %g, %g damage (kept %g of 20), still armed %..."), G->vr_agpar_n - G->vr_agpt2_n0, d1, kept, float(E(g_)->vr_ag_prop != G->world));
		t0 = G->vr_agpar_n == (G->vr_agpt2_n0 + 1.0f);
		t1 = QI(F(OFS_RETURN));
		if (QI(t0))
		{
			t6 = qbi::fabs(d1 - kept) < 0.00999999978f;
		}
		t0 = t0 && t6;
		if (QI(t0))
		{
			t6 = E(g_)->vr_ag_prop != G->world;
		}
		qc::VR_AGPT2_Check(t1, float(t0 && t6));
		// VR_AGPT2_Hold(g);
		qc::VR_AGPT2_Hold(g_);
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
		qc::VR_AGPT2_Hold(g_);
		// vr_agpt2_fb0 = vr_ag_feedbacks;
		G->vr_agpt2_fb0 = G->vr_ag_feedbacks;
		// float d2 = VR_AGPT2_WeaponBlow(g);
		d2 = qc::VR_AGPT2_WeaponBlow(g_);
		// entity lying = VR_AGT_LyingNear(g.origin);
		lying = qc::VR_AGT_LyingNear(E(g_)->origin);
		// vr_agpar_n - vr_agpt2_n0, d2, g.vr_ag_prop == world, lying.netname, vr_ag_feedbacks - vr_agpt2_fb0),
		t6 = G->vr_ag_feedbacks - G->vr_agpt2_fb0;
		QBUILTIN(qb::sprintf, QSTR(73017, "second: parried %g in all, %g damage, disarmed %g, lying %s,..."), G->vr_agpar_n - G->vr_agpt2_n0, d2, float(E(g_)->vr_ag_prop == G->world), E(lying)->netname.bits (), t6);
		// vr_agpar_n == vr_agpt2_n0 + 2 && g.vr_ag_prop == world && lying != world && vr_ag_feedbacks == vr_agpt2_fb0 + 1);
		t0 = G->vr_agpar_n == (G->vr_agpt2_n0 + 2.0f);
		t1 = QI(F(OFS_RETURN));
		if (QI(t0))
		{
			t6 = E(g_)->vr_ag_prop == G->world;
		}
		t0 = t0 && t6;
		t6 = lying != G->world.ofs ();
		t0 = t0 && t6;
		if (QI(t0))
		{
			t6 = G->vr_ag_feedbacks == (G->vr_agpt2_fb0 + 1.0f);
		}
		qc::VR_AGPT2_Check(t1, float(t0 && t6));
		// VR_AGT_Remove(g);
		qc::VR_AGT_Remove(g_);
		// VR_AGT_ClearWeapons();
		qc::VR_AGT_ClearWeapons();
		// vr_agt_grunt = VR_AGT_Spawn(WID_SWORD, 70);
		G->vr_agt_grunt = Ent (qc::VR_AGT_Spawn(13.0f, 70.0f));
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
		qc::VR_AGPT2_Hold(g_);
		// vr_agpt2_n0 = vr_agpar_n;
		G->vr_agpt2_n0 = G->vr_agpar_n;
		// VR_AG_WeaponLine(g.vr_ag_prop);
		qc::VR_AG_WeaponLine(QI(E(g_)->vr_ag_prop.bits ()));
		// VR_AGP_Body(g);
		qc::VR_AGP_Body(g_);
		// vector along = g.origin - p.origin;
		along = E(g_)->origin - E(p)->origin;
		// along_z = 0;
		along.z = 0.0f;
		// along = normalize(along);
		along = qbi::normalize(along);
		// if(vr_agt_step == 3)
		if (G->vr_agt_step == 3.0f)
		{
			// vector wl = VR_AGP_ToLocal((vr_ag_wa + vr_ag_wb) * 0.5 - g.origin);
			wl = qc::VR_AGP_ToLocal(((G->vr_ag_wa + G->vr_ag_wb) * 0.5f) - E(g_)->origin);
			// float hz = g.view_ofs_z > 0 ? g.view_ofs_z : 22;
			if (E(g_)->view_ofs.z > 0.0f)
			{
				ternary = E(g_)->view_ofs.z;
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
				frame.loop (2);
				if (!(off <= 10.0f)) break;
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
				c0 = qc::VR_AGPT2_At(g_, v0);
				// c1 = VR_AGPT2_At(g, [2, y, hz - 4]);
				v0.x = 2.0f;
				v0.y = y;
				v0.z = hz - 4.0f;
				c1 = qc::VR_AGPT2_At(g_, v0);
				// if(VR_AGPT2_Miss(g, c0 - along * 4, c1 - along * 4, along) >= 8)
				t0 = qc::VR_AGPT2_Miss(g_, c0 - (along * 4.0f), c1 - (along * 4.0f), along) >= 8.0f;
				if (QI(t0))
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
			at = qc::VR_AGPT2_At(g_, v0);
			// what = "head";
			what = QSTR(57789, "head");
			// else
			// c0 = VR_AGPT2_At(g, [6, -14, -16]);
		}
		else
		{
			c0 = qc::VR_AGPT2_At(g_, glm::vec3(6.0f, -14.0f, -16.0f));
			// c1 = VR_AGPT2_At(g, [6, 14, -16]);
			c1 = qc::VR_AGPT2_At(g_, glm::vec3(6.0f, 14.0f, -16.0f));
			// at = VR_AGPT2_At(g, [2, 0, -16]);
			at = qc::VR_AGPT2_At(g_, glm::vec3(2.0f, 0.0f, -16.0f));
			// what = "legs";
			what = QSTR(61226, "legs");
			// float miss = VR_AGPT2_Miss(g, c0 - along * 4, c1 - along * 4, along);
		}
		miss = qc::VR_AGPT2_Miss(g_, c0 - (along * 4.0f), c1 - (along * 4.0f), along);
		// float d = VR_AGPT2_Blow(g, c0 - along * 4, c1 - along * 4, along, at);
		d = qc::VR_AGPT2_Blow(g_, c0 - (along * 4.0f), c1 - (along * 4.0f), along, at);
		// vr_agpar_n - vr_agpt2_n0, d, vr_agpt2_expect, vr_agpar_why),
		QBUILTIN(qb::sprintf, QSTR(73027, "%s: %.1f units from its weapon, parried %g, %g damage (unpar..."), what, miss, G->vr_agpar_n - G->vr_agpt2_n0, d, G->vr_agpt2_expect, G->vr_agpar_why);
		// vr_agpar_n == vr_agpt2_n0 && fabs(d - vr_agpt2_expect) < 0.01 && d > 0 && vr_agpar_why == "missed its weapon");
		t0 = G->vr_agpar_n == G->vr_agpt2_n0;
		t1 = QI(F(OFS_RETURN));
		if (QI(t0))
		{
			t6 = qbi::fabs(d - G->vr_agpt2_expect) < 0.00999999978f;
		}
		t0 = t0 && t6;
		t0 = t0 && (d > 0.0f);
		qc::VR_AGPT2_Check(t1, float(t0 && QCPP_SEQ(G->vr_agpar_why, QSTR(71943, "missed its weapon"))));
		// VR_AGT_Remove(g);
		qc::VR_AGT_Remove(g_);
		// vr_agt_grunt = VR_AGT_Spawn(WID_SWORD, 70);
		G->vr_agt_grunt = Ent (qc::VR_AGT_Spawn(13.0f, 70.0f));
		// if(vr_agt_step == 4)
		if (G->vr_agt_step == 4.0f)
		{
			// vr_agt_grunt.angles_y = vr_agt_grunt.angles_y + 180; // (its back to you)
			QSETF(G->vr_agt_grunt, fld::angles_y, 719263, E(G->vr_agt_grunt)->angles.y + 180.0f);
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
		qc::VR_AGPT2_Hold(g_);
		// vr_agpt2_n0 = vr_agpar_n;
		G->vr_agpt2_n0 = G->vr_agpar_n;
		// float d5 = VR_AGPT2_WeaponBlow(g);
		d5 = qc::VR_AGPT2_WeaponBlow(g_);
		// vr_agpar_n - vr_agpt2_n0, d5, vr_agpt2_expect, vr_agpar_why, g.vr_ag_prop != world, g.vr_ag_took_at > 0,
		t6 = E(g_)->vr_ag_took_at > 0.0f;
		// g.vr_ag_tug_pl != world),
		QBUILTIN(qb::sprintf, QSTR(73028, "behind: parried %g, %g damage (unparried %g), why '%s' (arme..."), G->vr_agpar_n - G->vr_agpt2_n0, d5, G->vr_agpt2_expect, G->vr_agpar_why, float(E(g_)->vr_ag_prop != G->world), t6, float(E(g_)->vr_ag_tug_pl != G->world));
		// vr_agpar_n == vr_agpt2_n0 && fabs(d5 - vr_agpt2_expect) < 0.01 && vr_agpar_why == "from behind");
		t0 = G->vr_agpar_n == G->vr_agpt2_n0;
		t1 = QI(F(OFS_RETURN));
		if (QI(t0))
		{
			t6 = qbi::fabs(d5 - G->vr_agpt2_expect) < 0.00999999978f;
		}
		t0 = t0 && t6;
		qc::VR_AGPT2_Check(t1, float(t0 && QCPP_SEQ(G->vr_agpar_why, QSTR(71907, "from behind"))));
		// VR_AGT_Remove(g);
		qc::VR_AGT_Remove(g_);
		// vr_agt_grunt = VR_AGT_Spawn(WID_SWORD, 110);
		G->vr_agt_grunt = Ent (qc::VR_AGT_Spawn(13.0f, 110.0f));
		// g = vr_agt_grunt;
		g_ = G->vr_agt_grunt.ofs ();
		// vector to = p.origin - g.origin;
		to = E(p)->origin - E(g_)->origin;
		// to_z = 0;
		to.z = 0.0f;
		// entity oldself = self;
		oldself = G->self.ofs ();
		// self = spawn();
		G->self = Ent (QBUILTINI(qb::spawn));
		// setorigin(self, g.origin + normalize(to) * 56);
		v0 = E(g_)->origin;
		v1 = qbi::normalize(to) * 56.0f;
		QBUILTIN(qb::setorigin, G->self, v0 + v1);
		// self.classname = "monster_ogre";
		game::self ().set (&qfields::classname, game::Str (QSTR(53624, "monster_ogre")));
		// monster_ogre();
		qc::monster_ogre();
		// self.angles_y = vectoyaw(g.origin - self.origin);
		QBUILTIN(qb::vectoyaw, E(g_)->origin - E(G->self)->origin);
		QSETF(G->self, fld::angles_y, 719333, F(OFS_RETURN));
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
		qc::VR_AGPT2_Hold(g_);
		// g.enemy = vr_agpt2_ogre;
		Ent (g_).set (&qfields::enemy, G->vr_agpt2_ogre);
		// vector toP = p.origin - g.origin;
		toP = E(p)->origin - E(g_)->origin;
		// toP_z = 0;
		toP.z = 0.0f;
		// setorigin(vr_agpt2_ogre, g.origin + normalize(toP) * 56 + '0 0 1' * (vr_agpt2_ogre.origin_z - g.origin_z));
		v0 = E(g_)->origin;
		v1 = qbi::normalize(toP) * 56.0f;
		v0 = v0 + v1;
		QBUILTIN(qb::setorigin, G->vr_agpt2_ogre, v0 + (glm::vec3(0.0f, 0.0f, 1.0f) * (E(G->vr_agpt2_ogre)->origin.z - E(g_)->origin.z)));
		// vr_agpt2_ogre.velocity = '0 0 0';
		Ent (G->vr_agpt2_ogre).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// vr_agpt2_ogre.angles_y = vectoyaw(g.origin - vr_agpt2_ogre.origin);
		QBUILTIN(qb::vectoyaw, E(g_)->origin - E(G->vr_agpt2_ogre)->origin);
		QSETF(G->vr_agpt2_ogre, fld::angles_y, 719369, F(OFS_RETURN));
		// g.angles_y = vectoyaw(vr_agpt2_ogre.origin - g.origin);
		QBUILTIN(qb::vectoyaw, E(G->vr_agpt2_ogre)->origin - E(g_)->origin);
		QSETF(g_, fld::angles_y, 719375, F(OFS_RETURN));
		// vr_agpt2_ogre.think = SUB_Null;
		Ent (G->vr_agpt2_ogre).set (&qfields::think, G->SUB_Null);
		// vr_agpt2_ogre.nextthink = -1;
		Ent (G->vr_agpt2_ogre).set (&qfields::nextthink, -1.0f);
		// vr_agpt2_ogre.enemy = g;
		Ent (G->vr_agpt2_ogre).set (&qfields::enemy, Ent (g_));
		// vr_agpt2_ogre.vr_melee_begun = time;
		Ent (G->vr_agpt2_ogre).set (&qfields::vr_melee_begun, G->time);
		// vr_melee_begun_last = time;
		G->vr_melee_begun_last = G->time;
		// VR_AGPar_MonsterMeets(g, vr_agpt2_ogre), g.vr_agpar_w));
		F(OFS_RETURN) = qc::VR_AGPar_MonsterMeets(g_, G->vr_agpt2_ogre.ofs ());
		qc::VR_AGPT2_Print(QI(QBUILTINF(qb::sprintf, QSTR(73029, "(the chainsaw's way meets its weapon held ready: %g, its par..."), F(OFS_RETURN), E(g_)->vr_agpar_w)));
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
		if (E(g_)->vr_agpar_w < 0.5f)
		{
			// float able = VR_AGPar_Able(g, o);
			able = qc::VR_AGPar_Able(g_, o);
			// vr_agpar_why, g.vr_agpar_ready - time, time - g.vr_agpar_seen, g.vr_agg_state));
			qc::VR_AGPT2_Print(QI(QBUILTINF(qb::sprintf, QSTR(73030, "(its parry down: able %g '%s', ready in %.2f, seen %.2f ago,..."), able, G->vr_agpar_why, E(g_)->vr_agpar_ready - G->time, G->time - E(g_)->vr_agpar_seen, E(g_)->vr_agg_state)));
		}
		// vr_agpt2_n0 = vr_agpar_n;
		G->vr_agpt2_n0 = G->vr_agpar_n;
		// float h0 = g.health;
		h0 = E(g_)->health;
		// entity oldself2 = self;
		oldself2 = G->self.ofs ();
		// self = o;
		G->self = Ent (o);
		// T_Damage(g, o, o, 10);
		qc::T_Damage(g_, o, o, 10.0f);
		// self = oldself2;
		G->self = Ent (oldself2);
		// float d7 = h0 - g.health;
		d7 = h0 - E(g_)->health;
		// VR_AG_WeaponLine(g.vr_ag_prop);
		qc::VR_AG_WeaponLine(QI(E(g_)->vr_ag_prop.bits ()));
		// VR_AGP_Body(g);
		qc::VR_AGP_Body(g_);
		// VR_AGP_ToLocal((vr_ag_wa + vr_ag_wb) * 0.5 - g.origin), VR_AGP_ToLocal(normalize(vr_ag_wb - vr_ag_wa))));
		QSETV(OFS_RETURN, qc::VR_AGP_ToLocal(((G->vr_ag_wa + G->vr_ag_wb) * 0.5f) - E(g_)->origin));
		v0 = QV(OFS_RETURN);
		QSETV(OFS_RETURN, qc::VR_AGP_ToLocal(qbi::normalize(G->vr_ag_wb - G->vr_ag_wa)));
		qc::VR_AGPT2_Print(QI(QBUILTINF(qb::sprintf, QSTR(73031, "(its parry's pose: its weapon's middle %v, its line %v, body..."), v0, QV(OFS_RETURN))));
		// VR_AGPT2_Print(sprintf("(the ogre at %v, the blow's point %v, body space)", VR_AGP_ToLocal(o.origin - g.origin),
		QSETV(OFS_RETURN, qc::VR_AGP_ToLocal(E(o)->origin - E(g_)->origin));
		// g.vr_agpar_t));
		qc::VR_AGPT2_Print(QI(QBUILTINF(qb::sprintf, QSTR(73032, "(the ogre at %v, the blow's point %v, body space)"), QV(OFS_RETURN), E(g_)->vr_agpar_t)));
		// float kept7 = 10 * cvar_hget(cvarh_vr_agrunt_parry_damage);
		kept7 = 10.0f * qbi::cvar_hget(G->cvarh_vr_agrunt_parry_damage);
		// vr_agpar_n - vr_agpt2_n0, d7, kept7, vr_agpar_why),
		QBUILTIN(qb::sprintf, QSTR(73033, "ogre: its parry up %.2f, parried %g, %g damage (kept %g of 1..."), E(g_)->vr_agpar_w, G->vr_agpar_n - G->vr_agpt2_n0, d7, kept7, G->vr_agpar_why);
		// vr_agpar_n == vr_agpt2_n0 + 1 && fabs(d7 - ceil(kept7)) < 0.01); // (T_Damage rounds up)
		t0 = G->vr_agpar_n == (G->vr_agpt2_n0 + 1.0f);
		t1 = QI(F(OFS_RETURN));
		if (QI(t0))
		{
			t6 = qbi::fabs(d7 - qbi::ceil(kept7)) < 0.00999999978f;
		}
		qc::VR_AGPT2_Check(t1, float(t0 && t6));
		// VR_AGT_Remove(g);
		qc::VR_AGT_Remove(g_);
		// VR_AGPT2_End();
		qc::VR_AGPT2_End();
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AGPT2_Print ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGPT2_Print (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AGPT2_Check ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGPT2_Check (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_AGPT2_Hold ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGPT2_Hold (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AGPT2_Miss ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AGPT2_Miss (I(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2), QV(OFS_PARM3));
}
void VR_AGPT2_Blow ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AGPT2_Blow (I(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2), QV(OFS_PARM3), QV(OFS_PARM4));
}
void VR_AGPT2_At ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AGPT2_At (I(OFS_PARM0), QV(OFS_PARM1));
	QSETV(OFS_RETURN, r);
}
void VR_AGPT2_WeaponBlow ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AGPT2_WeaponBlow (I(OFS_PARM0));
}
void VR_AGPT2_End ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGPT2_End ();
	QCPP_DONEG();
}
void VR_AGPar_Test ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGPar_Test ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
