// vr_ad_upgrades_test.cpp -- the game code of QuakeC's vr_ad_upgrades_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_ad.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_mon_zombie.h"
#include "decls/items.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_reload.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_ad_upgrades_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int self = 28;
constexpr int parm0 = 4;
constexpr int parm1 = 7;
constexpr int VR_TEST_LOUD_ = 617;
constexpr int FALSE_ = 616;
constexpr int parm2 = 10;
constexpr int vr_adsa_z1 = 36370;
constexpr int parm3 = 13;
constexpr int return_ = 1;
constexpr int vr_adsa_z2 = 36371;
constexpr int vr_adsa_k = 36373;
constexpr int time = 31;
constexpr int vr_adsa_z3 = 36372;
constexpr int ad_MONAI_ZOMBIEUPB = 618;
constexpr int ad_MON_ONFLR = 24728;
constexpr int world = 30;
constexpr int ad_IT_UPGRADE_AXE = 629;
} // namespace g
namespace fld
{
constexpr int wi_adup = 716;
constexpr int owner = 95;
constexpr int ad_inpain = 3065;
constexpr int ad_axhitme = 3046;
constexpr int health = 48;
constexpr int deadflag = 61;
constexpr int ad_pain_longanim = 3490;
constexpr int ad_pain_finstate = 3491;
constexpr int ad_pain_check = 3492;
constexpr int ad_bodyonflr = 3569;
constexpr int mh_n = 1183;
constexpr int mh_pp = 1184;
constexpr int mh_cp = 1211;
constexpr int origin = 10;
constexpr int nextthink = 46;
} // namespace fld
namespace qb
{
constexpr int error = 9;
constexpr int sprintf = 65;
constexpr int bprint = 21;
constexpr int remove = 14;
constexpr int makevectors = 2;
constexpr int setorigin = 3;
constexpr int spawn = 13;
constexpr int nextent = 41;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int AD_ShadowAxeCheck = 19769;
constexpr int AD_PlasmaCheck = 19770;
constexpr int AD_ShadowAxeGive = 19771;
constexpr int AD_ShadowAxeBlow = 19772;
constexpr int AD_ShadowAxeGone = 19773;
constexpr int AD_PlasmaBoltTestRun = 19775;
constexpr int AD_PlasmaCellTestRun = 19776;
constexpr int AD_WidowCheck = 19777;
constexpr int AD_WidowFireRun = 19778;
constexpr int AD_WidowTubeTestRun = 19779;
constexpr int AD_PlasmaHitRun = 19780;
constexpr int AD_PlasmaHitStart = 19781;
constexpr int AD_UpgradesTest = 19782;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_ad_upgrades_test.qc:150
void ArraySet_holstered (float indexs___, float value___)
{
	QCPP_ENTERF(25004, 2);
	constexpr int l_holstered = 77516;
	// float holstered[8];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 8.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					F(l_holstered) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 2.0f)
				{
					F(l_holstered + 1) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 3.0f)
				{
					F(l_holstered + 2) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 4.0f)
				{
					F(l_holstered + 3) = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 5.0f)
			{
				F(l_holstered + 4) = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 6.0f)
			{
				F(l_holstered + 5) = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 7.0f)
			{
				F(l_holstered + 6) = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 8.0f)
			{
				F(l_holstered + 7) = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_ad_upgrades_test.qc:150
void ArrayGet_holstered (float __indexg)
{
	QCPP_ENTERF(25005, 2);
	constexpr int l_holstered = 77516;
	// float holstered[8];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG(l_holstered); return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG(l_holstered + 1); return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG(l_holstered + 2); return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG(l_holstered + 3); return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG(l_holstered + 4); return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG(l_holstered + 5); return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG(l_holstered + 6); return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG(l_holstered + 7); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 8.0f));
	QCPP_RETURNG(l_holstered + 7); return;
}

// vr_ad_upgrades_test.qc:150
void ArrayGet_holstered_25006 (float __indexg)
{
	QCPP_ENTERF(25006, 2);
	constexpr int l_holstered = 77516;
	// float holstered[8];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG(l_holstered); return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG(l_holstered + 1); return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG(l_holstered + 2); return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG(l_holstered + 3); return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG(l_holstered + 4); return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG(l_holstered + 5); return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG(l_holstered + 6); return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG(l_holstered + 7); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 8.0f));
	QCPP_RETURNG(l_holstered + 7); return;
}


// vr_ad_upgrades_test.qc:17
void AD_ShadowAxeCheck (int xWhat, float xOk, int xGot)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ShadowAxeCheck, 2);
	int ternary;
	// bprint(sprintf("adshadowaxe: %s: %s (%s)\n", xWhat, xOk ? "PASS" : "FAIL", xGot));
	if (xOk != 0.0f)
	{
		ternary = QSTR(53506, "PASS");
	}
	else
	{
		ternary = QSTR(53507, "FAIL");
	}
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70987, "adshadowaxe: %s: %s (%s)\n"), xWhat, ternary, xGot));
	// VR_Test_Count(xOk);
	qc::VR_Test_Count(xOk);
	// };
}

// vr_ad_upgrades_test.qc:23
void AD_PlasmaCheck (int xWhat, float xOk, int xGot)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_PlasmaCheck, 2);
	int ternary;
	// bprint(sprintf("adplasma: %s: %s (%s)\n", xWhat, xOk ? "PASS" : "FAIL", xGot));
	if (xOk != 0.0f)
	{
		ternary = QSTR(53506, "PASS");
	}
	else
	{
		ternary = QSTR(53507, "FAIL");
	}
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70988, "adplasma: %s: %s (%s)\n"), xWhat, ternary, xGot));
	// VR_Test_Count(xOk);
	qc::VR_Test_Count(xOk);
	// };
}

// vr_ad_upgrades_test.qc:30
void AD_ShadowAxeGive (int p, float xShadow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ShadowAxeGive, 3);
	float ternary, t0;
	// if(p.weapon != WID_AXE)
	if (E(p)->weapon != 2.0f)
	{
		// VRGiveEntWeapon(p, cVR_MainHand, WID_AXE, 0, WeaponIdToBaseClipSize(WID_AXE));
		F(OFS_RETURN) = qc::WeaponIdToBaseClipSize(2.0f);
		qc::VRGiveEntWeapon(p, G->TRUE_, 2.0f, 0.0f, F(OFS_RETURN));
	}
	// p.weaponinst.wi_adup = xShadow ? ad_IT_UPGRADE_AXE : 0;
	t0 = E(p)->weaponinst.bits ();
	if (xShadow != 0.0f)
	{
		ternary = G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_;
	}
	else
	{
		ternary = 0.0f;
	}
	Ent (QI(t0)).set (&qfields::wi_adup, ternary);
	// };
}

// vr_ad_upgrades_test.qc:40
void AD_ShadowAxeBlow (int p, int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ShadowAxeBlow, 4);
	float t3;
	int os, b, t0;
	glm::vec3 at, dir;
	// entity os = self;
	os = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// entity b = VR_Blow(cVR_MainHand); // (p's)
	b = qc::VR_Blow(G->TRUE_);
	// self = os;
	G->self = Ent (os);
	// vector at = (e.absmin + e.absmax) * 0.5;
	at = (E(e)->absmin + E(e)->absmax) * 0.5f;
	// vector dir = normalize(at - (p.origin + p.view_ofs));
	dir = qbi::normalize(at - (E(p)->origin + E(p)->view_ofs));
	// b.mh_c_ent = e;
	Ent (b).set (&qfields::mh_c_ent, Ent (e));
	// b.mh_c_pos = at - dir * 4;
	Ent (b).set (&qfields::mh_c_pos, at - (dir * 4.0f));
	// b.mh_c_dir = dir;
	Ent (b).set (&qfields::mh_c_dir, dir);
	// b.mh_c_normal = dir * -1;
	Ent (b).set (&qfields::mh_c_normal, dir * -1.0f);
	// b.mh_strength = 1;
	Ent (b).set (&qfields::mh_strength, 1.0f);
	// self = p;
	G->self = Ent (p);
	// VRSetMeleeHitSoundPlayed(cVR_MainHand, FALSE);
	qc::VRSetMeleeHitSoundPlayed(G->TRUE_, G->cVR_OffHand);
	// if(cvar_hget(cvarh_developer))
	t0 = QI(qbi::cvar_hget(G->cvarh_developer) != 0.0f);
	if (t0)
	{
		// bprint(sprintf("adshadowaxe: blow on %s: tracked %g human %g contact %g inpain %g\n", e.classname, VRHandsTracked(p),
		t3 = !(!(float)((int)E(p)->vrbits0 & (int)G->QVR_VRBITS0_HANDSTRACKED_));
		// p.ishuman, VR_Blow_Contact(cVR_MainHand), e.ad_inpain));
		F(OFS_RETURN) = qc::VR_Blow_Contact(G->TRUE_);
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70989, "adshadowaxe: blow on %s: tracked %g human %g contact %g inpa..."), E(e)->classname.bits (), t3, E(p)->ishuman, F(OFS_RETURN), E(e)->ad_inpain));
	}
	// W_FireAxe(cVR_MainHand);
	qc::W_FireAxe(G->TRUE_);
	// if(cvar_hget(cvarh_developer))
	t3 = qbi::cvar_hget(G->cvarh_developer) != 0.0f;
	if (QI(t3))
	{
		// bprint(sprintf("adshadowaxe: after: mark %g inpain %g health %g\n", e.ad_axhitme, e.ad_inpain, e.health));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70990, "adshadowaxe: after: mark %g inpain %g health %g\n"), E(e)->ad_axhitme, E(e)->ad_inpain, E(e)->health));
	}
	// self = os;
	G->self = Ent (os);
	// b.mh_c_ent = world;
	Ent (b).set (&qfields::mh_c_ent, G->world);
	// b.mh_c_pos = '0 0 0';
	Ent (b).set (&qfields::mh_c_pos, glm::vec3(0.0f, 0.0f, 0.0f));
	// };
}

// vr_ad_upgrades_test.qc:70
float AD_ShadowAxeGone (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ShadowAxeGone, 3);
	float t1 = F(86939); // (read before written on a path: the VM's slot)
	float t0;
	// return e.health <= 0 || e.deadflag > 0 || e.model == "" || e.modelindex == 0;
	t0 = E(e)->health <= 0.0f;
	if (!QI(t0))
	{
		t1 = E(e)->deadflag > 0.0f;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = QCPP_SEQ(E(e)->model, QSTR(53425, ""));
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = E(e)->modelindex == 0.0f;
	}
	return t0 || t1;
}

