// vr_rules_test.cpp -- the game code of QuakeC's vr_rules_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "gview/vr_rules_test.h"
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
} // namespace fld
namespace qb
{
constexpr int spawn = 13;
constexpr int sprintf = 65;
constexpr int remove = 14;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Rules_PathCornerCase = 24754;
constexpr int VR_Rules_PathCornerTest = 24755;
constexpr int VR_RN_TestTouch = 24756;
constexpr int VR_RN_TestItem = 24757;
constexpr int VR_RN_TestArmor = 24758;
constexpr int VR_RN_TestRot = 24759;
constexpr int VR_RN_Test = 24760;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_rules_test.qc:9
float VR_Rules_PathCornerCase (int name, int touchfn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Rules_PathCornerCase, 1);
	float ok;
	int t1 = I(88024); // (read before written on a path: the VM's slot)
	int a, b, m, os, oo, ternary, ternary_77508, t0;
	// entity a = spawn(), b = spawn(), m = spawn();
	a = QBUILTINI(qb::spawn);
	b = QBUILTINI(qb::spawn);
	m = QBUILTINI(qb::spawn);
	// a.classname = "path_corner";
	Ent (a).set (&qfields::classname, game::Str (QSTR(55363, "path_corner")));
	// a.targetname = "vr_rules_pc_a";
	Ent (a).set (&qfields::targetname, game::Str (QSTR(76566, "vr_rules_pc_a")));
	// a.target = "vr_rules_pc_b";
	Ent (a).set (&qfields::target, game::Str (QSTR(76567, "vr_rules_pc_b")));
	// a.wait = 1;
	Ent (a).set (&qfields::wait, 1.0f);
	// a.delay = 1;
	Ent (a).set (&qfields::delay, 1.0f);
	// b.classname = "path_corner";
	Ent (b).set (&qfields::classname, game::Str (QSTR(55363, "path_corner")));
	// b.targetname = "vr_rules_pc_b";
	Ent (b).set (&qfields::targetname, game::Str (QSTR(76567, "vr_rules_pc_b")));
	// m.classname = "monster_wizard";
	Ent (m).set (&qfields::classname, game::Str (QSTR(53633, "monster_wizard")));
	// m.flags = FL_MONSTER | FL_FLY;
	Ent (m).set (&qfields::flags, 33.0f);
	// m.health = 80;
	Ent (m).set (&qfields::health, 80.0f);
	// m.th_stand = wiz_stand1;
	Ent (m).set (&qfields::th_stand, G->wiz_stand1);
	// m.th_walk = wiz_walk1;
	Ent (m).set (&qfields::th_walk, G->wiz_walk1);
	// m.th_run = wiz_run1;
	Ent (m).set (&qfields::th_run, G->wiz_run1);
	// m.th_die = wiz_die;
	Ent (m).set (&qfields::th_die, G->wiz_die);
	// m.goalentity = m.movetarget = a;
	Ent (m).set (&qfields::movetarget, Ent (a));
	Ent (m).set (&qfields::goalentity, Ent (a));
	// m.think = SUB_Null;
	Ent (m).set (&qfields::think, G->SUB_Null);
	// entity os = self, oo = other;
	os = G->self.ofs ();
	oo = G->other.ofs ();
	// self = a;
	G->self = Ent (a);
	// other = m;
	G->other = Ent (m);
	// touchfn();
	QCALLD(touchfn);
	// self = os;
	G->self = Ent (os);
	// other = oo;
	G->other = Ent (oo);
	// float ok = m.think && m.goalentity == b && m.movetarget == b;
	t0 = E(m)->think.num ();
	if (t0)
	{
		t1 = QI(E(m)->goalentity.ofs () == b);
	}
	t0 = QI(QF(t0) && QF(t1));
	if (t0)
	{
		t1 = QI(E(m)->movetarget.ofs () == b);
	}
	ok = QF(t0) && QF(t1);
	// VR_Test_Check(ok, sprintf("%s's path_corner: think %s, goal %s", name, m.think ? "set" : "NULL",
	if (E(m)->think)
	{
		ternary = QSTR(76569, "set");
	}
	else
	{
		ternary = QSTR(76570, "NULL");
		// m.goalentity == b ? "the next corner" : "not the next corner"));
	}
	if (E(m)->goalentity.ofs () == b)
	{
		ternary_77508 = QSTR(76571, "the next corner");
	}
	else
	{
		ternary_77508 = QSTR(76572, "not the next corner");
	}
	QBUILTIN(qb::sprintf, QSTR(76568, "%s's path_corner: think %s, goal %s"), name, ternary, ternary_77508);
	qc::VR_Test_Check(ok, QI(F(OFS_RETURN)));
	// remove(a);
	QBUILTIN(qb::remove, a);
	// remove(b);
	QBUILTIN(qb::remove, b);
	// remove(m);
	QBUILTIN(qb::remove, m);
	// return ok;
	return ok;
}

