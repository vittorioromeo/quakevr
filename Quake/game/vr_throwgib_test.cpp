// vr_throwgib_test.cpp -- the game code of QuakeC's vr_throwgib_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/vr_ad.h"
#include "decls/vr_embed.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_throwgib_test.h"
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
constexpr int classname = 28;
} // namespace fld
namespace qb
{
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int remove = 14;
constexpr int cvar_set = 49;
constexpr int find = 17;
constexpr int setorigin = 3;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_TG_Flags = 4372;
constexpr int VR_TG_Begin = 4373;
constexpr int VR_TG_Gibbed = 4374;
constexpr int VR_TG_KillSpeed = 4375;
constexpr int VR_TG_KillPush = 4376;
constexpr int VR_TG_Frame = 4377;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_throwgib_test.qc:26
float VR_TG_Flags ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TG_Flags, 2);
	float ternary, t0;
	// float() VR_TG_Flags = { return (vr_et_case == 1) ? VR_ADMelee_Flags(VR_SWORDKIND_DAGGER) : 0; };
	if (G->vr_et_case == 1.0f)
	{
		t0 = qc::VR_ADMelee_Flags(G->IID_EMPATHY_SHIELDS_);
		ternary = t0;
		return ternary;
	}
	ternary = 0.0f;
	return ternary;
}

// vr_throwgib_test.qc:29
void VR_TG_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TG_Begin, 3);
	// VR_Test_BeginFlags("throwgib", VR_TEST_LOUD);
	I(OFS_PARM0) = QSTR(60289, "throwgib");
	F(OFS_PARM1) = G->TRUE_;
	QCPP_CALL(317994, 2, qct::VR_Test_BeginFlags);
	// cvar_set("vr_knockdown", "0");
	I(OFS_PARM0) = QSTR(52552, "vr_knockdown");
	I(OFS_PARM1) = QSTR(53525, "0");
	QCPP_BUILTIN(317997, 2, 49); // cvar_set
	// cvar_set("vr_hit_stagger", "0");
	I(OFS_PARM0) = QSTR(52436, "vr_hit_stagger");
	I(OFS_PARM1) = QSTR(53525, "0");
	QCPP_BUILTIN(318000, 2, 49); // cvar_set
	// vr_eh_home = VR_Player().origin;
	I(OFS_PARM0) = G->world.ofs ();
	I(OFS_PARM1) = fld::classname;
	I(OFS_PARM2) = QSTR(53483, "player");
	QCPP_BUILTIN(318004, 3, 17); // find
	G->vr_eh_home = E(I(OFS_RETURN))->origin;
	// vr_et_on = 41;
	G->vr_et_on = 41.0f;
	// vr_et_case = 0;
	G->vr_et_case = 0.0f;
	// VR_ET_To(0);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(318009, 1, qct::VR_ET_To);
	// };
}

// vr_throwgib_test.qc:41
float VR_TG_Gibbed (int m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TG_Gibbed, 5);
	// return m.model != vr_tg_model || m.vr_gib;
	return QCPP_SNE(E(m)->model, G->vr_tg_model) || E(m)->vr_gib;
}

// vr_throwgib_test.qc:48
float VR_TG_KillSpeed (int m, float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TG_KillSpeed, 6);
	float s;
	int p, inf, t0;
	glm::vec3 v, v0, v1;
	// entity p = self;
	p = G->self.ofs ();
	// m.health = 1;
	Ent (m).set (&qfields::health, 1.0f);
	// entity inf = p;
	inf = p;
	// if(xWid >= 0)
	if (xWid >= 0.0f)
	{
		// inf = CreateThrownWeapon(p, xWid, 0, WeaponInst_New(0), m.origin - normalize(m.origin - p.origin) * 40, '0 0 0', '0 0 0',
		I(OFS_RETURN) = qc::WeaponInst_New(0.0f);
		v0 = E(m)->origin;
		t0 = QI(F(OFS_RETURN));
		v1 = qbi::normalize(E(m)->origin - E(p)->origin) * 40.0f;
		v0 = v0 - v1;
		// '0 0 0', FALSE, TRUE, WeaponIdToThrowDamage(xWid));
		F(OFS_RETURN) = qc::WeaponIdToThrowDamage(xWid);
		F(54559) = G->cVR_OffHand;
		F(54562) = G->TRUE_;
		F(54605) = F(OFS_RETURN);
		inf = QCALLI(qc::CreateThrownWeapon, p, xWid, 0.0f, t0, v0, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	}
	// T_Damage(m, inf, p, 20);
	qc::T_Damage(m, inf, p, 20.0f);
	// vector v = m.velocity;
	v = E(m)->velocity;
	// v_z = 0;
	v.z = 0.0f;
	// float s = vlen(v);
	s = qbi::vlen(v);
	// dprint(sprintf("throwgib: kill push from %s: %.1f u/s (health %g)\n", inf.classname, s, m.health));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(60290, "throwgib: kill push from %s: %.1f u/s (health %g)\n"), E(inf)->classname.bits (), s, E(m)->health));
	// if(inf != p)
	if (inf != p)
	{
		// remove(inf);
		QBUILTIN(qb::remove, inf);
	}
	// remove(m);
	QBUILTIN(qb::remove, m);
	// vr_et_m = world;
	G->vr_et_m = G->world;
	// return s;
	return s;
}

