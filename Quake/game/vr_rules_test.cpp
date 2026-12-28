// vr_rules_test.cpp -- the game code of QuakeC's vr_rules_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad_mon_boil.h"
#include "decls/base.h"
#include "decls/vr.h"
#include "gview/vr_rules_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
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
constexpr int health_touch = 809;
constexpr int armor_touch = 812;
constexpr int key_touch = 862;
constexpr int SUB_Null = 879;
constexpr int barrel_explode = 2417;
constexpr int wiz_stand1 = 6187;
constexpr int wiz_walk1 = 6195;
constexpr int wiz_run1 = 6211;
constexpr int wiz_die = 6247;
constexpr int ad_path_corner_touch = 10121;
constexpr int cu_path_corner_touch = 21896;
} // namespace fnum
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
	QCPP_FN (VR_Rules_PathCornerCase);
	int t1 = I (88024); // (read before written on a path: the VM's slot)
	int a = bi::spawn ().ofs ();
	int b = bi::spawn ().ofs ();
	int m = bi::spawn ().ofs ();
	Ent (a).set (&qfields::classname, QS ("path_corner"));
	Ent (a).set (&qfields::targetname, QS ("vr_rules_pc_a"));
	Ent (a).set (&qfields::target, QS ("vr_rules_pc_b"));
	Ent (a).set (&qfields::wait, 1.0f);
	Ent (a).set (&qfields::delay, 1.0f);
	Ent (b).set (&qfields::classname, QS ("path_corner"));
	Ent (b).set (&qfields::targetname, QS ("vr_rules_pc_b"));
	Ent (m).set (&qfields::classname, QS ("monster_wizard"));
	// m.flags = FL_MONSTER | FL_FLY;
	Ent (m).set (&qfields::flags, 33.0f);
	Ent (m).set (&qfields::health, 80.0f);
	Ent (m).set (&qfields::th_stand, game::Fn (fnum::wiz_stand1));
	Ent (m).set (&qfields::th_walk, game::Fn (fnum::wiz_walk1));
	Ent (m).set (&qfields::th_run, game::Fn (fnum::wiz_run1));
	Ent (m).set (&qfields::th_die, game::Fn (fnum::wiz_die));
	Ent (m).set (&qfields::movetarget, Ent (a));
	Ent (m).set (&qfields::goalentity, Ent (a));
	Ent (m).set (&qfields::think, game::Fn (fnum::SUB_Null));
	int os = G->self.ofs ();
	int oo = G->other.ofs ();
	G->self = Ent (a);
	G->other = Ent (m);
	QCALLD (touchfn);
	G->self = Ent (os);
	G->other = Ent (oo);
	int t0 = E (m)->think.num ();
	if (t0)
	{
		t1 = QI (E (m)->goalentity.ofs () == b);
	}
	float ok = QF (t0) && QF (t1) && (E (m)->movetarget.ofs () == b);
	bi::sprintf (QS ("%s's path_corner: think %s, goal %s"),
	             name,
	             E (m)->think ? QS ("set").id () : QS ("NULL").id (),
	             E (m)->goalentity.ofs () == b ? QS ("the next corner").id () : QS ("not the next corner").id ());
	qc::VR_Test_Check (ok, game::Str (QI (F (OFS_RETURN))));
	bi::remove (Ent (a));
	bi::remove (Ent (b));
	bi::remove (Ent (m));
	return ok;
}

// vr_rules_test.qc:44
void VR_Rules_PathCornerTest (Ent)
{
	QCPP_FN (VR_Rules_PathCornerTest);
	qc::VR_Test_BeginFlags (QS ("rulespc"), qk::VR_TEST_LOUD);
	qc::VR_Rules_PathCornerCase (QS ("AD"), game::Fn (fnum::ad_path_corner_touch));
	qc::VR_Rules_PathCornerCase (QS ("Copper"), game::Fn (fnum::cu_path_corner_touch));
	int g_ = bi::spawn ().ofs ();
	Ent (g_).set (&qfields::classname, QS ("vr_rules_test_monster"));
	Ent (g_).set (&qfields::th_run, game::Fn (fnum::SUB_Null));
	Ent (g_).set (&qfields::th_walk, game::Fn (fnum::SUB_Null));
	Ent (g_).set (&qfields::th_stand, game::Fn (fnum::SUB_Null));
	qc::VR_Test_Check (float (!qc::VR_Rules_MonsterThCheck (Ent (g_))),
	                   QS ("the guard names a NULL th_die (its QC error line above: expected)"));
	Ent (g_).set (&qfields::th_die, game::Fn (fnum::SUB_Null));
	qc::VR_Test_Check (qc::VR_Rules_MonsterThCheck (Ent (g_)), QS ("the guard is quiet with all four set"));
	bi::remove (Ent (g_));
	qc::VR_Test_Verdict ();
}

