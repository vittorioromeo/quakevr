// vr_attach_test.cpp -- the game code of QuakeC's vr_attach_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/hip.h"
#include "decls/honey.h"
#include "decls/items.h"
#include "decls/vr_ad.h"
#include "decls/vr_carry.h"
#include "decls/vr_embed.h"
#include "decls/vr_reload.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_attach_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int vr_atg_pks = 17286;
} // namespace g
namespace fld
{
constexpr int wi_attach = 723;
constexpr int classname = 28;
constexpr int health = 48;
constexpr int velocity = 16;
constexpr int flags = 76;
constexpr int wi_adup = 716;
constexpr int weaponmodel = 51;
} // namespace fld
namespace qb
{
constexpr int error = 9;
constexpr int sprintf = 65;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int makevectors = 2;
constexpr int localcmd = 39;
constexpr int dprint = 22;
constexpr int find = 17;
constexpr int cvar_set = 49;
constexpr int ftos = 23;
constexpr int bprint = 21;
constexpr int vectoangles = 44;
constexpr int remove = 14;
constexpr int loadportof = 205;
constexpr int nextent = 41;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AT_To = 4303;
constexpr int VR_AT_Bayonet = 4304;
constexpr int VR_AT_Name = 4305;
constexpr int VR_AT_Attachment = 4306;
constexpr int VR_AT_OffHolds = 4307;
constexpr int VR_AT_OffEmpty = 4308;
constexpr int VR_AT_SnapGap = 4309;
constexpr int VR_AT_Give = 4310;
constexpr int VR_AT_Finish = 4311;
constexpr int VR_AT_Snap = 4312;
constexpr int VR_AT_TipCheck = 4313;
constexpr int VR_AT_Lying = 4314;
constexpr int VR_AT_Begin = 4315;
constexpr int VR_AT_ShotCheck = 4316;
constexpr int VR_AT_HudCheck = 4317;
constexpr int VR_AT_HeldProbe = 4318;
constexpr int VR_AT_Trigger = 4319;
constexpr int VR_AT_HoldGrunt = 4320;
constexpr int VR_AT_Frame = 4321;
constexpr int VR_AT_FlatFrame = 4322;
constexpr int VR_AT_MountGap = 4323;
constexpr int VR_AT_PressJ = 4324;
constexpr int VR_AT_ArrivalCheck = 4325;
constexpr int VR_AT_AnimFrame = 4326;
constexpr int VR_AT_PersistSet = 4327;
constexpr int VR_AT_PersistCheck = 4328;
constexpr int VR_AREC_Uid = 4329;
constexpr int VR_AREC_Dg = 4330;
constexpr int VR_AREC_Note = 4331;
constexpr int VR_AREC_DaggerGun = 4332;
constexpr int VR_AREC_Set = 4333;
constexpr int VR_AREC_CheckGun = 4334;
constexpr int VR_AREC_Check = 4335;
constexpr int VR_AT_HolsterOne = 4336;
constexpr int VR_AT_HolsterSet = 4337;
constexpr int VR_AT_EntNum = 4338;
constexpr int VR_AttachMPTest_Frame = 4339;
constexpr int VR_ATG_Wid = 4340;
constexpr int VR_ATG_Give = 4341;
constexpr int VR_ATG_Report = 4342;
constexpr int VR_ATG_Frame = 4343;
constexpr int VR_AER_Wid = 4344;
constexpr int VR_AER_Heavy = 4345;
constexpr int VR_AER_Fire = 4346;
constexpr int VR_AER_PhaseStart = 4347;
constexpr int VR_AER_FrameSeen = 4348;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_attach_test.qc:1384
void ArraySet_vr_atg_pks (float indexs___, int value___)
{
	QCPP_ENTERF(24904, 2);
	// entity vr_atg_pks[5]; // the pickups (removed at the end)
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 5.0f))
		{
			if (indexs___ < 3.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->vr_atg_pks[0] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 2.0f)
				{
					G->vr_atg_pks[1] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 3.0f)
			{
				G->vr_atg_pks[2] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 4.0f)
			{
				G->vr_atg_pks[3] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 5.0f)
			{
				G->vr_atg_pks[4] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_attach_test.qc:1384
void ArrayGet_vr_atg_pks (float __indexg)
{
	QCPP_ENTERF(24905, 2);
	// entity vr_atg_pks[5]; // the pickups (removed at the end)
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 3.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG(g::vr_atg_pks); return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG(g::vr_atg_pks + 1); return;
			}
		}
		if (__indexg < 3.0f)
		{
			QCPP_RETURNG(g::vr_atg_pks + 2); return;
		}
		if (__indexg < 4.0f)
		{
			QCPP_RETURNG(g::vr_atg_pks + 3); return;
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG(g::vr_atg_pks + 4); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 5.0f));
	QCPP_RETURNG(g::vr_atg_pks + 4); return;
}


// vr_attach_test.qc:44
void VR_AT_To (float xS)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_To, 4);
	// vr_at_s = xS;
	G->vr_at_s = xS;
	// vr_at_t0 = time;
	G->vr_at_t0 = G->time;
	// vr_at_n = 0;
	G->vr_at_n = 0.0f;
	// };
}

// vr_attach_test.qc:52
int VR_AT_Bayonet (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_Bayonet, 1);
	int e, oldSelf;
	// entity e = spawn();
	e = QBUILTINI(qb::spawn);
	// setorigin(e, VRGetEntHandPos(self, xHand));
	QBUILTIN(qb::setorigin, e, (E(G->self)->handpos * float(xHand != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(xHand == G->cVR_OffHand)));
	// entity oldSelf = self;
	oldSelf = G->self.ofs ();
	// self = e;
	G->self = Ent (e);
	// vr_bayonet();
	qc::vr_bayonet();
	// self = oldSelf;
	G->self = Ent (oldSelf);
	// setorigin(e, VRGetEntHandPos(self, xHand));
	QBUILTIN(qb::setorigin, e, (E(G->self)->handpos * float(xHand != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(xHand == G->cVR_OffHand)));
	// VR_Carry_Start(self, xHand, e);
	qc::VR_Carry_Start(G->self.ofs (), xHand, e);
	// return e;
	return e;
}

// vr_attach_test.qc:71
int VR_AT_Name ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_Name, 2);
	int ternary, ternary_77500, ternary_77501, ternary_77502, ternary_77503;
	// if(vr_at_guns)
	if (G->vr_at_guns != 0.0f)
	{
		// return vr_at_guns == 2 ? (vr_aer_settle ? "embedsettle" : "embedrate") : "attachguns";
		if (G->vr_at_guns == 2.0f)
		{
			if (G->vr_aer_settle != 0.0f)
			{
				ternary = QSTR(60041, "embedsettle");
			}
			else
			{
				ternary = QSTR(60042, "embedrate");
			}
			ternary_77500 = ternary;
			return ternary_77500;
		}
		ternary_77500 = QSTR(60043, "attachguns");
		return ternary_77500;
	}
	// if(vr_at_anim)
	if (G->vr_at_anim != 0.0f)
	{
		// return vr_at_kind == VR_ATT_DAGGER ? "attachanimdagger" : "attachanim";
		if (G->vr_at_kind == G->VR_ATT_DAGGER_)
		{
			ternary_77501 = QSTR(60044, "attachanimdagger");
			return ternary_77501;
		}
		ternary_77501 = QSTR(60045, "attachanim");
		return ternary_77501;
	}
	// if(vr_at_kind == VR_ATT_DAGGER)
	if (G->vr_at_kind == G->VR_ATT_DAGGER_)
	{
		// return vr_at_flat ? "attachdaggerflat" : "attachdagger";
		if (G->vr_at_flat != 0.0f)
		{
			ternary_77502 = QSTR(60046, "attachdaggerflat");
			return ternary_77502;
		}
		ternary_77502 = QSTR(60047, "attachdagger");
		return ternary_77502;
	}
	// return vr_at_flat ? "attachflat" : "attach";
	if (G->vr_at_flat != 0.0f)
	{
		ternary_77503 = QSTR(60048, "attachflat");
		return ternary_77503;
	}
	ternary_77503 = QSTR(60049, "attach");
	return ternary_77503;
}

// vr_attach_test.qc:89
void VR_AT_Attachment (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_Attachment, 2);
	// if(vr_at_kind == VR_ATT_DAGGER)
	if (G->vr_at_kind == G->VR_ATT_DAGGER_)
	{
		// VRGiveEntWeapon(self, xHand, WID_SWORD, VR_ADMelee_Flags(VR_SWORDKIND_DAGGER), 0);
		F(OFS_RETURN) = qc::VR_ADMelee_Flags(G->IID_EMPATHY_SHIELDS_);
		qc::VRGiveEntWeapon(G->self.ofs (), xHand, 13.0f, F(OFS_RETURN), 0.0f);
		// vr_at_dg = VRGetEntWeaponInst(self, xHand);
		G->vr_at_dg = Ent (qc::VRGetEntWeaponInst(G->self.ofs (), xHand));
		// W_SetCurrentAmmo();
		qc::W_SetCurrentAmmo();
		// return;
		return;
	}
	// VR_AT_Bayonet(xHand);
	qc::VR_AT_Bayonet(xHand);
	// };
}

// vr_attach_test.qc:102
float VR_AT_OffHolds (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_OffHolds, 2);
	float t2, t6;
	int t7 = I(85408); // (read before written on a path: the VM's slot)
	int c, t3;
	// if(vr_at_kind == VR_ATT_DAGGER)
	if (G->vr_at_kind == G->VR_ATT_DAGGER_)
	{
		// return VRGetEntWeapon(p, cVR_OffHand) == WID_SWORD && VR_ADMelee_Kind(VRGetEntWeaponFlags(p, cVR_OffHand)) == VR_SWORDKIND_DAGGER &&
		t2 = E(p)->weapon2;
		t3 = QI(((E(p)->weapon * 0.0f) + t2) == 13.0f);
		if (t3)
		{
			t6 = E(p)->weaponflags2;
			F(OFS_RETURN) = qc::VR_ADMelee_Kind((E(p)->weaponflags * 0.0f) + t6);
			t7 = QI(F(OFS_RETURN) == G->IID_EMPATHY_SHIELDS_);
		}
		t3 = QI(QF(t3) && QF(t7));
		if (t3)
		{
			// VRGetEntWeaponInst(p, cVR_OffHand) == vr_at_dg && vr_at_dg != world; // (the same dagger: its record kept on the gun)
			I(OFS_RETURN) = qc::VRGetEntWeaponInst(p, G->cVR_OffHand);
			t7 = QI(I(OFS_RETURN) == G->vr_at_dg.ofs ());
		}
		t3 = QI(QF(t3) && QF(t7));
		return QF(t3) && (G->vr_at_dg != G->world);
	}
	// entity c = VR_Carry_Held(p, cVR_OffHand);
	c = qc::VR_Carry_Held(p, G->cVR_OffHand);
	// return c != world && c.classname == "vr_bayonet";
	t3 = QI(c != G->world.ofs ());
	if (t3)
	{
		t7 = QI(QCPP_SEQ(E(c)->classname, QSTR(55084, "vr_bayonet")));
	}
	return QF(t3) && QF(t7);
}

// vr_attach_test.qc:112
float VR_AT_OffEmpty (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_OffEmpty, 3);
	float t1 = F(77501); // (read before written on a path: the VM's slot)
	float t0;
	// return VR_Carry_Held(p, cVR_OffHand) == world && (vr_at_kind != VR_ATT_DAGGER || VRIsHandEmpty(p, cVR_OffHand));
	I(OFS_RETURN) = qc::VR_Carry_Held(p, G->cVR_OffHand);
	t0 = I(OFS_RETURN) == G->world.ofs ();
	if (QI(t0))
	{
		t1 = G->vr_at_kind != G->VR_ATT_DAGGER_ || qc::VRIsHandEmpty(p, G->cVR_OffHand);
	}
	return t0 && t1;
}

// vr_attach_test.qc:119
float VR_AT_SnapGap (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_SnapGap, 2);
	float ternary, ternary_77502, t0;
	int c;
	glm::vec3 v0;
	// if(vr_at_kind == VR_ATT_DAGGER)
	if (G->vr_at_kind == G->VR_ATT_DAGGER_)
	{
		// return VR_AT_OffHolds(p) ? vlen(VR_Attach_MuzzleOf(p, cVR_OffHand) - VR_Attach_HandPoint(p, cVR_MainHand, vr_at_kind, 2)) : -1;
		t0 = qc::VR_AT_OffHolds(p) != 0.0f;
		if (QI(t0))
		{
			QSETV(OFS_RETURN, qc::VR_Attach_MuzzleOf(p, G->cVR_OffHand));
			v0 = QV(OFS_RETURN);
			t0 = qbi::vlen(v0 - qc::VR_Attach_HandPoint(p, G->TRUE_, G->vr_at_kind, 2.0f));
			ternary = t0;
			return ternary;
		}
		ternary = -1.0f;
		return ternary;
	}
	// entity c = VR_Carry_Held(p, cVR_OffHand);
	c = qc::VR_Carry_Held(p, G->cVR_OffHand);
	// return c != world ? vlen(c.origin - VR_Attach_HandPoint(p, cVR_MainHand, vr_at_kind, 1)) : -1;
	if (c != G->world.ofs ())
	{
		v0 = E(c)->origin;
		t0 = qbi::vlen(v0 - qc::VR_Attach_HandPoint(p, G->TRUE_, G->vr_at_kind, 1.0f));
		ternary_77502 = t0;
		return ternary_77502;
	}
	ternary_77502 = -1.0f;
	return ternary_77502;
}

// vr_attach_test.qc:130
void VR_AT_Give (float xWid, float xOn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_Give, 3);
	const Ent self = game::self ();
	float ternary;
	// VR_EH_Give(xWid, 0);
	qc::VR_EH_Give(xWid, 0.0f);
	// vr_at_rec = VRGetEntWeaponInst(self, cVR_MainHand);
	G->vr_at_rec = Ent (qc::VRGetEntWeaponInst(G->self.ofs (), G->TRUE_));
	// vr_at_rec.wi_attach = xOn ? vr_at_kind : 0;
	if (xOn != 0.0f)
	{
		ternary = G->vr_at_kind;
	}
	else
	{
		ternary = 0.0f;
	}
	Ent (G->vr_at_rec).set (&qfields::wi_attach, ternary);
	// self.ammo_shells = 60;
	self.set (&qfields::ammo_shells, 60.0f);
	// vr_at_rec.wi_clip = VR_ClipSizeIn(self, cVR_MainHand);
	F(OFS_RETURN) = qc::VR_ClipSizeIn(G->self.ofs (), G->TRUE_);
	Ent (G->vr_at_rec).set (&qfields::wi_clip, F(OFS_RETURN));
	// W_SetCurrentAmmoFor(cVR_MainHand);
	qc::W_SetCurrentAmmoFor(G->TRUE_);
	// VRSetAttackFinished(cVR_MainHand, 0);
	qc::VRSetAttackFinished(G->TRUE_, 0.0f);
	// };
}

// vr_attach_test.qc:141
void VR_AT_Finish ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_Finish, 2);
	// localcmd("-grabmain\n-graboff\n-attack\nvr_test_handcontact 1 0\nvr_mock_button main trigger 0\nvr_mock_hand_aim off off\nvr_mock_hand_aim main off\n");
	I(OFS_PARM0) = QSTR(60050, "-grabmain\n-graboff\n-attack\nvr_test_handcontact 1 0\nvr_mock_b...");
	QCPP_BUILTIN(310384, 1, 39); // localcmd
	// if(!vr_at_flat)
	if (!QI(G->vr_at_flat))
	{
		// localcmd("vr_mock_button off secondary 0\nvr_mock_hand_to_absolute 0\n");
		I(OFS_PARM0) = QSTR(60051, "vr_mock_button off secondary 0\nvr_mock_hand_to_absolute 0\n");
		QCPP_BUILTIN(310387, 1, 39); // localcmd
	}
	// cvar_set("vr_attach_probe", "0");
	I(OFS_PARM0) = QSTR(60052, "vr_attach_probe");
	I(OFS_PARM1) = QSTR(53525, "0");
	QCPP_BUILTIN(310390, 2, 49); // cvar_set
	// cvar_set("vr_holster_mode", ftos(vr_at_mode));
	F(OFS_PARM0) = G->vr_at_mode;
	QCPP_BUILTIN(310392, 1, 23); // ftos
	I(OFS_PARM0) = QSTR(52449, "vr_holster_mode");
	F(OFS_PARM1) = F(OFS_RETURN);
	QCPP_BUILTIN(310395, 2, 49); // cvar_set
	// VR_PE_Finish();
	QCPP_CALL(310396, 0, qct::VR_PE_Finish);
	// };
}

// vr_attach_test.qc:154
float VR_AT_Snap ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_Snap, 4);
	float t2 = F(85408); // (read before written on a path: the VM's slot)
	float dg, ternary_77506, cosA, sinA, t0;
	int p, c, ternary;
	glm::vec3 at, src, ternary_77510, want, ca, bf, ternary_77522, k, a0, ternary_77533, v0, v3, v6, v7, v9, v10, v15;
	// entity p = self;
	p = G->self.ofs ();
	// if(vr_at_rec.wi_attach == vr_at_kind)
	if (E(G->vr_at_rec)->wi_attach == G->vr_at_kind)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// entity c = VR_Carry_Held(p, cVR_OffHand);
	c = qc::VR_Carry_Held(p, G->cVR_OffHand);
	// float dg = vr_at_kind == VR_ATT_DAGGER;
	dg = G->vr_at_kind == G->VR_ATT_DAGGER_;
	// if(dg ? !VR_AT_OffHolds(p) : c == world)
	if (dg != 0.0f)
	{
		ternary = QI(!qc::VR_AT_OffHolds(p));
	}
	else
	{
		ternary = QI(c == G->world.ofs ());
	}
	if (ternary)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(vr_at_n == 0 || floor((time - vr_at_t0) * 72 + 0.5) >= vr_at_n * VR_AT_SNAP_FRAMES)
	t0 = G->vr_at_n == 0.0f;
	if (!QI(t0))
	{
		t2 = qbi::floor(((G->time - G->vr_at_t0) * 72.0f) + 0.5f) >= (G->vr_at_n * G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	if (t0 || t2)
	{
		// vector at = VR_Attach_HandPoint(p, cVR_MainHand, vr_at_kind, dg ? 2 : 1);
		if (dg != 0.0f)
		{
			ternary_77506 = 2.0f;
		}
		else
		{
			ternary_77506 = 1.0f;
		}
		at = qc::VR_Attach_HandPoint(p, G->TRUE_, G->vr_at_kind, ternary_77506);
		// vector src = dg ? VR_Attach_MuzzleOf(p, cVR_OffHand) : c.origin;
		if (dg != 0.0f)
		{
			v0 = qc::VR_Attach_MuzzleOf(p, G->cVR_OffHand);
			ternary_77510 = v0;
		}
		else
		{
			ternary_77510 = E(c)->origin;
		}
		src = ternary_77510;
		// vector want = VR_Attach_Way(p, cVR_MainHand, vr_at_kind);
		want = qc::VR_Attach_Way(p, G->TRUE_, G->vr_at_kind);
		// vector ca = c.angles;
		ca = E(c)->angles;
		// ca_x = -ca_x;
		ca.x = 0.0f - ca.x;
		// makevectors(ca);
		QBUILTIN(qb::makevectors, ca);
		// vector bf = dg ? normalize(src - VRGetEntHandPos(p, cVR_OffHand)) : v_forward;
		if (dg != 0.0f)
		{
			v3 = qbi::normalize(src - ((E(p)->handpos * 0.0f) + (E(p)->offhandpos * 1.0f)));
			ternary_77522 = v3;
		}
		else
		{
			ternary_77522 = G->v_forward;
		}
		bf = ternary_77522;
		// vector k = VR_Cross(bf, want);
		k = qc::VR_Cross(bf, want);
		// if(vlen(k) < 0.01)
		t0 = qbi::vlen(k) < 0.00999999978f;
		if (QI(t0))
		{
			// k = VR_Cross(bf, '0 0 1');
			k = qc::VR_Cross(bf, glm::vec3(0.0f, 0.0f, 1.0f));
		}
		// k = normalize(k);
		k = qbi::normalize(k);
		// float cosA = max(-1, min(1, bf * want));
		cosA = qbi::max_(-1.0f, qbi::min_(1.0f, qdot(bf, want)));
		// float sinA = sqrt(max(0, 1 - cosA * cosA));
		sinA = qbi::sqrt(qbi::max_(0.0f, 1.0f - (cosA * cosA)));
		// makevectors(VRGetEntHandRot(p, cVR_OffHand));
		QBUILTIN(qb::makevectors, (E(p)->handrot * 0.0f) + (E(p)->offhandrot * 1.0f));
		// vector a0 = vr_at_n == 0 ? v_forward : vr_at_aim;
		if (G->vr_at_n == 0.0f)
		{
			ternary_77533 = G->v_forward;
		}
		else
		{
			ternary_77533 = G->vr_at_aim;
		}
		a0 = ternary_77533;
		// vr_at_aim = normalize(a0 * cosA + VR_Cross(k, a0) * sinA + k * ((k * a0) * (1 - cosA)));
		v6 = a0 * cosA;
		v7 = qc::VR_Cross(k, a0) * sinA;
		v6 = v6 + v7;
		G->vr_at_aim = qbi::normalize(v6 + (k * (qdot(k, a0) * (1.0f - cosA))));
		// localcmd(sprintf("vr_mock_hand_aim off %v\nvr_mock_hand_to off by %v\n", VRGetEntHandPos(p, cVR_OffHand) + vr_at_aim * 8000,
		v10 = (E(p)->handpos * 0.0f) + (E(p)->offhandpos * 1.0f);
		v9 = v10 + (G->vr_at_aim * 8000.0f);
		// at - src));
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(60053, "vr_mock_hand_aim off %v\nvr_mock_hand_to off by %v\n"), v9, at - src));
		// if(cvar_hget(cvarh_developer) && !(vr_at_n & 7))
		t0 = qbi::cvar_hget(G->cvarh_developer);
		t2 = t0 != 0.0f;
		if (QI(t2))
		{
			t2 = !(float)((int)G->vr_at_n & (int)7.0f);
		}
		if (t0 && t2)
		{
			// dprint(sprintf("attach: snap nudge %g: attachment %v, target %v (%.1f off, %.2f along); ", vr_at_n, src, at, vlen(at - src), bf * want));
			F(OFS_RETURN) = qbi::vlen(at - src);
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(60054, "attach: snap nudge %g: attachment %v, target %v (%.1f off, %..."), G->vr_at_n, src, at, F(OFS_RETURN), qdot(bf, want)));
			// dprint(sprintf("its angles %v, gun hand %v, off hand %v\n", c.angles, VRGetEntHandRot(p, cVR_MainHand), VRGetEntHandRot(p, cVR_OffHand)));
			v15 = (E(p)->handrot * 1.0f) + (E(p)->offhandrot * 0.0f);
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(60055, "its angles %v, gun hand %v, off hand %v\n"), E(c)->angles, v15, (E(p)->handrot * 0.0f) + (E(p)->offhandrot * 1.0f)));
		}
		// vr_at_n = vr_at_n + 1;
		G->vr_at_n = G->vr_at_n + 1.0f;
	}
	// return FALSE;
	return 0.0f;
}

// vr_attach_test.qc:204
void VR_AT_TipCheck (int xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_TipCheck, 2);
	const Ent self = game::self ();
	float on, ternary, t0, t1;
	glm::vec3 drawn, server, v6, v7;
	// float on = cvar_hget(cvarh_vr_attach_probe_drawn);
	on = qbi::cvar_hget(G->cvarh_vr_attach_probe_drawn);
	// vector drawn = [cvar_hget(cvarh_vr_attach_probe_x), cvar_hget(cvarh_vr_attach_probe_y), cvar_hget(cvarh_vr_attach_probe_z)];
	t0 = qbi::cvar_hget(G->cvarh_vr_attach_probe_x);
	t1 = qbi::cvar_hget(G->cvarh_vr_attach_probe_y);
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_attach_probe_z);
	v6.x = t0;
	v6.y = t1;
	v6.z = F(OFS_RETURN);
	drawn = v6;
	// vector server = VR_Attach_TipOf(self, cVR_MainHand);
	server = qc::VR_Attach_TipOf(G->self.ofs (), G->TRUE_);
	// if(cvar_hget(cvarh_developer))
	t0 = qbi::cvar_hget(G->cvarh_developer) != 0.0f;
	if (QI(t0))
	{
		// VR_Attach_HandPoint(self, cVR_MainHand, vr_at_kind, 1), self.muzzlepos, VRGetEntHandPos(self, cVR_MainHand),
		v6 = qc::VR_Attach_HandPoint(G->self.ofs (), G->TRUE_, G->vr_at_kind, 1.0f);
		v7 = (self->handpos * 1.0f) + (self->offhandpos * 0.0f);
		// VRGetEntHandRot(self, cVR_MainHand)));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(60056, "attach: tip drawn %v, server %v; mount %v; muzzle %v; hand %..."), drawn, server, v6, self->muzzlepos, v7, (self->handrot * 1.0f) + (self->offhandrot * 0.0f)));
	}
	// VR_Test_Check(on && vlen(drawn - server) <= VR_AT_TIP_OFF, sprintf("%s: the drawn bayonet's tip where the server's is (%.2f units off)",
	t0 = on != 0.0f;
	if (QI(t0))
	{
		t0 = qbi::vlen(drawn - server) <= G->VR_MELEE_GUN_LAND_;
	}
	t0 = on && t0;
	// xWhat, on ? vlen(drawn - server) : -1));
	if (on != 0.0f)
	{
		t1 = qbi::vlen(drawn - server);
		ternary = t1;
	}
	else
	{
		ternary = -1.0f;
	}
	QBUILTIN(qb::sprintf, QSTR(60057, "%s: the drawn bayonet's tip where the server's is (%.2f unit..."), xWhat, ternary);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// };
}

// vr_attach_test.qc:220
int VR_AT_Lying (int r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_Lying, 4);
	int e;
	// for(entity e = find(world, classname, "thrown_weapon"); e; e = find(e, classname, "thrown_weapon"))
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.weaponinst == r)
		if (E(e)->weaponinst.ofs () == r)
		{
			// return e;
			return e;
		}
		// }
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(53762, "thrown_weapon"));
	}
	// return world;
	return G->world.ofs ();
}