// vr_rules_test.qc:44
void VR_Rules_PathCornerTest (int)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Rules_PathCornerTest, 3);
	int g_;
	// VR_Test_BeginFlags("rulespc", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags(QSTR(76573, "rulespc"), G->TRUE_);
	// VR_Rules_PathCornerCase("AD", ad_path_corner_touch);
	qc::VR_Rules_PathCornerCase(QSTR(76574, "AD"), G->ad_path_corner_touch.num ());
	// VR_Rules_PathCornerCase("Copper", cu_path_corner_touch);
	qc::VR_Rules_PathCornerCase(QSTR(76575, "Copper"), G->cu_path_corner_touch.num ());
	// entity g = spawn();
	g_ = QBUILTINI(qb::spawn);
	// g.classname = "vr_rules_test_monster";
	Ent (g_).set (&qfields::classname, game::Str (QSTR(76576, "vr_rules_test_monster")));
	// g.th_stand = g.th_walk = g.th_run = SUB_Null;
	Ent (g_).set (&qfields::th_run, G->SUB_Null);
	Ent (g_).set (&qfields::th_walk, G->SUB_Null);
	Ent (g_).set (&qfields::th_stand, G->SUB_Null);
	// VR_Test_Check(!VR_Rules_MonsterThCheck(g), "the guard names a NULL th_die (its QC error line above: expected)");
	qc::VR_Test_Check(float(!qc::VR_Rules_MonsterThCheck(g_)), QSTR(76577, "the guard names a NULL th_die (its QC error line above: expe..."));
	// g.th_die = SUB_Null;
	Ent (g_).set (&qfields::th_die, G->SUB_Null);
	// VR_Test_Check(VR_Rules_MonsterThCheck(g), "the guard is quiet with all four set");
	qc::VR_Test_Check(qc::VR_Rules_MonsterThCheck(g_), QSTR(76578, "the guard is quiet with all four set"));
	// remove(g);
	QBUILTIN(qb::remove, g_);
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// };
}

// vr_rules_test.qc:69
void VR_RN_TestTouch (int item, int p, int fn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RN_TestTouch, 5);
	int os, oo;
	// entity os = self, oo = other;
	os = G->self.ofs ();
	oo = G->other.ofs ();
	// self = item;
	G->self = Ent (item);
	// other = p;
	G->other = Ent (p);
	// fn();
	QCALLD(fn);
	// self = os;
	G->self = Ent (os);
	// other = oo;
	G->other = Ent (oo);
	// };
}

// vr_rules_test.qc:80
int VR_RN_TestItem (int cls_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RN_TestItem, 1);
	int e;
	// entity e = spawn();
	e = QBUILTINI(qb::spawn);
	// e.classname = cls;
	Ent (e).set (&qfields::classname, game::Str (cls_));
	// e.noise = "items/armor1.wav";
	Ent (e).set (&qfields::noise, game::Str (QSTR(53900, "items/armor1.wav")));
	// e.netname = "silver key";
	Ent (e).set (&qfields::netname, game::Str (QSTR(53971, "silver key")));
	// return e;
	return e;
}

