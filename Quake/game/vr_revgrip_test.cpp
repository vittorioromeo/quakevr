// vr_revgrip_test.cpp -- the game code of QuakeC's vr_revgrip_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_embed.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_revgrip_test.h"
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
} // namespace fld
namespace qb
{
constexpr int remove = 14;
constexpr int atan2 = 64;
constexpr int weapondrawnpose = 95;
constexpr int makevectors = 2;
constexpr int localcmd = 39;
constexpr int sprintf = 65;
constexpr int bprint = 21;
constexpr int cvar_set = 49;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_RG_Dagger = 4350;
constexpr int VR_RG_Line = 4351;
constexpr int VR_RG_DaggerAt = 4352;
constexpr int VR_RG_TurnBetween = 4353;
constexpr int VR_RG_Reversed = 4355;
constexpr int VR_RG_Scene = 4356;
constexpr int VR_RG_Begin = 4357;
constexpr int VR_RG_Catch = 4358;
constexpr int VR_RG_Frame = 4359;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_revgrip_test.qc:25
float VR_RG_Dagger ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RG_Dagger, 2);
	// float() VR_RG_Dagger = { return VR_ADMelee_Flags(VR_SWORDKIND_DAGGER); };
	F(OFS_PARM0) = G->IID_EMPATHY_SHIELDS_;
	QCPP_CALL(315138, 1, qct::VR_ADMelee_Flags);
	return F(OFS_RETURN);
}

// vr_revgrip_test.qc:28
glm::vec3 VR_RG_Line ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RG_Line, 2);
	int b;
	// entity b = VR_Blow(cVR_MainHand);
	b = qc::VR_Blow(G->TRUE_);
	// return normalize(b.mh_far - b.mh_grip);
	return qbi::normalize(E(b)->mh_far - E(b)->mh_grip);
}

// vr_revgrip_test.qc:35
int VR_RG_DaggerAt (glm::vec3 xAt, glm::vec3 xLine, glm::vec3 xVel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RG_DaggerAt, 1);
	float deg, t0, t1;
	int t, w;
	glm::vec3 m0, k, ternary, fw, up;
	// entity t = CreateThrownWeapon(self, WID_SWORD, VR_RG_Dagger(), WeaponInst_New(0), xAt, '0 0 0', '0 0 0', '0 0 0', FALSE, FALSE, 0);
	F(OFS_RETURN) = qc::VR_RG_Dagger();
	t0 = F(OFS_RETURN);
	I(OFS_RETURN) = qc::WeaponInst_New(0.0f);
	F(54559) = G->cVR_OffHand;
	F(54562) = G->cVR_OffHand;
	F(54605) = 0.0f;
	t = QCALLI(qc::CreateThrownWeapon, G->self, 13.0f, t0, F(OFS_RETURN), xAt, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// if(t == world)
	if (t == G->world.ofs ())
	{
		// return world;
		return G->world.ofs ();
	}
	// vector m0 = normalize(weaponmuzzle(t) - t.origin);
	QSETV(OFS_RETURN, qc::weaponmuzzle(t));
	m0 = qbi::normalize(QV(OFS_RETURN) - E(t)->origin);
	// remove(t);
	QBUILTIN(qb::remove, t);
	// vector k = VR_Cross(m0, xLine);
	k = qc::VR_Cross(m0, xLine);
	// float deg = atan2(vlen(k), m0 * xLine) * (180 / 3.14159265);
	F(OFS_RETURN) = qbi::vlen(k);
	deg = QBUILTINF(qb::atan2, F(OFS_RETURN), qdot(m0, xLine)) * 57.2957764f;
	// k = vlen(k) < 0.001 ? '0 0 1' : normalize(k);
	t0 = qbi::vlen(k) < 0.00100000005f;
	if (QI(t0))
	{
		ternary = glm::vec3(0.0f, 0.0f, 1.0f);
	}
	else
	{
		ternary = qbi::normalize(k);
	}
	k = ternary;
	// vector fw = VR_AxeStick_Turn('1 0 0', k, deg);
	fw = qc::VR_AxeStick_Turn(glm::vec3(1.0f, 0.0f, 0.0f), k, deg);
	// vector up = VR_AxeStick_Turn('0 0 1', k, deg);
	up = qc::VR_AxeStick_Turn(glm::vec3(0.0f, 0.0f, 1.0f), k, deg);
	// entity w = CreateThrownWeapon(self, WID_SWORD, VR_RG_Dagger(), WeaponInst_New(0), xAt, VR_AxeStick_Angles(fw, up), xVel, '0 0 0',
	F(OFS_RETURN) = qc::VR_RG_Dagger();
	t0 = F(OFS_RETURN);
	I(OFS_RETURN) = qc::WeaponInst_New(0.0f);
	t1 = F(OFS_RETURN);
	QSETV(OFS_RETURN, qc::VR_AxeStick_Angles(fw, up));
	// FALSE, FALSE, 0);
	F(54559) = G->cVR_OffHand;
	F(54562) = G->cVR_OffHand;
	F(54605) = 0.0f;
	w = QCALLI(qc::CreateThrownWeapon, G->self, 13.0f, t0, t1, xAt, QV(OFS_RETURN), xVel, glm::vec3(0.0f, 0.0f, 0.0f));
	// w.vr_wpn_from = self;
	Ent (w).set (&qfields::vr_wpn_from, G->self);
	// return w;
	return w;
}

