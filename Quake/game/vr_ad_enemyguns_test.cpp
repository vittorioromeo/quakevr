// vr_ad_enemyguns_test.cpp -- the game code of QuakeC's vr_ad_enemyguns_test.qc, as C++ (converted at the source switch, 2026-11-29:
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
constexpr int parm0 = 4;
constexpr int parm1 = 7;
constexpr int parm2 = 10;
constexpr int world = 30;
constexpr int parm3 = 13;
constexpr int self = 28;
constexpr int cVR_MainHand = 617;
constexpr int classname = 188;
constexpr int time = 31;
constexpr int parm4 = 16;
constexpr int return_ = 1;
constexpr int parm5 = 19;
constexpr int cvarh_vr_ad_mounted = 1466;
constexpr int vr_adfred_step = 36159;
constexpr int vr_adfred_ok = 36160;
constexpr int vr_adfred_gib = 36161;
constexpr int VR_ADFred_Think = 36164;
constexpr int cVR_OffHand = 616;
constexpr int vr_adxb_step = 36151;
constexpr int vr_adxb_ok = 36152;
constexpr int cvarh_vr_weapon_grip_mode = 3725;
constexpr int vr_adxb_grip = 36153;
constexpr int VR_ADXbow_Think = 36158;
constexpr int cvarh_vr_ad_upgrades = 1479;
constexpr int cvarh_vr_ad_everywhere = 1463;
constexpr int cvarh_vr_ad_rules = 1476;
constexpr int vr_test_fail = 4009;
constexpr int cvarh_vr_test_spawn_dist = 3668;
constexpr int v_forward = 59;
constexpr int FL_MONSTER_ = 622;
constexpr int cvarh_vr_test_spawn = 3666;
constexpr int parm6 = 22;
constexpr int parm7 = 25;
constexpr int flags = 236;
constexpr int ad_CT_MONPYRO = 25194;
constexpr int ad_CT_MONFUMIGATOR = 25195;
constexpr int ad_CT_MONARMYPLASMA = 25144;
constexpr int ad_CT_MONELIMATOR = 25146;
constexpr int ad_CT_MONCENTURION = 25196;
constexpr int FL_ONGROUND_ = 626;
constexpr int ad_SPEED_PLASMA = 19751;
constexpr int ad_newmis = 23894;
constexpr int vr_adgun_t90_phase = 36118;
constexpr int vr_adgun_test_step = 36115;
constexpr int vr_adgun_test_grip = 36117;
constexpr int VR_ADGun_ShotsTestThink = 36150;
constexpr int vr_adgun_test_index = 36114;
constexpr int VR_ADGun_TestThink = 36140;
constexpr int ad_CT_MONARMYROCKET = 25142;
constexpr int ad_CT_MONARMYGRENADE = 25143;
constexpr int ad_CT_MONDEFENDER = 25145;
constexpr int vr_grip_sticky_test = 925;
constexpr int cvarh_vr_adgun_drops = 1491;
constexpr int mapname = 34;
constexpr int vr_adgun_t73_fly = 36147;
constexpr int vr_adgun_t73_mon = 36141;
constexpr int vr_adgun_t73_phase = 36142;
constexpr int VR_ADGun_FxTestThink = 36149;
constexpr int activator = 682;
} // namespace g
namespace fld
{
constexpr int health = 48;
constexpr int classname = 28;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int takedamage = 59;
constexpr int th_pain = 467;
constexpr int th_die = 468;
constexpr int flags = 76;
constexpr int attack_finished = 475;
constexpr int nextthink = 46;
constexpr int velocity = 16;
constexpr int ammo_rockets = 56;
constexpr int owner = 95;
constexpr int avelocity = 22;
constexpr int angles = 19;
constexpr int touch = 42;
constexpr int think = 44;
constexpr int vr_adgun_wid = 3951;
constexpr int weapon = 50;
constexpr int enemy = 75;
constexpr int holsterweapon0 = 141;
constexpr int holsterweaponflags0 = 153;
constexpr int holsterweaponinst0 = 131;
constexpr int holsterweaponmodel0 = 147;
constexpr int holsterweapon2 = 143;
constexpr int holsterweaponflags2 = 155;
constexpr int holsterweaponinst2 = 133;
constexpr int holsterweaponmodel2 = 149;
constexpr int wi_clip = 138;
constexpr int angles_y = 20;
constexpr int mh_thing = 1181;
constexpr int mh_wid = 1182;
constexpr int mh_free = 1324;
constexpr int mh_n = 1183;
constexpr int mh_pgrip = 1268;
constexpr int mh_grip = 1265;
constexpr int mh_far = 1271;
constexpr int mh_hd_hi = 1241;
constexpr int carry_player = 1096;
constexpr int netname = 74;
constexpr int model = 29;
constexpr int weapon2 = 125;
constexpr int weaponflags = 124;
constexpr int weaponflags2 = 128;
constexpr int vr_drop_born = 687;
constexpr int wi_adup = 716;
constexpr int weaponinst = 129;
constexpr int weaponmodel = 51;
constexpr int holsterweapon3 = 144;
constexpr int holsterweaponflags3 = 156;
constexpr int holsterweaponinst3 = 134;
constexpr int holsterweaponmodel3 = 150;
constexpr int ammo_shells = 54;
constexpr int ammo_cells = 57;
constexpr int v_viewangle_y = 108;
constexpr int origin = 10;
constexpr int modelindex = 0;
constexpr int absmin = 1;
constexpr int absmax = 4;
constexpr int ad_classtype = 3226;
constexpr int velocity_z = 18;
constexpr int vr_adpoison = 3958;
constexpr int size = 39;
constexpr int use = 43;
constexpr int targetname = 91;
} // namespace fld
namespace qb
{
constexpr int sprintf = 65;
constexpr int error = 9;
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int setorigin = 3;
constexpr int bprint = 21;
constexpr int ftos = 23;
constexpr int cvar_set = 49;
constexpr int remove = 14;
constexpr int find = 17;
constexpr int vectoangles = 44;
constexpr int makevectors = 2;
constexpr int nextent = 41;
constexpr int traceline = 15;
constexpr int hitmodel_segment = 210;
} // namespace qb
} // namespace

namespace qc
{

// vr_ad_enemyguns_test.qc:1245
void ArrayGet_wids_24994 (float __indexg)
{
	QCPP_ENTERF(24994, 2);
	constexpr int l_wids = 77491;
	// float wids[3];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG(l_wids); return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG(l_wids + 1); return;
		}
		if (__indexg < 3.0f)
		{
			QCPP_RETURNG(l_wids + 2); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76581, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 3.0f));
	QCPP_RETURNG(l_wids + 2); return;
}


// vr_ad_enemyguns_test.qc:5
void VR_ADGun_TestTargetPain (int, float)
{
	QCPP_ENTERF(19665, 1);
	// void(entity attacker, float damage) VR_ADGun_TestTargetPain = {};
	QCPP_LEAVE(); return;
}

// vr_ad_enemyguns_test.qc:7
void VR_ADGun_TestTargetDie ()
{
	QCPP_ENTERF(19666, 3);
	// void() VR_ADGun_TestTargetDie = { self.health = 100000; };
	QSETF(G->self, fld::health, 630833, 100000.0f);
	QCPP_LEAVE(); return;
}

// vr_ad_enemyguns_test.qc:11
void VR_ADGun_TestPlace (int p, float xDist)
{
	QCPP_ENTERF(19667, 3);
	int t, oldSelf;
	glm::vec3 at, v3, v4;
	// entity t = vr_adgun_test_target;
	t = G->vr_adgun_test_target;
	// if(t == world)
	if (t == G->world)
	{
		// t = spawn();
		t = QBUILTINI(qb::spawn);
		// t.classname = "vr_adgun_target";
		QSETI(t, fld::classname, 630841, QSTR(70661, "vr_adgun_target"));
		// t.solid = SOLID_SLIDEBOX;
		QSETF(t, fld::solid, 630843, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// t.movetype = MOVETYPE_NONE;
		QSETF(t, fld::movetype, 630845, 0.0f);
		// t.takedamage = DAMAGE_AIM;
		QSETF(t, fld::takedamage, 630847, G->VR_ATT_DAGGER_);
		// t.th_pain = VR_ADGun_TestTargetPain;
		QSETI(t, fld::th_pain, 630849, G->VR_ADGun_TestTargetPain);
		// t.th_die = VR_ADGun_TestTargetDie;
		QSETI(t, fld::th_die, 630851, G->VR_ADGun_TestTargetDie);
		// t.flags = 0; // (not a monster: the monsters' hooks would want its AI)
		QSETF(t, fld::flags, 630853, 0.0f);
		// setmodel(t, "progs/player.mdl");
		QBUILTIN(qb::setmodel, t, QSTR(55475, "progs/player.mdl"));
		// setsize(t, '-16 -16 -24', '16 16 32');
		QBUILTIN(qb::setsize, t, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 32.0f));
		// vr_adgun_test_target = t;
		G->vr_adgun_test_target = t;
	}
	// t.health = 100000;
	QSETF(t, fld::health, 630863, 100000.0f);
	// entity oldSelf = self;
	oldSelf = G->self;
	// self = p;
	G->self = p;
	// vector at = VRGetMuzzlePos(cVR_MainHand) + VRGetWeaponFireRotFwd(cVR_MainHand) * xDist;
	v3 = (E(G->self)->muzzlepos * 1.0f) + (E(G->self)->offmuzzlepos * 0.0f);
	v4 = qc::VRGetWeaponFireRotFwd(G->TRUE_) * xDist;
	at = v3 + v4;
	// self = oldSelf;
	G->self = oldSelf;
	// setorigin(t, at - '0 0 4');
	QBUILTIN(qb::setorigin, t, at - glm::vec3(0.0f, 0.0f, 4.0f));
	// };
	QCPP_LEAVE(); return;
}

// vr_ad_enemyguns_test.qc:36
void VR_ADGun_TestThink ()
{
	QCPP_ENTERF(19668, 5);
	float t0 = F(77491); // (read before written on a path: the VM's slot)
	float t3 = F(86712); // (read before written on a path: the VM's slot)
	float wid, ternary, clip, dealt, ok, t2;
	int p, oldSelf, model, ternary_77490;
	// entity p = self.owner;
	p = E(G->self)->owner;
	// float wid = WID_ADROCKET + vr_adgun_test_index;
	wid = 20.0f + G->vr_adgun_test_index;
	// entity oldSelf = self;
	oldSelf = G->self;
	// if(vr_adgun_test_step == 0)
	if (G->vr_adgun_test_step == 0.0f)
	{
		// self = p;
		G->self = p;
		// VR_ADGun_Ensure(wid);
		qc::VR_ADGun_Ensure(wid);
		// VR_WeaponUtil_EntAddWeapon(self, wid);
		qc::VR_WeaponUtil_EntAddWeapon(G->self, wid);
		// VRGiveEntWeapon(self, cVR_MainHand, wid, 0, WeaponIdToBaseClipSize(wid));
		F(OFS_RETURN) = qc::WeaponIdToBaseClipSize(wid);
		qc::VRGiveEntWeapon(G->self, G->TRUE_, wid, 0.0f, F(OFS_RETURN));
		// W_SetCurrentAmmoFor(cVR_MainHand);
		qc::W_SetCurrentAmmoFor(G->TRUE_);
		// self = oldSelf;
		G->self = oldSelf;
		// vr_adgun_test_clip = VRGetEntWeaponClip(p, cVR_MainHand);
		G->vr_adgun_test_clip = qc::VRGetEntWeaponClip(p, G->TRUE_);
		// VR_ADGun_TestPlace(p, (wid == WID_ADPYRO || wid == WID_ADFUMIGATOR) ? 90 : 160);
		t0 = wid == 27.0f;
		if ((wid == 26.0f) || t0)
		{
			ternary = 90.0f;
		}
		else
		{
			ternary = 160.0f;
		}
		qc::VR_ADGun_TestPlace(p, ternary);
		// vr_adgun_hits = 0;
		G->vr_adgun_hits = 0.0f;
	}
	// if(vr_adgun_test_step <= 5 && (vr_adgun_test_step == 0 || wid == WID_ADPYRO || wid == WID_ADFUMIGATOR))
	t2 = G->vr_adgun_test_step <= 5.0f;
	if (QI(t2))
	{
		t0 = (G->vr_adgun_test_step == 0.0f) || (wid == 26.0f);
		t0 = t0 || (wid == 27.0f);
	}
	if (t2 && t0)
	{
		// self = p;
		G->self = p;
		// VR_EnemyGun_Attack(cVR_MainHand, wid, 0, &self.attack_finished);
		t2 = QF(QCPP_ADDRESS(G->self, fld::attack_finished, 630929));
		qc::VR_EnemyGun_Attack(G->TRUE_, wid, 0.0f, QI(t2));
		// self = oldSelf;
		G->self = oldSelf;
	}
	// vr_adgun_test_step = vr_adgun_test_step + 1;
	G->vr_adgun_test_step = G->vr_adgun_test_step + 1.0f;
	// if(vr_adgun_test_step < 6)
	if (G->vr_adgun_test_step < 6.0f)
	{
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 630940, G->time + 0.100000001f);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_adgun_test_step < 20)
	if (G->vr_adgun_test_step < 20.0f)
	{
		// self.nextthink = time + 0.1; // (time for it to strike: 1.4 s)
		QSETF(G->self, fld::nextthink, 630946, G->time + 0.100000001f);
		// return;
		QCPP_LEAVE(); return;
	}
	// float clip = VRGetEntWeaponClip(p, cVR_MainHand);
	clip = qc::VRGetEntWeaponClip(p, G->TRUE_);
	// float dealt = 100000 - vr_adgun_test_target.health;
	dealt = 100000.0f - E(G->vr_adgun_test_target)->health;
	// float ok = (clip < vr_adgun_test_clip && dealt > 0 && VRGetEntWeapon(p, cVR_MainHand) == wid);
	t2 = (clip < G->vr_adgun_test_clip) && (dealt > 0.0f);
	if (QI(t2))
	{
		t0 = E(p)->weapon;
		t3 = (t0 + (E(p)->weapon2 * 0.0f)) == wid;
	}
	ok = t2 && t3;
	// string model = WeaponIdToModel(wid, 0);
	model = qc::WeaponIdToModel(wid, 0.0f);
	// bprint(sprintf("adgun test: %s (%s): rounds %g -> %g, dealt %g (hits %g): %s\n", VR_ADGun_Name(wid), model,
	I(OFS_RETURN) = qc::VR_ADGun_Name(wid);
	// vr_adgun_test_clip, clip, dealt, vr_adgun_hits, ok ? "PASS" : "FAIL"));
	t3 = F(OFS_RETURN);
	if (ok != 0.0f)
	{
		ternary_77490 = QSTR(53499, "PASS");
	}
	else
	{
		ternary_77490 = QSTR(53500, "FAIL");
	}
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70662, "adgun test: %s (%s): rounds %g -> %g, dealt %g (hits %g): %s..."), t3, model, G->vr_adgun_test_clip, clip, dealt, G->vr_adgun_hits, ternary_77490));
	// VR_Test_Count(ok);
	qc::VR_Test_Count(ok);
	// vr_adgun_test_index = vr_adgun_test_index + 1;
	G->vr_adgun_test_index = G->vr_adgun_test_index + 1.0f;
	// if(WID_ADROCKET + vr_adgun_test_index == WID_ADELIMINATOR)
	if ((20.0f + G->vr_adgun_test_index) == 24.0f)
	{
		// vr_adgun_test_index = vr_adgun_test_index + 1; // (gone: the centurion's)
		G->vr_adgun_test_index = G->vr_adgun_test_index + 1.0f;
	}
	// vr_adgun_test_step = 0;
	G->vr_adgun_test_step = 0.0f;
	// if(vr_adgun_test_index > WID_ADCROSSBOW - WID_ADROCKET)
	if (G->vr_adgun_test_index > 8.0f)
	{
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
		// cvar_set("vr_weapon_grip_mode", ftos(vr_adgun_test_grip));
		QBUILTIN(qb::ftos, G->vr_adgun_test_grip);
		QBUILTIN(qb::cvar_set, QSTR(53380, "vr_weapon_grip_mode"), F(OFS_RETURN));
		// remove(vr_adgun_test_target);
		QBUILTIN(qb::remove, G->vr_adgun_test_target);
		// vr_adgun_test_target = world;
		G->vr_adgun_test_target = G->world;
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + 0.3;
	QSETF(G->self, fld::nextthink, 631012, G->time + 0.300000012f);
	// };
	QCPP_LEAVE(); return;
}

// vr_ad_enemyguns_test.qc:109
void VR_ADGun_FxTestPlace (int p)
{
	QCPP_ENTERF(19669, 5);
	float gap, ternary, t0;
	int m, oldSelf;
	glm::vec3 fwd, at;
	// entity m = vr_adgun_t73_mon;
	m = G->vr_adgun_t73_mon;
	// entity oldSelf = self;
	oldSelf = G->self;
	// self = p;
	G->self = p;
	// vector fwd = VRGetWeaponFireRotFwd(cVR_MainHand);
	fwd = qc::VRGetWeaponFireRotFwd(G->TRUE_);
	// vector at = VRGetMuzzlePos(cVR_MainHand);
	at = (E(G->self)->muzzlepos * 1.0f) + (E(G->self)->offmuzzlepos * 0.0f);
	// self = oldSelf;
	G->self = oldSelf;
	// if(vr_adgun_t73_fly)
	if (G->vr_adgun_t73_fly != 0.0f)
	{
		// float gap = cvar_hget(cvarh_vr_test_spawn_dist) > 0 ? cvar_hget(cvarh_vr_test_spawn_dist) : 50;
		t0 = qbi::cvar_hget(G->cvarh_vr_test_spawn_dist) > 0.0f;
		if (QI(t0))
		{
			t0 = qbi::cvar_hget(G->cvarh_vr_test_spawn_dist);
			ternary = t0;
		}
		else
		{
			ternary = 50.0f;
		}
		gap = ternary;
		// at = at + fwd * (gap + max(m.maxs_x, m.maxs_y));
		t0 = gap + qbi::max_(E(m)->maxs.x, E(m)->maxs.y);
		at = at + (fwd * t0);
		// setorigin(m, at - (m.mins + m.maxs) * 0.5);
		QBUILTIN(qb::setorigin, m, at - ((E(m)->mins + E(m)->maxs) * 0.5f));
		// m.velocity = '0 0 0';
		QSETV3(m, fld::velocity, 631054, glm::vec3(0.0f, 0.0f, 0.0f));
		// return;
		QCPP_LEAVE(); return;
	}
	// at = at + fwd * 70;
	at = at + (fwd * 70.0f);
	// setorigin(m, at - '0 0 8');
	QBUILTIN(qb::setorigin, m, at - glm::vec3(0.0f, 0.0f, 8.0f));
	// m.velocity = '0 0 0';
	QSETV3(m, fld::velocity, 631063, glm::vec3(0.0f, 0.0f, 0.0f));
	// };
	QCPP_LEAVE(); return;
}

// vr_ad_enemyguns_test.qc:131
void VR_ADGun_FxTestThink ()
{
	QCPP_ENTERF(19670, 6);
	float ternary_77500 = F(77500); // (read before written on a path: the VM's slot)
	float ternary_77502 = F(77502); // (read before written on a path: the VM's slot)
	float t1 = F(86712); // (read before written on a path: the VM's slot)
	float ph, wid, ternary, gore, wound, blood, dealt, burning, poisoned, ok, t0;
	int p, m, oldSelf, fl, f2, ternary_77501, ternary_77503, ternary_77504;
	glm::vec3 mid;
	// entity p = self.owner;
	p = E(G->self)->owner;
	// entity m = vr_adgun_t73_mon;
	m = G->vr_adgun_t73_mon;
	// entity oldSelf = self;
	oldSelf = G->self;
	// float ph = vr_adgun_t73_phase;
	ph = G->vr_adgun_t73_phase;
	// float wid = ph == 0 ? WID_ADPYRO : WID_ADFUMIGATOR;
	if (ph == 0.0f)
	{
		ternary = 26.0f;
	}
	else
	{
		ternary = 27.0f;
	}
	wid = ternary;
	// if(m == world || m.health <= 0)
	t0 = m == G->world;
	if (!QI(t0))
	{
		t1 = E(m)->health <= 0.0f;
	}
	if (t0 || t1)
	{
		// bprint("adgun fx: the monster is gone: FAIL\n");
		QBUILTIN(qb::bprint, QSTR(70663, "adgun fx: the monster is gone: FAIL\n"));
		// vr_test_fail++;
		G->vr_test_fail = G->vr_test_fail + 1.0f;
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_adgun_test_step == 0)
	if (G->vr_adgun_test_step == 0.0f)
	{
		// m.health = 2000;
		QSETF(m, fld::health, 631090, 2000.0f);
		// vr_adgun_t73_health = m.health;
		G->vr_adgun_t73_health = E(m)->health;
		// vr_adgun_t73_gore = vr_gore_sent;
		G->vr_adgun_t73_gore = G->vr_gore_sent;
		// vr_adgun_t73_wound = vr_wound_sent;
		G->vr_adgun_t73_wound = G->vr_wound_sent;
		// vr_adgun_t73_blood = vr_blood_sent;
		G->vr_adgun_t73_blood = G->vr_blood_sent;
		// if(ph < 2)
		if (ph < 2.0f)
		{
			// self = p;
			G->self = p;
			// VR_ADGun_Ensure(wid);
			qc::VR_ADGun_Ensure(wid);
			// VR_WeaponUtil_EntAddWeapon(self, wid);
			qc::VR_WeaponUtil_EntAddWeapon(G->self, wid);
			// VRGiveEntWeapon(self, cVR_MainHand, wid, 0, WeaponIdToBaseClipSize(wid));
			F(OFS_RETURN) = qc::WeaponIdToBaseClipSize(wid);
			qc::VRGiveEntWeapon(G->self, G->TRUE_, wid, 0.0f, F(OFS_RETURN));
			// W_SetCurrentAmmoFor(cVR_MainHand);
			qc::W_SetCurrentAmmoFor(G->TRUE_);
			// self = oldSelf;
			G->self = oldSelf;
		}
		// VR_ADGun_FxTestPlace(p);
	}
	qc::VR_ADGun_FxTestPlace(p);
	// if(vr_adgun_test_step <= 5)
	if (G->vr_adgun_test_step <= 5.0f)
	{
		// if(ph < 2)
		if (ph < 2.0f)
		{
			// self = p;
			G->self = p;
			// VR_EnemyGun_Attack(cVR_MainHand, wid, 0, &self.attack_finished);
			t0 = QF(QCPP_ADDRESS(G->self, fld::attack_finished, 631122));
			qc::VR_EnemyGun_Attack(G->TRUE_, wid, 0.0f, QI(t0));
			// entity fl = world;
			fl = G->world;
			// for(entity f2 = find(world, classname, "vr_adflame"); f2; f2 = find(f2, classname, "vr_adflame"))
			f2 = QBUILTINI(qb::find, G->world, fld::classname, QSTR(70647, "vr_adflame"));
			for (;;)
			{
				QCPP_LOOP(1);
				if (!f2) break;
				// if(f2.owner == p && f2.cnt == 0 && f2.vr_adgun_wid == wid)
				t0 = E(f2)->owner == p;
				if (QI(t0))
				{
					t1 = E(f2)->cnt == 0.0f;
				}
				t0 = t0 && t1;
				if (QI(t0))
				{
					t1 = E(f2)->vr_adgun_wid == wid;
				}
				if (t0 && t1)
				{
					// fl = f2;
					fl = f2;
				}
				// }
				f2 = QBUILTINI(qb::find, f2, fld::classname, QSTR(70647, "vr_adflame"));
			}
			// if(fl != world && !vr_adgun_t73_fly)
			if ((fl != G->world) && (!G->vr_adgun_t73_fly))
			{
				// setorigin(fl, (m.absmin + m.absmax) * 0.5);
				QBUILTIN(qb::setorigin, fl, (E(m)->absmin + E(m)->absmax) * 0.5f);
				// self = fl;
				G->self = fl;
				// other = m;
				G->other = m;
				// VR_ADGun_FlameTouch();
				qc::VR_ADGun_FlameTouch();
			}
			// self = oldSelf;
			G->self = oldSelf;
			// else if(vr_adgun_test_step == 0)
		}
		else if (G->vr_adgun_test_step == 0.0f)
		{
			// vector mid = (m.absmin + m.absmax) * 0.5;
			mid = (E(m)->absmin + E(m)->absmax) * 0.5f;
			// VR_Hit_Begin(QVR_HITKIND_SHOT, cVR_MainHand, mid, '1 0 0');
			qc::VR_Hit_Begin(G->AID_LAVA_NAILS_, G->TRUE_, mid, glm::vec3(1.0f, 0.0f, 0.0f));
			// T_Damage(m, p, p, 10);
			qc::T_Damage(m, p, p, 10.0f);
			// VR_Hit_End();
			qc::VR_Hit_End();
		}
		// vr_adgun_test_step = vr_adgun_test_step + 1;
	}
	G->vr_adgun_test_step = G->vr_adgun_test_step + 1.0f;
	// if(vr_adgun_test_step < 20)
	if (G->vr_adgun_test_step < 20.0f)
	{
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 631190, G->time + 0.100000001f);
		// return;
		QCPP_LEAVE(); return;
	}
	// float gore = vr_gore_sent - vr_adgun_t73_gore, wound = vr_wound_sent - vr_adgun_t73_wound;
	gore = G->vr_gore_sent - G->vr_adgun_t73_gore;
	wound = G->vr_wound_sent - G->vr_adgun_t73_wound;
	// float blood = vr_blood_sent - vr_adgun_t73_blood, dealt = vr_adgun_t73_health - m.health;
	blood = G->vr_blood_sent - G->vr_adgun_t73_blood;
	dealt = G->vr_adgun_t73_health - E(m)->health;
	// float burning = (m.burn_fire != world), poisoned = (m.vr_adpoison != world);
	burning = E(m)->burn_fire != G->world;
	poisoned = E(m)->vr_adpoison != G->world;
	// float ok = (dealt > 0);
	ok = dealt > 0.0f;
	// if(vr_adgun_t73_fly)
	if (G->vr_adgun_t73_fly != 0.0f)
	{
		// ok = (ok && (ph == 0 ? burning : poisoned));
		if (ok != 0.0f)
		{
			if (ph == 0.0f)
			{
				ternary_77500 = burning;
			}
			else
			{
				ternary_77500 = poisoned;
			}
		}
		ok = ok && ternary_77500;
		// bprint(sprintf("adgun fly: %s on %s: dealt %g, burning %g, poisoned %g: %s\n", VR_ADGun_Name(wid), m.classname, dealt,
		I(OFS_RETURN) = qc::VR_ADGun_Name(wid);
		// burning, poisoned, ok ? "PASS" : "FAIL"));
		t1 = F(OFS_RETURN);
		if (ok != 0.0f)
		{
			ternary_77501 = QSTR(53499, "PASS");
		}
		else
		{
			ternary_77501 = QSTR(53500, "FAIL");
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70664, "adgun fly: %s on %s: dealt %g, burning %g, poisoned %g: %s\n"), t1, QF(E(m)->classname), dealt, burning, poisoned, ternary_77501));
		// VR_Test_Count(ok);
		qc::VR_Test_Count(ok);
		// vr_adgun_test_step = 0;
		G->vr_adgun_test_step = 0.0f;
		// vr_adgun_t73_phase = ph + 1;
		G->vr_adgun_t73_phase = ph + 1.0f;
		// if(vr_adgun_t73_phase > 1)
		if (G->vr_adgun_t73_phase > 1.0f)
		{
			// VR_Test_Verdict();
			qc::VR_Test_Verdict();
			// cvar_set("vr_weapon_grip_mode", ftos(vr_adgun_test_grip));
			QBUILTIN(qb::ftos, G->vr_adgun_test_grip);
			QBUILTIN(qb::cvar_set, QSTR(53380, "vr_weapon_grip_mode"), F(OFS_RETURN));
			// remove(self);
			QBUILTIN(qb::remove, G->self);
			// return;
			QCPP_LEAVE(); return;
		}
		// self.nextthink = time + 0.3;
		QSETF(G->self, fld::nextthink, 631247, G->time + 0.300000012f);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(ph < 2)
	if (ph < 2.0f)
	{
		// ok = (ok && gore == 0 && wound == 0 && blood == 0 && (ph == 0 ? burning : poisoned));
		t0 = (ok && (gore == 0.0f)) && (wound == 0.0f);
		t0 = t0 && (blood == 0.0f);
		if (QI(t0))
		{
			if (ph == 0.0f)
			{
				ternary_77502 = burning;
			}
			else
			{
				ternary_77502 = poisoned;
			}
		}
		ok = t0 && ternary_77502;
		// else
		// ok = (ok && gore > 0 && wound > 0);
	}
	else
	{
		ok = (ok && (gore > 0.0f)) && (wound > 0.0f);
		// bprint(sprintf("adgun fx: %s on %s: dealt %g, gore %g, wounds %g, blood %g, ", ph < 2 ? VR_ADGun_Name(wid) : "a shot (control)",
	}
	if (ph < 2.0f)
	{
		t0 = QF(qc::VR_ADGun_Name(wid));
		ternary_77503 = QI(t0);
	}
	else
	{
		ternary_77503 = QSTR(70666, "a shot (control)");
		// m.classname, dealt, gore, wound, blood));
	}
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70665, "adgun fx: %s on %s: dealt %g, gore %g, wounds %g, blood %g, "), ternary_77503, QF(E(m)->classname), dealt, gore, wound, blood));
	// bprint(sprintf("burning %g, poisoned %g: %s\n", burning, poisoned, ok ? "PASS" : "FAIL"));
	if (ok != 0.0f)
	{
		ternary_77504 = QSTR(53499, "PASS");
	}
	else
	{
		ternary_77504 = QSTR(53500, "FAIL");
	}
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70667, "burning %g, poisoned %g: %s\n"), burning, poisoned, ternary_77504));
	// VR_Test_Count(ok);
	qc::VR_Test_Count(ok);
	// vr_adgun_test_step = 0;
	G->vr_adgun_test_step = 0.0f;
	// vr_adgun_t73_phase = ph + 1;
	G->vr_adgun_t73_phase = ph + 1.0f;
	// if(vr_adgun_t73_phase > 2)
	if (G->vr_adgun_t73_phase > 2.0f)
	{
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
		// cvar_set("vr_weapon_grip_mode", ftos(vr_adgun_test_grip));
		QBUILTIN(qb::ftos, G->vr_adgun_test_grip);
		QBUILTIN(qb::cvar_set, QSTR(53380, "vr_weapon_grip_mode"), F(OFS_RETURN));
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + 0.3;
	QSETF(G->self, fld::nextthink, 631318, G->time + 0.300000012f);
	// };
	QCPP_LEAVE(); return;
}

