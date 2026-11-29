// vr_rules_test.cpp -- the game code of QuakeC's vr_rules_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_funcs.h"
#include "game_globals.h"
#include "game_fields.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int targetname = 91;
constexpr int target = 90;
constexpr int wait = 511;
constexpr int delay = 512;
constexpr int flags = 76;
constexpr int health = 48;
constexpr int th_stand = 462;
constexpr int th_walk = 463;
constexpr int th_run = 464;
constexpr int th_die = 468;
constexpr int movetarget = 516;
constexpr int goalentity = 88;
constexpr int think = 44;
constexpr int noise = 101;
constexpr int netname = 74;
constexpr int armortype = 81;
constexpr int armorvalue = 82;
constexpr int vr_rn_rot = 1083;
constexpr int vr_itemId = 119;
constexpr int worldtype = 458;
constexpr int healtype = 1086;
constexpr int healamount = 1085;
constexpr int nextthink = 46;
} // namespace fld
namespace qb
{
constexpr int spawn = 13;
constexpr int sprintf = 65;
constexpr int remove = 14;
} // namespace qb
} // namespace

namespace qc
{

// vr_rules_test.qc:9
float VR_Rules_PathCornerCase (int name, int touchfn)
{
	QCPP_ENTERF(24754, 1);
	float ok;
	int t1 = I(88024); // (read before written on a path: the VM's slot)
	int a, b, m, os, oo, ternary, ternary_77508, t0;
	// entity a = spawn(), b = spawn(), m = spawn();
	a = QBUILTINI(qb::spawn);
	b = QBUILTINI(qb::spawn);
	m = QBUILTINI(qb::spawn);
	// a.classname = "path_corner";
	QSETI(a, fld::classname, 839978, QSTR(55363, "path_corner"));
	// a.targetname = "vr_rules_pc_a";
	QSETI(a, fld::targetname, 839980, QSTR(76566, "vr_rules_pc_a"));
	// a.target = "vr_rules_pc_b";
	QSETI(a, fld::target, 839982, QSTR(76567, "vr_rules_pc_b"));
	// a.wait = 1;
	QSETF(a, fld::wait, 839984, 1.0f);
	// a.delay = 1;
	QSETF(a, fld::delay, 839986, 1.0f);
	// b.classname = "path_corner";
	QSETI(b, fld::classname, 839988, QSTR(55363, "path_corner"));
	// b.targetname = "vr_rules_pc_b";
	QSETI(b, fld::targetname, 839990, QSTR(76567, "vr_rules_pc_b"));
	// m.classname = "monster_wizard";
	QSETI(m, fld::classname, 839992, QSTR(53633, "monster_wizard"));
	// m.flags = FL_MONSTER | FL_FLY;
	QSETF(m, fld::flags, 839994, 33.0f);
	// m.health = 80;
	QSETF(m, fld::health, 839996, 80.0f);
	// m.th_stand = wiz_stand1;
	QSETI(m, fld::th_stand, 839998, G->wiz_stand1);
	// m.th_walk = wiz_walk1;
	QSETI(m, fld::th_walk, 840000, G->wiz_walk1);
	// m.th_run = wiz_run1;
	QSETI(m, fld::th_run, 840002, G->wiz_run1);
	// m.th_die = wiz_die;
	QSETI(m, fld::th_die, 840004, G->wiz_die);
	// m.goalentity = m.movetarget = a;
	QSETI(m, fld::movetarget, 840006, a);
	QSETI(m, fld::goalentity, 840008, a);
	// m.think = SUB_Null;
	QSETI(m, fld::think, 840010, G->SUB_Null);
	// entity os = self, oo = other;
	os = G->self;
	oo = G->other;
	// self = a;
	G->self = a;
	// other = m;
	G->other = m;
	// touchfn();
	QCALLD(touchfn);
	// self = os;
	G->self = os;
	// other = oo;
	G->other = oo;
	// float ok = m.think && m.goalentity == b && m.movetarget == b;
	t0 = E(m)->think;
	if (t0)
	{
		t1 = QI(E(m)->goalentity == b);
	}
	t0 = QI(QF(t0) && QF(t1));
	if (t0)
	{
		t1 = QI(E(m)->movetarget == b);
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
	if (E(m)->goalentity == b)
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
	return QRET(ok);
}

// vr_rules_test.qc:44
void VR_Rules_PathCornerTest (int)
{
	QCPP_ENTERF(24755, 3);
	int g_;
	// VR_Test_BeginFlags("rulespc", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags(QSTR(76573, "rulespc"), G->TRUE_);
	// VR_Rules_PathCornerCase("AD", ad_path_corner_touch);
	qc::VR_Rules_PathCornerCase(QSTR(76574, "AD"), G->ad_path_corner_touch);
	// VR_Rules_PathCornerCase("Copper", cu_path_corner_touch);
	qc::VR_Rules_PathCornerCase(QSTR(76575, "Copper"), G->cu_path_corner_touch);
	// entity g = spawn();
	g_ = QBUILTINI(qb::spawn);
	// g.classname = "vr_rules_test_monster";
	QSETI(g_, fld::classname, 840065, QSTR(76576, "vr_rules_test_monster"));
	// g.th_stand = g.th_walk = g.th_run = SUB_Null;
	QSETI(g_, fld::th_run, 840067, G->SUB_Null);
	QSETI(g_, fld::th_walk, 840069, G->SUB_Null);
	QSETI(g_, fld::th_stand, 840071, G->SUB_Null);
	// VR_Test_Check(!VR_Rules_MonsterThCheck(g), "the guard names a NULL th_die (its QC error line above: expected)");
	qc::VR_Test_Check(float(!qc::VR_Rules_MonsterThCheck(g_)), QSTR(76577, "the guard names a NULL th_die (its QC error line above: expe..."));
	// g.th_die = SUB_Null;
	QSETI(g_, fld::th_die, 840078, G->SUB_Null);
	// VR_Test_Check(VR_Rules_MonsterThCheck(g), "the guard is quiet with all four set");
	qc::VR_Test_Check(qc::VR_Rules_MonsterThCheck(g_), QSTR(76578, "the guard is quiet with all four set"));
	// remove(g);
	QBUILTIN(qb::remove, g_);
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// };
	QCPP_LEAVE(); return;
}

// vr_rules_test.qc:69
void VR_RN_TestTouch (int item, int p, int fn)
{
	QCPP_ENTERF(24756, 5);
	int os, oo;
	// entity os = self, oo = other;
	os = G->self;
	oo = G->other;
	// self = item;
	G->self = item;
	// other = p;
	G->other = p;
	// fn();
	QCALLD(fn);
	// self = os;
	G->self = os;
	// other = oo;
	G->other = oo;
	// };
	QCPP_LEAVE(); return;
}

// vr_rules_test.qc:80
int VR_RN_TestItem (int cls_)
{
	QCPP_ENTERF(24757, 1);
	int e;
	// entity e = spawn();
	e = QBUILTINI(qb::spawn);
	// e.classname = cls;
	QSETI(e, fld::classname, 840099, cls_);
	// e.noise = "items/armor1.wav";
	QSETI(e, fld::noise, 840101, QSTR(53900, "items/armor1.wav"));
	// e.netname = "silver key";
	QSETI(e, fld::netname, 840103, QSTR(53971, "silver key"));
	// return e;
	return QRET(e);
}

// vr_rules_test.qc:89
float VR_RN_TestArmor (int p, float type, float have, float xType, float xValue)
{
	QCPP_ENTERF(24758, 8);
	// p.armortype = type;
	QSETF(p, fld::armortype, 840106, type);
	// p.armorvalue = have;
	QSETF(p, fld::armorvalue, 840108, have);
	// return VR_RN_ArmorTake(p, xType, xValue);
	return QRET(qc::VR_RN_ArmorTake(p, xType, xValue));
}

// vr_rules_test.qc:96
void VR_RN_TestRot ()
{
	QCPP_ENTERF(24759, 2);
	float cu, want, ternary, t0;
	int p, ternary_77503;
	// entity p = vr_rn_test_p;
	p = G->vr_rn_test_p;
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
	QSETF(p, fld::health, 840139, 100.0f);
	// p.vr_rn_rot = 0;
	QSETF(p, fld::vr_rn_rot, 840141, 0.0f);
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
	QCPP_LEAVE(); return;
}

// vr_rules_test.qc:113
void VR_RN_Test (int p)
{
	QCPP_ENTERF(24760, 3);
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
	QSETF(p, fld::armorvalue, 840263, 0.0f);
	QSETF(p, fld::armortype, 840265, 0.0f);
	// entity a = VR_RN_TestItem(ITEM_NAME_ARMORINV);
	a = qc::VR_RN_TestItem(G->ITEM_NAME_ARMORINV_);
	// VR_RN_TestTouch(a, p, armor_touch);
	qc::VR_RN_TestTouch(a, p, G->armor_touch);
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
	QSETF(p, fld::armorvalue, 840294, 0.0f);
	QSETF(p, fld::armortype, 840296, 0.0f);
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
	QSETF(k2, fld::vr_itemId, 840314, G->AID_LAVA_NAILS_);
	QSETF(k1, fld::vr_itemId, 840316, G->AID_LAVA_NAILS_);
	// VR_RN_TestTouch(k1, p, key_touch);
	qc::VR_RN_TestTouch(k1, p, G->key_touch);
	// VR_RN_TestTouch(k2, p, key_touch);
	qc::VR_RN_TestTouch(k2, p, G->key_touch);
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
	QSETF(p, fld::worldtype, 840350, 0.0f);
	// if(!hadKey) VR_ItemUtil_EntDelItem(p, IID_KEY1);
	if (!QI(hadKey))
	{
		qc::VR_ItemUtil_EntDelItem(p, G->AID_LAVA_NAILS_);
	}
	// entity m = spawn();
	m = QBUILTINI(qb::spawn);
	// m.classname = "monster_army";
	QSETI(m, fld::classname, 840358, QSTR(53651, "monster_army"));
	// m.health = 30;
	QSETF(m, fld::health, 840360, 30.0f);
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
	QSETI(m, fld::classname, 840377, QSTR(53524, "monster_knight"));
	// m.health = 75;
	QSETF(m, fld::health, 840379, 75.0f);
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
	QSETF(m, fld::health, 840396, 90.0f);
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
	QSETF(p, fld::health, 840421, 100.0f);
	// vr_rn_test_p = p;
	G->vr_rn_test_p = p;
	// vr_rn_test_m1 = VR_RN_TestItem("item_health");
	G->vr_rn_test_m1 = qc::VR_RN_TestItem(QSTR(54263, "item_health"));
	// vr_rn_test_m2 = VR_RN_TestItem("item_health");
	G->vr_rn_test_m2 = qc::VR_RN_TestItem(QSTR(54263, "item_health"));
	// vr_rn_test_m1.healtype = vr_rn_test_m2.healtype = 2;
	QSETF(G->vr_rn_test_m2, fld::healtype, 840430, 2.0f);
	QSETF(G->vr_rn_test_m1, fld::healtype, 840432, 2.0f);
	// vr_rn_test_m1.healamount = vr_rn_test_m2.healamount = 100;
	QSETF(G->vr_rn_test_m2, fld::healamount, 840434, 100.0f);
	QSETF(G->vr_rn_test_m1, fld::healamount, 840436, 100.0f);
	// VR_RN_TestTouch(vr_rn_test_m1, p, health_touch);
	qc::VR_RN_TestTouch(G->vr_rn_test_m1, p, G->health_touch);
	// VR_RN_TestTouch(vr_rn_test_m2, p, health_touch);
	qc::VR_RN_TestTouch(G->vr_rn_test_m2, p, G->health_touch);
	// VR_Test_Check(p.health == 250, sprintf("two megahealths from 100: %g (cap 250)", p.health));
	t0 = E(p)->health == 250.0f;
	QBUILTIN(qb::sprintf, QSTR(76596, "two megahealths from 100: %g (cap 250)"), E(p)->health);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// entity c = spawn();
	c = QBUILTINI(qb::spawn);
	// c.classname = "vr_rn_test";
	QSETI(c, fld::classname, 840456, QSTR(76597, "vr_rn_test"));
	// c.think = VR_RN_TestRot;
	QSETI(c, fld::think, 840458, G->VR_RN_TestRot);
	// c.nextthink = time + 7.5;
	QSETF(c, fld::nextthink, 840461, G->time + 7.5f);
	// };
	QCPP_LEAVE(); return;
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
