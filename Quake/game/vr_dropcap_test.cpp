// vr_dropcap_test.cpp -- the game code of QuakeC's vr_dropcap_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_dropcap_test.h"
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
constexpr int nextthink = 46;
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
constexpr int find = 17;
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int makevectors = 2;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int remove = 14;
constexpr int cvar_set = 49;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_DropCapTest_Count = 4069;
constexpr int VR_DropCapTest_Think = 4070;
constexpr int VR_DropCapTest_Frame = 4071;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_dropcap_test.qc:26
float VR_DropCapTest_Count (float xPrint)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DropCapTest_Count, 7);
	float n, oldest, newest;
	int e;
	bool t0;
	// float n = 0;
	n = 0.0f;
	// float oldest = 1000000;
	oldest = 1000000.0f;
	// float newest = -1000000;
	newest = -1000000.0f;
	// for(entity e = find(world, classname, "thrown_weapon"); e; e = find(e, classname, "thrown_weapon"))
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(VR_EnemyWeapons_Counted(e))
		t0 = qc::VR_EnemyWeapons_Counted(e) != 0.0f;
		if (t0)
		{
			// n = n + 1;
			n = n + 1.0f;
			// oldest = min(oldest, e.vr_drop_born);
			oldest = qbi::min_(oldest, E(e)->vr_drop_born);
			// newest = max(newest, e.vr_drop_born);
			newest = qbi::max_(newest, E(e)->vr_drop_born);
		}
		// }
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(53762, "thrown_weapon"));
	}
	// if(xPrint)
	if (xPrint != 0.0f)
	{
		// cvar_hget(cvarh_vr_enemy_weapon_drop_max), oldest, newest, time));
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_enemy_weapon_drop_max);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58911, "dctest: lying %g (the most %g), oldest made at %.2f, newest ..."), n, F(OFS_RETURN), oldest, newest, G->time));
	}
	// return n;
	return n;
}