// vr_rules_test.qc:89
float VR_RN_TestArmor (int p, float type, float have, float xType, float xValue)
{
	const FnFrame frame (fnum::VR_RN_TestArmor, 8);
	// p.armortype = type;
	Ent (p).set (&qfields::armortype, type);
	// p.armorvalue = have;
	Ent (p).set (&qfields::armorvalue, have);
	// return VR_RN_ArmorTake(p, xType, xValue);
	return qc::VR_RN_ArmorTake(p, xType, xValue);
}

// vr_rules_test.qc:96
void VR_RN_TestRot ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RN_TestRot, 2);
	float cu, want, ternary, t0;
	int p, ternary_77503;
	// entity p = vr_rn_test_p;
	p = G->vr_rn_test_p.ofs ();
	// float cu = CU_Rules();
	cu = qc::CU_Rules();
	// float want = cu ? 247 : 244;
	if (cu != 0.0f)
	{
		ternary = 247.0f;
	}
	else
	{
		ternary = 244.0f;
	}
	want = ternary;
	// VR_Test_Check(p.health == want, sprintf("megahealth rot after 7.5 s: health %g (want %g: %s)", p.health, want,
	t0 = E(p)->health == want;
	// cu ? "one rot a player" : "one rot a megahealth"));
	if (cu != 0.0f)
	{
		ternary_77503 = QSTR(76580, "one rot a player");
	}
	else
	{
		ternary_77503 = QSTR(76581, "one rot a megahealth");
	}
	QBUILTIN(qb::sprintf, QSTR(76579, "megahealth rot after 7.5 s: health %g (want %g: %s)"), E(p)->health, want, ternary_77503);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// p.health = 100;
	Ent (p).set (&qfields::health, 100.0f);
	// p.vr_rn_rot = 0;
	Ent (p).set (&qfields::vr_rn_rot, 0.0f);
	// remove(vr_rn_test_m1);
	QBUILTIN(qb::remove, G->vr_rn_test_m1);
	// remove(vr_rn_test_m2);
	QBUILTIN(qb::remove, G->vr_rn_test_m2);
	// VR_ItemUtil_EntDelItem(p, IID_SUPERHEALTH);
	qc::VR_ItemUtil_EntDelItem(p, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
}