// vr_revgrip_test.qc:56
float VR_RG_TurnBetween (glm::vec3 f0, glm::vec3 u0, glm::vec3 f1, glm::vec3 u1)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RG_TurnBetween, 3);
	float tr, c, t0;
	glm::vec3 l0, l1;
	// vector l0 = VR_Cross(u0, f0);
	l0 = qc::VR_Cross(u0, f0);
	// vector l1 = VR_Cross(u1, f1);
	l1 = qc::VR_Cross(u1, f1);
	// float tr = f0 * f1 + u0 * u1 + l0 * l1;
	t0 = qdot(f0, f1) + qdot(u0, u1);
	tr = t0 + qdot(l0, l1);
	// float c = max(-1, min(1, (tr - 1) * 0.5));
	c = qbi::max_(-1.0f, qbi::min_(1.0f, (tr - 1.0f) * 0.5f));
	// return atan2(sqrt(max(0, 1 - c * c)), c) * (180 / 3.14159265);
	t0 = QBUILTINF(qb::atan2, qbi::sqrt(qbi::max_(0.0f, 1.0f - (c * c))), c) * 57.2957764f;
	return t0;
}

// vr_revgrip_test.qc:65
float VR_RG_Flip ()
{
	QCPP_ENTERF(4354, 4);
	glm::vec3 v;
	// vector v = weapondrawnpose(self, cVR_MainHand, 46);
	v = QBUILTINV(qb::weapondrawnpose, G->self, G->TRUE_, 46.0f);
	// return v_x;
	QSETV(OFS_RETURN, v); QCPP_LEAVE(); return F(OFS_RETURN);
}

// vr_revgrip_test.qc:69
float VR_RG_Reversed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RG_Reversed, 8);
	const Ent self = game::self ();
	float t0;
	// float() VR_RG_Reversed = { return (VRGetEntWeaponFlags(self, cVR_MainHand) & QVR_WPNFLAG_REVGRIP) != 0; };
	t0 = self->weaponflags;
	return (float)((int)(t0 + (self->weaponflags2 * 0.0f)) & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f;
}

// vr_revgrip_test.qc:74
void VR_RG_Scene ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RG_Scene, 5);
	const Ent self = game::self ();
	float t13 = F(85578); // (read before written on a path: the VM's slot)
	float t, h, t0;
	int p;
	glm::vec3 eye, v6;
	// entity p = self;
	p = G->self.ofs ();
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// float h = cVR_MainHand;
	h = G->TRUE_;
	// makevectors(p.v_viewangle);
	QBUILTIN(qb::makevectors, E(p)->v_viewangle);
	// vector eye = VRGetHeadPos(p);
	eye = qc::VRGetHeadPos(p);
	// if(vr_et_s == 0)
	if (G->vr_et_s == 0.0f)
	{
		// localcmd("+grabmain\n");
		QBUILTIN(qb::localcmd, QSTR(59145, "+grabmain\n"));
		// localcmd(sprintf("vr_mock_hand_to main %v\n", eye + v_forward * 20 + v_right * 3 + v_up * 2));
		v6 = (eye + (G->v_forward * 20.0f)) + (G->v_right * 3.0f);
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(58884, "vr_mock_hand_to main %v\n"), v6 + (G->v_up * 2.0f)));
		// localcmd(sprintf("vr_mock_hand_aim main %v\n", eye + v_forward * 400 + v_right * 200 + v_up * 60));
		v6 = (eye + (G->v_forward * 400.0f)) + (G->v_right * 200.0f);
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(59146, "vr_mock_hand_aim main %v\n"), v6 + (G->v_up * 60.0f)));
		// VR_ET_To(1);
		qc::VR_ET_To(1.0f);
		// };
		return;
	}
	// else if(vr_et_s == 1 && VR_HandGrabUtil_IsHandGrabbing(p, h) && t > 0.3)
	t0 = G->vr_et_s == 1.0f;
	if (QI(t0))
	{
		t13 = ((!(!(float)((int)E(p)->vrbits0 & (int)G->FL_CLIENT_))) * (h != G->cVR_OffHand)) + ((!(!(float)((int)E(p)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (h == G->cVR_OffHand));
	}
	if ((t0 && t13) && (t > 0.300000012f))
	{
		// VR_EH_Give(WID_SWORD, VR_ADMelee_Flags(VR_SWORDKIND_DAGGER));
		F(OFS_RETURN) = qc::VR_ADMelee_Flags(G->IID_EMPATHY_SHIELDS_);
		qc::VR_EH_Give(13.0f, F(OFS_RETURN));
		// VR_ET_To(2);
		qc::VR_ET_To(2.0f);
		// };
		return;
	}
	// else if(vr_et_s == 2 && t > 0.5)
	if ((G->vr_et_s == 2.0f) && (t > 0.5f))
	{
		// bprint(sprintf("revgripshot: the tip %.2f units from the hand\n", vlen(VR_Blow(h).mh_far - VRGetHandPos(h))));
		v6 = E(qc::VR_Blow(h))->mh_far;
		F(OFS_RETURN) = qbi::vlen(v6 - ((self->handpos * float(h != G->cVR_OffHand)) + (self->offhandpos * float(h == G->cVR_OffHand))));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(60201, "revgripshot: the tip %.2f units from the hand\n"), F(OFS_RETURN)));
		// localcmd("screenshot\n");
		QBUILTIN(qb::localcmd, QSTR(58264, "screenshot\n"));
		// VR_ET_To(3);
		qc::VR_ET_To(3.0f);
		// };
		return;
	}
	// else if(vr_et_s == 3 && t > 0.2)
	if ((G->vr_et_s == 3.0f) && (t > 0.200000003f))
	{
		// VRSetEntWeaponFlags(p, h, VR_ADMelee_Flags(VR_SWORDKIND_DAGGER) | QVR_WPNFLAG_REVGRIP);
		F(OFS_RETURN) = qc::VR_ADMelee_Flags(G->IID_EMPATHY_SHIELDS_);
		qc::VRSetEntWeaponFlags(p, h, (float)((int)F(OFS_RETURN) | (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_));
		// VR_ET_To(4);
		qc::VR_ET_To(4.0f);
		// };
		return;
	}
	// else if(vr_et_s == 4 && t > 0.5)
	if ((G->vr_et_s == 4.0f) && (t > 0.5f))
	{
		// localcmd("screenshot\n");
		QBUILTIN(qb::localcmd, QSTR(58264, "screenshot\n"));
		// VR_ET_To(5);
		qc::VR_ET_To(5.0f);
		// };
		return;
	}
	// else if(vr_et_s == 5 && t > 0.2)
	if ((G->vr_et_s == 5.0f) && (t > 0.200000003f))
	{
		// bprint(sprintf("revgripshot: the tip %.2f units from the hand\n", vlen(VR_Blow(h).mh_far - VRGetHandPos(h))));
		v6 = E(qc::VR_Blow(h))->mh_far;
		F(OFS_RETURN) = qbi::vlen(v6 - ((self->handpos * float(h != G->cVR_OffHand)) + (self->offhandpos * float(h == G->cVR_OffHand))));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(60201, "revgripshot: the tip %.2f units from the hand\n"), F(OFS_RETURN)));
		// bprint("revgripshot: ready\n");
		QBUILTIN(qb::bprint, QSTR(60202, "revgripshot: ready\n"));
		// vr_et_on = 0;
		G->vr_et_on = 0.0f;
	}
	// };
}

