// vr_ammomags_test.cpp -- the game code of QuakeC's vr_ammomags_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_reload.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_ammomags_test.h"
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
constexpr int ftos = 23;
constexpr int cvar_set = 49;
constexpr int remove = 14;
constexpr int find = 17;
constexpr int sprintf = 65;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AMT_Save = 3207;
constexpr int VR_AMT_Restore = 3208;
constexpr int VR_AMT_Give = 3209;
constexpr int VR_AMT_Drop = 3210;
constexpr int VR_AMT_Take = 3211;
constexpr int VR_AMT_Count = 3212;
constexpr int VR_AMT_Launcher = 3213;
constexpr int VR_AmmoMags_Test = 3214;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_ammomags_test.qc:26
void VR_AMT_Save ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AMT_Save, 2);
	const Ent self = game::self ();
	// vr_amt_mode = cvar_hget(cvarh_vr_reload_mode);
	F(OFS_PARM0) = G->cvarh_vr_reload_mode;
	QCPP_BUILTIN(216590, 1, 241); // cvar_hget
	G->vr_amt_mode = F(OFS_RETURN);
	// vr_amt_holster = cvar_hget(cvarh_vr_holster_mode);
	F(OFS_PARM0) = G->cvarh_vr_holster_mode;
	QCPP_BUILTIN(216593, 1, 241); // cvar_hget
	G->vr_amt_holster = F(OFS_RETURN);
	// vr_amt_front = cvar_hget(cvarh_vr_reload_front);
	F(OFS_PARM0) = G->cvarh_vr_reload_front;
	QCPP_BUILTIN(216596, 1, 241); // cvar_hget
	G->vr_amt_front = F(OFS_RETURN);
	// vr_amt_flat = self.vr_flatscreen;
	G->vr_amt_flat = self->vr_flatscreen;
	// cvar_set("vr_reload_mode", ftos(QVR_RELOADMODE_IMMERSIVE));
	F(OFS_PARM0) = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	QCPP_BUILTIN(216600, 1, 23); // ftos
	I(OFS_PARM0) = QSTR(52933, "vr_reload_mode");
	F(OFS_PARM1) = F(OFS_RETURN);
	QCPP_BUILTIN(216603, 2, 49); // cvar_set
	// cvar_set("vr_holster_mode", ftos(QVR_WEAPONMODE_IMMERSIVE));
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_BUILTIN(216605, 1, 23); // ftos
	I(OFS_PARM0) = QSTR(52449, "vr_holster_mode");
	F(OFS_PARM1) = F(OFS_RETURN);
	QCPP_BUILTIN(216608, 2, 49); // cvar_set
	// cvar_set("vr_reload_front", "1");
	I(OFS_PARM0) = QSTR(52909, "vr_reload_front");
	I(OFS_PARM1) = QSTR(54853, "1");
	QCPP_BUILTIN(216611, 2, 49); // cvar_set
	// cvar_set("vr_reload_mode_nail", "-1");
	I(OFS_PARM0) = QSTR(52937, "vr_reload_mode_nail");
	I(OFS_PARM1) = QSTR(54936, "-1");
	QCPP_BUILTIN(216614, 2, 49); // cvar_set
	// cvar_set("vr_reload_mode_gl", "-1");
	I(OFS_PARM0) = QSTR(52935, "vr_reload_mode_gl");
	I(OFS_PARM1) = QSTR(54936, "-1");
	QCPP_BUILTIN(216617, 2, 49); // cvar_set
	// cvar_set("vr_reload_mode_rl", "-1");
	I(OFS_PARM0) = QSTR(52941, "vr_reload_mode_rl");
	I(OFS_PARM1) = QSTR(54936, "-1");
	QCPP_BUILTIN(216620, 2, 49); // cvar_set
	// };
}

// vr_ammomags_test.qc:40
void VR_AMT_Restore ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AMT_Restore, 2);
	const Ent self = game::self ();
	// cvar_set("vr_reload_mode", ftos(vr_amt_mode));
	QBUILTIN(qb::ftos, G->vr_amt_mode);
	QBUILTIN(qb::cvar_set, QSTR(52933, "vr_reload_mode"), F(OFS_RETURN));
	// cvar_set("vr_holster_mode", ftos(vr_amt_holster));
	QBUILTIN(qb::ftos, G->vr_amt_holster);
	QBUILTIN(qb::cvar_set, QSTR(52449, "vr_holster_mode"), F(OFS_RETURN));
	// cvar_set("vr_reload_front", ftos(vr_amt_front));
	QBUILTIN(qb::ftos, G->vr_amt_front);
	QBUILTIN(qb::cvar_set, QSTR(52909, "vr_reload_front"), F(OFS_RETURN));
	// self.vr_flatscreen = vr_amt_flat;
	self.set (&qfields::vr_flatscreen, G->vr_amt_flat);
	// };
}