// vr_attach_test.qc:232
void VR_AT_Begin (float xAsk)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_Begin, 4);
	float ternary, ternary_77501, few, ternary_77503, t0;
	// vr_at_guns = (xAsk == 97 || xAsk == 89) ? 2 : (xAsk == 96); // (97 embedfire2's embedrate: the guns of 96 and the shotguns fired stuck)
	if ((xAsk == 97.0f) || (xAsk == 89.0f))
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = xAsk == 96.0f;
	}
	G->vr_at_guns = ternary;
	// vr_aer_settle = xAsk == 89; // (89 embedbay's embedsettle: the shotguns, the nailgun and the thunderbolt let go of as they fire)
	G->vr_aer_settle = xAsk == 89.0f;
	// vr_atg_i = 0;
	G->vr_atg_i = 0.0f;
	// vr_aer_to = vr_aer_settle ? 4 : VR_AER_COUNT;
	if (G->vr_aer_settle != 0.0f)
	{
		ternary_77501 = 4.0f;
	}
	else
	{
		ternary_77501 = G->IID_WETSUIT_;
	}
	G->vr_aer_to = ternary_77501;
	// float few = cvar_hget(cvarh_scratch1);
	few = qbi::cvar_hget(G->cvarh_scratch1);
	// if(xAsk == 97 && few > 0)
	if ((xAsk == 97.0f) && (few > 0.0f))
	{
		// vr_aer_to = floor(few / 1000);
		G->vr_aer_to = qbi::floor(few / 1000.0f);
		// vr_atg_i = few - 1000 * vr_aer_to;
		G->vr_atg_i = few - (1000.0f * G->vr_aer_to);
		// vr_aer_to = vr_aer_to + 1;
		G->vr_aer_to = G->vr_aer_to + 1.0f;
	}
	// vr_at_flat = (xAsk == 80 || xAsk == 85 || xAsk == 86 || xAsk == 87 || xAsk == 96 || xAsk == 97 || xAsk == 89);
	t0 = (xAsk == 80.0f) || (xAsk == 85.0f);
	t0 = t0 || (xAsk == 86.0f);
	t0 = t0 || (xAsk == 87.0f);
	t0 = t0 || (xAsk == 96.0f);
	t0 = t0 || (xAsk == 97.0f);
	G->vr_at_flat = t0 || (xAsk == 89.0f);
	// vr_at_anim = (xAsk == 86 || xAsk == 87);
	G->vr_at_anim = (xAsk == 86.0f) || (xAsk == 87.0f);
	// vr_at_kind = (xAsk == 84 || xAsk == 85 || xAsk == 87) ? VR_ATT_DAGGER : VR_ATT_BAYONET;
	t0 = (xAsk == 84.0f) || (xAsk == 85.0f);
	if (t0 || (xAsk == 87.0f))
	{
		ternary_77503 = G->VR_ATT_DAGGER_;
	}
	else
	{
		ternary_77503 = G->TRUE_;
	}
	G->vr_at_kind = ternary_77503;
	// cvar_set("vr_attach_daggers", "1");
	QBUILTIN(qb::cvar_set, QSTR(51599, "vr_attach_daggers"), QSTR(54853, "1"));
	// VR_Test_BeginFlags(VR_AT_Name(), VR_TEST_LOUD);
	F(OFS_PARM0) = QF(qc::VR_AT_Name());
	F(OFS_PARM1) = G->TRUE_;
	QCPP_CALL(310730, 2, qct::VR_Test_BeginFlags);
	// vr_pe_saved_kd = cvar_hget(cvarh_vr_knockdown);
	G->vr_pe_saved_kd = qbi::cvar_hget(G->cvarh_vr_knockdown);
	// vr_pe_saved_stag = cvar_hget(cvarh_vr_hit_stagger);
	G->vr_pe_saved_stag = qbi::cvar_hget(G->cvarh_vr_hit_stagger);
	// vr_pe_saved_push = cvar_hget(cvarh_vr_melee_push);
	G->vr_pe_saved_push = qbi::cvar_hget(G->cvarh_vr_melee_push);
	// cvar_set("vr_knockdown", "0");
	QBUILTIN(qb::cvar_set, QSTR(52552, "vr_knockdown"), QSTR(53525, "0"));
	// cvar_set("vr_hit_stagger", "0");
	QBUILTIN(qb::cvar_set, QSTR(52436, "vr_hit_stagger"), QSTR(53525, "0"));
	// cvar_set("vr_melee_push", "0");
	QBUILTIN(qb::cvar_set, QSTR(52651, "vr_melee_push"), QSTR(53525, "0"));
	// cvar_set("vr_embed", "1");
	QBUILTIN(qb::cvar_set, QSTR(51991, "vr_embed"), QSTR(54853, "1"));
	// cvar_set("vr_embed_fire", "1");
	QBUILTIN(qb::cvar_set, QSTR(52001, "vr_embed_fire"), QSTR(54853, "1"));
	// vr_at_mode = cvar_hget(cvarh_vr_holster_mode);
	G->vr_at_mode = qbi::cvar_hget(G->cvarh_vr_holster_mode);
	// cvar_set("vr_holster_mode", ftos(QVR_WEAPONMODE_IMMERSIVE)); // (holstered: the hand's record itself, not a quick slot's copy)
	QBUILTIN(qb::ftos, G->cVR_OffHand);
	QBUILTIN(qb::cvar_set, QSTR(52449, "vr_holster_mode"), F(OFS_RETURN));
	// if(!vr_at_flat)
	if (!QI(G->vr_at_flat))
	{
		// localcmd("vr_mock_hand_to_absolute 1\n");
		QBUILTIN(qb::localcmd, QSTR(59510, "vr_mock_hand_to_absolute 1\n"));
		// cvar_set("vr_attach_probe", "1");
		QBUILTIN(qb::cvar_set, QSTR(60052, "vr_attach_probe"), QSTR(54853, "1"));
	}
	// vr_eh_home = VR_Player().origin;
	G->vr_eh_home = E(QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player")))->origin;
	// vr_et_on = xAsk;
	G->vr_et_on = xAsk;
	// vr_et_case = 0;
	G->vr_et_case = 0.0f;
	// VR_ET_To(0);
	qc::VR_ET_To(0.0f);
	// VR_AT_To(0);
	qc::VR_AT_To(0.0f);
	// };
}

// vr_attach_test.qc:274
void VR_AT_ShotCheck (int xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_ShotCheck, 3);
	float shots, hurt, ternary, t0;
	// float shots = vr_pfire_shots - vr_at_count;
	shots = G->vr_pfire_shots - G->vr_at_count;
	// float hurt = vr_et_m != world ? vr_at_health - vr_et_m.health : 0;
	if (G->vr_et_m != G->world)
	{
		ternary = G->vr_at_health - E(G->vr_et_m)->health;
	}
	else
	{
		ternary = 0.0f;
	}
	hurt = ternary;
	// VR_Test_Check(shots >= 1 && hurt > 0, sprintf("%s: fired where it is stuck (shots from the prop %g, the grunt hurt %g)", xWhat, shots, hurt));
	t0 = (shots >= 1.0f) && (hurt > 0.0f);
	QBUILTIN(qb::sprintf, QSTR(60058, "%s: fired where it is stuck (shots from the prop %g, the gru..."), xWhat, shots, hurt);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// };
}

// vr_attach_test.qc:284
void VR_AT_HudCheck (int xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_HudCheck, 4);
	float t1 = F(77504); // (read before written on a path: the VM's slot)
	float t5 = F(85481); // (read before written on a path: the VM's slot)
	float aid, main_, t0;
	int p;
	// entity p = self;
	p = G->self.ofs ();
	// float aid = WeaponIdToAmmoId(vr_at_wid, 0);
	aid = qc::WeaponIdToAmmoId(G->vr_at_wid, 0.0f);
	// float main = floor(p.vr_pfire_hud / 256);
	main_ = qbi::floor(E(p)->vr_pfire_hud / 256.0f);
	// VR_Test_Check(main == vr_at_wid && p.currentammo == aid && p.ammocounter == VR_AmmoUtil_GetAmmoCountByAmmoId(p, aid) &&
	t0 = main_ == G->vr_at_wid;
	if (QI(t0))
	{
		t1 = E(p)->currentammo == aid;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = E(p)->ammocounter;
		t1 = t1 == qc::VR_AmmoUtil_GetAmmoCountByAmmoId(p, aid);
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// p.ammocounter > 0 && p.weaponclipsize == VR_ClipSizeOf(vr_at_wid, vr_at_rec) && VRIsHandWeaponless(p, cVR_MainHand),
		t1 = E(p)->ammocounter > 0.0f;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = E(p)->weaponclipsize;
		t1 = t1 == qc::VR_ClipSizeOf(G->vr_at_wid, G->vr_at_rec.ofs ());
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = E(p)->weapon;
		t5 = (t1 + (E(p)->weapon2 * 0.0f)) == 0.0f;
	}
	t0 = t0 && t5;
	// p.currentammo, p.ammocounter, p.weaponclipsize, vr_at_rec.wi_clip));
	QBUILTIN(qb::sprintf, QSTR(60059, "%s stuck: the HUD shows its ammo (prop weapon %g, ammo type ..."), xWhat, main_, E(p)->currentammo, E(p)->ammocounter, E(p)->weaponclipsize, E(G->vr_at_rec)->wi_clip);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// bprint(sprintf("%s: hud probe: weapon %g clip %g\n", VR_AT_Name(), vr_at_wid, vr_at_rec.wi_clip));
	I(OFS_RETURN) = qc::VR_AT_Name();
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(60060, "%s: hud probe: weapon %g clip %g\n"), F(OFS_RETURN), G->vr_at_wid, E(G->vr_at_rec)->wi_clip));
	// localcmd("vr_flathud_report\n");
	QBUILTIN(qb::localcmd, QSTR(60061, "vr_flathud_report\n"));
	// };
}

// vr_attach_test.qc:298
void VR_AT_HeldProbe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_HeldProbe, 3);
	float t1;
	int c, ternary;
	// entity c = VR_Carry_Held(self, cVR_OffHand);
	c = qc::VR_Carry_Held(G->self.ofs (), G->cVR_OffHand);
	// bprint(sprintf("%s: held probe: the off hand carries %s\n", VR_AT_Name(), c != world ? c.classname : "nothing"));
	I(OFS_RETURN) = qc::VR_AT_Name();
	t1 = F(OFS_RETURN);
	if (c != G->world.ofs ())
	{
		ternary = E(c)->classname.id ();
	}
	else
	{
		ternary = QSTR(54842, "nothing");
	}
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(60062, "%s: held probe: the off hand carries %s\n"), t1, ternary));
	// localcmd("vr_held_report\n");
	QBUILTIN(qb::localcmd, QSTR(60063, "vr_held_report\n"));
	// };
}

// vr_attach_test.qc:305
void VR_AT_Trigger (float xOn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_Trigger, 2);
	int ternary;
	// if(vr_at_flat)
	if (G->vr_at_flat != 0.0f)
	{
		// localcmd(xOn ? "+attack\n" : "-attack\n");
		if (xOn != 0.0f)
		{
			ternary = QSTR(58719, "+attack\n");
		}
		else
		{
			ternary = QSTR(58720, "-attack\n");
		}
		QBUILTIN(qb::localcmd, ternary);
		// };
		return;
	}
	// localcmd(sprintf("vr_mock_button main trigger %g\n", xOn));
	QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(60014, "vr_mock_button main trigger %g\n"), xOn));
	// };
}

// vr_attach_test.qc:317
void VR_AT_HoldGrunt ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_HoldGrunt, 6);
	float t0, t1;
	glm::vec3 v0;
	// if((vr_at_s == 22 || vr_at_s == 23) && vr_et_m != world)
	t0 = (G->vr_at_s == 22.0f) || (G->vr_at_s == 23.0f);
	t1 = G->vr_et_m != G->world;
	if (t0 && t1)
	{
		// vr_at_push = max(vr_at_push, vlen([vr_et_m.velocity_x, vr_et_m.velocity_y, 0]));
		t1 = E(G->vr_et_m)->velocity.y;
		v0.x = E(G->vr_et_m)->velocity.x;
		v0.y = t1;
		v0.z = 0.0f;
		G->vr_at_push = qbi::max_(G->vr_at_push, qbi::vlen(v0));
	}
	// VR_PE_HoldStill();
	qc::VR_PE_HoldStill();
	// if(vr_et_m != world && vr_et_m.health > 0 && vr_et_m.health < 1000) // (low: a spawned grunt may stand at 4000, and a hit reads against it)
	t0 = G->vr_et_m != G->world;
	if (QI(t0))
	{
		t1 = E(G->vr_et_m)->health > 0.0f;
	}
	if ((t0 && t1) && E(G->vr_et_m)->health < 1000.0f)
	{
		// vr_et_m.health = VR_AT_HEALTH;
		Ent (G->vr_et_m).set (&qfields::health, G->VR_EF_HEALTH_);
	}
	// };
}