// vr_revgrip_test.qc:118
void VR_RG_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RG_Begin, 3);
	// VR_Test_BeginFlags("revgrip", VR_TEST_LOUD);
	I(OFS_PARM0) = QSTR(60203, "revgrip");
	F(OFS_PARM1) = G->TRUE_;
	QCPP_CALL(315419, 2, qct::VR_Test_BeginFlags);
	// cvar_set("vr_knockdown", "0");
	I(OFS_PARM0) = QSTR(52552, "vr_knockdown");
	I(OFS_PARM1) = QSTR(53525, "0");
	QCPP_BUILTIN(315422, 2, 49); // cvar_set
	// cvar_set("vr_hit_stagger", "0");
	I(OFS_PARM0) = QSTR(52436, "vr_hit_stagger");
	I(OFS_PARM1) = QSTR(53525, "0");
	QCPP_BUILTIN(315425, 2, 49); // cvar_set
	// cvar_set("vr_embed_probe", "");
	I(OFS_PARM0) = QSTR(59351, "vr_embed_probe");
	I(OFS_PARM1) = QSTR(53425, "");
	QCPP_BUILTIN(315428, 2, 49); // cvar_set
	// vr_eh_home = VR_Player().origin;
	I(OFS_PARM0) = G->world.ofs ();
	I(OFS_PARM1) = fld::classname;
	I(OFS_PARM2) = QSTR(53483, "player");
	QCPP_BUILTIN(315432, 3, 17); // find
	G->vr_eh_home = E(I(OFS_RETURN))->origin;
	// localcmd("vr_mock_hand_to_absolute 1\n");
	I(OFS_PARM0) = QSTR(59510, "vr_mock_hand_to_absolute 1\n");
	QCPP_BUILTIN(315435, 1, 39); // localcmd
	// vr_et_on = 42;
	G->vr_et_on = 42.0f;
	// vr_et_case = 0;
	G->vr_et_case = 0.0f;
	// VR_ET_To(0);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(315439, 1, qct::VR_ET_To);
	// };
}