// vr_ad_upgrades_test.qc:75
void AD_ShadowAxeTestRun ()
{
	qcvm_t *const vm = qcvm;
	float *const qg = vm->globals;
	QCCpp_EnterFn (vm, 19774);
	constexpr int l_p = 77499;
	constexpr int l_os = 77500;
	constexpr int l_up = 77501;
	constexpr int l_return = 1;
	constexpr int l_plain = 77502;
	constexpr int l_locked_9074 = 77531;
	constexpr int l_longanim = 77503;
	constexpr int l_withShadow = 77504;
	constexpr int l_withAxe = 77505;
	constexpr int l_down = 77506;
	constexpr int l_b = 77507;
	constexpr int l_n = 77508;
	constexpr int l_pp = 77509;
	constexpr int l_cp = 77512;
	constexpr int l_keptByAxe = 77515;
	constexpr int l_i = 77524;
	constexpr int l_inst = 77525;
	constexpr int l_ternary = 77526;
	constexpr int l_carried = 77527;
	constexpr int l_notCarried = 77528;
	constexpr int l_j = 77529;
	constexpr int l_back = 77530;
	// entity p = self.owner;
	QCPP_COUNT(5, 641765);
	I(l_p) = QCPP_LOAD(I(g::self), fld::owner);
	// entity os = self;
	I(l_os) = I(g::self);
	// VR_Test_BeginFlags("adshadowaxe", VR_TEST_LOUD);
	I(g::parm0) = PR_SetEngineString ("adshadowaxe");
	I(g::parm1) = I(g::VR_TEST_LOUD_);
	QCPP_CALL(641769, 2, qct::VR_Test_BeginFlags);
	// self = p;
	QCPP_COUNT(4, 641770);
	I(g::self) = I(l_p);
	// AD_ShadowAxeGive(p, TRUE);
	I(g::parm0) = I(l_p);
	I(g::parm1) = I(g::VR_TEST_LOUD_);
	QCPP_CALL(641773, 2, qct::AD_ShadowAxeGive);
	// float up = AD_AxeScale(cVR_MainHand);
	QCPP_COUNT(2, 641774);
	I(g::parm0) = I(g::VR_TEST_LOUD_);
	QCPP_CALL(641775, 1, qct::AD_AxeScale);
	QCPP_COUNT(4, 641776);
	I(l_up) = I(l_return);
	// AD_ShadowAxeGive(p, FALSE);
	I(g::parm0) = I(l_p);
	I(g::parm1) = I(g::FALSE_);
	QCPP_CALL(641779, 2, qct::AD_ShadowAxeGive);
	// float plain = AD_AxeScale(cVR_MainHand);
	QCPP_COUNT(2, 641780);
	I(g::parm0) = I(g::VR_TEST_LOUD_);
	QCPP_CALL(641781, 1, qct::AD_AxeScale);
	QCPP_COUNT(9, 641782);
	I(l_plain) = I(l_return);
	// self = os;
	I(g::self) = I(l_os);
	// AD_ShadowAxeCheck("the blow (AD's 35 for 20)", up == ad_DAMAGE_PLAYAXE2 / ad_DAMAGE_PLAYAXE1 && plain == 1,
	F(l_locked_9074) = F(l_up) == 1.75f;
	F(86939) = F(l_plain) == 1.0f;
	F(l_locked_9074) = F(l_locked_9074) && F(86939);
	// sprintf("x%g, the axe's x%g", up, plain));
	I(g::parm0) = PR_SetEngineString ("x%g, the axe's x%g");
	I(g::parm1) = I(l_up);
	I(g::parm2) = I(l_plain);
	QCPP_BUILTIN(641790, 3, 65); // sprintf
	QCPP_COUNT(4, 641791);
	I(g::parm0) = PR_SetEngineString ("the blow (AD's 35 for 20)");
	I(g::parm1) = I(l_locked_9074);
	I(g::parm2) = I(l_return);
	QCPP_CALL(641794, 3, qct::AD_ShadowAxeCheck);
	// AD_ShadowAxeGive(p, TRUE);
	QCPP_COUNT(3, 641795);
	I(g::parm0) = I(l_p);
	I(g::parm1) = I(g::VR_TEST_LOUD_);
	QCPP_CALL(641797, 2, qct::AD_ShadowAxeGive);
	// vr_adsa_z1.ad_inpain = 1;
	QCPP_COUNT(5, 641798);
	I(l_locked_9074) = QCPP_ADDRESS(I(g::vr_adsa_z1), fld::ad_inpain, 641798);
	QCPP_STOREP(I(l_locked_9074), I(617));
	// AD_ShadowAxeBlow(p, vr_adsa_z1);
	I(g::parm0) = I(l_p);
	I(g::parm1) = I(g::vr_adsa_z1);
	QCPP_CALL(641802, 2, qct::AD_ShadowAxeBlow);
	// AD_ShadowAxeCheck("a zombie in pain, the Shadow Axe's blow: gibbed", AD_ShadowAxeGone(vr_adsa_z1),
	QCPP_COUNT(2, 641803);
	I(g::parm0) = I(g::vr_adsa_z1);
	QCPP_CALL(641804, 1, qct::AD_ShadowAxeGone);
	// sprintf("mark %g, health %g, deadflag %g", vr_adsa_z1.ad_axhitme, vr_adsa_z1.health, vr_adsa_z1.deadflag));
	QCPP_COUNT(6, 641805);
	I(g::parm1) = QCPP_LOAD(I(g::vr_adsa_z1), fld::ad_axhitme);
	I(g::parm2) = QCPP_LOAD(I(g::vr_adsa_z1), fld::health);
	I(g::parm3) = QCPP_LOAD(I(g::vr_adsa_z1), fld::deadflag);
	I(g::parm0) = PR_SetEngineString ("mark %g, health %g, deadflag %g");
	I(l_locked_9074) = I(g::return_);
	QCPP_BUILTIN(641810, 4, 65); // sprintf
	QCPP_COUNT(4, 641811);
	I(g::parm0) = PR_SetEngineString ("a zombie in pain, the Shadow Axe's blow: gibbed");
	I(g::parm1) = I(l_locked_9074);
	I(g::parm2) = I(l_return);
	QCPP_CALL(641814, 3, qct::AD_ShadowAxeCheck);
	// AD_ShadowAxeGive(p, FALSE);
	QCPP_COUNT(3, 641815);
	I(g::parm0) = I(l_p);
	I(g::parm1) = I(g::FALSE_);
	QCPP_CALL(641817, 2, qct::AD_ShadowAxeGive);
	// vr_adsa_z2.ad_inpain = 1;
	QCPP_COUNT(5, 641818);
	I(l_locked_9074) = QCPP_ADDRESS(I(g::vr_adsa_z2), fld::ad_inpain, 641818);
	QCPP_STOREP(I(l_locked_9074), I(617));
	// AD_ShadowAxeBlow(p, vr_adsa_z2);
	I(g::parm0) = I(l_p);
	I(g::parm1) = I(g::vr_adsa_z2);
	QCPP_CALL(641822, 2, qct::AD_ShadowAxeBlow);
	// AD_ShadowAxeCheck("a zombie in pain, the axe's blow: not gibbed", !AD_ShadowAxeGone(vr_adsa_z2),
	QCPP_COUNT(2, 641823);
	I(g::parm0) = I(g::vr_adsa_z2);
	QCPP_CALL(641824, 1, qct::AD_ShadowAxeGone);
	QCPP_COUNT(5, 641825);
	F(l_locked_9074) = !F(l_return);
	// sprintf("health %g, deadflag %g", vr_adsa_z2.health, vr_adsa_z2.deadflag));
	I(g::parm1) = QCPP_LOAD(I(g::vr_adsa_z2), fld::health);
	I(g::parm2) = QCPP_LOAD(I(g::vr_adsa_z2), fld::deadflag);
	I(g::parm0) = PR_SetEngineString ("health %g, deadflag %g");
	QCPP_BUILTIN(641829, 3, 65); // sprintf
	QCPP_COUNT(4, 641830);
	I(g::parm0) = PR_SetEngineString ("a zombie in pain, the axe's blow: not gibbed");
	I(g::parm1) = I(l_locked_9074);
	I(g::parm2) = I(l_return);
	QCPP_CALL(641833, 3, qct::AD_ShadowAxeCheck);
	// float longanim = vr_adsa_k.ad_pain_longanim;
	QCPP_COUNT(5, 641834);
	I(l_longanim) = QCPP_LOAD(I(g::vr_adsa_k), fld::ad_pain_longanim);
	// self = p;
	I(g::self) = I(l_p);
	// AD_ShadowAxeGive(p, TRUE);
	I(g::parm0) = I(l_p);
	I(g::parm1) = I(g::VR_TEST_LOUD_);
	QCPP_CALL(641838, 2, qct::AD_ShadowAxeGive);
	// AD_AxeMark(cVR_MainHand, vr_adsa_k);
	QCPP_COUNT(3, 641839);
	I(g::parm0) = I(g::VR_TEST_LOUD_);
	I(g::parm1) = I(g::vr_adsa_k);
	QCPP_CALL(641841, 2, qct::AD_AxeMark);
	// self = vr_adsa_k;
	QCPP_COUNT(6, 641842);
	I(g::self) = I(g::vr_adsa_k);
	// vr_adsa_k.ad_pain_finstate = time;
	I(l_locked_9074) = QCPP_ADDRESS(I(g::vr_adsa_k), fld::ad_pain_finstate, 641843);
	QCPP_STOREP(I(l_locked_9074), I(g::time));
	// ad_monster_pain_check(p, 10);
	I(g::parm0) = I(l_p);
	F(g::parm1) = 10.0f;
	QCPP_CALL(641847, 2, qct::ad_monster_pain_check);
	// float withShadow = vr_adsa_k.ad_pain_check;
	QCPP_COUNT(5, 641848);
	I(l_withShadow) = QCPP_LOAD(I(g::vr_adsa_k), fld::ad_pain_check);
	// self = p;
	I(g::self) = I(l_p);
	// AD_ShadowAxeGive(p, FALSE);
	I(g::parm0) = I(l_p);
	I(g::parm1) = I(g::FALSE_);
	QCPP_CALL(641852, 2, qct::AD_ShadowAxeGive);
	// AD_AxeMark(cVR_MainHand, vr_adsa_k);
	QCPP_COUNT(3, 641853);
	I(g::parm0) = I(g::VR_TEST_LOUD_);
	I(g::parm1) = I(g::vr_adsa_k);
	QCPP_CALL(641855, 2, qct::AD_AxeMark);
	// self = vr_adsa_k;
	QCPP_COUNT(4, 641856);
	I(g::self) = I(g::vr_adsa_k);
	// ad_monster_pain_check(p, 10);
	I(g::parm0) = I(l_p);
	F(g::parm1) = 10.0f;
	QCPP_CALL(641859, 2, qct::ad_monster_pain_check);
	// float withAxe = vr_adsa_k.ad_pain_check;
	QCPP_COUNT(12, 641860);
	I(l_withAxe) = QCPP_LOAD(I(g::vr_adsa_k), fld::ad_pain_check);
	// self = os;
	I(g::self) = I(l_os);
	// AD_ShadowAxeCheck("a knight's long pain: the Shadow Axe's only", longanim && withShadow == 2 && withAxe != 2,
	F(l_locked_9074) = F(l_longanim) != 0.0f;
	F(l_locked_9074) = F(l_withShadow) == 2.0f;
	F(l_locked_9074) = F(l_longanim) && F(l_locked_9074);
	F(86939) = F(l_withAxe) != 2.0f;
	F(l_locked_9074) = F(l_locked_9074) && F(86939);
	// sprintf("long animation %g, Shadow Axe %g, axe %g", longanim, withShadow, withAxe));
	I(g::parm0) = PR_SetEngineString ("long animation %g, Shadow Axe %g, axe %g");
	I(g::parm1) = I(l_longanim);
	I(g::parm2) = I(l_withShadow);
	I(g::parm3) = I(l_withAxe);
	QCPP_BUILTIN(641871, 4, 65); // sprintf
	QCPP_COUNT(4, 641872);
	I(g::parm0) = PR_SetEngineString ("a knight's long pain: the Shadow Axe's only");
	I(g::parm1) = I(l_locked_9074);
	I(g::parm2) = I(l_return);
	QCPP_CALL(641875, 3, qct::AD_ShadowAxeCheck);
	// self = vr_adsa_z3;
	QCPP_COUNT(3, 641876);
	I(g::self) = I(g::vr_adsa_z3);
	// ad_zombie_onground(ad_MONAI_ZOMBIEUPB);
	I(g::parm0) = I(g::ad_MONAI_ZOMBIEUPB);
	QCPP_CALL(641878, 1, qct::ad_zombie_onground);
	// self = os;
	QCPP_COUNT(6, 641879);
	I(g::self) = I(l_os);
	// float down = vr_adsa_z3.ad_bodyonflr == ad_MON_ONFLR;
	I(l_locked_9074) = QCPP_LOAD(I(g::vr_adsa_z3), fld::ad_bodyonflr);
	F(l_down) = QCPP_SEQ(I(l_locked_9074), I(g::ad_MON_ONFLR));
	// self = p;
	I(g::self) = I(l_p);
	// entity b = VR_Blow(cVR_MainHand); // (p's)
	I(g::parm0) = I(g::VR_TEST_LOUD_);
	QCPP_CALL(641884, 1, qct::VR_Blow);
	QCPP_COUNT(19, 641885);
	I(l_b) = I(l_return);
	// self = os;
	I(g::self) = I(l_os);
	// float n = b.mh_n;
	I(l_n) = QCPP_LOAD(I(l_b), fld::mh_n);
	// vector pp = b.mh_pp[0], cp = b.mh_cp[0];
	QCPP_LOADV(l_pp, I(l_b), fld::mh_pp);
	QCPP_LOADV(l_cp, I(l_b), fld::mh_cp);
	// b.mh_n = 1;
	I(l_locked_9074) = QCPP_ADDRESS(I(l_b), fld::mh_n, 641890);
	QCPP_STOREP(I(l_locked_9074), I(617));
	// b.mh_pp[0] = vr_adsa_z3.origin + '-24 0 -8';
	QCPP_LOADV(86880, I(g::vr_adsa_z3), fld::origin);
	QCPP_VADD(86880, 86880, 71000);
	I(l_locked_9074) = QCPP_ADDRESS(I(l_b), fld::mh_pp, 641894);
	QCPP_STOREPV(I(l_locked_9074), 86880);
	// b.mh_cp[0] = vr_adsa_z3.origin + '24 0 -8';
	QCPP_LOADV(86880, I(g::vr_adsa_z3), fld::origin);
	QCPP_VADD(86880, 86880, 68709);
	I(l_locked_9074) = QCPP_ADDRESS(I(l_b), fld::mh_cp, 641898);
	QCPP_STOREPV(I(l_locked_9074), 86880);
	// self = p;
	I(g::self) = I(l_p);
	// AD_ShadowAxeGive(p, FALSE);
	I(g::parm0) = I(l_p);
	I(g::parm1) = I(g::FALSE_);
	QCPP_CALL(641903, 2, qct::AD_ShadowAxeGive);
	// AD_ShadowAxeChop(cVR_MainHand, b); // the plain axe: nothing
	QCPP_COUNT(3, 641904);
	I(g::parm0) = I(g::VR_TEST_LOUD_);
	I(g::parm1) = I(l_b);
	QCPP_CALL(641906, 2, qct::AD_ShadowAxeChop);
	// float keptByAxe = vr_adsa_z3.ad_bodyonflr == ad_MON_ONFLR;
	QCPP_COUNT(5, 641907);
	I(l_locked_9074) = QCPP_LOAD(I(g::vr_adsa_z3), fld::ad_bodyonflr);
	F(l_keptByAxe) = QCPP_SEQ(I(l_locked_9074), I(g::ad_MON_ONFLR));
	// AD_ShadowAxeGive(p, TRUE);
	I(g::parm0) = I(l_p);
	I(g::parm1) = I(g::VR_TEST_LOUD_);
	QCPP_CALL(641911, 2, qct::AD_ShadowAxeGive);
	// AD_ShadowAxeChop(cVR_MainHand, b);
	QCPP_COUNT(3, 641912);
	I(g::parm0) = I(g::VR_TEST_LOUD_);
	I(g::parm1) = I(l_b);
	QCPP_CALL(641914, 2, qct::AD_ShadowAxeChop);
	// self = os;
	QCPP_COUNT(10, 641915);
	I(g::self) = I(l_os);
	// b.mh_n = n;
	I(l_locked_9074) = QCPP_ADDRESS(I(l_b), fld::mh_n, 641916);
	QCPP_STOREP(I(l_locked_9074), I(l_n));
	// b.mh_pp[0] = pp;
	I(l_locked_9074) = QCPP_ADDRESS(I(l_b), fld::mh_pp, 641918);
	QCPP_STOREPV(I(l_locked_9074), l_pp);
	// b.mh_cp[0] = cp;
	I(l_locked_9074) = QCPP_ADDRESS(I(l_b), fld::mh_cp, 641920);
	QCPP_STOREPV(I(l_locked_9074), l_cp);
	// down && keptByAxe && vr_adsa_z3.ad_bodyonflr != ad_MON_ONFLR && AD_ShadowAxeGone(vr_adsa_z3),
	F(l_locked_9074) = F(l_down) != 0.0f;
	F(l_locked_9074) = F(l_down) && F(l_keptByAxe);
	if (I(l_locked_9074))
	{
		QCPP_COUNT(2, 641925);
		I(86939) = QCPP_LOAD(I(g::vr_adsa_z3), fld::ad_bodyonflr);
		F(86939) = QCPP_SNE(I(86939), I(g::ad_MON_ONFLR));
	}
	QCPP_COUNT(2, 641927);
	F(l_locked_9074) = F(l_locked_9074) && F(86939);
	if (I(l_locked_9074))
	{
		QCPP_COUNT(2, 641929);
		I(g::parm0) = I(g::vr_adsa_z3);
		QCPP_CALL(641930, 1, qct::AD_ShadowAxeGone);
	}
	QCPP_COUNT(6, 641931);
	F(l_locked_9074) = F(l_locked_9074) && F(l_return);
	// sprintf("down %g, the axe left it %g, health %g", down, keptByAxe, vr_adsa_z3.health));
	I(g::parm3) = QCPP_LOAD(I(g::vr_adsa_z3), fld::health);
	I(g::parm0) = PR_SetEngineString ("down %g, the axe left it %g, health %g");
	I(g::parm1) = I(l_down);
	I(g::parm2) = I(l_keptByAxe);
	QCPP_BUILTIN(641936, 4, 65); // sprintf
	QCPP_COUNT(4, 641937);
	I(g::parm0) = PR_SetEngineString ("a zombie on the floor, the Shadow Axe's swing through it: chopped");
	I(g::parm1) = I(l_locked_9074);
	I(g::parm2) = I(l_return);
	QCPP_CALL(641940, 3, qct::AD_ShadowAxeCheck);
	// for(float i = 1; i < 8; i++)
	QCPP_COUNT(1, 641941);
	F(l_i) = 1.0f;
	for (;;)
	{
		QCPP_COUNT(2, 641942);
		F(l_locked_9074) = F(l_i) < 8.0f;
		if (!I(l_locked_9074)) break;
		// entity inst = AD_CarriedInst(p, i);
		QCPP_COUNT(3, 641944);
		I(g::parm0) = I(l_p);
		I(g::parm1) = I(l_i);
		QCPP_CALL(641946, 2, qct::AD_CarriedInst);
		QCPP_COUNT(3, 641947);
		I(l_inst) = I(l_return);
		// holstered[i] = inst != world ? (inst.wi_adup & ad_IT_UPGRADE_AXE) : 0;
		F(l_locked_9074) = I(l_inst) != I(g::world);
		if (I(l_locked_9074))
		{
			QCPP_COUNT(3, 641950);
			I(l_locked_9074) = QCPP_LOAD(I(l_inst), fld::wi_adup);
			F(l_ternary) = (float)((int)F(l_locked_9074) & (int)F(g::ad_IT_UPGRADE_AXE));
		}
		else
		{
			QCPP_COUNT(1, 641953);
			F(l_ternary) = 0.0f;
		}
		QCPP_COUNT(3, 641954);
		I(g::parm0) = I(l_i);
		I(g::parm1) = I(l_ternary);
		QCPP_CALL(641956, 2, qct::ArraySet_holstered);
		// if(inst != world) { inst.wi_adup = inst.wi_adup - holstered[i]; }
		QCPP_COUNT(2, 641957);
		F(l_locked_9074) = I(l_inst) != I(g::world);
		if (I(l_locked_9074))
		{
			QCPP_COUNT(3, 641959);
			I(l_locked_9074) = QCPP_LOAD(I(l_inst), fld::wi_adup);
			I(g::parm0) = I(l_i);
			QCPP_CALL(641961, 1, qct::ArrayGet_holstered);
			QCPP_COUNT(3, 641962);
			F(l_locked_9074) = F(l_locked_9074) - F(l_return);
			I(86939) = QCPP_ADDRESS(I(l_inst), fld::wi_adup, 641963);
			QCPP_STOREP(I(86939), I(l_locked_9074));
		}
		// }
		QCPP_COUNT(2, 641965);
		F(l_i) = F(l_i) + 1.0f;
	}
	// AD_ShadowAxeGive(p, TRUE);
	QCPP_COUNT(3, 641967);
	I(g::parm0) = I(l_p);
	I(g::parm1) = I(g::VR_TEST_LOUD_);
	QCPP_CALL(641969, 2, qct::AD_ShadowAxeGive);
	// float carried = VR_AD_HasUpgrade(p, ad_IT_UPGRADE_AXE);
	QCPP_COUNT(3, 641970);
	I(g::parm0) = I(l_p);
	I(g::parm1) = I(g::ad_IT_UPGRADE_AXE);
	QCPP_CALL(641972, 2, qct::VR_AD_HasUpgrade);
	QCPP_COUNT(4, 641973);
	I(l_carried) = I(l_return);
	// AD_ShadowAxeGive(p, FALSE);
	I(g::parm0) = I(l_p);
	I(g::parm1) = I(g::FALSE_);
	QCPP_CALL(641976, 2, qct::AD_ShadowAxeGive);
	// float notCarried = VR_AD_HasUpgrade(p, ad_IT_UPGRADE_AXE);
	QCPP_COUNT(3, 641977);
	I(g::parm0) = I(l_p);
	I(g::parm1) = I(g::ad_IT_UPGRADE_AXE);
	QCPP_CALL(641979, 2, qct::VR_AD_HasUpgrade);
	QCPP_COUNT(2, 641980);
	I(l_notCarried) = I(l_return);
	// for(float j = 1; j < 8; j++)
	F(l_j) = 1.0f;
	for (;;)
	{
		QCPP_COUNT(2, 641982);
		F(l_locked_9074) = F(l_j) < 8.0f;
		if (!I(l_locked_9074)) break;
		// entity back = AD_CarriedInst(p, j);
		QCPP_COUNT(3, 641984);
		I(g::parm0) = I(l_p);
		I(g::parm1) = I(l_j);
		QCPP_CALL(641986, 2, qct::AD_CarriedInst);
		QCPP_COUNT(3, 641987);
		I(l_back) = I(l_return);
		// if(back != world) { back.wi_adup = back.wi_adup | holstered[j]; }
		F(l_locked_9074) = I(l_back) != I(g::world);
		if (I(l_locked_9074))
		{
			QCPP_COUNT(3, 641990);
			I(l_locked_9074) = QCPP_LOAD(I(l_back), fld::wi_adup);
			I(g::parm0) = I(l_j);
			QCPP_CALL(641992, 1, qct::ArrayGet_holstered_25006);
			QCPP_COUNT(3, 641993);
			F(l_locked_9074) = (float)((int)F(l_locked_9074) | (int)F(l_return));
			I(86939) = QCPP_ADDRESS(I(l_back), fld::wi_adup, 641994);
			QCPP_STOREP(I(86939), I(l_locked_9074));
		}
		// }
		QCPP_COUNT(2, 641996);
		F(l_j) = F(l_j) + 1.0f;
	}
	// AD_ShadowAxeCheck("a trigger's upgrade_axe key: the Shadow Axe carried", carried && !notCarried,
	QCPP_COUNT(7, 641998);
	F(l_locked_9074) = F(l_carried) != 0.0f;
	F(l_locked_9074) = !F(l_notCarried);
	F(l_locked_9074) = F(l_carried) && F(l_locked_9074);
	// sprintf("carried %g, without it %g", carried, notCarried));
	I(g::parm0) = PR_SetEngineString ("carried %g, without it %g");
	I(g::parm1) = I(l_carried);
	I(g::parm2) = I(l_notCarried);
	QCPP_BUILTIN(642004, 3, 65); // sprintf
	QCPP_COUNT(4, 642005);
	I(g::parm0) = PR_SetEngineString ("a trigger's upgrade_axe key: the Shadow Axe carried");
	I(g::parm1) = I(l_locked_9074);
	I(g::parm2) = I(l_return);
	QCPP_CALL(642008, 3, qct::AD_ShadowAxeCheck);
	// VR_Test_Verdict();
	QCPP_COUNT(1, 642009);
	QCPP_CALL(642009, 0, qct::VR_Test_Verdict);
	// AD_ShadowAxeGive(p, TRUE);
	QCPP_COUNT(3, 642010);
	I(g::parm0) = I(l_p);
	I(g::parm1) = I(g::VR_TEST_LOUD_);
	QCPP_CALL(642012, 2, qct::AD_ShadowAxeGive);
	// if(vr_adsa_k != world) { remove(vr_adsa_k); } // (the second zombie stays: to try the Shadow Axe on)
	QCPP_COUNT(2, 642013);
	F(l_locked_9074) = I(g::vr_adsa_k) != I(g::world);
	if (I(l_locked_9074))
	{
		QCPP_COUNT(2, 642015);
		I(g::parm0) = I(g::vr_adsa_k);
		QCPP_BUILTIN(642016, 1, 14); // remove
	}
	// remove(self);
	QCPP_COUNT(2, 642017);
	I(g::parm0) = I(g::self);
	QCPP_BUILTIN(642018, 1, 14); // remove
	// };
	QCPP_COUNT(1, 642019);
	QCPP_RETURN(0, 642019); return;
}