// vr_ammomags_test.qc:49
void VR_AMT_Give (float xHand, float xWid, float xFlags, float xClip)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AMT_Give, 3);
	// VR_WeaponUtil_EntAddWeapon(self, xWid);
	qc::VR_WeaponUtil_EntAddWeapon(G->self.ofs (), xWid);
	// VRGiveEntWeapon(self, xHand, xWid, xFlags, xClip);
	qc::VRGiveEntWeapon(G->self.ofs (), xHand, xWid, xFlags, xClip);
	// W_SetCurrentAmmoFor(xHand);
	qc::W_SetCurrentAmmoFor(xHand);
	// };
}

// vr_ammomags_test.qc:57
void VR_AMT_Drop (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AMT_Drop, 3);
	int r;
	// entity r = VR_Carry_Held(self, xHand);
	r = qc::VR_Carry_Held(G->self.ofs (), xHand);
	// if(r != world)
	if (r != G->world.ofs ())
	{
		// VR_Carry_Release(xHand, r);
		qc::VR_Carry_Release(xHand, r);
		// remove(r);
		QBUILTIN(qb::remove, r);
	}
	// };
}

// vr_ammomags_test.qc:68
int VR_AMT_Take (float xHand, float xLeft)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AMT_Take, 2);
	const Ent self = game::self ();
	float ternary;
	glm::vec3 at, v0, v1;
	// VR_AMT_Drop(xHand);
	qc::VR_AMT_Drop(xHand);
	// vector at = self.ammopouchpos + self.ammopouchy * (xLeft ? 0.5 : -0.5);
	v0 = self->ammopouchpos;
	v1 = self->ammopouchy;
	if (xLeft != 0.0f)
	{
		ternary = 0.5f;
	}
	else
	{
		ternary = -0.5f;
	}
	at = v0 + (v1 * ternary);
	// if(xHand == cVR_MainHand)
	if (xHand == G->TRUE_)
	{
		// self.handpos = at;
		self.set (&qfields::handpos, at);
		// else
		// self.offhandpos = at;
	}
	else
	{
		self.set (&qfields::offhandpos, at);
		// VR_Reload_Take(xHand);
	}
	qc::VR_Reload_Take(xHand);
	// return VR_Carry_Held(self, xHand);
	return qc::VR_Carry_Held(G->self.ofs (), xHand);
}

// vr_ammomags_test.qc:84
float VR_AMT_Count (int xClass)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AMT_Count, 5);
	float n;
	int e;
	// float n = 0;
	n = 0.0f;
	// entity e = find(world, classname, xClass);
	e = QBUILTINI(qb::find, G->world, fld::classname, xClass);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// n++;
		n = n + 1.0f;
		// e = find(e, classname, xClass);
		e = QBUILTINI(qb::find, e, fld::classname, xClass);
	}
	// }
	// return n;
	return n;
}