// vr_revgrip_test.qc:132
void VR_RG_Catch (float xDown, float xForce, float t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RG_Catch, 4);
	float t7 = F(77533); // (read before written on a path: the VM's slot)
	float t13 = F(77548); // (read before written on a path: the VM's slot)
	float t14 = F(77549); // (read before written on a path: the VM's slot)
	float h, want, want2, flip, turn, along, t0, t1, t2, t10;
	int p, d, how, ternary_77509, ternary_77510, ternary_77512;
	glm::vec3 ternary, f1, u1, v4, v6;
	// entity p = self;
	p = G->self.ofs ();
	// float h = cVR_MainHand;
	h = G->TRUE_;
	// if(vr_et_s == 0)
	if (G->vr_et_s == 0.0f)
	{
		// localcmd("-grabmain\n");
		QBUILTIN(qb::localcmd, QSTR(59186, "-grabmain\n"));
		// VRSetHandEmpty(p, h);
		qc::VRSetHandEmpty(p, h);
		// W_SetCurrentAmmoFor(h);
		qc::W_SetCurrentAmmoFor(h);
		// VR_ET_To(1);
		qc::VR_ET_To(1.0f);
		// };
		return;
	}
	// else if(vr_et_s == 1 && t > 0.2 && !VR_HandGrabUtil_IsHandGrabbing(p, h))
	t1 = t > 0.200000003f;
	t0 = (G->vr_et_s == 1.0f) && t1;
	if (QI(t0))
	{
		t7 = E(p)->vrbits0;
		t13 = ((!(!(float)((int)E(p)->vrbits0 & (int)G->FL_CLIENT_))) * (h != G->cVR_OffHand)) + ((!(!(float)((int)t7 & (int)G->VR_ATT_DAGGER_))) * (h == G->cVR_OffHand));
		t1 = !t13;
	}
	if (t0 && t1)
	{
		// localcmd("+grabmain\n");
		QBUILTIN(qb::localcmd, QSTR(59145, "+grabmain\n"));
		// VR_ET_To(2);
		qc::VR_ET_To(2.0f);
		// };
		return;
	}
	// else if(vr_et_s == 2 && VR_HandGrabUtil_IsHandGrabbing(p, h) && xForce)
	t0 = G->vr_et_s == 2.0f;
	if (QI(t0))
	{
		t7 = E(p)->vrbits0;
		t13 = ((!(!(float)((int)E(p)->vrbits0 & (int)G->FL_CLIENT_))) * (h != G->cVR_OffHand)) + ((!(!(float)((int)t7 & (int)G->VR_ATT_DAGGER_))) * (h == G->cVR_OffHand));
	}
	if ((t0 && t13) && xForce)
	{
		// entity d = VR_RG_DaggerAt(VRGetHandPos(h), vr_rg_blade * -1, '0 0 0');
		v4 = (E(G->self)->handpos * float(h != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(h == G->cVR_OffHand));
		d = qc::VR_RG_DaggerAt(v4, G->vr_rg_blade * -1.0f, glm::vec3(0.0f, 0.0f, 0.0f));
		// forcegrabCatching = TRUE;
		G->forcegrabCatching = G->TRUE_;
		// wpnthrow_handtouch_impl(h, d, p, VRGetEntWeaponPtr(p, h), VRGetEntWeaponFlagsPtr(p, h));
		I(OFS_RETURN) = qc::VRGetEntWeaponPtr(p, h);
		t1 = F(OFS_RETURN);
		I(OFS_RETURN) = qc::VRGetEntWeaponFlagsPtr(p, h);
		qc::wpnthrow_handtouch_impl(h, d, p, QI(t1), QI(F(OFS_RETURN)));
		// forcegrabCatching = FALSE;
		G->forcegrabCatching = G->cVR_OffHand;
		// self = p;
		G->self = Ent (p);
		// VR_ET_To(3);
		qc::VR_ET_To(3.0f);
		// };
		return;
	}
	// else if(vr_et_s == 2 && VR_HandGrabUtil_IsHandGrabbing(p, h))
	t1 = G->vr_et_s == 2.0f;
	if (QI(t1))
	{
		t7 = (!(!(float)((int)E(p)->vrbits0 & (int)G->FL_CLIENT_))) * (h != G->cVR_OffHand);
		t14 = t7 + ((!(!(float)((int)E(p)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (h == G->cVR_OffHand));
	}
	if (t1 && t14)
	{
		// vr_et_w = VR_RG_DaggerAt(VRGetHandPos(h) + '0 0 5', xDown ? vr_rg_blade * -1 : vr_rg_blade, '0 0 -120');
		v6 = ((E(G->self)->handpos * float(h != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(h == G->cVR_OffHand))) + glm::vec3(0.0f, 0.0f, 5.0f);
		if (xDown != 0.0f)
		{
			ternary = G->vr_rg_blade * -1.0f;
		}
		else
		{
			ternary = G->vr_rg_blade;
		}
		G->vr_et_w = Ent (qc::VR_RG_DaggerAt(v6, ternary, glm::vec3(0.0f, 0.0f, -120.0f)));
		// VR_ET_To(3);
		qc::VR_ET_To(3.0f);
		// };
		return;
	}
	// else if(vr_et_s == 3 && (VRGetEntWeapon(p, h) == WID_SWORD || t > 1))
	t2 = G->vr_et_s == 3.0f;
	if (QI(t2))
	{
		t7 = ((E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand))) == 13.0f;
		t7 = t7 || (t > 1.0f);
	}
	if (t2 && t7)
	{
		// string how = xForce ? "a force grab's catch of a dagger lying blade down" :
		if (xForce != 0.0f)
		{
			ternary_77509 = QSTR(60204, "a force grab's catch of a dagger lying blade down");
			// (xDown ? "a dagger caught blade down" : "a dagger caught blade up");
		}
		else
		{
			if (xDown != 0.0f)
			{
				ternary_77510 = QSTR(60205, "a dagger caught blade down");
			}
			else
			{
				ternary_77510 = QSTR(60206, "a dagger caught blade up");
			}
			ternary_77509 = ternary_77510;
		}
		how = ternary_77509;
		// VR_Test_Check(VRGetEntWeapon(p, h) == WID_SWORD, sprintf("%s: in the hand (holds %g)", how, VRGetEntWeapon(p, h)));
		t10 = ((E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand))) == 13.0f;
		QBUILTIN(qb::sprintf, QSTR(60207, "%s: in the hand (holds %g)"), how, (E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand)));
		qc::VR_Test_Check(t10, QI(F(OFS_RETURN)));
		// float want = xDown && !xForce;
		want = xDown && (!xForce);
		// VR_Test_Check(VR_RG_Reversed() == want, sprintf("%s: held %s", how, want ? "reversed" : "upright"));
		t10 = qc::VR_RG_Reversed() == want;
		if (want != 0.0f)
		{
			ternary_77512 = QSTR(54835, "reversed");
		}
		else
		{
			ternary_77512 = QSTR(54836, "upright");
		}
		QBUILTIN(qb::sprintf, QSTR(60208, "%s: held %s"), how, ternary_77512);
		qc::VR_Test_Check(t10, QI(F(OFS_RETURN)));
		// VR_ET_To(4);
		qc::VR_ET_To(4.0f);
		// };
		return;
	}
	// else if(vr_et_s == 4 && t > 0.3)
	if ((G->vr_et_s == 4.0f) && (t > 0.300000012f))
	{
		// float want2 = xDown && !xForce;
		want2 = xDown && (!xForce);
		// float flip = VR_RG_Flip();
		flip = qc::VR_RG_Flip();
		// vector f1 = weapondrawnpose(p, h, 44);
		f1 = QBUILTINV(qb::weapondrawnpose, p, h, 44.0f);
		// vector u1 = weapondrawnpose(p, h, 45);
		u1 = QBUILTINV(qb::weapondrawnpose, p, h, 45.0f);
		// float turn = VR_RG_TurnBetween(vr_rg_f0, vr_rg_u0, f1, u1);
		turn = qc::VR_RG_TurnBetween(G->vr_rg_f0, G->vr_rg_u0, f1, u1);
		// float along = VR_RG_Line() * vr_rg_blade;
		QSETV(OFS_RETURN, qc::VR_RG_Line());
		along = qdot(QV(OFS_RETURN), G->vr_rg_blade);
		// if(want2)
		if (want2 != 0.0f)
		{
			// VR_Test_Check(flip > 0.99, sprintf("drawn reversed at once (the engine's flip %.2f)", flip));
			t10 = flip > 0.99000001f;
			QBUILTIN(qb::sprintf, QSTR(60209, "drawn reversed at once (the engine's flip %.2f)"), flip);
			qc::VR_Test_Check(t10, QI(F(OFS_RETURN)));
			// VR_Test_Check(turn > 178, sprintf("the hand-to-handle turn is the upright grip's turned half round (%.1f degrees)", turn));
			t10 = turn > 178.0f;
			QBUILTIN(qb::sprintf, QSTR(60211, "the hand-to-handle turn is the upright grip's turned half ro..."), turn);
			qc::VR_Test_Check(t10, QI(F(OFS_RETURN)));
			// VR_Test_Check(along < -0.9, sprintf("its blade's line the other way (cos %.2f)", along));
			t10 = along < -0.899999976f;
			QBUILTIN(qb::sprintf, QSTR(60212, "its blade's line the other way (cos %.2f)"), along);
			qc::VR_Test_Check(t10, QI(F(OFS_RETURN)));
			// else
			// VR_Test_Check(flip < 0.01 && turn < 2 && along > 0.95, sprintf("drawn upright (flip %.2f, %.1f degrees off the upright grip, "
		}
		else
		{
			t10 = (flip < 0.00999999978f) && (turn < 2.0f);
			t10 = t10 && (along > 0.949999988f);
			// "line cos %.2f)", flip, turn, along));
			QBUILTIN(qb::sprintf, QSTR(60213, "drawn upright (flip %.2f, %.1f degrees off the upright grip,..."), flip, turn, along);
			qc::VR_Test_Check(t10, QI(F(OFS_RETURN)));
			// VR_ET_NextCase();
		}
		qc::VR_ET_NextCase();
	}
	// };
}

// vr_revgrip_test.qc:196
void VR_RG_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RG_Frame, 5);
	float t12 = F(85627); // (read before written on a path: the VM's slot)
	float t15 = F(85630); // (read before written on a path: the VM's slot)
	float t, h, f, target, ternary, flip, stuck, ternary_77516, hoff, hturn, t0, t1, t4, t7, t9;
	int ternary_77509 = I(77509); // (read before written on a path: the VM's slot)
	int ternary_77512 = I(77512); // (read before written on a path: the VM's slot)
	int p, ternary_77508, way, ternary_77511, w;
	glm::vec3 may;
	// entity p = self;
	p = G->self.ofs ();
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// float h = cVR_MainHand;
	h = G->TRUE_;
	// if(vr_rg_scene)
	if (G->vr_rg_scene != 0.0f)
	{
		// VR_RG_Scene();
		qc::VR_RG_Scene();
		// return;
		return;
	}
	// if(t > VR_ET_GIVEUP)
	if (t > G->MOVETYPE_BOUNCE_)
	{
		// VR_Test_Check(FALSE, sprintf("timed out: case %g state %g", vr_et_case, vr_et_s));
		QBUILTIN(qb::sprintf, QSTR(59521, "timed out: case %g state %g"), G->vr_et_case, G->vr_et_s);
		qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
		// VR_EH_NextCase();
		qc::VR_EH_NextCase();
		// return;
		return;
	}
	// if(vr_et_case == 0)
	if (G->vr_et_case == 0.0f)
	{
		// if(vr_et_s == 0)
		if (G->vr_et_s == 0.0f)
		{
			// localcmd("+grabmain\n");
			QBUILTIN(qb::localcmd, QSTR(59145, "+grabmain\n"));
			// VR_ET_To(1);
			qc::VR_ET_To(1.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 1 && VR_HandGrabUtil_IsHandGrabbing(p, h) && t > 0.1)
		t0 = G->vr_et_s == 1.0f;
		if (QI(t0))
		{
			t15 = ((!(!(float)((int)E(p)->vrbits0 & (int)G->FL_CLIENT_))) * (h != G->cVR_OffHand)) + ((!(!(float)((int)E(p)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (h == G->cVR_OffHand));
		}
		if ((t0 && t15) && (t > 0.100000001f))
		{
			// VR_EH_Give(WID_SWORD, VR_RG_Dagger());
			F(OFS_RETURN) = qc::VR_RG_Dagger();
			qc::VR_EH_Give(13.0f, F(OFS_RETURN));
			// VR_ET_To(2);
			qc::VR_ET_To(2.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 2 && t > 0.4)
		t1 = t > 0.400000006f;
		if ((G->vr_et_s == 2.0f) && t1)
		{
			// vr_rg_f0 = weapondrawnpose(p, h, 44);
			G->vr_rg_f0 = QBUILTINV(qb::weapondrawnpose, p, h, 44.0f);
			// vr_rg_u0 = weapondrawnpose(p, h, 45);
			G->vr_rg_u0 = QBUILTINV(qb::weapondrawnpose, p, h, 45.0f);
			// vr_rg_blade = VR_RG_Line();
			G->vr_rg_blade = qc::VR_RG_Line();
			// vector may = weapondrawnpose(p, h, 46);
			may = QBUILTINV(qb::weapondrawnpose, p, h, 46.0f);
			// VR_Test_Check(vlen(vr_rg_f0) > 0.9 && !VR_RG_Reversed() && may_x < 0.01, sprintf("the dagger given: drawn upright (flip %.2f)", may_x));
			t0 = qbi::vlen(G->vr_rg_f0) > 0.899999976f;
			if (QI(t0))
			{
				t1 = !qc::VR_RG_Reversed();
			}
			t0 = t0 && t1;
			t0 = t0 && (may.x < 0.00999999978f);
			QBUILTIN(qb::sprintf, QSTR(60214, "the dagger given: drawn upright (flip %.2f)"), may.x);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// VR_Test_Check(may_y == 1, "the dagger may be held reversed (Weapon Offsets' Reverse Grip)");
			qc::VR_Test_Check(float(may.y == 1.0f), QSTR(60215, "the dagger may be held reversed (Weapon Offsets' Reverse Gri..."));
			// VR_Test_Print(sprintf("revgrip: the upright dagger's blade %v\n", vr_rg_blade));
			qc::VR_Test_Print(QI(QBUILTINF(qb::sprintf, QSTR(60216, "revgrip: the upright dagger's blade %v\n"), G->vr_rg_blade)));
			// VR_ET_NextCase();
			qc::VR_ET_NextCase();
		}
		// return;
		return;
	}
	// if(vr_et_case >= 1 && vr_et_case <= 3)
	if ((G->vr_et_case >= 1.0f) && (G->vr_et_case <= 3.0f))
	{
		// VR_RG_Catch(vr_et_case != 2, vr_et_case == 3, t);
		qc::VR_RG_Catch(float(G->vr_et_case != 2.0f), float(G->vr_et_case == 3.0f), t);
		// return;
		return;
	}
	// if(vr_et_case == 4)
	if (G->vr_et_case == 4.0f)
	{
		// if(vr_et_s == 0)
		if (G->vr_et_s == 0.0f)
		{
			// VRSetEntWeaponFlags(p, h, VR_RG_Dagger());
			F(OFS_RETURN) = qc::VR_RG_Dagger();
			qc::VRSetEntWeaponFlags(p, h, F(OFS_RETURN));
			// VR_ET_To(1);
			qc::VR_ET_To(1.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 1 && t > 0.3)
		if ((G->vr_et_s == 1.0f) && (t > 0.300000012f))
		{
			// vr_rg_flips0 = vr_revgrip_flips;
			G->vr_rg_flips0 = G->vr_revgrip_flips;
			// vr_rg_frames = 0;
			G->vr_rg_frames = 0.0f;
			// vr_rg_mid = 0;
			G->vr_rg_mid = 0.0f;
			// vr_rg_back = 0;
			G->vr_rg_back = 0.0f;
			// vr_rg_last = 0;
			G->vr_rg_last = 0.0f;
			// localcmd("vr_mock_button main secondary 1\n");
			QBUILTIN(qb::localcmd, QSTR(60096, "vr_mock_button main secondary 1\n"));
			// VR_ET_To(2);
			qc::VR_ET_To(2.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 2 || vr_et_s == 4)
		if ((G->vr_et_s == 2.0f) || (G->vr_et_s == 4.0f))
		{
			// float f = VR_RG_Flip();
			f = qc::VR_RG_Flip();
			// float target = vr_et_s == 2 ? 1 : 0;
			if (G->vr_et_s == 2.0f)
			{
				ternary = 1.0f;
			}
			else
			{
				ternary = 0.0f;
			}
			target = ternary;
			// if(vr_rg_frames > 0)
			if (G->vr_rg_frames > 0.0f)
			{
				// vr_rg_mid = vr_rg_mid + (f > 0.01 && f < 0.99);
				G->vr_rg_mid = G->vr_rg_mid + ((f > 0.00999999978f) && (f < 0.99000001f));
				// vr_rg_back = vr_rg_back + (target ? f < vr_rg_last - 0.001 : f > vr_rg_last + 0.001);
				if (target != 0.0f)
				{
					ternary_77508 = QI(f < (G->vr_rg_last - 0.00100000005f));
				}
				else
				{
					ternary_77508 = QI(f > (G->vr_rg_last + 0.00100000005f));
				}
				G->vr_rg_back = G->vr_rg_back + QF(ternary_77508);
			}
			// vr_rg_last = f;
			G->vr_rg_last = f;
			// vr_rg_frames = vr_rg_frames + 1;
			G->vr_rg_frames = G->vr_rg_frames + 1.0f;
			// if(vr_rg_frames == 4)
			if (G->vr_rg_frames == 4.0f)
			{
				// localcmd("vr_mock_button main secondary 0\n");
				QBUILTIN(qb::localcmd, QSTR(60097, "vr_mock_button main secondary 0\n"));
			}
			// if((vr_rg_frames > 6 && (target ? f > 0.999 : f < 0.001)) || vr_rg_frames > 120)
			t0 = G->vr_rg_frames > 6.0f;
			if (QI(t0))
			{
				if (target != 0.0f)
				{
					ternary_77509 = QI(f > 0.999000013f);
				}
				else
				{
					ternary_77509 = QI(f < 0.00100000005f);
				}
			}
			t1 = G->vr_rg_frames > 120.0f;
			if (!((t0 && QF(ternary_77509)) || t1)) goto s315950;
			// string way = target ? "upright to reversed" : "reversed to upright";
			if (target != 0.0f)
			{
				ternary_77511 = QSTR(60217, "upright to reversed");
			}
			else
			{
				ternary_77511 = QSTR(60218, "reversed to upright");
			}
			way = ternary_77511;
			// vr_rg_frames, cvar_hget(cvarh_vr_revgrip_flip_time)));
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_revgrip_flip_time);
			qc::VR_Test_Print(QI(QBUILTINF(qb::sprintf, QSTR(60219, "revgrip: the flip %s drawn part way on %g frames (%g frames ..."), way, G->vr_rg_mid, G->vr_rg_frames, F(OFS_RETURN))));
			// VR_Test_Check(VR_RG_Reversed() == target && vr_revgrip_flips == vr_rg_flips0 + 1,
			t0 = qc::VR_RG_Reversed() == target;
			if (QI(t0))
			{
				t1 = G->vr_revgrip_flips == (G->vr_rg_flips0 + 1.0f);
			}
			t0 = t0 && t1;
			// sprintf("the eject button flips the grip %s (once: %g flips)", way, vr_revgrip_flips - vr_rg_flips0));
			QBUILTIN(qb::sprintf, QSTR(60220, "the eject button flips the grip %s (once: %g flips)"), way, G->vr_revgrip_flips - G->vr_rg_flips0);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// VR_Test_Check(vr_rg_mid >= 6 && vr_rg_back == 0 && (target ? f > 0.999 : f < 0.001),
			t0 = (G->vr_rg_mid >= 6.0f) && (G->vr_rg_back == 0.0f);
			if (QI(t0))
			{
				if (target != 0.0f)
				{
					ternary_77512 = QI(f > 0.999000013f);
				}
				else
				{
					ternary_77512 = QI(f < 0.00100000005f);
				}
			}
			t0 = t0 && QF(ternary_77512);
			// sprintf("turned over frames, smoothly: %g frames part way, %g back, ending at %.2f", vr_rg_mid, vr_rg_back, f));
			QBUILTIN(qb::sprintf, QSTR(60221, "turned over frames, smoothly: %g frames part way, %g back, e..."), G->vr_rg_mid, G->vr_rg_back, f);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// VR_ET_To(vr_et_s + 1);
			qc::VR_ET_To(G->vr_et_s + 1.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 3 && t > 0.2)
		if ((G->vr_et_s == 3.0f) && (t > 0.200000003f))
		{
			// vr_rg_flips0 = vr_revgrip_flips;
			G->vr_rg_flips0 = G->vr_revgrip_flips;
			// vr_rg_frames = 0;
			G->vr_rg_frames = 0.0f;
			// vr_rg_mid = 0;
			G->vr_rg_mid = 0.0f;
			// vr_rg_back = 0;
			G->vr_rg_back = 0.0f;
			// vr_rg_last = 1;
			G->vr_rg_last = 1.0f;
			// localcmd("vr_mock_button main secondary 1\n");
			QBUILTIN(qb::localcmd, QSTR(60096, "vr_mock_button main secondary 1\n"));
			// VR_ET_To(4);
			qc::VR_ET_To(4.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 5 && t > 0.2)
		if ((G->vr_et_s == 5.0f) && (t > 0.200000003f))
		{
			// VR_ET_NextCase();
			qc::VR_ET_NextCase();
		}
		// return;
s315950:
		return;
	}
	// if(vr_et_case == 5)
	if (G->vr_et_case == 5.0f)
	{
		// if(vr_et_s == 0)
		if (G->vr_et_s == 0.0f)
		{
			// VRSetEntWeaponFlags(p, h, VR_RG_Dagger() | QVR_WPNFLAG_REVGRIP);
			F(OFS_RETURN) = qc::VR_RG_Dagger();
			qc::VRSetEntWeaponFlags(p, h, (float)((int)F(OFS_RETURN) | (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_));
			// VR_ET_To(1);
			qc::VR_ET_To(1.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 1 && t > 0.3)
		if ((G->vr_et_s == 1.0f) && (t > 0.300000012f))
		{
			// VRHolsterHandWeapon(p, h, QVR_HS_RIGHT_HIP_HOLSTER);
			qc::VRHolsterHandWeapon(p, h, G->QVR_HS_RIGHT_HIP_HOLSTER_);
			// VR_Test_Check(VRIsHandWeaponless(p, h) && getHolsterWeapon(QVR_HS_RIGHT_HIP_HOLSTER) == WID_SWORD,
			t7 = ((E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand))) == 0.0f;
			t4 = t7 != 0.0f;
			if (QI(t4))
			{
				t4 = qc::getHolsterWeapon(G->QVR_HS_RIGHT_HIP_HOLSTER_) == 13.0f;
			}
			// "reversed, holstered at the right hip");
			qc::VR_Test_Check(float(t7 && t4), QSTR(60222, "reversed, holstered at the right hip"));
			// VR_ET_To(2);
			qc::VR_ET_To(2.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 2 && t > 0.3)
		if ((G->vr_et_s == 2.0f) && (t > 0.300000012f))
		{
			// VRDrawHolsterWeapon(p, h, QVR_HS_RIGHT_HIP_HOLSTER);
			qc::VRDrawHolsterWeapon(p, h, G->QVR_HS_RIGHT_HIP_HOLSTER_);
			// VR_Test_Check(VRGetEntWeapon(p, h) == WID_SWORD && VR_RG_Reversed(), "drawn again: still reversed");
			t9 = ((E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand))) == 13.0f;
			if (QI(t9))
			{
				F(OFS_RETURN) = qc::VR_RG_Reversed();
			}
			qc::VR_Test_Check(float(t9 && F(OFS_RETURN)), QSTR(60223, "drawn again: still reversed"));
			// VR_ET_To(3);
			qc::VR_ET_To(3.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 3 && t > 0.05)
		if ((G->vr_et_s == 3.0f) && (t > 0.0500000007f))
		{
			// float flip = VR_RG_Flip();
			flip = qc::VR_RG_Flip();
			// VR_Test_Check(flip > 0.99, sprintf("drawn reversed from its first frames (flip %.2f)", flip));
			t9 = flip > 0.99000001f;
			QBUILTIN(qb::sprintf, QSTR(60224, "drawn reversed from its first frames (flip %.2f)"), flip);
			qc::VR_Test_Check(t9, QI(F(OFS_RETURN)));
			// VR_EH_NextCase();
			qc::VR_EH_NextCase();
		}
		// return;
		return;
	}
	// if(vr_et_case == 6)
	if (G->vr_et_case == 6.0f)
	{
		// if(vr_et_s == 0)
		if (G->vr_et_s == 0.0f)
		{
			// cvar_set("vr_embed_probe", "reset");
			QBUILTIN(qb::cvar_set, QSTR(59351, "vr_embed_probe"), QSTR(59352, "reset"));
		}
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// if(vr_et_m != world && vr_et_m.health > 0)
			t9 = G->vr_et_m != G->world;
			if (QI(t9))
			{
				t12 = E(G->vr_et_m)->health > 0.0f;
			}
			if (t9 && t12)
			{
				// vr_et_m.nextthink = time + 0.5; // (the body stands where it is: as test 40's)
				t12 = QF(QCPP_ADDRESS(G->vr_et_m, fld::nextthink, 316046));
				QCPP_STOREP(QI(t12), QI(G->time + 0.5f));
				// vr_et_m.velocity = '0 0 0';
				Ent (G->vr_et_m).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
			}
			// vr_eh_flags = QVR_WPNFLAG_REVGRIP;
			G->vr_eh_flags = G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_;
			// vr_eh_down = 1.2;
			G->vr_eh_down = 1.20000005f;
			// if(VR_EH_Blow(WID_SWORD, 6, 0, FALSE, t))
			t9 = qc::VR_EH_Blow(13.0f, 6.0f, 0.0f, G->cVR_OffHand, t) != 0.0f;
			if (!QI(t9)) goto s316134;
			// entity w = VR_EH_Blade();
			w = qc::VR_EH_Blade();
			// float stuck = w != world && VR_AxeStick_InMonster(w) && w.vr_stick_embed == AXESTICK_POINT;
			t9 = w != G->world.ofs () && qc::VR_AxeStick_InMonster(w);
			if (QI(t9))
			{
				t12 = E(w)->vr_stick_embed == G->TRUE_;
			}
			stuck = t9 && t12;
			// w != world ? w.vr_stick_depth : 0));
			if (w != G->world.ofs ())
			{
				ternary_77516 = E(w)->vr_stick_depth;
			}
			else
			{
				ternary_77516 = 0.0f;
			}
			QBUILTIN(qb::sprintf, QSTR(60225, "a reversed sword's downward stab at 6 m/s is stuck by its po..."), ternary_77516);
			qc::VR_Test_Check(stuck, QI(F(OFS_RETURN)));
			// VR_Test_Check(w == world || (w.weaponflags & QVR_WPNFLAG_REVGRIP), "the stuck blade keeps its reversed grip");
			t9 = w == G->world.ofs ();
			if (!QI(t9))
			{
				t12 = (float)((int)E(w)->weaponflags & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
			}
			qc::VR_Test_Check(float(t9 || t12), QSTR(60226, "the stuck blade keeps its reversed grip"));
			// VR_Test_Check(vr_eh_fw_z < -0.5, sprintf("the blow went down (its way %v)", vr_eh_fw));
			t9 = G->vr_eh_fw.z < -0.5f;
			QBUILTIN(qb::sprintf, QSTR(60227, "the blow went down (its way %v)"), G->vr_eh_fw);
			qc::VR_Test_Check(t9, QI(F(OFS_RETURN)));
			// vr_eh_down = 0;
			G->vr_eh_down = 0.0f;
			// if(w == world)
			if (w == G->world.ofs ())
			{
				// VR_EH_NextCase();
				qc::VR_EH_NextCase();
				// return;
				return;
			}
			// VR_ET_To(10);
			qc::VR_ET_To(10.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 10 && t > 0.6)
		if ((G->vr_et_s == 10.0f) && (t > 0.600000024f))
		{
			// float hoff = cvar_hget(cvarh_vr_embed_probe_hoff);
			hoff = qbi::cvar_hget(G->cvarh_vr_embed_probe_hoff);
			// float hturn = cvar_hget(cvarh_vr_embed_probe_hturn);
			hturn = qbi::cvar_hget(G->cvarh_vr_embed_probe_hturn);
			// VR_Test_Check(cvar_hget(cvarh_vr_embed_probe_on) > 0 && hoff >= 0 && hoff < 0.3 && hturn < 2,
			t9 = qbi::cvar_hget(G->cvarh_vr_embed_probe_on) > 0.0f;
			t9 = t9 && (hoff >= 0.0f);
			t9 = t9 && (hoff < 0.300000012f);
			t9 = t9 && (hturn < 2.0f);
			// "0.3, 2)", hoff, hturn));
			QBUILTIN(qb::sprintf, QSTR(60228, "in the body: the hand on the reversed handle is drawn as it ..."), hoff, hturn);
			qc::VR_Test_Check(t9, QI(F(OFS_RETURN)));
			// cvar_set("vr_embed_probe", "");
			QBUILTIN(qb::cvar_set, QSTR(59351, "vr_embed_probe"), QSTR(53425, ""));
			// VR_EH_NextCase();
			qc::VR_EH_NextCase();
		}
		// return;
s316134:
		return;
	}
	// localcmd("-grabmain\nvr_mock_button main secondary 0\n");
	QBUILTIN(qb::localcmd, QSTR(60229, "-grabmain\nvr_mock_button main secondary 0\n"));
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// vr_et_on = 0;
	G->vr_et_on = 0.0f;
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_RG_Dagger ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_RG_Dagger ();
}
void VR_RG_Line ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_RG_Line ();
	QSETV(OFS_RETURN, r);
}
void VR_RG_DaggerAt ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_RG_DaggerAt (QV(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2));
}
void VR_RG_TurnBetween ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_RG_TurnBetween (QV(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2), QV(OFS_PARM3));
}
void VR_RG_Flip ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_RG_Flip ();
}
void VR_RG_Reversed ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_RG_Reversed ();
}
void VR_RG_Scene ()
{
	float *const qg = qcvm->globals;
	qc::VR_RG_Scene ();
	QCPP_DONEG();
}
void VR_RG_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_RG_Begin ();
	QCPP_DONEG();
}
void VR_RG_Catch ()
{
	float *const qg = qcvm->globals;
	qc::VR_RG_Catch (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_RG_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_RG_Frame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