// vr_throwgib_test.qc:75
void VR_TG_KillPush ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TG_KillPush, 2);
	float t1 = F(85777); // (read before written on a path: the VM's slot)
	float k, wid, sp, mult, own, sword, axe, gun, t0;
	// float k = floor(vr_et_s / 2);
	k = qbi::floor(G->vr_et_s / 2.0f);
	// if(k < 4 && (vr_et_s & 1) == 0)
	if (k < 4.0f && (float)((int)G->vr_et_s & (int)1.0f) == 0.0f)
	{
		// vr_et_m = VR_ET_Grunt(110);
		G->vr_et_m = Ent (qc::VR_ET_Grunt(110.0f));
		// VR_ET_To(vr_et_s + 1);
		qc::VR_ET_To(G->vr_et_s + 1.0f);
		// return;
		return;
	}
	// if(k < 4)
	if (k < 4.0f)
	{
		// if(!vr_et_m.takedamage)
		if (!QI(E(G->vr_et_m)->takedamage))
		{
			// return;
			return;
		}
		// float wid = -1;
		wid = -1.0f;
		// if(k == 1) { wid = WID_SWORD; }
		if (k == 1.0f)
		{
			wid = 13.0f;
		}
		// if(k == 2) { wid = WID_AXE; }
		if (k == 2.0f)
		{
			wid = 2.0f;
		}
		// if(k == 3) { wid = WID_SHOTGUN; }
		if (k == 3.0f)
		{
			wid = 4.0f;
		}
		// float sp = VR_TG_KillSpeed(vr_et_m, wid);
		sp = qc::VR_TG_KillSpeed(G->vr_et_m.ofs (), wid);
		// if(k == 0) { vr_tg_own = sp; }
		if (k == 0.0f)
		{
			G->vr_tg_own = sp;
		}
		// if(k == 1) { vr_tg_sword = sp; }
		if (k == 1.0f)
		{
			G->vr_tg_sword = sp;
		}
		// if(k == 2) { vr_tg_axe = sp; }
		if (k == 2.0f)
		{
			G->vr_tg_axe = sp;
		}
		// if(k == 3) { vr_tg_gun = sp; }
		if (k == 3.0f)
		{
			G->vr_tg_gun = sp;
		}
		// VR_ET_To(vr_et_s + 1);
		qc::VR_ET_To(G->vr_et_s + 1.0f);
		// return;
		return;
	}
	// float mult = cvar_hget(cvarh_vr_throw_kill_push);
	mult = qbi::cvar_hget(G->cvarh_vr_throw_kill_push);
	// float own = vr_tg_own;
	own = G->vr_tg_own;
	// float sword = vr_tg_sword;
	sword = G->vr_tg_sword;
	// float axe = vr_tg_axe;
	axe = G->vr_tg_axe;
	// float gun = vr_tg_gun;
	gun = G->vr_tg_gun;
	// VR_Test_Check(own > 50, sprintf("kill push: the player's blow throws the body (%.1f u/s)", own));
	t0 = own > 50.0f;
	QBUILTIN(qb::sprintf, QSTR(60291, "kill push: the player's blow throws the body (%.1f u/s)"), own);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Test_Check(fabs(sword - own * mult) < 1, sprintf("kill push: a thrown sword's %.1f u/s, %.2f of the player's %.1f (want %.2f)",
	t0 = qbi::fabs(sword - (own * mult)) < 1.0f;
	// sword, sword / max(1, own), own, mult));
	t1 = sword / qbi::max_(1.0f, own);
	QBUILTIN(qb::sprintf, QSTR(60292, "kill push: a thrown sword's %.1f u/s, %.2f of the player's %..."), sword, t1, own, mult);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Test_Check(fabs(axe - own * mult) < 1, sprintf("kill push: a thrown axe's %.1f u/s, %.2f of the player's (want %.2f)", axe,
	t0 = qbi::fabs(axe - (own * mult)) < 1.0f;
	// axe / max(1, own), mult));
	t1 = axe / qbi::max_(1.0f, own);
	QBUILTIN(qb::sprintf, QSTR(60293, "kill push: a thrown axe's %.1f u/s, %.2f of the player's (wa..."), axe, t1, mult);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Test_Check(fabs(gun - own) < 1, sprintf("kill push: a thrown shotgun's %.1f u/s, unchanged (the player's %.1f)", gun, own));
	t0 = qbi::fabs(gun - own) < 1.0f;
	QBUILTIN(qb::sprintf, QSTR(60294, "kill push: a thrown shotgun's %.1f u/s, unchanged (the playe..."), gun, own);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_ET_To(9);
	qc::VR_ET_To(9.0f);
	// };
}

// vr_throwgib_test.qc:116
void VR_TG_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TG_Frame, 4);
	float t1 = F(77525); // (read before written on a path: the VM's slot)
	float t, ternary_77505, in, blade, counted, want, t0;
	int p, name, ternary, sg, sgn, ternary_77506, oldself, oldother, m, w;
	glm::vec3 at, go, ternary_77513, v0;
	// entity p = self;
	p = G->self.ofs ();
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// if(t > VR_ET_GIVEUP)
	if (t > G->MOVETYPE_BOUNCE_)
	{
		// VR_Test_Check(FALSE, sprintf("timed out: case %g state %g", vr_et_case, vr_et_s));
		QBUILTIN(qb::sprintf, QSTR(59521, "timed out: case %g state %g"), G->vr_et_case, G->vr_et_s);
		qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
		// p.super_damage_finished = 0;
		Ent (p).set (&qfields::super_damage_finished, 0.0f);
		// cvar_set("vr_embed", "1");
		QBUILTIN(qb::cvar_set, QSTR(51991, "vr_embed"), QSTR(54853, "1"));
		// VR_ET_NextCase();
		qc::VR_ET_NextCase();
		// return;
		return;
	}
	// if(vr_et_case >= VR_TG_CASES)
	if (G->vr_et_case >= G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
		// vr_et_on = 0;
		G->vr_et_on = 0.0f;
		// return;
		return;
	}
	// if(vr_et_case == 5)
	if (G->vr_et_case == 5.0f)
	{
		// VR_TG_KillPush();
		qc::VR_TG_KillPush();
		// if(vr_et_s >= 9)
		if (G->vr_et_s >= 9.0f)
		{
			// VR_ET_NextCase();
			qc::VR_ET_NextCase();
		}
		// return;
		return;
	}
	// string name = (vr_et_case == 1) ? "dagger" : "sword";
	if (G->vr_et_case == 1.0f)
	{
		ternary = QSTR(59825, "dagger");
	}
	else
	{
		ternary = QSTR(59838, "sword");
	}
	name = ternary;
	// if(vr_et_case == 2) { name = "sword under Quad"; }
	if (G->vr_et_case == 2.0f)
	{
		name = QSTR(60295, "sword under Quad");
	}
	// if(vr_et_case == 3) { name = "sword handle first"; }
	if (G->vr_et_case == 3.0f)
	{
		name = QSTR(60296, "sword handle first");
	}
	// if(vr_et_case == 4) { name = "sword, vr_embed 0"; }
	if (G->vr_et_case == 4.0f)
	{
		name = QSTR(60297, "sword, vr_embed 0");
	}
	// if(vr_et_s == 0)
	if (G->vr_et_s == 0.0f)
	{
		// VR_EH_ClearGibs(); // (the last case's gibs would take the throw)
		qc::VR_EH_ClearGibs();
		// for(entity sg = find(world, classname, "vr_smallgib"); sg; )
		sg = QBUILTINI(qb::find, G->world, fld::classname, QSTR(55205, "vr_smallgib"));
		for (;;)
		{
			frame.loop (1);
			if (!sg) break;
			// entity sgn = find(sg, classname, "vr_smallgib");
			sgn = QBUILTINI(qb::find, sg, fld::classname, QSTR(55205, "vr_smallgib"));
			// remove(sg);
			QBUILTIN(qb::remove, sg);
			// sg = sgn;
			sg = sgn;
		}
		// }
		// setorigin(p, vr_eh_home);
		QBUILTIN(qb::setorigin, p, G->vr_eh_home);
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// p.super_damage_finished = (vr_et_case == 2) ? (time + 30) : 0;
		if (G->vr_et_case == 2.0f)
		{
			ternary_77505 = G->time + 30.0f;
		}
		else
		{
			ternary_77505 = 0.0f;
		}
		Ent (p).set (&qfields::super_damage_finished, ternary_77505);
		// cvar_set("vr_embed", (vr_et_case == 4) ? "0" : "1");
		if (G->vr_et_case == 4.0f)
		{
			ternary_77506 = QSTR(53525, "0");
		}
		else
		{
			ternary_77506 = QSTR(54853, "1");
		}
		QBUILTIN(qb::cvar_set, QSTR(51991, "vr_embed"), ternary_77506);
		// vr_tg_count0 = vr_throw_bladein_count;
		G->vr_tg_count0 = G->vr_throw_bladein_count;
		// vr_et_m = VR_ET_Grunt(110);
		G->vr_et_m = Ent (qc::VR_ET_Grunt(110.0f));
		// vr_et_m.health = 30; // (a grunt's own)
		Ent (G->vr_et_m).set (&qfields::health, 30.0f);
		// vr_tg_model = vr_et_m.model;
		G->vr_tg_model = E(G->vr_et_m)->model;
		// vr_tg_hp = vr_et_m.health;
		G->vr_tg_hp = E(G->vr_et_m)->health;
		// vr_et_flags = VR_TG_Flags();
		G->vr_et_flags = qc::VR_TG_Flags();
		// vector at = VR_ET_Chest(vr_et_m);
		at = qc::VR_ET_Chest(G->vr_et_m.ofs ());
		// vector go = at - (p.origin + '0 0 22');
		go = at - (E(p)->origin + glm::vec3(0.0f, 0.0f, 22.0f));
		// go_z = 0;
		go.z = 0.0f;
		// go = normalize(go);
		go = qbi::normalize(go);
		// vr_et_w = VR_ET_ThrowSword(WID_SWORD, at - go * 80, go, (vr_et_case == 3) ? (go * -1) : go, TRUE);
		v0 = at - (go * 80.0f);
		if (G->vr_et_case == 3.0f)
		{
			ternary_77513 = go * -1.0f;
		}
		else
		{
			ternary_77513 = go;
		}
		G->vr_et_w = Ent (qc::VR_ET_ThrowSword(13.0f, v0, go, ternary_77513, G->TRUE_));
		// vr_et_flags = 0;
		G->vr_et_flags = 0.0f;
		// vr_et_w.velocity = go * (VR_TG_SPEED * VRMetersToUnits());
		F(OFS_RETURN) = qc::VRMetersToUnits();
		v0 = go * (G->VR_MELEE_JUMP_ * F(OFS_RETURN));
		Ent (G->vr_et_w).set (&qfields::velocity, v0);
		// vr_tg_pf = VR_Throw_PointFirst(vr_et_w, vr_et_m);
		G->vr_tg_pf = qc::VR_Throw_PointFirst(G->vr_et_w.ofs (), G->vr_et_m.ofs ());
		// vr_tg_at = at - go * 8;
		G->vr_tg_at = at - (go * 8.0f);
		// VR_ET_To(1);
		qc::VR_ET_To(1.0f);
		// return;
		return;
	}
	// if(vr_et_s == 1)
	if (G->vr_et_s == 1.0f)
	{
		// if(vr_et_case == 4 && vr_et_w.throwhit == QVR_THROWHIT_NEVER_HIT && vr_et_m.takedamage)
		t0 = G->vr_et_case == 4.0f && E(G->vr_et_w)->throwhit == G->cVR_OffHand;
		if (t0 && E(G->vr_et_m)->takedamage)
		{
			// setorigin(vr_et_w, vr_tg_at);
			QBUILTIN(qb::setorigin, G->vr_et_w, G->vr_tg_at);
			// entity oldself = self;
			oldself = G->self.ofs ();
			// entity oldother = other;
			oldother = G->other.ofs ();
			// self = vr_et_w;
			G->self = G->vr_et_w;
			// other = vr_et_m;
			G->other = G->vr_et_m;
			// forcegrabbable_touch();
			qc::forcegrabbable_touch();
			// self = oldself;
			G->self = Ent (oldself);
			// other = oldother;
			G->other = Ent (oldother);
		}
		// if(VR_ET_Resolved(vr_et_w) || (vr_et_w.throwhit == QVR_THROWHIT_HIT && t > 0.3))
		t0 = qc::VR_ET_Resolved(G->vr_et_w.ofs ());
		t1 = t0 != 0.0f;
		if (!QI(t1))
		{
			t1 = (E(G->vr_et_w)->throwhit == G->TRUE_) && (t > 0.300000012f);
		}
		if (t0 || t1)
		{
			// vr_tg_dead = ((vr_et_m.health <= 0) || VR_TG_Gibbed(vr_et_m));
			t0 = E(G->vr_et_m)->health <= 0.0f;
			if (!QI(t0))
			{
				F(OFS_RETURN) = qc::VR_TG_Gibbed(G->vr_et_m.ofs ());
			}
			G->vr_tg_dead = t0 || F(OFS_RETURN);
			// VR_ET_To(2);
			qc::VR_ET_To(2.0f);
		}
		// return;
		return;
	}
	// if(vr_et_s == 2 && t >= 0.5)
	if ((G->vr_et_s == 2.0f) && (t >= 0.5f))
	{
		// entity m = vr_et_m;
		m = G->vr_et_m.ofs ();
		// entity w = vr_et_w;
		w = G->vr_et_w.ofs ();
		// float in = w.vr_stick_depth + w.vr_stick_slide;
		in = E(w)->vr_stick_depth + E(w)->vr_stick_slide;
		// float blade = max(1, w.vr_stick_bladelen);
		blade = qbi::max_(1.0f, E(w)->vr_stick_bladelen);
		// float counted = vr_throw_bladein_count - vr_tg_count0;
		counted = G->vr_throw_bladein_count - G->vr_tg_count0;
		// if(vr_et_case != 3)
		if (G->vr_et_case != 3.0f)
		{
			// VR_Test_Check(vr_tg_dead, sprintf("%s at %g m/s: the throw killed it (health %g of %g)", name, VR_TG_SPEED, m.health, vr_tg_hp));
			QBUILTIN(qb::sprintf, QSTR(60298, "%s at %g m/s: the throw killed it (health %g of %g)"), name, G->VR_MELEE_JUMP_, E(m)->health, G->vr_tg_hp);
			qc::VR_Test_Check(G->vr_tg_dead, QI(F(OFS_RETURN)));
		}
		// if(vr_et_case <= 1)
		if (G->vr_et_case <= 1.0f)
		{
			// VR_Test_Check(!VR_TG_Gibbed(m), sprintf("%s: it dies whole, no gibs (model %s, health %g)", name, m.model, m.health));
			t0 = !qc::VR_TG_Gibbed(m);
			QBUILTIN(qb::sprintf, QSTR(60299, "%s: it dies whole, no gibs (model %s, health %g)"), name, E(m)->model.bits (), E(m)->health);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// VR_Test_Check(VR_AxeStick_InMonster(w) && w.vr_stick_embed == AXESTICK_POINT,
			t0 = qc::VR_AxeStick_InMonster(w);
			t1 = t0 != 0.0f;
			if (QI(t1))
			{
				t1 = E(w)->vr_stick_embed == G->TRUE_;
			}
			t0 = t0 && t1;
			// sprintf("%s: the blade still in the body (kind %g, how %g)", name, w.vr_stick_kind, w.vr_stick_embed));
			QBUILTIN(qb::sprintf, QSTR(60300, "%s: the blade still in the body (kind %g, how %g)"), name, E(w)->vr_stick_kind, E(w)->vr_stick_embed);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// VR_Test_Check(counted >= 1 && vr_tg_pf, sprintf("%s: its blow counted blade first (%g), point first by its box too (%g)", name,
			t0 = (counted >= 1.0f) && G->vr_tg_pf;
			// counted, vr_tg_pf));
			QBUILTIN(qb::sprintf, QSTR(60301, "%s: its blow counted blade first (%g), point first by its bo..."), name, counted, G->vr_tg_pf);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// float want = blade * max(0, cvar_hget(cvarh_vr_embed_throw_kill_depth)) * 0.01;
			t0 = blade * qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_embed_throw_kill_depth));
			want = t0 * 0.00999999978f;
			// VR_Test_Check(in >= want - 1, sprintf("%s: deep in it: %.1f units of the blade's %.1f (%.0f%%; a kill's %g%%)", name, in,
			t0 = in >= (want - 1.0f);
			// blade, in / blade * 100, cvar_hget(cvarh_vr_embed_throw_kill_depth)));
			t1 = (in / blade) * 100.0f;
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed_throw_kill_depth);
			QBUILTIN(qb::sprintf, QSTR(60302, "%s: deep in it: %.1f units of the blade's %.1f (%.0f%%; a ki..."), name, in, blade, t1, F(OFS_RETURN));
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// else if(vr_et_case == 2)
		}
		else if (G->vr_et_case == 2.0f)
		{
			// VR_Test_Check(VR_TG_Gibbed(m), sprintf("%s: gibbed, as before (model %s, health %g)", name, m.model, m.health));
			F(OFS_RETURN) = qc::VR_TG_Gibbed(m);
			t0 = F(OFS_RETURN);
			QBUILTIN(qb::sprintf, QSTR(60303, "%s: gibbed, as before (model %s, health %g)"), name, E(m)->model.bits (), E(m)->health);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// else if(vr_et_case == 3)
		}
		else if (G->vr_et_case == 3.0f)
		{
			// VR_Test_Check(!VR_AxeStick_IsStuck(w), sprintf("%s: no blade in it (kind %g)", name, w.vr_stick_kind));
			t0 = !qc::VR_AxeStick_IsStuck(w);
			QBUILTIN(qb::sprintf, QSTR(60304, "%s: no blade in it (kind %g)"), name, E(w)->vr_stick_kind);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// VR_Test_Check(counted == 0, sprintf("%s: its blow not counted blade first (%g; health %g of %g)", name, counted, m.health,
			t0 = counted == 0.0f;
			// vr_tg_hp));
			QBUILTIN(qb::sprintf, QSTR(60305, "%s: its blow not counted blade first (%g; health %g of %g)"), name, counted, E(m)->health, G->vr_tg_hp);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// VR_Test_Check(!vr_tg_pf, sprintf("%s: not point first by its box (VR_Throw_PointFirst %g)", name, vr_tg_pf));
			t0 = !G->vr_tg_pf;
			QBUILTIN(qb::sprintf, QSTR(60306, "%s: not point first by its box (VR_Throw_PointFirst %g)"), name, G->vr_tg_pf);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// else
			// VR_Test_Check(!VR_AxeStick_IsStuck(w), sprintf("%s: no blade sticks (kind %g)", name, w.vr_stick_kind));
		}
		else
		{
			t0 = !qc::VR_AxeStick_IsStuck(w);
			QBUILTIN(qb::sprintf, QSTR(60307, "%s: no blade sticks (kind %g)"), name, E(w)->vr_stick_kind);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// VR_Test_Check(counted >= 1, sprintf("%s: its box's blow counted point first (%g)", name, counted));
			t0 = counted >= 1.0f;
			QBUILTIN(qb::sprintf, QSTR(60308, "%s: its box's blow counted point first (%g)"), name, counted);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// VR_Test_Check(!VR_TG_Gibbed(m), sprintf("%s: it dies whole, no gibs (model %s, health %g)", name, m.model, m.health));
			t0 = !qc::VR_TG_Gibbed(m);
			QBUILTIN(qb::sprintf, QSTR(60299, "%s: it dies whole, no gibs (model %s, health %g)"), name, E(m)->model.bits (), E(m)->health);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// cvar_set("vr_embed", "1");
			QBUILTIN(qb::cvar_set, QSTR(51991, "vr_embed"), QSTR(54853, "1"));
			// p.super_damage_finished = 0;
		}
		Ent (p).set (&qfields::super_damage_finished, 0.0f);
		// VR_ET_NextCase();
		qc::VR_ET_NextCase();
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_TG_Flags ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_TG_Flags ();
}
void VR_TG_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_TG_Begin ();
	QCPP_DONEG();
}
void VR_TG_Gibbed ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_TG_Gibbed (I(OFS_PARM0));
}
void VR_TG_KillSpeed ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_TG_KillSpeed (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_TG_KillPush ()
{
	float *const qg = qcvm->globals;
	qc::VR_TG_KillPush ();
	QCPP_DONEG();
}
void VR_TG_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_TG_Frame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