// vr_attach_test.qc:332
void VR_AT_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_Frame, 7);
	float t10 = F(77566); // (read before written on a path: the VM's slot)
	float t13 = F(77569); // (read before written on a path: the VM's slot)
	float t14 = F(77570); // (read before written on a path: the VM's slot)
	float t18 = F(77589); // (read before written on a path: the VM's slot)
	float t34 = F(85533); // (read before written on a path: the VM's slot)
	float u, h, hs, ternary_77506, ternary_77508, thrownStuck, ternary_77518, ternary_77519, hurt, ternary_77523, ternary_77524, ternary_77526, margin, ternary_77530, ternary_77531, ssgOpen, ternary_77534, left, t0, t1, t3, t4, t7, t8, t9, t19;
	int p, c, ternary, hr, dr, ternary_77509, thrownWhat, what, ternary_77521, ternary_77525, sw, ternary_77528, rd, what_77538, ternary_77539;
	glm::vec3 top, go, to, v0, v4, v7, v8, v10, v11;
	// entity p = self;
	p = G->self.ofs ();
	// float u = time - vr_at_t0;
	u = G->time - G->vr_at_t0;
	// float h = cVR_MainHand;
	h = G->TRUE_;
	// if(u > VR_ET_GIVEUP && vr_at_s != 99)
	if ((u > G->MOVETYPE_BOUNCE_) && (G->vr_at_s != 99.0f))
	{
		// VR_Test_Check(FALSE, sprintf("timed out: state %g/%g", vr_at_s, vr_et_s));
		QBUILTIN(qb::sprintf, QSTR(60064, "timed out: state %g/%g"), G->vr_at_s, G->vr_et_s);
		qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
		// VR_AT_To(99);
		qc::VR_AT_To(99.0f);
	}
	// VR_AT_HoldGrunt();
	qc::VR_AT_HoldGrunt();
	// if(vr_at_s == 0)
	if (G->vr_at_s == 0.0f)
	{
		// setorigin(p, vr_eh_home);
		QBUILTIN(qb::setorigin, p, G->vr_eh_home);
		// VRSetHandEmpty(p, cVR_OffHand);
		qc::VRSetHandEmpty(p, G->cVR_OffHand);
		// VRSetHandEmpty(p, cVR_MainHand);
		qc::VRSetHandEmpty(p, G->TRUE_);
		// localcmd("+grabmain\n+graboff\n");
		QBUILTIN(qb::localcmd, QSTR(60065, "+grabmain\n+graboff\n"));
		// VR_AT_To(1);
		qc::VR_AT_To(1.0f);
		// };
		return;
	}
	// else if(vr_at_s == 1 && u > 0.1 && VR_HandGrabUtil_IsHandGrabbing(p, h) && VR_HandGrabUtil_IsHandGrabbing(p, cVR_OffHand))
	t0 = (G->vr_at_s == 1.0f) && (u > 0.100000001f);
	if (QI(t0))
	{
		t10 = !(!(float)((int)E(p)->vrbits0 & (int)G->VR_ATT_DAGGER_));
		t13 = ((!(!(float)((int)E(p)->vrbits0 & (int)G->FL_CLIENT_))) * (h != G->cVR_OffHand)) + (t10 * (h == G->cVR_OffHand));
	}
	t0 = t0 && t13;
	if (QI(t0))
	{
		t9 = !(!(float)((int)E(p)->vrbits0 & (int)G->VR_ATT_DAGGER_));
		t10 = ((!(!(float)((int)E(p)->vrbits0 & (int)G->FL_CLIENT_))) * 0.0f) + t9;
	}
	if (t0 && t10)
	{
		// VR_AT_Give(WID_SHOTGUN, FALSE);
		qc::VR_AT_Give(4.0f, G->cVR_OffHand);
		// VR_AT_Attachment(cVR_OffHand);
		qc::VR_AT_Attachment(G->cVR_OffHand);
		// vr_at_count = vr_att_attached;
		G->vr_at_count = G->vr_att_attached;
		// vr_at_after = 3;
		G->vr_at_after = 3.0f;
		// VR_AT_To(2);
		qc::VR_AT_To(2.0f);
		// };
		return;
	}
	// else if(vr_at_s == 2 && u > 0.15 && VR_AT_Snap())
	t1 = u > 0.150000006f;
	t0 = (G->vr_at_s == 2.0f) && t1;
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VR_AT_Snap();
	}
	if (t0 && F(OFS_RETURN))
	{
		// VR_Test_Check(vr_at_rec.wi_attach == vr_at_kind && VR_AT_OffEmpty(p) && vr_att_attached == vr_at_count + 1,
		t0 = (E(G->vr_at_rec)->wi_attach == G->vr_at_kind && qc::VR_AT_OffEmpty(p)) && G->vr_att_attached == (G->vr_at_count + 1.0f);
		// sprintf("brought to the shotgun's mount, the bayonet snaps on (attach %g, after %g nudges)", vr_at_rec.wi_attach, vr_at_n));
		QBUILTIN(qb::sprintf, QSTR(60066, "brought to the shotgun's mount, the bayonet snaps on (attach..."), E(G->vr_at_rec)->wi_attach, G->vr_at_n);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT_To(vr_at_after);
		qc::VR_AT_To(G->vr_at_after);
		// };
		return;
	}
	// else if(vr_at_s == 2 && vr_at_n > VR_AT_SNAP_TRIES)
	if ((G->vr_at_s == 2.0f) && (G->vr_at_n > G->IID_ANTIGRAV_))
	{
		// VR_Test_Check(FALSE, sprintf("the attachment never snapped on (%.1f units off the mount)", VR_AT_SnapGap(p)));
		F(OFS_RETURN) = qc::VR_AT_SnapGap(p);
		QBUILTIN(qb::sprintf, QSTR(60067, "the attachment never snapped on (%.1f units off the mount)"), F(OFS_RETURN));
		qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
		// VR_AT_To(99);
		qc::VR_AT_To(99.0f);
		// };
		return;
	}
	// else if(vr_at_s == 3 && u > 0.2)
	if ((G->vr_at_s == 3.0f) && (u > 0.200000003f))
	{
		// VR_AT_TipCheck("the shotgun in the hand");
		qc::VR_AT_TipCheck(QSTR(60068, "the shotgun in the hand"));
		// localcmd("-graboff\nvr_mock_hand_aim off off\n");
		QBUILTIN(qb::localcmd, QSTR(60069, "-graboff\nvr_mock_hand_aim off off\n"));
		// VR_AT_To(4);
		qc::VR_AT_To(4.0f);
		// };
		return;
	}
	// else if(vr_at_s == 4 && u > 0.1)
	if ((G->vr_at_s == 4.0f) && (u > 0.100000001f))
	{
		// localcmd(sprintf("vr_mock_hand_to off %v\n", VR_Attach_HandPoint(p, h, vr_at_kind, 1)));
		QSETV(OFS_RETURN, qc::VR_Attach_HandPoint(p, h, G->vr_at_kind, 1.0f));
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(59450, "vr_mock_hand_to off %v\n"), QV(OFS_RETURN)));
		// VR_AT_To(5);
		qc::VR_AT_To(5.0f);
		// };
		return;
	}
	// else if(vr_at_s == 5 && u > 0.15)
	t1 = u > 0.150000006f;
	if ((G->vr_at_s == 5.0f) && t1)
	{
		// bprint("attach: the pull begins\n");
		QBUILTIN(qb::bprint, QSTR(60070, "attach: the pull begins\n"));
		// vr_at_count = vr_att_detached;
		G->vr_at_count = G->vr_att_detached;
		// localcmd("+graboff\n");
		QBUILTIN(qb::localcmd, QSTR(59093, "+graboff\n"));
		// VR_AT_To(60);
		qc::VR_AT_To(60.0f);
		// };
		return;
	}
	// else if(vr_at_s == 60 && (vr_att_detached > vr_at_count || u > 0.3))
	t0 = G->vr_at_s == 60.0f;
	if (QI(t0))
	{
		t1 = (G->vr_att_detached > G->vr_at_count) || (u > 0.300000012f);
	}
	if (t0 && t1)
	{
		// VR_Test_Check(vr_at_rec.wi_attach == vr_at_kind && vr_att_detached == vr_at_count,
		t0 = (E(G->vr_at_rec)->wi_attach == G->vr_at_kind) && (G->vr_att_detached == G->vr_at_count);
		// sprintf("the empty hand's grip at the mount alone leaves the bayonet on (attach %g)", vr_at_rec.wi_attach));
		QBUILTIN(qb::sprintf, QSTR(60071, "the empty hand's grip at the mount alone leaves the bayonet ..."), E(G->vr_at_rec)->wi_attach);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// localcmd("vr_mock_button off secondary 1\n");
		QBUILTIN(qb::localcmd, QSTR(60072, "vr_mock_button off secondary 1\n"));
		// VR_AT_To(6);
		qc::VR_AT_To(6.0f);
		// };
		return;
	}
	// else if(vr_at_s == 6 && (vr_att_detached > vr_at_count || u > 0.5))
	t0 = G->vr_at_s == 6.0f;
	if (QI(t0))
	{
		t1 = (G->vr_att_detached > G->vr_at_count) || (u > 0.5f);
	}
	if (t0 && t1)
	{
		// localcmd("vr_mock_button off secondary 0\n");
		QBUILTIN(qb::localcmd, QSTR(60073, "vr_mock_button off secondary 0\n"));
		// entity c = VR_Carry_Held(p, cVR_OffHand);
		c = qc::VR_Carry_Held(p, G->cVR_OffHand);
		// VR_Test_Check(vr_at_rec.wi_attach == 0 && VR_AT_OffHolds(p),
		t0 = E(G->vr_at_rec)->wi_attach == 0.0f && qc::VR_AT_OffHolds(p);
		// c != world ? c.classname : "nothing", VRGetEntWeapon(p, cVR_OffHand)));
		if (c != G->world.ofs ())
		{
			ternary = E(c)->classname.id ();
		}
		else
		{
			ternary = QSTR(54842, "nothing");
		}
		t3 = E(p)->weapon2;
		QBUILTIN(qb::sprintf, QSTR(60074, "gripping at the mount, its B/Y pulls it off into that hand (..."), E(G->vr_at_rec)->wi_attach, ternary, (E(p)->weapon * 0.0f) + t3);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT_To(7);
		qc::VR_AT_To(7.0f);
		// };
		return;
	}
	// else if(vr_at_s == 7 && u > 0.3)
	if ((G->vr_at_s == 7.0f) && (u > 0.300000012f))
	{
		// bprint("attach: the pull ends\n");
		QBUILTIN(qb::bprint, QSTR(60075, "attach: the pull ends\n"));
		// VR_AT_HeldProbe();
		qc::VR_AT_HeldProbe();
		// VR_Test_Check(vr_at_rec.wi_attach == 0, "held at the mount just after the pull, it doesn't snap straight back on");
		qc::VR_Test_Check(float(E(G->vr_at_rec)->wi_attach == 0.0f), QSTR(60076, "held at the mount just after the pull, it doesn't snap strai..."));
		// localcmd("vr_mock_hand_to off by 0 0 -16\n"); // (taken away from the mount first: then it may go on again)
		QBUILTIN(qb::localcmd, QSTR(60077, "vr_mock_hand_to off by 0 0 -16\n"));
		// VR_AT_To(70);
		qc::VR_AT_To(70.0f);
		// };
		return;
	}
	// else if(vr_at_s == 70 && u > 0.3)
	if ((G->vr_at_s == 70.0f) && (u > 0.300000012f))
	{
		// vr_at_count = vr_att_attached;
		G->vr_at_count = G->vr_att_attached;
		// vr_at_after = 8;
		G->vr_at_after = 8.0f;
		// VR_AT_To(2); // (on again)
		qc::VR_AT_To(2.0f);
		// };
		return;
	}
	// else if(vr_at_s == 8 && u > 0.1)
	if ((G->vr_at_s == 8.0f) && (u > 0.100000001f))
	{
		// float hs = QVR_HS_RIGHT_HIP_HOLSTER;
		hs = G->QVR_HS_RIGHT_HIP_HOLSTER_;
		// setHolsterWeapon(hs, WID_FIST); // (empty: the map's start may have put a gun there)
		qc::setHolsterWeapon(hs, 0.0f);
		// setHolsterWeaponModel(hs, WeaponIdToModel(WID_FIST, 0));
		I(OFS_RETURN) = qc::WeaponIdToModel(0.0f, 0.0f);
		qc::setHolsterWeaponModel(hs, QI(F(OFS_RETURN)));
		// setHolsterWeaponFlags(hs, 0);
		qc::setHolsterWeaponFlags(hs, 0.0f);
		// VRSetEntHolsterWeaponInst(p, hs, world);
		qc::VRSetEntHolsterWeaponInst(p, hs, G->world.ofs ());
		// VRLetGoAtHolster(p, h, hs, WID_SHOTGUN, 0, TRUE);
		qc::VRLetGoAtHolster(p, h, hs, 4.0f, 0.0f, G->TRUE_);
		// entity hr = VRGetEntHolsterWeaponInst(p, hs);
		hr = qc::VRGetEntHolsterWeaponInst(p, hs);
		// VR_Test_Check(getHolsterWeapon(hs) == WID_SHOTGUN && hr == vr_at_rec && hr.wi_attach == vr_at_kind,
		t0 = qc::getHolsterWeapon(hs) == 4.0f;
		t4 = hr == G->vr_at_rec.ofs ();
		t0 = t0 && t4;
		if (QI(t0))
		{
			t4 = E(hr)->wi_attach == G->vr_at_kind;
		}
		t0 = t0 && t4;
		// sprintf("holstered: the same record, the bayonet on it (attach %g)", hr != world ? hr.wi_attach : -1));
		if (hr != G->world.ofs ())
		{
			ternary_77506 = E(hr)->wi_attach;
		}
		else
		{
			ternary_77506 = -1.0f;
		}
		QBUILTIN(qb::sprintf, QSTR(60078, "holstered: the same record, the bayonet on it (attach %g)"), ternary_77506);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VRDrawHolsterWeapon(p, h, hs);
		qc::VRDrawHolsterWeapon(p, h, hs);
		// entity dr = VRGetEntWeaponInst(p, h);
		dr = qc::VRGetEntWeaponInst(p, h);
		// VR_Test_Check(VRGetEntWeapon(p, h) == WID_SHOTGUN && dr == vr_at_rec && dr.wi_attach == vr_at_kind,
		t7 = ((E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand))) == 4.0f;
		t8 = dr == G->vr_at_rec.ofs ();
		t7 = (t7 && t8) && E(dr)->wi_attach == G->vr_at_kind;
		// sprintf("drawn again: the bayonet on it (attach %g)", dr != world ? dr.wi_attach : -1));
		t8 = dr != G->world.ofs ();
		if (QI(t8))
		{
			ternary_77508 = E(dr)->wi_attach;
		}
		else
		{
			ternary_77508 = -1.0f;
		}
		QBUILTIN(qb::sprintf, QSTR(60079, "drawn again: the bayonet on it (attach %g)"), ternary_77508);
		qc::VR_Test_Check(t7, QI(F(OFS_RETURN)));
		// VRLetGoAtHolster(p, h, hs, WID_SHOTGUN, 0, TRUE);
		qc::VRLetGoAtHolster(p, h, hs, 4.0f, 0.0f, G->TRUE_);
		// VR_FlatHolster_Drop(hs);
		qc::VR_FlatHolster_Drop(hs);
		// vr_at_w = VR_AT_Lying(vr_at_rec);
		G->vr_at_w = Ent (qc::VR_AT_Lying(G->vr_at_rec.ofs ()));
		// VR_Test_Check(vr_at_w != world && vr_at_rec.wi_attach == vr_at_kind, sprintf("dropped: lying with its record, the bayonet on it (%s)",
		t7 = G->vr_at_w != G->world && E(G->vr_at_rec)->wi_attach == G->vr_at_kind;
		// vr_at_w != world ? "lying" : "not found"));
		if (G->vr_at_w != G->world)
		{
			ternary_77509 = QSTR(58570, "lying");
		}
		else
		{
			ternary_77509 = QSTR(58826, "not found");
		}
		QBUILTIN(qb::sprintf, QSTR(60080, "dropped: lying with its record, the bayonet on it (%s)"), ternary_77509);
		qc::VR_Test_Check(t7, QI(F(OFS_RETURN)));
		// localcmd("-grabmain\n");
		QBUILTIN(qb::localcmd, QSTR(59186, "-grabmain\n"));
		// VR_AT_To(9);
		qc::VR_AT_To(9.0f);
		// };
		return;
	}
	// else if(vr_at_s == 9 && u > 1)
	t8 = u > 1.0f;
	if ((G->vr_at_s == 9.0f) && t8)
	{
		// vr_at_n = 0;
		G->vr_at_n = 0.0f;
		// VR_AT_To(10);
		qc::VR_AT_To(10.0f);
		// };
		return;
	}
	// else if(vr_at_s == 10)
	if (G->vr_at_s == 10.0f)
	{
		// vr_at_n = vr_at_n + 1;
		G->vr_at_n = G->vr_at_n + 1.0f;
		// if(vr_at_n % 3 == 1)
		t7 = qc::mod(G->vr_at_n, 3.0f) == 1.0f;
		if (QI(t7))
		{
			// if(vr_at_kind == VR_ATT_DAGGER && vr_at_w != world)
			if ((G->vr_at_kind == G->VR_ATT_DAGGER_) && (G->vr_at_w != G->world))
			{
				// if(vr_at_n == 1) // (it rolled further off: the player stepped up to it, the mock's arm being short)
				if (G->vr_at_n == 1.0f)
				{
					// setorigin(p, [vr_at_w.origin_x, vr_at_w.origin_y - 30, p.origin_z]);
					v0.x = E(G->vr_at_w)->origin.x;
					v0.y = E(G->vr_at_w)->origin.y - 30.0f;
					v0.z = E(p)->origin.z;
					QBUILTIN(qb::setorigin, p, v0);
				}
				// vector top = (vr_at_w.absmin + vr_at_w.absmax) * 0.5;
				top = (E(G->vr_at_w)->absmin + E(G->vr_at_w)->absmax) * 0.5f;
				// top_z = vr_at_w.absmax_z + 1;
				top.z = E(G->vr_at_w)->absmax.z + 1.0f;
				// localcmd(sprintf("vr_mock_hand_to main %v\n", top));
				QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(58884, "vr_mock_hand_to main %v\n"), top));
				// else
				// localcmd("vr_mock_hand_to main weaponpalm 0.5\n");
			}
			else
			{
				QBUILTIN(qb::localcmd, QSTR(60081, "vr_mock_hand_to main weaponpalm 0.5\n"));
				// if(vr_at_n >= 12)
			}
		}
		if (!(G->vr_at_n >= 12.0f)) goto s311995;
		// localcmd("vr_test_handcontact 1 1\n+grabmain\n");
		QBUILTIN(qb::localcmd, QSTR(60082, "vr_test_handcontact 1 1\n+grabmain\n"));
		// VR_AT_To(11);
		qc::VR_AT_To(11.0f);
		// };
		return;
	}
	// else if(vr_at_s == 11 && VRGetEntWeaponInst(p, h) != vr_at_rec && u <= 1)
	t7 = G->vr_at_s == 11.0f;
	if (QI(t7))
	{
		I(OFS_RETURN) = qc::VRGetEntWeaponInst(p, h);
		t8 = I(OFS_RETURN) != G->vr_at_rec.ofs ();
	}
	t7 = t7 && t8;
	t8 = u <= 1.0f;
	if (t7 && t8)
	{
		// vr_at_n = vr_at_n + 1; // (waiting for the press's take)
		G->vr_at_n = G->vr_at_n + 1.0f;
		// };
		return;
	}
	// else if(vr_at_s == 11)
	if (G->vr_at_s == 11.0f)
	{
		// if(vr_at_w != world && VRGetEntWeaponInst(p, h) != vr_at_rec)
		t7 = G->vr_at_w != G->world;
		if (QI(t7))
		{
			I(OFS_RETURN) = qc::VRGetEntWeaponInst(p, h);
			t8 = I(OFS_RETURN) != G->vr_at_rec.ofs ();
		}
		if (t7 && t8)
		{
			// vr_at_w.absmin, vr_at_w.absmax, VRGetEntHandPos(p, h), vlen(VRGetEntHandPos(p, h) - vr_at_w.origin)));
			v4 = (E(p)->handpos * float(h != G->cVR_OffHand)) + (E(p)->offhandpos * float(h == G->cVR_OffHand));
			v8 = (E(p)->handpos * float(h != G->cVR_OffHand)) + (E(p)->offhandpos * float(h == G->cVR_OffHand));
			F(OFS_RETURN) = qbi::vlen(v8 - E(G->vr_at_w)->origin);
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(60083, "attach: pick-up missed: gun at %v angles %v box %v %v, hand ..."), E(G->vr_at_w)->origin, E(G->vr_at_w)->angles, E(G->vr_at_w)->absmin, E(G->vr_at_w)->absmax, v4, F(OFS_RETURN)));
		}
		// VR_Test_Check(VRGetEntWeaponInst(p, h) == vr_at_rec && vr_at_rec.wi_attach == vr_at_kind,
		I(OFS_RETURN) = qc::VRGetEntWeaponInst(p, h);
		t9 = I(OFS_RETURN) == G->vr_at_rec.ofs ();
		if (QI(t9))
		{
			t10 = E(G->vr_at_rec)->wi_attach == G->vr_at_kind;
		}
		t9 = t9 && t10;
		// sprintf("picked up by the hand: the same record, the bayonet on it (weapon %g)", VRGetEntWeapon(p, h)));
		QBUILTIN(qb::sprintf, QSTR(60084, "picked up by the hand: the same record, the bayonet on it (w..."), (E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand)));
		qc::VR_Test_Check(t9, QI(F(OFS_RETURN)));
		// localcmd("vr_test_handcontact 1 0\n");
		QBUILTIN(qb::localcmd, QSTR(60085, "vr_test_handcontact 1 0\n"));
		// setorigin(p, vr_eh_home - '0 160 0');
		QBUILTIN(qb::setorigin, p, G->vr_eh_home - glm::vec3(0.0f, 160.0f, 0.0f));
		// vr_et_m = VR_ET_Grunt(80);
		G->vr_et_m = Ent (qc::VR_ET_Grunt(80.0f));
		// makevectors('0 1 0' * p.v_viewangle_y);
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->v_viewangle.y);
		// vector go = normalize(VR_ET_Chest(vr_et_m) - (p.origin + '0 0 16'));
		QSETV(OFS_RETURN, qc::VR_ET_Chest(G->vr_et_m.ofs ()));
		go = qbi::normalize(QV(OFS_RETURN) - (E(p)->origin + glm::vec3(0.0f, 0.0f, 16.0f)));
		// VRSetHandEmpty(p, h);
		qc::VRSetHandEmpty(p, h);
		// vr_at_w = CreateThrownWeapon(p, WID_SHOTGUN, 0, vr_at_rec, p.origin + '0 0 16' + go * 24, vectoangles(go), go * 900, '0 0 0',
		v4 = (E(p)->origin + glm::vec3(0.0f, 0.0f, 16.0f)) + (go * 24.0f);
		QBUILTIN(qb::vectoangles, go);
		v7 = go * 900.0f;
		// FALSE, TRUE, WeaponIdToThrowDamage(WID_SHOTGUN));
		v8 = QV(OFS_RETURN);
		F(OFS_RETURN) = qc::WeaponIdToThrowDamage(4.0f);
		F(54559) = G->cVR_OffHand;
		F(54562) = G->TRUE_;
		F(54605) = F(OFS_RETURN);
		G->vr_at_w = Ent (QCALLI(qc::CreateThrownWeapon, p, 4.0f, 0.0f, G->vr_at_rec, v4, v8, v7, glm::vec3(0.0f, 0.0f, 0.0f)));
		// VR_AT_To(12);
		qc::VR_AT_To(12.0f);
		// };
		return;
	}
	// else if(vr_at_s == 12 && (vr_at_w == world || vr_at_w.vr_stick_kind != 0 || u > 1.5))
	t9 = G->vr_at_s == 12.0f;
	if (QI(t9))
	{
		t14 = G->vr_at_w == G->world || E(G->vr_at_w)->vr_stick_kind != 0.0f;
		t14 = t14 || (u > 1.5f);
	}
	if (t9 && t14)
	{
		// float thrownStuck = vr_at_w != world && VR_AxeStick_IsStuck(vr_at_w) && vr_at_w.vr_stick_embed == AXESTICK_POINT &&
		t9 = G->vr_at_w != G->world && qc::VR_AxeStick_IsStuck(G->vr_at_w.ofs ());
		if (QI(t9))
		{
			t14 = E(G->vr_at_w)->vr_stick_embed == G->TRUE_;
		}
		t9 = t9 && t14;
		if (QI(t9))
		{
			// vr_at_w.weaponinst == vr_at_rec && vr_at_rec.wi_attach == vr_at_kind;
			t14 = E(G->vr_at_w)->weaponinst == G->vr_at_rec;
		}
		t9 = t9 && t14;
		if (QI(t9))
		{
			t14 = E(G->vr_at_rec)->wi_attach == G->vr_at_kind;
		}
		thrownStuck = t9 && t14;
		// vr_at_w != world ? vr_at_w.vr_stick_kind : -1, vr_at_w != world ? vr_at_w.vr_stick_embed : -1);
		if (G->vr_at_w != G->world)
		{
			ternary_77518 = E(G->vr_at_w)->vr_stick_kind;
		}
		else
		{
			ternary_77518 = -1.0f;
		}
		if (G->vr_at_w != G->world)
		{
			ternary_77519 = E(G->vr_at_w)->vr_stick_embed;
		}
		else
		{
			ternary_77519 = -1.0f;
		}
		thrownWhat = QBUILTINI(qb::sprintf, QSTR(60089, "thrown point first: stuck by the bayonet's point, the bayone..."), ternary_77518, ternary_77519);
		// VR_Test_Check(thrownStuck, thrownWhat); // (its Box3D body has the bayonet's hull: vr_box3d_mesh.cpp attachmentHull)
		qc::VR_Test_Check(thrownStuck, thrownWhat);
		// if(vr_at_w != world)
		if (G->vr_at_w != G->world)
		{
			// remove(vr_at_w);
			QBUILTIN(qb::remove, G->vr_at_w);
		}
		// if(vr_et_m != world)
		if (G->vr_et_m != G->world)
		{
			// remove(vr_et_m);
			QBUILTIN(qb::remove, G->vr_et_m);
			// vr_et_m = world;
			G->vr_et_m = G->world;
		}
		// vr_at_wid = WID_SHOTGUN;
		G->vr_at_wid = 4.0f;
		// localcmd("-graboff\n"); // (the stabs one-handed: the off hand resting by the gun takes no two-handed grip on it)
		QBUILTIN(qb::localcmd, QSTR(59096, "-graboff\n"));
		// VR_ET_To(0);
		qc::VR_ET_To(0.0f);
		// (the dagger's mount: its tip reaches less far than the bayonet's; the grunt stands nearer for the stabs)
		if (G->vr_at_kind == G->VR_ATT_DAGGER_)
		{
			G->vr_eh_ahead = 40.0f;
		}
		// VR_AT_To(20);
		qc::VR_AT_To(20.0f);
		// };
		return;
	}
	// else if(vr_at_s == 20)
	if (G->vr_at_s == 20.0f)
	{
		// if(vr_et_s == 2 && VRGetEntWeapon(p, h) == vr_at_wid && VRGetEntWeaponInst(p, h).wi_attach == 0)
		t9 = G->vr_et_s == 2.0f;
		if (QI(t9))
		{
			t18 = ((E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand))) == G->vr_at_wid;
		}
		t9 = t9 && t18;
		if (QI(t9))
		{
			t18 = E(qc::VRGetEntWeaponInst(p, h))->wi_attach;
			t18 = t18 == 0.0f;
		}
		if (t9 && t18)
		{
			// VR_AT_Give(vr_at_wid, TRUE); // (VR_EH_Blow's gun: its bayonet on before the aim lays its line)
			qc::VR_AT_Give(G->vr_at_wid, G->TRUE_);
			// vr_et_m.health = VR_AT_HEALTH;
			Ent (G->vr_et_m).set (&qfields::health, G->VR_EF_HEALTH_);
			// vr_at_health = VR_AT_HEALTH;
			G->vr_at_health = G->VR_EF_HEALTH_;
		}
		// if(VR_EH_Blow(vr_at_wid, 5, 0, FALSE, time - vr_et_t0))
		t9 = qc::VR_EH_Blow(G->vr_at_wid, 5.0f, 0.0f, G->cVR_OffHand, G->time - G->vr_et_t0) != 0.0f;
		if (!QI(t9)) goto s311995;
		// vr_at_w = VR_EH_Blade();
		G->vr_at_w = Ent (qc::VR_EH_Blade());
		// string what = vr_at_wid == WID_SHOTGUN ? "the shotgun" : "the super shotgun";
		if (G->vr_at_wid == 4.0f)
		{
			ternary_77521 = QSTR(60090, "the shotgun");
		}
		else
		{
			ternary_77521 = QSTR(60091, "the super shotgun");
		}
		what = ternary_77521;
		// float hurt = vr_et_m != world ? vr_at_health - vr_et_m.health : 0;
		if (G->vr_et_m != G->world)
		{
			ternary_77523 = G->vr_at_health - E(G->vr_et_m)->health;
		}
		else
		{
			ternary_77523 = 0.0f;
		}
		hurt = ternary_77523;
		// VR_Test_Check(vr_at_w != world && hurt > 0 && vr_at_w.vr_stick_embed == AXESTICK_POINT,
		t18 = hurt > 0.0f;
		t9 = ((G->vr_at_w != G->world) && t18) && E(G->vr_at_w)->vr_stick_embed == G->TRUE_;
		// vr_at_w != world ? vr_at_w.vr_stick_embed : -1));
		t18 = G->vr_at_w != G->world;
		if (QI(t18))
		{
			ternary_77524 = E(G->vr_at_w)->vr_stick_embed;
		}
		else
		{
			ternary_77524 = -1.0f;
		}
		QBUILTIN(qb::sprintf, QSTR(60092, "%s stabbed with its bayonet: the grunt hurt (%g) and the gun..."), what, hurt, ternary_77524);
		qc::VR_Test_Check(t9, QI(F(OFS_RETURN)));
		// VR_Test_Check(vr_at_w != world && vr_at_w.weaponinst.wi_attach == vr_at_kind && VR_PropFire_Held(p, h) == vr_at_w,
		t9 = G->vr_at_w != G->world;
		if (QI(t9))
		{
			t18 = E(E(G->vr_at_w)->weaponinst)->wi_attach == G->vr_at_kind;
		}
		t9 = t9 && t18;
		if (QI(t9))
		{
			I(OFS_RETURN) = qc::VR_PropFire_Held(p, h);
			t18 = I(OFS_RETURN) == G->vr_at_w.ofs ();
		}
		t9 = t9 && t18;
		// sprintf("%s stuck: the bayonet on it, its hand drives it", what));
		QBUILTIN(qb::sprintf, QSTR(60093, "%s stuck: the bayonet on it, its hand drives it"), what);
		qc::VR_Test_Check(t9, QI(F(OFS_RETURN)));
		// if(vr_at_w == world)
		if (G->vr_at_w == G->world)
		{
			// VR_AT_To(29);
			qc::VR_AT_To(29.0f);
			// else
			goto s311995;
		}
		// VR_AT_To(21);
		qc::VR_AT_To(21.0f);
		// };
		return;
	}
	// else if(vr_at_s == 21 && u > 0.2)
	t18 = u > 0.200000003f;
	if ((G->vr_at_s == 21.0f) && t18)
	{
		// VR_AT_HudCheck(vr_at_wid == WID_SHOTGUN ? "the shotgun" : "the super shotgun");
		if (G->vr_at_wid == 4.0f)
		{
			ternary_77525 = QSTR(60090, "the shotgun");
		}
		else
		{
			ternary_77525 = QSTR(60091, "the super shotgun");
		}
		qc::VR_AT_HudCheck(ternary_77525);
		// vr_at_count = vr_pfire_shots;
		G->vr_at_count = G->vr_pfire_shots;
		// vr_at_health = vr_et_m != world ? vr_et_m.health : 0;
		if (G->vr_et_m != G->world)
		{
			ternary_77526 = E(G->vr_et_m)->health;
		}
		else
		{
			ternary_77526 = 0.0f;
		}
		G->vr_at_health = ternary_77526;
		// vr_at_push = 0;
		G->vr_at_push = 0.0f;
		// VRSetAttackFinished(h, 0);
		qc::VRSetAttackFinished(h, 0.0f);
		// VR_AT_Trigger(TRUE);
		qc::VR_AT_Trigger(G->TRUE_);
		// VR_AT_To(22);
		qc::VR_AT_To(22.0f);
		// };
		return;
	}
	// else if(vr_at_s == 22 && (vr_pfire_shots != vr_at_count || u > 0.5))
	t9 = G->vr_at_s == 22.0f;
	if (QI(t9))
	{
		t18 = (G->vr_pfire_shots != G->vr_at_count) || (u > 0.5f);
	}
	if (t9 && t18)
	{
		// VR_AT_Trigger(FALSE);
		qc::VR_AT_Trigger(G->cVR_OffHand);
		// VR_AT_To(23);
		qc::VR_AT_To(23.0f);
		// };
		return;
	}
	// else if(vr_at_s == 23 && u > 0.1)
	t18 = u > 0.100000001f;
	if ((G->vr_at_s == 23.0f) && t18)
	{
		// string sw = vr_at_wid == WID_SHOTGUN ? "the shotgun" : "the super shotgun";
		if (G->vr_at_wid == 4.0f)
		{
			ternary_77528 = QSTR(60090, "the shotgun");
		}
		else
		{
			ternary_77528 = QSTR(60091, "the super shotgun");
		}
		sw = ternary_77528;
		// VR_AT_ShotCheck(sw);
		qc::VR_AT_ShotCheck(sw);
		// VR_Test_Check(vr_at_push <= VR_AT_SHOT_PUSH, sprintf("%s stuck: its shot barely shoves the grunt it is in (%.0f u/s, at most %g)",
		t9 = G->vr_at_push <= G->VR_MELEE_TIPJUMP_;
		// sw, vr_at_push, VR_AT_SHOT_PUSH));
		QBUILTIN(qb::sprintf, QSTR(60094, "%s stuck: its shot barely shoves the grunt it is in (%.0f u/..."), sw, G->vr_at_push, G->VR_MELEE_TIPJUMP_);
		qc::VR_Test_Check(t9, QI(F(OFS_RETURN)));
		// float margin = vr_at_w != world ? VR_Embed_FireMargin(vr_at_w) : -1;
		if (G->vr_at_w != G->world)
		{
			t9 = qc::VR_Embed_FireMargin(G->vr_at_w.ofs ());
			ternary_77530 = t9;
		}
		else
		{
			ternary_77530 = -1.0f;
		}
		margin = ternary_77530;
		// VR_Test_Check(margin == max(0, cvar_hget(cvarh_vr_embed_fire_letgo)) && VR_PropFire_Held(p, h) == vr_at_w,
		t9 = margin == qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_embed_fire_letgo));
		if (QI(t9))
		{
			I(OFS_RETURN) = qc::VR_PropFire_Held(p, h);
			t18 = I(OFS_RETURN) == G->vr_at_w.ofs ();
		}
		t9 = t9 && t18;
		// sprintf("%s stuck and fired: its hand still on it, with %g cm more to let go", sw, margin));
		QBUILTIN(qb::sprintf, QSTR(60095, "%s stuck and fired: its hand still on it, with %g cm more to..."), sw, margin);
		qc::VR_Test_Check(t9, QI(F(OFS_RETURN)));
		// localcmd("+graboff\n"); // (the off hand's grip again: it holds the round it brings)
		QBUILTIN(qb::localcmd, QSTR(59093, "+graboff\n"));
		// VR_AT_To((vr_at_w != world && VR_Reload_Immersive()) ? 24 : 29);
		t9 = G->vr_at_w != G->world;
		if (QI(t9))
		{
			F(OFS_RETURN) = qc::VR_Reload_Immersive();
		}
		if (t9 && F(OFS_RETURN))
		{
			ternary_77531 = 24.0f;
		}
		else
		{
			ternary_77531 = 29.0f;
		}
		qc::VR_AT_To(ternary_77531);
		// };
		return;
	}
	// else if(vr_at_s == 24 && u > 0.1)
	t18 = u > 0.100000001f;
	if ((G->vr_at_s == 24.0f) && t18)
	{
		// if(vr_at_wid == WID_SUPER_SHOTGUN && !(vr_at_w.weaponflags & QVR_WPNFLAG_SSG_OPEN))
		t9 = G->vr_at_wid == 5.0f;
		if (QI(t9))
		{
			t18 = !(float)((int)E(G->vr_at_w)->weaponflags & (int)G->FL_MONSTER_);
		}
		if (t9 && t18)
		{
			// localcmd("vr_mock_button main secondary 1\n");
			QBUILTIN(qb::localcmd, QSTR(60096, "vr_mock_button main secondary 1\n"));
			// VR_AT_To(25);
			qc::VR_AT_To(25.0f);
			// else
			goto s311995;
		}
		// VR_AT_To(26);
		qc::VR_AT_To(26.0f);
		// };
		return;
	}
	// else if(vr_at_s == 25 && ((vr_at_w.weaponflags & QVR_WPNFLAG_SSG_OPEN) || u > 0.5))
	t9 = G->vr_at_s == 25.0f;
	if (QI(t9))
	{
		t18 = (float)((int)E(G->vr_at_w)->weaponflags & (int)G->FL_MONSTER_);
		t18 = t18 || (u > 0.5f);
	}
	if (t9 && t18)
	{
		// localcmd("vr_mock_button main secondary 0\n");
		QBUILTIN(qb::localcmd, QSTR(60097, "vr_mock_button main secondary 0\n"));
		// VR_Test_Check(vr_at_w.weaponflags & QVR_WPNFLAG_SSG_OPEN, sprintf("the super shotgun stuck: broken open where it is by "
		t9 = (float)((int)E(G->vr_at_w)->weaponflags & (int)G->FL_MONSTER_);
		// "its B (flags %g, still stuck %g)", vr_at_w.weaponflags, VR_AxeStick_IsStuck(vr_at_w)));
		F(OFS_RETURN) = qc::VR_AxeStick_IsStuck(G->vr_at_w.ofs ());
		QBUILTIN(qb::sprintf, QSTR(60098, "the super shotgun stuck: broken open where it is by its B (f..."), E(G->vr_at_w)->weaponflags, F(OFS_RETURN));
		qc::VR_Test_Check(t9, QI(F(OFS_RETURN)));
		// VR_AT_To(26);
		qc::VR_AT_To(26.0f);
		// };
		return;
	}
	// else if(vr_at_s == 26 && u > 0.4)
	t18 = u > 0.400000006f;
	if ((G->vr_at_s == 26.0f) && t18)
	{
		// vr_at_count = vr_at_w.weaponinst.wi_clip;
		G->vr_at_count = E(E(G->vr_at_w)->weaponinst)->wi_clip;
		// if(VR_Carry_Held(p, cVR_OffHand) == world)
		I(OFS_RETURN) = qc::VR_Carry_Held(p, G->cVR_OffHand);
		if (I(OFS_RETURN) == G->world.ofs ())
		{
			// VR_Reload_Take(cVR_OffHand);
			qc::VR_Reload_Take(G->cVR_OffHand);
		}
		// vr_at_n = 0;
		G->vr_at_n = 0.0f;
		// VR_AT_To(27);
		qc::VR_AT_To(27.0f);
		// };
		return;
	}
	// else if(vr_at_s == 27 && vr_at_w.weaponinst.wi_clip == vr_at_count && u < 1.5)
	t9 = G->vr_at_s == 27.0f && E(E(G->vr_at_w)->weaponinst)->wi_clip == G->vr_at_count;
	t18 = u < 1.5f;
	if (t9 && t18)
	{
		// vr_at_n = vr_at_n + 1;
		G->vr_at_n = G->vr_at_n + 1.0f;
		// entity rd = VR_Carry_Held(p, cVR_OffHand);
		rd = qc::VR_Carry_Held(p, G->cVR_OffHand);
		// float ssgOpen = vr_at_wid == WID_SUPER_SHOTGUN && (vr_at_w.weaponflags & QVR_WPNFLAG_SSG_OPEN);
		t9 = G->vr_at_wid == 5.0f;
		if (QI(t9))
		{
			t18 = (float)((int)E(G->vr_at_w)->weaponflags & (int)G->FL_MONSTER_);
		}
		ssgOpen = t9 && t18;
		// if(vr_at_n % 3 == 1 && rd != world && loadportof(vr_at_w, ssgOpen ? cvar_hget(cvarh_vr_reload_ssg_open_angle) : 0))
		t9 = qc::mod(G->vr_at_n, 3.0f) == 1.0f;
		t9 = t9 && (rd != G->world.ofs ());
		if (QI(t9))
		{
			if (ssgOpen != 0.0f)
			{
				t18 = qbi::cvar_hget(G->cvarh_vr_reload_ssg_open_angle);
				ternary_77534 = t18;
			}
			else
			{
				ternary_77534 = 0.0f;
			}
			QBUILTIN(qb::loadportof, G->vr_at_w, ternary_77534);
		}
		if (!(t9 && F(OFS_RETURN))) goto s311995;
		// vector to = vr_at_w.loadportpos + (VRGetEntHandPos(p, cVR_OffHand) - VR_Reload_RoundRef(rd));
		v4 = E(G->vr_at_w)->loadportpos;
		v10 = (E(p)->handpos * 0.0f) + (E(p)->offhandpos * 1.0f);
		v11 = v10 - qc::VR_Reload_RoundRef(rd);
		to = v4 + v11;
		// localcmd(sprintf("vr_mock_hand_to off %g %g %g\n", to_x, to_y, to_z));
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(60099, "vr_mock_hand_to off %g %g %g\n"), to.x, to.y, to.z));
		// };
		return;
	}
	// else if(vr_at_s == 27)
	if (G->vr_at_s == 27.0f)
	{
		// string what = vr_at_wid == WID_SHOTGUN ? "the shotgun" : "the super shotgun";
		if (G->vr_at_wid == 4.0f)
		{
			ternary_77539 = QSTR(60090, "the shotgun");
		}
		else
		{
			ternary_77539 = QSTR(60091, "the super shotgun");
		}
		what_77538 = ternary_77539;
		// VR_Test_Check(vr_at_w.weaponinst.wi_clip > vr_at_count && VR_AxeStick_IsStuck(vr_at_w) && VR_PropFire_Held(p, h) == vr_at_w,
		t9 = E(E(G->vr_at_w)->weaponinst)->wi_clip > G->vr_at_count && qc::VR_AxeStick_IsStuck(G->vr_at_w.ofs ());
		if (QI(t9))
		{
			I(OFS_RETURN) = qc::VR_PropFire_Held(p, h);
			t18 = I(OFS_RETURN) == G->vr_at_w.ofs ();
		}
		t9 = t9 && t18;
		// vr_at_count, vr_at_w.weaponinst.wi_clip, VR_AxeStick_IsStuck(vr_at_w), VR_PropFire_Held(p, h) == vr_at_w));
		t18 = E(G->vr_at_w)->weaponinst.bits ();
		F(OFS_RETURN) = qc::VR_AxeStick_IsStuck(G->vr_at_w.ofs ());
		t19 = F(OFS_RETURN);
		I(OFS_RETURN) = qc::VR_PropFire_Held(p, h);
		QBUILTIN(qb::sprintf, QSTR(60100, "%s stuck: the off hand's round goes in where it is (clip %g ..."), what_77538, G->vr_at_count, E(QI(t18))->wi_clip, t19, float(I(OFS_RETURN) == G->vr_at_w.ofs ()));
		qc::VR_Test_Check(t9, QI(F(OFS_RETURN)));
		// if(VR_Carry_Held(p, cVR_OffHand) != world && VR_Reload_IsRound(VR_Carry_Held(p, cVR_OffHand)))
		I(OFS_RETURN) = qc::VR_Carry_Held(p, G->cVR_OffHand);
		t9 = I(OFS_RETURN) != G->world.ofs ();
		if (QI(t9))
		{
			F(OFS_RETURN) = qc::VR_Reload_IsRound(QI(QF(qc::VR_Carry_Held(p, G->cVR_OffHand))));
		}
		if (t9 && F(OFS_RETURN))
		{
			// VR_Reload_Refund(p, VR_Carry_Held(p, cVR_OffHand), cVR_OffHand); // (a pair's other shell)
			I(OFS_RETURN) = qc::VR_Carry_Held(p, G->cVR_OffHand);
			qc::VR_Reload_Refund(p, QI(F(OFS_RETURN)), G->cVR_OffHand);
		}
		// localcmd("vr_mock_hand off -0.15 1.2 -0.45 70 0 0\n");
		QBUILTIN(qb::localcmd, QSTR(60101, "vr_mock_hand off -0.15 1.2 -0.45 70 0 0\n"));
		// VR_AT_To(29);
		qc::VR_AT_To(29.0f);
		// };
		return;
	}
	// else if(vr_at_s == 29)
	if (G->vr_at_s == 29.0f)
	{
		// VR_EH_NextCase(); // (lets go of it, the hand emptied, the grunt cleared)
		qc::VR_EH_NextCase();
		// if(vr_at_wid == WID_SHOTGUN)
		if (G->vr_at_wid == 4.0f)
		{
			// vr_at_wid = WID_SUPER_SHOTGUN;
			G->vr_at_wid = 5.0f;
			// localcmd("-graboff\n");
			QBUILTIN(qb::localcmd, QSTR(59096, "-graboff\n"));
			// VR_ET_To(0);
			qc::VR_ET_To(0.0f);
			// VR_AT_To(20);
			qc::VR_AT_To(20.0f);
			// else
			goto s311995;
		}
		// VR_AT_To(30);
		qc::VR_AT_To(30.0f);
		// };
		return;
	}
	// else if(vr_at_s == 30 && u > 0.2)
	if ((G->vr_at_s == 30.0f) && (u > 0.200000003f))
	{
		// setorigin(p, vr_eh_home);
		QBUILTIN(qb::setorigin, p, G->vr_eh_home);
		// localcmd("+grabmain\nvr_mock_hand_aim main off\n");
		QBUILTIN(qb::localcmd, QSTR(60102, "+grabmain\nvr_mock_hand_aim main off\n"));
		// VR_AT_To(31);
		qc::VR_AT_To(31.0f);
		// };
		return;
	}
	// else if(vr_at_s == 31 && u > 0.1 && VR_HandGrabUtil_IsHandGrabbing(p, h))
	t9 = (G->vr_at_s == 31.0f) && (u > 0.100000001f);
	if (QI(t9))
	{
		t34 = ((!(!(float)((int)E(p)->vrbits0 & (int)G->FL_CLIENT_))) * (h != G->cVR_OffHand)) + ((!(!(float)((int)E(p)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (h == G->cVR_OffHand));
	}
	if (t9 && t34)
	{
		// VR_AT_Give(WID_SHOTGUN, TRUE);
		qc::VR_AT_Give(4.0f, G->TRUE_);
		// vr_at_shells = p.ammo_shells + VRGetEntWeaponClip(p, h);
		t9 = E(p)->ammo_shells;
		G->vr_at_shells = t9 + qc::VRGetEntWeaponClip(p, h);
		// VR_AT_Trigger(TRUE);
		qc::VR_AT_Trigger(G->TRUE_);
		// VR_AT_To(32);
		qc::VR_AT_To(32.0f);
		// };
		return;
	}
	// else if(vr_at_s == 32 && u > 0.1)
	t18 = u > 0.100000001f;
	if ((G->vr_at_s == 32.0f) && t18)
	{
		// VR_AT_Trigger(FALSE);
		qc::VR_AT_Trigger(G->cVR_OffHand);
		// float left = p.ammo_shells + VRGetEntWeaponClip(p, h);
		t9 = E(p)->ammo_shells;
		left = t9 + qc::VRGetEntWeaponClip(p, h);
		// VR_Test_Check(left == vr_at_shells - 1 && vr_at_rec.wi_attach == vr_at_kind,
		t9 = left == (G->vr_at_shells - 1.0f);
		if (QI(t9))
		{
			t18 = E(G->vr_at_rec)->wi_attach == G->vr_at_kind;
		}
		t9 = t9 && t18;
		// sprintf("the shotgun with its bayonet fires in the hand (%g shell spent)", vr_at_shells - left));
		QBUILTIN(qb::sprintf, QSTR(60103, "the shotgun with its bayonet fires in the hand (%g shell spe..."), G->vr_at_shells - left);
		qc::VR_Test_Check(t9, QI(F(OFS_RETURN)));
		// VR_AT_To(99);
		qc::VR_AT_To(99.0f);
		// };
		return;
	}
	// else if(vr_at_s == 99)
	if (G->vr_at_s == 99.0f)
	{
		// VR_AT_Finish();
		qc::VR_AT_Finish();
	}
	// };
s311995:
}

// vr_attach_test.qc:690
void VR_AT_FlatFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_FlatFrame, 4);
	float t2 = F(85513); // (read before written on a path: the VM's slot)
	float u, h, ternary, ternary_77505, hurt, ternary_77509, ternary_77510, ternary_77512, t0, t1;
	int p, w, ternary_77504, what, ternary_77507, ternary_77511, what2, ternary_77514, what3, ternary_77516;
	// entity p = self;
	p = G->self.ofs ();
	// float u = time - vr_at_t0;
	u = G->time - G->vr_at_t0;
	// float h = cVR_MainHand;
	h = G->TRUE_;
	// entity w = VR_EH_Blade();
	w = qc::VR_EH_Blade();
	// if(u > VR_ET_GIVEUP && vr_at_s != 99)
	if ((u > G->MOVETYPE_BOUNCE_) && (G->vr_at_s != 99.0f))
	{
		// VR_Test_Check(FALSE, sprintf("timed out: state %g", vr_at_s));
		QBUILTIN(qb::sprintf, QSTR(59522, "timed out: state %g"), G->vr_at_s);
		qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
		// VR_AT_To(99);
		qc::VR_AT_To(99.0f);
	}
	// VR_AT_HoldGrunt();
	qc::VR_AT_HoldGrunt();
	// if(vr_at_s == 0)
	if (G->vr_at_s == 0.0f)
	{
		// setorigin(p, vr_eh_home - '0 40 0');
		QBUILTIN(qb::setorigin, p, G->vr_eh_home - glm::vec3(0.0f, 40.0f, 0.0f));
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// VRSetHandEmpty(p, cVR_OffHand);
		qc::VRSetHandEmpty(p, G->cVR_OffHand);
		// VRSetHandEmpty(p, h);
		qc::VRSetHandEmpty(p, h);
		// VR_AT_Give(WID_SHOTGUN, FALSE);
		qc::VR_AT_Give(4.0f, G->cVR_OffHand);
		// VR_AT_Attachment(cVR_OffHand);
		qc::VR_AT_Attachment(G->cVR_OffHand);
		// vr_at_count = vr_att_attached;
		G->vr_at_count = G->vr_att_attached;
		// if(vr_at_kind == VR_ATT_DAGGER)
		if (G->vr_at_kind == G->VR_ATT_DAGGER_)
		{
			// cvar_set("vr_attach_daggers", "0"); // (Daggers as Bayonets off first: J puts nothing on)
			QBUILTIN(qb::cvar_set, QSTR(51599, "vr_attach_daggers"), QSTR(53525, "0"));
		}
		// localcmd("impulse 52\n"); // (J: vr_flatplay.cpp sends the same impulse; weapons.qc runs VR_Attach_Key)
		QBUILTIN(qb::localcmd, QSTR(60104, "impulse 52\n"));
		// VR_AT_To(vr_at_kind == VR_ATT_DAGGER ? 40 : 1);
		if (G->vr_at_kind == G->VR_ATT_DAGGER_)
		{
			ternary = 40.0f;
		}
		else
		{
			ternary = 1.0f;
		}
		qc::VR_AT_To(ternary);
		// };
		return;
	}
	// else if(vr_at_s == 40 && u > 0.1)
	if ((G->vr_at_s == 40.0f) && (u > 0.100000001f))
	{
		// VR_Test_Check(vr_at_rec.wi_attach == 0 && VR_AT_OffHolds(p) && vr_att_attached == vr_at_count,
		t0 = E(G->vr_at_rec)->wi_attach == 0.0f;
		if (QI(t0))
		{
			F(OFS_RETURN) = qc::VR_AT_OffHolds(p);
		}
		// "Daggers as Bayonets off: J leaves the dagger in the off hand, the shotgun as it was");
		qc::VR_Test_Check(float(float(t0 && F(OFS_RETURN)) && float(G->vr_att_attached == G->vr_at_count)), QSTR(60105, "Daggers as Bayonets off: J leaves the dagger in the off hand..."));
		// cvar_set("vr_attach_daggers", "1");
		QBUILTIN(qb::cvar_set, QSTR(51599, "vr_attach_daggers"), QSTR(54853, "1"));
		// localcmd("impulse 52\n");
		QBUILTIN(qb::localcmd, QSTR(60104, "impulse 52\n"));
		// VR_AT_To(1);
		qc::VR_AT_To(1.0f);
		// };
		return;
	}
	// else if(vr_at_s == 1 && u > 0.1)
	t1 = u > 0.100000001f;
	if ((G->vr_at_s == 1.0f) && t1)
	{
		// VR_Test_Check(vr_at_rec.wi_attach == vr_at_kind && VR_AT_OffEmpty(p) && vr_att_attached == vr_at_count + 1,
		t0 = (E(G->vr_at_rec)->wi_attach == G->vr_at_kind && qc::VR_AT_OffEmpty(p)) && G->vr_att_attached == (G->vr_at_count + 1.0f);
		// vr_at_kind == VR_ATT_DAGGER ? "J: the dagger in the off hand goes on the shotgun as its bayonet (its hand empty)" :
		if (G->vr_at_kind == G->VR_ATT_DAGGER_)
		{
			ternary_77504 = QSTR(60106, "J: the dagger in the off hand goes on the shotgun as its bay...");
			// "J: the bayonet in the off hand goes on the shotgun");
		}
		else
		{
			ternary_77504 = QSTR(60107, "J: the bayonet in the off hand goes on the shotgun");
		}
		qc::VR_Test_Check(t0, ternary_77504);
		// localcmd("impulse 52\n");
		QBUILTIN(qb::localcmd, QSTR(60104, "impulse 52\n"));
		// VR_AT_To(2);
		qc::VR_AT_To(2.0f);
		// };
		return;
	}
	// else if(vr_at_s == 2 && u > 0.1)
	if ((G->vr_at_s == 2.0f) && (u > 0.100000001f))
	{
		// VR_Test_Check(vr_at_rec.wi_attach == 0 && VR_AT_OffHolds(p), "J again: taken off into the empty off hand");
		t0 = E(G->vr_at_rec)->wi_attach == 0.0f;
		if (QI(t0))
		{
			F(OFS_RETURN) = qc::VR_AT_OffHolds(p);
		}
		qc::VR_Test_Check(float(t0 && F(OFS_RETURN)), QSTR(60108, "J again: taken off into the empty off hand"));
		// VR_AT_To(5);
		qc::VR_AT_To(5.0f);
		// };
		return;
	}
	// else if(vr_at_s == 5 && u > 0.3)
	if ((G->vr_at_s == 5.0f) && (u > 0.300000012f))
	{
		// VR_AT_HeldProbe(); // (eased into the hand by now: drawn there, blade up, on the screen)
		qc::VR_AT_HeldProbe();
		// VR_AT_To(6);
		qc::VR_AT_To(6.0f);
		// };
		return;
	}
	// else if(vr_at_s == 6 && u > 0.1)
	if ((G->vr_at_s == 6.0f) && (u > 0.100000001f))
	{
		// localcmd("impulse 52\n");
		QBUILTIN(qb::localcmd, QSTR(60104, "impulse 52\n"));
		// VR_AT_To(3);
		qc::VR_AT_To(3.0f);
		// };
		return;
	}
	// else if(vr_at_s == 3 && u > 0.1)
	if ((G->vr_at_s == 3.0f) && (u > 0.100000001f))
	{
		// VR_Test_Check(vr_at_rec.wi_attach == vr_at_kind, "J: on again");
		qc::VR_Test_Check(float(E(G->vr_at_rec)->wi_attach == G->vr_at_kind), QSTR(60109, "J: on again"));
		// vr_at_wid = WID_SHOTGUN;
		G->vr_at_wid = 4.0f;
		// VR_AT_To(10);
		qc::VR_AT_To(10.0f);
		// };
		return;
	}
	// else if(vr_at_s == 10 && u > 0.2)
	if ((G->vr_at_s == 10.0f) && (u > 0.200000003f))
	{
		// if(vr_at_wid == WID_SUPER_SHOTGUN)
		if (G->vr_at_wid == 5.0f)
		{
			// VRSetHandEmpty(p, cVR_OffHand);
			qc::VRSetHandEmpty(p, G->cVR_OffHand);
			// VR_AT_Give(WID_SUPER_SHOTGUN, TRUE);
			qc::VR_AT_Give(5.0f, G->TRUE_);
		}
		// VR_PE_Grunt(42);
		qc::VR_PE_Grunt(42.0f);
		// vr_et_m.health = VR_AT_HEALTH;
		Ent (G->vr_et_m).set (&qfields::health, G->VR_EF_HEALTH_);
		// vr_at_health = VR_AT_HEALTH;
		G->vr_at_health = G->VR_EF_HEALTH_;
		// VR_AT_To(11);
		qc::VR_AT_To(11.0f);
		// };
		return;
	}
	// else if(vr_at_s == 11 && u > 0.6)
	t1 = u > 0.600000024f;
	if ((G->vr_at_s == 11.0f) && t1)
	{
		// vr_at_health = vr_et_m != world ? vr_et_m.health : 0; // (now: the spawned grunt's own setup may have changed it since)
		if (G->vr_et_m != G->world)
		{
			ternary_77505 = E(G->vr_et_m)->health;
		}
		else
		{
			ternary_77505 = 0.0f;
		}
		G->vr_at_health = ternary_77505;
		// localcmd("vr_flat_punch v\n");
		QBUILTIN(qb::localcmd, QSTR(59889, "vr_flat_punch v\n"));
		// VR_AT_To(12);
		qc::VR_AT_To(12.0f);
		// };
		return;
	}
	// else if(vr_at_s == 12 && (w != world || u > 0.9))
	t0 = G->vr_at_s == 12.0f;
	if (QI(t0))
	{
		t2 = u > 0.899999976f;
		t1 = (w != G->world.ofs ()) || t2;
	}
	if (t0 && t1)
	{
		// string what = vr_at_wid == WID_SHOTGUN ? "the shotgun" : "the super shotgun";
		if (G->vr_at_wid == 4.0f)
		{
			ternary_77507 = QSTR(60090, "the shotgun");
		}
		else
		{
			ternary_77507 = QSTR(60091, "the super shotgun");
		}
		what = ternary_77507;
		// float hurt = vr_et_m != world ? vr_at_health - vr_et_m.health : 0;
		if (G->vr_et_m != G->world)
		{
			ternary_77509 = G->vr_at_health - E(G->vr_et_m)->health;
		}
		else
		{
			ternary_77509 = 0.0f;
		}
		hurt = ternary_77509;
		// VR_Test_Check(w != world && hurt > 0 && VR_PropFire_Held(p, h) == w, sprintf("V: %s's bayonet thrust in: hurt %g, stuck, the hand drives it", what, hurt));
		t1 = hurt > 0.0f;
		t0 = ((w != G->world.ofs ()) && t1) && qc::VR_PropFire_Held(p, h) == w;
		QBUILTIN(qb::sprintf, QSTR(60110, "V: %s's bayonet thrust in: hurt %g, stuck, the hand drives i..."), what, hurt);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// vr_at_w = w;
		G->vr_at_w = Ent (w);
		// VR_AT_To(w != world ? 13 : 29);
		if (w != G->world.ofs ())
		{
			ternary_77510 = 13.0f;
		}
		else
		{
			ternary_77510 = 29.0f;
		}
		qc::VR_AT_To(ternary_77510);
		// };
		return;
	}
	// else if(vr_at_s == 13 && u > 0.2)
	t1 = u > 0.200000003f;
	if ((G->vr_at_s == 13.0f) && t1)
	{
		// VR_AT_HudCheck(vr_at_wid == WID_SHOTGUN ? "the shotgun" : "the super shotgun");
		if (G->vr_at_wid == 4.0f)
		{
			ternary_77511 = QSTR(60090, "the shotgun");
		}
		else
		{
			ternary_77511 = QSTR(60091, "the super shotgun");
		}
		qc::VR_AT_HudCheck(ternary_77511);
		// vr_at_count = vr_pfire_shots;
		G->vr_at_count = G->vr_pfire_shots;
		// vr_at_health = vr_et_m != world ? vr_et_m.health : 0;
		if (G->vr_et_m != G->world)
		{
			ternary_77512 = E(G->vr_et_m)->health;
		}
		else
		{
			ternary_77512 = 0.0f;
		}
		G->vr_at_health = ternary_77512;
		// vr_at_shells = vr_at_rec.wi_clip;
		G->vr_at_shells = E(G->vr_at_rec)->wi_clip;
		// VRSetAttackFinished(h, 0);
		qc::VRSetAttackFinished(h, 0.0f);
		// VR_AT_Trigger(TRUE);
		qc::VR_AT_Trigger(G->TRUE_);
		// VR_AT_To(14);
		qc::VR_AT_To(14.0f);
		// };
		return;
	}
	// else if(vr_at_s == 14 && (vr_pfire_shots != vr_at_count || u > 0.5))
	t0 = G->vr_at_s == 14.0f;
	if (QI(t0))
	{
		t2 = u > 0.5f;
		t1 = (G->vr_pfire_shots != G->vr_at_count) || t2;
	}
	if (t0 && t1)
	{
		// VR_AT_Trigger(FALSE);
		qc::VR_AT_Trigger(G->cVR_OffHand);
		// VR_AT_To(15);
		qc::VR_AT_To(15.0f);
		// };
		return;
	}
	// else if(vr_at_s == 15 && u > 0.1)
	t1 = u > 0.100000001f;
	if ((G->vr_at_s == 15.0f) && t1)
	{
		// string what2 = vr_at_wid == WID_SHOTGUN ? "the shotgun" : "the super shotgun";
		if (G->vr_at_wid == 4.0f)
		{
			ternary_77514 = QSTR(60090, "the shotgun");
		}
		else
		{
			ternary_77514 = QSTR(60091, "the super shotgun");
		}
		what2 = ternary_77514;
		// VR_AT_ShotCheck(what2);
		qc::VR_AT_ShotCheck(what2);
		// VR_Test_Check(w == vr_at_w && w != world, sprintf("%s: still stuck after its shot (no pull)", what2));
		t0 = (w == G->vr_at_w.ofs ()) && (w != G->world.ofs ());
		QBUILTIN(qb::sprintf, QSTR(60111, "%s: still stuck after its shot (no pull)"), what2);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// if(vr_at_wid == WID_SUPER_SHOTGUN && w != world)
		if ((G->vr_at_wid == 5.0f) && (w != G->world.ofs ()))
		{
			// vr_at_count = vr_pfire_shots;
			G->vr_at_count = G->vr_pfire_shots;
			// VRSetAttackFinished(h, 0);
			qc::VRSetAttackFinished(h, 0.0f);
			// VR_AT_Trigger(TRUE);
			qc::VR_AT_Trigger(G->TRUE_);
			// VR_AT_To(16);
			qc::VR_AT_To(16.0f);
			// else
			goto s312439;
		}
		// VR_AT_To(18);
		qc::VR_AT_To(18.0f);
		// };
		return;
	}
	// else if(vr_at_s == 16 && (vr_pfire_shots != vr_at_count || u > 0.5))
	t0 = G->vr_at_s == 16.0f;
	if (QI(t0))
	{
		t2 = u > 0.5f;
		t1 = (G->vr_pfire_shots != G->vr_at_count) || t2;
	}
	if (t0 && t1)
	{
		// VR_AT_Trigger(FALSE);
		qc::VR_AT_Trigger(G->cVR_OffHand);
		// VR_AT_To(17);
		qc::VR_AT_To(17.0f);
		// };
		return;
	}
	// else if(vr_at_s == 17 && ((w != world && (w.weaponflags & QVR_WPNFLAG_SSG_OPEN)) || u > 1.5))
	t0 = G->vr_at_s == 17.0f;
	if (QI(t0))
	{
		t1 = w != G->world.ofs () && (float)((int)E(w)->weaponflags & (int)G->FL_MONSTER_);
		t2 = u > 1.5f;
		t1 = t1 || t2;
	}
	if (t0 && t1)
	{
		// VR_Test_Check(w != world && (w.weaponflags & QVR_WPNFLAG_SSG_OPEN) && vr_at_rec.wi_clip == 0,
		t0 = w != G->world.ofs ();
		if (QI(t0))
		{
			t1 = (float)((int)E(w)->weaponflags & (int)G->FL_MONSTER_);
		}
		t0 = (t0 && t1) && E(G->vr_at_rec)->wi_clip == 0.0f;
		// sprintf("the super shotgun fired empty while stuck breaks open there (clip %g)", vr_at_rec.wi_clip));
		QBUILTIN(qb::sprintf, QSTR(60112, "the super shotgun fired empty while stuck breaks open there ..."), E(G->vr_at_rec)->wi_clip);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT_To(18);
		qc::VR_AT_To(18.0f);
		// };
		return;
	}
	// else if(vr_at_s == 18 && u > 0.1)
	t1 = u > 0.100000001f;
	if ((G->vr_at_s == 18.0f) && t1)
	{
		// vr_at_shells = vr_at_rec.wi_clip;
		G->vr_at_shells = E(G->vr_at_rec)->wi_clip;
		// localcmd("impulse 55\n");
		QBUILTIN(qb::localcmd, QSTR(60113, "impulse 55\n"));
		// VR_AT_To(19);
		qc::VR_AT_To(19.0f);
		// };
		return;
	}
	// else if(vr_at_s == 19 && ((vr_at_rec.wi_clip > vr_at_shells && !(p.vr_flatrl & 2)) || u > 3))
	t0 = G->vr_at_s == 19.0f;
	if (QI(t0))
	{
		t1 = E(G->vr_at_rec)->wi_clip > G->vr_at_shells;
		if (QI(t1))
		{
			t2 = !(float)((int)E(p)->vr_flatrl & (int)2.0f);
		}
		t1 = t1 && t2;
		t1 = t1 || (u > 3.0f);
	}
	if (t0 && t1)
	{
		// string what3 = vr_at_wid == WID_SHOTGUN ? "the shotgun" : "the super shotgun";
		if (G->vr_at_wid == 4.0f)
		{
			ternary_77516 = QSTR(60090, "the shotgun");
		}
		else
		{
			ternary_77516 = QSTR(60091, "the super shotgun");
		}
		what3 = ternary_77516;
		// VR_Test_Check(vr_at_rec.wi_clip > vr_at_shells && w == vr_at_w && w != world,
		t0 = (E(G->vr_at_rec)->wi_clip > G->vr_at_shells) && (w == G->vr_at_w.ofs ());
		t1 = w != G->world.ofs ();
		t0 = t0 && t1;
		// sprintf("R: %s reloaded where it is stuck (clip %g -> %g), still stuck", what3, vr_at_shells, vr_at_rec.wi_clip));
		QBUILTIN(qb::sprintf, QSTR(60114, "R: %s reloaded where it is stuck (clip %g -> %g), still stuc..."), what3, G->vr_at_shells, E(G->vr_at_rec)->wi_clip);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// if(vr_at_wid == WID_SUPER_SHOTGUN)
		if (G->vr_at_wid == 5.0f)
		{
			// VR_Test_Check(w != world && !(w.weaponflags & QVR_WPNFLAG_SSG_OPEN), "and shut again");
			t0 = w != G->world.ofs ();
			if (QI(t0))
			{
				t1 = !(float)((int)E(w)->weaponflags & (int)G->FL_MONSTER_);
			}
			qc::VR_Test_Check(float(t0 && t1), QSTR(60115, "and shut again"));
		}
		// VR_AT_To(28);
		qc::VR_AT_To(28.0f);
		// };
		return;
	}
	// else if(vr_at_s == 28 && u > 0.3)
	if ((G->vr_at_s == 28.0f) && (u > 0.300000012f))
	{
		// VR_Test_Check(w == vr_at_w && w != world && VR_PropFire_Held(p, h) == w, "and still stuck, the hand on it, after the reload");
		t1 = w != G->world.ofs ();
		t0 = (w == G->vr_at_w.ofs ()) && t1;
		if (QI(t0))
		{
			t1 = qc::VR_PropFire_Held(p, h) == w;
		}
		qc::VR_Test_Check(float(t0 && t1), QSTR(60116, "and still stuck, the hand on it, after the reload"));
		// VR_AT_To(29);
		qc::VR_AT_To(29.0f);
		// };
		return;
	}
	// else if(vr_at_s == 29)
	if (G->vr_at_s == 29.0f)
	{
		// if(w != world)
		if (w != G->world.ofs ())
		{
			// VR_Embed_DropHands(w, "test");
			qc::VR_Embed_DropHands(w, QSTR(54850, "test"));
			// remove(w);
			QBUILTIN(qb::remove, w);
		}
		// if(vr_et_m != world)
		if (G->vr_et_m != G->world)
		{
			// remove(vr_et_m);
			QBUILTIN(qb::remove, G->vr_et_m);
			// vr_et_m = world;
			G->vr_et_m = G->world;
		}
		// if(vr_at_wid == WID_SHOTGUN)
		if (G->vr_at_wid == 4.0f)
		{
			// vr_at_wid = WID_SUPER_SHOTGUN;
			G->vr_at_wid = 5.0f;
			// VR_AT_To(10);
			qc::VR_AT_To(10.0f);
			// else
			goto s312439;
		}
		// VR_AT_To(99);
		qc::VR_AT_To(99.0f);
		// };
		return;
	}
	// else if(vr_at_s == 99)
	if (G->vr_at_s == 99.0f)
	{
		// VR_AT_Finish();
		qc::VR_AT_Finish();
	}
	// };
s312439:
}