// vr_dropcap_test.qc:48
void VR_DropCapTest_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DropCapTest_Think, 4);
	float k, others, held, most, t0, t3, t5, t9, t10;
	int t11 = I(84051); // (read before written on a path: the VM's slot)
	int p, m, w, runner, g_, runner2, ternary, t1, t6;
	glm::vec3 at, v0;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// self.nextthink = time + 0.1;
	t1 = QCPP_ADDRESS(G->self, fld::nextthink, 277637);
	QCPP_STOREP(t1, QI(G->time + 0.100000001f));
	// vr_dct_maxseen = max(vr_dct_maxseen, VR_DropCapTest_Count(FALSE));
	F(OFS_RETURN) = qc::VR_DropCapTest_Count(G->cVR_OffHand);
	G->vr_dct_maxseen = qbi::max_(G->vr_dct_maxseen, F(OFS_RETURN));
	// if(vr_dct_flyer)
	if (G->vr_dct_flyer)
	{
		// if(vr_dct_flyer.vr_drop_fade && vr_dct_lastspeed > VR_DROPCAP_FLYING && vr_dct_flyer.vr_drop_fade > time - 0.1)
		t0 = E(G->vr_dct_flyer)->vr_drop_fade;
		t1 = QI(G->vr_dct_lastspeed > G->IID_ANTIGRAV_);
		t0 = t0 && QF(t1);
		if (QI(t0))
		{
			t1 = QI(E(G->vr_dct_flyer)->vr_drop_fade > (G->time - 0.100000001f));
		}
		if (t0 && QF(t1))
		{
			// vr_dct_flyfaded = 1;
			G->vr_dct_flyfaded = 1.0f;
		}
		// if(vr_dct_flyer.classname != "thrown_weapon" || vr_dct_flyer.vr_drop_fade)
		t1 = QI(E(G->vr_dct_flyer)->vr_drop_fade);
		if (QCPP_SNE(E(G->vr_dct_flyer)->classname, QSTR(53762, "thrown_weapon")) || QF(t1))
		{
			// dprint(sprintf("dctest: the thrown chainsaw went at %.2f (its speed %.0f just before)\n", time, vr_dct_lastspeed));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58912, "dctest: the thrown chainsaw went at %.2f (its speed %.0f jus..."), G->time, G->vr_dct_lastspeed));
			// vr_dct_flyer = world;
			G->vr_dct_flyer = G->world;
			// else
			// vr_dct_lastspeed = vlen(vr_dct_flyer.velocity);
		}
		else
		{
			G->vr_dct_lastspeed = qbi::vlen(E(G->vr_dct_flyer)->velocity);
			// for(entity m = find(world, classname, "monster_army"); m; m = find(m, classname, "monster_army"))
		}
	}
	m = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53651, "monster_army"));
	for (;;)
	{
		frame.loop (1);
		if (!m) break;
		// if(m.health > 0 && m.takedamage && (m.flags & FL_MONSTER))
		t1 = QI(E(m)->takedamage);
		t0 = (E(m)->health > 0.0f) && QF(t1);
		if (QI(t0))
		{
			t1 = QI((float)((int)E(m)->flags & (int)G->FL_MONSTER_));
		}
		if (t0 && QF(t1))
		{
			// T_Damage(m, p, p, m.health + 1);
			qc::T_Damage(m, p, p, E(m)->health + 1.0f);
		}
		// }
		m = QBUILTINI(qb::find, m, fld::classname, QSTR(53651, "monster_army"));
	}
	// if(!vr_dct_tookone && find(world, classname, "thrown_weapon"))
	t0 = !G->vr_dct_tookone;
	if (QI(t0))
	{
		QBUILTIN(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
	}
	if (t0 && F(OFS_RETURN))
	{
		// for(entity w = find(world, classname, "thrown_weapon"); w; w = find(w, classname, "thrown_weapon"))
		w = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
		for (;;)
		{
			frame.loop (1);
			if (!w) break;
			// if(w.weapon == WID_GRUNTGUN && vlen(w.velocity) < 5 && !vr_dct_tookone)
			t0 = E(w)->weapon == 15.0f;
			if (QI(t0))
			{
				t1 = QI(qbi::vlen(E(w)->velocity) < 5.0f);
			}
			t0 = t0 && QF(t1);
			t1 = QI(!G->vr_dct_tookone);
			if (t0 && QF(t1))
			{
				// entity runner = self;
				runner = G->self.ofs ();
				// self = p;
				G->self = Ent (p);
				// VR_EnemyGuns_TakeNearest();
				qc::VR_EnemyGuns_TakeNearest();
				// self = runner;
				G->self = Ent (runner);
				// vr_dct_tookone = 1;
				G->vr_dct_tookone = 1.0f;
				// dprint(sprintf("dctest: took one: hands %g %g\n", VRGetEntWeapon(p, cVR_MainHand), VRGetEntWeapon(p, cVR_OffHand)));
				t0 = E(p)->weapon;
				t1 = QI(E(p)->weapon2);
				t3 = t0 + (QF(t1) * 0.0f);
				t5 = E(p)->weapon2;
				QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58913, "dctest: took one: hands %g %g\n"), t3, (E(p)->weapon * 0.0f) + t5));
			}
			// }
			w = QBUILTINI(qb::find, w, fld::classname, QSTR(53762, "thrown_weapon"));
		}
	}
	// if(vr_dct_made < vr_dct_total)
	if (G->vr_dct_made < G->vr_dct_total)
	{
		// makevectors('0 1 0' * p.v_viewangle_y);
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->v_viewangle.y);
		// float k = vr_dct_made;
		k = G->vr_dct_made;
		// vector at = p.origin + v_forward * (140 + 40 * (k - 3 * floor(k / 3))) + v_right * (-60 + 40 * (floor(k / 3) - 4 * floor(k / 12)));
		v0 = E(p)->origin;
		t3 = 3.0f * qbi::floor(k / 3.0f);
		v0 = v0 + (G->v_forward * (140.0f + (40.0f * (k - t3))));
		t3 = qbi::floor(k / 3.0f);
		t6 = QI(4.0f * qbi::floor(k / 12.0f));
		at = v0 + (G->v_right * (-60.0f + (40.0f * (t3 - QF(t6)))));
		// entity g = spawn();
		g_ = QBUILTINI(qb::spawn);
		// setorigin(g, at);
		QBUILTIN(qb::setorigin, g_, at);
		// g.angles_y = p.v_viewangle_y + 180;
		QSETF(g_, fld::angles_y, 277785, E(p)->v_viewangle.y + 180.0f);
		// entity runner2 = self;
		runner2 = G->self.ofs ();
		// self = g;
		G->self = Ent (g_);
		// VR_EnemyDispenser_Spawn(0);
		qc::VR_EnemyDispenser_Spawn(0.0f);
		// self = runner2;
		G->self = Ent (runner2);
		// vr_dct_made = vr_dct_made + 1;
		G->vr_dct_made = G->vr_dct_made + 1.0f;
		// return;
		return;
	}
	// if(!vr_dct_done)
	if (!QI(G->vr_dct_done))
	{
		// vr_dct_done = time + 4; // (the last ones' deaths and drops, settled)
		G->vr_dct_done = G->time + 4.0f;
		// return;
		return;
	}
	// if(time < vr_dct_done)
	if (G->time < G->vr_dct_done)
	{
		// return;
		return;
	}
	// float others = (vr_dct_other1.classname == "thrown_weapon") + (vr_dct_other2.classname == "thrown_weapon") +
	t3 = QCPP_SEQ(E(G->vr_dct_other1)->classname, QSTR(53762, "thrown_weapon")) + QCPP_SEQ(E(G->vr_dct_other2)->classname, QSTR(53762, "thrown_weapon"));
	// (vr_dct_other3.classname == "thrown_weapon");
	others = t3 + QCPP_SEQ(E(G->vr_dct_other3)->classname, QSTR(53762, "thrown_weapon"));
	// float held = VRGetEntWeapon(p, cVR_MainHand) == WID_GRUNTGUN || VRGetEntWeapon(p, cVR_OffHand) == WID_GRUNTGUN;
	t3 = E(p)->weapon;
	t10 = (t3 + (E(p)->weapon2 * 0.0f)) == 15.0f;
	if (!QI(t10))
	{
		t9 = E(p)->weapon2;
		t11 = QI(((E(p)->weapon * 0.0f) + t9) == 15.0f);
	}
	held = t10 || QF(t11);
	// float most = cvar_hget(cvarh_vr_enemy_weapon_drop_max);
	most = qbi::cvar_hget(G->cvarh_vr_enemy_weapon_drop_max);
	// vr_dct_made, vr_dct_maxseen, most, others, held));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58914, "dctest: grunts %g, the most lying at a tick %g (cap %g), oth..."), G->vr_dct_made, G->vr_dct_maxseen, most, others, held));
	// dprint(sprintf("the thrown chainsaw went in flight %g\n", vr_dct_flyfaded));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58915, "the thrown chainsaw went in flight %g\n"), G->vr_dct_flyfaded));
	// VR_DropCapTest_Count(TRUE);
	qc::VR_DropCapTest_Count(G->TRUE_);
	// dprint(sprintf("dctest: %s\n", ((most <= 0 || vr_dct_maxseen <= most) && others == 3 && held && !vr_dct_flyfaded) ?
	t10 = (most <= 0.0f) || (G->vr_dct_maxseen <= most);
	t10 = (t10 && (others == 3.0f)) && held;
	if (t10 && (!G->vr_dct_flyfaded))
	{
		// "PASS" : "FAIL"));
		ternary = QSTR(53506, "PASS");
	}
	else
	{
		ternary = QSTR(53507, "FAIL");
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58916, "dctest: %s\n"), ternary));
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// vr_dct_runner = world;
	G->vr_dct_runner = G->world;
	// };
}