// vr_ad_upgrades_test.qc:181
void AD_PlasmaBoltTestRun ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_PlasmaBoltTestRun, 13);
	float held, draws, shots, t0, t2;
	int p, os;
	// entity p = self.owner;
	p = E(G->self)->owner.ofs ();
	// entity os = self;
	os = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// float held = VRGetFireButtonPressed(cVR_MainHand);
	t0 = E(G->self)->button0;
	held = t0 + (E(G->self)->button3 * 0.0f);
	// self = os;
	G->self = Ent (os);
	// self.nextthink = time + 0.001; // (every frame)
	game::self ().set (&qfields::nextthink, G->time + 0.00100000005f);
	// if(!held)
	if (!QI(held))
	{
		// vr_adpb_waited++;
		G->vr_adpb_waited = G->vr_adpb_waited + 1.0f;
		// if(vr_adpb_waited > 360)
		if (G->vr_adpb_waited > 360.0f)
		{
			// AD_PlasmaCheck("the trigger held", FALSE, "timed out: never held");
			qc::AD_PlasmaCheck(QSTR(71010, "the trigger held"), G->cVR_OffHand, QSTR(71011, "timed out: never held"));
			// VR_Test_Verdict();
			qc::VR_Test_Verdict();
			// remove(self);
			QBUILTIN(qb::remove, G->self);
		}
		// return;
		return;
	}
	// vr_adpb_frames++;
	G->vr_adpb_frames = G->vr_adpb_frames + 1.0f;
	// if(vr_adpb_frames < 72)
	if (G->vr_adpb_frames < 72.0f)
	{
		// return;
		return;
	}
	// float draws = vr_lg_trail_draws - vr_adpb_draws, shots = ad_plasma_shots - vr_adpb_shots;
	draws = G->vr_lg_trail_draws - G->vr_adpb_draws;
	shots = G->ad_plasma_shots - G->vr_adpb_shots;
	// if(vr_adpb_phase == 0)
	if (G->vr_adpb_phase == 0.0f)
	{
		// AD_PlasmaCheck("the Plasma Gun held firing draws no lightning stream", draws == 0, sprintf("%g drawn", draws));
		t2 = draws == 0.0f;
		QBUILTIN(qb::sprintf, QSTR(71013, "%g drawn"), draws);
		qc::AD_PlasmaCheck(QSTR(71012, "the Plasma Gun held firing draws no lightning stream"), t2, QI(F(OFS_RETURN)));
		// AD_PlasmaCheck("it fires its plasma bolts", shots >= 3, sprintf("%g bolts in 72 frames", shots));
		t2 = shots >= 3.0f;
		QBUILTIN(qb::sprintf, QSTR(71015, "%g bolts in 72 frames"), shots);
		qc::AD_PlasmaCheck(QSTR(71014, "it fires its plasma bolts"), t2, QI(F(OFS_RETURN)));
		// p.weaponinst.wi_adup = 0; // (the same record, a plain lightning gun)
		Ent (E(p)->weaponinst).set (&qfields::wi_adup, 0.0f);
		// p.weaponmodel = WeaponIdToModel(WID_LIGHTNING, 0);
		I(OFS_RETURN) = qc::WeaponIdToModel(11.0f, 0.0f);
		Ent (p).set (&qfields::weaponmodel, game::Str (I(OFS_RETURN)));
		// p.ammo_cells = 100;
		Ent (p).set (&qfields::ammo_cells, 100.0f);
		// AD_SyncWeaponModels(p);
		qc::AD_SyncWeaponModels(p);
		// vr_adpb_phase = 1;
		G->vr_adpb_phase = 1.0f;
		// vr_adpb_frames = 0;
		G->vr_adpb_frames = 0.0f;
		// vr_adpb_draws = vr_lg_trail_draws;
		G->vr_adpb_draws = G->vr_lg_trail_draws;
		// vr_adpb_shots = ad_plasma_shots;
		G->vr_adpb_shots = G->ad_plasma_shots;
		// return;
		return;
	}
	// AD_PlasmaCheck("the lightning gun held firing draws its stream", draws >= 60, sprintf("%g drawn in 72 frames", draws));
	t2 = draws >= 60.0f;
	QBUILTIN(qb::sprintf, QSTR(71017, "%g drawn in 72 frames"), draws);
	qc::AD_PlasmaCheck(QSTR(71016, "the lightning gun held firing draws its stream"), t2, QI(F(OFS_RETURN)));
	// AD_PlasmaCheck("it fires no plasma bolts", shots == 0, sprintf("%g bolts", shots));
	t2 = shots == 0.0f;
	QBUILTIN(qb::sprintf, QSTR(71019, "%g bolts"), shots);
	qc::AD_PlasmaCheck(QSTR(71018, "it fires no plasma bolts"), t2, QI(F(OFS_RETURN)));
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
}