// vr_attach_test.qc:885
float VR_AT_MountGap (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_MountGap, 10);
	glm::vec3 v3;
	// return vlen(VRGetEntHandPos(p, cVR_OffHand) - VR_Attach_HandPoint(p, cVR_MainHand, vr_at_kind, 1));
	v3 = (E(p)->handpos * 0.0f) + (E(p)->offhandpos * 1.0f);
	return qbi::vlen(v3 - qc::VR_Attach_HandPoint(p, G->TRUE_, G->vr_at_kind, 1.0f));
}

// vr_attach_test.qc:890
void VR_AT_PressJ (float xNext)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_PressJ, 2);
	// localcmd("vr_mock_key j down\n");
	QBUILTIN(qb::localcmd, QSTR(60117, "vr_mock_key j down\n"));
	// vr_at_press = time;
	G->vr_at_press = G->time;
	// vr_at_gap0 = VR_AT_MountGap(self);
	G->vr_at_gap0 = qc::VR_AT_MountGap(G->self.ofs ());
	// VR_AT_To(xNext);
	qc::VR_AT_To(xNext);
	// };
}

// vr_attach_test.qc:899
void VR_AT_ArrivalCheck (int xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_ArrivalCheck, 2);
	float reach, delay, gap, t0;
	// float reach = cvar_hget(cvarh_vr_flat_attach_reach_time);
	reach = qbi::cvar_hget(G->cvarh_vr_flat_attach_reach_time);
	// float delay = time - vr_at_press;
	delay = G->time - G->vr_at_press;
	// float gap = VR_AT_MountGap(self);
	gap = qc::VR_AT_MountGap(G->self.ofs ());
	// VR_Test_Check(delay >= reach - 0.02 && delay <= reach + 0.1 && gap < vr_at_gap0 && gap < 24,
	t0 = delay >= (reach - 0.0199999996f) && delay <= (reach + 0.100000001f);
	t0 = t0 && (gap < G->vr_at_gap0);
	t0 = t0 && (gap < 24.0f);
	// vr_at_gap0));
	QBUILTIN(qb::sprintf, QSTR(60118, "%s %.3f s after J (reach time %.2f), the off hand %.1f units..."), xWhat, delay, reach, gap, G->vr_at_gap0);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// };
}

