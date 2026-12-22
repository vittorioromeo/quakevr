// vr_rules_test.cpp -- the game code of QuakeC's vr_rules_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/ad_mon_boil.h"
#include "decls/base.h"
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
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_grunt_s_health_g {76592}; // "a grunt's health: %g"
constexpr game::StrImm a_knight_s_health_g {76593}; // "a knight's health: %g"
constexpr game::StrImm a_knight_with_health_of_its {76594}; // "a knight with health of its own keeps it"
constexpr game::StrImm ad {76574}; // "AD"
constexpr game::StrImm copper {76575}; // "Copper"
constexpr game::StrImm copper_s_numbers {76584}; // "Copper's numbers"
constexpr game::StrImm green_over_yellow_59_g_copper {76586}; // "green over yellow 59: %g (Copper: taken under its 60; Qua..."
constexpr game::StrImm green_over_yellow_61_g_refused {76587}; // "green over yellow 61: %g (refused by both)"
constexpr game::StrImm item_health {54263}; // "item_health"
constexpr game::StrImm item_key1 {56869}; // "item_key1"
constexpr game::StrImm items_armor1_wav {53900}; // "items/armor1.wav"
constexpr game::StrImm megahealth_rot_after_7_5_s {76579}; // "megahealth rot after 7.5 s: health %g (want %g: %s)"
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm monster_knight {53524}; // "monster_knight"
constexpr game::StrImm monster_wizard {53633}; // "monster_wizard"
constexpr game::StrImm not_the_next_corner {76572}; // "not the next corner"
constexpr game::StrImm null {76570}; // "NULL"
constexpr game::StrImm one_rot_a_megahealth {76581}; // "one rot a megahealth"
constexpr game::StrImm one_rot_a_player {76580}; // "one rot a player"
constexpr game::StrImm path_corner {55363}; // "path_corner"
constexpr game::StrImm quake_s_numbers {76585}; // "Quake's numbers"
constexpr game::StrImm red_armour_touched_g_at_g {76590}; // "red armour touched: %g at %g (Copper's 0.7, Quake's 0.8)"
constexpr game::StrImm red_over_green_300_g_copper {76589}; // "red over green 300: %g (Copper keeps a quarter: 225)"
constexpr game::StrImm rulesnum {76582}; // "rulesnum"
constexpr game::StrImm rulesnum_ruleset_g_s_nl {76583}; // "rulesnum: ruleset %g (%s)\n"
constexpr game::StrImm rulespc {76573}; // "rulespc"
constexpr game::StrImm s_s_path_corner_think_s {76568}; // "%s's path_corner: think %s, goal %s"
constexpr game::StrImm set {76569}; // "set"
constexpr game::StrImm silver_key {53971}; // "silver key"
constexpr game::StrImm the_guard_is_quiet_with_all {76578}; // "the guard is quiet with all four set"
constexpr game::StrImm the_guard_names_a_null_th {76577}; // "the guard names a NULL th_die (its QC error line above: e..."
constexpr game::StrImm the_laser_s_damage_g {76595}; // "the laser's damage: %g"
constexpr game::StrImm the_next_corner {76571}; // "the next corner"
constexpr game::StrImm two_megahealths_from_100_g_cap {76596}; // "two megahealths from 100: %g (cap 250)"
constexpr game::StrImm two_silver_keys_touched_g_carried {76591}; // "two silver keys touched: %g carried"
constexpr game::StrImm vr_rn_test {76597}; // "vr_rn_test"
constexpr game::StrImm vr_rules_pc_a {76566}; // "vr_rules_pc_a"
constexpr game::StrImm vr_rules_pc_b {76567}; // "vr_rules_pc_b"
constexpr game::StrImm vr_rules_test_monster {76576}; // "vr_rules_test_monster"
constexpr game::StrImm yellow_over_green_180_g_copper {76588}; // "yellow over green 180: %g (Copper keeps half the excess: ..."
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
using game::Str;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_rules_test.qc:9
float VR_Rules_PathCornerCase (game::Str name, game::Fn touchfn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Rules_PathCornerCase);
	float ok;
	int t1 = I (88024); // (read before written on a path: the VM's slot)
	int a, b, m, os, oo, ternary, ternary_77508, t0;
	// entity a = spawn(), b = spawn(), m = spawn();
	a = bi::spawn ().ofs ();
	b = bi::spawn ().ofs ();
	m = bi::spawn ().ofs ();
	// a.classname = "path_corner";
	Ent (a).set (&qfields::classname, qstr::path_corner);
	// a.targetname = "vr_rules_pc_a";
	Ent (a).set (&qfields::targetname, qstr::vr_rules_pc_a);
	// a.target = "vr_rules_pc_b";
	Ent (a).set (&qfields::target, qstr::vr_rules_pc_b);
	// a.wait = 1;
	Ent (a).set (&qfields::wait, 1.0f);
	// a.delay = 1;
	Ent (a).set (&qfields::delay, 1.0f);
	// b.classname = "path_corner";
	Ent (b).set (&qfields::classname, qstr::path_corner);
	// b.targetname = "vr_rules_pc_b";
	Ent (b).set (&qfields::targetname, qstr::vr_rules_pc_b);
	// m.classname = "monster_wizard";
	Ent (m).set (&qfields::classname, qstr::monster_wizard);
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
	QCALLD (touchfn);
	// self = os;
	G->self = Ent (os);
	// other = oo;
	G->other = Ent (oo);
	// float ok = m.think && m.goalentity == b && m.movetarget == b;
	t0 = E (m)->think.num ();
	if (t0)
	{
		t1 = QI (E (m)->goalentity.ofs () == b);
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		t1 = QI (E (m)->movetarget.ofs () == b);
	}
	ok = QF (t0) && QF (t1);
	// VR_Test_Check(ok, sprintf("%s's path_corner: think %s, goal %s", name, m.think ? "set" : "NULL",
	if (E (m)->think)
	{
		ternary = qstr::set.id ();
	}
	else
	{
		ternary = qstr::null.id ();
		// m.goalentity == b ? "the next corner" : "not the next corner"));
	}
	if (E (m)->goalentity.ofs () == b)
	{
		ternary_77508 = qstr::the_next_corner.id ();
	}
	else
	{
		ternary_77508 = qstr::not_the_next_corner.id ();
	}
	bi::sprintf (qstr::s_s_path_corner_think_s, name, ternary, ternary_77508);
	qc::VR_Test_Check (ok, game::Str (QI (F (OFS_RETURN))));
	// remove(a);
	bi::remove (Ent (a));
	// remove(b);
	bi::remove (Ent (b));
	// remove(m);
	bi::remove (Ent (m));
	// return ok;
	return ok;
}