// vr_ad_upgrades_test.qc:230
void AD_PlasmaCellTestRun ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_PlasmaCellTestRun, 7);
	float t3 = F(86955); // (read before written on a path: the VM's slot)
	float h, found, side, down, ahead, was, size, before, t0, t1, t2;
	int p, os, cell, r, spent, full;
	glm::vec3 out, v3;
	// entity p = self.owner;
	p = E(G->self)->owner.ofs ();
	// entity os = self;
	os = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// float h = cVR_OffHand;
	h = 0.0f;
	// VR_Test_BeginFlags("adplasma", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags(QSTR(71020, "adplasma"), G->TRUE_);
	// float found = p.offloadportpos != '0 0 0' && VR_Reload_HasMagBox(p, h);
	found = qvne(E(p)->offloadportpos, glm::vec3(0.0f, 0.0f, 0.0f)) && qc::VR_Reload_HasMagBox(p, h);
	// AD_PlasmaCheck("its cell's well is found", found && p.weaponmodel2 == "progs/v_plasma.mdl#vr",
	t0 = found != 0.0f;
	if (QI(t0))
	{
		t0 = QCPP_SEQ(E(p)->weaponmodel2, QSTR(70373, "progs/v_plasma.mdl#vr"));
	}
	t0 = found && t0;
	// sprintf("load point %v, box %g, model %s", p.offloadportpos, VR_Reload_HasMagBox(p, h), p.weaponmodel2));
	F(OFS_RETURN) = qc::VR_Reload_HasMagBox(p, h);
	QBUILTIN(qb::sprintf, QSTR(71022, "load point %v, box %g, model %s"), E(p)->offloadportpos, F(OFS_RETURN), E(p)->weaponmodel2.bits ());
	qc::AD_PlasmaCheck(QSTR(71021, "its cell's well is found"), t0, QI(F(OFS_RETURN)));
	// vector out = VR_Reload_MagOutWay(p, h);
	out = qc::VR_Reload_MagOutWay(p, h);
	// makevectors(VRGetEntHandRot(p, h));
	QBUILTIN(qb::makevectors, (E(p)->handrot * float(h != G->cVR_OffHand)) + (E(p)->offhandrot * float(h == G->cVR_OffHand)));
	// float side = out * v_right, down = out * v_up * -1, ahead = out * v_forward;
	side = qdot(out, G->v_right);
	down = qdot(out, G->v_up) * -1.0f;
	ahead = qdot(out, G->v_forward);
	// AD_PlasmaCheck("the cell leaves out of its inner side", side > 0.8,
	t1 = side > 0.800000012f;
	// sprintf("right %.2f, down %.2f, ahead %.2f", side, down, ahead));
	QBUILTIN(qb::sprintf, QSTR(71024, "right %.2f, down %.2f, ahead %.2f"), side, down, ahead);
	qc::AD_PlasmaCheck(QSTR(71023, "the cell leaves out of its inner side"), t1, QI(F(OFS_RETURN)));
	// float was = VR_Reload_MagIn(p, h);
	was = qc::VR_Reload_MagIn(p, h);
	// entity cell = world;
	cell = G->world.ofs ();
	// if(was)
	if (was != 0.0f)
	{
		// cell = VR_Reload_Eject(p, h, out * 40, -1, "test 141");
		cell = qc::VR_Reload_Eject(p, h, out * 40.0f, -1.0f, QSTR(71025, "test 141"));
	}
	// AD_PlasmaCheck("the cell ejected", was && !VR_Reload_MagIn(p, h) && cell != world, sprintf("was in %g", was));
	t1 = was != 0.0f;
	if (QI(t1))
	{
		t1 = !qc::VR_Reload_MagIn(p, h);
	}
	t1 = (was && t1) && (cell != G->world.ofs ());
	QBUILTIN(qb::sprintf, QSTR(71027, "was in %g"), was);
	qc::AD_PlasmaCheck(QSTR(71026, "the cell ejected"), t1, QI(F(OFS_RETURN)));
	// VR_Reload_PlayerFrame();
	qc::VR_Reload_PlayerFrame();
	// VR_Reload_Take(cVR_MainHand);
	qc::VR_Reload_Take(G->TRUE_);
	// entity r = VR_Carry_Held(p, cVR_MainHand);
	r = qc::VR_Carry_Held(p, G->TRUE_);
	// if(r != world)
	if (r != G->world.ofs ())
	{
		// setorigin(r, r.origin + p.offloadportpos - VR_Reload_RoundRef(r));
		v3 = E(r)->origin + E(p)->offloadportpos;
		v3 = v3 - qc::VR_Reload_RoundRef(r);
		QBUILTIN(qb::setorigin, r, v3);
		// r.vr_ammo_fresh = FALSE;
		Ent (r).set (&qfields::vr_ammo_fresh, 0.0f);
		// VR_Reload_HeldFrame(cVR_MainHand, r);
		qc::VR_Reload_HeldFrame(G->TRUE_, r);
	}
	// AD_PlasmaCheck("a cell brought to its load point goes in", r != world && VR_Reload_MagIn(p, h),
	t1 = r != G->world.ofs () && qc::VR_Reload_MagIn(p, h);
	// sprintf("taken %g", r != world));
	t2 = r != G->world.ofs ();
	QBUILTIN(qb::sprintf, QSTR(71029, "taken %g"), t2);
	qc::AD_PlasmaCheck(QSTR(71028, "a cell brought to its load point goes in"), t1, QI(F(OFS_RETURN)));
	// float size = rint(cvar_hget(cvarh_vr_ad_plasmagun_cell));
	size = qbi::rint(qbi::cvar_hget(G->cvarh_vr_ad_plasmagun_cell));
	// AD_PlasmaCheck("a cell from the pouch holds its size", VR_ClipSizeIn(p, h) == size && VRGetEntWeaponClip(p, h) == size,
	t1 = qc::VR_ClipSizeIn(p, h) == size && qc::VRGetEntWeaponClip(p, h) == size;
	// sprintf("size %g, it holds %g, want %g", VR_ClipSizeIn(p, h), VRGetEntWeaponClip(p, h), size));
	F(OFS_RETURN) = qc::VR_ClipSizeIn(p, h);
	t2 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VRGetEntWeaponClip(p, h);
	QBUILTIN(qb::sprintf, QSTR(71031, "size %g, it holds %g, want %g"), t2, F(OFS_RETURN), size);
	qc::AD_PlasmaCheck(QSTR(71030, "a cell from the pouch holds its size"), t1, QI(F(OFS_RETURN)));
	// entity spent = VR_Reload_Eject(p, h, out * 40, -1, "test 141");
	spent = qc::VR_Reload_Eject(p, h, out * 40.0f, -1.0f, QSTR(71025, "test 141"));
	// float before = p.ammo_cells;
	before = E(p)->ammo_cells;
	// entity full = VR_Reload_MakeRound(WID_LIGHTNING, AID_CELLS, 36, p.offloadportpos, VRGetEntHandRot(p, h));
	full = qc::VR_Reload_MakeRound(11.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 36.0f, E(p)->offloadportpos, (E(p)->handrot * float(h != G->cVR_OffHand)) + (E(p)->offhandrot * float(h == G->cVR_OffHand)));
	// VR_Reload_SeatMagInto(h, full, FALSE);
	qc::VR_Reload_SeatMagInto(h, full, G->cVR_OffHand);
	// spent != world && VRGetEntWeaponClip(p, h) == size && p.ammo_cells == before + 36 - size,
	t2 = spent != G->world.ofs ();
	if (QI(t2))
	{
		t3 = qc::VRGetEntWeaponClip(p, h) == size;
	}
	t2 = (t2 && t3) && E(p)->ammo_cells == ((before + 36.0f) - size);
	// sprintf("it holds %g, the reserve %g (was %g)", VRGetEntWeaponClip(p, h), p.ammo_cells, before));
	F(OFS_RETURN) = qc::VRGetEntWeaponClip(p, h);
	QBUILTIN(qb::sprintf, QSTR(71033, "it holds %g, the reserve %g (was %g)"), F(OFS_RETURN), E(p)->ammo_cells, before);
	qc::AD_PlasmaCheck(QSTR(71032, "a thunderbolt's full cell gives it its size, the rest back"), t2, QI(F(OFS_RETURN)));
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// self = os;
	G->self = Ent (os);
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
}