// vr_attach_test.qc:909
void VR_AT_AnimFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_AnimFrame, 4);
	float u, reach, trip, t0, t1;
	int p, ternary;
	// entity p = self;
	p = G->self.ofs ();
	// float u = time - vr_at_t0;
	u = G->time - G->vr_at_t0;
	// float reach = cvar_hget(cvarh_vr_flat_attach_reach_time);
	reach = qbi::cvar_hget(G->cvarh_vr_flat_attach_reach_time);
	// float trip = reach + cvar_hget(cvarh_vr_flat_attach_slide_time) + cvar_hget(cvarh_vr_flat_attach_return_time);
	t0 = reach + qbi::cvar_hget(G->cvarh_vr_flat_attach_slide_time);
	trip = t0 + qbi::cvar_hget(G->cvarh_vr_flat_attach_return_time);
	// if(u > VR_ET_GIVEUP && vr_at_s != 99)
	if ((u > G->MOVETYPE_BOUNCE_) && (G->vr_at_s != 99.0f))
	{
		// VR_Test_Check(FALSE, sprintf("timed out: state %g", vr_at_s));
		QBUILTIN(qb::sprintf, QSTR(59522, "timed out: state %g"), G->vr_at_s);
		qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
		// VR_AT_To(99);
		qc::VR_AT_To(99.0f);
	}
	// if(vr_at_s == 0)
	if (G->vr_at_s == 0.0f)
	{
		// setorigin(p, vr_eh_home - '0 40 0');
		QBUILTIN(qb::setorigin, p, G->vr_eh_home - glm::vec3(0.0f, 40.0f, 0.0f));
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// VRSetHandEmpty(p, cVR_OffHand);
		qc::VRSetHandEmpty(p, G->cVR_OffHand);
		// VRSetHandEmpty(p, cVR_MainHand);
		qc::VRSetHandEmpty(p, G->TRUE_);
		// VR_AT_Give(WID_SHOTGUN, FALSE);
		qc::VR_AT_Give(4.0f, G->cVR_OffHand);
		// VR_AT_Attachment(cVR_OffHand);
		qc::VR_AT_Attachment(G->cVR_OffHand);
		// cvar_set("vr_flat_attach_debug", "1");
		QBUILTIN(qb::cvar_set, QSTR(60119, "vr_flat_attach_debug"), QSTR(54853, "1"));
		// VR_AT_To(1);
		qc::VR_AT_To(1.0f);
		// };
		return;
	}
	// else if(vr_at_s == 1 && u > 0.3) // (drawn in the hand by now: the trip measures it there)
	t1 = u > 0.300000012f;
	if ((G->vr_at_s == 1.0f) && t1)
	{
		// vr_at_count = vr_att_attached;
		G->vr_at_count = G->vr_att_attached;
		// VR_AT_PressJ(2);
		qc::VR_AT_PressJ(2.0f);
		// };
		return;
	}
	// else if(vr_at_s == 2 && u > reach * 0.5)
	t0 = G->vr_at_s == 2.0f;
	if (QI(t0))
	{
		t1 = u > (reach * 0.5f);
	}
	if (t0 && t1)
	{
		// VR_Test_Check(vr_at_rec.wi_attach == 0 && VR_AT_OffHolds(p) && vr_att_attached == vr_at_count,
		t0 = E(G->vr_at_rec)->wi_attach == 0.0f;
		if (QI(t0))
		{
			F(OFS_RETURN) = qc::VR_AT_OffHolds(p);
		}
		// "J: halfway to the gun, nothing on yet (the impulse held while the hand reaches)");
		qc::VR_Test_Check(float(float(t0 && F(OFS_RETURN)) && float(G->vr_att_attached == G->vr_at_count)), QSTR(60120, "J: halfway to the gun, nothing on yet (the impulse held whil..."));
		// localcmd("vr_mock_key j up\n");
		QBUILTIN(qb::localcmd, QSTR(60121, "vr_mock_key j up\n"));
		// VR_AT_To(3);
		qc::VR_AT_To(3.0f);
		// };
		return;
	}
	// else if(vr_at_s == 3 && (vr_att_attached > vr_at_count || u > reach + 1))
	t0 = G->vr_at_s == 3.0f;
	if (QI(t0))
	{
		t1 = G->vr_att_attached > G->vr_at_count || u > (reach + 1.0f);
	}
	if (t0 && t1)
	{
		// VR_AT_ArrivalCheck(vr_at_kind == VR_ATT_DAGGER ? "J: the dagger goes on" : "J: the bayonet goes on");
		if (G->vr_at_kind == G->VR_ATT_DAGGER_)
		{
			ternary = QSTR(60122, "J: the dagger goes on");
		}
		else
		{
			ternary = QSTR(60123, "J: the bayonet goes on");
		}
		qc::VR_AT_ArrivalCheck(ternary);
		// VR_AT_To(4);
		qc::VR_AT_To(4.0f);
		// };
		return;
	}
	// else if(vr_at_s == 4 && u > trip + 0.15)
	t0 = G->vr_at_s == 4.0f;
	if (QI(t0))
	{
		t1 = u > (trip + 0.150000006f);
	}
	if (t0 && t1)
	{
		// VR_Test_Check(vr_at_rec.wi_attach == vr_at_kind && VR_AT_OffEmpty(p), "the trip over: on the gun, the off hand empty");
		t0 = E(G->vr_at_rec)->wi_attach == G->vr_at_kind;
		if (QI(t0))
		{
			F(OFS_RETURN) = qc::VR_AT_OffEmpty(p);
		}
		qc::VR_Test_Check(float(t0 && F(OFS_RETURN)), QSTR(60124, "the trip over: on the gun, the off hand empty"));
		// vr_at_count = vr_att_detached;
		G->vr_at_count = G->vr_att_detached;
		// VR_AT_PressJ(5);
		qc::VR_AT_PressJ(5.0f);
		// };
		return;
	}
	// else if(vr_at_s == 5 && u > reach * 0.5)
	t0 = G->vr_at_s == 5.0f;
	if (QI(t0))
	{
		t1 = u > (reach * 0.5f);
	}
	if (t0 && t1)
	{
		// VR_Test_Check(vr_at_rec.wi_attach == vr_at_kind && vr_att_detached == vr_at_count, "J again: halfway to the mount, still on");
		qc::VR_Test_Check(float(float(E(G->vr_at_rec)->wi_attach == G->vr_at_kind) && float(G->vr_att_detached == G->vr_at_count)), QSTR(60125, "J again: halfway to the mount, still on"));
		// localcmd("vr_mock_key j up\n");
		QBUILTIN(qb::localcmd, QSTR(60121, "vr_mock_key j up\n"));
		// VR_AT_To(6);
		qc::VR_AT_To(6.0f);
		// };
		return;
	}
	// else if(vr_at_s == 6 && (vr_att_detached > vr_at_count || u > reach + 1))
	t0 = G->vr_at_s == 6.0f;
	if (QI(t0))
	{
		t1 = G->vr_att_detached > G->vr_at_count || u > (reach + 1.0f);
	}
	if (t0 && t1)
	{
		// VR_AT_ArrivalCheck("J again: taken off");
		qc::VR_AT_ArrivalCheck(QSTR(60126, "J again: taken off"));
		// VR_AT_To(7);
		qc::VR_AT_To(7.0f);
		// };
		return;
	}
	// else if(vr_at_s == 7 && u > trip + 0.15)
	t0 = G->vr_at_s == 7.0f;
	if (QI(t0))
	{
		t1 = u > (trip + 0.150000006f);
	}
	if (t0 && t1)
	{
		// VR_Test_Check(vr_at_rec.wi_attach == 0 && VR_AT_OffHolds(p), "the trip over: in the off hand, the gun bare (not snapped back on)");
		t0 = E(G->vr_at_rec)->wi_attach == 0.0f;
		if (QI(t0))
		{
			F(OFS_RETURN) = qc::VR_AT_OffHolds(p);
		}
		qc::VR_Test_Check(float(t0 && F(OFS_RETURN)), QSTR(60127, "the trip over: in the off hand, the gun bare (not snapped ba..."));
		// vr_at_count = vr_att_attached;
		G->vr_at_count = G->vr_att_attached;
		// VR_AT_PressJ(8);
		qc::VR_AT_PressJ(8.0f);
		// };
		return;
	}
	// else if(vr_at_s == 8 && u > reach * 0.4)
	if (G->vr_at_s == 8.0f && u > (reach * 0.400000006f))
	{
		// localcmd("vr_mock_key j up\n+attack\n");
		QBUILTIN(qb::localcmd, QSTR(60128, "vr_mock_key j up\n+attack\n"));
		// VR_AT_To(9);
		qc::VR_AT_To(9.0f);
		// };
		return;
	}
	// else if(vr_at_s == 9 && u > 0.05)
	t1 = u > 0.0500000007f;
	if ((G->vr_at_s == 9.0f) && t1)
	{
		// localcmd("-attack\n");
		QBUILTIN(qb::localcmd, QSTR(58720, "-attack\n"));
		// VR_AT_To(10);
		qc::VR_AT_To(10.0f);
		// };
		return;
	}
	// else if(vr_at_s == 10 && u > trip + 0.2)
	t0 = G->vr_at_s == 10.0f;
	if (QI(t0))
	{
		t1 = u > (trip + 0.200000003f);
	}
	if (t0 && t1)
	{
		// VR_Test_Check(vr_at_rec.wi_attach == 0 && VR_AT_OffHolds(p) && vr_att_attached == vr_at_count,
		t0 = E(G->vr_at_rec)->wi_attach == 0.0f;
		if (QI(t0))
		{
			F(OFS_RETURN) = qc::VR_AT_OffHolds(p);
		}
		// "a shot mid-reach cancels: nothing put on, the attachment still in the off hand");
		qc::VR_Test_Check(float(float(t0 && F(OFS_RETURN)) && float(G->vr_att_attached == G->vr_at_count)), QSTR(60129, "a shot mid-reach cancels: nothing put on, the attachment sti..."));
		// VRSetAttackFinished(cVR_MainHand, 0);
		qc::VRSetAttackFinished(G->TRUE_, 0.0f);
		// VR_AT_PressJ(11);
		qc::VR_AT_PressJ(11.0f);
		// };
		return;
	}
	// else if(vr_at_s == 11 && u > 0.05)
	t1 = u > 0.0500000007f;
	if ((G->vr_at_s == 11.0f) && t1)
	{
		// localcmd("vr_mock_key j up\n");
		QBUILTIN(qb::localcmd, QSTR(60121, "vr_mock_key j up\n"));
		// VR_AT_To(12);
		qc::VR_AT_To(12.0f);
		// };
		return;
	}
	// else if(vr_at_s == 12 && (vr_att_attached > vr_at_count || u > reach + 1))
	t0 = G->vr_at_s == 12.0f;
	if (QI(t0))
	{
		t1 = G->vr_att_attached > G->vr_at_count || u > (reach + 1.0f);
	}
	if (t0 && t1)
	{
		// VR_AT_ArrivalCheck("J after the cancel: on");
		qc::VR_AT_ArrivalCheck(QSTR(60130, "J after the cancel: on"));
		// VR_Test_Check(vr_at_rec.wi_attach == vr_at_kind && VR_AT_OffEmpty(p), "J after the cancel: on the gun, the off hand empty");
		t0 = E(G->vr_at_rec)->wi_attach == G->vr_at_kind;
		if (QI(t0))
		{
			F(OFS_RETURN) = qc::VR_AT_OffEmpty(p);
		}
		qc::VR_Test_Check(float(t0 && F(OFS_RETURN)), QSTR(60131, "J after the cancel: on the gun, the off hand empty"));
		// VR_AT_To(13);
		qc::VR_AT_To(13.0f);
		// };
		return;
	}
	// else if(vr_at_s == 13 && u > trip + 0.15)
	if (G->vr_at_s == 13.0f && u > (trip + 0.150000006f))
	{
		// localcmd("vr_flatattach_report\n");
		QBUILTIN(qb::localcmd, QSTR(60132, "vr_flatattach_report\n"));
		// cvar_set("vr_flat_attach_debug", "0");
		QBUILTIN(qb::cvar_set, QSTR(60119, "vr_flat_attach_debug"), QSTR(53525, "0"));
		// VR_AT_To(99);
		qc::VR_AT_To(99.0f);
		// };
		return;
	}
	// else if(vr_at_s == 99)
	if (G->vr_at_s == 99.0f)
	{
		// VR_AT_Finish();
		qc::VR_AT_Finish();
	}
	// };
}

// vr_attach_test.qc:1013
void VR_AT_PersistSet ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_PersistSet, 4);
	float hs;
	int p, oldself, r, dg;
	// entity p = VR_Player(); // (StartFrame runs the tests: self is whatever ran last, after a level change not the player)
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// entity oldself = self;
	oldself = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// VRGiveEntWeapon(p, cVR_MainHand, WID_SHOTGUN, 0, 0);
	qc::VRGiveEntWeapon(p, G->TRUE_, 4.0f, 0.0f, 0.0f);
	// if(VRGetEntWeaponInst(p, cVR_MainHand) == world)
	I(OFS_RETURN) = qc::VRGetEntWeaponInst(p, G->TRUE_);
	if (I(OFS_RETURN) == G->world.ofs ())
	{
		// VRSetEntWeaponInst(p, cVR_MainHand, WeaponInst_New(0));
		I(OFS_RETURN) = qc::WeaponInst_New(0.0f);
		qc::VRSetEntWeaponInst(p, G->TRUE_, QI(F(OFS_RETURN)));
	}
	// VRGetEntWeaponInst(p, cVR_MainHand).wi_attach = VR_ATT_BAYONET;
	I(OFS_RETURN) = qc::VRGetEntWeaponInst(p, G->TRUE_);
	Ent (I(OFS_RETURN)).set (&qfields::wi_attach, G->TRUE_);
	// p.items = p.items | IT_SHOTGUN | IT_SUPER_SHOTGUN;
	Ent (p).set (&qfields::items, (float)((int)(float)((int)E(p)->items | (int)G->TRUE_) | (int)G->VR_ATT_DAGGER_));
	// p.ammo_shells = max(p.ammo_shells, 20);
	F(OFS_RETURN) = qbi::max_(E(p)->ammo_shells, 20.0f);
	Ent (p).set (&qfields::ammo_shells, F(OFS_RETURN));
	// float hs = QVR_HS_LEFT_HIP_HOLSTER;
	hs = G->AID_LAVA_NAILS_;
	// setHolsterWeapon(hs, WID_SUPER_SHOTGUN);
	qc::setHolsterWeapon(hs, 5.0f);
	// setHolsterWeaponModel(hs, WeaponIdToModel(WID_SUPER_SHOTGUN, 0));
	I(OFS_RETURN) = qc::WeaponIdToModel(5.0f, 0.0f);
	qc::setHolsterWeaponModel(hs, QI(F(OFS_RETURN)));
	// setHolsterWeaponFlags(hs, 0);
	qc::setHolsterWeaponFlags(hs, 0.0f);
	// entity r = WeaponInst_New(0);
	r = qc::WeaponInst_New(0.0f);
	// r.wi_attach = VR_ATT_BAYONET;
	Ent (r).set (&qfields::wi_attach, G->TRUE_);
	// VRSetEntHolsterWeaponInst(p, hs, r);
	qc::VRSetEntHolsterWeaponInst(p, hs, r);
	// cvar_set("vr_attach_daggers", "1");
	QBUILTIN(qb::cvar_set, QSTR(51599, "vr_attach_daggers"), QSTR(54853, "1"));
	// VRGiveEntWeapon(p, cVR_OffHand, WID_SWORD, VR_ADMelee_Flags(VR_SWORDKIND_DAGGER), 0);
	F(OFS_RETURN) = qc::VR_ADMelee_Flags(G->IID_EMPATHY_SHIELDS_);
	qc::VRGiveEntWeapon(p, G->cVR_OffHand, 13.0f, F(OFS_RETURN), 0.0f);
	// entity dg = VRGetEntWeaponInst(p, cVR_OffHand);
	dg = qc::VRGetEntWeaponInst(p, G->cVR_OffHand);
	// VRGiveEntWeapon(p, cVR_OffHand, WID_SHOTGUN, 0, 0);
	qc::VRGiveEntWeapon(p, G->cVR_OffHand, 4.0f, 0.0f, 0.0f);
	// VRGetEntWeaponInst(p, cVR_OffHand).wi_attach = VR_ATT_DAGGER;
	I(OFS_RETURN) = qc::VRGetEntWeaponInst(p, G->cVR_OffHand);
	Ent (I(OFS_RETURN)).set (&qfields::wi_attach, G->VR_ATT_DAGGER_);
	// VRGetEntWeaponInst(p, cVR_OffHand).wi_attach_inst = dg;
	I(OFS_RETURN) = qc::VRGetEntWeaponInst(p, G->cVR_OffHand);
	Ent (I(OFS_RETURN)).set (&qfields::wi_attach_inst, Ent (dg));
	// W_SetCurrentAmmoFor(cVR_MainHand);
	qc::W_SetCurrentAmmoFor(G->TRUE_);
	// W_SetCurrentAmmoFor(cVR_OffHand);
	qc::W_SetCurrentAmmoFor(G->cVR_OffHand);
	// bprint(sprintf("attachpersist: set (the dagger #%g)\n", dg.wi_uid));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(60133, "attachpersist: set (the dagger #%g)\n"), E(dg)->wi_uid));
	// self = oldself;
	G->self = Ent (oldself);
	// };
}

// vr_attach_test.qc:1046
void VR_AT_PersistCheck ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_PersistCheck, 4);
	float t15 = F(77527); // (read before written on a path: the VM's slot)
	float ternary, hs, ternary_77505, dgid, ternary_77508, ternary_77509, ternary_77511, t0, t2, t3, t5, t6, t8, t10, t12, t13, t18;
	int p, oldself, m, r, o, d, t7, t11;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// entity oldself = self;
	oldself = G->self.ofs ();
	// self = p; // (getHolsterWeapon reads self)
	G->self = Ent (p);
	// VR_Test_BeginFlags("attachpersist", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags(QSTR(60134, "attachpersist"), G->TRUE_);
	// entity m = VRGetEntWeaponInst(p, cVR_MainHand);
	m = qc::VRGetEntWeaponInst(p, G->TRUE_);
	// VR_Test_Check(VRGetEntWeapon(p, cVR_MainHand) == WID_SHOTGUN && m != world && m.wi_attach == VR_ATT_BAYONET,
	t0 = E(p)->weapon;
	t2 = (t0 + (E(p)->weapon2 * 0.0f)) == 4.0f;
	t3 = m != G->world.ofs ();
	t2 = (t2 && t3) && E(m)->wi_attach == G->TRUE_;
	// sprintf("the shotgun in the hand still has its bayonet (weapon %g, attach %g)", VRGetEntWeapon(p, cVR_MainHand), m != world ? m.wi_attach : -1));
	t3 = E(p)->weapon;
	t6 = t3 + (E(p)->weapon2 * 0.0f);
	if (m != G->world.ofs ())
	{
		ternary = E(m)->wi_attach;
	}
	else
	{
		ternary = -1.0f;
	}
	QBUILTIN(qb::sprintf, QSTR(60135, "the shotgun in the hand still has its bayonet (weapon %g, at..."), t6, ternary);
	qc::VR_Test_Check(t2, QI(F(OFS_RETURN)));
	// float hs = QVR_HS_LEFT_HIP_HOLSTER;
	hs = G->AID_LAVA_NAILS_;
	// entity r = VRGetEntHolsterWeaponInst(p, hs);
	r = qc::VRGetEntHolsterWeaponInst(p, hs);
	// VR_Test_Check(getHolsterWeapon(hs) == WID_SUPER_SHOTGUN && r != world && r.wi_attach == VR_ATT_BAYONET,
	t2 = qc::getHolsterWeapon(hs) == 5.0f;
	t5 = r != G->world.ofs ();
	t2 = (t2 && t5) && E(r)->wi_attach == G->TRUE_;
	// sprintf("the super shotgun in the left hip holster still has its bayonet (weapon %g, attach %g)", getHolsterWeapon(hs), r != world ? r.wi_attach : -1));
	F(OFS_RETURN) = qc::getHolsterWeapon(hs);
	t5 = r != G->world.ofs ();
	t6 = F(OFS_RETURN);
	if (QI(t5))
	{
		ternary_77505 = E(r)->wi_attach;
	}
	else
	{
		ternary_77505 = -1.0f;
	}
	QBUILTIN(qb::sprintf, QSTR(60136, "the super shotgun in the left hip holster still has its bayo..."), t6, ternary_77505);
	qc::VR_Test_Check(t2, QI(F(OFS_RETURN)));
	// entity o = VRGetEntWeaponInst(p, cVR_OffHand);
	o = qc::VRGetEntWeaponInst(p, G->cVR_OffHand);
	// float dgid = (o != world && o.wi_attach_inst != world) ? o.wi_attach_inst.wi_uid : 0;
	if (o != G->world.ofs () && E(o)->wi_attach_inst != G->world)
	{
		ternary_77508 = E(E(o)->wi_attach_inst)->wi_uid;
	}
	else
	{
		ternary_77508 = 0.0f;
	}
	dgid = ternary_77508;
	// VR_Test_Check(VRGetEntWeapon(p, cVR_OffHand) == WID_SHOTGUN && o != world && o.wi_attach == VR_ATT_DAGGER,
	t6 = E(p)->weapon2;
	t8 = o != G->world.ofs ();
	t7 = QI((((E(p)->weapon * 0.0f) + t6) == 4.0f) && t8);
	if (t7)
	{
		t8 = E(o)->wi_attach == G->VR_ATT_DAGGER_;
	}
	t7 = QI(QF(t7) && t8);
	// VRGetEntWeapon(p, cVR_OffHand), o != world ? o.wi_attach : -1, dgid));
	t10 = E(p)->weapon2;
	t11 = QI((E(p)->weapon * 0.0f) + t10);
	if (o != G->world.ofs ())
	{
		ternary_77509 = E(o)->wi_attach;
	}
	else
	{
		ternary_77509 = -1.0f;
	}
	QBUILTIN(qb::sprintf, QSTR(60137, "the shotgun in the off hand still has its dagger (weapon %g,..."), t11, ternary_77509, dgid);
	qc::VR_Test_Check(QF(t7), QI(F(OFS_RETURN)));
	// VRSetHandEmpty(p, cVR_MainHand);
	qc::VRSetHandEmpty(p, G->TRUE_);
	// VR_Attach_Key(p);
	qc::VR_Attach_Key(p);
	// entity d = VRGetEntWeaponInst(p, cVR_MainHand);
	d = qc::VRGetEntWeaponInst(p, G->TRUE_);
	// VR_Test_Check(VRGetEntWeapon(p, cVR_MainHand) == WID_SWORD && VR_ADMelee_Kind(VRGetEntWeaponFlags(p, cVR_MainHand)) == VR_SWORDKIND_DAGGER &&
	t7 = QI(E(p)->weapon);
	t12 = (QF(t7) + (E(p)->weapon2 * 0.0f)) == 13.0f;
	if (QI(t12))
	{
		t13 = E(p)->weaponflags;
		F(OFS_RETURN) = qc::VR_ADMelee_Kind(t13 + (E(p)->weaponflags2 * 0.0f));
		t15 = F(OFS_RETURN) == G->IID_EMPATHY_SHIELDS_;
	}
	t12 = t12 && t15;
	// d != world && (!dgid || d.wi_uid == dgid) && o.wi_attach == 0 && o.wi_attach_inst == world,
	t15 = d != G->world.ofs ();
	t12 = t12 && t15;
	if (QI(t12))
	{
		t15 = !dgid || E(d)->wi_uid == dgid;
	}
	t12 = t12 && t15;
	if (QI(t12))
	{
		t15 = E(o)->wi_attach == 0.0f;
	}
	t12 = (t12 && t15) && E(o)->wi_attach_inst == G->world;
	// VRGetEntWeapon(p, cVR_MainHand), d != world ? d.wi_uid : -1, dgid));
	t15 = E(p)->weapon;
	t18 = t15 + (E(p)->weapon2 * 0.0f);
	if (d != G->world.ofs ())
	{
		ternary_77511 = E(d)->wi_uid;
	}
	else
	{
		ternary_77511 = -1.0f;
	}
	QBUILTIN(qb::sprintf, QSTR(60138, "the Attach key takes it off into the empty main hand: the da..."), t18, ternary_77511, dgid);
	qc::VR_Test_Check(t12, QI(F(OFS_RETURN)));
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// self = oldself;
	G->self = Ent (oldself);
	// };
}

// vr_attach_test.qc:1088
float VR_AREC_Uid (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AREC_Uid, 2);
	float ternary, ternary_77501, ternary_77502, ternary_77503;
	// float(float i) VR_AREC_Uid = { return i == 0 ? vr_arec_u0 : i == 1 ? vr_arec_u1 : i == 2 ? vr_arec_u2 : i == 3 ? vr_arec_u3 : vr_arec_u4; };
	if (i == 0.0f)
	{
		ternary = G->vr_arec_u0;
		return ternary;
	}
	if (i == 1.0f)
	{
		ternary_77501 = G->vr_arec_u1;
	}
	else
	{
		if (i == 2.0f)
		{
			ternary_77502 = G->vr_arec_u2;
		}
		else
		{
			if (i == 3.0f)
			{
				ternary_77503 = G->vr_arec_u3;
			}
			else
			{
				ternary_77503 = G->vr_arec_u4;
			}
			ternary_77502 = ternary_77503;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_attach_test.qc:1089
float VR_AREC_Dg (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AREC_Dg, 2);
	float ternary, ternary_77501, ternary_77502, ternary_77503;
	// float(float i) VR_AREC_Dg = { return i == 0 ? vr_arec_d0 : i == 1 ? vr_arec_d1 : i == 2 ? vr_arec_d2 : i == 3 ? vr_arec_d3 : vr_arec_d4; };
	if (i == 0.0f)
	{
		ternary = G->vr_arec_d0;
		return ternary;
	}
	if (i == 1.0f)
	{
		ternary_77501 = G->vr_arec_d1;
	}
	else
	{
		if (i == 2.0f)
		{
			ternary_77502 = G->vr_arec_d2;
		}
		else
		{
			if (i == 3.0f)
			{
				ternary_77503 = G->vr_arec_d3;
			}
			else
			{
				ternary_77503 = G->vr_arec_d4;
			}
			ternary_77502 = ternary_77503;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_attach_test.qc:1091
void VR_AREC_Note (float i, float u, float d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AREC_Note, 2);
	// if(i == 0) { vr_arec_u0 = u; vr_arec_d0 = d; }
	if (i == 0.0f)
	{
		G->vr_arec_u0 = u;
		G->vr_arec_d0 = d;
		// };
		return;
	}
	// else if(i == 1) { vr_arec_u1 = u; vr_arec_d1 = d; }
	if (i == 1.0f)
	{
		G->vr_arec_u1 = u;
		G->vr_arec_d1 = d;
		// };
		return;
	}
	// else if(i == 2) { vr_arec_u2 = u; vr_arec_d2 = d; }
	if (i == 2.0f)
	{
		G->vr_arec_u2 = u;
		G->vr_arec_d2 = d;
		// };
		return;
	}
	// else if(i == 3) { vr_arec_u3 = u; vr_arec_d3 = d; }
	if (i == 3.0f)
	{
		G->vr_arec_u3 = u;
		G->vr_arec_d3 = d;
		// };
		return;
	}
	// else { vr_arec_u4 = u; vr_arec_d4 = d; }
	G->vr_arec_u4 = u;
	G->vr_arec_d4 = d;
	// };
}

// vr_attach_test.qc:1104
int VR_AREC_DaggerGun (int p, float xHand, float xSlot)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AREC_DaggerGun, 2);
	int dg, r;
	// VRGiveEntWeapon(p, xHand, WID_SWORD, VR_ADMelee_Flags(VR_SWORDKIND_DAGGER), 0);
	F(OFS_RETURN) = qc::VR_ADMelee_Flags(G->IID_EMPATHY_SHIELDS_);
	qc::VRGiveEntWeapon(p, xHand, 13.0f, F(OFS_RETURN), 0.0f);
	// entity dg = VRGetEntWeaponInst(p, xHand);
	dg = qc::VRGetEntWeaponInst(p, xHand);
	// VRGiveEntWeapon(p, xHand, WID_NAILGUN, 0, 24);
	qc::VRGiveEntWeapon(p, xHand, 6.0f, 0.0f, 24.0f);
	// entity r = VRGetEntWeaponInst(p, xHand);
	r = qc::VRGetEntWeaponInst(p, xHand);
	// r.wi_attach = VR_ATT_DAGGER;
	Ent (r).set (&qfields::wi_attach, G->VR_ATT_DAGGER_);
	// r.wi_attach_inst = dg;
	Ent (r).set (&qfields::wi_attach_inst, Ent (dg));
	// VR_AREC_Note(xSlot, r.wi_uid, dg.wi_uid);
	qc::VR_AREC_Note(xSlot, E(r)->wi_uid, E(dg)->wi_uid);
	// return r;
	return r;
}

// vr_attach_test.qc:1116
void VR_AREC_Set ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AREC_Set, 4);
	float hs, hs2, t0, t2, t3;
	int p, oldself, keep, h, l, bd, t1;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// entity oldself = self;
	oldself = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// cvar_set("vr_attach_daggers", "1");
	QBUILTIN(qb::cvar_set, QSTR(51599, "vr_attach_daggers"), QSTR(54853, "1"));
	// p.items = p.items | IT_NAILGUN;
	Ent (p).set (&qfields::items, (float)((int)E(p)->items | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	// p.ammo_nails = max(p.ammo_nails, 100);
	F(OFS_RETURN) = qbi::max_(E(p)->ammo_nails, 100.0f);
	Ent (p).set (&qfields::ammo_nails, F(OFS_RETURN));
	// VR_AREC_DaggerGun(p, cVR_MainHand, 1);
	qc::VR_AREC_DaggerGun(p, G->TRUE_, 1.0f);
	// VRMoveEntWeaponInst(p, cVR_MainHand, cVR_OffHand);
	qc::VRMoveEntWeaponInst(p, G->TRUE_, G->cVR_OffHand);
	// p.weapon2 = WID_NAILGUN;
	Ent (p).set (&qfields::weapon2, 6.0f);
	// p.weaponflags2 = 0;
	Ent (p).set (&qfields::weaponflags2, 0.0f);
	// VR_AREC_DaggerGun(p, cVR_MainHand, 0);
	qc::VR_AREC_DaggerGun(p, G->TRUE_, 0.0f);
	// entity keep = VRGetEntWeaponInst(p, cVR_MainHand);
	keep = qc::VRGetEntWeaponInst(p, G->TRUE_);
	// VRSetEntWeaponInst(p, cVR_MainHand, world);
	qc::VRSetEntWeaponInst(p, G->TRUE_, G->world.ofs ());
	// entity h = VR_AREC_DaggerGun(p, cVR_MainHand, 2);
	h = qc::VR_AREC_DaggerGun(p, G->TRUE_, 2.0f);
	// float hs = QVR_HS_LEFT_HIP_HOLSTER;
	hs = G->AID_LAVA_NAILS_;
	// setHolsterWeapon(hs, WID_NAILGUN);
	qc::setHolsterWeapon(hs, 6.0f);
	// setHolsterWeaponModel(hs, WeaponIdToModel(WID_NAILGUN, 0));
	I(OFS_RETURN) = qc::WeaponIdToModel(6.0f, 0.0f);
	qc::setHolsterWeaponModel(hs, QI(F(OFS_RETURN)));
	// setHolsterWeaponFlags(hs, 0);
	qc::setHolsterWeaponFlags(hs, 0.0f);
	// VRSetEntHolsterWeaponInst(p, hs, h);
	qc::VRSetEntHolsterWeaponInst(p, hs, h);
	// VRSetEntWeaponInst(p, cVR_MainHand, world);
	qc::VRSetEntWeaponInst(p, G->TRUE_, G->world.ofs ());
	// entity l = VR_AREC_DaggerGun(p, cVR_MainHand, 3);
	l = qc::VR_AREC_DaggerGun(p, G->TRUE_, 3.0f);
	// makevectors(p.angles);
	QBUILTIN(qb::makevectors, E(p)->angles);
	// vr_arec_lying = CreateThrownWeapon(p, WID_NAILGUN, 0, l, p.origin + v_forward * 64 + '0 0 8', '0 0 0', '0 0 0', '0 0 0',
	// FALSE, FALSE, 0);
	F(54559) = G->cVR_OffHand;
	F(54562) = G->cVR_OffHand;
	F(54605) = 0.0f;
	G->vr_arec_lying = Ent (QCALLI(qc::CreateThrownWeapon, p, 6.0f, 0.0f, l, (E(p)->origin + (G->v_forward * 64.0f)) + glm::vec3(0.0f, 0.0f, 8.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f)));
	// VRSetEntWeaponInst(p, cVR_MainHand, keep);
	qc::VRSetEntWeaponInst(p, G->TRUE_, keep);
	// vr_arec_stow = spawn();
	G->vr_arec_stow = Ent (QBUILTINI(qb::spawn));
	// vr_arec_stow.classname = "vr_test_stow";
	Ent (G->vr_arec_stow).set (&qfields::classname, game::Str (QSTR(60139, "vr_test_stow")));
	// vr_arec_stow.vr_ag_main_inst = WeaponInst_New(24);
	I(OFS_RETURN) = qc::WeaponInst_New(24.0f);
	Ent (G->vr_arec_stow).set (&qfields::vr_ag_main_inst, Ent (I(OFS_RETURN)));
	// VRGiveEntWeapon(p, cVR_OffHand, WID_SWORD, VR_ADMelee_Flags(VR_SWORDKIND_DAGGER), 0);
	F(OFS_RETURN) = qc::VR_ADMelee_Flags(G->IID_EMPATHY_SHIELDS_);
	qc::VRGiveEntWeapon(p, G->cVR_OffHand, 13.0f, F(OFS_RETURN), 0.0f);
	// entity bd = VRGetEntWeaponInst(p, cVR_OffHand);
	bd = qc::VRGetEntWeaponInst(p, G->cVR_OffHand);
	// vr_arec_bad = spawn();
	G->vr_arec_bad = Ent (QBUILTINI(qb::spawn));
	// vr_arec_bad.classname = "weapon_dagger";
	Ent (G->vr_arec_bad).set (&qfields::classname, game::Str (QSTR(56871, "weapon_dagger")));
	// vr_arec_bad.wi_clip = 23;
	Ent (G->vr_arec_bad).set (&qfields::wi_clip, 23.0f);
	// vr_arec_bad.wi_attach = VR_ATT_DAGGER;
	Ent (G->vr_arec_bad).set (&qfields::wi_attach, G->VR_ATT_DAGGER_);
	// vr_arec_bad.wi_attach_inst = bd;
	Ent (G->vr_arec_bad).set (&qfields::wi_attach_inst, Ent (bd));
	// VR_AREC_Note(4, vr_arec_stow.vr_ag_main_inst.wi_uid, bd.wi_uid);
	qc::VR_AREC_Note(4.0f, E(E(G->vr_arec_stow)->vr_ag_main_inst)->wi_uid, E(bd)->wi_uid);
	// float hs2 = QVR_HS_RIGHT_HIP_HOLSTER;
	hs2 = G->QVR_HS_RIGHT_HIP_HOLSTER_;
	// setHolsterWeapon(hs2, WID_NAILGUN);
	qc::setHolsterWeapon(hs2, 6.0f);
	// setHolsterWeaponModel(hs2, WeaponIdToModel(WID_NAILGUN, 0));
	I(OFS_RETURN) = qc::WeaponIdToModel(6.0f, 0.0f);
	qc::setHolsterWeaponModel(hs2, QI(F(OFS_RETURN)));
	// setHolsterWeaponFlags(hs2, 0);
	qc::setHolsterWeaponFlags(hs2, 0.0f);
	// VRSetEntHolsterWeaponInst(p, hs2, vr_arec_bad);
	qc::VRSetEntHolsterWeaponInst(p, hs2, G->vr_arec_bad.ofs ());
	// VRSetEntWeaponInst(p, cVR_OffHand, WeaponInst_Find(VR_AREC_Uid(1)));
	I(OFS_RETURN) = qc::WeaponInst_Find(qc::VR_AREC_Uid(1.0f));
	qc::VRSetEntWeaponInst(p, G->cVR_OffHand, QI(F(OFS_RETURN)));
	// p.weapon2 = WID_NAILGUN;
	Ent (p).set (&qfields::weapon2, 6.0f);
	// p.weaponflags2 = 0;
	Ent (p).set (&qfields::weaponflags2, 0.0f);
	// W_SetCurrentAmmoFor(cVR_MainHand);
	qc::W_SetCurrentAmmoFor(G->TRUE_);
	// W_SetCurrentAmmoFor(cVR_OffHand);
	qc::W_SetCurrentAmmoFor(G->cVR_OffHand);
	// bprint(sprintf("attachrec: set (guns #%g #%g #%g #%g, stowed #%g)\n", VR_AREC_Uid(0), VR_AREC_Uid(1), VR_AREC_Uid(2),
	F(OFS_RETURN) = qc::VR_AREC_Uid(0.0f);
	t0 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_AREC_Uid(1.0f);
	t1 = QI(F(OFS_RETURN));
	F(OFS_RETURN) = qc::VR_AREC_Uid(2.0f);
	// VR_AREC_Uid(3), VR_AREC_Uid(4)));
	t2 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_AREC_Uid(3.0f);
	t3 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_AREC_Uid(4.0f);
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(60140, "attachrec: set (guns #%g #%g #%g #%g, stowed #%g)\n"), t0, t1, t2, t3, F(OFS_RETURN)));
	// self = oldself;
	G->self = Ent (oldself);
	// };
}