// vr_rules_test.qc:44
void VR_Rules_PathCornerTest (Ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Rules_PathCornerTest);
	int g_;
	// VR_Test_BeginFlags("rulespc", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::rulespc, G->TRUE_);
	// VR_Rules_PathCornerCase("AD", ad_path_corner_touch);
	qc::VR_Rules_PathCornerCase (qstr::ad, G->ad_path_corner_touch);
	// VR_Rules_PathCornerCase("Copper", cu_path_corner_touch);
	qc::VR_Rules_PathCornerCase (qstr::copper, G->cu_path_corner_touch);
	// entity g = spawn();
	g_ = bi::spawn ().ofs ();
	// g.classname = "vr_rules_test_monster";
	Ent (g_).set (&qfields::classname, qstr::vr_rules_test_monster);
	// g.th_stand = g.th_walk = g.th_run = SUB_Null;
	Ent (g_).set (&qfields::th_run, G->SUB_Null);
	Ent (g_).set (&qfields::th_walk, G->SUB_Null);
	Ent (g_).set (&qfields::th_stand, G->SUB_Null);
	// VR_Test_Check(!VR_Rules_MonsterThCheck(g), "the guard names a NULL th_die (its QC error line above: expected)");
	qc::VR_Test_Check (float (!qc::VR_Rules_MonsterThCheck (Ent (g_))), qstr::the_guard_names_a_null_th);
	// g.th_die = SUB_Null;
	Ent (g_).set (&qfields::th_die, G->SUB_Null);
	// VR_Test_Check(VR_Rules_MonsterThCheck(g), "the guard is quiet with all four set");
	qc::VR_Test_Check (qc::VR_Rules_MonsterThCheck (Ent (g_)), qstr::the_guard_is_quiet_with_all);
	// remove(g);
	bi::remove (Ent (g_));
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// };
}