// vr_ad_upgrades_test.qc:286
void AD_WidowCheck (int xWhat, float xOk, int xGot)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_WidowCheck, 2);
	int ternary;
	// bprint(sprintf("adwidow: %s: %s (%s)\n", xWhat, xOk ? "PASS" : "FAIL", xGot));
	if (xOk != 0.0f)
	{
		ternary = QSTR(53506, "PASS");
	}
	else
	{
		ternary = QSTR(53507, "FAIL");
	}
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(71034, "adwidow: %s: %s (%s)\n"), xWhat, ternary, xGot));
	// VR_Test_Count(xOk);
	qc::VR_Test_Count(xOk);
	// };
}

// vr_ad_upgrades_test.qc:294
void AD_WidowFireRun ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_WidowFireRun, 4);
	float t1 = F(86955); // (read before written on a path: the VM's slot)
	float spinup, d, shots, rate, expect, touching, tube, got, ternary, t0;
	int p, os, pk;
	// entity p = self.owner;
	p = E(G->self)->owner.ofs ();
	// entity os = self;
	os = G->self.ofs ();
	// float spinup = max(0.01, cvar_hget(cvarh_vr_ad_widowmaker_spinup));
	spinup = qbi::max_(0.00999999978f, qbi::cvar_hget(G->cvarh_vr_ad_widowmaker_spinup));
	// if(vr_adwm_phase == 1)
	if (G->vr_adwm_phase == 1.0f)
	{
		// self = p;
		G->self = Ent (p);
		// if(time < vr_adwm_rest)
		if (G->time < G->vr_adwm_rest)
		{
			// AD_WidowmakerSpinFrame(cVR_OffHand, FALSE);
			qc::AD_WidowmakerSpinFrame(G->cVR_OffHand, G->cVR_OffHand);
			// else
			// if(vr_adwm_t0 < 0)
		}
		else
		{
			if (G->vr_adwm_t0 < 0.0f)
			{
				// vr_adwm_t0 = time;
				G->vr_adwm_t0 = G->time;
				// vr_adwm_clip = VRGetEntWeaponClip(p, cVR_OffHand);
				G->vr_adwm_clip = qc::VRGetEntWeaponClip(p, G->cVR_OffHand);
			}
			// AD_WidowmakerSpinFrame(cVR_OffHand, TRUE);
			qc::AD_WidowmakerSpinFrame(G->cVR_OffHand, G->TRUE_);
			// if(time >= p.offhand_attack_finished)
			if (G->time >= E(p)->offhand_attack_finished)
			{
				// W_OffHandAttack();
				qc::W_OffHandAttack();
			}
			// if(VRGetEntWeaponClip(p, cVR_OffHand) < vr_adwm_clip)
			F(OFS_RETURN) = qc::VRGetEntWeaponClip(p, G->cVR_OffHand);
			if (F(OFS_RETURN) < G->vr_adwm_clip)
			{
				// float d = time - vr_adwm_t0;
				d = G->time - G->vr_adwm_t0;
				// AD_WidowCheck("pressed again while still spinning, it fires sooner", d > 0.02 && d < spinup * 0.7,
				t0 = d > 0.0199999996f && d < (spinup * 0.699999988f);
				// sprintf("first shot %g s after the press; from rest %g s (spin-up %g)", d, vr_adwm_first, spinup));
				QBUILTIN(qb::sprintf, QSTR(71036, "first shot %g s after the press; from rest %g s (spin-up %g)"), d, G->vr_adwm_first, spinup);
				qc::AD_WidowCheck(QSTR(71035, "pressed again while still spinning, it fires sooner"), t0, QI(F(OFS_RETURN)));
				// vr_adwm_phase = 2;
				G->vr_adwm_phase = 2.0f;
			}
			// self = os;
		}
		G->self = Ent (os);
		// self.nextthink = time + 0.01;
		t1 = QF(QCPP_ADDRESS(G->self, fld::nextthink, 642387));
		QCPP_STOREP(QI(t1), QI(G->time + 0.00999999978f));
		// if(vr_adwm_phase != 2)
		if (!(G->vr_adwm_phase != 2.0f)) goto s642417;
		// return;
		return;
	}
	// else if(time < vr_adwm_end)
	if (G->time < G->vr_adwm_end)
	{
		// self = p;
		G->self = Ent (p);
		// AD_WidowmakerSpinFrame(cVR_OffHand, TRUE);
		qc::AD_WidowmakerSpinFrame(G->cVR_OffHand, G->TRUE_);
		// if(time >= p.offhand_attack_finished)
		if (G->time >= E(p)->offhand_attack_finished)
		{
			// W_OffHandAttack();
			qc::W_OffHandAttack();
		}
		// if(vr_adwm_first < 0 && VRGetEntWeaponClip(p, cVR_OffHand) < vr_adwm_tube)
		t0 = G->vr_adwm_first < 0.0f;
		if (QI(t0))
		{
			F(OFS_RETURN) = qc::VRGetEntWeaponClip(p, G->cVR_OffHand);
			t1 = F(OFS_RETURN) < G->vr_adwm_tube;
		}
		if (t0 && t1)
		{
			// vr_adwm_first = time - vr_adwm_t0;
			G->vr_adwm_first = G->time - G->vr_adwm_t0;
		}
		// self = os;
		G->self = Ent (os);
		// self.nextthink = time + 0.01;
		game::self ().set (&qfields::nextthink, G->time + 0.00999999978f);
		// return;
		return;
	}
	// if(vr_adwm_phase == 0)
s642417:
	if (G->vr_adwm_phase == 0.0f)
	{
		// float shots = vr_adwm_tube - VRGetEntWeaponClip(p, cVR_OffHand);
		F(OFS_RETURN) = qc::VRGetEntWeaponClip(p, G->cVR_OffHand);
		shots = G->vr_adwm_tube - F(OFS_RETURN);
		// float rate = max(0.02, cvar_hget(cvarh_vr_ad_widowmaker_refire));
		rate = qbi::max_(0.0199999996f, qbi::cvar_hget(G->cvarh_vr_ad_widowmaker_refire));
		// float expect = floor((2 - spinup) / rate) + 1;
		expect = qbi::floor((2.0f - spinup) / rate) + 1.0f;
		// AD_WidowCheck("first shot waits for the barrels: from rest about the spin-up time", vr_adwm_first >= spinup - 0.05 && vr_adwm_first <= spinup + 0.1,
		t0 = G->vr_adwm_first >= (spinup - 0.0500000007f) && G->vr_adwm_first <= (spinup + 0.100000001f);
		// sprintf("%g s after the press, spin-up %g", vr_adwm_first, spinup));
		QBUILTIN(qb::sprintf, QSTR(71038, "%g s after the press, spin-up %g"), G->vr_adwm_first, spinup);
		qc::AD_WidowCheck(QSTR(71037, "first shot waits for the barrels: from rest about the spin-u..."), t0, QI(F(OFS_RETURN)));
		// AD_WidowCheck("full auto: the trigger held 2 s fires a shell each refire after the spin-up", shots >= expect - 1 && shots <= expect + 1,
		t0 = shots >= (expect - 1.0f) && shots <= (expect + 1.0f);
		// sprintf("%g shots, %g expected at %g s; %g left in the tube", shots, expect, rate, VRGetEntWeaponClip(p, cVR_OffHand)));
		F(OFS_RETURN) = qc::VRGetEntWeaponClip(p, G->cVR_OffHand);
		QBUILTIN(qb::sprintf, QSTR(71040, "%g shots, %g expected at %g s; %g left in the tube"), shots, expect, rate, F(OFS_RETURN));
		qc::AD_WidowCheck(QSTR(71039, "full auto: the trigger held 2 s fires a shell each refire af..."), t0, QI(F(OFS_RETURN)));
		// vr_adwm_phase = 1;
		G->vr_adwm_phase = 1.0f;
		// vr_adwm_t0 = -1;
		G->vr_adwm_t0 = -1.0f;
		// vr_adwm_rest = time + 0.3;
		G->vr_adwm_rest = G->time + 0.300000012f;
		// self.nextthink = time + 0.01;
		game::self ().set (&qfields::nextthink, G->time + 0.00999999978f);
		// return;
		return;
	}
	// AD_WidowCheck("its shots come from the tube, not the reserve", p.ammo_shells == vr_adwm_reserve,
	t0 = E(p)->ammo_shells == G->vr_adwm_reserve;
	// sprintf("reserve %g, was %g", p.ammo_shells, vr_adwm_reserve));
	QBUILTIN(qb::sprintf, QSTR(71042, "reserve %g, was %g"), E(p)->ammo_shells, G->vr_adwm_reserve);
	qc::AD_WidowCheck(QSTR(71041, "its shots come from the tube, not the reserve"), t0, QI(F(OFS_RETURN)));
	// self = p;
	G->self = Ent (p);
	// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon(p, G->TRUE_, 0.0f, 0.0f, 0.0f);
	// VRGiveEntWeapon(p, cVR_OffHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon(p, G->cVR_OffHand, 0.0f, 0.0f, 0.0f);
	// p.ammo_shells = 20;
	Ent (p).set (&qfields::ammo_shells, 20.0f);
	// entity pk = spawn();
	pk = QBUILTINI(qb::spawn);
	// pk.classname = "weapon_supershotgun";
	Ent (pk).set (&qfields::classname, game::Str (QSTR(54096, "weapon_supershotgun")));
	// pk.netname = "Widowmaker";
	Ent (pk).set (&qfields::netname, game::Str (QSTR(70372, "Widowmaker")));
	// pk.vr_ad_upgrade = ad_IT_UPGRADE_SSG;
	Ent (pk).set (&qfields::vr_ad_upgrade, G->VR_ATT_DAGGER_);
	// float touching = p.touchinghand;
	touching = E(p)->touchinghand;
	// p.touchinghand = cVR_FakeHand;
	Ent (p).set (&qfields::touchinghand, G->VR_ATT_DAGGER_);
	// self = pk;
	G->self = Ent (pk);
	// other = p;
	G->other = Ent (p);
	// weapon_touch();
	qc::weapon_touch();
	// p.touchinghand = touching;
	Ent (p).set (&qfields::touchinghand, touching);
	// remove(pk);
	QBUILTIN(qb::remove, pk);
	// self = os;
	G->self = Ent (os);
	// float tube = rint(cvar_hget(cvarh_vr_ad_widowmaker_tube));
	tube = qbi::rint(qbi::cvar_hget(G->cvarh_vr_ad_widowmaker_tube));
	// float got = AD_WidowmakerIn(p, cVR_MainHand) ? VRGetEntWeaponClip(p, cVR_MainHand) : -1;
	t0 = qc::AD_WidowmakerIn(p, G->TRUE_) != 0.0f;
	if (QI(t0))
	{
		t0 = qc::VRGetEntWeaponClip(p, G->TRUE_);
		ternary = t0;
	}
	else
	{
		ternary = -1.0f;
	}
	got = ternary;
	// AD_WidowCheck("a pickup comes with its tube full", got == tube,
	t0 = got == tube;
	// sprintf("%g in its tube of %g (-1: no Widowmaker in hand); the reserve 20 -> %g", got, tube, p.ammo_shells));
	QBUILTIN(qb::sprintf, QSTR(71044, "%g in its tube of %g (-1: no Widowmaker in hand); the reserv..."), got, tube, E(p)->ammo_shells);
	qc::AD_WidowCheck(QSTR(71043, "a pickup comes with its tube full"), t0, QI(F(OFS_RETURN)));
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// vr_ad_wspin_test = FALSE;
	G->vr_ad_wspin_test = G->cVR_OffHand;
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
}