// vr_attach_test.qc:1176
void VR_AREC_CheckGun (int r, float xSlot, int xWhere)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AREC_CheckGun, 3);
	float t0;
	int t1 = I(77504); // (read before written on a path: the VM's slot)
	int d;
	// entity d = r.wi_attach_inst;
	d = E(r)->wi_attach_inst.ofs ();
	// VR_Test_Check(r != world && r.classname == "weapon_inst" && r.wi_uid == VR_AREC_Uid(xSlot) && r.wi_attach == VR_ATT_DAGGER &&
	t0 = r != G->world.ofs ();
	if (QI(t0))
	{
		t1 = QI(QCPP_SEQ(E(r)->classname, QSTR(53470, "weapon_inst")));
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		t1 = QI(E(r)->wi_uid);
		t1 = QI(QF(t1) == qc::VR_AREC_Uid(xSlot));
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		t1 = QI(E(r)->wi_attach == G->VR_ATT_DAGGER_);
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		// d.classname == "weapon_inst" && d.wi_uid == VR_AREC_Dg(xSlot),
		t1 = QI(QCPP_SEQ(E(d)->classname, QSTR(53470, "weapon_inst")));
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		t1 = QI(E(d)->wi_uid);
		t1 = QI(QF(t1) == qc::VR_AREC_Dg(xSlot));
	}
	t0 = t0 && QF(t1);
	// xWhere, r.classname, r.wi_uid, VR_AREC_Uid(xSlot), r.wi_attach, d.wi_uid, VR_AREC_Dg(xSlot)));
	F(OFS_RETURN) = qc::VR_AREC_Uid(xSlot);
	t1 = QI(F(OFS_RETURN));
	F(OFS_RETURN) = qc::VR_AREC_Dg(xSlot);
	QBUILTIN(qb::sprintf, QSTR(60141, "%s: the same record (%s #%g, was #%g), its dagger on it (att..."), xWhere, E(r)->classname.bits (), E(r)->wi_uid, t1, E(r)->wi_attach, E(d)->wi_uid, F(OFS_RETURN));
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// };
}

// vr_attach_test.qc:1185
void VR_AREC_Check ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AREC_Check, 4);
	float t1 = F(77505); // (read before written on a path: the VM's slot)
	float t4 = F(77508); // (read before written on a path: the VM's slot)
	float t2, t6;
	int p, oldself, s, b, d, t0, t3, t7;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// entity oldself = self;
	oldself = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// VR_Test_BeginFlags("attachrec", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags(QSTR(60142, "attachrec"), G->TRUE_);
	// VR_AREC_CheckGun(VRGetEntWeaponInst(p, cVR_MainHand), 0, "the main hand's nailgun");
	qc::VR_AREC_CheckGun(QI(QF(qc::VRGetEntWeaponInst(p, G->TRUE_))), 0.0f, QSTR(60143, "the main hand's nailgun"));
	// VR_AREC_CheckGun(VRGetEntWeaponInst(p, cVR_OffHand), 1, "the off hand's nailgun (moved there)");
	qc::VR_AREC_CheckGun(QI(QF(qc::VRGetEntWeaponInst(p, G->cVR_OffHand))), 1.0f, QSTR(60144, "the off hand's nailgun (moved there)"));
	// VR_AREC_CheckGun(VRGetEntHolsterWeaponInst(p, QVR_HS_LEFT_HIP_HOLSTER), 2, "the holstered nailgun");
	qc::VR_AREC_CheckGun(QI(QF(qc::VRGetEntHolsterWeaponInst(p, G->AID_LAVA_NAILS_))), 2.0f, QSTR(60145, "the holstered nailgun"));
	// VR_AREC_CheckGun(vr_arec_lying.weaponinst, 3, "the lying nailgun");
	qc::VR_AREC_CheckGun(QI(E(G->vr_arec_lying)->weaponinst.bits ()), 3.0f, QSTR(60146, "the lying nailgun"));
	// entity s = vr_arec_stow.vr_ag_main_inst;
	s = E(G->vr_arec_stow)->vr_ag_main_inst.ofs ();
	// VR_Test_Check(s.classname == "weapon_inst" && s.wi_uid == VR_AREC_Uid(4),
	t0 = QI(QCPP_SEQ(E(s)->classname, QSTR(53470, "weapon_inst")));
	if (t0)
	{
		t1 = E(s)->wi_uid;
		t1 = t1 == qc::VR_AREC_Uid(4.0f);
	}
	t0 = QI(QF(t0) && t1);
	// sprintf("an armed grunt's stowed gun's record kept by the sweep (%s #%g, was #%g)", s.classname, s.wi_uid, VR_AREC_Uid(4)));
	F(OFS_RETURN) = qc::VR_AREC_Uid(4.0f);
	QBUILTIN(qb::sprintf, QSTR(60147, "an armed grunt's stowed gun's record kept by the sweep (%s #..."), E(s)->classname.bits (), E(s)->wi_uid, F(OFS_RETURN));
	qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
	// entity b = VRGetEntHolsterWeaponInst(p, QVR_HS_RIGHT_HIP_HOLSTER);
	b = qc::VRGetEntHolsterWeaponInst(p, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// VR_Test_Check(b.classname == "weapon_inst" && b.wi_uid > 0 && b.wi_clip == 23 && b.wi_attach == VR_ATT_DAGGER &&
	t0 = QI(QCPP_SEQ(E(b)->classname, QSTR(53470, "weapon_inst")));
	if (t0)
	{
		t1 = E(b)->wi_uid > 0.0f;
	}
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		t1 = E(b)->wi_clip == 23.0f;
	}
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		t1 = E(b)->wi_attach == G->VR_ATT_DAGGER_;
	}
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		// b.wi_attach_inst.wi_uid == VR_AREC_Dg(4) && b.wi_attach_inst.classname == "weapon_inst",
		t1 = E(E(b)->wi_attach_inst)->wi_uid;
		t1 = t1 == qc::VR_AREC_Dg(4.0f);
	}
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		t1 = QCPP_SEQ(E(E(b)->wi_attach_inst)->classname, QSTR(53470, "weapon_inst"));
	}
	t0 = QI(QF(t0) && t1);
	// b.classname, b.wi_uid, b.wi_clip, b.wi_attach, b.wi_attach_inst.wi_uid, VR_AREC_Dg(4)));
	t1 = E(b)->wi_attach_inst.bits ();
	F(OFS_RETURN) = qc::VR_AREC_Dg(4.0f);
	QBUILTIN(qb::sprintf, QSTR(60148, "the broken record made a record at the load (%s #%g, clip %g..."), E(b)->classname.bits (), E(b)->wi_uid, E(b)->wi_clip, E(b)->wi_attach, E(QI(t1))->wi_uid, F(OFS_RETURN));
	qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
	// VR_Test_Check(vr_arec_bad.wi_attach == 0 && vr_arec_bad.wi_attach_inst == world && wi_repaired >= 1,
	t0 = QI(E(G->vr_arec_bad)->wi_attach == 0.0f);
	if (t0)
	{
		t1 = E(G->vr_arec_bad)->wi_attach_inst == G->world;
	}
	t0 = QI(QF(t0) && t1);
	t0 = QI(QF(t0) && (G->wi_repaired >= 1.0f));
	// sprintf("... the entity it was keeps none of it (attachment %g; %g repaired)", vr_arec_bad.wi_attach, wi_repaired));
	QBUILTIN(qb::sprintf, QSTR(60149, "... the entity it was keeps none of it (attachment %g; %g re..."), E(G->vr_arec_bad)->wi_attach, G->wi_repaired);
	qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
	// VRSetHandEmpty(p, cVR_OffHand);
	qc::VRSetHandEmpty(p, G->cVR_OffHand);
	// VR_Attach_Key(p);
	qc::VR_Attach_Key(p);
	// entity d = VRGetEntWeaponInst(p, cVR_OffHand);
	d = qc::VRGetEntWeaponInst(p, G->cVR_OffHand);
	// VR_Test_Check(VRGetEntWeapon(p, cVR_OffHand) == WID_SWORD && d.wi_uid == VR_AREC_Dg(0) &&
	t2 = E(p)->weapon2;
	t3 = QI(((E(p)->weapon * 0.0f) + t2) == 13.0f);
	if (t3)
	{
		t4 = E(d)->wi_uid;
		t4 = t4 == qc::VR_AREC_Dg(0.0f);
	}
	t3 = QI(QF(t3) && t4);
	if (t3)
	{
		// VRGetEntWeaponInst(p, cVR_MainHand).wi_attach == 0,
		t4 = E(qc::VRGetEntWeaponInst(p, G->TRUE_))->wi_attach;
		t4 = t4 == 0.0f;
	}
	t3 = QI(QF(t3) && t4);
	// VRGetEntWeapon(p, cVR_OffHand), d.wi_uid, VR_AREC_Dg(0)));
	t6 = E(p)->weapon2;
	t7 = QI((E(p)->weapon * 0.0f) + t6);
	F(OFS_RETURN) = qc::VR_AREC_Dg(0.0f);
	QBUILTIN(qb::sprintf, QSTR(60150, "the Attach key takes the main hand's dagger off into the off..."), t7, E(d)->wi_uid, F(OFS_RETURN));
	qc::VR_Test_Check(QF(t3), QI(F(OFS_RETURN)));
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// self = oldself;
	G->self = Ent (oldself);
	// };
}

// vr_attach_test.qc:1219
void VR_AT_HolsterOne (float xHs, float xWid, float xFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_HolsterOne, 4);
	int p, r;
	// entity p = self;
	p = G->self.ofs ();
	// setHolsterWeapon(xHs, xWid);
	qc::setHolsterWeapon(xHs, xWid);
	// setHolsterWeaponModel(xHs, WeaponIdToModel(xWid, 0));
	I(OFS_RETURN) = qc::WeaponIdToModel(xWid, 0.0f);
	qc::setHolsterWeaponModel(xHs, QI(F(OFS_RETURN)));
	// setHolsterWeaponFlags(xHs, xFlags);
	qc::setHolsterWeaponFlags(xHs, xFlags);
	// entity r = WeaponInst_New(0);
	r = qc::WeaponInst_New(0.0f);
	// r.wi_attach = VR_ATT_BAYONET;
	Ent (r).set (&qfields::wi_attach, G->TRUE_);
	// VRSetEntHolsterWeaponInst(p, xHs, r);
	qc::VRSetEntHolsterWeaponInst(p, xHs, r);
	// };
}

// vr_attach_test.qc:1230
void VR_AT_HolsterSet ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_HolsterSet, 4);
	int p, oldself;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// entity oldself = self;
	oldself = G->self.ofs ();
	// self = p; // (setHolsterWeapon reads self)
	G->self = Ent (p);
	// VRSetHandEmpty(p, cVR_MainHand);
	qc::VRSetHandEmpty(p, G->TRUE_);
	// VRSetHandEmpty(p, cVR_OffHand);
	qc::VRSetHandEmpty(p, G->cVR_OffHand);
	// p.items = p.items | IT_SHOTGUN | IT_SUPER_SHOTGUN;
	Ent (p).set (&qfields::items, (float)((int)(float)((int)E(p)->items | (int)G->TRUE_) | (int)G->VR_ATT_DAGGER_));
	// VR_AT_HolsterOne(QVR_HS_RIGHT_HIP_HOLSTER, WID_SHOTGUN, 0);
	qc::VR_AT_HolsterOne(G->QVR_HS_RIGHT_HIP_HOLSTER_, 4.0f, 0.0f);
	// VR_AT_HolsterOne(QVR_HS_LEFT_HIP_HOLSTER, WID_SUPER_SHOTGUN, QVR_WPNFLAG_SSG_OPEN);
	qc::VR_AT_HolsterOne(G->AID_LAVA_NAILS_, 5.0f, G->FL_MONSTER_);
	// bprint("attachholster: set\n");
	QBUILTIN(qb::bprint, QSTR(60151, "attachholster: set\n"));
	// self = oldself;
	G->self = Ent (oldself);
	// };
}

// vr_attach_test.qc:1256
float VR_AT_EntNum (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_EntNum, 2);
	float n;
	int f;
	// float n = 0;
	n = 0.0f;
	// for(entity f = world; f != e && n < 8192; f = nextent(f))
	f = G->world.ofs ();
	for (;;)
	{
		frame.loop (4);
		if (!((f != e) && (n < 8192.0f))) break;
		// n++;
		n = n + 1.0f;
		// }
		f = QBUILTINI(qb::nextent, f);
	}
	// return n;
	return n;
}

// vr_attach_test.qc:1266
void VR_AttachMPTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AttachMPTest_Frame, 2);
	float t1 = F(77525); // (read before written on a path: the VM's slot)
	float t2 = F(77526); // (read before written on a path: the VM's slot)
	float ask, who, dwho, mover, i, ternary_77521, t0, t3, t4, t7;
	int oldself, p, dself, dp, pm, near_, po, q, hol, ternary, w, mo, pp, t8;
	glm::vec3 to, look, v0;
	// float ask = cvar_hget(cvarh_vr_dm_test);
	ask = qbi::cvar_hget(G->cvarh_vr_dm_test);
	// if(ask == 25)
	if (ask == 25.0f)
	{
		// cvar_set("vr_dm_test", "0");
		QBUILTIN(qb::cvar_set, QSTR(51903, "vr_dm_test"), QSTR(53525, "0"));
		// float who = cvar_hget(cvarh_vr_dm_test_who);
		who = qbi::cvar_hget(G->cvarh_vr_dm_test_who);
		// entity oldself = self;
		oldself = G->self.ofs ();
		// for(entity p = VR_Player(); p; p = VR_NextPlayer(p))
		p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		for (;;)
		{
			frame.loop (1);
			if (!p) break;
			// if(VR_AT_EntNum(p) == who && p.health > 0 && VRIsHandEmpty(p, cVR_OffHand) && VR_Carry_Held(p, cVR_OffHand) == world)
			t0 = qc::VR_AT_EntNum(p) == who;
			if (QI(t0))
			{
				t1 = E(p)->health > 0.0f;
			}
			t0 = (t0 && t1) && qc::VRIsHandEmpty(p, G->cVR_OffHand);
			if (QI(t0))
			{
				I(OFS_RETURN) = qc::VR_Carry_Held(p, G->cVR_OffHand);
				t1 = I(OFS_RETURN) == G->world.ofs ();
			}
			if (t0 && t1)
			{
				// self = p;
				G->self = Ent (p);
				// VR_AT_Bayonet(cVR_OffHand);
				qc::VR_AT_Bayonet(G->cVR_OffHand);
				// self = oldself;
				G->self = Ent (oldself);
				// bprint(sprintf("attachmp: bayonet in player %g's off hand\n", who));
				QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(60152, "attachmp: bayonet in player %g's off hand\n"), who));
				// return;
				return;
			}
			// }
			p = QBUILTINI(qb::find, p, fld::classname, QSTR(53483, "player"));
		}
		// bprint(sprintf("attachmp: no player %g with an empty off hand\n", who));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(60153, "attachmp: no player %g with an empty off hand\n"), who));
	}
	// if(ask == 28) // (mpsync) a dagger (Daggers as Bayonets) given into the empty off hand, as 25's bayonet
	if (ask == 28.0f)
	{
		// cvar_set("vr_dm_test", "0");
		QBUILTIN(qb::cvar_set, QSTR(51903, "vr_dm_test"), QSTR(53525, "0"));
		// float dwho = cvar_hget(cvarh_vr_dm_test_who);
		dwho = qbi::cvar_hget(G->cvarh_vr_dm_test_who);
		// entity dself = self;
		dself = G->self.ofs ();
		// for(entity dp = VR_Player(); dp; dp = VR_NextPlayer(dp))
		dp = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		for (;;)
		{
			frame.loop (1);
			if (!dp) break;
			// if(VR_AT_EntNum(dp) == dwho && dp.health > 0 && VRIsHandEmpty(dp, cVR_OffHand) && VR_Carry_Held(dp, cVR_OffHand) == world)
			t0 = qc::VR_AT_EntNum(dp) == dwho;
			if (QI(t0))
			{
				t1 = E(dp)->health > 0.0f;
			}
			t0 = (t0 && t1) && qc::VRIsHandEmpty(dp, G->cVR_OffHand);
			if (QI(t0))
			{
				I(OFS_RETURN) = qc::VR_Carry_Held(dp, G->cVR_OffHand);
				t1 = I(OFS_RETURN) == G->world.ofs ();
			}
			if (t0 && t1)
			{
				// self = dp;
				G->self = Ent (dp);
				// VRGiveEntWeapon(self, cVR_OffHand, WID_SWORD, VR_ADMelee_Flags(VR_SWORDKIND_DAGGER), 0);
				F(OFS_RETURN) = qc::VR_ADMelee_Flags(G->IID_EMPATHY_SHIELDS_);
				qc::VRGiveEntWeapon(G->self.ofs (), G->cVR_OffHand, 13.0f, F(OFS_RETURN), 0.0f);
				// W_SetCurrentAmmo();
				qc::W_SetCurrentAmmo();
				// self = dself;
				G->self = Ent (dself);
				// bprint(sprintf("attachmp: dagger in player %g's off hand\n", dwho));
				QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(60154, "attachmp: dagger in player %g's off hand\n"), dwho));
				// return;
				return;
			}
			// }
			dp = QBUILTINI(qb::find, dp, fld::classname, QSTR(53483, "player"));
		}
		// bprint(sprintf("attachmp: no player %g with an empty off hand\n", dwho));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(60153, "attachmp: no player %g with an empty off hand\n"), dwho));
	}
	// if(ask == 27)
	if (ask == 27.0f)
	{
		// cvar_set("vr_dm_test", "0");
		QBUILTIN(qb::cvar_set, QSTR(51903, "vr_dm_test"), QSTR(53525, "0"));
		// float mover = cvar_hget(cvarh_vr_dm_test_who);
		mover = qbi::cvar_hget(G->cvarh_vr_dm_test_who);
		// vector to = [cvar_hget(cvarh_vr_dm_test_x), cvar_hget(cvarh_vr_dm_test_y), cvar_hget(cvarh_vr_dm_test_z)];
		t0 = qbi::cvar_hget(G->cvarh_vr_dm_test_x);
		t1 = qbi::cvar_hget(G->cvarh_vr_dm_test_y);
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_dm_test_z);
		v0.x = t0;
		v0.y = t1;
		v0.z = F(OFS_RETURN);
		to = v0;
		// for(entity pm = VR_Player(); pm; pm = VR_NextPlayer(pm))
		pm = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		for (;;)
		{
			frame.loop (1);
			if (!pm) break;
			// if(VR_AT_EntNum(pm) == mover && pm.health > 0)
			t0 = qc::VR_AT_EntNum(pm) == mover;
			if (QI(t0))
			{
				t1 = E(pm)->health > 0.0f;
			}
			if (t0 && t1)
			{
				// entity near = world;
				near_ = G->world.ofs ();
				// for(entity po = VR_Player(); po; po = VR_NextPlayer(po))
				po = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
				for (;;)
				{
					frame.loop (1);
					if (!po) break;
					// if(po != pm && po.health > 0 && (near == world || vlen(po.origin - to) < vlen(near.origin - to)))
					t0 = po != pm;
					if (QI(t0))
					{
						t1 = E(po)->health > 0.0f;
					}
					t0 = t0 && t1;
					if (QI(t0))
					{
						t1 = near_ == G->world.ofs ();
						if (!QI(t1))
						{
							t2 = qbi::vlen(E(po)->origin - to);
							t2 = t2 < qbi::vlen(E(near_)->origin - to);
						}
						t1 = t1 || t2;
					}
					if (t0 && t1)
					{
						// near = po;
						near_ = po;
					}
					// }
					po = QBUILTINI(qb::find, po, fld::classname, QSTR(53483, "player"));
				}
				// setorigin(pm, to);
				QBUILTIN(qb::setorigin, pm, to);
				// pm.velocity = '0 0 0';
				Ent (pm).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
				// pm.flags = pm.flags - (pm.flags & FL_ONGROUND);
				t0 = E(pm)->flags - (float)((int)E(pm)->flags & (int)G->FL_ONGROUND_);
				Ent (pm).set (&qfields::flags, t0);
				// if(near != world)
				if (near_ != G->world.ofs ())
				{
					// vector look = near.origin - to;
					look = E(near_)->origin - to;
					// look_z = 0;
					look.z = 0.0f;
					// pm.v_angle = pm.angles = vectoangles(look);
					QBUILTIN(qb::vectoangles, look);
					Ent (pm).set (&qfields::angles, QV(OFS_RETURN));
					Ent (pm).set (&qfields::v_angle, QV(OFS_RETURN));
					// pm.fixangle = TRUE;
					Ent (pm).set (&qfields::fixangle, G->TRUE_);
				}
				// bprint(sprintf("attachmp: player %g put at %v\n", mover, to));
				QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(60155, "attachmp: player %g put at %v\n"), mover, to));
				// return;
				return;
			}
			// }
			pm = QBUILTINI(qb::find, pm, fld::classname, QSTR(53483, "player"));
		}
		// bprint(sprintf("attachmp: no player %g to put\n", mover));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(60156, "attachmp: no player %g to put\n"), mover));
	}
	// if(ask == 26)
	if (ask == 26.0f)
	{
		// cvar_set("vr_dm_test", "0");
		QBUILTIN(qb::cvar_set, QSTR(51903, "vr_dm_test"), QSTR(53525, "0"));
		// for(entity q = VR_Player(); q; q = VR_NextPlayer(q))
		q = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		for (;;)
		{
			frame.loop (1);
			if (!q) break;
			// string hol = "";
			hol = QSTR(53425, "");
			// for(float i = 2; i < 8; i++)
			i = 2.0f;
			for (;;)
			{
				frame.loop (2);
				if (!(i < 8.0f)) break;
				// hol = sprintf("%s%s%g", hol, i > 2 ? "," : "", VR_Attach_Of(VR_Attach_Carried(q, i)));
				if (i > 2.0f)
				{
					ternary = QSTR(60158, ",");
				}
				else
				{
					ternary = QSTR(53425, "");
				}
				F(OFS_RETURN) = qc::VR_Attach_Of(QI(QF(qc::VR_Attach_Carried(q, i))));
				hol = QBUILTINI(qb::sprintf, QSTR(60157, "%s%s%g"), hol, ternary, F(OFS_RETURN));
				// }
				i = i + 1.0f;
			}
			// bprint(sprintf("attachmp: player ent=%g main=%g,%g off=%g,%g holsters=%s\n", VR_AT_EntNum(q), VRGetEntWeapon(q, cVR_MainHand),
			t0 = qc::VR_AT_EntNum(q);
			t1 = E(q)->weapon;
			t4 = t1 + (E(q)->weapon2 * 0.0f);
			// VR_Attach_Of(VRGetEntWeaponInst(q, cVR_MainHand)), VRGetEntWeapon(q, cVR_OffHand),
			t3 = qc::VR_Attach_Of(QI(QF(qc::VRGetEntWeaponInst(q, G->TRUE_))));
			t7 = E(q)->weapon2;
			t8 = QI((E(q)->weapon * 0.0f) + t7);
			// VR_Attach_Of(VRGetEntWeaponInst(q, cVR_OffHand)), hol));
			F(OFS_RETURN) = qc::VR_Attach_Of(QI(QF(qc::VRGetEntWeaponInst(q, G->cVR_OffHand))));
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(60159, "attachmp: player ent=%g main=%g,%g off=%g,%g holsters=%s\n"), t0, t4, t3, t8, F(OFS_RETURN), hol));
			// }
			q = QBUILTINI(qb::find, q, fld::classname, QSTR(53483, "player"));
		}
		// for(entity w = find(world, classname, "thrown_weapon"); w; w = find(w, classname, "thrown_weapon"))
		w = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
		for (;;)
		{
			frame.loop (1);
			if (!w) break;
			// VR_Attach_Of(w.weaponinst), VR_AxeStick_IsStuck(w) ? 1 : 0, vlen(w.velocity), w.origin_x, w.origin_y, w.origin_z));
			F(OFS_RETURN) = qc::VR_Attach_Of(QI(E(w)->weaponinst.bits ()));
			t0 = F(OFS_RETURN);
			t3 = qc::VR_AxeStick_IsStuck(w) != 0.0f;
			if (QI(t3))
			{
				ternary_77521 = 1.0f;
			}
			else
			{
				ternary_77521 = 0.0f;
			}
			F(OFS_RETURN) = qbi::vlen(E(w)->velocity);
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(60160, "attachmp: lying wid=%g attach=%g stuck=%g speed=%.0f at=%.0f..."), E(w)->weapon, t0, ternary_77521, F(OFS_RETURN), E(w)->origin.x, E(w)->origin.y, E(w)->origin.z));
			// }
			w = QBUILTINI(qb::find, w, fld::classname, QSTR(53762, "thrown_weapon"));
		}
		// for(entity mo = nextent(world); mo; mo = nextent(mo))
		mo = QBUILTINI(qb::nextent, G->world);
		for (;;)
		{
			frame.loop (1);
			if (!mo) break;
			// if((mo.flags & FL_MONSTER) && mo.health > 0)
			t0 = (float)((int)E(mo)->flags & (int)G->FL_MONSTER_);
			t3 = t0 != 0.0f;
			if (QI(t3))
			{
				t3 = E(mo)->health > 0.0f;
			}
			if (t0 && t3)
			{
				// for(entity pp = VR_Player(); pp; pp = VR_NextPlayer(pp))
				pp = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
				for (;;)
				{
					frame.loop (1);
					if (!pp) break;
					// if(vlen(mo.origin - pp.origin) < 160)
					t0 = qbi::vlen(E(mo)->origin - E(pp)->origin) < 160.0f;
					if (QI(t0))
					{
						// bprint(sprintf("attachmp: monster ent=%g class=%s health=%g\n", VR_AT_EntNum(mo), mo.classname, mo.health));
						F(OFS_RETURN) = qc::VR_AT_EntNum(mo);
						QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(60161, "attachmp: monster ent=%g class=%s health=%g\n"), F(OFS_RETURN), E(mo)->classname.bits (), E(mo)->health));
						// break;
						break;
					}
					// }
					pp = QBUILTINI(qb::find, pp, fld::classname, QSTR(53483, "player"));
				}
			}
			// }
			mo = QBUILTINI(qb::nextent, mo);
		}
		// bprint(sprintf("attachmp: propshots=%g\n", vr_wfired_propshots)); // (mpsync: the shots stuck guns fired)
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(60162, "attachmp: propshots=%g\n"), G->vr_wfired_propshots));
		// bprint("attachmp: report done\n");
		QBUILTIN(qb::bprint, QSTR(60163, "attachmp: report done\n"));
	}
	// };
}