// vr_rules_test.qc:69
void VR_RN_TestTouch (Ent item, Ent p, game::Fn fn)
{
	QCPP_FN (VR_RN_TestTouch);
	int os = G->self.ofs ();
	int oo = G->other.ofs ();
	G->self = item;
	G->other = p;
	QCALLD (fn);
	G->self = Ent (os);
	G->other = Ent (oo);
}

// vr_rules_test.qc:80
Ent VR_RN_TestItem (game::Str cls_)
{
	QCPP_FN (VR_RN_TestItem);
	int e = bi::spawn ().ofs ();
	Ent (e).set (&qfields::classname, cls_);
	Ent (e).set (&qfields::noise, QS ("items/armor1.wav"));
	Ent (e).set (&qfields::netname, QS ("silver key"));
	return Ent (e);
}

// vr_rules_test.qc:89
float VR_RN_TestArmor (Ent p, float type, float have, float xType, float xValue)
{
	const FnFrame frame (fnum::VR_RN_TestArmor);
	p.set (&qfields::armortype, type);
	p.set (&qfields::armorvalue, have);
	return qc::VR_RN_ArmorTake (p, xType, xValue);
}

// vr_rules_test.qc:96
void VR_RN_TestRot (Ent self)
{
	QCPP_FN (VR_RN_TestRot);
	int p = G->vr_rn_test_p.ofs ();
	float cu = qc::CU_Rules ();
	float want = cu != 0.0f ? 247.0f : 244.0f;
	float t0 = E (p)->health == want;
	bi::sprintf (QS ("megahealth rot after 7.5 s: health %g (want %g: %s)"),
	             E (p)->health,
	             want,
	             cu != 0.0f ? QS ("one rot a player").id () : QS ("one rot a megahealth").id ());
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	Ent (p).set (&qfields::health, 100.0f);
	Ent (p).set (&qfields::vr_rn_rot, 0.0f);
	bi::remove (G->vr_rn_test_m1);
	bi::remove (G->vr_rn_test_m2);
	qc::VR_ItemUtil_EntDelItem (Ent (p), qk::IID_SUPERHEALTH);
	qc::VR_Test_Verdict ();
	bi::remove (self);
}