// vr_rules_test.qc:69
void VR_RN_TestTouch (Ent item, Ent p, game::Fn fn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RN_TestTouch);
	int os, oo;
	// entity os = self, oo = other;
	os = G->self.ofs ();
	oo = G->other.ofs ();
	// self = item;
	G->self = item;
	// other = p;
	G->other = p;
	// fn();
	QCALLD (fn);
	// self = os;
	G->self = Ent (os);
	// other = oo;
	G->other = Ent (oo);
	// };
}

// vr_rules_test.qc:80
Ent VR_RN_TestItem (game::Str cls_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RN_TestItem);
	int e;
	// entity e = spawn();
	e = bi::spawn ().ofs ();
	// e.classname = cls;
	Ent (e).set (&qfields::classname, cls_);
	// e.noise = "items/armor1.wav";
	Ent (e).set (&qfields::noise, qstr::items_armor1_wav);
	// e.netname = "silver key";
	Ent (e).set (&qfields::netname, qstr::silver_key);
	// return e;
	return Ent (e);
}

// vr_rules_test.qc:89
float VR_RN_TestArmor (Ent p, float type, float have, float xType, float xValue)
{
	const FnFrame frame (fnum::VR_RN_TestArmor);
	// p.armortype = type;
	p.set (&qfields::armortype, type);
	// p.armorvalue = have;
	p.set (&qfields::armorvalue, have);
	// return VR_RN_ArmorTake(p, xType, xValue);
	return qc::VR_RN_ArmorTake (p, xType, xValue);
}

// vr_rules_test.qc:96
void VR_RN_TestRot (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RN_TestRot);
	float cu, want, ternary, t0;
	int p, ternary_77503;
	// entity p = vr_rn_test_p;
	p = G->vr_rn_test_p.ofs ();
	// float cu = CU_Rules();
	cu = qc::CU_Rules ();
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
	t0 = E (p)->health == want;
	// cu ? "one rot a player" : "one rot a megahealth"));
	if (cu != 0.0f)
	{
		ternary_77503 = qstr::one_rot_a_player.id ();
	}
	else
	{
		ternary_77503 = qstr::one_rot_a_megahealth.id ();
	}
	bi::sprintf (qstr::megahealth_rot_after_7_5_s, E (p)->health, want, ternary_77503);
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	// p.health = 100;
	Ent (p).set (&qfields::health, 100.0f);
	// p.vr_rn_rot = 0;
	Ent (p).set (&qfields::vr_rn_rot, 0.0f);
	// remove(vr_rn_test_m1);
	bi::remove (G->vr_rn_test_m1);
	// remove(vr_rn_test_m2);
	bi::remove (G->vr_rn_test_m2);
	// VR_ItemUtil_EntDelItem(p, IID_SUPERHEALTH);
	qc::VR_ItemUtil_EntDelItem (Ent (p), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// remove(self);
	bi::remove (self);
	// };
}