// vr_rules_test.qc:113
void VR_RN_Test (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RN_Test, 3);
	float cu, t, ternary_77503, ternary_77504, ternary_77505, ternary_77507, hadKey, keys, ternary_77512, ternary_77514, ternary_77515, ternary_77516, t0, t1;
	int ternary, a, k1, k2, m, c;
	// VR_Test_BeginFlags("rulesnum", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags(QSTR(76582, "rulesnum"), G->TRUE_);
	// float cu = CU_Rules();
	cu = qc::CU_Rules();
	// VR_Test_Print(sprintf("rulesnum: ruleset %g (%s)\n", VR_Ruleset(), cu ? "Copper's numbers" : "Quake's numbers"));
	F(OFS_RETURN) = qc::VR_Ruleset();
	t1 = F(OFS_RETURN);
	if (cu != 0.0f)
	{
		ternary = QSTR(76584, "Copper's numbers");
	}
	else
	{
		ternary = QSTR(76585, "Quake's numbers");
	}
	qc::VR_Test_Print(QI(QBUILTINF(qb::sprintf, QSTR(76583, "rulesnum: ruleset %g (%s)\n"), t1, ternary)));
	// t = VR_RN_TestArmor(p, VR_RN_ArmorType(1), 59, VR_RN_ArmorType(0), 100);
	F(OFS_RETURN) = qc::VR_RN_ArmorType(1.0f);
	t0 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_RN_ArmorType(0.0f);
	t = qc::VR_RN_TestArmor(p, t0, 59.0f, F(OFS_RETURN), 100.0f);
	// VR_Test_Check(t == (cu ? 100 : 0), sprintf("green over yellow 59: %g (Copper: taken under its 60; Quake: 0.6 x 59 > 30)", t));
	if (cu != 0.0f)
	{
		ternary_77503 = 100.0f;
	}
	else
	{
		ternary_77503 = 0.0f;
	}
	t0 = t == ternary_77503;
	QBUILTIN(qb::sprintf, QSTR(76586, "green over yellow 59: %g (Copper: taken under its 60; Quake:..."), t);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// t = VR_RN_TestArmor(p, VR_RN_ArmorType(1), 61, VR_RN_ArmorType(0), 100);
	F(OFS_RETURN) = qc::VR_RN_ArmorType(1.0f);
	t0 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_RN_ArmorType(0.0f);
	t = qc::VR_RN_TestArmor(p, t0, 61.0f, F(OFS_RETURN), 100.0f);
	// VR_Test_Check(t == 0, sprintf("green over yellow 61: %g (refused by both)", t));
	t0 = t == 0.0f;
	QBUILTIN(qb::sprintf, QSTR(76587, "green over yellow 61: %g (refused by both)"), t);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// t = VR_RN_TestArmor(p, VR_RN_ArmorType(0), 180, VR_RN_ArmorType(1), 150);
	F(OFS_RETURN) = qc::VR_RN_ArmorType(0.0f);
	t0 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_RN_ArmorType(1.0f);
	t = qc::VR_RN_TestArmor(p, t0, 180.0f, F(OFS_RETURN), 150.0f);
	// VR_Test_Check(t == (cu ? 165 : 150), sprintf("yellow over green 180: %g (Copper keeps half the excess: 165)", t));
	if (cu != 0.0f)
	{
		ternary_77504 = 165.0f;
	}
	else
	{
		ternary_77504 = 150.0f;
	}
	t0 = t == ternary_77504;
	QBUILTIN(qb::sprintf, QSTR(76588, "yellow over green 180: %g (Copper keeps half the excess: 165..."), t);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// t = VR_RN_TestArmor(p, VR_RN_ArmorType(0), 300, VR_RN_ArmorType(2), 200);
	F(OFS_RETURN) = qc::VR_RN_ArmorType(0.0f);
	t0 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_RN_ArmorType(2.0f);
	t = qc::VR_RN_TestArmor(p, t0, 300.0f, F(OFS_RETURN), 200.0f);
	// VR_Test_Check(t == (cu ? 225 : 200), sprintf("red over green 300: %g (Copper keeps a quarter: 225)", t));
	if (cu != 0.0f)
	{
		ternary_77505 = 225.0f;
	}
	else
	{
		ternary_77505 = 200.0f;
	}
	t0 = t == ternary_77505;
	QBUILTIN(qb::sprintf, QSTR(76589, "red over green 300: %g (Copper keeps a quarter: 225)"), t);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// p.armortype = p.armorvalue = 0;
	Ent (p).set (&qfields::armorvalue, 0.0f);
	Ent (p).set (&qfields::armortype, 0.0f);
	// entity a = VR_RN_TestItem(ITEM_NAME_ARMORINV);
	a = qc::VR_RN_TestItem(G->ITEM_NAME_ARMORINV_);
	// VR_RN_TestTouch(a, p, armor_touch);
	qc::VR_RN_TestTouch(a, p, G->armor_touch.num ());
	// VR_Test_Check(p.armorvalue == 200 && p.armortype == (cu ? 0.7 : 0.8),
	t0 = E(p)->armorvalue == 200.0f;
	if (QI(t0))
	{
		t1 = E(p)->armortype;
		if (cu != 0.0f)
		{
			ternary_77507 = 0.699999988f;
		}
		else
		{
			ternary_77507 = 0.800000012f;
		}
		t1 = t1 == ternary_77507;
	}
	t0 = t0 && t1;
	// sprintf("red armour touched: %g at %g (Copper's 0.7, Quake's 0.8)", p.armorvalue, p.armortype));
	QBUILTIN(qb::sprintf, QSTR(76590, "red armour touched: %g at %g (Copper's 0.7, Quake's 0.8)"), E(p)->armorvalue, E(p)->armortype);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// remove(a);
	QBUILTIN(qb::remove, a);
	// p.armortype = p.armorvalue = 0;
	Ent (p).set (&qfields::armorvalue, 0.0f);
	Ent (p).set (&qfields::armortype, 0.0f);
	// VR_ItemUtil_EntDelItem(p, IID_ARMOR3);
	qc::VR_ItemUtil_EntDelItem(p, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// float hadKey = VR_ItemUtil_EntHasItem(p, IID_KEY1);
	hadKey = qc::VR_ItemUtil_EntHasItem(p, G->AID_LAVA_NAILS_);
	// VR_ItemUtil_EntDelItem(p, IID_KEY1);
	qc::VR_ItemUtil_EntDelItem(p, G->AID_LAVA_NAILS_);
	// entity k1 = VR_RN_TestItem("item_key1"), k2 = VR_RN_TestItem("item_key1");
	k1 = qc::VR_RN_TestItem(QSTR(56869, "item_key1"));
	k2 = qc::VR_RN_TestItem(QSTR(56869, "item_key1"));
	// k1.vr_itemId = k2.vr_itemId = IID_KEY1;
	Ent (k2).set (&qfields::vr_itemId, G->AID_LAVA_NAILS_);
	Ent (k1).set (&qfields::vr_itemId, G->AID_LAVA_NAILS_);
	// VR_RN_TestTouch(k1, p, key_touch);
	qc::VR_RN_TestTouch(k1, p, G->key_touch.num ());
	// VR_RN_TestTouch(k2, p, key_touch);
	qc::VR_RN_TestTouch(k2, p, G->key_touch.num ());
	// float keys = VR_RN_KeyCount(p, IID_KEY1, VR_ItemUtil_EntHasItem(p, IID_KEY1));
	F(OFS_RETURN) = qc::VR_ItemUtil_EntHasItem(p, G->AID_LAVA_NAILS_);
	keys = qc::VR_RN_KeyCount(p, G->AID_LAVA_NAILS_, F(OFS_RETURN));
	// VR_Test_Check(keys == (cu ? 2 : 1), sprintf("two silver keys touched: %g carried", keys));
	if (cu != 0.0f)
	{
		ternary_77512 = 2.0f;
	}
	else
	{
		ternary_77512 = 1.0f;
	}
	t0 = keys == ternary_77512;
	QBUILTIN(qb::sprintf, QSTR(76591, "two silver keys touched: %g carried"), keys);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// remove(k1);
	QBUILTIN(qb::remove, k1);
	// remove(k2);
	QBUILTIN(qb::remove, k2);
	// p.worldtype = 0;
	Ent (p).set (&qfields::worldtype, 0.0f);
	// if(!hadKey) VR_ItemUtil_EntDelItem(p, IID_KEY1);
	if (!QI(hadKey))
	{
		qc::VR_ItemUtil_EntDelItem(p, G->AID_LAVA_NAILS_);
	}
	// entity m = spawn();
	m = QBUILTINI(qb::spawn);
	// m.classname = "monster_army";
	Ent (m).set (&qfields::classname, game::Str (QSTR(53651, "monster_army")));
	// m.health = 30;
	Ent (m).set (&qfields::health, 30.0f);
	// VR_RN_MonsterNumbers(m);
	qc::VR_RN_MonsterNumbers(m);
	// VR_Test_Check(m.health == (cu ? 35 : 30), sprintf("a grunt's health: %g", m.health));
	t0 = E(m)->health;
	if (cu != 0.0f)
	{
		ternary_77514 = 35.0f;
	}
	else
	{
		ternary_77514 = 30.0f;
	}
	t0 = t0 == ternary_77514;
	QBUILTIN(qb::sprintf, QSTR(76592, "a grunt's health: %g"), E(m)->health);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// m.classname = "monster_knight";
	Ent (m).set (&qfields::classname, game::Str (QSTR(53524, "monster_knight")));
	// m.health = 75;
	Ent (m).set (&qfields::health, 75.0f);
	// VR_RN_MonsterNumbers(m);
	qc::VR_RN_MonsterNumbers(m);
	// VR_Test_Check(m.health == (cu ? 72 : 75), sprintf("a knight's health: %g", m.health));
	t0 = E(m)->health;
	if (cu != 0.0f)
	{
		ternary_77515 = 72.0f;
	}
	else
	{
		ternary_77515 = 75.0f;
	}
	t0 = t0 == ternary_77515;
	QBUILTIN(qb::sprintf, QSTR(76593, "a knight's health: %g"), E(m)->health);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// m.health = 90;
	Ent (m).set (&qfields::health, 90.0f);
	// VR_RN_MonsterNumbers(m);
	qc::VR_RN_MonsterNumbers(m);
	// VR_Test_Check(m.health == 90, "a knight with health of its own keeps it");
	qc::VR_Test_Check(float(E(m)->health == 90.0f), QSTR(76594, "a knight with health of its own keeps it"));
	// remove(m);
	QBUILTIN(qb::remove, m);
	// VR_Test_Check(VR_RN_LaserDamage() == (cu ? 12 : 15), sprintf("the laser's damage: %g", VR_RN_LaserDamage()));
	F(OFS_RETURN) = qc::VR_RN_LaserDamage();
	t1 = F(OFS_RETURN);
	if (cu != 0.0f)
	{
		ternary_77516 = 12.0f;
	}
	else
	{
		ternary_77516 = 15.0f;
	}
	t0 = t1 == ternary_77516;
	F(OFS_RETURN) = qc::VR_RN_LaserDamage();
	QBUILTIN(qb::sprintf, QSTR(76595, "the laser's damage: %g"), F(OFS_RETURN));
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// p.health = 100;
	Ent (p).set (&qfields::health, 100.0f);
	// vr_rn_test_p = p;
	G->vr_rn_test_p = Ent (p);
	// vr_rn_test_m1 = VR_RN_TestItem("item_health");
	G->vr_rn_test_m1 = Ent (qc::VR_RN_TestItem(QSTR(54263, "item_health")));
	// vr_rn_test_m2 = VR_RN_TestItem("item_health");
	G->vr_rn_test_m2 = Ent (qc::VR_RN_TestItem(QSTR(54263, "item_health")));
	// vr_rn_test_m1.healtype = vr_rn_test_m2.healtype = 2;
	Ent (G->vr_rn_test_m2).set (&qfields::healtype, 2.0f);
	Ent (G->vr_rn_test_m1).set (&qfields::healtype, 2.0f);
	// vr_rn_test_m1.healamount = vr_rn_test_m2.healamount = 100;
	Ent (G->vr_rn_test_m2).set (&qfields::healamount, 100.0f);
	Ent (G->vr_rn_test_m1).set (&qfields::healamount, 100.0f);
	// VR_RN_TestTouch(vr_rn_test_m1, p, health_touch);
	qc::VR_RN_TestTouch(G->vr_rn_test_m1.ofs (), p, G->health_touch.num ());
	// VR_RN_TestTouch(vr_rn_test_m2, p, health_touch);
	qc::VR_RN_TestTouch(G->vr_rn_test_m2.ofs (), p, G->health_touch.num ());
	// VR_Test_Check(p.health == 250, sprintf("two megahealths from 100: %g (cap 250)", p.health));
	t0 = E(p)->health == 250.0f;
	QBUILTIN(qb::sprintf, QSTR(76596, "two megahealths from 100: %g (cap 250)"), E(p)->health);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// entity c = spawn();
	c = QBUILTINI(qb::spawn);
	// c.classname = "vr_rn_test";
	Ent (c).set (&qfields::classname, game::Str (QSTR(76597, "vr_rn_test")));
	// c.think = VR_RN_TestRot;
	Ent (c).set (&qfields::think, G->VR_RN_TestRot);
	// c.nextthink = time + 7.5;
	Ent (c).set (&qfields::nextthink, G->time + 7.5f);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Rules_PathCornerCase ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Rules_PathCornerCase (I(OFS_PARM0), I(OFS_PARM1));
}
void VR_Rules_PathCornerTest ()
{
	float *const qg = qcvm->globals;
	qc::VR_Rules_PathCornerTest (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_RN_TestTouch ()
{
	float *const qg = qcvm->globals;
	qc::VR_RN_TestTouch (I(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void VR_RN_TestItem ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_RN_TestItem (I(OFS_PARM0));
}
void VR_RN_TestArmor ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_RN_TestArmor (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
}
void VR_RN_TestRot ()
{
	float *const qg = qcvm->globals;
	qc::VR_RN_TestRot ();
	QCPP_DONEG();
}
void VR_RN_Test ()
{
	float *const qg = qcvm->globals;
	qc::VR_RN_Test (I(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