// vr_ammomags_test.qc:98
void VR_AMT_Launcher (float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AMT_Launcher, 2);
	const Ent self = game::self ();
	float t1 = F(77506); // (read before written on a path: the VM's slot)
	float t5 = F(82255); // (read before written on a path: the VM's slot)
	float k, ternary, t3;
	int name, m, p2, t0;
	// string name = WeaponIdToWeaponName(xWid);
	name = qc::WeaponIdToWeaponName(xWid);
	// VR_AMT_Give(cVR_MainHand, xWid, 0, 2);
	qc::VR_AMT_Give(G->TRUE_, xWid, 0.0f, 2.0f);
	// self.ammo_rockets = 10;
	self.set (&qfields::ammo_rockets, 10.0f);
	// self.ammo_multi_rockets = 5;
	self.set (&qfields::ammo_multi_rockets, 5.0f);
	// VR_Reload_PlayerFrame();
	qc::VR_Reload_PlayerFrame();
	// float k = xWid == WID_ROCKET_LAUNCHER ? 5 : 6;
	if (xWid == 10.0f)
	{
		ternary = 5.0f;
	}
	else
	{
		ternary = 6.0f;
	}
	k = ternary;
	// VR_Test_Check(self.vr_pouch_kind == k && self.vr_pouch_kind2 == k + 8 && self.vr_pouch_count2 == 5,
	t0 = QI(self->vr_pouch_kind == k);
	if (t0)
	{
		t1 = self->vr_pouch_kind2 == (k + 8.0f);
	}
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		t1 = self->vr_pouch_count2 == 5.0f;
	}
	t0 = QI(QF(t0) && t1);
	// self.vr_pouch_kind2, k, k + 8, self.vr_pouch_count2));
	t1 = k + 8.0f;
	QBUILTIN(qb::sprintf, QSTR(57435, "%s: the pouch in halves (kind %g/%g, want %g/%g; %g multi-ro..."), name, self->vr_pouch_kind, self->vr_pouch_kind2, k, t1, self->vr_pouch_count2);
	qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
	// entity m = VR_AMT_Take(cVR_OffHand, TRUE);
	m = qc::VR_AMT_Take(G->cVR_OffHand, G->TRUE_);
	// VR_Test_Check(m != world && m.vr_ammo_aid == AID_MULTI_ROCKETS && self.ammo_multi_rockets == 4,
	t0 = QI(m != G->world.ofs ());
	if (t0)
	{
		t1 = E(m)->vr_ammo_aid == G->QVR_HS_RIGHT_HIP_HOLSTER_;
	}
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		t1 = self->ammo_multi_rockets == 4.0f;
	}
	t0 = QI(QF(t0) && t1);
	// sprintf("%s: the left half gives a multi-round (ammo %g, %g left)", name, m.vr_ammo_aid, self.ammo_multi_rockets));
	QBUILTIN(qb::sprintf, QSTR(57436, "%s: the left half gives a multi-round (ammo %g, %g left)"), name, E(m)->vr_ammo_aid, self->ammo_multi_rockets);
	qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
	// VR_Test_Check(!VR_Reload_GunTakesAid(self, cVR_MainHand, AID_MULTI_ROCKETS) && vr_reload_mixed,
	t0 = QI(!qc::VR_Reload_GunTakesAid(G->self.ofs (), G->TRUE_, G->QVR_HS_RIGHT_HIP_HOLSTER_));
	t0 = QI(QF(t0) && G->vr_reload_mixed);
	// sprintf("%s: refused with 2 rockets in (no mixed loads)", name));
	QBUILTIN(qb::sprintf, QSTR(57437, "%s: refused with 2 rockets in (no mixed loads)"), name);
	qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
	// VRSetEntWeaponClip(self, cVR_MainHand, 0); // (fired empty)
	qc::VRSetEntWeaponClip(G->self.ofs (), G->TRUE_, 0.0f);
	// VR_Test_Check(VR_Reload_GunTakesAid(self, cVR_MainHand, AID_MULTI_ROCKETS), sprintf("%s: taken once empty", name));
	F(OFS_RETURN) = qc::VR_Reload_GunTakesAid(G->self.ofs (), G->TRUE_, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	t0 = QI(F(OFS_RETURN));
	QBUILTIN(qb::sprintf, QSTR(57438, "%s: taken once empty"), name);
	qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
	// if(m != world)
	if (m != G->world.ofs ())
	{
		// VR_Reload_LoadInto(cVR_MainHand, m, TRUE);
		qc::VR_Reload_LoadInto(G->TRUE_, m, G->TRUE_);
	}
	// VR_Test_Check(VRGetEntWeaponClip(self, cVR_MainHand) == 1 &&
	t0 = QI(qc::VRGetEntWeaponClip(G->self.ofs (), G->TRUE_) == 1.0f);
	if (t0)
	{
		// (VRGetEntWeaponFlags(self, cVR_MainHand) & QVR_WPNFLAG_USE_SECONDARY_AMMO) && self.currentammo == AID_MULTI_ROCKETS,
		t1 = self->weaponflags;
		t5 = (float)((int)(t1 + (self->weaponflags2 * 0.0f)) & (int)G->TRUE_);
	}
	t0 = QI(QF(t0) && t5);
	if (t0)
	{
		t5 = self->currentammo == G->QVR_HS_RIGHT_HIP_HOLSTER_;
	}
	t0 = QI(QF(t0) && t5);
	// sprintf("%s: loaded, it fires multi-rounds (clip %g, flags %g, ammo %g)", name, VRGetEntWeaponClip(self, cVR_MainHand),
	// VRGetEntWeaponFlags(self, cVR_MainHand), self.currentammo));
	t5 = qc::VRGetEntWeaponClip(G->self.ofs (), G->TRUE_);
	t3 = self->weaponflags;
	QBUILTIN(qb::sprintf, QSTR(57439, "%s: loaded, it fires multi-rounds (clip %g, flags %g, ammo %..."), name, t5, t3 + (self->weaponflags2 * 0.0f), self->currentammo);
	qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
	// entity p2 = VR_AMT_Take(cVR_OffHand, FALSE);
	p2 = qc::VR_AMT_Take(G->cVR_OffHand, G->cVR_OffHand);
	// VR_Test_Check(p2 != world && p2.vr_ammo_aid == AID_ROCKETS && !VR_Reload_GunTakesAid(self, cVR_MainHand, AID_ROCKETS) &&
	t0 = QI(p2 != G->world.ofs ());
	if (t0)
	{
		t5 = E(p2)->vr_ammo_aid == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	t0 = QI(QF(t0) && t5);
	if (t0)
	{
		t5 = !qc::VR_Reload_GunTakesAid(G->self.ofs (), G->TRUE_, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	// vr_reload_mixed, sprintf("%s: the right half's plain round refused with a multi-round in", name));
	t0 = QI((QF(t0) && t5) && G->vr_reload_mixed);
	QBUILTIN(qb::sprintf, QSTR(57440, "%s: the right half's plain round refused with a multi-round ..."), name);
	qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
	// VR_AMT_Drop(cVR_OffHand);
	qc::VR_AMT_Drop(G->cVR_OffHand);
	// };
}

// vr_ammomags_test.qc:130
void VR_AmmoMags_Test ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AmmoMags_Test, 3);
	const Ent self = game::self ();
	float t4 = F(77519); // (read before written on a path: the VM's slot)
	float step, f, flew, used, f0, size, f1, t1, t2, t5, t7, t8, t9, t10, t11, t12, t13, t15, t16, t17;
	int h, r, r2, t3;
	glm::vec3 pos0, y0;
	// VR_Test_BeginFlags("ammomags", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags(QSTR(57441, "ammomags"), G->TRUE_);
	// float step = cvar_hget(cvarh_vr_reload_test);
	step = qbi::cvar_hget(G->cvarh_vr_reload_test);
	// if(step == 51 || step == 52)
	t1 = step == 52.0f;
	if ((step == 51.0f) || t1)
	{
		// VR_AMT_Save(); // (53-55 run on 52's settings; 55 puts them back)
		qc::VR_AMT_Save();
		// VRGiveEntWeapon(self, cVR_OffHand, WID_FIST, 0, 0);
		qc::VRGiveEntWeapon(G->self.ofs (), G->cVR_OffHand, 0.0f, 0.0f, 0.0f);
	}
	// vector pos0 = self.ammopouchpos;
	pos0 = self->ammopouchpos;
	// vector y0 = self.ammopouchy;
	y0 = self->ammopouchy;
	// if(step == 51 && self.ammopouchz == '0 0 0')
	if (step == 51.0f && qveq(self->ammopouchz, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// self.ammopouchpos = self.origin + '8 0 -4'; // (no pouch from the client yet: one in front of the belly, its +y left)
		self.set (&qfields::ammopouchpos, self->origin + glm::vec3(8.0f, 0.0f, -4.0f));
		// self.ammopouchy = '0 3 0';
		self.set (&qfields::ammopouchy, glm::vec3(0.0f, 3.0f, 0.0f));
	}
	// if(step == 52)
	if (step == 52.0f)
	{
		// VRGiveEntWeapon(self, cVR_MainHand, WID_FIST, 0, 0);
		qc::VRGiveEntWeapon(G->self.ofs (), G->TRUE_, 0.0f, 0.0f, 0.0f);
		// VR_AMT_Give(cVR_OffHand, WID_NAILGUN, QVR_WPNFLAG_NOMAG, 0);
		qc::VR_AMT_Give(G->cVR_OffHand, 6.0f, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_, 0.0f);
		// self.ammo_nails = 50;
		self.set (&qfields::ammo_nails, 50.0f);
		// self.ammo_lava_nails = 30;
		self.set (&qfields::ammo_lava_nails, 30.0f);
		// VR_Test_Check(VR_Reload_AmmoByMag(self, cVR_OffHand), "ready: an empty nailgun in the off hand, its ammo by its magazine");
		qc::VR_Test_Check(qc::VR_Reload_AmmoByMag(G->self.ofs (), G->cVR_OffHand), QSTR(57448, "ready: an empty nailgun in the off hand, its ammo by its mag..."));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
		// return; // (the settings kept for the mock's moves; the script puts them back)
		return;
	}
	// if(step >= 53 && step <= 55)
	if ((step >= 53.0f) && (step <= 55.0f))
	{
		// float f = VRGetEntWeaponFlags(self, cVR_OffHand);
		t2 = self->weaponflags2;
		f = (self->weaponflags * 0.0f) + t2;
		// if(step == 53)
		if (step == 53.0f)
		{
			// vr_amt_spikes = VR_AMT_Count("lava_spike");
			G->vr_amt_spikes = qc::VR_AMT_Count(QSTR(55219, "lava_spike"));
			// vr_amt_clip = VRGetEntWeaponClip(self, cVR_OffHand);
			G->vr_amt_clip = qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand);
			// VR_Test_Check((f & QVR_WPNFLAG_USE_SECONDARY_AMMO) && !(f & QVR_WPNFLAG_NOMAG) && self.currentammo2 == AID_LAVA_NAILS &&
			t3 = QI((float)((int)f & (int)G->TRUE_));
			t4 = QF(t3) != 0.0f;
			if (QI(t4))
			{
				t4 = !(float)((int)f & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
			}
			t3 = QI(QF(t3) && t4);
			if (t3)
			{
				t4 = self->currentammo2 == G->AID_LAVA_NAILS_;
			}
			t3 = QI(QF(t3) && t4);
			if (t3)
			{
				// VRGetEntWeaponClip(self, cVR_OffHand) > 0 && self.ammo_lava_nails < 30 && self.ammo_nails == 50,
				t4 = qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand) > 0.0f;
			}
			t3 = QI(QF(t3) && t4);
			if (t3)
			{
				t4 = self->ammo_lava_nails < 30.0f;
			}
			t3 = QI(QF(t3) && t4);
			if (t3)
			{
				t4 = self->ammo_nails == 50.0f;
			}
			t3 = QI(QF(t3) && t4);
			// f, self.currentammo2, VRGetEntWeaponClip(self, cVR_OffHand), self.ammo_lava_nails, self.ammo_nails));
			F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand);
			QBUILTIN(qb::sprintf, QSTR(57449, "the left half's magazine seated: the gun fires lava nails (f..."), f, self->currentammo2, F(OFS_RETURN), self->ammo_lava_nails, self->ammo_nails);
			qc::VR_Test_Check(QF(t3), QI(F(OFS_RETURN)));
			// else if(step == 54)
		}
		else if (step == 54.0f)
		{
			// float flew = VR_AMT_Count("lava_spike") - vr_amt_spikes;
			F(OFS_RETURN) = qc::VR_AMT_Count(QSTR(55219, "lava_spike"));
			flew = F(OFS_RETURN) - G->vr_amt_spikes;
			// float used = vr_amt_clip - VRGetEntWeaponClip(self, cVR_OffHand);
			F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand);
			used = G->vr_amt_clip - F(OFS_RETURN);
			// VR_Test_Check(used > 0 && flew > 0 && self.ammo_nails == 50, sprintf("its trigger held: %g lava nails used, %g "
			t4 = flew > 0.0f;
			t3 = QI((used > 0.0f) && t4);
			if (t3)
			{
				t4 = self->ammo_nails == 50.0f;
			}
			t3 = QI(QF(t3) && t4);
			// "flying (lava_spike), nails still %g", used, flew, self.ammo_nails));
			QBUILTIN(qb::sprintf, QSTR(57450, "its trigger held: %g lava nails used, %g flying (lava_spike)..."), used, flew, self->ammo_nails);
			qc::VR_Test_Check(QF(t3), QI(F(OFS_RETURN)));
			// else
			// entity h = VR_Carry_Held(self, cVR_MainHand);
		}
		else
		{
			h = qc::VR_Carry_Held(G->self.ofs (), G->TRUE_);
			// VR_Test_Check(h != world && h.vr_ammo_aid == AID_NAILS && h.vr_ammo_wid == WID_NAILGUN && h.skin == 0,
			t3 = QI(h != G->world.ofs ());
			if (t3)
			{
				t4 = E(h)->vr_ammo_aid == G->VR_ATT_DAGGER_;
			}
			t3 = QI(QF(t3) && t4);
			if (t3)
			{
				t4 = E(h)->vr_ammo_wid == 6.0f;
			}
			t3 = QI(QF(t3) && t4);
			if (t3)
			{
				t4 = E(h)->skin == 0.0f;
			}
			t3 = QI(QF(t3) && t4);
			// sprintf("the right half gives a plain nailgun magazine (ammo %g, skin %g)", h.vr_ammo_aid, h.skin));
			QBUILTIN(qb::sprintf, QSTR(57451, "the right half gives a plain nailgun magazine (ammo %g, skin..."), E(h)->vr_ammo_aid, E(h)->skin);
			qc::VR_Test_Check(QF(t3), QI(F(OFS_RETURN)));
			// VR_AMT_Restore();
			qc::VR_AMT_Restore();
			// VR_Test_Verdict();
		}
		qc::VR_Test_Verdict();
		// return;
		return;
	}
	// VR_AMT_Give(cVR_MainHand, WID_NAILGUN, QVR_WPNFLAG_NOMAG, 0);
	qc::VR_AMT_Give(G->TRUE_, 6.0f, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_, 0.0f);
	// self.ammo_nails = 50;
	self.set (&qfields::ammo_nails, 50.0f);
	// self.ammo_lava_nails = 30;
	self.set (&qfields::ammo_lava_nails, 30.0f);
	// if(!VR_Reload_AmmoByMag(self, cVR_MainHand))
	t3 = QI(qc::VR_Reload_AmmoByMag(G->self.ofs (), G->TRUE_));
	if (!t3)
	{
		// VR_Test_Check(FALSE, "the nailgun's ammo follows its magazine (no lava nails in this game?)");
		qc::VR_Test_Check(G->cVR_OffHand, QSTR(57452, "the nailgun's ammo follows its magazine (no lava nails in th..."));
		// VR_AMT_Restore();
		qc::VR_AMT_Restore();
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
		// return;
		return;
	}
	// float f0 = VRGetEntWeaponFlags(self, cVR_MainHand);
	t3 = QI(self->weaponflags);
	f0 = QF(t3) + (self->weaponflags2 * 0.0f);
	// ToggleSecondaryAmmo(cVR_MainHand);
	qc::ToggleSecondaryAmmo(G->TRUE_);
	// VR_Test_Check(VRGetEntWeaponFlags(self, cVR_MainHand) == f0, "the ammo switch refused (the rounds loaded set the ammo)");
	t5 = self->weaponflags;
	t8 = t5 + (self->weaponflags2 * 0.0f);
	qc::VR_Test_Check(float(t8 == f0), QSTR(57453, "the ammo switch refused (the rounds loaded set the ammo)"));
	// VR_Reload_PlayerFrame();
	qc::VR_Reload_PlayerFrame();
	// VR_Test_Check(self.vr_pouch_kind == 2 && self.vr_pouch_kind2 == 10 && self.vr_pouch_count == 50 && self.vr_pouch_count2 == 30,
	t7 = self->vr_pouch_kind == 2.0f;
	if (QI(t7))
	{
		t8 = self->vr_pouch_kind2 == 10.0f;
	}
	t7 = t7 && t8;
	if (QI(t7))
	{
		t8 = self->vr_pouch_count == 50.0f;
	}
	t7 = t7 && t8;
	if (QI(t7))
	{
		t8 = self->vr_pouch_count2 == 30.0f;
	}
	t7 = t7 && t8;
	// self.vr_pouch_kind, self.vr_pouch_count, self.vr_pouch_kind2, self.vr_pouch_count2));
	QBUILTIN(qb::sprintf, QSTR(57454, "the pouch in halves: nailgun magazines right (kind %g, %g na..."), self->vr_pouch_kind, self->vr_pouch_count, self->vr_pouch_kind2, self->vr_pouch_count2);
	qc::VR_Test_Check(t7, QI(F(OFS_RETURN)));
	// entity r = VR_AMT_Take(cVR_OffHand, TRUE);
	r = qc::VR_AMT_Take(G->cVR_OffHand, G->TRUE_);
	// float size = VR_ClipSizeIn(self, cVR_MainHand);
	size = qc::VR_ClipSizeIn(G->self.ofs (), G->TRUE_);
	// VR_Test_Check(r != world && r.vr_ammo_aid == AID_LAVA_NAILS && r.vr_ammo_wid == WID_NAILGUN && r.skin == 1 &&
	t7 = r != G->world.ofs ();
	if (QI(t7))
	{
		t8 = E(r)->vr_ammo_aid == G->AID_LAVA_NAILS_;
	}
	t7 = t7 && t8;
	if (QI(t7))
	{
		t8 = E(r)->vr_ammo_wid == 6.0f;
	}
	t7 = t7 && t8;
	if (QI(t7))
	{
		t8 = E(r)->skin == 1.0f;
	}
	t7 = t7 && t8;
	if (QI(t7))
	{
		// r.vr_ammo_count == min(size, 30) && self.ammo_lava_nails == 30 - r.vr_ammo_count && self.ammo_nails == 50,
		t8 = E(r)->vr_ammo_count;
		t8 = t8 == qbi::min_(size, 30.0f);
	}
	t7 = t7 && t8;
	if (QI(t7))
	{
		t8 = self->ammo_lava_nails == (30.0f - E(r)->vr_ammo_count);
	}
	t7 = (t7 && t8) && self->ammo_nails == 50.0f;
	// r.vr_ammo_count, r.skin, self.ammo_lava_nails, self.ammo_nails));
	QBUILTIN(qb::sprintf, QSTR(57455, "the left half gives a lava magazine (ammo %g, %g in it, skin..."), E(r)->vr_ammo_aid, E(r)->vr_ammo_count, E(r)->skin, self->ammo_lava_nails, self->ammo_nails);
	qc::VR_Test_Check(t7, QI(F(OFS_RETURN)));
	// VR_Test_Check(r != world && VR_Reload_MagFits(self, cVR_MainHand, r), "it fits the nailgun firing plain nails");
	t7 = r != G->world.ofs ();
	if (QI(t7))
	{
		F(OFS_RETURN) = qc::VR_Reload_MagFits(G->self.ofs (), G->TRUE_, r);
	}
	qc::VR_Test_Check(float(t7 && F(OFS_RETURN)), QSTR(57456, "it fits the nailgun firing plain nails"));
	// if(r != world)
	if (r != G->world.ofs ())
	{
		// VR_Reload_SeatMagInto(cVR_MainHand, r, TRUE);
		qc::VR_Reload_SeatMagInto(G->TRUE_, r, G->TRUE_);
	}
	// float f1 = VRGetEntWeaponFlags(self, cVR_MainHand);
	t7 = self->weaponflags;
	f1 = t7 + (self->weaponflags2 * 0.0f);
	// VR_Test_Check((f1 & QVR_WPNFLAG_USE_SECONDARY_AMMO) && !(f1 & QVR_WPNFLAG_NOMAG) && self.currentammo == AID_LAVA_NAILS &&
	t9 = (float)((int)f1 & (int)G->TRUE_);
	t10 = t9 != 0.0f;
	if (QI(t10))
	{
		t10 = !(float)((int)f1 & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	}
	t9 = t9 && t10;
	if (QI(t9))
	{
		t10 = self->currentammo == G->AID_LAVA_NAILS_;
	}
	t9 = t9 && t10;
	if (QI(t9))
	{
		// self.weaponmodel == "progs/v_lava.mdl" && VRGetEntWeaponClip(self, cVR_MainHand) == min(size, 30),
		t10 = QCPP_SEQ(self->weaponmodel, QSTR(54101, "progs/v_lava.mdl"));
	}
	t9 = t9 && t10;
	if (QI(t9))
	{
		F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self.ofs (), G->TRUE_);
		t10 = F(OFS_RETURN);
		t10 = t10 == qbi::min_(size, 30.0f);
	}
	t9 = t9 && t10;
	// VRGetEntWeaponClip(self, cVR_MainHand)));
	F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self.ofs (), G->TRUE_);
	QBUILTIN(qb::sprintf, QSTR(57457, "seated: it fires lava nails (flags %g, ammo %g, %s, clip %g)"), f1, self->currentammo, self->weaponmodel.bits (), F(OFS_RETURN));
	qc::VR_Test_Check(t9, QI(F(OFS_RETURN)));
	// VR_Test_Check(WeaponIdToAmmoId(WID_NAILGUN, VRGetEntWeaponFlags(self, cVR_MainHand)) == AID_LAVA_NAILS,
	t9 = self->weaponflags;
	t12 = t9 + (self->weaponflags2 * 0.0f);
	F(OFS_RETURN) = qc::WeaponIdToAmmoId(6.0f, t12);
	// "its shots the lava nails' (WeaponIdToAmmoId by its flags)");
	qc::VR_Test_Check(float(F(OFS_RETURN) == G->AID_LAVA_NAILS_), QSTR(57458, "its shots the lava nails' (WeaponIdToAmmoId by its flags)"));
	// entity r2 = VR_AMT_Take(cVR_OffHand, FALSE);
	r2 = qc::VR_AMT_Take(G->cVR_OffHand, G->cVR_OffHand);
	// VR_Test_Check(r2 != world && r2.vr_ammo_aid == AID_NAILS && r2.skin == 0 && VR_Reload_MagFits(self, cVR_MainHand, r2),
	t11 = r2 != G->world.ofs ();
	if (QI(t11))
	{
		t12 = E(r2)->vr_ammo_aid == G->VR_ATT_DAGGER_;
	}
	t11 = ((t11 && t12) && E(r2)->skin == 0.0f) && qc::VR_Reload_MagFits(G->self.ofs (), G->TRUE_, r2);
	// sprintf("the right half gives a plain magazine that fits (ammo %g)", r2.vr_ammo_aid));
	QBUILTIN(qb::sprintf, QSTR(57459, "the right half gives a plain magazine that fits (ammo %g)"), E(r2)->vr_ammo_aid);
	qc::VR_Test_Check(t11, QI(F(OFS_RETURN)));
	// VRSetEntWeaponClip(self, cVR_MainHand, 0);
	qc::VRSetEntWeaponClip(G->self.ofs (), G->TRUE_, 0.0f);
	// VRSetEntWeaponFlags(self, cVR_MainHand, VRGetEntWeaponFlags(self, cVR_MainHand) | QVR_WPNFLAG_NOMAG);
	t11 = self->weaponflags;
	qc::VRSetEntWeaponFlags(G->self.ofs (), G->TRUE_, (float)((int)(t11 + (self->weaponflags2 * 0.0f)) | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	// if(r2 != world)
	if (r2 != G->world.ofs ())
	{
		// VR_Reload_SeatMagInto(cVR_MainHand, r2, TRUE);
		qc::VR_Reload_SeatMagInto(G->TRUE_, r2, G->TRUE_);
	}
	// VR_Test_Check(!(VRGetEntWeaponFlags(self, cVR_MainHand) & QVR_WPNFLAG_USE_SECONDARY_AMMO) && self.currentammo == AID_NAILS &&
	t13 = self->weaponflags;
	t16 = t13 + (self->weaponflags2 * 0.0f);
	t15 = !(float)((int)t16 & (int)G->TRUE_);
	if (QI(t15))
	{
		t16 = self->currentammo == G->VR_ATT_DAGGER_;
	}
	t15 = t15 && t16;
	if (QI(t15))
	{
		// self.weaponmodel == "progs/v_nail.mdl", sprintf("the plain one seated: nails again (%s)", self.weaponmodel));
		t16 = QCPP_SEQ(self->weaponmodel, QSTR(54100, "progs/v_nail.mdl"));
	}
	t15 = t15 && t16;
	QBUILTIN(qb::sprintf, QSTR(57460, "the plain one seated: nails again (%s)"), self->weaponmodel.bits ());
	qc::VR_Test_Check(t15, QI(F(OFS_RETURN)));
	// VR_AMT_Launcher(WID_ROCKET_LAUNCHER);
	qc::VR_AMT_Launcher(10.0f);
	// VR_AMT_Launcher(WID_GRENADE_LAUNCHER);
	qc::VR_AMT_Launcher(8.0f);
	// cvar_set("vr_reload_mode", "2");
	QBUILTIN(qb::cvar_set, QSTR(52933, "vr_reload_mode"), QSTR(54925, "2"));
	// VR_AMT_Give(cVR_MainHand, WID_NAILGUN, 0, 10);
	qc::VR_AMT_Give(G->TRUE_, 6.0f, 0.0f, 10.0f);
	// VR_Reload_PlayerFrame();
	qc::VR_Reload_PlayerFrame();
	// VR_Test_Check(!VR_Reload_AmmoByMag(self, cVR_MainHand) && self.vr_pouch_kind2 == 0, "simple mode: no halves");
	t15 = !qc::VR_Reload_AmmoByMag(G->self.ofs (), G->TRUE_);
	if (QI(t15))
	{
		t16 = self->vr_pouch_kind2 == 0.0f;
	}
	qc::VR_Test_Check(float(t15 && t16), QSTR(57461, "simple mode: no halves"));
	// ToggleSecondaryAmmo(cVR_MainHand);
	qc::ToggleSecondaryAmmo(G->TRUE_);
	// VR_Test_Check(VRGetEntWeaponFlags(self, cVR_MainHand) & QVR_WPNFLAG_USE_SECONDARY_AMMO, "simple mode: the switch works");
	t15 = self->weaponflags;
	qc::VR_Test_Check((float)((int)(t15 + (self->weaponflags2 * 0.0f)) & (int)G->TRUE_), QSTR(57462, "simple mode: the switch works"));
	// cvar_set("vr_reload_mode", ftos(QVR_RELOADMODE_IMMERSIVE));
	QBUILTIN(qb::ftos, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	QBUILTIN(qb::cvar_set, QSTR(52933, "vr_reload_mode"), F(OFS_RETURN));
	// self.vr_flatscreen = 1;
	self.set (&qfields::vr_flatscreen, 1.0f);
	// VR_AMT_Give(cVR_MainHand, WID_NAILGUN, 0, 10);
	qc::VR_AMT_Give(G->TRUE_, 6.0f, 0.0f, 10.0f);
	// VR_Test_Check(!VR_Reload_AmmoByMag(self, cVR_MainHand), "flat play: the ammo by N, not by the magazine");
	qc::VR_Test_Check(float(!qc::VR_Reload_AmmoByMag(G->self.ofs (), G->TRUE_)), QSTR(57463, "flat play: the ammo by N, not by the magazine"));
	// ToggleSecondaryAmmo(cVR_MainHand);
	qc::ToggleSecondaryAmmo(G->TRUE_);
	// VR_Test_Check(VRGetEntWeaponFlags(self, cVR_MainHand) & QVR_WPNFLAG_USE_SECONDARY_AMMO, "flat play: N switches");
	t17 = self->weaponflags;
	qc::VR_Test_Check((float)((int)(t17 + (self->weaponflags2 * 0.0f)) & (int)G->TRUE_), QSTR(57464, "flat play: N switches"));
	// self.vr_flatscreen = vr_amt_flat;
	self.set (&qfields::vr_flatscreen, G->vr_amt_flat);
	// VR_AMT_Drop(cVR_OffHand);
	qc::VR_AMT_Drop(G->cVR_OffHand);
	// self.ammopouchpos = pos0;
	self.set (&qfields::ammopouchpos, pos0);
	// self.ammopouchy = y0;
	self.set (&qfields::ammopouchy, y0);
	// VR_AMT_Restore();
	qc::VR_AMT_Restore();
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AMT_Save ()
{
	float *const qg = qcvm->globals;
	qc::VR_AMT_Save ();
	QCPP_DONEG();
}
void VR_AMT_Restore ()
{
	float *const qg = qcvm->globals;
	qc::VR_AMT_Restore ();
	QCPP_DONEG();
}
void VR_AMT_Give ()
{
	float *const qg = qcvm->globals;
	qc::VR_AMT_Give (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void VR_AMT_Drop ()
{
	float *const qg = qcvm->globals;
	qc::VR_AMT_Drop (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AMT_Take ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_AMT_Take (F(OFS_PARM0), F(OFS_PARM1));
}
void VR_AMT_Count ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AMT_Count (I(OFS_PARM0));
}
void VR_AMT_Launcher ()
{
	float *const qg = qcvm->globals;
	qc::VR_AMT_Launcher (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AmmoMags_Test ()
{
	float *const qg = qcvm->globals;
	qc::VR_AmmoMags_Test ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