// vr_rules_test.qc:113
void VR_RN_Test (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RN_Test);
	float cu, t, ternary_77503, ternary_77504, ternary_77505, ternary_77507, hadKey, keys, ternary_77512, ternary_77514,
	    ternary_77515, ternary_77516, t0, t1;
	int ternary, a, k1, k2, m, c;
	// VR_Test_BeginFlags("rulesnum", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::rulesnum, G->TRUE_);
	// float cu = CU_Rules();
	cu = qc::CU_Rules ();
	// VR_Test_Print(sprintf("rulesnum: ruleset %g (%s)\n", VR_Ruleset(), cu ? "Copper's numbers" : "Quake's numbers"));
	t1 = qc::VR_Ruleset ();
	if (cu != 0.0f)
	{
		ternary = qstr::copper_s_numbers.id ();
	}
	else
	{
		ternary = qstr::quake_s_numbers.id ();
	}
	qc::VR_Test_Print (game::Str (QI (bi::sprintf (qstr::rulesnum_ruleset_g_s_nl, t1, ternary).bits ())));
	// t = VR_RN_TestArmor(p, VR_RN_ArmorType(1), 59, VR_RN_ArmorType(0), 100);
	t0 = qc::VR_RN_ArmorType (1.0f);
	F (OFS_RETURN) = qc::VR_RN_ArmorType (0.0f);
	t = qc::VR_RN_TestArmor (p, t0, 59.0f, F (OFS_RETURN), 100.0f);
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
	bi::sprintf (qstr::green_over_yellow_59_g_copper, t);
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	// t = VR_RN_TestArmor(p, VR_RN_ArmorType(1), 61, VR_RN_ArmorType(0), 100);
	t0 = qc::VR_RN_ArmorType (1.0f);
	F (OFS_RETURN) = qc::VR_RN_ArmorType (0.0f);
	t = qc::VR_RN_TestArmor (p, t0, 61.0f, F (OFS_RETURN), 100.0f);
	// VR_Test_Check(t == 0, sprintf("green over yellow 61: %g (refused by both)", t));
	t0 = t == 0.0f;
	bi::sprintf (qstr::green_over_yellow_61_g_refused, t);
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	// t = VR_RN_TestArmor(p, VR_RN_ArmorType(0), 180, VR_RN_ArmorType(1), 150);
	t0 = qc::VR_RN_ArmorType (0.0f);
	F (OFS_RETURN) = qc::VR_RN_ArmorType (1.0f);
	t = qc::VR_RN_TestArmor (p, t0, 180.0f, F (OFS_RETURN), 150.0f);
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
	bi::sprintf (qstr::yellow_over_green_180_g_copper, t);
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	// t = VR_RN_TestArmor(p, VR_RN_ArmorType(0), 300, VR_RN_ArmorType(2), 200);
	t0 = qc::VR_RN_ArmorType (0.0f);
	F (OFS_RETURN) = qc::VR_RN_ArmorType (2.0f);
	t = qc::VR_RN_TestArmor (p, t0, 300.0f, F (OFS_RETURN), 200.0f);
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
	bi::sprintf (qstr::red_over_green_300_g_copper, t);
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	// p.armortype = p.armorvalue = 0;
	p.set (&qfields::armorvalue, 0.0f);
	p.set (&qfields::armortype, 0.0f);
	// entity a = VR_RN_TestItem(ITEM_NAME_ARMORINV);
	a = qc::VR_RN_TestItem (game::Str (G->ITEM_NAME_ARMORINV_)).ofs ();
	// VR_RN_TestTouch(a, p, armor_touch);
	qc::VR_RN_TestTouch (Ent (a), p, G->armor_touch);
	// VR_Test_Check(p.armorvalue == 200 && p.armortype == (cu ? 0.7 : 0.8),
	t0 = E (p)->armorvalue == 200.0f;
	if (QI (t0))
	{
		t1 = E (p)->armortype;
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
	bi::sprintf (qstr::red_armour_touched_g_at_g, E (p)->armorvalue, E (p)->armortype);
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	// remove(a);
	bi::remove (Ent (a));
	// p.armortype = p.armorvalue = 0;
	p.set (&qfields::armorvalue, 0.0f);
	p.set (&qfields::armortype, 0.0f);
	// VR_ItemUtil_EntDelItem(p, IID_ARMOR3);
	qc::VR_ItemUtil_EntDelItem (p, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// float hadKey = VR_ItemUtil_EntHasItem(p, IID_KEY1);
	hadKey = qc::VR_ItemUtil_EntHasItem (p, G->AID_LAVA_NAILS_);
	// VR_ItemUtil_EntDelItem(p, IID_KEY1);
	qc::VR_ItemUtil_EntDelItem (p, G->AID_LAVA_NAILS_);
	// entity k1 = VR_RN_TestItem("item_key1"), k2 = VR_RN_TestItem("item_key1");
	k1 = qc::VR_RN_TestItem (qstr::item_key1).ofs ();
	k2 = qc::VR_RN_TestItem (qstr::item_key1).ofs ();
	// k1.vr_itemId = k2.vr_itemId = IID_KEY1;
	Ent (k2).set (&qfields::vr_itemId, G->AID_LAVA_NAILS_);
	Ent (k1).set (&qfields::vr_itemId, G->AID_LAVA_NAILS_);
	// VR_RN_TestTouch(k1, p, key_touch);
	qc::VR_RN_TestTouch (Ent (k1), p, G->key_touch);
	// VR_RN_TestTouch(k2, p, key_touch);
	qc::VR_RN_TestTouch (Ent (k2), p, G->key_touch);
	// float keys = VR_RN_KeyCount(p, IID_KEY1, VR_ItemUtil_EntHasItem(p, IID_KEY1));
	F (OFS_RETURN) = qc::VR_ItemUtil_EntHasItem (p, G->AID_LAVA_NAILS_);
	keys = qc::VR_RN_KeyCount (p, G->AID_LAVA_NAILS_, F (OFS_RETURN));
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
	bi::sprintf (qstr::two_silver_keys_touched_g_carried, keys);
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	// remove(k1);
	bi::remove (Ent (k1));
	// remove(k2);
	bi::remove (Ent (k2));
	// p.worldtype = 0;
	p.set (&qfields::worldtype, 0.0f);
	// if(!hadKey) VR_ItemUtil_EntDelItem(p, IID_KEY1);
	if (!QI (hadKey))
	{
		qc::VR_ItemUtil_EntDelItem (p, G->AID_LAVA_NAILS_);
	}
	// entity m = spawn();
	m = bi::spawn ().ofs ();
	// m.classname = "monster_army";
	Ent (m).set (&qfields::classname, qstr::monster_army);
	// m.health = 30;
	Ent (m).set (&qfields::health, 30.0f);
	// VR_RN_MonsterNumbers(m);
	qc::VR_RN_MonsterNumbers (Ent (m));
	// VR_Test_Check(m.health == (cu ? 35 : 30), sprintf("a grunt's health: %g", m.health));
	t0 = E (m)->health;
	if (cu != 0.0f)
	{
		ternary_77514 = 35.0f;
	}
	else
	{
		ternary_77514 = 30.0f;
	}
	t0 = t0 == ternary_77514;
	bi::sprintf (qstr::a_grunt_s_health_g, E (m)->health);
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	// m.classname = "monster_knight";
	Ent (m).set (&qfields::classname, qstr::monster_knight);
	// m.health = 75;
	Ent (m).set (&qfields::health, 75.0f);
	// VR_RN_MonsterNumbers(m);
	qc::VR_RN_MonsterNumbers (Ent (m));
	// VR_Test_Check(m.health == (cu ? 72 : 75), sprintf("a knight's health: %g", m.health));
	t0 = E (m)->health;
	if (cu != 0.0f)
	{
		ternary_77515 = 72.0f;
	}
	else
	{
		ternary_77515 = 75.0f;
	}
	t0 = t0 == ternary_77515;
	bi::sprintf (qstr::a_knight_s_health_g, E (m)->health);
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	// m.health = 90;
	Ent (m).set (&qfields::health, 90.0f);
	// VR_RN_MonsterNumbers(m);
	qc::VR_RN_MonsterNumbers (Ent (m));
	// VR_Test_Check(m.health == 90, "a knight with health of its own keeps it");
	qc::VR_Test_Check (float (E (m)->health == 90.0f), qstr::a_knight_with_health_of_its);
	// remove(m);
	bi::remove (Ent (m));
	// VR_Test_Check(VR_RN_LaserDamage() == (cu ? 12 : 15), sprintf("the laser's damage: %g", VR_RN_LaserDamage()));
	t1 = qc::VR_RN_LaserDamage ();
	if (cu != 0.0f)
	{
		ternary_77516 = 12.0f;
	}
	else
	{
		ternary_77516 = 15.0f;
	}
	t0 = t1 == ternary_77516;
	F (OFS_RETURN) = qc::VR_RN_LaserDamage ();
	bi::sprintf (qstr::the_laser_s_damage_g, F (OFS_RETURN));
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	// p.health = 100;
	p.set (&qfields::health, 100.0f);
	// vr_rn_test_p = p;
	G->vr_rn_test_p = p;
	// vr_rn_test_m1 = VR_RN_TestItem("item_health");
	G->vr_rn_test_m1 = qc::VR_RN_TestItem (qstr::item_health);
	// vr_rn_test_m2 = VR_RN_TestItem("item_health");
	G->vr_rn_test_m2 = qc::VR_RN_TestItem (qstr::item_health);
	// vr_rn_test_m1.healtype = vr_rn_test_m2.healtype = 2;
	G->vr_rn_test_m2.set (&qfields::healtype, 2.0f);
	G->vr_rn_test_m1.set (&qfields::healtype, 2.0f);
	// vr_rn_test_m1.healamount = vr_rn_test_m2.healamount = 100;
	G->vr_rn_test_m2.set (&qfields::healamount, 100.0f);
	G->vr_rn_test_m1.set (&qfields::healamount, 100.0f);
	// VR_RN_TestTouch(vr_rn_test_m1, p, health_touch);
	qc::VR_RN_TestTouch (G->vr_rn_test_m1, p, G->health_touch);
	// VR_RN_TestTouch(vr_rn_test_m2, p, health_touch);
	qc::VR_RN_TestTouch (G->vr_rn_test_m2, p, G->health_touch);
	// VR_Test_Check(p.health == 250, sprintf("two megahealths from 100: %g (cap 250)", p.health));
	t0 = E (p)->health == 250.0f;
	bi::sprintf (qstr::two_megahealths_from_100_g_cap, E (p)->health);
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	// entity c = spawn();
	c = bi::spawn ().ofs ();
	// c.classname = "vr_rn_test";
	Ent (c).set (&qfields::classname, qstr::vr_rn_test);
	// c.think = VR_RN_TestRot;
	Ent (c).set (&qfields::think, G->VR_RN_TestRot);
	// c.nextthink = time + 7.5;
	Ent (c).set (&qfields::nextthink, G->time + 7.5f);
	// };
}

// vr_ad_test 239: an AD boil bursts between id1's explosive box and two that stand beyond the box's own blast, one made
// before the box and one after it (findradius's order). The box blows up at once and looks for its own victims meanwhile.
void VR_Boil_ChainTest (int player)
{
	QCPP_VM ();
	constexpr float solidBox = 2.0f, damageAim = 2.0f, victimHealth = 1000.0f;
	const glm::vec3 at = Ent (player)->origin + glm::vec3 (0.0f, 0.0f, 48.0f);
	const auto make = [&at] (const char* name, glm::vec3 offset, float health)
	{
		const Ent e = bi::spawn ();
		e.set (&qfields::classname, Str::engine (name));
		e.set (&qfields::solid, solidBox);
		e.set (&qfields::takedamage, damageAim);
		e.set (&qfields::health, health);
		bi::setsize (e, glm::vec3 (-8.0f), glm::vec3 (8.0f));
		bi::setorigin (e, at + offset);
		return e;
	};
	VR_Test_Begin (Str::engine ("boilchain"));
	const Ent before = make ("boil_victim", glm::vec3 (140.0f, 60.0f, 0.0f), victimHealth);
	const Ent box = make ("explo_box", glm::vec3 (-150.0f, 0.0f, 0.0f), 1.0f);
	box.set (&qfields::th_die, G->barrel_explode);
	const Ent after = make ("boil_victim", glm::vec3 (140.0f, -60.0f, 0.0f), victimHealth);
	const Ent boil = make ("boil", glm::vec3 (0.0f), 1.0f);
	boil.set (&qfields::takedamage, 0.0f); // (a stand-in, without the real one's death: the box may not kill it)
	boil.set (&qfields::ad_death_dmg, 160.0f);
	boil.set (&qfields::enemy, Ent (player));
	{
		const SelfScope selfScope (boil);
		ad_boil_explode ();
	}
	VR_Test_Check (float (box->takedamage == 0.0f), Str::engine ("the box blew up"));
	VR_Test_Check (float (before->health < victimHealth), Str::engine ("the one made before the box was hurt"));
	VR_Test_Check (float (after->health < victimHealth), Str::engine ("the one made after the box was hurt"));
	bi::remove (before);
	bi::remove (after);
	VR_Test_Verdict ();
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Rules_PathCornerCase ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Rules_PathCornerCase (game::Str (I (OFS_PARM0)), game::Fn (I (OFS_PARM1)));
}
void VR_Rules_PathCornerTest ()
{
	float* const qg = qcvm->globals;
	qc::VR_Rules_PathCornerTest (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_RN_TestTouch ()
{
	float* const qg = qcvm->globals;
	qc::VR_RN_TestTouch (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), game::Fn (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_RN_TestItem ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_RN_TestItem (game::Str (I (OFS_PARM0))).ofs ();
}
void VR_RN_TestArmor ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RN_TestArmor (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4));
}
void VR_RN_TestRot ()
{
	float* const qg = qcvm->globals;
	qc::VR_RN_TestRot (game::self ());
	QCPP_DONEG ();
}
void VR_RN_Test ()
{
	float* const qg = qcvm->globals;
	qc::VR_RN_Test (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