// vr_attach_test.qc:1389
float VR_ATG_Wid (float i)
{
	const FnFrame frame (fnum::VR_ATG_Wid, 2);
	// if(i == 0) return WID_NAILGUN;
	if (i == 0.0f)
	{
		return 6.0f;
	}
	// if(i == 1) return WID_GRENADE_LAUNCHER;
	if (i == 1.0f)
	{
		return 8.0f;
	}
	// if(i == 2) return WID_PROXIMITY_GUN;
	if (i == 2.0f)
	{
		return 9.0f;
	}
	// if(i == 3) return WID_ROCKET_LAUNCHER;
	if (i == 3.0f)
	{
		return 10.0f;
	}
	// if(i == 4) return WID_LIGHTNING;
	if (i == 4.0f)
	{
		return 11.0f;
	}
	// if(i == 5) return WID_LIGHTNING; // (the AD Plasma Gun: the lightning gun's upgrade)
	if (i == 5.0f)
	{
		return 11.0f;
	}
	// if(i == 6) return WID_GRUNTGUN;
	if (i == 6.0f)
	{
		return 15.0f;
	}
	// if(i == 7) return WID_ENFRIFLE;
	if (i == 7.0f)
	{
		return 16.0f;
	}
	// return WID_REVOLVER;
	return 31.0f;
}

// vr_attach_test.qc:1403
void VR_ATG_Give (float i, float xOn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ATG_Give, 3);
	float ternary, ternary_77503;
	int p;
	// entity p = self;
	p = G->self.ofs ();
	// VR_EH_Give(VR_ATG_Wid(i), 0);
	qc::VR_EH_Give(qc::VR_ATG_Wid(i), 0.0f);
	// vr_at_rec = VRGetEntWeaponInst(p, cVR_MainHand);
	G->vr_at_rec = Ent (qc::VRGetEntWeaponInst(p, G->TRUE_));
	// vr_at_rec.wi_adup = i == 5 ? ad_IT_UPGRADE_LG : 0;
	if (i == 5.0f)
	{
		ternary = G->QVR_VRBITS0_OFFHAND_RELOADING_;
	}
	else
	{
		ternary = 0.0f;
	}
	Ent (G->vr_at_rec).set (&qfields::wi_adup, ternary);
	// p.weaponmodel = VR_Attach_HandModel(p, cVR_MainHand);
	I(OFS_RETURN) = qc::VR_Attach_HandModel(p, G->TRUE_);
	Ent (p).set (&qfields::weaponmodel, game::Str (I(OFS_RETURN)));
	// vr_at_rec.wi_attach = xOn ? vr_at_kind : 0;
	if (xOn != 0.0f)
	{
		ternary_77503 = G->vr_at_kind;
	}
	else
	{
		ternary_77503 = 0.0f;
	}
	Ent (G->vr_at_rec).set (&qfields::wi_attach, ternary_77503);
	// p.ammo_shells = p.ammo_nails = p.ammo_rockets = p.ammo_cells = 100;
	Ent (p).set (&qfields::ammo_cells, 100.0f);
	Ent (p).set (&qfields::ammo_rockets, 100.0f);
	Ent (p).set (&qfields::ammo_nails, 100.0f);
	Ent (p).set (&qfields::ammo_shells, 100.0f);
	// vr_at_rec.wi_clip = VR_ClipSizeIn(p, cVR_MainHand);
	F(OFS_RETURN) = qc::VR_ClipSizeIn(p, G->TRUE_);
	Ent (G->vr_at_rec).set (&qfields::wi_clip, F(OFS_RETURN));
	// W_SetCurrentAmmoFor(cVR_MainHand);
	qc::W_SetCurrentAmmoFor(G->TRUE_);
	// VRSetAttackFinished(cVR_MainHand, 0);
	qc::VRSetAttackFinished(G->TRUE_, 0.0f);
	// };
}

// vr_attach_test.qc:1417
void VR_ATG_Report (int xWhere)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ATG_Report, 3);
	// localcmd(sprintf("echo attachguns_mark %s %s\nvr_attach_report\n", xWhere, VR_Attach_HandModel(self, cVR_MainHand)));
	I(OFS_RETURN) = qc::VR_Attach_HandModel(G->self.ofs (), G->TRUE_);
	QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(60164, "echo attachguns_mark %s %s\nvr_attach_report\n"), xWhere, F(OFS_RETURN)));
	// };
}

// vr_attach_test.qc:1422
void VR_ATG_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ATG_Frame, 4);
	float t5 = F(85557); // (read before written on a path: the VM's slot)
	float u, h, ternary, hurt, ternary_77509, wid6, ternary_77512, ternary_77513, shots, hurt2, ternary_77517, delayed, hs, hs2, ternary_77523, k, k2, t0, t1, t3;
	int p, w, what, ternary_77511, sw, ternary_77519, ternary_77522, oldSelf, e;
	glm::vec3 fits, v0;
	// entity p = self;
	p = G->self.ofs ();
	// float u = time - vr_at_t0;
	u = G->time - G->vr_at_t0;
	// float h = cVR_MainHand;
	h = G->TRUE_;
	// entity w = VR_EH_Blade();
	w = qc::VR_EH_Blade();
	// string what = VR_Attach_HandModel(p, h);
	what = qc::VR_Attach_HandModel(p, h);
	// if(u > VR_ET_GIVEUP && vr_at_s != 99)
	if ((u > G->MOVETYPE_BOUNCE_) && (G->vr_at_s != 99.0f))
	{
		// VR_Test_Check(FALSE, sprintf("timed out: gun %g state %g", vr_atg_i, vr_at_s));
		QBUILTIN(qb::sprintf, QSTR(60165, "timed out: gun %g state %g"), G->vr_atg_i, G->vr_at_s);
		qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
		// VR_AT_To(99);
		qc::VR_AT_To(99.0f);
	}
	// VR_AT_HoldGrunt();
	qc::VR_AT_HoldGrunt();
	// if(vr_at_s == 0)
	if (G->vr_at_s == 0.0f)
	{
		// setorigin(p, vr_eh_home - '0 40 0');
		QBUILTIN(qb::setorigin, p, G->vr_eh_home - glm::vec3(0.0f, 40.0f, 0.0f));
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// p.flags = p.flags | FL_GODMODE;
		Ent (p).set (&qfields::flags, (float)((int)E(p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
		// VRSetHandEmpty(p, cVR_OffHand);
		qc::VRSetHandEmpty(p, G->cVR_OffHand);
		// VRSetHandEmpty(p, h);
		qc::VRSetHandEmpty(p, h);
		// VR_ATG_Give(vr_atg_i, FALSE);
		qc::VR_ATG_Give(G->vr_atg_i, G->cVR_OffHand);
		// VR_AT_Attachment(cVR_OffHand);
		qc::VR_AT_Attachment(G->cVR_OffHand);
		// vr_at_count = vr_att_attached;
		G->vr_at_count = G->vr_att_attached;
		// vector fits = attachinfo(VR_Attach_HandModel(p, h), vr_at_kind, 0);
		F(OFS_PARM0) = QF(qc::VR_Attach_HandModel(p, h));
		F(OFS_PARM1) = G->vr_at_kind;
		F(OFS_PARM2) = 0.0f;
		QCPP_BUILTIN(314105, 3, 126); // attachinfo
		fits = QV(OFS_RETURN);
		// VR_Test_Check(fits_x > 0, sprintf("%s: a bayonet fits it", VR_Attach_HandModel(p, h)));
		t0 = fits.x > 0.0f;
		I(OFS_RETURN) = qc::VR_Attach_HandModel(p, h);
		QBUILTIN(qb::sprintf, QSTR(60166, "%s: a bayonet fits it"), F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// localcmd("impulse 52\n");
		QBUILTIN(qb::localcmd, QSTR(60104, "impulse 52\n"));
		// VR_AT_To(1);
		qc::VR_AT_To(1.0f);
		// };
		return;
	}
	// else if(vr_at_s == 1 && u > 0.1)
	t1 = u > 0.100000001f;
	if ((G->vr_at_s == 1.0f) && t1)
	{
		// VR_Test_Check(vr_at_rec.wi_attach == vr_at_kind && VR_AT_OffEmpty(p) && vr_att_attached == vr_at_count + 1,
		t0 = E(G->vr_at_rec)->wi_attach == G->vr_at_kind && qc::VR_AT_OffEmpty(p);
		if (QI(t0))
		{
			t1 = G->vr_att_attached == (G->vr_at_count + 1.0f);
		}
		t0 = t0 && t1;
		// sprintf("%s: J puts the bayonet in the off hand on", what));
		QBUILTIN(qb::sprintf, QSTR(60167, "%s: J puts the bayonet in the off hand on"), what);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// localcmd("impulse 52\n");
		QBUILTIN(qb::localcmd, QSTR(60104, "impulse 52\n"));
		// VR_AT_To(2);
		qc::VR_AT_To(2.0f);
		// };
		return;
	}
	// else if(vr_at_s == 2 && u > 0.1)
	if ((G->vr_at_s == 2.0f) && (u > 0.100000001f))
	{
		// VR_Test_Check(vr_at_rec.wi_attach == 0 && VR_AT_OffHolds(p), sprintf("%s: J again takes it off into the off hand", what));
		t0 = E(G->vr_at_rec)->wi_attach == 0.0f && qc::VR_AT_OffHolds(p);
		QBUILTIN(qb::sprintf, QSTR(60168, "%s: J again takes it off into the off hand"), what);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT_To(3);
		qc::VR_AT_To(3.0f);
		// };
		return;
	}
	// else if(vr_at_s == 3 && u > 0.3)
	if ((G->vr_at_s == 3.0f) && (u > 0.300000012f))
	{
		// localcmd("impulse 52\n");
		QBUILTIN(qb::localcmd, QSTR(60104, "impulse 52\n"));
		// VR_AT_To(4);
		qc::VR_AT_To(4.0f);
		// };
		return;
	}
	// else if(vr_at_s == 4 && u > 0.3)
	if ((G->vr_at_s == 4.0f) && (u > 0.300000012f))
	{
		// VR_Test_Check(vr_at_rec.wi_attach == vr_at_kind, sprintf("%s: J: on again", what));
		t0 = E(G->vr_at_rec)->wi_attach == G->vr_at_kind;
		QBUILTIN(qb::sprintf, QSTR(60169, "%s: J: on again"), what);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_ATG_Report("hand");
		qc::VR_ATG_Report(QSTR(57368, "hand"));
		// VR_PE_Grunt(42);
		qc::VR_PE_Grunt(42.0f);
		// vr_et_m.health = VR_AT_HEALTH;
		Ent (G->vr_et_m).set (&qfields::health, G->VR_EF_HEALTH_);
		// VR_AT_To(5);
		qc::VR_AT_To(5.0f);
		// };
		return;
	}
	// else if(vr_at_s == 5 && u > 0.6)
	if ((G->vr_at_s == 5.0f) && (u > 0.600000024f))
	{
		// vr_at_health = vr_et_m != world ? vr_et_m.health : 0;
		if (G->vr_et_m != G->world)
		{
			ternary = E(G->vr_et_m)->health;
		}
		else
		{
			ternary = 0.0f;
		}
		G->vr_at_health = ternary;
		// vr_atg_2h = VRGet2HAiming(p);
		G->vr_atg_2h = !(!(float)((int)E(p)->vrbits0 & (int)G->FL_MONSTER_));
		// vr_atg_model = what;
		G->vr_atg_model = game::Str (what);
		// localcmd("vr_flat_punch v\n");
		QBUILTIN(qb::localcmd, QSTR(59889, "vr_flat_punch v\n"));
		// VR_AT_To(6);
		qc::VR_AT_To(6.0f);
		// };
		return;
	}
	// else if(vr_at_s == 6 && (w != world || u > 0.9))
	t3 = G->vr_at_s == 6.0f;
	if (QI(t3))
	{
		t5 = (w != G->world.ofs ()) || (u > 0.899999976f);
	}
	if (t3 && t5)
	{
		// float hurt = vr_et_m != world ? vr_at_health - vr_et_m.health : 0;
		if (G->vr_et_m != G->world)
		{
			ternary_77509 = G->vr_at_health - E(G->vr_et_m)->health;
		}
		else
		{
			ternary_77509 = 0.0f;
		}
		hurt = ternary_77509;
		// float wid6 = VR_ATG_Wid(vr_atg_i);
		wid6 = qc::VR_ATG_Wid(G->vr_atg_i);
		// if(wid6 == WID_GRENADE_LAUNCHER || wid6 == WID_PROXIMITY_GUN || wid6 == WID_ROCKET_LAUNCHER)
		t3 = (wid6 == 8.0f) || (wid6 == 9.0f);
		if (t3 || (wid6 == 10.0f))
		{
			// VR_Test_Check(vr_atg_2h, sprintf("%s: held in both hands as V was pressed", vr_atg_model));
			QBUILTIN(qb::sprintf, QSTR(60170, "%s: held in both hands as V was pressed"), G->vr_atg_model);
			qc::VR_Test_Check(G->vr_atg_2h, QI(F(OFS_RETURN)));
		}
		// VR_Test_Check(w != world && hurt > 0 && VR_PropFire_Held(p, h) == w,
		t5 = hurt > 0.0f;
		t3 = ((w != G->world.ofs ()) && t5) && qc::VR_PropFire_Held(p, h) == w;
		// vr_atg_2h ? " (two-handed)" : "", hurt));
		if (G->vr_atg_2h != 0.0f)
		{
			ternary_77511 = QSTR(57527, " (two-handed)");
		}
		else
		{
			ternary_77511 = QSTR(53425, "");
		}
		QBUILTIN(qb::sprintf, QSTR(60171, "%s: V thrusts its bayonet in%s: hurt %g, stuck by its point,..."), G->vr_atg_model, ternary_77511, hurt);
		qc::VR_Test_Check(t3, QI(F(OFS_RETURN)));
		// vr_at_w = w;
		G->vr_at_w = Ent (w);
		// VR_AT_To(w != world ? 7 : 10);
		if (w != G->world.ofs ())
		{
			ternary_77512 = 7.0f;
		}
		else
		{
			ternary_77512 = 10.0f;
		}
		qc::VR_AT_To(ternary_77512);
		// };
		return;
	}
	// else if(vr_at_s == 7 && u > 0.2)
	t5 = u > 0.200000003f;
	if ((G->vr_at_s == 7.0f) && t5)
	{
		// vr_at_count = vr_pfire_shots;
		G->vr_at_count = G->vr_pfire_shots;
		// vr_at_health = vr_et_m != world ? vr_et_m.health : 0;
		if (G->vr_et_m != G->world)
		{
			ternary_77513 = E(G->vr_et_m)->health;
		}
		else
		{
			ternary_77513 = 0.0f;
		}
		G->vr_at_health = ternary_77513;
		// VRSetAttackFinished(h, 0);
		qc::VRSetAttackFinished(h, 0.0f);
		// VR_AT_Trigger(TRUE);
		qc::VR_AT_Trigger(G->TRUE_);
		// VR_AT_To(8);
		qc::VR_AT_To(8.0f);
		// };
		return;
	}
	// else if(vr_at_s == 8 && (vr_pfire_shots != vr_at_count || u > 0.5))
	t3 = G->vr_at_s == 8.0f;
	if (QI(t3))
	{
		t5 = (G->vr_pfire_shots != G->vr_at_count) || (u > 0.5f);
	}
	if (t3 && t5)
	{
		// VR_AT_Trigger(FALSE);
		qc::VR_AT_Trigger(G->cVR_OffHand);
		// VR_AT_To(9);
		qc::VR_AT_To(9.0f);
		// };
		return;
	}
	// else if(vr_at_s == 9 && u > 0.3)
	t5 = u > 0.300000012f;
	if ((G->vr_at_s == 9.0f) && t5)
	{
		// string sw = vr_at_w.model;
		sw = E(G->vr_at_w)->model.id ();
		// float shots = vr_pfire_shots - vr_at_count;
		shots = G->vr_pfire_shots - G->vr_at_count;
		// float hurt2 = vr_et_m != world ? vr_at_health - vr_et_m.health : 0;
		if (G->vr_et_m != G->world)
		{
			ternary_77517 = G->vr_at_health - E(G->vr_et_m)->health;
		}
		else
		{
			ternary_77517 = 0.0f;
		}
		hurt2 = ternary_77517;
		// float delayed = VR_ATG_Wid(vr_atg_i) == WID_GRENADE_LAUNCHER || VR_ATG_Wid(vr_atg_i) == WID_PROXIMITY_GUN;
		t3 = qc::VR_ATG_Wid(G->vr_atg_i) == 8.0f;
		if (!QI(t3))
		{
			t5 = qc::VR_ATG_Wid(G->vr_atg_i) == 9.0f;
		}
		delayed = t3 || t5;
		// VR_Test_Check(shots >= 1 && (hurt2 > 0 || delayed),
		t3 = shots >= 1.0f;
		if (QI(t3))
		{
			t5 = (hurt2 > 0.0f) || delayed;
		}
		t3 = t3 && t5;
		// delayed ? ", a delayed blast: not required" : ""));
		if (delayed != 0.0f)
		{
			ternary_77519 = QSTR(60173, ", a delayed blast: not required");
		}
		else
		{
			ternary_77519 = QSTR(53425, "");
		}
		QBUILTIN(qb::sprintf, QSTR(60172, "%s: fired where it is stuck (shots from the prop %g, the gru..."), sw, shots, hurt2, ternary_77519);
		qc::VR_Test_Check(t3, QI(F(OFS_RETURN)));
		// VR_AT_To(10);
		qc::VR_AT_To(10.0f);
		// };
		return;
	}
	// else if(vr_at_s == 10)
	if (G->vr_at_s == 10.0f)
	{
		// if(w != world)
		if (w != G->world.ofs ())
		{
			// VR_Embed_DropHands(w, "test");
			qc::VR_Embed_DropHands(w, QSTR(54850, "test"));
			// remove(w);
			QBUILTIN(qb::remove, w);
		}
		// if(vr_et_m != world)
		if (G->vr_et_m != G->world)
		{
			// remove(vr_et_m);
			QBUILTIN(qb::remove, G->vr_et_m);
			// vr_et_m = world;
			G->vr_et_m = G->world;
		}
		// VRSetHandEmpty(p, cVR_OffHand);
		qc::VRSetHandEmpty(p, G->cVR_OffHand);
		// VR_ATG_Give(vr_atg_i, FALSE);
		qc::VR_ATG_Give(G->vr_atg_i, G->cVR_OffHand);
		// float hs = QVR_HS_RIGHT_HIP_HOLSTER;
		hs = G->QVR_HS_RIGHT_HIP_HOLSTER_;
		// setHolsterWeapon(hs, WID_FIST);
		qc::setHolsterWeapon(hs, 0.0f);
		// setHolsterWeaponModel(hs, WeaponIdToModel(WID_FIST, 0));
		I(OFS_RETURN) = qc::WeaponIdToModel(0.0f, 0.0f);
		qc::setHolsterWeaponModel(hs, QI(F(OFS_RETURN)));
		// setHolsterWeaponFlags(hs, 0);
		qc::setHolsterWeaponFlags(hs, 0.0f);
		// VRSetEntHolsterWeaponInst(p, hs, world);
		qc::VRSetEntHolsterWeaponInst(p, hs, G->world.ofs ());
		// localcmd(sprintf("echo attachguns_mark holster %s\n", VR_Attach_HandModel(p, h)));
		I(OFS_RETURN) = qc::VR_Attach_HandModel(p, h);
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(60174, "echo attachguns_mark holster %s\n"), F(OFS_RETURN)));
		// VRLetGoAtHolster(p, h, hs, VR_ATG_Wid(vr_atg_i), 0, TRUE);
		F(OFS_RETURN) = qc::VR_ATG_Wid(G->vr_atg_i);
		qc::VRLetGoAtHolster(p, h, hs, F(OFS_RETURN), 0.0f, G->TRUE_);
		// VR_AT_To(11);
		qc::VR_AT_To(11.0f);
		// };
		return;
	}
	// else if(vr_at_s == 11 && u > 0.2)
	if ((G->vr_at_s == 11.0f) && (u > 0.200000003f))
	{
		// localcmd("vr_attach_report\n");
		QBUILTIN(qb::localcmd, QSTR(60175, "vr_attach_report\n"));
		// VR_AT_To(12);
		qc::VR_AT_To(12.0f);
		// };
		return;
	}
	// else if(vr_at_s == 12 && u > 0.1)
	if ((G->vr_at_s == 12.0f) && (u > 0.100000001f))
	{
		// float hs2 = QVR_HS_RIGHT_HIP_HOLSTER;
		hs2 = G->QVR_HS_RIGHT_HIP_HOLSTER_;
		// VR_FlatHolster_Drop(hs2);
		qc::VR_FlatHolster_Drop(hs2);
		// vr_at_w = VR_AT_Lying(vr_at_rec);
		G->vr_at_w = Ent (qc::VR_AT_Lying(G->vr_at_rec.ofs ()));
		// VR_Test_Check(vr_at_w != world, sprintf("%s: dropped from the holster, lying", vr_at_w != world ? vr_at_w.model : "the gun"));
		t3 = G->vr_at_w != G->world;
		if (G->vr_at_w != G->world)
		{
			ternary_77522 = E(G->vr_at_w)->model.id ();
		}
		else
		{
			ternary_77522 = QSTR(60177, "the gun");
		}
		QBUILTIN(qb::sprintf, QSTR(60176, "%s: dropped from the holster, lying"), ternary_77522);
		qc::VR_Test_Check(t3, QI(F(OFS_RETURN)));
		// if(vr_at_w != world)
		if (G->vr_at_w != G->world)
		{
			// localcmd(sprintf("echo attachguns_mark world %s\n", vr_at_w.model));
			QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(60178, "echo attachguns_mark world %s\n"), E(G->vr_at_w)->model.bits ()));
		}
		// VR_AT_To(13);
		qc::VR_AT_To(13.0f);
		// };
		return;
	}
	// else if(vr_at_s == 13 && u > 0.4)
	if ((G->vr_at_s == 13.0f) && (u > 0.400000006f))
	{
		// localcmd("vr_attach_report\n");
		QBUILTIN(qb::localcmd, QSTR(60175, "vr_attach_report\n"));
		// VR_AT_To(14);
		qc::VR_AT_To(14.0f);
		// };
		return;
	}
	// else if(vr_at_s == 14 && u > 0.1)
	if ((G->vr_at_s == 14.0f) && (u > 0.100000001f))
	{
		// if(vr_at_w != world)
		if (G->vr_at_w != G->world)
		{
			// remove(vr_at_w);
			QBUILTIN(qb::remove, G->vr_at_w);
		}
		// vr_atg_i = vr_atg_i + 1;
		G->vr_atg_i = G->vr_atg_i + 1.0f;
		// VR_AT_To(vr_atg_i < VR_ATG_COUNT ? 0 : 20);
		if (G->vr_atg_i < G->QVR_HS_RIGHT_UPPER_HOLSTER_)
		{
			ternary_77523 = 0.0f;
		}
		else
		{
			ternary_77523 = 20.0f;
		}
		qc::VR_AT_To(ternary_77523);
		// };
		return;
	}
	// else if(vr_at_s == 20)
	if (G->vr_at_s == 20.0f)
	{
		// makevectors('0 1 0' * p.v_viewangle_y);
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->v_viewangle.y);
		// entity oldSelf = self;
		oldSelf = G->self.ofs ();
		// for(float k = 0; k < 5; k++)
		k = 0.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(k < 5.0f)) break;
			// entity e = spawn();
			e = QBUILTINI(qb::spawn);
			// setorigin(e, oldSelf.origin + v_forward * 60 + v_right * (k - 2) * 40);
			v0 = E(oldSelf)->origin + (G->v_forward * 60.0f);
			QBUILTIN(qb::setorigin, e, v0 + ((G->v_right * (k - 2.0f)) * 40.0f));
			// vr_atg_pks[k] = e;
			qc::ArraySet_vr_atg_pks(k, e);
			// self = e;
			G->self = Ent (e);
			// if(k == 0) weapon_nailgun();
			if (k == 0.0f)
			{
				qc::weapon_nailgun();
			}
			// if(k == 1) weapon_grenadelauncher();
			if (k == 1.0f)
			{
				qc::weapon_grenadelauncher();
			}
			// if(k == 2) weapon_rocketlauncher();
			if (k == 2.0f)
			{
				qc::weapon_rocketlauncher();
			}
			// if(k == 3) weapon_lightning();
			if (k == 3.0f)
			{
				qc::weapon_lightning();
			}
			// if(k == 4) weapon_proximity_gun();
			if (k == 4.0f)
			{
				qc::weapon_proximity_gun();
			}
			// self = oldSelf;
			G->self = Ent (oldSelf);
			// }
			k = k + 1.0f;
		}
		// localcmd("echo attachguns_mark pickup progs/g_nail.mdl progs/g_rock.mdl progs/g_rock2.mdl progs/g_light.mdl progs/g_prox.mdl\n");
		QBUILTIN(qb::localcmd, QSTR(60180, "echo attachguns_mark pickup progs/g_nail.mdl progs/g_rock.md..."));
		// VR_AT_To(21);
		qc::VR_AT_To(21.0f);
		// };
		return;
	}
	// else if(vr_at_s == 21 && u > 0.5)
	if ((G->vr_at_s == 21.0f) && (u > 0.5f))
	{
		// localcmd("vr_attach_report\n");
		QBUILTIN(qb::localcmd, QSTR(60175, "vr_attach_report\n"));
		// VR_AT_To(22);
		qc::VR_AT_To(22.0f);
		// };
		return;
	}
	// else if(vr_at_s == 22 && u > 0.2)
	t5 = u > 0.200000003f;
	if ((G->vr_at_s == 22.0f) && t5)
	{
		// for(float k2 = 0; k2 < 5; k2++)
		k2 = 0.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(k2 < 5.0f)) break;
			// if(vr_atg_pks[k2] != world && vr_atg_pks[k2].model != "")
			qc::ArrayGet_vr_atg_pks(k2);
			t3 = I(OFS_RETURN) != G->world.ofs ();
			if (QI(t3))
			{
				t5 = E((qc::ArrayGet_vr_atg_pks(k2), I(OFS_RETURN)))->model.bits ();
				t5 = QCPP_SNE(QI(t5), QSTR(53425, ""));
			}
			if (t3 && t5)
			{
				// remove(vr_atg_pks[k2]);
				QBUILTIN(qb::remove, (qc::ArrayGet_vr_atg_pks(k2), F(OFS_RETURN)));
			}
			// vr_atg_pks[k2] = world;
			qc::ArraySet_vr_atg_pks(k2, G->world.ofs ());
			// }
			k2 = k2 + 1.0f;
		}
		// VR_AT_To(99);
		qc::VR_AT_To(99.0f);
		// };
		return;
	}
	// else if(vr_at_s == 99)
	if (G->vr_at_s == 99.0f)
	{
		// VR_AT_Finish();
		qc::VR_AT_Finish();
	}
	// };
}

// vr_attach_test.qc:1645
float VR_AER_Wid (float i)
{
	const FnFrame frame (fnum::VR_AER_Wid, 2);
	// if(i == 0) return WID_SHOTGUN;
	if (i == 0.0f)
	{
		return 4.0f;
	}
	// if(i == 1) return WID_SUPER_SHOTGUN;
	if (i == 1.0f)
	{
		return 5.0f;
	}
	// if(i == 2) return WID_NAILGUN;
	if (i == 2.0f)
	{
		return 6.0f;
	}
	// if(i >= 8) return VR_ATG_Wid(i - 7); // (the GL, prox and RL, held in both hands: bayofix, V drives them with both)
	if (i >= 8.0f)
	{
		return qc::VR_ATG_Wid(i - 7.0f);
	}
	// return VR_ATG_Wid(i + 1); // (the thunderbolt .. the revolver: test 96's; 4 the AD Plasma Gun)
	return qc::VR_ATG_Wid(i + 1.0f);
}

// vr_attach_test.qc:1654
float VR_AER_Heavy ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AER_Heavy, 2);
	float wid, t0;
	// float wid = VR_AER_Wid(vr_atg_i);
	wid = qc::VR_AER_Wid(G->vr_atg_i);
	// return wid == WID_GRENADE_LAUNCHER || wid == WID_PROXIMITY_GUN || wid == WID_ROCKET_LAUNCHER;
	t0 = (wid == 8.0f) || (wid == 9.0f);
	return t0 || (wid == 10.0f);
}