// vr_ad_enemyguns_test.qc:248
void VR_ADGun_ShotsTestThink ()
{
	QCPP_ENTERF(19671, 5);
	float ph, wid, ternary, ternary_77487, ternary_77488, fuse, ternary_77495, spd, funcs, same, own, alive, d, ternary_77508, ok, t0, t1;
	int p, oldSelf, og, s, cn, ternary_77492, g_, ternary_77498, ternary_77499, ternary_77501, ternary_77503, ternary_77504, t, ternary_77510, ternary_77511, ternary_77512, ternary_77513;
	glm::vec3 v3;
	// entity p = self.owner;
	p = E(G->self)->owner;
	// entity oldSelf = self;
	oldSelf = G->self;
	// float ph = vr_adgun_t90_phase;
	ph = G->vr_adgun_t90_phase;
	// if(vr_adgun_test_step == 0)
	if (G->vr_adgun_test_step == 0.0f)
	{
		// self = p;
		G->self = p;
		// float wid = (ph == 0 || ph == 4) ? WID_ADGRENADE : (ph == 1 ? WID_GRENADE_LAUNCHER : (ph == 2 ? WID_ADROCKET : WID_ADPLASMA));
		if ((ph == 0.0f) || (ph == 4.0f))
		{
			ternary = 21.0f;
		}
		else
		{
			if (ph == 1.0f)
			{
				ternary_77487 = 8.0f;
			}
			else
			{
				if (ph == 2.0f)
				{
					ternary_77488 = 20.0f;
				}
				else
				{
					ternary_77488 = 22.0f;
				}
				ternary_77487 = ternary_77488;
			}
			ternary = ternary_77487;
		}
		wid = ternary;
		// if(VR_IsADGun(wid)) { VR_ADGun_Ensure(wid); }
		t0 = qc::VR_IsADGun(wid) != 0.0f;
		if (QI(t0))
		{
			qc::VR_ADGun_Ensure(wid);
		}
		// VR_WeaponUtil_EntAddWeapon(self, wid);
		qc::VR_WeaponUtil_EntAddWeapon(G->self, wid);
		// VRGiveEntWeapon(self, cVR_MainHand, wid, 0, WeaponIdToBaseClipSize(wid));
		F(OFS_RETURN) = qc::WeaponIdToBaseClipSize(wid);
		qc::VRGiveEntWeapon(G->self, G->TRUE_, wid, 0.0f, F(OFS_RETURN));
		// self.ammo_rockets = max(self.ammo_rockets, 10);
		F(OFS_RETURN) = qbi::max_(E(G->self)->ammo_rockets, 10.0f);
		QSETF(G->self, fld::ammo_rockets, 631365, F(OFS_RETURN));
		// W_SetCurrentAmmoFor(cVR_MainHand);
		qc::W_SetCurrentAmmoFor(G->TRUE_);
		// vr_adgun_t90_from = VRGetMuzzlePos(cVR_MainHand);
		G->vr_adgun_t90_from = (E(G->self)->muzzlepos * 1.0f) + (E(G->self)->offmuzzlepos * 0.0f);
		// vr_owner_touches = 0;
		G->vr_owner_touches = 0.0f;
		// ad_newmis = world;
		G->ad_newmis = G->world;
		// if(ph == 1) { W_FireGrenade(cVR_MainHand); }
		if (ph == 1.0f)
		{
			qc::W_FireGrenade(G->TRUE_);
			// else if(ph == 4)
		}
		else if (ph == 4.0f)
		{
			// entity og = spawn();
			og = QBUILTINI(qb::spawn);
			// og.owner = self;
			QSETI(og, fld::owner, 631385, G->self);
			// og.movetype = MOVETYPE_BOUNCE;
			QSETF(og, fld::movetype, 631387, G->MOVETYPE_BOUNCE_);
			// og.solid = SOLID_BBOX;
			QSETF(og, fld::solid, 631389, G->VR_ATT_DAGGER_);
			// og.classname = "grenade";
			QSETI(og, fld::classname, 631391, QSTR(53552, "grenade"));
			// og.velocity = VRGetWeaponFireRotFwd(cVR_MainHand) * 600 + vrProjectileVelocity(cVR_MainHand, VR_PROJK_LOBBED);
			v3 = qc::VRGetWeaponFireRotFwd(G->TRUE_) * 600.0f;
			v3 = v3 + qc::vrProjectileVelocity(G->TRUE_, G->TRUE_);
			QSETV3(og, fld::velocity, 631400, v3);
			// og.avelocity = '300 300 300';
			QSETV3(og, fld::avelocity, 631402, glm::vec3(300.0f, 300.0f, 300.0f));
			// og.angles = vectoangles(og.velocity);
			QBUILTIN(qb::vectoangles, E(og)->velocity);
			QSETV3(og, fld::angles, 631406, QV(OFS_RETURN));
			// og.touch = GrenadeTouch;
			QSETI(og, fld::touch, 631408, G->GrenadeTouch);
			// og.nextthink = time + 2.5;
			QSETF(og, fld::nextthink, 631411, G->time + 2.5f);
			// og.think = GrenadeExplode;
			QSETI(og, fld::think, 631413, G->GrenadeExplode);
			// setmodel(og, ad_MODEL_PROJ_GRENADE);
			QBUILTIN(qb::setmodel, og, G->ad_MODEL_PROJ_GRENADE);
			// setsize(og, '0 0 0', '0 0 0');
			QBUILTIN(qb::setsize, og, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
			// setorigin(og, VRGetMuzzlePos(cVR_MainHand));
			QBUILTIN(qb::setorigin, og, (E(G->self)->muzzlepos * 1.0f) + (E(G->self)->offmuzzlepos * 0.0f));
			// VR_ShotLaunched(og, cVR_MainHand);
			qc::VR_ShotLaunched(og, G->TRUE_);
			// VR_Grenade_Make(og, GrenadeExplode, 2.5, TRUE);
			qc::VR_Grenade_Make(og, G->GrenadeExplode, 2.5f, G->TRUE_);
			// else { VR_EnemyGun_Attack(cVR_MainHand, wid, 0, &self.attack_finished); }
		}
		else
		{
			t0 = QF(QCPP_ADDRESS(G->self, fld::attack_finished, 631439));
			qc::VR_EnemyGun_Attack(G->TRUE_, wid, 0.0f, QI(t0));
			// self = oldSelf;
		}
		G->self = oldSelf;
		// entity s = world;
		s = G->world;
		// if(ph == 3)
		if (ph == 3.0f)
		{
			// s = ad_newmis;
			s = G->ad_newmis;
			// else
			// string cn = (ph <= 1 || ph == 4) ? "grenade" : "missile";
		}
		else
		{
			t1 = ph == 4.0f;
			if ((ph <= 1.0f) || t1)
			{
				ternary_77492 = QSTR(53552, "grenade");
			}
			else
			{
				ternary_77492 = QSTR(55208, "missile");
			}
			cn = ternary_77492;
			// for(entity g = find(world, classname, cn); g != world; g = find(g, classname, cn))
			g_ = QBUILTINI(qb::find, G->world, fld::classname, cn);
			for (;;)
			{
				QCPP_LOOP(2);
				if (!(g_ != G->world)) break;
				// if(g.owner == p && g.vr_adgun_wid == 0) { s = g; }
				t0 = E(g_)->owner == p;
				if (QI(t0))
				{
					t1 = E(g_)->vr_adgun_wid == 0.0f;
				}
				if (t0 && t1)
				{
					s = g_;
				}
				// }
				g_ = QBUILTINI(qb::find, g_, fld::classname, cn);
			}
			// vr_adgun_t90_shot = s;
		}
		G->vr_adgun_t90_shot = s;
		// if(s == world)
		if (s == G->world)
		{
			// bprint(sprintf("adgun shots: %g: nothing fired: FAIL\n", ph));
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70668, "adgun shots: %g: nothing fired: FAIL\n"), ph));
			// vr_test_fail++;
			G->vr_test_fail = G->vr_test_fail + 1.0f;
			// vr_adgun_test_step = 20;
			G->vr_adgun_test_step = 20.0f;
			// else
			// s.vr_adgun_wid = -1 - ph; // (marked: this test's)
		}
		else
		{
			t1 = QF(QCPP_ADDRESS(s, fld::vr_adgun_wid, 631492));
			QCPP_STOREP(QI(t1), QI(-1.0f - ph));
			// vr_adgun_t90_model = s.model;
			G->vr_adgun_t90_model = E(s)->model;
			// float fuse = (s.vr_gren_fuse ? s.vr_gren_fuse : s.nextthink) - time;
			if (E(s)->vr_gren_fuse != 0.0f)
			{
				ternary_77495 = E(s)->vr_gren_fuse;
			}
			else
			{
				ternary_77495 = E(s)->nextthink;
			}
			fuse = ternary_77495 - G->time;
			// float spd = vlen(s.velocity);
			spd = qbi::vlen(E(s)->velocity);
			// float funcs = 0;
			funcs = 0.0f;
			// if(ph <= 1)
			if (ph <= 1.0f)
			{
				// funcs = ((s.touch == VR_Grenade_Touch ? s.vr_gren_touch : s.touch) == GrenadeTouch &&
				if (E(s)->touch == G->VR_Grenade_Touch)
				{
					ternary_77498 = E(s)->vr_gren_touch;
				}
				else
				{
					ternary_77498 = E(s)->touch;
				}
				t0 = ternary_77498 == G->GrenadeTouch;
				if (QI(t0))
				{
					// (s.vr_gren_boom ? s.vr_gren_boom : s.think) == GrenadeExplode);
					if (E(s)->vr_gren_boom)
					{
						ternary_77499 = E(s)->vr_gren_boom;
					}
					else
					{
						ternary_77499 = E(s)->think;
					}
					t1 = ternary_77499 == G->GrenadeExplode;
				}
				funcs = t0 && t1;
				// else if(ph == 2) { funcs = s.touch == T_MissileTouch; }
			}
			else if (ph == 2.0f)
			{
				funcs = E(s)->touch == G->T_MissileTouch;
				// else { funcs = s.touch == VR_ADGun_PlasmaTouch; }
			}
			else
			{
				funcs = E(s)->touch == G->VR_ADGun_PlasmaTouch;
				// bprint(sprintf("adgun shots: %g: %s, box %v, move %g, solid %g, ", ph, s.model, s.size, s.movetype, s.solid));
			}
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70669, "adgun shots: %g: %s, box %v, move %g, solid %g, "), ph, QF(E(s)->model), E(s)->size, E(s)->movetype, E(s)->solid));
			// bprint(sprintf("fuse %.2f, speed %.0f, ours %g\n", fuse, spd, funcs));
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70670, "fuse %.2f, speed %.0f, ours %g\n"), fuse, spd, funcs));
			// if(ph == 0)
			if (ph == 0.0f)
			{
				// vr_adgun_t90_gsize = s.size; vr_adgun_t90_gmove = s.movetype; vr_adgun_t90_gsolid = s.solid;
				G->vr_adgun_t90_gsize = E(s)->size;
				G->vr_adgun_t90_gmove = E(s)->movetype;
				G->vr_adgun_t90_gsolid = E(s)->solid;
				// vr_adgun_t90_gfuse = fuse; vr_adgun_t90_gspeed = spd; vr_adgun_t90_gfuncs = funcs;
				G->vr_adgun_t90_gfuse = fuse;
				G->vr_adgun_t90_gspeed = spd;
				G->vr_adgun_t90_gfuncs = funcs;
				// else if(ph == 1)
			}
			else if (ph == 1.0f)
			{
				// float same = vr_adgun_t90_gfuncs && funcs && s.model == "progs/grenade.mdl" && s.size == vr_adgun_t90_gsize &&
				t0 = G->vr_adgun_t90_gfuncs && funcs;
				if (QI(t0))
				{
					t1 = QCPP_SEQ(E(s)->model, QSTR(54207, "progs/grenade.mdl"));
				}
				t0 = t0 && t1;
				if (QI(t0))
				{
					t1 = qveq(E(s)->size, G->vr_adgun_t90_gsize);
				}
				t0 = t0 && t1;
				if (QI(t0))
				{
					// s.movetype == vr_adgun_t90_gmove && s.solid == vr_adgun_t90_gsolid &&
					t1 = E(s)->movetype == G->vr_adgun_t90_gmove;
				}
				t0 = t0 && t1;
				if (QI(t0))
				{
					t1 = E(s)->solid == G->vr_adgun_t90_gsolid;
				}
				t0 = t0 && t1;
				if (QI(t0))
				{
					// fabs(fuse - vr_adgun_t90_gfuse) < 0.06 && fabs(spd - vr_adgun_t90_gspeed) < 0.05 * spd;
					t1 = qbi::fabs(fuse - G->vr_adgun_t90_gfuse) < 0.0599999987f;
				}
				t0 = t0 && t1;
				if (QI(t0))
				{
					t1 = qbi::fabs(spd - G->vr_adgun_t90_gspeed) < (0.0500000007f * spd);
				}
				same = t0 && t1;
				// same ? "PASS" : "FAIL"));
				if (same != 0.0f)
				{
					ternary_77501 = QSTR(53499, "PASS");
				}
				else
				{
					ternary_77501 = QSTR(53500, "FAIL");
				}
				QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70671, "adgun shots: the grenade soldier's grenade is the grenade la..."), ternary_77501));
				// VR_Test_Count(same);
				qc::VR_Test_Count(same);
				// else if(ph != 4)
			}
			else if (ph != 4.0f)
			{
				// float own = funcs && (ph == 3 || s.model == "progs/missile.mdl");
				t0 = funcs != 0.0f;
				if (QI(t0))
				{
					t0 = ph == 3.0f;
					if (!QI(t0))
					{
						t1 = QCPP_SEQ(E(s)->model, QSTR(56732, "progs/missile.mdl"));
					}
					t0 = t0 || t1;
				}
				own = funcs && t0;
				// bprint(sprintf("adgun shots: %g: its projectile %s: %s\n", ph, ph == 2 ? "our rocket" : "AD's bolt, our hit",
				if (ph == 2.0f)
				{
					ternary_77503 = QSTR(70673, "our rocket");
				}
				else
				{
					ternary_77503 = QSTR(70674, "AD's bolt, our hit");
					// own ? "PASS" : "FAIL"));
				}
				if (own != 0.0f)
				{
					ternary_77504 = QSTR(53499, "PASS");
				}
				else
				{
					ternary_77504 = QSTR(53500, "FAIL");
				}
				QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70672, "adgun shots: %g: its projectile %s: %s\n"), ph, ternary_77503, ternary_77504));
				// VR_Test_Count(own);
				qc::VR_Test_Count(own);
			}
			// vr_adgun_test_step = vr_adgun_test_step + 1;
		}
	}
	G->vr_adgun_test_step = G->vr_adgun_test_step + 1.0f;
	// if(vr_adgun_test_step == 7)
	if (G->vr_adgun_test_step == 7.0f)
	{
		// entity t = vr_adgun_t90_shot;
		t = G->vr_adgun_t90_shot;
		// float alive = t.vr_adgun_wid == -1 - ph && t.model == vr_adgun_t90_model;
		t1 = -1.0f - ph;
		t0 = E(t)->vr_adgun_wid == t1;
		if (QI(t0))
		{
			t1 = QCPP_SEQ(E(t)->model, G->vr_adgun_t90_model);
		}
		alive = t0 && t1;
		// float d = alive ? vlen(t.origin - vr_adgun_t90_from) : 0;
		if (alive != 0.0f)
		{
			t0 = qbi::vlen(E(t)->origin - G->vr_adgun_t90_from);
			ternary_77508 = t0;
		}
		else
		{
			ternary_77508 = 0.0f;
		}
		d = ternary_77508;
		// float ok = alive && t.carry_player == world && d >= 90;
		t0 = alive != 0.0f;
		if (QI(t0))
		{
			t0 = E(t)->carry_player == G->world;
		}
		ok = (alive && t0) && (d >= 90.0f);
		// alive ? (t.carry_player != world ? "held" : "flying") : "gone", d, vr_owner_touches,
		if (alive != 0.0f)
		{
			if (E(t)->carry_player != G->world)
			{
				ternary_77510 = QSTR(54752, "held");
			}
			else
			{
				ternary_77510 = QSTR(55784, "flying");
			}
			ternary_77511 = ternary_77510;
		}
		else
		{
			ternary_77511 = QSTR(57360, "gone");
			// ph == 4 ? "(before, not counted)" : (ok ? "PASS" : "FAIL")));
		}
		if (ph == 4.0f)
		{
			ternary_77512 = QSTR(70676, "(before, not counted)");
		}
		else
		{
			if (ok != 0.0f)
			{
				ternary_77513 = QSTR(53499, "PASS");
			}
			else
			{
				ternary_77513 = QSTR(53500, "FAIL");
			}
			ternary_77512 = ternary_77513;
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70675, "adgun shots: %g: 0.3 s on: %s, %.0f from the muzzle, touches..."), ph, ternary_77511, d, G->vr_owner_touches, ternary_77512));
		// if(ph != 4)
		if (ph != 4.0f)
		{
			// VR_Test_Count(ok);
			qc::VR_Test_Count(ok);
		}
		// if(vr_adgun_test_step < 20)
	}
	if (G->vr_adgun_test_step < 20.0f)
	{
		// self.nextthink = time + 0.05;
		QSETF(G->self, fld::nextthink, 631694, G->time + 0.0500000007f);
		// return;
		QCPP_LEAVE(); return;
	}
	// vr_adgun_test_step = 0;
	G->vr_adgun_test_step = 0.0f;
	// vr_adgun_t90_phase = ph + 1;
	G->vr_adgun_t90_phase = ph + 1.0f;
	// if(vr_adgun_t90_phase > 4)
	if (G->vr_adgun_t90_phase > 4.0f)
	{
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
		// cvar_set("vr_weapon_grip_mode", ftos(vr_adgun_test_grip));
		QBUILTIN(qb::ftos, G->vr_adgun_test_grip);
		QBUILTIN(qb::cvar_set, QSTR(53380, "vr_weapon_grip_mode"), F(OFS_RETURN));
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + 0.5;
	QSETF(G->self, fld::nextthink, 631711, G->time + 0.5f);
	// };
	QCPP_LEAVE(); return;
}

// vr_ad_enemyguns_test.qc:389
void VR_ADXbow_Target (int p, float xHand)
{
	QCPP_ENTERF(19672, 3);
	int was;
	glm::vec3 at, v3, v4;
	// VR_ADGun_TestPlace(p, 64);
	qc::VR_ADGun_TestPlace(p, 64.0f);
	// entity was = self;
	was = G->self;
	// self = p;
	G->self = p;
	// vector at = VRGetMuzzlePos(xHand) + VRGetWeaponFireRotFwd(xHand) * 40;
	v3 = (E(G->self)->muzzlepos * float(xHand != G->cVR_OffHand)) + (E(G->self)->offmuzzlepos * float(xHand == G->cVR_OffHand));
	v4 = qc::VRGetWeaponFireRotFwd(xHand) * 40.0f;
	at = v3 + v4;
	// self = was;
	G->self = was;
	// setorigin(vr_adgun_test_target, at - '0 0 4');
	QBUILTIN(qb::setorigin, G->vr_adgun_test_target, at - glm::vec3(0.0f, 0.0f, 4.0f));
	// vr_adgun_test_target.health = 100000;
	QSETF(G->vr_adgun_test_target, fld::health, 631735, 100000.0f);
	// vr_adgun_hits = 0;
	G->vr_adgun_hits = 0.0f;
	// };
	QCPP_LEAVE(); return;
}

// vr_ad_enemyguns_test.qc:403
void VR_ADXbow_Report (int xWhat, float xOk)
{
	QCPP_ENTERF(19673, 2);
	int ternary;
	// bprint(sprintf("adxb: %s: %s\n", xWhat, xOk ? "PASS" : "FAIL"));
	if (xOk != 0.0f)
	{
		ternary = QSTR(53499, "PASS");
	}
	else
	{
		ternary = QSTR(53500, "FAIL");
	}
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70677, "adxb: %s: %s\n"), xWhat, ternary));
	// vr_adxb_ok = (vr_adxb_ok && xOk);
	G->vr_adxb_ok = G->vr_adxb_ok && xOk;
	// };
	QCPP_LEAVE(); return;
}

// vr_ad_enemyguns_test.qc:411
void VR_ADXbow_Hold (int p, float xHand)
{
	QCPP_ENTERF(19674, 19);
	float t8;
	int was;
	glm::vec3 toMuzzle, v6;
	// entity was = self;
	was = G->self;
	// self = p;
	G->self = p;
	// vector toMuzzle = VRGetMuzzlePos(xHand) - VRGetHandPos(xHand);
	v6 = (E(G->self)->muzzlepos * float(xHand != G->cVR_OffHand)) + (E(G->self)->offmuzzlepos * float(xHand == G->cVR_OffHand));
	toMuzzle = v6 - ((E(G->self)->handpos * float(xHand != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(xHand == G->cVR_OffHand)));
	// makevectors(VRGetWeaponFireRot(xHand));
	QBUILTIN(qb::makevectors, qc::VRGetWeaponFireRot(xHand));
	// self = was;
	G->self = was;
	// xHand, VRGetEntWeapon(p, xHand), toMuzzle * v_forward, toMuzzle * v_right, toMuzzle * v_up));
	t8 = (E(p)->weapon * (xHand != G->cVR_OffHand)) + (E(p)->weapon2 * (xHand == G->cVR_OffHand));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70678, "adxb: hold (hand %g, weapon %g): muzzle %.1f ahead of the ha..."), xHand, t8, qdot(toMuzzle, G->v_forward), qdot(toMuzzle, G->v_right), qdot(toMuzzle, G->v_up)));
	// };
	QCPP_LEAVE(); return;
}

// vr_ad_enemyguns_test.qc:422
void VR_ADXbow_Think ()
{
	QCPP_ENTERF(19675, 4);
	float t1 = F(77519); // (read before written on a path: the VM's slot)
	float t2 = F(77520); // (read before written on a path: the VM's slot)
	float t6 = F(77524); // (read before written on a path: the VM's slot)
	float t7 = F(77525); // (read before written on a path: the VM's slot)
	float t10 = F(77528); // (read before written on a path: the VM's slot)
	float t16 = F(86797); // (read before written on a path: the VM's slot)
	float hit, ternary_77490, bspeed, ternary_77500, bwant, ternary_77502, ternary_77503, freeHip, inHolster, ternary_77507, t0, t3, t5, t11, t14;
	int t8 = I(77526); // (read before written on a path: the VM's slot)
	int p, was, k, m, w, t, ternary, before, bolt, hinst, ternary_77508, t15;
	glm::vec3 fwd, groove, v3;
	// entity p = self.owner;
	p = E(G->self)->owner;
	// entity was = self;
	was = G->self;
	// if(vr_adxb_step == 0)
	if (G->vr_adxb_step == 0.0f)
	{
		// entity k = world;
		k = G->world;
		// for(entity m = nextent(world); m; m = nextent(m))
		m = QBUILTINI(qb::nextent, G->world);
		for (;;)
		{
			QCPP_LOOP(1);
			if (!m) break;
			// if(m.ad_classtype == ad_CT_MONDCROSS && m.health > 0 && (!k || vlen(m.origin - p.origin) < vlen(k.origin - p.origin)))
			t0 = E(m)->ad_classtype == G->ad_CT_MONDCROSS;
			if (QI(t0))
			{
				t1 = E(m)->health > 0.0f;
			}
			t0 = t0 && t1;
			if (QI(t0))
			{
				t1 = QCPP_ENOT(k);
				if (!QI(t1))
				{
					t2 = qbi::vlen(E(m)->origin - E(p)->origin);
					t2 = t2 < qbi::vlen(E(k)->origin - E(p)->origin);
				}
				t1 = t1 || t2;
			}
			if (t0 && t1)
			{
				// k = m;
				k = m;
			}
			// }
			m = QBUILTINI(qb::nextent, m);
		}
		// VR_ADXbow_Report("a living crossbow knight near you", k != world);
		qc::VR_ADXbow_Report(QSTR(70679, "a living crossbow knight near you"), float(k != G->world));
		// if(!k)
		if (!k)
		{
			// remove(self);
			QBUILTIN(qb::remove, G->self);
			// return;
			QCPP_LEAVE(); return;
		}
		// T_Damage(k, p, p, k.health + 5);
		qc::T_Damage(k, p, p, E(k)->health + 5.0f);
		// VR_ADXbow_Report(sprintf("killed (health %g)", k.health), k.health <= 0);
		QBUILTIN(qb::sprintf, QSTR(60461, "killed (health %g)"), E(k)->health);
		qc::VR_ADXbow_Report(QI(F(OFS_RETURN)), float(E(k)->health <= 0.0f));
		// vr_adxb_step = 1;
		G->vr_adxb_step = 1.0f;
		// self.nextthink = time + 1.5; // (the drop lands)
		QSETF(G->self, fld::nextthink, 631856, G->time + 1.5f);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_adxb_step == 1)
	if (G->vr_adxb_step == 1.0f)
	{
		// entity w = world;
		w = G->world;
		// for(entity t = find(world, classname, "thrown_weapon"); t; t = find(t, classname, "thrown_weapon"))
		t = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53755, "thrown_weapon"));
		for (;;)
		{
			QCPP_LOOP(1);
			if (!t) break;
			// if(t.weapon == WID_ADCROSSBOW)
			if (E(t)->weapon == 28.0f)
			{
				// w = t;
				w = t;
			}
			// }
			t = QBUILTINI(qb::find, t, fld::classname, QSTR(53755, "thrown_weapon"));
		}
		// VR_ADXbow_Report(sprintf("its crossbow lying (%s, %g bolts)", w ? w.model : "none", w ? w.weaponinst.wi_clip : 0),
		if (w)
		{
			ternary = E(w)->model;
		}
		else
		{
			ternary = QSTR(53491, "none");
		}
		if (w)
		{
			ternary_77490 = E(E(w)->weaponinst)->wi_clip;
		}
		else
		{
			ternary_77490 = 0.0f;
		}
		QBUILTIN(qb::sprintf, QSTR(70680, "its crossbow lying (%s, %g bolts)"), ternary, ternary_77490);
		// w != world && w.modelindex > 0 && w.weaponinst.wi_clip == VR_ADGun_ClipSize(WID_ADCROSSBOW));
		t0 = w != G->world;
		t1 = F(OFS_RETURN);
		if (QI(t0))
		{
			t2 = E(w)->modelindex > 0.0f;
		}
		t0 = t0 && t2;
		if (QI(t0))
		{
			t2 = E(E(w)->weaponinst)->wi_clip;
			t2 = t2 == qc::VR_ADGun_ClipSize(28.0f);
		}
		qc::VR_ADXbow_Report(QI(t1), float(t0 && t2));
		// if(!w)
		if (!w)
		{
			// remove(self);
			QBUILTIN(qb::remove, G->self);
			// return;
			QCPP_LEAVE(); return;
		}
		// VR_ADWeapons_Take(p, w);
		qc::VR_ADWeapons_Take(p, w);
		// VR_ADXbow_Report(sprintf("taken into the main hand (weapon %g, model %s)", VRGetEntWeapon(p, cVR_MainHand),
		t0 = E(p)->weapon;
		// p.weaponmodel), VRGetEntWeapon(p, cVR_MainHand) == WID_ADCROSSBOW);
		t2 = QBUILTINF(qb::sprintf, QSTR(70681, "taken into the main hand (weapon %g, model %s)"), t0 + (E(p)->weapon2 * 0.0f), QF(E(p)->weaponmodel));
		t3 = E(p)->weapon;
		qc::VR_ADXbow_Report(QI(t2), float((t3 + (E(p)->weapon2 * 0.0f)) == 28.0f));
		// vr_adxb_step = 5; // (fired in a second: the client draws its bolt in the groove first, .launchofs)
		G->vr_adxb_step = 5.0f;
		// self.nextthink = time + 1;
		QSETF(G->self, fld::nextthink, 631935, G->time + 1.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_adxb_step == 5)
	if (G->vr_adxb_step == 5.0f)
	{
		// VR_ADXbow_Target(p, cVR_MainHand);
		qc::VR_ADXbow_Target(p, G->TRUE_);
		// vr_adxb_clip = VRGetEntWeaponClip(p, cVR_MainHand);
		G->vr_adxb_clip = qc::VRGetEntWeaponClip(p, G->TRUE_);
		// self = p;
		G->self = p;
		// self.attack_finished = 0;
		QSETF(G->self, fld::attack_finished, 631948, 0.0f);
		// entity before = ad_newmis;
		before = G->ad_newmis;
		// W_AttackImpl(cVR_MainHand, WID_ADCROSSBOW, self.weaponflags, 0, &self.weapon, &self.attack_finished); // (the trigger)
		t2 = QF(QCPP_ADDRESS(G->self, fld::weapon, 631951));
		t5 = QF(QCPP_ADDRESS(G->self, fld::attack_finished, 631952));
		qc::W_AttackImpl(G->TRUE_, 28.0f, E(G->self)->weaponflags, 0.0f, QI(t2), QI(t5));
		// entity bolt = ad_newmis;
		bolt = G->ad_newmis;
		// vector fwd = VRGetWeaponFireRotFwd(cVR_MainHand);
		fwd = qc::VRGetWeaponFireRotFwd(G->TRUE_);
		// vector groove = VRGetMuzzlePos(cVR_MainHand);
		groove = (E(G->self)->muzzlepos * 1.0f) + (E(G->self)->offmuzzlepos * 0.0f);
		// if(cvar_hget(cvarh_vr_adgun_crossbow_anim) && self.launchofs != '0 0 0')
		t2 = qbi::cvar_hget(G->cvarh_vr_adgun_crossbow_anim);
		t5 = t2 != 0.0f;
		if (QI(t5))
		{
			t5 = qvne(E(G->self)->launchofs, glm::vec3(0.0f, 0.0f, 0.0f));
		}
		if (t2 && t5)
		{
			// makevectors(VRGetWeaponFireRot(cVR_MainHand));
			QBUILTIN(qb::makevectors, qc::VRGetWeaponFireRot(G->TRUE_));
			// groove = groove + v_forward * self.launchofs_x + v_right * self.launchofs_y + v_up * self.launchofs_z;
			v3 = groove + (G->v_forward * E(G->self)->launchofs.x);
			v3 = v3 + (G->v_right * E(G->self)->launchofs.y);
			groove = v3 + (G->v_up * E(G->self)->launchofs.z);
		}
		// self = was;
		G->self = was;
		// float bspeed = (bolt != before && bolt.vr_adgun_wid == WID_ADCROSSBOW) ? vlen(bolt.velocity) : 0;
		t2 = bolt != before;
		if (QI(t2))
		{
			t5 = E(bolt)->vr_adgun_wid == 28.0f;
		}
		if (t2 && t5)
		{
			t2 = qbi::vlen(E(bolt)->velocity);
			ternary_77500 = t2;
		}
		else
		{
			ternary_77500 = 0.0f;
		}
		bspeed = ternary_77500;
		// float bwant = cvar_hget(cvarh_vr_adgun_crossbow_speed);
		bwant = qbi::cvar_hget(G->cvarh_vr_adgun_crossbow_speed);
		// "shot %.4f", bspeed, bwant, VR_ADKnightBoltSpeed(), (bspeed > 0) ? (normalize(bolt.velocity) * fwd) : 0),
		F(OFS_RETURN) = qc::VR_ADKnightBoltSpeed();
		t5 = F(OFS_RETURN);
		if (bspeed > 0.0f)
		{
			ternary_77502 = qdot(qbi::normalize(E(bolt)->velocity), fwd);
		}
		else
		{
			ternary_77502 = 0.0f;
		}
		QBUILTIN(qb::sprintf, QSTR(70682, "its bolt at %.0f u/s (setting %g; the knights' %g on this sk..."), bspeed, bwant, t5, ternary_77502);
		// bspeed > 0 && fabs(bspeed - bwant) < bwant * 0.05 + 10 && bwant >= 1.5 * 700 - 1 &&
		t2 = bspeed > 0.0f;
		t5 = F(OFS_RETURN);
		if (QI(t2))
		{
			t6 = qbi::fabs(bspeed - bwant) < ((bwant * 0.0500000007f) + 10.0f);
		}
		t2 = t2 && t6;
		t6 = bwant >= 1049.0f;
		t2 = t2 && t6;
		if (QI(t2))
		{
			// normalize(bolt.velocity) * fwd > 0.999);
			t6 = qdot(qbi::normalize(E(bolt)->velocity), fwd);
			t6 = t6 > 0.999000013f;
		}
		qc::VR_ADXbow_Report(QI(t5), float(t2 && t6));
		// (bspeed > 0) ? vlen(bolt.origin - groove) : -1, p.launchofs), bspeed > 0 && vlen(bolt.origin - groove) < 0.5 &&
		if (bspeed > 0.0f)
		{
			t2 = qbi::vlen(E(bolt)->origin - groove);
			ternary_77503 = t2;
		}
		else
		{
			ternary_77503 = -1.0f;
		}
		QBUILTIN(qb::sprintf, QSTR(70684, "its bolt leaves from the drawn bolt's place (%.2f off; launc..."), ternary_77503, E(p)->launchofs);
		t2 = bspeed > 0.0f;
		t5 = F(OFS_RETURN);
		if (QI(t2))
		{
			t6 = qbi::vlen(E(bolt)->origin - groove) < 0.5f;
		}
		t2 = t2 && t6;
		if (QI(t2))
		{
			// (!cvar_hget(cvarh_vr_adgun_crossbow_anim) || p.launchofs != '0 0 0'));
			t6 = !qbi::cvar_hget(G->cvarh_vr_adgun_crossbow_anim);
			if (!QI(t6))
			{
				t7 = qvne(E(p)->launchofs, glm::vec3(0.0f, 0.0f, 0.0f));
			}
			t6 = t6 || t7;
		}
		qc::VR_ADXbow_Report(QI(t5), float(t2 && t6));
		// vr_adxb_step = 2;
		G->vr_adxb_step = 2.0f;
		// self.nextthink = time + 1;
		QSETF(G->self, fld::nextthink, 632078, G->time + 1.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_adxb_step == 2)
	if (G->vr_adxb_step == 2.0f)
	{
		// hit = 100000 - vr_adgun_test_target.health;
		hit = 100000.0f - E(G->vr_adgun_test_target)->health;
		// VRGetEntWeaponClip(p, cVR_MainHand), hit), hit > 0 && VRGetEntWeaponClip(p, cVR_MainHand) == vr_adxb_clip - 1);
		F(OFS_RETURN) = qc::VRGetEntWeaponClip(p, G->TRUE_);
		QBUILTIN(qb::sprintf, QSTR(70685, "main hand fired: bolts %g -> %g, the target took %g"), G->vr_adxb_clip, F(OFS_RETURN), hit);
		t2 = hit > 0.0f;
		t5 = F(OFS_RETURN);
		if (QI(t2))
		{
			F(OFS_RETURN) = qc::VRGetEntWeaponClip(p, G->TRUE_);
			t6 = F(OFS_RETURN) == (G->vr_adxb_clip - 1.0f);
		}
		qc::VR_ADXbow_Report(QI(t5), float(t2 && t6));
		// vr_adxb_clip = VRGetEntWeaponClip(p, cVR_MainHand);
		G->vr_adxb_clip = qc::VRGetEntWeaponClip(p, G->TRUE_);
		// self = p;
		G->self = p;
		// setHolsterWeapon(QVR_HS_LEFT_HIP_HOLSTER, WID_FIST);
		qc::setHolsterWeapon(G->AID_LAVA_NAILS_, 0.0f);
		// setHolsterWeaponModel(QVR_HS_LEFT_HIP_HOLSTER, WeaponIdToModel(WID_FIST, 0));
		I(OFS_RETURN) = qc::WeaponIdToModel(0.0f, 0.0f);
		qc::setHolsterWeaponModel(G->AID_LAVA_NAILS_, QI(F(OFS_RETURN)));
		// setHolsterWeaponFlags(QVR_HS_LEFT_HIP_HOLSTER, 0);
		qc::setHolsterWeaponFlags(G->AID_LAVA_NAILS_, 0.0f);
		// VRSetEntHolsterWeaponInst(p, QVR_HS_LEFT_HIP_HOLSTER, world);
		qc::VRSetEntHolsterWeaponInst(p, G->AID_LAVA_NAILS_, G->world);
		// float freeHip = (getHolsterWeapon(QVR_HS_LEFT_HIP_HOLSTER) == WID_FIST);
		freeHip = qc::getHolsterWeapon(G->AID_LAVA_NAILS_) == 0.0f;
		// if(freeHip)
		if (freeHip != 0.0f)
		{
			// VRHolsterHandWeapon(p, cVR_MainHand, QVR_HS_LEFT_HIP_HOLSTER);
			qc::VRHolsterHandWeapon(p, G->TRUE_, G->AID_LAVA_NAILS_);
		}
		// float inHolster = getHolsterWeapon(QVR_HS_LEFT_HIP_HOLSTER);
		inHolster = qc::getHolsterWeapon(G->AID_LAVA_NAILS_);
		// entity hinst = VRGetEntHolsterWeaponInst(p, QVR_HS_LEFT_HIP_HOLSTER);
		hinst = qc::VRGetEntHolsterWeaponInst(p, G->AID_LAVA_NAILS_);
		// self = was;
		G->self = was;
		// p.holsterweaponmodel2, hinst ? hinst.wi_clip : -1, VRGetEntWeapon(p, cVR_MainHand)),
		if (hinst)
		{
			ternary_77507 = E(hinst)->wi_clip;
		}
		else
		{
			ternary_77507 = -1.0f;
		}
		t2 = E(p)->weapon;
		// freeHip && inHolster == WID_ADCROSSBOW && p.holsterweaponmodel2 == WeaponIdToModel(WID_ADCROSSBOW, 0) &&
		t6 = QBUILTINF(qb::sprintf, QSTR(70686, "holstered at the left hip (holster %g, model %s, %g bolts; h..."), inHolster, QF(E(p)->holsterweaponmodel2), ternary_77507, t2 + (E(p)->weapon2 * 0.0f));
		t7 = freeHip && (inHolster == 28.0f);
		if (QI(t7))
		{
			t8 = E(p)->holsterweaponmodel2;
			t8 = QI(QCPP_SEQ(t8, qc::WeaponIdToModel(28.0f, 0.0f)));
		}
		t7 = t7 && QF(t8);
		if (QI(t7))
		{
			// hinst.wi_clip == vr_adxb_clip && VRGetEntWeapon(p, cVR_MainHand) == WID_FIST);
			t8 = QI(E(hinst)->wi_clip == G->vr_adxb_clip);
		}
		t7 = t7 && QF(t8);
		if (QI(t7))
		{
			t8 = QI(E(p)->weapon);
			t10 = (QF(t8) + (E(p)->weapon2 * 0.0f)) == 0.0f;
		}
		qc::VR_ADXbow_Report(QI(t6), float(t7 && t10));
		// self = p;
		G->self = p;
		// VRSetHandEmpty(p, cVR_OffHand);
		qc::VRSetHandEmpty(p, G->cVR_OffHand);
		// VRDrawHolsterWeapon(p, cVR_OffHand, QVR_HS_LEFT_HIP_HOLSTER);
		qc::VRDrawHolsterWeapon(p, G->cVR_OffHand, G->AID_LAVA_NAILS_);
		// self = was;
		G->self = was;
		// VR_ADXbow_Report(sprintf("drawn into the off hand (weapon %g, %g bolts)", VRGetEntWeapon(p, cVR_OffHand),
		t10 = E(p)->weapon2;
		t11 = (E(p)->weapon * 0.0f) + t10;
		// VRGetEntWeaponClip(p, cVR_OffHand)), VRGetEntWeapon(p, cVR_OffHand) == WID_ADCROSSBOW &&
		F(OFS_RETURN) = qc::VRGetEntWeaponClip(p, G->cVR_OffHand);
		t11 = QBUILTINF(qb::sprintf, QSTR(70687, "drawn into the off hand (weapon %g, %g bolts)"), t11, F(OFS_RETURN));
		t14 = E(p)->weapon2;
		t15 = QI(((E(p)->weapon * 0.0f) + t14) == 28.0f);
		if (t15)
		{
			// VRGetEntWeaponClip(p, cVR_OffHand) == vr_adxb_clip);
			F(OFS_RETURN) = qc::VRGetEntWeaponClip(p, G->cVR_OffHand);
			t16 = F(OFS_RETURN) == G->vr_adxb_clip;
		}
		qc::VR_ADXbow_Report(QI(t11), float(QF(t15) && t16));
		// VR_ADXbow_Target(p, cVR_OffHand);
		qc::VR_ADXbow_Target(p, G->cVR_OffHand);
		// self = p;
		G->self = p;
		// VR_EnemyGun_Attack(cVR_OffHand, WID_ADCROSSBOW, 0, &self.attack_finished);
		t11 = QF(QCPP_ADDRESS(G->self, fld::attack_finished, 632225));
		qc::VR_EnemyGun_Attack(G->cVR_OffHand, 28.0f, 0.0f, QI(t11));
		// self = was;
		G->self = was;
		// vr_adxb_step = 3;
		G->vr_adxb_step = 3.0f;
		// self.nextthink = time + 1;
		QSETF(G->self, fld::nextthink, 632234, G->time + 1.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// hit = 100000 - vr_adgun_test_target.health;
	hit = 100000.0f - E(G->vr_adgun_test_target)->health;
	// VRGetEntWeaponClip(p, cVR_OffHand), hit), hit > 0 && VRGetEntWeaponClip(p, cVR_OffHand) == vr_adxb_clip - 1);
	F(OFS_RETURN) = qc::VRGetEntWeaponClip(p, G->cVR_OffHand);
	QBUILTIN(qb::sprintf, QSTR(70688, "off hand fired: bolts %g -> %g, the target took %g"), G->vr_adxb_clip, F(OFS_RETURN), hit);
	t11 = hit > 0.0f;
	t15 = QI(F(OFS_RETURN));
	if (QI(t11))
	{
		F(OFS_RETURN) = qc::VRGetEntWeaponClip(p, G->cVR_OffHand);
		t16 = F(OFS_RETURN) == (G->vr_adxb_clip - 1.0f);
	}
	qc::VR_ADXbow_Report(t15, float(t11 && t16));
	// VR_ADXbow_Hold(p, cVR_OffHand);
	qc::VR_ADXbow_Hold(p, G->cVR_OffHand);
	// bprint(sprintf("adxb: crossbow test %s\n", vr_adxb_ok ? "PASS" : "FAIL"));
	if (G->vr_adxb_ok != 0.0f)
	{
		ternary_77508 = QSTR(53499, "PASS");
	}
	else
	{
		ternary_77508 = QSTR(53500, "FAIL");
	}
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70689, "adxb: crossbow test %s\n"), ternary_77508));
	// cvar_set("vr_weapon_grip_mode", ftos(vr_adxb_grip));
	QBUILTIN(qb::ftos, G->vr_adxb_grip);
	QBUILTIN(qb::cvar_set, QSTR(53380, "vr_weapon_grip_mode"), F(OFS_RETURN));
	// remove(vr_adgun_test_target);
	QBUILTIN(qb::remove, G->vr_adgun_test_target);
	// vr_adgun_test_target = world;
	G->vr_adgun_test_target = G->world;
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
	QCPP_LEAVE(); return;
}