// vr_dropcap_test.qc:140
void VR_DropCapTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DropCapTest_Frame, 2);
	float request;
	int p;
	glm::vec3 ahead;
	// float request = cvar_hget(cvarh_vr_dropcap_test);
	request = qbi::cvar_hget(G->cvarh_vr_dropcap_test);
	// if(!request)
	if (!QI(request))
	{
		// return;
		return;
	}
	// cvar_set("vr_dropcap_test", "0");
	QBUILTIN(qb::cvar_set, QSTR(51941, "vr_dropcap_test"), QSTR(53525, "0"));
	// if(request == 2)
	if (request == 2.0f)
	{
		// VR_DropCapTest_Count(TRUE);
		qc::VR_DropCapTest_Count(G->TRUE_);
		// return;
		return;
	}
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// if(!p || vr_dct_runner)
	if (QCPP_ENOT(p) || G->vr_dct_runner.bits ())
	{
		// dprint("dctest: no player, or already running\n");
		QBUILTIN(qb::dprint, QSTR(58917, "dctest: no player, or already running\n"));
		// return;
		return;
	}
	// makevectors('0 1 0' * p.v_viewangle_y);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->v_viewangle.y);
	// vector ahead = p.origin + v_forward * 100;
	ahead = E(p)->origin + (G->v_forward * 100.0f);
	// vr_dct_other1 = CreateThrownWeapon(p, WID_SHOTGUN, 0, WeaponInst_New(0), ahead + v_right * 30, '0 0 0', '0 0 0',
	I(OFS_RETURN) = qc::WeaponInst_New(0.0f);
	// '0 0 0', FALSE, FALSE, 0);
	F(54559) = G->cVR_OffHand;
	F(54562) = G->cVR_OffHand;
	F(54605) = 0.0f;
	G->vr_dct_other1 = Ent (QCALLI(qc::CreateThrownWeapon, p, 4.0f, 0.0f, F(OFS_RETURN), ahead + (G->v_right * 30.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f)));
	// vr_dct_other2 = CreateThrownWeapon(p, WID_NAILGUN, 0, WeaponInst_New(0), ahead, '0 0 0', '0 0 0', '0 0 0', FALSE,
	I(OFS_RETURN) = qc::WeaponInst_New(0.0f);
	// FALSE, 0);
	F(54559) = G->cVR_OffHand;
	F(54562) = G->cVR_OffHand;
	F(54605) = 0.0f;
	G->vr_dct_other2 = Ent (QCALLI(qc::CreateThrownWeapon, p, 6.0f, 0.0f, F(OFS_RETURN), ahead, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f)));
	// vr_dct_other3 = CreateThrownWeapon(p, WID_LASER_CANNON, 0, WeaponInst_New(0), ahead - v_right * 30, '0 0 0', '0 0 0',
	I(OFS_RETURN) = qc::WeaponInst_New(0.0f);
	// '0 0 0', FALSE, FALSE, 0);
	F(54559) = G->cVR_OffHand;
	F(54562) = G->cVR_OffHand;
	F(54605) = 0.0f;
	G->vr_dct_other3 = Ent (QCALLI(qc::CreateThrownWeapon, p, 12.0f, 0.0f, F(OFS_RETURN), ahead - (G->v_right * 30.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f)));
	// vr_dct_flyer = CreateThrownWeapon(p, WID_CHAINSAW, 0, WeaponInst_New(50), ahead + '0 0 40', '0 0 0', '0 0 900',
	I(OFS_RETURN) = qc::WeaponInst_New(50.0f);
	// '0 0 0', FALSE, FALSE, 0);
	F(54559) = G->cVR_OffHand;
	F(54562) = G->cVR_OffHand;
	F(54605) = 0.0f;
	G->vr_dct_flyer = Ent (QCALLI(qc::CreateThrownWeapon, p, 14.0f, 0.0f, F(OFS_RETURN), ahead + glm::vec3(0.0f, 0.0f, 40.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 900.0f), glm::vec3(0.0f, 0.0f, 0.0f)));
	// vr_dct_flyer.weaponinst.vr_enemy_drop = 1; // (as an ogre's)
	Ent (E(G->vr_dct_flyer)->weaponinst).set (&qfields::vr_enemy_drop, 1.0f);
	// vr_dct_flyer.vr_drop_born = -1; // (the oldest of all)
	Ent (G->vr_dct_flyer).set (&qfields::vr_drop_born, -1.0f);
	// VR_EnemyWeapons_MakeRoom(vr_dct_flyer); // (counted from now: as an ogre's drop would be)
	qc::VR_EnemyWeapons_MakeRoom(G->vr_dct_flyer.ofs ());
	// vr_dct_lastspeed = 900;
	G->vr_dct_lastspeed = 900.0f;
	// vr_dct_other3.netname));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58921, "dctest: others %s %s %s, a chainsaw thrown up\n"), E(G->vr_dct_other1)->netname.bits (), E(G->vr_dct_other2)->netname.bits (), E(G->vr_dct_other3)->netname.bits ()));
	// vr_dct_made = 0;
	G->vr_dct_made = 0.0f;
	// vr_dct_total = cvar_hget(cvarh_vr_dropcap_test_n);
	G->vr_dct_total = qbi::cvar_hget(G->cvarh_vr_dropcap_test_n);
	// if(vr_dct_total <= 0)
	if (G->vr_dct_total <= 0.0f)
	{
		// vr_dct_total = 60;
		G->vr_dct_total = 60.0f;
	}
	// vr_dct_maxseen = 0;
	G->vr_dct_maxseen = 0.0f;
	// vr_dct_tookone = 0;
	G->vr_dct_tookone = 0.0f;
	// vr_dct_flyfaded = 0;
	G->vr_dct_flyfaded = 0.0f;
	// vr_dct_done = 0;
	G->vr_dct_done = 0.0f;
	// vr_dct_runner = spawn();
	G->vr_dct_runner = Ent (QBUILTINI(qb::spawn));
	// vr_dct_runner.classname = "vr_dropcap_test";
	Ent (G->vr_dct_runner).set (&qfields::classname, game::Str (QSTR(51941, "vr_dropcap_test")));
	// vr_dct_runner.think = VR_DropCapTest_Think;
	Ent (G->vr_dct_runner).set (&qfields::think, G->VR_DropCapTest_Think);
	// vr_dct_runner.nextthink = time + 0.1;
	Ent (G->vr_dct_runner).set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_DropCapTest_Count ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_DropCapTest_Count (F(OFS_PARM0));
}
void VR_DropCapTest_Think ()
{
	float *const qg = qcvm->globals;
	qc::VR_DropCapTest_Think ();
	QCPP_DONEG();
}
void VR_DropCapTest_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_DropCapTest_Frame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