// vr_attach_test.qc:1661
void VR_AER_Fire (float u, int r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AER_Fire, 4);
	float want, t0;
	int p;
	// entity p = self;
	p = G->self.ofs ();
	// float want = u < VR_AER_FOR;
	want = u < G->VR_AER_FOR_;
	// if(want && VR_AER_Wid(vr_atg_i) == WID_REVOLVER)
	t0 = want != 0.0f;
	if (QI(t0))
	{
		t0 = qc::VR_AER_Wid(G->vr_atg_i) == 31.0f;
	}
	if (want && t0)
	{
		// want = (u - floor(u / VR_AER_PULSE) * VR_AER_PULSE) < VR_AER_ON;
		want = (u - (qbi::floor(u / G->VR_RAGDOLL_LETGO_SPARE_) * G->VR_RAGDOLL_LETGO_SPARE_)) < G->VR_COUNTER_PULSE_EVERY_;
	}
	// if(want != vr_aer_press)
	if (want != G->vr_aer_press)
	{
		// vr_aer_press = want;
		G->vr_aer_press = want;
		// VR_AT_Trigger(want);
		qc::VR_AT_Trigger(want);
	}
	// p.ammo_shells = p.ammo_nails = p.ammo_rockets = p.ammo_cells = 200;
	Ent (p).set (&qfields::ammo_cells, 200.0f);
	Ent (p).set (&qfields::ammo_rockets, 200.0f);
	Ent (p).set (&qfields::ammo_nails, 200.0f);
	Ent (p).set (&qfields::ammo_shells, 200.0f);
	// if(r != world)
	if (r != G->world.ofs ())
	{
		// r.wi_clip = VR_ClipSizeOf(VR_AER_Wid(vr_atg_i), r);
		F(OFS_RETURN) = qc::VR_ClipSizeOf(qc::VR_AER_Wid(G->vr_atg_i), r);
		Ent (r).set (&qfields::wi_clip, F(OFS_RETURN));
	}
	// };
}

// vr_attach_test.qc:1681
void VR_AER_PhaseStart ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AER_PhaseStart, 9);
	// vr_aer_n0 = vr_wfired_shots;
	G->vr_aer_n0 = G->vr_wfired_shots;
	// vr_aer_p0 = vr_wfired_propshots;
	G->vr_aer_p0 = G->vr_wfired_propshots;
	// vr_aer_s0 = vr_lg_starts;
	G->vr_aer_s0 = G->vr_lg_starts;
	// vr_aer_fc = 0;
	G->vr_aer_fc = 0.0f;
	// vr_aer_flast = -1;
	G->vr_aer_flast = -1.0f;
	// vr_aer_press = 0;
	G->vr_aer_press = 0.0f;
	// VRSetAttackFinished(cVR_MainHand, 0);
	F(OFS_PARM0) = G->TRUE_;
	F(OFS_PARM1) = 0.0f;
	QCPP_CALL(314635, 2, qct::VRSetAttackFinished);
	// };
}

// vr_attach_test.qc:1692
void VR_AER_FrameSeen (float xFrame)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AER_FrameSeen, 4);
	// if(vr_aer_flast >= 0 && xFrame != vr_aer_flast)
	if ((G->vr_aer_flast >= 0.0f) && (xFrame != G->vr_aer_flast))
	{
		// vr_aer_fc++;
		G->vr_aer_fc = G->vr_aer_fc + 1.0f;
	}
	// vr_aer_flast = xFrame;
	G->vr_aer_flast = xFrame;
	// };
}

// vr_attach_test.qc:1701
void VR_AER_Frame ()
{
	QCPP_ENTERF(4349, 4);
	float t8 = F(85564); // (read before written on a path: the VM's slot)
	float u, h, ternary, ternary_77506, ternary_77507, more, wid2, shots2, ternary_77511, shots, fromProp, starts, hurt, ternary_77516, wid, delayed, ternary_77519, ternary_77521, t0, t4, t7;
	int p, w, what, ternary_77505, ternary_77520;
	// entity p = self;
	p = G->self.ofs ();
	// float u = time - vr_at_t0;
	u = G->time - G->vr_at_t0;
	// float h = cVR_MainHand;
	h = G->TRUE_;
	// entity w = VR_EH_Blade();
	w = qc::VR_EH_Blade();
	// string what = VR_Attach_HandModel(p, h);
	what = qc::VR_Attach_HandModel(p, h);
	// if(vr_aer_settle)
	if (G->vr_aer_settle != 0.0f)
	{
		// what = WeaponIdToWeaponName(VR_AER_Wid(vr_atg_i)); // (89: the hand is empty once it lets go)
		what = qc::WeaponIdToWeaponName(qc::VR_AER_Wid(G->vr_atg_i));
	}
	// if(u > VR_ET_GIVEUP && vr_at_s != 99)
	if ((u > G->MOVETYPE_BOUNCE_) && (G->vr_at_s != 99.0f))
	{
		// VR_Test_Check(FALSE, sprintf("timed out: gun %g state %g", vr_atg_i, vr_at_s));
		QBUILTIN(qb::sprintf, QSTR(60165, "timed out: gun %g state %g"), G->vr_atg_i, G->vr_at_s);
		qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
		// VR_AT_To(99);
		qc::VR_AT_To(99.0f);
	}
	// VR_AT_HoldGrunt();
	qc::VR_AT_HoldGrunt();
	// if(vr_at_s == 0)
	if (G->vr_at_s == 0.0f)
	{
		// setorigin(p, vr_eh_home - '0 40 0');
		QBUILTIN(qb::setorigin, p, G->vr_eh_home - glm::vec3(0.0f, 40.0f, 0.0f));
		// p.velocity = '0 0 0';
		QSETV3(p, fld::velocity, 314680, glm::vec3(0.0f, 0.0f, 0.0f));
		// p.flags = p.flags | FL_GODMODE; // (the launchers' blasts at the grunt: VR_ATG_Frame's note)
		QSETF(p, fld::flags, 314684, (float)((int)E(p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
		// VRSetHandEmpty(p, cVR_OffHand);
		qc::VRSetHandEmpty(p, G->cVR_OffHand);
		// VRSetHandEmpty(p, h);
		qc::VRSetHandEmpty(p, h);
		// VR_EH_Give(VR_AER_Wid(vr_atg_i), 0);
		qc::VR_EH_Give(qc::VR_AER_Wid(G->vr_atg_i), 0.0f);
		// vr_at_rec = VRGetEntWeaponInst(p, h);
		G->vr_at_rec = Ent (qc::VRGetEntWeaponInst(p, h));
		// vr_at_rec.wi_adup = vr_atg_i == 4 ? ad_IT_UPGRADE_LG : 0;
		if (G->vr_atg_i == 4.0f)
		{
			ternary = G->QVR_VRBITS0_OFFHAND_RELOADING_;
		}
		else
		{
			ternary = 0.0f;
		}
		QSETF(G->vr_at_rec, fld::wi_adup, 314706, ternary);
		// p.weaponmodel = VR_Attach_HandModel(p, h);
		I(OFS_RETURN) = qc::VR_Attach_HandModel(p, h);
		QSETI(p, fld::weaponmodel, 314711, I(OFS_RETURN));
		// vr_at_rec.wi_attach = vr_at_kind;
		QSETF(G->vr_at_rec, fld::wi_attach, 314713, G->vr_at_kind);
		// W_SetCurrentAmmoFor(h);
		qc::W_SetCurrentAmmoFor(h);
		// if(VR_AER_Heavy() && cvar_hget(cvarh_scratch2))
		t0 = qc::VR_AER_Heavy();
		if (t0 != 0.0f)
		{
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_scratch2);
		}
		if (t0 && F(OFS_RETURN))
		{
			// VRGiveEntWeapon(p, cVR_OffHand, WID_AXE, 0, 0);
			qc::VRGiveEntWeapon(p, G->cVR_OffHand, 2.0f, 0.0f, 0.0f);
			// W_SetCurrentAmmoFor(cVR_OffHand);
			qc::W_SetCurrentAmmoFor(G->cVR_OffHand);
		}
		// VR_PE_Grunt(42);
		qc::VR_PE_Grunt(42.0f);
		// vr_et_m.health = VR_AT_HEALTH;
		QSETF(G->vr_et_m, fld::health, 314735, G->VR_EF_HEALTH_);
		// VR_AER_Fire(VR_AER_FOR, vr_at_rec);
		qc::VR_AER_Fire(G->VR_AER_FOR_, G->vr_at_rec.ofs ());
		// VR_AT_To(1);
		qc::VR_AT_To(1.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(vr_at_s == 1 && u > 0.4)
	if ((G->vr_at_s == 1.0f) && (u > 0.400000006f))
	{
		// VR_AER_PhaseStart();
		qc::VR_AER_PhaseStart();
		// VR_AT_To(2);
		qc::VR_AT_To(2.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(vr_at_s == 2)
	if (G->vr_at_s == 2.0f)
	{
		// VR_AER_Fire(u, vr_at_rec);
		qc::VR_AER_Fire(u, G->vr_at_rec.ofs ());
		// VR_AER_FrameSeen(VRGetWeaponFrame(h));
		qc::VR_AER_FrameSeen((E(G->self)->weaponframe * (h != G->cVR_OffHand)) + (E(G->self)->weaponframe2 * (h == G->cVR_OffHand)));
		// if(u >= VR_AER_FOR + 0.5)
		if (!(u >= 2.04999995f)) goto s315136;
		// vr_aer_shots = vr_wfired_shots - vr_aer_n0;
		G->vr_aer_shots = G->vr_wfired_shots - G->vr_aer_n0;
		// vr_aer_frames = vr_aer_fc;
		G->vr_aer_frames = G->vr_aer_fc;
		// vr_aer_starts = vr_lg_starts - vr_aer_s0;
		G->vr_aer_starts = G->vr_lg_starts - G->vr_aer_s0;
		// vr_aer_starts));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(60183, "embedrate: %s in the hand: %g shots, %g frame changes, %g st..."), what, G->vr_aer_shots, G->vr_aer_frames, G->vr_aer_starts));
		// if(vr_et_m != world)
		if (G->vr_et_m != G->world)
		{
			// remove(vr_et_m); // (a fresh grunt to stab: the shots' pain frames may have it bent off the thrust's line)
			QBUILTIN(qb::remove, G->vr_et_m);
		}
		// VR_PE_Grunt(42);
		qc::VR_PE_Grunt(42.0f);
		// vr_et_m.health = VR_AT_HEALTH;
		QSETF(G->vr_et_m, fld::health, 314783, G->VR_EF_HEALTH_);
		// VR_AT_To(6);
		qc::VR_AT_To(6.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(vr_at_s == 6 && u > 0.6)
	if ((G->vr_at_s == 6.0f) && (u > 0.600000024f))
	{
		// if(VR_AER_Heavy())
		t4 = qc::VR_AER_Heavy() != 0.0f;
		if (QI(t4))
		{
			// VR_Test_Check(VRGet2HAiming(p) == !cvar_hget(cvarh_scratch2), sprintf("%s: held in %s hands as V is pressed", what,
			t7 = !(!(float)((int)E(p)->vrbits0 & (int)G->FL_MONSTER_));
			t8 = !qbi::cvar_hget(G->cvarh_scratch2);
			t7 = t7 == t8;
			// cvar_hget(cvarh_scratch2) ? "one of its" : "both"));
			t8 = qbi::cvar_hget(G->cvarh_scratch2) != 0.0f;
			if (QI(t8))
			{
				ternary_77505 = QSTR(60185, "one of its");
			}
			else
			{
				ternary_77505 = QSTR(60186, "both");
			}
			QBUILTIN(qb::sprintf, QSTR(60184, "%s: held in %s hands as V is pressed"), what, ternary_77505);
			qc::VR_Test_Check(t7, QI(F(OFS_RETURN)));
		}
		// localcmd("vr_flat_punch v\n");
		QBUILTIN(qb::localcmd, QSTR(59889, "vr_flat_punch v\n"));
		// VR_AT_To(3);
		qc::VR_AT_To(3.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(vr_at_s == 3 && (w != world || u > 0.9))
	t7 = G->vr_at_s == 3.0f;
	if (QI(t7))
	{
		t8 = (w != G->world.ofs ()) || (u > 0.899999976f);
	}
	if (t7 && t8)
	{
		// VR_Test_Check(w != world && VR_PropFire_Held(p, h) == w, sprintf("%s: V sticks it, the hand drives it", what));
		t7 = w != G->world.ofs ();
		if (QI(t7))
		{
			t8 = qc::VR_PropFire_Held(p, h) == w;
		}
		t7 = t7 && t8;
		QBUILTIN(qb::sprintf, QSTR(60187, "%s: V sticks it, the hand drives it"), what);
		qc::VR_Test_Check(t7, QI(F(OFS_RETURN)));
		// vr_at_w = w;
		G->vr_at_w = Ent (w);
		// VR_AT_To(w != world ? (vr_aer_settle ? 20 : 4) : 10);
		if (w != G->world.ofs ())
		{
			if (G->vr_aer_settle != 0.0f)
			{
				ternary_77506 = 20.0f;
			}
			else
			{
				ternary_77506 = 4.0f;
			}
			ternary_77507 = ternary_77506;
		}
		else
		{
			ternary_77507 = 10.0f;
		}
		qc::VR_AT_To(ternary_77507);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(vr_at_s == 20 && u > 0.3)
	if ((G->vr_at_s == 20.0f) && (u > 0.300000012f))
	{
		// VR_AER_Fire(0, vr_at_w.weaponinst);
		qc::VR_AER_Fire(0.0f, QI(E(G->vr_at_w)->weaponinst.bits ()));
		// if(vr_at_w.frame != 0)
		if (E(G->vr_at_w)->frame != 0.0f)
		{
			// vr_aer_n0 = vr_wfired_shots;
			G->vr_aer_n0 = G->vr_wfired_shots;
			// vr_aer_s0 = vr_pfire_settles;
			G->vr_aer_s0 = G->vr_pfire_settles;
			// vr_aer_fc = 0;
			G->vr_aer_fc = 0.0f;
			// vr_aer_flast = vr_at_w.frame;
			G->vr_aer_flast = E(G->vr_at_w)->frame;
			// dprint(sprintf("embedsettle: %s let go of on its frame %g\n", what, vr_at_w.frame));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(60188, "embedsettle: %s let go of on its frame %g\n"), what, E(G->vr_at_w)->frame));
			// VR_Embed_DropHands(vr_at_w, "test");
			qc::VR_Embed_DropHands(G->vr_at_w.ofs (), QSTR(54850, "test"));
			// VR_AT_To(21);
			qc::VR_AT_To(21.0f);
			// else if(u > 1.8)
			goto s315136;
		}
		if (!(u > 1.79999995f)) goto s315136;
		// VR_Test_Check(FALSE, sprintf("%s: the stuck gun fired (its frame %g)", what, vr_at_w.frame));
		QBUILTIN(qb::sprintf, QSTR(60189, "%s: the stuck gun fired (its frame %g)"), what, E(G->vr_at_w)->frame);
		qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
		// VR_AT_To(10);
		qc::VR_AT_To(10.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(vr_at_s == 21)
	if (G->vr_at_s == 21.0f)
	{
		// VR_AER_Fire(0, vr_at_w.weaponinst);
		qc::VR_AER_Fire(0.0f, QI(E(G->vr_at_w)->weaponinst.bits ()));
		// VR_AER_FrameSeen(vr_at_w.frame);
		qc::VR_AER_FrameSeen(E(G->vr_at_w)->frame);
		// if(vr_at_w.frame == 0 || u > 1.2)
		if (!((E(G->vr_at_w)->frame == 0.0f) || (u > 1.20000005f))) goto s315136;
		// float more = vr_wfired_shots - vr_aer_n0;
		more = G->vr_wfired_shots - G->vr_aer_n0;
		// float wid2 = VR_AER_Wid(vr_atg_i);
		wid2 = qc::VR_AER_Wid(G->vr_atg_i);
		// float shots2 = wid2 == WID_SHOTGUN || wid2 == WID_SUPER_SHOTGUN;
		shots2 = (wid2 == 4.0f) || (wid2 == 5.0f);
		// vr_aer_fc, vr_pfire_settles - vr_aer_s0, more));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(60190, "embedsettle: %s at rest in %g s: %g frame changes, %g settle..."), what, u, G->vr_aer_fc, G->vr_pfire_settles - G->vr_aer_s0, more));
		// VR_Test_Check(vr_at_w.frame == 0, sprintf("%s let go of mid-animation: back at rest (frame %g, %g s)", what,
		t7 = E(G->vr_at_w)->frame == 0.0f;
		// vr_at_w.frame, u));
		QBUILTIN(qb::sprintf, QSTR(60191, "%s let go of mid-animation: back at rest (frame %g, %g s)"), what, E(G->vr_at_w)->frame, u);
		qc::VR_Test_Check(t7, QI(F(OFS_RETURN)));
		// VR_Test_Check(more == 0, sprintf("%s let go of, the trigger held: nothing more fires (%g)", what, more));
		t7 = more == 0.0f;
		QBUILTIN(qb::sprintf, QSTR(60192, "%s let go of, the trigger held: nothing more fires (%g)"), what, more);
		qc::VR_Test_Check(t7, QI(F(OFS_RETURN)));
		// VR_Test_Check(!shots2 || vr_aer_fc >= 4, sprintf("%s: its shot's frames run out on it (%g changes)", what, vr_aer_fc));
		t7 = (!shots2) || (G->vr_aer_fc >= 4.0f);
		QBUILTIN(qb::sprintf, QSTR(60193, "%s: its shot's frames run out on it (%g changes)"), what, G->vr_aer_fc);
		qc::VR_Test_Check(t7, QI(F(OFS_RETURN)));
		// VR_Test_Check(VR_PropFire_Held(p, h) == world, sprintf("%s: the hand let go of it", what));
		I(OFS_RETURN) = qc::VR_PropFire_Held(p, h);
		t7 = I(OFS_RETURN) == G->world.ofs ();
		QBUILTIN(qb::sprintf, QSTR(60194, "%s: the hand let go of it"), what);
		qc::VR_Test_Check(t7, QI(F(OFS_RETURN)));
		// VR_AT_To(10);
		qc::VR_AT_To(10.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(vr_at_s == 4 && u > 0.3)
	t8 = u > 0.300000012f;
	if ((G->vr_at_s == 4.0f) && t8)
	{
		// VR_AER_PhaseStart();
		qc::VR_AER_PhaseStart();
		// vr_at_health = vr_et_m != world ? vr_et_m.health : 0;
		if (G->vr_et_m != G->world)
		{
			ternary_77511 = E(G->vr_et_m)->health;
		}
		else
		{
			ternary_77511 = 0.0f;
		}
		G->vr_at_health = ternary_77511;
		// VR_AT_To(5);
		qc::VR_AT_To(5.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(vr_at_s == 5)
	if (G->vr_at_s == 5.0f)
	{
		// VR_AER_Fire(u, vr_at_w.weaponinst);
		qc::VR_AER_Fire(u, QI(E(G->vr_at_w)->weaponinst.bits ()));
		// VR_AER_FrameSeen(vr_at_w.frame);
		qc::VR_AER_FrameSeen(E(G->vr_at_w)->frame);
		// if(u >= VR_AER_FOR + 0.5)
		if (!(u >= 2.04999995f)) goto s315136;
		// float shots = vr_wfired_shots - vr_aer_n0;
		shots = G->vr_wfired_shots - G->vr_aer_n0;
		// float fromProp = vr_wfired_propshots - vr_aer_p0;
		fromProp = G->vr_wfired_propshots - G->vr_aer_p0;
		// float starts = vr_lg_starts - vr_aer_s0;
		starts = G->vr_lg_starts - G->vr_aer_s0;
		// float hurt = vr_et_m != world ? vr_at_health - vr_et_m.health : 0;
		if (G->vr_et_m != G->world)
		{
			ternary_77516 = G->vr_at_health - E(G->vr_et_m)->health;
		}
		else
		{
			ternary_77516 = 0.0f;
		}
		hurt = ternary_77516;
		// float wid = VR_AER_Wid(vr_atg_i);
		wid = qc::VR_AER_Wid(G->vr_atg_i);
		// float delayed = wid == WID_GRENADE_LAUNCHER || wid == WID_PROXIMITY_GUN;
		t8 = wid == 9.0f;
		delayed = (wid == 8.0f) || t8;
		// what, shots, fromProp, vr_aer_fc, starts, hurt));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(60195, "embedrate: %s stuck: %g shots (%g from the prop), %g frame c..."), what, shots, fromProp, G->vr_aer_fc, starts, hurt));
		// VR_Test_Check(vr_aer_shots >= 1 && fabs(shots - vr_aer_shots) <= vr_aer_shots * 0.05,
		t7 = G->vr_aer_shots >= 1.0f && qbi::fabs(shots - G->vr_aer_shots) <= (G->vr_aer_shots * 0.0500000007f);
		// sprintf("%s stuck: fires as fast as in the hand (%g shots, %g in the hand)", what, shots, vr_aer_shots));
		QBUILTIN(qb::sprintf, QSTR(60196, "%s stuck: fires as fast as in the hand (%g shots, %g in the ..."), what, shots, G->vr_aer_shots);
		qc::VR_Test_Check(t7, QI(F(OFS_RETURN)));
		// VR_Test_Check(shots >= 1 && fromProp == shots,
		t8 = fromProp == shots;
		t7 = (shots >= 1.0f) && t8;
		// sprintf("%s stuck: every shot's flash and effects on the prop (%g of %g)", what, fromProp, shots));
		QBUILTIN(qb::sprintf, QSTR(60197, "%s stuck: every shot's flash and effects on the prop (%g of ..."), what, fromProp, shots);
		qc::VR_Test_Check(t7, QI(F(OFS_RETURN)));
		// VR_Test_Check(vr_aer_frames == 0 ? TRUE : fabs(vr_aer_fc - vr_aer_frames) <= max(1, vr_aer_frames * 0.1),
		if (G->vr_aer_frames == 0.0f)
		{
			ternary_77519 = G->TRUE_;
		}
		else
		{
			F(OFS_RETURN) = qbi::fabs(G->vr_aer_fc - G->vr_aer_frames);
			F(OFS_PARM0) = 1.0f;
			F(OFS_PARM1) = G->vr_aer_frames * 0.100000001f;
			t7 = F(OFS_RETURN);
			QCPP_BUILTIN(315049, 2, 58); // max
			ternary_77519 = t7 <= F(OFS_RETURN);
			// sprintf("%s stuck: its frames go on as in the hand (%g changes, %g in the hand)", what, vr_aer_fc, vr_aer_frames));
		}
		QBUILTIN(qb::sprintf, QSTR(60198, "%s stuck: its frames go on as in the hand (%g changes, %g in..."), what, G->vr_aer_fc, G->vr_aer_frames);
		qc::VR_Test_Check(ternary_77519, QI(F(OFS_RETURN)));
		// VR_Test_Check(starts == vr_aer_starts && (wid != WID_LIGHTNING || vr_atg_i == 4 || starts == 1),
		t7 = starts == G->vr_aer_starts;
		if (QI(t7))
		{
			t8 = (wid != 11.0f) || (G->vr_atg_i == 4.0f);
			t8 = t8 || (starts == 1.0f);
		}
		t7 = t7 && t8;
		// sprintf("%s stuck: its start sound as in the hand (%g, %g in the hand)", what, starts, vr_aer_starts));
		QBUILTIN(qb::sprintf, QSTR(60199, "%s stuck: its start sound as in the hand (%g, %g in the hand..."), what, starts, G->vr_aer_starts);
		qc::VR_Test_Check(t7, QI(F(OFS_RETURN)));
		// VR_Test_Check(hurt > 0 || delayed, sprintf("%s stuck: the grunt hurt (%g%s)", what, hurt, delayed ? ", a delayed blast: not required" : ""));
		t7 = (hurt > 0.0f) || delayed;
		if (delayed != 0.0f)
		{
			ternary_77520 = QSTR(60173, ", a delayed blast: not required");
		}
		else
		{
			ternary_77520 = QSTR(53425, "");
		}
		QBUILTIN(qb::sprintf, QSTR(60200, "%s stuck: the grunt hurt (%g%s)"), what, hurt, ternary_77520);
		qc::VR_Test_Check(t7, QI(F(OFS_RETURN)));
		// VR_AT_To(10);
		qc::VR_AT_To(10.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(vr_at_s == 10)
	if (G->vr_at_s == 10.0f)
	{
		// if(w != world)
		if (w != G->world.ofs ())
		{
			// VR_Embed_DropHands(w, "test");
			qc::VR_Embed_DropHands(w, QSTR(54850, "test"));
			// remove(w);
			QBUILTIN(qb::remove, w);
			// else if(vr_aer_settle && vr_at_w != world && vr_at_w.model != string_null)
		}
		else
		{
			t7 = G->vr_aer_settle && (G->vr_at_w != G->world);
			if (QI(t7))
			{
				t8 = QCPP_SNE(E(G->vr_at_w)->model, G->string_null);
			}
			if (t7 && t8)
			{
				// remove(vr_at_w); // (89: let go of, still stuck)
				QBUILTIN(qb::remove, G->vr_at_w);
			}
			// vr_at_w = world;
		}
		G->vr_at_w = G->world;
		// if(vr_et_m != world)
		if (G->vr_et_m != G->world)
		{
			// remove(vr_et_m);
			QBUILTIN(qb::remove, G->vr_et_m);
			// vr_et_m = world;
			G->vr_et_m = G->world;
		}
		// VRSetHandEmpty(p, cVR_OffHand);
		qc::VRSetHandEmpty(p, G->cVR_OffHand);
		// vr_atg_i = vr_atg_i + 1;
		G->vr_atg_i = G->vr_atg_i + 1.0f;
		// VR_AT_To((vr_atg_i < VR_AER_COUNT && vr_atg_i < vr_aer_to) ? 0 : 99);
		if ((G->vr_atg_i < G->IID_WETSUIT_) && (G->vr_atg_i < G->vr_aer_to))
		{
			ternary_77521 = 0.0f;
		}
		else
		{
			ternary_77521 = 99.0f;
		}
		qc::VR_AT_To(ternary_77521);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(vr_at_s == 99)
	if (G->vr_at_s == 99.0f)
	{
		// VR_AT_Finish();
		qc::VR_AT_Finish();
	}
	// };
s315136:
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArraySet_vr_atg_pks ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_vr_atg_pks (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void ArrayGet_vr_atg_pks ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_vr_atg_pks (F(OFS_PARM0));
}
void VR_AT_To ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT_To (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AT_Bayonet ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_AT_Bayonet (F(OFS_PARM0));
}
void VR_AT_Name ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_AT_Name ();
}
void VR_AT_Attachment ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT_Attachment (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AT_OffHolds ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT_OffHolds (I(OFS_PARM0));
}
void VR_AT_OffEmpty ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT_OffEmpty (I(OFS_PARM0));
}
void VR_AT_SnapGap ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT_SnapGap (I(OFS_PARM0));
}
void VR_AT_Give ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT_Give (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_AT_Finish ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT_Finish ();
	QCPP_DONEG();
}
void VR_AT_Snap ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT_Snap ();
}
void VR_AT_TipCheck ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT_TipCheck (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AT_Lying ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_AT_Lying (I(OFS_PARM0));
}
void VR_AT_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT_Begin (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AT_ShotCheck ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT_ShotCheck (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AT_HudCheck ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT_HudCheck (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AT_HeldProbe ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT_HeldProbe ();
	QCPP_DONEG();
}
void VR_AT_Trigger ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT_Trigger (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AT_HoldGrunt ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT_HoldGrunt ();
	QCPP_DONEG();
}
void VR_AT_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT_Frame ();
	QCPP_DONEG();
}
void VR_AT_FlatFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT_FlatFrame ();
	QCPP_DONEG();
}
void VR_AT_MountGap ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT_MountGap (I(OFS_PARM0));
}
void VR_AT_PressJ ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT_PressJ (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AT_ArrivalCheck ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT_ArrivalCheck (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AT_AnimFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT_AnimFrame ();
	QCPP_DONEG();
}
void VR_AT_PersistSet ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT_PersistSet ();
	QCPP_DONEG();
}
void VR_AT_PersistCheck ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT_PersistCheck ();
	QCPP_DONEG();
}
void VR_AREC_Uid ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AREC_Uid (F(OFS_PARM0));
}
void VR_AREC_Dg ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AREC_Dg (F(OFS_PARM0));
}
void VR_AREC_Note ()
{
	float *const qg = qcvm->globals;
	qc::VR_AREC_Note (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_AREC_DaggerGun ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_AREC_DaggerGun (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void VR_AREC_Set ()
{
	float *const qg = qcvm->globals;
	qc::VR_AREC_Set ();
	QCPP_DONEG();
}
void VR_AREC_CheckGun ()
{
	float *const qg = qcvm->globals;
	qc::VR_AREC_CheckGun (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void VR_AREC_Check ()
{
	float *const qg = qcvm->globals;
	qc::VR_AREC_Check ();
	QCPP_DONEG();
}
void VR_AT_HolsterOne ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT_HolsterOne (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_AT_HolsterSet ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT_HolsterSet ();
	QCPP_DONEG();
}
void VR_AT_EntNum ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT_EntNum (I(OFS_PARM0));
}
void VR_AttachMPTest_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AttachMPTest_Frame ();
	QCPP_DONEG();
}
void VR_ATG_Wid ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_ATG_Wid (F(OFS_PARM0));
}
void VR_ATG_Give ()
{
	float *const qg = qcvm->globals;
	qc::VR_ATG_Give (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_ATG_Report ()
{
	float *const qg = qcvm->globals;
	qc::VR_ATG_Report (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_ATG_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_ATG_Frame ();
	QCPP_DONEG();
}
void VR_AER_Wid ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AER_Wid (F(OFS_PARM0));
}
void VR_AER_Heavy ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AER_Heavy ();
}
void VR_AER_Fire ()
{
	float *const qg = qcvm->globals;
	qc::VR_AER_Fire (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_AER_PhaseStart ()
{
	float *const qg = qcvm->globals;
	qc::VR_AER_PhaseStart ();
	QCPP_DONEG();
}
void VR_AER_FrameSeen ()
{
	float *const qg = qcvm->globals;
	qc::VR_AER_FrameSeen (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AER_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AER_Frame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