// vr_ad_enemyguns_test.qc:565
void VR_ADFred_Report (int xWhat, float xOk)
{
	QCPP_ENTERF(19676, 2);
	int ternary;
	// bprint(sprintf("adfred: %s: %s\n", xWhat, xOk ? "PASS" : "FAIL"));
	if (xOk != 0.0f)
	{
		ternary = QSTR(53499, "PASS");
	}
	else
	{
		ternary = QSTR(53500, "FAIL");
	}
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70690, "adfred: %s: %s\n"), xWhat, ternary));
	// vr_adfred_ok = (vr_adfred_ok && xOk);
	G->vr_adfred_ok = G->vr_adfred_ok && xOk;
	// };
	QCPP_LEAVE(); return;
}

// vr_ad_enemyguns_test.qc:571
void VR_ADFred_Think ()
{
	QCPP_ENTERF(19677, 3);
	float t1 = F(77495); // (read before written on a path: the VM's slot)
	float t2 = F(77496); // (read before written on a path: the VM's slot)
	float t5 = F(86800); // (read before written on a path: the VM's slot)
	float cut, ternary_77490, ternary_77491, t0, t3;
	int p, k, m, ternary, w, t, ternary_77489, os, ternary_77493;
	// entity p = self.owner;
	p = E(G->self)->owner;
	// if(vr_adfred_step == 0)
	if (G->vr_adfred_step == 0.0f)
	{
		// entity k = world;
		k = G->world;
		// for(entity m = nextent(world); m; m = nextent(m))
		m = QBUILTINI(qb::nextent, G->world);
		for (;;)
		{
			QCPP_LOOP(1);
			if (!m) break;
			// if(m.ad_classtype == ad_CT_MONFREDDIE && m.health > 0 && (!k || vlen(m.origin - p.origin) < vlen(k.origin - p.origin)))
			t0 = E(m)->ad_classtype == G->ad_CT_MONFREDDIE;
			if (QI(t0))
			{
				t1 = E(m)->health > 0.0f;
			}
			t0 = t0 && t1;
			if (QI(t0))
			{
				t1 = QCPP_ENOT(k);
				if (!QI(t1))
				{
					t2 = qbi::vlen(E(m)->origin - E(p)->origin);
					t2 = t2 < qbi::vlen(E(k)->origin - E(p)->origin);
				}
				t1 = t1 || t2;
			}
			if (t0 && t1)
			{
				// k = m;
				k = m;
			}
			// }
			m = QBUILTINI(qb::nextent, m);
		}
		// VR_ADFred_Report("a living Freddie near you", k != world);
		qc::VR_ADFred_Report(QSTR(70691, "a living Freddie near you"), float(k != G->world));
		// if(!k)
		if (!k)
		{
			// remove(self);
			QBUILTIN(qb::remove, G->self);
			// return;
			QCPP_LEAVE(); return;
		}
		// self.enemy = k;
		QSETI(G->self, fld::enemy, 632340, k);
		// if(vr_adfred_gib)
		if (G->vr_adfred_gib != 0.0f)
		{
			// vr_adfred_drops = vr_adgun_freddie_drops;
			G->vr_adfred_drops = G->vr_adgun_freddie_drops;
			// k.health = 1; // (gibbed whole: far past his gib health)
			QSETF(k, fld::health, 632345, 1.0f);
			// T_Damage(k, p, p, 1000);
			qc::T_Damage(k, p, p, 1000.0f);
			// VR_ADFred_Report(sprintf("gibbed whole (health %g, gibbed %g)", k.health, k.ad_gibbed), k.ad_gibbed);
			QBUILTIN(qb::sprintf, QSTR(70692, "gibbed whole (health %g, gibbed %g)"), E(k)->health, E(k)->ad_gibbed);
			qc::VR_ADFred_Report(QI(F(OFS_RETURN)), E(k)->ad_gibbed);
			// VR_ADFred_Report(sprintf("a super nailgun dropped (%g)", vr_adgun_freddie_drops - vr_adfred_drops),
			QBUILTIN(qb::sprintf, QSTR(70693, "a super nailgun dropped (%g)"), G->vr_adgun_freddie_drops - G->vr_adfred_drops);
			// vr_adgun_freddie_drops == vr_adfred_drops + 1);
			qc::VR_ADFred_Report(QI(F(OFS_RETURN)), float(G->vr_adgun_freddie_drops == (G->vr_adfred_drops + 1.0f)));
			// vr_adfred_step = 2;
			G->vr_adfred_step = 2.0f;
			// self.nextthink = time + 1.5; // (the drop lands)
			QSETF(G->self, fld::nextthink, 632370, G->time + 1.5f);
			// return;
			QCPP_LEAVE(); return;
		}
		// k.health = 1; // (killed, not gibbed: a body to cut)
		QSETF(k, fld::health, 632373, 1.0f);
		// T_Damage(k, p, p, 5);
		qc::T_Damage(k, p, p, 5.0f);
		// VR_ADFred_Report(sprintf("killed (health %g)", k.health), k.health <= 0);
		QBUILTIN(qb::sprintf, QSTR(60461, "killed (health %g)"), E(k)->health);
		qc::VR_ADFred_Report(QI(F(OFS_RETURN)), float(E(k)->health <= 0.0f));
		// vr_adfred_step = 1;
		G->vr_adfred_step = 1.0f;
		// self.nextthink = time + 0.3;
		QSETF(G->self, fld::nextthink, 632390, G->time + 0.300000012f);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_adfred_step == 1)
	if (G->vr_adfred_step == 1.0f)
	{
		// vr_adfred_drops = vr_adgun_freddie_drops;
		G->vr_adfred_drops = G->vr_adgun_freddie_drops;
		// vr_limb_last = world;
		G->vr_limb_last = G->world;
		// float cut = VR_Limb_Cut(self.enemy, p, '0 -200 100', QVR_DECAP_SWING, VR_AD_FREDDIE_GUNBONE, FALSE);
		cut = qc::VR_Limb_Cut(QI(QF(E(G->self)->enemy)), p, glm::vec3(0.0f, -200.0f, 100.0f), G->TRUE_, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, G->cVR_OffHand);
		// vr_limb_last ? vr_limb_last.model : "no piece"), cut);
		if (G->vr_limb_last)
		{
			ternary = E(G->vr_limb_last)->model;
		}
		else
		{
			ternary = QSTR(70698, "no piece");
		}
		qc::VR_ADFred_Report(QI(QBUILTINF(qb::sprintf, QSTR(70697, "his gun arm (bone %g) cut off: %s"), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, ternary)), cut);
		// VR_ADFred_Report(sprintf("a super nailgun dropped (%g)", vr_adgun_freddie_drops - vr_adfred_drops),
		QBUILTIN(qb::sprintf, QSTR(70693, "a super nailgun dropped (%g)"), G->vr_adgun_freddie_drops - G->vr_adfred_drops);
		// vr_adgun_freddie_drops == vr_adfred_drops + 1);
		qc::VR_ADFred_Report(QI(F(OFS_RETURN)), float(G->vr_adgun_freddie_drops == (G->vr_adfred_drops + 1.0f)));
		// vr_adfred_step = 2;
		G->vr_adfred_step = 2.0f;
		// self.nextthink = time + 1.5; // (the drop lands)
		QSETF(G->self, fld::nextthink, 632427, G->time + 1.5f);
		// return;
		QCPP_LEAVE(); return;
	}
	// entity w = world;
	w = G->world;
	// for(entity t = find(world, classname, "thrown_weapon"); t; t = find(t, classname, "thrown_weapon"))
	t = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53755, "thrown_weapon"));
	for (;;)
	{
		QCPP_LOOP(1);
		if (!t) break;
		// if(t.weapon == WID_SUPER_NAILGUN)
		if (E(t)->weapon == 7.0f)
		{
			// w = t;
			w = t;
		}
		// }
		t = QBUILTINI(qb::find, t, fld::classname, QSTR(53755, "thrown_weapon"));
	}
	// VR_ADFred_Report(sprintf("it lies (%s, %g in it, %.0f from his body)", w ? w.model : "none", w ? w.weaponinst.wi_clip : 0,
	if (w)
	{
		ternary_77489 = E(w)->model;
	}
	else
	{
		ternary_77489 = QSTR(53491, "none");
	}
	if (w)
	{
		ternary_77490 = E(E(w)->weaponinst)->wi_clip;
	}
	else
	{
		ternary_77490 = 0.0f;
		// w ? vlen(w.origin - self.enemy.origin) : -1),
	}
	if (w)
	{
		t0 = qbi::vlen(E(w)->origin - E(E(G->self)->enemy)->origin);
		ternary_77491 = t0;
	}
	else
	{
		ternary_77491 = -1.0f;
	}
	QBUILTIN(qb::sprintf, QSTR(70699, "it lies (%s, %g in it, %.0f from his body)"), ternary_77489, ternary_77490, ternary_77491);
	// w != world && w.modelindex > 0 && w.weaponinst.wi_clip == WeaponIdToBaseClipSize(WID_SUPER_NAILGUN));
	t0 = w != G->world;
	t1 = F(OFS_RETURN);
	if (QI(t0))
	{
		t2 = E(w)->modelindex > 0.0f;
	}
	t0 = t0 && t2;
	if (QI(t0))
	{
		t2 = E(E(w)->weaponinst)->wi_clip;
		t2 = t2 == qc::WeaponIdToBaseClipSize(7.0f);
	}
	qc::VR_ADFred_Report(QI(t1), float(t0 && t2));
	// if(w)
	if (w)
	{
		// VR_ADWeapons_Take(p, w);
		qc::VR_ADWeapons_Take(p, w);
		// VR_ADFred_Report(sprintf("taken into the main hand (weapon %g)", VRGetEntWeapon(p, cVR_MainHand)),
		t0 = E(p)->weapon;
		// VRGetEntWeapon(p, cVR_MainHand) == WID_SUPER_NAILGUN);
		t2 = QBUILTINF(qb::sprintf, QSTR(70700, "taken into the main hand (weapon %g)"), t0 + (E(p)->weapon2 * 0.0f));
		t3 = E(p)->weapon;
		t5 = (t3 + (E(p)->weapon2 * 0.0f)) == 7.0f;
		qc::VR_ADFred_Report(QI(t2), t5);
	}
	// if(!vr_adfred_gib && self.enemy.ad_classtype == ad_CT_MONFREDDIE && !self.enemy.ad_gibbed)
	t2 = !G->vr_adfred_gib;
	if (QI(t2))
	{
		t5 = E(E(G->self)->enemy)->ad_classtype == G->ad_CT_MONFREDDIE;
	}
	t2 = t2 && t5;
	if (QI(t2))
	{
		t5 = !E(E(G->self)->enemy)->ad_gibbed;
	}
	if (t2 && t5)
	{
		// vr_adfred_drops = vr_adgun_freddie_drops;
		G->vr_adfred_drops = G->vr_adgun_freddie_drops;
		// entity os = self;
		os = G->self;
		// self = self.enemy;
		G->self = E(G->self)->enemy;
		// ad_monster_ThrowGib();
		qc::ad_monster_ThrowGib();
		// self = os;
		G->self = os;
		// vr_adgun_freddie_drops - vr_adfred_drops), self.enemy.ad_gibbed && vr_adgun_freddie_drops == vr_adfred_drops);
		QBUILTIN(qb::sprintf, QSTR(70701, "his body gibbed after the cut: no second super nailgun (%g)"), G->vr_adgun_freddie_drops - G->vr_adfred_drops);
		t2 = E(E(G->self)->enemy)->ad_gibbed;
		qc::VR_ADFred_Report(QI(F(OFS_RETURN)), float(t2 && (G->vr_adgun_freddie_drops == G->vr_adfred_drops)));
	}
	// bprint(sprintf("adfred: Freddie's super nailgun test %s\n", vr_adfred_ok ? "PASS" : "FAIL"));
	if (G->vr_adfred_ok != 0.0f)
	{
		ternary_77493 = QSTR(53499, "PASS");
	}
	else
	{
		ternary_77493 = QSTR(53500, "FAIL");
	}
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70702, "adfred: Freddie's super nailgun test %s\n"), ternary_77493));
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
	QCPP_LEAVE(); return;
}

// vr_ad_enemyguns_test.qc:663
int AD_FuelTank_Nearest (int p)
{
	QCPP_ENTERF(19678, 5);
	float t2 = F(77487); // (read before written on a path: the VM's slot)
	float t0;
	int best, t;
	bool t1;
	// entity best = world;
	best = G->world;
	// for(entity t = find(world, classname, "thrown_weapon"); t; t = find(t, classname, "thrown_weapon"))
	t = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53755, "thrown_weapon"));
	for (;;)
	{
		QCPP_LOOP(1);
		if (!t) break;
		// if(VR_FuelTank_Fuelled(t.weapon) && (!best || vlen(t.origin - p.origin) < vlen(best.origin - p.origin)))
		t0 = qc::VR_FuelTank_Fuelled(E(t)->weapon);
		t1 = t0 != 0.0f;
		if (t1)
		{
			t1 = QCPP_ENOT(best);
			if (!t1)
			{
				t2 = qbi::vlen(E(t)->origin - E(p)->origin);
				t2 = t2 < qbi::vlen(E(best)->origin - E(p)->origin);
			}
			t1 = t1 || t2;
		}
		if (t0 && t1)
		{
			// best = t;
			best = t;
		}
		// }
		t = QBUILTINI(qb::find, t, fld::classname, QSTR(53755, "thrown_weapon"));
	}
	// return best;
	return QRET(best);
}

// vr_ad_enemyguns_test.qc:676
void AD_FuelTankTest (float request, int p)
{
	QCPP_ENTERF(19679, 3);
	float tanks, guns, paired, orphans, bare, gw, ternary, hand, ternary_77495, dh, ternary_77498, dw, bursts, ternary_77513, ternary_77515, t0, t1, t8, t9;
	int was, e, g_, ternary_77496, ternary_77500, n, ternary_77502, ternary_77503, ct, ternary_77505, k, m, ternary_77508, ternary_77509, bg, bt, sg, ternary_77516;
	// entity was = self;
	was = G->self;
	// if(request == 150)
	if (request == 150.0f)
	{
		// float tanks = 0, guns = 0, paired = 0, orphans = 0, bare = 0;
		tanks = 0.0f;
		guns = 0.0f;
		paired = 0.0f;
		orphans = 0.0f;
		bare = 0.0f;
		// for(entity e = nextent(world); e; e = nextent(e))
		e = QBUILTINI(qb::nextent, G->world);
		for (;;)
		{
			QCPP_LOOP(1);
			if (!e) break;
			// if(e.classname == "vr_fueltank")
			if (QCPP_SEQ(E(e)->classname, QSTR(55109, "vr_fueltank")))
			{
				// tanks++;
				tanks = tanks + 1.0f;
				// entity g = VR_FuelTank_Gun(e);
				g_ = qc::VR_FuelTank_Gun(e);
				// if(g)
				if (g_)
				{
					// paired++;
					paired = paired + 1.0f;
					// e.origin, vlen(e.origin - g.origin) / VRMetersToUnits()));
					t0 = qbi::vlen(E(e)->origin - E(g_)->origin);
					t0 = t0 / qc::VRMetersToUnits();
					QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70703, "fueltank: gun %s at %v, tank %s at %v, %.2f m apart\n"), QF(E(g_)->netname), E(g_)->origin, QF(E(e)->model), E(e)->origin, t0));
					// else
					// orphans++;
				}
				else
				{
					orphans = orphans + 1.0f;
					// else if(e.classname == "thrown_weapon" && VR_FuelTank_Fuelled(e.weapon))
				}
			}
			else
			{
				t0 = QCPP_SEQ(E(e)->classname, QSTR(53755, "thrown_weapon"));
				if (QI(t0))
				{
					F(OFS_RETURN) = qc::VR_FuelTank_Fuelled(E(e)->weapon);
				}
				if (t0 && F(OFS_RETURN))
				{
					// guns++;
					guns = guns + 1.0f;
					// bare += !VR_FuelTank_Of(e);
					t0 = QCPP_ENOT(qc::VR_FuelTank_Of(e));
					bare = bare + t0;
				}
				// }
			}
			e = QBUILTINI(qb::nextent, e);
		}
		// "%g made\n", tanks, guns, paired, orphans, bare, vr_fueltank_made));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70704, "fueltank: %g tanks, %g fuelled guns lying about, %g paired, ..."), tanks, guns, paired, orphans, bare, G->vr_fueltank_made));
		// bprint(sprintf("fueltank: hands %g %g, holsters %g %g\n", p.weapon, p.weapon2, p.holsterweapon0, p.holsterweapon2));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70705, "fueltank: hands %g %g, holsters %g %g\n"), E(p)->weapon, E(p)->weapon2, E(p)->holsterweapon0, E(p)->holsterweapon2));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(request == 151 || request == 152)
	if ((request == 151.0f) || (request == 152.0f))
	{
		// float gw = request == 151 ? WID_ADPYRO : WID_ADFUMIGATOR;
		if (request == 151.0f)
		{
			ternary = 26.0f;
		}
		else
		{
			ternary = 27.0f;
		}
		gw = ternary;
		// float hand = request == 151 ? cVR_MainHand : cVR_OffHand;
		if (request == 151.0f)
		{
			ternary_77495 = G->TRUE_;
		}
		else
		{
			ternary_77495 = G->cVR_OffHand;
		}
		hand = ternary_77495;
		// self = p;
		G->self = p;
		// VR_ADGun_Ensure(gw);
		qc::VR_ADGun_Ensure(gw);
		// VR_WeaponUtil_EntAddWeapon(self, gw);
		qc::VR_WeaponUtil_EntAddWeapon(G->self, gw);
		// VRGiveEntWeapon(self, hand, gw, 0, WeaponIdToBaseClipSize(gw));
		F(OFS_RETURN) = qc::WeaponIdToBaseClipSize(gw);
		qc::VRGiveEntWeapon(G->self, hand, gw, 0.0f, F(OFS_RETURN));
		// W_SetCurrentAmmoFor(hand);
		qc::W_SetCurrentAmmoFor(hand);
		// self = was;
		G->self = was;
		// bprint(sprintf("fueltank: %s in the %s hand\n", VR_ADGun_Name(gw), request == 151 ? "main" : "off"));
		I(OFS_RETURN) = qc::VR_ADGun_Name(gw);
		t1 = F(OFS_RETURN);
		if (request == 151.0f)
		{
			ternary_77496 = QSTR(53493, "main");
		}
		else
		{
			ternary_77496 = QSTR(53494, "off");
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70706, "fueltank: %s in the %s hand\n"), t1, ternary_77496));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(request == 153 || request == 154)
	if ((request == 153.0f) || (request == 154.0f))
	{
		// float dh = request == 153 ? cVR_MainHand : cVR_OffHand;
		if (request == 153.0f)
		{
			ternary_77498 = G->TRUE_;
		}
		else
		{
			ternary_77498 = G->cVR_OffHand;
		}
		dh = ternary_77498;
		// float dw = VRGetEntWeapon(p, dh);
		dw = (E(p)->weapon * (dh != G->cVR_OffHand)) + (E(p)->weapon2 * (dh == G->cVR_OffHand));
		// self = p;
		G->self = p;
		// DropWeaponInHand(p, dh, dw, VRGetEntWeaponFlags(p, dh));
		qc::DropWeaponInHand(p, dh, dw, (E(p)->weaponflags * (dh != G->cVR_OffHand)) + (E(p)->weaponflags2 * (dh == G->cVR_OffHand)));
		// self = was;
		G->self = was;
		// bprint(sprintf("fueltank: dropped %s from the %s hand\n", WeaponIdToWeaponName(dw), request == 153 ? "main" : "off"));
		I(OFS_RETURN) = qc::WeaponIdToWeaponName(dw);
		t9 = F(OFS_RETURN);
		if (request == 153.0f)
		{
			ternary_77500 = QSTR(53493, "main");
		}
		else
		{
			ternary_77500 = QSTR(53494, "off");
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70707, "fueltank: dropped %s from the %s hand\n"), t9, ternary_77500));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(request == 155 || request == 157)
	if ((request == 155.0f) || (request == 157.0f))
	{
		// entity n = AD_FuelTank_Nearest(p);
		n = qc::AD_FuelTank_Nearest(p);
		// if(!n)
		if (!n)
		{
			// bprint("fueltank: no fuelled gun lying about\n");
			QBUILTIN(qb::bprint, QSTR(70708, "fueltank: no fuelled gun lying about\n"));
			// return;
			QCPP_LEAVE(); return;
		}
		// bprint(sprintf("fueltank: %s at %v (its tank %s) %s\n", n.netname, n.origin, VR_FuelTank_Of(n) ? "there" : "none",
		t8 = QF(qc::VR_FuelTank_Of(n));
		if (QI(t8))
		{
			ternary_77502 = QSTR(61799, "there");
		}
		else
		{
			ternary_77502 = QSTR(53491, "none");
			// request == 155 ? "taken" : "removed"));
		}
		if (request == 155.0f)
		{
			ternary_77503 = QSTR(57358, "taken");
		}
		else
		{
			ternary_77503 = QSTR(70710, "removed");
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70709, "fueltank: %s at %v (its tank %s) %s\n"), QF(E(n)->netname), E(n)->origin, ternary_77502, ternary_77503));
		// if(request == 155)
		if (request == 155.0f)
		{
			// VR_ADWeapons_Take(p, n);
			qc::VR_ADWeapons_Take(p, n);
			// return;
			QCPP_LEAVE(); return;
		}
		// remove(n);
		QBUILTIN(qb::remove, n);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(request == 156)
	if (request == 156.0f)
	{
		// VR_ADGun_Ensure(WID_ADFUMIGATOR);
		qc::VR_ADGun_Ensure(27.0f);
		// VR_ADGun_Ensure(WID_ADPYRO);
		qc::VR_ADGun_Ensure(26.0f);
		// p.holsterweapon0 = WID_ADFUMIGATOR;
		QSETF(p, fld::holsterweapon0, 632802, 27.0f);
		// p.holsterweaponflags0 = 0;
		QSETF(p, fld::holsterweaponflags0, 632804, 0.0f);
		// p.holsterweaponinst0 = WeaponInst_Carried(WID_ADFUMIGATOR, WeaponIdToBaseClipSize(WID_ADFUMIGATOR), 0);
		F(OFS_RETURN) = qc::WeaponIdToBaseClipSize(27.0f);
		I(OFS_RETURN) = qc::WeaponInst_Carried(27.0f, F(OFS_RETURN), 0.0f);
		QSETI(p, fld::holsterweaponinst0, 632812, I(OFS_RETURN));
		// p.holsterweaponmodel0 = WeaponIdToModel(WID_ADFUMIGATOR, 0);
		I(OFS_RETURN) = qc::WeaponIdToModel(27.0f, 0.0f);
		QSETI(p, fld::holsterweaponmodel0, 632817, I(OFS_RETURN));
		// p.holsterweapon2 = WID_ADPYRO;
		QSETF(p, fld::holsterweapon2, 632819, 26.0f);
		// p.holsterweaponflags2 = 0;
		QSETF(p, fld::holsterweaponflags2, 632821, 0.0f);
		// p.holsterweaponinst2 = WeaponInst_Carried(WID_ADPYRO, WeaponIdToBaseClipSize(WID_ADPYRO), 0);
		F(OFS_RETURN) = qc::WeaponIdToBaseClipSize(26.0f);
		I(OFS_RETURN) = qc::WeaponInst_Carried(26.0f, F(OFS_RETURN), 0.0f);
		QSETI(p, fld::holsterweaponinst2, 632829, I(OFS_RETURN));
		// p.holsterweaponmodel2 = WeaponIdToModel(WID_ADPYRO, 0);
		I(OFS_RETURN) = qc::WeaponIdToModel(26.0f, 0.0f);
		QSETI(p, fld::holsterweaponmodel2, 632834, I(OFS_RETURN));
		// bprint("fueltank: the sprayer in holster 0, the flamethrower in holster 2\n");
		QBUILTIN(qb::bprint, QSTR(70711, "fueltank: the sprayer in holster 0, the flamethrower in hols..."));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(request == 160)
	if (request == 160.0f)
	{
		// entity ct = VR_FuelTank_Of(AD_FuelTank_Nearest(p));
		ct = qc::VR_FuelTank_Of(QI(QF(qc::AD_FuelTank_Nearest(p))));
		// if(ct)
		if (ct)
		{
			// VR_Carry_Start(p, cVR_MainHand, ct);
			qc::VR_Carry_Start(p, G->TRUE_, ct);
		}
		// bprint(sprintf("fueltank: tank %s, carried by %s\n", ct ? "there" : "none", ct.carry_player.classname));
		if (ct)
		{
			ternary_77505 = QSTR(61799, "there");
		}
		else
		{
			ternary_77505 = QSTR(53491, "none");
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70712, "fueltank: tank %s, carried by %s\n"), ternary_77505, QF(E(E(ct)->carry_player)->classname)));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(request == 159)
	if (request == 159.0f)
	{
		// entity k = AD_FuelTank_Nearest(p);
		k = qc::AD_FuelTank_Nearest(p);
		// if(k)
		if (k)
		{
			// makevectors(p.angles_y * '0 1 0');
			QBUILTIN(qb::makevectors, E(p)->angles.y * glm::vec3(0.0f, 1.0f, 0.0f));
			// k.velocity = v_right * 700 + '0 0 250';
			QSETV3(k, fld::velocity, 632874, (G->v_right * 700.0f) + glm::vec3(0.0f, 0.0f, 250.0f));
			// bprint(sprintf("fueltank: %s kicked from %v\n", k.netname, k.origin));
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70713, "fueltank: %s kicked from %v\n"), QF(E(k)->netname), E(k)->origin));
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(request == 158)
	if (request == 158.0f)
	{
		// entity m = VR_ADWeapons_Make(p, 319, 64);
		m = qc::VR_ADWeapons_Make(p, 319.0f, 64.0f);
		// bprint(sprintf("fueltank: made %s, its tank %s\n", m ? m.netname : "nothing", VR_FuelTank_Of(m) ? "there" : "none"));
		if (m)
		{
			ternary_77508 = E(m)->netname;
		}
		else
		{
			ternary_77508 = QSTR(54835, "nothing");
		}
		t8 = QF(qc::VR_FuelTank_Of(m));
		if (QI(t8))
		{
			ternary_77509 = QSTR(61799, "there");
		}
		else
		{
			ternary_77509 = QSTR(53491, "none");
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70714, "fueltank: made %s, its tank %s\n"), ternary_77508, ternary_77509));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(request == 161 || request == 162)
	if ((request == 161.0f) || (request == 162.0f))
	{
		// entity bg = AD_FuelTank_Nearest(p);
		bg = qc::AD_FuelTank_Nearest(p);
		// entity bt = VR_FuelTank_Of(bg);
		bt = qc::VR_FuelTank_Of(bg);
		// if(!bt)
		if (!bt)
		{
			// bprint("fueltank: no tank to shoot\n");
			QBUILTIN(qb::bprint, QSTR(70715, "fueltank: no tank to shoot\n"));
			// return;
			QCPP_LEAVE(); return;
		}
		// if(request == 162 && bg.weaponinst)
		if ((request == 162.0f) && QF(E(bg)->weaponinst))
		{
			// bg.weaponinst.wi_clip = floor(WeaponIdToBaseClipSize(bg.weapon) * clamp(cvar_hget(cvarh_temp1), 0, 1));
			t8 = QF(E(bg)->weaponinst);
			F(OFS_RETURN) = qc::WeaponIdToBaseClipSize(E(bg)->weapon);
			t9 = F(OFS_RETURN);
			F(OFS_RETURN) = qbi::floor(t9 * qc::clamp(qbi::cvar_hget(G->cvarh_temp1), 0.0f, 1.0f));
			QSETF(QI(t8), fld::wi_clip, 632938, F(OFS_RETURN));
		}
		// float bursts = vr_fueltank_bursts;
		bursts = G->vr_fueltank_bursts;
		// T_Damage(bt, p, p, request == 161 ? 10 : 1000);
		if (request == 161.0f)
		{
			ternary_77513 = 10.0f;
		}
		else
		{
			ternary_77513 = 1000.0f;
		}
		qc::T_Damage(bt, p, p, ternary_77513);
		// vr_fueltank_bursts - bursts, vr_fueltank_burst_hit, bg.weaponinst.wi_clip));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70716, "fueltank: shot %s's tank: health %g, burst %g, reached %g, f..."), QF(E(bg)->netname), E(bt)->health, G->vr_fueltank_bursts - bursts, G->vr_fueltank_burst_hit, E(E(bg)->weaponinst)->wi_clip));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(request == 164)
	if (request == 164.0f)
	{
		// self = p;
		G->self = p;
		// VR_ADGun_Ensure(WID_ADPYRO);
		qc::VR_ADGun_Ensure(26.0f);
		// VR_WeaponUtil_EntAddWeapon(self, WID_ADPYRO);
		qc::VR_WeaponUtil_EntAddWeapon(G->self, 26.0f);
		// VRGiveEntWeapon(self, cVR_MainHand, WID_ADPYRO, QVR_WPNFLAG_TANK_BURST, 0);
		qc::VRGiveEntWeapon(G->self, G->TRUE_, 26.0f, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_, 0.0f);
		// W_SetCurrentAmmoFor(cVR_MainHand);
		qc::W_SetCurrentAmmoFor(G->TRUE_);
		// self = was;
		G->self = was;
		// bprint(sprintf("fueltank: a burst flamethrower in the main hand (flags %g)\n", p.weaponflags));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70717, "fueltank: a burst flamethrower in the main hand (flags %g)\n"), E(p)->weaponflags));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(request == 163)
	if (request == 163.0f)
	{
		// entity sg = AD_FuelTank_Nearest(p);
		sg = qc::AD_FuelTank_Nearest(p);
		// if(!sg)
		if (!sg)
		{
			// p.weapon, p.weaponflags, VRGetEntWeaponClip(p, cVR_MainHand), p.weapon2, p.weaponflags2,
			F(OFS_RETURN) = qc::VRGetEntWeaponClip(p, G->TRUE_);
			// VRGetEntWeaponClip(p, cVR_OffHand)));
			t8 = F(OFS_RETURN);
			F(OFS_RETURN) = qc::VRGetEntWeaponClip(p, G->cVR_OffHand);
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70718, "fueltank: no fuelled gun lying about; hands %g (flags %g, cl..."), E(p)->weapon, E(p)->weaponflags, t8, E(p)->weapon2, E(p)->weaponflags2, F(OFS_RETURN)));
			// return;
			QCPP_LEAVE(); return;
		}
		// (sg.weaponflags & QVR_WPNFLAG_TANK_BURST) ? 1 : 0, sg.vr_depleted, sg.weaponinst.wi_clip));
		if ((float)((int)E(sg)->weaponflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
		{
			ternary_77515 = 1.0f;
		}
		else
		{
			ternary_77515 = 0.0f;
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70719, "fueltank: %s at %v: burst %g, depleted %g, fuel %g, "), QF(E(sg)->netname), E(sg)->origin, ternary_77515, E(sg)->vr_depleted, E(E(sg)->weaponinst)->wi_clip));
		// bprint(sprintf("tank %s, force grab skips %g, bursts %g\n", VR_FuelTank_Of(sg) ? "there" : "none",
		t8 = QF(qc::VR_FuelTank_Of(sg));
		if (QI(t8))
		{
			ternary_77516 = QSTR(61799, "there");
		}
		else
		{
			ternary_77516 = QSTR(53491, "none");
			// VR_EnemyGun_DepletedSkipped(sg), vr_fueltank_bursts));
		}
		F(OFS_RETURN) = qc::VR_EnemyGun_DepletedSkipped(sg);
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70720, "tank %s, force grab skips %g, bursts %g\n"), ternary_77516, F(OFS_RETURN), G->vr_fueltank_bursts));
		// VRGetEntWeaponClip(p, cVR_MainHand), p.weapon2, p.weaponflags2, VRGetEntWeaponClip(p, cVR_OffHand)));
		F(OFS_RETURN) = qc::VRGetEntWeaponClip(p, G->TRUE_);
		t8 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VRGetEntWeaponClip(p, G->cVR_OffHand);
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70721, "fueltank: hands %g (flags %g, clip %g) %g (flags %g, clip %g..."), E(p)->weapon, E(p)->weaponflags, t8, E(p)->weapon2, E(p)->weaponflags2, F(OFS_RETURN)));
		// return;
		QCPP_LEAVE(); return;
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_ad_enemyguns_test.qc:865
int AD_TankField_Nearest (int p)
{
	QCPP_ENTERF(19680, 5);
	float t1 = F(77486); // (read before written on a path: the VM's slot)
	float t2 = F(77487); // (read before written on a path: the VM's slot)
	float t0;
	int best, f;
	// entity best = world;
	best = G->world;
	// for(entity f = find(world, classname, "vr_tankfield"); f; f = find(f, classname, "vr_tankfield"))
	f = QBUILTINI(qb::find, G->world, fld::classname, QSTR(70635, "vr_tankfield"));
	for (;;)
	{
		QCPP_LOOP(1);
		if (!f) break;
		// if(f.vr_tf_end > time && (!best || vlen(f.origin - p.origin) < vlen(best.origin - p.origin)))
		t0 = E(f)->vr_tf_end > G->time;
		if (QI(t0))
		{
			t1 = QCPP_ENOT(best);
			if (!QI(t1))
			{
				t2 = qbi::vlen(E(f)->origin - E(p)->origin);
				t2 = t2 < qbi::vlen(E(best)->origin - E(p)->origin);
			}
			t1 = t1 || t2;
		}
		if (t0 && t1)
		{
			// best = f;
			best = f;
		}
		// }
		f = QBUILTINI(qb::find, f, fld::classname, QSTR(70635, "vr_tankfield"));
	}
	// return best;
	return QRET(best);
}