// vr_ad_upgrades_test.qc:393
void AD_WidowTubeTestRun ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_WidowTubeTestRun, 7);
	float h, handful, loads, first, lastClip, steps, i, was, t0;
	int t1 = I(86955); // (read before written on a path: the VM's slot)
	int p, os, r;
	glm::vec3 v0;
	// entity p = self.owner;
	p = E(G->self)->owner.ofs ();
	// entity os = self;
	os = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// float h = cVR_OffHand;
	h = 0.0f;
	// VR_Test_BeginFlags("adwidow", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags(QSTR(71045, "adwidow"), G->TRUE_);
	// AD_WidowCheck("its shell port is found", p.offloadportpos != '0 0 0' && p.weaponmodel2 == "progs/v_shot3.mdl#vr",
	t0 = qvne(E(p)->offloadportpos, glm::vec3(0.0f, 0.0f, 0.0f));
	if (QI(t0))
	{
		t1 = QI(QCPP_SEQ(E(p)->weaponmodel2, QSTR(70371, "progs/v_shot3.mdl#vr")));
	}
	t0 = t0 && QF(t1);
	// sprintf("load point %v, model %s", p.offloadportpos, p.weaponmodel2));
	QBUILTIN(qb::sprintf, QSTR(71047, "load point %v, model %s"), E(p)->offloadportpos, E(p)->weaponmodel2.bits ());
	qc::AD_WidowCheck(QSTR(71046, "its shell port is found"), t0, QI(F(OFS_RETURN)));
	// AD_WidowCheck("it loads by hand (never broken open)", VR_Reload_ManualInHand(p, h) && !VR_Reload_SsgBreaks(p, h),
	t0 = qc::VR_Reload_ManualInHand(p, h);
	t1 = QI(t0 != 0.0f);
	if (t1)
	{
		t1 = QI(!qc::VR_Reload_SsgBreaks(p, h));
	}
	t0 = t0 && QF(t1);
	// sprintf("manual %g", VR_Reload_ManualInHand(p, h)));
	F(OFS_RETURN) = qc::VR_Reload_ManualInHand(p, h);
	QBUILTIN(qb::sprintf, QSTR(71049, "manual %g"), F(OFS_RETURN));
	qc::AD_WidowCheck(QSTR(71048, "it loads by hand (never broken open)"), t0, QI(F(OFS_RETURN)));
	// vr_adwm_tube = VR_ClipSizeIn(p, h);
	G->vr_adwm_tube = qc::VR_ClipSizeIn(p, h);
	// AD_WidowCheck("its tube's size", vr_adwm_tube == rint(cvar_hget(cvarh_vr_ad_widowmaker_tube)), sprintf("%g", vr_adwm_tube));
	t0 = G->vr_adwm_tube == qbi::rint(qbi::cvar_hget(G->cvarh_vr_ad_widowmaker_tube));
	QBUILTIN(qb::sprintf, QSTR(54991, "%g"), G->vr_adwm_tube);
	qc::AD_WidowCheck(QSTR(71050, "its tube's size"), t0, QI(F(OFS_RETURN)));
	// float handful = rint(cvar_hget(cvarh_vr_ad_widowmaker_handful));
	handful = qbi::rint(qbi::cvar_hget(G->cvarh_vr_ad_widowmaker_handful));
	// float loads = 0, first = -1, lastClip = 0, steps = 0;
	loads = 0.0f;
	first = -1.0f;
	lastClip = 0.0f;
	steps = 0.0f;
	// for(float i = 0; i < 12 && VRGetEntWeaponClip(p, h) < vr_adwm_tube; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		t0 = i < 12.0f;
		if (QI(t0))
		{
			F(OFS_RETURN) = qc::VRGetEntWeaponClip(p, h);
			t1 = QI(F(OFS_RETURN) < G->vr_adwm_tube);
		}
		if (!(t0 && QF(t1))) break;
		// VR_Reload_PlayerFrame();
		qc::VR_Reload_PlayerFrame();
		// VR_Reload_Take(cVR_MainHand);
		qc::VR_Reload_Take(G->TRUE_);
		// entity r = VR_Carry_Held(p, cVR_MainHand);
		r = qc::VR_Carry_Held(p, G->TRUE_);
		// if(r == world)
		if (r == G->world.ofs ())
		{
			// break;
			break;
		}
		// if(first < 0)
		if (first < 0.0f)
		{
			// first = r.vr_ammo_count;
			first = E(r)->vr_ammo_count;
		}
		// setorigin(r, r.origin + p.offloadportpos - VR_Reload_RoundRef(r));
		v0 = E(r)->origin + E(p)->offloadportpos;
		v0 = v0 - qc::VR_Reload_RoundRef(r);
		QBUILTIN(qb::setorigin, r, v0);
		// r.vr_ammo_fresh = FALSE;
		Ent (r).set (&qfields::vr_ammo_fresh, 0.0f);
		// float was = VRGetEntWeaponClip(p, h);
		was = qc::VRGetEntWeaponClip(p, h);
		// VR_Reload_HeldFrame(cVR_MainHand, r);
		qc::VR_Reload_HeldFrame(G->TRUE_, r);
		// if(VRGetEntWeaponClip(p, h) > was)
		t0 = qc::VRGetEntWeaponClip(p, h) > was;
		if (QI(t0))
		{
			// loads = loads + 1;
			loads = loads + 1.0f;
			// steps = max(steps, VRGetEntWeaponClip(p, h) - was);
			t0 = qc::VRGetEntWeaponClip(p, h) - was;
			steps = qbi::max_(steps, t0);
		}
		// lastClip = VRGetEntWeaponClip(p, h);
		lastClip = qc::VRGetEntWeaponClip(p, h);
		// }
		i = i + 1.0f;
	}
	// AD_WidowCheck("the pouch gives a handful for it", first == handful, sprintf("%g shells, a handful %g", first, handful));
	t0 = first == handful;
	QBUILTIN(qb::sprintf, QSTR(71052, "%g shells, a handful %g"), first, handful);
	qc::AD_WidowCheck(QSTR(71051, "the pouch gives a handful for it"), t0, QI(F(OFS_RETURN)));
	// AD_WidowCheck("a handful at its port goes in at once", steps == handful, sprintf("most in one insert %g", steps));
	t0 = steps == handful;
	QBUILTIN(qb::sprintf, QSTR(71054, "most in one insert %g"), steps);
	qc::AD_WidowCheck(QSTR(71053, "a handful at its port goes in at once"), t0, QI(F(OFS_RETURN)));
	// AD_WidowCheck("its tube fills", lastClip == vr_adwm_tube && loads == ceil(vr_adwm_tube / handful),
	t0 = lastClip == G->vr_adwm_tube;
	if (QI(t0))
	{
		t1 = QI(loads == qbi::ceil(G->vr_adwm_tube / handful));
	}
	t0 = t0 && QF(t1);
	// sprintf("%g of %g after %g inserts", lastClip, vr_adwm_tube, loads));
	QBUILTIN(qb::sprintf, QSTR(71056, "%g of %g after %g inserts"), lastClip, G->vr_adwm_tube, loads);
	qc::AD_WidowCheck(QSTR(71055, "its tube fills"), t0, QI(F(OFS_RETURN)));
	// vr_adwm_tube = VRGetEntWeaponClip(p, h);
	G->vr_adwm_tube = qc::VRGetEntWeaponClip(p, h);
	// vr_adwm_reserve = p.ammo_shells;
	G->vr_adwm_reserve = E(p)->ammo_shells;
	// self = os;
	G->self = Ent (os);
	// vr_adwm_end = time + 2;
	G->vr_adwm_end = G->time + 2.0f;
	// vr_adwm_t0 = time;
	G->vr_adwm_t0 = G->time;
	// vr_adwm_first = -1;
	G->vr_adwm_first = -1.0f;
	// vr_adwm_phase = 0;
	G->vr_adwm_phase = 0.0f;
	// vr_ad_wspin_test = TRUE;
	G->vr_ad_wspin_test = G->TRUE_;
	// self.think = AD_WidowFireRun;
	game::self ().set (&qfields::think, G->AD_WidowFireRun);
	// self.nextthink = time + 0.01;
	game::self ().set (&qfields::nextthink, G->time + 0.00999999978f);
	// };
}

// vr_ad_upgrades_test.qc:455
void AD_PlasmaHitRun ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_PlasmaHitRun, 2);
	float gone;
	int p, os;
	glm::vec3 v0;
	// entity p = self.owner;
	p = E(G->self)->owner.ofs ();
	// if(!vr_adph_frames)
	if (!QI(G->vr_adph_frames))
	{
		// entity os = self;
		os = G->self.ofs ();
		// self = p;
		G->self = Ent (p);
		// makevectors('0 1 0' * p.angles_y);
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->angles.y);
		// ad_launch_plasma(p.origin + v_forward * 72 + '0 0 24', '0 0 -1', ad_CT_PLAYER, max(100, cvar_hget(cvarh_vr_ad_plasmagun_speed)));
		v0 = (E(p)->origin + (G->v_forward * 72.0f)) + glm::vec3(0.0f, 0.0f, 24.0f);
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_ad_plasmagun_speed);
		F(OFS_RETURN) = qbi::max_(100.0f, F(OFS_RETURN));
		qc::ad_launch_plasma(v0, glm::vec3(0.0f, 0.0f, -1.0f), G->AID_PLASMA_, F(OFS_RETURN));
		// vr_adph_ball = ad_newmis;
		G->vr_adph_ball = G->ad_newmis;
		// self = os;
		G->self = Ent (os);
		// bprint(sprintf("adplasmahit: fired, model %s\n", vr_adph_ball.model));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(71057, "adplasmahit: fired, model %s\n"), E(G->vr_adph_ball)->model.bits ()));
	}
	// vr_adph_frames++;
	G->vr_adph_frames = G->vr_adph_frames + 1.0f;
	// float gone = vr_adph_ball.modelindex == 0 || vr_adph_ball.ad_touchedvoid; // (its hit: ad_entity_remove; or removed)
	gone = (E(G->vr_adph_ball)->modelindex == 0.0f) || E(G->vr_adph_ball)->ad_touchedvoid;
	// if(!gone && vr_adph_frames < 216)
	if ((!gone) && (G->vr_adph_frames < 216.0f))
	{
		// self.nextthink = time; // (the next frame)
		game::self ().set (&qfields::nextthink, G->time);
		// return;
		return;
	}
	// VR_Test_Check(gone, sprintf("the ball hit the floor (%g frames)", vr_adph_frames));
	QBUILTIN(qb::sprintf, QSTR(71058, "the ball hit the floor (%g frames)"), G->vr_adph_frames);
	qc::VR_Test_Check(gone, QI(F(OFS_RETURN)));
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
}