// vr_rules_test.qc:113
void VR_RN_Test (Ent p)
{
	QCPP_FN (VR_RN_Test);
	qc::VR_Test_BeginFlags (QS ("rulesnum"), qk::VR_TEST_LOUD);
	float cu = qc::CU_Rules ();
	float t1 = qc::VR_Ruleset ();
	qc::VR_Test_Print (game::Str (
	    QI (bi::sprintf (QS ("rulesnum: ruleset %g (%s)\n"),
	                     t1,
	                     cu != 0.0f ? QS ("Copper's numbers").id () : QS ("Quake's numbers").id ())
	            .bits ())));
	float t0 = qc::VR_RN_ArmorType (1.0f);
	F (OFS_RETURN) = qc::VR_RN_ArmorType (0.0f);
	float t = qc::VR_RN_TestArmor (p, t0, 59.0f, F (OFS_RETURN), 100.0f);
	t0 = t == (cu != 0.0f ? 100.0f : 0.0f);
	bi::sprintf (QS ("green over yellow 59: %g (Copper: taken under its 60; Quake: 0.6 x 59 > 30)"), t);
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	t0 = qc::VR_RN_ArmorType (1.0f);
	F (OFS_RETURN) = qc::VR_RN_ArmorType (0.0f);
	t = qc::VR_RN_TestArmor (p, t0, 61.0f, F (OFS_RETURN), 100.0f);
	t0 = t == 0.0f;
	bi::sprintf (QS ("green over yellow 61: %g (refused by both)"), t);
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	t0 = qc::VR_RN_ArmorType (0.0f);
	F (OFS_RETURN) = qc::VR_RN_ArmorType (1.0f);
	t = qc::VR_RN_TestArmor (p, t0, 180.0f, F (OFS_RETURN), 150.0f);
	t0 = t == (cu != 0.0f ? 165.0f : 150.0f);
	bi::sprintf (QS ("yellow over green 180: %g (Copper keeps half the excess: 165)"), t);
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	t0 = qc::VR_RN_ArmorType (0.0f);
	F (OFS_RETURN) = qc::VR_RN_ArmorType (2.0f);
	t = qc::VR_RN_TestArmor (p, t0, 300.0f, F (OFS_RETURN), 200.0f);
	t0 = t == (cu != 0.0f ? 225.0f : 200.0f);
	bi::sprintf (QS ("red over green 300: %g (Copper keeps a quarter: 225)"), t);
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	p.set (&qfields::armorvalue, 0.0f);
	p.set (&qfields::armortype, 0.0f);
	// entity a = VR_RN_TestItem(ITEM_NAME_ARMORINV);
	int a = qc::VR_RN_TestItem (game::Str (G->ITEM_NAME_ARMORINV_)).ofs ();
	qc::VR_RN_TestTouch (Ent (a), p, game::Fn (fnum::armor_touch));
	t0 = E (p)->armorvalue == 200.0f;
	if (QI (t0))
	{
		t1 = E (p)->armortype;
		t1 = t1 == (cu != 0.0f ? 0.699999988f : 0.800000012f);
	}
	t0 = t0 && t1;
	bi::sprintf (QS ("red armour touched: %g at %g (Copper's 0.7, Quake's 0.8)"), E (p)->armorvalue, E (p)->armortype);
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	bi::remove (Ent (a));
	p.set (&qfields::armorvalue, 0.0f);
	p.set (&qfields::armortype, 0.0f);
	qc::VR_ItemUtil_EntDelItem (p, qk::IID_ARMOR3);
	float hadKey = qc::VR_ItemUtil_EntHasItem (p, qk::IID_KEY1);
	qc::VR_ItemUtil_EntDelItem (p, qk::IID_KEY1);
	int k1 = qc::VR_RN_TestItem (QS ("item_key1")).ofs ();
	int k2 = qc::VR_RN_TestItem (QS ("item_key1")).ofs ();
	Ent (k2).set (&qfields::vr_itemId, qk::IID_KEY1);
	Ent (k1).set (&qfields::vr_itemId, qk::IID_KEY1);
	qc::VR_RN_TestTouch (Ent (k1), p, game::Fn (fnum::key_touch));
	qc::VR_RN_TestTouch (Ent (k2), p, game::Fn (fnum::key_touch));
	F (OFS_RETURN) = qc::VR_ItemUtil_EntHasItem (p, qk::IID_KEY1);
	float keys = qc::VR_RN_KeyCount (p, qk::IID_KEY1, F (OFS_RETURN));
	t0 = keys == (cu != 0.0f ? 2.0f : 1.0f);
	bi::sprintf (QS ("two silver keys touched: %g carried"), keys);
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	bi::remove (Ent (k1));
	bi::remove (Ent (k2));
	p.set (&qfields::worldtype, 0.0f);
	if (!QI (hadKey))
	{
		qc::VR_ItemUtil_EntDelItem (p, qk::IID_KEY1);
	}
	int m = bi::spawn ().ofs ();
	Ent (m).set (&qfields::classname, QS ("monster_army"));
	Ent (m).set (&qfields::health, 30.0f);
	qc::VR_RN_MonsterNumbers (Ent (m));
	t0 = E (m)->health;
	t0 = t0 == (cu != 0.0f ? 35.0f : 30.0f);
	bi::sprintf (QS ("a grunt's health: %g"), E (m)->health);
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	Ent (m).set (&qfields::classname, QS ("monster_knight"));
	Ent (m).set (&qfields::health, 75.0f);
	qc::VR_RN_MonsterNumbers (Ent (m));
	t0 = E (m)->health;
	t0 = t0 == (cu != 0.0f ? 72.0f : 75.0f);
	bi::sprintf (QS ("a knight's health: %g"), E (m)->health);
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	Ent (m).set (&qfields::health, 90.0f);
	qc::VR_RN_MonsterNumbers (Ent (m));
	qc::VR_Test_Check (float (E (m)->health == 90.0f), QS ("a knight with health of its own keeps it"));
	bi::remove (Ent (m));
	t1 = qc::VR_RN_LaserDamage ();
	t0 = t1 == (cu != 0.0f ? 12.0f : 15.0f);
	F (OFS_RETURN) = qc::VR_RN_LaserDamage ();
	bi::sprintf (QS ("the laser's damage: %g"), F (OFS_RETURN));
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	p.set (&qfields::health, 100.0f);
	G->vr_rn_test_p = p;
	G->vr_rn_test_m1 = qc::VR_RN_TestItem (QS ("item_health"));
	G->vr_rn_test_m2 = qc::VR_RN_TestItem (QS ("item_health"));
	G->vr_rn_test_m2.set (&qfields::healtype, 2.0f);
	G->vr_rn_test_m1.set (&qfields::healtype, 2.0f);
	G->vr_rn_test_m2.set (&qfields::healamount, 100.0f);
	G->vr_rn_test_m1.set (&qfields::healamount, 100.0f);
	qc::VR_RN_TestTouch (G->vr_rn_test_m1, p, game::Fn (fnum::health_touch));
	qc::VR_RN_TestTouch (G->vr_rn_test_m2, p, game::Fn (fnum::health_touch));
	t0 = E (p)->health == 250.0f;
	bi::sprintf (QS ("two megahealths from 100: %g (cap 250)"), E (p)->health);
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	int c = bi::spawn ().ofs ();
	Ent (c).set (&qfields::classname, QS ("vr_rn_test"));
	Ent (c).set (&qfields::think, game::Fn (fnum::VR_RN_TestRot));
	Ent (c).set (&qfields::nextthink, G->time + 7.5f);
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
	box.set (&qfields::th_die, game::Fn (fnum::barrel_explode));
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

#endif // QVR_TESTS