// vr_ad_enemyguns_test.qc:878
void AD_TankField_PrintMon (int e)
{
	QCPP_ENTERF(19681, 1);
	float burning, poisoned, ternary, ternary_77486, ternary_77487;
	int t1 = I(86808); // (read before written on a path: the VM's slot)
	int t0;
	// if(!e)
	if (!e)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// float burning = (e.burn_fire != world && e.burn_fire.enemy == e);
	t0 = QI(E(e)->burn_fire != G->world);
	if (t0)
	{
		t1 = QI(E(E(e)->burn_fire)->enemy == e);
	}
	burning = QF(t0) && QF(t1);
	// float poisoned = (e.vr_adpoison != world && e.vr_adpoison.enemy == e);
	t0 = QI(E(e)->vr_adpoison != G->world);
	if (t0)
	{
		t1 = QI(E(E(e)->vr_adpoison)->enemy == e);
	}
	poisoned = QF(t0) && QF(t1);
	// burning ? e.burn_fire.burn_end - time : 0));
	if (burning != 0.0f)
	{
		ternary = E(E(e)->burn_fire)->burn_end - G->time;
	}
	else
	{
		ternary = 0.0f;
	}
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70722, "tankfield: %s at %v: health %g, burning %g (%.1f s more), "), QF(E(e)->classname), E(e)->origin, E(e)->health, burning, ternary));
	// bprint(sprintf("poisoned %g (%.1f/s, %.1f s more)\n", poisoned, poisoned ? e.vr_adpoison.dmg : 0,
	if (poisoned != 0.0f)
	{
		ternary_77486 = E(E(e)->vr_adpoison)->dmg;
	}
	else
	{
		ternary_77486 = 0.0f;
		// poisoned ? e.vr_adpoison.attack_finished - time : 0));
	}
	if (poisoned != 0.0f)
	{
		ternary_77487 = E(E(e)->vr_adpoison)->attack_finished - G->time;
	}
	else
	{
		ternary_77487 = 0.0f;
	}
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70723, "poisoned %g (%.1f/s, %.1f s more)\n"), poisoned, ternary_77486, ternary_77487));
	// };
	QCPP_LEAVE(); return;
}

// vr_ad_enemyguns_test.qc:892
void AD_TankFieldTest (float request, int p)
{
	QCPP_ENTERF(19682, 2);
	float t2 = F(77517); // (read before written on a path: the VM's slot)
	float n, flames, blood, ternary_77496, bursts, hp, firing, ends, on, t0, t1;
	int f, ternary, ternary_77487, fm, nf, was, ht, e, w, t, m, ternary_77505, ternary_77508, ternary_77509, fg, g_;
	glm::vec3 d, eye;
	// if(request == 175)
	if (request == 175.0f)
	{
		// float n = 0;
		n = 0.0f;
		// for(entity f = find(world, classname, "vr_tankfield"); f; f = find(f, classname, "vr_tankfield"))
		f = QBUILTINI(qb::find, G->world, fld::classname, QSTR(70635, "vr_tankfield"));
		for (;;)
		{
			QCPP_LOOP(1);
			if (!f) break;
			// n++;
			n = n + 1.0f;
			// bprint(sprintf("tankfield: %s at %v: %.1f s left of %.1f, reach %.0f, ", f.vr_tf_kind == 1 ? "fire" : "poison",
			if (E(f)->vr_tf_kind == 1.0f)
			{
				ternary = QSTR(55231, "fire");
			}
			else
			{
				ternary = QSTR(70634, "poison");
				// f.origin, f.vr_tf_end - time, f.vr_tf_end - f.vr_tf_start, f.vr_tf_radius));
			}
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70724, "tankfield: %s at %v: %.1f s left of %.1f, reach %.0f, "), ternary, E(f)->origin, E(f)->vr_tf_end - G->time, E(f)->vr_tf_end - E(f)->vr_tf_start, E(f)->vr_tf_radius));
			// bprint(sprintf("strength %.2f, loop step %g, whoosh %s\n", VR_TankField_Strength(f), f.vr_tf_level,
			F(OFS_RETURN) = qc::VR_TankField_Strength(f);
			// f.vr_tf_hush ? "on" : "off"));
			t1 = F(OFS_RETURN);
			if (E(f)->vr_tf_hush != 0.0f)
			{
				ternary_77487 = QSTR(58902, "on");
			}
			else
			{
				ternary_77487 = QSTR(53494, "off");
			}
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70725, "strength %.2f, loop step %g, whoosh %s\n"), t1, E(f)->vr_tf_level, ternary_77487));
			// }
			f = QBUILTINI(qb::find, f, fld::classname, QSTR(70635, "vr_tankfield"));
		}
		// n, vr_tankfield_made, vr_tankfield_hits, vr_tankfield_loops, vr_tankfield_whoosh));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70726, "tankfield: time %.2f: %g fields (%g made), %g reached, loops..."), G->time, n, G->vr_tankfield_made, G->vr_tankfield_hits, G->vr_tankfield_loops, G->vr_tankfield_whoosh));
		// float flames = 0;
		flames = 0.0f;
		// for(entity fm = find(world, classname, "vr_tankflame"); fm; fm = find(fm, classname, "vr_tankflame"))
		fm = QBUILTINI(qb::find, G->world, fld::classname, QSTR(70632, "vr_tankflame"));
		for (;;)
		{
			QCPP_LOOP(1);
			if (!fm) break;
			// flames++;
			flames = flames + 1.0f;
			// }
			fm = QBUILTINI(qb::find, fm, fld::classname, QSTR(70632, "vr_tankflame"));
		}
		// vr_tankflame_made, flames));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70727, "bursts %g, worn tanks made %g, 3D flames made %g (%g now), "), G->vr_fueltank_bursts, G->vr_fueltank_worn_made, G->vr_tankflame_made, flames));
		// bprint(sprintf("monsters' streams ended %g (on death or a drop %g); ", vr_ag_stream_ends, vr_ag_stream_ends_gone));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70728, "monsters' streams ended %g (on death or a drop %g); "), G->vr_ag_stream_ends, G->vr_ag_stream_ends_gone));
		// vr_tankfield_fx_cloud));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70729, "fields' effects sent: fire %g, smoke %g, cloud %g\n"), G->vr_tankfield_fx_fire, G->vr_tankfield_fx_smoke, G->vr_tankfield_fx_cloud));
		// AD_TankField_PrintMon(vr_tankfield_testmon);
		qc::AD_TankField_PrintMon(G->vr_tankfield_testmon);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(request == 176 || request == 177)
	t1 = request == 177.0f;
	if ((request == 176.0f) || t1)
	{
		// entity nf = AD_TankField_Nearest(p);
		nf = qc::AD_TankField_Nearest(p);
		// if(!nf)
		if (!nf)
		{
			// bprint("tankfield: no field\n");
			QBUILTIN(qb::bprint, QSTR(70730, "tankfield: no field\n"));
			// return;
			QCPP_LEAVE(); return;
		}
		// makevectors('0 1 0' * p.angles_y);
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->angles.y);
		// if(request == 176)
		if (request == 176.0f)
		{
			// entity was = self;
			was = G->self;
			// self = spawn();
			G->self = QBUILTINI(qb::spawn);
			// setorigin(self, nf.origin + v_right * (nf.vr_tf_radius + 48) + '0 0 25');
			QBUILTIN(qb::setorigin, G->self, (E(nf)->origin + (G->v_right * (E(nf)->vr_tf_radius + 48.0f))) + glm::vec3(0.0f, 0.0f, 25.0f));
			// self.angles_y = p.angles_y + 90;
			QSETF(G->self, fld::angles_y, 633278, E(p)->angles.y + 90.0f);
			// self.classname = "monster_army";
			QSETI(G->self, fld::classname, 633280, QSTR(53644, "monster_army"));
			// monster_army();
			qc::monster_army();
			// vr_tankfield_testmon = self;
			G->vr_tankfield_testmon = G->self;
			// self = was;
			G->self = was;
			// else if(vr_tankfield_testmon)
		}
		else if (G->vr_tankfield_testmon)
		{
			// setorigin(vr_tankfield_testmon, nf.origin + '0 0 25');
			QBUILTIN(qb::setorigin, G->vr_tankfield_testmon, E(nf)->origin + glm::vec3(0.0f, 0.0f, 25.0f));
		}
		// AD_TankField_PrintMon(vr_tankfield_testmon);
		qc::AD_TankField_PrintMon(G->vr_tankfield_testmon);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(request == 181)
	if (request == 181.0f)
	{
		// entity ht = world;
		ht = G->world;
		// for(entity e = nextent(world); e; e = nextent(e))
		e = QBUILTINI(qb::nextent, G->world);
		for (;;)
		{
			QCPP_LOOP(1);
			if (!e) break;
			// if(VR_FuelTank_Is(e) && e.modelindex && (!ht || vlen(e.origin - p.origin) < vlen(ht.origin - p.origin)))
			t0 = qc::VR_FuelTank_Is(e);
			t1 = E(e)->modelindex;
			t0 = t0 && t1;
			if (QI(t0))
			{
				t1 = QCPP_ENOT(ht);
				if (!QI(t1))
				{
					t2 = qbi::vlen(E(e)->origin - E(p)->origin);
					t2 = t2 < qbi::vlen(E(ht)->origin - E(p)->origin);
				}
				t1 = t1 || t2;
			}
			if (t0 && t1)
			{
				// ht = e;
				ht = e;
			}
			// }
			e = QBUILTINI(qb::nextent, e);
		}
		// if(!ht)
		if (!ht)
		{
			// bprint("tankfield: no tank to hit\n");
			QBUILTIN(qb::bprint, QSTR(70731, "tankfield: no tank to hit\n"));
			// return;
			QCPP_LEAVE(); return;
		}
		// float blood = vr_blood_sent;
		blood = G->vr_blood_sent;
		// VR_HitBlood(ht, ht.origin, '0 0 -100', 10);
		qc::VR_HitBlood(ht, E(ht)->origin, glm::vec3(0.0f, 0.0f, -100.0f), 10.0f);
		// VR_HitBloodSplash(ht, ht.origin, 10);
		qc::VR_HitBloodSplash(ht, E(ht)->origin, 10.0f);
		// bprint(sprintf("tankfield: hits on %s: metal %g, blood particles sent %g\n", ht.classname, VR_Hit_Metal(ht),
		F(OFS_RETURN) = qc::VR_Hit_Metal(ht);
		// vr_blood_sent - blood));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70732, "tankfield: hits on %s: metal %g, blood particles sent %g\n"), QF(E(ht)->classname), F(OFS_RETURN), G->vr_blood_sent - blood));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(request == 178)
	if (request == 178.0f)
	{
		// entity w = VR_FuelTank_TestWearer(p, cvar_hget(cvarh_temp1) == 1 ? WID_ADFUMIGATOR : WID_ADPYRO, 160);
		t0 = qbi::cvar_hget(G->cvarh_temp1) == 1.0f;
		if (QI(t0))
		{
			ternary_77496 = 27.0f;
		}
		else
		{
			ternary_77496 = 26.0f;
		}
		w = qc::VR_FuelTank_TestWearer(p, ternary_77496, 160.0f);
		// bprint(sprintf("tankfield: %s armed with %s at %v\n", w.classname, w.vr_ag_prop.netname, w.origin));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70733, "tankfield: %s armed with %s at %v\n"), QF(E(w)->classname), QF(E(E(w)->vr_ag_prop)->netname), E(w)->origin));
		// return;
		QCPP_LEAVE(); return;
	}
	// entity t = VR_FuelTank_TestWorn(p);
	t = qc::VR_FuelTank_TestWorn(p);
	// if(!t)
	if (!t)
	{
		// bprint("tankfield: no worn tank\n");
		QBUILTIN(qb::bprint, QSTR(70734, "tankfield: no worn tank\n"));
		// return;
		QCPP_LEAVE(); return;
	}
	// entity m = t.owner;
	m = E(t)->owner;
	// if(request == 179)
	if (request == 179.0f)
	{
		// makevectors('0 1 0' * m.angles_y);
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(m)->angles.y);
		// vector d = t.origin - m.origin;
		d = E(t)->origin - E(m)->origin;
		// vector eye = p.origin + p.view_ofs;
		eye = E(p)->origin + E(p)->view_ofs;
		// traceline(eye, t.origin, MOVE_HITGIBS | MOVE_HITMODEL, p); // (as a bullet: weapons.qc FireBullets)
		QBUILTIN(qb::traceline, eye, E(t)->origin, 768.0f, p);
		// m.classname, d * v_forward, d * v_right, d * v_up));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70735, "tankfield: worn tank %s on %s: %.1f forward, %.1f right, %.1..."), QF(E(t)->model), QF(E(m)->classname), qdot(d, G->v_forward), qdot(d, G->v_right), qdot(d, G->v_up)));
		// trace_ent == t ? "the tank" : trace_ent.classname));
		if (G->trace_ent == t)
		{
			ternary_77505 = QSTR(70737, "the tank");
		}
		else
		{
			ternary_77505 = E(G->trace_ent)->classname;
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70736, "angles %v, health %g; a shot from your eyes meets %s\n"), E(t)->angles, E(t)->health, ternary_77505));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(request == 180)
	if (request == 180.0f)
	{
		// float bursts = vr_fueltank_bursts;
		bursts = G->vr_fueltank_bursts;
		// float hp = m.health;
		hp = E(m)->health;
		// T_Damage(t, p, p, 10);
		qc::T_Damage(t, p, p, 10.0f);
		// "holds %s\n", m.classname, t.health, vr_fueltank_bursts - bursts, vr_fueltank_burst_hit, hp, m.health,
		t0 = G->vr_fueltank_bursts - bursts;
		// m.vr_ag_prop ? m.vr_ag_prop.netname : "nothing"));
		if (E(m)->vr_ag_prop)
		{
			ternary_77508 = E(E(m)->vr_ag_prop)->netname;
		}
		else
		{
			ternary_77508 = QSTR(54835, "nothing");
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70738, "tankfield: shot %s's worn tank: health %g, burst %g, reached..."), QF(E(m)->classname), E(t)->health, t0, G->vr_fueltank_burst_hit, hp, E(m)->health, ternary_77508));
		// bprint(sprintf("tankfield: its wearer after %s, wearers alerted by their tank %g\n", m.enemy ? m.enemy.classname : "nothing",
		if (E(m)->enemy)
		{
			ternary_77509 = E(E(m)->enemy)->classname;
		}
		else
		{
			ternary_77509 = QSTR(54835, "nothing");
			// vr_fueltank_worn_alerts));
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70739, "tankfield: its wearer after %s, wearers alerted by their tan..."), ternary_77509, G->vr_fueltank_worn_alerts));
		// AD_TankField_PrintMon(m);
		qc::AD_TankField_PrintMon(m);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(request == 182)
	if (request == 182.0f)
	{
		// for(entity fg = nextent(world); fg; fg = nextent(fg))
		fg = QBUILTINI(qb::nextent, G->world);
		for (;;)
		{
			QCPP_LOOP(1);
			if (!fg) break;
			// if(fg.vr_adgun_stream > 0 && (fg.flags & FL_MONSTER) && fg.health > 0)
			t0 = E(fg)->vr_adgun_stream > 0.0f;
			if (QI(t0))
			{
				t1 = (float)((int)E(fg)->flags & (int)G->FL_MONSTER_);
			}
			t0 = t0 && t1;
			if (QI(t0))
			{
				t1 = E(fg)->health > 0.0f;
			}
			if (t0 && t1)
			{
				// m = fg;
				m = fg;
			}
			// }
			fg = QBUILTINI(qb::nextent, fg);
		}
		// float firing = m.vr_adgun_stream > 0;
		firing = E(m)->vr_adgun_stream > 0.0f;
		// float ends = vr_ag_stream_ends;
		ends = G->vr_ag_stream_ends;
		// T_Damage(m, p, p, 1000);
		qc::T_Damage(m, p, p, 1000.0f);
		// m.health, firing, vr_ag_stream_ends - ends, m.vr_adgun_stream > 0));
		t1 = E(m)->vr_adgun_stream > 0.0f;
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70740, "tankfield: killed %s (health %g), firing %g: its stream ende..."), QF(E(m)->classname), E(m)->health, firing, G->vr_ag_stream_ends - ends, t1));
		// float on = 0;
		on = 0.0f;
		// for(entity g = nextent(world); g; g = nextent(g))
		g_ = QBUILTINI(qb::nextent, G->world);
		for (;;)
		{
			QCPP_LOOP(1);
			if (!g_) break;
			// on += (g.vr_adgun_stream > 0 && (g.flags & FL_MONSTER));
			t0 = E(g_)->vr_adgun_stream > 0.0f;
			if (QI(t0))
			{
				t1 = (float)((int)E(g_)->flags & (int)G->FL_MONSTER_);
			}
			on = on + (t0 && t1);
			// }
			g_ = QBUILTINI(qb::nextent, g_);
		}
		// vr_ag_stream_ends_gone));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70741, "monsters firing now %g, streams ended %g (on death or a drop..."), on, G->vr_ag_stream_ends, G->vr_ag_stream_ends_gone));
		// return;
		QCPP_LEAVE(); return;
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_ad_enemyguns_test.qc:1042
void AD_HoseCut_Print (int)
{
	QCPP_ENTERF(19683, 3);
	float ternary_77486, ternary_77490, t0;
	int g_, t, ternary, ternary_77487, ternary_77488, ternary_77489;
	// entity g = vr_hosecut_gun;
	g_ = G->vr_hosecut_gun;
	// entity t = vr_hosecut_tank;
	t = G->vr_hosecut_tank;
	// g ? g.netname : "none", (g.weaponflags & QVR_WPNFLAG_TANK_BURST) ? 1 : 0, g.vr_depleted, g.weaponinst.wi_clip));
	if (g_)
	{
		ternary = E(g_)->netname;
	}
	else
	{
		ternary = QSTR(53491, "none");
	}
	if ((float)((int)E(g_)->weaponflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
	{
		ternary_77486 = 1.0f;
	}
	else
	{
		ternary_77486 = 0.0f;
	}
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70742, "hosecut: cuts %g, refused %g; gun %s: burst %g, depleted %g,..."), G->vr_hosecut_count, G->vr_hosecut_refused, ternary, ternary_77486, E(g_)->vr_depleted, E(E(g_)->weaponinst)->wi_clip));
	// bprint(sprintf("its tank %s, cut %g; ", VR_FuelTank_Of(g) ? "there" : "none", g.vr_hosecut > 0));
	t0 = QF(qc::VR_FuelTank_Of(g_));
	if (QI(t0))
	{
		ternary_77487 = QSTR(61799, "there");
	}
	else
	{
		ternary_77487 = QSTR(53491, "none");
	}
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70743, "its tank %s, cut %g; "), ternary_77487, float(E(g_)->vr_hosecut > 0.0f)));
	// bprint(sprintf("tank %s at %v: linked %g, owner %s, force grab %g, ", t ? t.classname : "none", t.origin, t.vr_fuellink != world,
	if (t)
	{
		ternary_77488 = E(t)->classname;
	}
	else
	{
		ternary_77488 = QSTR(53491, "none");
	}
	t0 = E(t)->vr_fuellink != G->world;
	// t.owner ? t.owner.classname : "world", (t.flags & FL_FORCEGRABBABLE) ? 1 : 0));
	if (E(t)->owner)
	{
		ternary_77489 = E(E(t)->owner)->classname;
	}
	else
	{
		ternary_77489 = QSTR(58099, "world");
	}
	if ((float)((int)E(t)->flags & (int)G->FL_FORCEGRABBABLE_) != 0.0f)
	{
		ternary_77490 = 1.0f;
	}
	else
	{
		ternary_77490 = 0.0f;
	}
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70744, "tank %s at %v: linked %g, owner %s, force grab %g, "), ternary_77488, E(t)->origin, t0, ternary_77489, ternary_77490));
	// bprint(sprintf("fuel kept %.2f, health %g, cut %g, free think %g\n", t.vr_fueltank_fuel, t.health, t.vr_hosecut > 0,
	// t.think == VR_FuelTank_FreeThink));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70745, "fuel kept %.2f, health %g, cut %g, free think %g\n"), E(t)->vr_fueltank_fuel, E(t)->health, float(E(t)->vr_hosecut > 0.0f), float(E(t)->think == G->VR_FuelTank_FreeThink)));
	// };
	QCPP_LEAVE(); return;
}