// vr_ad_upgrades_test.qc:482
void AD_PlasmaHitStart (int p, float xDelay)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_PlasmaHitStart, 2);
	int t;
	// vr_adph_frames = 0;
	G->vr_adph_frames = 0.0f;
	// entity t = spawn();
	t = QBUILTINI(qb::spawn);
	// t.classname = "vr_adsa_timer";
	Ent (t).set (&qfields::classname, game::Str (QSTR(71059, "vr_adsa_timer")));
	// t.owner = p;
	Ent (t).set (&qfields::owner, Ent (p));
	// t.think = AD_PlasmaHitRun;
	Ent (t).set (&qfields::think, G->AD_PlasmaHitRun);
	// t.nextthink = time + xDelay;
	Ent (t).set (&qfields::nextthink, G->time + xDelay);
	// };
}

// vr_ad_upgrades_test.qc:492
void AD_UpgradesTest (float request, int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_UpgradesTest, 2);
	float t5 = F(86965); // (read before written on a path: the VM's slot)
	float tube, got, ok, t0, t2_77533, t3;
	int os5, os6, t6, os4, w4, e4, ternary, os3, w, e, os2, t2, os, t, t_77530;
	glm::vec3 at4, at, flat, side, v0;
	// if(request == 104)
	if (request == 104.0f)
	{
		// entity os5 = self;
		os5 = G->self.ofs ();
		// self = p;
		G->self = Ent (p);
		// VR_WeaponUtil_EntAddWeapon(p, WID_LIGHTNING);
		qc::VR_WeaponUtil_EntAddWeapon(p, 11.0f);
		// VRGiveEntWeapon(p, cVR_MainHand, WID_LIGHTNING, 0, WeaponIdToBaseClipSize(WID_LIGHTNING));
		F(OFS_RETURN) = qc::WeaponIdToBaseClipSize(11.0f);
		qc::VRGiveEntWeapon(p, G->TRUE_, 11.0f, 0.0f, F(OFS_RETURN));
		// p.weaponinst.wi_adup = ad_IT_UPGRADE_LG;
		Ent (E(p)->weaponinst).set (&qfields::wi_adup, G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// p.weaponmodel = WeaponIdToModel(WID_LIGHTNING, 0); // (AD_SyncWeaponModels: the upgraded one)
		I(OFS_RETURN) = qc::WeaponIdToModel(11.0f, 0.0f);
		Ent (p).set (&qfields::weaponmodel, game::Str (I(OFS_RETURN)));
		// p.ammo_cells = 100;
		Ent (p).set (&qfields::ammo_cells, 100.0f);
		// AD_SyncWeaponModels(p);
		qc::AD_SyncWeaponModels(p);
		// self = os5;
		G->self = Ent (os5);
		// bprint(sprintf("adplasmahit: the Plasma Gun in the main hand, model %s\n", p.weaponmodel));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(71060, "adplasmahit: the Plasma Gun in the main hand, model %s\n"), E(p)->weaponmodel.bits ()));
		// return;
		return;
	}
	// if(request == 106)
	if (request == 106.0f)
	{
		// entity os6 = self;
		os6 = G->self.ofs ();
		// self = p;
		G->self = Ent (p);
		// VR_WeaponUtil_EntAddWeapon(p, WID_LIGHTNING);
		qc::VR_WeaponUtil_EntAddWeapon(p, 11.0f);
		// VRGiveEntWeapon(p, cVR_MainHand, WID_LIGHTNING, 0, WeaponIdToBaseClipSize(WID_LIGHTNING));
		F(OFS_RETURN) = qc::WeaponIdToBaseClipSize(11.0f);
		qc::VRGiveEntWeapon(p, G->TRUE_, 11.0f, 0.0f, F(OFS_RETURN));
		// p.weaponinst.wi_adup = ad_IT_UPGRADE_LG;
		Ent (E(p)->weaponinst).set (&qfields::wi_adup, G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// p.weaponmodel = WeaponIdToModel(WID_LIGHTNING, 0); // (AD_SyncWeaponModels: the upgraded one)
		I(OFS_RETURN) = qc::WeaponIdToModel(11.0f, 0.0f);
		Ent (p).set (&qfields::weaponmodel, game::Str (I(OFS_RETURN)));
		// p.ammo_cells = 100;
		Ent (p).set (&qfields::ammo_cells, 100.0f);
		// AD_SyncWeaponModels(p);
		qc::AD_SyncWeaponModels(p);
		// VR_Scene_HoldGiven(p, cVR_MainHand);
		qc::VR_Scene_HoldGiven(p, G->TRUE_);
		// self = os6;
		G->self = Ent (os6);
		// VR_Test_BeginFlags("adplasmabolt", VR_TEST_LOUD);
		qc::VR_Test_BeginFlags(QSTR(71061, "adplasmabolt"), G->TRUE_);
		// vr_adpb_phase = 0;
		G->vr_adpb_phase = 0.0f;
		// vr_adpb_frames = 0;
		G->vr_adpb_frames = 0.0f;
		// vr_adpb_waited = 0;
		G->vr_adpb_waited = 0.0f;
		// vr_adpb_draws = vr_lg_trail_draws;
		G->vr_adpb_draws = G->vr_lg_trail_draws;
		// vr_adpb_shots = ad_plasma_shots;
		G->vr_adpb_shots = G->ad_plasma_shots;
		// entity t6 = spawn();
		t6 = QBUILTINI(qb::spawn);
		// t6.classname = "vr_adsa_timer";
		Ent (t6).set (&qfields::classname, game::Str (QSTR(71059, "vr_adsa_timer")));
		// t6.owner = p;
		Ent (t6).set (&qfields::owner, Ent (p));
		// t6.think = AD_PlasmaBoltTestRun;
		Ent (t6).set (&qfields::think, G->AD_PlasmaBoltTestRun);
		// t6.nextthink = time + 0.001;
		Ent (t6).set (&qfields::nextthink, G->time + 0.00100000005f);
		// bprint(sprintf("adplasmabolt: the Plasma Gun in the main hand (model %s); hold the trigger\n", p.weaponmodel));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(71062, "adplasmabolt: the Plasma Gun in the main hand (model %s); ho..."), E(p)->weaponmodel.bits ()));
		// return;
		return;
	}
	// if(request == 105)
	if (request == 105.0f)
	{
		// VR_Test_BeginFlags("adplasmahit", VR_TEST_LOUD);
		qc::VR_Test_BeginFlags(QSTR(71063, "adplasmahit"), G->TRUE_);
		// VR_Test_Check(VRGetEntWeapon(p, cVR_MainHand) == WID_LIGHTNING && (p.weaponinst.wi_adup & ad_IT_UPGRADE_LG) &&
		t0 = E(p)->weapon;
		t3 = t0 + (E(p)->weapon2 * 0.0f);
		t2_77533 = t3 == 11.0f;
		if (QI(t2_77533))
		{
			t3 = (float)((int)E(E(p)->weaponinst)->wi_adup & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		}
		t2_77533 = t2_77533 && t3;
		if (QI(t2_77533))
		{
			// p.weaponmodel == "progs/v_plasma.mdl#vr", sprintf("the Plasma Gun still in the main hand (weapon %g, model %s)",
			t3 = QCPP_SEQ(E(p)->weaponmodel, QSTR(70373, "progs/v_plasma.mdl#vr"));
		}
		t2_77533 = t2_77533 && t3;
		// VRGetEntWeapon(p, cVR_MainHand), p.weaponmodel));
		t3 = E(p)->weapon;
		QBUILTIN(qb::sprintf, QSTR(71064, "the Plasma Gun still in the main hand (weapon %g, model %s)"), t3 + (E(p)->weapon2 * 0.0f), E(p)->weaponmodel.bits ());
		qc::VR_Test_Check(t2_77533, QI(F(OFS_RETURN)));
		// AD_PlasmaHitStart(p, 0);
		qc::AD_PlasmaHitStart(p, 0.0f);
		// return;
		return;
	}
	// if(request == 103)
	if (request == 103.0f)
	{
		// VR_Test_BeginFlags("adplasmahit", VR_TEST_LOUD);
		qc::VR_Test_BeginFlags(QSTR(71063, "adplasmahit"), G->TRUE_);
		// makevectors('0 1 0' * p.angles_y);
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->angles.y);
		// entity os4 = self;
		os4 = G->self.ofs ();
		// self = spawn();
		G->self = Ent (QBUILTINI(qb::spawn));
		// setorigin(self, p.origin + v_forward * 48 - v_right * 32 + '0 0 16');
		v0 = E(p)->origin + (G->v_forward * 48.0f);
		QBUILTIN(qb::setorigin, G->self, (v0 - (G->v_right * 32.0f)) + glm::vec3(0.0f, 0.0f, 16.0f));
		// vector at4 = self.origin;
		at4 = E(G->self)->origin;
		// toolgun_upgrade_lg();
		qc::toolgun_upgrade_lg();
		// self = os4;
		G->self = Ent (os4);
		// entity w4 = world;
		w4 = G->world.ofs ();
		// for(entity e4 = nextent(world); e4; e4 = nextent(e4))
		e4 = QBUILTINI(qb::nextent, G->world);
		for (;;)
		{
			frame.loop (1);
			if (!e4) break;
			// if(e4 != p && e4.weaponinst != world && e4.weaponinst.wi_adup && vlen(e4.origin - at4) < 64)
			t2_77533 = e4 != p;
			if (QI(t2_77533))
			{
				t5 = E(e4)->weaponinst != G->world;
			}
			t2_77533 = t2_77533 && t5;
			if (QI(t2_77533))
			{
				t5 = E(E(e4)->weaponinst)->wi_adup;
			}
			t2_77533 = t2_77533 && t5;
			if (QI(t2_77533))
			{
				t5 = qbi::vlen(E(e4)->origin - at4) < 64.0f;
			}
			if (t2_77533 && t5)
			{
				// w4 = e4;
				w4 = e4;
			}
			// }
			e4 = QBUILTINI(qb::nextent, e4);
		}
		// VR_Test_Check(w4 != world && w4.model == "progs/v_plasma.mdl#vr", sprintf("the toolgun's Plasma Gun laid, model %s",
		t2_77533 = w4 != G->world.ofs ();
		if (QI(t2_77533))
		{
			t5 = QCPP_SEQ(E(w4)->model, QSTR(70373, "progs/v_plasma.mdl#vr"));
		}
		t2_77533 = t2_77533 && t5;
		// w4 != world ? w4.model : "(none)"));
		if (w4 != G->world.ofs ())
		{
			ternary = E(w4)->model.id ();
		}
		else
		{
			ternary = QSTR(71066, "(none)");
		}
		QBUILTIN(qb::sprintf, QSTR(71065, "the toolgun's Plasma Gun laid, model %s"), ternary);
		qc::VR_Test_Check(t2_77533, QI(F(OFS_RETURN)));
		// AD_PlasmaHitStart(p, 0.05);
		qc::AD_PlasmaHitStart(p, 0.0500000007f);
		// return;
		return;
	}
	// if(request == 148)
	if (request == 148.0f)
	{
		// makevectors(p.angles);
		QBUILTIN(qb::makevectors, E(p)->angles);
		// entity os3 = self;
		os3 = G->self.ofs ();
		// self = spawn();
		G->self = Ent (QBUILTINI(qb::spawn));
		// setorigin(self, p.origin + v_forward * 64 + '0 0 16');
		QBUILTIN(qb::setorigin, G->self, (E(p)->origin + (G->v_forward * 64.0f)) + glm::vec3(0.0f, 0.0f, 16.0f));
		// vector at = self.origin;
		at = E(G->self)->origin;
		// toolgun_upgrade_ssg();
		qc::toolgun_upgrade_ssg();
		// self = os3;
		G->self = Ent (os3);
		// entity w = world; // (the weapon laid there: the newest with an upgraded record near it)
		w = G->world.ofs ();
		// for(entity e = nextent(world); e; e = nextent(e))
		e = QBUILTINI(qb::nextent, G->world);
		for (;;)
		{
			frame.loop (1);
			if (!e) break;
			// if(e != p && e.weaponinst != world && e.weaponinst.wi_adup && vlen(e.origin - at) < 64)
			t2_77533 = e != p;
			if (QI(t2_77533))
			{
				t5 = E(e)->weaponinst != G->world;
			}
			t2_77533 = t2_77533 && t5;
			if (QI(t2_77533))
			{
				t5 = E(E(e)->weaponinst)->wi_adup;
			}
			t2_77533 = t2_77533 && t5;
			if (QI(t2_77533))
			{
				t5 = qbi::vlen(E(e)->origin - at) < 64.0f;
			}
			if (t2_77533 && t5)
			{
				// w = e;
				w = e;
			}
			// }
			e = QBUILTINI(qb::nextent, e);
		}
		// float tube = rint(cvar_hget(cvarh_vr_ad_widowmaker_tube));
		tube = qbi::rint(qbi::cvar_hget(G->cvarh_vr_ad_widowmaker_tube));
		// float got = -1;
		got = -1.0f;
		// if(w != world)
		if (w != G->world.ofs ())
		{
			// got = w.weaponinst.wi_clip;
			got = E(E(w)->weaponinst)->wi_clip;
		}
		// float ok = (w != world) && AD_Widowmaker(w.weaponinst) && (got == tube);
		t2_77533 = w != G->world.ofs ();
		if (QI(t2_77533))
		{
			F(OFS_RETURN) = qc::AD_Widowmaker(QI(E(w)->weaponinst.bits ()));
		}
		ok = (t2_77533 && F(OFS_RETURN)) && (got == tube);
		// AD_WidowCheck("the toolgun's Widowmaker comes loaded", ok, sprintf("%g of %g", got, tube));
		QBUILTIN(qb::sprintf, QSTR(71068, "%g of %g"), got, tube);
		qc::AD_WidowCheck(QSTR(71067, "the toolgun's Widowmaker comes loaded"), ok, QI(F(OFS_RETURN)));
		// return;
		return;
	}
	// if(request == 149)
	if (request == 149.0f)
	{
		// entity os2 = self;
		os2 = G->self.ofs ();
		// self = p;
		G->self = Ent (p);
		// VR_WeaponUtil_EntAddWeapon(p, WID_SUPER_SHOTGUN);
		qc::VR_WeaponUtil_EntAddWeapon(p, 5.0f);
		// VRGiveEntWeapon(p, cVR_OffHand, WID_SUPER_SHOTGUN, 0, 0);
		qc::VRGiveEntWeapon(p, G->cVR_OffHand, 5.0f, 0.0f, 0.0f);
		// p.weaponinst2.wi_adup = ad_IT_UPGRADE_SSG;
		Ent (E(p)->weaponinst2).set (&qfields::wi_adup, G->VR_ATT_DAGGER_);
		// p.weaponmodel2 = WeaponIdToModel(WID_SUPER_SHOTGUN, 0);
		I(OFS_RETURN) = qc::WeaponIdToModel(5.0f, 0.0f);
		Ent (p).set (&qfields::weaponmodel2, game::Str (I(OFS_RETURN)));
		// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
		qc::VRGiveEntWeapon(p, G->TRUE_, 0.0f, 0.0f, 0.0f);
		// p.ammo_shells = 100;
		Ent (p).set (&qfields::ammo_shells, 100.0f);
		// AD_SyncWeaponModels(p);
		qc::AD_SyncWeaponModels(p);
		// VR_Scene_HoldGiven(p, cVR_OffHand); // (held, the mock's grip unpressed: else let go its first frame, grip mode 0)
		qc::VR_Scene_HoldGiven(p, G->cVR_OffHand);
		// self = os2;
		G->self = Ent (os2);
		// entity t2 = spawn();
		t2 = QBUILTINI(qb::spawn);
		// t2.classname = "vr_adsa_timer";
		Ent (t2).set (&qfields::classname, game::Str (QSTR(71059, "vr_adsa_timer")));
		// t2.owner = p;
		Ent (t2).set (&qfields::owner, Ent (p));
		// t2.think = AD_WidowTubeTestRun;
		Ent (t2).set (&qfields::think, G->AD_WidowTubeTestRun);
		// t2.nextthink = time + 0.5;
		Ent (t2).set (&qfields::nextthink, G->time + 0.5f);
		// bprint("adwidow: the Widowmaker in the off hand, empty; the checks in 0.5 s\n");
		QBUILTIN(qb::bprint, QSTR(71069, "adwidow: the Widowmaker in the off hand, empty; the checks i..."));
		// return;
		return;
	}
	// if(request == 141)
	if (request == 141.0f)
	{
		// entity os = self;
		os = G->self.ofs ();
		// self = p;
		G->self = Ent (p);
		// VR_WeaponUtil_EntAddWeapon(p, WID_LIGHTNING);
		qc::VR_WeaponUtil_EntAddWeapon(p, 11.0f);
		// VRGiveEntWeapon(p, cVR_OffHand, WID_LIGHTNING, 0, WeaponIdToBaseClipSize(WID_LIGHTNING));
		F(OFS_RETURN) = qc::WeaponIdToBaseClipSize(11.0f);
		qc::VRGiveEntWeapon(p, G->cVR_OffHand, 11.0f, 0.0f, F(OFS_RETURN));
		// p.weaponinst2.wi_adup = ad_IT_UPGRADE_LG;
		Ent (E(p)->weaponinst2).set (&qfields::wi_adup, G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// p.weaponmodel2 = WeaponIdToModel(WID_LIGHTNING, 0); // (AD_SyncWeaponModels: the upgraded one)
		I(OFS_RETURN) = qc::WeaponIdToModel(11.0f, 0.0f);
		Ent (p).set (&qfields::weaponmodel2, game::Str (I(OFS_RETURN)));
		// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
		qc::VRGiveEntWeapon(p, G->TRUE_, 0.0f, 0.0f, 0.0f);
		// p.ammo_cells = 100;
		Ent (p).set (&qfields::ammo_cells, 100.0f);
		// AD_SyncWeaponModels(p);
		qc::AD_SyncWeaponModels(p);
		// VR_Scene_HoldGiven(p, cVR_OffHand); // (held, the mock's grip unpressed: else let go its first frame, grip mode 0)
		qc::VR_Scene_HoldGiven(p, G->cVR_OffHand);
		// self = os;
		G->self = Ent (os);
		// entity t = spawn();
		t = QBUILTINI(qb::spawn);
		// t.classname = "vr_adsa_timer";
		Ent (t).set (&qfields::classname, game::Str (QSTR(71059, "vr_adsa_timer")));
		// t.owner = p;
		Ent (t).set (&qfields::owner, Ent (p));
		// t.think = AD_PlasmaCellTestRun;
		Ent (t).set (&qfields::think, G->AD_PlasmaCellTestRun);
		// t.nextthink = time + 0.5;
		Ent (t).set (&qfields::nextthink, G->time + 0.5f);
		// bprint("adplasma: the Plasma Gun in the off hand; the checks in 0.5 s\n");
		QBUILTIN(qb::bprint, QSTR(71070, "adplasma: the Plasma Gun in the off hand; the checks in 0.5 ..."));
		// return;
		return;
	}
	// if(request != 140)
	if (request != 140.0f)
	{
		// return;
		return;
	}
	// makevectors('0 1 0' * p.angles_y);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->angles.y);
	// vector flat = v_forward;
	flat = G->v_forward;
	// vector side = v_right;
	side = G->v_right;
	// vr_adsa_z1 = AD_TestSpawn("monster_zombie", ad_monster_zombie, p.origin + flat * 96 - side * 48);
	v0 = E(p)->origin + (flat * 96.0f);
	G->vr_adsa_z1 = Ent (qc::AD_TestSpawn(QSTR(53635, "monster_zombie"), G->ad_monster_zombie.num (), v0 - (side * 48.0f)));
	// vr_adsa_z2 = AD_TestSpawn("monster_zombie", ad_monster_zombie, p.origin + flat * 96 + side * 48);
	v0 = E(p)->origin + (flat * 96.0f);
	G->vr_adsa_z2 = Ent (qc::AD_TestSpawn(QSTR(53635, "monster_zombie"), G->ad_monster_zombie.num (), v0 + (side * 48.0f)));
	// vr_adsa_z3 = AD_TestSpawn("monster_zombie", ad_monster_zombie, p.origin + flat * 160);
	G->vr_adsa_z3 = Ent (qc::AD_TestSpawn(QSTR(53635, "monster_zombie"), G->ad_monster_zombie.num (), E(p)->origin + (flat * 160.0f)));
	// vr_adsa_k = AD_TestSpawn("monster_knight", ad_monster_knight, p.origin + flat * 224);
	G->vr_adsa_k = Ent (qc::AD_TestSpawn(QSTR(53524, "monster_knight"), G->ad_monster_knight.num (), E(p)->origin + (flat * 224.0f)));
	// entity t = spawn();
	t_77530 = QBUILTINI(qb::spawn);
	// t.classname = "vr_adsa_timer";
	Ent (t_77530).set (&qfields::classname, game::Str (QSTR(71059, "vr_adsa_timer")));
	// t.owner = p;
	Ent (t_77530).set (&qfields::owner, Ent (p));
	// t.think = AD_ShadowAxeTestRun;
	Ent (t_77530).set (&qfields::think, G->AD_ShadowAxeTestRun);
	// t.nextthink = time + 2;
	Ent (t_77530).set (&qfields::nextthink, G->time + 2.0f);
	// bprint("adshadowaxe: three AD zombies and an AD knight ahead; the checks in 2 s\n");
	QBUILTIN(qb::bprint, QSTR(71071, "adshadowaxe: three AD zombies and an AD knight ahead; the ch..."));
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArraySet_holstered ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_holstered (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArrayGet_holstered ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_holstered (F(OFS_PARM0));
}
void ArrayGet_holstered_25006 ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_holstered_25006 (F(OFS_PARM0));
}
void AD_ShadowAxeCheck ()
{
	float *const qg = qcvm->globals;
	qc::AD_ShadowAxeCheck (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void AD_PlasmaCheck ()
{
	float *const qg = qcvm->globals;
	qc::AD_PlasmaCheck (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void AD_ShadowAxeGive ()
{
	float *const qg = qcvm->globals;
	qc::AD_ShadowAxeGive (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void AD_ShadowAxeBlow ()
{
	float *const qg = qcvm->globals;
	qc::AD_ShadowAxeBlow (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void AD_ShadowAxeGone ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::AD_ShadowAxeGone (I(OFS_PARM0));
}
void AD_ShadowAxeTestRun ()
{
	float *const qg = qcvm->globals;
	qc::AD_ShadowAxeTestRun ();
	QCPP_DONEG();
}
void AD_PlasmaBoltTestRun ()
{
	float *const qg = qcvm->globals;
	qc::AD_PlasmaBoltTestRun ();
	QCPP_DONEG();
}
void AD_PlasmaCellTestRun ()
{
	float *const qg = qcvm->globals;
	qc::AD_PlasmaCellTestRun ();
	QCPP_DONEG();
}
void AD_WidowCheck ()
{
	float *const qg = qcvm->globals;
	qc::AD_WidowCheck (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void AD_WidowFireRun ()
{
	float *const qg = qcvm->globals;
	qc::AD_WidowFireRun ();
	QCPP_DONEG();
}
void AD_WidowTubeTestRun ()
{
	float *const qg = qcvm->globals;
	qc::AD_WidowTubeTestRun ();
	QCPP_DONEG();
}
void AD_PlasmaHitRun ()
{
	float *const qg = qcvm->globals;
	qc::AD_PlasmaHitRun ();
	QCPP_DONEG();
}
void AD_PlasmaHitStart ()
{
	float *const qg = qcvm->globals;
	qc::AD_PlasmaHitStart (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void AD_UpgradesTest ()
{
	float *const qg = qcvm->globals;
	qc::AD_UpgradesTest (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