// vr_ad_enemyguns_test.qc:1055
void AD_HoseCutTest (float request, int p)
{
	QCPP_ENTERF(19684, 2);
	float t11 = F(86810); // (read before written on a path: the VM's slot)
	float ternary, along, thing, len, i, ternary_77516, cuts, ternary_77519, held, bursts, fields, t0, t2;
	int m, ternary_77486, ternary_77487, g_, t, b, sweeper, ternary_77520, ternary_77521, ct, thrower, f, ternary_77531;
	glm::vec3 mid, dir, perp, floorAt, hoseAt, g1, g0, from, v0;
	// if(request == 191)
	if (request == 191.0f)
	{
		// entity m = VR_ADWeapons_Make(p, cvar_hget(cvarh_temp1) ? 319 : 318, 64);
		t0 = qbi::cvar_hget(G->cvarh_temp1) != 0.0f;
		if (QI(t0))
		{
			ternary = 319.0f;
		}
		else
		{
			ternary = 318.0f;
		}
		m = qc::VR_ADWeapons_Make(p, ternary, 64.0f);
		// bprint(sprintf("hosecut: made %s, its tank %s\n", m ? m.netname : "nothing", VR_FuelTank_Of(m) ? "there" : "none"));
		if (m)
		{
			ternary_77486 = E(m)->netname;
		}
		else
		{
			ternary_77486 = QSTR(54835, "nothing");
		}
		t0 = QF(qc::VR_FuelTank_Of(m));
		if (QI(t0))
		{
			ternary_77487 = QSTR(61799, "there");
		}
		else
		{
			ternary_77487 = QSTR(53491, "none");
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70746, "hosecut: made %s, its tank %s\n"), ternary_77486, ternary_77487));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(request == 192)
	if (request == 192.0f)
	{
		// VRSetHandEmpty(p, cVR_MainHand);
		qc::VRSetHandEmpty(p, G->TRUE_);
		// VRSetHandEmpty(p, cVR_OffHand);
		qc::VRSetHandEmpty(p, G->cVR_OffHand);
		// bprint(sprintf("hosecut: hands emptied (%g %g)\n", p.weapon, p.weapon2));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70747, "hosecut: hands emptied (%g %g)\n"), E(p)->weapon, E(p)->weapon2));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(request == 193)
	if (request == 193.0f)
	{
		// entity g = AD_FuelTank_Nearest(p);
		g_ = qc::AD_FuelTank_Nearest(p);
		// entity t = VR_FuelTank_Of(g);
		t = qc::VR_FuelTank_Of(g_);
		// if(!t)
		if (!t)
		{
			// bprint("hosecut: no gun lying with its tank\n");
			QBUILTIN(qb::bprint, QSTR(70748, "hosecut: no gun lying with its tank\n"));
			// return;
			QCPP_LEAVE(); return;
		}
		// vector mid = (g.origin + t.origin) * 0.5;
		mid = (E(g_)->origin + E(t)->origin) * 0.5f;
		// vector dir = g.origin - t.origin;
		dir = E(g_)->origin - E(t)->origin;
		// dir_z = 0;
		dir.z = 0.0f;
		// dir = normalize(dir);
		dir = qbi::normalize(dir);
		// vector perp = '0 0 0';
		perp = glm::vec3(0.0f, 0.0f, 0.0f);
		// perp_x = -dir_y;
		perp.x = 0.0f - dir.y;
		// perp_y = dir_x;
		perp.y = dir.x;
		// traceline(mid + '0 0 16', mid - '0 0 64', TRUE, g);
		QBUILTIN(qb::traceline, mid + glm::vec3(0.0f, 0.0f, 16.0f), mid - glm::vec3(0.0f, 0.0f, 64.0f), G->TRUE_, g_);
		// vector floorAt = trace_endpos;
		floorAt = G->trace_endpos;
		// float along = hitmodel_segment(t, floorAt - perp * 40 + '0 0 1', floorAt + perp * 40 + '0 0 1', 4, -1);
		along = QBUILTINF(qb::hitmodel_segment, t, (floorAt - (perp * 40.0f)) + glm::vec3(0.0f, 0.0f, 1.0f), (floorAt + (perp * 40.0f)) + glm::vec3(0.0f, 0.0f, 1.0f), 4.0f, -1.0f);
		// if(along < 0)
		if (along < 0.0f)
		{
			// bprint(sprintf("hosecut: no hose found across %v (%g)\n", floorAt, along));
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70749, "hosecut: no hose found across %v (%g)\n"), floorAt, along));
			// return;
			QCPP_LEAVE(); return;
		}
		// vector hoseAt = trace_endpos;
		hoseAt = G->trace_endpos;
		// float thing = VR_Melee_Thing(p, cVR_MainHand);
		thing = qc::VR_Melee_Thing(p, G->TRUE_);
		// float len = 30;
		len = 30.0f;
		// if(VR_Melee_Line(p, cVR_MainHand, thing))
		t0 = qc::VR_Melee_Line(p, G->TRUE_, thing) != 0.0f;
		if (QI(t0))
		{
			// len = max(8, vlen(vr_mline_far - vr_mline_grip));
			len = qbi::max_(8.0f, qbi::vlen(G->vr_mline_far - G->vr_mline_grip));
		}
		// entity b = VR_Blow(cVR_MainHand);
		b = qc::VR_Blow(G->TRUE_);
		// vector g1 = hoseAt + '0 0 1' - perp * (len * 0.7);
		g1 = (hoseAt + glm::vec3(0.0f, 0.0f, 1.0f)) - (perp * (len * 0.699999988f));
		// vector g0 = g1 + '0 0 13';
		g0 = g1 + glm::vec3(0.0f, 0.0f, 13.0f);
		// VR_Melee_Layout(thing);
		qc::VR_Melee_Layout(thing);
		// b.mh_thing = thing;
		QSETF(b, fld::mh_thing, 633746, thing);
		// b.mh_wid = VRGetEntWeapon(p, cVR_MainHand);
		t0 = E(p)->weapon;
		t11 = t0 + (E(p)->weapon2 * 0.0f);
		QSETF(b, fld::mh_wid, 633753, t11);
		// b.mh_free = FALSE;
		QSETF(b, fld::mh_free, 633755, 0.0f);
		// b.mh_n = vr_mpt_n;
		QSETF(b, fld::mh_n, 633757, G->vr_mpt_n);
		// vr_mline_bend = 0;
		G->vr_mline_bend = 0.0f;
		// vr_mline_free = FALSE;
		G->vr_mline_free = G->cVR_OffHand;
		// for(float i = 0; i < vr_mpt_n; ++i)
		i = 0.0f;
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(i < G->vr_mpt_n)) break;
			// vr_mline_grip = g0;
			G->vr_mline_grip = g0;
			// vr_mline_far = g0 + perp * len;
			G->vr_mline_far = g0 + (perp * len);
			// vr_mline_near = g0 - perp * len * 0.2;
			G->vr_mline_near = g0 - ((perp * len) * 0.200000003f);
			// b.mh_pp[i] = VR_Melee_At(vr_mpt_f[i]);
			t2 = i * 3.0f;
			v0.x = (qc::ArrayGet_mh_pp(t2), F(OFS_RETURN));
			v0.y = (qc::ArrayGet_mh_pp(t2 + 1.0f), F(OFS_RETURN));
			v0.z = (qc::ArrayGet_mh_pp(t2 + 2.0f), F(OFS_RETURN));
			QSETV(OFS_RETURN, qc::VR_Melee_At((qc::ArrayGet_vr_mpt_f(i), F(OFS_RETURN))));
			QSETV3(b, QI(v0.x), 633784, QV(OFS_RETURN));
			// vr_mline_grip = g1;
			G->vr_mline_grip = g1;
			// vr_mline_far = g1 + perp * len;
			G->vr_mline_far = g1 + (perp * len);
			// vr_mline_near = g1 - perp * len * 0.2;
			G->vr_mline_near = g1 - ((perp * len) * 0.200000003f);
			// b.mh_cp[i] = VR_Melee_At(vr_mpt_f[i]);
			t2 = i * 3.0f;
			v0.x = (qc::ArrayGet_mh_cp(t2), F(OFS_RETURN));
			v0.y = (qc::ArrayGet_mh_cp(t2 + 1.0f), F(OFS_RETURN));
			v0.z = (qc::ArrayGet_mh_cp(t2 + 2.0f), F(OFS_RETURN));
			QSETV(OFS_RETURN, qc::VR_Melee_At((qc::ArrayGet_vr_mpt_f(i), F(OFS_RETURN))));
			QSETV3(b, QI(v0.x), 633806, QV(OFS_RETURN));
			// }
			i = i + 1.0f;
		}
		// b.mh_pgrip = g0;
		QSETV3(b, fld::mh_pgrip, 633810, g0);
		// b.mh_grip = g1;
		QSETV3(b, fld::mh_grip, 633812, g1);
		// b.mh_far = g1 + perp * len;
		QSETV3(b, fld::mh_far, 633816, g1 + (perp * len));
		// b.mh_hd_hi = '0 0 0';
		QSETV3(b, fld::mh_hd_hi, 633818, glm::vec3(0.0f, 0.0f, 0.0f));
		// VR_Melee_Ribs(b, VR_MELEE_RADIUS * max(0.25, cvar_hget(cvarh_vr_melee_range_multiplier)));
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_melee_range_multiplier);
		F(OFS_RETURN) = qbi::max_(0.25f, F(OFS_RETURN));
		qc::VR_Melee_Ribs(b, G->QVR_HS_LEFT_SHOULDER_HOLSTER_ * F(OFS_RETURN));
		// vr_hosecut_speed_test = cvar_hget(cvarh_temp1) > 0 ? cvar_hget(cvarh_temp1) : 5;
		t2 = qbi::cvar_hget(G->cvarh_temp1) > 0.0f;
		if (QI(t2))
		{
			t2 = qbi::cvar_hget(G->cvarh_temp1);
			ternary_77516 = t2;
		}
		else
		{
			ternary_77516 = 5.0f;
		}
		G->vr_hosecut_speed_test = ternary_77516;
		// float cuts = vr_hosecut_count;
		cuts = G->vr_hosecut_count;
		// entity sweeper = self;
		sweeper = G->self;
		// self = p; // (VR_Melee_Strike's: the player's blow)
		G->self = p;
		// VR_HoseCut_Melee(cVR_MainHand, b);
		qc::VR_HoseCut_Melee(G->TRUE_, b);
		// self = sweeper;
		G->self = sweeper;
		// vr_hosecut_speed_test = 0;
		G->vr_hosecut_speed_test = 0.0f;
		// thing, b.mh_wid, len, vr_rib_n, cvar_hget(cvarh_temp1) > 0 ? cvar_hget(cvarh_temp1) : 5, hoseAt, along));
		t2 = qbi::cvar_hget(G->cvarh_temp1) > 0.0f;
		if (QI(t2))
		{
			t2 = qbi::cvar_hget(G->cvarh_temp1);
			ternary_77519 = t2;
		}
		else
		{
			ternary_77519 = 5.0f;
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70750, "hosecut: swept thing %g (weapon %g, %.0f long, %g lines) at ..."), thing, E(b)->mh_wid, len, G->vr_rib_n, ternary_77519, hoseAt, along));
		// bprint(sprintf("%s\n", vr_hosecut_count > cuts ? "cut" : "not cut"));
		if (G->vr_hosecut_count > cuts)
		{
			ternary_77520 = QSTR(54492, "cut");
		}
		else
		{
			ternary_77520 = QSTR(70752, "not cut");
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70751, "%s\n"), ternary_77520));
		// if(vr_hosecut_count == cuts)
		if (G->vr_hosecut_count == cuts)
		{
			// bprint(sprintf("hosecut: %s still has its tank: %s\n", g.netname, VR_FuelTank_Of(g) ? "yes" : "no"));
			t2 = QF(qc::VR_FuelTank_Of(g_));
			if (QI(t2))
			{
				ternary_77521 = QSTR(58121, "yes");
			}
			else
			{
				ternary_77521 = QSTR(58122, "no");
			}
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70753, "hosecut: %s still has its tank: %s\n"), QF(E(g_)->netname), ternary_77521));
			// return;
			QCPP_LEAVE(); return;
		}
		// AD_HoseCut_Print(p);
		qc::AD_HoseCut_Print(p);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(request == 194)
	if (request == 194.0f)
	{
		// AD_HoseCut_Print(p);
		qc::AD_HoseCut_Print(p);
		// return;
		QCPP_LEAVE(); return;
	}
	// entity ct = vr_hosecut_tank;
	ct = G->vr_hosecut_tank;
	// if(!ct || !ct.modelindex)
	t2 = QCPP_ENOT(ct);
	if (!QI(t2))
	{
		t11 = !E(ct)->modelindex;
	}
	if (t2 || t11)
	{
		// bprint("hosecut: no cut tank\n");
		QBUILTIN(qb::bprint, QSTR(70754, "hosecut: no cut tank\n"));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(request == 195)
	if (request == 195.0f)
	{
		// VR_Carry_Start(p, cVR_MainHand, ct);
		qc::VR_Carry_Start(p, G->TRUE_, ct);
		// float held = ct.carry_player == p;
		held = E(ct)->carry_player == p;
		// VR_Carry_Forget(ct);
		qc::VR_Carry_Forget(ct);
		// ct.carry_player = p;
		QSETI(ct, fld::carry_player, 633923, p);
		// VR_Carry_Loose(ct); // (a physics object again, let go of by you)
		qc::VR_Carry_Loose(ct);
		// makevectors(p.angles_y * '0 1 0');
		QBUILTIN(qb::makevectors, E(p)->angles.y * glm::vec3(0.0f, 1.0f, 0.0f));
		// entity thrower = self;
		thrower = G->self;
		// self = p;
		G->self = p;
		// VR_Carry_Throw(ct, v_forward * 450 + '0 0 200');
		qc::VR_Carry_Throw(ct, (G->v_forward * 450.0f) + glm::vec3(0.0f, 0.0f, 200.0f));
		// self = thrower;
		G->self = thrower;
		// vr_ad_test_z = ct.origin_x; // (where it was thrown from: 196's distance)
		G->vr_ad_test_z = E(ct)->origin.x;
		// vr_ad_test_clip = ct.origin_y;
		G->vr_ad_test_clip = E(ct)->origin.y;
		// bprint(sprintf("hosecut: tank carried by the main hand %g, thrown from %v\n", held, ct.origin));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70755, "hosecut: tank carried by the main hand %g, thrown from %v\n"), held, E(ct)->origin));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(request == 196)
	if (request == 196.0f)
	{
		// float bursts = vr_fueltank_bursts;
		bursts = G->vr_fueltank_bursts;
		// float fields = vr_tankfield_made;
		fields = G->vr_tankfield_made;
		// vector from = '0 0 0';
		from = glm::vec3(0.0f, 0.0f, 0.0f);
		// from_x = vr_ad_test_z;
		from.x = G->vr_ad_test_z;
		// from_y = vr_ad_test_clip;
		from.y = G->vr_ad_test_clip;
		// from_z = ct.origin_z;
		from.z = E(ct)->origin.z;
		// vlen(ct.origin - from)));
		F(OFS_RETURN) = qbi::vlen(E(ct)->origin - from);
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70756, "hosecut: the tank at %v, %.0f units from where it was thrown..."), E(ct)->origin, F(OFS_RETURN)));
		// T_Damage(ct, p, p, 1000);
		qc::T_Damage(ct, p, p, 1000.0f);
		// bprint(sprintf("burst %g, reached %g, fields made %g\n", vr_fueltank_bursts - bursts, vr_fueltank_burst_hit,
		// vr_tankfield_made - fields));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70757, "burst %g, reached %g, fields made %g\n"), G->vr_fueltank_bursts - bursts, G->vr_fueltank_burst_hit, G->vr_tankfield_made - fields));
		// for(entity f = find(world, classname, "vr_tankfield"); f; f = find(f, classname, "vr_tankfield"))
		f = QBUILTINI(qb::find, G->world, fld::classname, QSTR(70635, "vr_tankfield"));
		for (;;)
		{
			QCPP_LOOP(1);
			if (!f) break;
			// bprint(sprintf("hosecut: field %s at %v: %.1f s, reach %.0f, strength %.2f\n", f.vr_tf_kind == 1 ? "fire" : "poison",
			if (E(f)->vr_tf_kind == 1.0f)
			{
				ternary_77531 = QSTR(55231, "fire");
			}
			else
			{
				ternary_77531 = QSTR(70634, "poison");
				// f.origin, f.vr_tf_end - f.vr_tf_start, f.vr_tf_radius, f.vr_tf_s));
			}
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70758, "hosecut: field %s at %v: %.1f s, reach %.0f, strength %.2f\n"), ternary_77531, E(f)->origin, E(f)->vr_tf_end - E(f)->vr_tf_start, E(f)->vr_tf_radius, E(f)->vr_tf_s));
			// }
			f = QBUILTINI(qb::find, f, fld::classname, QSTR(70635, "vr_tankfield"));
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_ad_enemyguns_test.qc:1197
void AD_GunTest (float p0, int p1)
{
	qcvm_t *const vm = qcvm;
	float *const qg = vm->globals;
	qcpp_parm (qg, OFS_PARM0, p0);
	qcpp_parm (qg, OFS_PARM1, p1);
	QCCpp_EnterFn (vm, 19685);
	constexpr int l_locked_8962 = 77598;
	constexpr int l_request = 77482;
	constexpr int l_locked_8963 = 77599;
	constexpr int l_p = 77483;
	constexpr int l_u = 77484;
	constexpr int l_pk = 77485;
	constexpr int l_return = 1;
	constexpr int l_ternary = 77486;
	constexpr int l_ternary_77487 = 77487;
	constexpr int l_locked_8964 = 77600;
	constexpr int l_dw = 77488;
	constexpr int l_os99 = 77489;
	constexpr int l_locked_8965 = 77601;
	constexpr int l_locked_8966 = 77602;
	constexpr int l_locked_8967 = 77603;
	constexpr int l_t = 77490;
	constexpr int l_wids = 77491;
	constexpr int l_held = 77494;
	constexpr int l_slot = 77495;
	constexpr int l_k = 77496;
	constexpr int l_wk = 77497;
	constexpr int l_inst = 77498;
	constexpr int l_fr = 77499;
	constexpr int l_xb = 77500;
	constexpr int l_grip = 77501;
	constexpr int l_c = 77502;
	constexpr int l_ternary_77504 = 77504;
	constexpr int l_w = 77503;
	constexpr int l_what = 77505;
	constexpr int l_wm = 77506;
	constexpr int l_locked_8923 = 77595;
	constexpr int l_at = 77507;
	constexpr int l_n = 77510;
	constexpr int l_best = 77511;
	constexpr int l_e3 = 77512;
	constexpr int l_k_77513 = 77513;
	constexpr int l_locked_8968 = 77604;
	constexpr int l_locked_8969 = 77605;
	constexpr int l_mid = 77514;
	constexpr int l_flat = 77517;
	constexpr int l_dz = 77520;
	constexpr int l_flat_z = 77519;
	constexpr int l_dist = 77521;
	constexpr int l_ternary_77523 = 77523;
	constexpr int l_ahead = 77522;
	constexpr int l_near = 77524;
	constexpr int l_ternary_77525 = 77525;
	constexpr int l_grip2 = 77526;
	constexpr int l_ternary_77527 = 77527;
	constexpr int l_sh = 77528;
	constexpr int l_shd = 77529;
	constexpr int l_e92 = 77530;
	constexpr int l_k92 = 77531;
	constexpr int l_tg = 77532;
	constexpr int l_tgd = 77533;
	constexpr int l_t92 = 77534;
	constexpr int l_from92 = 77535;
	constexpr int l_ternary_77541 = 77541;
	constexpr int l_to92 = 77538;
	constexpr int l_dir92 = 77544;
	constexpr int l_os92 = 77547;
	constexpr int l_e90 = 77548;
	constexpr int l_e = 77549;
	constexpr int l_s = 77550;
	constexpr int l_oldSelf = 77551;
	constexpr int l_ci = 77552;
	constexpr int l_ternary_77554 = 77554;
	constexpr int l_ternary_77555 = 77555;
	constexpr int l_ternary_77556 = 77556;
	constexpr int l_ternary_77557 = 77557;
	constexpr int l_ternary_77558 = 77558;
	constexpr int l_ternary_77559 = 77559;
	constexpr int l_ternary_77560 = 77560;
	constexpr int l_wid = 77553;
	constexpr int l_w_77561 = 77561;
	constexpr int l_e2 = 77562;
	constexpr int l_ok = 77563;
	constexpr int l_ternary_77564 = 77564;
	constexpr int l_ternary_77565 = 77565;
	constexpr int l_ternary_77566 = 77566;
	constexpr int l_ternary_77567 = 77567;
	constexpr int l_old = 77568;
	constexpr int l_changed = 77569;
	constexpr int l_okOld = 77570;
	constexpr int l_ternary_77571 = 77571;
	constexpr int l_gw = 77572;
	constexpr int l_was = 77573;
	constexpr int l_was2 = 77574;
	constexpr int l_okHand = 77575;
	constexpr int l_okHolster = 77576;
	constexpr int l_ternary_77577 = 77577;
	constexpr int l_g = 77578;
	constexpr int l_ternary_77579 = 77579;
	constexpr int l_m73 = 77580;
	constexpr int l_ternary_77582 = 77582;
	constexpr int l_d73 = 77581;
	constexpr int l_e73 = 77583;
	constexpr int l_ternary_77585 = 77585;
	constexpr int l_w73 = 77584;
	constexpr int l_t73 = 77586;
	constexpr int l_ternary_77587 = 77587;
	constexpr int l_os101 = 77588;
	constexpr int l_w2 = 77589;
	constexpr int l_st = 77590;
	constexpr int l_ternary_77591 = 77591;
	constexpr int l_ternary_77592 = 77592;
	constexpr int l_ternary_77593 = 77593;
	constexpr int l_ternary_77594 = 77594;
	// if(request >= 150 && request <= 164)
	QCPP_COUNT(4, 634010);
	F(l_locked_8962) = F(l_request) >= 150.0f;
	F(l_locked_8963) = F(l_request) <= 164.0f;
	F(l_locked_8962) = F(l_locked_8962) && F(l_locked_8963);
	if (I(l_locked_8962))
	{
		// AD_FuelTankTest(request, p);
		QCPP_COUNT(3, 634014);
		I(g::parm0) = I(l_request);
		I(g::parm1) = I(l_p);
		QCPP_CALL(634016, 2, qct::AD_FuelTankTest);
		// return;
		QCPP_COUNT(1, 634017);
		QCPP_RETURN(0, 634017); return;
	}
	// if(request >= 175 && request <= 182)
	QCPP_COUNT(4, 634018);
	F(l_locked_8962) = F(l_request) >= 175.0f;
	F(l_locked_8963) = F(l_request) <= 182.0f;
	F(l_locked_8962) = F(l_locked_8962) && F(l_locked_8963);
	if (I(l_locked_8962))
	{
		// AD_TankFieldTest(request, p);
		QCPP_COUNT(3, 634022);
		I(g::parm0) = I(l_request);
		I(g::parm1) = I(l_p);
		QCPP_CALL(634024, 2, qct::AD_TankFieldTest);
		// return;
		QCPP_COUNT(1, 634025);
		QCPP_RETURN(0, 634025); return;
	}
	// if(request >= 191 && request <= 197)
	QCPP_COUNT(4, 634026);
	F(l_locked_8962) = F(l_request) >= 191.0f;
	F(l_locked_8963) = F(l_request) <= 197.0f;
	F(l_locked_8962) = F(l_locked_8962) && F(l_locked_8963);
	if (I(l_locked_8962))
	{
		// AD_HoseCutTest(request, p);
		QCPP_COUNT(3, 634030);
		I(g::parm0) = I(l_request);
		I(g::parm1) = I(l_p);
		QCPP_CALL(634032, 2, qct::AD_HoseCutTest);
		// return;
		QCPP_COUNT(1, 634033);
		QCPP_RETURN(0, 634033); return;
	}
	// if(request >= 96 && request <= 100)
	QCPP_COUNT(4, 634034);
	F(l_locked_8962) = F(l_request) >= 96.0f;
	F(l_locked_8963) = F(l_request) <= 100.0f;
	F(l_locked_8962) = F(l_locked_8962) && F(l_locked_8963);
	if (I(l_locked_8962))
	{
		// if(request == 96)
		QCPP_COUNT(2, 634038);
		F(l_locked_8962) = F(l_request) == 96.0f;
		if (I(l_locked_8962))
		{
			// for(float u = 309; u <= 311; u++)
			QCPP_COUNT(1, 634040);
			F(l_u) = 309.0f;
			for (;;)
			{
				QCPP_COUNT(2, 634041);
				F(l_locked_8962) = F(l_u) <= 311.0f;
				if (!I(l_locked_8962)) break;
				// entity pk = VR_ADWeapons_Make(p, u, 64 + (u - 309) * 28);
				QCPP_COUNT(7, 634043);
				F(l_locked_8962) = F(l_u) - 309.0f;
				F(l_locked_8962) = F(l_locked_8962) * 28.0f;
				F(l_locked_8962) = 64.0f + F(l_locked_8962);
				I(g::parm0) = I(l_p);
				I(g::parm1) = I(l_u);
				I(g::parm2) = I(l_locked_8962);
				QCPP_CALL(634049, 3, qct::VR_ADWeapons_Make);
				QCPP_COUNT(3, 634050);
				I(l_pk) = I(l_return);
				// bprint(sprintf("adweapons-vr: %g %s model %s\n", u, pk != world ? pk.netname : "(not made)", pk != world ? pk.model : ""));
				F(l_locked_8962) = I(l_pk) != I(g::world);
				if (I(l_locked_8962))
				{
					QCPP_COUNT(2, 634053);
					I(l_ternary) = QCPP_LOAD(I(l_pk), fld::netname);
				}
				else
				{
					QCPP_COUNT(1, 634055);
					I(l_ternary) = I(70760); // "(not made)"
				}
				QCPP_COUNT(2, 634056);
				F(l_locked_8962) = I(l_pk) != I(g::world);
				if (I(l_locked_8962))
				{
					QCPP_COUNT(2, 634058);
					I(l_ternary_77487) = QCPP_LOAD(I(l_pk), fld::model);
				}
				else
				{
					QCPP_COUNT(1, 634060);
					I(l_ternary_77487) = I(53418); // ""
				}
				QCPP_COUNT(5, 634061);
				F(g::parm0) = 5.92494214e-40f;
				I(g::parm1) = I(l_u);
				I(g::parm2) = I(l_ternary);
				I(g::parm3) = I(l_ternary_77487);
				QCPP_BUILTIN(634065, 4, 65); // sprintf
				QCPP_COUNT(2, 634066);
				I(g::parm0) = I(l_return);
				QCPP_BUILTIN(634067, 1, 21); // bprint
				// }
				QCPP_COUNT(2, 634068);
				F(l_u) = F(l_u) + 1.0f;
			}
			// return;
			QCPP_COUNT(1, 634070);
			QCPP_RETURN(0, 634070); return;
		}
		// if(request == 100)
		QCPP_COUNT(2, 634071);
		F(l_locked_8962) = F(l_request) == 100.0f;
		if (I(l_locked_8962))
		{
			// float dw = VRGetEntWeapon(p, cVR_MainHand);
			QCPP_COUNT(17, 634073);
			I(l_locked_8962) = QCPP_LOAD(I(l_p), fld::weapon);
			I(l_locked_8963) = I(l_locked_8962);
			I(l_locked_8963) = QCPP_LOAD(I(l_p), fld::weapon2);
			F(l_locked_8964) = F(l_locked_8963) * 0.0f;
			F(l_dw) = F(l_locked_8962) + F(l_locked_8964);
			// entity os99 = self;
			I(l_os99) = I(g::self);
			// self = p;
			I(g::self) = I(l_p);
			// DropWeaponInHand(p, cVR_MainHand, dw, VRGetEntWeaponFlags(p, cVR_MainHand));
			I(l_locked_8964) = QCPP_LOAD(I(l_p), fld::weaponflags);
			I(l_locked_8965) = I(l_locked_8964);
			I(l_locked_8965) = QCPP_LOAD(I(l_p), fld::weaponflags2);
			F(l_locked_8966) = F(l_locked_8965) * 0.0f;
			F(l_locked_8967) = F(l_locked_8964) + F(l_locked_8966);
			I(g::parm0) = I(l_p);
			I(g::parm1) = I(g::cVR_MainHand);
			I(g::parm2) = I(l_dw);
			I(g::parm3) = I(l_locked_8967);
			QCPP_CALL(634089, 4, qct::DropWeaponInHand);
			// self = os99;
			QCPP_COUNT(5, 634090);
			I(g::self) = I(l_os99);
			// for(entity t = find(world, classname, "thrown_weapon"); t; t = find(t, classname, "thrown_weapon"))
			I(g::parm0) = I(g::world);
			I(g::parm1) = I(g::classname);
			F(g::parm2) = 7.66580325e-41f;
			QCPP_BUILTIN(634094, 3, 17); // find
			QCPP_COUNT(1, 634095);
			I(l_t) = I(l_return);
			for (;;)
			{
				QCPP_COUNT(1, 634096);
				if (!I(l_t)) break;
				// if(t.weapon == dw && t.vr_drop_born == time)
				QCPP_COUNT(3, 634097);
				I(l_locked_8966) = QCPP_LOAD(I(l_t), fld::weapon);
				F(l_locked_8966) = F(l_locked_8966) == F(l_dw);
				if (I(l_locked_8966))
				{
					QCPP_COUNT(2, 634100);
					I(l_locked_8967) = QCPP_LOAD(I(l_t), fld::vr_drop_born);
					F(l_locked_8967) = F(l_locked_8967) == F(g::time);
				}
				QCPP_COUNT(2, 634102);
				F(l_locked_8966) = F(l_locked_8966) && F(l_locked_8967);
				if (I(l_locked_8966))
				{
					// bprint(sprintf("adweapons-vr: dropped %s model %s\n", WeaponIdToWeaponName(t.weapon), t.model));
					QCPP_COUNT(2, 634104);
					I(g::parm0) = QCPP_LOAD(I(l_t), fld::weapon);
					QCPP_CALL(634105, 1, qct::WeaponIdToWeaponName);
					QCPP_COUNT(4, 634106);
					I(g::parm2) = QCPP_LOAD(I(l_t), fld::model);
					F(g::parm0) = 5.92551667e-40f;
					I(g::parm1) = I(l_return);
					QCPP_BUILTIN(634109, 3, 65); // sprintf
					QCPP_COUNT(2, 634110);
					I(g::parm0) = I(l_return);
					QCPP_BUILTIN(634111, 1, 21); // bprint
				}
				// }
				QCPP_COUNT(4, 634112);
				I(g::parm0) = I(l_t);
				I(g::parm1) = I(g::classname);
				F(g::parm2) = 7.66580325e-41f;
				QCPP_BUILTIN(634115, 3, 17); // find
				QCPP_COUNT(2, 634116);
				I(l_t) = I(l_return);
			}
			// return;
			QCPP_COUNT(1, 634118);
			QCPP_RETURN(0, 634118); return;
		}
		// wids[0] = WID_AXE; wids[1] = WID_SUPER_SHOTGUN; wids[2] = WID_LIGHTNING;
		QCPP_COUNT(6, 634119);
		F(l_wids) = 2.0f;
		F(l_wids + 1) = 5.0f;
		F(l_wids + 2) = 11.0f;
		// float held = request - 97;
		F(l_held) = F(l_request) - 97.0f;
		// float slot = 2;
		F(l_slot) = 2.0f;
		// for(float k = 0; k < 3; k++)
		F(l_k) = 0.0f;
		for (;;)
		{
			QCPP_COUNT(2, 634125);
			F(l_locked_8966) = F(l_k) < 3.0f;
			if (!I(l_locked_8966)) break;
			// float wk = wids[k];
			QCPP_COUNT(2, 634127);
			I(g::parm0) = I(l_k);
			QCPP_CALL(634128, 1, qct::ArrayGet_wids_24994);
			QCPP_COUNT(3, 634129);
			I(l_wk) = I(l_return);
			// entity inst = WeaponInst_New(WeaponIdToBaseClipSize(wk));
			I(g::parm0) = I(l_wk);
			QCPP_CALL(634131, 1, qct::WeaponIdToBaseClipSize);
			QCPP_COUNT(2, 634132);
			I(g::parm0) = I(l_return);
			QCPP_CALL(634133, 1, qct::WeaponInst_New);
			QCPP_COUNT(3, 634134);
			I(l_inst) = I(l_return);
			// inst.wi_adup = AD_UpgradeFor(wk);
			I(g::parm0) = I(l_wk);
			QCPP_CALL(634136, 1, qct::AD_UpgradeFor);
			QCPP_COUNT(4, 634137);
			I(l_locked_8966) = QCPP_ADDRESS(I(l_inst), fld::wi_adup, 634137);
			QCPP_STOREP(I(l_locked_8966), I(l_return));
			// if(k == held)
			F(l_locked_8966) = F(l_k) == F(l_held);
			if (I(l_locked_8966))
			{
				// VRGiveEntWeapon(p, cVR_MainHand, wk, 0, WeaponIdToBaseClipSize(wk));
				QCPP_COUNT(2, 634141);
				I(g::parm0) = I(l_wk);
				QCPP_CALL(634142, 1, qct::WeaponIdToBaseClipSize);
				QCPP_COUNT(6, 634143);
				I(g::parm0) = I(l_p);
				I(g::parm1) = I(g::cVR_MainHand);
				I(g::parm2) = I(l_wk);
				F(g::parm3) = 0.0f;
				I(g::parm4) = I(l_return);
				QCPP_CALL(634148, 5, qct::VRGiveEntWeapon);
				// p.weaponinst.wi_adup = AD_UpgradeFor(wk);
				QCPP_COUNT(3, 634149);
				I(l_locked_8966) = QCPP_LOAD(I(l_p), fld::weaponinst);
				I(g::parm0) = I(l_wk);
				QCPP_CALL(634151, 1, qct::AD_UpgradeFor);
				QCPP_COUNT(5, 634152);
				I(l_locked_8967) = QCPP_ADDRESS(I(l_locked_8966), fld::wi_adup, 634152);
				QCPP_STOREP(I(l_locked_8967), I(l_return));
				// p.weaponmodel = WeaponIdToModel(wk, 0);
				I(g::parm0) = I(l_wk);
				F(g::parm1) = 0.0f;
				QCPP_CALL(634156, 2, qct::WeaponIdToModel);
				QCPP_COUNT(3, 634157);
				I(l_locked_8966) = QCPP_ADDRESS(I(l_p), fld::weaponmodel, 634157);
				QCPP_STOREP(I(l_locked_8966), I(l_return));
				// continue;
				// if(slot == 2) { p.holsterweapon2 = wk; p.holsterweaponflags2 = 0; p.holsterweaponinst2 = inst; p.holsterweaponmodel2 = WeaponIdToModel(wk, 0); }
			}
			else
			{
				QCPP_COUNT(2, 634160);
				F(l_locked_8966) = F(l_slot) == 2.0f;
				if (I(l_locked_8966))
				{
					QCPP_COUNT(9, 634162);
					I(l_locked_8966) = QCPP_ADDRESS(I(l_p), fld::holsterweapon2, 634162);
					QCPP_STOREP(I(l_locked_8966), I(l_wk));
					I(l_locked_8966) = QCPP_ADDRESS(I(l_p), fld::holsterweaponflags2, 634164);
					QCPP_STOREP(I(l_locked_8966), I(616));
					I(l_locked_8966) = QCPP_ADDRESS(I(l_p), fld::holsterweaponinst2, 634166);
					QCPP_STOREP(I(l_locked_8966), I(l_inst));
					I(g::parm0) = I(l_wk);
					F(g::parm1) = 0.0f;
					QCPP_CALL(634170, 2, qct::WeaponIdToModel);
					QCPP_COUNT(3, 634171);
					I(l_locked_8966) = QCPP_ADDRESS(I(l_p), fld::holsterweaponmodel2, 634171);
					QCPP_STOREP(I(l_locked_8966), I(l_return));
					// else          { p.holsterweapon3 = wk; p.holsterweaponflags3 = 0; p.holsterweaponinst3 = inst; p.holsterweaponmodel3 = WeaponIdToModel(wk, 0); }
				}
				else
				{
					QCPP_COUNT(9, 634174);
					I(l_locked_8966) = QCPP_ADDRESS(I(l_p), fld::holsterweapon3, 634174);
					QCPP_STOREP(I(l_locked_8966), I(l_wk));
					I(l_locked_8966) = QCPP_ADDRESS(I(l_p), fld::holsterweaponflags3, 634176);
					QCPP_STOREP(I(l_locked_8966), I(616));
					I(l_locked_8966) = QCPP_ADDRESS(I(l_p), fld::holsterweaponinst3, 634178);
					QCPP_STOREP(I(l_locked_8966), I(l_inst));
					I(g::parm0) = I(l_wk);
					F(g::parm1) = 0.0f;
					QCPP_CALL(634182, 2, qct::WeaponIdToModel);
					QCPP_COUNT(2, 634183);
					I(l_locked_8966) = QCPP_ADDRESS(I(l_p), fld::holsterweaponmodel3, 634183);
					QCPP_STOREP(I(l_locked_8966), I(l_return));
					// slot = 3;
				}
				QCPP_COUNT(1, 634185);
				F(l_slot) = 3.0f;
				// }
			}
			QCPP_COUNT(2, 634186);
			F(l_k) = F(l_k) + 1.0f;
		}
		// AD_SyncWeaponModels(p);
		QCPP_COUNT(2, 634188);
		I(g::parm0) = I(l_p);
		QCPP_CALL(634189, 1, qct::AD_SyncWeaponModels);
		// bprint(sprintf("adweapons-vr: main %s (%g) %s; hips %s %s\n", WeaponIdToWeaponName(p.weapon), AD_UpgradeCode(p.weaponinst),
		QCPP_COUNT(2, 634190);
		I(g::parm0) = QCPP_LOAD(I(l_p), fld::weapon);
		QCPP_CALL(634191, 1, qct::WeaponIdToWeaponName);
		QCPP_COUNT(3, 634192);
		I(g::parm0) = QCPP_LOAD(I(l_p), fld::weaponinst);
		I(l_locked_8966) = I(g::return_);
		QCPP_CALL(634194, 1, qct::AD_UpgradeCode);
		// p.weaponmodel, p.holsterweaponmodel2, p.holsterweaponmodel3));
		QCPP_COUNT(7, 634195);
		I(g::parm3) = QCPP_LOAD(I(l_p), fld::weaponmodel);
		I(g::parm4) = QCPP_LOAD(I(l_p), fld::holsterweaponmodel2);
		I(g::parm5) = QCPP_LOAD(I(l_p), fld::holsterweaponmodel3);
		F(g::parm0) = 5.92600713e-40f;
		I(g::parm1) = I(l_locked_8966);
		I(g::parm2) = I(l_return);
		QCPP_BUILTIN(634201, 6, 65); // sprintf
		QCPP_COUNT(2, 634202);
		I(g::parm0) = I(l_return);
		QCPP_BUILTIN(634203, 1, 21); // bprint
		// return;
		QCPP_COUNT(1, 634204);
		QCPP_RETURN(0, 634204); return;
	}
	// if(request == 95 || request == 102)
	QCPP_COUNT(4, 634205);
	F(l_locked_8966) = F(l_request) == 95.0f;
	F(l_locked_8967) = F(l_request) == 102.0f;
	F(l_locked_8966) = F(l_locked_8966) || F(l_locked_8967);
	if (I(l_locked_8966))
	{
		// if(!cvar_hget(cvarh_vr_ad_mounted))
		QCPP_COUNT(2, 634209);
		I(g::parm0) = I(g::cvarh_vr_ad_mounted);
		QCPP_BUILTIN(634210, 1, 241); // cvar_hget
		QCPP_COUNT(2, 634211);
		I(l_locked_8966) = I(g::return_);
		if (!I(l_locked_8966))
		{
			// bprint("adfred: Arcane Dimensions' data is not loaded\n");
			QCPP_COUNT(2, 634213);
			F(g::parm0) = 5.92660969e-40f;
			QCPP_BUILTIN(634214, 1, 21); // bprint
			// return;
			QCPP_COUNT(1, 634215);
			QCPP_RETURN(0, 634215); return;
		}
		// entity fr = spawn();
		QCPP_COUNT(1, 634216);
		QCPP_BUILTIN(634216, 0, 13); // spawn
		QCPP_COUNT(14, 634217);
		I(l_fr) = I(l_return);
		// fr.classname = "vr_adfred_test";
		I(l_locked_8966) = QCPP_ADDRESS(I(l_fr), fld::classname, 634218);
		QCPP_STOREP(I(l_locked_8966), I(70765)); // "vr_adfred_test"
		// fr.owner = p;
		I(l_locked_8966) = QCPP_ADDRESS(I(l_fr), fld::owner, 634220);
		QCPP_STOREP(I(l_locked_8966), I(l_p));
		// vr_adfred_step = 0;
		F(g::vr_adfred_step) = 0.0f;
		// vr_adfred_ok = TRUE;
		I(g::vr_adfred_ok) = I(g::cVR_MainHand);
		// vr_adfred_gib = request == 102;
		F(g::vr_adfred_gib) = F(l_request) == 102.0f;
		// fr.think = VR_ADFred_Think;
		I(l_locked_8966) = QCPP_ADDRESS(I(l_fr), fld::think, 634225);
		QCPP_STOREP(I(l_locked_8966), I(g::VR_ADFred_Think));
		// fr.nextthink = time + 0.1;
		F(l_locked_8966) = F(g::time) + 0.100000001f;
		I(l_locked_8967) = QCPP_ADDRESS(I(l_fr), fld::nextthink, 634228);
		QCPP_STOREP(I(l_locked_8967), I(l_locked_8966));
		// return;
		QCPP_RETURN(0, 634230); return;
	}
	// if(request == 94)
	QCPP_COUNT(2, 634231);
	F(l_locked_8966) = F(l_request) == 94.0f;
	if (I(l_locked_8966))
	{
		// VR_ADXbow_Hold(p, cVR_MainHand);
		QCPP_COUNT(3, 634233);
		I(g::parm0) = I(l_p);
		I(g::parm1) = I(g::cVR_MainHand);
		QCPP_CALL(634235, 2, qct::VR_ADXbow_Hold);
		// VR_ADXbow_Hold(p, cVR_OffHand);
		QCPP_COUNT(3, 634236);
		I(g::parm0) = I(l_p);
		I(g::parm1) = I(g::cVR_OffHand);
		QCPP_CALL(634238, 2, qct::VR_ADXbow_Hold);
		// return;
		QCPP_COUNT(1, 634239);
		QCPP_RETURN(0, 634239); return;
	}
	// if(request == 93)
	QCPP_COUNT(2, 634240);
	F(l_locked_8966) = F(l_request) == 93.0f;
	if (I(l_locked_8966))
	{
		// if(!cvar_hget(cvarh_vr_ad_mounted))
		QCPP_COUNT(2, 634242);
		I(g::parm0) = I(g::cvarh_vr_ad_mounted);
		QCPP_BUILTIN(634243, 1, 241); // cvar_hget
		QCPP_COUNT(2, 634244);
		I(l_locked_8966) = I(g::return_);
		if (!I(l_locked_8966))
		{
			// bprint("adxb: Arcane Dimensions' data is not loaded\n");
			QCPP_COUNT(2, 634246);
			F(g::parm0) = 5.92747849e-40f;
			QCPP_BUILTIN(634247, 1, 21); // bprint
			// return;
			QCPP_COUNT(1, 634248);
			QCPP_RETURN(0, 634248); return;
		}
		// AD_WeaponsOnDemand();
		QCPP_COUNT(1, 634249);
		QCPP_CALL(634249, 0, qct::AD_WeaponsOnDemand);
		// entity xb = spawn();
		QCPP_COUNT(1, 634250);
		QCPP_BUILTIN(634250, 0, 13); // spawn
		QCPP_COUNT(9, 634251);
		I(l_xb) = I(l_return);
		// xb.classname = "vr_adxb_test";
		I(l_locked_8966) = QCPP_ADDRESS(I(l_xb), fld::classname, 634252);
		QCPP_STOREP(I(l_locked_8966), I(70767)); // "vr_adxb_test"
		// xb.owner = p;
		I(l_locked_8966) = QCPP_ADDRESS(I(l_xb), fld::owner, 634254);
		QCPP_STOREP(I(l_locked_8966), I(l_p));
		// vr_adxb_step = 0;
		F(g::vr_adxb_step) = 0.0f;
		// vr_adxb_ok = TRUE;
		I(g::vr_adxb_ok) = I(g::cVR_MainHand);
		// vr_adxb_grip = cvar_hget(cvarh_vr_weapon_grip_mode);
		I(g::parm0) = I(g::cvarh_vr_weapon_grip_mode);
		QCPP_BUILTIN(634259, 1, 241); // cvar_hget
		QCPP_COUNT(4, 634260);
		I(g::vr_adxb_grip) = I(l_return);
		// cvar_set("vr_weapon_grip_mode", "1"); // (the gun stays in a hand not gripping; as it was again at the end)
		F(g::parm0) = 6.8035843e-41f;
		F(g::parm1) = 1.01564711e-40f;
		QCPP_BUILTIN(634263, 2, 49); // cvar_set
		// xb.think = VR_ADXbow_Think;
		QCPP_COUNT(6, 634264);
		I(l_locked_8966) = QCPP_ADDRESS(I(l_xb), fld::think, 634264);
		QCPP_STOREP(I(l_locked_8966), I(g::VR_ADXbow_Think));
		// xb.nextthink = time + 0.1;
		F(l_locked_8966) = F(g::time) + 0.100000001f;
		I(l_locked_8967) = QCPP_ADDRESS(I(l_xb), fld::nextthink, 634267);
		QCPP_STOREP(I(l_locked_8967), I(l_locked_8966));
		// return;
		QCPP_RETURN(0, 634269); return;
	}
	// if(request == 81 || request == 82)
	QCPP_COUNT(4, 634270);
	F(l_locked_8966) = F(l_request) == 81.0f;
	F(l_locked_8967) = F(l_request) == 82.0f;
	F(l_locked_8966) = F(l_locked_8966) || F(l_locked_8967);
	if (I(l_locked_8966))
	{
		// float grip = cvar_hget(cvarh_vr_weapon_grip_mode);
		QCPP_COUNT(2, 634274);
		I(g::parm0) = I(g::cvarh_vr_weapon_grip_mode);
		QCPP_BUILTIN(634275, 1, 241); // cvar_hget
		QCPP_COUNT(4, 634276);
		I(l_grip) = I(l_return);
		// cvar_set("vr_weapon_grip_mode", "1"); // (a weapon stays in a hand not gripping)
		F(g::parm0) = 6.8035843e-41f;
		F(g::parm1) = 1.01564711e-40f;
		QCPP_BUILTIN(634279, 2, 49); // cvar_set
		// p.ammo_shells = max(p.ammo_shells, 50);
		QCPP_COUNT(3, 634280);
		I(g::parm0) = QCPP_LOAD(I(l_p), fld::ammo_shells);
		F(g::parm1) = 50.0f;
		QCPP_BUILTIN(634282, 2, 58); // max
		QCPP_COUNT(5, 634283);
		I(l_locked_8966) = QCPP_ADDRESS(I(l_p), fld::ammo_shells, 634283);
		QCPP_STOREP(I(l_locked_8966), I(l_return));
		// p.ammo_cells = max(p.ammo_cells, 50);
		I(g::parm0) = QCPP_LOAD(I(l_p), fld::ammo_cells);
		F(g::parm1) = 50.0f;
		QCPP_BUILTIN(634287, 2, 58); // max
		QCPP_COUNT(5, 634288);
		I(l_locked_8966) = QCPP_ADDRESS(I(l_p), fld::ammo_cells, 634288);
		QCPP_STOREP(I(l_locked_8966), I(l_return));
		// VR_Test_BeginFlags("adweapons", VR_TEST_LOUD);
		F(g::parm0) = 5.92829124e-40f;
		I(g::parm1) = I(g::cVR_MainHand);
		QCPP_CALL(634292, 2, qct::VR_Test_BeginFlags);
		// for(float c = 309; c <= 319; c++)
		QCPP_COUNT(1, 634293);
		F(l_c) = 309.0f;
		for (;;)
		{
			QCPP_COUNT(2, 634294);
			F(l_locked_8966) = F(l_c) <= 319.0f;
			if (!I(l_locked_8966)) break;
			// entity w = VR_ADWeapons_Make(p, c, request == 81 ? 64 : 112 + (c - 309) * 24);
			QCPP_COUNT(2, 634296);
			F(l_locked_8966) = F(l_request) == 81.0f;
			if (I(l_locked_8966))
			{
				QCPP_COUNT(2, 634298);
				F(l_ternary_77504) = 64.0f;
			}
			else
			{
				QCPP_COUNT(3, 634300);
				F(l_locked_8966) = F(l_c) - 309.0f;
				F(l_locked_8966) = F(l_locked_8966) * 24.0f;
				F(l_ternary_77504) = 112.0f + F(l_locked_8966);
			}
			QCPP_COUNT(4, 634303);
			I(g::parm0) = I(l_p);
			I(g::parm1) = I(l_c);
			I(g::parm2) = I(l_ternary_77504);
			QCPP_CALL(634306, 3, qct::VR_ADWeapons_Make);
			QCPP_COUNT(3, 634307);
			I(l_w) = I(l_return);
			// if(w == world)
			F(l_locked_8966) = I(l_w) == I(g::world);
			if (I(l_locked_8966))
			{
				// c, cvar_hget(cvarh_vr_ad_upgrades), cvar_hget(cvarh_vr_ad_everywhere), cvar_hget(cvarh_vr_ad_rules)));
				QCPP_COUNT(2, 634310);
				I(g::parm0) = I(g::cvarh_vr_ad_upgrades);
				QCPP_BUILTIN(634311, 1, 241); // cvar_hget
				QCPP_COUNT(3, 634312);
				I(g::parm0) = I(g::cvarh_vr_ad_everywhere);
				I(l_locked_8966) = I(g::return_);
				QCPP_BUILTIN(634314, 1, 241); // cvar_hget
				QCPP_COUNT(3, 634315);
				I(g::parm0) = I(g::cvarh_vr_ad_rules);
				I(l_locked_8967) = I(g::return_);
				QCPP_BUILTIN(634317, 1, 241); // cvar_hget
				QCPP_COUNT(6, 634318);
				F(g::parm0) = 5.92843137e-40f;
				I(g::parm1) = I(l_c);
				I(g::parm2) = I(l_locked_8966);
				I(g::parm3) = I(l_locked_8967);
				I(g::parm4) = I(l_return);
				QCPP_BUILTIN(634323, 5, 65); // sprintf
				QCPP_COUNT(2, 634324);
				I(g::parm0) = I(l_return);
				QCPP_BUILTIN(634325, 1, 21); // bprint
				// vr_test_fail++;
				QCPP_COUNT(2, 634326);
				F(g::vr_test_fail) = F(g::vr_test_fail) + 1.0f;
				// continue;
				// if(request == 82)
			}
			else
			{
				QCPP_COUNT(2, 634328);
				F(l_locked_8966) = F(l_request) == 82.0f;
				if (I(l_locked_8966))
				{
					// continue;
					QCPP_COUNT(1, 634330);
					// string what = sprintf("%g %s", c, w.netname);
				}
				else
				{
					QCPP_COUNT(4, 634331);
					I(g::parm2) = QCPP_LOAD(I(l_w), fld::netname);
					F(g::parm0) = 2.51101474e-40f;
					I(g::parm1) = I(l_c);
					QCPP_BUILTIN(634334, 3, 65); // sprintf
					QCPP_COUNT(4, 634335);
					I(l_what) = I(l_return);
					// VR_ADWeapons_Take(p, w);
					I(g::parm0) = I(l_p);
					I(g::parm1) = I(l_w);
					QCPP_CALL(634338, 2, qct::VR_ADWeapons_Take);
					// VR_Test_Count(VR_ADWeapons_Fire(p, what));
					QCPP_COUNT(3, 634339);
					I(g::parm0) = I(l_p);
					I(g::parm1) = I(l_what);
					QCPP_CALL(634341, 2, qct::VR_ADWeapons_Fire);
					QCPP_COUNT(2, 634342);
					I(g::parm0) = I(l_return);
					QCPP_CALL(634343, 1, qct::VR_Test_Count);
					// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
					QCPP_COUNT(6, 634344);
					I(g::parm0) = I(l_p);
					I(g::parm1) = I(g::cVR_MainHand);
					F(g::parm2) = 0.0f;
					F(g::parm3) = 0.0f;
					F(g::parm4) = 0.0f;
					QCPP_CALL(634349, 5, qct::VRGiveEntWeapon);
					// }
				}
			}
			QCPP_COUNT(2, 634350);
			F(l_c) = F(l_c) + 1.0f;
		}
		// if(request == 82)
		QCPP_COUNT(2, 634352);
		F(l_locked_8966) = F(l_request) == 82.0f;
		if (I(l_locked_8966))
		{
			// entity wm = VR_ADWeapons_Make(p, 310, 400);
			QCPP_COUNT(4, 634354);
			I(g::parm0) = I(l_p);
			F(g::parm1) = 310.0f;
			F(g::parm2) = 400.0f;
			QCPP_CALL(634357, 3, qct::VR_ADWeapons_Make);
			QCPP_COUNT(3, 634358);
			I(l_wm) = I(l_return);
			// if(wm != world)
			F(l_locked_8966) = I(l_wm) != I(g::world);
			if (I(l_locked_8966))
			{
				// VR_ADWeapons_Take(p, wm);
				QCPP_COUNT(3, 634361);
				I(g::parm0) = I(l_p);
				I(g::parm1) = I(l_wm);
				QCPP_CALL(634363, 2, qct::VR_ADWeapons_Take);
			}
			// VR_ADWeapons_Report(p);
			QCPP_COUNT(2, 634364);
			I(g::parm0) = I(l_p);
			QCPP_CALL(634365, 1, qct::VR_ADWeapons_Report);
			// else
			QCPP_COUNT(1, 634366);
			// VR_Test_Verdict();
		}
		else
		{
			QCPP_COUNT(1, 634367);
			QCPP_CALL(634367, 0, qct::VR_Test_Verdict);
			// cvar_set("vr_weapon_grip_mode", ftos(grip));
		}
		QCPP_COUNT(2, 634368);
		I(g::parm0) = I(l_grip);
		QCPP_BUILTIN(634369, 1, 23); // ftos
		QCPP_COUNT(3, 634370);
		F(g::parm0) = 6.8035843e-41f;
		I(g::parm1) = I(l_return);
		QCPP_BUILTIN(634372, 2, 49); // cvar_set
		// return;
		QCPP_COUNT(1, 634373);
		QCPP_RETURN(0, 634373); return;
	}
	// if(request == 83)
	QCPP_COUNT(2, 634374);
	F(l_locked_8966) = F(l_request) == 83.0f;
	if (I(l_locked_8966))
	{
		// VR_ADWeapons_Report(p);
		QCPP_COUNT(2, 634376);
		I(g::parm0) = I(l_p);
		QCPP_CALL(634377, 1, qct::VR_ADWeapons_Report);
		// return;
		QCPP_COUNT(1, 634378);
		QCPP_RETURN(0, 634378); return;
	}
	// if(request == 85)
	QCPP_COUNT(2, 634379);
	F(l_locked_8966) = F(l_request) == 85.0f;
	if (I(l_locked_8966))
	{
		// VRGiveEntWeapon(p, cVR_MainHand, WID_SUPER_SHOTGUN, 0, 2);
		QCPP_COUNT(6, 634381);
		I(g::parm0) = I(l_p);
		I(g::parm1) = I(g::cVR_MainHand);
		F(g::parm2) = 5.0f;
		F(g::parm3) = 0.0f;
		F(g::parm4) = 2.0f;
		QCPP_CALL(634386, 5, qct::VRGiveEntWeapon);
		// p.ammo_shells = 53;
		QCPP_COUNT(4, 634387);
		I(l_locked_8966) = QCPP_ADDRESS(I(l_p), fld::ammo_shells, 634387);
		QCPP_STOREP(I(l_locked_8966), I(717));
		// VR_ADWeapons_Report(p);
		I(g::parm0) = I(l_p);
		QCPP_CALL(634390, 1, qct::VR_ADWeapons_Report);
		// return;
		QCPP_COUNT(1, 634391);
		QCPP_RETURN(0, 634391); return;
	}
	// if(request == 86)
	QCPP_COUNT(2, 634392);
	F(l_locked_8966) = F(l_request) == 86.0f;
	if (I(l_locked_8966))
	{
		// makevectors('0 1 0' * p.v_viewangle_y);
		QCPP_COUNT(3, 634394);
		I(l_locked_8966) = QCPP_LOAD(I(l_p), fld::v_viewangle_y);
		QCPP_MULVF(g::parm0, 53607, l_locked_8966);
		QCPP_BUILTIN(634396, 1, 2); // makevectors
		// vector at = p.origin + v_forward * cvar_hget(cvarh_vr_test_spawn_dist);
		QCPP_COUNT(3, 634397);
		QCPP_LOADV(l_locked_8923, I(l_p), fld::origin);
		I(g::parm0) = I(g::cvarh_vr_test_spawn_dist);
		QCPP_BUILTIN(634399, 1, 241); // cvar_hget
		QCPP_COUNT(6, 634400);
		QCPP_MULVF(86783, g::v_forward, l_return);
		QCPP_VADD(l_at, l_locked_8923, 86783);
		// entity n = world;
		I(l_n) = I(g::world);
		// float best = 4096;
		F(l_best) = 4096.0f;
		// for(entity e3 = nextent(world); e3; e3 = nextent(e3))
		I(g::parm0) = I(g::world);
		QCPP_BUILTIN(634405, 1, 41); // nextent
		QCPP_COUNT(1, 634406);
		I(l_e3) = I(l_return);
		for (;;)
		{
			QCPP_COUNT(1, 634407);
			if (!I(l_e3)) break;
			// string k = substring(e3.classname, 0, 5);
			QCPP_COUNT(4, 634408);
			I(g::parm0) = QCPP_LOAD(I(l_e3), fld::classname);
			F(g::parm1) = 0.0f;
			F(g::parm2) = 5.0f;
			QCPP_BUILTIN(634411, 3, 62); // substring
			QCPP_COUNT(4, 634412);
			I(l_k_77513) = I(l_return);
			// if(e3.modelindex > 0 && (k == "item_" || k == "weapo" || e3.classname == "thrown_weapon" ||
			I(l_locked_8966) = QCPP_LOAD(I(l_e3), fld::modelindex);
			F(l_locked_8966) = F(l_locked_8966) > 0.0f;
			if (I(l_locked_8966))
			{
				QCPP_COUNT(4, 634416);
				F(l_locked_8967) = QCPP_SEQ(I(l_k_77513), I(70771)); // "item_"
				F(l_locked_8968) = QCPP_SEQ(I(l_k_77513), I(70772)); // "weapo"
				F(l_locked_8967) = F(l_locked_8967) || F(l_locked_8968);
				if (!I(l_locked_8967))
				{
					QCPP_COUNT(2, 634420);
					I(l_locked_8968) = QCPP_LOAD(I(l_e3), fld::classname);
					F(l_locked_8968) = QCPP_SEQ(I(l_locked_8968), I(53755)); // "thrown_weapon"
				}
				QCPP_COUNT(2, 634422);
				F(l_locked_8967) = F(l_locked_8967) || F(l_locked_8968);
				if (!I(l_locked_8967))
				{
					// ((e3.flags & FL_MONSTER) && e3.health > 0)) &&
					QCPP_COUNT(4, 634424);
					I(l_locked_8968) = QCPP_LOAD(I(l_e3), fld::flags);
					F(l_locked_8968) = (float)((int)F(l_locked_8968) & (int)F(g::FL_MONSTER_));
					F(l_locked_8969) = F(l_locked_8968) != 0.0f;
					if (I(l_locked_8969))
					{
						QCPP_COUNT(2, 634428);
						I(l_locked_8969) = QCPP_LOAD(I(l_e3), fld::health);
						F(l_locked_8969) = F(l_locked_8969) > 0.0f;
					}
					QCPP_COUNT(1, 634430);
					F(l_locked_8968) = F(l_locked_8968) && F(l_locked_8969);
				}
				QCPP_COUNT(1, 634431);
				F(l_locked_8967) = F(l_locked_8967) || F(l_locked_8968);
			}
			QCPP_COUNT(2, 634432);
			F(l_locked_8966) = F(l_locked_8966) && F(l_locked_8967);
			if (I(l_locked_8966))
			{
				// vlen(e3.origin - at) < best)
				QCPP_COUNT(3, 634434);
				QCPP_LOADV(l_locked_8923, I(l_e3), fld::origin);
				QCPP_VSUB(g::parm0, l_locked_8923, l_at);
				QCPP_BUILTIN(634436, 1, 11); // vlen
				QCPP_COUNT(1, 634437);
				F(l_locked_8967) = F(l_return) < F(l_best);
			}
			QCPP_COUNT(2, 634438);
			F(l_locked_8966) = F(l_locked_8966) && F(l_locked_8967);
			if (I(l_locked_8966))
			{
				// n = e3;
				QCPP_COUNT(4, 634440);
				I(l_n) = I(l_e3);
				// best = vlen(e3.origin - at);
				QCPP_LOADV(l_locked_8923, I(l_e3), fld::origin);
				QCPP_VSUB(g::parm0, l_locked_8923, l_at);
				QCPP_BUILTIN(634443, 1, 11); // vlen
				QCPP_COUNT(1, 634444);
				I(l_best) = I(l_return);
			}
			// }
			QCPP_COUNT(2, 634445);
			I(g::parm0) = I(l_e3);
			QCPP_BUILTIN(634446, 1, 41); // nextent
			QCPP_COUNT(2, 634447);
			I(l_e3) = I(l_return);
		}
		// if(n == world)
		QCPP_COUNT(2, 634449);
		F(l_locked_8966) = I(l_n) == I(g::world);
		if (I(l_locked_8966))
		{
			// bprint(sprintf("adspawn: %g: nothing made: FAIL\n", cvar_hget(cvarh_vr_test_spawn)));
			QCPP_COUNT(2, 634451);
			I(g::parm0) = I(g::cvarh_vr_test_spawn);
			QCPP_BUILTIN(634452, 1, 241); // cvar_hget
			QCPP_COUNT(3, 634453);
			F(g::parm0) = 5.9299728e-40f;
			I(g::parm1) = I(l_return);
			QCPP_BUILTIN(634455, 2, 65); // sprintf
			QCPP_COUNT(2, 634456);
			I(g::parm0) = I(l_return);
			QCPP_BUILTIN(634457, 1, 21); // bprint
			// return;
			QCPP_COUNT(1, 634458);
			QCPP_RETURN(0, 634458); return;
		}
		// vector mid = (n.absmin + n.absmax) * 0.5;
		QCPP_COUNT(10, 634459);
		QCPP_LOADV(l_locked_8923, I(l_n), fld::absmin);
		QCPP_LOADV(86783, I(l_n), fld::absmax);
		QCPP_VADD(l_locked_8923, l_locked_8923, 86783);
		QCPP_MULVF(l_mid, l_locked_8923, 908);
		// vector flat = mid - p.origin;
		QCPP_LOADV(l_locked_8923, I(l_p), fld::origin);
		QCPP_VSUB(l_flat, l_mid, l_locked_8923);
		// float dz = flat_z;
		I(l_dz) = I(l_flat_z);
		// flat_z = 0;
		F(l_flat_z) = 0.0f;
		// float dist = vlen(flat);
		QCPP_VSTORE(g::parm0, l_flat);
		QCPP_BUILTIN(634468, 1, 11); // vlen
		QCPP_COUNT(3, 634469);
		I(l_dist) = I(l_return);
		// float ahead = dist > 0 ? (flat * v_forward) / dist : 0;
		F(l_locked_8966) = F(l_dist) > 0.0f;
		if (I(l_locked_8966))
		{
			QCPP_COUNT(3, 634472);
			F(l_locked_8966) = QCPP_DOT(l_flat, g::v_forward);
			F(l_ternary_77523) = F(l_locked_8966) / F(l_dist);
		}
		else
		{
			QCPP_COUNT(1, 634475);
			F(l_ternary_77523) = 0.0f;
		}
		QCPP_COUNT(3, 634476);
		I(l_ahead) = I(l_ternary_77523);
		// float near = (dist < max(128, cvar_hget(cvarh_vr_test_spawn_dist) + 64) && ahead > 0.7 && fabs(dz) < 64);
		I(g::parm0) = I(g::cvarh_vr_test_spawn_dist);
		QCPP_BUILTIN(634478, 1, 241); // cvar_hget
		QCPP_COUNT(4, 634479);
		F(l_locked_8966) = F(l_return) + 64.0f;
		F(g::parm0) = 128.0f;
		I(g::parm1) = I(l_locked_8966);
		QCPP_BUILTIN(634482, 2, 58); // max
		QCPP_COUNT(4, 634483);
		F(l_locked_8966) = F(l_dist) < F(l_return);
		F(l_locked_8967) = F(l_ahead) > 0.699999988f;
		F(l_locked_8966) = F(l_locked_8966) && F(l_locked_8967);
		if (I(l_locked_8966))
		{
			QCPP_COUNT(2, 634487);
			I(g::parm0) = I(l_dz);
			QCPP_BUILTIN(634488, 1, 37); // fabs
			QCPP_COUNT(1, 634489);
			F(l_locked_8967) = F(l_return) < 64.0f;
		}
		QCPP_COUNT(3, 634490);
		F(l_near) = F(l_locked_8966) && F(l_locked_8967);
		// bprint(sprintf("adspawn: %g: %s (%s) at %g ahead x%g, height %g: %s\n", cvar_hget(cvarh_vr_test_spawn), n.classname, n.model,
		I(g::parm0) = I(g::cvarh_vr_test_spawn);
		QCPP_BUILTIN(634492, 1, 241); // cvar_hget
		// rint(dist), rint(ahead * 100) / 100, rint(dz), near ? "PASS" : "FAIL"));
		QCPP_COUNT(3, 634493);
		I(g::parm0) = I(l_dist);
		I(l_locked_8966) = I(g::return_);
		QCPP_BUILTIN(634495, 1, 32); // rint
		QCPP_COUNT(3, 634496);
		F(g::parm0) = F(l_ahead) * 100.0f;
		I(l_locked_8967) = I(g::return_);
		QCPP_BUILTIN(634498, 1, 32); // rint
		QCPP_COUNT(3, 634499);
		F(l_locked_8968) = F(l_return) / 100.0f;
		I(g::parm0) = I(l_dz);
		QCPP_BUILTIN(634501, 1, 32); // rint
		QCPP_COUNT(3, 634502);
		F(l_locked_8969) = F(l_near) != 0.0f;
		I(86817) = I(g::return_);
		if (I(l_locked_8969))
		{
			QCPP_COUNT(2, 634505);
			F(l_ternary_77525) = 7.17170541e-41f;
		}
		else
		{
			QCPP_COUNT(1, 634507);
			I(l_ternary_77525) = I(53500); // "FAIL"
		}
		QCPP_COUNT(9, 634508);
		I(g::parm2) = QCPP_LOAD(I(l_n), fld::classname);
		I(g::parm3) = QCPP_LOAD(I(l_n), fld::model);
		F(g::parm0) = 5.93043523e-40f;
		I(g::parm1) = I(l_locked_8966);
		I(g::parm4) = I(l_locked_8967);
		I(g::parm5) = I(l_locked_8968);
		I(g::parm6) = I(86817);
		I(g::parm7) = I(l_ternary_77525);
		QCPP_BUILTIN(634516, 8, 65); // sprintf
		QCPP_COUNT(2, 634517);
		I(g::parm0) = I(l_return);
		QCPP_BUILTIN(634518, 1, 21); // bprint
		// if(near)
		QCPP_COUNT(2, 634519);
		F(l_locked_8966) = F(l_near) != 0.0f;
		if (I(l_locked_8966))
		{
			// remove(n);
			QCPP_COUNT(2, 634521);
			I(g::parm0) = I(l_n);
			QCPP_BUILTIN(634522, 1, 14); // remove
		}
		// return;
		QCPP_COUNT(1, 634523);
		QCPP_RETURN(0, 634523); return;
	}
	// if(request == 84)
	QCPP_COUNT(2, 634524);
	F(l_locked_8966) = F(l_request) == 84.0f;
	if (I(l_locked_8966))
	{
		// float grip2 = cvar_hget(cvarh_vr_weapon_grip_mode);
		QCPP_COUNT(2, 634526);
		I(g::parm0) = I(g::cvarh_vr_weapon_grip_mode);
		QCPP_BUILTIN(634527, 1, 241); // cvar_hget
		QCPP_COUNT(4, 634528);
		I(l_grip2) = I(l_return);
		// cvar_set("vr_weapon_grip_mode", "1");
		F(g::parm0) = 6.8035843e-41f;
		F(g::parm1) = 1.01564711e-40f;
		QCPP_BUILTIN(634531, 2, 49); // cvar_set
		// bprint(sprintf("adweapons: the main hand fires: %s\n", VR_ADWeapons_Fire(p, "held") ? "PASS" : "FAIL"));
		QCPP_COUNT(3, 634532);
		I(g::parm0) = I(l_p);
		F(g::parm1) = 8.24664146e-42f;
		QCPP_CALL(634534, 2, qct::VR_ADWeapons_Fire);
		QCPP_COUNT(2, 634535);
		F(l_locked_8966) = F(l_return) != 0.0f;
		if (I(l_locked_8966))
		{
			QCPP_COUNT(2, 634537);
			F(l_ternary_77527) = 7.17170541e-41f;
		}
		else
		{
			QCPP_COUNT(1, 634539);
			I(l_ternary_77527) = I(53500); // "FAIL"
		}
		QCPP_COUNT(3, 634540);
		F(g::parm0) = 5.93117792e-40f;
		I(g::parm1) = I(l_ternary_77527);
		QCPP_BUILTIN(634542, 2, 65); // sprintf
		QCPP_COUNT(2, 634543);
		I(g::parm0) = I(l_return);
		QCPP_BUILTIN(634544, 1, 21); // bprint
		// cvar_set("vr_weapon_grip_mode", ftos(grip2));
		QCPP_COUNT(2, 634545);
		I(g::parm0) = I(l_grip2);
		QCPP_BUILTIN(634546, 1, 23); // ftos
		QCPP_COUNT(3, 634547);
		F(g::parm0) = 6.8035843e-41f;
		I(g::parm1) = I(l_return);
		QCPP_BUILTIN(634549, 2, 49); // cvar_set
		// return;
		QCPP_COUNT(1, 634550);
		QCPP_RETURN(0, 634550); return;
	}
	// if(request == 92)
	QCPP_COUNT(2, 634551);
	F(l_locked_8966) = F(l_request) == 92.0f;
	if (I(l_locked_8966))
	{
		// entity sh = world;
		QCPP_COUNT(6, 634553);
		I(l_sh) = I(g::world);
		// float shd = 2048;
		F(l_shd) = 2048.0f;
		// for(entity e92 = findflags(world, flags, FL_MONSTER); e92; e92 = findflags(e92, flags, FL_MONSTER))
		I(g::parm0) = I(g::world);
		I(g::parm1) = I(g::flags);
		I(g::parm2) = I(g::FL_MONSTER_);
		QCPP_BUILTIN(634558, 3, 304); // findflags
		QCPP_COUNT(1, 634559);
		I(l_e92) = I(l_return);
		for (;;)
		{
			QCPP_COUNT(1, 634560);
			if (!I(l_e92)) break;
			// float k92 = e92.ad_classtype;
			QCPP_COUNT(4, 634561);
			I(l_k92) = QCPP_LOAD(I(l_e92), fld::ad_classtype);
			// if(e92.health > 0 && vlen(e92.origin - p.origin) < shd && (k92 == ad_CT_MONPYRO || k92 == ad_CT_MONFUMIGATOR ||
			I(l_locked_8966) = QCPP_LOAD(I(l_e92), fld::health);
			F(l_locked_8966) = F(l_locked_8966) > 0.0f;
			if (I(l_locked_8966))
			{
				QCPP_COUNT(4, 634565);
				QCPP_LOADV(l_locked_8923, I(l_e92), fld::origin);
				QCPP_LOADV(86783, I(l_p), fld::origin);
				QCPP_VSUB(g::parm0, l_locked_8923, 86783);
				QCPP_BUILTIN(634568, 1, 11); // vlen
				QCPP_COUNT(1, 634569);
				F(l_locked_8967) = F(l_return) < F(l_shd);
			}
			QCPP_COUNT(2, 634570);
			F(l_locked_8966) = F(l_locked_8966) && F(l_locked_8967);
			if (I(l_locked_8966))
			{
				QCPP_COUNT(9, 634572);
				F(l_locked_8967) = F(l_k92) == F(g::ad_CT_MONPYRO);
				F(l_locked_8968) = F(l_k92) == F(g::ad_CT_MONFUMIGATOR);
				F(l_locked_8967) = F(l_locked_8967) || F(l_locked_8968);
				// k92 == ad_CT_MONARMYPLASMA || k92 == ad_CT_MONELIMATOR || k92 == ad_CT_MONCENTURION))
				F(l_locked_8968) = F(l_k92) == F(g::ad_CT_MONARMYPLASMA);
				F(l_locked_8967) = F(l_locked_8967) || F(l_locked_8968);
				F(l_locked_8968) = F(l_k92) == F(g::ad_CT_MONELIMATOR);
				F(l_locked_8967) = F(l_locked_8967) || F(l_locked_8968);
				F(l_locked_8968) = F(l_k92) == F(g::ad_CT_MONCENTURION);
				F(l_locked_8967) = F(l_locked_8967) || F(l_locked_8968);
			}
			QCPP_COUNT(2, 634581);
			F(l_locked_8966) = F(l_locked_8966) && F(l_locked_8967);
			if (I(l_locked_8966))
			{
				// sh = e92;
				QCPP_COUNT(5, 634583);
				I(l_sh) = I(l_e92);
				// shd = vlen(e92.origin - p.origin);
				QCPP_LOADV(l_locked_8923, I(l_e92), fld::origin);
				QCPP_LOADV(86783, I(l_p), fld::origin);
				QCPP_VSUB(g::parm0, l_locked_8923, 86783);
				QCPP_BUILTIN(634587, 1, 11); // vlen
				QCPP_COUNT(1, 634588);
				I(l_shd) = I(l_return);
			}
			// }
			QCPP_COUNT(4, 634589);
			I(g::parm0) = I(l_e92);
			I(g::parm1) = I(g::flags);
			I(g::parm2) = I(g::FL_MONSTER_);
			QCPP_BUILTIN(634592, 3, 304); // findflags
			QCPP_COUNT(2, 634593);
			I(l_e92) = I(l_return);
		}
		// if(sh == world)
		QCPP_COUNT(2, 634595);
		F(l_locked_8966) = I(l_sh) == I(g::world);
		if (I(l_locked_8966))
		{
			// bprint("adfx: no AD pyro, fumigator or plasma soldier near\n");
			QCPP_COUNT(2, 634597);
			F(g::parm0) = 5.93168239e-40f;
			QCPP_BUILTIN(634598, 1, 21); // bprint
			// return;
			QCPP_COUNT(1, 634599);
			QCPP_RETURN(0, 634599); return;
		}
		// entity tg = world;
		QCPP_COUNT(6, 634600);
		I(l_tg) = I(g::world);
		// float tgd = 1024;
		F(l_tgd) = 1024.0f;
		// for(entity t92 = findflags(world, flags, FL_MONSTER); t92; t92 = findflags(t92, flags, FL_MONSTER))
		I(g::parm0) = I(g::world);
		I(g::parm1) = I(g::flags);
		I(g::parm2) = I(g::FL_MONSTER_);
		QCPP_BUILTIN(634605, 3, 304); // findflags
		QCPP_COUNT(1, 634606);
		I(l_t92) = I(l_return);
		for (;;)
		{
			QCPP_COUNT(1, 634607);
			if (!I(l_t92)) break;
			// if(t92 != sh && t92.takedamage && vlen(t92.origin - sh.origin) < tgd)
			QCPP_COUNT(4, 634608);
			F(l_locked_8966) = I(l_t92) != I(l_sh);
			I(l_locked_8967) = QCPP_LOAD(I(l_t92), fld::takedamage);
			F(l_locked_8966) = F(l_locked_8966) && F(l_locked_8967);
			if (I(l_locked_8966))
			{
				QCPP_COUNT(4, 634612);
				QCPP_LOADV(l_locked_8923, I(l_t92), fld::origin);
				QCPP_LOADV(86783, I(l_sh), fld::origin);
				QCPP_VSUB(g::parm0, l_locked_8923, 86783);
				QCPP_BUILTIN(634615, 1, 11); // vlen
				QCPP_COUNT(1, 634616);
				F(l_locked_8967) = F(l_return) < F(l_tgd);
			}
			QCPP_COUNT(2, 634617);
			F(l_locked_8966) = F(l_locked_8966) && F(l_locked_8967);
			if (I(l_locked_8966))
			{
				// tg = t92;
				QCPP_COUNT(5, 634619);
				I(l_tg) = I(l_t92);
				// tgd = vlen(t92.origin - sh.origin);
				QCPP_LOADV(l_locked_8923, I(l_t92), fld::origin);
				QCPP_LOADV(86783, I(l_sh), fld::origin);
				QCPP_VSUB(g::parm0, l_locked_8923, 86783);
				QCPP_BUILTIN(634623, 1, 11); // vlen
				QCPP_COUNT(1, 634624);
				I(l_tgd) = I(l_return);
			}
			// }
			QCPP_COUNT(4, 634625);
			I(g::parm0) = I(l_t92);
			I(g::parm1) = I(g::flags);
			I(g::parm2) = I(g::FL_MONSTER_);
			QCPP_BUILTIN(634628, 3, 304); // findflags
			QCPP_COUNT(2, 634629);
			I(l_t92) = I(l_return);
		}
		// makevectors(sh.angles);
		QCPP_COUNT(2, 634631);
		QCPP_LOADV(g::parm0, I(l_sh), fld::angles);
		QCPP_BUILTIN(634632, 1, 2); // makevectors
		// vector from92 = sh.origin + '0 0 12' + v_forward * 16;
		QCPP_COUNT(6, 634633);
		QCPP_LOADV(l_locked_8923, I(l_sh), fld::origin);
		QCPP_VADD(l_locked_8923, l_locked_8923, 24752);
		QCPP_MULVF(86783, g::v_forward, 621);
		QCPP_VADD(l_from92, l_locked_8923, 86783);
		// vector to92 = tg != world ? (tg.absmin + tg.absmax) * 0.5 : from92 + v_forward * 200;
		F(l_locked_8966) = I(l_tg) != I(g::world);
		if (I(l_locked_8966))
		{
			QCPP_COUNT(5, 634639);
			QCPP_LOADV(l_locked_8923, I(l_tg), fld::absmin);
			QCPP_LOADV(86783, I(l_tg), fld::absmax);
			QCPP_VADD(l_locked_8923, l_locked_8923, 86783);
			QCPP_MULVF(l_ternary_77541, l_locked_8923, 908);
		}
		else
		{
			QCPP_COUNT(2, 634644);
			QCPP_MULVF(l_locked_8923, g::v_forward, 9364);
			QCPP_VADD(l_ternary_77541, l_from92, l_locked_8923);
		}
		QCPP_COUNT(3, 634646);
		QCPP_VSTORE(l_to92, l_ternary_77541);
		// vector dir92 = normalize(to92 - from92);
		QCPP_VSUB(g::parm0, l_to92, l_from92);
		QCPP_BUILTIN(634648, 1, 8); // normalize
		QCPP_COUNT(3, 634649);
		QCPP_VSTORE(l_dir92, l_return);
		// sh.angles_y = vectoyaw(dir92);
		QCPP_VSTORE(g::parm0, l_dir92);
		QCPP_BUILTIN(634651, 1, 12); // vectoyaw
		QCPP_COUNT(7, 634652);
		I(l_locked_8966) = QCPP_ADDRESS(I(l_sh), fld::angles_y, 634652);
		QCPP_STOREP(I(l_locked_8966), I(l_return));
		// entity os92 = self;
		I(l_os92) = I(g::self);
		// self = sh;
		I(g::self) = I(l_sh);
		// if(sh.ad_classtype == ad_CT_MONPYRO || sh.ad_classtype == ad_CT_MONFUMIGATOR)
		I(l_locked_8966) = QCPP_LOAD(I(l_sh), fld::ad_classtype);
		F(l_locked_8966) = F(l_locked_8966) == F(g::ad_CT_MONPYRO);
		if (!I(l_locked_8966))
		{
			QCPP_COUNT(2, 634659);
			I(l_locked_8967) = QCPP_LOAD(I(l_sh), fld::ad_classtype);
			F(l_locked_8967) = F(l_locked_8967) == F(g::ad_CT_MONFUMIGATOR);
		}
		QCPP_COUNT(2, 634661);
		F(l_locked_8966) = F(l_locked_8966) || F(l_locked_8967);
		if (I(l_locked_8966))
		{
			// ad_pyroflame_spawn(from92, dir92);
			QCPP_COUNT(3, 634663);
			QCPP_VSTORE(g::parm0, l_from92);
			QCPP_VSTORE(g::parm1, l_dir92);
			QCPP_CALL(634665, 2, qct::ad_pyroflame_spawn);
			// if(tg != world && tg.health > 0 && (tg.flags & FL_ONGROUND))
			QCPP_COUNT(2, 634666);
			F(l_locked_8966) = I(l_tg) != I(g::world);
			if (I(l_locked_8966))
			{
				QCPP_COUNT(2, 634668);
				I(l_locked_8967) = QCPP_LOAD(I(l_tg), fld::health);
				F(l_locked_8967) = F(l_locked_8967) > 0.0f;
			}
			QCPP_COUNT(2, 634670);
			F(l_locked_8966) = F(l_locked_8966) && F(l_locked_8967);
			if (I(l_locked_8966))
			{
				QCPP_COUNT(2, 634672);
				I(l_locked_8967) = QCPP_LOAD(I(l_tg), fld::flags);
				F(l_locked_8967) = (float)((int)F(l_locked_8967) & (int)F(g::FL_ONGROUND_));
			}
			QCPP_COUNT(2, 634674);
			F(l_locked_8966) = F(l_locked_8966) && F(l_locked_8967);
			if (I(l_locked_8966))
			{
				// tg.flags = tg.flags - FL_ONGROUND;
				QCPP_COUNT(7, 634676);
				I(l_locked_8966) = QCPP_LOAD(I(l_tg), fld::flags);
				F(l_locked_8966) = F(l_locked_8966) - F(g::FL_ONGROUND_);
				I(l_locked_8967) = QCPP_ADDRESS(I(l_tg), fld::flags, 634678);
				QCPP_STOREP(I(l_locked_8967), I(l_locked_8966));
				// tg.velocity_z = 80;
				I(l_locked_8966) = QCPP_ADDRESS(I(l_tg), fld::velocity_z, 634680);
				QCPP_STOREP(I(l_locked_8966), I(17595));
			}
			// else
			// ad_launch_plasma(from92, dir92, sh.ad_classtype, ad_SPEED_PLASMA);
		}
		else
		{
			QCPP_COUNT(5, 634683);
			I(g::parm2) = QCPP_LOAD(I(l_sh), fld::ad_classtype);
			QCPP_VSTORE(g::parm0, l_from92);
			QCPP_VSTORE(g::parm1, l_dir92);
			I(g::parm3) = I(g::ad_SPEED_PLASMA);
			QCPP_CALL(634687, 4, qct::ad_launch_plasma);
			// ad_newmis.velocity = dir92 * ad_SPEED_PLASMA;
			QCPP_COUNT(5, 634688);
			QCPP_MULVF(l_locked_8923, l_dir92, g::ad_SPEED_PLASMA);
			I(l_locked_8966) = QCPP_ADDRESS(I(g::ad_newmis), fld::velocity, 634689);
			QCPP_STOREPV(I(l_locked_8966), l_locked_8923);
			// ad_newmis.angles = vectoangles(ad_newmis.velocity);
			QCPP_LOADV(g::parm0, I(g::ad_newmis), fld::velocity);
			QCPP_BUILTIN(634692, 1, 44); // vectoangles
			QCPP_COUNT(2, 634693);
			I(l_locked_8966) = QCPP_ADDRESS(I(g::ad_newmis), fld::angles, 634693);
			QCPP_STOREPV(I(l_locked_8966), l_return);
			// self = os92;
		}
		QCPP_COUNT(10, 634695);
		I(g::self) = I(l_os92);
		// tg.health, tg.takedamage, tg.vr_adpoison != world));
		I(l_locked_8966) = QCPP_LOAD(I(l_tg), fld::vr_adpoison);
		F(l_locked_8966) = I(l_locked_8966) != I(g::world);
		I(g::parm1) = QCPP_LOAD(I(l_sh), fld::classname);
		I(g::parm2) = QCPP_LOAD(I(l_tg), fld::classname);
		I(g::parm3) = QCPP_LOAD(I(l_tg), fld::health);
		I(g::parm4) = QCPP_LOAD(I(l_tg), fld::takedamage);
		F(g::parm0) = 5.93241106e-40f;
		I(g::parm5) = I(l_locked_8966);
		QCPP_BUILTIN(634704, 6, 65); // sprintf
		QCPP_COUNT(2, 634705);
		I(g::parm0) = I(l_return);
		QCPP_BUILTIN(634706, 1, 22); // dprint
		// return;
		QCPP_COUNT(1, 634707);
		QCPP_RETURN(0, 634707); return;
	}
	// if(request == 90)
	QCPP_COUNT(2, 634708);
	F(l_locked_8966) = F(l_request) == 90.0f;
	if (I(l_locked_8966))
	{
		// if(!cvar_hget(cvarh_vr_ad_mounted))
		QCPP_COUNT(2, 634710);
		I(g::parm0) = I(g::cvarh_vr_ad_mounted);
		QCPP_BUILTIN(634711, 1, 241); // cvar_hget
		QCPP_COUNT(2, 634712);
		I(l_locked_8966) = I(g::return_);
		if (!I(l_locked_8966))
		{
			// bprint("adgun shots: Arcane Dimensions' data is not loaded\n");
			QCPP_COUNT(2, 634714);
			F(g::parm0) = 5.93327987e-40f;
			QCPP_BUILTIN(634715, 1, 21); // bprint
			// return;
			QCPP_COUNT(1, 634716);
			QCPP_RETURN(0, 634716); return;
		}
		// AD_WeaponsOnDemand();
		QCPP_COUNT(1, 634717);
		QCPP_CALL(634717, 0, qct::AD_WeaponsOnDemand);
		// entity e90 = spawn();
		QCPP_COUNT(1, 634718);
		QCPP_BUILTIN(634718, 0, 13); // spawn
		QCPP_COUNT(10, 634719);
		I(l_e90) = I(l_return);
		// e90.classname = "vr_adgun_test";
		I(l_locked_8966) = QCPP_ADDRESS(I(l_e90), fld::classname, 634720);
		QCPP_STOREP(I(l_locked_8966), I(70779)); // "vr_adgun_test"
		// e90.owner = p;
		I(l_locked_8966) = QCPP_ADDRESS(I(l_e90), fld::owner, 634722);
		QCPP_STOREP(I(l_locked_8966), I(l_p));
		// vr_adgun_t90_phase = 0;
		F(g::vr_adgun_t90_phase) = 0.0f;
		// vr_adgun_test_step = 0;
		F(g::vr_adgun_test_step) = 0.0f;
		// VR_Test_BeginFlags("adgun shots", VR_TEST_LOUD);
		F(g::parm0) = 5.93420472e-40f;
		I(g::parm1) = I(g::cVR_MainHand);
		QCPP_CALL(634728, 2, qct::VR_Test_BeginFlags);
		// vr_adgun_test_grip = cvar_hget(cvarh_vr_weapon_grip_mode);
		QCPP_COUNT(2, 634729);
		I(g::parm0) = I(g::cvarh_vr_weapon_grip_mode);
		QCPP_BUILTIN(634730, 1, 241); // cvar_hget
		QCPP_COUNT(4, 634731);
		I(g::vr_adgun_test_grip) = I(l_return);
		// cvar_set("vr_weapon_grip_mode", "1");
		F(g::parm0) = 6.8035843e-41f;
		F(g::parm1) = 1.01564711e-40f;
		QCPP_BUILTIN(634734, 2, 49); // cvar_set
		// e90.think = VR_ADGun_ShotsTestThink;
		QCPP_COUNT(7, 634735);
		I(l_locked_8966) = QCPP_ADDRESS(I(l_e90), fld::think, 634735);
		QCPP_STOREP(I(l_locked_8966), I(g::VR_ADGun_ShotsTestThink));
		// e90.nextthink = time + 0.1;
		F(l_locked_8966) = F(g::time) + 0.100000001f;
		I(l_locked_8967) = QCPP_ADDRESS(I(l_e90), fld::nextthink, 634738);
		QCPP_STOREP(I(l_locked_8967), I(l_locked_8966));
		// bprint("adgun shots: the launchers' and plasma guns' shots from your main hand\n");
		F(g::parm0) = 5.93437288e-40f;
		QCPP_BUILTIN(634741, 1, 21); // bprint
		// return;
		QCPP_COUNT(1, 634742);
		QCPP_RETURN(0, 634742); return;
	}
	// if(request == 70)
	QCPP_COUNT(2, 634743);
	F(l_locked_8966) = F(l_request) == 70.0f;
	if (I(l_locked_8966))
	{
		// if(!cvar_hget(cvarh_vr_ad_mounted))
		QCPP_COUNT(2, 634745);
		I(g::parm0) = I(g::cvarh_vr_ad_mounted);
		QCPP_BUILTIN(634746, 1, 241); // cvar_hget
		QCPP_COUNT(2, 634747);
		I(l_locked_8966) = I(g::return_);
		if (!I(l_locked_8966))
		{
			// bprint("adgun test: Arcane Dimensions' data is not loaded (its guns' models are its monsters')\n");
			QCPP_COUNT(2, 634749);
			F(g::parm0) = 5.93538181e-40f;
			QCPP_BUILTIN(634750, 1, 21); // bprint
			// return;
			QCPP_COUNT(1, 634751);
			QCPP_RETURN(0, 634751); return;
		}
		// AD_WeaponsOnDemand(); // (the sounds AD's soldiers precache where they are: none here)
		QCPP_COUNT(1, 634752);
		QCPP_CALL(634752, 0, qct::AD_WeaponsOnDemand);
		// entity e = spawn();
		QCPP_COUNT(1, 634753);
		QCPP_BUILTIN(634753, 0, 13); // spawn
		QCPP_COUNT(10, 634754);
		I(l_e) = I(l_return);
		// e.classname = "vr_adgun_test";
		I(l_locked_8966) = QCPP_ADDRESS(I(l_e), fld::classname, 634755);
		QCPP_STOREP(I(l_locked_8966), I(70779)); // "vr_adgun_test"
		// e.owner = p;
		I(l_locked_8966) = QCPP_ADDRESS(I(l_e), fld::owner, 634757);
		QCPP_STOREP(I(l_locked_8966), I(l_p));
		// vr_adgun_test_index = 0;
		F(g::vr_adgun_test_index) = 0.0f;
		// vr_adgun_test_step = 0;
		F(g::vr_adgun_test_step) = 0.0f;
		// VR_Test_BeginFlags("adgun test", VR_TEST_LOUD);
		F(g::parm0) = 5.93661496e-40f;
		I(g::parm1) = I(g::cVR_MainHand);
		QCPP_CALL(634763, 2, qct::VR_Test_BeginFlags);
		// vr_adgun_test_grip = cvar_hget(cvarh_vr_weapon_grip_mode);
		QCPP_COUNT(2, 634764);
		I(g::parm0) = I(g::cvarh_vr_weapon_grip_mode);
		QCPP_BUILTIN(634765, 1, 241); // cvar_hget
		QCPP_COUNT(4, 634766);
		I(g::vr_adgun_test_grip) = I(l_return);
		// cvar_set("vr_weapon_grip_mode", "1"); // (as it was again at the end)
		F(g::parm0) = 6.8035843e-41f;
		F(g::parm1) = 1.01564711e-40f;
		QCPP_BUILTIN(634769, 2, 49); // cvar_set
		// e.think = VR_ADGun_TestThink;
		QCPP_COUNT(7, 634770);
		I(l_locked_8966) = QCPP_ADDRESS(I(l_e), fld::think, 634770);
		QCPP_STOREP(I(l_locked_8966), I(g::VR_ADGun_TestThink));
		// e.nextthink = time + 0.1;
		F(l_locked_8966) = F(g::time) + 0.100000001f;
		I(l_locked_8967) = QCPP_ADDRESS(I(l_e), fld::nextthink, 634773);
		QCPP_STOREP(I(l_locked_8967), I(l_locked_8966));
		// bprint("adgun test: each gun fired from your main hand at a target ahead\n");
		F(g::parm0) = 5.9367691e-40f;
		QCPP_BUILTIN(634776, 1, 21); // bprint
		// return;
		QCPP_COUNT(1, 634777);
		QCPP_RETURN(0, 634777); return;
	}
	// if(request == 71)
	QCPP_COUNT(2, 634778);
	F(l_locked_8966) = F(l_request) == 71.0f;
	if (I(l_locked_8966))
	{
		// VR_Test_BeginFlags("adgun drop", VR_TEST_LOUD);
		QCPP_COUNT(3, 634780);
		F(g::parm0) = 5.93769396e-40f;
		I(g::parm1) = I(g::cVR_MainHand);
		QCPP_CALL(634782, 2, qct::VR_Test_BeginFlags);
		// makevectors(p.angles);
		QCPP_COUNT(2, 634783);
		QCPP_LOADV(g::parm0, I(l_p), fld::angles);
		QCPP_BUILTIN(634784, 1, 2); // makevectors
		// entity s = spawn();
		QCPP_COUNT(1, 634785);
		QCPP_BUILTIN(634785, 0, 13); // spawn
		QCPP_COUNT(7, 634786);
		I(l_s) = I(l_return);
		// setorigin(s, p.origin + v_forward * 96);
		QCPP_LOADV(l_locked_8923, I(l_p), fld::origin);
		QCPP_MULVF(86783, g::v_forward, 1263);
		QCPP_VADD(l_locked_8923, l_locked_8923, 86783);
		I(g::parm0) = I(l_s);
		QCPP_VSTORE(g::parm1, l_locked_8923);
		QCPP_BUILTIN(634792, 2, 3); // setorigin
		// s.angles = p.angles;
		QCPP_COUNT(5, 634793);
		QCPP_LOADV(l_locked_8923, I(l_p), fld::angles);
		I(l_locked_8966) = QCPP_ADDRESS(I(l_s), fld::angles, 634794);
		QCPP_STOREPV(I(l_locked_8966), l_locked_8923);
		// entity oldSelf = self;
		I(l_oldSelf) = I(g::self);
		// for(float ci = 0; ci < 8; ci++)
		F(l_ci) = 0.0f;
		for (;;)
		{
			QCPP_COUNT(2, 634798);
			F(l_locked_8966) = F(l_ci) < 8.0f;
			if (!I(l_locked_8966)) break;
			// float wid = VR_ADGun_ForClass(ci == 0 ? ad_CT_MONARMYROCKET : (ci == 1 ? ad_CT_MONARMYGRENADE :
			QCPP_COUNT(2, 634800);
			F(l_locked_8966) = F(l_ci) == 0.0f;
			if (I(l_locked_8966))
			{
				QCPP_COUNT(2, 634802);
				I(l_ternary_77554) = I(g::ad_CT_MONARMYROCKET);
			}
			else
			{
				QCPP_COUNT(2, 634804);
				F(l_locked_8966) = F(l_ci) == 1.0f;
				if (I(l_locked_8966))
				{
					QCPP_COUNT(2, 634806);
					I(l_ternary_77555) = I(g::ad_CT_MONARMYGRENADE);
					// (ci == 2 ? ad_CT_MONARMYPLASMA : (ci == 3 ? ad_CT_MONDEFENDER : (ci == 4 ? ad_CT_MONELIMATOR :
				}
				else
				{
					QCPP_COUNT(2, 634808);
					F(l_locked_8966) = F(l_ci) == 2.0f;
					if (I(l_locked_8966))
					{
						QCPP_COUNT(2, 634810);
						I(l_ternary_77556) = I(g::ad_CT_MONARMYPLASMA);
					}
					else
					{
						QCPP_COUNT(2, 634812);
						F(l_locked_8966) = F(l_ci) == 3.0f;
						if (I(l_locked_8966))
						{
							QCPP_COUNT(2, 634814);
							I(l_ternary_77557) = I(g::ad_CT_MONDEFENDER);
						}
						else
						{
							QCPP_COUNT(2, 634816);
							F(l_locked_8966) = F(l_ci) == 4.0f;
							if (I(l_locked_8966))
							{
								QCPP_COUNT(2, 634818);
								I(l_ternary_77558) = I(g::ad_CT_MONELIMATOR);
								// (ci == 5 ? ad_CT_MONCENTURION : (ci == 6 ? ad_CT_MONPYRO : ad_CT_MONFUMIGATOR)))))));
							}
							else
							{
								QCPP_COUNT(2, 634820);
								F(l_locked_8966) = F(l_ci) == 5.0f;
								if (I(l_locked_8966))
								{
									QCPP_COUNT(2, 634822);
									I(l_ternary_77559) = I(g::ad_CT_MONCENTURION);
								}
								else
								{
									QCPP_COUNT(2, 634824);
									F(l_locked_8966) = F(l_ci) == 6.0f;
									if (I(l_locked_8966))
									{
										QCPP_COUNT(2, 634826);
										I(l_ternary_77560) = I(g::ad_CT_MONPYRO);
									}
									else
									{
										QCPP_COUNT(1, 634828);
										I(l_ternary_77560) = I(g::ad_CT_MONFUMIGATOR);
									}
									QCPP_COUNT(1, 634829);
									I(l_ternary_77559) = I(l_ternary_77560);
								}
								QCPP_COUNT(1, 634830);
								I(l_ternary_77558) = I(l_ternary_77559);
							}
							QCPP_COUNT(1, 634831);
							I(l_ternary_77557) = I(l_ternary_77558);
						}
						QCPP_COUNT(1, 634832);
						I(l_ternary_77556) = I(l_ternary_77557);
					}
					QCPP_COUNT(1, 634833);
					I(l_ternary_77555) = I(l_ternary_77556);
				}
				QCPP_COUNT(1, 634834);
				I(l_ternary_77554) = I(l_ternary_77555);
			}
			QCPP_COUNT(2, 634835);
			I(g::parm0) = I(l_ternary_77554);
			QCPP_CALL(634836, 1, qct::VR_ADGun_ForClass);
			QCPP_COUNT(4, 634837);
			I(l_wid) = I(l_return);
			// self = s;
			I(g::self) = I(l_s);
			// VR_DropEnemyGun(wid);
			I(g::parm0) = I(l_wid);
			QCPP_CALL(634840, 1, qct::VR_DropEnemyGun);
			// self = oldSelf;
			QCPP_COUNT(6, 634841);
			I(g::self) = I(l_oldSelf);
			// entity w = world;
			I(l_w_77561) = I(g::world);
			// for(entity e2 = find(world, classname, "thrown_weapon"); e2; e2 = find(e2, classname, "thrown_weapon"))
			I(g::parm0) = I(g::world);
			I(g::parm1) = I(g::classname);
			F(g::parm2) = 7.66580325e-41f;
			QCPP_BUILTIN(634846, 3, 17); // find
			QCPP_COUNT(1, 634847);
			I(l_e2) = I(l_return);
			for (;;)
			{
				QCPP_COUNT(1, 634848);
				if (!I(l_e2)) break;
				// if(e2.weapon == wid && e2.vr_drop_born == time)
				QCPP_COUNT(3, 634849);
				I(l_locked_8966) = QCPP_LOAD(I(l_e2), fld::weapon);
				F(l_locked_8966) = F(l_locked_8966) == F(l_wid);
				if (I(l_locked_8966))
				{
					QCPP_COUNT(2, 634852);
					I(l_locked_8967) = QCPP_LOAD(I(l_e2), fld::vr_drop_born);
					F(l_locked_8967) = F(l_locked_8967) == F(g::time);
				}
				QCPP_COUNT(2, 634854);
				F(l_locked_8966) = F(l_locked_8966) && F(l_locked_8967);
				if (I(l_locked_8966))
				{
					// w = e2;
					QCPP_COUNT(1, 634856);
					I(l_w_77561) = I(l_e2);
				}
				// }
				QCPP_COUNT(4, 634857);
				I(g::parm0) = I(l_e2);
				I(g::parm1) = I(g::classname);
				F(g::parm2) = 7.66580325e-41f;
				QCPP_BUILTIN(634860, 3, 17); // find
				QCPP_COUNT(2, 634861);
				I(l_e2) = I(l_return);
			}
			// float ok = (w != world && w.model == WeaponIdToModel(wid, 0) && w.weaponinst.wi_clip == WeaponIdToBaseClipSize(wid) &&
			QCPP_COUNT(2, 634863);
			F(l_locked_8966) = I(l_w_77561) != I(g::world);
			if (I(l_locked_8966))
			{
				QCPP_COUNT(4, 634865);
				I(l_locked_8967) = QCPP_LOAD(I(l_w_77561), fld::model);
				I(g::parm0) = I(l_wid);
				F(g::parm1) = 0.0f;
				QCPP_CALL(634868, 2, qct::WeaponIdToModel);
				QCPP_COUNT(1, 634869);
				F(l_locked_8967) = QCPP_SEQ(I(l_locked_8967), I(l_return));
			}
			QCPP_COUNT(2, 634870);
			F(l_locked_8966) = F(l_locked_8966) && F(l_locked_8967);
			if (I(l_locked_8966))
			{
				QCPP_COUNT(4, 634872);
				I(l_locked_8967) = QCPP_LOAD(I(l_w_77561), fld::weaponinst);
				I(l_locked_8967) = QCPP_LOAD(I(l_locked_8967), fld::wi_clip);
				I(g::parm0) = I(l_wid);
				QCPP_CALL(634875, 1, qct::WeaponIdToBaseClipSize);
				QCPP_COUNT(1, 634876);
				F(l_locked_8967) = F(l_locked_8967) == F(l_return);
			}
			QCPP_COUNT(2, 634877);
			F(l_locked_8966) = F(l_locked_8966) && F(l_locked_8967);
			if (I(l_locked_8966))
			{
				// w.modelindex > 0);
				QCPP_COUNT(2, 634879);
				I(l_locked_8967) = QCPP_LOAD(I(l_w_77561), fld::modelindex);
				F(l_locked_8967) = F(l_locked_8967) > 0.0f;
			}
			QCPP_COUNT(3, 634881);
			F(l_ok) = F(l_locked_8966) && F(l_locked_8967);
			// bprint(sprintf("adgun drop: %s (%g): %s, %g rounds: %s\n", VR_IsADGun(wid) ? VR_ADGun_Name(wid) :
			I(g::parm0) = I(l_wid);
			QCPP_CALL(634883, 1, qct::VR_IsADGun);
			QCPP_COUNT(2, 634884);
			F(l_locked_8966) = F(l_return) != 0.0f;
			if (I(l_locked_8966))
			{
				QCPP_COUNT(2, 634886);
				I(g::parm0) = I(l_wid);
				QCPP_CALL(634887, 1, qct::VR_ADGun_Name);
				QCPP_COUNT(3, 634888);
				I(l_locked_8966) = I(g::return_);
				I(l_ternary_77564) = I(l_locked_8966);
				// WeaponIdToWeaponName(wid), wid, w != world ? w.model : "none",
			}
			else
			{
				QCPP_COUNT(2, 634891);
				I(g::parm0) = I(l_wid);
				QCPP_CALL(634892, 1, qct::WeaponIdToWeaponName);
				QCPP_COUNT(1, 634893);
				I(l_ternary_77564) = I(l_return);
			}
			QCPP_COUNT(2, 634894);
			F(l_locked_8966) = I(l_w_77561) != I(g::world);
			if (I(l_locked_8966))
			{
				QCPP_COUNT(2, 634896);
				I(l_ternary_77565) = QCPP_LOAD(I(l_w_77561), fld::model);
			}
			else
			{
				QCPP_COUNT(1, 634898);
				I(l_ternary_77565) = I(53491); // "none"
				// w != world ? w.weaponinst.wi_clip : 0, ok ? "PASS" : "FAIL"));
			}
			QCPP_COUNT(2, 634899);
			F(l_locked_8966) = I(l_w_77561) != I(g::world);
			if (I(l_locked_8966))
			{
				QCPP_COUNT(3, 634901);
				I(l_locked_8966) = QCPP_LOAD(I(l_w_77561), fld::weaponinst);
				I(l_ternary_77566) = QCPP_LOAD(I(l_locked_8966), fld::wi_clip);
			}
			else
			{
				QCPP_COUNT(1, 634904);
				F(l_ternary_77566) = 0.0f;
			}
			QCPP_COUNT(2, 634905);
			F(l_locked_8966) = F(l_ok) != 0.0f;
			if (I(l_locked_8966))
			{
				QCPP_COUNT(2, 634907);
				F(l_ternary_77567) = 7.17170541e-41f;
			}
			else
			{
				QCPP_COUNT(1, 634909);
				I(l_ternary_77567) = I(53500); // "FAIL"
			}
			QCPP_COUNT(7, 634910);
			F(g::parm0) = 5.9378481e-40f;
			I(g::parm1) = I(l_ternary_77564);
			I(g::parm2) = I(l_wid);
			I(g::parm3) = I(l_ternary_77565);
			I(g::parm4) = I(l_ternary_77566);
			I(g::parm5) = I(l_ternary_77567);
			QCPP_BUILTIN(634916, 6, 65); // sprintf
			QCPP_COUNT(2, 634917);
			I(g::parm0) = I(l_return);
			QCPP_BUILTIN(634918, 1, 21); // bprint
			// VR_Test_Count(ok);
			QCPP_COUNT(2, 634919);
			I(g::parm0) = I(l_ok);
			QCPP_CALL(634920, 1, qct::VR_Test_Count);
			// }
			QCPP_COUNT(2, 634921);
			F(l_ci) = F(l_ci) + 1.0f;
		}
		// remove(s);
		QCPP_COUNT(2, 634923);
		I(g::parm0) = I(l_s);
		QCPP_BUILTIN(634924, 1, 14); // remove
		// entity old = spawn();
		QCPP_COUNT(1, 634925);
		QCPP_BUILTIN(634925, 0, 13); // spawn
		QCPP_COUNT(11, 634926);
		I(l_old) = I(l_return);
		// old.classname = "thrown_weapon";
		I(l_locked_8966) = QCPP_ADDRESS(I(l_old), fld::classname, 634927);
		QCPP_STOREP(I(l_locked_8966), I(53755)); // "thrown_weapon"
		// old.weapon = WID_ADELIMINATOR;
		I(l_locked_8966) = QCPP_ADDRESS(I(l_old), fld::weapon, 634929);
		QCPP_STOREP(I(l_locked_8966), I(695));
		// setorigin(old, p.origin + v_forward * 64);
		QCPP_LOADV(l_locked_8923, I(l_p), fld::origin);
		QCPP_MULVF(86783, g::v_forward, 623);
		QCPP_VADD(l_locked_8923, l_locked_8923, 86783);
		I(g::parm0) = I(l_old);
		QCPP_VSTORE(g::parm1, l_locked_8923);
		QCPP_BUILTIN(634936, 2, 3); // setorigin
		// precache_model("progs/v_gruntgun.mdl#adv4"); // (the old name: the engine makes the centurion's)
		QCPP_COUNT(2, 634937);
		F(g::parm0) = 5.93840862e-40f;
		QCPP_BUILTIN(634938, 1, 19); // precache_model
		// setmodel(old, "progs/v_gruntgun.mdl#adv4");
		QCPP_COUNT(3, 634939);
		I(g::parm0) = I(l_old);
		F(g::parm1) = 5.93840862e-40f;
		QCPP_BUILTIN(634941, 2, 4); // setmodel
		// setsize(old, '-4 -4 -4', '4 4 4');
		QCPP_COUNT(4, 634942);
		I(g::parm0) = I(l_old);
		QCPP_VSTORE(g::parm1, 56364); // '-4 -4 -4'
		QCPP_VSTORE(g::parm2, 56367); // '4 4 4'
		QCPP_BUILTIN(634945, 3, 5); // setsize
		// float changed = VR_ADGun_LegacyWorld();
		QCPP_COUNT(1, 634946);
		QCPP_CALL(634946, 0, qct::VR_ADGun_LegacyWorld);
		QCPP_COUNT(4, 634947);
		I(l_changed) = I(l_return);
		// float okOld = old.weapon == WID_ADCENTURION && old.model == WeaponIdToModel(WID_ADCENTURION, 0) && old.size == '8 8 8' &&
		I(l_locked_8966) = QCPP_LOAD(I(l_old), fld::weapon);
		F(l_locked_8966) = F(l_locked_8966) == 25.0f;
		if (I(l_locked_8966))
		{
			QCPP_COUNT(4, 634951);
			I(l_locked_8967) = QCPP_LOAD(I(l_old), fld::model);
			F(g::parm0) = 25.0f;
			F(g::parm1) = 0.0f;
			QCPP_CALL(634954, 2, qct::WeaponIdToModel);
			QCPP_COUNT(1, 634955);
			F(l_locked_8967) = QCPP_SEQ(I(l_locked_8967), I(l_return));
		}
		QCPP_COUNT(2, 634956);
		F(l_locked_8966) = F(l_locked_8966) && F(l_locked_8967);
		if (I(l_locked_8966))
		{
			QCPP_COUNT(2, 634958);
			QCPP_LOADV(l_locked_8923, I(l_old), fld::size);
			F(l_locked_8967) = QCPP_VEQ(l_locked_8923, 53614); // '8 8 8'
		}
		QCPP_COUNT(2, 634960);
		F(l_locked_8966) = F(l_locked_8966) && F(l_locked_8967);
		if (I(l_locked_8966))
		{
			// VR_ADGun_ForClass(ad_CT_MONELIMATOR) == WID_ADCENTURION;
			QCPP_COUNT(2, 634962);
			I(g::parm0) = I(g::ad_CT_MONELIMATOR);
			QCPP_CALL(634963, 1, qct::VR_ADGun_ForClass);
			QCPP_COUNT(1, 634964);
			F(l_locked_8967) = F(l_return) == 25.0f;
		}
		QCPP_COUNT(3, 634965);
		F(l_okOld) = F(l_locked_8966) && F(l_locked_8967);
		// changed, okOld ? "PASS" : "FAIL"));
		F(l_locked_8966) = F(l_okOld) != 0.0f;
		if (I(l_locked_8966))
		{
			QCPP_COUNT(2, 634968);
			F(l_ternary_77571) = 7.17170541e-41f;
		}
		else
		{
			QCPP_COUNT(1, 634970);
			I(l_ternary_77571) = I(53500); // "FAIL"
		}
		QCPP_COUNT(6, 634971);
		I(g::parm1) = QCPP_LOAD(I(l_old), fld::weapon);
		I(g::parm2) = QCPP_LOAD(I(l_old), fld::model);
		F(g::parm0) = 5.93877296e-40f;
		I(g::parm3) = I(l_changed);
		I(g::parm4) = I(l_ternary_77571);
		QCPP_BUILTIN(634976, 5, 65); // sprintf
		QCPP_COUNT(2, 634977);
		I(g::parm0) = I(l_return);
		QCPP_BUILTIN(634978, 1, 21); // bprint
		// VR_Test_Count(okOld);
		QCPP_COUNT(2, 634979);
		I(g::parm0) = I(l_okOld);
		QCPP_CALL(634980, 1, qct::VR_Test_Count);
		// remove(old);
		QCPP_COUNT(2, 634981);
		I(g::parm0) = I(l_old);
		QCPP_BUILTIN(634982, 1, 14); // remove
		// VR_Test_Verdict();
		QCPP_COUNT(1, 634983);
		QCPP_CALL(634983, 0, qct::VR_Test_Verdict);
		// return;
		QCPP_COUNT(1, 634984);
		QCPP_RETURN(0, 634984); return;
	}
	// if((request >= 73 && request <= 80) || request == 184)
	QCPP_COUNT(6, 634985);
	F(l_locked_8966) = F(l_request) >= 73.0f;
	F(l_locked_8967) = F(l_request) <= 80.0f;
	F(l_locked_8966) = F(l_locked_8966) && F(l_locked_8967);
	F(l_locked_8967) = F(l_request) == 184.0f;
	F(l_locked_8966) = F(l_locked_8966) || F(l_locked_8967);
	if (I(l_locked_8966))
	{
		// if(request == 184)
		QCPP_COUNT(2, 634991);
		F(l_locked_8966) = F(l_request) == 184.0f;
		if (I(l_locked_8966))
		{
			// request = 73 + WID_ADCROSSBOW - WID_ADROCKET;
			QCPP_COUNT(1, 634993);
			F(l_request) = 81.0f;
		}
		// float gw = WID_ADROCKET + request - 73;
		QCPP_COUNT(7, 634994);
		F(l_locked_8966) = 20.0f + F(l_request);
		F(l_gw) = F(l_locked_8966) - 73.0f;
		// vr_grip_sticky_test = TRUE; // (not the player's vr_weapon_grip_mode cvar: this map only)
		I(g::vr_grip_sticky_test) = I(g::cVR_MainHand);
		// entity was = self;
		I(l_was) = I(g::self);
		// self = p;
		I(g::self) = I(l_p);
		// VR_ADGun_Ensure(gw);
		I(g::parm0) = I(l_gw);
		QCPP_CALL(635000, 1, qct::VR_ADGun_Ensure);
		// VR_WeaponUtil_EntAddWeapon(self, gw);
		QCPP_COUNT(3, 635001);
		I(g::parm0) = I(g::self);
		I(g::parm1) = I(l_gw);
		QCPP_CALL(635003, 2, qct::VR_WeaponUtil_EntAddWeapon);
		// VRGiveEntWeapon(self, cVR_MainHand, gw, 0, WeaponIdToBaseClipSize(gw));
		QCPP_COUNT(2, 635004);
		I(g::parm0) = I(l_gw);
		QCPP_CALL(635005, 1, qct::WeaponIdToBaseClipSize);
		QCPP_COUNT(6, 635006);
		I(g::parm0) = I(g::self);
		I(g::parm1) = I(g::cVR_MainHand);
		I(g::parm2) = I(l_gw);
		F(g::parm3) = 0.0f;
		I(g::parm4) = I(l_return);
		QCPP_CALL(635011, 5, qct::VRGiveEntWeapon);
		// W_SetCurrentAmmoFor(cVR_MainHand);
		QCPP_COUNT(2, 635012);
		I(g::parm0) = I(g::cVR_MainHand);
		QCPP_CALL(635013, 1, qct::W_SetCurrentAmmoFor);
		// self = was;
		QCPP_COUNT(3, 635014);
		I(g::self) = I(l_was);
		// bprint(sprintf("adgun: %s in your main hand\n", VR_ADGun_Name(gw)));
		I(g::parm0) = I(l_gw);
		QCPP_CALL(635016, 1, qct::VR_ADGun_Name);
		QCPP_COUNT(3, 635017);
		F(g::parm0) = 5.93985196e-40f;
		I(g::parm1) = I(l_return);
		QCPP_BUILTIN(635019, 2, 65); // sprintf
		QCPP_COUNT(2, 635020);
		I(g::parm0) = I(l_return);
		QCPP_BUILTIN(635021, 1, 21); // bprint
		// return;
		QCPP_COUNT(1, 635022);
		QCPP_RETURN(0, 635022); return;
	}
	// if(request == 87)
	QCPP_COUNT(2, 635023);
	F(l_locked_8966) = F(l_request) == 87.0f;
	if (I(l_locked_8966))
	{
		// cvar_set("vr_weapon_grip_mode", "1");
		QCPP_COUNT(3, 635025);
		F(g::parm0) = 6.8035843e-41f;
		F(g::parm1) = 1.01564711e-40f;
		QCPP_BUILTIN(635027, 2, 49); // cvar_set
		// entity was2 = self;
		QCPP_COUNT(4, 635028);
		I(l_was2) = I(g::self);
		// self = p;
		I(g::self) = I(l_p);
		// VR_ADGun_Ensure(WID_ADROCKET);
		F(g::parm0) = 20.0f;
		QCPP_CALL(635031, 1, qct::VR_ADGun_Ensure);
		// VR_WeaponUtil_EntAddWeapon(self, WID_ADROCKET);
		QCPP_COUNT(3, 635032);
		I(g::parm0) = I(g::self);
		F(g::parm1) = 20.0f;
		QCPP_CALL(635034, 2, qct::VR_WeaponUtil_EntAddWeapon);
		// VRGiveEntWeapon(self, cVR_MainHand, WID_ADROCKET, 0, WeaponIdToBaseClipSize(WID_ADROCKET));
		QCPP_COUNT(2, 635035);
		F(g::parm0) = 20.0f;
		QCPP_CALL(635036, 1, qct::WeaponIdToBaseClipSize);
		QCPP_COUNT(6, 635037);
		I(g::parm0) = I(g::self);
		I(g::parm1) = I(g::cVR_MainHand);
		F(g::parm2) = 20.0f;
		F(g::parm3) = 0.0f;
		I(g::parm4) = I(l_return);
		QCPP_CALL(635042, 5, qct::VRGiveEntWeapon);
		// W_SetCurrentAmmoFor(cVR_MainHand);
		QCPP_COUNT(2, 635043);
		I(g::parm0) = I(g::cVR_MainHand);
		QCPP_CALL(635044, 1, qct::W_SetCurrentAmmoFor);
		// self = was2;
		QCPP_COUNT(3, 635045);
		I(g::self) = I(l_was2);
		// VR_ADGun_Ensure(WID_ADPLASMA);
		F(g::parm0) = 22.0f;
		QCPP_CALL(635047, 1, qct::VR_ADGun_Ensure);
		// p.holsterweapon0 = WID_ADPLASMA;
		QCPP_COUNT(6, 635048);
		I(l_locked_8966) = QCPP_ADDRESS(I(l_p), fld::holsterweapon0, 635048);
		QCPP_STOREP(I(l_locked_8966), I(694));
		// p.holsterweaponflags0 = 0;
		I(l_locked_8966) = QCPP_ADDRESS(I(l_p), fld::holsterweaponflags0, 635050);
		QCPP_STOREP(I(l_locked_8966), I(616));
		// p.holsterweaponinst0 = WeaponInst_Carried(WID_ADPLASMA, WeaponIdToBaseClipSize(WID_ADPLASMA), 0);
		F(g::parm0) = 22.0f;
		QCPP_CALL(635053, 1, qct::WeaponIdToBaseClipSize);
		QCPP_COUNT(4, 635054);
		F(g::parm0) = 22.0f;
		I(g::parm1) = I(l_return);
		F(g::parm2) = 0.0f;
		QCPP_CALL(635057, 3, qct::WeaponInst_Carried);
		QCPP_COUNT(5, 635058);
		I(l_locked_8966) = QCPP_ADDRESS(I(l_p), fld::holsterweaponinst0, 635058);
		QCPP_STOREP(I(l_locked_8966), I(l_return));
		// p.holsterweaponmodel0 = WeaponIdToModel(WID_ADPLASMA, 0);
		F(g::parm0) = 22.0f;
		F(g::parm1) = 0.0f;
		QCPP_CALL(635062, 2, qct::WeaponIdToModel);
		QCPP_COUNT(4, 635063);
		I(l_locked_8966) = QCPP_ADDRESS(I(l_p), fld::holsterweaponmodel0, 635063);
		QCPP_STOREP(I(l_locked_8966), I(l_return));
		// bprint(sprintf("adgun carry: armed %s (%s), holster %s (%s)\n", VR_ADGun_Name(p.weapon), p.weaponmodel,
		I(g::parm0) = QCPP_LOAD(I(l_p), fld::weapon);
		QCPP_CALL(635066, 1, qct::VR_ADGun_Name);
		// VR_ADGun_Name(p.holsterweapon0), p.holsterweaponmodel0));
		QCPP_COUNT(3, 635067);
		I(g::parm0) = QCPP_LOAD(I(l_p), fld::holsterweapon0);
		I(l_locked_8966) = I(g::return_);
		QCPP_CALL(635069, 1, qct::VR_ADGun_Name);
		QCPP_COUNT(6, 635070);
		I(g::parm2) = QCPP_LOAD(I(l_p), fld::weaponmodel);
		I(g::parm4) = QCPP_LOAD(I(l_p), fld::holsterweaponmodel0);
		F(g::parm0) = 5.94025833e-40f;
		I(g::parm1) = I(l_locked_8966);
		I(g::parm3) = I(l_return);
		QCPP_BUILTIN(635075, 5, 65); // sprintf
		QCPP_COUNT(2, 635076);
		I(g::parm0) = I(l_return);
		QCPP_BUILTIN(635077, 1, 21); // bprint
		// return;
		QCPP_COUNT(1, 635078);
		QCPP_RETURN(0, 635078); return;
	}
	// if(request == 88)
	QCPP_COUNT(2, 635079);
	F(l_locked_8966) = F(l_request) == 88.0f;
	if (I(l_locked_8966))
	{
		// cvar_set("vr_weapon_grip_mode", "0");
		QCPP_COUNT(3, 635081);
		F(g::parm0) = 6.8035843e-41f;
		F(g::parm1) = 9.10143353e-42f;
		QCPP_BUILTIN(635083, 2, 49); // cvar_set
		// float okHand = p.weapon == WID_ADROCKET && p.weaponmodel == WeaponIdToModel(WID_ADROCKET, 0);
		QCPP_COUNT(3, 635084);
		I(l_locked_8966) = QCPP_LOAD(I(l_p), fld::weapon);
		F(l_locked_8966) = F(l_locked_8966) == 20.0f;
		if (I(l_locked_8966))
		{
			QCPP_COUNT(4, 635087);
			I(l_locked_8967) = QCPP_LOAD(I(l_p), fld::weaponmodel);
			F(g::parm0) = 20.0f;
			F(g::parm1) = 0.0f;
			QCPP_CALL(635090, 2, qct::WeaponIdToModel);
			QCPP_COUNT(1, 635091);
			F(l_locked_8967) = QCPP_SEQ(I(l_locked_8967), I(l_return));
		}
		QCPP_COUNT(4, 635092);
		F(l_okHand) = F(l_locked_8966) && F(l_locked_8967);
		// float okHolster = p.holsterweapon0 == WID_ADPLASMA && p.holsterweaponmodel0 == WeaponIdToModel(WID_ADPLASMA, 0);
		I(l_locked_8966) = QCPP_LOAD(I(l_p), fld::holsterweapon0);
		F(l_locked_8966) = F(l_locked_8966) == 22.0f;
		if (I(l_locked_8966))
		{
			QCPP_COUNT(4, 635096);
			I(l_locked_8967) = QCPP_LOAD(I(l_p), fld::holsterweaponmodel0);
			F(g::parm0) = 22.0f;
			F(g::parm1) = 0.0f;
			QCPP_CALL(635099, 2, qct::WeaponIdToModel);
			QCPP_COUNT(1, 635100);
			F(l_locked_8967) = QCPP_SEQ(I(l_locked_8967), I(l_return));
		}
		QCPP_COUNT(3, 635101);
		F(l_okHolster) = F(l_locked_8966) && F(l_locked_8967);
		// p.weaponmodel, p.holsterweapon0, p.holsterweaponmodel0, cvar_hget(cvarh_vr_adgun_drops),
		I(g::parm0) = I(g::cvarh_vr_adgun_drops);
		QCPP_BUILTIN(635103, 1, 241); // cvar_hget
		// (okHand && okHolster) ? "PASS" : "FAIL"));
		QCPP_COUNT(4, 635104);
		I(l_locked_8966) = I(g::return_);
		F(l_locked_8967) = F(l_okHand) != 0.0f;
		F(l_locked_8967) = F(l_okHand) && F(l_okHolster);
		if (I(l_locked_8967))
		{
			QCPP_COUNT(2, 635108);
			F(l_ternary_77577) = 7.17170541e-41f;
		}
		else
		{
			QCPP_COUNT(1, 635110);
			I(l_ternary_77577) = I(53500); // "FAIL"
		}
		QCPP_COUNT(9, 635111);
		I(g::parm2) = QCPP_LOAD(I(l_p), fld::weapon);
		I(g::parm3) = QCPP_LOAD(I(l_p), fld::weaponmodel);
		I(g::parm4) = QCPP_LOAD(I(l_p), fld::holsterweapon0);
		I(g::parm5) = QCPP_LOAD(I(l_p), fld::holsterweaponmodel0);
		F(g::parm0) = 5.94088892e-40f;
		I(g::parm1) = I(g::mapname);
		I(g::parm6) = I(l_locked_8966);
		I(g::parm7) = I(l_ternary_77577);
		QCPP_BUILTIN(635119, 8, 65); // sprintf
		QCPP_COUNT(2, 635120);
		I(g::parm0) = I(l_return);
		QCPP_BUILTIN(635121, 1, 21); // bprint
		// return;
		QCPP_COUNT(1, 635122);
		QCPP_RETURN(0, 635122); return;
	}
	// if(request == 89)
	QCPP_COUNT(2, 635123);
	F(l_locked_8966) = F(l_request) == 89.0f;
	if (I(l_locked_8966))
	{
		// entity g = spawn();
		QCPP_COUNT(1, 635125);
		QCPP_BUILTIN(635125, 0, 13); // spawn
		QCPP_COUNT(4, 635126);
		I(l_g) = I(l_return);
		// setmodel(g, sprintf("%s#gun0", "progs/soldier.mdl")); // (made: setmodel precaches it late)
		F(g::parm0) = 5.94175772e-40f;
		F(g::parm1) = 1.33281701e-40f;
		QCPP_BUILTIN(635129, 2, 65); // sprintf
		QCPP_COUNT(3, 635130);
		I(g::parm0) = I(l_g);
		I(g::parm1) = I(l_return);
		QCPP_BUILTIN(635132, 2, 4); // setmodel
		// (g.modelindex > 0 && vlen(g.size) > 0) ? "PASS" : "FAIL"));
		QCPP_COUNT(3, 635133);
		I(l_locked_8966) = QCPP_LOAD(I(l_g), fld::modelindex);
		F(l_locked_8966) = F(l_locked_8966) > 0.0f;
		if (I(l_locked_8966))
		{
			QCPP_COUNT(2, 635136);
			QCPP_LOADV(g::parm0, I(l_g), fld::size);
			QCPP_BUILTIN(635137, 1, 11); // vlen
			QCPP_COUNT(1, 635138);
			F(l_locked_8967) = F(l_return) > 0.0f;
		}
		QCPP_COUNT(2, 635139);
		F(l_locked_8966) = F(l_locked_8966) && F(l_locked_8967);
		if (I(l_locked_8966))
		{
			QCPP_COUNT(2, 635141);
			F(l_ternary_77579) = 7.17170541e-41f;
		}
		else
		{
			QCPP_COUNT(1, 635143);
			I(l_ternary_77579) = I(53500); // "FAIL"
		}
		QCPP_COUNT(6, 635144);
		I(g::parm1) = QCPP_LOAD(I(l_g), fld::model);
		I(g::parm2) = QCPP_LOAD(I(l_g), fld::modelindex);
		QCPP_LOADV(g::parm3, I(l_g), fld::size);
		F(g::parm0) = 5.94186983e-40f;
		I(g::parm4) = I(l_ternary_77579);
		QCPP_BUILTIN(635149, 5, 65); // sprintf
		QCPP_COUNT(2, 635150);
		I(g::parm0) = I(l_return);
		QCPP_BUILTIN(635151, 1, 21); // bprint
		// remove(g);
		QCPP_COUNT(2, 635152);
		I(g::parm0) = I(l_g);
		QCPP_BUILTIN(635153, 1, 14); // remove
		// return;
		QCPP_COUNT(1, 635154);
		QCPP_RETURN(0, 635154); return;
	}
	// if(request == 91 || request == 101)
	QCPP_COUNT(4, 635155);
	F(l_locked_8966) = F(l_request) == 91.0f;
	F(l_locked_8967) = F(l_request) == 101.0f;
	F(l_locked_8966) = F(l_locked_8966) || F(l_locked_8967);
	if (I(l_locked_8966))
	{
		// vr_adgun_t73_fly = (request == 101); // (101: the flames and puffs fly into it: a big monster's too)
		QCPP_COUNT(3, 635159);
		F(g::vr_adgun_t73_fly) = F(l_request) == 101.0f;
		// if(!cvar_hget(cvarh_vr_ad_mounted))
		I(g::parm0) = I(g::cvarh_vr_ad_mounted);
		QCPP_BUILTIN(635161, 1, 241); // cvar_hget
		QCPP_COUNT(2, 635162);
		I(l_locked_8966) = I(g::return_);
		if (!I(l_locked_8966))
		{
			// bprint("adgun fx: Arcane Dimensions' data is not loaded\n");
			QCPP_COUNT(2, 635164);
			F(g::parm0) = 5.94243035e-40f;
			QCPP_BUILTIN(635165, 1, 21); // bprint
			// return;
			QCPP_COUNT(1, 635166);
			QCPP_RETURN(0, 635166); return;
		}
		// AD_WeaponsOnDemand();
		QCPP_COUNT(1, 635167);
		QCPP_CALL(635167, 0, qct::AD_WeaponsOnDemand);
		// entity m73 = world;
		QCPP_COUNT(3, 635168);
		I(l_m73) = I(g::world);
		// float d73 = vr_adgun_t73_fly ? 3072 : 1024;
		F(l_locked_8966) = F(g::vr_adgun_t73_fly) != 0.0f;
		if (I(l_locked_8966))
		{
			QCPP_COUNT(2, 635171);
			F(l_ternary_77582) = 3072.0f;
		}
		else
		{
			QCPP_COUNT(1, 635173);
			F(l_ternary_77582) = 1024.0f;
		}
		QCPP_COUNT(5, 635174);
		I(l_d73) = I(l_ternary_77582);
		// for(entity e73 = findflags(world, flags, FL_MONSTER); e73; e73 = findflags(e73, flags, FL_MONSTER))
		I(g::parm0) = I(g::world);
		I(g::parm1) = I(g::flags);
		I(g::parm2) = I(g::FL_MONSTER_);
		QCPP_BUILTIN(635178, 3, 304); // findflags
		QCPP_COUNT(1, 635179);
		I(l_e73) = I(l_return);
		for (;;)
		{
			QCPP_COUNT(1, 635180);
			if (!I(l_e73)) break;
			// float w73 = (vr_adgun_t73_fly && (e73.solid == SOLID_NOT || !e73.takedamage)) ? 2048 : 0;
			QCPP_COUNT(2, 635181);
			F(l_locked_8966) = F(g::vr_adgun_t73_fly) != 0.0f;
			if (I(l_locked_8966))
			{
				QCPP_COUNT(3, 635183);
				I(l_locked_8966) = QCPP_LOAD(I(l_e73), fld::solid);
				F(l_locked_8966) = F(l_locked_8966) == F(g::cVR_OffHand);
				if (!I(l_locked_8966))
				{
					QCPP_COUNT(2, 635186);
					I(l_locked_8967) = QCPP_LOAD(I(l_e73), fld::takedamage);
					F(l_locked_8967) = !F(l_locked_8967);
				}
				QCPP_COUNT(1, 635188);
				F(l_locked_8966) = F(l_locked_8966) || F(l_locked_8967);
			}
			QCPP_COUNT(2, 635189);
			F(l_locked_8966) = F(g::vr_adgun_t73_fly) && F(l_locked_8966);
			if (I(l_locked_8966))
			{
				QCPP_COUNT(2, 635191);
				F(l_ternary_77585) = 2048.0f;
			}
			else
			{
				QCPP_COUNT(1, 635193);
				F(l_ternary_77585) = 0.0f;
			}
			QCPP_COUNT(4, 635194);
			I(l_w73) = I(l_ternary_77585);
			// if(e73.health > 0 && !VR_IsDummy(e73) && vlen(e73.origin - p.origin) + w73 < d73)
			I(l_locked_8966) = QCPP_LOAD(I(l_e73), fld::health);
			F(l_locked_8966) = F(l_locked_8966) > 0.0f;
			if (I(l_locked_8966))
			{
				QCPP_COUNT(2, 635198);
				I(g::parm0) = I(l_e73);
				QCPP_CALL(635199, 1, qct::VR_IsDummy);
				QCPP_COUNT(1, 635200);
				F(l_locked_8967) = !F(l_return);
			}
			QCPP_COUNT(2, 635201);
			F(l_locked_8966) = F(l_locked_8966) && F(l_locked_8967);
			if (I(l_locked_8966))
			{
				QCPP_COUNT(4, 635203);
				QCPP_LOADV(l_locked_8923, I(l_e73), fld::origin);
				QCPP_LOADV(86783, I(l_p), fld::origin);
				QCPP_VSUB(g::parm0, l_locked_8923, 86783);
				QCPP_BUILTIN(635206, 1, 11); // vlen
				QCPP_COUNT(2, 635207);
				F(l_locked_8967) = F(l_return) + F(l_w73);
				F(l_locked_8967) = F(l_locked_8967) < F(l_d73);
			}
			QCPP_COUNT(2, 635209);
			F(l_locked_8966) = F(l_locked_8966) && F(l_locked_8967);
			if (I(l_locked_8966))
			{
				// m73 = e73;
				QCPP_COUNT(5, 635211);
				I(l_m73) = I(l_e73);
				// d73 = vlen(e73.origin - p.origin) + w73;
				QCPP_LOADV(l_locked_8923, I(l_e73), fld::origin);
				QCPP_LOADV(86783, I(l_p), fld::origin);
				QCPP_VSUB(g::parm0, l_locked_8923, 86783);
				QCPP_BUILTIN(635215, 1, 11); // vlen
				QCPP_COUNT(1, 635216);
				F(l_d73) = F(l_return) + F(l_w73);
			}
			// }
			QCPP_COUNT(4, 635217);
			I(g::parm0) = I(l_e73);
			I(g::parm1) = I(g::flags);
			I(g::parm2) = I(g::FL_MONSTER_);
			QCPP_BUILTIN(635220, 3, 304); // findflags
			QCPP_COUNT(2, 635221);
			I(l_e73) = I(l_return);
		}
		// if(m73 == world)
		QCPP_COUNT(2, 635223);
		F(l_locked_8966) = I(l_m73) == I(g::world);
		if (I(l_locked_8966))
		{
			// bprint("adgun fx: no monster near (vr_test_spawn 0; impulse 241)\n");
			QCPP_COUNT(2, 635225);
			F(g::parm0) = 5.94311698e-40f;
			QCPP_BUILTIN(635226, 1, 21); // bprint
			// return;
			QCPP_COUNT(1, 635227);
			QCPP_RETURN(0, 635227); return;
		}
		// entity t73 = spawn();
		QCPP_COUNT(1, 635228);
		QCPP_BUILTIN(635228, 0, 13); // spawn
		QCPP_COUNT(10, 635229);
		I(l_t73) = I(l_return);
		// t73.classname = "vr_adgun_test";
		I(l_locked_8966) = QCPP_ADDRESS(I(l_t73), fld::classname, 635230);
		QCPP_STOREP(I(l_locked_8966), I(70779)); // "vr_adgun_test"
		// t73.owner = p;
		I(l_locked_8966) = QCPP_ADDRESS(I(l_t73), fld::owner, 635232);
		QCPP_STOREP(I(l_locked_8966), I(l_p));
		// vr_adgun_t73_mon = m73;
		I(g::vr_adgun_t73_mon) = I(l_m73);
		// vr_adgun_t73_phase = 0;
		F(g::vr_adgun_t73_phase) = 0.0f;
		// vr_adgun_test_step = 0;
		F(g::vr_adgun_test_step) = 0.0f;
		// VR_Test_BeginFlags(vr_adgun_t73_fly ? "adgun fly" : "adgun fx", VR_TEST_LOUD);
		F(l_locked_8966) = F(g::vr_adgun_t73_fly) != 0.0f;
		if (I(l_locked_8966))
		{
			QCPP_COUNT(2, 635239);
			F(l_ternary_77587) = 5.94392974e-40f;
		}
		else
		{
			QCPP_COUNT(1, 635241);
			I(l_ternary_77587) = I(70797); // "adgun fx"
		}
		QCPP_COUNT(3, 635242);
		I(g::parm0) = I(l_ternary_77587);
		I(g::parm1) = I(g::cVR_MainHand);
		QCPP_CALL(635244, 2, qct::VR_Test_BeginFlags);
		// vr_adgun_test_grip = cvar_hget(cvarh_vr_weapon_grip_mode);
		QCPP_COUNT(2, 635245);
		I(g::parm0) = I(g::cvarh_vr_weapon_grip_mode);
		QCPP_BUILTIN(635246, 1, 241); // cvar_hget
		QCPP_COUNT(4, 635247);
		I(g::vr_adgun_test_grip) = I(l_return);
		// cvar_set("vr_weapon_grip_mode", "1");
		F(g::parm0) = 6.8035843e-41f;
		F(g::parm1) = 1.01564711e-40f;
		QCPP_BUILTIN(635250, 2, 49); // cvar_set
		// t73.think = VR_ADGun_FxTestThink;
		QCPP_COUNT(7, 635251);
		I(l_locked_8966) = QCPP_ADDRESS(I(l_t73), fld::think, 635251);
		QCPP_STOREP(I(l_locked_8966), I(g::VR_ADGun_FxTestThink));
		// t73.nextthink = time + 0.1;
		F(l_locked_8966) = F(g::time) + 0.100000001f;
		I(l_locked_8967) = QCPP_ADDRESS(I(l_t73), fld::nextthink, 635254);
		QCPP_STOREP(I(l_locked_8967), I(l_locked_8966));
		// if(vr_adgun_t73_fly && (m73.solid == SOLID_NOT || !m73.takedamage) && m73.use)
		F(l_locked_8966) = F(g::vr_adgun_t73_fly) != 0.0f;
		if (I(l_locked_8966))
		{
			QCPP_COUNT(3, 635258);
			I(l_locked_8966) = QCPP_LOAD(I(l_m73), fld::solid);
			F(l_locked_8966) = F(l_locked_8966) == F(g::cVR_OffHand);
			if (!I(l_locked_8966))
			{
				QCPP_COUNT(2, 635261);
				I(l_locked_8967) = QCPP_LOAD(I(l_m73), fld::takedamage);
				F(l_locked_8967) = !F(l_locked_8967);
			}
			QCPP_COUNT(1, 635263);
			F(l_locked_8966) = F(l_locked_8966) || F(l_locked_8967);
		}
		QCPP_COUNT(4, 635264);
		F(l_locked_8966) = F(g::vr_adgun_t73_fly) && F(l_locked_8966);
		I(l_locked_8967) = QCPP_LOAD(I(l_m73), fld::use);
		F(l_locked_8966) = F(l_locked_8966) && F(l_locked_8967);
		if (I(l_locked_8966))
		{
			// entity os101 = self;
			QCPP_COUNT(5, 635268);
			I(l_os101) = I(g::self);
			// activator = p;
			I(g::activator) = I(l_p);
			// self = m73;
			I(g::self) = I(l_m73);
			// m73.use();
			I(l_locked_8966) = QCPP_LOAD(I(l_m73), fld::use);
			QCPP_CALLD(635272, 0, I(l_locked_8966));
			// self = os101;
			QCPP_COUNT(8, 635273);
			I(g::self) = I(l_os101);
			// t73.nextthink = time + 3;
			F(l_locked_8966) = F(g::time) + 3.0f;
			I(l_locked_8967) = QCPP_ADDRESS(I(l_t73), fld::nextthink, 635275);
			QCPP_STOREP(I(l_locked_8967), I(l_locked_8966));
			// bprint(sprintf("adgun fly: %s woken by its trigger (%s)\n", m73.classname, m73.targetname));
			I(g::parm1) = QCPP_LOAD(I(l_m73), fld::classname);
			I(g::parm2) = QCPP_LOAD(I(l_m73), fld::targetname);
			F(g::parm0) = 5.94419598e-40f;
			QCPP_BUILTIN(635280, 3, 65); // sprintf
			QCPP_COUNT(2, 635281);
			I(g::parm0) = I(l_return);
			QCPP_BUILTIN(635282, 1, 21); // bprint
		}
		// bprint(sprintf("adgun fx: the flamethrower and the poison sprayer at %s\n", m73.classname));
		QCPP_COUNT(3, 635283);
		I(g::parm1) = QCPP_LOAD(I(l_m73), fld::classname);
		F(g::parm0) = 5.94477051e-40f;
		QCPP_BUILTIN(635285, 2, 65); // sprintf
		QCPP_COUNT(2, 635286);
		I(g::parm0) = I(l_return);
		QCPP_BUILTIN(635287, 1, 21); // bprint
		// return;
		QCPP_COUNT(1, 635288);
		QCPP_RETURN(0, 635288); return;
	}
	// if(request == 72)
	QCPP_COUNT(2, 635289);
	F(l_locked_8966) = F(l_request) == 72.0f;
	if (I(l_locked_8966))
	{
		// for(float w2 = WID_ADROCKET; w2 <= WID_ADFUMIGATOR; w2++)
		QCPP_COUNT(1, 635291);
		F(l_w2) = 20.0f;
		for (;;)
		{
			QCPP_COUNT(2, 635292);
			F(l_locked_8966) = F(l_w2) <= 27.0f;
			if (!I(l_locked_8966)) break;
			// float st = (w2 == WID_ADPYRO || w2 == WID_ADFUMIGATOR);
			QCPP_COUNT(7, 635294);
			F(l_locked_8966) = F(l_w2) == 26.0f;
			F(l_locked_8967) = F(l_w2) == 27.0f;
			F(l_st) = F(l_locked_8966) || F(l_locked_8967);
			// if(w2 == WID_ADROCKET || w2 == WID_ADGRENADE)
			F(l_locked_8966) = F(l_w2) == 20.0f;
			F(l_locked_8967) = F(l_w2) == 21.0f;
			F(l_locked_8966) = F(l_locked_8966) || F(l_locked_8967);
			if (I(l_locked_8966))
			{
				// bprint(sprintf("%s (%s): Quake VR's %s, ", VR_ADGun_Name(w2), WeaponIdToModel(w2, 0),
				QCPP_COUNT(2, 635301);
				I(g::parm0) = I(l_w2);
				QCPP_CALL(635302, 1, qct::VR_ADGun_Name);
				QCPP_COUNT(4, 635303);
				I(g::parm0) = I(l_w2);
				F(g::parm1) = 0.0f;
				I(l_locked_8966) = I(g::return_);
				QCPP_CALL(635306, 2, qct::WeaponIdToModel);
				// w2 == WID_ADROCKET ? "rocket" : "grenade"));
				QCPP_COUNT(3, 635307);
				F(l_locked_8967) = F(l_w2) == 20.0f;
				I(l_locked_8968) = I(g::return_);
				if (I(l_locked_8967))
				{
					QCPP_COUNT(2, 635310);
					F(l_ternary_77591) = 2.47104971e-41f;
				}
				else
				{
					QCPP_COUNT(1, 635312);
					I(l_ternary_77591) = I(53552); // "grenade"
				}
				QCPP_COUNT(5, 635313);
				F(g::parm0) = 5.94556925e-40f;
				I(g::parm1) = I(l_locked_8966);
				I(g::parm2) = I(l_locked_8968);
				I(g::parm3) = I(l_ternary_77591);
				QCPP_BUILTIN(635317, 4, 65); // sprintf
				QCPP_COUNT(2, 635318);
				I(g::parm0) = I(l_return);
				QCPP_BUILTIN(635319, 1, 21); // bprint
				// else
				QCPP_COUNT(1, 635320);
				// bprint(sprintf("%s (%s): damage %g, splash %g, speed %g, ", VR_ADGun_Name(w2), WeaponIdToModel(w2, 0),
			}
			else
			{
				QCPP_COUNT(2, 635321);
				I(g::parm0) = I(l_w2);
				QCPP_CALL(635322, 1, qct::VR_ADGun_Name);
				QCPP_COUNT(4, 635323);
				I(g::parm0) = I(l_w2);
				F(g::parm1) = 0.0f;
				I(l_locked_8966) = I(g::return_);
				QCPP_CALL(635326, 2, qct::WeaponIdToModel);
				// VR_ADGun_Value(w2, "damage"), VR_ADGun_Value(w2, "splash"), VR_ADGun_Value(w2, "speed")));
				QCPP_COUNT(4, 635327);
				I(g::parm0) = I(l_w2);
				F(g::parm1) = 4.08349583e-40f;
				I(l_locked_8967) = I(g::return_);
				QCPP_CALL(635330, 2, qct::VR_ADGun_Value);
				QCPP_COUNT(4, 635331);
				I(g::parm0) = I(l_w2);
				F(g::parm1) = 2.42172401e-41f;
				I(l_locked_8968) = I(g::return_);
				QCPP_CALL(635334, 2, qct::VR_ADGun_Value);
				QCPP_COUNT(4, 635335);
				I(g::parm0) = I(l_w2);
				F(g::parm1) = 5.41587843e-40f;
				I(l_locked_8969) = I(g::return_);
				QCPP_CALL(635338, 2, qct::VR_ADGun_Value);
				QCPP_COUNT(7, 635339);
				F(g::parm0) = 5.94591958e-40f;
				I(g::parm1) = I(l_locked_8966);
				I(g::parm2) = I(l_locked_8967);
				I(g::parm3) = I(l_locked_8968);
				I(g::parm4) = I(l_locked_8969);
				I(g::parm5) = I(l_return);
				QCPP_BUILTIN(635345, 6, 65); // sprintf
				QCPP_COUNT(2, 635346);
				I(g::parm0) = I(l_return);
				QCPP_BUILTIN(635347, 1, 21); // bprint
				// bprint(sprintf("%s %g, %s %g\n", st ? "fuel" : "ammo", VR_ADGun_ClipSize(w2), st ? "rate" : "refire",
			}
			QCPP_COUNT(2, 635348);
			F(l_locked_8966) = F(l_st) != 0.0f;
			if (I(l_locked_8966))
			{
				QCPP_COUNT(2, 635350);
				F(l_ternary_77592) = 7.32949162e-41f;
			}
			else
			{
				QCPP_COUNT(1, 635352);
				I(l_ternary_77592) = I(53577); // "ammo"
			}
			QCPP_COUNT(2, 635353);
			I(g::parm0) = I(l_w2);
			QCPP_CALL(635354, 1, qct::VR_ADGun_ClipSize);
			QCPP_COUNT(3, 635355);
			F(l_locked_8966) = F(l_st) != 0.0f;
			I(l_locked_8967) = I(g::return_);
			if (I(l_locked_8966))
			{
				QCPP_COUNT(2, 635358);
				F(l_ternary_77593) = 3.36705396e-40f;
			}
			else
			{
				QCPP_COUNT(1, 635360);
				I(l_ternary_77593) = I(70654); // "refire"
				// VR_ADGun_Value(w2, st ? "rate" : "refire")));
			}
			QCPP_COUNT(2, 635361);
			F(l_locked_8966) = F(l_st) != 0.0f;
			if (I(l_locked_8966))
			{
				QCPP_COUNT(2, 635363);
				F(l_ternary_77594) = 3.36705396e-40f;
			}
			else
			{
				QCPP_COUNT(1, 635365);
				I(l_ternary_77594) = I(70654); // "refire"
			}
			QCPP_COUNT(3, 635366);
			I(g::parm0) = I(l_w2);
			I(g::parm1) = I(l_ternary_77594);
			QCPP_CALL(635368, 2, qct::VR_ADGun_Value);
			QCPP_COUNT(6, 635369);
			F(g::parm0) = 5.94650812e-40f;
			I(g::parm1) = I(l_ternary_77592);
			I(g::parm2) = I(l_locked_8967);
			I(g::parm3) = I(l_ternary_77593);
			I(g::parm4) = I(l_return);
			QCPP_BUILTIN(635374, 5, 65); // sprintf
			QCPP_COUNT(2, 635375);
			I(g::parm0) = I(l_return);
			QCPP_BUILTIN(635376, 1, 21); // bprint
			// }
			QCPP_COUNT(2, 635377);
			F(l_w2) = F(l_w2) + 1.0f;
		}
		// return;
		QCPP_COUNT(1, 635379);
		QCPP_RETURN(0, 635379); return;
	}
	// };
	QCPP_COUNT(1, 635380);
	QCPP_RETURN(0, 635380); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_wids_24994 ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_wids_24994 (F(OFS_PARM0));
}
void VR_ADGun_TestTargetPain ()
{
	float *const qg = qcvm->globals;
	qc::VR_ADGun_TestTargetPain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_ADGun_TestTargetDie ()
{
	float *const qg = qcvm->globals;
	qc::VR_ADGun_TestTargetDie ();
	QCPP_DONEG();
}
void VR_ADGun_TestPlace ()
{
	float *const qg = qcvm->globals;
	qc::VR_ADGun_TestPlace (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_ADGun_TestThink ()
{
	float *const qg = qcvm->globals;
	qc::VR_ADGun_TestThink ();
	QCPP_DONEG();
}
void VR_ADGun_FxTestPlace ()
{
	float *const qg = qcvm->globals;
	qc::VR_ADGun_FxTestPlace (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_ADGun_FxTestThink ()
{
	float *const qg = qcvm->globals;
	qc::VR_ADGun_FxTestThink ();
	QCPP_DONEG();
}
void VR_ADGun_ShotsTestThink ()
{
	float *const qg = qcvm->globals;
	qc::VR_ADGun_ShotsTestThink ();
	QCPP_DONEG();
}
void VR_ADXbow_Target ()
{
	float *const qg = qcvm->globals;
	qc::VR_ADXbow_Target (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_ADXbow_Report ()
{
	float *const qg = qcvm->globals;
	qc::VR_ADXbow_Report (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_ADXbow_Hold ()
{
	float *const qg = qcvm->globals;
	qc::VR_ADXbow_Hold (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_ADXbow_Think ()
{
	float *const qg = qcvm->globals;
	qc::VR_ADXbow_Think ();
	QCPP_DONEG();
}
void VR_ADFred_Report ()
{
	float *const qg = qcvm->globals;
	qc::VR_ADFred_Report (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_ADFred_Think ()
{
	float *const qg = qcvm->globals;
	qc::VR_ADFred_Think ();
	QCPP_DONEG();
}
void AD_FuelTank_Nearest ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::AD_FuelTank_Nearest (I(OFS_PARM0));
}
void AD_FuelTankTest ()
{
	float *const qg = qcvm->globals;
	qc::AD_FuelTankTest (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void AD_TankField_Nearest ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::AD_TankField_Nearest (I(OFS_PARM0));
}
void AD_TankField_PrintMon ()
{
	float *const qg = qcvm->globals;
	qc::AD_TankField_PrintMon (I(OFS_PARM0));
	QCPP_DONEG();
}
void AD_TankFieldTest ()
{
	float *const qg = qcvm->globals;
	qc::AD_TankFieldTest (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void AD_HoseCut_Print ()
{
	float *const qg = qcvm->globals;
	qc::AD_HoseCut_Print (I(OFS_PARM0));
	QCPP_DONEG();
}
void AD_HoseCutTest ()
{
	float *const qg = qcvm->globals;
	qc::AD_HoseCutTest (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void AD_GunTest ()
{
	float *const qg = qcvm->globals;
	qc::AD_GunTest (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
