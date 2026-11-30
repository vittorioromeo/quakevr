// vr_embed_test.cpp -- the game code of QuakeC's vr_embed_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_embed.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/honey.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_agarmor.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_embed_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int vr_ets_g = 16882;
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int velocity = 16;
constexpr int health = 48;
constexpr int nextthink = 46;
} // namespace fld
namespace qb
{
constexpr int sprintf = 65;
constexpr int error = 9;
constexpr int find = 17;
constexpr int remove = 14;
constexpr int atan2 = 64;
constexpr int limbplace = 186;
constexpr int makevectors = 2;
constexpr int traceline = 15;
constexpr int setorigin = 3;
constexpr int bladewoundage = 296;
constexpr int localcmd = 39;
constexpr int bprint = 21;
constexpr int ragdolllimbs = 184;
constexpr int ragdolllimb = 183;
constexpr int limbpiece = 187;
constexpr int cvar_set = 49;
constexpr int strstrofs = 9680;
constexpr int nextent = 41;
constexpr int embedstick = 96;
constexpr int dprint = 22;
constexpr int spawn = 13;
constexpr int setsize = 5;
constexpr int ftos = 23;
constexpr int strcat = 9630;
constexpr int setmodel = 4;
constexpr int modelbounds = 201;
constexpr int weaponvalue = 125;
constexpr int vectoangles = 44;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_ET_To = 4138;
constexpr int VR_ET_Clean = 4139;
constexpr int VR_ET_NextCase = 4140;
constexpr int VR_ET_ThrowSword = 4141;
constexpr int VR_ET_ThrowAxe = 4142;
constexpr int VR_ET_SwordAt = 4143;
constexpr int VR_ET_Resolved = 4144;
constexpr int VR_ET_Grunt = 4145;
constexpr int VR_ET_Chest = 4146;
constexpr int VR_ET_FaceWall = 4147;
constexpr int VR_ET_CheckTip = 4148;
constexpr int VR_ET_Step = 4149;
constexpr int VR_ET_Kinds = 4150;
constexpr int VR_ET_View = 4151;
constexpr int VR_ET_Scene = 4152;
constexpr int VR_ET_AfterLoad = 4153;
constexpr int VR_EH_Give = 4154;
constexpr int VR_EH_HandTo = 4155;
constexpr int VR_EH_Blade = 4156;
constexpr int VR_EH_Target = 4157;
constexpr int VR_EH_Blow = 4158;
constexpr int VR_EH_ClearGibs = 4159;
constexpr int VR_EH_NextCase = 4160;
constexpr int VR_EH_Step = 4161;
constexpr int VR_EH_Scene = 4162;
constexpr int VR_EM_InHand = 4163;
constexpr int VR_EM_Speed = 4164;
constexpr int VR_EM_Walk = 4165;
constexpr int VR_EM_Blow = 4166;
constexpr int VR_EM_NextCase = 4167;
constexpr int VR_EM_Step = 4168;
constexpr int VR_EM_Scene = 4169;
constexpr int VR_ETS_Gib = 4170;
constexpr int VR_ETS_OnLine = 4171;
constexpr int VR_ETB_Step = 4172;
constexpr int VR_ETS_Head = 4173;
constexpr int VR_ETS_Gripped = 4174;
constexpr int VR_ETS_Side = 4175;
constexpr int VR_ETS_OffHandOn = 4176;
constexpr int VR_ETS_OffHandStep = 4177;
constexpr int VR_ETS_PutOn = 4178;
constexpr int VR_ETS_Blow = 4179;
constexpr int VR_ETS_Off = 4180;
constexpr int VR_ETS_LetGo = 4181;
constexpr int VR_ETS_Contact = 4182;
constexpr int VR_ETS_ToEmbedOff = 4183;
constexpr int VR_ETS_Step = 4184;
constexpr int VR_ETW_Blade = 4185;
constexpr int VR_ETW_Step = 4186;
constexpr int VR_EF_Pull = 4187;
constexpr int VR_EF_Step = 4188;
constexpr int VR_EC_Next = 4189;
constexpr int VR_EC_Again = 4190;
constexpr int VR_LA_Gib = 4192;
constexpr int VR_LA_Again = 4193;
constexpr int VR_LA_Next = 4194;
constexpr int VR_LA_Step = 4195;
constexpr int VR_FS_Deg = 4196;
constexpr int VR_Embed_TestFrame = 4198;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_embed_test.qc:2965
void ArrayGet_vr_ets_g (float __indexg)
{
	QCPP_ENTERF(24902, 2);
	// entity vr_ets_g[4];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG(g::vr_ets_g); return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG(g::vr_ets_g + 1); return;
		}
		if (__indexg < 3.0f)
		{
			QCPP_RETURNG(g::vr_ets_g + 2); return;
		}
		if (__indexg < 4.0f)
		{
			QCPP_RETURNG(g::vr_ets_g + 3); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 4.0f));
	QCPP_RETURNG(g::vr_ets_g + 3); return;
}

// vr_embed_test.qc:2965
void ArraySet_vr_ets_g (float indexs___, int value___)
{
	QCPP_ENTERF(24903, 2);
	// entity vr_ets_g[4];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 4.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->vr_ets_g[0] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 2.0f)
			{
				G->vr_ets_g[1] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 3.0f)
			{
				G->vr_ets_g[2] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 4.0f)
			{
				G->vr_ets_g[3] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}


// vr_embed_test.qc:52
void VR_ET_To (float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ET_To, 3);
	// vr_et_s = s;
	G->vr_et_s = s;
	// vr_et_t0 = time;
	G->vr_et_t0 = G->time;
	// };
}

// vr_embed_test.qc:59
void VR_ET_Clean ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ET_Clean, 4);
	int e, next;
	// for(entity e = find(world, classname, "thrown_weapon"); e; )
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// entity next = find(e, classname, "thrown_weapon");
		next = QBUILTINI(qb::find, e, fld::classname, QSTR(53762, "thrown_weapon"));
		// VR_AxeStick_EndTug(e);
		qc::VR_AxeStick_EndTug(e);
		// VR_Embed_DropHands(e, "test");
		qc::VR_Embed_DropHands(e, QSTR(54850, "test"));
		// remove(e);
		QBUILTIN(qb::remove, e);
		// e = next;
		e = next;
	}
	// }
	// if(vr_et_m != world)
	if (G->vr_et_m != G->world)
	{
		// remove(vr_et_m);
		QBUILTIN(qb::remove, G->vr_et_m);
		// vr_et_m = world;
		G->vr_et_m = G->world;
	}
	// vr_et_w = world;
	G->vr_et_w = G->world;
	// vr_et_w2 = world;
	G->vr_et_w2 = G->world;
	// };
}

// vr_embed_test.qc:78
void VR_ET_NextCase ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ET_NextCase, 1);
	// VR_ET_Clean();
	QCPP_CALL(283414, 0, qct::VR_ET_Clean);
	// vr_et_case = vr_et_case + 1;
	G->vr_et_case = G->vr_et_case + 1.0f;
	// VR_ET_To(0);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(283417, 1, qct::VR_ET_To);
	// };
}

// vr_embed_test.qc:86
int VR_ET_ThrowSword (float xWid, glm::vec3 xFrom, glm::vec3 xGo, glm::vec3 xLine, float xHurt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ET_ThrowSword, 2);
	float deg, speed, t0;
	int t, w;
	glm::vec3 m0, fw, up, k, v0, v1;
	// entity t = CreateThrownWeapon(self, xWid, vr_et_flags, WeaponInst_New(0), xFrom, '0 0 0', '0 0 0', '0 0 0', FALSE, FALSE, 0);
	I(OFS_RETURN) = qc::WeaponInst_New(0.0f);
	F(54559) = G->cVR_OffHand;
	F(54562) = G->cVR_OffHand;
	F(54605) = 0.0f;
	t = QCALLI(qc::CreateThrownWeapon, G->self, xWid, G->vr_et_flags, F(OFS_RETURN), xFrom, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// if(t == world)
	if (t == G->world.ofs ())
	{
		// return world; // (the pack not running)
		return G->world.ofs ();
	}
	// vector m0 = normalize(weaponmuzzle(t) - t.origin); // (unturned: its line in its own axes)
	QSETV(OFS_RETURN, qc::weaponmuzzle(t));
	m0 = qbi::normalize(QV(OFS_RETURN) - E(t)->origin);
	// remove(t);
	QBUILTIN(qb::remove, t);
	// vector fw = '1 0 0';
	fw = glm::vec3(1.0f, 0.0f, 0.0f);
	// vector up = '0 0 1';
	up = glm::vec3(0.0f, 0.0f, 1.0f);
	// k_x = m0_y * xLine_z - m0_z * xLine_y;
	k.x = (m0.y * xLine.z) - (m0.z * xLine.y);
	// k_y = m0_z * xLine_x - m0_x * xLine_z;
	k.y = (m0.z * xLine.x) - (m0.x * xLine.z);
	// k_z = m0_x * xLine_y - m0_y * xLine_x;
	k.z = (m0.x * xLine.y) - (m0.y * xLine.x);
	// float deg = atan2(vlen(k), m0 * xLine) * (180 / 3.14159265);
	F(OFS_RETURN) = qbi::vlen(k);
	deg = QBUILTINF(qb::atan2, F(OFS_RETURN), qdot(m0, xLine)) * 57.2957764f;
	// if(vlen(k) < 0.001)
	t0 = qbi::vlen(k) < 0.00100000005f;
	if (QI(t0))
	{
		// k = '0 0 1'; // (along it, or back along it)
		k = glm::vec3(0.0f, 0.0f, 1.0f);
	}
	// k = normalize(k);
	k = qbi::normalize(k);
	// fw = VR_AxeStick_Turn(fw, k, deg);
	fw = qc::VR_AxeStick_Turn(fw, k, deg);
	// up = VR_AxeStick_Turn(up, k, deg);
	up = qc::VR_AxeStick_Turn(up, k, deg);
	// float speed = VR_ET_SPEED * VRMetersToUnits();
	F(OFS_RETURN) = qc::VRMetersToUnits();
	speed = G->VR_GRAB_GRENADE_POUCH_ * F(OFS_RETURN);
	// entity w = CreateThrownWeapon(self, xWid, vr_et_flags, WeaponInst_New(0), xFrom, VR_AxeStick_Angles(fw, up), xGo * speed, '0 0 0', FALSE,
	I(OFS_RETURN) = qc::WeaponInst_New(0.0f);
	t0 = F(OFS_RETURN);
	QSETV(OFS_RETURN, qc::VR_AxeStick_Angles(fw, up));
	v0 = xGo * speed;
	// xHurt, WeaponIdToThrowDamage(xWid));
	v1 = QV(OFS_RETURN);
	F(OFS_RETURN) = qc::WeaponIdToThrowDamage(xWid);
	F(54559) = G->cVR_OffHand;
	F(54562) = xHurt;
	F(54605) = F(OFS_RETURN);
	w = QCALLI(qc::CreateThrownWeapon, G->self, xWid, G->vr_et_flags, t0, xFrom, v1, v0, glm::vec3(0.0f, 0.0f, 0.0f));
	// if(xHurt)
	if (xHurt != 0.0f)
	{
		// w.throwdmgspeed = 700 * VRMetersToUnits() / 120;
		t0 = 700.0f * qc::VRMetersToUnits();
		Ent (w).set (&qfields::throwdmgspeed, t0 / 120.0f);
	}
	// return w;
	return w;
}

// vr_embed_test.qc:120
int VR_ET_ThrowAxe (glm::vec3 xFrom, glm::vec3 xGo, float xHurt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ET_ThrowAxe, 8);
	float speed, t0;
	glm::vec3 up, fw, u2, v0, v1;
	// vector up = '0 0 1';
	up = glm::vec3(0.0f, 0.0f, 1.0f);
	// vector fw = xGo * 0.9398 + up * 0.3417;
	fw = (xGo * 0.939800024f) + (up * 0.341699988f);
	// vector u2 = up * 0.9398 - xGo * 0.3417;
	u2 = (up * 0.939800024f) - (xGo * 0.341699988f);
	// float speed = VR_ET_SPEED * VRMetersToUnits();
	F(OFS_RETURN) = qc::VRMetersToUnits();
	speed = G->VR_GRAB_GRENADE_POUCH_ * F(OFS_RETURN);
	// return CreateThrownWeapon(self, WID_AXE, 0, WeaponInst_New(0), xFrom, VR_AxeStick_Angles(fw, u2), xGo * speed, '0 0 0', FALSE, xHurt,
	I(OFS_RETURN) = qc::WeaponInst_New(0.0f);
	t0 = F(OFS_RETURN);
	QSETV(OFS_RETURN, qc::VR_AxeStick_Angles(fw, u2));
	v0 = xGo * speed;
	// WeaponIdToThrowDamage(WID_AXE));
	v1 = QV(OFS_RETURN);
	F(OFS_RETURN) = qc::WeaponIdToThrowDamage(2.0f);
	F(54559) = G->cVR_OffHand;
	F(54562) = xHurt;
	F(54605) = F(OFS_RETURN);
	return QCALLI(qc::CreateThrownWeapon, G->self, 2.0f, 0.0f, t0, xFrom, v1, v0, glm::vec3(0.0f, 0.0f, 0.0f));
}

// vr_embed_test.qc:131
int VR_ET_SwordAt (glm::vec3 xAt, float xDist, float xHurt)
{
	const FnFrame frame (fnum::VR_ET_SwordAt, 6);
	const Ent self = game::self ();
	glm::vec3 go;
	// vector go = xAt - (self.origin + '0 0 22');
	go = xAt - (self->origin + glm::vec3(0.0f, 0.0f, 22.0f));
	// go_z = 0;
	go.z = 0.0f;
	// go = normalize(go);
	go = qbi::normalize(go);
	// return VR_ET_ThrowSword(WID_SWORD, xAt - go * xDist, go, go, xHurt);
	return qc::VR_ET_ThrowSword(13.0f, xAt - (go * xDist), go, go, xHurt);
}

// vr_embed_test.qc:139
float VR_ET_Resolved (int w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ET_Resolved, 3);
	float t1 = F(84051); // (read before written on a path: the VM's slot)
	float t0;
	// return w.vr_stick_kind != 0 || time > vr_et_t0 + 1.2;
	t0 = E(w)->vr_stick_kind != 0.0f;
	if (!QI(t0))
	{
		t1 = G->time > (G->vr_et_t0 + 1.20000005f);
	}
	return t0 || t1;
}

// vr_embed_test.qc:145
int VR_ET_Grunt (float xAhead)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ET_Grunt, 5);
	// return VR_ART_SpawnKind(self, 0, 0, xAhead);
	return qc::VR_ART_SpawnKind(G->self.ofs (), 0.0f, 0.0f, xAhead);
}

// vr_embed_test.qc:151
glm::vec3 VR_ET_Chest (int m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ET_Chest, 4);
	glm::vec3 at;
	// vector at = limbplace(m, 0, 3) + '0 0 6';
	at = QBUILTINV(qb::limbplace, m, 0.0f, 3.0f) + glm::vec3(0.0f, 0.0f, 6.0f);
	// if(vr_et_up)
	if (G->vr_et_up != 0.0f)
	{
		// makevectors('0 1 0' * m.angles_y);
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(m)->angles.y);
		// at = at + '0 0 1' * vr_et_up + v_right * 3;
		at = (at + (glm::vec3(0.0f, 0.0f, 1.0f) * G->vr_et_up)) + (G->v_right * 3.0f);
	}
	// return at;
	return at;
}

// vr_embed_test.qc:164
glm::vec3 VR_ET_FaceWall (float xDist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ET_FaceWall, 3);
	const Ent self = game::self ();
	glm::vec3 F_, eye, at;
	// makevectors('0 1 0' * self.v_viewangle_y);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * self->v_viewangle.y);
	// vector F = v_forward;
	F_ = G->v_forward;
	// vector eye = self.origin + '0 0 22';
	eye = self->origin + glm::vec3(0.0f, 0.0f, 22.0f);
	// traceline(eye, eye + F * 4000, TRUE, self);
	QBUILTIN(qb::traceline, eye, eye + (F_ * 4000.0f), G->TRUE_, G->self);
	// vector at = trace_endpos;
	at = G->trace_endpos;
	// setorigin(self, self.origin + F * (4000 * trace_fraction - xDist));
	QBUILTIN(qb::setorigin, G->self, self->origin + (F_ * ((4000.0f * G->trace_fraction) - xDist)));
	// self.velocity = '0 0 0';
	self.set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// return at;
	return at;
}

// vr_embed_test.qc:177
void VR_ET_CheckTip (int xW)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ET_CheckTip, 5);
	float depth, tipOff, t0;
	// float depth = xW.vr_stick_depth + xW.vr_stick_slide;
	depth = E(xW)->vr_stick_depth + E(xW)->vr_stick_slide;
	// float tipOff = vlen(weaponmuzzle(xW) - xW.vr_stick_at) - depth;
	QSETV(OFS_RETURN, qc::weaponmuzzle(xW));
	tipOff = qbi::vlen(QV(OFS_RETURN) - E(xW)->vr_stick_at) - depth;
	// VR_Test_Check(fabs(tipOff) < 1.5, sprintf("its tip %.1f units past where it went in, as deep as it says (%.1f)", tipOff + depth, depth));
	t0 = qbi::fabs(tipOff) < 1.5f;
	QBUILTIN(qb::sprintf, QSTR(59068, "its tip %.1f units past where it went in, as deep as it says..."), tipOff + depth, depth);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// };
}

// vr_embed_test.qc:184
void VR_ET_Step ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ET_Step, 5);
	float t1 = F(77557); // (read before written on a path: the VM's slot)
	float t5 = F(77561); // (read before written on a path: the VM's slot)
	float t13 = F(77569); // (read before written on a path: the VM's slot)
	float h, t, sagged, bled, ternary_77523, ternary_77524, started, ternary_77526, ternary_77528, ternary_77536, bits, b, bone, takes, ternary_77542, cut, ternary_77545, t0, t2, t8, t17;
	int p, ternary_77515, ternary_77527, ternary_77535, ternary_77539, ternary_77543, ternary_77546;
	glm::vec3 c, out, line, ternary, chestAgain, flat, down, ternary_77532, go, go2, go3, v0;
	// entity p = self;
	p = G->self.ofs ();
	// float h = cVR_OffHand;
	h = 0.0f;
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// if(vr_et_case == 0)
	if (G->vr_et_case == 0.0f)
	{
		// if(vr_et_s == 0)
		if (G->vr_et_s == 0.0f)
		{
			// vr_et_at = VR_ET_FaceWall(220);
			G->vr_et_at = qc::VR_ET_FaceWall(220.0f);
			// vr_et_w = VR_ET_SwordAt(vr_et_at, 80, FALSE);
			G->vr_et_w = Ent (qc::VR_ET_SwordAt(G->vr_et_at, 80.0f, G->cVR_OffHand));
			// VR_ET_To(1);
			qc::VR_ET_To(1.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 1 && VR_ET_Resolved(vr_et_w))
		t0 = G->vr_et_s == 1.0f;
		if (QI(t0))
		{
			F(OFS_RETURN) = qc::VR_ET_Resolved(G->vr_et_w.ofs ());
		}
		if (t0 && F(OFS_RETURN))
		{
			// VR_Test_Check(vr_et_w.vr_stick_kind == AXESTICK_LEVEL && vr_et_w.vr_stick_embed == AXESTICK_POINT, sprintf("a sword point first sticks in the wall (kind %g, how
			t0 = E(G->vr_et_w)->vr_stick_kind == G->TRUE_;
			if (QI(t0))
			{
				t1 = E(G->vr_et_w)->vr_stick_embed == G->TRUE_;
			}
			t0 = t0 && t1;
			QBUILTIN(qb::sprintf, QSTR(59069, "a sword point first sticks in the wall (kind %g, how %g)"), E(G->vr_et_w)->vr_stick_kind, E(G->vr_et_w)->vr_stick_embed);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// VR_ET_CheckTip(vr_et_w);
			qc::VR_ET_CheckTip(G->vr_et_w.ofs ());
			// vr_et_v = 0;
			G->vr_et_v = 0.0f;
			// vr_et_at = vr_et_w.vr_stick_at;
			G->vr_et_at = E(G->vr_et_w)->vr_stick_at;
			// VR_ET_To(2);
			qc::VR_ET_To(2.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 2)
		if (G->vr_et_s == 2.0f)
		{
			// vr_et_v = max(vr_et_v, vr_et_w.vr_stick_sag);
			G->vr_et_v = qbi::max_(G->vr_et_v, E(G->vr_et_w)->vr_stick_sag);
			// if(t > 0.5 && fabs(vr_et_w.vr_stick_sagv) < 0.5) // (settled)
			t0 = t > 0.5f;
			if (QI(t0))
			{
				t1 = qbi::fabs(E(G->vr_et_w)->vr_stick_sagv) < 0.5f;
			}
			if (t0 && t1)
			{
				// float sagged = vr_et_w.vr_stick_sag;
				sagged = E(G->vr_et_w)->vr_stick_sag;
				// VR_Test_Check(sagged > 2 && sagged <= cvar_hget(cvarh_vr_embed_sag_most) + 0.01, sprintf("it sags %.1f degrees (most %g)", sagged, cvar_hget(cvarh_vr_embed_sag_
				t0 = sagged > 2.0f;
				if (QI(t0))
				{
					t1 = qbi::cvar_hget(G->cvarh_vr_embed_sag_most) + 0.00999999978f;
					t1 = sagged <= t1;
				}
				t0 = t0 && t1;
				F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed_sag_most);
				QBUILTIN(qb::sprintf, QSTR(59070, "it sags %.1f degrees (most %g)"), sagged, F(OFS_RETURN));
				qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
				// VR_Test_Check(vr_et_v > sagged + 0.5, sprintf("springing: it went to %.1f degrees first", vr_et_v));
				t0 = G->vr_et_v > (sagged + 0.5f);
				QBUILTIN(qb::sprintf, QSTR(59071, "springing: it went to %.1f degrees first"), G->vr_et_v);
				qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
				// VR_Test_Check(vlen(vr_et_w.vr_stick_at - vr_et_at) < 0.5, "sagging about where it went in");
				qc::VR_Test_Check(float(qbi::vlen(E(G->vr_et_w)->vr_stick_at - G->vr_et_at) < 0.5f), QSTR(59072, "sagging about where it went in"));
				// vector out = vr_et_w.vr_stick_dir * -1;
				out = E(G->vr_et_w)->vr_stick_dir * -1.0f;
				// VR_Test_Check(out_z < 0, sprintf("its hilt lower than where it went in (%.2f)", out_z));
				t0 = out.z < 0.0f;
				QBUILTIN(qb::sprintf, QSTR(59073, "its hilt lower than where it went in (%.2f)"), out.z);
				qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
				// VR_ET_CheckTip(vr_et_w);
				qc::VR_ET_CheckTip(G->vr_et_w.ofs ());
				// traceline(vr_et_w.vr_stick_at + out * 2, vr_et_w.origin, TRUE, vr_et_w);
				QBUILTIN(qb::traceline, E(G->vr_et_w)->vr_stick_at + (out * 2.0f), E(G->vr_et_w)->origin, G->TRUE_, G->vr_et_w);
				// VR_Test_Check(trace_fraction == 1, "its handle out of the wall");
				qc::VR_Test_Check(float(G->trace_fraction == 1.0f), QSTR(59074, "its handle out of the wall"));
				// VR_ET_NextCase();
				qc::VR_ET_NextCase();
			}
			// return;
		}
		return;
	}
	// if(vr_et_case == 1 || vr_et_case == 2)
	if ((G->vr_et_case == 1.0f) || (G->vr_et_case == 2.0f))
	{
		// if(vr_et_s == 0)
		if (G->vr_et_s == 0.0f)
		{
			// vr_et_at = VR_ET_FaceWall(220);
			G->vr_et_at = qc::VR_ET_FaceWall(220.0f);
			// makevectors('0 1 0' * self.v_viewangle_y);
			QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(G->self)->v_viewangle.y);
			// vector line = vr_et_case == 1 ? v_right : v_forward * -1;
			if (G->vr_et_case == 1.0f)
			{
				ternary = G->v_right;
			}
			else
			{
				ternary = G->v_forward * -1.0f;
			}
			line = ternary;
			// vr_et_w = VR_ET_ThrowSword(WID_SWORD, vr_et_at - v_forward * 80, v_forward, line, FALSE);
			G->vr_et_w = Ent (qc::VR_ET_ThrowSword(13.0f, G->vr_et_at - (G->v_forward * 80.0f), G->v_forward, line, G->cVR_OffHand));
			// VR_ET_To(1);
			qc::VR_ET_To(1.0f);
			// return;
			return;
		}
		// else if(VR_ET_Resolved(vr_et_w))
		t0 = qc::VR_ET_Resolved(G->vr_et_w.ofs ()) != 0.0f;
		if (QI(t0))
		{
			// VR_Test_Check(vr_et_w.vr_stick_kind <= 0, sprintf("a sword %s bounces off the wall (kind %g)", vr_et_case == 1 ? "side on" : "by its hilt", vr_et_w.vr_stick_kin
			t0 = E(G->vr_et_w)->vr_stick_kind <= 0.0f;
			if (G->vr_et_case == 1.0f)
			{
				ternary_77515 = QSTR(59076, "side on");
			}
			else
			{
				ternary_77515 = QSTR(59077, "by its hilt");
			}
			QBUILTIN(qb::sprintf, QSTR(59075, "a sword %s bounces off the wall (kind %g)"), ternary_77515, E(G->vr_et_w)->vr_stick_kind);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// VR_ET_NextCase();
			qc::VR_ET_NextCase();
		}
		// return;
		return;
	}
	// if(vr_et_case == 3)
	if (G->vr_et_case == 3.0f)
	{
		// if(vr_et_s == 0)
		if (G->vr_et_s == 0.0f)
		{
			// vr_et_m = VR_ET_Grunt(200);
			G->vr_et_m = Ent (qc::VR_ET_Grunt(200.0f));
			// VR_ET_To(1);
			qc::VR_ET_To(1.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 1 && t > 0.1)
		if ((G->vr_et_s == 1.0f) && (t > 0.100000001f))
		{
			// vr_et_w = VR_ET_SwordAt(VR_ET_Chest(vr_et_m), 72, TRUE);
			QSETV(OFS_PARM0, qc::VR_ET_Chest(G->vr_et_m.ofs ()));
			F(OFS_PARM1) = 72.0f;
			F(OFS_PARM2) = G->TRUE_;
			QCPP_CALL(283817, 3, qct::VR_ET_SwordAt);
			G->vr_et_w = Ent (I(OFS_RETURN));
			// VR_ET_To(2);
			qc::VR_ET_To(2.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 2 && VR_ET_Resolved(vr_et_w))
		t0 = G->vr_et_s == 2.0f;
		if (QI(t0))
		{
			F(OFS_RETURN) = qc::VR_ET_Resolved(G->vr_et_w.ofs ());
		}
		if (t0 && F(OFS_RETURN))
		{
			// VR_Test_Check(VR_AxeStick_InMonster(vr_et_w) && vr_et_w.vr_stick_ent == vr_et_m, sprintf("it sticks in a live body (kind %g)", vr_et_w.vr_stick_kind));
			t0 = qc::VR_AxeStick_InMonster(G->vr_et_w.ofs ());
			t1 = t0 != 0.0f;
			if (QI(t1))
			{
				t1 = E(G->vr_et_w)->vr_stick_ent == G->vr_et_m;
			}
			t0 = t0 && t1;
			QBUILTIN(qb::sprintf, QSTR(59078, "it sticks in a live body (kind %g)"), E(G->vr_et_w)->vr_stick_kind);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// VR_Test_Check(vr_et_m.health < 1000, sprintf("the blow on the way in hurt it (health %g)", vr_et_m.health));
			t0 = E(G->vr_et_m)->health < 1000.0f;
			QBUILTIN(qb::sprintf, QSTR(59079, "the blow on the way in hurt it (health %g)"), E(G->vr_et_m)->health);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// VR_ET_CheckTip(vr_et_w);
			qc::VR_ET_CheckTip(G->vr_et_w.ofs ());
			// vr_et_v = vr_et_m.health;
			G->vr_et_v = E(G->vr_et_m)->health;
			// VR_ET_To(3);
			qc::VR_ET_To(3.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 3 && t >= 1.05)
		t1 = t >= 1.04999995f;
		if ((G->vr_et_s == 3.0f) && t1)
		{
			// float bled = vr_et_v - vr_et_m.health;
			bled = G->vr_et_v - E(G->vr_et_m)->health;
			// VR_Test_Check(bled >= 3 && bled <= 8, sprintf("it bleeds it (%g in a second, the rate %g)", bled, cvar_hget(cvarh_vr_axestick_bleed)));
			t0 = (bled >= 3.0f) && (bled <= 8.0f);
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_axestick_bleed);
			QBUILTIN(qb::sprintf, QSTR(59080, "it bleeds it (%g in a second, the rate %g)"), bled, F(OFS_RETURN));
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// VR_Test_Check(bladewoundage(vr_et_w) > 0, sprintf("the wound runs its blood stream (for %.2f s)", bladewoundage(vr_et_w)));
			t0 = QBUILTINF(qb::bladewoundage, G->vr_et_w) > 0.0f;
			QBUILTIN(qb::bladewoundage, G->vr_et_w);
			QBUILTIN(qb::sprintf, QSTR(59081, "the wound runs its blood stream (for %.2f s)"), F(OFS_RETURN));
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// VR_ET_To(7);
			qc::VR_ET_To(7.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 7 && t > cvar_hget(cvarh_vr_gore_streams_time) * 1.25 + 0.2)
		t0 = G->vr_et_s == 7.0f;
		if (QI(t0))
		{
			t1 = qbi::cvar_hget(G->cvarh_vr_gore_streams_time) * 1.25f;
			t1 = t > (t1 + 0.200000003f);
		}
		if (t0 && t1)
		{
			// VR_Test_Check(bladewoundage(vr_et_w) > cvar_hget(cvarh_vr_gore_streams_time) * 1.25, sprintf("it outlasts any timed one (pouring %.1f s; those at most %.1f s)",
			QBUILTIN(qb::bladewoundage, G->vr_et_w);
			t0 = F(OFS_RETURN);
			t1 = qbi::cvar_hget(G->cvarh_vr_gore_streams_time) * 1.25f;
			t0 = t0 > t1;
			QBUILTIN(qb::bladewoundage, G->vr_et_w);
			t1 = F(OFS_RETURN);
			t2 = qbi::cvar_hget(G->cvarh_vr_gore_streams_time) * 1.25f;
			QBUILTIN(qb::sprintf, QSTR(59082, "it outlasts any timed one (pouring %.1f s; those at most %.1..."), t1, t2);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// VR_AxeStick_Free(vr_et_w, '0 0 0');
			qc::VR_AxeStick_Free(G->vr_et_w.ofs (), glm::vec3(0.0f, 0.0f, 0.0f));
			// VR_ET_To(8);
			qc::VR_ET_To(8.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 8 && t > 0.1)
		if ((G->vr_et_s == 8.0f) && (t > 0.100000001f))
		{
			// VR_Test_Check(bladewoundage(vr_et_w) == 0, sprintf("the blade out, it stops (%.2f s)", bladewoundage(vr_et_w)));
			t0 = QBUILTINF(qb::bladewoundage, G->vr_et_w) == 0.0f;
			QBUILTIN(qb::bladewoundage, G->vr_et_w);
			QBUILTIN(qb::sprintf, QSTR(59083, "the blade out, it stops (%.2f s)"), F(OFS_RETURN));
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// remove(vr_et_w);
			QBUILTIN(qb::remove, G->vr_et_w);
			// vr_et_w = world;
			G->vr_et_w = G->world;
			// VR_ET_To(19);
			qc::VR_ET_To(19.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 19 && t > 0.3)
		if ((G->vr_et_s == 19.0f) && (t > 0.300000012f))
		{
			// vector chestAgain = VR_ET_Chest(vr_et_m);
			chestAgain = qc::VR_ET_Chest(G->vr_et_m.ofs ());
			// vector flat = chestAgain - (self.origin + '0 0 22');
			flat = chestAgain - (E(G->self)->origin + glm::vec3(0.0f, 0.0f, 22.0f));
			// flat_z = 0;
			flat.z = 0.0f;
			// vr_et_w = VR_ET_SwordAt(chestAgain, max(24, min(72, vlen(flat) - 24)), TRUE);
			t0 = qbi::vlen(flat) - 24.0f;
			F(OFS_RETURN) = qbi::min_(72.0f, t0);
			F(OFS_RETURN) = qbi::max_(24.0f, F(OFS_RETURN));
			G->vr_et_w = Ent (qc::VR_ET_SwordAt(chestAgain, F(OFS_RETURN), G->TRUE_));
			// vr_et_at = vr_et_w.origin;
			G->vr_et_at = E(G->vr_et_w)->origin;
			// VR_ET_To(9);
			qc::VR_ET_To(9.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 9 && VR_ET_Resolved(vr_et_w))
		t0 = G->vr_et_s == 9.0f;
		if (QI(t0))
		{
			F(OFS_RETURN) = qc::VR_ET_Resolved(G->vr_et_w.ofs ());
		}
		if (t0 && F(OFS_RETURN))
		{
			// VR_Test_Check(VR_AxeStick_InMonster(vr_et_w) && vr_et_w.vr_stick_ent == vr_et_m, sprintf("it sticks in a live body again (kind %g; you at %v, the body at %v, st
			t0 = qc::VR_AxeStick_InMonster(G->vr_et_w.ofs ());
			t1 = t0 != 0.0f;
			if (QI(t1))
			{
				t1 = E(G->vr_et_w)->vr_stick_ent == G->vr_et_m;
			}
			t0 = t0 && t1;
			// p.origin, vr_et_m.origin, vr_et_m.vr_knockdown, vr_et_at));
			QBUILTIN(qb::sprintf, QSTR(59084, "it sticks in a live body again (kind %g; you at %v, the body..."), E(G->vr_et_w)->vr_stick_kind, E(p)->origin, E(G->vr_et_m)->origin, E(G->vr_et_m)->vr_knockdown, G->vr_et_at);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// VR_ET_To(10);
			qc::VR_ET_To(10.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 10 && t > 0.1)
		t1 = t > 0.100000001f;
		if ((G->vr_et_s == 10.0f) && t1)
		{
			// VR_Test_Check(bladewoundage(vr_et_w) > 0, "that wound runs its own stream");
			qc::VR_Test_Check(float(QBUILTINF(qb::bladewoundage, G->vr_et_w) > 0.0f), QSTR(59085, "that wound runs its own stream"));
			// vr_et_m.health = 1;
			Ent (G->vr_et_m).set (&qfields::health, 1.0f);
			// T_Damage(vr_et_m, p, p, 2);
			qc::T_Damage(G->vr_et_m.ofs (), p, p, 2.0f);
			// VR_Test_Check(vr_et_m.health <= 0 && vr_et_m.modelindex != 0, "the body died whole");
			t0 = E(G->vr_et_m)->health <= 0.0f;
			if (QI(t0))
			{
				t1 = E(G->vr_et_m)->modelindex != 0.0f;
			}
			qc::VR_Test_Check(float(t0 && t1), QSTR(59086, "the body died whole"));
			// VR_ET_To(4);
			qc::VR_ET_To(4.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 4 && t >= 1.2)
		if ((G->vr_et_s == 4.0f) && (t >= 1.20000005f))
		{
			// VR_Test_Check(bladewoundage(vr_et_w) == 0, sprintf("the body dead, it stops though the blade stays in (%.2f s)", bladewoundage(vr_et_w)));
			t0 = QBUILTINF(qb::bladewoundage, G->vr_et_w) == 0.0f;
			QBUILTIN(qb::bladewoundage, G->vr_et_w);
			QBUILTIN(qb::sprintf, QSTR(59087, "the body dead, it stops though the blade stays in (%.2f s)"), F(OFS_RETURN));
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// VR_Test_Check(VR_AxeStick_IsStuck(vr_et_w) && vr_et_w.vr_stick_ent == vr_et_m, sprintf("it stays in the dead body (kind %g, solid %g)", vr_et_w.vr_stick_kind, v
			t0 = qc::VR_AxeStick_IsStuck(G->vr_et_w.ofs ());
			t1 = t0 != 0.0f;
			if (QI(t1))
			{
				t1 = E(G->vr_et_w)->vr_stick_ent == G->vr_et_m;
			}
			t0 = t0 && t1;
			QBUILTIN(qb::sprintf, QSTR(59088, "it stays in the dead body (kind %g, solid %g)"), E(G->vr_et_w)->vr_stick_kind, E(G->vr_et_m)->solid);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// vr_et_v = vr_et_m.health;
			G->vr_et_v = E(G->vr_et_m)->health;
			// vr_et_at = vr_et_w.vr_stick_at;
			G->vr_et_at = E(G->vr_et_w)->vr_stick_at;
			// VR_Test_Check(vlen(vr_et_at - (vr_et_m.absmin + vr_et_m.absmax) * 0.5) < 80, sprintf("riding the body %.0f units from its middle", vlen(vr_et_at - (vr_et_m.absm
			t0 = qbi::vlen(G->vr_et_at - ((E(G->vr_et_m)->absmin + E(G->vr_et_m)->absmax) * 0.5f)) < 80.0f;
			F(OFS_RETURN) = qbi::vlen(G->vr_et_at - ((E(G->vr_et_m)->absmin + E(G->vr_et_m)->absmax) * 0.5f));
			QBUILTIN(qb::sprintf, QSTR(59089, "riding the body %.0f units from its middle"), F(OFS_RETURN));
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// VR_ET_To(5);
			qc::VR_ET_To(5.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 5 && t >= 0.8)
		t1 = t >= 0.800000012f;
		if ((G->vr_et_s == 5.0f) && t1)
		{
			// VR_Test_Check(vr_et_m.health == vr_et_v, sprintf("no more bleeding in a dead body (%g, %g)", vr_et_v, vr_et_m.health));
			t0 = E(G->vr_et_m)->health == G->vr_et_v;
			QBUILTIN(qb::sprintf, QSTR(59090, "no more bleeding in a dead body (%g, %g)"), G->vr_et_v, E(G->vr_et_m)->health);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// T_Damage(vr_et_m, p, p, 5000);
			qc::T_Damage(G->vr_et_m.ofs (), p, p, 5000.0f);
			// VR_ET_To(6);
			qc::VR_ET_To(6.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 6 && (vr_et_w.vr_stick_kind < 0 || t > 1))
		t0 = G->vr_et_s == 6.0f;
		if (QI(t0))
		{
			t1 = (E(G->vr_et_w)->vr_stick_kind < 0.0f) || (t > 1.0f);
		}
		if (t0 && t1)
		{
			// VR_Test_Check(vr_et_w.vr_stick_kind == AXESTICK_OUT, sprintf("the body gibbed: it falls (kind %g)", vr_et_w.vr_stick_kind));
			t0 = E(G->vr_et_w)->vr_stick_kind == G->MGH_HORDE_SQUAD_CAT_ERROR_;
			QBUILTIN(qb::sprintf, QSTR(59091, "the body gibbed: it falls (kind %g)"), E(G->vr_et_w)->vr_stick_kind);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// vr_et_m = world; // (gone by itself)
			G->vr_et_m = G->world;
			// VR_ET_NextCase();
			qc::VR_ET_NextCase();
		}
		// return;
		return;
	}
	// if(vr_et_case == 4)
	if (G->vr_et_case == 4.0f)
	{
		// if(vr_et_s == 0)
		if (G->vr_et_s == 0.0f)
		{
			// vr_et_m = VR_ET_Grunt(200);
			G->vr_et_m = Ent (qc::VR_ET_Grunt(200.0f));
			// VR_ET_To(10);
			qc::VR_ET_To(10.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 10 && t > 0.1)
		t1 = t > 0.100000001f;
		if ((G->vr_et_s == 10.0f) && t1)
		{
			// vr_et_m.health = 1;
			Ent (G->vr_et_m).set (&qfields::health, 1.0f);
			// T_Damage(vr_et_m, p, p, 2);
			qc::T_Damage(G->vr_et_m.ofs (), p, p, 2.0f);
			// VR_ET_To(1);
			qc::VR_ET_To(1.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 1 && vr_et_m.solid == SOLID_NOT_BUT_TOUCHABLE && t >= 1)
		t0 = G->vr_et_s == 1.0f && E(G->vr_et_m)->solid == G->AID_LAVA_NAILS_;
		t1 = t >= 1.0f;
		if (t0 && t1)
		{
			// vr_et_w = VR_ET_SwordAt(VR_ET_Chest(vr_et_m), 72, FALSE);
			QSETV(OFS_PARM0, qc::VR_ET_Chest(G->vr_et_m.ofs ()));
			F(OFS_PARM1) = 72.0f;
			F(OFS_PARM2) = G->cVR_OffHand;
			QCPP_CALL(284158, 3, qct::VR_ET_SwordAt);
			G->vr_et_w = Ent (I(OFS_RETURN));
			// VR_ET_To(2);
			qc::VR_ET_To(2.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 2 && VR_ET_Resolved(vr_et_w))
		t0 = G->vr_et_s == 2.0f;
		if (QI(t0))
		{
			F(OFS_RETURN) = qc::VR_ET_Resolved(G->vr_et_w.ofs ());
		}
		if (t0 && F(OFS_RETURN))
		{
			// VR_Test_Check(VR_AxeStick_InMonster(vr_et_w) && vr_et_w.vr_stick_ent == vr_et_m, sprintf("it sticks in a corpse lying down (kind %g)", vr_et_w.vr_stick_kind));
			t0 = qc::VR_AxeStick_InMonster(G->vr_et_w.ofs ());
			t1 = t0 != 0.0f;
			if (QI(t1))
			{
				t1 = E(G->vr_et_w)->vr_stick_ent == G->vr_et_m;
			}
			t0 = t0 && t1;
			QBUILTIN(qb::sprintf, QSTR(59092, "it sticks in a corpse lying down (kind %g)"), E(G->vr_et_w)->vr_stick_kind);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// localcmd("+graboff\n");
			QBUILTIN(qb::localcmd, QSTR(59093, "+graboff\n"));
			// VR_ET_To(3);
			qc::VR_ET_To(3.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 3 && VR_HandGrabUtil_IsHandGrabbing(p, h))
		t0 = G->vr_et_s == 3.0f;
		if (QI(t0))
		{
			t1 = E(p)->vrbits0;
			t5 = h != G->cVR_OffHand;
			t13 = ((!(!(float)((int)t1 & (int)G->FL_CLIENT_))) * t5) + ((!(!(float)((int)E(p)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (h == G->cVR_OffHand));
		}
		if (t0 && t13)
		{
			// VR_Test_Check(VR_Embed_Grip(vr_et_w, p, h), "a grip on it in a corpse takes hold of it");
			qc::VR_Test_Check(qc::VR_Embed_Grip(G->vr_et_w.ofs (), p, h), QSTR(59094, "a grip on it in a corpse takes hold of it"));
			// VR_Test_Check(VR_Hand_Kind(p, h) == VR_HOLD_EMBED, "the hand holds it for now");
			if (h == G->cVR_OffHand)
			{
				ternary_77523 = E(p)->vr_hold_kind_off;
			}
			else
			{
				ternary_77523 = E(p)->vr_hold_kind_main;
			}
			qc::VR_Test_Check(float(ternary_77523 == G->IID_WETSUIT_), QSTR(59095, "the hand holds it for now"));
			// localcmd("-graboff\n");
			QBUILTIN(qb::localcmd, QSTR(59096, "-graboff\n"));
			// VR_ET_To(4);
			qc::VR_ET_To(4.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 4 && !VR_HandGrabUtil_IsHandGrabbing(p, h) && t > 0.1)
		t0 = G->vr_et_s == 4.0f;
		if (QI(t0))
		{
			t5 = h != G->cVR_OffHand;
			t13 = ((!(!(float)((int)E(p)->vrbits0 & (int)G->FL_CLIENT_))) * t5) + ((!(!(float)((int)E(p)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (h == G->cVR_OffHand));
			t1 = !t13;
		}
		t0 = t0 && t1;
		if (t0 && (t > 0.100000001f))
		{
			// VR_Test_Check(VR_AxeStick_IsStuck(vr_et_w) && VR_Hand_Kind(p, h) == VR_HOLD_NONE, "let go: it stays, the hand free");
			t0 = qc::VR_AxeStick_IsStuck(G->vr_et_w.ofs ());
			t1 = t0 != 0.0f;
			if (QI(t1))
			{
				if (h == G->cVR_OffHand)
				{
					ternary_77524 = E(p)->vr_hold_kind_off;
				}
				else
				{
					ternary_77524 = E(p)->vr_hold_kind_main;
				}
				t1 = ternary_77524 == G->cVR_OffHand;
			}
			qc::VR_Test_Check(float(t0 && t1), QSTR(59097, "let go: it stays, the hand free"));
			// localcmd("+graboff\n");
			QBUILTIN(qb::localcmd, QSTR(59093, "+graboff\n"));
			// VR_ET_To(5);
			qc::VR_ET_To(5.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 5 && VR_HandGrabUtil_IsHandGrabbing(p, h))
		t0 = G->vr_et_s == 5.0f;
		if (QI(t0))
		{
			t5 = h != G->cVR_OffHand;
			t13 = ((!(!(float)((int)E(p)->vrbits0 & (int)G->FL_CLIENT_))) * t5) + ((!(!(float)((int)E(p)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (h == G->cVR_OffHand));
		}
		if (t0 && t13)
		{
			// VR_Embed_Grip(vr_et_w, p, h);
			qc::VR_Embed_Grip(G->vr_et_w.ofs (), p, h);
			// VR_ET_To(6);
			qc::VR_ET_To(6.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 6 && t > 0.15)
		if ((G->vr_et_s == 6.0f) && (t > 0.150000006f))
		{
			// VR_Test_Check(VR_AxeStick_IsStuck(vr_et_w), "a grip alone doesn't take it");
			qc::VR_Test_Check(qc::VR_AxeStick_IsStuck(G->vr_et_w.ofs ()), QSTR(59098, "a grip alone doesn't take it"));
			// vr_et_w.vr_stick_slide = vr_et_w.vr_stick_slide + 4;
			Ent (G->vr_et_w).set (&qfields::vr_stick_slide, E(G->vr_et_w)->vr_stick_slide + 4.0f);
			// vr_et_w.vr_hold_err = 6;
			Ent (G->vr_et_w).set (&qfields::vr_hold_err, 6.0f);
			// vr_et_w.vr_hold_slack = 6;
			Ent (G->vr_et_w).set (&qfields::vr_hold_slack, 6.0f);
			// vr_et_v2 = vr_et_w.vr_stick_slide;
			G->vr_et_v2 = E(G->vr_et_w)->vr_stick_slide;
			// vr_eh_travel = 0;
			G->vr_eh_travel = 0.0f;
			// VR_ET_To(16);
			qc::VR_ET_To(16.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 16 && vr_eh_travel < 6)
		if ((G->vr_et_s == 16.0f) && (G->vr_eh_travel < 6.0f))
		{
			// vr_et_w.vr_hold_lastoff = vr_et_w.vr_hold_lastoff + vr_et_w.vr_stick_dir * 0.5;
			Ent (G->vr_et_w).set (&qfields::vr_hold_lastoff, E(G->vr_et_w)->vr_hold_lastoff + (E(G->vr_et_w)->vr_stick_dir * 0.5f));
			// vr_eh_travel = vr_eh_travel + 0.5;
			G->vr_eh_travel = G->vr_eh_travel + 0.5f;
			// return;
			return;
		}
		// else if(vr_et_s == 16 && t > 0.4)
		if ((G->vr_et_s == 16.0f) && (t > 0.400000006f))
		{
			// VR_Test_Check(VR_AxeStick_IsStuck(vr_et_w) && vr_et_w.vr_stick_slide == vr_et_v2, sprintf("the real hand back to the drawn one moves nothing (%.2f to %.2f, gap 
			t0 = qc::VR_AxeStick_IsStuck(G->vr_et_w.ofs ());
			t1 = t0 != 0.0f;
			if (QI(t1))
			{
				t1 = E(G->vr_et_w)->vr_stick_slide == G->vr_et_v2;
			}
			t0 = t0 && t1;
			QBUILTIN(qb::sprintf, QSTR(59099, "the real hand back to the drawn one moves nothing (%.2f to %..."), G->vr_et_v2, E(G->vr_et_w)->vr_stick_slide, E(G->vr_et_w)->vr_hold_slack);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// vr_eh_in0 = vr_et_w.vr_stick_depth + vr_et_w.vr_stick_slide;
			G->vr_eh_in0 = E(G->vr_et_w)->vr_stick_depth + E(G->vr_et_w)->vr_stick_slide;
			// vr_eh_travel = 0;
			G->vr_eh_travel = 0.0f;
			// vr_eh_sounds = vr_embed_slidesounds;
			G->vr_eh_sounds = G->vr_embed_slidesounds;
			// vr_eh_bloods = vr_embed_slidebloods;
			G->vr_eh_bloods = G->vr_embed_slidebloods;
			// VR_ET_To(7);
			qc::VR_ET_To(7.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 7 && VRGetEntWeapon(p, h) != WID_SWORD && vr_eh_travel < vr_eh_in0 + 12)
		t0 = G->vr_et_s == 7.0f;
		if (QI(t0))
		{
			t5 = ((E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand))) != 13.0f;
		}
		t0 = t0 && t5;
		if (QI(t0))
		{
			t5 = G->vr_eh_travel < (G->vr_eh_in0 + 12.0f);
		}
		if (t0 && t5)
		{
			// vr_et_w.vr_hold_lastoff = vr_et_w.vr_hold_lastoff + vr_et_w.vr_stick_dir * 0.5;
			Ent (G->vr_et_w).set (&qfields::vr_hold_lastoff, E(G->vr_et_w)->vr_hold_lastoff + (E(G->vr_et_w)->vr_stick_dir * 0.5f));
			// vr_eh_travel = vr_eh_travel + 0.5;
			G->vr_eh_travel = G->vr_eh_travel + 0.5f;
			// return;
			return;
		}
		// else if(vr_et_s == 7)
		if (G->vr_et_s == 7.0f)
		{
			// VR_Test_Check(VRGetEntWeapon(p, h) == WID_SWORD, sprintf("pulled: it comes into the hand (holds %g)", VRGetEntWeapon(p, h)));
			t8 = ((E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand))) == 13.0f;
			QBUILTIN(qb::sprintf, QSTR(59100, "pulled: it comes into the hand (holds %g)"), (E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand)));
			qc::VR_Test_Check(t8, QI(F(OFS_RETURN)));
			// VR_Test_Check(vr_eh_travel >= vr_eh_in0, sprintf("out only after a pull as long as it was in: %.1f units for %.1f", vr_eh_travel, vr_eh_in0));
			t8 = G->vr_eh_travel >= G->vr_eh_in0;
			QBUILTIN(qb::sprintf, QSTR(59101, "out only after a pull as long as it was in: %.1f units for %..."), G->vr_eh_travel, G->vr_eh_in0);
			qc::VR_Test_Check(t8, QI(F(OFS_RETURN)));
			// VR_Test_Check(vr_embed_slidesounds > vr_eh_sounds, sprintf("sliding out sounds (%g)", vr_embed_slidesounds - vr_eh_sounds));
			t8 = G->vr_embed_slidesounds > G->vr_eh_sounds;
			QBUILTIN(qb::sprintf, QSTR(59102, "sliding out sounds (%g)"), G->vr_embed_slidesounds - G->vr_eh_sounds);
			qc::VR_Test_Check(t8, QI(F(OFS_RETURN)));
			// VR_Test_Check(vr_embed_slidebloods > vr_eh_bloods, sprintf("sliding out of a corpse spurts blood (%g)", vr_embed_slidebloods - vr_eh_bloods));
			t8 = G->vr_embed_slidebloods > G->vr_eh_bloods;
			QBUILTIN(qb::sprintf, QSTR(59103, "sliding out of a corpse spurts blood (%g)"), G->vr_embed_slidebloods - G->vr_eh_bloods);
			qc::VR_Test_Check(t8, QI(F(OFS_RETURN)));
			// bprint(sprintf("embedpull: %.1f units in, the hand pulled %.1f, %g sounds\n", vr_eh_in0, vr_eh_travel, vr_embed_slidesounds - vr_eh_sounds));
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(59104, "embedpull: %.1f units in, the hand pulled %.1f, %g sounds\n"), G->vr_eh_in0, G->vr_eh_travel, G->vr_embed_slidesounds - G->vr_eh_sounds));
			// localcmd("-graboff\nvr_mock_hand_glide 0\n");
			QBUILTIN(qb::localcmd, QSTR(59105, "-graboff\nvr_mock_hand_glide 0\n"));
			// VR_ET_To(8);
			qc::VR_ET_To(8.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 8 && t > 0.1)
		if ((G->vr_et_s == 8.0f) && (t > 0.100000001f))
		{
			// VR_ET_NextCase();
			qc::VR_ET_NextCase();
		}
		// return;
		return;
	}
	// if(vr_et_case == 5 || vr_et_case == 6)
	if ((G->vr_et_case == 5.0f) || (G->vr_et_case == 6.0f))
	{
		// if(vr_et_s == 0)
		if (G->vr_et_s == 0.0f)
		{
			// vr_et_m = VR_ET_Grunt(200);
			G->vr_et_m = Ent (qc::VR_ET_Grunt(200.0f));
			// VR_ET_To(1);
			qc::VR_ET_To(1.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 1 && t > 0.1)
		t13 = t > 0.100000001f;
		if ((G->vr_et_s == 1.0f) && t13)
		{
			// makevectors('0 1 0' * p.v_viewangle_y);
			QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->v_viewangle.y);
			// float started = vr_et_case == 5 ? VR_Knockdown_Start(vr_et_m) : VR_Knockdown_Stagger(vr_et_m, v_forward, 1, 0.5);
			if (G->vr_et_case == 5.0f)
			{
				t8 = qc::VR_Knockdown_Start(G->vr_et_m.ofs ());
				ternary_77526 = t8;
			}
			else
			{
				ternary_77526 = qc::VR_Knockdown_Stagger(G->vr_et_m.ofs (), G->v_forward, 1.0f, 0.5f);
			}
			started = ternary_77526;
			// VR_Test_Check(started, vr_et_case == 5 ? "knocked down" : "staggering as a ragdoll");
			if (G->vr_et_case == 5.0f)
			{
				ternary_77527 = QSTR(58549, "knocked down");
			}
			else
			{
				ternary_77527 = QSTR(59106, "staggering as a ragdoll");
			}
			qc::VR_Test_Check(started, ternary_77527);
			// VR_ET_To(2);
			qc::VR_ET_To(2.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 2 && t > (vr_et_case == 5 ? 0.8 : 0.1))
		t8 = G->vr_et_s == 2.0f;
		if (QI(t8))
		{
			if (G->vr_et_case == 5.0f)
			{
				ternary_77528 = 0.800000012f;
			}
			else
			{
				ternary_77528 = 0.100000001f;
			}
			t13 = t > ternary_77528;
		}
		if (t8 && t13)
		{
			// c = VR_ET_Chest(vr_et_m);
			c = qc::VR_ET_Chest(G->vr_et_m.ofs ());
			// vector down = c - (p.origin + '0 0 22');
			down = c - (E(p)->origin + glm::vec3(0.0f, 0.0f, 22.0f));
			// down_z = 0;
			down.z = 0.0f;
			// down = normalize(normalize(down) + (vr_et_case == 5 ? '0 0 -1' : '0 0 0'));
			QSETV(OFS_RETURN, qbi::normalize(down));
			v0 = QV(OFS_RETURN);
			if (G->vr_et_case == 5.0f)
			{
				ternary_77532 = glm::vec3(0.0f, 0.0f, -1.0f);
			}
			else
			{
				ternary_77532 = glm::vec3(0.0f, 0.0f, 0.0f);
			}
			down = qbi::normalize(v0 + ternary_77532);
			// vr_et_w = VR_ET_ThrowSword(WID_SWORD, c - down * 64, down, down, TRUE);
			G->vr_et_w = Ent (qc::VR_ET_ThrowSword(13.0f, c - (down * 64.0f), down, down, G->TRUE_));
			// VR_ET_To(3);
			qc::VR_ET_To(3.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 3 && VR_ET_Resolved(vr_et_w))
		t8 = G->vr_et_s == 3.0f;
		if (QI(t8))
		{
			F(OFS_RETURN) = qc::VR_ET_Resolved(G->vr_et_w.ofs ());
		}
		if (t8 && F(OFS_RETURN))
		{
			// VR_Test_Check(VR_AxeStick_InMonster(vr_et_w) && vr_et_w.vr_stick_ent == vr_et_m, sprintf("it sticks in %s (kind %g, solid %g)", vr_et_case == 5 ? "a knocked dow
			t8 = qc::VR_AxeStick_InMonster(G->vr_et_w.ofs ());
			t13 = t8 != 0.0f;
			if (QI(t13))
			{
				t13 = E(G->vr_et_w)->vr_stick_ent == G->vr_et_m;
			}
			t8 = t8 && t13;
			if (G->vr_et_case == 5.0f)
			{
				ternary_77535 = QSTR(59108, "a knocked down body");
			}
			else
			{
				ternary_77535 = QSTR(59109, "an active ragdoll");
			}
			QBUILTIN(qb::sprintf, QSTR(59107, "it sticks in %s (kind %g, solid %g)"), ternary_77535, E(G->vr_et_w)->vr_stick_kind, E(G->vr_et_m)->solid);
			qc::VR_Test_Check(t8, QI(F(OFS_RETURN)));
			// vr_et_v = vr_et_m.health;
			G->vr_et_v = E(G->vr_et_m)->health;
			// vr_et_at = vr_et_w.vr_stick_at;
			G->vr_et_at = E(G->vr_et_w)->vr_stick_at;
			// VR_ET_To(4);
			qc::VR_ET_To(4.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 4 && t >= 0.6)
		if ((G->vr_et_s == 4.0f) && (t >= 0.600000024f))
		{
			// VR_Test_Check(vr_et_m.health < vr_et_v, sprintf("alive: it bleeds (%g to %g)", vr_et_v, vr_et_m.health));
			t8 = E(G->vr_et_m)->health < G->vr_et_v;
			QBUILTIN(qb::sprintf, QSTR(59110, "alive: it bleeds (%g to %g)"), G->vr_et_v, E(G->vr_et_m)->health);
			qc::VR_Test_Check(t8, QI(F(OFS_RETURN)));
			// VR_Test_Check(vlen(vr_et_w.vr_stick_at - (vr_et_m.absmin + vr_et_m.absmax) * 0.5) < 96, "it rides the body");
			qc::VR_Test_Check(float(qbi::vlen(E(G->vr_et_w)->vr_stick_at - ((E(G->vr_et_m)->absmin + E(G->vr_et_m)->absmax) * 0.5f)) < 96.0f), QSTR(59111, "it rides the body"));
			// VR_ET_NextCase();
			qc::VR_ET_NextCase();
		}
		// return;
		return;
	}
	// if(vr_et_case == 7 || vr_et_case == 8)
	if ((G->vr_et_case == 7.0f) || (G->vr_et_case == 8.0f))
	{
		// if(vr_et_s == 0)
		if (G->vr_et_s == 0.0f)
		{
			// vr_et_m = VR_ET_Grunt(200);
			G->vr_et_m = Ent (qc::VR_ET_Grunt(200.0f));
			// vr_et_v2 = 0;
			G->vr_et_v2 = 0.0f;
			// VR_ET_To(1);
			qc::VR_ET_To(1.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 1 && t > 0.1)
		t13 = t > 0.100000001f;
		if ((G->vr_et_s == 1.0f) && t13)
		{
			// vr_et_v = vr_et_case == 8 ? ragdolllimbs(vr_et_m, 3) : -1;
			if (G->vr_et_case == 8.0f)
			{
				t8 = QBUILTINF(qb::ragdolllimbs, G->vr_et_m, 3.0f);
				ternary_77536 = t8;
			}
			else
			{
				ternary_77536 = -1.0f;
			}
			G->vr_et_v = ternary_77536;
			// if(vr_et_case == 7)
			if (G->vr_et_case == 7.0f)
			{
				// float bits = ragdolllimbs(vr_et_m, 0);
				bits = QBUILTINF(qb::ragdolllimbs, G->vr_et_m, 0.0f);
				// for(float b = vr_et_v2 + 1; b < VR_LIMB_JOINTS && vr_et_v < 0; b++)
				b = G->vr_et_v2 + 1.0f;
				for (;;)
				{
					frame.loop (4);
					if (!((b < 24.0f) && (G->vr_et_v < 0.0f))) break;
					// if(bits & VR_AgArmor_Bit(b))
					t8 = (float)((int)bits & (int)qc::VR_AgArmor_Bit(b));
					if (t8 != 0.0f)
					{
						// vr_et_v = b;
						G->vr_et_v = b;
					}
					// }
					b = b + 1.0f;
				}
				// vr_et_v2 = vr_et_v;
				G->vr_et_v2 = G->vr_et_v;
			}
			// if(vr_et_v < 0)
			if (G->vr_et_v < 0.0f)
			{
				// VR_Test_Check(FALSE, sprintf("a %s to aim at", vr_et_case == 8 ? "head" : "limb"));
				if (G->vr_et_case == 8.0f)
				{
					ternary_77539 = QSTR(57789, "head");
				}
				else
				{
					ternary_77539 = QSTR(58042, "limb");
				}
				QBUILTIN(qb::sprintf, QSTR(59112, "a %s to aim at"), ternary_77539);
				qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
				// VR_ET_NextCase();
				qc::VR_ET_NextCase();
				// return;
				return;
			}
			// vr_et_w = VR_ET_SwordAt(limbplace(vr_et_m, vr_et_v, 3), 64, FALSE);
			QSETV(OFS_PARM0, QBUILTINV(qb::limbplace, G->vr_et_m, G->vr_et_v, 3.0f));
			F(OFS_PARM1) = 64.0f;
			F(OFS_PARM2) = G->cVR_OffHand;
			QCPP_CALL(284651, 3, qct::VR_ET_SwordAt);
			G->vr_et_w = Ent (I(OFS_RETURN));
			// VR_ET_To(2);
			qc::VR_ET_To(2.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 2 && VR_ET_Resolved(vr_et_w))
		t8 = G->vr_et_s == 2.0f;
		if (QI(t8))
		{
			F(OFS_RETURN) = qc::VR_ET_Resolved(G->vr_et_w.ofs ());
		}
		if (t8 && F(OFS_RETURN))
		{
			// float bone = ragdolllimb(vr_et_m, vr_et_w.vr_stick_at);
			bone = QBUILTINF(qb::ragdolllimb, G->vr_et_m, E(G->vr_et_w)->vr_stick_at);
			// float takes = vr_et_case == 8 ? ragdolllimbs(vr_et_m, 1) : ragdolllimbs(vr_et_m, 4, bone);
			if (G->vr_et_case == 8.0f)
			{
				t8 = QBUILTINF(qb::ragdolllimbs, G->vr_et_m, 1.0f);
				ternary_77542 = t8;
			}
			else
			{
				ternary_77542 = QBUILTINF(qb::ragdolllimbs, G->vr_et_m, 4.0f, bone);
			}
			takes = ternary_77542;
			// if(vr_et_case == 7 && (!VR_AxeStick_InMonster(vr_et_w) || bone < 0 || !(takes & VR_AgArmor_Bit(bone))) && vr_et_v < VR_LIMB_JOINTS - 1)
			t8 = G->vr_et_case == 7.0f;
			if (QI(t8))
			{
				t13 = !qc::VR_AxeStick_InMonster(G->vr_et_w.ofs ());
				t17 = bone < 0.0f;
				t13 = t13 || t17;
				if (!QI(t13))
				{
					t17 = (float)((int)takes & (int)qc::VR_AgArmor_Bit(bone));
					t17 = !t17;
				}
				t13 = t13 || t17;
			}
			t8 = t8 && t13;
			if (t8 && (G->vr_et_v < 23.0f))
			{
				// remove(vr_et_w);
				QBUILTIN(qb::remove, G->vr_et_w);
				// VR_ET_To(1);
				qc::VR_ET_To(1.0f);
				// return;
				return;
			}
			// VR_Test_Check(VR_AxeStick_InMonster(vr_et_w) && bone >= 0 && (takes & VR_AgArmor_Bit(bone)), sprintf("it sticks in that %s (kind %g, bone %g, aimed %g)", vr_et_
			t8 = qc::VR_AxeStick_InMonster(G->vr_et_w.ofs ());
			t13 = bone >= 0.0f;
			t8 = t8 && t13;
			if (QI(t8))
			{
				t13 = (float)((int)takes & (int)qc::VR_AgArmor_Bit(bone));
			}
			t8 = t8 && t13;
			if (G->vr_et_case == 8.0f)
			{
				ternary_77543 = QSTR(57789, "head");
			}
			else
			{
				ternary_77543 = QSTR(58042, "limb");
			}
			QBUILTIN(qb::sprintf, QSTR(59113, "it sticks in that %s (kind %g, bone %g, aimed %g)"), ternary_77543, E(G->vr_et_w)->vr_stick_kind, bone, G->vr_et_v);
			qc::VR_Test_Check(t8, QI(F(OFS_RETURN)));
			// vr_et_v2 = bone;
			G->vr_et_v2 = bone;
			// VR_ET_To(3);
			qc::VR_ET_To(3.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 3)
		if (G->vr_et_s == 3.0f)
		{
			// vr_et_m.health = 1;
			Ent (G->vr_et_m).set (&qfields::health, 1.0f);
			// T_Damage(vr_et_m, p, p, 2);
			qc::T_Damage(G->vr_et_m.ofs (), p, p, 2.0f);
			// makevectors('0 1 0' * p.v_viewangle_y);
			QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->v_viewangle.y);
			// float cut = vr_et_case == 8 ? VR_Decap_Cut(vr_et_m, p, v_forward * 200, QVR_DECAP_THROWN) : VR_Limb_Cut(vr_et_m, p, v_forward * 200, QVR_DECAP_THROWN, vr_et_v2,
			if (G->vr_et_case == 8.0f)
			{
				t8 = qc::VR_Decap_Cut(G->vr_et_m.ofs (), p, G->v_forward * 200.0f, G->VR_ATT_DAGGER_);
				ternary_77545 = t8;
			}
			else
			{
				ternary_77545 = qc::VR_Limb_Cut(G->vr_et_m.ofs (), p, G->v_forward * 200.0f, G->VR_ATT_DAGGER_, G->vr_et_v2, G->cVR_OffHand);
			}
			cut = ternary_77545;
			// VR_Test_Check(cut, vr_et_case == 8 ? "the head is cut off" : "the limb is cut off");
			if (G->vr_et_case == 8.0f)
			{
				ternary_77546 = QSTR(59114, "the head is cut off");
			}
			else
			{
				ternary_77546 = QSTR(59115, "the limb is cut off");
			}
			qc::VR_Test_Check(cut, ternary_77546);
			// VR_ET_To(4);
			qc::VR_ET_To(4.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 4 && (vr_et_w.vr_stick_kind < 0 || t > 0.5))
		t8 = G->vr_et_s == 4.0f;
		if (QI(t8))
		{
			t13 = (E(G->vr_et_w)->vr_stick_kind < 0.0f) || (t > 0.5f);
		}
		if (t8 && t13)
		{
			// VR_Test_Check(vr_et_w.vr_stick_kind == AXESTICK_OUT, sprintf("what was stuck in it falls (kind %g)", vr_et_w.vr_stick_kind));
			t8 = E(G->vr_et_w)->vr_stick_kind == G->MGH_HORDE_SQUAD_CAT_ERROR_;
			QBUILTIN(qb::sprintf, QSTR(59116, "what was stuck in it falls (kind %g)"), E(G->vr_et_w)->vr_stick_kind);
			qc::VR_Test_Check(t8, QI(F(OFS_RETURN)));
			// VR_ET_NextCase();
			qc::VR_ET_NextCase();
		}
		// return;
		return;
	}
	// if(vr_et_case == 9)
	if (G->vr_et_case == 9.0f)
	{
		// if(vr_et_s == 0)
		if (G->vr_et_s == 0.0f)
		{
			// vr_et_m = VR_ET_Grunt(200);
			G->vr_et_m = Ent (qc::VR_ET_Grunt(200.0f));
			// VR_AgArmor_Give(vr_et_m, 1, 1023);
			qc::VR_AgArmor_Give(G->vr_et_m.ofs (), 1.0f, 1023.0f);
			// vr_et_v2 = -1;
			G->vr_et_v2 = -1.0f;
			// VR_ET_To(1);
			qc::VR_ET_To(1.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 1 && t > 0.1)
		if ((G->vr_et_s == 1.0f) && (t > 0.100000001f))
		{
			// vr_et_v2 = vr_et_v2 + 1;
			G->vr_et_v2 = G->vr_et_v2 + 1.0f;
			// vr_et_v = vr_ar_fx_sparks;
			G->vr_et_v = G->vr_ar_fx_sparks;
			// vr_et_at = limbpiece(vr_et_m, vr_et_v2, 10);
			G->vr_et_at = QBUILTINV(qb::limbpiece, G->vr_et_m, G->vr_et_v2, 10.0f);
			// vr_et_w = VR_ET_SwordAt(vr_et_at, 72, FALSE);
			G->vr_et_w = Ent (qc::VR_ET_SwordAt(G->vr_et_at, 72.0f, G->cVR_OffHand));
			// VR_ET_To(2);
			qc::VR_ET_To(2.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 2 && VR_ET_Resolved(vr_et_w))
		t8 = G->vr_et_s == 2.0f;
		if (QI(t8))
		{
			F(OFS_RETURN) = qc::VR_ET_Resolved(G->vr_et_w.ofs ());
		}
		if (t8 && F(OFS_RETURN))
		{
			// if(vr_ar_fx_sparks == vr_et_v && vr_et_v2 < VR_AR_PIECES - 1)
			if ((G->vr_ar_fx_sparks == G->vr_et_v) && (G->vr_et_v2 < 9.0f))
			{
				// remove(vr_et_w);
				QBUILTIN(qb::remove, G->vr_et_w);
				// VR_ET_To(1);
				qc::VR_ET_To(1.0f);
				// return;
				return;
			}
			// VR_Test_Check(vr_et_w.vr_stick_kind <= 0, sprintf("an unbroken plate stops it (kind %g, plate %g)", vr_et_w.vr_stick_kind, vr_et_v2));
			t8 = E(G->vr_et_w)->vr_stick_kind <= 0.0f;
			QBUILTIN(qb::sprintf, QSTR(59117, "an unbroken plate stops it (kind %g, plate %g)"), E(G->vr_et_w)->vr_stick_kind, G->vr_et_v2);
			qc::VR_Test_Check(t8, QI(F(OFS_RETURN)));
			// VR_Test_Check(vr_ar_fx_sparks > vr_et_v, sprintf("with a spark (%g)", vr_ar_fx_sparks - vr_et_v));
			t8 = G->vr_ar_fx_sparks > G->vr_et_v;
			QBUILTIN(qb::sprintf, QSTR(59118, "with a spark (%g)"), G->vr_ar_fx_sparks - G->vr_et_v);
			qc::VR_Test_Check(t8, QI(F(OFS_RETURN)));
			// remove(vr_et_w);
			QBUILTIN(qb::remove, G->vr_et_w);
			// vr_et_m.vr_ar_mask = 0; // (the plates broken)
			Ent (G->vr_et_m).set (&qfields::vr_ar_mask, 0.0f);
			// vr_et_w = VR_ET_SwordAt(vr_et_at, 72, FALSE);
			G->vr_et_w = Ent (qc::VR_ET_SwordAt(G->vr_et_at, 72.0f, G->cVR_OffHand));
			// VR_ET_To(3);
			qc::VR_ET_To(3.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 3 && VR_ET_Resolved(vr_et_w))
		t8 = G->vr_et_s == 3.0f;
		if (QI(t8))
		{
			F(OFS_RETURN) = qc::VR_ET_Resolved(G->vr_et_w.ofs ());
		}
		if (t8 && F(OFS_RETURN))
		{
			// VR_Test_Check(VR_AxeStick_InMonster(vr_et_w), sprintf("the plate broken: it sticks there (kind %g)", vr_et_w.vr_stick_kind));
			F(OFS_RETURN) = qc::VR_AxeStick_InMonster(G->vr_et_w.ofs ());
			t8 = F(OFS_RETURN);
			QBUILTIN(qb::sprintf, QSTR(59119, "the plate broken: it sticks there (kind %g)"), E(G->vr_et_w)->vr_stick_kind);
			qc::VR_Test_Check(t8, QI(F(OFS_RETURN)));
			// VR_ET_NextCase();
			qc::VR_ET_NextCase();
		}
		// return;
		return;
	}
	// if(vr_et_case == 10)
	if (G->vr_et_case == 10.0f)
	{
		// if(vr_et_s == 0)
		if (G->vr_et_s == 0.0f)
		{
			// vr_et_at = VR_ET_FaceWall(220);
			G->vr_et_at = qc::VR_ET_FaceWall(220.0f);
			// vr_et_w = VR_ET_SwordAt(vr_et_at, 80, FALSE);
			G->vr_et_w = Ent (qc::VR_ET_SwordAt(G->vr_et_at, 80.0f, G->cVR_OffHand));
			// VR_ET_To(1);
			qc::VR_ET_To(1.0f);
			// return;
			return;
		}
		// else if(VR_ET_Resolved(vr_et_w))
		t8 = qc::VR_ET_Resolved(G->vr_et_w.ofs ()) != 0.0f;
		if (QI(t8))
		{
			// vr_et_w.weaponinst.vr_enemy_drop = 1;
			Ent (E(G->vr_et_w)->weaponinst).set (&qfields::vr_enemy_drop, 1.0f);
			// VR_Test_Check(VR_AxeStick_Kept(vr_et_w), "a stuck blade is kept from armed enemies");
			qc::VR_Test_Check(qc::VR_AxeStick_Kept(G->vr_et_w.ofs ()), QSTR(59120, "a stuck blade is kept from armed enemies"));
			// VR_Test_Check(!VR_EnemyWeapons_Counted(vr_et_w), "and from the drop cap");
			qc::VR_Test_Check(float(!qc::VR_EnemyWeapons_Counted(G->vr_et_w.ofs ())), QSTR(59121, "and from the drop cap"));
			// vr_et_w.weaponinst.vr_enemy_drop = 0;
			Ent (E(G->vr_et_w)->weaponinst).set (&qfields::vr_enemy_drop, 0.0f);
			// VR_ET_NextCase();
			qc::VR_ET_NextCase();
		}
		// return;
		return;
	}
	// if(vr_et_case == 11)
	if (G->vr_et_case == 11.0f)
	{
		// if(vr_et_s == 0)
		if (G->vr_et_s == 0.0f)
		{
			// vr_et_m = VR_ET_Grunt(200);
			G->vr_et_m = Ent (qc::VR_ET_Grunt(200.0f));
			// VR_ET_To(1);
			qc::VR_ET_To(1.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 1 && t > 0.1)
		if ((G->vr_et_s == 1.0f) && (t > 0.100000001f))
		{
			// c = VR_ET_Chest(vr_et_m);
			c = qc::VR_ET_Chest(G->vr_et_m.ofs ());
			// vector go = normalize(c - (p.origin + '0 0 22'));
			go = qbi::normalize(c - (E(p)->origin + glm::vec3(0.0f, 0.0f, 22.0f)));
			// vr_et_w = VR_ET_ThrowAxe(c - go * 64, go, FALSE);
			G->vr_et_w = Ent (qc::VR_ET_ThrowAxe(c - (go * 64.0f), go, G->cVR_OffHand));
			// VR_ET_To(2);
			qc::VR_ET_To(2.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 2 && VR_ET_Resolved(vr_et_w))
		t8 = G->vr_et_s == 2.0f;
		if (QI(t8))
		{
			F(OFS_RETURN) = qc::VR_ET_Resolved(G->vr_et_w.ofs ());
		}
		if (t8 && F(OFS_RETURN))
		{
			// VR_Test_Check(VR_AxeStick_InMonster(vr_et_w) && vr_et_w.vr_stick_embed == AXESTICK_EDGE, sprintf("an axe sticks by its edge (kind %g, how %g)", vr_et_w.vr_stick
			t8 = qc::VR_AxeStick_InMonster(G->vr_et_w.ofs ());
			t13 = t8 != 0.0f;
			if (QI(t13))
			{
				t13 = E(G->vr_et_w)->vr_stick_embed == G->VR_ATT_DAGGER_;
			}
			t8 = t8 && t13;
			QBUILTIN(qb::sprintf, QSTR(59122, "an axe sticks by its edge (kind %g, how %g)"), E(G->vr_et_w)->vr_stick_kind, E(G->vr_et_w)->vr_stick_embed);
			qc::VR_Test_Check(t8, QI(F(OFS_RETURN)));
			// vr_et_m.health = 1;
			Ent (G->vr_et_m).set (&qfields::health, 1.0f);
			// T_Damage(vr_et_m, p, p, 2);
			qc::T_Damage(G->vr_et_m.ofs (), p, p, 2.0f);
			// VR_ET_To(3);
			qc::VR_ET_To(3.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 3 && t >= 0.6)
		if ((G->vr_et_s == 3.0f) && (t >= 0.600000024f))
		{
			// VR_Test_Check(VR_AxeStick_IsStuck(vr_et_w), sprintf("and stays in the dead body (kind %g)", vr_et_w.vr_stick_kind));
			F(OFS_RETURN) = qc::VR_AxeStick_IsStuck(G->vr_et_w.ofs ());
			t8 = F(OFS_RETURN);
			QBUILTIN(qb::sprintf, QSTR(59123, "and stays in the dead body (kind %g)"), E(G->vr_et_w)->vr_stick_kind);
			qc::VR_Test_Check(t8, QI(F(OFS_RETURN)));
			// VR_ET_NextCase();
			qc::VR_ET_NextCase();
		}
		// return;
		return;
	}
	// if(vr_et_case == 12 && vr_et_v2 != 99)
	if ((G->vr_et_case == 12.0f) && (G->vr_et_v2 != 99.0f))
	{
		// if(vr_et_s == 0)
		if (G->vr_et_s == 0.0f)
		{
			// vr_et_at = VR_ET_FaceWall(220);
			G->vr_et_at = qc::VR_ET_FaceWall(220.0f);
			// makevectors('0 1 0' * self.v_viewangle_y);
			QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(G->self)->v_viewangle.y);
			// vr_et_w = VR_ET_ThrowSword(WID_CROWBAR, vr_et_at - v_forward * 80, v_forward, v_forward, FALSE);
			G->vr_et_w = Ent (qc::VR_ET_ThrowSword(17.0f, G->vr_et_at - (G->v_forward * 80.0f), G->v_forward, G->v_forward, G->cVR_OffHand));
			// vr_et_w2 = VR_ET_ThrowSword(WID_CHAINSAW, vr_et_at + v_right * 40 - v_forward * 80, v_forward, v_forward, FALSE);
			v0 = (G->vr_et_at + (G->v_right * 40.0f)) - (G->v_forward * 80.0f);
			G->vr_et_w2 = Ent (qc::VR_ET_ThrowSword(14.0f, v0, G->v_forward, G->v_forward, G->cVR_OffHand));
			// VR_ET_To(1);
			qc::VR_ET_To(1.0f);
			// return;
			return;
		}
		// else if(VR_ET_Resolved(vr_et_w) && VR_ET_Resolved(vr_et_w2))
		t8 = qc::VR_ET_Resolved(G->vr_et_w.ofs ());
		t13 = t8 != 0.0f;
		if (QI(t13))
		{
			F(OFS_RETURN) = qc::VR_ET_Resolved(G->vr_et_w2.ofs ());
		}
		if (t8 && F(OFS_RETURN))
		{
			// VR_Test_Check(vr_et_w.vr_stick_kind <= 0 && vr_et_w2.vr_stick_kind <= 0, sprintf("a crowbar and a chainsaw never stick (%g, %g)", vr_et_w.vr_stick_kind, vr_et_w
			t8 = E(G->vr_et_w)->vr_stick_kind <= 0.0f;
			if (QI(t8))
			{
				t13 = E(G->vr_et_w2)->vr_stick_kind <= 0.0f;
			}
			t8 = t8 && t13;
			QBUILTIN(qb::sprintf, QSTR(59124, "a crowbar and a chainsaw never stick (%g, %g)"), E(G->vr_et_w)->vr_stick_kind, E(G->vr_et_w2)->vr_stick_kind);
			qc::VR_Test_Check(t8, QI(F(OFS_RETURN)));
			// VR_ET_Clean();
			qc::VR_ET_Clean();
			// vr_et_v2 = 99;
			G->vr_et_v2 = 99.0f;
			// VR_ET_To(0);
			qc::VR_ET_To(0.0f);
		}
		// return;
		return;
	}
	// if(vr_et_case == 12)
	if (G->vr_et_case == 12.0f)
	{
		// if(vr_et_s == 0)
		if (G->vr_et_s == 0.0f)
		{
			// cvar_set("vr_embed", "0");
			QBUILTIN(qb::cvar_set, QSTR(51991, "vr_embed"), QSTR(53525, "0"));
			// vr_et_at = VR_ET_FaceWall(220);
			G->vr_et_at = qc::VR_ET_FaceWall(220.0f);
			// vr_et_w = VR_ET_SwordAt(vr_et_at, 80, FALSE);
			G->vr_et_w = Ent (qc::VR_ET_SwordAt(G->vr_et_at, 80.0f, G->cVR_OffHand));
			// VR_ET_To(1);
			qc::VR_ET_To(1.0f);
			// return;
			return;
		}
		// else if(VR_ET_Resolved(vr_et_w))
		t8 = qc::VR_ET_Resolved(G->vr_et_w.ofs ()) != 0.0f;
		if (QI(t8))
		{
			// VR_Test_Check(vr_et_w.vr_stick_kind == 0, sprintf("vr_embed 0: a sword doesn't stick (kind %g)", vr_et_w.vr_stick_kind));
			t8 = E(G->vr_et_w)->vr_stick_kind == 0.0f;
			QBUILTIN(qb::sprintf, QSTR(59125, "vr_embed 0: a sword doesn't stick (kind %g)"), E(G->vr_et_w)->vr_stick_kind);
			qc::VR_Test_Check(t8, QI(F(OFS_RETURN)));
			// VR_ET_NextCase();
			qc::VR_ET_NextCase();
		}
		// return;
		return;
	}
	// if(vr_et_case == 13)
	if (G->vr_et_case == 13.0f)
	{
		// if(vr_et_s == 0)
		if (G->vr_et_s == 0.0f)
		{
			// vr_et_m = VR_ET_Grunt(200);
			G->vr_et_m = Ent (qc::VR_ET_Grunt(200.0f));
			// VR_ET_To(1);
			qc::VR_ET_To(1.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 1 && t > 0.1)
		t13 = t > 0.100000001f;
		if ((G->vr_et_s == 1.0f) && t13)
		{
			// c = VR_ET_Chest(vr_et_m);
			c = qc::VR_ET_Chest(G->vr_et_m.ofs ());
			// vector go2 = normalize(c - (p.origin + '0 0 22'));
			go2 = qbi::normalize(c - (E(p)->origin + glm::vec3(0.0f, 0.0f, 22.0f)));
			// vr_et_w = VR_ET_ThrowAxe(c - go2 * 64, go2, FALSE);
			G->vr_et_w = Ent (qc::VR_ET_ThrowAxe(c - (go2 * 64.0f), go2, G->cVR_OffHand));
			// VR_ET_To(2);
			qc::VR_ET_To(2.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 2 && VR_ET_Resolved(vr_et_w))
		t8 = G->vr_et_s == 2.0f;
		if (QI(t8))
		{
			F(OFS_RETURN) = qc::VR_ET_Resolved(G->vr_et_w.ofs ());
		}
		if (t8 && F(OFS_RETURN))
		{
			// VR_Test_Check(VR_AxeStick_InMonster(vr_et_w), sprintf("vr_embed 0: an axe sticks in a body (kind %g)", vr_et_w.vr_stick_kind));
			F(OFS_RETURN) = qc::VR_AxeStick_InMonster(G->vr_et_w.ofs ());
			t8 = F(OFS_RETURN);
			QBUILTIN(qb::sprintf, QSTR(59126, "vr_embed 0: an axe sticks in a body (kind %g)"), E(G->vr_et_w)->vr_stick_kind);
			qc::VR_Test_Check(t8, QI(F(OFS_RETURN)));
			// vr_et_m.health = 1;
			Ent (G->vr_et_m).set (&qfields::health, 1.0f);
			// T_Damage(vr_et_m, p, p, 2);
			qc::T_Damage(G->vr_et_m.ofs (), p, p, 2.0f);
			// VR_ET_To(3);
			qc::VR_ET_To(3.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 3 && (vr_et_w.vr_stick_kind < 0 || t > 0.5))
		t8 = G->vr_et_s == 3.0f;
		if (QI(t8))
		{
			t13 = (E(G->vr_et_w)->vr_stick_kind < 0.0f) || (t > 0.5f);
		}
		if (t8 && t13)
		{
			// VR_Test_Check(vr_et_w.vr_stick_kind == AXESTICK_OUT, sprintf("and falls out as the body dies (kind %g)", vr_et_w.vr_stick_kind));
			t8 = E(G->vr_et_w)->vr_stick_kind == G->MGH_HORDE_SQUAD_CAT_ERROR_;
			QBUILTIN(qb::sprintf, QSTR(59127, "and falls out as the body dies (kind %g)"), E(G->vr_et_w)->vr_stick_kind);
			qc::VR_Test_Check(t8, QI(F(OFS_RETURN)));
			// VR_ET_NextCase();
			qc::VR_ET_NextCase();
		}
		// return;
		return;
	}
	// if(vr_et_case == 14)
	if (G->vr_et_case == 14.0f)
	{
		// if(vr_et_s == 0)
		if (G->vr_et_s == 0.0f)
		{
			// vr_et_m = VR_ET_Grunt(200);
			G->vr_et_m = Ent (qc::VR_ET_Grunt(200.0f));
			// VR_ET_To(10);
			qc::VR_ET_To(10.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 10 && t > 0.1)
		t13 = t > 0.100000001f;
		if ((G->vr_et_s == 10.0f) && t13)
		{
			// vr_et_m.health = 1;
			Ent (G->vr_et_m).set (&qfields::health, 1.0f);
			// T_Damage(vr_et_m, p, p, 2);
			qc::T_Damage(G->vr_et_m.ofs (), p, p, 2.0f);
			// VR_ET_To(1);
			qc::VR_ET_To(1.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 1 && vr_et_m.solid == SOLID_NOT_BUT_TOUCHABLE && t >= 1)
		t8 = G->vr_et_s == 1.0f && E(G->vr_et_m)->solid == G->AID_LAVA_NAILS_;
		if (t8 && (t >= 1.0f))
		{
			// c = VR_ET_Chest(vr_et_m);
			c = qc::VR_ET_Chest(G->vr_et_m.ofs ());
			// vector go3 = normalize(c - (p.origin + '0 0 22'));
			go3 = qbi::normalize(c - (E(p)->origin + glm::vec3(0.0f, 0.0f, 22.0f)));
			// vr_et_w = VR_ET_ThrowAxe(c - go3 * 64, go3, FALSE);
			G->vr_et_w = Ent (qc::VR_ET_ThrowAxe(c - (go3 * 64.0f), go3, G->cVR_OffHand));
			// VR_ET_To(2);
			qc::VR_ET_To(2.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 2 && VR_ET_Resolved(vr_et_w))
		t8 = G->vr_et_s == 2.0f;
		if (QI(t8))
		{
			F(OFS_RETURN) = qc::VR_ET_Resolved(G->vr_et_w.ofs ());
		}
		if (t8 && F(OFS_RETURN))
		{
			// VR_Test_Check(!VR_AxeStick_InMonster(vr_et_w), sprintf("vr_embed 0: nothing sticks in a corpse (kind %g)", vr_et_w.vr_stick_kind));
			t8 = !qc::VR_AxeStick_InMonster(G->vr_et_w.ofs ());
			QBUILTIN(qb::sprintf, QSTR(59128, "vr_embed 0: nothing sticks in a corpse (kind %g)"), E(G->vr_et_w)->vr_stick_kind);
			qc::VR_Test_Check(t8, QI(F(OFS_RETURN)));
			// cvar_set("vr_embed", "1");
			QBUILTIN(qb::cvar_set, QSTR(51991, "vr_embed"), QSTR(54853, "1"));
			// VR_ET_NextCase();
			qc::VR_ET_NextCase();
		}
		// return;
		return;
	}
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// vr_et_on = 0;
	G->vr_et_on = 0.0f;
	// };
}

// vr_embed_test.qc:731
void VR_ET_Kinds ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ET_Kinds, 2);
	const Ent self = game::self ();
	float never, t0;
	int name, ternary;
	glm::vec3 v0, v1;
	// if(vr_et_s == 0)
	if (G->vr_et_s == 0.0f)
	{
		// vr_et_case = vr_et_case + 1;
		G->vr_et_case = G->vr_et_case + 1.0f;
		// if(vr_et_case > VR_ADMELEE_LAST + 1)
		if (G->vr_et_case > 12.0f)
		{
			// VR_Test_Verdict();
			qc::VR_Test_Verdict();
			// vr_et_on = 0;
			G->vr_et_on = 0.0f;
			// return;
			return;
		}
		// vr_et_at = VR_ET_FaceWall(220);
		G->vr_et_at = qc::VR_ET_FaceWall(220.0f);
		// makevectors('0 1 0' * self.v_viewangle_y);
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * self->v_viewangle.y);
		// if(vr_et_case == VR_ADMELEE_LAST + 1)
		if (G->vr_et_case == 12.0f)
		{
			// vr_et_flags = 0;
			G->vr_et_flags = 0.0f;
			// vr_et_w = VR_ET_ThrowAxe(vr_et_at - v_forward * 64, v_forward, FALSE);
			G->vr_et_w = Ent (qc::VR_ET_ThrowAxe(G->vr_et_at - (G->v_forward * 64.0f), G->v_forward, G->cVR_OffHand));
			// vr_et_w2 = CreateThrownWeapon(self, WID_SUPERAXE, 0, WeaponInst_New(0), vr_et_at - v_forward * 64 + v_right * 60, vr_et_w.angles, v_forward * VR_ET_SPEED * VRMe
			I(OFS_RETURN) = qc::WeaponInst_New(0.0f);
			v0 = (G->vr_et_at - (G->v_forward * 64.0f)) + (G->v_right * 60.0f);
			v1 = G->v_forward * G->VR_GRAB_GRENADE_POUCH_;
			t0 = F(OFS_RETURN);
			v1 = v1 * qc::VRMetersToUnits();
			F(54559) = G->cVR_OffHand;
			F(54562) = G->cVR_OffHand;
			F(54605) = 0.0f;
			G->vr_et_w2 = Ent (QCALLI(qc::CreateThrownWeapon, G->self, 18.0f, 0.0f, t0, v0, E(G->vr_et_w)->angles, v1, glm::vec3(0.0f, 0.0f, 0.0f)));
			// if(vr_et_w2 == world)
			if (G->vr_et_w2 == G->world)
			{
				// bprint("embedkinds: no Super Axe here (MG3 not running)\n");
				QBUILTIN(qb::bprint, QSTR(59129, "embedkinds: no Super Axe here (MG3 not running)\n"));
				// vr_et_on = 0;
				G->vr_et_on = 0.0f;
				// VR_Test_Verdict();
				qc::VR_Test_Verdict();
				// return;
				return;
			}
			// vr_et_w2.angles = vr_et_w.angles;
			Ent (G->vr_et_w2).set (&qfields::angles, E(G->vr_et_w)->angles);
			// remove(vr_et_w);
			QBUILTIN(qb::remove, G->vr_et_w);
			// vr_et_w = vr_et_w2;
			G->vr_et_w = G->vr_et_w2;
			// vr_et_w2 = world;
			G->vr_et_w2 = G->world;
			// else
			// if(strstrofs(VR_ADMelee_Model(vr_et_case), "#melee", 0) < 0)
		}
		else
		{
			t0 = QBUILTINF(qb::strstrofs, QF(qc::VR_ADMelee_Model(G->vr_et_case)), QSTR(59130, "#melee"), 0.0f) < 0.0f;
			if (QI(t0))
			{
				// bprint(sprintf("embedkinds: skipped kind %g: its model isn't here (%s)\n", vr_et_case, VR_ADMelee_Model(vr_et_case)));
				I(OFS_RETURN) = qc::VR_ADMelee_Model(G->vr_et_case);
				QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(59131, "embedkinds: skipped kind %g: its model isn't here (%s)\n"), G->vr_et_case, F(OFS_RETURN)));
				// return; // (AD not running: the next kind, next frame)
				return;
			}
			// vr_et_flags = vr_et_case * QVR_WPNFLAG_SWORD_KIND_UNIT;
			G->vr_et_flags = G->vr_et_case * G->QVR_VRBITS0_MAINHAND_RELOADING_;
			// vr_et_w = VR_ET_ThrowSword(WID_SWORD, vr_et_at - v_forward * 90, v_forward, v_forward, FALSE);
			G->vr_et_w = Ent (qc::VR_ET_ThrowSword(13.0f, G->vr_et_at - (G->v_forward * 90.0f), G->v_forward, G->v_forward, G->cVR_OffHand));
			// vr_et_flags = 0;
			G->vr_et_flags = 0.0f;
			// VR_ET_To(1);
		}
		qc::VR_ET_To(1.0f);
		// };
		return;
	}
	// else if(VR_ET_Resolved(vr_et_w))
	t0 = qc::VR_ET_Resolved(G->vr_et_w.ofs ()) != 0.0f;
	if (QI(t0))
	{
		// float never = vr_et_case == VR_ADMELEE_HAMMER || vr_et_case == VR_ADMELEE_MACE || vr_et_case == VR_ADMELEE_FLAIL;
		t0 = (G->vr_et_case == G->AID_LAVA_NAILS_) || (G->vr_et_case == G->QVR_HS_RIGHT_HIP_HOLSTER_);
		never = t0 || (G->vr_et_case == G->IID_WETSUIT_);
		// string name = vr_et_case == VR_ADMELEE_LAST + 1 ? "the Super Axe" : VR_ADMelee_Model(vr_et_case);
		if (G->vr_et_case == 12.0f)
		{
			ternary = QSTR(59132, "the Super Axe");
		}
		else
		{
			ternary = qc::VR_ADMelee_Model(G->vr_et_case);
		}
		name = ternary;
		// if(never)
		if (never != 0.0f)
		{
			// VR_Test_Check(vr_et_w.vr_stick_kind <= 0, sprintf("%s never sticks (kind %g)", name, vr_et_w.vr_stick_kind));
			t0 = E(G->vr_et_w)->vr_stick_kind <= 0.0f;
			QBUILTIN(qb::sprintf, QSTR(59133, "%s never sticks (kind %g)"), name, E(G->vr_et_w)->vr_stick_kind);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// else
			// VR_Test_Check(vr_et_w.vr_stick_kind == AXESTICK_LEVEL, sprintf("%s sticks in the wall (kind %g, how %g, depth %.1f, sag %.1f)", name, vr_et_w.vr_stick_kind, vr_
		}
		else
		{
			t0 = E(G->vr_et_w)->vr_stick_kind == G->TRUE_;
			QBUILTIN(qb::sprintf, QSTR(59134, "%s sticks in the wall (kind %g, how %g, depth %.1f, sag %.1f..."), name, E(G->vr_et_w)->vr_stick_kind, E(G->vr_et_w)->vr_stick_embed, E(G->vr_et_w)->vr_stick_depth, E(G->vr_et_w)->vr_stick_sag);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// if(vr_et_w.vr_stick_embed == AXESTICK_POINT)
			if (E(G->vr_et_w)->vr_stick_embed == G->TRUE_)
			{
				// VR_ET_CheckTip(vr_et_w);
				qc::VR_ET_CheckTip(G->vr_et_w.ofs ());
			}
			// VR_ET_Clean();
		}
		qc::VR_ET_Clean();
		// VR_ET_To(0);
		qc::VR_ET_To(0.0f);
	}
	// };
}

// vr_embed_test.qc:797
void VR_ET_View (int p, glm::vec3 xAt, float xBack, float xSide)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ET_View, 3);
	glm::vec3 to;
	// makevectors('0 1 0' * p.v_viewangle_y);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->v_viewangle.y);
	// vector to = xAt - v_forward * xBack + v_right * xSide;
	to = (xAt - (G->v_forward * xBack)) + (G->v_right * xSide);
	// to_z = p.origin_z;
	to.z = E(p)->origin.z;
	// setorigin(p, to);
	QBUILTIN(qb::setorigin, p, to);
	// p.velocity = '0 0 0';
	Ent (p).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// };
}

// vr_embed_test.qc:808
void VR_ET_Scene ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ET_Scene, 4);
	float t, t0, t1;
	int p, g_, e, ternary;
	glm::vec3 side;
	// entity p = self;
	p = G->self.ofs ();
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// if(vr_et_s == 0)
	if (G->vr_et_s == 0.0f)
	{
		// vr_et_at = VR_ET_FaceWall(160);
		G->vr_et_at = qc::VR_ET_FaceWall(160.0f);
		// makevectors('0 1 0' * p.v_viewangle_y);
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->v_viewangle.y);
		// vector side = v_right * 40;
		side = G->v_right * 40.0f;
		// vr_et_w = VR_ET_ThrowSword(WID_SWORD, vr_et_at + '0 0 30' - side - v_forward * 80, v_forward, v_forward, FALSE);
		G->vr_et_w = Ent (qc::VR_ET_ThrowSword(13.0f, ((G->vr_et_at + glm::vec3(0.0f, 0.0f, 30.0f)) - side) - (G->v_forward * 80.0f), G->v_forward, G->v_forward, G->cVR_OffHand));
		// VR_ET_To(1);
		qc::VR_ET_To(1.0f);
		// };
		return;
	}
	// else if(vr_et_s == 1 && VR_ET_Resolved(vr_et_w) && t > 0.6)
	t0 = G->vr_et_s == 1.0f;
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VR_ET_Resolved(G->vr_et_w.ofs ());
	}
	if ((t0 && F(OFS_RETURN)) && (t > 0.600000024f))
	{
		// vr_et_m = VR_ART_SpawnKind(p, 40, 0, 70);
		G->vr_et_m = Ent (qc::VR_ART_SpawnKind(p, 40.0f, 0.0f, 70.0f));
		// VR_ET_To(10);
		qc::VR_ET_To(10.0f);
		// };
		return;
	}
	// else if(vr_et_s == 10 && t > 0.1)
	t1 = t > 0.100000001f;
	if ((G->vr_et_s == 10.0f) && t1)
	{
		// vr_et_m.health = 1;
		Ent (G->vr_et_m).set (&qfields::health, 1.0f);
		// T_Damage(vr_et_m, p, p, 2);
		qc::T_Damage(G->vr_et_m.ofs (), p, p, 2.0f);
		// VR_ET_To(2);
		qc::VR_ET_To(2.0f);
		// };
		return;
	}
	// else if(vr_et_s == 2 && vr_et_m.solid == SOLID_NOT_BUT_TOUCHABLE && t >= 1.2)
	t0 = G->vr_et_s == 2.0f;
	if (QI(t0))
	{
		t1 = E(G->vr_et_m)->solid == G->AID_LAVA_NAILS_;
	}
	t0 = t0 && t1;
	if (t0 && (t >= 1.20000005f))
	{
		// vr_et_w2 = VR_ET_SwordAt(VR_ET_Chest(vr_et_m), 44, FALSE);
		QSETV(OFS_PARM0, qc::VR_ET_Chest(G->vr_et_m.ofs ()));
		F(OFS_PARM1) = 44.0f;
		F(OFS_PARM2) = G->cVR_OffHand;
		QCPP_CALL(285467, 3, qct::VR_ET_SwordAt);
		G->vr_et_w2 = Ent (I(OFS_RETURN));
		// VR_ET_To(3);
		qc::VR_ET_To(3.0f);
		// };
		return;
	}
	// else if(vr_et_s == 3 && VR_ET_Resolved(vr_et_w2) && t > 0.4)
	t0 = G->vr_et_s == 3.0f;
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VR_ET_Resolved(G->vr_et_w2.ofs ());
	}
	if ((t0 && F(OFS_RETURN)) && (t > 0.400000006f))
	{
		// if(vr_et_on == 2)
		if (G->vr_et_on == 2.0f)
		{
			// VR_ET_View(p, vr_et_w.origin, 44, 26);
			qc::VR_ET_View(p, E(G->vr_et_w)->origin, 44.0f, 26.0f);
			// bprint(sprintf("embedshot: ready: wall kind %g sag %.1f, corpse kind %g\n", vr_et_w.vr_stick_kind, vr_et_w.vr_stick_sag, vr_et_w2.vr_stick_kind));
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(59135, "embedshot: ready: wall kind %g sag %.1f, corpse kind %g\n"), E(G->vr_et_w)->vr_stick_kind, E(G->vr_et_w)->vr_stick_sag, E(G->vr_et_w2)->vr_stick_kind));
			// vr_et_on = 0;
			G->vr_et_on = 0.0f;
			// return;
			return;
		}
		// entity g = VR_ART_SpawnKind(p, -60, 0, 110);
		g_ = qc::VR_ART_SpawnKind(p, -60.0f, 0.0f, 110.0f);
		// vr_et_v = 0;
		G->vr_et_v = 0.0f;
		// vr_et_m = g;
		G->vr_et_m = Ent (g_);
		// VR_ET_To(4);
		qc::VR_ET_To(4.0f);
		// };
		return;
	}
	// else if(vr_et_s == 4 && t > 0.1)
	if ((G->vr_et_s == 4.0f) && (t > 0.100000001f))
	{
		// vr_et_w = VR_ET_SwordAt(VR_ET_Chest(vr_et_m), 64, FALSE);
		QSETV(OFS_PARM0, qc::VR_ET_Chest(G->vr_et_m.ofs ()));
		F(OFS_PARM1) = 64.0f;
		F(OFS_PARM2) = G->cVR_OffHand;
		QCPP_CALL(285516, 3, qct::VR_ET_SwordAt);
		G->vr_et_w = Ent (I(OFS_RETURN));
		// VR_ET_To(5);
		qc::VR_ET_To(5.0f);
		// };
		return;
	}
	// else if(vr_et_s == 5 && VR_ET_Resolved(vr_et_w) && t > 0.3)
	t0 = G->vr_et_s == 5.0f;
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VR_ET_Resolved(G->vr_et_w.ofs ());
	}
	if ((t0 && F(OFS_RETURN)) && (t > 0.300000012f))
	{
		// for(entity e = find(world, classname, "thrown_weapon"); e; e = find(e, classname, "thrown_weapon"))
		e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
		for (;;)
		{
			frame.loop (1);
			if (!e) break;
			// if(!VR_AxeStick_IsStuck(e))
			t0 = qc::VR_AxeStick_IsStuck(e);
			if (!QI(t0))
			{
				// continue; // (a map's weapon lying about)
				// e.vr_et_noted = e.origin;
			}
			else
			{
				Ent (e).set (&qfields::vr_et_noted, E(e)->origin);
				// bprint(sprintf("embedload: before: kind %g in %s, at %v, sag %.1f\n", e.vr_stick_kind, e.vr_stick_ent == world ? "the level" : e.vr_stick_ent.classname, e.origi
				if (E(e)->vr_stick_ent == G->world)
				{
					ternary = QSTR(54288, "the level");
				}
				else
				{
					ternary = E(E(e)->vr_stick_ent)->classname.id ();
				}
				QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(59136, "embedload: before: kind %g in %s, at %v, sag %.1f\n"), E(e)->vr_stick_kind, ternary, E(e)->origin, E(e)->vr_stick_sag));
				// }
			}
			e = QBUILTINI(qb::find, e, fld::classname, QSTR(53762, "thrown_weapon"));
		}
		// bprint("embedsave: ready\n");
		QBUILTIN(qb::bprint, QSTR(59137, "embedsave: ready\n"));
		// vr_et_on = 0;
		G->vr_et_on = 0.0f;
	}
	// };
}

// vr_embed_test.qc:874
void VR_ET_AfterLoad ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ET_AfterLoad, 3);
	float n, inBody, ternary_77503, t0, t1;
	int e, ternary;
	// VR_Test_BeginFlags("embedload", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags(QSTR(59138, "embedload"), G->TRUE_);
	// float n = 0;
	n = 0.0f;
	// for(entity e = find(world, classname, "thrown_weapon"); e; e = find(e, classname, "thrown_weapon"))
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.vr_et_noted == '0 0 0')
		if (qveq(E(e)->vr_et_noted, glm::vec3(0.0f, 0.0f, 0.0f)))
		{
			// continue; // (a map's weapon lying about)
			// n = n + 1;
		}
		else
		{
			n = n + 1.0f;
			// float inBody = VR_AxeStick_InMonster(e);
			inBody = qc::VR_AxeStick_InMonster(e);
			// bprint(sprintf("embedload: after: kind %g in %s, at %v, sag %.1f, moved %.1f\n", e.vr_stick_kind, e.vr_stick_ent == world ? "the level" : e.vr_stick_ent.classna
			if (E(e)->vr_stick_ent == G->world)
			{
				ternary = QSTR(54288, "the level");
			}
			else
			{
				ternary = E(E(e)->vr_stick_ent)->classname.id ();
			}
			F(OFS_RETURN) = qbi::vlen(E(e)->origin - E(e)->vr_et_noted);
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(59139, "embedload: after: kind %g in %s, at %v, sag %.1f, moved %.1f..."), E(e)->vr_stick_kind, ternary, E(e)->origin, E(e)->vr_stick_sag, F(OFS_RETURN)));
			// VR_Test_Check(VR_AxeStick_IsStuck(e) && e.vr_stick_embed == AXESTICK_POINT, "stuck, by its point, after the load");
			t0 = qc::VR_AxeStick_IsStuck(e);
			t1 = t0 != 0.0f;
			if (QI(t1))
			{
				t1 = E(e)->vr_stick_embed == G->TRUE_;
			}
			qc::VR_Test_Check(float(t0 && t1), QSTR(59140, "stuck, by its point, after the load"));
			// VR_Test_Check(e.movetype == MOVETYPE_NONE, "held there, not a body");
			qc::VR_Test_Check(float(E(e)->movetype == G->cVR_OffHand), QSTR(59141, "held there, not a body"));
			// VR_Test_Check(vlen(e.origin - e.vr_et_noted) < (inBody ? 48 : 1), sprintf("where it was (%.1f units)", vlen(e.origin - e.vr_et_noted)));
			t1 = qbi::vlen(E(e)->origin - E(e)->vr_et_noted);
			if (inBody != 0.0f)
			{
				ternary_77503 = 48.0f;
			}
			else
			{
				ternary_77503 = 1.0f;
			}
			t0 = t1 < ternary_77503;
			F(OFS_RETURN) = qbi::vlen(E(e)->origin - E(e)->vr_et_noted);
			QBUILTIN(qb::sprintf, QSTR(59142, "where it was (%.1f units)"), F(OFS_RETURN));
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// }
		}
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(53762, "thrown_weapon"));
	}
	// VR_Test_Check(n == 3, sprintf("the three blades there (%g)", n));
	t0 = n == 3.0f;
	QBUILTIN(qb::sprintf, QSTR(59143, "the three blades there (%g)"), n);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// };
}

// vr_embed_test.qc:911
void VR_EH_Give (float xWid, float xFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EH_Give, 4);
	// VRSetEntWeapon(self, cVR_MainHand, xWid);
	qc::VRSetEntWeapon(G->self.ofs (), G->TRUE_, xWid);
	// VRSetEntWeaponFlags(self, cVR_MainHand, xFlags);
	qc::VRSetEntWeaponFlags(G->self.ofs (), G->TRUE_, xFlags);
	// VRSetEntWeaponInst(self, cVR_MainHand, WeaponInst_New(0));
	I(OFS_RETURN) = qc::WeaponInst_New(0.0f);
	qc::VRSetEntWeaponInst(G->self.ofs (), G->TRUE_, QI(F(OFS_RETURN)));
	// W_SetCurrentAmmoFor(cVR_MainHand);
	qc::W_SetCurrentAmmoFor(G->TRUE_);
	// };
}

// vr_embed_test.qc:919
void VR_EH_HandTo (glm::vec3 xAt, float xFor)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EH_HandTo, 4);
	// localcmd(sprintf("vr_mock_hand_glide %g\nvr_mock_hand_to main %v\n", xFor, xAt));
	QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(59144, "vr_mock_hand_glide %g\nvr_mock_hand_to main %v\n"), xFor, xAt));
	// };
}

// vr_embed_test.qc:924
int VR_EH_Blade ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EH_Blade, 1);
	const Ent self = game::self ();
	float ternary;
	int ternary_77500, ternary_77501;
	// return VR_Hand_Kind(self, cVR_MainHand) == VR_HOLD_EMBED ? VR_Hand_BusyEnt(self, cVR_MainHand) : world;
	if (I(616))
	{
		ternary = self->vr_hold_kind_off;
	}
	else
	{
		ternary = self->vr_hold_kind_main;
	}
	if (ternary == G->IID_WETSUIT_)
	{
		if (I(616))
		{
			ternary_77500 = self->vr_hold_ent_off.ofs ();
		}
		else
		{
			ternary_77500 = self->vr_hold_ent_main.ofs ();
		}
		ternary_77501 = ternary_77500;
		return ternary_77501;
	}
	ternary_77501 = G->world.ofs ();
	return ternary_77501;
}

// vr_embed_test.qc:932
glm::vec3 VR_EH_Target (int m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EH_Target, 2);
	float b, ternary, ternary_77502, t0;
	glm::vec3 ternary_77503, v0;
	// if(VR_Crate_Is(m))
	t0 = qc::VR_Crate_Is(m) != 0.0f;
	if (QI(t0))
	{
		// return (m.absmin + m.absmax) * 0.5; // (a crate or a barrel: test 30)
		return (E(m)->absmin + E(m)->absmax) * 0.5f;
	}
	// float b = vr_eh_part == 1 ? ragdolllimbs(m, 3) : (vr_eh_part == 2 ? vr_eh_limb : -1);
	if (G->vr_eh_part == 1.0f)
	{
		t0 = QBUILTINF(qb::ragdolllimbs, m, 3.0f);
		ternary = t0;
	}
	else
	{
		if (G->vr_eh_part == 2.0f)
		{
			ternary_77502 = G->vr_eh_limb;
		}
		else
		{
			ternary_77502 = -1.0f;
		}
		ternary = ternary_77502;
	}
	b = ternary;
	// return b >= 0 ? limbplace(m, b, 3) : VR_ET_Chest(m);
	if (b >= 0.0f)
	{
		v0 = QBUILTINV(qb::limbplace, m, b, 3.0f);
		ternary_77503 = v0;
		return ternary_77503;
	}
	ternary_77503 = qc::VR_ET_Chest(m);
	return ternary_77503;
}

// vr_embed_test.qc:948
float VR_EH_Blow (float xWid, float xSpeed, float xOff, float xSwing, float t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EH_Blow, 2);
	float t2 = F(84064); // (read before written on a path: the VM's slot)
	float t10 = F(84072); // (read before written on a path: the VM's slot)
	float ternary_77505, ternary_77506, sn, dist, ternary_77528, ternary_77538, ternary_77539, ternary_77540, t0, t1, t4;
	int ternary, b;
	glm::vec3 chest, hand, have, axis, line, chest2, across, ln, facing, v3, v4, v7, v9;
	// if(vr_et_s == 0)
	if (G->vr_et_s == 0.0f)
	{
		// setorigin(self, vr_eh_home); // (where every case starts; the last's body may have punched you off it)
		QBUILTIN(qb::setorigin, G->self, G->vr_eh_home);
		// self.velocity = '0 0 0';
		game::self ().set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// vr_et_m = vr_ee_target != world ? vr_ee_target : VR_ET_Grunt(xWid == WID_AXE ? 44 : (vr_eh_ahead > 0 ? vr_eh_ahead : 54)); // (the hand reaches 50 units from yo
		if (G->vr_ee_target != G->world)
		{
			ternary = G->vr_ee_target.ofs ();
		}
		else
		{
			if (xWid == 2.0f)
			{
				ternary_77505 = 44.0f;
			}
			else
			{
				if (G->vr_eh_ahead > 0.0f)
				{
					ternary_77506 = G->vr_eh_ahead;
				}
				else
				{
					ternary_77506 = 54.0f;
				}
				ternary_77505 = ternary_77506;
			}
			ternary = qc::VR_ET_Grunt(ternary_77505);
		}
		G->vr_et_m = Ent (ternary);
		// localcmd("+grabmain\n");
		QBUILTIN(qb::localcmd, QSTR(59145, "+grabmain\n"));
		// VR_ET_To(1);
		qc::VR_ET_To(1.0f);
		// return FALSE;
		return 0.0f;
	}
	// else if(vr_et_s == 1 && VR_HandGrabUtil_IsHandGrabbing(self, cVR_MainHand) && t > 0.1)
	t0 = G->vr_et_s == 1.0f;
	if (QI(t0))
	{
		t2 = (float)((int)E(G->self)->vrbits0 & (int)G->FL_CLIENT_);
		t4 = !(!t2);
		t10 = t4 + ((!(!(float)((int)E(G->self)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * 0.0f);
	}
	if ((t0 && t10) && (t > 0.100000001f))
	{
		// if(vr_eh_givecmd != "")
		if (QI(QCPP_SNE(G->vr_eh_givecmd, QSTR(53425, ""))))
		{
			// localcmd(vr_eh_givecmd); // (vrspear: a weapon a command gives, Dwell's Lance by vr_ad_test 207; aimed below a frame on)
			QBUILTIN(qb::localcmd, G->vr_eh_givecmd);
			// else
			// VR_EH_Give(xWid, vr_eh_flags);
		}
		else
		{
			qc::VR_EH_Give(xWid, G->vr_eh_flags);
			// vector chest = VR_EH_Target(vr_et_m);
		}
		chest = qc::VR_EH_Target(G->vr_et_m.ofs ());
		// vector hand = VRGetHandPos(cVR_MainHand);
		hand = (E(G->self)->handpos * 1.0f) + (E(G->self)->offhandpos * 0.0f);
		// vr_eh_fw = chest - hand;
		G->vr_eh_fw = chest - hand;
		// vr_eh_fw_z = 0;
		G->vr_eh_fw.z = 0.0f;
		// vr_eh_fw = normalize(vr_eh_fw);
		G->vr_eh_fw = qbi::normalize(G->vr_eh_fw);
		// if(vr_eh_down)
		if (G->vr_eh_down != 0.0f)
		{
			// vr_eh_fw = normalize(vr_eh_fw - '0 0 1' * vr_eh_down);
			G->vr_eh_fw = qbi::normalize(G->vr_eh_fw - (glm::vec3(0.0f, 0.0f, 1.0f) * G->vr_eh_down));
		}
		// vr_eh_want = VR_AxeStick_Turn(vr_eh_fw, '0 0 1', xOff);
		G->vr_eh_want = qc::VR_AxeStick_Turn(G->vr_eh_fw, glm::vec3(0.0f, 0.0f, 1.0f), xOff);
		// vr_eh_aim = vr_eh_want;
		G->vr_eh_aim = G->vr_eh_want;
		// localcmd(sprintf("vr_mock_hand_aim main %v\n", hand + vr_eh_aim * 8000));
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(59146, "vr_mock_hand_aim main %v\n"), hand + (G->vr_eh_aim * 8000.0f)));
		// vr_et_v2 = 0;
		G->vr_et_v2 = 0.0f;
		// VR_ET_To(2);
		qc::VR_ET_To(2.0f);
		// return FALSE;
		return 0.0f;
	}
	// else if(vr_et_s == 2 && t > 0.15 &&
	t0 = (G->vr_et_s == 2.0f) && (t > 0.150000006f);
	// vr_et_v2 < VR_EH_NUDGES + VR_EH_TURNS &&
	t1 = G->vr_et_v2 < 18.0f;
	t0 = t0 && t1;
	if (QI(t0))
	{
		// normalize(VR_Blow(cVR_MainHand).mh_far - VR_Blow(cVR_MainHand).mh_grip) * vr_eh_want < 0.9985)
		v3 = E(qc::VR_Blow(G->TRUE_))->mh_far;
		v4 = E(qc::VR_Blow(G->TRUE_))->mh_grip;
		QSETV(OFS_RETURN, qbi::normalize(v3 - v4));
		t1 = qdot(QV(OFS_RETURN), G->vr_eh_want) < 0.99849999f;
	}
	if (t0 && t1)
	{
		// vector have = normalize(VR_Blow(cVR_MainHand).mh_far - VR_Blow(cVR_MainHand).mh_grip);
		v3 = E(qc::VR_Blow(G->TRUE_))->mh_far;
		v4 = E(qc::VR_Blow(G->TRUE_))->mh_grip;
		have = qbi::normalize(v3 - v4);
		// vector axis = VR_Cross(have, vr_eh_want);
		axis = qc::VR_Cross(have, G->vr_eh_want);
		// float sn = vlen(axis);
		sn = qbi::vlen(axis);
		// if(vr_et_v2 < VR_EH_NUDGES || sn < 0.0001)
		if ((G->vr_et_v2 < G->IID_EMPATHY_SHIELDS_) || (sn < 9.99999975e-05f))
		{
			// vr_eh_aim = normalize(vr_eh_aim + vr_eh_want - have);
			G->vr_eh_aim = qbi::normalize((G->vr_eh_aim + G->vr_eh_want) - have);
			// else
			// vr_eh_aim = normalize(VR_AxeStick_Turn(vr_eh_aim, axis * (1 / sn), atan2(sn, have * vr_eh_want) * (180 / 3.14159265)));
		}
		else
		{
			v3 = axis * (1.0f / sn);
			t0 = QBUILTINF(qb::atan2, sn, qdot(have, G->vr_eh_want)) * 57.2957764f;
			G->vr_eh_aim = qbi::normalize(qc::VR_AxeStick_Turn(G->vr_eh_aim, v3, t0));
			// localcmd(sprintf("vr_mock_hand_aim main %v\n", VRGetHandPos(cVR_MainHand) + vr_eh_aim * 8000));
		}
		v7 = (E(G->self)->handpos * 1.0f) + (E(G->self)->offhandpos * 0.0f);
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(59146, "vr_mock_hand_aim main %v\n"), v7 + (G->vr_eh_aim * 8000.0f)));
		// vr_et_v2 = vr_et_v2 + 1;
		G->vr_et_v2 = G->vr_et_v2 + 1.0f;
		// vr_et_t0 = time;
		G->vr_et_t0 = G->time;
		// return FALSE;
		return 0.0f;
	}
	// else if(vr_et_s == 2 && t > 0.15)
	t1 = t > 0.150000006f;
	if ((G->vr_et_s == 2.0f) && t1)
	{
		// entity b = VR_Blow(cVR_MainHand);
		b = qc::VR_Blow(G->TRUE_);
		// vector line = b.mh_far - b.mh_grip;
		line = E(b)->mh_far - E(b)->mh_grip;
		// vector chest2 = VR_EH_Target(vr_et_m);
		chest2 = qc::VR_EH_Target(G->vr_et_m.ofs ());
		// float dist = vr_eh_ahead > 0 ? 44 : 36; // (long enough that the hand is up to its speed when it gets there)
		if (G->vr_eh_ahead > 0.0f)
		{
			ternary_77528 = 44.0f;
		}
		else
		{
			ternary_77528 = 36.0f;
		}
		dist = ternary_77528;
		// if(xSwing)
		if (xSwing != 0.0f)
		{
			// vector across = VR_AxeStick_Turn(vr_eh_fw, '0 0 1', 90);
			across = qc::VR_AxeStick_Turn(G->vr_eh_fw, glm::vec3(0.0f, 0.0f, 1.0f), 90.0f);
			// makevectors(VRGetHandRot(cVR_MainHand));
			QBUILTIN(qb::makevectors, (E(G->self)->handrot * 1.0f) + (E(G->self)->offhandrot * 0.0f));
			// vector ln = normalize(line);
			ln = qbi::normalize(line);
			// vector facing = v_forward - ln * (v_forward * ln);
			facing = G->v_forward - (ln * qdot(G->v_forward, ln));
			// if(xWid == WID_AXE && vlen(facing) > 0.2)
			if (xWid == 2.0f && qbi::vlen(facing) > 0.200000003f)
			{
				// across = normalize(facing) * -1; // (the edge leads the way it is swung: the hand's forward turned back)
				across = qbi::normalize(facing) * -1.0f;
			}
			// vr_eh_end = chest2 - line * (vr_eh_along > 0 ? vr_eh_along : 1) + across * (vr_eh_ahead > 0 ? 14 : 8);
			if (G->vr_eh_along > 0.0f)
			{
				ternary_77538 = G->vr_eh_along;
			}
			else
			{
				ternary_77538 = 1.0f;
			}
			v9 = chest2 - (line * ternary_77538);
			if (G->vr_eh_ahead > 0.0f)
			{
				ternary_77539 = 14.0f;
			}
			else
			{
				ternary_77539 = 8.0f;
			}
			G->vr_eh_end = v9 + (across * ternary_77539);
			// vr_eh_start = vr_eh_end - across * dist;
			G->vr_eh_start = G->vr_eh_end - (across * dist);
			// VR_EH_HandTo(vr_eh_start, 0);
			qc::VR_EH_HandTo(G->vr_eh_start, 0.0f);
			// else
			// vr_eh_end = chest2 - line + vr_eh_fw * (vr_eh_ahead > 0 ? 16 : 10); // (test 11: it meets the body mid move, at its speed)
		}
		else
		{
			v9 = chest2 - line;
			if (G->vr_eh_ahead > 0.0f)
			{
				ternary_77540 = 16.0f;
			}
			else
			{
				ternary_77540 = 10.0f;
			}
			G->vr_eh_end = v9 + (G->vr_eh_fw * ternary_77540);
			// vr_eh_start = vr_eh_end - vr_eh_fw * dist;
			G->vr_eh_start = G->vr_eh_end - (G->vr_eh_fw * dist);
			// VR_EH_HandTo(vr_eh_start, 0);
			qc::VR_EH_HandTo(G->vr_eh_start, 0.0f);
			// vr_eh_for = dist / VRMetersToUnits() / max(0.1, xSpeed);
		}
		t0 = dist / qc::VRMetersToUnits();
		G->vr_eh_for = t0 / qbi::max_(0.100000001f, xSpeed);
		// VR_ET_To(3);
		qc::VR_ET_To(3.0f);
		// return FALSE;
		return 0.0f;
	}
	// else if(vr_et_s == 3 && t > 0.15 && (vr_et_on < 11 || vlen(VRGetHandPos(cVR_MainHand) - vr_eh_start) < 4 || t > 1.5))
	t1 = t > 0.150000006f;
	t0 = (G->vr_et_s == 3.0f) && t1;
	if (QI(t0))
	{
		t1 = G->vr_et_on < 11.0f || qbi::vlen(((E(G->self)->handpos * 1.0f) + (E(G->self)->offhandpos * 0.0f)) - G->vr_eh_start) < 4.0f;
		t2 = t > 1.5f;
		t1 = t1 || t2;
	}
	if (t0 && t1)
	{
		// if(vr_et_on == 8)
		if (G->vr_et_on == 8.0f)
		{
			// localcmd("screenshot\n"); // (the sword in the hand before: the same hand on the same sword after)
			QBUILTIN(qb::localcmd, QSTR(58264, "screenshot\n"));
		}
		// VR_EH_HandTo(vr_eh_end, vr_eh_for);
		qc::VR_EH_HandTo(G->vr_eh_end, G->vr_eh_for);
		// VR_ET_To(4);
		qc::VR_ET_To(4.0f);
		// return FALSE;
		return 0.0f;
	}
	// else if(vr_et_s == 4 && (VR_EH_Blade() != world || t > vr_eh_for + 0.1))
	t0 = G->vr_et_s == 4.0f;
	if (QI(t0))
	{
		I(OFS_RETURN) = qc::VR_EH_Blade();
		t1 = I(OFS_RETURN) != G->world.ofs () || t > (G->vr_eh_for + 0.100000001f);
	}
	if (t0 && t1)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// vr_embed_test.qc:1060
void VR_EH_ClearGibs ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EH_ClearGibs, 2);
	int g_, gn;
	// for(entity g = nextent(world); g; )
	g_ = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		frame.loop (1);
		if (!g_) break;
		// entity gn = nextent(g);
		gn = QBUILTINI(qb::nextent, g_);
		// if(g.vr_gib)
		if (E(g_)->vr_gib != 0.0f)
		{
			// remove(g);
			QBUILTIN(qb::remove, g_);
		}
		// g = gn;
		g_ = gn;
	}
	// }
	// };
}

// vr_embed_test.qc:1073
void VR_EH_NextCase ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EH_NextCase, 2);
	int w;
	// localcmd("-grabmain\nvr_mock_hand_aim main off\nvr_mock_hand_glide 0\n");
	QBUILTIN(qb::localcmd, QSTR(59148, "-grabmain\nvr_mock_hand_aim main off\nvr_mock_hand_glide 0\n"));
	// entity w = VR_EH_Blade();
	w = qc::VR_EH_Blade();
	// if(w != world)
	if (w != G->world.ofs ())
	{
		// VR_Embed_DropHands(w, "test");
		qc::VR_Embed_DropHands(w, QSTR(54850, "test"));
	}
	// VRSetHandEmpty(self, cVR_MainHand);
	qc::VRSetHandEmpty(G->self.ofs (), G->TRUE_);
	// vr_eh_flags = 0;
	G->vr_eh_flags = 0.0f;
	// vr_eh_givecmd = "";
	G->vr_eh_givecmd = game::Str (QSTR(53425, ""));
	// vr_eh_along = 0;
	G->vr_eh_along = 0.0f;
	// VR_EH_ClearGibs();
	qc::VR_EH_ClearGibs();
	// VR_ET_NextCase();
	qc::VR_ET_NextCase();
	// };
}

// vr_embed_test.qc:1090
void VR_EH_Step ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EH_Step, 4);
	float t49 = F(77599); // (read before written on a path: the VM's slot)
	float t65 = F(77624); // (read before written on a path: the VM's slot)
	float t70 = F(77665); // (read before written on a path: the VM's slot)
	float t81 = F(77685); // (read before written on a path: the VM's slot)
	float t83 = F(77726); // (read before written on a path: the VM's slot)
	float t92 = F(77741); // (read before written on a path: the VM's slot)
	float t97 = F(77755); // (read before written on a path: the VM's slot)
	float t99 = F(77757); // (read before written on a path: the VM's slot)
	float t100 = F(77758); // (read before written on a path: the VM's slot)
	float t101 = F(77759); // (read before written on a path: the VM's slot)
	float t129 = F(77823); // (read before written on a path: the VM's slot)
	float t137 = F(77831); // (read before written on a path: the VM's slot)
	float t141 = F(77835); // (read before written on a path: the VM's slot)
	float t142 = F(77836); // (read before written on a path: the VM's slot)
	float t, h, depth, share, sShallow, sDeep, rShallow, rDeep, ternary, found, z, stuck9, ternary_77530, stuck, ternary_77535, b0, heads, head, limb, j, t0, t48, t51, t64, t67, t68, t69, t78, t80, t82, t91, t109, t117, t120, t121, t124, t125, t133, t150;
	int t138 = I(77832); // (read before written on a path: the VM's slot)
	int p, w, pw, pw2, ternary_77531, ternary_77532, e;
	glm::vec3 a0, side, toHilt, to, at, v3, v12, v28, v31, v36, v37, v40, v45, v46, v48, v49;
	// entity p = self;
	p = G->self.ofs ();
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// float h = cVR_MainHand;
	h = G->TRUE_;
	// entity w = VR_EH_Blade();
	w = qc::VR_EH_Blade();
	// if(vr_et_m != world && vr_et_m.health > 0 && vr_et_case != 21)
	t0 = G->vr_et_m != G->world && E(G->vr_et_m)->health > 0.0f;
	if (t0 && (G->vr_et_case != 21.0f))
	{
		// vr_et_m.nextthink = time + 0.5;
		Ent (G->vr_et_m).set (&qfields::nextthink, G->time + 0.5f);
		// vr_et_m.velocity = '0 0 0';
		Ent (G->vr_et_m).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	// if(vr_et_case == 0)
	if (G->vr_et_case == 0.0f)
	{
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// if(VR_EH_Blow(WID_SWORD, 2.8, 0, FALSE, t))
			t0 = qc::VR_EH_Blow(13.0f, 2.79999995f, 0.0f, G->cVR_OffHand, t) != 0.0f;
			if (QI(t0))
			{
				// VR_Test_Check(w == world && VRGetEntWeapon(p, h) == WID_SWORD, sprintf("a stab at 2.8 m/s isn't stuck (holds %g)", VRGetEntWeapon(p, h)));
				t0 = w == G->world.ofs () && ((E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand))) == 13.0f;
				QBUILTIN(qb::sprintf, QSTR(59150, "a stab at 2.8 m/s isn't stuck (holds %g)"), (E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand)));
				qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
				// VR_Test_Check(vr_et_m.health < vr_et_m.max_health, sprintf("it struck all the same (health %g of %g)", vr_et_m.health, vr_et_m.max_health));
				t0 = E(G->vr_et_m)->health < E(G->vr_et_m)->max_health;
				QBUILTIN(qb::sprintf, QSTR(59151, "it struck all the same (health %g of %g)"), E(G->vr_et_m)->health, E(G->vr_et_m)->max_health);
				qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
				// VR_EH_NextCase();
				qc::VR_EH_NextCase();
			}
			// return;
		}
		return;
	}
	// if(vr_et_case == 1)
	if (G->vr_et_case == 1.0f)
	{
		// if(VR_EH_Blow(WID_SWORD, 6, 60, FALSE, t))
		t0 = qc::VR_EH_Blow(13.0f, 6.0f, 60.0f, G->cVR_OffHand, t) != 0.0f;
		if (QI(t0))
		{
			// VR_Test_Check(w == world && VRGetEntWeapon(p, h) == WID_SWORD, sprintf("a blow 60 deg off its line isn't stuck (holds %g)", VRGetEntWeapon(p, h)));
			t0 = w == G->world.ofs () && ((E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand))) == 13.0f;
			QBUILTIN(qb::sprintf, QSTR(59152, "a blow 60 deg off its line isn't stuck (holds %g)"), (E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand)));
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// VR_EH_NextCase();
			qc::VR_EH_NextCase();
		}
		// return;
		return;
	}
	// if(vr_et_case == 2)
	if (G->vr_et_case == 2.0f)
	{
		// if(VR_EH_Blow(WID_CROWBAR, 6, 0, FALSE, t))
		t0 = qc::VR_EH_Blow(17.0f, 6.0f, 0.0f, G->cVR_OffHand, t) != 0.0f;
		if (QI(t0))
		{
			// VR_Test_Check(w == world && VRGetEntWeapon(p, h) == WID_CROWBAR, sprintf("a crowbar isn't stuck (holds %g)", VRGetEntWeapon(p, h)));
			t0 = w == G->world.ofs () && ((E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand))) == 17.0f;
			QBUILTIN(qb::sprintf, QSTR(59153, "a crowbar isn't stuck (holds %g)"), (E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand)));
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// VR_EH_NextCase();
			qc::VR_EH_NextCase();
		}
		// return;
		return;
	}
	// if(vr_et_case == 3)
	if (G->vr_et_case == 3.0f)
	{
		// if(VR_EH_Blow(WID_AXE, 8, 0, FALSE, t))
		t0 = qc::VR_EH_Blow(2.0f, 8.0f, 0.0f, G->cVR_OffHand, t) != 0.0f;
		if (QI(t0))
		{
			// VR_Test_Check(w == world && VRGetEntWeapon(p, h) == WID_AXE, sprintf("an axe stabbed isn't stuck (holds %g)", VRGetEntWeapon(p, h)));
			t0 = w == G->world.ofs () && ((E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand))) == 2.0f;
			QBUILTIN(qb::sprintf, QSTR(59154, "an axe stabbed isn't stuck (holds %g)"), (E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand)));
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// VR_EH_NextCase();
			qc::VR_EH_NextCase();
		}
		// return;
		return;
	}
	// if(vr_et_case == 4)
	if (G->vr_et_case == 4.0f)
	{
		// if(VR_EH_Blow(WID_AXE, 4, 0, TRUE, t))
		t0 = qc::VR_EH_Blow(2.0f, 4.0f, 0.0f, G->TRUE_, t) != 0.0f;
		if (QI(t0))
		{
			// VR_Test_Check(w == world && VRGetEntWeapon(p, h) == WID_AXE, sprintf("an axe swung at 4 m/s isn't stuck (holds %g)", VRGetEntWeapon(p, h)));
			t0 = w == G->world.ofs () && ((E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand))) == 2.0f;
			QBUILTIN(qb::sprintf, QSTR(59155, "an axe swung at 4 m/s isn't stuck (holds %g)"), (E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand)));
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// VR_EH_NextCase();
			qc::VR_EH_NextCase();
		}
		// return;
		return;
	}
	// if(vr_et_case == 5)
	if (G->vr_et_case == 5.0f)
	{
		// if(vr_et_s < 9)
		if (G->vr_et_s < 9.0f)
		{
			// if(VR_EH_Blow(WID_AXE, 11, 0, TRUE, t))
			t0 = qc::VR_EH_Blow(2.0f, 11.0f, 0.0f, G->TRUE_, t) != 0.0f;
			if (!QI(t0)) goto s286415;
			// VR_Test_Check(w != world && VR_AxeStick_InMonster(w) && w.vr_stick_embed == AXESTICK_EDGE, sprintf("an axe swung hard is stuck by its edge (holds %g)", VRGetEnt
			t0 = (w != G->world.ofs () && qc::VR_AxeStick_InMonster(w)) && E(w)->vr_stick_embed == G->VR_ATT_DAGGER_;
			QBUILTIN(qb::sprintf, QSTR(59156, "an axe swung hard is stuck by its edge (holds %g)"), (E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand)));
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// if(w == world)
			if (w == G->world.ofs ())
			{
				// VR_EH_NextCase();
				qc::VR_EH_NextCase();
				// return;
				return;
			}
			// vr_et_w = w;
			G->vr_et_w = Ent (w);
			// VR_Test_Check(VRIsHandWeaponless(p, h), "the hand holds it in the body, no weapon");
			qc::VR_Test_Check(float(((E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand))) == 0.0f), QSTR(59157, "the hand holds it in the body, no weapon"));
			// VR_ET_To(9);
			qc::VR_ET_To(9.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 9 && t > vr_eh_for + 0.1)
		t48 = G->vr_et_s == 9.0f;
		if (QI(t48))
		{
			t49 = t > (G->vr_eh_for + 0.100000001f);
		}
		if (t48 && t49)
		{
			// vr_et_at = VRGetHandPos(h);
			G->vr_et_at = (E(G->self)->handpos * float(h != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(h == G->cVR_OffHand));
			// vr_et_v = vr_et_w.vr_stick_slide;
			G->vr_et_v = E(G->vr_et_w)->vr_stick_slide;
			// VR_EH_HandTo(vr_et_at - vr_et_w.vr_stick_dir * 0.5 * 0.01 * VRMetersToUnits(), 0); // (half a cm: under the stick)
			v3 = (E(G->vr_et_w)->vr_stick_dir * 0.5f) * 0.00999999978f;
			v3 = v3 * qc::VRMetersToUnits();
			qc::VR_EH_HandTo(G->vr_et_at - v3, 0.0f);
			// VR_ET_To(10);
			qc::VR_ET_To(10.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 10 && t > 0.2)
		t51 = t > 0.200000003f;
		if ((G->vr_et_s == 10.0f) && t51)
		{
			// VR_Test_Check(vr_et_w.vr_stick_slide == vr_et_v, sprintf("half a cm doesn't move it (slid %.2f to %.2f)", vr_et_v, vr_et_w.vr_stick_slide));
			t49 = E(G->vr_et_w)->vr_stick_slide == G->vr_et_v;
			QBUILTIN(qb::sprintf, QSTR(59158, "half a cm doesn't move it (slid %.2f to %.2f)"), G->vr_et_v, E(G->vr_et_w)->vr_stick_slide);
			qc::VR_Test_Check(t49, QI(F(OFS_RETURN)));
			// VR_EH_HandTo(vr_et_at - vr_et_w.vr_stick_dir * (max(0, vr_et_w.vr_hold_err) + (vr_et_w.vr_stick_depth + vr_et_w.vr_stick_slide) + (max(0, cvar_hget(cvarh_vr_emb
			v3 = E(G->vr_et_w)->vr_stick_dir;
			t49 = qbi::max_(0.0f, E(G->vr_et_w)->vr_hold_err) + (E(G->vr_et_w)->vr_stick_depth + E(G->vr_et_w)->vr_stick_slide);
			t51 = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_embed_hold_axe_tug)) + 3.0f;
			t51 = t51 * 0.00999999978f;
			t51 = t51 * qc::VRMetersToUnits();
			qc::VR_EH_HandTo(G->vr_et_at - (v3 * (t49 + t51)), 0.200000003f);
			// VR_ET_To(11);
			qc::VR_ET_To(11.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 11 && (w == world || t > 1))
		t49 = G->vr_et_s == 11.0f;
		if (QI(t49))
		{
			t51 = (w == G->world.ofs ()) || (t > 1.0f);
		}
		if (t49 && t51)
		{
			// VR_Test_Check(w == world && VRGetEntWeapon(p, h) == WID_AXE, sprintf("pulled a few cm: free, in the hand (holds %g)", VRGetEntWeapon(p, h)));
			t49 = w == G->world.ofs () && ((E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand))) == 2.0f;
			QBUILTIN(qb::sprintf, QSTR(59159, "pulled a few cm: free, in the hand (holds %g)"), (E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand)));
			qc::VR_Test_Check(t49, QI(F(OFS_RETURN)));
			// VR_EH_NextCase();
			qc::VR_EH_NextCase();
		}
		// return;
s286415:
		return;
	}
	// if(vr_et_case == 6)
	if (G->vr_et_case == 6.0f)
	{
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// if(VR_EH_Blow(WID_SWORD, 6, 0, FALSE, t))
			t49 = qc::VR_EH_Blow(13.0f, 6.0f, 0.0f, G->cVR_OffHand, t) != 0.0f;
			if (!QI(t49)) goto s286912;
			// VR_Test_Check(w != world && VR_AxeStick_InMonster(w) && w.vr_stick_embed == AXESTICK_POINT, sprintf("a stab at 6 m/s is stuck by its point (holds %g)", VRGetEnt
			t49 = (w != G->world.ofs () && qc::VR_AxeStick_InMonster(w)) && E(w)->vr_stick_embed == G->TRUE_;
			QBUILTIN(qb::sprintf, QSTR(59160, "a stab at 6 m/s is stuck by its point (holds %g)"), (E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand)));
			qc::VR_Test_Check(t49, QI(F(OFS_RETURN)));
			// if(w == world)
			if (w == G->world.ofs ())
			{
				// VR_EH_NextCase();
				qc::VR_EH_NextCase();
				// return;
				return;
			}
			// vr_et_w = w;
			G->vr_et_w = Ent (w);
			// VR_Test_Check(vr_et_m.health < vr_et_m.max_health, sprintf("its blow dealt (health %g)", vr_et_m.health));
			t49 = E(G->vr_et_m)->health < E(G->vr_et_m)->max_health;
			QBUILTIN(qb::sprintf, QSTR(59161, "its blow dealt (health %g)"), E(G->vr_et_m)->health);
			qc::VR_Test_Check(t49, QI(F(OFS_RETURN)));
			// VR_Test_Check(VR_Melee_Thing(p, h) == VR_MTHING_NONE, "the hand strikes nothing while it holds it");
			F(OFS_RETURN) = qc::VR_Melee_Thing(p, h);
			qc::VR_Test_Check(float(F(OFS_RETURN) == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_), QSTR(59162, "the hand strikes nothing while it holds it"));
			// VR_Test_Check(VR_Hand_HeldOff(p, h), "the hand is held off");
			qc::VR_Test_Check(qc::VR_Hand_HeldOff(p, h), QSTR(59163, "the hand is held off"));
			// VR_Test_Check(VR_Hand_Free(p, VRGetOtherHand(h), 0), "the other hand is free (to climb, to grab)");
			qc::VR_Test_Check(qc::VR_Hand_Free(p, (G->cVR_OffHand * (h != G->cVR_OffHand)) + (h == G->cVR_OffHand), 0.0f), QSTR(59164, "the other hand is free (to climb, to grab)"));
			// VR_ET_To(10);
			qc::VR_ET_To(10.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 10 && (vr_et_w.vr_stick_goal == 0 || t > 1))
		t64 = G->vr_et_s == 10.0f;
		if (QI(t64))
		{
			t65 = (E(G->vr_et_w)->vr_stick_goal == 0.0f) || (t > 1.0f);
		}
		if (t64 && t65)
		{
			// float depth = vr_et_w.vr_stick_depth + vr_et_w.vr_stick_slide;
			depth = E(G->vr_et_w)->vr_stick_depth + E(G->vr_et_w)->vr_stick_slide;
			// float share = depth / vr_et_w.vr_stick_bladelen;
			share = depth / E(G->vr_et_w)->vr_stick_bladelen;
			// VR_Test_Check(share >= 0.3 && share <= 0.62, sprintf("in by its speed: %.0f%% of the blade (%.1f of %.1f)", share * 100, depth, vr_et_w.vr_stick_bladelen));
			t64 = (share >= 0.300000012f) && (share <= 0.620000005f);
			QBUILTIN(qb::sprintf, QSTR(59165, "in by its speed: %.0f%% of the blade (%.1f of %.1f)"), share * 100.0f, depth, E(G->vr_et_w)->vr_stick_bladelen);
			qc::VR_Test_Check(t64, QI(F(OFS_RETURN)));
			// VR_ET_CheckTip(vr_et_w);
			qc::VR_ET_CheckTip(G->vr_et_w.ofs ());
			// vr_et_v = vr_et_w.vr_stick_slide;
			G->vr_et_v = E(G->vr_et_w)->vr_stick_slide;
			// vr_et_v2 = vr_et_m.health;
			G->vr_et_v2 = E(G->vr_et_m)->health;
			// vr_et_at = VRGetHandPos(h);
			G->vr_et_at = (E(G->self)->handpos * float(h != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(h == G->cVR_OffHand));
			// vr_eh_sounds = vr_embed_slidesounds;
			G->vr_eh_sounds = G->vr_embed_slidesounds;
			// vr_eh_bloods = vr_embed_slidebloods;
			G->vr_eh_bloods = G->vr_embed_slidebloods;
			// vr_eh_spurts = vr_embed_woundruns;
			G->vr_eh_spurts = G->vr_embed_woundruns;
			// vector a0 = vr_et_w.vr_stick_dir;
			a0 = E(G->vr_et_w)->vr_stick_dir;
			// VR_EH_HandTo(vr_et_at + a0 * 6, 0.3); // (6 units deeper)
			qc::VR_EH_HandTo(G->vr_et_at + (a0 * 6.0f), 0.300000012f);
			// VR_ET_To(11);
			qc::VR_ET_To(11.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 11 && t > 0.6)
		if ((G->vr_et_s == 11.0f) && (t > 0.600000024f))
		{
			// VR_Test_Check(vr_et_w.vr_stick_slide > vr_et_v + 1, sprintf("pushed: it slides deeper (%.1f to %.1f; the hand moved %.1f)", vr_et_v, vr_et_w.vr_stick_slide, vle
			t65 = E(G->vr_et_w)->vr_stick_slide > (G->vr_et_v + 1.0f);
			F(OFS_RETURN) = qbi::vlen(((E(G->self)->handpos * float(h != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(h == G->cVR_OffHand))) - G->vr_et_at);
			QBUILTIN(qb::sprintf, QSTR(59166, "pushed: it slides deeper (%.1f to %.1f; the hand moved %.1f)"), G->vr_et_v, E(G->vr_et_w)->vr_stick_slide, F(OFS_RETURN));
			qc::VR_Test_Check(t65, QI(F(OFS_RETURN)));
			// VR_Test_Check(VR_AxeStick_InMonster(vr_et_w) && VR_EH_Blade() == vr_et_w, "held still");
			t65 = qc::VR_AxeStick_InMonster(G->vr_et_w.ofs ());
			t67 = t65 != 0.0f;
			if (QI(t67))
			{
				I(OFS_RETURN) = qc::VR_EH_Blade();
				t67 = I(OFS_RETURN) == G->vr_et_w.ofs ();
			}
			qc::VR_Test_Check(float(t65 && t67), QSTR(59167, "held still"));
			// VR_Test_Check(vr_et_m.health >= vr_et_v2 - 5, sprintf("sliding deeper deals nothing but the bleeding (%g to %g)", vr_et_v2, vr_et_m.health));
			t65 = E(G->vr_et_m)->health >= (G->vr_et_v2 - 5.0f);
			QBUILTIN(qb::sprintf, QSTR(59168, "sliding deeper deals nothing but the bleeding (%g to %g)"), G->vr_et_v2, E(G->vr_et_m)->health);
			qc::VR_Test_Check(t65, QI(F(OFS_RETURN)));
			// VR_Test_Check(vr_embed_slidesounds > vr_eh_sounds, sprintf("sliding deeper sounds (%g)", vr_embed_slidesounds - vr_eh_sounds));
			t65 = G->vr_embed_slidesounds > G->vr_eh_sounds;
			QBUILTIN(qb::sprintf, QSTR(59169, "sliding deeper sounds (%g)"), G->vr_embed_slidesounds - G->vr_eh_sounds);
			qc::VR_Test_Check(t65, QI(F(OFS_RETURN)));
			// VR_Test_Check(vr_embed_slidebloods > vr_eh_bloods, sprintf("sliding deeper spurts blood (%g)", vr_embed_slidebloods - vr_eh_bloods));
			t65 = G->vr_embed_slidebloods > G->vr_eh_bloods;
			QBUILTIN(qb::sprintf, QSTR(59170, "sliding deeper spurts blood (%g)"), G->vr_embed_slidebloods - G->vr_eh_bloods);
			qc::VR_Test_Check(t65, QI(F(OFS_RETURN)));
			// VR_Test_Check(vr_embed_woundruns > vr_eh_spurts, sprintf("the wound runs (%g words)", vr_embed_woundruns - vr_eh_spurts));
			t65 = G->vr_embed_woundruns > G->vr_eh_spurts;
			QBUILTIN(qb::sprintf, QSTR(59171, "the wound runs (%g words)"), G->vr_embed_woundruns - G->vr_eh_spurts);
			qc::VR_Test_Check(t65, QI(F(OFS_RETURN)));
			// VR_Test_Check(bladewoundage(vr_et_w) > 0, sprintf("its stream is pouring (for %.2f s)", bladewoundage(vr_et_w)));
			t65 = QBUILTINF(qb::bladewoundage, G->vr_et_w) > 0.0f;
			QBUILTIN(qb::bladewoundage, G->vr_et_w);
			QBUILTIN(qb::sprintf, QSTR(59172, "its stream is pouring (for %.2f s)"), F(OFS_RETURN));
			qc::VR_Test_Check(t65, QI(F(OFS_RETURN)));
			// float sShallow = VR_Embed_Stick(vr_et_w, 0, FALSE);
			sShallow = qc::VR_Embed_Stick(G->vr_et_w.ofs (), 0.0f, G->cVR_OffHand);
			// float sDeep = VR_Embed_Stick(vr_et_w, 1, FALSE);
			sDeep = qc::VR_Embed_Stick(G->vr_et_w.ofs (), 1.0f, G->cVR_OffHand);
			// float rShallow = VR_Embed_Rate(vr_et_w, 0, FALSE);
			rShallow = qc::VR_Embed_Rate(G->vr_et_w.ofs (), 0.0f, G->cVR_OffHand);
			// float rDeep = VR_Embed_Rate(vr_et_w, 1, FALSE);
			rDeep = qc::VR_Embed_Rate(G->vr_et_w.ofs (), 1.0f, G->cVR_OffHand);
			// VR_Test_Check(sDeep > sShallow && rDeep < rShallow, sprintf("the deeper the harder: stick %.1f to %.1f cm, slide %.0f to %.0f cm/s", sShallow, sDeep, rShallow, 
			t65 = (sDeep > sShallow) && (rDeep < rShallow);
			QBUILTIN(qb::sprintf, QSTR(59173, "the deeper the harder: stick %.1f to %.1f cm, slide %.0f to ..."), sShallow, sDeep, rShallow, rDeep);
			qc::VR_Test_Check(t65, QI(F(OFS_RETURN)));
			// VR_Test_Check(VR_Embed_Stick(vr_et_w, 0.5, TRUE) < VR_Embed_Stick(vr_et_w, 0.5, FALSE), "less in a dead body");
			F(OFS_RETURN) = qc::VR_Embed_Stick(G->vr_et_w.ofs (), 0.5f, G->TRUE_);
			t65 = F(OFS_RETURN);
			qc::VR_Test_Check(float(t65 < qc::VR_Embed_Stick(G->vr_et_w.ofs (), 0.5f, G->cVR_OffHand)), QSTR(59174, "less in a dead body"));
			// vr_et_v = vr_et_w.vr_stick_slide;
			G->vr_et_v = E(G->vr_et_w)->vr_stick_slide;
			// vr_et_at = VRGetHandPos(h);
			G->vr_et_at = (E(G->self)->handpos * float(h != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(h == G->cVR_OffHand));
			// VR_EH_HandTo(vr_et_at - vr_et_w.vr_stick_dir * (max(0, vr_et_w.vr_hold_err) + 7), 0.3); // (past the gap, a little out)
			v12 = E(G->vr_et_w)->vr_stick_dir;
			t67 = qbi::max_(0.0f, E(G->vr_et_w)->vr_hold_err) + 7.0f;
			qc::VR_EH_HandTo(G->vr_et_at - (v12 * t67), 0.300000012f);
			// VR_ET_To(12);
			qc::VR_ET_To(12.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 12 && t > 0.6)
		if ((G->vr_et_s == 12.0f) && (t > 0.600000024f))
		{
			// VR_Test_Check(vr_et_w.vr_stick_slide < vr_et_v - 1 && VR_EH_Blade() == vr_et_w, sprintf("pulled a little: it slides out, still in (%.1f to %.1f)", vr_et_v, vr_e
			t68 = G->vr_et_v - 1.0f;
			t67 = E(G->vr_et_w)->vr_stick_slide < t68;
			if (QI(t67))
			{
				I(OFS_RETURN) = qc::VR_EH_Blade();
				t68 = I(OFS_RETURN) == G->vr_et_w.ofs ();
			}
			t67 = t67 && t68;
			QBUILTIN(qb::sprintf, QSTR(59175, "pulled a little: it slides out, still in (%.1f to %.1f)"), G->vr_et_v, E(G->vr_et_w)->vr_stick_slide);
			qc::VR_Test_Check(t67, QI(F(OFS_RETURN)));
			// vr_et_v = vr_et_w.vr_stick_slide;
			G->vr_et_v = E(G->vr_et_w)->vr_stick_slide;
			// vr_et_w.vr_hold_err = vr_et_w.vr_hold_err + 8;
			Ent (G->vr_et_w).set (&qfields::vr_hold_err, E(G->vr_et_w)->vr_hold_err + 8.0f);
			// vr_et_w.vr_hold_slack = max(0, vr_et_w.vr_hold_err);
			F(OFS_RETURN) = qbi::max_(0.0f, E(G->vr_et_w)->vr_hold_err);
			Ent (G->vr_et_w).set (&qfields::vr_hold_slack, F(OFS_RETURN));
			// vr_et_at = VRGetHandPos(h);
			G->vr_et_at = (E(G->self)->handpos * float(h != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(h == G->cVR_OffHand));
			// VR_EH_HandTo(vr_et_at - vr_et_w.vr_stick_dir * 8, 0.2);
			qc::VR_EH_HandTo(G->vr_et_at - (E(G->vr_et_w)->vr_stick_dir * 8.0f), 0.200000003f);
			// VR_ET_To(15);
			qc::VR_ET_To(15.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 15 && t > 0.4)
		t69 = t > 0.400000006f;
		if ((G->vr_et_s == 15.0f) && t69)
		{
			// VR_Test_Check(vr_et_w.vr_stick_slide == vr_et_v && VR_EH_Blade() == vr_et_w, sprintf("the real hand back to the drawn one moves nothing (%.2f to %.2f)", vr_et_v
			t68 = E(G->vr_et_w)->vr_stick_slide == G->vr_et_v;
			if (QI(t68))
			{
				I(OFS_RETURN) = qc::VR_EH_Blade();
				t69 = I(OFS_RETURN) == G->vr_et_w.ofs ();
			}
			t68 = t68 && t69;
			QBUILTIN(qb::sprintf, QSTR(59176, "the real hand back to the drawn one moves nothing (%.2f to %..."), G->vr_et_v, E(G->vr_et_w)->vr_stick_slide);
			qc::VR_Test_Check(t68, QI(F(OFS_RETURN)));
			// vr_et_v2 = vr_et_m.health;
			G->vr_et_v2 = E(G->vr_et_m)->health;
			// vr_et_m.health = 1000;
			Ent (G->vr_et_m).set (&qfields::health, 1000.0f);
			// VR_ET_To(16);
			qc::VR_ET_To(16.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 16 && t > cvar_hget(cvarh_vr_gore_streams_time) * 1.25 + 0.2)
		t68 = G->vr_et_s == 16.0f;
		if (QI(t68))
		{
			t69 = qbi::cvar_hget(G->cvarh_vr_gore_streams_time) * 1.25f;
			t69 = t > (t69 + 0.200000003f);
		}
		if (t68 && t69)
		{
			// VR_Test_Check(bladewoundage(vr_et_w) > cvar_hget(cvarh_vr_gore_streams_time) * 1.25, sprintf("its stream outlasts any timed one (pouring %.1f s; those at most %
			QBUILTIN(qb::bladewoundage, G->vr_et_w);
			t68 = F(OFS_RETURN);
			t69 = qbi::cvar_hget(G->cvarh_vr_gore_streams_time) * 1.25f;
			t68 = t68 > t69;
			QBUILTIN(qb::bladewoundage, G->vr_et_w);
			t69 = F(OFS_RETURN);
			t70 = qbi::cvar_hget(G->cvarh_vr_gore_streams_time) * 1.25f;
			QBUILTIN(qb::sprintf, QSTR(59177, "its stream outlasts any timed one (pouring %.1f s; those at ..."), t69, t70);
			qc::VR_Test_Check(t68, QI(F(OFS_RETURN)));
			// vr_et_m.health = vr_et_v2;
			Ent (G->vr_et_m).set (&qfields::health, G->vr_et_v2);
			// vr_et_at = VRGetHandPos(h);
			G->vr_et_at = (E(G->self)->handpos * float(h != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(h == G->cVR_OffHand));
			// vr_eh_in0 = vr_et_w.vr_stick_depth + vr_et_w.vr_stick_slide;
			G->vr_eh_in0 = E(G->vr_et_w)->vr_stick_depth + E(G->vr_et_w)->vr_stick_slide;
			// vr_eh_sounds = vr_embed_slidesounds;
			G->vr_eh_sounds = G->vr_embed_slidesounds;
			// vr_eh_bloods = vr_embed_slidebloods;
			G->vr_eh_bloods = G->vr_embed_slidebloods;
			// VR_EH_HandTo(vr_et_at - vr_et_w.vr_stick_dir * (vr_eh_in0 + 12), 1.6); // (slowly, right out)
			qc::VR_EH_HandTo(G->vr_et_at - (E(G->vr_et_w)->vr_stick_dir * (G->vr_eh_in0 + 12.0f)), 1.60000002f);
			// VR_ET_To(13);
			qc::VR_ET_To(13.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 13 && (w == world || t > 4))
		t69 = G->vr_et_s == 13.0f;
		if (QI(t69))
		{
			t70 = (w == G->world.ofs ()) || (t > 4.0f);
		}
		if (t69 && t70)
		{
			// VR_Test_Check(w == world && VRGetEntWeapon(p, h) == WID_SWORD, sprintf("pulled right out: free, in the hand (holds %g)", VRGetEntWeapon(p, h)));
			t69 = w == G->world.ofs () && ((E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand))) == 13.0f;
			QBUILTIN(qb::sprintf, QSTR(59178, "pulled right out: free, in the hand (holds %g)"), (E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand)));
			qc::VR_Test_Check(t69, QI(F(OFS_RETURN)));
			// VR_Test_Check(vlen(VRGetHandPos(h) - vr_et_at) >= vr_eh_in0 - 0.5, sprintf("the hand pulled as far as it was in: %.1f units for %.1f", vlen(VRGetHandPos(h) - vr
			t78 = qbi::vlen(((E(G->self)->handpos * float(h != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(h == G->cVR_OffHand))) - G->vr_et_at) >= (G->vr_eh_in0 - 0.5f);
			F(OFS_RETURN) = qbi::vlen(((E(G->self)->handpos * float(h != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(h == G->cVR_OffHand))) - G->vr_et_at);
			QBUILTIN(qb::sprintf, QSTR(59179, "the hand pulled as far as it was in: %.1f units for %.1f"), F(OFS_RETURN), G->vr_eh_in0);
			qc::VR_Test_Check(t78, QI(F(OFS_RETURN)));
			// VR_Test_Check(vr_embed_slidesounds > vr_eh_sounds, sprintf("sliding out sounds (%g)", vr_embed_slidesounds - vr_eh_sounds));
			t78 = G->vr_embed_slidesounds > G->vr_eh_sounds;
			QBUILTIN(qb::sprintf, QSTR(59102, "sliding out sounds (%g)"), G->vr_embed_slidesounds - G->vr_eh_sounds);
			qc::VR_Test_Check(t78, QI(F(OFS_RETURN)));
			// VR_Test_Check(vr_embed_slidebloods > vr_eh_bloods, sprintf("sliding out spurts blood (%g)", vr_embed_slidebloods - vr_eh_bloods));
			t78 = G->vr_embed_slidebloods > G->vr_eh_bloods;
			QBUILTIN(qb::sprintf, QSTR(59180, "sliding out spurts blood (%g)"), G->vr_embed_slidebloods - G->vr_eh_bloods);
			qc::VR_Test_Check(t78, QI(F(OFS_RETURN)));
			// vr_et_v = vr_et_m.health;
			G->vr_et_v = E(G->vr_et_m)->health;
			// VR_EH_HandTo(VRGetHandPos(h) - vr_eh_fw * 4, 0.05);
			v28 = (E(G->self)->handpos * float(h != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(h == G->cVR_OffHand));
			qc::VR_EH_HandTo(v28 - (G->vr_eh_fw * 4.0f), 0.0500000007f);
			// VR_ET_To(14);
			qc::VR_ET_To(14.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 14 && t > 0.12)
		if ((G->vr_et_s == 14.0f) && (t > 0.119999997f))
		{
			// VR_Test_Check(vr_et_m.health == vr_et_v, sprintf("pulling out struck nothing (%g to %g)", vr_et_v, vr_et_m.health));
			t80 = E(G->vr_et_m)->health == G->vr_et_v;
			QBUILTIN(qb::sprintf, QSTR(59181, "pulling out struck nothing (%g to %g)"), G->vr_et_v, E(G->vr_et_m)->health);
			qc::VR_Test_Check(t80, QI(F(OFS_RETURN)));
			// VR_Test_Check(bladewoundage(vr_et_w) == 0, sprintf("the blade out, its stream stopped (%.2f s)", bladewoundage(vr_et_w)));
			t80 = QBUILTINF(qb::bladewoundage, G->vr_et_w) == 0.0f;
			QBUILTIN(qb::bladewoundage, G->vr_et_w);
			QBUILTIN(qb::sprintf, QSTR(59182, "the blade out, its stream stopped (%.2f s)"), F(OFS_RETURN));
			qc::VR_Test_Check(t80, QI(F(OFS_RETURN)));
			// VR_EH_NextCase();
			qc::VR_EH_NextCase();
		}
		// return;
s286912:
		return;
	}
	// if(vr_et_case == 7)
	if (G->vr_et_case == 7.0f)
	{
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// if(VR_EH_Blow(WID_SWORD, 6, 0, FALSE, t))
			t80 = qc::VR_EH_Blow(13.0f, 6.0f, 0.0f, G->cVR_OffHand, t) != 0.0f;
			if (!QI(t80)) goto s287038;
			// vr_et_w = w;
			G->vr_et_w = Ent (w);
			// VR_Test_Check(w != world, "stuck");
			qc::VR_Test_Check(float(w != G->world.ofs ()), QSTR(57548, "stuck"));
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
		// else if(vr_et_s == 10 && vr_et_w.vr_stick_goal == 0)
		t80 = G->vr_et_s == 10.0f;
		if (QI(t80))
		{
			t81 = E(G->vr_et_w)->vr_stick_goal == 0.0f;
		}
		if (t80 && t81)
		{
			// vector side = '0 0 1';
			side = glm::vec3(0.0f, 0.0f, 1.0f);
			// VR_EH_HandTo(VRGetHandPos(h) + side * 3, 0); // (a little: 3 units, under its break)
			v31 = (E(G->self)->handpos * float(h != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(h == G->cVR_OffHand));
			qc::VR_EH_HandTo(v31 + (side * 3.0f), 0.0f);
			// VR_ET_To(11);
			qc::VR_ET_To(11.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 11 && t > 0.15)
		if ((G->vr_et_s == 11.0f) && (t > 0.150000006f))
		{
			// VR_Test_Check(VR_EH_Blade() == vr_et_w, "a little off its axis: still held");
			I(OFS_RETURN) = qc::VR_EH_Blade();
			qc::VR_Test_Check(float(I(OFS_RETURN) == G->vr_et_w.ofs ()), QSTR(59183, "a little off its axis: still held"));
			// VR_EH_HandTo(VRGetHandPos(h) + '0 0 1' * 12, 0.05);
			qc::VR_EH_HandTo(((E(G->self)->handpos * float(h != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(h == G->cVR_OffHand))) + glm::vec3(0.0f, 0.0f, 12.0f), 0.0500000007f);
			// VR_ET_To(12);
			qc::VR_ET_To(12.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 12 && (w == world || t > 0.5))
		t82 = G->vr_et_s == 12.0f;
		if (QI(t82))
		{
			t83 = (w == G->world.ofs ()) || (t > 0.5f);
		}
		if (t82 && t83)
		{
			// VR_Test_Check(w == world && VRGetEntWeapon(p, h) == WID_SWORD, sprintf("pulled hard off its axis: free, in the hand (holds %g)", VRGetEntWeapon(p, h)));
			t82 = w == G->world.ofs () && ((E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand))) == 13.0f;
			QBUILTIN(qb::sprintf, QSTR(59184, "pulled hard off its axis: free, in the hand (holds %g)"), (E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand)));
			qc::VR_Test_Check(t82, QI(F(OFS_RETURN)));
			// vr_et_v = vr_et_m.health;
			G->vr_et_v = E(G->vr_et_m)->health;
			// VR_EH_HandTo(VRGetHandPos(h) + vr_eh_fw * 6, 0.1); // (a fast yank back the way it came, within the moment)
			v37 = (E(G->self)->handpos * float(h != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(h == G->cVR_OffHand));
			qc::VR_EH_HandTo(v37 + (G->vr_eh_fw * 6.0f), 0.100000001f);
			// VR_ET_To(13);
			qc::VR_ET_To(13.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 13 && t > 0.15)
		if ((G->vr_et_s == 13.0f) && (t > 0.150000006f))
		{
			// VR_Test_Check(vr_et_m.health == vr_et_v, sprintf("a yank just out strikes nothing (%g to %g)", vr_et_v, vr_et_m.health));
			t91 = E(G->vr_et_m)->health == G->vr_et_v;
			QBUILTIN(qb::sprintf, QSTR(59185, "a yank just out strikes nothing (%g to %g)"), G->vr_et_v, E(G->vr_et_m)->health);
			qc::VR_Test_Check(t91, QI(F(OFS_RETURN)));
			// VR_EH_NextCase();
			qc::VR_EH_NextCase();
		}
		// return;
s287038:
		return;
	}
	// if(vr_et_case == 8)
	if (G->vr_et_case == 8.0f)
	{
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// if(VR_EH_Blow(WID_SWORD, 6, 0, FALSE, t))
			t91 = qc::VR_EH_Blow(13.0f, 6.0f, 0.0f, G->cVR_OffHand, t) != 0.0f;
			if (!QI(t91)) goto s287339;
			// vr_et_w = w;
			G->vr_et_w = Ent (w);
			// VR_Test_Check(w != world, "stuck");
			qc::VR_Test_Check(float(w != G->world.ofs ()), QSTR(57548, "stuck"));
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
		// else if(vr_et_s == 10 && vr_et_w.vr_stick_goal == 0)
		t91 = G->vr_et_s == 10.0f;
		if (QI(t91))
		{
			t92 = E(G->vr_et_w)->vr_stick_goal == 0.0f;
		}
		if (t91 && t92)
		{
			// vr_et_at = vr_et_w.vr_stick_ang;
			G->vr_et_at = E(G->vr_et_w)->vr_stick_ang;
			// localcmd("-grabmain\n");
			QBUILTIN(qb::localcmd, QSTR(59186, "-grabmain\n"));
			// VR_ET_To(11);
			qc::VR_ET_To(11.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 11 && !VR_HandGrabUtil_IsHandGrabbing(p, h) && t > 0.1)
		t91 = G->vr_et_s == 11.0f;
		if (QI(t91))
		{
			t97 = (!(!(float)((int)E(p)->vrbits0 & (int)G->FL_CLIENT_))) * (h != G->cVR_OffHand);
			t99 = (float)((int)E(p)->vrbits0 & (int)G->VR_ATT_DAGGER_);
			t100 = !t99;
			t92 = !(t97 + ((!t100) * (h == G->cVR_OffHand)));
		}
		t91 = t91 && t92;
		if (t91 && (t > 0.100000001f))
		{
			// VR_Test_Check(VR_AxeStick_InMonster(vr_et_w) && vr_et_w.movetype == MOVETYPE_NONE, sprintf("let go: it stays in the body, not thrown (kind %g)", vr_et_w.vr_stic
			t91 = qc::VR_AxeStick_InMonster(G->vr_et_w.ofs ());
			t92 = t91 != 0.0f;
			if (QI(t92))
			{
				t92 = E(G->vr_et_w)->movetype == G->cVR_OffHand;
			}
			t91 = t91 && t92;
			QBUILTIN(qb::sprintf, QSTR(59187, "let go: it stays in the body, not thrown (kind %g)"), E(G->vr_et_w)->vr_stick_kind);
			qc::VR_Test_Check(t91, QI(F(OFS_RETURN)));
			// VR_Test_Check(VR_Hand_Free(p, h, 0) && VRIsHandWeaponless(p, h), "the hand free, empty");
			t91 = qc::VR_Hand_Free(p, h, 0.0f);
			if (t91 != 0.0f)
			{
				t99 = ((E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand))) == 0.0f;
			}
			qc::VR_Test_Check(float(t91 && t99), QSTR(59188, "the hand free, empty"));
			// vr_et_v = vr_et_m.health;
			G->vr_et_v = E(G->vr_et_m)->health;
			// localcmd("vr_mock_hand_aim main off\n");
			QBUILTIN(qb::localcmd, QSTR(59189, "vr_mock_hand_aim main off\n"));
			// VR_ET_To(12);
			qc::VR_ET_To(12.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 12 && t > 1.1)
		if ((G->vr_et_s == 12.0f) && (t > 1.10000002f))
		{
			// VR_Test_Check(vr_et_m.health <= vr_et_v - 3, sprintf("it bleeds it left in (%g to %g)", vr_et_v, vr_et_m.health));
			t91 = E(G->vr_et_m)->health <= (G->vr_et_v - 3.0f);
			QBUILTIN(qb::sprintf, QSTR(59190, "it bleeds it left in (%g to %g)"), G->vr_et_v, E(G->vr_et_m)->health);
			qc::VR_Test_Check(t91, QI(F(OFS_RETURN)));
			// vector toHilt = vr_et_w.origin - p.origin;
			toHilt = E(G->vr_et_w)->origin - E(p)->origin;
			// toHilt_z = 0;
			toHilt.z = 0.0f;
			// if(vlen(toHilt) > 36)
			t91 = qbi::vlen(toHilt) > 36.0f;
			if (QI(t91))
			{
				// setorigin(p, p.origin + normalize(toHilt) * (vlen(toHilt) - 36));
				v36 = E(p)->origin;
				QSETV(OFS_RETURN, qbi::normalize(toHilt));
				v37 = QV(OFS_RETURN);
				t91 = qbi::vlen(toHilt) - 36.0f;
				QBUILTIN(qb::setorigin, p, v36 + (v37 * t91));
				// p.velocity = '0 0 0';
				Ent (p).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
			}
			// vr_eh_end = vr_et_w.origin;
			G->vr_eh_end = E(G->vr_et_w)->origin;
			// VR_EH_HandTo(vr_eh_end, 0);
			qc::VR_EH_HandTo(G->vr_eh_end, 0.0f);
			// vr_et_v2 = 0;
			G->vr_et_v2 = 0.0f;
			// VR_ET_To(13);
			qc::VR_ET_To(13.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 13 && t > 0.1 && vlen(VRGetHandPos(h) - vr_et_w.origin) > 2 && vr_et_v2 < 10)
		t91 = (G->vr_et_s == 13.0f) && (t > 0.100000001f);
		if (QI(t91))
		{
			v40 = (E(G->self)->handpos * float(h != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(h == G->cVR_OffHand));
			t97 = qbi::vlen(v40 - E(G->vr_et_w)->origin) > 2.0f;
		}
		t91 = t91 && t97;
		if (t91 && (G->vr_et_v2 < 10.0f))
		{
			// vr_eh_end = vr_eh_end + vr_et_w.origin - VRGetHandPos(h);
			G->vr_eh_end = (G->vr_eh_end + E(G->vr_et_w)->origin) - ((E(G->self)->handpos * float(h != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(h == G->cVR_OffHand)));
			// VR_EH_HandTo(vr_eh_end, 0);
			qc::VR_EH_HandTo(G->vr_eh_end, 0.0f);
			// vr_et_v2 = vr_et_v2 + 1;
			G->vr_et_v2 = G->vr_et_v2 + 1.0f;
			// vr_et_t0 = time;
			G->vr_et_t0 = G->time;
			// return;
			return;
		}
		// else if(vr_et_s == 13 && t > 0.1)
		t99 = t > 0.100000001f;
		if ((G->vr_et_s == 13.0f) && t99)
		{
			// localcmd("+grabmain\n");
			QBUILTIN(qb::localcmd, QSTR(59145, "+grabmain\n"));
			// VR_ET_To(14);
			qc::VR_ET_To(14.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 14 && (VR_EH_Blade() != world || t > 0.5))
		t97 = G->vr_et_s == 14.0f;
		if (QI(t97))
		{
			I(OFS_RETURN) = qc::VR_EH_Blade();
			t100 = t > 0.5f;
			t99 = (I(OFS_RETURN) != G->world.ofs ()) || t100;
		}
		if (t97 && t99)
		{
			// VR_Test_Check(VR_EH_Blade() == vr_et_w, sprintf("a grip on it takes it again (kind %g, %.1f from it, gripping %g, its kind %g, v2 %g)", VR_Hand_Kind(p, h), vlen
			I(OFS_RETURN) = qc::VR_EH_Blade();
			t97 = I(OFS_RETURN) == G->vr_et_w.ofs ();
			if (h == G->cVR_OffHand)
			{
				ternary = E(p)->vr_hold_kind_off;
			}
			else
			{
				ternary = E(p)->vr_hold_kind_main;
			}
			v46 = (E(G->self)->handpos * float(h != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(h == G->cVR_OffHand));
			t100 = qbi::vlen(v46 - E(G->vr_et_w)->origin);
			QBUILTIN(qb::sprintf, QSTR(59191, "a grip on it takes it again (kind %g, %.1f from it, gripping..."), ternary, t100, ((!(!(float)((int)E(p)->vrbits0 & (int)G->FL_CLIENT_))) * (h != G->cVR_OffHand)) + ((!(!(float)((int)E(p)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (h == G->cVR_OffHand)), E(G->vr_et_w)->vr_stick_kind, G->vr_et_v2);
			qc::VR_Test_Check(t97, QI(F(OFS_RETURN)));
			// VR_Test_Check(vr_et_w.vr_stick_ang == vr_et_at, "on the same axis (its turn on the limb as it stuck)");
			qc::VR_Test_Check(float(qveq(E(G->vr_et_w)->vr_stick_ang, G->vr_et_at)), QSTR(59192, "on the same axis (its turn on the limb as it stuck)"));
			// VR_Test_Check(VR_AxeStick_InMonster(vr_et_w), "still in the body");
			qc::VR_Test_Check(qc::VR_AxeStick_InMonster(G->vr_et_w.ofs ()), QSTR(59193, "still in the body"));
			// localcmd("-grabmain\n");
			QBUILTIN(qb::localcmd, QSTR(59186, "-grabmain\n"));
			// VR_ET_To(15);
			qc::VR_ET_To(15.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 15 && !VR_HandGrabUtil_IsHandGrabbing(p, h) && t > 0.1)
		t97 = G->vr_et_s == 15.0f && !(((!(!(float)((int)E(p)->vrbits0 & (int)G->FL_CLIENT_))) * (h != G->cVR_OffHand)) + ((!(!(float)((int)E(p)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (h == G->cVR_OffHand)));
		t100 = t > 0.100000001f;
		if (t97 && t100)
		{
			// VR_Test_Check(VR_AxeStick_InMonster(vr_et_w) && VR_Hand_Free(p, h, 0), "let go again: it stays");
			t97 = qc::VR_AxeStick_InMonster(G->vr_et_w.ofs ());
			if (t97 != 0.0f)
			{
				F(OFS_RETURN) = qc::VR_Hand_Free(p, h, 0.0f);
			}
			qc::VR_Test_Check(float(t97 && F(OFS_RETURN)), QSTR(59194, "let go again: it stays"));
			// VR_AxeStick_Tug(vr_et_w, p, h); // (the force grab's flick)
			qc::VR_AxeStick_Tug(G->vr_et_w.ofs (), p, h);
			// VR_ET_To(16);
			qc::VR_ET_To(16.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 16 && (vr_et_w.vr_stick_kind == AXESTICK_OUT || t > 1))
		t97 = G->vr_et_s == 16.0f;
		if (QI(t97))
		{
			t100 = (E(G->vr_et_w)->vr_stick_kind == G->MGH_HORDE_SQUAD_CAT_ERROR_) || (t > 1.0f);
		}
		if (t97 && t100)
		{
			// VR_Test_Check(vr_et_w.vr_stick_kind == AXESTICK_OUT, sprintf("a force grab tugs it out (kind %g)", vr_et_w.vr_stick_kind));
			t97 = E(G->vr_et_w)->vr_stick_kind == G->MGH_HORDE_SQUAD_CAT_ERROR_;
			QBUILTIN(qb::sprintf, QSTR(59195, "a force grab tugs it out (kind %g)"), E(G->vr_et_w)->vr_stick_kind);
			qc::VR_Test_Check(t97, QI(F(OFS_RETURN)));
			// VR_EH_NextCase();
			qc::VR_EH_NextCase();
		}
		// return;
s287339:
		return;
	}
	// if(vr_et_case == 9)
	if (G->vr_et_case == 9.0f)
	{
		// if(vr_et_s == 0)
		if (G->vr_et_s == 0.0f)
		{
			// vr_et_m = VR_ET_Grunt(54);
			G->vr_et_m = Ent (qc::VR_ET_Grunt(54.0f));
			// VR_ET_To(1);
			qc::VR_ET_To(1.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 1 && t > 0.1)
		if ((G->vr_et_s == 1.0f) && (t > 0.100000001f))
		{
			// VR_AgArmor_Give(vr_et_m, 1, 1023);
			qc::VR_AgArmor_Give(G->vr_et_m.ofs (), 1.0f, 1023.0f);
			// vector to = normalize(p.origin - vr_et_m.origin);
			to = qbi::normalize(E(p)->origin - E(G->vr_et_m)->origin);
			// float found = FALSE;
			found = 0.0f;
			// vr_et_v = vr_ar_fx_sparks;
			G->vr_et_v = G->vr_ar_fx_sparks;
			// vector at = '0 0 0';
			at = glm::vec3(0.0f, 0.0f, 0.0f);
			// for(float z = -14; z <= 26 && !found; z = z + 2)
			z = -14.0f;
			for (;;)
			{
				frame.loop (4);
				if (!((z <= 26.0f) && (!found))) break;
				// at = vr_et_m.origin + to * 10 + '0 0 1' * z;
				v45 = E(G->vr_et_m)->origin + (to * 10.0f);
				at = v45 + (glm::vec3(0.0f, 0.0f, 1.0f) * z);
				// entity pw = CreateThrownWeapon(p, WID_SWORD, 0, WeaponInst_New(0), at + to * 20, '0 0 0', '0 0 0', '0 0 0', FALSE, FALSE, 0);
				I(OFS_RETURN) = qc::WeaponInst_New(0.0f);
				F(54559) = G->cVR_OffHand;
				F(54562) = G->cVR_OffHand;
				F(54605) = 0.0f;
				pw = QCALLI(qc::CreateThrownWeapon, p, 13.0f, 0.0f, F(OFS_RETURN), at + (to * 20.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
				// pw.throwhit = QVR_THROWHIT_HIT;
				Ent (pw).set (&qfields::throwhit, G->TRUE_);
				// vr_embed_stabbing = TRUE;
				G->vr_embed_stabbing = G->TRUE_;
				// float stuck9 = embedstick(pw, vr_et_m, at, to * -200, -1);
				stuck9 = QBUILTINF(qb::embedstick, pw, G->vr_et_m, at, to * -200.0f, -1.0f);
				// vr_embed_stabbing = FALSE;
				G->vr_embed_stabbing = G->cVR_OffHand;
				// found = !stuck9;
				found = !stuck9;
				// remove(pw);
				QBUILTIN(qb::remove, pw);
				// }
				z = z + 2.0f;
			}
			// VR_Test_Check(found, sprintf("a plate stops a hand's stab at %v", at));
			QBUILTIN(qb::sprintf, QSTR(59197, "a plate stops a hand's stab at %v"), at);
			qc::VR_Test_Check(found, QI(F(OFS_RETURN)));
			// VR_Test_Check(vr_ar_fx_sparks > vr_et_v, sprintf("with a spark (%g)", vr_ar_fx_sparks - vr_et_v));
			t97 = G->vr_ar_fx_sparks > G->vr_et_v;
			QBUILTIN(qb::sprintf, QSTR(59118, "with a spark (%g)"), G->vr_ar_fx_sparks - G->vr_et_v);
			qc::VR_Test_Check(t97, QI(F(OFS_RETURN)));
			// vr_et_m.vr_ar_mask = 0;
			Ent (G->vr_et_m).set (&qfields::vr_ar_mask, 0.0f);
			// entity pw2 = CreateThrownWeapon(p, WID_SWORD, 0, WeaponInst_New(0), at + to * 20, '0 0 0', '0 0 0', '0 0 0', FALSE, FALSE, 0);
			I(OFS_RETURN) = qc::WeaponInst_New(0.0f);
			F(54559) = G->cVR_OffHand;
			F(54562) = G->cVR_OffHand;
			F(54605) = 0.0f;
			pw2 = QCALLI(qc::CreateThrownWeapon, p, 13.0f, 0.0f, F(OFS_RETURN), at + (to * 20.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
			// pw2.throwhit = QVR_THROWHIT_HIT;
			Ent (pw2).set (&qfields::throwhit, G->TRUE_);
			// vr_embed_stabbing = TRUE;
			G->vr_embed_stabbing = G->TRUE_;
			// VR_Test_Check(embedstick(pw2, vr_et_m, at, to * -200, -1), "the plates broken: it stays in, there");
			qc::VR_Test_Check(QBUILTINF(qb::embedstick, pw2, G->vr_et_m, at, to * -200.0f, -1.0f), QSTR(59198, "the plates broken: it stays in, there"));
			// vr_embed_stabbing = FALSE;
			G->vr_embed_stabbing = G->cVR_OffHand;
			// VR_EH_NextCase();
			qc::VR_EH_NextCase();
		}
		// return;
		return;
	}
	// if(vr_et_case == 10)
	if (G->vr_et_case == 10.0f)
	{
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// if(VR_EH_Blow(WID_SWORD, 6, 0, FALSE, t))
			t97 = qc::VR_EH_Blow(13.0f, 6.0f, 0.0f, G->cVR_OffHand, t) != 0.0f;
			if (!QI(t97)) goto s287571;
			// vr_et_w = w;
			G->vr_et_w = Ent (w);
			// VR_Test_Check(w != world, "stuck");
			qc::VR_Test_Check(float(w != G->world.ofs ()), QSTR(57548, "stuck"));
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
		// else if(vr_et_s == 10 && t > vr_eh_for + 0.1)
		t97 = G->vr_et_s == 10.0f;
		if (QI(t97))
		{
			t100 = t > (G->vr_eh_for + 0.100000001f);
		}
		if (t97 && t100)
		{
			// vr_et_m.health = 1;
			Ent (G->vr_et_m).set (&qfields::health, 1.0f);
			// T_Damage(vr_et_m, p, p, 2);
			qc::T_Damage(G->vr_et_m.ofs (), p, p, 2.0f);
			// VR_ET_To(11);
			qc::VR_ET_To(11.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 11 && t > 0.5)
		t100 = t > 0.5f;
		if ((G->vr_et_s == 11.0f) && t100)
		{
			// VR_Test_Check(vr_et_m.health <= 0 && VR_EH_Blade() == vr_et_w && VR_AxeStick_InMonster(vr_et_w), sprintf("dead: held still (health %g, kind %g)", vr_et_m.health
			t97 = E(G->vr_et_m)->health <= 0.0f;
			if (QI(t97))
			{
				I(OFS_RETURN) = qc::VR_EH_Blade();
				t100 = I(OFS_RETURN) == G->vr_et_w.ofs ();
			}
			t97 = (t97 && t100) && qc::VR_AxeStick_InMonster(G->vr_et_w.ofs ());
			if (h == G->cVR_OffHand)
			{
				ternary_77530 = E(p)->vr_hold_kind_off;
			}
			else
			{
				ternary_77530 = E(p)->vr_hold_kind_main;
			}
			QBUILTIN(qb::sprintf, QSTR(59199, "dead: held still (health %g, kind %g)"), E(G->vr_et_m)->health, ternary_77530);
			qc::VR_Test_Check(t97, QI(F(OFS_RETURN)));
			// VR_EH_HandTo(VRGetHandPos(h) - vr_et_w.vr_stick_dir * 8, 0.3); // (about 30 cm of hand)
			v49 = (E(G->self)->handpos * float(h != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(h == G->cVR_OffHand));
			qc::VR_EH_HandTo(v49 - (E(G->vr_et_w)->vr_stick_dir * 8.0f), 0.300000012f);
			// VR_ET_To(12);
			qc::VR_ET_To(12.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 12 && (w == world || t > 1.5))
		t100 = G->vr_et_s == 12.0f;
		if (QI(t100))
		{
			t101 = (w == G->world.ofs ()) || (t > 1.5f);
		}
		if (t100 && t101)
		{
			// VR_Test_Check(w == world && VRGetEntWeapon(p, h) == WID_SWORD, sprintf("a tug: in the hand (holds %g)", VRGetEntWeapon(p, h)));
			t100 = w == G->world.ofs () && ((E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand))) == 13.0f;
			QBUILTIN(qb::sprintf, QSTR(59200, "a tug: in the hand (holds %g)"), (E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand)));
			qc::VR_Test_Check(t100, QI(F(OFS_RETURN)));
			// VR_EH_NextCase();
			qc::VR_EH_NextCase();
		}
		// return;
s287571:
		return;
	}
	// if(vr_et_case == 11 || vr_et_case == 12 || vr_et_case == 13)
	t100 = (G->vr_et_case == 11.0f) || (G->vr_et_case == 12.0f);
	t109 = G->vr_et_case == 13.0f;
	if (t100 || t109)
	{
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// if(VR_EH_Blow(WID_SWORD, 6, 0, FALSE, t))
			t100 = qc::VR_EH_Blow(13.0f, 6.0f, 0.0f, G->cVR_OffHand, t) != 0.0f;
			if (!QI(t100)) goto s287694;
			// vr_et_w = w;
			G->vr_et_w = Ent (w);
			// VR_Test_Check(w != world, "stuck");
			qc::VR_Test_Check(float(w != G->world.ofs ()), QSTR(57548, "stuck"));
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
		// else if(vr_et_s == 10 && vr_et_w.vr_stick_goal == 0)
		t100 = G->vr_et_s == 10.0f;
		if (QI(t100))
		{
			t109 = E(G->vr_et_w)->vr_stick_goal == 0.0f;
		}
		if (t100 && t109)
		{
			// if(vr_et_case == 11)
			if (G->vr_et_case == 11.0f)
			{
				// vr_et_m.health = 1;
				Ent (G->vr_et_m).set (&qfields::health, 1.0f);
				// T_Damage(vr_et_m, p, p, 500);
				qc::T_Damage(G->vr_et_m.ofs (), p, p, 500.0f);
				// else if(vr_et_case == 12)
			}
			else if (G->vr_et_case == 12.0f)
			{
				// vr_et_w.vr_stick_cutmark = time;
				Ent (G->vr_et_w).set (&qfields::vr_stick_cutmark, G->time);
				// VR_AxeStick_CutDone(vr_et_m);
				qc::VR_AxeStick_CutDone(G->vr_et_m.ofs ());
				// else
				// remove(vr_et_m); // (the body gone)
			}
			else
			{
				QBUILTIN(qb::remove, G->vr_et_m);
				// vr_et_m = world;
				G->vr_et_m = G->world;
				// VR_ET_To(11);
			}
			qc::VR_ET_To(11.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 11 && (w == world || t > 0.5) && t > 0.05)
		t100 = G->vr_et_s == 11.0f;
		if (QI(t100))
		{
			t109 = (w == G->world.ofs ()) || (t > 0.5f);
		}
		t100 = t100 && t109;
		if (t100 && (t > 0.0500000007f))
		{
			// VR_Test_Check(w == world && VRGetEntWeapon(p, h) == WID_SWORD, sprintf("%s: the hand has it back (holds %g)", vr_et_case == 11 ? "gibbed" : (vr_et_case == 12 ? 
			t100 = w == G->world.ofs () && ((E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand))) == 13.0f;
			if (G->vr_et_case == 11.0f)
			{
				ternary_77531 = QSTR(57819, "gibbed");
			}
			else
			{
				if (G->vr_et_case == 12.0f)
				{
					ternary_77532 = QSTR(59202, "cut off");
				}
				else
				{
					ternary_77532 = QSTR(59203, "the body gone");
				}
				ternary_77531 = ternary_77532;
			}
			QBUILTIN(qb::sprintf, QSTR(59201, "%s: the hand has it back (holds %g)"), ternary_77531, (E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand)));
			qc::VR_Test_Check(t100, QI(F(OFS_RETURN)));
			// float stuck = 0;
			stuck = 0.0f;
			// for(entity e = find(world, classname, "thrown_weapon"); e; e = find(e, classname, "thrown_weapon"))
			e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
			for (;;)
			{
				frame.loop (1);
				if (!e) break;
				// stuck = stuck + 1;
				stuck = stuck + 1.0f;
				// }
				e = QBUILTINI(qb::find, e, fld::classname, QSTR(53762, "thrown_weapon"));
			}
			// VR_Test_Check(stuck == 0, sprintf("no blade left behind (%g)", stuck));
			t100 = stuck == 0.0f;
			QBUILTIN(qb::sprintf, QSTR(59204, "no blade left behind (%g)"), stuck);
			qc::VR_Test_Check(t100, QI(F(OFS_RETURN)));
			// VR_EH_NextCase();
			qc::VR_EH_NextCase();
		}
		// return;
s287694:
		return;
	}
	// if(vr_et_case == 14 || vr_et_case == 15 || vr_et_case == 16)
	t100 = (G->vr_et_case == 14.0f) || (G->vr_et_case == 15.0f);
	t117 = G->vr_et_case == 16.0f;
	if (t100 || t117)
	{
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// if(VR_EH_Blow(WID_SWORD, 6, 0, FALSE, t))
			t100 = qc::VR_EH_Blow(13.0f, 6.0f, 0.0f, G->cVR_OffHand, t) != 0.0f;
			if (!QI(t100)) goto s287822;
			// vr_et_w = w;
			G->vr_et_w = Ent (w);
			// VR_Test_Check(w != world, "stuck");
			qc::VR_Test_Check(float(w != G->world.ofs ()), QSTR(57548, "stuck"));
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
		// else if(vr_et_s == 10 && vr_et_w.vr_stick_goal == 0)
		t100 = G->vr_et_s == 10.0f;
		if (QI(t100))
		{
			t117 = E(G->vr_et_w)->vr_stick_goal == 0.0f;
		}
		if (t100 && t117)
		{
			// if(vr_et_case == 14)
			if (G->vr_et_case == 14.0f)
			{
				// VR_EH_Give(WID_SHOTGUN, 0);
				qc::VR_EH_Give(4.0f, 0.0f);
				// else if(vr_et_case == 15)
			}
			else if (G->vr_et_case == 15.0f)
			{
				// vr_et_v = p.health;
				G->vr_et_v = E(p)->health;
				// p.health = -1;
				Ent (p).set (&qfields::health, -1.0f);
				// else
				// VR_Embed_LevelEnd(p);
			}
			else
			{
				qc::VR_Embed_LevelEnd(p);
				// self = p;
				G->self = Ent (p);
				// VR_ET_To(11);
			}
			qc::VR_ET_To(11.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 11 && t > 0.05)
		if ((G->vr_et_s == 11.0f) && (t > 0.0500000007f))
		{
			// if(vr_et_case == 14)
			if (G->vr_et_case == 14.0f)
			{
				// VR_Test_Check(VRGetEntWeapon(p, h) == WID_SHOTGUN && VR_AxeStick_InMonster(vr_et_w) && !VR_Embed_Held(vr_et_w), "a weapon switched in: the hand has it, the blad
				t121 = E(p)->weapon2 * (h == G->cVR_OffHand);
				t120 = ((E(p)->weapon * (h != G->cVR_OffHand)) + t121) == 4.0f && qc::VR_AxeStick_InMonster(G->vr_et_w.ofs ());
				if (QI(t120))
				{
					t121 = !qc::VR_Embed_Held(G->vr_et_w.ofs ());
				}
				qc::VR_Test_Check(float(t120 && t121), QSTR(59205, "a weapon switched in: the hand has it, the blade stays"));
				// else if(vr_et_case == 15)
			}
			else if (G->vr_et_case == 15.0f)
			{
				// p.health = vr_et_v;
				Ent (p).set (&qfields::health, G->vr_et_v);
				// VR_Test_Check(VR_AxeStick_InMonster(vr_et_w) && !VR_Embed_Held(vr_et_w) && VR_Hand_Free(p, h, 0), "its holder dead: the blade stays, the hand free");
				t120 = qc::VR_AxeStick_InMonster(G->vr_et_w.ofs ());
				t121 = t120 != 0.0f;
				if (QI(t121))
				{
					t121 = !qc::VR_Embed_Held(G->vr_et_w.ofs ());
				}
				t120 = t120 && t121;
				if (QI(t120))
				{
					F(OFS_RETURN) = qc::VR_Hand_Free(p, h, 0.0f);
				}
				qc::VR_Test_Check(float(t120 && F(OFS_RETURN)), QSTR(59206, "its holder dead: the blade stays, the hand free"));
				// else
				// VR_Test_Check(VRGetEntWeapon(p, h) == WID_SWORD && !VR_Hand_HeldOff(p, h), sprintf("the level ends: the hand has it (holds %g)", VRGetEntWeapon(p, h)));
			}
			else
			{
				t125 = E(p)->weapon2 * (h == G->cVR_OffHand);
				t124 = ((E(p)->weapon * (h != G->cVR_OffHand)) + t125) == 13.0f;
				if (QI(t124))
				{
					t125 = !qc::VR_Hand_HeldOff(p, h);
				}
				t124 = t124 && t125;
				QBUILTIN(qb::sprintf, QSTR(59207, "the level ends: the hand has it (holds %g)"), (E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand)));
				qc::VR_Test_Check(t124, QI(F(OFS_RETURN)));
				// VR_EH_NextCase();
			}
			qc::VR_EH_NextCase();
		}
		// return;
s287822:
		return;
	}
	// if(vr_et_case == 17)
	if (G->vr_et_case == 17.0f)
	{
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// if(VR_EH_Blow(WID_SWORD, 6, 0, FALSE, t))
			t124 = qc::VR_EH_Blow(13.0f, 6.0f, 0.0f, G->cVR_OffHand, t) != 0.0f;
			if (!QI(t124)) goto s287953;
			// vr_et_w = w;
			G->vr_et_w = Ent (w);
			// VR_Test_Check(w != world, "stuck");
			qc::VR_Test_Check(float(w != G->world.ofs ()), QSTR(57548, "stuck"));
			// if(w == world)
			if (w == G->world.ofs ())
			{
				// VR_EH_NextCase();
				qc::VR_EH_NextCase();
				// return;
				return;
			}
			// localcmd("+graboff\n");
			QBUILTIN(qb::localcmd, QSTR(59093, "+graboff\n"));
			// VR_ET_To(10);
			qc::VR_ET_To(10.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 10 && VR_HandGrabUtil_IsHandGrabbing(p, cVR_OffHand) && vr_et_w.vr_stick_goal == 0)
		t124 = G->vr_et_s == 10.0f;
		if (QI(t124))
		{
			t129 = E(p)->vrbits0;
			t137 = !(!(float)((int)E(p)->vrbits0 & (int)G->VR_ATT_DAGGER_));
			t138 = QI(((!(!(float)((int)t129 & (int)G->FL_CLIENT_))) * 0.0f) + t137);
		}
		if ((t124 && QF(t138)) && E(G->vr_et_w)->vr_stick_goal == 0.0f)
		{
			// VR_Test_Check(VR_Embed_Grip(vr_et_w, p, cVR_OffHand), "a second hand takes hold");
			qc::VR_Test_Check(qc::VR_Embed_Grip(G->vr_et_w.ofs (), p, G->cVR_OffHand), QSTR(59208, "a second hand takes hold"));
			// localcmd("-grabmain\n");
			QBUILTIN(qb::localcmd, QSTR(59186, "-grabmain\n"));
			// VR_ET_To(11);
			qc::VR_ET_To(11.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 11 && !VR_HandGrabUtil_IsHandGrabbing(p, h) && t > 0.1)
		t124 = G->vr_et_s == 11.0f && !(((!(!(float)((int)E(p)->vrbits0 & (int)G->FL_CLIENT_))) * (h != G->cVR_OffHand)) + ((!(!(float)((int)E(p)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (h == G->cVR_OffHand)));
		t129 = t > 0.100000001f;
		if (t124 && t129)
		{
			// VR_Test_Check(VR_Hand_Free(p, h, 0) && VR_Hand_Kind(p, cVR_OffHand) == VR_HOLD_EMBED && VR_Embed_Held(vr_et_w), "one hand opens: the other holds it still");
			t124 = qc::VR_Hand_Free(p, h, 0.0f);
			t129 = t124 != 0.0f;
			if (QI(t129))
			{
				if (I(617))
				{
					ternary_77535 = E(p)->vr_hold_kind_off;
				}
				else
				{
					ternary_77535 = E(p)->vr_hold_kind_main;
				}
				t129 = ternary_77535 == G->IID_WETSUIT_;
			}
			t124 = t124 && t129;
			if (QI(t124))
			{
				F(OFS_RETURN) = qc::VR_Embed_Held(G->vr_et_w.ofs ());
			}
			qc::VR_Test_Check(float(t124 && F(OFS_RETURN)), QSTR(59209, "one hand opens: the other holds it still"));
			// localcmd("-graboff\n");
			QBUILTIN(qb::localcmd, QSTR(59096, "-graboff\n"));
			// VR_ET_To(12);
			qc::VR_ET_To(12.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 12 && !VR_HandGrabUtil_IsHandGrabbing(p, cVR_OffHand) && t > 0.1)
		t124 = G->vr_et_s == 12.0f;
		if (QI(t124))
		{
			t137 = !(!(float)((int)E(p)->vrbits0 & (int)G->VR_ATT_DAGGER_));
			t129 = !(((!(!(float)((int)E(p)->vrbits0 & (int)G->FL_CLIENT_))) * 0.0f) + t137);
		}
		t124 = t124 && t129;
		if (t124 && (t > 0.100000001f))
		{
			// VR_Test_Check(VR_AxeStick_InMonster(vr_et_w) && !VR_Embed_Held(vr_et_w), "both open: it stays");
			t124 = qc::VR_AxeStick_InMonster(G->vr_et_w.ofs ());
			t129 = t124 != 0.0f;
			if (QI(t129))
			{
				t129 = !qc::VR_Embed_Held(G->vr_et_w.ofs ());
			}
			qc::VR_Test_Check(float(t124 && t129), QSTR(59210, "both open: it stays"));
			// VR_EH_NextCase();
			qc::VR_EH_NextCase();
		}
		// return;
s287953:
		return;
	}
	// if(vr_et_case == 18)
	if (G->vr_et_case == 18.0f)
	{
		// if(vr_et_s == 1 && vr_et_m.health > 0)
		t124 = G->vr_et_s == 1.0f;
		if (QI(t124))
		{
			t129 = E(G->vr_et_m)->health > 0.0f;
		}
		if (t124 && t129)
		{
			// vr_et_m.health = 1;
			Ent (G->vr_et_m).set (&qfields::health, 1.0f);
			// T_Damage(vr_et_m, p, p, 2);
			qc::T_Damage(G->vr_et_m.ofs (), p, p, 2.0f);
		}
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// if(VR_EH_Blow(WID_SWORD, 6, 0, FALSE, t))
			t124 = qc::VR_EH_Blow(13.0f, 6.0f, 0.0f, G->cVR_OffHand, t) != 0.0f;
			if (QI(t124))
			{
				// float b0 = FALSE;
				b0 = 0.0f;
				// if(w == world)
				if (w == G->world.ofs ())
				{
					// vr_embed_host = vr_et_m;
					G->vr_embed_host = G->vr_et_m;
					// vr_embed_hostmodel = vr_et_m.modelindex;
					G->vr_embed_hostmodel = E(G->vr_et_m)->modelindex;
					// vr_embed_at = VR_ET_Chest(vr_et_m);
					G->vr_embed_at = qc::VR_ET_Chest(G->vr_et_m.ofs ());
					// vr_embed_vel = vr_eh_fw * 6 * VRMetersToUnits();
					v48 = G->vr_eh_fw * 6.0f;
					G->vr_embed_vel = v48 * qc::VRMetersToUnits();
					// VR_Embed_BlowsDone(h);
					qc::VR_Embed_BlowsDone(h);
					// b0 = TRUE;
					b0 = G->TRUE_;
				}
				// w = VR_EH_Blade();
				w = qc::VR_EH_Blade();
				// VR_Test_Check(w != world && VR_AxeStick_InMonster(w), sprintf("a body lying down takes it too (holds %g, by hand %g)", VRGetEntWeapon(p, h), b0));
				t124 = w != G->world.ofs () && qc::VR_AxeStick_InMonster(w);
				QBUILTIN(qb::sprintf, QSTR(59211, "a body lying down takes it too (holds %g, by hand %g)"), (E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand)), b0);
				qc::VR_Test_Check(t124, QI(F(OFS_RETURN)));
				// VR_EH_NextCase();
				qc::VR_EH_NextCase();
			}
			// return;
		}
		return;
	}
	// if(vr_et_case == 19)
	if (G->vr_et_case == 19.0f)
	{
		// if(vr_et_s == 0)
		if (G->vr_et_s == 0.0f)
		{
			// vr_et_m = VR_ET_Grunt(72);
			G->vr_et_m = Ent (qc::VR_ET_Grunt(72.0f));
			// VR_ET_To(1);
			qc::VR_ET_To(1.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 1 && t > 0.1)
		t133 = t > 0.100000001f;
		if ((G->vr_et_s == 1.0f) && t133)
		{
			// float heads = ragdolllimbs(vr_et_m, 1);
			heads = QBUILTINF(qb::ragdolllimbs, G->vr_et_m, 1.0f);
			// float head = -1;
			head = -1.0f;
			// float limb = -1;
			limb = -1.0f;
			// for(float j = 0; j < VR_LIMB_JOINTS; ++j)
			j = 0.0f;
			for (;;)
			{
				frame.loop (2);
				if (!(j < 24.0f)) break;
				// if(heads & VR_AgArmor_Bit(j))
				t124 = (float)((int)heads & (int)qc::VR_AgArmor_Bit(j));
				if (t124 != 0.0f)
				{
					// head = j;
					head = j;
					// else if(limb < 0)
				}
				else if (limb < 0.0f)
				{
					// limb = j;
					limb = j;
				}
				// }
				j = j + 1.0f;
			}
			// VR_Test_Check(!VR_AxeStick_LooseIn(vr_et_m, -1), "the torso: rigid");
			qc::VR_Test_Check(float(!qc::VR_AxeStick_LooseIn(G->vr_et_m.ofs (), -1.0f)), QSTR(59212, "the torso: rigid"));
			// VR_Test_Check(head >= 0 && !VR_AxeStick_LooseIn(vr_et_m, head), sprintf("the head: rigid (bone %g)", head));
			t124 = head >= 0.0f;
			if (QI(t124))
			{
				t133 = !qc::VR_AxeStick_LooseIn(G->vr_et_m.ofs (), head);
			}
			t124 = t124 && t133;
			QBUILTIN(qb::sprintf, QSTR(59213, "the head: rigid (bone %g)"), head);
			qc::VR_Test_Check(t124, QI(F(OFS_RETURN)));
			// VR_Test_Check(limb >= 0 && VR_AxeStick_LooseIn(vr_et_m, limb), sprintf("an arm or a leg: loose (bone %g)", limb));
			t124 = limb >= 0.0f && qc::VR_AxeStick_LooseIn(G->vr_et_m.ofs (), limb);
			QBUILTIN(qb::sprintf, QSTR(59214, "an arm or a leg: loose (bone %g)"), limb);
			qc::VR_Test_Check(t124, QI(F(OFS_RETURN)));
			// VR_EH_NextCase();
			qc::VR_EH_NextCase();
		}
		// return;
		return;
	}
	// if(vr_et_case == 20)
	if (G->vr_et_case == 20.0f)
	{
		// if(vr_et_s == 0)
		if (G->vr_et_s == 0.0f)
		{
			// cvar_set("vr_embed", "0");
			QBUILTIN(qb::cvar_set, QSTR(51991, "vr_embed"), QSTR(53525, "0"));
		}
		// if(VR_EH_Blow(WID_SWORD, 6, 0, FALSE, t))
		t124 = qc::VR_EH_Blow(13.0f, 6.0f, 0.0f, G->cVR_OffHand, t) != 0.0f;
		if (QI(t124))
		{
			// VR_Test_Check(w == world && VRGetEntWeapon(p, h) == WID_SWORD, sprintf("vr_embed 0: nothing stays in (holds %g)", VRGetEntWeapon(p, h)));
			t124 = w == G->world.ofs ();
			if (QI(t124))
			{
				t137 = ((E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand))) == 13.0f;
			}
			t124 = t124 && t137;
			QBUILTIN(qb::sprintf, QSTR(59215, "vr_embed 0: nothing stays in (holds %g)"), (E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand)));
			qc::VR_Test_Check(t124, QI(F(OFS_RETURN)));
			// VR_Test_Check(vr_et_m.health < vr_et_m.max_health, sprintf("its blow all the same (health %g)", vr_et_m.health));
			t124 = E(G->vr_et_m)->health < E(G->vr_et_m)->max_health;
			QBUILTIN(qb::sprintf, QSTR(59216, "its blow all the same (health %g)"), E(G->vr_et_m)->health);
			qc::VR_Test_Check(t124, QI(F(OFS_RETURN)));
			// cvar_set("vr_embed", "1");
			QBUILTIN(qb::cvar_set, QSTR(51991, "vr_embed"), QSTR(54853, "1"));
			// VR_EH_NextCase();
			qc::VR_EH_NextCase();
		}
		// return;
		return;
	}
	// if(vr_et_case == 21)
	if (G->vr_et_case == 21.0f)
	{
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// if(VR_EH_Blow(WID_SWORD, 6, 0, FALSE, t))
			t124 = qc::VR_EH_Blow(13.0f, 6.0f, 0.0f, G->cVR_OffHand, t) != 0.0f;
			if (!QI(t124)) goto s288239;
			// vr_et_w = w;
			G->vr_et_w = Ent (w);
			// VR_Test_Check(w != world, "stuck");
			qc::VR_Test_Check(float(w != G->world.ofs ()), QSTR(57548, "stuck"));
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
		// else if(vr_et_s == 10 && t > vr_eh_for + 0.1)
		t124 = G->vr_et_s == 10.0f;
		if (QI(t124))
		{
			t141 = t > (G->vr_eh_for + 0.100000001f);
		}
		if (t124 && t141)
		{
			// vr_et_at = VRGetHandPos(h);
			G->vr_et_at = (E(G->self)->handpos * float(h != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(h == G->cVR_OffHand));
			// setorigin(vr_et_m, vr_et_m.origin + vr_eh_fw * 40);
			QBUILTIN(qb::setorigin, G->vr_et_m, E(G->vr_et_m)->origin + (G->vr_eh_fw * 40.0f));
			// VR_ET_To(11);
			qc::VR_ET_To(11.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 11 && (w == world || t > 0.5))
		t141 = G->vr_et_s == 11.0f;
		if (QI(t141))
		{
			t142 = (w == G->world.ofs ()) || (t > 0.5f);
		}
		if (t141 && t142)
		{
			// VR_Test_Check(w == world && VRGetEntWeapon(p, h) == WID_SWORD, sprintf("the body gone from it: free, in the hand (holds %g)", VRGetEntWeapon(p, h)));
			t141 = w == G->world.ofs () && ((E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand))) == 13.0f;
			QBUILTIN(qb::sprintf, QSTR(59217, "the body gone from it: free, in the hand (holds %g)"), (E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand)));
			qc::VR_Test_Check(t141, QI(F(OFS_RETURN)));
			// VR_Test_Check(vlen(VRGetHandPos(h) - vr_et_at) < 3, sprintf("the hand where it was (%.1f)", vlen(VRGetHandPos(h) - vr_et_at)));
			t150 = qbi::vlen(((E(G->self)->handpos * float(h != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(h == G->cVR_OffHand))) - G->vr_et_at) < 3.0f;
			F(OFS_RETURN) = qbi::vlen(((E(G->self)->handpos * float(h != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(h == G->cVR_OffHand))) - G->vr_et_at);
			QBUILTIN(qb::sprintf, QSTR(59218, "the hand where it was (%.1f)"), F(OFS_RETURN));
			qc::VR_Test_Check(t150, QI(F(OFS_RETURN)));
			// VR_EH_NextCase();
			qc::VR_EH_NextCase();
		}
		// return;
s288239:
		return;
	}
	// localcmd("vr_mock_hand_to_absolute 0\n");
	QBUILTIN(qb::localcmd, QSTR(59219, "vr_mock_hand_to_absolute 0\n"));
	// localcmd(sprintf("tune vr_embed_stab_speed %g\ntune vr_embed_stab_angle %g\n", vr_eh_keep_speed, vr_eh_keep_angle));
	QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(59220, "tune vr_embed_stab_speed %g\ntune vr_embed_stab_angle %g\n"), G->vr_eh_keep_speed, G->vr_eh_keep_angle));
	// cvar_set("vr_knockdown", "1");
	QBUILTIN(qb::cvar_set, QSTR(52552, "vr_knockdown"), QSTR(54853, "1"));
	// vr_et_on = 0;
	G->vr_et_on = 0.0f;
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// };
}

// vr_embed_test.qc:1759
void VR_EH_Scene ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EH_Scene, 2);
	float t1 = F(84403); // (read before written on a path: the VM's slot)
	float t, t0;
	int w, ternary;
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// entity w = VR_EH_Blade();
	w = qc::VR_EH_Blade();
	// if(vr_et_s < 10)
	if (G->vr_et_s < 10.0f)
	{
		// if(VR_EH_Blow(WID_SWORD, 6, 0, FALSE, t))
		t0 = qc::VR_EH_Blow(13.0f, 6.0f, 0.0f, G->cVR_OffHand, t) != 0.0f;
		if (QI(t0))
		{
			// vr_et_w = w;
			G->vr_et_w = Ent (w);
			// VR_ET_To(10);
			qc::VR_ET_To(10.0f);
		}
		// else if(vr_et_s == 10 && (w == world || vr_et_w.vr_stick_goal == 0))
	}
	else
	{
		t0 = G->vr_et_s == 10.0f;
		if (QI(t0))
		{
			t1 = w == G->world.ofs () || E(G->vr_et_w)->vr_stick_goal == 0.0f;
		}
		if (t0 && t1)
		{
			// bprint(sprintf("embedshot: held: %s, %.1f units in, its hilt %v, tip %v, where it went in %v\n", w != world ? w.netname : "NOT STUCK", w.vr_stick_depth + w.vr_s
			if (w != G->world.ofs ())
			{
				ternary = E(w)->netname.id ();
			}
			else
			{
				ternary = QSTR(59222, "NOT STUCK");
			}
			t0 = E(w)->vr_stick_depth + E(w)->vr_stick_slide;
			QSETV(OFS_RETURN, qc::weaponmuzzle(w));
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(59221, "embedshot: held: %s, %.1f units in, its hilt %v, tip %v, whe..."), ternary, t0, E(w)->origin, QV(OFS_RETURN), E(w)->vr_stick_at));
			// bprint(sprintf("embedshot: the hand %v, the body at %v\n", VRGetHandPos(cVR_MainHand), vr_et_m.origin));
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(59223, "embedshot: the hand %v, the body at %v\n"), (E(G->self)->handpos * 1.0f) + (E(G->self)->offhandpos * 0.0f), E(G->vr_et_m)->origin));
			// vr_et_m.nextthink = time + 60; // (it stands for the pictures)
			Ent (G->vr_et_m).set (&qfields::nextthink, G->time + 60.0f);
			// vr_et_on = 0;
			G->vr_et_on = 0.0f;
			// localcmd("vr_mock_hand head 0.7 1.25 -0.5 25 30 0\nwait10\nscreenshot\nvr_embed_test 9\n");
			QBUILTIN(qb::localcmd, QSTR(59224, "vr_mock_hand head 0.7 1.25 -0.5 25 30 0\nwait10\nscreenshot\nvr..."));
		}
		// if(vr_et_on == 8 && vr_et_m != world)
	}
	if ((G->vr_et_on == 8.0f) && (G->vr_et_m != G->world))
	{
		// vr_et_m.nextthink = time + 0.5;
		Ent (G->vr_et_m).set (&qfields::nextthink, G->time + 0.5f);
	}
	// };
}

// vr_embed_test.qc:1802
glm::vec3 VR_EM_InHand (glm::vec3 xTo)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EM_InHand, 6);
	const Ent self = game::self ();
	glm::vec3 v3;
	// makevectors(VRGetHandRot(cVR_MainHand));
	QBUILTIN(qb::makevectors, (self->handrot * 1.0f) + (self->offhandrot * 0.0f));
	// return normalize('1 0 0' * (xTo * v_forward) + '0 1 0' * (xTo * v_right) + '0 0 1' * (xTo * v_up));
	v3 = glm::vec3(1.0f, 0.0f, 0.0f) * qdot(xTo, G->v_forward);
	v3 = v3 + (glm::vec3(0.0f, 1.0f, 0.0f) * qdot(xTo, G->v_right));
	return qbi::normalize(v3 + (glm::vec3(0.0f, 0.0f, 1.0f) * qdot(xTo, G->v_up)));
}

// vr_embed_test.qc:1815
float VR_EM_Speed (int p)
{
	const FnFrame frame (fnum::VR_EM_Speed, 5);
	float t0;
	// return vlen(p.velocity - '0 0 1' * p.velocity_z) / VRMetersToUnits();
	t0 = qbi::vlen(E(p)->velocity - (glm::vec3(0.0f, 0.0f, 1.0f) * E(p)->velocity.z));
	t0 = t0 / qc::VRMetersToUnits();
	return t0;
}

// vr_embed_test.qc:1821
void VR_EM_Walk (glm::vec3 xWay)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EM_Walk, 2);
	const Ent self = game::self ();
	float t0;
	// if(xWay == '0 0 0')
	if (qveq(xWay, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// localcmd("vr_mock_walk_to off\nvr_mock_stick off 0 0\n");
		QBUILTIN(qb::localcmd, QSTR(59225, "vr_mock_walk_to off\nvr_mock_stick off 0 0\n"));
		// };
		return;
	}
	// localcmd(sprintf("vr_mock_walk_to %g %g 4\n", self.origin_x + xWay_x * 4000, self.origin_y + xWay_y * 4000));
	t0 = self->origin.x + (xWay.x * 4000.0f);
	QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(59226, "vr_mock_walk_to %g %g 4\n"), t0, self->origin.y + (xWay.y * 4000.0f)));
	// };
}

// vr_embed_test.qc:1834
float VR_EM_Blow (float xWid, float xSpeed, float t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EM_Blow, 7);
	float was, done;
	// float was = vr_et_s;
	was = G->vr_et_s;
	// float done = VR_EH_Blow(xWid, xSpeed, 0, FALSE, t);
	done = qc::VR_EH_Blow(xWid, xSpeed, 0.0f, G->cVR_OffHand, t);
	// if(was == 0 && vr_em_class != string_null)
	if ((was == 0.0f) && QCPP_SNE(G->vr_em_class, G->string_null))
	{
		// vr_et_m.classname = vr_em_class;
		Ent (G->vr_et_m).set (&qfields::classname, G->vr_em_class);
	}
	// return done;
	return done;
}

// vr_embed_test.qc:1845
void VR_EM_NextCase ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EM_NextCase, 3);
	// vr_et_up = 6;
	G->vr_et_up = 6.0f;
	// VR_EM_Walk('0 0 0');
	qc::VR_EM_Walk(glm::vec3(0.0f, 0.0f, 0.0f));
	// if(vr_em_box != world)
	if (G->vr_em_box != G->world)
	{
		// remove(vr_em_box);
		QBUILTIN(qb::remove, G->vr_em_box);
		// vr_em_box = world;
		G->vr_em_box = G->world;
	}
	// vr_em_class = string_null;
	G->vr_em_class = G->string_null;
	// vr_em_share = 1;
	G->vr_em_share = 1.0f;
	// VR_EH_NextCase();
	qc::VR_EH_NextCase();
	// };
}

// vr_embed_test.qc:1860
void VR_EM_Step ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EM_Step, 4);
	float t1 = F(77634); // (read before written on a path: the VM's slot)
	float t2 = F(77635); // (read before written on a path: the VM's slot)
	float t3 = F(77645); // (read before written on a path: the VM's slot)
	float t4 = F(77664); // (read before written on a path: the VM's slot)
	float t8 = F(77677); // (read before written on a path: the VM's slot)
	float t9 = F(77678); // (read before written on a path: the VM's slot)
	float t12 = F(77681); // (read before written on a path: the VM's slot)
	float t16 = F(77685); // (read before written on a path: the VM's slot)
	float t17 = F(77686); // (read before written on a path: the VM's slot)
	float t18 = F(77687); // (read before written on a path: the VM's slot)
	float t19 = F(77688); // (read before written on a path: the VM's slot)
	float t24 = F(77693); // (read before written on a path: the VM's slot)
	float t25 = F(77694); // (read before written on a path: the VM's slot)
	float t26 = F(77695); // (read before written on a path: the VM's slot)
	float t27 = F(77696); // (read before written on a path: the VM's slot)
	float t28 = F(77697); // (read before written on a path: the VM's slot)
	float t29 = F(77698); // (read before written on a path: the VM's slot)
	float t30 = F(77735); // (read before written on a path: the VM's slot)
	float t36 = F(84533); // (read before written on a path: the VM's slot)
	float t40 = F(84537); // (read before written on a path: the VM's slot)
	float t, h, c, ternary, ternary_77506, ternary_77507, ternary_77508, ternary_77509, axe, pull, ternary_77512, blown, ternary_77514, ternary_77515, ternary_77516, ternary_77517, ternary_77521, moved, ternary_77523, far_, mine, its, speed, back, tried, aCm, pulled, wants, rise, ternary_77545, ternary_77549, ternary_77550, ternary_77551, bodyWent, rose, chestUp, cmF, dead, axeF, strongF, ternary_77573, blownF, ternary_77575, ternary_77577, ternary_77578, liftF, pullF, ternary_77587, ternary_77588, ternary_77589, ternary_77590, follow, ternary_77598, ofHand, leastF, ternary_77611, ternary_77612, offDeg, ternary_77617, handUp, handleUp, woundUp, gapAlong, gapG, t31;
	int p, w, m, ternary_77524, ternary_77529, ternary_77534, ternary_77539, ternary_77544, ternary_77553, ternary_77554, ternary_77555, ternary_77560, ternary_77561, bl, ternary_77567, ternary_77572, ternary_77576, what, ternary_77600, ternary_77601, ternary_77602, ternary_77603, ternary_77604, ternary_77605, ternary_77606, ternary_77607, ternary_77608, ternary_77618, ternary_77619, whatG, ternary_77632, t0;
	glm::vec3 ternary_77518, ternary_77526, toIt, ternary_77546, chestNow, toChest, ternary_77581, ternary_77584, handWent, woundWent, inHand, handG, gapV, v4, v6, v7, v9, v10, v21, v22, v23, v25;
	// entity p = self;
	p = G->self.ofs ();
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// float h = cVR_MainHand;
	h = G->TRUE_;
	// entity w = VR_EH_Blade();
	w = qc::VR_EH_Blade();
	// entity m = vr_et_m;
	m = G->vr_et_m.ofs ();
	// float c = vr_et_case;
	c = G->vr_et_case;
	// p.vr_stamina_used = 0; // (tired, a weak blow doesn't strike and you walk slower)
	Ent (p).set (&qfields::vr_stamina_used, 0.0f);
	// if(m != world && m.health > 0 && !m.vr_knockdown)
	t0 = QI(m != G->world.ofs ());
	if (t0)
	{
		t1 = E(m)->health > 0.0f;
	}
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		t1 = !E(m)->vr_knockdown;
	}
	if (QF(t0) && t1)
	{
		// m.nextthink = time + 0.5;
		Ent (m).set (&qfields::nextthink, G->time + 0.5f);
		// m.velocity = '0 0 0';
		Ent (m).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	// vr_em_share = min(vr_em_share, p.vr_heavy_move > 0 ? p.vr_heavy_move : 1);
	if (E(p)->vr_heavy_move > 0.0f)
	{
		ternary = E(p)->vr_heavy_move;
	}
	else
	{
		ternary = 1.0f;
	}
	G->vr_em_share = qbi::min_(G->vr_em_share, ternary);
	// if(c == 0)
	if (c == 0.0f)
	{
		// if(vr_et_s == 0)
		if (G->vr_et_s == 0.0f)
		{
			// setorigin(p, vr_eh_home);
			QBUILTIN(qb::setorigin, p, G->vr_eh_home);
			// makevectors('0 1 0' * p.angles_y);
			QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->angles.y);
			// VR_EM_Walk(v_forward * -1);
			qc::VR_EM_Walk(G->v_forward * -1.0f);
			// VR_ET_To(1);
			qc::VR_ET_To(1.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 1 && t > 0.4)
		if ((G->vr_et_s == 1.0f) && (t > 0.400000006f))
		{
			// vr_em_free = VR_EM_Speed(p);
			G->vr_em_free = qc::VR_EM_Speed(p);
			// VR_Test_Check(vr_em_free > 3, sprintf("you walk (%.2f m/s)", vr_em_free));
			t0 = QI(G->vr_em_free > 3.0f);
			QBUILTIN(qb::sprintf, QSTR(59227, "you walk (%.2f m/s)"), G->vr_em_free);
			qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
			// VR_EM_NextCase();
			qc::VR_EM_NextCase();
		}
		// return;
		return;
	}
	// if(c == 1)
	if (c == 1.0f)
	{
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// if(VR_EM_Blow(WID_SWORD, 3.6, t))
			t0 = QI(qc::VR_EM_Blow(13.0f, 3.5999999f, t) != 0.0f);
			if (!t0) goto s288482;
			// VR_Test_Check(w != world, "a weak stab stays in");
			qc::VR_Test_Check(float(w != G->world.ofs ()), QSTR(59228, "a weak stab stays in"));
			// VR_ET_To(10);
			qc::VR_ET_To(10.0f);
			// return;
			return;
		}
		// else if(t > 0.3)
		if (t > 0.300000012f)
		{
			// VR_Test_Check(!m.vr_knockdown, "it doesn't stagger");
			qc::VR_Test_Check(float(!E(m)->vr_knockdown), QSTR(59229, "it doesn't stagger"));
			// VR_EM_NextCase();
			qc::VR_EM_NextCase();
		}
		// return;
s288482:
		return;
	}
	// if(c == 2 || c == 3)
	if ((c == 2.0f) || (c == 3.0f))
	{
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// if(VR_EM_Blow(WID_SWORD, c == 2 ? 6 : 9, t))
			if (c == 2.0f)
			{
				ternary_77506 = 6.0f;
			}
			else
			{
				ternary_77506 = 9.0f;
			}
			t0 = QI(qc::VR_EM_Blow(13.0f, ternary_77506, t) != 0.0f);
			if (!t0) goto s288561;
			// VR_Test_Check(w != world && m.vr_knockdown && m.vr_kd_stagger, sprintf("a stab at %g m/s staggers (blade %g, down %g, stagger %g)", c == 2 ? 6 : 9, w != world, 
			t0 = QI((w != G->world.ofs ()) && E(m)->vr_knockdown);
			t0 = QI(QF(t0) && E(m)->vr_kd_stagger);
			if (c == 2.0f)
			{
				ternary_77507 = 6.0f;
			}
			else
			{
				ternary_77507 = 9.0f;
			}
			QBUILTIN(qb::sprintf, QSTR(59230, "a stab at %g m/s staggers (blade %g, down %g, stagger %g)"), ternary_77507, float(w != G->world.ofs ()), E(m)->vr_knockdown, E(m)->vr_kd_stagger);
			qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
			// vr_et_w = w;
			G->vr_et_w = Ent (w);
			// VR_ET_To(10);
			qc::VR_ET_To(10.0f);
			// return;
			return;
		}
		// else if(!m.vr_knockdown || t > 3)
		if ((!E(m)->vr_knockdown) || (t > 3.0f))
		{
			// VR_Test_Check(!m.vr_knockdown, sprintf("up again (after %.2f s)", t));
			t0 = QI(!E(m)->vr_knockdown);
			QBUILTIN(qb::sprintf, QSTR(59231, "up again (after %.2f s)"), t);
			qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
			// VR_Test_Check(w != world, "the blade still in and held");
			qc::VR_Test_Check(float(w != G->world.ofs ()), QSTR(59232, "the blade still in and held"));
			// if(c == 2)
			if (c == 2.0f)
			{
				// vr_em_t1 = t;
				G->vr_em_t1 = t;
				// else
				// vr_em_t2 = t;
			}
			else
			{
				G->vr_em_t2 = t;
				// VR_Test_Check(vr_em_t2 > vr_em_t1, sprintf("deeper, longer (%.2f s against %.2f s)", vr_em_t2, vr_em_t1));
				t0 = QI(G->vr_em_t2 > G->vr_em_t1);
				QBUILTIN(qb::sprintf, QSTR(59233, "deeper, longer (%.2f s against %.2f s)"), G->vr_em_t2, G->vr_em_t1);
				qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
				// VR_Test_Check(vr_em_t2 < 1.2, sprintf("about the 0.6 s it asks (%.2f s)", vr_em_t2));
				t0 = QI(G->vr_em_t2 < 1.20000005f);
				QBUILTIN(qb::sprintf, QSTR(59234, "about the 0.6 s it asks (%.2f s)"), G->vr_em_t2);
				qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
				// VR_EM_NextCase();
			}
			qc::VR_EM_NextCase();
		}
		// return;
s288561:
		return;
	}
	// if(c == 4 || c == 5)
	t1 = c == 5.0f;
	if ((c == 4.0f) || t1)
	{
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// vr_et_up = 0;
			G->vr_et_up = 0.0f;
			// if(VR_EH_Blow(WID_AXE, c == 4 ? 7 : 13, 0, TRUE, t))
			if (c == 4.0f)
			{
				ternary_77508 = 7.0f;
			}
			else
			{
				ternary_77508 = 13.0f;
			}
			t0 = QI(qc::VR_EH_Blow(2.0f, ternary_77508, 0.0f, G->TRUE_, t) != 0.0f);
			if (!t0) goto s288630;
			// VR_Test_Check(w != world, sprintf("an axe at %g m/s stays in", c == 4 ? 7 : 13));
			t0 = QI(w != G->world.ofs ());
			if (c == 4.0f)
			{
				ternary_77509 = 7.0f;
			}
			else
			{
				ternary_77509 = 13.0f;
			}
			QBUILTIN(qb::sprintf, QSTR(59235, "an axe at %g m/s stays in"), ternary_77509);
			qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
			// if(c == 4)
			if (c == 4.0f)
			{
				// VR_Test_Check(!m.vr_knockdown, "not hard enough to stagger");
				qc::VR_Test_Check(float(!E(m)->vr_knockdown), QSTR(59236, "not hard enough to stagger"));
				// else
				// VR_Test_Check(m.vr_knockdown && m.vr_kd_stagger, "a very strong swing staggers");
			}
			else
			{
				t0 = QI(E(m)->vr_knockdown);
				qc::VR_Test_Check(float(QF(t0) && E(m)->vr_kd_stagger), QSTR(59237, "a very strong swing staggers"));
				// VR_ET_To(10);
			}
			qc::VR_ET_To(10.0f);
			// return;
			return;
		}
		// else if(c == 4 || !m.vr_knockdown || t > 3)
		t0 = QI(c == 4.0f);
		if (!t0)
		{
			t1 = !E(m)->vr_knockdown;
		}
		t0 = QI(QF(t0) || t1);
		if (QF(t0) || (t > 3.0f))
		{
			// if(c == 5)
			if (c == 5.0f)
			{
				// vr_em_tax = t;
				G->vr_em_tax = t;
				// VR_Test_Check(vr_em_tax < vr_em_t2, sprintf("shorter than a sword's (%.2f s against %.2f s)", vr_em_tax, vr_em_t2));
				t0 = QI(G->vr_em_tax < G->vr_em_t2);
				QBUILTIN(qb::sprintf, QSTR(59238, "shorter than a sword's (%.2f s against %.2f s)"), G->vr_em_tax, G->vr_em_t2);
				qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
			}
			// VR_EM_NextCase();
			qc::VR_EM_NextCase();
		}
		// return;
s288630:
		return;
	}
	// if(c >= 6 && c <= 9)
	t1 = c <= 9.0f;
	if ((c >= 6.0f) && t1)
	{
		// float axe = c == 8;
		axe = c == 8.0f;
		// if(vr_et_s == 0 && axe)
		if ((G->vr_et_s == 0.0f) && axe)
		{
			// localcmd("tune vr_embed_stagger_axe 0.6\n"); // (its force against a sword's, not its time)
			QBUILTIN(qb::localcmd, QSTR(59239, "tune vr_embed_stagger_axe 0.6\n"));
		}
		// float pull = 18;
		pull = 18.0f;
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// vr_et_up = axe ? 0 : 6;
			if (axe != 0.0f)
			{
				ternary_77512 = 0.0f;
			}
			else
			{
				ternary_77512 = 6.0f;
			}
			G->vr_et_up = ternary_77512;
			// float blown = axe ? VR_EH_Blow(WID_AXE, 13, 0, TRUE, t) : VR_EM_Blow(WID_SWORD, c == 7 ? 6 : 9, t);
			if (axe != 0.0f)
			{
				t0 = QI(qc::VR_EH_Blow(2.0f, 13.0f, 0.0f, G->TRUE_, t));
				ternary_77514 = QF(t0);
			}
			else
			{
				if (c == 7.0f)
				{
					ternary_77515 = 6.0f;
				}
				else
				{
					ternary_77515 = 9.0f;
				}
				ternary_77514 = qc::VR_EM_Blow(13.0f, ternary_77515, t);
			}
			blown = ternary_77514;
			// if(blown)
			if (!(blown != 0.0f)) goto s288863;
			// VR_Test_Check(w != world && m.vr_kd_stagger, sprintf("case %g: stuck and staggering (%g, %g)", c, w != world, m.vr_kd_stagger));
			t0 = QI((w != G->world.ofs ()) && E(m)->vr_kd_stagger);
			QBUILTIN(qb::sprintf, QSTR(59240, "case %g: stuck and staggering (%g, %g)"), c, float(w != G->world.ofs ()), E(m)->vr_kd_stagger);
			qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
			// vr_et_w = w;
			G->vr_et_w = Ent (w);
			// VR_ET_To(10);
			qc::VR_ET_To(10.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 10 && (w == world || (w.vr_stick_goal == 0 && t > (axe ? 0.1 : 0))))
		t0 = QI(G->vr_et_s == 10.0f);
		if (t0)
		{
			t1 = w == G->world.ofs ();
			if (!QI(t1))
			{
				t2 = E(w)->vr_stick_goal == 0.0f;
				if (QI(t2))
				{
					if (axe != 0.0f)
					{
						ternary_77516 = 0.100000001f;
					}
					else
					{
						ternary_77516 = 0.0f;
					}
					t3 = t > ternary_77516;
				}
				t2 = t2 && t3;
			}
			t1 = t1 || t2;
		}
		if (QF(t0) && t1)
		{
			// if(c == 6 || c == 7)
			if ((c == 6.0f) || (c == 7.0f))
			{
				// w.vr_stick_slide = (c == 6 ? 17 : 5) - w.vr_stick_depth; // (nearly all the way in, barely in)
				if (c == 6.0f)
				{
					ternary_77517 = 17.0f;
				}
				else
				{
					ternary_77517 = 5.0f;
				}
				Ent (w).set (&qfields::vr_stick_slide, ternary_77517 - E(w)->vr_stick_depth);
			}
			// if(c == 9)
			if (c == 9.0f)
			{
				// w.vr_stick_slide = max(1, w.vr_stick_bladelen) * cvar_hget(cvarh_vr_embed_hold_sword_most) * 0.01 - w.vr_stick_depth; // (as far as it goes)
				t0 = QI(qbi::max_(1.0f, E(w)->vr_stick_bladelen));
				t0 = QI(QF(t0) * qbi::cvar_hget(G->cvarh_vr_embed_hold_sword_most));
				t0 = QI((QF(t0) * 0.00999999978f) - E(w)->vr_stick_depth);
				Ent (w).set (&qfields::vr_stick_slide, QF(t0));
			}
			// vr_et_at = VR_ET_Chest(m);
			G->vr_et_at = qc::VR_ET_Chest(m);
			// vr_em_org = c == 9 ? w.vr_stick_dir : VR_AxeStick_Turn(vr_eh_fw, '0 0 1', axe ? -90 : 90);
			if (c == 9.0f)
			{
				ternary_77518 = E(w)->vr_stick_dir;
			}
			else
			{
				if (axe != 0.0f)
				{
					ternary_77521 = -90.0f;
				}
				else
				{
					ternary_77521 = 90.0f;
				}
				ternary_77518 = qc::VR_AxeStick_Turn(G->vr_eh_fw, glm::vec3(0.0f, 0.0f, 1.0f), ternary_77521);
			}
			G->vr_em_org = ternary_77518;
			// vr_eh_for = 0.2;
			G->vr_eh_for = 0.200000003f;
			// VR_EH_HandTo(VRGetHandPos(h) + vr_em_org * pull, vr_eh_for);
			v4 = (E(G->self)->handpos * float(h != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(h == G->cVR_OffHand));
			qc::VR_EH_HandTo(v4 + (G->vr_em_org * pull), G->vr_eh_for);
			// VR_ET_To(11);
			qc::VR_ET_To(11.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 11 && (t > vr_eh_for + 0.04 || !m.vr_knockdown))
		t1 = G->vr_et_s == 11.0f;
		if (QI(t1))
		{
			t2 = t > (G->vr_eh_for + 0.0399999991f);
			if (!QI(t2))
			{
				t3 = !E(m)->vr_knockdown;
			}
			t2 = t2 || t3;
		}
		if (t1 && t2)
		{
			// float moved = (VR_ET_Chest(m) - vr_et_at) * vr_em_org * (pull > 0 ? 1 : -1);
			QSETV(OFS_RETURN, qc::VR_ET_Chest(m));
			t1 = qdot(QV(OFS_RETURN) - G->vr_et_at, G->vr_em_org);
			if (pull > 0.0f)
			{
				ternary_77523 = 1.0f;
			}
			else
			{
				ternary_77523 = -1.0f;
			}
			moved = t1 * ternary_77523;
			// dprint(sprintf("embedmove: case %g moved the body %.1f units in %.2f s, blade %s, %.1f in\n", c, moved, t, w != world ? "held" : "out", w.vr_stick_depth + w.vr_
			if (w != G->world.ofs ())
			{
				ternary_77524 = QSTR(54759, "held");
			}
			else
			{
				ternary_77524 = QSTR(57748, "out");
			}
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(59241, "embedmove: case %g moved the body %.1f units in %.2f s, blad..."), c, moved, t, ternary_77524, E(w)->vr_stick_depth + E(w)->vr_stick_slide));
			// if(c == 6)
			switch (qcpp_case(c))
			{
			case 6:
				// vr_em_sword = moved;
				G->vr_em_sword = moved;
				// VR_Test_Check(moved > 3, sprintf("a deep sword moved across moves the body (%.1f units)", moved));
				t1 = moved > 3.0f;
				QBUILTIN(qb::sprintf, QSTR(59242, "a deep sword moved across moves the body (%.1f units)"), moved);
				qc::VR_Test_Check(t1, QI(F(OFS_RETURN)));
				// VR_Test_Check(w != world, "and it stays in");
				qc::VR_Test_Check(float(w != G->world.ofs ()), QSTR(59243, "and it stays in"));
				// else if(c == 7)
				break;
			case 7:
				// vr_em_shallow = moved;
				G->vr_em_shallow = moved;
				// VR_Test_Check(moved < vr_em_sword, sprintf("a shallow one less (%.1f units against %.1f)", moved, vr_em_sword));
				t1 = moved < G->vr_em_sword;
				QBUILTIN(qb::sprintf, QSTR(59244, "a shallow one less (%.1f units against %.1f)"), moved, G->vr_em_sword);
				qc::VR_Test_Check(t1, QI(F(OFS_RETURN)));
				// else if(c == 8)
				break;
			case 8:
				// vr_em_axe = moved;
				G->vr_em_axe = moved;
				// VR_Test_Check(moved < vr_em_sword, sprintf("an axe less (%.1f units against %.1f)", moved, vr_em_sword));
				t1 = moved < G->vr_em_sword;
				QBUILTIN(qb::sprintf, QSTR(59245, "an axe less (%.1f units against %.1f)"), moved, G->vr_em_sword);
				qc::VR_Test_Check(t1, QI(F(OFS_RETURN)));
				// localcmd("tune vr_embed_stagger_axe 0.3\n");
				QBUILTIN(qb::localcmd, QSTR(59246, "tune vr_embed_stagger_axe 0.3\n"));
				// else
				// VR_Test_Check(moved > 3, sprintf("pushing in past how deep it goes moves it (%.1f units)", moved));
				break;
			default:
				t1 = moved > 3.0f;
				QBUILTIN(qb::sprintf, QSTR(59247, "pushing in past how deep it goes moves it (%.1f units)"), moved);
				qc::VR_Test_Check(t1, QI(F(OFS_RETURN)));
				// VR_ET_To(12);
				break;
			}
			qc::VR_ET_To(12.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 12 && (!m.vr_knockdown || t > 3))
		t1 = G->vr_et_s == 12.0f;
		if (QI(t1))
		{
			t2 = (!E(m)->vr_knockdown) || (t > 3.0f);
		}
		if (t1 && t2)
		{
			// VR_EM_NextCase();
			qc::VR_EM_NextCase();
		}
		// return;
s288863:
		return;
	}
	// if(c == 10)
	if (c == 10.0f)
	{
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// if(VR_EM_Blow(WID_SWORD, 9, t))
			t1 = qc::VR_EM_Blow(13.0f, 9.0f, t) != 0.0f;
			if (!QI(t1)) goto s288932;
			// VR_ET_To(10);
			qc::VR_ET_To(10.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 10 && (w == world || w.vr_stick_goal == 0))
		t1 = G->vr_et_s == 10.0f;
		if (QI(t1))
		{
			t2 = w == G->world.ofs () || E(w)->vr_stick_goal == 0.0f;
		}
		if (t1 && t2)
		{
			// VR_Test_Check(w != world, "stuck");
			qc::VR_Test_Check(float(w != G->world.ofs ()), QSTR(57548, "stuck"));
			// VR_EH_HandTo(VRGetHandPos(h) + VR_AxeStick_Turn(vr_eh_fw, '0 0 1', 90) * 16, 0.25);
			v7 = (E(G->self)->handpos * float(h != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(h == G->cVR_OffHand));
			v6 = qc::VR_AxeStick_Turn(G->vr_eh_fw, glm::vec3(0.0f, 0.0f, 1.0f), 90.0f) * 16.0f;
			qc::VR_EH_HandTo(v7 + v6, 0.25f);
			// VR_ET_To(11);
			qc::VR_ET_To(11.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 11 && t > 0.3)
		t3 = t > 0.300000012f;
		if ((G->vr_et_s == 11.0f) && t3)
		{
			// VR_Test_Check(w != world, sprintf("16 units off its axis, the body following: still held (off %.1f units)", vlen(vr_et_w.vr_hold_off)));
			t2 = w != G->world.ofs ();
			F(OFS_RETURN) = qbi::vlen(E(G->vr_et_w)->vr_hold_off);
			QBUILTIN(qb::sprintf, QSTR(59248, "16 units off its axis, the body following: still held (off %..."), F(OFS_RETURN));
			qc::VR_Test_Check(t2, QI(F(OFS_RETURN)));
			// VR_ET_To(12);
			qc::VR_ET_To(12.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 12 && (!m.vr_knockdown || t > 3))
		t2 = G->vr_et_s == 12.0f;
		if (QI(t2))
		{
			t3 = (!E(m)->vr_knockdown) || (t > 3.0f);
		}
		if (t2 && t3)
		{
			// VR_EM_NextCase();
			qc::VR_EM_NextCase();
		}
		// return;
s288932:
		return;
	}
	// if(c == 11)
	if (c == 11.0f)
	{
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// if(VR_EM_Blow(WID_SWORD, 3.6, t))
			t2 = qc::VR_EM_Blow(13.0f, 3.5999999f, t) != 0.0f;
			if (!QI(t2)) goto s289015;
			// vr_et_w = w;
			G->vr_et_w = Ent (w);
			// VR_ET_To(10);
			qc::VR_ET_To(10.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 10 && (w == world || w.vr_stick_goal == 0))
		t2 = G->vr_et_s == 10.0f;
		if (QI(t2))
		{
			t3 = w == G->world.ofs ();
			if (!QI(t3))
			{
				t4 = E(w)->vr_stick_goal == 0.0f;
			}
			t3 = t3 || t4;
		}
		if (t2 && t3)
		{
			// VR_Test_Check(w != world, "stuck");
			qc::VR_Test_Check(float(w != G->world.ofs ()), QSTR(57548, "stuck"));
			// VR_Test_Check(VR_Knockdown_Start(m), "knocked down");
			qc::VR_Test_Check(qc::VR_Knockdown_Start(m), QSTR(58549, "knocked down"));
			// vr_et_at = w.vr_stick_at;
			G->vr_et_at = E(w)->vr_stick_at;
			// VR_ET_To(11);
			qc::VR_ET_To(11.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 11 && (w == world || t > 1.2))
		t2 = G->vr_et_s == 11.0f;
		if (QI(t2))
		{
			t3 = (w == G->world.ofs ()) || (t > 1.20000005f);
		}
		if (t2 && t3)
		{
			// VR_Test_Check(w != world, sprintf("still held after %.1f s", t));
			t2 = w != G->world.ofs ();
			QBUILTIN(qb::sprintf, QSTR(59249, "still held after %.1f s"), t);
			qc::VR_Test_Check(t2, QI(F(OFS_RETURN)));
			// VR_Test_Check(ragdolltug(m, p, h, 1) >= 0, "the body held by the limb it's in");
			qc::VR_Test_Check(float(qc::ragdolltug(m, p, h, 1.0f, QV(OFS_PARM4), F(OFS_PARM5), F(OFS_PARM6)) >= 0.0f), QSTR(59250, "the body held by the limb it's in"));
			// float far = vlen(VRGetHandPos(h) - vr_et_w.vr_stick_at);
			v10 = (E(G->self)->handpos * float(h != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(h == G->cVR_OffHand));
			far_ = qbi::vlen(v10 - E(G->vr_et_w)->vr_stick_at);
			// dprint(sprintf("embedmove: knocked down: the wound fell %.1f units, %.1f from the hand\n", vr_et_at_z - vr_et_w.vr_stick_at_z, far));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(59251, "embedmove: knocked down: the wound fell %.1f units, %.1f fro..."), G->vr_et_at.z - E(G->vr_et_w)->vr_stick_at.z, far_));
			// VR_ET_To(12);
			qc::VR_ET_To(12.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 12)
		if (G->vr_et_s == 12.0f)
		{
			// VR_EM_NextCase();
			qc::VR_EM_NextCase();
		}
		// return;
s289015:
		return;
	}
	// if(c >= 12 && c <= 14)
	t4 = c <= 14.0f;
	if ((c >= 12.0f) && t4)
	{
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// if(VR_EM_Blow(WID_SWORD, 3.6, t))
			t3 = qc::VR_EM_Blow(13.0f, 3.5999999f, t) != 0.0f;
			if (!QI(t3)) goto s289192;
			// vr_et_w = w;
			G->vr_et_w = Ent (w);
			// VR_Test_Check(w != world && !m.vr_knockdown, "stuck, standing");
			t3 = w != G->world.ofs ();
			if (QI(t3))
			{
				t4 = !E(m)->vr_knockdown;
			}
			qc::VR_Test_Check(float(t3 && t4), QSTR(59252, "stuck, standing"));
			// VR_ET_To(10);
			qc::VR_ET_To(10.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 10 && (w == world || (w.vr_stick_goal == 0 && t > 0.3)))
		t3 = G->vr_et_s == 10.0f;
		if (QI(t3))
		{
			t4 = w == G->world.ofs () || ((E(w)->vr_stick_goal == 0.0f) && (t > 0.300000012f));
		}
		if (t3 && t4)
		{
			// vr_et_at = m.origin;
			G->vr_et_at = E(m)->origin;
			// vr_em_org = p.origin;
			G->vr_em_org = E(p)->origin;
			// if(c == 14)
			if (c == 14.0f)
			{
				// vr_em_box = spawn();
				G->vr_em_box = Ent (QBUILTINI(qb::spawn));
				// vr_em_box.solid = SOLID_BBOX;
				Ent (G->vr_em_box).set (&qfields::solid, G->VR_ATT_DAGGER_);
				// vr_em_box.movetype = MOVETYPE_NONE;
				Ent (G->vr_em_box).set (&qfields::movetype, 0.0f);
				// setsize(vr_em_box, '-4 -40 -24', '4 40 8');
				QBUILTIN(qb::setsize, G->vr_em_box, glm::vec3(-4.0f, -40.0f, -24.0f), glm::vec3(4.0f, 40.0f, 8.0f));
				// setorigin(vr_em_box, m.origin - vr_eh_fw * (m.maxs_x + 6));
				QBUILTIN(qb::setorigin, G->vr_em_box, E(m)->origin - (G->vr_eh_fw * (E(m)->maxs.x + 6.0f)));
			}
			// VR_EM_Walk(c == 13 ? VR_AxeStick_Turn(vr_eh_fw, '0 0 1', 90) : vr_eh_fw * -1);
			if (c == 13.0f)
			{
				v9 = qc::VR_AxeStick_Turn(G->vr_eh_fw, glm::vec3(0.0f, 0.0f, 1.0f), 90.0f);
				ternary_77526 = v9;
			}
			else
			{
				ternary_77526 = G->vr_eh_fw * -1.0f;
			}
			qc::VR_EM_Walk(ternary_77526);
			// VR_ET_To(11);
			qc::VR_ET_To(11.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 11)
		if (G->vr_et_s == 11.0f)
		{
			// if(c == 14 ? (w == world || t > 3) : t > 0.8)
			if (c == 14.0f)
			{
				ternary_77529 = QI((w == G->world.ofs ()) || (t > 3.0f));
			}
			else
			{
				ternary_77529 = QI(t > 0.800000012f);
			}
			if (!ternary_77529) goto s289192;
			// float mine = vlen(p.origin - vr_em_org);
			mine = qbi::vlen(E(p)->origin - G->vr_em_org);
			// float its = vlen(m.origin - vr_et_at);
			its = qbi::vlen(E(m)->origin - G->vr_et_at);
			// float speed = VR_EM_Speed(p);
			speed = qc::VR_EM_Speed(p);
			// dprint(sprintf("embedmove: case %g: you went %.1f units at %.2f m/s, it %.1f, held %g\n", c, mine, speed, its, w != world));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(59259, "embedmove: case %g: you went %.1f units at %.2f m/s, it %.1f..."), c, mine, speed, its, float(w != G->world.ofs ())));
			// if(c == 14)
			if (c == 14.0f)
			{
				// VR_Test_Check(w == world && VRGetEntWeapon(p, h) == WID_SWORD, "blocked, past reach: out, in the hand");
				t3 = w == G->world.ofs ();
				if (QI(t3))
				{
					t8 = ((E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand))) == 13.0f;
				}
				qc::VR_Test_Check(float(t3 && t8), QSTR(59260, "blocked, past reach: out, in the hand"));
				// VR_Test_Check(vr_em_share < 0.4, sprintf("slowed while it held (%.2f)", vr_em_share));
				t3 = G->vr_em_share < 0.400000006f;
				QBUILTIN(qb::sprintf, QSTR(59261, "slowed while it held (%.2f)"), G->vr_em_share);
				qc::VR_Test_Check(t3, QI(F(OFS_RETURN)));
				// VR_ET_To(12);
				qc::VR_ET_To(12.0f);
				// return;
				return;
			}
			// VR_Test_Check(w != world, "still held");
			qc::VR_Test_Check(float(w != G->world.ofs ()), QSTR(58265, "still held"));
			// VR_Test_Check(its > mine * 0.6, sprintf("it comes along (%.1f units of your %.1f)", its, mine));
			t3 = its > (mine * 0.600000024f);
			QBUILTIN(qb::sprintf, QSTR(59262, "it comes along (%.1f units of your %.1f)"), its, mine);
			qc::VR_Test_Check(t3, QI(F(OFS_RETURN)));
			// VR_Test_Check(speed < vr_em_free * 0.42 && speed > vr_em_free * 0.25, sprintf("you at x0.35 (%.2f m/s of %.2f)", speed, vr_em_free));
			t3 = speed < (G->vr_em_free * 0.419999987f) && speed > (G->vr_em_free * 0.25f);
			QBUILTIN(qb::sprintf, QSTR(59263, "you at x0.35 (%.2f m/s of %.2f)"), speed, G->vr_em_free);
			qc::VR_Test_Check(t3, QI(F(OFS_RETURN)));
			// VR_EM_NextCase();
			qc::VR_EM_NextCase();
			// return;
			return;
		}
		// else if(vr_et_s == 12 && t > 0.3)
		t8 = t > 0.300000012f;
		if ((G->vr_et_s == 12.0f) && t8)
		{
			// float back = VR_EM_Speed(p);
			back = qc::VR_EM_Speed(p);
			// VR_Test_Check(back > vr_em_free * 0.9 && p.vr_heavy_move == 1, sprintf("blade out: your speed back (%.2f m/s of %.2f, share %g)", back, vr_em_free, p.vr_heavy_m
			t3 = back > (G->vr_em_free * 0.899999976f);
			if (QI(t3))
			{
				t8 = E(p)->vr_heavy_move == 1.0f;
			}
			t3 = t3 && t8;
			QBUILTIN(qb::sprintf, QSTR(59264, "blade out: your speed back (%.2f m/s of %.2f, share %g)"), back, G->vr_em_free, E(p)->vr_heavy_move);
			qc::VR_Test_Check(t3, QI(F(OFS_RETURN)));
			// VR_EM_NextCase();
			qc::VR_EM_NextCase();
		}
		// return;
s289192:
		return;
	}
	// if(c == 15)
	if (c == 15.0f)
	{
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// if(VR_EM_Blow(WID_SWORD, 3.6, t))
			t3 = qc::VR_EM_Blow(13.0f, 3.5999999f, t) != 0.0f;
			if (!QI(t3)) goto s289314;
			// vr_et_w = w;
			G->vr_et_w = Ent (w);
			// VR_ET_To(10);
			qc::VR_ET_To(10.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 10 && (w == world || w.vr_stick_goal == 0))
		t3 = G->vr_et_s == 10.0f;
		if (QI(t3))
		{
			t8 = w == G->world.ofs ();
			if (!QI(t8))
			{
				t9 = E(w)->vr_stick_goal == 0.0f;
			}
			t8 = t8 || t9;
		}
		if (t3 && t8)
		{
			// VR_Test_Check(w != world, "stuck");
			qc::VR_Test_Check(float(w != G->world.ofs ()), QSTR(57548, "stuck"));
			// m.health = 1;
			Ent (m).set (&qfields::health, 1.0f);
			// T_Damage(m, p, p, 5);
			qc::T_Damage(m, p, p, 5.0f);
			// VR_ET_To(11);
			qc::VR_ET_To(11.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 11 && t > 0.03)
		if ((G->vr_et_s == 11.0f) && (t > 0.0299999993f))
		{
			// VR_Test_Check(m.health <= 0, "dead");
			qc::VR_Test_Check(float(E(m)->health <= 0.0f), QSTR(54776, "dead"));
			// vr_et_v = 0;
			G->vr_et_v = 0.0f;
			// VR_ET_To(12);
			qc::VR_ET_To(12.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 12 && t > 0.03)
		t8 = t > 0.0299999993f;
		if ((G->vr_et_s == 12.0f) && t8)
		{
			// if(w != world && !w.vr_hold_tether && p.vr_heavy_move == 1)
			t3 = w != G->world.ofs ();
			if (QI(t3))
			{
				t8 = !E(w)->vr_hold_tether;
			}
			t3 = t3 && t8;
			if (QI(t3))
			{
				t8 = E(p)->vr_heavy_move == 1.0f;
			}
			if (t3 && t8)
			{
				// vr_et_v = vr_et_v + 1;
				G->vr_et_v = G->vr_et_v + 1.0f;
			}
			// if(t > 1)
			if (!(t > 1.0f)) goto s289314;
			// VR_Test_Check(w == world || (!w.vr_hold_tether && p.vr_heavy_move == 1), sprintf("merely holding in a dead body: no penalty (held %g, share %g)", w != world, p.
			t3 = w == G->world.ofs ();
			if (!QI(t3))
			{
				t8 = !E(w)->vr_hold_tether;
				if (QI(t8))
				{
					t9 = E(p)->vr_heavy_move == 1.0f;
				}
				t8 = t8 && t9;
			}
			t3 = t3 || t8;
			QBUILTIN(qb::sprintf, QSTR(59265, "merely holding in a dead body: no penalty (held %g, share %g..."), float(w != G->world.ofs ()), E(p)->vr_heavy_move);
			qc::VR_Test_Check(t3, QI(F(OFS_RETURN)));
			// vr_et_at = w.vr_stick_at;
			G->vr_et_at = E(w)->vr_stick_at;
			// vr_em_share = 1;
			G->vr_em_share = 1.0f;
			// VR_EM_Walk(vr_eh_fw * -1);
			qc::VR_EM_Walk(G->vr_eh_fw * -1.0f);
			// VR_ET_To(13);
			qc::VR_ET_To(13.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 13 && (w == world || t > 1))
		t3 = G->vr_et_s == 13.0f;
		if (QI(t3))
		{
			t8 = (w == G->world.ofs ()) || (t > 1.0f);
		}
		if (t3 && t8)
		{
			// VR_Test_Check(vr_em_share < 0.4, sprintf("dragging it: the penalty (%.2f)", vr_em_share));
			t3 = G->vr_em_share < 0.400000006f;
			QBUILTIN(qb::sprintf, QSTR(59266, "dragging it: the penalty (%.2f)"), G->vr_em_share);
			qc::VR_Test_Check(t3, QI(F(OFS_RETURN)));
			// VR_Test_Check(vlen(vr_et_w.vr_stick_at - vr_et_at) > 3 || w == world, sprintf("it came along, or the tug had it out (%.1f units, held %g)", vlen(vr_et_w.vr_stic
			t3 = qbi::vlen(E(G->vr_et_w)->vr_stick_at - G->vr_et_at) > 3.0f;
			t3 = t3 || (w == G->world.ofs ());
			F(OFS_RETURN) = qbi::vlen(E(G->vr_et_w)->vr_stick_at - G->vr_et_at);
			QBUILTIN(qb::sprintf, QSTR(59267, "it came along, or the tug had it out (%.1f units, held %g)"), F(OFS_RETURN), float(w != G->world.ofs ()));
			qc::VR_Test_Check(t3, QI(F(OFS_RETURN)));
			// VR_EM_NextCase();
			qc::VR_EM_NextCase();
		}
		// return;
s289314:
		return;
	}
	// if(c == 16 || c == 17)
	t8 = c == 17.0f;
	if ((c == 16.0f) || t8)
	{
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// if(vr_et_s == 0)
			if (G->vr_et_s == 0.0f)
			{
				// vr_em_class = c == 16 ? "monster_ogre" : "monster_sknight";
				if (c == 16.0f)
				{
					ternary_77534 = QSTR(53624, "monster_ogre");
				}
				else
				{
					ternary_77534 = QSTR(55778, "monster_sknight");
				}
				G->vr_em_class = game::Str (ternary_77534);
				// localcmd("tune vr_embed_stagger_sword 0\n");
				QBUILTIN(qb::localcmd, QSTR(59268, "tune vr_embed_stagger_sword 0\n"));
			}
			// if(VR_EM_Blow(WID_SWORD, 9, t))
			t3 = qc::VR_EM_Blow(13.0f, 9.0f, t) != 0.0f;
			if (!QI(t3)) goto s289447;
			// vr_et_w = w;
			G->vr_et_w = Ent (w);
			// VR_Test_Check(w != world, sprintf("%s: stuck", vr_em_class));
			t3 = w != G->world.ofs ();
			QBUILTIN(qb::sprintf, QSTR(59269, "%s: stuck"), G->vr_em_class);
			qc::VR_Test_Check(t3, QI(F(OFS_RETURN)));
			// VR_Test_Check(!VR_Embed_Light(m), sprintf("%s: not dragged (skewer %.2f)", vr_em_class, VR_Embed_Skewer(m)));
			t3 = !qc::VR_Embed_Light(m);
			F(OFS_RETURN) = qc::VR_Embed_Skewer(m);
			QBUILTIN(qb::sprintf, QSTR(59270, "%s: not dragged (skewer %.2f)"), G->vr_em_class, F(OFS_RETURN));
			qc::VR_Test_Check(t3, QI(F(OFS_RETURN)));
			// VR_Test_Check(!m.vr_knockdown, sprintf("%s: a very strong stab doesn't stagger it", vr_em_class));
			t3 = !E(m)->vr_knockdown;
			QBUILTIN(qb::sprintf, QSTR(59271, "%s: a very strong stab doesn't stagger it"), G->vr_em_class);
			qc::VR_Test_Check(t3, QI(F(OFS_RETURN)));
			// VR_ET_To(10);
			qc::VR_ET_To(10.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 10 && (w == world || w.vr_stick_goal == 0))
		t3 = G->vr_et_s == 10.0f;
		if (QI(t3))
		{
			t8 = w == G->world.ofs ();
			if (!QI(t8))
			{
				t9 = E(w)->vr_stick_goal == 0.0f;
			}
			t8 = t8 || t9;
		}
		if (t3 && t8)
		{
			// vr_et_at = m.origin;
			G->vr_et_at = E(m)->origin;
			// VR_EM_Walk(vr_eh_fw * -1);
			qc::VR_EM_Walk(G->vr_eh_fw * -1.0f);
			// VR_ET_To(11);
			qc::VR_ET_To(11.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 11 && (w == world || t > 3))
		t3 = G->vr_et_s == 11.0f;
		if (QI(t3))
		{
			t8 = (w == G->world.ofs ()) || (t > 3.0f);
		}
		if (t3 && t8)
		{
			// VR_Test_Check(w == world && VRGetEntWeapon(p, h) == WID_SWORD, sprintf("%s: walking off, it comes out into the hand (%.2f s)", vr_em_class, t));
			t3 = w == G->world.ofs ();
			if (QI(t3))
			{
				t12 = ((E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand))) == 13.0f;
			}
			t3 = t3 && t12;
			QBUILTIN(qb::sprintf, QSTR(59272, "%s: walking off, it comes out into the hand (%.2f s)"), G->vr_em_class, t);
			qc::VR_Test_Check(t3, QI(F(OFS_RETURN)));
			// VR_Test_Check(vlen(m.origin - vr_et_at) < 1, sprintf("%s: never dragged (%.1f units)", vr_em_class, vlen(m.origin - vr_et_at)));
			t3 = qbi::vlen(E(m)->origin - G->vr_et_at) < 1.0f;
			F(OFS_RETURN) = qbi::vlen(E(m)->origin - G->vr_et_at);
			QBUILTIN(qb::sprintf, QSTR(59273, "%s: never dragged (%.1f units)"), G->vr_em_class, F(OFS_RETURN));
			qc::VR_Test_Check(t3, QI(F(OFS_RETURN)));
			// VR_Test_Check(!m.vr_knockdown && ragdolltug(m, p, h, 1) < 0, sprintf("%s: no ragdoll, no hold", vr_em_class));
			t3 = !E(m)->vr_knockdown;
			if (QI(t3))
			{
				t12 = qc::ragdolltug(m, p, h, 1.0f, QV(OFS_PARM4), F(OFS_PARM5), F(OFS_PARM6)) < 0.0f;
			}
			t3 = t3 && t12;
			QBUILTIN(qb::sprintf, QSTR(59274, "%s: no ragdoll, no hold"), G->vr_em_class);
			qc::VR_Test_Check(t3, QI(F(OFS_RETURN)));
			// VR_Test_Check(vr_em_share < 0.4, sprintf("%s: you slowed while it held (%.2f)", vr_em_class, vr_em_share));
			t3 = G->vr_em_share < 0.400000006f;
			QBUILTIN(qb::sprintf, QSTR(59275, "%s: you slowed while it held (%.2f)"), G->vr_em_class, G->vr_em_share);
			qc::VR_Test_Check(t3, QI(F(OFS_RETURN)));
			// VR_EM_NextCase();
			qc::VR_EM_NextCase();
		}
		// return;
s289447:
		return;
	}
	// if(c == 18)
	if (c == 18.0f)
	{
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// if(vr_et_s == 0)
			if (G->vr_et_s == 0.0f)
			{
				// localcmd("tune vr_embed_stagger_sword 0.6\n");
				QBUILTIN(qb::localcmd, QSTR(59276, "tune vr_embed_stagger_sword 0.6\n"));
				// cvar_set("vr_embed", "0");
				QBUILTIN(qb::cvar_set, QSTR(51991, "vr_embed"), QSTR(53525, "0"));
			}
			// if(VR_EM_Blow(WID_SWORD, 9, t))
			t3 = qc::VR_EM_Blow(13.0f, 9.0f, t) != 0.0f;
			if (QI(t3))
			{
				// VR_Test_Check(w == world && VRGetEntWeapon(p, h) == WID_SWORD, "vr_embed 0: no blade stays");
				t3 = w == G->world.ofs ();
				if (QI(t3))
				{
					t16 = ((E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand))) == 13.0f;
				}
				qc::VR_Test_Check(float(t3 && t16), QSTR(59277, "vr_embed 0: no blade stays"));
				// VR_Test_Check(!m.vr_knockdown, "no stagger");
				qc::VR_Test_Check(float(!E(m)->vr_knockdown), QSTR(59278, "no stagger"));
				// VR_Test_Check(p.vr_heavy_move == 1, sprintf("no penalty (%g)", p.vr_heavy_move));
				t3 = E(p)->vr_heavy_move == 1.0f;
				QBUILTIN(qb::sprintf, QSTR(59279, "no penalty (%g)"), E(p)->vr_heavy_move);
				qc::VR_Test_Check(t3, QI(F(OFS_RETURN)));
				// cvar_set("vr_embed", "1");
				QBUILTIN(qb::cvar_set, QSTR(51991, "vr_embed"), QSTR(54853, "1"));
				// VR_EM_NextCase();
				qc::VR_EM_NextCase();
			}
			// return;
		}
		return;
	}
	// if(c == 19)
	if (c == 19.0f)
	{
		// if(vr_et_s == 0)
		if (G->vr_et_s == 0.0f)
		{
			// setorigin(p, vr_eh_home);
			QBUILTIN(qb::setorigin, p, G->vr_eh_home);
			// vr_et_m = VR_ET_Grunt(54);
			G->vr_et_m = Ent (qc::VR_ET_Grunt(54.0f));
			// localcmd("+grabmain\n");
			QBUILTIN(qb::localcmd, QSTR(59145, "+grabmain\n"));
			// VR_ET_To(1);
			qc::VR_ET_To(1.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 1 && VR_HandGrabUtil_IsHandGrabbing(p, h) && t > 0.1)
		t3 = G->vr_et_s == 1.0f;
		if (QI(t3))
		{
			t17 = (float)((int)E(p)->vrbits0 & (int)G->FL_CLIENT_);
			t18 = !t17;
			t28 = ((!t18) * (h != G->cVR_OffHand)) + ((!(!(float)((int)E(p)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (h == G->cVR_OffHand));
		}
		if ((t3 && t28) && (t > 0.100000001f))
		{
			// VR_EH_Give(WID_SWORD, 0);
			qc::VR_EH_Give(13.0f, 0.0f);
			// VR_ET_To(2);
			qc::VR_ET_To(2.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 2 && t > 0.1)
		if ((G->vr_et_s == 2.0f) && (t > 0.100000001f))
		{
			// float tried = VR_Embed_Try(h, m, m.modelindex, VR_ET_Chest(m), normalize(VR_ET_Chest(m) - VRGetHandPos(h)) * 200);
			QSETV(OFS_RETURN, qc::VR_ET_Chest(m));
			v9 = QV(OFS_RETURN);
			v10 = qc::VR_ET_Chest(m);
			v10 = qbi::normalize(v10 - ((E(G->self)->handpos * float(h != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(h == G->cVR_OffHand)))) * 200.0f;
			tried = qc::VR_Embed_Try(h, m, E(m)->modelindex, v9, v10);
			// VR_Test_Check(tried < 0 && VR_EH_Blade() == world, sprintf("the blade %.1f cm off its model: not stuck (%g)", vr_embed_gap / (0.01 * VRMetersToUnits()), tried))
			t16 = tried < 0.0f;
			if (QI(t16))
			{
				I(OFS_RETURN) = qc::VR_EH_Blade();
				t17 = I(OFS_RETURN) == G->world.ofs ();
			}
			t16 = t16 && t17;
			t17 = 0.00999999978f * qc::VRMetersToUnits();
			QBUILTIN(qb::sprintf, QSTR(59280, "the blade %.1f cm off its model: not stuck (%g)"), G->vr_embed_gap / t17, tried);
			qc::VR_Test_Check(t16, QI(F(OFS_RETURN)));
			// vr_embed_host = m;
			G->vr_embed_host = Ent (m);
			// vr_embed_hostmodel = m.modelindex;
			G->vr_embed_hostmodel = E(m)->modelindex;
			// vr_embed_at = VR_ET_Chest(m);
			G->vr_embed_at = qc::VR_ET_Chest(m);
			// vr_embed_vel = normalize(VR_ET_Chest(m) - VRGetHandPos(h)) * 200;
			v9 = qc::VR_ET_Chest(m);
			G->vr_embed_vel = qbi::normalize(v9 - ((E(G->self)->handpos * float(h != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(h == G->cVR_OffHand)))) * 200.0f;
			// VR_Embed_BlowsDone(h);
			qc::VR_Embed_BlowsDone(h);
			// VR_Test_Check(p.vr_embed_wait_main == m, "a blow that landed short may yet go in");
			qc::VR_Test_Check(float(E(p)->vr_embed_wait_main.ofs () == m), QSTR(59281, "a blow that landed short may yet go in"));
			// VR_ET_To(3);
			qc::VR_ET_To(3.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 3 && (p.vr_embed_wait_main == world || t > 1))
		t17 = G->vr_et_s == 3.0f;
		if (QI(t17))
		{
			t18 = (E(p)->vr_embed_wait_main == G->world) || (t > 1.0f);
		}
		if (t17 && t18)
		{
			// VR_Test_Check(p.vr_embed_wait_main == world && VR_EH_Blade() == world, sprintf("the blade never came: it gave up (%.2f s of %.2f)", t, cvar_hget(cvarh_vr_embed_
			t17 = E(p)->vr_embed_wait_main == G->world;
			if (QI(t17))
			{
				I(OFS_RETURN) = qc::VR_EH_Blade();
				t18 = I(OFS_RETURN) == G->world.ofs ();
			}
			t17 = t17 && t18;
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed_touch_wait);
			QBUILTIN(qb::sprintf, QSTR(59282, "the blade never came: it gave up (%.2f s of %.2f)"), t, F(OFS_RETURN));
			qc::VR_Test_Check(t17, QI(F(OFS_RETURN)));
			// VR_EM_NextCase();
			qc::VR_EM_NextCase();
		}
		// return;
		return;
	}
	// if(c == 20)
	if (c == 20.0f)
	{
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// vr_et_up = 0;
			G->vr_et_up = 0.0f;
			// if(vr_et_s == 0)
			if (G->vr_et_s == 0.0f)
			{
				// localcmd("tune vr_embed_stagger_axe_speed 100\n"); // (it stands still: the pull alone)
				QBUILTIN(qb::localcmd, QSTR(59283, "tune vr_embed_stagger_axe_speed 100\n"));
			}
			// if(VR_EH_Blow(WID_AXE, 9, 0, TRUE, t))
			t17 = qc::VR_EH_Blow(2.0f, 9.0f, 0.0f, G->TRUE_, t) != 0.0f;
			if (!QI(t17)) goto s289796;
			// VR_Test_Check(w != world, "an axe stays in");
			qc::VR_Test_Check(float(w != G->world.ofs ()), QSTR(59284, "an axe stays in"));
			// VR_ET_To(10);
			qc::VR_ET_To(10.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 10 && (w == world || t > 0.3))
		t17 = G->vr_et_s == 10.0f;
		if (QI(t17))
		{
			t19 = t > 0.300000012f;
			t18 = (w == G->world.ofs ()) || t19;
		}
		if (t17 && t18)
		{
			// VR_Test_Check(w != world && w.vr_stick_embed == AXESTICK_EDGE && w.vr_stick_depth > 0, sprintf("still held a moment on, %.1f units in", w.vr_stick_depth));
			t17 = w != G->world.ofs ();
			if (QI(t17))
			{
				t18 = E(w)->vr_stick_embed == G->VR_ATT_DAGGER_;
			}
			t17 = (t17 && t18) && E(w)->vr_stick_depth > 0.0f;
			QBUILTIN(qb::sprintf, QSTR(59285, "still held a moment on, %.1f units in"), E(w)->vr_stick_depth);
			qc::VR_Test_Check(t17, QI(F(OFS_RETURN)));
			// if(w == world)
			if (w == G->world.ofs ())
			{
				// VR_EM_NextCase();
				qc::VR_EM_NextCase();
				// return;
				return;
			}
			// vr_et_w = w;
			G->vr_et_w = Ent (w);
			// vr_et_v = w.vr_stick_depth;
			G->vr_et_v = E(w)->vr_stick_depth;
			// vr_et_v2 = max(0, w.vr_hold_err - w.vr_hold_slack) + max(0, w.vr_hold_slack); // (the real hand past the drawn one: coming back to it does nothing)
			t17 = qbi::max_(0.0f, E(w)->vr_hold_err - E(w)->vr_hold_slack);
			G->vr_et_v2 = t17 + qbi::max_(0.0f, E(w)->vr_hold_slack);
			// vr_et_at = VRGetHandPos(h);
			G->vr_et_at = (E(G->self)->handpos * float(h != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(h == G->cVR_OffHand));
			// vr_em_org = w.vr_stick_dir;
			G->vr_em_org = E(w)->vr_stick_dir;
			// vr_eh_for = max(0.2, (30 + vr_et_v2) / VRMetersToUnits() / (1.5 * max(0.1, cvar_hget(cvarh_vr_embed_hold_axe_tug_speed))));
			t18 = 30.0f + G->vr_et_v2;
			t18 = t18 / qc::VRMetersToUnits();
			t19 = 1.5f * qbi::max_(0.100000001f, qbi::cvar_hget(G->cvarh_vr_embed_hold_axe_tug_speed));
			G->vr_eh_for = qbi::max_(0.200000003f, t18 / t19);
			// VR_EH_HandTo(vr_et_at - vr_em_org * (30 + vr_et_v2), vr_eh_for);
			qc::VR_EH_HandTo(G->vr_et_at - (G->vr_em_org * (30.0f + G->vr_et_v2)), G->vr_eh_for);
			// VR_ET_To(11);
			qc::VR_ET_To(11.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 11 && (w == world || t > vr_eh_for + 0.1))
		t18 = G->vr_et_s == 11.0f;
		if (QI(t18))
		{
			t19 = w == G->world.ofs () || t > (G->vr_eh_for + 0.100000001f);
		}
		if (t18 && t19)
		{
			// float aCm = 0.01 * VRMetersToUnits();
			aCm = 0.00999999978f * qc::VRMetersToUnits();
			// float pulled = (VRGetHandPos(h) - vr_et_at) * vr_em_org * -1 / aCm;
			pulled = (qdot(((E(G->self)->handpos * float(h != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(h == G->cVR_OffHand))) - G->vr_et_at, G->vr_em_org) * -1.0f) / aCm;
			// float wants = (vr_et_v - 1 + vr_et_v2) / aCm + cvar_hget(cvarh_vr_embed_hold_axe_tug) + cvar_hget(cvarh_vr_embed_hold_axe_stick);
			t19 = ((G->vr_et_v - 1.0f) + G->vr_et_v2) / aCm;
			t19 = t19 + qbi::cvar_hget(G->cvarh_vr_embed_hold_axe_tug);
			wants = t19 + qbi::cvar_hget(G->cvarh_vr_embed_hold_axe_stick);
			// VR_Test_Check(w == world && VRGetEntWeapon(p, h) == WID_AXE, sprintf("tugged out, into the hand (held %g)", w != world));
			t19 = w == G->world.ofs () && ((E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand))) == 2.0f;
			t24 = w != G->world.ofs ();
			QBUILTIN(qb::sprintf, QSTR(59286, "tugged out, into the hand (held %g)"), t24);
			qc::VR_Test_Check(t19, QI(F(OFS_RETURN)));
			// localcmd("tune vr_embed_stagger_axe_speed 8\n");
			QBUILTIN(qb::localcmd, QSTR(59287, "tune vr_embed_stagger_axe_speed 8\n"));
			// VR_Test_Check(pulled >= wants - 1.5 && pulled <= wants + 8, sprintf("after its depth and its tug: %.1f cm: %.1f in + %g + %g, from %.1f past the drawn hand", pu
			t19 = pulled >= (wants - 1.5f) && pulled <= (wants + 8.0f);
			t24 = G->vr_et_v / aCm;
			t25 = qbi::cvar_hget(G->cvarh_vr_embed_hold_axe_tug);
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed_hold_axe_stick);
			QBUILTIN(qb::sprintf, QSTR(59288, "after its depth and its tug: %.1f cm: %.1f in + %g + %g, fro..."), pulled, t24, t25, F(OFS_RETURN), G->vr_et_v2 / aCm);
			qc::VR_Test_Check(t19, QI(F(OFS_RETURN)));
			// VR_EM_NextCase();
			qc::VR_EM_NextCase();
		}
		// return;
s289796:
		return;
	}
	// if(c == 21 || c == 22)
	if ((c == 21.0f) || (c == 22.0f))
	{
		// if(vr_et_s == 0)
		if (G->vr_et_s == 0.0f)
		{
			// localcmd(c == 22 ? "tune vr_melee_body_speed 0\n" : "tune_reset vr_melee_body_speed\n");
			if (c == 22.0f)
			{
				ternary_77539 = QSTR(59289, "tune vr_melee_body_speed 0\n");
			}
			else
			{
				ternary_77539 = QSTR(59290, "tune_reset vr_melee_body_speed\n");
			}
			QBUILTIN(qb::localcmd, ternary_77539);
			// setorigin(p, vr_eh_home);
			QBUILTIN(qb::setorigin, p, G->vr_eh_home);
			// p.velocity = '0 0 0';
			Ent (p).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
			// vr_et_m = VR_ET_Grunt(110);
			G->vr_et_m = Ent (qc::VR_ET_Grunt(110.0f));
			// localcmd("+grabmain\n");
			QBUILTIN(qb::localcmd, QSTR(59145, "+grabmain\n"));
			// VR_ET_To(1);
			qc::VR_ET_To(1.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 1 && VR_HandGrabUtil_IsHandGrabbing(p, h) && t > 0.1)
		t19 = G->vr_et_s == 1.0f;
		if (QI(t19))
		{
			t40 = ((!(!(float)((int)E(p)->vrbits0 & (int)G->FL_CLIENT_))) * (h != G->cVR_OffHand)) + ((!(!(float)((int)E(p)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (h == G->cVR_OffHand));
		}
		if ((t19 && t40) && (t > 0.100000001f))
		{
			// VR_EH_Give(WID_SWORD, 0);
			qc::VR_EH_Give(13.0f, 0.0f);
			// vector toIt = VR_ET_Chest(m) - p.origin;
			QSETV(OFS_RETURN, qc::VR_ET_Chest(m));
			toIt = QV(OFS_RETURN) - E(p)->origin;
			// float rise = toIt_z;
			rise = toIt.z;
			// toIt_z = 0;
			toIt.z = 0.0f;
			// vr_eh_fw = normalize(toIt);
			G->vr_eh_fw = qbi::normalize(toIt);
			// vr_em_org = vr_eh_fw * 10 + '0 0 1' * rise; // (where the hand stays, from you)
			G->vr_em_org = (G->vr_eh_fw * 10.0f) + (glm::vec3(0.0f, 0.0f, 1.0f) * rise);
			// VR_EH_HandTo(p.origin + vr_em_org, 0);
			qc::VR_EH_HandTo(E(p)->origin + G->vr_em_org, 0.0f);
			// vr_eh_want = vr_eh_fw;
			G->vr_eh_want = G->vr_eh_fw;
			// vr_eh_aim = vr_eh_fw;
			G->vr_eh_aim = G->vr_eh_fw;
			// localcmd(sprintf("vr_mock_hand_aim main %v\n", p.origin + vr_em_org + vr_eh_aim * 8000));
			QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(59146, "vr_mock_hand_aim main %v\n"), (E(p)->origin + G->vr_em_org) + (G->vr_eh_aim * 8000.0f)));
			// vr_et_v2 = 0;
			G->vr_et_v2 = 0.0f;
			// VR_ET_To(2);
			qc::VR_ET_To(2.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 2 && t > 0.15 && vr_et_v2 < 12 && normalize(VR_Blow(h).mh_far - VR_Blow(h).mh_grip) * vr_eh_want < 0.9985)
		t19 = (G->vr_et_s == 2.0f) && (t > 0.150000006f);
		t24 = G->vr_et_v2 < 12.0f;
		t19 = t19 && t24;
		if (QI(t19))
		{
			v21 = E(qc::VR_Blow(h))->mh_far;
			v22 = E(qc::VR_Blow(h))->mh_grip;
			QSETV(OFS_RETURN, qbi::normalize(v21 - v22));
			t24 = qdot(QV(OFS_RETURN), G->vr_eh_want) < 0.99849999f;
		}
		if (t19 && t24)
		{
			// vr_eh_aim = normalize(vr_eh_aim + vr_eh_want - normalize(VR_Blow(h).mh_far - VR_Blow(h).mh_grip));
			v21 = G->vr_eh_aim + G->vr_eh_want;
			v22 = E(qc::VR_Blow(h))->mh_far;
			v23 = E(qc::VR_Blow(h))->mh_grip;
			G->vr_eh_aim = qbi::normalize(v21 - qbi::normalize(v22 - v23));
			// localcmd(sprintf("vr_mock_hand_aim main %v\n", p.origin + vr_em_org + vr_eh_aim * 8000));
			QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(59146, "vr_mock_hand_aim main %v\n"), (E(p)->origin + G->vr_em_org) + (G->vr_eh_aim * 8000.0f)));
			// vr_et_v2 = vr_et_v2 + 1;
			G->vr_et_v2 = G->vr_et_v2 + 1.0f;
			// vr_et_t0 = time;
			G->vr_et_t0 = G->time;
			// return;
			return;
		}
		// else if(vr_et_s == 2 && t > 0.15)
		if ((G->vr_et_s == 2.0f) && (t > 0.150000006f))
		{
			// vr_et_v = m.health;
			G->vr_et_v = E(m)->health;
			// VR_Blow(h).mh_bodyspeed = 0;
			I(OFS_RETURN) = qc::VR_Blow(h);
			Ent (I(OFS_RETURN)).set (&qfields::mh_bodyspeed, 0.0f);
			// VR_EM_Walk(vr_eh_fw);
			qc::VR_EM_Walk(G->vr_eh_fw);
			// VR_ET_To(3);
			qc::VR_ET_To(3.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 3)
		if (G->vr_et_s == 3.0f)
		{
			// VR_EH_HandTo(p.origin + vr_em_org, 0); // (it goes with you: no swing)
			qc::VR_EH_HandTo(E(p)->origin + G->vr_em_org, 0.0f);
			// if(w != world || t > 1.2)
			t24 = t > 1.20000005f;
			if ((w != G->world.ofs ()) || t24)
			{
				// if(c == 21)
				if (c == 21.0f)
				{
					// VR_Test_Check(w != world && w.vr_stick_ent == m, sprintf("a blade held still, run into it, stays in (body %.1f m/s, hand %.1f m/s)", VR_Blow(h).mh_bodyspeed, vl
					t19 = w != G->world.ofs () && E(w)->vr_stick_ent.ofs () == m;
					I(OFS_RETURN) = qc::VR_Blow(h);
					t24 = F(OFS_RETURN);
					F(OFS_RETURN) = qbi::vlen(E(qc::VR_Blow(h))->mh_vgrip);
					QBUILTIN(qb::sprintf, QSTR(59291, "a blade held still, run into it, stays in (body %.1f m/s, ha..."), E(QI(t24))->mh_bodyspeed, F(OFS_RETURN));
					qc::VR_Test_Check(t19, QI(F(OFS_RETURN)));
					// VR_Test_Check(m.health < vr_et_v, sprintf("and it hurts it (%g of %g)", m.health, vr_et_v));
					t19 = E(m)->health < G->vr_et_v;
					QBUILTIN(qb::sprintf, QSTR(59292, "and it hurts it (%g of %g)"), E(m)->health, G->vr_et_v);
					qc::VR_Test_Check(t19, QI(F(OFS_RETURN)));
					// else
					// VR_Test_Check(w == world && m.health == vr_et_v, sprintf("vr_melee_body_speed 0: nothing (held %g, %g of %g)", w != world, m.health, vr_et_v));
				}
				else
				{
					t19 = w == G->world.ofs () && E(m)->health == G->vr_et_v;
					QBUILTIN(qb::sprintf, QSTR(59293, "vr_melee_body_speed 0: nothing (held %g, %g of %g)"), float(w != G->world.ofs ()), E(m)->health, G->vr_et_v);
					qc::VR_Test_Check(t19, QI(F(OFS_RETURN)));
					// localcmd("tune_reset vr_melee_body_speed\n");
					QBUILTIN(qb::localcmd, QSTR(59290, "tune_reset vr_melee_body_speed\n"));
					// VR_EM_NextCase();
				}
				qc::VR_EM_NextCase();
			}
			// return;
		}
		return;
	}
	// if(c >= 23 && c <= 25)
	t24 = c <= 25.0f;
	if ((c >= 23.0f) && t24)
	{
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// if(vr_et_s == 0)
			if (G->vr_et_s == 0.0f)
			{
				// localcmd(c == 23 ? "tune_reset vr_embed_move_sword_force_deep\ntune vr_embed_stagger_sword 3\n" : "tune vr_embed_move_sword_force_deep 300\ntune vr_embed_stagge
				if (c == 23.0f)
				{
					ternary_77544 = QSTR(59294, "tune_reset vr_embed_move_sword_force_deep\ntune vr_embed_stag...");
				}
				else
				{
					ternary_77544 = QSTR(59295, "tune vr_embed_move_sword_force_deep 300\ntune vr_embed_stagge...");
				}
				QBUILTIN(qb::localcmd, ternary_77544);
			}
			// if(VR_EM_Blow(WID_SWORD, 9, t))
			t19 = qc::VR_EM_Blow(13.0f, 9.0f, t) != 0.0f;
			if (!QI(t19)) goto s290184;
			// VR_Test_Check(w != world && m.vr_kd_stagger, sprintf("case %g: stuck and staggering (%g, %g)", c, w != world, m.vr_kd_stagger));
			t19 = (w != G->world.ofs ()) && E(m)->vr_kd_stagger;
			QBUILTIN(qb::sprintf, QSTR(59240, "case %g: stuck and staggering (%g, %g)"), c, float(w != G->world.ofs ()), E(m)->vr_kd_stagger);
			qc::VR_Test_Check(t19, QI(F(OFS_RETURN)));
			// vr_et_w = w;
			G->vr_et_w = Ent (w);
			// VR_ET_To(10);
			qc::VR_ET_To(10.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 10 && (w == world || w.vr_stick_goal == 0))
		t19 = G->vr_et_s == 10.0f;
		if (QI(t19))
		{
			t24 = w == G->world.ofs ();
			if (!QI(t24))
			{
				t25 = E(w)->vr_stick_goal == 0.0f;
			}
			t24 = t24 || t25;
		}
		if (t19 && t24)
		{
			// if(w == world)
			if (w == G->world.ofs ())
			{
				// VR_EM_NextCase();
				qc::VR_EM_NextCase();
				// return;
				return;
			}
			// vr_et_at = VR_ET_Chest(m);
			G->vr_et_at = qc::VR_ET_Chest(m);
			// vr_et_v = w.vr_stick_slide;
			G->vr_et_v = E(w)->vr_stick_slide;
			// w.vr_stick_slide = c == 23 ? w.vr_stick_slide : 17 - w.vr_stick_depth;
			if (c == 23.0f)
			{
				ternary_77545 = E(w)->vr_stick_slide;
			}
			else
			{
				ternary_77545 = 17.0f - E(w)->vr_stick_depth;
			}
			Ent (w).set (&qfields::vr_stick_slide, ternary_77545);
			// if(c == 25)
			if (c == 25.0f)
			{
				// VR_Embed_TakeHand(w, p, cVR_OffHand);
				qc::VR_Embed_TakeHand(w, p, G->cVR_OffHand);
				// VR_Test_Check(w.vr_hold_hands == 3, "both hands on it");
				qc::VR_Test_Check(float(E(w)->vr_hold_hands == 3.0f), QSTR(59296, "both hands on it"));
			}
			// vr_em_org = c == 23 ? w.vr_stick_dir * -1 : VR_AxeStick_Turn(vr_eh_fw, '0 0 1', 90);
			if (c == 23.0f)
			{
				ternary_77546 = E(w)->vr_stick_dir * -1.0f;
			}
			else
			{
				ternary_77546 = qc::VR_AxeStick_Turn(G->vr_eh_fw, glm::vec3(0.0f, 0.0f, 1.0f), 90.0f);
			}
			G->vr_em_org = ternary_77546;
			// vr_eh_for = c == 23 ? 0.4 : 0.2;
			if (c == 23.0f)
			{
				ternary_77549 = 0.400000006f;
			}
			else
			{
				ternary_77549 = 0.200000003f;
			}
			G->vr_eh_for = ternary_77549;
			// VR_EH_HandTo(VRGetHandPos(h) + vr_em_org * (c == 23 ? 8 + max(0, w.vr_hold_err) : 18), vr_eh_for);
			v25 = (E(G->self)->handpos * float(h != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(h == G->cVR_OffHand));
			if (c == 23.0f)
			{
				ternary_77550 = 8.0f + qbi::max_(0.0f, E(w)->vr_hold_err);
			}
			else
			{
				ternary_77550 = 18.0f;
			}
			qc::VR_EH_HandTo(v25 + (G->vr_em_org * ternary_77550), G->vr_eh_for);
			// VR_ET_To(11);
			qc::VR_ET_To(11.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 11 && (t > vr_eh_for + (c == 23 ? 0.5 : 0.04) || !m.vr_knockdown))
		t24 = G->vr_et_s == 11.0f;
		if (QI(t24))
		{
			if (c == 23.0f)
			{
				ternary_77551 = 0.5f;
			}
			else
			{
				ternary_77551 = 0.0399999991f;
			}
			t25 = t > (G->vr_eh_for + ternary_77551);
			if (!QI(t25))
			{
				t26 = !E(m)->vr_knockdown;
			}
			t25 = t25 || t26;
		}
		if (t24 && t25)
		{
			// float bodyWent = (VR_ET_Chest(m) - vr_et_at) * vr_em_org;
			QSETV(OFS_RETURN, qc::VR_ET_Chest(m));
			bodyWent = qdot(QV(OFS_RETURN) - G->vr_et_at, G->vr_em_org);
			// if(c == 23)
			if (c == 23.0f)
			{
				// VR_Test_Check(w != world && w.vr_stick_slide < vr_et_v - 4, sprintf("along its axis, the blade comes (%.1f units of the hand's 8, its stick %.1f cm)", vr_et_v -
				t24 = w != G->world.ofs ();
				if (QI(t24))
				{
					t25 = E(w)->vr_stick_slide < (G->vr_et_v - 4.0f);
				}
				t24 = t24 && t25;
				QBUILTIN(qb::sprintf, QSTR(59297, "along its axis, the blade comes (%.1f units of the hand's 8,..."), G->vr_et_v - E(w)->vr_stick_slide, E(w)->vr_hold_stick);
				qc::VR_Test_Check(t24, QI(F(OFS_RETURN)));
				// VR_Test_Check(bodyWent < 2.5, sprintf("and the body stays (%.1f units)", bodyWent));
				t24 = bodyWent < 2.5f;
				QBUILTIN(qb::sprintf, QSTR(59298, "and the body stays (%.1f units)"), bodyWent);
				qc::VR_Test_Check(t24, QI(F(OFS_RETURN)));
				// else if(c == 24)
			}
			else if (c == 24.0f)
			{
				// vr_em_shallow = bodyWent;
				G->vr_em_shallow = bodyWent;
				// VR_Test_Check(w != world, sprintf("one hand across moves it (%.1f units)", bodyWent));
				t24 = w != G->world.ofs ();
				QBUILTIN(qb::sprintf, QSTR(59299, "one hand across moves it (%.1f units)"), bodyWent);
				qc::VR_Test_Check(t24, QI(F(OFS_RETURN)));
				// else
				// VR_Test_Check(bodyWent > vr_em_shallow * 1.2, sprintf("two hands move it further (%.1f units against %.1f)", bodyWent, vr_em_shallow));
			}
			else
			{
				t24 = bodyWent > (G->vr_em_shallow * 1.20000005f);
				QBUILTIN(qb::sprintf, QSTR(59300, "two hands move it further (%.1f units against %.1f)"), bodyWent, G->vr_em_shallow);
				qc::VR_Test_Check(t24, QI(F(OFS_RETURN)));
				// VR_Embed_DropHand(w, cVR_OffHand, "test");
				qc::VR_Embed_DropHand(w, G->cVR_OffHand, QSTR(54850, "test"));
				// localcmd("tune_reset vr_embed_move_sword_force_deep\ntune_reset vr_embed_move_sword_lift\ntune_reset vr_embed_move_sword_lift_deep\n");
				QBUILTIN(qb::localcmd, QSTR(59301, "tune_reset vr_embed_move_sword_force_deep\ntune_reset vr_embe..."));
				// VR_ET_To(12);
			}
			qc::VR_ET_To(12.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 12 && (!m.vr_knockdown || t > 0.1))
		t24 = G->vr_et_s == 12.0f;
		if (QI(t24))
		{
			t25 = (!E(m)->vr_knockdown) || (t > 0.100000001f);
		}
		if (t24 && t25)
		{
			// VR_EM_NextCase();
			qc::VR_EM_NextCase();
		}
		// return;
s290184:
		return;
	}
	// if(c >= 26 && c <= 29)
	if ((c >= 26.0f) && (c <= 29.0f))
	{
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// if(vr_et_s == 0)
			if (G->vr_et_s == 0.0f)
			{
				// vr_em_class = c == 26 ? "monster_army" : (c == 27 ? "monster_ogre" : (c == 28 ? "monster_shambler" : "monster_sknight"));
				if (c == 26.0f)
				{
					ternary_77553 = QSTR(53651, "monster_army");
				}
				else
				{
					if (c == 27.0f)
					{
						ternary_77554 = QSTR(53624, "monster_ogre");
					}
					else
					{
						if (c == 28.0f)
						{
							ternary_77555 = QSTR(53630, "monster_shambler");
						}
						else
						{
							ternary_77555 = QSTR(55778, "monster_sknight");
						}
						ternary_77554 = ternary_77555;
					}
					ternary_77553 = ternary_77554;
				}
				G->vr_em_class = game::Str (ternary_77553);
				// localcmd("tune_reset vr_embed_stagger_sword\ntune_reset vr_embed_stagger_amount\n");
				QBUILTIN(qb::localcmd, QSTR(59302, "tune_reset vr_embed_stagger_sword\ntune_reset vr_embed_stagge..."));
				// vr_embed_last_hold = 0;
				G->vr_embed_last_hold = 0.0f;
				// vr_embed_last_amount = 0;
				G->vr_embed_last_amount = 0.0f;
			}
			// if(VR_EM_Blow(WID_SWORD, 9, t))
			t24 = qc::VR_EM_Blow(13.0f, 9.0f, t) != 0.0f;
			if (!QI(t24)) goto s290343;
			// VR_Test_Check(w != world, sprintf("%s: stuck", vr_em_class));
			t24 = w != G->world.ofs ();
			QBUILTIN(qb::sprintf, QSTR(59269, "%s: stuck"), G->vr_em_class);
			qc::VR_Test_Check(t24, QI(F(OFS_RETURN)));
			// VR_ET_To(10);
			qc::VR_ET_To(10.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 10 && t > 0.05)
		t25 = t > 0.0500000007f;
		if ((G->vr_et_s == 10.0f) && t25)
		{
			// dprint(sprintf("embedmove: %s: skewer %.2f: %.2f s, amount %.2f, staggering %g\n", vr_em_class, VR_Embed_Skewer(m), vr_embed_last_hold, vr_embed_last_amount, m.
			F(OFS_RETURN) = qc::VR_Embed_Skewer(m);
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(59303, "embedmove: %s: skewer %.2f: %.2f s, amount %.2f, staggering ..."), G->vr_em_class, F(OFS_RETURN), G->vr_embed_last_hold, G->vr_embed_last_amount, E(m)->vr_kd_stagger));
			// if(c == 26)
			switch (qcpp_case(c))
			{
			case 26:
				// vr_em_t1 = vr_embed_last_hold;
				G->vr_em_t1 = G->vr_embed_last_hold;
				// VR_Test_Check(vr_embed_last_hold > 1 && m.vr_kd_stagger, sprintf("a grunt: long, to move it about (%.2f s, amount %.2f)", vr_embed_last_hold, vr_embed_last_amou
				t24 = (G->vr_embed_last_hold > 1.0f) && E(m)->vr_kd_stagger;
				QBUILTIN(qb::sprintf, QSTR(59304, "a grunt: long, to move it about (%.2f s, amount %.2f)"), G->vr_embed_last_hold, G->vr_embed_last_amount);
				qc::VR_Test_Check(t24, QI(F(OFS_RETURN)));
				// VR_Test_Check(vr_embed_last_amount >= cvar_hget(cvarh_vr_embed_stagger_topple), "and off balance");
				F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed_stagger_topple);
				qc::VR_Test_Check(float(G->vr_embed_last_amount >= F(OFS_RETURN)), QSTR(59305, "and off balance"));
				// else if(c == 27)
				break;
			case 27:
				// vr_em_t2 = vr_embed_last_hold;
				G->vr_em_t2 = G->vr_embed_last_hold;
				// VR_Test_Check(vr_embed_last_hold > 0 && vr_embed_last_hold < vr_em_t1 * 0.6 && m.vr_kd_stagger, sprintf("an ogre: much less (%.2f s, amount %.2f)", vr_embed_las
				t24 = G->vr_embed_last_hold > 0.0f && G->vr_embed_last_hold < (G->vr_em_t1 * 0.600000024f);
				t24 = t24 && E(m)->vr_kd_stagger;
				QBUILTIN(qb::sprintf, QSTR(59306, "an ogre: much less (%.2f s, amount %.2f)"), G->vr_embed_last_hold, G->vr_embed_last_amount);
				qc::VR_Test_Check(t24, QI(F(OFS_RETURN)));
				// VR_Test_Check(vr_embed_last_amount < cvar_hget(cvarh_vr_embed_stagger_topple), "with one hand, not off balance");
				F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed_stagger_topple);
				qc::VR_Test_Check(float(G->vr_embed_last_amount < F(OFS_RETURN)), QSTR(59307, "with one hand, not off balance"));
				// VR_Test_Check(vr_embed_last_amount * max(1, cvar_hget(cvarh_vr_embed_stagger_twohand)) >= cvar_hget(cvarh_vr_embed_stagger_topple) * 0.95, sprintf("with two, de
				F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed_stagger_twohand);
				t24 = G->vr_embed_last_amount * qbi::max_(1.0f, F(OFS_RETURN));
				t25 = qbi::cvar_hget(G->cvarh_vr_embed_stagger_topple) * 0.949999988f;
				t24 = t24 >= t25;
				F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed_stagger_twohand);
				QBUILTIN(qb::sprintf, QSTR(59308, "with two, deep, it may be (%.2f)"), G->vr_embed_last_amount * F(OFS_RETURN));
				qc::VR_Test_Check(t24, QI(F(OFS_RETURN)));
				// else if(c == 28)
				break;
			case 28:
				// VR_Test_Check(vr_embed_last_hold > 0 && vr_embed_last_hold < vr_em_t2 * 0.5, sprintf("a Shambler: a moment (%.2f s, amount %.2f)", vr_embed_last_hold, vr_embed_
				t24 = G->vr_embed_last_hold > 0.0f;
				if (QI(t24))
				{
					t25 = G->vr_embed_last_hold < (G->vr_em_t2 * 0.5f);
				}
				t24 = t24 && t25;
				QBUILTIN(qb::sprintf, QSTR(59309, "a Shambler: a moment (%.2f s, amount %.2f)"), G->vr_embed_last_hold, G->vr_embed_last_amount);
				qc::VR_Test_Check(t24, QI(F(OFS_RETURN)));
				// VR_Test_Check(vr_embed_last_amount * max(1, cvar_hget(cvarh_vr_embed_stagger_twohand)) < cvar_hget(cvarh_vr_embed_stagger_topple), "never off balance");
				F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed_stagger_twohand);
				t24 = G->vr_embed_last_amount * qbi::max_(1.0f, F(OFS_RETURN));
				qc::VR_Test_Check(float(t24 < qbi::cvar_hget(G->cvarh_vr_embed_stagger_topple)), QSTR(59310, "never off balance"));
				// else
				// VR_Test_Check(vr_embed_last_hold == 0 && !m.vr_knockdown, sprintf("a boss: none (%.2f s)", vr_embed_last_hold));
				break;
			default:
				t24 = G->vr_embed_last_hold == 0.0f;
				if (QI(t24))
				{
					t25 = !E(m)->vr_knockdown;
				}
				t24 = t24 && t25;
				QBUILTIN(qb::sprintf, QSTR(59311, "a boss: none (%.2f s)"), G->vr_embed_last_hold);
				qc::VR_Test_Check(t24, QI(F(OFS_RETURN)));
				// VR_EM_NextCase();
				break;
			}
			qc::VR_EM_NextCase();
		}
		// return;
s290343:
		return;
	}
	// if(c == 30 || c == 31)
	t25 = c == 31.0f;
	if ((c == 30.0f) || t25)
	{
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// if(vr_et_s == 0)
			if (G->vr_et_s == 0.0f)
			{
				// vr_em_class = "monster_army";
				G->vr_em_class = game::Str (QSTR(53651, "monster_army"));
				// localcmd("tune vr_embed_stagger_sword 6\ntune vr_embed_stagger_amount 0.3\n"); // (it stands through the lift: the blade does it)
				QBUILTIN(qb::localcmd, QSTR(59312, "tune vr_embed_stagger_sword 6\ntune vr_embed_stagger_amount 0..."));
			}
			// if(VR_EM_Blow(WID_SWORD, 9, t))
			t24 = qc::VR_EM_Blow(13.0f, 9.0f, t) != 0.0f;
			if (!QI(t24)) goto s290472;
			// vr_et_w = w;
			G->vr_et_w = Ent (w);
			// VR_ET_To(10);
			qc::VR_ET_To(10.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 10 && (w == world || w.vr_stick_goal == 0))
		t24 = G->vr_et_s == 10.0f;
		if (QI(t24))
		{
			t25 = w == G->world.ofs ();
			if (!QI(t25))
			{
				t26 = E(w)->vr_stick_goal == 0.0f;
			}
			t25 = t25 || t26;
		}
		if (t24 && t25)
		{
			// VR_Test_Check(w != world && m.vr_kd_stagger, sprintf("%s: stuck and staggering (%g, %g)", vr_em_class, w != world, m.vr_kd_stagger));
			t24 = (w != G->world.ofs ()) && E(m)->vr_kd_stagger;
			QBUILTIN(qb::sprintf, QSTR(59313, "%s: stuck and staggering (%g, %g)"), G->vr_em_class, float(w != G->world.ofs ()), E(m)->vr_kd_stagger);
			qc::VR_Test_Check(t24, QI(F(OFS_RETURN)));
			// if(w == world)
			if (w == G->world.ofs ())
			{
				// VR_EM_NextCase();
				qc::VR_EM_NextCase();
				// return;
				return;
			}
			// w.vr_stick_slide = 17 - w.vr_stick_depth;
			Ent (w).set (&qfields::vr_stick_slide, 17.0f - E(w)->vr_stick_depth);
			// if(c == 30)
			if (c == 30.0f)
			{
				// VR_Embed_TakeHand(w, p, cVR_OffHand);
				qc::VR_Embed_TakeHand(w, p, G->cVR_OffHand);
			}
			// vr_et_at = VR_ET_Chest(m);
			G->vr_et_at = qc::VR_ET_Chest(m);
			// vr_eh_for = 0.4;
			G->vr_eh_for = 0.400000006f;
			// VR_EH_HandTo(VRGetHandPos(h) + '0 0 1' * 16, vr_eh_for);
			qc::VR_EH_HandTo(((E(G->self)->handpos * float(h != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(h == G->cVR_OffHand))) + glm::vec3(0.0f, 0.0f, 16.0f), G->vr_eh_for);
			// VR_ET_To(11);
			qc::VR_ET_To(11.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 11 && (w == world || t > vr_eh_for + 0.2))
		t25 = G->vr_et_s == 11.0f;
		if (QI(t25))
		{
			t26 = w == G->world.ofs ();
			if (!QI(t26))
			{
				t27 = t > (G->vr_eh_for + 0.200000003f);
			}
			t26 = t26 || t27;
		}
		if (t25 && t26)
		{
			// vector chestNow = VR_ET_Chest(m);
			chestNow = qc::VR_ET_Chest(m);
			// float rose = chestNow_z - vr_et_at_z;
			rose = chestNow.z - G->vr_et_at.z;
			// dprint(sprintf("embedmove: %s rose %.1f units of the hand's 16, %.0f N\n", vr_em_class, rose, ragdolltug(m, p, h, 1)));
			F(OFS_RETURN) = qc::ragdolltug(m, p, h, 1.0f, QV(OFS_PARM4), F(OFS_PARM5), F(OFS_PARM6));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(59314, "embedmove: %s rose %.1f units of the hand's 16, %.0f N\n"), G->vr_em_class, rose, F(OFS_RETURN)));
			// if(c == 30)
			if (c == 30.0f)
			{
				// vr_em_axe = rose;
				G->vr_em_axe = rose;
				// VR_Test_Check(rose > 8, sprintf("two hands: a grunt comes up on the blade (%.1f units of the hand's 16)", rose));
				t25 = rose > 8.0f;
				QBUILTIN(qb::sprintf, QSTR(59315, "two hands: a grunt comes up on the blade (%.1f units of the ..."), rose);
				qc::VR_Test_Check(t25, QI(F(OFS_RETURN)));
				// else
				// VR_Test_Check(rose > 2, sprintf("one hand: as slowly as this, it comes too (%.1f units against %.1f)", rose, vr_em_axe));
			}
			else
			{
				t25 = rose > 2.0f;
				QBUILTIN(qb::sprintf, QSTR(59316, "one hand: as slowly as this, it comes too (%.1f units agains..."), rose, G->vr_em_axe);
				qc::VR_Test_Check(t25, QI(F(OFS_RETURN)));
				// if(w != world && c == 30)
			}
			if ((w != G->world.ofs ()) && (c == 30.0f))
			{
				// VR_Embed_DropHand(w, cVR_OffHand, "test");
				qc::VR_Embed_DropHand(w, G->cVR_OffHand, QSTR(54850, "test"));
			}
			// localcmd("tune_reset vr_embed_stagger_sword\n");
			QBUILTIN(qb::localcmd, QSTR(59317, "tune_reset vr_embed_stagger_sword\n"));
			// VR_EM_NextCase();
			qc::VR_EM_NextCase();
		}
		// return;
s290472:
		return;
	}
	// if(c >= 32 && c <= 34)
	if ((c >= 32.0f) && (c <= 34.0f))
	{
		// if(vr_et_s == 0)
		if (G->vr_et_s == 0.0f)
		{
			// localcmd(c == 33 ? "tune vr_melee_body_speed 0\n" : "tune_reset vr_melee_body_speed\n");
			if (c == 33.0f)
			{
				ternary_77560 = QSTR(59289, "tune vr_melee_body_speed 0\n");
			}
			else
			{
				ternary_77560 = QSTR(59290, "tune_reset vr_melee_body_speed\n");
			}
			QBUILTIN(qb::localcmd, ternary_77560);
			// setorigin(p, vr_eh_home);
			QBUILTIN(qb::setorigin, p, G->vr_eh_home);
			// p.velocity = '0 0 0';
			Ent (p).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
			// vr_et_m = VR_ET_Grunt(110);
			G->vr_et_m = Ent (qc::VR_ET_Grunt(110.0f));
			// localcmd(c == 34 ? "-grabmain\n" : "+grabmain\n");
			if (c == 34.0f)
			{
				ternary_77561 = QSTR(59186, "-grabmain\n");
			}
			else
			{
				ternary_77561 = QSTR(59145, "+grabmain\n");
			}
			QBUILTIN(qb::localcmd, ternary_77561);
			// VR_ET_To(1);
			qc::VR_ET_To(1.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 1 && t > 0.1 && (c == 34 || VR_HandGrabUtil_IsHandGrabbing(p, h)))
		t26 = t > 0.100000001f;
		t25 = (G->vr_et_s == 1.0f) && t26;
		if (QI(t25))
		{
			t26 = c == 34.0f || ((!(!(float)((int)E(p)->vrbits0 & (int)G->FL_CLIENT_))) * (h != G->cVR_OffHand)) + ((!(!(float)((int)E(p)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (h == G->cVR_OffHand));
		}
		if (t25 && t26)
		{
			// vector toChest = VR_ET_Chest(m) - p.origin;
			QSETV(OFS_RETURN, qc::VR_ET_Chest(m));
			toChest = QV(OFS_RETURN) - E(p)->origin;
			// float chestUp = toChest_z;
			chestUp = toChest.z;
			// toChest_z = 0;
			toChest.z = 0.0f;
			// vr_eh_fw = normalize(toChest);
			G->vr_eh_fw = qbi::normalize(toChest);
			// vr_em_org = vr_eh_fw * 30 + '0 0 1' * chestUp; // (where the hand stays, from you: it reaches the grunt before you do)
			G->vr_em_org = (G->vr_eh_fw * 30.0f) + (glm::vec3(0.0f, 0.0f, 1.0f) * chestUp);
			// VR_EH_HandTo(p.origin + vr_em_org, 0);
			qc::VR_EH_HandTo(E(p)->origin + G->vr_em_org, 0.0f);
			// VR_ET_To(2);
			qc::VR_ET_To(2.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 2 && t > 0.15)
		if ((G->vr_et_s == 2.0f) && (t > 0.150000006f))
		{
			// vr_et_v = m.health;
			G->vr_et_v = E(m)->health;
			// VR_Blow(h).mh_bodyspeed = 0;
			I(OFS_RETURN) = qc::VR_Blow(h);
			Ent (I(OFS_RETURN)).set (&qfields::mh_bodyspeed, 0.0f);
			// VR_EM_Walk(vr_eh_fw);
			qc::VR_EM_Walk(G->vr_eh_fw);
			// VR_ET_To(3);
			qc::VR_ET_To(3.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 3)
		if (G->vr_et_s == 3.0f)
		{
			// VR_EH_HandTo(p.origin + vr_em_org, 0); // (it goes with you: no swing)
			qc::VR_EH_HandTo(E(p)->origin + G->vr_em_org, 0.0f);
			// if(m.health < vr_et_v || t > 1.2)
			t26 = t > 1.20000005f;
			if ((E(m)->health < G->vr_et_v) || t26)
			{
				// entity bl = VR_Blow(h);
				bl = qc::VR_Blow(h);
				// if(c == 32)
				if (c == 32.0f)
				{
					// VR_Test_Check(m.health < vr_et_v && bl.mh_kind == VR_MKIND_PUNCH, sprintf("a closed fist held still, run into it, punches (body %.1f m/s, hand %.1f m/s, %g of %
					t25 = E(m)->health < G->vr_et_v && E(bl)->mh_kind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
					F(OFS_RETURN) = qbi::vlen(E(bl)->mh_vgrip);
					QBUILTIN(qb::sprintf, QSTR(59318, "a closed fist held still, run into it, punches (body %.1f m/..."), E(bl)->mh_bodyspeed, F(OFS_RETURN), E(m)->health, G->vr_et_v);
					qc::VR_Test_Check(t25, QI(F(OFS_RETURN)));
					// VR_Test_Check(bl.mh_bodyspeed > 0 && bl.mh_dmgspeed < bl.mh_speed * 0.6, sprintf("its damage by less: %.1f m/s of its %.1f", bl.mh_dmgspeed, bl.mh_speed));
					t25 = E(bl)->mh_bodyspeed > 0.0f && E(bl)->mh_dmgspeed < (E(bl)->mh_speed * 0.600000024f);
					QBUILTIN(qb::sprintf, QSTR(59319, "its damage by less: %.1f m/s of its %.1f"), E(bl)->mh_dmgspeed, E(bl)->mh_speed);
					qc::VR_Test_Check(t25, QI(F(OFS_RETURN)));
					// else
					// VR_Test_Check(m.health == vr_et_v, sprintf("%s: nothing (%g of %g)", c == 33 ? "vr_melee_body_speed 0" : "an open hand", m.health, vr_et_v));
				}
				else
				{
					t25 = E(m)->health == G->vr_et_v;
					if (c == 33.0f)
					{
						ternary_77567 = QSTR(59321, "vr_melee_body_speed 0");
					}
					else
					{
						ternary_77567 = QSTR(59322, "an open hand");
					}
					QBUILTIN(qb::sprintf, QSTR(59320, "%s: nothing (%g of %g)"), ternary_77567, E(m)->health, G->vr_et_v);
					qc::VR_Test_Check(t25, QI(F(OFS_RETURN)));
					// localcmd("tune_reset vr_melee_body_speed\n");
					QBUILTIN(qb::localcmd, QSTR(59290, "tune_reset vr_melee_body_speed\n"));
					// VR_EM_NextCase();
				}
				qc::VR_EM_NextCase();
			}
			// return;
		}
		return;
	}
	// float cmF = 0.01 * VRMetersToUnits();
	cmF = 0.00999999978f * qc::VRMetersToUnits();
	// if((c >= 35 && c <= 41) || (c >= 43 && c <= 45))
	t26 = c <= 41.0f;
	t25 = (c >= 35.0f) && t26;
	if (!QI(t25))
	{
		t27 = c <= 45.0f;
		t26 = (c >= 43.0f) && t27;
	}
	if (t25 || t26)
	{
		// float dead = (c >= 38 && c <= 41) || c == 44;
		t25 = (c >= 38.0f) && (c <= 41.0f);
		dead = t25 || (c == 44.0f);
		// float axeF = c == 37 || c == 41;
		t26 = c == 41.0f;
		axeF = (c == 37.0f) || t26;
		// float strongF = c >= 43;
		strongF = c >= 43.0f;
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// if(vr_et_s == 0)
			if (G->vr_et_s == 0.0f)
			{
				// localcmd("tune vr_embed_stagger_sword 6\ntune vr_embed_stagger_axe 6\ntune vr_embed_stagger_amount 0.3\n");
				QBUILTIN(qb::localcmd, QSTR(59323, "tune vr_embed_stagger_sword 6\ntune vr_embed_stagger_axe 6\ntu..."));
				// cvar_set("vr_embed_hold_strength", strongF ? "10" : ftos(vr_ef_strength));
				if (strongF != 0.0f)
				{
					ternary_77572 = QSTR(58874, "10");
				}
				else
				{
					ternary_77572 = QBUILTINI(qb::ftos, G->vr_ef_strength);
				}
				QBUILTIN(qb::cvar_set, QSTR(52021, "vr_embed_hold_strength"), ternary_77572);
			}
			// vr_et_up = axeF ? 0 : 6;
			if (axeF != 0.0f)
			{
				ternary_77573 = 0.0f;
			}
			else
			{
				ternary_77573 = 6.0f;
			}
			G->vr_et_up = ternary_77573;
			// float blownF = axeF ? VR_EH_Blow(WID_AXE, 13, 0, TRUE, t) : VR_EM_Blow(WID_SWORD, 9, t);
			if (axeF != 0.0f)
			{
				t25 = qc::VR_EH_Blow(2.0f, 13.0f, 0.0f, G->TRUE_, t);
				ternary_77575 = t25;
			}
			else
			{
				ternary_77575 = qc::VR_EM_Blow(13.0f, 9.0f, t);
			}
			blownF = ternary_77575;
			// if(blownF)
			if (!(blownF != 0.0f)) goto s291089;
			// VR_Test_Check(w != world && (dead || m.vr_kd_stagger), sprintf("case %g: stuck%s (%g, %g)", c, dead ? "" : " and staggering", w != world, m.vr_kd_stagger));
			t25 = w != G->world.ofs ();
			if (QI(t25))
			{
				t26 = dead || E(m)->vr_kd_stagger;
			}
			t25 = t25 && t26;
			if (dead != 0.0f)
			{
				ternary_77576 = QSTR(53425, "");
			}
			else
			{
				ternary_77576 = QSTR(59325, " and staggering");
			}
			QBUILTIN(qb::sprintf, QSTR(59324, "case %g: stuck%s (%g, %g)"), c, ternary_77576, float(w != G->world.ofs ()), E(m)->vr_kd_stagger);
			qc::VR_Test_Check(t25, QI(F(OFS_RETURN)));
			// if(w == world)
			if (w == G->world.ofs ())
			{
				// VR_EM_NextCase();
				qc::VR_EM_NextCase();
				// return;
				return;
			}
			// vr_et_w = w;
			G->vr_et_w = Ent (w);
			// VR_ET_To(10);
			qc::VR_ET_To(10.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 10 && (w == world || w.vr_stick_goal == 0) && t > (axeF ? 0.1 : 0))
		t25 = G->vr_et_s == 10.0f;
		if (QI(t25))
		{
			t26 = w == G->world.ofs ();
			if (!QI(t26))
			{
				t27 = E(w)->vr_stick_goal == 0.0f;
			}
			t26 = t26 || t27;
		}
		t25 = t25 && t26;
		if (QI(t25))
		{
			if (axeF != 0.0f)
			{
				ternary_77577 = 0.100000001f;
			}
			else
			{
				ternary_77577 = 0.0f;
			}
			t26 = t > ternary_77577;
		}
		if (t25 && t26)
		{
			// if(!axeF)
			if (!QI(axeF))
			{
				// w.vr_stick_slide = max(1, w.vr_stick_bladelen) * cvar_hget(cvarh_vr_embed_hold_sword_most) * 0.01 - w.vr_stick_depth; // (as deep as it goes)
				t25 = qbi::max_(1.0f, E(w)->vr_stick_bladelen);
				t25 = t25 * qbi::cvar_hget(G->cvarh_vr_embed_hold_sword_most);
				t25 = (t25 * 0.00999999978f) - E(w)->vr_stick_depth;
				Ent (w).set (&qfields::vr_stick_slide, t25);
			}
			// if(dead)
			if (dead != 0.0f)
			{
				// m.health = 1;
				Ent (m).set (&qfields::health, 1.0f);
				// T_Damage(m, p, p, 5);
				qc::T_Damage(m, p, p, 5.0f);
			}
			// VR_ET_To(11);
			qc::VR_ET_To(11.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 11 && t > (dead ? 1.2 : 0.4))
		t25 = G->vr_et_s == 11.0f;
		if (QI(t25))
		{
			if (dead != 0.0f)
			{
				ternary_77578 = 1.20000005f;
			}
			else
			{
				ternary_77578 = 0.400000006f;
			}
			t26 = t > ternary_77578;
		}
		if (t25 && t26)
		{
			// float liftF = c == 36 || c == 39 || strongF;
			liftF = ((c == 36.0f) || (c == 39.0f)) || strongF;
			// float pullF = c == 38 || c == 41;
			pullF = (c == 38.0f) || (c == 41.0f);
			// vr_em_org = liftF ? '0 0 1' : (pullF ? vr_eh_fw * -1 : VR_AxeStick_Turn(vr_eh_fw, '0 0 1', 90));
			if (liftF != 0.0f)
			{
				ternary_77581 = glm::vec3(0.0f, 0.0f, 1.0f);
			}
			else
			{
				if (pullF != 0.0f)
				{
					ternary_77584 = G->vr_eh_fw * -1.0f;
				}
				else
				{
					ternary_77584 = qc::VR_AxeStick_Turn(G->vr_eh_fw, glm::vec3(0.0f, 0.0f, 1.0f), 90.0f);
				}
				ternary_77581 = ternary_77584;
			}
			G->vr_em_org = ternary_77581;
			// if(axeF)
			if (axeF != 0.0f)
			{
				// vr_em_org = vr_eh_fw * -1;
				G->vr_em_org = G->vr_eh_fw * -1.0f;
				// vr_em_org = normalize(vr_em_org - vr_et_w.vr_stick_dir * (vr_em_org * vr_et_w.vr_stick_dir));
				G->vr_em_org = qbi::normalize(G->vr_em_org - (E(G->vr_et_w)->vr_stick_dir * qdot(G->vr_em_org, E(G->vr_et_w)->vr_stick_dir)));
			}
			// vr_et_v = (strongF ? 110 : (liftF ? 50 : (pullF ? 30 : 40))) * cmF;
			if (strongF != 0.0f)
			{
				ternary_77587 = 110.0f;
			}
			else
			{
				if (liftF != 0.0f)
				{
					ternary_77588 = 50.0f;
				}
				else
				{
					if (pullF != 0.0f)
					{
						ternary_77589 = 30.0f;
					}
					else
					{
						ternary_77589 = 40.0f;
					}
					ternary_77588 = ternary_77589;
				}
				ternary_77587 = ternary_77588;
			}
			G->vr_et_v = ternary_77587 * cmF;
			// vr_eh_for = (liftF || pullF) ? 1 : 0.4;
			if (liftF || pullF)
			{
				ternary_77590 = 1.0f;
			}
			else
			{
				ternary_77590 = 0.400000006f;
			}
			G->vr_eh_for = ternary_77590;
			// vr_et_at = vr_et_w.vr_stick_at;
			G->vr_et_at = E(G->vr_et_w)->vr_stick_at;
			// vr_eh_start = VRGetHandPos(h);
			G->vr_eh_start = (E(G->self)->handpos * float(h != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(h == G->cVR_OffHand));
			// vr_ef_max = 0;
			G->vr_ef_max = 0.0f;
			// vr_ef_at_x = 0;
			G->vr_ef_at.x = 0.0f;
			// vr_et_v2 = 0;
			G->vr_et_v2 = 0.0f;
			// vr_em_inhand = VR_EM_InHand(vr_et_at - vr_eh_start);
			G->vr_em_inhand = qc::VR_EM_InHand(G->vr_et_at - G->vr_eh_start);
			// vr_em_turned = 0;
			G->vr_em_turned = 0.0f;
			// VR_EH_HandTo(vr_eh_start + vr_em_org * vr_et_v, vr_eh_for);
			qc::VR_EH_HandTo(G->vr_eh_start + (G->vr_em_org * G->vr_et_v), G->vr_eh_for);
			// VR_ET_To(12);
			qc::VR_ET_To(12.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 12 || vr_et_s == 13)
		if ((G->vr_et_s == 12.0f) || (G->vr_et_s == 13.0f))
		{
			// if(c == 45 && vr_et_s == 12 && vr_em_turned < 50)
			t26 = (c == 45.0f) && (G->vr_et_s == 12.0f);
			if (t26 && (G->vr_em_turned < 50.0f))
			{
				// vr_em_turned = vr_em_turned + 1;
				G->vr_em_turned = G->vr_em_turned + 1.0f;
				// localcmd("vr_mock_hand_turn main -1 0 0\n");
				QBUILTIN(qb::localcmd, QSTR(59326, "vr_mock_hand_turn main -1 0 0\n"));
			}
			// vector handWent = VRGetHandPos(h) - vr_eh_start;
			handWent = ((E(G->self)->handpos * float(h != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(h == G->cVR_OffHand))) - G->vr_eh_start;
			// vector woundWent = vr_et_w.vr_stick_at - vr_et_at;
			woundWent = E(G->vr_et_w)->vr_stick_at - G->vr_et_at;
			// vr_ef_max = max(vr_ef_max, vlen(handWent - woundWent));
			G->vr_ef_max = qbi::max_(G->vr_ef_max, qbi::vlen(handWent - woundWent));
			// vr_ef_at_x = max(vr_ef_at_x, ragdolltug(m, p, h, 16)); // (the spring's own stretch at most)
			F(OFS_RETURN) = qc::ragdolltug(m, p, h, 16.0f, QV(OFS_PARM4), F(OFS_PARM5), F(OFS_PARM6));
			G->vr_ef_at.x = qbi::max_(G->vr_ef_at.x, F(OFS_RETURN));
			// float follow = (woundWent * vr_em_org) / vr_et_v;
			follow = qdot(woundWent, G->vr_em_org) / G->vr_et_v;
			// if(vr_et_s == 12 && t >= vr_eh_for)
			t28 = t >= G->vr_eh_for;
			if ((G->vr_et_s == 12.0f) && t28)
			{
				// vr_et_v2 = follow;
				G->vr_et_v2 = follow;
				// vr_ef_hand_x = (handWent * vr_em_org) / vr_et_v; // (the hand's own share of its move by then)
				G->vr_ef_hand.x = qdot(handWent, G->vr_em_org) / G->vr_et_v;
				// vr_ef_hand_y = vr_et_w.vr_hold_strain;
				G->vr_ef_hand.y = E(G->vr_et_w)->vr_hold_strain;
				// VR_ET_To(13);
				qc::VR_ET_To(13.0f);
				// return;
				return;
			}
			// else if(vr_et_s == 13 && (t >= (strongF ? 1 : 0.4) || VR_EH_Blade() == world))
			t27 = G->vr_et_s == 13.0f;
			if (QI(t27))
			{
				if (strongF != 0.0f)
				{
					ternary_77598 = 1.0f;
				}
				else
				{
					ternary_77598 = 0.400000006f;
				}
				t28 = t >= ternary_77598;
				if (!QI(t28))
				{
					I(OFS_RETURN) = qc::VR_EH_Blade();
					t29 = I(OFS_RETURN) == G->world.ofs ();
				}
				t28 = t28 || t29;
			}
			if (t27 && t28)
			{
				// string what = c == 35 ? "staggering, sword, sideways" : (c == 36 ? "staggering, sword, lifted" : (c == 37 ? "staggering, axe, pulled back" :
				if (c == 35.0f)
				{
					ternary_77600 = QSTR(59327, "staggering, sword, sideways");
				}
				else
				{
					if (c == 36.0f)
					{
						ternary_77601 = QSTR(59328, "staggering, sword, lifted");
					}
					else
					{
						if (c == 37.0f)
						{
							ternary_77602 = QSTR(59329, "staggering, axe, pulled back");
							// (c == 38 ? "dead, sword, slow pull" : (c == 39 ? "dead, sword, lifted" : (c == 40 ? "dead, sword, sideways" :
						}
						else
						{
							if (c == 38.0f)
							{
								ternary_77603 = QSTR(59330, "dead, sword, slow pull");
							}
							else
							{
								if (c == 39.0f)
								{
									ternary_77604 = QSTR(59331, "dead, sword, lifted");
								}
								else
								{
									if (c == 40.0f)
									{
										ternary_77605 = QSTR(59332, "dead, sword, sideways");
										// (c == 41 ? "dead, axe, slow pull" : (c == 43 ? "x10, staggering, sword, lifted overhead" : (c == 44 ? "x10, dead, sword, lifted overhead" : "x10, staggering, sw
									}
									else
									{
										if (c == 41.0f)
										{
											ternary_77606 = QSTR(59333, "dead, axe, slow pull");
										}
										else
										{
											if (c == 43.0f)
											{
												ternary_77607 = QSTR(59334, "x10, staggering, sword, lifted overhead");
											}
											else
											{
												if (c == 44.0f)
												{
													ternary_77608 = QSTR(59335, "x10, dead, sword, lifted overhead");
												}
												else
												{
													ternary_77608 = QSTR(59336, "x10, staggering, sword, lifted overhead, the wrist turning u...");
												}
												ternary_77607 = ternary_77608;
											}
											ternary_77606 = ternary_77607;
										}
										ternary_77605 = ternary_77606;
									}
									ternary_77604 = ternary_77605;
								}
								ternary_77603 = ternary_77604;
							}
							ternary_77602 = ternary_77603;
						}
						ternary_77601 = ternary_77602;
					}
					ternary_77600 = ternary_77601;
				}
				what = ternary_77600;
				// float ofHand = (woundWent * vr_em_org) / max(0.01, handWent * vr_em_org);
				t27 = qdot(woundWent, G->vr_em_org);
				ofHand = t27 / qbi::max_(0.00999999978f, qdot(handWent, G->vr_em_org));
				// VR_Test_Print(strcat(sprintf("%s: case %g %s: end %.0f%% settled %.0f%% (%.0f%% of the hand's) ", vr_test_tag, c, what, vr_et_v2 * 100, follow * 100, ofHand * 1
				QBUILTIN(qb::sprintf, QSTR(59337, "%s: case %g %s: end %.0f%% settled %.0f%% (%.0f%% of the han..."), G->vr_test_tag, c, what, G->vr_et_v2 * 100.0f, follow * 100.0f, ofHand * 100.0f);
				// sprintf("lag %.1f spring %.1f strain %.2f hand %.0f%% axial %.1f\n", vr_ef_max / cmF, vr_ef_at_x / cmF, vr_ef_hand_y, vr_ef_hand_x * 100, vr_et_w.vr_hold_axial 
				I(OFS_PARM0) = QSTR(59338, "lag %.1f spring %.1f strain %.2f hand %.0f%% axial %.1f\n");
				F(OFS_PARM1) = G->vr_ef_max / cmF;
				F(OFS_PARM2) = G->vr_ef_at.x / cmF;
				F(OFS_PARM3) = G->vr_ef_hand.y;
				F(OFS_PARM4) = G->vr_ef_hand.x * 100.0f;
				F(OFS_PARM5) = E(G->vr_et_w)->vr_hold_axial / cmF;
				t27 = F(OFS_RETURN);
				QCPP_BUILTIN(290986, 6, 65); // sprintf
				qc::VR_Test_Print(QI(QBUILTINF(qb::strcat, t27, F(OFS_RETURN))));
				// VR_Test_Check(VR_EH_Blade() != world, sprintf("case %g: %s: still held", c, what));
				I(OFS_RETURN) = qc::VR_EH_Blade();
				t27 = I(OFS_RETURN) != G->world.ofs ();
				QBUILTIN(qb::sprintf, QSTR(59339, "case %g: %s: still held"), c, what);
				qc::VR_Test_Check(t27, QI(F(OFS_RETURN)));
				// float leastF = axeF ? 0.5 : (c == 35 ? 0.6 : 0.75);
				if (axeF != 0.0f)
				{
					ternary_77611 = 0.5f;
				}
				else
				{
					if (c == 35.0f)
					{
						ternary_77612 = 0.600000024f;
					}
					else
					{
						ternary_77612 = 0.75f;
					}
					ternary_77611 = ternary_77612;
				}
				leastF = ternary_77611;
				// if(strongF)
				if (strongF != 0.0f)
				{
					// VR_Test_Check(ofHand >= 0.9, sprintf("case %g: %s: it comes all the way (%.0f%% of the hand's way, at least 90%%)", c, what, ofHand * 100));
					t27 = ofHand >= 0.899999976f;
					QBUILTIN(qb::sprintf, QSTR(59340, "case %g: %s: it comes all the way (%.0f%% of the hand's way,..."), c, what, ofHand * 100.0f);
					qc::VR_Test_Check(t27, QI(F(OFS_RETURN)));
				}
				// if(c == 45)
				if (c == 45.0f)
				{
					// vector inHand = VR_EM_InHand(vr_et_w.vr_stick_at - VRGetHandPos(h));
					inHand = qc::VR_EM_InHand(E(G->vr_et_w)->vr_stick_at - ((E(G->self)->handpos * float(h != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(h == G->cVR_OffHand))));
					// float offDeg = atan2(vlen(inHand - vr_em_inhand * (inHand * vr_em_inhand)), inHand * vr_em_inhand) * 57.29578;
					F(OFS_RETURN) = qbi::vlen(inHand - (G->vr_em_inhand * qdot(inHand, G->vr_em_inhand)));
					offDeg = QBUILTINF(qb::atan2, F(OFS_RETURN), qdot(inHand, G->vr_em_inhand)) * 57.2957802f;
					// VR_Test_Print(sprintf("%s: case 45: the wound %.0f degrees off its way from the hand as it took hold (the wrist turned %g)\n", vr_test_tag, offDeg, vr_em_turned
					qc::VR_Test_Print(QI(QBUILTINF(qb::sprintf, QSTR(59341, "%s: case 45: the wound %.0f degrees off its way from the han..."), G->vr_test_tag, offDeg, G->vr_em_turned)));
					// VR_Test_Check(offDeg <= 20, sprintf("case 45: the body goes round with the wrist (the wound %.0f degrees off its way in the hand, at most 20; level, as before, 
					t28 = offDeg <= 20.0f;
					QBUILTIN(qb::sprintf, QSTR(59342, "case 45: the body goes round with the wrist (the wound %.0f ..."), offDeg);
					qc::VR_Test_Check(t28, QI(F(OFS_RETURN)));
					// else
					// VR_Test_Check(follow >= leastF, sprintf("case %g: %s: it follows (%.0f%% settled, at least %.0f%%)", c, what, follow * 100, leastF * 100));
				}
				else
				{
					t28 = follow >= leastF;
					QBUILTIN(qb::sprintf, QSTR(59343, "case %g: %s: it follows (%.0f%% settled, at least %.0f%%)"), c, what, follow * 100.0f, leastF * 100.0f);
					qc::VR_Test_Check(t28, QI(F(OFS_RETURN)));
					// if(c == 36)
				}
				if (c == 36.0f)
				{
					// VR_Test_Check(vr_et_v2 >= 0.6, sprintf("one hand lifts a grunt on a deep sword (%.0f%% of the hand's 50 cm by the move's end)", vr_et_v2 * 100));
					t28 = G->vr_et_v2 >= 0.600000024f;
					QBUILTIN(qb::sprintf, QSTR(59344, "one hand lifts a grunt on a deep sword (%.0f%% of the hand's..."), G->vr_et_v2 * 100.0f);
					qc::VR_Test_Check(t28, QI(F(OFS_RETURN)));
				}
				// cvar_set("vr_embed_hold_strength", ftos(vr_ef_strength));
				QBUILTIN(qb::ftos, G->vr_ef_strength);
				QBUILTIN(qb::cvar_set, QSTR(52021, "vr_embed_hold_strength"), F(OFS_RETURN));
				// VR_EM_NextCase();
				qc::VR_EM_NextCase();
			}
			// return;
		}
s291089:
		return;
	}
	// if(c == 42)
	if (c == 42.0f)
	{
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// if(vr_et_s == 0)
			if (G->vr_et_s == 0.0f)
			{
				// localcmd("tune_reset vr_embed_stagger_push\ntune_reset vr_embed_stagger_sword\ntune_reset vr_embed_stagger_amount\n");
				QBUILTIN(qb::localcmd, QSTR(59345, "tune_reset vr_embed_stagger_push\ntune_reset vr_embed_stagger..."));
			}
			// vr_et_up = 6;
			G->vr_et_up = 6.0f;
			// if(VR_EM_Blow(WID_SWORD, 9, t))
			t28 = qc::VR_EM_Blow(13.0f, 9.0f, t) != 0.0f;
			if (!QI(t28)) goto s291187;
			// VR_Test_Check(w != world && m.vr_knockdown, sprintf("case 42: stuck and gone active ragdoll (%g, knockdown %g)", w != world, m.vr_knockdown));
			t28 = (w != G->world.ofs ()) && E(m)->vr_knockdown;
			t29 = w != G->world.ofs ();
			QBUILTIN(qb::sprintf, QSTR(59346, "case 42: stuck and gone active ragdoll (%g, knockdown %g)"), t29, E(m)->vr_knockdown);
			qc::VR_Test_Check(t28, QI(F(OFS_RETURN)));
			// if(w == world || !m.vr_knockdown)
			t28 = w == G->world.ofs ();
			if (!QI(t28))
			{
				t29 = !E(m)->vr_knockdown;
			}
			if (t28 || t29)
			{
				// VR_EM_NextCase();
				qc::VR_EM_NextCase();
				// return;
				return;
			}
			// vr_et_w = w;
			G->vr_et_w = Ent (w);
			// vr_ef_max = 0;
			G->vr_ef_max = 0.0f;
			// vr_et_v2 = 0;
			G->vr_et_v2 = 0.0f;
			// VR_ET_To(10);
			qc::VR_ET_To(10.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 10)
		if (G->vr_et_s == 10.0f)
		{
			// vr_ef_max = max(vr_ef_max, vr_et_w.vr_hold_far);
			G->vr_ef_max = qbi::max_(G->vr_ef_max, E(G->vr_et_w)->vr_hold_far);
			// vr_et_v2 = max(vr_et_v2, m.vr_kd_stagger ? 0 : 1); // (it toppled: knocked down, no longer staggering)
			if (E(m)->vr_kd_stagger != 0.0f)
			{
				ternary_77617 = 0.0f;
			}
			else
			{
				ternary_77617 = 1.0f;
			}
			G->vr_et_v2 = qbi::max_(G->vr_et_v2, ternary_77617);
			// if(VR_EH_Blade() == world || !m.vr_knockdown || t >= 4)
			I(OFS_RETURN) = qc::VR_EH_Blade();
			t28 = I(OFS_RETURN) == G->world.ofs ();
			if (!QI(t28))
			{
				t29 = !E(m)->vr_knockdown;
			}
			t28 = t28 || t29;
			if (t28 || (t >= 4.0f))
			{
				// VR_EH_Blade() != world, m.vr_knockdown ? (vr_et_v2 ? "down" : "staggering") : "standing again", vr_ef_max));
				I(OFS_RETURN) = qc::VR_EH_Blade();
				t28 = I(OFS_RETURN) != G->world.ofs ();
				if (E(m)->vr_knockdown != 0.0f)
				{
					if (G->vr_et_v2 != 0.0f)
					{
						ternary_77618 = QSTR(54440, "down");
					}
					else
					{
						ternary_77618 = QSTR(59348, "staggering");
					}
					ternary_77619 = ternary_77618;
				}
				else
				{
					ternary_77619 = QSTR(59349, "standing again");
				}
				qc::VR_Test_Print(QI(QBUILTINF(qb::sprintf, QSTR(59347, "%s: case 42 held through its stagger: %.1f s, held %g, %s, t..."), G->vr_test_tag, t, t28, ternary_77619, G->vr_ef_max)));
				// VR_Test_Check(VR_EH_Blade() != world, sprintf("case 42: the grip holds while it goes active ragdoll (%.1f s, the hand %.1f cm off at most)", t, vr_ef_max));
				I(OFS_RETURN) = qc::VR_EH_Blade();
				t28 = I(OFS_RETURN) != G->world.ofs ();
				QBUILTIN(qb::sprintf, QSTR(59350, "case 42: the grip holds while it goes active ragdoll (%.1f s..."), t, G->vr_ef_max);
				qc::VR_Test_Check(t28, QI(F(OFS_RETURN)));
				// VR_EM_NextCase();
				qc::VR_EM_NextCase();
			}
			// return;
		}
s291187:
		return;
	}
	// if((c == 46 || c == 47) && vr_eg_on)
	t29 = c == 47.0f;
	if (((c == 46.0f) || t29) && G->vr_eg_on)
	{
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// if(vr_et_s == 0)
			if (G->vr_et_s == 0.0f)
			{
				// cvar_set("vr_embed_probe", "reset");
				QBUILTIN(qb::cvar_set, QSTR(59351, "vr_embed_probe"), QSTR(59352, "reset"));
			}
			// vr_et_up = 6;
			G->vr_et_up = 6.0f;
			// if(VR_EM_Blow(WID_SWORD, 9, t))
			t28 = qc::VR_EM_Blow(13.0f, 9.0f, t) != 0.0f;
			if (!QI(t28)) goto s291495;
			// VR_Test_Check(w != world, sprintf("case %g: stuck", c));
			t28 = w != G->world.ofs ();
			QBUILTIN(qb::sprintf, QSTR(59353, "case %g: stuck"), c);
			qc::VR_Test_Check(t28, QI(F(OFS_RETURN)));
			// if(w == world)
			if (w == G->world.ofs ())
			{
				// VR_EM_NextCase();
				qc::VR_EM_NextCase();
				// return;
				return;
			}
			// vr_et_w = w;
			G->vr_et_w = Ent (w);
			// VR_ET_To(10);
			qc::VR_ET_To(10.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 10 && (w == world || w.vr_stick_goal == 0))
		t28 = G->vr_et_s == 10.0f;
		if (QI(t28))
		{
			t29 = w == G->world.ofs ();
			if (!QI(t29))
			{
				t30 = E(w)->vr_stick_goal == 0.0f;
			}
			t29 = t29 || t30;
		}
		if (t28 && t29)
		{
			// m.health = 1;
			Ent (m).set (&qfields::health, 1.0f);
			// T_Damage(m, p, p, 5);
			qc::T_Damage(m, p, p, 5.0f);
			// localcmd("vr_mock_hand_aim main off\n");
			QBUILTIN(qb::localcmd, QSTR(59189, "vr_mock_hand_aim main off\n"));
			// VR_ET_To(11);
			qc::VR_ET_To(11.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 11 && t > 1.2)
		t29 = t > 1.20000005f;
		if ((G->vr_et_s == 11.0f) && t29)
		{
			// if(c == 46)
			if (c == 46.0f)
			{
				// VR_Test_Print(sprintf("%s: the hand on the handle from its place on the sword held: %.2f cm, %.2f degrees\n", vr_test_tag, cvar_hget(cvarh_vr_embed_probe_hoff),
				t28 = qbi::cvar_hget(G->cvarh_vr_embed_probe_hoff);
				F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed_probe_hturn);
				qc::VR_Test_Print(QI(QBUILTINF(qb::sprintf, QSTR(59354, "%s: the hand on the handle from its place on the sword held:..."), G->vr_test_tag, t28, F(OFS_RETURN))));
				// VR_Test_Check(cvar_hget(cvarh_vr_embed_probe_hoff) >= 0 && cvar_hget(cvarh_vr_embed_probe_hoff) < 0.2 && cvar_hget(cvarh_vr_embed_probe_hturn) < 1,
				t28 = qbi::cvar_hget(G->cvarh_vr_embed_probe_hoff) >= 0.0f;
				if (QI(t28))
				{
					t29 = qbi::cvar_hget(G->cvarh_vr_embed_probe_hoff) < 0.200000003f;
				}
				t28 = (t28 && t29) && qbi::cvar_hget(G->cvarh_vr_embed_probe_hturn) < 1.0f;
				// sprintf("in a body: the hand on the handle is drawn as it held the sword (%.2f cm, %.2f degrees off; under 0.2, 1)", cvar_hget(cvarh_vr_embed_probe_hoff), cvar_
				t29 = qbi::cvar_hget(G->cvarh_vr_embed_probe_hoff);
				F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed_probe_hturn);
				QBUILTIN(qb::sprintf, QSTR(59355, "in a body: the hand on the handle is drawn as it held the sw..."), t29, F(OFS_RETURN));
				qc::VR_Test_Check(t28, QI(F(OFS_RETURN)));
			}
			// vr_eh_start = VRGetHandPos(h);
			G->vr_eh_start = (E(G->self)->handpos * float(h != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(h == G->cVR_OffHand));
			// vr_eg_handle0 = vr_et_w.origin;
			G->vr_eg_handle0 = E(G->vr_et_w)->origin;
			// vr_et_at = vr_et_w.vr_stick_at;
			G->vr_et_at = E(G->vr_et_w)->vr_stick_at;
			// vr_eg_gap = 0;
			G->vr_eg_gap = 0.0f;
			// vr_eg_ratio = 0;
			G->vr_eg_ratio = 0.0f;
			// vr_eg_n = 0;
			G->vr_eg_n = 0.0f;
			// vr_em_turned = 0;
			G->vr_em_turned = 0.0f;
			// vr_eg_grip = vlen(vr_et_w.origin - vr_eh_start);
			G->vr_eg_grip = qbi::vlen(E(G->vr_et_w)->origin - G->vr_eh_start);
			// VR_Test_Print(sprintf("%s: case %g: held, still: the handle %.1f units from the real hand\n", vr_test_tag, c, vr_eg_grip));
			qc::VR_Test_Print(QI(QBUILTINF(qb::sprintf, QSTR(59356, "%s: case %g: held, still: the handle %.1f units from the rea..."), G->vr_test_tag, c, G->vr_eg_grip)));
			// VR_Test_Check(vr_eg_grip <= 1.5, sprintf("case %g: held still, the handle is in the real hand (%.1f units off, 1.5 allowed)", c, vr_eg_grip));
			t29 = G->vr_eg_grip <= 1.5f;
			QBUILTIN(qb::sprintf, QSTR(59357, "case %g: held still, the handle is in the real hand (%.1f un..."), c, G->vr_eg_grip);
			qc::VR_Test_Check(t29, QI(F(OFS_RETURN)));
			// VR_EH_HandTo(vr_eh_start + '0 0 20', 0.5);
			qc::VR_EH_HandTo(G->vr_eh_start + glm::vec3(0.0f, 0.0f, 20.0f), 0.5f);
			// VR_ET_To(12);
			qc::VR_ET_To(12.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 12 || vr_et_s == 13)
		if ((G->vr_et_s == 12.0f) || (G->vr_et_s == 13.0f))
		{
			// if(c == 47 && vr_et_s == 12 && vr_em_turned < 10)
			t29 = (c == 47.0f) && (G->vr_et_s == 12.0f);
			if (t29 && (G->vr_em_turned < 10.0f))
			{
				// vr_em_turned = vr_em_turned + 1;
				G->vr_em_turned = G->vr_em_turned + 1.0f;
				// localcmd("vr_mock_hand_turn main -1 0 0\n");
				QBUILTIN(qb::localcmd, QSTR(59326, "vr_mock_hand_turn main -1 0 0\n"));
			}
			// vector handG = VRGetHandPos(h);
			handG = (E(G->self)->handpos * float(h != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(h == G->cVR_OffHand));
			// float handUp = handG_z - vr_eh_start_z;
			handUp = handG.z - G->vr_eh_start.z;
			// float handleUp = vr_et_w.origin_z - vr_eg_handle0_z;
			handleUp = E(G->vr_et_w)->origin.z - G->vr_eg_handle0.z;
			// float woundUp = vr_et_w.vr_stick_at_z - vr_et_at_z;
			woundUp = E(G->vr_et_w)->vr_stick_at.z - G->vr_et_at.z;
			// vector gapV = vr_et_w.origin - handG;
			gapV = E(G->vr_et_w)->origin - handG;
			// float gapAlong = gapV * vr_et_w.vr_stick_dir;
			gapAlong = qdot(gapV, E(G->vr_et_w)->vr_stick_dir);
			// float gapG = vlen(gapV - vr_et_w.vr_stick_dir * gapAlong);
			gapG = qbi::vlen(gapV - (E(G->vr_et_w)->vr_stick_dir * gapAlong));
			// vr_eg_gap = max(vr_eg_gap, gapG);
			G->vr_eg_gap = qbi::max_(G->vr_eg_gap, gapG);
			// if(handUp > 2)
			if (handUp > 2.0f)
			{
				// vr_eg_ratio = max(vr_eg_ratio, handleUp / handUp);
				G->vr_eg_ratio = qbi::max_(G->vr_eg_ratio, handleUp / handUp);
			}
			// vr_eg_n = vr_eg_n + 1;
			G->vr_eg_n = G->vr_eg_n + 1.0f;
			// if(vr_eg_n - floor(vr_eg_n / 6) * 6 == 0)
			t30 = qbi::floor(G->vr_eg_n / 6.0f) * 6.0f;
			if ((G->vr_eg_n - t30) == 0.0f)
			{
				// VR_Test_Print(strcat(sprintf("%s: case %g trace %.2f s: hand up %.1f, handle up %.1f, wound up %.1f, ", vr_test_tag, c, vr_eg_n / 72, handUp, handleUp, woundUp)
				QBUILTIN(qb::sprintf, QSTR(59358, "%s: case %g trace %.2f s: hand up %.1f, handle up %.1f, woun..."), G->vr_test_tag, c, G->vr_eg_n / 72.0f, handUp, handleUp, woundUp);
				// sprintf("handle from hand %.1f units across the blade, %.1f along it (slid %.1f, strain %.2f)\n", gapG, gapAlong, vr_et_w.vr_stick_slide - vr_et_w.vr_hold_slide
				F(OFS_PARM4) = E(G->vr_et_w)->vr_hold_strain;
				I(OFS_PARM0) = QSTR(59359, "handle from hand %.1f units across the blade, %.1f along it ...");
				F(OFS_PARM1) = gapG;
				F(OFS_PARM2) = gapAlong;
				F(OFS_PARM3) = E(G->vr_et_w)->vr_stick_slide - E(G->vr_et_w)->vr_hold_slide0;
				t30 = F(OFS_RETURN);
				QCPP_BUILTIN(291394, 5, 65); // sprintf
				qc::VR_Test_Print(QI(QBUILTINF(qb::strcat, t30, F(OFS_RETURN))));
			}
			// if(vr_et_s == 12 && t >= 0.5)
			t31 = t >= 0.5f;
			if ((G->vr_et_s == 12.0f) && t31)
			{
				// VR_ET_To(13);
				qc::VR_ET_To(13.0f);
				// return;
				return;
			}
			// else if(vr_et_s == 13 && (t >= 0.6 || VR_EH_Blade() == world))
			t30 = G->vr_et_s == 13.0f;
			if (QI(t30))
			{
				t31 = t >= 0.600000024f;
				if (!QI(t31))
				{
					I(OFS_RETURN) = qc::VR_EH_Blade();
					t36 = I(OFS_RETURN) == G->world.ofs ();
				}
				t31 = t31 || t36;
			}
			if (t30 && t31)
			{
				// string whatG = c == 46 ? "lifted 20 units, level" : "lifted 20 units, the wrist turning up 10 degrees";
				if (c == 46.0f)
				{
					ternary_77632 = QSTR(59360, "lifted 20 units, level");
				}
				else
				{
					ternary_77632 = QSTR(59361, "lifted 20 units, the wrist turning up 10 degrees");
				}
				whatG = ternary_77632;
				// VR_Test_Print(strcat(sprintf("%s: case %g %s: the handle %.1f units from the real hand at most across the blade, %.1f settled (%.1f along it); ", vr_test_tag, c
				QBUILTIN(qb::sprintf, QSTR(59362, "%s: case %g %s: the handle %.1f units from the real hand at ..."), G->vr_test_tag, c, whatG, G->vr_eg_gap, gapG, gapAlong);
				// sprintf("it rose %.0f%% of the hand's rise at most; the wound came %.0f%%\n", vr_eg_ratio * 100, woundUp / max(0.01, handUp) * 100)));
				t30 = G->vr_eg_ratio * 100.0f;
				t31 = F(OFS_RETURN);
				t36 = woundUp / qbi::max_(0.00999999978f, handUp);
				QBUILTIN(qb::sprintf, QSTR(59363, "it rose %.0f%% of the hand's rise at most; the wound came %...."), t30, t36 * 100.0f);
				qc::VR_Test_Print(QI(QBUILTINF(qb::strcat, t31, F(OFS_RETURN))));
				// VR_Test_Check(VR_EH_Blade() != world, sprintf("case %g: %s: still held", c, whatG));
				I(OFS_RETURN) = qc::VR_EH_Blade();
				t30 = I(OFS_RETURN) != G->world.ofs ();
				QBUILTIN(qb::sprintf, QSTR(59339, "case %g: %s: still held"), c, whatG);
				qc::VR_Test_Check(t30, QI(F(OFS_RETURN)));
				// VR_Test_Check(vr_eg_gap <= 5, sprintf("case %g: %s: the handle stays on the real hand (%.1f units off across the blade at most, 5 allowed)", c, whatG, vr_eg_gap
				t30 = G->vr_eg_gap <= 5.0f;
				QBUILTIN(qb::sprintf, QSTR(59364, "case %g: %s: the handle stays on the real hand (%.1f units o..."), c, whatG, G->vr_eg_gap);
				qc::VR_Test_Check(t30, QI(F(OFS_RETURN)));
				// VR_Test_Check(gapG <= 2, sprintf("case %g: %s: settled, the handle is on the hand (%.1f units off across the blade, 2 allowed)", c, whatG, gapG));
				t30 = gapG <= 2.0f;
				QBUILTIN(qb::sprintf, QSTR(59365, "case %g: %s: settled, the handle is on the hand (%.1f units ..."), c, whatG, gapG);
				qc::VR_Test_Check(t30, QI(F(OFS_RETURN)));
				// VR_Test_Check(vr_eg_ratio <= 1.25, sprintf("case %g: %s: the handle rises with the hand, no more (%.0f%% of its rise at most, 125%% allowed)", c, whatG, vr_eg_r
				t30 = G->vr_eg_ratio <= 1.25f;
				QBUILTIN(qb::sprintf, QSTR(59366, "case %g: %s: the handle rises with the hand, no more (%.0f%%..."), c, whatG, G->vr_eg_ratio * 100.0f);
				qc::VR_Test_Check(t30, QI(F(OFS_RETURN)));
				// VR_Test_Check(woundUp >= 0.6 * handUp, sprintf("case %g: %s: the body comes (the wound %.1f of the hand's %.1f units, at least 60%%)", c, whatG, woundUp, handUp
				t30 = woundUp >= (0.600000024f * handUp);
				QBUILTIN(qb::sprintf, QSTR(59367, "case %g: %s: the body comes (the wound %.1f of the hand's %...."), c, whatG, woundUp, handUp);
				qc::VR_Test_Check(t30, QI(F(OFS_RETURN)));
				// VR_EM_NextCase();
				qc::VR_EM_NextCase();
			}
			// return;
		}
s291495:
		return;
	}
	// if(vr_eg_on)
	if (G->vr_eg_on != 0.0f)
	{
		// cvar_set("vr_embed_probe", "");
		QBUILTIN(qb::cvar_set, QSTR(59351, "vr_embed_probe"), QSTR(53425, ""));
	}
	// vr_eg_on = FALSE;
	G->vr_eg_on = G->cVR_OffHand;
	// vr_et_up = 0;
	G->vr_et_up = 0.0f;
	// vr_eh_ahead = 0;
	G->vr_eh_ahead = 0.0f;
	// localcmd("tune_reset vr_embed_stagger_axe_speed\ntune_reset vr_embed_stagger_push\ntune_reset vr_embed_stagger_sword\ntune_reset vr_embed_stagger_axe\ntune_rese
	QBUILTIN(qb::localcmd, QSTR(59368, "tune_reset vr_embed_stagger_axe_speed\ntune_reset vr_embed_st..."));
	// localcmd("vr_mock_hand_to_absolute 0\n");
	QBUILTIN(qb::localcmd, QSTR(59219, "vr_mock_hand_to_absolute 0\n"));
	// cvar_set("vr_embed_hold_strength", ftos(vr_ef_strength));
	QBUILTIN(qb::ftos, G->vr_ef_strength);
	QBUILTIN(qb::cvar_set, QSTR(52021, "vr_embed_hold_strength"), F(OFS_RETURN));
	// cvar_set("vr_hit_stagger", "1");
	QBUILTIN(qb::cvar_set, QSTR(52436, "vr_hit_stagger"), QSTR(54853, "1"));
	// cvar_set("vr_kdtrig", "1");
	QBUILTIN(qb::cvar_set, QSTR(52469, "vr_kdtrig"), QSTR(54853, "1"));
	// vr_et_on = 0;
	G->vr_et_on = 0.0f;
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// };
}

// vr_embed_test.qc:2928
void VR_EM_Scene ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EM_Scene, 2);
	float t1 = F(84532); // (read before written on a path: the VM's slot)
	float t, t0;
	int w;
	glm::vec3 v4;
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// entity w = VR_EH_Blade();
	w = qc::VR_EH_Blade();
	// if(vr_et_s < 10)
	if (G->vr_et_s < 10.0f)
	{
		// if(VR_EM_Blow(WID_SWORD, 9, t))
		t0 = qc::VR_EM_Blow(13.0f, 9.0f, t) != 0.0f;
		if (!QI(t0)) goto s291603;
		// vr_et_w = w;
		G->vr_et_w = Ent (w);
		// localcmd("vr_mock_hand head 0.8 1.45 -0.3 -22 40 0\n");
		QBUILTIN(qb::localcmd, QSTR(59369, "vr_mock_hand head 0.8 1.45 -0.3 -22 40 0\n"));
		// VR_ET_To(10);
		qc::VR_ET_To(10.0f);
		// };
		return;
	}
	// else if(vr_et_s == 10 && (w == world || w.vr_stick_goal == 0))
	t0 = G->vr_et_s == 10.0f;
	if (QI(t0))
	{
		t1 = w == G->world.ofs () || E(w)->vr_stick_goal == 0.0f;
	}
	if (t0 && t1)
	{
		// bprint(sprintf("embedshot: before: the body at %v, held %g\n", VR_ET_Chest(vr_et_m), w != world));
		QSETV(OFS_RETURN, qc::VR_ET_Chest(G->vr_et_m.ofs ()));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(59370, "embedshot: before: the body at %v, held %g\n"), QV(OFS_RETURN), float(w != G->world.ofs ())));
		// vr_et_at = VR_ET_Chest(vr_et_m);
		G->vr_et_at = qc::VR_ET_Chest(G->vr_et_m.ofs ());
		// localcmd("screenshot\n");
		QBUILTIN(qb::localcmd, QSTR(58264, "screenshot\n"));
		// VR_EH_HandTo(VRGetHandPos(cVR_MainHand) - w.vr_stick_dir * 18, 0.2);
		v4 = (E(G->self)->handpos * 1.0f) + (E(G->self)->offhandpos * 0.0f);
		qc::VR_EH_HandTo(v4 - (E(w)->vr_stick_dir * 18.0f), 0.200000003f);
		// VR_ET_To(11);
		qc::VR_ET_To(11.0f);
		// };
		return;
	}
	// else if(vr_et_s == 11 && t > 0.24)
	if ((G->vr_et_s == 11.0f) && (t > 0.239999995f))
	{
		// bprint(sprintf("embedshot: moved: %.1f units, held %g, staggering %g\n", vlen(VR_ET_Chest(vr_et_m) - vr_et_at), w != world, vr_et_m.vr_kd_stagger));
		QSETV(OFS_RETURN, qc::VR_ET_Chest(G->vr_et_m.ofs ()));
		F(OFS_RETURN) = qbi::vlen(QV(OFS_RETURN) - G->vr_et_at);
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(59372, "embedshot: moved: %.1f units, held %g, staggering %g\n"), F(OFS_RETURN), float(w != G->world.ofs ()), E(G->vr_et_m)->vr_kd_stagger));
		// localcmd("screenshot\n");
		QBUILTIN(qb::localcmd, QSTR(58264, "screenshot\n"));
		// VR_ET_To(12);
		qc::VR_ET_To(12.0f);
		// };
		return;
	}
	// else if(vr_et_s == 12 && t > 0.2)
	if ((G->vr_et_s == 12.0f) && (t > 0.200000003f))
	{
		// vr_et_on = 0;
		G->vr_et_on = 0.0f;
		// bprint("embedshot: done\n");
		QBUILTIN(qb::bprint, QSTR(59373, "embedshot: done\n"));
	}
	// };
s291603:
}

// vr_embed_test.qc:2973
int VR_ETS_Gib (int, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ETS_Gib, 1);
	int g_;
	// entity g = spawn();
	g_ = QBUILTINI(qb::spawn);
	// setmodel(g, "progs/gib1.mdl");
	QBUILTIN(qb::setmodel, g_, QSTR(53702, "progs/gib1.mdl"));
	// setsize(g, '0 0 0', '0 0 0');
	QBUILTIN(qb::setsize, g_, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// setorigin(g, xAt);
	QBUILTIN(qb::setorigin, g_, xAt);
	// g.movetype = MOVETYPE_NONE;
	Ent (g_).set (&qfields::movetype, 0.0f);
	// g.solid = SOLID_NOT;
	Ent (g_).set (&qfields::solid, 0.0f);
	// g.think = SUB_Remove;
	Ent (g_).set (&qfields::think, G->SUB_Remove);
	// g.ltime = time;
	Ent (g_).set (&qfields::ltime, G->time);
	// g.nextthink = time + 10;
	Ent (g_).set (&qfields::nextthink, G->time + 10.0f);
	// VR_MakeGibGrabbable(g);
	qc::VR_MakeGibGrabbable(g_);
	// VR_Gib_MakeDestroyable(g, 1);
	qc::VR_Gib_MakeDestroyable(g_, 1.0f);
	// setorigin(g, xAt - (g.mins + g.maxs) * 0.5); // (its middle there)
	QBUILTIN(qb::setorigin, g_, xAt - ((E(g_)->mins + E(g_)->maxs) * 0.5f));
	// return g;
	return g_;
}

// vr_embed_test.qc:2991
glm::vec3 VR_ETS_OnLine (float xBack)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ETS_OnLine, 2);
	int b;
	glm::vec3 v0;
	// entity b = VR_Blow(cVR_MainHand);
	b = qc::VR_Blow(G->TRUE_);
	// return b.mh_far - normalize(b.mh_far - b.mh_grip) * (xBack + 4);
	v0 = E(b)->mh_far;
	QSETV(OFS_RETURN, qbi::normalize(E(b)->mh_far - E(b)->mh_grip));
	return v0 - (QV(OFS_RETURN) * (xBack + 4.0f));
}

// vr_embed_test.qc:3001
void VR_ETB_Step ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ETB_Step, 5);
	float t1 = F(77513); // (read before written on a path: the VM's slot)
	float t10 = F(84559); // (read before written on a path: the VM's slot)
	float t, cmF, t0, t4;
	int p, g_;
	glm::vec3 at, unturned, eyes, v0;
	// entity p = self;
	p = G->self.ofs ();
	// entity g = vr_ets_r;
	g_ = G->vr_ets_r.ofs ();
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// if(vr_et_s == 0)
	if (G->vr_et_s == 0.0f)
	{
		// cvar_set("vr_embed", "1");
		QBUILTIN(qb::cvar_set, QSTR(51991, "vr_embed"), QSTR(54853, "1"));
		// localcmd("+grabmain\n");
		QBUILTIN(qb::localcmd, QSTR(59145, "+grabmain\n"));
		// VR_ET_To(10);
		qc::VR_ET_To(10.0f);
		// };
		return;
	}
	// else if(vr_et_s == 10 && VR_HandGrabUtil_IsHandGrabbing(p, cVR_MainHand))
	t0 = G->vr_et_s == 10.0f;
	if (QI(t0))
	{
		t1 = E(p)->vrbits0;
		t4 = !(!(float)((int)t1 & (int)G->FL_CLIENT_));
		t10 = t4 + ((!(!(float)((int)E(p)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * 0.0f);
	}
	if (t0 && t10)
	{
		// VR_EH_Give(WID_SWORD, 0);
		qc::VR_EH_Give(13.0f, 0.0f);
		// VR_Blow(cVR_MainHand).mh_far = '0 0 0';
		I(OFS_RETURN) = qc::VR_Blow(G->TRUE_);
		Ent (I(OFS_RETURN)).set (&qfields::mh_far, glm::vec3(0.0f, 0.0f, 0.0f));
		// VR_ET_To(1);
		qc::VR_ET_To(1.0f);
		// };
		return;
	}
	// else if(vr_et_s == 1 && VR_Blow(cVR_MainHand).mh_far != '0 0 0')
	t0 = G->vr_et_s == 1.0f;
	if (QI(t0))
	{
		v0 = E(qc::VR_Blow(G->TRUE_))->mh_far;
		t1 = qvne(v0, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	if (t0 && t1)
	{
		// makevectors(p.v_angle);
		QBUILTIN(qb::makevectors, E(p)->v_angle);
		// vr_ets_r = VR_ETS_Gib(p, VR_ETS_OnLine(0));
		QSETV(OFS_RETURN, qc::VR_ETS_OnLine(0.0f));
		G->vr_ets_r = Ent (qc::VR_ETS_Gib(p, QV(OFS_RETURN)));
		// vr_ets_r.vr_prop_mass = 12.4; // (a soldier's leg)
		Ent (G->vr_ets_r).set (&qfields::vr_prop_mass, 12.3999996f);
		// VR_ET_To(2);
		qc::VR_ET_To(2.0f);
		// };
		return;
	}
	// else if(vr_et_s == 2 && g.takedamage)
	if ((G->vr_et_s == 2.0f) && E(g_)->takedamage)
	{
		// VR_ETS_PutOn(g, 0);
		qc::VR_ETS_PutOn(g_, 0.0f);
		// VR_ETS_Blow(p, g, VR_MKIND_STAB, 6);
		qc::VR_ETS_Blow(p, g_, G->TRUE_, 6.0f);
		// VR_Test_Check(g.vr_gib && g.vr_skewer_p == p, "the limb on the blade");
		t0 = E(g_)->vr_gib;
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = E(g_)->vr_skewer_p.ofs () == p;
		}
		qc::VR_Test_Check(float(t0 && t1), QSTR(59375, "the limb on the blade"));
		// VR_ET_To(3);
		qc::VR_ET_To(3.0f);
		// };
		return;
	}
	// else if(vr_et_s == 3 && t > 0.3) // (riding the blade a while: the hand's moves carry it)
	t1 = t > 0.300000012f;
	if ((G->vr_et_s == 3.0f) && t1)
	{
		// makevectors(p.v_angle);
		QBUILTIN(qb::makevectors, E(p)->v_angle);
		// vector at = VR_Gib_Middle(g);
		at = qc::VR_Gib_Middle(g_);
		// vector unturned = (g.absmin + g.absmax) * 0.5;
		unturned = (E(g_)->absmin + E(g_)->absmax) * 0.5f;
		// makevectors(p.v_angle);
		QBUILTIN(qb::makevectors, E(p)->v_angle);
		// vr_gib_burst_at = '0 0 0';
		G->vr_gib_burst_at = glm::vec3(0.0f, 0.0f, 0.0f);
		// VR_Gib_Blow(cVR_OffHand, g, 12, at, v_right);
		qc::VR_Gib_Blow(G->cVR_OffHand, g_, 12.0f, at, G->v_right);
		// float cmF = 0.01 * VRMetersToUnits();
		cmF = 0.00999999978f * qc::VRMetersToUnits();
		// vector eyes = p.origin + p.view_ofs;
		eyes = E(p)->origin + E(p)->view_ofs;
		// unturned, vlen(vr_gib_burst_at - eyes) / cmF));
		t0 = qbi::vlen(G->vr_gib_burst_at - eyes) / cmF;
		qc::VR_Test_Print(QI(QBUILTINF(qb::sprintf, QSTR(59376, "%s: burst at %v, the limb's middle as drawn %v (its box's un..."), G->vr_test_tag, G->vr_gib_burst_at, at, unturned, t0)));
		// VR_Test_Check(vr_gib_burst_at != '0 0 0' && !g.vr_gib, "the other hand's blow bursts it");
		t0 = qvne(G->vr_gib_burst_at, glm::vec3(0.0f, 0.0f, 0.0f));
		if (QI(t0))
		{
			t1 = !E(g_)->vr_gib;
		}
		qc::VR_Test_Check(float(t0 && t1), QSTR(59377, "the other hand's blow bursts it"));
		// VR_Test_Check(vlen(vr_gib_burst_at - at) < 3, sprintf("its blood bursts at the limb as drawn on the blade (%.1f units off; its unturned box's middle %.1f)",
		t0 = qbi::vlen(G->vr_gib_burst_at - at) < 3.0f;
		// vlen(vr_gib_burst_at - at), vlen(unturned - at)));
		t1 = qbi::vlen(G->vr_gib_burst_at - at);
		F(OFS_RETURN) = qbi::vlen(unturned - at);
		QBUILTIN(qb::sprintf, QSTR(59378, "its blood bursts at the limb as drawn on the blade (%.1f uni..."), t1, F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check(vlen(vr_gib_burst_at - eyes) / cmF > max(0, cvar_hget(cvarh_vr_particle_near_cull)) + 5,
		t0 = qbi::vlen(G->vr_gib_burst_at - eyes) / cmF;
		t1 = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_particle_near_cull)) + 5.0f;
		t0 = t0 > t1;
		// sprintf("further than the particles hidden near the eyes (%.0f cm, Particles Hidden Nearer %.0f)", vlen(vr_gib_burst_at - eyes) / cmF, cvar_hget(cvarh_vr_partic
		t1 = qbi::vlen(G->vr_gib_burst_at - eyes) / cmF;
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_particle_near_cull);
		QBUILTIN(qb::sprintf, QSTR(59379, "further than the particles hidden near the eyes (%.0f cm, Pa..."), t1, F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_ET_To(4);
		qc::VR_ET_To(4.0f);
		// };
		return;
	}
	// else if(vr_et_s == 4 && t > 0.2) // (the effects' messages out and drawn)
	if ((G->vr_et_s == 4.0f) && (t > 0.200000003f))
	{
		// localcmd("-grabmain\n");
		QBUILTIN(qb::localcmd, QSTR(59186, "-grabmain\n"));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
		// vr_et_on = 0;
		G->vr_et_on = 0.0f;
	}
	// };
}

// vr_embed_test.qc:3059
int VR_ETS_Head (int p, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ETS_Head, 3);
	int g_;
	glm::vec3 v0;
	// entity g = VR_ETS_Gib(p, xAt);
	g_ = qc::VR_ETS_Gib(p, xAt);
	// setmodel(g, "progs/h_player.mdl");
	QBUILTIN(qb::setmodel, g_, QSTR(53722, "progs/h_player.mdl"));
	// setsize(g, modelbounds(g, 0), modelbounds(g, 1));
	QBUILTIN(qb::modelbounds, g_, 0.0f);
	v0 = QV(OFS_RETURN);
	QBUILTIN(qb::modelbounds, g_, 1.0f);
	QBUILTIN(qb::setsize, g_, v0, QV(OFS_RETURN));
	// setorigin(g, xAt - (g.mins + g.maxs) * 0.5);
	QBUILTIN(qb::setorigin, g_, xAt - ((E(g_)->mins + E(g_)->maxs) * 0.5f));
	// g.gorging = TRUE;
	Ent (g_).set (&qfields::gorging, G->TRUE_);
	// VR_Gib_MakeDestroyable(g, 1.5);
	qc::VR_Gib_MakeDestroyable(g_, 1.5f);
	// return g;
	return g_;
}

// vr_embed_test.qc:3071
int VR_ETS_Gripped ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ETS_Gripped, 3);
	float t1 = F(84532); // (read before written on a path: the VM's slot)
	float i, t0;
	int got;
	// entity got = world;
	got = G->world.ofs ();
	// vr_ets_n = 0;
	G->vr_ets_n = 0.0f;
	// for(float i = 0; i < 3; ++i)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < 3.0f)) break;
		// if(vr_ets_g[i].vr_skewer_p != world && vr_ets_g[i].vr_skewer_grip == cVR_OffHand + 1)
		t0 = E((qc::ArrayGet_vr_ets_g(i), I(OFS_RETURN)))->vr_skewer_p.bits ();
		t0 = QI(t0) != G->world.ofs ();
		if (QI(t0))
		{
			t1 = E((qc::ArrayGet_vr_ets_g(i), I(OFS_RETURN)))->vr_skewer_grip;
			t1 = t1 == 1.0f;
		}
		if (t0 && t1)
		{
			// got = vr_ets_g[i];
			got = (qc::ArrayGet_vr_ets_g(i), I(OFS_RETURN));
			// vr_ets_n = vr_ets_n + 1;
			G->vr_ets_n = G->vr_ets_n + 1.0f;
		}
		// }
		i = i + 1.0f;
	}
	// return got;
	return got;
}

// vr_embed_test.qc:3087
glm::vec3 VR_ETS_Side (glm::vec3 xWay)
{
	const FnFrame frame (fnum::VR_ETS_Side, 5);
	glm::vec3 side;
	// vector side = '0 0 0';
	side = glm::vec3(0.0f, 0.0f, 0.0f);
	// side_x = xWay_y;
	side.x = xWay.y;
	// side_y = -xWay_x;
	side.y = 0.0f - xWay.x;
	// return normalize(side);
	return qbi::normalize(side);
}

// vr_embed_test.qc:3096
glm::vec3 VR_ETS_OffHandOn (int g_, float xBack, float xOff)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ETS_OffHandOn, 2);
	glm::vec3 side, at;
	// VR_Skewer_Line(g);
	qc::VR_Skewer_Line(g_);
	// vector side = VR_ETS_Side(vr_skewer_way);
	side = qc::VR_ETS_Side(G->vr_skewer_way);
	// vector at = vr_skewer_tip - vr_skewer_way * xBack + side * xOff;
	at = (G->vr_skewer_tip - (G->vr_skewer_way * xBack)) + (side * xOff);
	// localcmd(sprintf("vr_mock_hand_glide 0\nvr_mock_hand_to off %v\n", at));
	QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(59381, "vr_mock_hand_glide 0\nvr_mock_hand_to off %v\n"), at));
	// return at;
	return at;
}

// vr_embed_test.qc:3110
float VR_ETS_OffHandStep (int g_, float xBack, float xOff)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ETS_OffHandStep, 4);
	// vr_ets_hb = vr_ets_hb + max(-0.5, min(0.5, xBack - vr_ets_hb));
	F(OFS_RETURN) = qbi::min_(0.5f, xBack - G->vr_ets_hb);
	G->vr_ets_hb = G->vr_ets_hb + qbi::max_(-0.5f, F(OFS_RETURN));
	// vr_ets_ho = vr_ets_ho + max(-0.1, min(0.1, xOff - vr_ets_ho));
	F(OFS_RETURN) = qbi::min_(0.100000001f, xOff - G->vr_ets_ho);
	G->vr_ets_ho = G->vr_ets_ho + qbi::max_(-0.100000001f, F(OFS_RETURN));
	// vr_et_at = VR_ETS_OffHandOn(g, vr_ets_hb, vr_ets_ho);
	G->vr_et_at = qc::VR_ETS_OffHandOn(g_, G->vr_ets_hb, G->vr_ets_ho);
	// return vr_ets_hb == xBack && vr_ets_ho == xOff;
	return (G->vr_ets_hb == xBack) && (G->vr_ets_ho == xOff);
}

// vr_embed_test.qc:3119
void VR_ETS_PutOn (int g_, float xBack)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ETS_PutOn, 2);
	// setorigin(g, VR_ETS_OnLine(xBack) - (g.mins + g.maxs) * 0.5);
	QSETV(OFS_RETURN, qc::VR_ETS_OnLine(xBack));
	QBUILTIN(qb::setorigin, g_, QV(OFS_RETURN) - ((E(g_)->mins + E(g_)->maxs) * 0.5f));
	// };
}

// vr_embed_test.qc:3125
void VR_ETS_Blow (int, int g_, float xKind, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ETS_Blow, 2);
	int b;
	glm::vec3 axis;
	// entity b = VR_Blow(cVR_MainHand);
	b = qc::VR_Blow(G->TRUE_);
	// vector axis = normalize(b.mh_far - b.mh_grip);
	axis = qbi::normalize(E(b)->mh_far - E(b)->mh_grip);
	// b.mh_c_ent = g;
	Ent (b).set (&qfields::mh_c_ent, Ent (g_));
	// b.mh_c_pos = b.mh_far;
	Ent (b).set (&qfields::mh_c_pos, E(b)->mh_far);
	// b.mh_c_dir = axis;
	Ent (b).set (&qfields::mh_c_dir, axis);
	// b.mh_c_f = 1;
	Ent (b).set (&qfields::mh_c_f, 1.0f);
	// b.mh_speed = xSpeed;
	Ent (b).set (&qfields::mh_speed, xSpeed);
	// b.mh_kind = xKind;
	Ent (b).set (&qfields::mh_kind, xKind);
	// VR_Melee_Deal(cVR_MainHand);
	qc::VR_Melee_Deal(G->TRUE_);
	// };
}

// vr_embed_test.qc:3139
float VR_ETS_Off (int p, int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ETS_Off, 3);
	float back, t0, t1;
	glm::vec3 line, v0, v1;
	// VR_Melee_Line(p, cVR_MainHand, VR_Melee_Thing(p, cVR_MainHand));
	F(OFS_RETURN) = qc::VR_Melee_Thing(p, G->TRUE_);
	qc::VR_Melee_Line(p, G->TRUE_, F(OFS_RETURN));
	// vector line = vr_mline_far - vr_mline_grip;
	line = G->vr_mline_far - G->vr_mline_grip;
	// float back = min(cvar_hget(cvarh_vr_embed_skewer_depth) + g.vr_skewer_slot * cvar_hget(cvarh_vr_embed_skewer_gap), vlen(line) * 0.85);
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed_skewer_depth);
	t0 = E(g_)->vr_skewer_slot;
	t1 = F(OFS_RETURN);
	t0 = t0 * qbi::cvar_hget(G->cvarh_vr_embed_skewer_gap);
	t0 = t1 + t0;
	t1 = qbi::vlen(line) * 0.850000024f;
	back = qbi::min_(t0, t1);
	// return vlen(g.origin + (g.mins + g.maxs) * 0.5 - (vr_mline_far - normalize(line) * back));
	v0 = E(g_)->origin + ((E(g_)->mins + E(g_)->maxs) * 0.5f);
	v1 = qbi::normalize(line) * back;
	return qbi::vlen(v0 - (G->vr_mline_far - v1));
}

// vr_embed_test.qc:3148
int VR_ETS_LetGo (int p, glm::vec3 xRot, glm::vec3 xVel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ETS_LetGo, 13);
	const Ent self = game::self ();
	float flags, t0, t2, t4, t5;
	int w;
	// float flags = VRGetEntWeaponFlags(p, cVR_MainHand);
	t0 = E(p)->weaponflags;
	flags = t0 + (E(p)->weaponflags2 * 0.0f);
	// entity w = CreateThrownWeapon(p, VRGetEntWeapon(p, cVR_MainHand), flags, VRGetEntWeaponInst(p, cVR_MainHand), VRGetHandPos(cVR_MainHand), xRot, xVel, '0 0 0', F
	t2 = E(p)->weapon;
	t4 = t2 + (E(p)->weapon2 * 0.0f);
	t5 = QF(qc::VRGetEntWeaponInst(p, G->TRUE_));
	F(54559) = G->cVR_OffHand;
	F(54562) = G->cVR_OffHand;
	F(54605) = 0.0f;
	w = QCALLI(qc::CreateThrownWeapon, p, t4, flags, t5, (self->handpos * 1.0f) + (self->offhandpos * 0.0f), xRot, xVel, glm::vec3(0.0f, 0.0f, 0.0f));
	// VRSetHandEmpty(p, cVR_MainHand);
	qc::VRSetHandEmpty(p, G->TRUE_);
	// return w;
	return w;
}

// vr_embed_test.qc:3157
void VR_ETS_Contact (int, glm::vec3 xAt, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ETS_Contact, 2);
	int b;
	// entity b = VR_Blow(cVR_MainHand);
	b = qc::VR_Blow(G->TRUE_);
	// b.mh_c_ent = world;
	Ent (b).set (&qfields::mh_c_ent, G->world);
	// b.mh_c_pos = xAt;
	Ent (b).set (&qfields::mh_c_pos, xAt);
	// b.mh_c_dir = '0 0 -1';
	Ent (b).set (&qfields::mh_c_dir, glm::vec3(0.0f, 0.0f, -1.0f));
	// b.mh_c_f = 0.5;
	Ent (b).set (&qfields::mh_c_f, 0.5f);
	// b.mh_speed = xSpeed;
	Ent (b).set (&qfields::mh_speed, xSpeed);
	// b.mh_kind = VR_MKIND_SLASH;
	Ent (b).set (&qfields::mh_kind, 0.0f);
	// VR_Skewer_SwingHit(cVR_MainHand, b);
	qc::VR_Skewer_SwingHit(G->TRUE_, b);
	// };
}

// vr_embed_test.qc:3170
void VR_ETS_ToEmbedOff (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ETS_ToEmbedOff, 3);
	// cvar_set("vr_embed", "0");
	QBUILTIN(qb::cvar_set, QSTR(51991, "vr_embed"), QSTR(53525, "0"));
	// VR_EH_Give(WID_SWORD, 0);
	qc::VR_EH_Give(13.0f, 0.0f);
	// vr_ets_g[3] = VR_ETS_Gib(p, VR_ETS_OnLine(0));
	QSETV(OFS_RETURN, qc::VR_ETS_OnLine(0.0f));
	G->vr_ets_g[3] = qc::VR_ETS_Gib(p, QV(OFS_RETURN));
	// VR_ET_To(8);
	qc::VR_ET_To(8.0f);
	// };
}

// vr_embed_test.qc:3178
void VR_ETS_Step ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ETS_Step, 4);
	float t1 = F(77531); // (read before written on a path: the VM's slot)
	float t10 = F(84626); // (read before written on a path: the VM's slot)
	float i, kg, l13, l14, l23, l24, tipOff, t0, t3, t4, t6, t8, t9, t15;
	int p, g_, off0, gr, held, b4;
	glm::vec3 side0, rm, c13, eye80, fwd1, fwd2, v0, v1, v21, v27, v30, v31, v33, v34;
	// entity p = self;
	p = G->self.ofs ();
	// entity g = vr_ets_g[0];
	g_ = G->vr_ets_g[0];
	// if(vr_et_s == 0)
	if (G->vr_et_s == 0.0f)
	{
		// cvar_set("vr_embed", "1");
		QBUILTIN(qb::cvar_set, QSTR(51991, "vr_embed"), QSTR(54853, "1"));
		// cvar_set("vr_embed_skewer_most", "3");
		QBUILTIN(qb::cvar_set, QSTR(52079, "vr_embed_skewer_most"), QSTR(54890, "3"));
		// localcmd("+grabmain\n");
		QBUILTIN(qb::localcmd, QSTR(59145, "+grabmain\n"));
		// VR_ET_To(10);
		qc::VR_ET_To(10.0f);
		// };
		return;
	}
	// else if(vr_et_s == 10 && VR_HandGrabUtil_IsHandGrabbing(p, cVR_MainHand))
	t0 = G->vr_et_s == 10.0f;
	if (QI(t0))
	{
		t1 = E(p)->vrbits0;
		t4 = !(!(float)((int)t1 & (int)G->FL_CLIENT_));
		t10 = t4 + ((!(!(float)((int)E(p)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * 0.0f);
	}
	if (t0 && t10)
	{
		// VR_EH_Give(WID_SWORD, 0);
		qc::VR_EH_Give(13.0f, 0.0f);
		// VR_Blow(cVR_MainHand).mh_far = '0 0 0';
		I(OFS_RETURN) = qc::VR_Blow(G->TRUE_);
		Ent (I(OFS_RETURN)).set (&qfields::mh_far, glm::vec3(0.0f, 0.0f, 0.0f));
		// VR_ET_To(1); // (its line, from the next frame's melee)
		qc::VR_ET_To(1.0f);
		// };
		return;
	}
	// else if(vr_et_s == 1 && VR_Blow(cVR_MainHand).mh_far != '0 0 0')
	t0 = G->vr_et_s == 1.0f;
	if (QI(t0))
	{
		v0 = E(qc::VR_Blow(G->TRUE_))->mh_far;
		t1 = qvne(v0, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	if (t0 && t1)
	{
		// makevectors(p.v_angle);
		QBUILTIN(qb::makevectors, E(p)->v_angle);
		// for(i = 0; i < 4; ++i)
		i = 0.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(i < 4.0f)) break;
			// vr_ets_g[i] = VR_ETS_Gib(p, VR_ETS_OnLine(i * 3));
			QSETV(OFS_RETURN, qc::VR_ETS_OnLine(i * 3.0f));
			I(OFS_RETURN) = qc::VR_ETS_Gib(p, QV(OFS_RETURN));
			qc::ArraySet_vr_ets_g(i, QI(F(OFS_RETURN)));
			// }
			i = i + 1.0f;
		}
		// VR_ET_To(2);
		qc::VR_ET_To(2.0f);
		// };
		return;
	}
	// else if(vr_et_s == 2 && g.takedamage && vr_ets_g[3].takedamage) // (armed)
	t0 = (G->vr_et_s == 2.0f) && E(g_)->takedamage;
	if (t0 && E(G->vr_ets_g[3])->takedamage)
	{
		// VR_Test_Check(p.ishuman && VR_Skewer_HasBlade(p, cVR_MainHand), sprintf("a pointed blade in the hand (ishuman %g, embed %g, wid %g, gorging %g, carry %g)", p.is
		t0 = E(p)->ishuman;
		if (t0 != 0.0f)
		{
			F(OFS_RETURN) = qc::VR_Skewer_HasBlade(p, G->TRUE_);
		}
		t0 = t0 && F(OFS_RETURN);
		t1 = E(p)->weapon;
		t4 = t1 + (E(p)->weapon2 * 0.0f);
		t3 = E(p)->weaponflags;
		t4 = QBUILTINF(qb::weaponvalue, QF(qc::WeaponIdToModel(t4, t3 + (E(p)->weaponflags2 * 0.0f))), QSTR(53473, "embed"));
		t6 = E(p)->weapon;
		t9 = t6 + (E(p)->weapon2 * 0.0f);
		QBUILTIN(qb::sprintf, QSTR(59383, "a pointed blade in the hand (ishuman %g, embed %g, wid %g, g..."), E(p)->ishuman, t4, t9, E(g_)->gorging, float(E(g_)->carry_player != G->world));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// for(i = 0; i < 3; ++i)
		i = 0.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(i < 3.0f)) break;
			// VR_ETS_PutOn(vr_ets_g[i], i * 3);
			qc::ArrayGet_vr_ets_g(i);
			qc::VR_ETS_PutOn(QI(F(OFS_RETURN)), i * 3.0f);
			// VR_ETS_Blow(p, vr_ets_g[i], VR_MKIND_STAB, 6);
			qc::ArrayGet_vr_ets_g(i);
			qc::VR_ETS_Blow(p, QI(F(OFS_RETURN)), G->TRUE_, 6.0f);
			// VR_Test_Check(vr_ets_g[i].vr_gib && vr_ets_g[i].model != string_null && vr_ets_g[i].vr_skewer_p == p, sprintf("stab %g: not destroyed, on the blade", i));
			t0 = E((qc::ArrayGet_vr_ets_g(i), I(OFS_RETURN)))->vr_gib;
			t4 = t0 != 0.0f;
			if (QI(t4))
			{
				t4 = E((qc::ArrayGet_vr_ets_g(i), I(OFS_RETURN)))->model.bits ();
				t4 = QCPP_SNE(QI(t4), G->string_null);
			}
			t0 = t0 && t4;
			if (QI(t0))
			{
				t4 = E((qc::ArrayGet_vr_ets_g(i), I(OFS_RETURN)))->vr_skewer_p.bits ();
				t4 = QI(t4) == p;
			}
			t0 = t0 && t4;
			QBUILTIN(qb::sprintf, QSTR(59384, "stab %g: not destroyed, on the blade"), i);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// }
			i = i + 1.0f;
		}
		// VR_Test_Check(vr_ets_g[1].vr_skewer_slot != g.vr_skewer_slot && vr_ets_g[2].vr_skewer_slot != vr_ets_g[1].vr_skewer_slot, "each its own place along it");
		t4 = E(g_)->vr_skewer_slot;
		t0 = E(G->vr_ets_g[1])->vr_skewer_slot != t4;
		if (QI(t0))
		{
			t4 = E(G->vr_ets_g[2])->vr_skewer_slot != E(G->vr_ets_g[1])->vr_skewer_slot;
		}
		qc::VR_Test_Check(float(t0 && t4), QSTR(59385, "each its own place along it"));
		// VR_Test_Check(!VR_Blow_Strikable(g), "the blade's own blows pass it");
		qc::VR_Test_Check(float(!qc::VR_Blow_Strikable(g_)), QSTR(59386, "the blade's own blows pass it"));
		// VR_Test_Check(g.think == VR_Skewer_Think, "its fade held");
		qc::VR_Test_Check(float(E(g_)->think == G->VR_Skewer_Think), QSTR(59387, "its fade held"));
		// VR_ETS_PutOn(vr_ets_g[3], 0);
		qc::VR_ETS_PutOn(G->vr_ets_g[3], 0.0f);
		// VR_ETS_Blow(p, vr_ets_g[3], VR_MKIND_STAB, 30);
		qc::VR_ETS_Blow(p, G->vr_ets_g[3], G->TRUE_, 30.0f);
		// VR_Test_Check(vr_ets_g[3].vr_skewer_p == world, "the fourth is past the blade's most: not on it");
		qc::VR_Test_Check(float(E(G->vr_ets_g[3])->vr_skewer_p == G->world), QSTR(59388, "the fourth is past the blade's most: not on it"));
		// vr_et_w = VR_ETS_Head(p, VR_ETS_OnLine(0));
		QSETV(OFS_RETURN, qc::VR_ETS_OnLine(0.0f));
		G->vr_et_w = Ent (qc::VR_ETS_Head(p, QV(OFS_RETURN)));
		// vector side0 = VR_ETS_Side(VR_Blow(cVR_MainHand).mh_far - VR_Blow(cVR_MainHand).mh_grip);
		v0 = E(qc::VR_Blow(G->TRUE_))->mh_far;
		v1 = E(qc::VR_Blow(G->TRUE_))->mh_grip;
		side0 = qc::VR_ETS_Side(v0 - v1);
		// vr_ets_r = VR_ETS_Gib(p, VR_ETS_OnLine(0) + side0 * 22);
		QSETV(OFS_RETURN, qc::VR_ETS_OnLine(0.0f));
		G->vr_ets_r = Ent (qc::VR_ETS_Gib(p, QV(OFS_RETURN) + (side0 * 22.0f)));
		// vr_ets_r.vr_prop_mass = 12.4; // (a soldier's leg, as VR_Limb_SetMass has it)
		Ent (G->vr_ets_r).set (&qfields::vr_prop_mass, 12.3999996f);
		// vector rm = vr_ets_r.maxs - vr_ets_r.mins;
		rm = E(G->vr_ets_r)->maxs - E(G->vr_ets_r)->mins;
		// VR_Test_Check(VR_Skewer_Mass(vr_ets_r) < VR_Skewer_Mass(vr_et_w) && VR_Skewer_Mass(vr_ets_r) <= 0.9, sprintf("a limb %.2f kg (its body's share 12.4; size %v), a
		F(OFS_RETURN) = qc::VR_Skewer_Mass(G->vr_ets_r.ofs ());
		t0 = F(OFS_RETURN);
		t0 = t0 < qc::VR_Skewer_Mass(G->vr_et_w.ofs ()) && qc::VR_Skewer_Mass(G->vr_ets_r.ofs ()) <= 0.899999976f;
		F(OFS_RETURN) = qc::VR_Skewer_Mass(G->vr_ets_r.ofs ());
		t4 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VR_Skewer_Mass(G->vr_et_w.ofs ());
		t8 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VR_Skewer_Mass(g_);
		QBUILTIN(qb::sprintf, QSTR(59389, "a limb %.2f kg (its body's share 12.4; size %v), a head %.2f..."), t4, rm, t8, F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// vr_et_at = g.origin;
		G->vr_et_at = E(g_)->origin;
		// setorigin(p, p.origin + '0 0 16');
		QBUILTIN(qb::setorigin, p, E(p)->origin + glm::vec3(0.0f, 0.0f, 16.0f));
		// VR_ET_To(3);
		qc::VR_ET_To(3.0f);
		// };
		return;
	}
	// else if(vr_et_s == 3 && time > vr_et_t0 && (p.flags & FL_ONGROUND) && p.velocity == '0 0 0') // (the player back on the floor)
	t4 = G->time > G->vr_et_t0;
	t0 = (G->vr_et_s == 3.0f) && t4;
	if (QI(t0))
	{
		t4 = (float)((int)E(p)->flags & (int)G->FL_ONGROUND_);
	}
	t0 = t0 && t4;
	if (QI(t0))
	{
		t4 = qveq(E(p)->velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	if (t0 && t4)
	{
		// float kg = VR_Skewer_Mass(g) + VR_Skewer_Mass(vr_ets_g[1]) + VR_Skewer_Mass(vr_ets_g[2]);
		F(OFS_RETURN) = qc::VR_Skewer_Mass(g_);
		t0 = F(OFS_RETURN);
		t0 = t0 + qc::VR_Skewer_Mass(G->vr_ets_g[1]);
		kg = t0 + qc::VR_Skewer_Mass(G->vr_ets_g[2]);
		// VR_Test_Check(fabs(p.vr_skewer_load_main_x - kg) < 0.01 && p.vr_skewer_load_main_y > 0 && p.vr_skewer_load_main_z > 0, sprintf("the hand's load: %.2f kg, %.2f k
		t0 = qbi::fabs(E(p)->vr_skewer_load_main.x - kg) < 0.00999999978f;
		if (QI(t0))
		{
			t4 = E(p)->vr_skewer_load_main.y > 0.0f;
		}
		t0 = t0 && t4;
		if (QI(t0))
		{
			t4 = E(p)->vr_skewer_load_main.z > 0.0f;
		}
		t0 = t0 && t4;
		QBUILTIN(qb::sprintf, QSTR(59390, "the hand's load: %.2f kg, %.2f kg m, %.3f kg m2 (three gibs:..."), E(p)->vr_skewer_load_main.x, E(p)->vr_skewer_load_main.y, E(p)->vr_skewer_load_main.z, kg);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check(VR_ETS_Off(p, g) < 2, sprintf("it rides the blade as the hand moves (%.2f units off where it rides)", VR_ETS_Off(p, g)));
		t0 = qc::VR_ETS_Off(p, g_) < 2.0f;
		F(OFS_RETURN) = qc::VR_ETS_Off(p, g_);
		QBUILTIN(qb::sprintf, QSTR(59391, "it rides the blade as the hand moves (%.2f units off where i..."), F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// vr_ets_g[3] = VR_ETS_Gib(p, VR_ETS_OnLine(0));
		QSETV(OFS_RETURN, qc::VR_ETS_OnLine(0.0f));
		G->vr_ets_g[3] = qc::VR_ETS_Gib(p, QV(OFS_RETURN));
		// vr_ets_n = 0;
		G->vr_ets_n = 0.0f;
		// VR_ET_To(70);
		qc::VR_ET_To(70.0f);
		// };
		return;
	}
	// else if(vr_et_s == 70 && vr_et_w.takedamage && vr_ets_r.takedamage)
	t0 = (G->vr_et_s == 70.0f) && E(G->vr_et_w)->takedamage;
	if (t0 && E(G->vr_ets_r)->takedamage)
	{
		// VR_ETS_Blow(p, vr_ets_r, VR_MKIND_STAB, 6);
		qc::VR_ETS_Blow(p, G->vr_ets_r.ofs (), G->TRUE_, 6.0f);
		// VR_Test_Check(vr_ets_r.vr_gib && vr_ets_r.vr_skewer_p == world && vr_ets_r.model != string_null, "a stab beside a gib: not on the blade, not burst");
		t0 = E(G->vr_ets_r)->vr_gib;
		t4 = t0 != 0.0f;
		if (QI(t4))
		{
			t4 = E(G->vr_ets_r)->vr_skewer_p == G->world;
		}
		t0 = t0 && t4;
		if (QI(t0))
		{
			t4 = QCPP_SNE(E(G->vr_ets_r)->model, G->string_null);
		}
		qc::VR_Test_Check(float(t0 && t4), QSTR(59392, "a stab beside a gib: not on the blade, not burst"));
		// remove(vr_ets_r);
		QBUILTIN(qb::remove, G->vr_ets_r);
		// entity off0 = vr_ets_g[2];
		off0 = G->vr_ets_g[2];
		// VR_Skewer_Off(off0);
		qc::VR_Skewer_Off(off0);
		// VR_ETS_PutOn(vr_et_w, 0);
		qc::VR_ETS_PutOn(G->vr_et_w.ofs (), 0.0f);
		// VR_ETS_Blow(p, vr_et_w, VR_MKIND_STAB, 6);
		qc::VR_ETS_Blow(p, G->vr_et_w.ofs (), G->TRUE_, 6.0f);
		// VR_Test_Check(vr_et_w.vr_skewer_p == p, sprintf("a stab through a head (its .gorging %g): on the blade", vr_et_w.gorging));
		t0 = E(G->vr_et_w)->vr_skewer_p.ofs () == p;
		QBUILTIN(qb::sprintf, QSTR(59393, "a stab through a head (its .gorging %g): on the blade"), E(G->vr_et_w)->gorging);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Gib_Burst(vr_et_w, '0 0 -1');
		qc::VR_Gib_Burst(G->vr_et_w.ofs (), glm::vec3(0.0f, 0.0f, -1.0f));
		// vr_ets_g[2] = VR_ETS_Gib(p, VR_ETS_OnLine(0));
		QSETV(OFS_RETURN, qc::VR_ETS_OnLine(0.0f));
		G->vr_ets_g[2] = qc::VR_ETS_Gib(p, QV(OFS_RETURN));
		// VR_ET_To(4);
		qc::VR_ET_To(4.0f);
		// };
		return;
	}
	// else if(vr_et_s == 4 && vr_ets_g[3].takedamage && vr_ets_g[2].takedamage)
	t0 = (G->vr_et_s == 4.0f) && E(G->vr_ets_g[3])->takedamage;
	t4 = E(G->vr_ets_g[2])->takedamage;
	if (t0 && t4)
	{
		// VR_ETS_PutOn(vr_ets_g[2], 0);
		qc::VR_ETS_PutOn(G->vr_ets_g[2], 0.0f);
		// VR_ETS_Blow(p, vr_ets_g[2], VR_MKIND_STAB, 6);
		qc::VR_ETS_Blow(p, G->vr_ets_g[2], G->TRUE_, 6.0f);
		// VR_ETS_Blow(p, vr_ets_g[3], VR_MKIND_SLASH, 30);
		qc::VR_ETS_Blow(p, G->vr_ets_g[3], G->cVR_OffHand, 30.0f);
		// VR_Test_Check(!vr_ets_g[3].vr_gib || vr_ets_g[3].model == string_null, "a slash on a loose gib bursts it");
		t0 = !E(G->vr_ets_g[3])->vr_gib;
		if (!QI(t0))
		{
			t4 = QCPP_SEQ(E(G->vr_ets_g[3])->model, G->string_null);
		}
		qc::VR_Test_Check(float(t0 || t4), QSTR(59394, "a slash on a loose gib bursts it"));
		// VRSetHandEmpty(p, cVR_OffHand);
		qc::VRSetHandEmpty(p, G->cVR_OffHand);
		// vr_et_at = VR_ETS_OffHandOn(g, VR_Skewer_Back(g, VR_Skewer_Line(g)), 0);
		F(OFS_RETURN) = qc::VR_Skewer_Line(g_);
		F(OFS_RETURN) = qc::VR_Skewer_Back(g_, F(OFS_RETURN));
		G->vr_et_at = qc::VR_ETS_OffHandOn(g_, F(OFS_RETURN), 0.0f);
		// VR_ET_To(11);
		qc::VR_ET_To(11.0f);
		// };
		return;
	}
	// else if(vr_et_s == 11 && vlen(VRGetHandPos(cVR_OffHand) - vr_et_at) < 1 && vlen(VRGetEntHandVel(p, cVR_OffHand)) < 0.5) // (settled: its jump there is no yank)
	t0 = G->vr_et_s == 11.0f;
	if (QI(t0))
	{
		t4 = qbi::vlen(((E(G->self)->handpos * 0.0f) + (E(G->self)->offhandpos * 1.0f)) - G->vr_et_at) < 1.0f;
	}
	t0 = t0 && t4;
	if (QI(t0))
	{
		t4 = qbi::vlen((E(p)->handvel * 0.0f) + (E(p)->offhandvel * 1.0f)) < 0.5f;
	}
	if (t0 && t4)
	{
		// localcmd("+graboff\n");
		QBUILTIN(qb::localcmd, QSTR(59093, "+graboff\n"));
		// VR_ET_To(12);
		qc::VR_ET_To(12.0f);
		// };
		return;
	}
	// else if(vr_et_s == 12 && VR_ETS_Gripped() != world)
	t0 = G->vr_et_s == 12.0f;
	if (QI(t0))
	{
		I(OFS_RETURN) = qc::VR_ETS_Gripped();
		t4 = I(OFS_RETURN) != G->world.ofs ();
	}
	if (t0 && t4)
	{
		// entity gr = VR_ETS_Gripped();
		gr = qc::VR_ETS_Gripped();
		// VR_Test_Check(vr_ets_n == 1 && gr == g && !VR_Carry_IsHolding(p, cVR_OffHand) && gr.vr_skewer_p == p, sprintf("a grip holds the nearest one (of %g held), still 
		t4 = gr == g_;
		t0 = (G->vr_ets_n == 1.0f) && t4;
		if (QI(t0))
		{
			t4 = !qc::VR_Carry_IsHolding(p, G->cVR_OffHand);
		}
		t0 = t0 && t4;
		if (QI(t0))
		{
			t4 = E(gr)->vr_skewer_p.ofs () == p;
		}
		t0 = t0 && t4;
		QBUILTIN(qb::sprintf, QSTR(59395, "a grip holds the nearest one (of %g held), still on the blad..."), G->vr_ets_n);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// vr_ets_peak = VR_Skewer_Back(g, VR_Skewer_Line(g));
		F(OFS_RETURN) = qc::VR_Skewer_Line(g_);
		G->vr_ets_peak = qc::VR_Skewer_Back(g_, F(OFS_RETURN));
		// vr_ets_way = vr_skewer_way;
		G->vr_ets_way = G->vr_skewer_way;
		// vr_ets_hb = vr_ets_peak;
		G->vr_ets_hb = G->vr_ets_peak;
		// vr_ets_ho = 0;
		G->vr_ets_ho = 0.0f;
		// vr_eh_sounds = vr_embed_slidesounds;
		G->vr_eh_sounds = G->vr_embed_slidesounds;
		// VR_ET_To(13);
		qc::VR_ET_To(13.0f);
		// };
		return;
	}
	// else if(vr_et_s == 13)
	if (G->vr_et_s == 13.0f)
	{
		// if(VR_ETS_OffHandStep(g, vr_ets_peak - 4, 1))
		t0 = qc::VR_ETS_OffHandStep(g_, G->vr_ets_peak - 4.0f, 1.0f) != 0.0f;
		if (!QI(t0)) goto s293652;
		// VR_ET_To(73);
		qc::VR_ET_To(73.0f);
		// };
		return;
	}
	// else if(vr_et_s == 73 && time > vr_et_t0 + 0.05 && vlen(VRGetHandPos(cVR_OffHand) - vr_et_at) < 1)
	t0 = G->vr_et_s == 73.0f;
	if (QI(t0))
	{
		t4 = G->time > (G->vr_et_t0 + 0.0500000007f);
	}
	t0 = t0 && t4;
	if (QI(t0))
	{
		t4 = qbi::vlen(((E(G->self)->handpos * 0.0f) + (E(G->self)->offhandpos * 1.0f)) - G->vr_et_at) < 1.0f;
	}
	if (t0 && t4)
	{
		// float l13 = VR_Skewer_Line(g);
		l13 = qc::VR_Skewer_Line(g_);
		// vector c13 = vr_skewer_tip - vr_skewer_way * VR_Skewer_Back(g, l13);
		F(OFS_RETURN) = qc::VR_Skewer_Back(g_, l13);
		c13 = G->vr_skewer_tip - (G->vr_skewer_way * F(OFS_RETURN));
		// VR_Test_Check(fabs(VR_Skewer_Back(g, l13) - (vr_ets_peak - 4)) < 1 && vlen(g.vr_skewer_c - c13) < 1, sprintf("it slides along the blade with the hand: %.1f back
		F(OFS_RETURN) = qc::VR_Skewer_Back(g_, l13);
		t0 = qbi::fabs(F(OFS_RETURN) - (G->vr_ets_peak - 4.0f)) < 1.0f && qbi::vlen(E(g_)->vr_skewer_c - c13) < 1.0f;
		F(OFS_RETURN) = qc::VR_Skewer_Back(g_, l13);
		t4 = F(OFS_RETURN);
		F(OFS_RETURN) = qbi::vlen(E(g_)->vr_skewer_c - c13);
		QBUILTIN(qb::sprintf, QSTR(59396, "it slides along the blade with the hand: %.1f back from the ..."), t4, G->vr_ets_peak, F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check(g.vr_skewer_p == p, "not off the blade for it");
		qc::VR_Test_Check(float(E(g_)->vr_skewer_p.ofs () == p), QSTR(59397, "not off the blade for it"));
		// VR_Test_Check(vr_embed_slidesounds > vr_eh_sounds, sprintf("sliding it along the blade squelches (%g; his note 2026-11-08)", vr_embed_slidesounds - vr_eh_sounds
		t0 = G->vr_embed_slidesounds > G->vr_eh_sounds;
		QBUILTIN(qb::sprintf, QSTR(59398, "sliding it along the blade squelches (%g; his note 2026-11-0..."), G->vr_embed_slidesounds - G->vr_eh_sounds);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_ET_To(14);
		qc::VR_ET_To(14.0f);
		// };
		return;
	}
	// else if(vr_et_s == 14)
	if (G->vr_et_s == 14.0f)
	{
		// if(VR_ETS_OffHandStep(g, 14, 0))
		t0 = qc::VR_ETS_OffHandStep(g_, 14.0f, 0.0f) != 0.0f;
		if (!QI(t0)) goto s293652;
		// VR_ET_To(74);
		qc::VR_ET_To(74.0f);
		// };
		return;
	}
	// else if(vr_et_s == 74 && time > vr_et_t0 + 0.15) // (the hand may be held off the blade by a little: a few frames on its way)
	t0 = G->vr_et_s == 74.0f;
	if (QI(t0))
	{
		t4 = G->time > (G->vr_et_t0 + 0.150000006f);
	}
	if (t0 && t4)
	{
		// float l14 = VR_Skewer_Line(g);
		l14 = qc::VR_Skewer_Line(g_);
		// VR_Test_Check(vr_skewer_way * vr_ets_way > 0.999, sprintf("the blade doesn't turn to the hand, no half-sword grip (%.4f)", vr_skewer_way * vr_ets_way));
		t0 = qdot(G->vr_skewer_way, G->vr_ets_way) > 0.999000013f;
		QBUILTIN(qb::sprintf, QSTR(59399, "the blade doesn't turn to the hand, no half-sword grip (%.4f..."), qdot(G->vr_skewer_way, G->vr_ets_way));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check(VR_Skewer_Back(vr_ets_g[1], l14) - VR_Skewer_Back(g, l14) >= cvar_hget(cvarh_vr_embed_skewer_gap) - 0.5, sprintf("the next one along stops it (%.1
		F(OFS_RETURN) = qc::VR_Skewer_Back(G->vr_ets_g[1], l14);
		t0 = F(OFS_RETURN);
		t0 = t0 - qc::VR_Skewer_Back(g_, l14);
		t4 = qbi::cvar_hget(G->cvarh_vr_embed_skewer_gap) - 0.5f;
		t0 = t0 >= t4;
		F(OFS_RETURN) = qc::VR_Skewer_Back(g_, l14);
		t4 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VR_Skewer_Back(G->vr_ets_g[1], l14);
		QBUILTIN(qb::sprintf, QSTR(59400, "the next one along stops it (%.1f, it %.1f)"), t4, F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_ET_To(15);
		qc::VR_ET_To(15.0f);
		// };
		return;
	}
	// else if(vr_et_s == 15 && !VR_Carry_IsHolding(p, cVR_OffHand))
	t0 = G->vr_et_s == 15.0f;
	if (QI(t0))
	{
		t4 = !qc::VR_Carry_IsHolding(p, G->cVR_OffHand);
	}
	if (t0 && t4)
	{
		// VR_ETS_OffHandStep(g, -30, 0);
		qc::VR_ETS_OffHandStep(g_, -30.0f, 0.0f);
		// };
		return;
	}
	// else if(vr_et_s == 15)
	if (G->vr_et_s == 15.0f)
	{
		// entity held = VR_Carry_Held(p, cVR_OffHand);
		held = qc::VR_Carry_Held(p, G->cVR_OffHand);
		// VR_Test_Check(held == g && held.vr_gib && held.vr_skewer_p == world && held.carry_player == p && held.think == SUB_Remove && held.nextthink > time + 25, "pulled
		t4 = E(held)->vr_gib;
		t0 = (held == g_) && t4;
		if (QI(t0))
		{
			t4 = E(held)->vr_skewer_p == G->world;
		}
		t0 = t0 && t4;
		if (QI(t0))
		{
			t4 = E(held)->carry_player.ofs () == p;
		}
		t0 = t0 && t4;
		if (QI(t0))
		{
			t4 = E(held)->think == G->SUB_Remove;
		}
		t0 = t0 && t4;
		if (QI(t0))
		{
			t4 = E(held)->nextthink > (G->time + 25.0f);
		}
		qc::VR_Test_Check(float(t0 && t4), QSTR(59401, "pulled off the tip end: free, in that hand, its fade anew"));
		// VR_Test_Check(vr_ets_g[1].vr_skewer_p == p && vr_ets_g[2].vr_skewer_p == p, "the rest stay on the blade");
		t0 = E(G->vr_ets_g[1])->vr_skewer_p.ofs () == p;
		if (QI(t0))
		{
			t4 = E(G->vr_ets_g[2])->vr_skewer_p.ofs () == p;
		}
		qc::VR_Test_Check(float(t0 && t4), QSTR(59402, "the rest stay on the blade"));
		// localcmd("-graboff\n");
		QBUILTIN(qb::localcmd, QSTR(59096, "-graboff\n"));
		// VR_ET_To(16);
		qc::VR_ET_To(16.0f);
		// };
		return;
	}
	// else if(vr_et_s == 16 && !VR_Carry_IsHolding(p, cVR_OffHand) && !VR_HandGrabUtil_IsHandGrabbing(p, cVR_OffHand))
	t0 = G->vr_et_s == 16.0f;
	if (QI(t0))
	{
		t4 = !qc::VR_Carry_IsHolding(p, G->cVR_OffHand);
	}
	t0 = t0 && t4;
	if (QI(t0))
	{
		t15 = !(!(float)((int)E(p)->vrbits0 & (int)G->VR_ATT_DAGGER_));
		t4 = !(((!(!(float)((int)E(p)->vrbits0 & (int)G->FL_CLIENT_))) * 0.0f) + t15);
	}
	if (t0 && t4)
	{
		// VRSetHandEmpty(p, cVR_OffHand);
		qc::VRSetHandEmpty(p, G->cVR_OffHand);
		// vr_et_at = VR_ETS_OffHandOn(vr_ets_g[1], VR_Skewer_Back(vr_ets_g[1], VR_Skewer_Line(vr_ets_g[1])), 0);
		F(OFS_RETURN) = qc::VR_Skewer_Line(G->vr_ets_g[1]);
		F(OFS_RETURN) = qc::VR_Skewer_Back(G->vr_ets_g[1], F(OFS_RETURN));
		G->vr_et_at = qc::VR_ETS_OffHandOn(G->vr_ets_g[1], F(OFS_RETURN), 0.0f);
		// VR_ET_To(17);
		qc::VR_ET_To(17.0f);
		// };
		return;
	}
	// else if(vr_et_s == 17 && vlen(VRGetHandPos(cVR_OffHand) - vr_et_at) < 1 && vlen(VRGetEntHandVel(p, cVR_OffHand)) < 0.5)
	t0 = G->vr_et_s == 17.0f;
	if (QI(t0))
	{
		t4 = qbi::vlen(((E(G->self)->handpos * 0.0f) + (E(G->self)->offhandpos * 1.0f)) - G->vr_et_at) < 1.0f;
	}
	t0 = t0 && t4;
	if (QI(t0))
	{
		t4 = qbi::vlen((E(p)->handvel * 0.0f) + (E(p)->offhandvel * 1.0f)) < 0.5f;
	}
	if (t0 && t4)
	{
		// localcmd("+graboff\n");
		QBUILTIN(qb::localcmd, QSTR(59093, "+graboff\n"));
		// VR_ET_To(18);
		qc::VR_ET_To(18.0f);
		// };
		return;
	}
	// else if(vr_et_s == 18 && VR_ETS_Gripped() == vr_ets_g[1])
	t0 = G->vr_et_s == 18.0f;
	if (QI(t0))
	{
		I(OFS_RETURN) = qc::VR_ETS_Gripped();
		t4 = I(OFS_RETURN) == G->vr_ets_g[1];
	}
	if (t0 && t4)
	{
		// vr_et_at = VR_ETS_OffHandOn(vr_ets_g[1], VR_Skewer_Back(vr_ets_g[1], VR_Skewer_Line(vr_ets_g[1])), 20);
		F(OFS_RETURN) = qc::VR_Skewer_Line(G->vr_ets_g[1]);
		F(OFS_RETURN) = qc::VR_Skewer_Back(G->vr_ets_g[1], F(OFS_RETURN));
		G->vr_et_at = qc::VR_ETS_OffHandOn(G->vr_ets_g[1], F(OFS_RETURN), 20.0f);
		// VR_ET_To(19);
		qc::VR_ET_To(19.0f);
		// };
		return;
	}
	// else if(vr_et_s == 19 && VR_Carry_IsHolding(p, cVR_OffHand))
	t0 = G->vr_et_s == 19.0f;
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VR_Carry_IsHolding(p, G->cVR_OffHand);
	}
	if (t0 && F(OFS_RETURN))
	{
		// VR_Test_Check(VR_Carry_Held(p, cVR_OffHand) == vr_ets_g[1] && vr_ets_g[1].vr_skewer_p == world, "a tug across the line: off, in that hand");
		I(OFS_RETURN) = qc::VR_Carry_Held(p, G->cVR_OffHand);
		t0 = I(OFS_RETURN) == G->vr_ets_g[1];
		if (QI(t0))
		{
			t4 = E(G->vr_ets_g[1])->vr_skewer_p == G->world;
		}
		qc::VR_Test_Check(float(t0 && t4), QSTR(59403, "a tug across the line: off, in that hand"));
		// localcmd("-graboff\n");
		QBUILTIN(qb::localcmd, QSTR(59096, "-graboff\n"));
		// VR_ET_To(20);
		qc::VR_ET_To(20.0f);
		// };
		return;
	}
	// else if(vr_et_s == 20 && !VR_Carry_IsHolding(p, cVR_OffHand) && !VR_HandGrabUtil_IsHandGrabbing(p, cVR_OffHand))
	t0 = G->vr_et_s == 20.0f;
	if (QI(t0))
	{
		t4 = !qc::VR_Carry_IsHolding(p, G->cVR_OffHand);
	}
	t0 = t0 && t4;
	if (QI(t0))
	{
		t15 = !(!(float)((int)E(p)->vrbits0 & (int)G->VR_ATT_DAGGER_));
		t4 = !(((!(!(float)((int)E(p)->vrbits0 & (int)G->FL_CLIENT_))) * 0.0f) + t15);
	}
	if (t0 && t4)
	{
		// VRSetHandEmpty(p, cVR_OffHand);
		qc::VRSetHandEmpty(p, G->cVR_OffHand);
		// vr_ets_r = vr_ets_g[2];
		G->vr_ets_r = Ent (G->vr_ets_g[2]);
		// vr_et_at = VR_ETS_OffHandOn(vr_ets_r, VR_Skewer_Back(vr_ets_r, VR_Skewer_Line(vr_ets_r)), 0);
		F(OFS_RETURN) = qc::VR_Skewer_Line(G->vr_ets_r.ofs ());
		F(OFS_RETURN) = qc::VR_Skewer_Back(G->vr_ets_r.ofs (), F(OFS_RETURN));
		G->vr_et_at = qc::VR_ETS_OffHandOn(G->vr_ets_r.ofs (), F(OFS_RETURN), 0.0f);
		// VR_ET_To(21);
		qc::VR_ET_To(21.0f);
		// };
		return;
	}
	// else if(vr_et_s == 21 && vlen(VRGetHandPos(cVR_OffHand) - vr_et_at) < 1 && vlen(VRGetEntHandVel(p, cVR_OffHand)) < 0.5)
	t0 = G->vr_et_s == 21.0f;
	if (QI(t0))
	{
		t4 = qbi::vlen(((E(G->self)->handpos * 0.0f) + (E(G->self)->offhandpos * 1.0f)) - G->vr_et_at) < 1.0f;
	}
	t0 = t0 && t4;
	if (QI(t0))
	{
		t4 = qbi::vlen((E(p)->handvel * 0.0f) + (E(p)->offhandvel * 1.0f)) < 0.5f;
	}
	if (t0 && t4)
	{
		// localcmd("+graboff\n");
		QBUILTIN(qb::localcmd, QSTR(59093, "+graboff\n"));
		// VR_ET_To(22);
		qc::VR_ET_To(22.0f);
		// };
		return;
	}
	// else if(vr_et_s == 22 && VR_ETS_Gripped() == vr_ets_r)
	t0 = G->vr_et_s == 22.0f;
	if (QI(t0))
	{
		I(OFS_RETURN) = qc::VR_ETS_Gripped();
		t4 = I(OFS_RETURN) == G->vr_ets_r.ofs ();
	}
	if (t0 && t4)
	{
		// vr_ets_r.vr_skewer_gripat = vr_ets_r.vr_skewer_gripat + 60; // (as if slid there: the blade's own hand is in the way of the mock's)
		Ent (G->vr_ets_r).set (&qfields::vr_skewer_gripat, E(G->vr_ets_r)->vr_skewer_gripat + 60.0f);
		// VR_ET_To(75);
		qc::VR_ET_To(75.0f);
		// };
		return;
	}
	// else if(vr_et_s == 75 && time > vr_et_t0 + 0.05)
	t0 = G->vr_et_s == 75.0f;
	if (QI(t0))
	{
		t4 = G->time > (G->vr_et_t0 + 0.0500000007f);
	}
	if (t0 && t4)
	{
		// float l23 = VR_Skewer_Line(vr_ets_r);
		l23 = qc::VR_Skewer_Line(G->vr_ets_r.ofs ());
		// VR_Test_Check(vr_ets_r.vr_skewer_p == p && fabs(VR_Skewer_Back(vr_ets_r, l23) - l23 * 0.85) < 0.5, sprintf("the hilt end stops it (%.1f of %.1f)", VR_Skewer_Bac
		t0 = E(G->vr_ets_r)->vr_skewer_p.ofs () == p;
		if (QI(t0))
		{
			F(OFS_RETURN) = qc::VR_Skewer_Back(G->vr_ets_r.ofs (), l23);
			t4 = qbi::fabs(F(OFS_RETURN) - (l23 * 0.850000024f)) < 0.5f;
		}
		t0 = t0 && t4;
		F(OFS_RETURN) = qc::VR_Skewer_Back(G->vr_ets_r.ofs (), l23);
		QBUILTIN(qb::sprintf, QSTR(59404, "the hilt end stops it (%.1f of %.1f)"), F(OFS_RETURN), l23);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// localcmd("-graboff\n");
		QBUILTIN(qb::localcmd, QSTR(59096, "-graboff\n"));
		// VR_ET_To(24);
		qc::VR_ET_To(24.0f);
		// };
		return;
	}
	// else if(vr_et_s == 24 && !VR_HandGrabUtil_IsHandGrabbing(p, cVR_OffHand) && vr_ets_r.vr_skewer_grip == 0)
	t0 = G->vr_et_s == 24.0f;
	if (QI(t0))
	{
		t15 = !(!(float)((int)E(p)->vrbits0 & (int)G->VR_ATT_DAGGER_));
		t4 = !(((!(!(float)((int)E(p)->vrbits0 & (int)G->FL_CLIENT_))) * 0.0f) + t15);
	}
	t0 = t0 && t4;
	if (QI(t0))
	{
		t4 = E(G->vr_ets_r)->vr_skewer_grip == 0.0f;
	}
	if (t0 && t4)
	{
		// float l24 = VR_Skewer_Line(vr_ets_r);
		l24 = qc::VR_Skewer_Line(G->vr_ets_r.ofs ());
		// VR_Test_Check(vr_ets_r.vr_skewer_p == p && fabs(VR_Skewer_Back(vr_ets_r, l24) - l24 * 0.85) < 0.5, "let go of: it stays there, on the blade");
		t0 = E(G->vr_ets_r)->vr_skewer_p.ofs () == p;
		if (QI(t0))
		{
			F(OFS_RETURN) = qc::VR_Skewer_Back(G->vr_ets_r.ofs (), l24);
			t4 = qbi::fabs(F(OFS_RETURN) - (l24 * 0.850000024f)) < 0.5f;
		}
		qc::VR_Test_Check(float(t0 && t4), QSTR(59405, "let go of: it stays there, on the blade"));
		// VR_EH_Give(WID_SHOTGUN, 0);
		qc::VR_EH_Give(4.0f, 0.0f);
		// VR_ET_To(6);
		qc::VR_ET_To(6.0f);
		// };
		return;
	}
	// else if(vr_et_s == 6 && vr_ets_r.vr_skewer_p == world)
	t0 = G->vr_et_s == 6.0f;
	if (QI(t0))
	{
		t4 = E(G->vr_ets_r)->vr_skewer_p == G->world;
	}
	if (t0 && t4)
	{
		// VR_Test_Check(vr_ets_r.solid == SOLID_NOT_BUT_TOUCHABLE && (vr_ets_r.flags & FL_FORCEGRABBABLE) && vr_ets_r.think == SUB_Remove && vr_ets_r.nextthink > time + 2
		t0 = E(G->vr_ets_r)->solid == G->AID_LAVA_NAILS_;
		if (QI(t0))
		{
			t4 = (float)((int)E(G->vr_ets_r)->flags & (int)G->FL_FORCEGRABBABLE_);
		}
		t0 = t0 && t4;
		if (QI(t0))
		{
			t4 = E(G->vr_ets_r)->think == G->SUB_Remove;
		}
		t0 = (t0 && t4) && E(G->vr_ets_r)->nextthink > (G->time + 25.0f);
		QBUILTIN(qb::sprintf, QSTR(59406, "a switch: off the blade, loose, its fade anew (solid %g, thi..."), E(G->vr_ets_r)->solid, float(E(G->vr_ets_r)->think == G->SUB_Remove), E(G->vr_ets_r)->nextthink - G->time);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check(vr_ets_r.vr_gib && vr_ets_r.model != string_null, "and not destroyed");
		t0 = E(G->vr_ets_r)->vr_gib;
		t4 = t0 != 0.0f;
		if (QI(t4))
		{
			t4 = QCPP_SNE(E(G->vr_ets_r)->model, G->string_null);
		}
		qc::VR_Test_Check(float(t0 && t4), QSTR(59407, "and not destroyed"));
		// vr_et_at = vr_ets_r.origin;
		G->vr_et_at = E(G->vr_ets_r)->origin;
		// VR_ET_To(7);
		qc::VR_ET_To(7.0f);
		// };
		return;
	}
	// else if(vr_et_s == 7 && vr_ets_r.origin_z < vr_et_at_z - 2)
	t0 = G->vr_et_s == 7.0f;
	if (QI(t0))
	{
		t4 = E(G->vr_ets_r)->origin.z < (G->vr_et_at.z - 2.0f);
	}
	if (t0 && t4)
	{
		// VR_Test_Check(TRUE, "and it falls");
		qc::VR_Test_Check(G->TRUE_, QSTR(59408, "and it falls"));
		// localcmd("-graboff\n");
		QBUILTIN(qb::localcmd, QSTR(59096, "-graboff\n"));
		// vr_ets_then = 40;
		G->vr_ets_then = 40.0f;
		// VR_ET_To(30);
		qc::VR_ET_To(30.0f);
		// };
		return;
	}
	// else if(vr_et_s == 30)
	if (G->vr_et_s == 30.0f)
	{
		// VR_EH_Give(WID_SWORD, 0);
		qc::VR_EH_Give(13.0f, 0.0f);
		// VR_Blow(cVR_MainHand).mh_far = '0 0 0';
		I(OFS_RETURN) = qc::VR_Blow(G->TRUE_);
		Ent (I(OFS_RETURN)).set (&qfields::mh_far, glm::vec3(0.0f, 0.0f, 0.0f));
		// VR_ET_To(31);
		qc::VR_ET_To(31.0f);
		// };
		return;
	}
	// else if(vr_et_s == 31 && VR_Blow(cVR_MainHand).mh_far != '0 0 0')
	t0 = G->vr_et_s == 31.0f;
	if (QI(t0))
	{
		v21 = E(qc::VR_Blow(G->TRUE_))->mh_far;
		t4 = qvne(v21, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	if (t0 && t4)
	{
		// vr_ets_r = VR_ETS_Gib(p, VR_ETS_OnLine(0));
		QSETV(OFS_RETURN, qc::VR_ETS_OnLine(0.0f));
		G->vr_ets_r = Ent (qc::VR_ETS_Gib(p, QV(OFS_RETURN)));
		// VR_ET_To(32);
		qc::VR_ET_To(32.0f);
		// };
		return;
	}
	// else if(vr_et_s == 32 && vr_ets_r.takedamage)
	t4 = E(G->vr_ets_r)->takedamage;
	if ((G->vr_et_s == 32.0f) && t4)
	{
		// VR_ETS_PutOn(vr_ets_r, 0);
		qc::VR_ETS_PutOn(G->vr_ets_r.ofs (), 0.0f);
		// VR_ETS_Blow(p, vr_ets_r, VR_MKIND_STAB, 6);
		qc::VR_ETS_Blow(p, G->vr_ets_r.ofs (), G->TRUE_, 6.0f);
		// VR_Test_Check(vr_ets_r.vr_skewer_p == p, "a fresh one on the blade");
		qc::VR_Test_Check(float(E(G->vr_ets_r)->vr_skewer_p.ofs () == p), QSTR(59409, "a fresh one on the blade"));
		// VR_ET_To(vr_ets_then);
		qc::VR_ET_To(G->vr_ets_then);
		// };
		return;
	}
	// else if(vr_et_s == 40)
	if (G->vr_et_s == 40.0f)
	{
		// vr_et_at = VRGetHandPos(cVR_MainHand);
		G->vr_et_at = (E(G->self)->handpos * 1.0f) + (E(G->self)->offhandpos * 0.0f);
		// vr_et_w = VR_ETS_LetGo(p, VRGetHandRot(cVR_MainHand), '0 0 0');
		G->vr_et_w = Ent (qc::VR_ETS_LetGo(p, (E(G->self)->handrot * 1.0f) + (E(G->self)->offhandrot * 0.0f), glm::vec3(0.0f, 0.0f, 0.0f)));
		// VR_ET_To(41);
		qc::VR_ET_To(41.0f);
		// };
		return;
	}
	// else if(vr_et_s == 41 && vr_ets_r.vr_skewer_w == vr_et_w && time > vr_et_t0 + 0.05)
	t0 = G->vr_et_s == 41.0f;
	if (QI(t0))
	{
		t4 = E(G->vr_ets_r)->vr_skewer_w == G->vr_et_w;
	}
	t0 = t0 && t4;
	if (QI(t0))
	{
		t4 = G->time > (G->vr_et_t0 + 0.0500000007f);
	}
	if (t0 && t4)
	{
		// float tipOff = vlen(vr_ets_r.vr_skewer_c - weaponmuzzle(vr_et_w));
		v27 = E(G->vr_ets_r)->vr_skewer_c;
		tipOff = qbi::vlen(v27 - qc::weaponmuzzle(G->vr_et_w.ofs ()));
		// VR_Test_Check(tipOff < 30, sprintf("dropped: on the thrown blade by its tip (%.1f units from it)", tipOff));
		t0 = tipOff < 30.0f;
		QBUILTIN(qb::sprintf, QSTR(59410, "dropped: on the thrown blade by its tip (%.1f units from it)"), tipOff);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// vr_et_at = vr_et_w.origin;
		G->vr_et_at = E(G->vr_et_w)->origin;
		// VR_ET_To(42);
		qc::VR_ET_To(42.0f);
		// };
		return;
	}
	// else if(vr_et_s == 42 && vr_et_w.origin_z < vr_et_at_z - 4 && vlen(vr_et_w.velocity) < 4)
	t0 = G->vr_et_s == 42.0f;
	if (QI(t0))
	{
		t4 = E(G->vr_et_w)->origin.z < (G->vr_et_at.z - 4.0f);
	}
	t0 = t0 && t4;
	if (QI(t0))
	{
		t4 = qbi::vlen(E(G->vr_et_w)->velocity) < 4.0f;
	}
	if (t0 && t4)
	{
		// VR_Test_Check(vr_ets_r.vr_skewer_w == vr_et_w && vr_ets_r.vr_gib && vlen(vr_ets_r.origin - vr_et_w.origin) < 60, sprintf("it lands with the blade (%.1f units fr
		t4 = E(G->vr_ets_r)->vr_gib;
		t0 = (E(G->vr_ets_r)->vr_skewer_w == G->vr_et_w) && t4;
		if (QI(t0))
		{
			t4 = qbi::vlen(E(G->vr_ets_r)->origin - E(G->vr_et_w)->origin) < 60.0f;
		}
		t0 = t0 && t4;
		F(OFS_RETURN) = qbi::vlen(E(G->vr_ets_r)->origin - E(G->vr_et_w)->origin);
		QBUILTIN(qb::sprintf, QSTR(59411, "it lands with the blade (%.1f units from it)"), F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// vr_et_w.vr_grab_by_handle = TRUE;
		Ent (G->vr_et_w).set (&qfields::vr_grab_by_handle, G->TRUE_);
		// wpnthrow_handtouch_impl(cVR_MainHand, vr_et_w, p, VRGetEntWeaponPtr(p, cVR_MainHand), VRGetEntWeaponFlagsPtr(p, cVR_MainHand));
		I(OFS_RETURN) = qc::VRGetEntWeaponPtr(p, G->TRUE_);
		t0 = F(OFS_RETURN);
		I(OFS_RETURN) = qc::VRGetEntWeaponFlagsPtr(p, G->TRUE_);
		qc::wpnthrow_handtouch_impl(G->TRUE_, G->vr_et_w.ofs (), p, QI(t0), QI(F(OFS_RETURN)));
		// self = p;
		G->self = Ent (p);
		// VR_ET_To(43);
		qc::VR_ET_To(43.0f);
		// };
		return;
	}
	// else if(vr_et_s == 43 && vr_ets_r.vr_skewer_w == world)
	t0 = G->vr_et_s == 43.0f;
	if (QI(t0))
	{
		t4 = E(G->vr_ets_r)->vr_skewer_w == G->world;
	}
	if (t0 && t4)
	{
		// VR_Test_Check(vr_ets_r.vr_skewer_p == p, "picked up: it rides the hand again");
		qc::VR_Test_Check(float(E(G->vr_ets_r)->vr_skewer_p.ofs () == p), QSTR(59412, "picked up: it rides the hand again"));
		// VR_ET_To(44);
		qc::VR_ET_To(44.0f);
		// };
		return;
	}
	// else if(vr_et_s == 44 && time > vr_et_t0)
	t4 = G->time > G->vr_et_t0;
	if ((G->vr_et_s == 44.0f) && t4)
	{
		// VR_Test_Check(VR_ETS_Off(p, vr_ets_r) < 2, sprintf("on its place on the blade (%.2f units off)", VR_ETS_Off(p, vr_ets_r)));
		t0 = qc::VR_ETS_Off(p, G->vr_ets_r.ofs ()) < 2.0f;
		F(OFS_RETURN) = qc::VR_ETS_Off(p, G->vr_ets_r.ofs ());
		QBUILTIN(qb::sprintf, QSTR(59413, "on its place on the blade (%.2f units off)"), F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// entity b4 = VR_Blow(cVR_MainHand);
		b4 = qc::VR_Blow(G->TRUE_);
		// VR_ETS_Contact(p, b4.mh_grip + (b4.mh_far - b4.mh_grip) * 0.1, 8);
		qc::VR_ETS_Contact(p, E(b4)->mh_grip + ((E(b4)->mh_far - E(b4)->mh_grip) * 0.100000001f), 8.0f);
		// VR_Test_Check(vr_ets_r.vr_gib && vr_ets_r.vr_skewer_p == p, "a swing's contact elsewhere on the blade: it stays");
		t0 = E(G->vr_ets_r)->vr_gib;
		t4 = t0 != 0.0f;
		if (QI(t4))
		{
			t4 = E(G->vr_ets_r)->vr_skewer_p.ofs () == p;
		}
		qc::VR_Test_Check(float(t0 && t4), QSTR(59414, "a swing's contact elsewhere on the blade: it stays"));
		// VR_ETS_Contact(p, vr_ets_r.vr_skewer_c, 1);
		qc::VR_ETS_Contact(p, E(G->vr_ets_r)->vr_skewer_c, 1.0f);
		// VR_Test_Check(vr_ets_r.vr_gib && vr_ets_r.vr_skewer_p == p, "a contact at it too slow: it stays");
		t0 = E(G->vr_ets_r)->vr_gib;
		t4 = t0 != 0.0f;
		if (QI(t4))
		{
			t4 = E(G->vr_ets_r)->vr_skewer_p.ofs () == p;
		}
		qc::VR_Test_Check(float(t0 && t4), QSTR(59415, "a contact at it too slow: it stays"));
		// VR_ETS_Contact(p, vr_ets_r.vr_skewer_c, 8);
		qc::VR_ETS_Contact(p, E(G->vr_ets_r)->vr_skewer_c, 8.0f);
		// VR_Test_Check(!vr_ets_r.vr_gib || vr_ets_r.vr_skewer_p == world, "a swing's contact at it: it bursts");
		t0 = !E(G->vr_ets_r)->vr_gib;
		if (!QI(t0))
		{
			t4 = E(G->vr_ets_r)->vr_skewer_p == G->world;
		}
		qc::VR_Test_Check(float(t0 || t4), QSTR(59416, "a swing's contact at it: it bursts"));
		// vr_ets_then = 50;
		G->vr_ets_then = 50.0f;
		// VR_ET_To(30);
		qc::VR_ET_To(30.0f);
		// };
		return;
	}
	// else if(vr_et_s == 80)
	if (G->vr_et_s == 80.0f)
	{
		// makevectors('0 1 0' * p.v_viewangle_y);
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->v_viewangle.y);
		// vector eye80 = p.origin + '0 0 22';
		eye80 = E(p)->origin + glm::vec3(0.0f, 0.0f, 22.0f);
		// traceline(eye80, eye80 + v_right * 4000, TRUE, p);
		QBUILTIN(qb::traceline, eye80, eye80 + (G->v_right * 4000.0f), G->TRUE_, p);
		// setorigin(p, p.origin + v_right * (4000 * trace_fraction - 50));
		QBUILTIN(qb::setorigin, p, E(p)->origin + (G->v_right * ((4000.0f * G->trace_fraction) - 50.0f)));
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// localcmd(sprintf("vr_mock_hand_to main %v\n", p.origin + v_forward * 16 + '0 0 20')); // (where the throws left it isn't by this wall)
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(58884, "vr_mock_hand_to main %v\n"), (E(p)->origin + (G->v_forward * 16.0f)) + glm::vec3(0.0f, 0.0f, 20.0f)));
		// VR_ET_To(81);
		qc::VR_ET_To(81.0f);
		// };
		return;
	}
	// else if(vr_et_s == 81 && time > vr_et_t0 + 0.3)
	t0 = G->vr_et_s == 81.0f;
	if (QI(t0))
	{
		t4 = G->time > (G->vr_et_t0 + 0.300000012f);
	}
	if (t0 && t4)
	{
		// makevectors('0 1 0' * p.v_viewangle_y);
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->v_viewangle.y);
		// vr_ets_way = v_right;
		G->vr_ets_way = G->v_right;
		// vr_et_at = VRGetHandPos(cVR_MainHand);
		G->vr_et_at = (E(G->self)->handpos * 1.0f) + (E(G->self)->offhandpos * 0.0f);
		// localcmd("vr_mock_hand_glide 0\n");
		QBUILTIN(qb::localcmd, QSTR(59417, "vr_mock_hand_glide 0\n"));
		// vr_ets_n = 0;
		G->vr_ets_n = 0.0f;
		// vr_ets_then = 83;
		G->vr_ets_then = 83.0f;
		// VR_ET_To(30);
		qc::VR_ET_To(30.0f);
		// };
		return;
	}
	// else if(vr_et_s == 83 && !vr_ets_r.vr_gib)
	t0 = G->vr_et_s == 83.0f;
	if (QI(t0))
	{
		t4 = !E(G->vr_ets_r)->vr_gib;
	}
	if (t0 && t4)
	{
		// VR_Test_Check(FALSE, sprintf("a slow swing to the wall: it stays on (it burst %.1f units on; the mock hand's lag reads it fast)", vr_ets_n * 0.2));
		QBUILTIN(qb::sprintf, QSTR(59418, "a slow swing to the wall: it stays on (it burst %.1f units o..."), G->vr_ets_n * 0.200000003f);
		qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
		// VR_ETS_ToEmbedOff(p);
		qc::VR_ETS_ToEmbedOff(p);
		// };
		return;
	}
	// else if(vr_et_s == 83 && time > vr_et_t0 + 0.5) // (the hand settled under its new weight)
	t0 = G->vr_et_s == 83.0f;
	if (QI(t0))
	{
		t4 = G->time > (G->vr_et_t0 + 0.5f);
	}
	if (t0 && t4)
	{
		// vr_ets_n = vr_ets_n + 1;
		G->vr_ets_n = G->vr_ets_n + 1.0f;
		// localcmd(sprintf("vr_mock_hand_to main %v\n", vr_et_at + vr_ets_way * (vr_ets_n * 0.2)));
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(58884, "vr_mock_hand_to main %v\n"), G->vr_et_at + (G->vr_ets_way * (G->vr_ets_n * 0.200000003f))));
		// traceline(vr_ets_r.vr_skewer_c, vr_ets_r.vr_skewer_c + vr_ets_way * VR_Skewer_Radius(vr_ets_r), TRUE, p);
		v30 = E(G->vr_ets_r)->vr_skewer_c;
		F(OFS_RETURN) = qc::VR_Skewer_Radius(G->vr_ets_r.ofs ());
		QBUILTIN(qb::traceline, E(G->vr_ets_r)->vr_skewer_c, v30 + (G->vr_ets_way * F(OFS_RETURN)), G->TRUE_, p);
		// if(trace_fraction < 1)
		if (!(G->trace_fraction < 1.0f)) goto s293652;
		// VR_Test_Check(vr_ets_r.vr_gib && vr_ets_r.vr_skewer_p == p, sprintf("a slow swing to the wall (%.1f m/s): it stays on", vr_ets_r.vr_skewer_lastsp));
		t0 = E(G->vr_ets_r)->vr_gib;
		t4 = t0 != 0.0f;
		if (QI(t4))
		{
			t4 = E(G->vr_ets_r)->vr_skewer_p.ofs () == p;
		}
		t0 = t0 && t4;
		QBUILTIN(qb::sprintf, QSTR(59419, "a slow swing to the wall (%.1f m/s): it stays on"), E(G->vr_ets_r)->vr_skewer_lastsp);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// localcmd(sprintf("vr_mock_hand_to main %v\n", vr_et_at));
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(58884, "vr_mock_hand_to main %v\n"), G->vr_et_at));
		// vr_ets_n = 0;
		G->vr_ets_n = 0.0f;
		// vr_ets_peak = 0;
		G->vr_ets_peak = 0.0f;
		// VR_ET_To(82);
		qc::VR_ET_To(82.0f);
		// };
		return;
	}
	// else if(vr_et_s == 82 && time > vr_et_t0 + 0.2)
	t0 = G->vr_et_s == 82.0f;
	if (QI(t0))
	{
		t4 = G->time > (G->vr_et_t0 + 0.200000003f);
	}
	if (t0 && t4)
	{
		// vr_ets_n = vr_ets_n + 1;
		G->vr_ets_n = G->vr_ets_n + 1.0f;
		// localcmd(sprintf("vr_mock_hand_to main %v\n", vr_et_at + vr_ets_way * (vr_ets_n * 2.5)));
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(58884, "vr_mock_hand_to main %v\n"), G->vr_et_at + (G->vr_ets_way * (G->vr_ets_n * 2.5f))));
		// vr_ets_peak = max(vr_ets_peak, vr_ets_r.vr_skewer_lastsp);
		G->vr_ets_peak = qbi::max_(G->vr_ets_peak, E(G->vr_ets_r)->vr_skewer_lastsp);
		// if(!vr_ets_r.vr_gib)
		if (QI(E(G->vr_ets_r)->vr_gib)) goto s293652;
		// VR_Test_Check(TRUE, sprintf("a real swing into the wall (%.1f m/s): it bursts", vr_ets_peak));
		QBUILTIN(qb::sprintf, QSTR(59420, "a real swing into the wall (%.1f m/s): it bursts"), G->vr_ets_peak);
		qc::VR_Test_Check(G->TRUE_, QI(F(OFS_RETURN)));
		// VR_ETS_ToEmbedOff(p); // (vr_embed off: as ever)
		qc::VR_ETS_ToEmbedOff(p);
		// };
		return;
	}
	// else if(vr_et_s == 50)
	if (G->vr_et_s == 50.0f)
	{
		// VR_ET_FaceWall(75);
		qc::VR_ET_FaceWall(75.0f);
		// makevectors('0 1 0' * p.v_viewangle_y);
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->v_viewangle.y);
		// localcmd(sprintf("vr_mock_hand_glide 0\nvr_mock_hand_to main %v\n", p.origin + v_forward * 50 + '0 0 20')); // (clear of the player's own body: a blade let go o
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(59421, "vr_mock_hand_glide 0\nvr_mock_hand_to main %v\n"), (E(p)->origin + (G->v_forward * 50.0f)) + glm::vec3(0.0f, 0.0f, 20.0f)));
		// VR_ET_To(51);
		qc::VR_ET_To(51.0f);
		// };
		return;
	}
	// else if(vr_et_s == 51 && time > vr_et_t0 + 0.2)
	t0 = G->vr_et_s == 51.0f;
	if (QI(t0))
	{
		t4 = G->time > (G->vr_et_t0 + 0.200000003f);
	}
	if (t0 && t4)
	{
		// makevectors(p.v_angle);
		QBUILTIN(qb::makevectors, E(p)->v_angle);
		// vector fwd1 = v_forward;
		fwd1 = G->v_forward;
		// vr_ets_peak = 0;
		G->vr_ets_peak = 0.0f;
		// vr_et_w = VR_ETS_LetGo(p, vectoangles(v_right), fwd1 * 14 * VRMetersToUnits()); // (flat on: tip first it sticks in the wall, the gib short of it, rightly unhur
		QBUILTIN(qb::vectoangles, G->v_right);
		v30 = fwd1 * 14.0f;
		v31 = QV(OFS_RETURN);
		v30 = v30 * qc::VRMetersToUnits();
		G->vr_et_w = Ent (qc::VR_ETS_LetGo(p, v31, v30));
		// VR_ET_To(52);
		qc::VR_ET_To(52.0f);
		// };
		return;
	}
	// else if(vr_et_s == 52 && !vr_ets_r.vr_gib)
	t0 = G->vr_et_s == 52.0f;
	if (QI(t0))
	{
		t4 = !E(G->vr_ets_r)->vr_gib;
	}
	if (t0 && t4)
	{
		// VR_Test_Check(TRUE, "thrown hard at a wall by the gib: it bursts");
		qc::VR_Test_Check(G->TRUE_, QSTR(59422, "thrown hard at a wall by the gib: it bursts"));
		// vr_ets_then = 60;
		G->vr_ets_then = 60.0f;
		// VR_ET_To(30);
		qc::VR_ET_To(30.0f);
		// };
		return;
	}
	// else if(vr_et_s == 52)
	if (G->vr_et_s == 52.0f)
	{
		// vr_ets_peak = max(vr_ets_peak, vr_ets_r.vr_skewer_lastsp);
		G->vr_ets_peak = qbi::max_(G->vr_ets_peak, E(G->vr_ets_r)->vr_skewer_lastsp);
		// if(time > vr_et_t0 + 3) // (a give-up, so the checks after it still run)
		if (!(G->time > (G->vr_et_t0 + 3.0f))) goto s293652;
		// traceline(vr_ets_r.vr_skewer_c, vr_ets_r.vr_skewer_c + normalize(vr_ets_way) * 200, TRUE, p);
		v30 = E(G->vr_ets_r)->vr_skewer_c;
		v31 = qbi::normalize(G->vr_ets_way) * 200.0f;
		QBUILTIN(qb::traceline, E(G->vr_ets_r)->vr_skewer_c, v30 + v31, G->TRUE_, p);
		// VR_Test_Check(FALSE, sprintf("thrown hard at a wall by the gib: it never burst (fastest %.1f m/s, dropped %g, on the blade %g, stuck %g, %.0f units on it to a w
		QBUILTIN(qb::sprintf, QSTR(59423, "thrown hard at a wall by the gib: it never burst (fastest %...."), G->vr_ets_peak, E(G->vr_ets_r)->vr_skewer_gentle, float(E(G->vr_ets_r)->vr_skewer_w == G->vr_et_w), E(G->vr_et_w)->vr_stick_kind, 200.0f * G->trace_fraction);
		qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
		// VR_EH_ClearGibs();
		qc::VR_EH_ClearGibs();
		// if(vr_et_w.classname == "thrown_weapon")
		if (QCPP_SEQ(E(G->vr_et_w)->classname, QSTR(53762, "thrown_weapon")))
		{
			// vr_et_w.vr_grab_by_handle = TRUE;
			Ent (G->vr_et_w).set (&qfields::vr_grab_by_handle, G->TRUE_);
			// wpnthrow_handtouch_impl(cVR_MainHand, vr_et_w, p, VRGetEntWeaponPtr(p, cVR_MainHand), VRGetEntWeaponFlagsPtr(p, cVR_MainHand));
			I(OFS_RETURN) = qc::VRGetEntWeaponPtr(p, G->TRUE_);
			t0 = F(OFS_RETURN);
			I(OFS_RETURN) = qc::VRGetEntWeaponFlagsPtr(p, G->TRUE_);
			qc::wpnthrow_handtouch_impl(G->TRUE_, G->vr_et_w.ofs (), p, QI(t0), QI(F(OFS_RETURN)));
			// self = p;
			G->self = Ent (p);
		}
		// vr_ets_then = 60;
		G->vr_ets_then = 60.0f;
		// VR_ET_To(30);
		qc::VR_ET_To(30.0f);
		// };
		return;
	}
	// else if(vr_et_s == 60)
	if (G->vr_et_s == 60.0f)
	{
		// VR_ET_FaceWall(60);
		qc::VR_ET_FaceWall(60.0f);
		// VR_ET_To(61);
		qc::VR_ET_To(61.0f);
		// };
		return;
	}
	// else if(vr_et_s == 61 && time > vr_et_t0)
	t4 = G->time > G->vr_et_t0;
	if ((G->vr_et_s == 61.0f) && t4)
	{
		// makevectors(p.v_angle);
		QBUILTIN(qb::makevectors, E(p)->v_angle);
		// vector fwd2 = v_forward;
		fwd2 = G->v_forward;
		// vr_et_at = VRGetHandPos(cVR_MainHand);
		G->vr_et_at = (E(G->self)->handpos * 1.0f) + (E(G->self)->offhandpos * 0.0f);
		// vr_et_w = VR_ETS_LetGo(p, vectoangles(v_right + v_forward * 0.35), fwd2 * 2 * VRMetersToUnits());
		QBUILTIN(qb::vectoangles, G->v_right + (G->v_forward * 0.349999994f));
		v33 = fwd2 * 2.0f;
		v34 = QV(OFS_RETURN);
		v33 = v33 * qc::VRMetersToUnits();
		G->vr_et_w = Ent (qc::VR_ETS_LetGo(p, v34, v33));
		// VR_ET_To(62);
		qc::VR_ET_To(62.0f);
		// };
		return;
	}
	// else if(vr_et_s == 62 && vr_et_w.origin_z < vr_et_at_z - 4 && vlen(vr_et_w.velocity) < 4)
	t0 = G->vr_et_s == 62.0f;
	if (QI(t0))
	{
		t4 = E(G->vr_et_w)->origin.z < (G->vr_et_at.z - 4.0f);
	}
	t0 = t0 && t4;
	if (QI(t0))
	{
		t4 = qbi::vlen(E(G->vr_et_w)->velocity) < 4.0f;
	}
	if (t0 && t4)
	{
		// VR_Test_Check(vr_ets_r.vr_gib && vr_ets_r.vr_skewer_w == vr_et_w, "thrown slowly at the wall: it stays on");
		t0 = E(G->vr_ets_r)->vr_gib;
		t4 = t0 != 0.0f;
		if (QI(t4))
		{
			t4 = E(G->vr_ets_r)->vr_skewer_w == G->vr_et_w;
		}
		qc::VR_Test_Check(float(t0 && t4), QSTR(59424, "thrown slowly at the wall: it stays on"));
		// VR_ET_To(80);
		qc::VR_ET_To(80.0f);
		// };
		return;
	}
	// else if(vr_et_s == 8 && vr_ets_g[3].takedamage)
	t4 = E(G->vr_ets_g[3])->takedamage;
	if ((G->vr_et_s == 8.0f) && t4)
	{
		// VR_ETS_Blow(p, vr_ets_g[3], VR_MKIND_STAB, 30);
		qc::VR_ETS_Blow(p, G->vr_ets_g[3], G->TRUE_, 30.0f);
		// VR_Test_Check(vr_ets_g[3].vr_skewer_p == world, "vr_embed off: a stab skewers nothing");
		qc::VR_Test_Check(float(E(G->vr_ets_g[3])->vr_skewer_p == G->world), QSTR(59425, "vr_embed off: a stab skewers nothing"));
		// VR_Test_Check(cvar_hget(cvarh_vr_embed_probe_gibctl) > 0.5 && cvar_hget(cvarh_vr_embed_probe_gib) < 0.25,
		t0 = qbi::cvar_hget(G->cvarh_vr_embed_probe_gibctl) > 0.5f && qbi::cvar_hget(G->cvarh_vr_embed_probe_gib) < 0.25f;
		// sprintf("the hand on a skewered gib is drawn on it: %.2f cm off where it took hold (its controller up to %.1f)", cvar_hget(cvarh_vr_embed_probe_gib), cvar_hget(
		t4 = qbi::cvar_hget(G->cvarh_vr_embed_probe_gib);
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed_probe_gibctl);
		QBUILTIN(qb::sprintf, QSTR(59426, "the hand on a skewered gib is drawn on it: %.2f cm off where..."), t4, F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// cvar_set("vr_embed", "1");
		QBUILTIN(qb::cvar_set, QSTR(51991, "vr_embed"), QSTR(54853, "1"));
		// localcmd("-grabmain\nvr_embed_probe \"\"\n");
		QBUILTIN(qb::localcmd, QSTR(59427, "-grabmain\nvr_embed_probe \"\"\n"));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
		// vr_et_on = 0;
		G->vr_et_on = 0.0f;
	}
	// };
s293652:
}

// vr_embed_test.qc:3590
int VR_ETW_Blade (int xBody)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ETW_Blade, 1);
	const Ent self = game::self ();
	int b;
	// entity b = spawn();
	b = QBUILTINI(qb::spawn);
	// b.vr_stick_kind = AXESTICK_MONSTERBOX;
	Ent (b).set (&qfields::vr_stick_kind, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// b.vr_stick_ent = xBody;
	Ent (b).set (&qfields::vr_stick_ent, Ent (xBody));
	// b.vr_stick_at = VR_ET_Chest(xBody);
	QSETV(OFS_RETURN, qc::VR_ET_Chest(xBody));
	Ent (b).set (&qfields::vr_stick_at, QV(OFS_RETURN));
	// b.vr_stick_dir = normalize(b.vr_stick_at - (self.origin + '0 0 22'));
	QSETV(OFS_RETURN, qbi::normalize(E(b)->vr_stick_at - (self->origin + glm::vec3(0.0f, 0.0f, 22.0f))));
	Ent (b).set (&qfields::vr_stick_dir, QV(OFS_RETURN));
	// return b;
	return b;
}

// vr_embed_test.qc:3600
void VR_ETW_Step ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ETW_Step, 3);
	float t, most, cm, was, t0, t1;
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// float most = cvar_hget(cvarh_vr_gore_streams_time) * 1.25;
	most = qbi::cvar_hget(G->cvarh_vr_gore_streams_time) * 1.25f;
	// if(vr_et_w != world && vr_et_s != 4 && vr_et_s != 6)
	t0 = (G->vr_et_w != G->world) && (G->vr_et_s != 4.0f);
	if (t0 && (G->vr_et_s != 6.0f))
	{
		// VR_AxeStick_WoundRun(vr_et_w);
		qc::VR_AxeStick_WoundRun(G->vr_et_w.ofs ());
	}
	// if(vr_et_s == 0)
	if (G->vr_et_s == 0.0f)
	{
		// vr_et_m = VR_ET_Grunt(72);
		G->vr_et_m = Ent (qc::VR_ET_Grunt(72.0f));
		// VR_ET_To(1);
		qc::VR_ET_To(1.0f);
		// };
		return;
	}
	// else if(vr_et_s == 1 && t > 0.1)
	if ((G->vr_et_s == 1.0f) && (t > 0.100000001f))
	{
		// vr_et_w = VR_ETW_Blade(vr_et_m);
		G->vr_et_w = Ent (qc::VR_ETW_Blade(G->vr_et_m.ofs ()));
		// VR_ET_To(2);
		qc::VR_ET_To(2.0f);
		// };
		return;
	}
	// else if(vr_et_s == 2 && t > 0.2)
	t1 = t > 0.200000003f;
	if ((G->vr_et_s == 2.0f) && t1)
	{
		// VR_Test_Check(bladewoundage(vr_et_w) > 0, sprintf("the wound runs its stream (for %.2f s, %g words)", bladewoundage(vr_et_w), vr_embed_woundruns));
		t0 = QBUILTINF(qb::bladewoundage, G->vr_et_w) > 0.0f;
		QBUILTIN(qb::bladewoundage, G->vr_et_w);
		QBUILTIN(qb::sprintf, QSTR(59428, "the wound runs its stream (for %.2f s, %g words)"), F(OFS_RETURN), G->vr_embed_woundruns);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// float cm = 0.01 * VRMetersToUnits();
		cm = 0.00999999978f * qc::VRMetersToUnits();
		// float was = vr_embed_slidebloods;
		was = G->vr_embed_slidebloods;
		// VR_Embed_SlideFlesh(vr_et_w, cm, cm); // (a cm: short of a step)
		qc::VR_Embed_SlideFlesh(G->vr_et_w.ofs (), cm, cm);
		// VR_Test_Check(vr_embed_slidebloods == was, "a slide short of its step spurts nothing");
		qc::VR_Test_Check(float(G->vr_embed_slidebloods == was), QSTR(59429, "a slide short of its step spurts nothing"));
		// VR_Embed_SlideFlesh(vr_et_w, cvar_hget(cvarh_vr_embed_slide_sound_cm) * cm, cm);
		t0 = qbi::cvar_hget(G->cvarh_vr_embed_slide_sound_cm) * cm;
		qc::VR_Embed_SlideFlesh(G->vr_et_w.ofs (), t0, cm);
		// VR_Test_Check(vr_embed_slidebloods == was + 1, "a step going in spurts blood");
		qc::VR_Test_Check(float(G->vr_embed_slidebloods == (was + 1.0f)), QSTR(59430, "a step going in spurts blood"));
		// VR_Embed_SlideFlesh(vr_et_w, cvar_hget(cvarh_vr_embed_slide_sound_cm) * -cm, cm);
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed_slide_sound_cm);
		qc::VR_Embed_SlideFlesh(G->vr_et_w.ofs (), F(OFS_RETURN) * (0.0f - cm), cm);
		// VR_Test_Check(vr_embed_slidebloods == was + 2, "a step coming out spurts blood");
		qc::VR_Test_Check(float(G->vr_embed_slidebloods == (was + 2.0f)), QSTR(59431, "a step coming out spurts blood"));
		// VR_ET_To(3);
		qc::VR_ET_To(3.0f);
		// };
		return;
	}
	// else if(vr_et_s == 3 && t > most + 0.2)
	t0 = G->vr_et_s == 3.0f;
	if (QI(t0))
	{
		t1 = t > (most + 0.200000003f);
	}
	if (t0 && t1)
	{
		// VR_Test_Check(bladewoundage(vr_et_w) > most, sprintf("it outlasts any timed one (pouring %.1f s; those at most %.1f s)", bladewoundage(vr_et_w), most));
		t0 = QBUILTINF(qb::bladewoundage, G->vr_et_w) > most;
		QBUILTIN(qb::bladewoundage, G->vr_et_w);
		QBUILTIN(qb::sprintf, QSTR(59082, "it outlasts any timed one (pouring %.1f s; those at most %.1..."), F(OFS_RETURN), most);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_AxeStick_Free(vr_et_w, '0 0 0');
		qc::VR_AxeStick_Free(G->vr_et_w.ofs (), glm::vec3(0.0f, 0.0f, 0.0f));
		// VR_ET_To(4);
		qc::VR_ET_To(4.0f);
		// };
		return;
	}
	// else if(vr_et_s == 4 && t > 0.1)
	if ((G->vr_et_s == 4.0f) && (t > 0.100000001f))
	{
		// VR_Test_Check(bladewoundage(vr_et_w) == 0, sprintf("the blade out, it stops (%.2f s)", bladewoundage(vr_et_w)));
		t0 = QBUILTINF(qb::bladewoundage, G->vr_et_w) == 0.0f;
		QBUILTIN(qb::bladewoundage, G->vr_et_w);
		QBUILTIN(qb::sprintf, QSTR(59083, "the blade out, it stops (%.2f s)"), F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// remove(vr_et_w);
		QBUILTIN(qb::remove, G->vr_et_w);
		// vr_et_w = VR_ETW_Blade(vr_et_m);
		G->vr_et_w = Ent (qc::VR_ETW_Blade(G->vr_et_m.ofs ()));
		// VR_ET_To(5);
		qc::VR_ET_To(5.0f);
		// };
		return;
	}
	// else if(vr_et_s == 5 && t > 0.2)
	if ((G->vr_et_s == 5.0f) && (t > 0.200000003f))
	{
		// VR_Test_Check(bladewoundage(vr_et_w) > 0, "in again: it runs again");
		qc::VR_Test_Check(float(QBUILTINF(qb::bladewoundage, G->vr_et_w) > 0.0f), QSTR(59432, "in again: it runs again"));
		// remove(vr_et_w); // (no word: into the hand)
		QBUILTIN(qb::remove, G->vr_et_w);
		// VR_ET_To(6);
		qc::VR_ET_To(6.0f);
		// };
		return;
	}
	// else if(vr_et_s == 6 && t > 0.1)
	if ((G->vr_et_s == 6.0f) && (t > 0.100000001f))
	{
		// VR_Test_Check(bladewoundage(vr_et_w) == 0, sprintf("the blade removed, it stops (%.2f s)", bladewoundage(vr_et_w)));
		t0 = QBUILTINF(qb::bladewoundage, G->vr_et_w) == 0.0f;
		QBUILTIN(qb::bladewoundage, G->vr_et_w);
		QBUILTIN(qb::sprintf, QSTR(59433, "the blade removed, it stops (%.2f s)"), F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// vr_et_w = VR_ETW_Blade(vr_et_m);
		G->vr_et_w = Ent (qc::VR_ETW_Blade(G->vr_et_m.ofs ()));
		// VR_ET_To(7);
		qc::VR_ET_To(7.0f);
		// };
		return;
	}
	// else if(vr_et_s == 7 && t > 0.2)
	if ((G->vr_et_s == 7.0f) && (t > 0.200000003f))
	{
		// VR_Test_Check(bladewoundage(vr_et_w) > 0, "in again: it runs again");
		qc::VR_Test_Check(float(QBUILTINF(qb::bladewoundage, G->vr_et_w) > 0.0f), QSTR(59432, "in again: it runs again"));
		// vr_et_m.health = 1;
		Ent (G->vr_et_m).set (&qfields::health, 1.0f);
		// T_Damage(vr_et_m, self, self, 2);
		qc::T_Damage(G->vr_et_m.ofs (), G->self.ofs (), G->self.ofs (), 2.0f);
		// VR_ET_To(8);
		qc::VR_ET_To(8.0f);
		// };
		return;
	}
	// else if(vr_et_s == 8 && t > 0.1)
	if ((G->vr_et_s == 8.0f) && (t > 0.100000001f))
	{
		// VR_Test_Check(bladewoundage(vr_et_w) == 0, sprintf("the body dead, it stops though the blade is still in (%.2f s)", bladewoundage(vr_et_w)));
		t0 = QBUILTINF(qb::bladewoundage, G->vr_et_w) == 0.0f;
		QBUILTIN(qb::bladewoundage, G->vr_et_w);
		QBUILTIN(qb::sprintf, QSTR(59434, "the body dead, it stops though the blade is still in (%.2f s..."), F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// remove(vr_et_w);
		QBUILTIN(qb::remove, G->vr_et_w);
		// vr_et_w = world;
		G->vr_et_w = G->world;
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
		// vr_et_on = 0;
		G->vr_et_on = 0.0f;
	}
	// };
}

// vr_embed_test.qc:3682
void VR_EF_Pull (int w, float xBack, float xFor)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EF_Pull, 11);
	const Ent self = game::self ();
	glm::vec3 v4;
	// vr_ef_hand = VRGetHandPos(cVR_MainHand) - w.vr_stick_dir * xBack;
	v4 = (self->handpos * 1.0f) + (self->offhandpos * 0.0f);
	G->vr_ef_hand = v4 - (E(w)->vr_stick_dir * xBack);
	// VR_EH_HandTo(vr_ef_hand, xFor);
	qc::VR_EH_HandTo(G->vr_ef_hand, xFor);
	// };
}

// vr_embed_test.qc:3688
void VR_EF_Step ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EF_Step, 3);
	float t1 = F(77516); // (read before written on a path: the VM's slot)
	float t3 = F(77518); // (read before written on a path: the VM's slot)
	float t, cm, ternary, step, ternary_77505, axe, ternary_77507, ternary_77508, most, ternary_77510, lean, rose, went, t0, t4, t6, t7, t9;
	int p, w, ternary_77512;
	glm::vec3 v3, v6, v7, v9, v10, v12, v13, v16;
	// entity p = self;
	p = G->self.ofs ();
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// float cm = 0.01 * VRMetersToUnits();
	cm = 0.00999999978f * qc::VRMetersToUnits();
	// entity w = VR_EH_Blade();
	w = qc::VR_EH_Blade();
	// if(vr_et_m != world && vr_et_m.health > 0)
	t0 = G->vr_et_m != G->world;
	if (QI(t0))
	{
		t1 = E(G->vr_et_m)->health > 0.0f;
	}
	if (t0 && t1)
	{
		// vr_et_m.nextthink = time + 0.5;
		Ent (G->vr_et_m).set (&qfields::nextthink, G->time + 0.5f);
		// vr_et_m.velocity = '0 0 0';
		Ent (G->vr_et_m).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	// if(vr_et_case == 0)
	if (G->vr_et_case == 0.0f)
	{
		// VR_Test_Check(cvar_hget(cvarh_vr_embed_hold_axe_tug) == 20, sprintf("the axe's tug out is 20 cm by default (%g)", cvar_hget(cvarh_vr_embed_hold_axe_tug)));
		t0 = qbi::cvar_hget(G->cvarh_vr_embed_hold_axe_tug) == 20.0f;
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed_hold_axe_tug);
		QBUILTIN(qb::sprintf, QSTR(59435, "the axe's tug out is 20 cm by default (%g)"), F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check(cvar_hget(cvarh_vr_ghost_hands_ignore_embed) == 1, "no ghost on stuck blades is on by default");
		qc::VR_Test_Check(float(qbi::cvar_hget(G->cvarh_vr_ghost_hands_ignore_embed) == 1.0f), QSTR(59436, "no ghost on stuck blades is on by default"));
		// VR_EH_NextCase();
		qc::VR_EH_NextCase();
		// return;
		return;
	}
	// if(vr_et_case == 3 || vr_et_case == 4)
	t1 = G->vr_et_case == 4.0f;
	if ((G->vr_et_case == 3.0f) || t1)
	{
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// if(VR_EH_Blow(WID_AXE, 7, 0, TRUE, t))
			t0 = qc::VR_EH_Blow(2.0f, 7.0f, 0.0f, G->TRUE_, t) != 0.0f;
			if (QI(t0))
			{
				// VR_Test_Check(w != world, sprintf("case %g: the axe stays in (hand kind %g, hold %g)", vr_et_case, VR_Hand_Kind(self, cVR_MainHand), VR_HOLD_EMBED));
				t0 = w != G->world.ofs ();
				if (I(616))
				{
					ternary = E(G->self)->vr_hold_kind_off;
				}
				else
				{
					ternary = E(G->self)->vr_hold_kind_main;
				}
				QBUILTIN(qb::sprintf, QSTR(59437, "case %g: the axe stays in (hand kind %g, hold %g)"), G->vr_et_case, ternary, G->IID_WETSUIT_);
				qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
				// if(w == world)
				if (w == G->world.ofs ())
				{
					// VR_EH_NextCase();
					qc::VR_EH_NextCase();
					// return;
					return;
				}
				// vr_et_w = w;
				G->vr_et_w = Ent (w);
				// vr_ef_max = 0;
				G->vr_ef_max = 0.0f;
				// cvar_set("vr_embed_probe", "reset");
				QBUILTIN(qb::cvar_set, QSTR(59351, "vr_embed_probe"), QSTR(59352, "reset"));
				// vr_ef_hand = VRGetHandPos(cVR_MainHand);
				G->vr_ef_hand = (E(G->self)->handpos * 1.0f) + (E(G->self)->offhandpos * 0.0f);
				// vr_ef_at = vr_ef_hand - w.vr_stick_dir * (w.vr_stick_depth + cvar_hget(cvarh_vr_embed_hold_axe_stick) * cm + 30 * cm + max(0, w.vr_hold_err)); // (the hand may 
				v3 = E(w)->vr_stick_dir;
				t0 = E(w)->vr_stick_depth;
				t1 = qbi::cvar_hget(G->cvarh_vr_embed_hold_axe_stick) * cm;
				t0 = t0 + t1;
				t0 = t0 + (30.0f * cm);
				t0 = t0 + qbi::max_(0.0f, E(w)->vr_hold_err);
				G->vr_ef_at = G->vr_ef_hand - (v3 * t0);
				// localcmd("vr_mock_hand_glide 0\n");
				QBUILTIN(qb::localcmd, QSTR(59417, "vr_mock_hand_glide 0\n"));
				// VR_ET_To(10);
				qc::VR_ET_To(10.0f);
			}
			// return;
			return;
		}
		// vr_ef_max = max(vr_ef_max, vr_et_w.vr_stick_shake);
		G->vr_ef_max = qbi::max_(G->vr_ef_max, E(G->vr_et_w)->vr_stick_shake);
		// if(vr_et_s == 10 && vlen(vr_ef_at - vr_ef_hand) > 0.01)
		t0 = G->vr_et_s == 10.0f;
		if (QI(t0))
		{
			t1 = qbi::vlen(G->vr_ef_at - G->vr_ef_hand) > 0.00999999978f;
		}
		if (t0 && t1)
		{
			// float step = (vr_et_case == 3 ? 0.3 : 2) * VRMetersToUnits() * frametime;
			if (G->vr_et_case == 3.0f)
			{
				ternary_77505 = 0.300000012f;
			}
			else
			{
				ternary_77505 = 2.0f;
			}
			t0 = ternary_77505 * qc::VRMetersToUnits();
			step = t0 * G->frametime;
			// vr_ef_hand = vr_ef_hand + normalize(vr_ef_at - vr_ef_hand) * min(step, vlen(vr_ef_at - vr_ef_hand));
			QSETV(OFS_RETURN, qbi::normalize(G->vr_ef_at - G->vr_ef_hand));
			v3 = QV(OFS_RETURN);
			v3 = v3 * qbi::min_(step, qbi::vlen(G->vr_ef_at - G->vr_ef_hand));
			G->vr_ef_hand = G->vr_ef_hand + v3;
			// localcmd(sprintf("vr_mock_hand_to main %v\n", vr_ef_hand));
			QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(58884, "vr_mock_hand_to main %v\n"), G->vr_ef_hand));
		}
		// if(vr_et_s == 10 && (VR_EH_Blade() == world || t > 4))
		t0 = G->vr_et_s == 10.0f;
		if (QI(t0))
		{
			I(OFS_RETURN) = qc::VR_EH_Blade();
			t1 = (I(OFS_RETURN) == G->world.ofs ()) || (t > 4.0f);
		}
		if (t0 && t1)
		{
			// if(vr_et_case == 3)
			if (G->vr_et_case == 3.0f)
			{
				// VR_Test_Check(VR_EH_Blade() == world && VR_AxeStick_IsStuck(vr_et_w) && VRGetEntWeapon(p, cVR_MainHand) != WID_AXE,
				I(OFS_RETURN) = qc::VR_EH_Blade();
				t0 = I(OFS_RETURN) == G->world.ofs () && qc::VR_AxeStick_IsStuck(G->vr_et_w.ofs ());
				if (QI(t0))
				{
					t1 = E(p)->weapon;
					t3 = (t1 + (E(p)->weapon2 * 0.0f)) != 2.0f;
				}
				t0 = t0 && t3;
				// sprintf("a gentle tug (%.2f m/s) past the distance: the hand comes off, the axe stays (stuck %g, holds %g)", vr_et_w.vr_hold_tugv, VR_AxeStick_IsStuck(vr_et_w),
				t3 = qc::VR_AxeStick_IsStuck(G->vr_et_w.ofs ());
				t4 = E(p)->weapon;
				QBUILTIN(qb::sprintf, QSTR(59438, "a gentle tug (%.2f m/s) past the distance: the hand comes of..."), E(G->vr_et_w)->vr_hold_tugv, t3, t4 + (E(p)->weapon2 * 0.0f));
				qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
				// VR_Test_Check(vr_ef_max > 0.3, sprintf("it shook nearing the tug (most %.2f)", vr_ef_max));
				t0 = G->vr_ef_max > 0.300000012f;
				QBUILTIN(qb::sprintf, QSTR(59439, "it shook nearing the tug (most %.2f)"), G->vr_ef_max);
				qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
				// VR_EH_NextCase();
				qc::VR_EH_NextCase();
				// return;
				return;
			}
			// VR_Test_Check(VRGetEntWeapon(p, cVR_MainHand) == WID_AXE, sprintf("a hard tug: in the hand (holds %g)", VRGetEntWeapon(p, cVR_MainHand)));
			t0 = E(p)->weapon;
			t6 = (t0 + (E(p)->weapon2 * 0.0f)) == 2.0f;
			t7 = E(p)->weapon;
			QBUILTIN(qb::sprintf, QSTR(59440, "a hard tug: in the hand (holds %g)"), t7 + (E(p)->weapon2 * 0.0f));
			qc::VR_Test_Check(t6, QI(F(OFS_RETURN)));
			// VR_ET_To(11);
			qc::VR_ET_To(11.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 11 && t > 0.5)
		t9 = t > 0.5f;
		if ((G->vr_et_s == 11.0f) && t9)
		{
			// VR_Test_Check(cvar_hget(cvarh_vr_embed_probe_on) > 0 && cvar_hget(cvarh_vr_embed_probe_step) < 3,
			t6 = qbi::cvar_hget(G->cvarh_vr_embed_probe_on) > 0.0f && qbi::cvar_hget(G->cvarh_vr_embed_probe_step) < 3.0f;
			// sprintf("out into the hand eased: the drawn hand's offset moves %.2f cm a frame at most (under 3; %g frames on it)", cvar_hget(cvarh_vr_embed_probe_step), cvar_
			t9 = qbi::cvar_hget(G->cvarh_vr_embed_probe_step);
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed_probe_on);
			QBUILTIN(qb::sprintf, QSTR(59441, "out into the hand eased: the drawn hand's offset moves %.2f ..."), t9, F(OFS_RETURN));
			qc::VR_Test_Check(t6, QI(F(OFS_RETURN)));
			// VR_EH_NextCase();
			qc::VR_EH_NextCase();
		}
		// return;
		return;
	}
	// if(vr_et_case == 1 || vr_et_case == 2)
	t9 = G->vr_et_case == 2.0f;
	if ((G->vr_et_case == 1.0f) || t9)
	{
		// float axe = vr_et_case == 2;
		axe = G->vr_et_case == 2.0f;
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// if(VR_EH_Blow(axe ? WID_AXE : WID_SWORD, axe ? 7 : 6, 0, axe, t))
			if (axe != 0.0f)
			{
				ternary_77507 = 2.0f;
			}
			else
			{
				ternary_77507 = 13.0f;
			}
			if (axe != 0.0f)
			{
				ternary_77508 = 7.0f;
			}
			else
			{
				ternary_77508 = 6.0f;
			}
			t6 = qc::VR_EH_Blow(ternary_77507, ternary_77508, 0.0f, axe, t) != 0.0f;
			if (QI(t6))
			{
				// VR_Test_Check(w != world, sprintf("case %g: it stays in", vr_et_case));
				t6 = w != G->world.ofs ();
				QBUILTIN(qb::sprintf, QSTR(59442, "case %g: it stays in"), G->vr_et_case);
				qc::VR_Test_Check(t6, QI(F(OFS_RETURN)));
				// if(w == world)
				if (w == G->world.ofs ())
				{
					// VR_EH_NextCase();
					qc::VR_EH_NextCase();
					// return;
					return;
				}
				// vr_et_w = w;
				G->vr_et_w = Ent (w);
				// VR_ET_To(20);
				qc::VR_ET_To(20.0f);
			}
			// return;
			return;
		}
		// if(vr_et_s == 20 && vr_et_w.vr_stick_goal == 0 && t > 0.2)
		t6 = G->vr_et_s == 20.0f && E(G->vr_et_w)->vr_stick_goal == 0.0f;
		if (t6 && (t > 0.200000003f))
		{
			// localcmd(sprintf("vr_mock_hand_aim main %v\n", VRGetHandPos(cVR_MainHand) + VR_AxeStick_Turn(vr_eh_aim, '0 0 1', 25) * 8000));
			v7 = (E(G->self)->handpos * 1.0f) + (E(G->self)->offhandpos * 0.0f);
			v6 = qc::VR_AxeStick_Turn(G->vr_eh_aim, glm::vec3(0.0f, 0.0f, 1.0f), 25.0f) * 8000.0f;
			QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(59146, "vr_mock_hand_aim main %v\n"), v7 + v6));
			// VR_ET_To(10);
			qc::VR_ET_To(10.0f);
		}
		// float most = axe ? cvar_hget(cvarh_vr_embed_lean_axe) : cvar_hget(cvarh_vr_embed_lean_sword);
		if (axe != 0.0f)
		{
			t6 = qbi::cvar_hget(G->cvarh_vr_embed_lean_axe);
			ternary_77510 = t6;
		}
		else
		{
			ternary_77510 = qbi::cvar_hget(G->cvarh_vr_embed_lean_sword);
		}
		most = ternary_77510;
		// if(vr_et_s == 10 && t > 0.5)
		t9 = t > 0.5f;
		if ((G->vr_et_s == 10.0f) && t9)
		{
			// float lean = vlen(vr_et_w.vr_stick_lean);
			lean = qbi::vlen(E(G->vr_et_w)->vr_stick_lean);
			// VR_Test_Check(w == vr_et_w && lean > most * 0.7 && lean <= most + 0.01,
			t6 = w == G->vr_et_w.ofs ();
			if (QI(t6))
			{
				t9 = lean > (most * 0.699999988f);
			}
			t6 = (t6 && t9) && lean <= (most + 0.00999999978f);
			// sprintf("%s turns with the hand by its leeway: %.1f deg of %.1f (the hand turned 25)", axe ? "an axe" : "a sword", lean, most));
			if (axe != 0.0f)
			{
				ternary_77512 = QSTR(59444, "an axe");
			}
			else
			{
				ternary_77512 = QSTR(59445, "a sword");
			}
			QBUILTIN(qb::sprintf, QSTR(59443, "%s turns with the hand by its leeway: %.1f deg of %.1f (the ..."), ternary_77512, lean, most);
			qc::VR_Test_Check(t6, QI(F(OFS_RETURN)));
			// if(axe)
			if (axe != 0.0f)
			{
				// VR_EH_NextCase();
				qc::VR_EH_NextCase();
				// return;
				return;
			}
			// localcmd("vr_ghost_hands 1\nvr_ghost_hands_fade_from 0\nvr_ghost_hands_fade_range 0.1\n");
			QBUILTIN(qb::localcmd, QSTR(59446, "vr_ghost_hands 1\nvr_ghost_hands_fade_from 0\nvr_ghost_hands_f..."));
			// VR_EH_HandTo(VRGetHandPos(cVR_MainHand) + VR_AxeStick_Turn(vr_eh_fw, '0 0 1', 90) * 3, 0);
			v10 = (E(G->self)->handpos * 1.0f) + (E(G->self)->offhandpos * 0.0f);
			v9 = qc::VR_AxeStick_Turn(G->vr_eh_fw, glm::vec3(0.0f, 0.0f, 1.0f), 90.0f) * 3.0f;
			qc::VR_EH_HandTo(v10 + v9, 0.0f);
			// cvar_set("vr_embed_probe", "reset");
			QBUILTIN(qb::cvar_set, QSTR(59351, "vr_embed_probe"), QSTR(59352, "reset"));
			// VR_ET_To(11);
			qc::VR_ET_To(11.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 11 && t > 0.3)
		t9 = t > 0.300000012f;
		if ((G->vr_et_s == 11.0f) && t9)
		{
			// VR_Test_Check(w == vr_et_w && cvar_hget(cvarh_vr_embed_probe_ghost) < 0.02, sprintf("on a blade, off its controller: no ghost (%.3f)", cvar_hget(cvarh_vr_embed_
			t6 = w == G->vr_et_w.ofs () && qbi::cvar_hget(G->cvarh_vr_embed_probe_ghost) < 0.0199999996f;
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed_probe_ghost);
			QBUILTIN(qb::sprintf, QSTR(59447, "on a blade, off its controller: no ghost (%.3f)"), F(OFS_RETURN));
			qc::VR_Test_Check(t6, QI(F(OFS_RETURN)));
			// cvar_set("vr_ghost_hands_ignore_embed", "0");
			QBUILTIN(qb::cvar_set, QSTR(52326, "vr_ghost_hands_ignore_embed"), QSTR(53525, "0"));
			// cvar_set("vr_embed_probe", "reset");
			QBUILTIN(qb::cvar_set, QSTR(59351, "vr_embed_probe"), QSTR(59352, "reset"));
			// VR_ET_To(12);
			qc::VR_ET_To(12.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 12 && t > 0.3)
		if ((G->vr_et_s == 12.0f) && (t > 0.300000012f))
		{
			// VR_Test_Check(cvar_hget(cvarh_vr_embed_probe_ghost) >= 0.02, sprintf("No Ghost on Stuck Blades off: it shows (%.3f)", cvar_hget(cvarh_vr_embed_probe_ghost)));
			t6 = qbi::cvar_hget(G->cvarh_vr_embed_probe_ghost) >= 0.0199999996f;
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed_probe_ghost);
			QBUILTIN(qb::sprintf, QSTR(59448, "No Ghost on Stuck Blades off: it shows (%.3f)"), F(OFS_RETURN));
			qc::VR_Test_Check(t6, QI(F(OFS_RETURN)));
			// localcmd("vr_ghost_hands_ignore_embed 1\nvr_ghost_hands 0\n");
			QBUILTIN(qb::localcmd, QSTR(59449, "vr_ghost_hands_ignore_embed 1\nvr_ghost_hands 0\n"));
			// vr_ef_hand = VRGetEntHandPos(p, cVR_MainHand) + VR_AxeStick_Turn(vr_eh_fw, '0 0 1', 90) * 20 * cm;
			v13 = (E(p)->handpos * 1.0f) + (E(p)->offhandpos * 0.0f);
			v12 = qc::VR_AxeStick_Turn(G->vr_eh_fw, glm::vec3(0.0f, 0.0f, 1.0f), 90.0f) * 20.0f;
			G->vr_ef_hand = v13 + (v12 * cm);
			// localcmd(sprintf("vr_mock_hand_to off %v\n", vr_ef_hand));
			QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(59450, "vr_mock_hand_to off %v\n"), G->vr_ef_hand));
			// VR_ET_To(13);
			qc::VR_ET_To(13.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 13 && t > 0.2)
		if ((G->vr_et_s == 13.0f) && (t > 0.200000003f))
		{
			// VR_Embed_TakeHand(vr_et_w, p, cVR_OffHand);
			qc::VR_Embed_TakeHand(G->vr_et_w.ofs (), p, G->cVR_OffHand);
			// cvar_set("vr_embed_probe", "reset");
			QBUILTIN(qb::cvar_set, QSTR(59351, "vr_embed_probe"), QSTR(59352, "reset"));
			// VR_ET_To(14);
			qc::VR_ET_To(14.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 14 && t > 0.3)
		t9 = t > 0.300000012f;
		if ((G->vr_et_s == 14.0f) && t9)
		{
			// VR_Test_Check(vr_et_w.vr_hold_hands == 3 && cvar_hget(cvarh_vr_embed_probe_spot) >= 0 && cvar_hget(cvarh_vr_embed_probe_spot) < 6,
			t6 = E(G->vr_et_w)->vr_hold_hands == 3.0f;
			if (QI(t6))
			{
				t9 = qbi::cvar_hget(G->cvarh_vr_embed_probe_spot) >= 0.0f;
			}
			t6 = t6 && t9;
			if (QI(t6))
			{
				t9 = qbi::cvar_hget(G->cvarh_vr_embed_probe_spot) < 6.0f;
			}
			t6 = t6 && t9;
			// sprintf("the second hand 20 cm off is drawn on its grip hotspot: %.1f cm from it (hands %g)", cvar_hget(cvarh_vr_embed_probe_spot), vr_et_w.vr_hold_hands));
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed_probe_spot);
			QBUILTIN(qb::sprintf, QSTR(59451, "the second hand 20 cm off is drawn on its grip hotspot: %.1f..."), F(OFS_RETURN), E(G->vr_et_w)->vr_hold_hands);
			qc::VR_Test_Check(t6, QI(F(OFS_RETURN)));
			// VR_Embed_DropHand(vr_et_w, cVR_OffHand, "test");
			qc::VR_Embed_DropHand(G->vr_et_w.ofs (), G->cVR_OffHand, QSTR(54850, "test"));
			// setorigin(p, p.origin - vr_eh_fw * 26);
			QBUILTIN(qb::setorigin, p, E(p)->origin - (G->vr_eh_fw * 26.0f));
			// VR_EH_HandTo(VRGetHandPos(cVR_MainHand) - vr_eh_fw * 26, 0);
			v16 = (E(G->self)->handpos * 1.0f) + (E(G->self)->offhandpos * 0.0f);
			qc::VR_EH_HandTo(v16 - (G->vr_eh_fw * 26.0f), 0.0f);
			// vr_ef_max = 0;
			G->vr_ef_max = 0.0f;
			// VR_ET_To(15);
			qc::VR_ET_To(15.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 15)
		if (G->vr_et_s == 15.0f)
		{
			// vr_ef_max = max(vr_ef_max, p.vr_embed_armgap_y);
			G->vr_ef_max = qbi::max_(G->vr_ef_max, E(p)->vr_embed_armgap.y);
			// if(VR_EH_Blade() == world || t > 1)
			I(OFS_RETURN) = qc::VR_EH_Blade();
			t9 = t > 1.0f;
			if ((I(OFS_RETURN) == G->world.ofs ()) || t9)
			{
				// VR_Test_Check(VR_EH_Blade() == world && vr_ef_max > cvar_hget(cvarh_vr_embed_arm_letgo),
				I(OFS_RETURN) = qc::VR_EH_Blade();
				t6 = I(OFS_RETURN) == G->world.ofs () && G->vr_ef_max > qbi::cvar_hget(G->cvarh_vr_embed_arm_letgo);
				// sprintf("past the arm's stretch it lets go: %.1f cm past it (Let Go Past %.1f), let go %g", vr_ef_max, cvar_hget(cvarh_vr_embed_arm_letgo), VR_EH_Blade() == wor
				t9 = qbi::cvar_hget(G->cvarh_vr_embed_arm_letgo);
				I(OFS_RETURN) = qc::VR_EH_Blade();
				QBUILTIN(qb::sprintf, QSTR(59452, "past the arm's stretch it lets go: %.1f cm past it (Let Go P..."), G->vr_ef_max, t9, float(I(OFS_RETURN) == G->world.ofs ()));
				qc::VR_Test_Check(t6, QI(F(OFS_RETURN)));
				// VR_EH_NextCase();
				qc::VR_EH_NextCase();
			}
			// return;
		}
		return;
	}
	// if(vr_et_case == 5)
	if (G->vr_et_case == 5.0f)
	{
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// if(VR_EH_Blow(WID_SWORD, 7, 0, FALSE, t))
			t6 = qc::VR_EH_Blow(13.0f, 7.0f, 0.0f, G->cVR_OffHand, t) != 0.0f;
			if (QI(t6))
			{
				// VR_Test_Check(w != world, "case 5: it stays in");
				qc::VR_Test_Check(float(w != G->world.ofs ()), QSTR(59453, "case 5: it stays in"));
				// if(w == world)
				if (w == G->world.ofs ())
				{
					// VR_EH_NextCase();
					qc::VR_EH_NextCase();
					// return;
					return;
				}
				// vr_et_w = w;
				G->vr_et_w = Ent (w);
				// vr_et_m.health = 1;
				Ent (G->vr_et_m).set (&qfields::health, 1.0f);
				// T_Damage(vr_et_m, p, p, 2);
				qc::T_Damage(G->vr_et_m.ofs (), p, p, 2.0f);
				// VR_ET_To(10);
				qc::VR_ET_To(10.0f);
			}
			// return;
			return;
		}
		// if(vr_et_s == 10 && t > 1)
		t9 = t > 1.0f;
		if ((G->vr_et_s == 10.0f) && t9)
		{
			// vr_ef_at = vr_et_w.vr_stick_at;
			G->vr_ef_at = E(G->vr_et_w)->vr_stick_at;
			// vr_ef_max = ragdolltug(vr_et_m, p, cVR_MainHand, 15);
			G->vr_ef_max = qc::ragdolltug(G->vr_et_m.ofs (), p, G->TRUE_, 15.0f, QV(OFS_PARM4), F(OFS_PARM5), F(OFS_PARM6));
			// localcmd("tune vr_embed_arm_letgo 1000\n");
			QBUILTIN(qb::localcmd, QSTR(59454, "tune vr_embed_arm_letgo 1000\n"));
			// VR_EH_HandTo(VRGetHandPos(cVR_MainHand) + '0 0 30', 2);
			qc::VR_EH_HandTo(((E(G->self)->handpos * 1.0f) + (E(G->self)->offhandpos * 0.0f)) + glm::vec3(0.0f, 0.0f, 30.0f), 2.0f);
			// VR_ET_To(11);
			qc::VR_ET_To(11.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 11 && (w == world || t > 2.8))
		t6 = G->vr_et_s == 11.0f;
		if (QI(t6))
		{
			t9 = (w == G->world.ofs ()) || (t > 2.79999995f);
		}
		if (t6 && t9)
		{
			// float rose = vr_et_w.vr_stick_at_z - vr_ef_at_z;
			rose = E(G->vr_et_w)->vr_stick_at.z - G->vr_ef_at.z;
			// VR_Test_Check(w != world && vr_ef_max > 0 && rose >= 15,
			t6 = (w != G->world.ofs ()) && (G->vr_ef_max > 0.0f);
			t6 = t6 && (rose >= 15.0f);
			// sprintf("a dead body on a sword (%.0f kg) lifted with the hand: the wound rose %.1f of 30 units (held %g)", vr_ef_max, rose, w != world));
			QBUILTIN(qb::sprintf, QSTR(59455, "a dead body on a sword (%.0f kg) lifted with the hand: the w..."), G->vr_ef_max, rose, float(w != G->world.ofs ()));
			qc::VR_Test_Check(t6, QI(F(OFS_RETURN)));
			// localcmd("tune_reset vr_embed_arm_letgo\n");
			QBUILTIN(qb::localcmd, QSTR(59456, "tune_reset vr_embed_arm_letgo\n"));
			// VR_EH_NextCase();
			qc::VR_EH_NextCase();
		}
		// return;
		return;
	}
	// if(vr_et_case == 6)
	if (G->vr_et_case == 6.0f)
	{
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// if(VR_EH_Blow(WID_SWORD, 6, 0, FALSE, t))
			t6 = qc::VR_EH_Blow(13.0f, 6.0f, 0.0f, G->cVR_OffHand, t) != 0.0f;
			if (QI(t6))
			{
				// VR_Test_Check(w != world, "case 6: it stays in");
				qc::VR_Test_Check(float(w != G->world.ofs ()), QSTR(59457, "case 6: it stays in"));
				// if(w == world)
				if (w == G->world.ofs ())
				{
					// VR_EH_NextCase();
					qc::VR_EH_NextCase();
					// return;
					return;
				}
				// vr_et_w = w;
				G->vr_et_w = Ent (w);
				// VR_Embed_DropHands(w, "test");
				qc::VR_Embed_DropHands(w, QSTR(54850, "test"));
				// w.vr_stick_slide = w.vr_stick_bladelen - w.vr_stick_depth + 10;
				t6 = (E(w)->vr_stick_bladelen - E(w)->vr_stick_depth) + 10.0f;
				Ent (w).set (&qfields::vr_stick_slide, t6);
				// VR_ET_To(10);
				qc::VR_ET_To(10.0f);
			}
			// return;
			return;
		}
		// if(vr_et_s == 10 && t > 1)
		if ((G->vr_et_s == 10.0f) && (t > 1.0f))
		{
			// VR_Test_Check(vr_et_w.vr_stick_freed > 0, sprintf("its handle in the body is turned out of it (%.1f deg)", vr_et_w.vr_stick_freed));
			t6 = E(G->vr_et_w)->vr_stick_freed > 0.0f;
			QBUILTIN(qb::sprintf, QSTR(59458, "its handle in the body is turned out of it (%.1f deg)"), E(G->vr_et_w)->vr_stick_freed);
			qc::VR_Test_Check(t6, QI(F(OFS_RETURN)));
			// VR_EH_NextCase();
			qc::VR_EH_NextCase();
		}
		// return;
		return;
	}
	// if(vr_et_case == 7)
	if (G->vr_et_case == 7.0f)
	{
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// if(VR_EH_Blow(WID_AXE, 11, 0, TRUE, t))
			t6 = qc::VR_EH_Blow(2.0f, 11.0f, 0.0f, G->TRUE_, t) != 0.0f;
			if (QI(t6))
			{
				// VR_Test_Check(w != world, "case 7: the axe stays in");
				qc::VR_Test_Check(float(w != G->world.ofs ()), QSTR(59459, "case 7: the axe stays in"));
				// if(w == world)
				if (w == G->world.ofs ())
				{
					// VR_EH_NextCase();
					qc::VR_EH_NextCase();
					// return;
					return;
				}
				// vr_et_w = w;
				G->vr_et_w = Ent (w);
				// vr_et_m.health = 1;
				Ent (G->vr_et_m).set (&qfields::health, 1.0f);
				// T_Damage(vr_et_m, p, p, 2);
				qc::T_Damage(G->vr_et_m.ofs (), p, p, 2.0f);
				// VR_ET_To(10);
				qc::VR_ET_To(10.0f);
			}
			// return;
			return;
		}
		// if(vr_et_s == 10 && t > 1)
		t9 = t > 1.0f;
		if ((G->vr_et_s == 10.0f) && t9)
		{
			// vr_ef_at = vr_et_w.vr_stick_at;
			G->vr_ef_at = E(G->vr_et_w)->vr_stick_at;
			// vr_ef_max = 30 / VRMetersToUnits() / 1.5; // (m/s: 30 units in 1.5 s, under the axe's corpse tug speed)
			t6 = 30.0f / qc::VRMetersToUnits();
			G->vr_ef_max = t6 / 1.5f;
			// VR_EF_Pull(vr_et_w, 30, 1.5);
			qc::VR_EF_Pull(G->vr_et_w.ofs (), 30.0f, 1.5f);
			// VR_ET_To(11);
			qc::VR_ET_To(11.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 11 && (w == world || t > 1.7))
		t6 = G->vr_et_s == 11.0f;
		if (QI(t6))
		{
			t9 = (w == G->world.ofs ()) || (t > 1.70000005f);
		}
		if (t6 && t9)
		{
			// float went = vlen(vr_et_w.vr_stick_at - vr_ef_at);
			went = qbi::vlen(E(G->vr_et_w)->vr_stick_at - G->vr_ef_at);
			// VR_Test_Check(w != world && went >= 12,
			t6 = (w != G->world.ofs ()) && (went >= 12.0f);
			// sprintf("a dead body on an axe pulled slowly (%.2f m/s, Tug Speed %g): dragged %.1f of 30 units (held %g)", vr_ef_max, cvar_hget(cvarh_vr_embed_hold_corpse_tug_
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed_hold_corpse_tug_axe);
			QBUILTIN(qb::sprintf, QSTR(59460, "a dead body on an axe pulled slowly (%.2f m/s, Tug Speed %g)..."), G->vr_ef_max, F(OFS_RETURN), went, float(w != G->world.ofs ()));
			qc::VR_Test_Check(t6, QI(F(OFS_RETURN)));
			// VR_EH_NextCase();
			qc::VR_EH_NextCase();
		}
		// return;
		return;
	}
	// localcmd("vr_embed_probe \"\"\n");
	QBUILTIN(qb::localcmd, QSTR(59461, "vr_embed_probe \"\"\n"));
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// vr_et_on = 0;
	G->vr_et_on = 0.0f;
	// };
}

// vr_embed_test.qc:3957
void VR_EC_Next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EC_Next, 2);
	// vr_ec_tries = 0;
	G->vr_ec_tries = 0.0f;
	// VR_EH_NextCase();
	QCPP_CALL(294609, 0, qct::VR_EH_NextCase);
	// };
}

// vr_embed_test.qc:3962
void VR_EC_Again (int xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EC_Again, 4);
	// bprint(sprintf("embedfix: case %g again: %s\n", vr_et_case, xWhy));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(59462, "embedfix: case %g again: %s\n"), G->vr_et_case, xWhy));
	// vr_ec_tries = vr_ec_tries + 1;
	G->vr_ec_tries = G->vr_ec_tries + 1.0f;
	// VR_EH_NextCase();
	qc::VR_EH_NextCase();
	// vr_et_case = vr_et_case - 1;
	G->vr_et_case = G->vr_et_case - 1.0f;
	// };
}

// vr_embed_test.qc:3969
void VR_EC_Step ()
{
	QCPP_ENTERF(4191, 3);
	float ternary_77510 = F(77510); // (read before written on a path: the VM's slot)
	float t1 = F(77514); // (read before written on a path: the VM's slot)
	float t5 = F(77536); // (read before written on a path: the VM's slot)
	float t, cm, step, grip, bits, b, cut, inBody, t0, t2, t3, t6, t7, t9;
	int p, w, what, ternary, e;
	glm::vec3 v3, v10;
	// entity p = self;
	p = G->self.ofs ();
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// float cm = 0.01 * VRMetersToUnits();
	cm = 0.00999999978f * qc::VRMetersToUnits();
	// entity w = VR_EH_Blade();
	w = qc::VR_EH_Blade();
	// if(vr_et_m != world && vr_et_m.health > 0)
	t0 = G->vr_et_m != G->world;
	if (QI(t0))
	{
		t1 = E(G->vr_et_m)->health > 0.0f;
	}
	if (t0 && t1)
	{
		// vr_et_m.nextthink = time + 0.5;
		t1 = QF(QCPP_ADDRESS(G->vr_et_m, fld::nextthink, 294634));
		QCPP_STOREP(QI(t1), QI(G->time + 0.5f));
		// vr_et_m.velocity = '0 0 0';
		QSETV3(G->vr_et_m, fld::velocity, 294636, glm::vec3(0.0f, 0.0f, 0.0f));
		// if(vr_et_case <= 1)
		if (G->vr_et_case <= 1.0f)
		{
			// vr_et_m.health = 1; // (the blow kills: Killed cuts what it is at)
			QSETF(G->vr_et_m, fld::health, 294640, 1.0f);
		}
		// if(vr_et_case == 2)
	}
	if (G->vr_et_case == 2.0f)
	{
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// vr_eh_part = 0;
			G->vr_eh_part = 0.0f;
			// if(VR_EH_Blow(WID_AXE, 7, 0, TRUE, t))
			t0 = qc::VR_EH_Blow(2.0f, 7.0f, 0.0f, G->TRUE_, t) != 0.0f;
			if (QI(t0))
			{
				// if(w == world && vr_ec_tries < 3)
				if ((w == G->world.ofs ()) && (G->vr_ec_tries < 3.0f))
				{
					// VR_EC_Again("the axe didn't stick");
					qc::VR_EC_Again(QSTR(59463, "the axe didn't stick"));
					// return;
					QCPP_LEAVE(); return;
				}
				// VR_Test_Check(w != world, sprintf("the axe stays in (blows %g)", vr_ec_tries + 1));
				t0 = w != G->world.ofs ();
				QBUILTIN(qb::sprintf, QSTR(59464, "the axe stays in (blows %g)"), G->vr_ec_tries + 1.0f);
				qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
				// if(w == world)
				if (w == G->world.ofs ())
				{
					// VR_EC_Next();
					qc::VR_EC_Next();
					// return;
					QCPP_LEAVE(); return;
				}
				// vr_et_w = w;
				G->vr_et_w = Ent (w);
				// cvar_set("vr_embed_probe", "reset");
				QBUILTIN(qb::cvar_set, QSTR(59351, "vr_embed_probe"), QSTR(59352, "reset"));
				// vr_ef_hand = VRGetHandPos(cVR_MainHand);
				G->vr_ef_hand = (E(G->self)->handpos * 1.0f) + (E(G->self)->offhandpos * 0.0f);
				// vr_ef_at = vr_ef_hand - w.vr_stick_dir * (w.vr_stick_depth + cvar_hget(cvarh_vr_embed_hold_axe_stick) * cm + 30 * cm);
				v3 = E(w)->vr_stick_dir;
				t0 = E(w)->vr_stick_depth;
				t1 = qbi::cvar_hget(G->cvarh_vr_embed_hold_axe_stick) * cm;
				t0 = t0 + t1;
				G->vr_ef_at = G->vr_ef_hand - (v3 * (t0 + (30.0f * cm)));
				// localcmd("vr_mock_hand_glide 0\n");
				QBUILTIN(qb::localcmd, QSTR(59417, "vr_mock_hand_glide 0\n"));
				// VR_ET_To(10);
				qc::VR_ET_To(10.0f);
			}
			// return;
			QCPP_LEAVE(); return;
		}
		// if(vr_et_s == 10 && vlen(vr_ef_at - vr_ef_hand) > 0.01)
		t0 = G->vr_et_s == 10.0f;
		if (QI(t0))
		{
			t1 = qbi::vlen(G->vr_ef_at - G->vr_ef_hand) > 0.00999999978f;
		}
		if (t0 && t1)
		{
			// float step = 2 * VRMetersToUnits() * frametime;
			t0 = 2.0f * qc::VRMetersToUnits();
			step = t0 * G->frametime;
			// vr_ef_hand = vr_ef_hand + normalize(vr_ef_at - vr_ef_hand) * min(step, vlen(vr_ef_at - vr_ef_hand));
			QSETV(OFS_RETURN, qbi::normalize(G->vr_ef_at - G->vr_ef_hand));
			v3 = QV(OFS_RETURN);
			v3 = v3 * qbi::min_(step, qbi::vlen(G->vr_ef_at - G->vr_ef_hand));
			G->vr_ef_hand = G->vr_ef_hand + v3;
			// localcmd(sprintf("vr_mock_hand_to main %v\n", vr_ef_hand));
			QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(58884, "vr_mock_hand_to main %v\n"), G->vr_ef_hand));
		}
		// if(vr_et_s == 10 && (VR_EH_Blade() == world || t > 1))
		t0 = G->vr_et_s == 10.0f;
		if (QI(t0))
		{
			I(OFS_RETURN) = qc::VR_EH_Blade();
			t1 = (I(OFS_RETURN) == G->world.ofs ()) || (t > 1.0f);
		}
		if (t0 && t1)
		{
			// if(VR_EH_Blade() != world && vr_et_w.vr_hold_tugv < 0.1 && vr_ec_tries < 3)
			I(OFS_RETURN) = qc::VR_EH_Blade();
			t0 = I(OFS_RETURN) != G->world.ofs ();
			if (QI(t0))
			{
				t1 = E(G->vr_et_w)->vr_hold_tugv < 0.100000001f;
			}
			t0 = t0 && t1;
			if (t0 && (G->vr_ec_tries < 3.0f))
			{
				// VR_EC_Again("the hand's pull never read as a tug");
				qc::VR_EC_Again(QSTR(59465, "the hand's pull never read as a tug"));
				// return;
				QCPP_LEAVE(); return;
			}
			// VR_Test_Check(VRGetEntWeapon(p, cVR_MainHand) == WID_AXE, sprintf("a hard tug: in the hand (holds %g; still held %g, pulled at %.2f m/s)", VRGetEntWeapon(p, cVR
			t0 = E(p)->weapon;
			t2 = (t0 + (E(p)->weapon2 * 0.0f)) == 2.0f;
			t3 = E(p)->weapon;
			t6 = t3 + (E(p)->weapon2 * 0.0f);
			I(OFS_RETURN) = qc::VR_EH_Blade();
			QBUILTIN(qb::sprintf, QSTR(59466, "a hard tug: in the hand (holds %g; still held %g, pulled at ..."), t6, float(I(OFS_RETURN) != G->world.ofs ()), E(G->vr_et_w)->vr_hold_tugv);
			qc::VR_Test_Check(t2, QI(F(OFS_RETURN)));
			// VR_ET_To(11);
			qc::VR_ET_To(11.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// else if(vr_et_s == 11 && t > cvar_hget(cvarh_vr_embed_free_ease) + 0.2)
		t2 = G->vr_et_s == 11.0f;
		if (QI(t2))
		{
			t5 = qbi::cvar_hget(G->cvarh_vr_embed_free_ease) + 0.200000003f;
			t5 = t > t5;
		}
		if (t2 && t5)
		{
			// float grip = cvar_hget(cvarh_vr_embed_probe_grip);
			grip = qbi::cvar_hget(G->cvarh_vr_embed_probe_grip);
			// VR_Test_Check(cvar_hget(cvarh_vr_embed_probe_eased) >= 3 && grip >= 0 && grip < 0.5,
			t2 = qbi::cvar_hget(G->cvarh_vr_embed_probe_eased) >= 3.0f;
			t2 = t2 && (grip >= 0.0f);
			t2 = t2 && (grip < 0.5f);
			// sprintf("eased into the hand, the axe in the drawn hand all the way: the hand %.2f cm at most from where it holds it (under 0.5; %g frames)", grip, cvar_hget(cv
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed_probe_eased);
			QBUILTIN(qb::sprintf, QSTR(59467, "eased into the hand, the axe in the drawn hand all the way: ..."), grip, F(OFS_RETURN));
			qc::VR_Test_Check(t2, QI(F(OFS_RETURN)));
			// VR_Test_Check(cvar_hget(cvarh_vr_embed_probe_step) < 5,
			t2 = qbi::cvar_hget(G->cvarh_vr_embed_probe_step) < 5.0f;
			// sprintf("the hand eased back: %.2f cm a frame at most from its controller (under 5)", cvar_hget(cvarh_vr_embed_probe_step)));
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed_probe_step);
			QBUILTIN(qb::sprintf, QSTR(59468, "the hand eased back: %.2f cm a frame at most from its contro..."), F(OFS_RETURN));
			qc::VR_Test_Check(t2, QI(F(OFS_RETURN)));
			// VR_Test_Check(cvar_hget(cvarh_vr_embed_probe_wstep) <= cvar_hget(cvarh_vr_embed_probe_step) + 0.5,
			t2 = qbi::cvar_hget(G->cvarh_vr_embed_probe_wstep);
			t5 = qbi::cvar_hget(G->cvarh_vr_embed_probe_step) + 0.5f;
			t2 = t2 <= t5;
			// sprintf("the axe from the blade into the hand moves with it: %.2f cm a frame at most from its controller (the hand's %.2f)", cvar_hget(cvarh_vr_embed_probe_wste
			t5 = qbi::cvar_hget(G->cvarh_vr_embed_probe_wstep);
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed_probe_step);
			QBUILTIN(qb::sprintf, QSTR(59469, "the axe from the blade into the hand moves with it: %.2f cm ..."), t5, F(OFS_RETURN));
			qc::VR_Test_Check(t2, QI(F(OFS_RETURN)));
			// VR_EC_Next();
			qc::VR_EC_Next();
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_et_case == 0 || vr_et_case == 1)
	t5 = G->vr_et_case == 1.0f;
	if ((G->vr_et_case == 0.0f) || t5)
	{
		// string what = vr_et_case == 0 ? "the head" : "a limb";
		if (G->vr_et_case == 0.0f)
		{
			ternary = QSTR(54383, "the head");
		}
		else
		{
			ternary = QSTR(59470, "a limb");
		}
		what = ternary;
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// vr_eh_part = vr_et_case + 1;
			G->vr_eh_part = G->vr_et_case + 1.0f;
			// if(vr_et_s == 1 && vr_et_case == 1 && vr_et_m != world)
			t2 = (G->vr_et_s == 1.0f) && (G->vr_et_case == 1.0f);
			if (t2 && (G->vr_et_m != G->world))
			{
				// float bits = ragdolllimbs(vr_et_m, 0);
				bits = QBUILTINF(qb::ragdolllimbs, G->vr_et_m, 0.0f);
				// vr_eh_limb = -1;
				G->vr_eh_limb = -1.0f;
				// for(float b = 0; b < VR_LIMB_JOINTS && vr_eh_limb < 0; b++)
				b = 0.0f;
				for (;;)
				{
					QCPP_LOOP(4);
					if (!((b < 24.0f) && (G->vr_eh_limb < 0.0f))) break;
					// if(bits & VR_AgArmor_Bit(b))
					t2 = (float)((int)bits & (int)qc::VR_AgArmor_Bit(b));
					if (t2 != 0.0f)
					{
						// vr_eh_limb = b;
						G->vr_eh_limb = b;
					}
					// }
					b = b + 1.0f;
				}
			}
			// if(VR_EH_Blow(WID_AXE, 7, 0, TRUE, t))
			t2 = qc::VR_EH_Blow(2.0f, 7.0f, 0.0f, G->TRUE_, t) != 0.0f;
			if (QI(t2))
			{
				// VR_ET_To(10);
				qc::VR_ET_To(10.0f);
			}
			// return;
			QCPP_LEAVE(); return;
		}
		// if(vr_et_s == 10 && t > cvar_hget(cvarh_vr_embed_touch_wait) + 0.1)
		t2 = G->vr_et_s == 10.0f;
		if (QI(t2))
		{
			t5 = qbi::cvar_hget(G->cvarh_vr_embed_touch_wait) + 0.100000001f;
			t5 = t > t5;
		}
		if (t2 && t5)
		{
			// float cut = vr_et_m != world && (vr_et_case == 0 ? vr_et_m.vr_headless : ragdolllimbs(vr_et_m, 2) != 0);
			t2 = G->vr_et_m != G->world;
			if (QI(t2))
			{
				if (G->vr_et_case == 0.0f)
				{
					ternary_77510 = E(G->vr_et_m)->vr_headless;
				}
				else
				{
					ternary_77510 = QBUILTINF(qb::ragdolllimbs, G->vr_et_m, 2.0f) != 0.0f;
				}
			}
			cut = t2 && ternary_77510;
			// if(!cut && vr_ec_tries < 3)
			t5 = G->vr_ec_tries < 3.0f;
			if ((!cut) && t5)
			{
				// VR_EC_Again(sprintf("the blow didn't land (aimed at %v, the swing's end %v, the hand %v)", VR_EH_Target(vr_et_m), vr_eh_end, VRGetHandPos(cVR_MainHand)));
				v3 = qc::VR_EH_Target(G->vr_et_m.ofs ());
				qc::VR_EC_Again(QI(QBUILTINF(qb::sprintf, QSTR(59471, "the blow didn't land (aimed at %v, the swing's end %v, the h..."), v3, G->vr_eh_end, (E(G->self)->handpos * 1.0f) + (E(G->self)->offhandpos * 0.0f))));
				// return;
				QCPP_LEAVE(); return;
			}
			// float inBody = 0;
			inBody = 0.0f;
			// for(entity e = find(world, classname, "thrown_weapon"); e; e = find(e, classname, "thrown_weapon"))
			e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
			for (;;)
			{
				QCPP_LOOP(1);
				if (!e) break;
				// if(vr_et_m != world && e.vr_stick_ent == vr_et_m)
				t2 = G->vr_et_m != G->world;
				if (QI(t2))
				{
					t5 = E(e)->vr_stick_ent == G->vr_et_m;
				}
				if (t2 && t5)
				{
					// inBody = inBody + 1;
					inBody = inBody + 1.0f;
					// bprint(sprintf("embedfix: a blade in it on bone %g at %v (now there: bone %g), aimed at bone %g\n", e.vr_stick_bone, e.vr_stick_at, ragdolllimb(vr_et_m, e.vr_st
					QBUILTIN(qb::ragdolllimb, G->vr_et_m, E(e)->vr_stick_at);
					QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(59472, "embedfix: a blade in it on bone %g at %v (now there: bone %g..."), E(e)->vr_stick_bone, E(e)->vr_stick_at, F(OFS_RETURN), G->vr_eh_limb));
				}
				// }
				e = QBUILTINI(qb::find, e, fld::classname, QSTR(53762, "thrown_weapon"));
			}
			// VR_Test_Check(cut, sprintf("a killing axe blow at %s cuts it off (health %g, headless %g, cut bones %g)", what, vr_et_m.health, vr_et_m.vr_headless, ragdolllimb
			QBUILTIN(qb::ragdolllimbs, G->vr_et_m, 2.0f);
			QBUILTIN(qb::sprintf, QSTR(59473, "a killing axe blow at %s cuts it off (health %g, headless %g..."), what, E(G->vr_et_m)->health, E(G->vr_et_m)->vr_headless, F(OFS_RETURN));
			qc::VR_Test_Check(cut, QI(F(OFS_RETURN)));
			// VR_Test_Check(VR_EH_Blade() == world && inBody == 0, sprintf("%s cut off: the axe isn't left where it was (held in the body %g, blades in it %g)", what, VR_EH_B
			I(OFS_RETURN) = qc::VR_EH_Blade();
			t2 = (I(OFS_RETURN) == G->world.ofs ()) && (inBody == 0.0f);
			I(OFS_RETURN) = qc::VR_EH_Blade();
			QBUILTIN(qb::sprintf, QSTR(59474, "%s cut off: the axe isn't left where it was (held in the bod..."), what, float(I(OFS_RETURN) != G->world.ofs ()), inBody);
			qc::VR_Test_Check(t2, QI(F(OFS_RETURN)));
			// VR_Test_Check(VRGetEntWeapon(p, cVR_MainHand) == WID_AXE, sprintf("it stays in the hand (holds %g)", VRGetEntWeapon(p, cVR_MainHand)));
			t2 = E(p)->weapon;
			t6 = (t2 + (E(p)->weapon2 * 0.0f)) == 2.0f;
			t7 = E(p)->weapon;
			QBUILTIN(qb::sprintf, QSTR(59475, "it stays in the hand (holds %g)"), t7 + (E(p)->weapon2 * 0.0f));
			qc::VR_Test_Check(t6, QI(F(OFS_RETURN)));
			// vr_ef_at = vr_et_m.origin;
			G->vr_ef_at = E(G->vr_et_m)->origin;
			// VR_EH_HandTo(VRGetHandPos(cVR_MainHand) - vr_eh_fw * 20 * cm, 0.3);
			v10 = (E(G->self)->handpos * 1.0f) + (E(G->self)->offhandpos * 0.0f);
			qc::VR_EH_HandTo(v10 - ((G->vr_eh_fw * 20.0f) * cm), 0.300000012f);
			// VR_ET_To(11);
			qc::VR_ET_To(11.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// else if(vr_et_s == 11 && t > 0.4)
		t9 = t > 0.400000006f;
		if ((G->vr_et_s == 11.0f) && t9)
		{
			// VR_Test_Check(vr_et_m == world || vlen(vr_et_m.origin - vr_ef_at) < 8 || VR_EH_Blade() == world,
			t6 = G->vr_et_m == G->world;
			if (!QI(t6))
			{
				t9 = qbi::vlen(E(G->vr_et_m)->origin - G->vr_ef_at) < 8.0f;
			}
			t6 = t6 || t9;
			if (!QI(t6))
			{
				I(OFS_RETURN) = qc::VR_EH_Blade();
				t9 = I(OFS_RETURN) == G->world.ofs ();
			}
			t6 = t6 || t9;
			// sprintf("the hand drawn back 20 cm: no hold on the body (it moved %.1f units, held %g)", vlen(vr_et_m.origin - vr_ef_at), VR_EH_Blade() != world));
			t9 = qbi::vlen(E(G->vr_et_m)->origin - G->vr_ef_at);
			I(OFS_RETURN) = qc::VR_EH_Blade();
			QBUILTIN(qb::sprintf, QSTR(59476, "the hand drawn back 20 cm: no hold on the body (it moved %.1..."), t9, float(I(OFS_RETURN) != G->world.ofs ()));
			qc::VR_Test_Check(t6, QI(F(OFS_RETURN)));
			// VR_EC_Next();
			qc::VR_EC_Next();
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// vr_eh_part = 0;
	G->vr_eh_part = 0.0f;
	// cvar_set("vr_decap_pop_roll", "-1");
	QBUILTIN(qb::cvar_set, QSTR(51855, "vr_decap_pop_roll"), QSTR(54936, "-1"));
	// localcmd("vr_embed_probe \"\"\n");
	QBUILTIN(qb::localcmd, QSTR(59461, "vr_embed_probe \"\"\n"));
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// vr_et_on = 0;
	G->vr_et_on = 0.0f;
	// };
	QCPP_LEAVE(); return;
}

// vr_embed_test.qc:4120
int VR_LA_Gib ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LA_Gib, 2);
	int e;
	// for(entity e = nextent(world); e; e = nextent(e))
	e = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.vr_skewer_p == self && e.vr_skewer_cut)
		if ((E(e)->vr_skewer_p == G->self) && E(e)->vr_skewer_cut)
		{
			// return e;
			return e;
		}
		// }
		e = QBUILTINI(qb::nextent, e);
	}
	// return world;
	return G->world.ofs ();
}

// vr_embed_test.qc:4131
void VR_LA_Again (int xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LA_Again, 4);
	// bprint(sprintf("limbonaxe: case %g again: %s\n", vr_et_case, xWhy));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(59477, "limbonaxe: case %g again: %s\n"), G->vr_et_case, xWhy));
	// vr_ec_tries = vr_ec_tries + 1;
	G->vr_ec_tries = G->vr_ec_tries + 1.0f;
	// vr_ee_target = world;
	G->vr_ee_target = G->world;
	// vr_eh_down = 0;
	G->vr_eh_down = 0.0f;
	// vr_eh_home = vr_la_home;
	G->vr_eh_home = G->vr_la_home;
	// VR_EH_NextCase();
	qc::VR_EH_NextCase();
	// vr_et_case = vr_et_case - 1;
	G->vr_et_case = G->vr_et_case - 1.0f;
	// };
}

// vr_embed_test.qc:4141
void VR_LA_Next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LA_Next, 2);
	// localcmd("-graboff\n");
	I(OFS_PARM0) = QSTR(59096, "-graboff\n");
	QCPP_BUILTIN(295069, 1, 39); // localcmd
	// vr_ec_tries = 0;
	G->vr_ec_tries = 0.0f;
	// vr_ee_target = world;
	G->vr_ee_target = G->world;
	// vr_eh_down = 0;
	G->vr_eh_down = 0.0f;
	// vr_eh_home = vr_la_home;
	G->vr_eh_home = G->vr_la_home;
	// VR_EH_NextCase();
	QCPP_CALL(295074, 0, qct::VR_EH_NextCase);
	// };
}

// vr_embed_test.qc:4150
void VR_LA_Step ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LA_Step, 3);
	float ternary_77517 = F(77517); // (read before written on a path: the VM's slot)
	float t3 = F(77540); // (read before written on a path: the VM's slot)
	float t6 = F(77549); // (read before written on a path: the VM's slot)
	float t, cm, corpse, still, ternary, bits, b, cut, sp, go, t0, t1, t5, t8;
	int p, what, ternary_77514, g_, ternary_77518, off, e, ternary_77532, held;
	glm::vec3 now, tg, hm, gm, unturned, v0, v1, v2, v9;
	// entity p = self;
	p = G->self.ofs ();
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// float cm = 0.01 * VRMetersToUnits();
	cm = 0.00999999978f * qc::VRMetersToUnits();
	// float corpse = vr_et_case == 2 || vr_et_case == 3;
	t1 = G->vr_et_case == 3.0f;
	corpse = (G->vr_et_case == 2.0f) || t1;
	// if(vr_et_case > 3)
	if (G->vr_et_case > 3.0f)
	{
		// vr_eh_part = 0;
		G->vr_eh_part = 0.0f;
		// localcmd("-graboff\n");
		QBUILTIN(qb::localcmd, QSTR(59096, "-graboff\n"));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
		// vr_et_on = 0;
		G->vr_et_on = 0.0f;
		// return;
		return;
	}
	// if(vr_et_m != world && vr_et_m.health > 0 && !corpse)
	t0 = G->vr_et_m != G->world && E(G->vr_et_m)->health > 0.0f;
	if (t0 && (!corpse))
	{
		// vr_et_m.nextthink = time + 0.5;
		Ent (G->vr_et_m).set (&qfields::nextthink, G->time + 0.5f);
		// vr_et_m.velocity = '0 0 0';
		Ent (G->vr_et_m).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// vr_et_m.health = 1; // (the blow kills: Killed cuts what it is at)
		Ent (G->vr_et_m).set (&qfields::health, 1.0f);
	}
	// if(corpse && vr_et_s == 0 && vr_ee_target == world)
	t1 = G->vr_ee_target == G->world;
	if ((corpse && (G->vr_et_s == 0.0f)) && t1)
	{
		// setorigin(p, vr_eh_home);
		QBUILTIN(qb::setorigin, p, G->vr_eh_home);
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// vr_et_m = VR_ET_Grunt(44);
		G->vr_et_m = Ent (qc::VR_ET_Grunt(44.0f));
		// vr_la_c0 = '0 0 0';
		G->vr_la_c0 = glm::vec3(0.0f, 0.0f, 0.0f);
		// VR_ET_To(20);
		qc::VR_ET_To(20.0f);
		// return;
		return;
	}
	// if(vr_et_s == 20 && vr_et_m.health > 0)
	t0 = G->vr_et_s == 20.0f;
	if (QI(t0))
	{
		t1 = E(G->vr_et_m)->health > 0.0f;
	}
	if (t0 && t1)
	{
		// if(vr_et_m.takedamage && t > 0.1)
		t0 = E(G->vr_et_m)->takedamage;
		if (t0 && (t > 0.100000001f))
		{
			// vr_et_m.health = 1;
			Ent (G->vr_et_m).set (&qfields::health, 1.0f);
			// T_Damage(vr_et_m, p, p, 2);
			qc::T_Damage(G->vr_et_m.ofs (), p, p, 2.0f);
			// vr_et_t0 = time;
			G->vr_et_t0 = G->time;
		}
		// return;
		return;
	}
	// if(vr_et_s == 20)
	if (G->vr_et_s == 20.0f)
	{
		// vector now = limbplace(vr_et_m, 0, 3);
		now = QBUILTINV(qb::limbplace, G->vr_et_m, 0.0f, 3.0f);
		// float still = vlen(now - vr_la_c0) < 0.05;
		still = qbi::vlen(now - G->vr_la_c0) < 0.0500000007f;
		// vr_la_c0 = now;
		G->vr_la_c0 = now;
		// if(t > 0.8 && still)
		if ((t > 0.800000012f) && still)
		{
			// VR_Test_Check(vr_et_m.health <= 0 && vr_et_m.modelindex != 0, sprintf("case %g: a corpse lying (health %g)", vr_et_case, vr_et_m.health));
			t0 = E(G->vr_et_m)->health <= 0.0f;
			if (QI(t0))
			{
				t1 = E(G->vr_et_m)->modelindex != 0.0f;
			}
			t0 = t0 && t1;
			QBUILTIN(qb::sprintf, QSTR(59478, "case %g: a corpse lying (health %g)"), G->vr_et_case, E(G->vr_et_m)->health);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// vr_ee_target = vr_et_m;
			G->vr_ee_target = G->vr_et_m;
			// vr_eh_down = 1.2;
			G->vr_eh_down = 1.20000005f;
			// vector tg = VR_EH_Target(vr_et_m) - vr_la_home;
			QSETV(OFS_RETURN, qc::VR_EH_Target(G->vr_et_m.ofs ()));
			tg = QV(OFS_RETURN) - G->vr_la_home;
			// tg_z = 0;
			tg.z = 0.0f;
			// vr_eh_home = vr_la_home + normalize(tg) * max(0, vlen(tg) - 40);
			QSETV(OFS_RETURN, qbi::normalize(tg));
			v0 = QV(OFS_RETURN);
			t0 = qbi::vlen(tg) - 40.0f;
			v0 = v0 * qbi::max_(0.0f, t0);
			G->vr_eh_home = G->vr_la_home + v0;
			// VR_ET_To(0);
			qc::VR_ET_To(0.0f);
		}
		// return;
		return;
	}
	// if(vr_et_s < 10)
	if (G->vr_et_s < 10.0f)
	{
		// vr_eh_part = (vr_et_case == 0 || vr_et_case == 3) ? 1 : 2;
		if ((G->vr_et_case == 0.0f) || (G->vr_et_case == 3.0f))
		{
			ternary = 1.0f;
		}
		else
		{
			ternary = 2.0f;
		}
		G->vr_eh_part = ternary;
		// if(vr_et_s == 1 && vr_eh_part == 2 && vr_et_m != world)
		t0 = (G->vr_et_s == 1.0f) && (G->vr_eh_part == 2.0f);
		if (t0 && (G->vr_et_m != G->world))
		{
			// float bits = ragdolllimbs(vr_et_m, 0);
			bits = QBUILTINF(qb::ragdolllimbs, G->vr_et_m, 0.0f);
			// vr_eh_limb = -1;
			G->vr_eh_limb = -1.0f;
			// for(float b = 0; b < VR_LIMB_JOINTS && vr_eh_limb < 0; b++)
			b = 0.0f;
			for (;;)
			{
				frame.loop (4);
				if (!((b < 24.0f) && (G->vr_eh_limb < 0.0f))) break;
				// if(bits & VR_AgArmor_Bit(b))
				t0 = (float)((int)bits & (int)qc::VR_AgArmor_Bit(b));
				if (t0 != 0.0f)
				{
					// vr_eh_limb = b;
					G->vr_eh_limb = b;
				}
				// }
				b = b + 1.0f;
			}
		}
		// if(VR_EH_Blow(WID_AXE, 7, 0, TRUE, t))
		t0 = qc::VR_EH_Blow(2.0f, 7.0f, 0.0f, G->TRUE_, t) != 0.0f;
		if (QI(t0))
		{
			// VR_ET_To(10);
			qc::VR_ET_To(10.0f);
		}
		// return;
		return;
	}
	// string what = (vr_eh_part == 1 ? "head" : "limb");
	if (G->vr_eh_part == 1.0f)
	{
		ternary_77514 = QSTR(57789, "head");
	}
	else
	{
		ternary_77514 = QSTR(58042, "limb");
	}
	what = ternary_77514;
	// entity g = VR_LA_Gib();
	g_ = qc::VR_LA_Gib();
	// if(vr_et_s == 10 && t > cvar_hget(cvarh_vr_embed_touch_wait) + 0.1)
	t0 = G->vr_et_s == 10.0f;
	if (QI(t0))
	{
		t1 = qbi::cvar_hget(G->cvarh_vr_embed_touch_wait) + 0.100000001f;
		t1 = t > t1;
	}
	if (t0 && t1)
	{
		// float cut = vr_et_m != world && (vr_eh_part == 1 ? vr_et_m.vr_headless : ragdolllimbs(vr_et_m, 2) != 0);
		t0 = G->vr_et_m != G->world;
		if (QI(t0))
		{
			if (G->vr_eh_part == 1.0f)
			{
				ternary_77517 = E(G->vr_et_m)->vr_headless;
			}
			else
			{
				ternary_77517 = QBUILTINF(qb::ragdolllimbs, G->vr_et_m, 2.0f) != 0.0f;
			}
		}
		cut = t0 && ternary_77517;
		// if((!cut || g == world) && vr_ec_tries < 3)
		t0 = (!cut) || (g_ == G->world.ofs ());
		t1 = G->vr_ec_tries < 3.0f;
		if (t0 && t1)
		{
			// VR_LA_Again(sprintf("cut %g, on the blade %g (aimed at %v, the swing's end %v, you at %v, its line %v)", cut, g != world, VR_EH_Target(vr_et_m), vr_eh_end, p.or
			t0 = g_ != G->world.ofs ();
			QSETV(OFS_RETURN, qc::VR_EH_Target(G->vr_et_m.ofs ()));
			// VR_Blow(cVR_MainHand).mh_far - VR_Blow(cVR_MainHand).mh_grip));
			v0 = QV(OFS_RETURN);
			v1 = E(qc::VR_Blow(G->TRUE_))->mh_far;
			v2 = E(qc::VR_Blow(G->TRUE_))->mh_grip;
			qc::VR_LA_Again(QI(QBUILTINF(qb::sprintf, QSTR(59479, "cut %g, on the blade %g (aimed at %v, the swing's end %v, yo..."), cut, t0, v0, G->vr_eh_end, E(p)->origin, v1 - v2)));
			// return;
			return;
		}
		// VR_Test_Check(cut && g != world && g.vr_skewer_hand == cVR_MainHand,
		t0 = cut && (g_ != G->world.ofs ());
		if (QI(t0))
		{
			t1 = E(g_)->vr_skewer_hand == G->TRUE_;
		}
		t0 = t0 && t1;
		// sprintf("case %g: a killing axe blow at a %s's %s cuts it off onto the blade (cut %g, on it %g, blows %g)", vr_et_case, corpse ? "corpse" : "live grunt", what, 
		if (corpse != 0.0f)
		{
			ternary_77518 = QSTR(58764, "corpse");
		}
		else
		{
			ternary_77518 = QSTR(59481, "live grunt");
		}
		QBUILTIN(qb::sprintf, QSTR(59480, "case %g: a killing axe blow at a %s's %s cuts it off onto th..."), G->vr_et_case, ternary_77518, what, cut, float(g_ != G->world.ofs ()), G->vr_ec_tries + 1.0f);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check(VR_EH_Blade() == world && VRGetEntWeapon(p, cVR_MainHand) == WID_AXE, sprintf("the axe in the hand, in no body (holds %g)", VRGetEntWeapon(p, cVR_
		I(OFS_RETURN) = qc::VR_EH_Blade();
		t0 = I(OFS_RETURN) == G->world.ofs ();
		if (QI(t0))
		{
			t1 = E(p)->weapon;
			t3 = (t1 + (E(p)->weapon2 * 0.0f)) == 2.0f;
		}
		t0 = t0 && t3;
		t3 = E(p)->weapon;
		QBUILTIN(qb::sprintf, QSTR(59482, "the axe in the hand, in no body (holds %g)"), t3 + (E(p)->weapon2 * 0.0f));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// if(g == world)
		if (g_ == G->world.ofs ())
		{
			// VR_LA_Next();
			qc::VR_LA_Next();
			// return;
			return;
		}
		// VR_Melee_Line(p, cVR_MainHand, VR_Melee_Thing(p, cVR_MainHand));
		F(OFS_RETURN) = qc::VR_Melee_Thing(p, G->TRUE_);
		qc::VR_Melee_Line(p, G->TRUE_, F(OFS_RETURN));
		// VR_Test_Check(vlen(g.vr_skewer_c - vr_mline_far) < 30, sprintf("at the axe's head: its middle %.1f units from the blade's end", vlen(g.vr_skewer_c - vr_mline_fa
		t0 = qbi::vlen(E(g_)->vr_skewer_c - G->vr_mline_far) < 30.0f;
		F(OFS_RETURN) = qbi::vlen(E(g_)->vr_skewer_c - G->vr_mline_far);
		QBUILTIN(qb::sprintf, QSTR(59483, "at the axe's head: its middle %.1f units from the blade's en..."), F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// vr_la_c0 = g.vr_skewer_c;
		G->vr_la_c0 = E(g_)->vr_skewer_c;
		// vr_la_h0 = VRGetHandPos(cVR_MainHand);
		G->vr_la_h0 = (E(G->self)->handpos * 1.0f) + (E(G->self)->offhandpos * 0.0f);
		// vr_la_side = VR_AxeStick_Turn(vr_eh_fw, '0 0 1', 90);
		G->vr_la_side = qc::VR_AxeStick_Turn(G->vr_eh_fw, glm::vec3(0.0f, 0.0f, 1.0f), 90.0f);
		// VR_EH_HandTo(vr_la_h0 + '0 0 1' * 25 * cm, 0.5);
		qc::VR_EH_HandTo(G->vr_la_h0 + (glm::vec3(0.0f, 0.0f, 25.0f) * cm), 0.5f);
		// VR_ET_To(11);
		qc::VR_ET_To(11.0f);
		// return;
		return;
	}
	// if(g == world && vr_et_s >= 11 && vr_et_s < 12)
	t0 = (g_ == G->world.ofs ()) && (G->vr_et_s >= 11.0f);
	if (t0 && (G->vr_et_s < 12.0f))
	{
		// VR_Test_Check(FALSE, sprintf("the %s fell off the blade, moved slowly (state %g)", what, vr_et_s));
		QBUILTIN(qb::sprintf, QSTR(59484, "the %s fell off the blade, moved slowly (state %g)"), what, G->vr_et_s);
		qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
		// VR_LA_Next();
		qc::VR_LA_Next();
		// return;
		return;
	}
	// if(vr_et_s == 11 && t > 0.65)
	t5 = t > 0.649999976f;
	if ((G->vr_et_s == 11.0f) && t5)
	{
		// vector hm = VRGetHandPos(cVR_MainHand) - vr_la_h0;
		hm = ((E(G->self)->handpos * 1.0f) + (E(G->self)->offhandpos * 0.0f)) - G->vr_la_h0;
		// vector gm = g.vr_skewer_c - vr_la_c0;
		gm = E(g_)->vr_skewer_c - G->vr_la_c0;
		// VR_Test_Check(vlen(hm) > 20 * cm && vlen(gm - hm) < 1.5, sprintf("it rides the blade: the hand went %.1f units, the %s %.1f, %.2f apart", vlen(hm), what, vlen(g
		t0 = qbi::vlen(hm) > (20.0f * cm) && qbi::vlen(gm - hm) < 1.5f;
		t5 = qbi::vlen(hm);
		t6 = qbi::vlen(gm);
		F(OFS_RETURN) = qbi::vlen(gm - hm);
		QBUILTIN(qb::sprintf, QSTR(59485, "it rides the blade: the hand went %.1f units, the %s %.1f, %..."), t5, what, t6, F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check(fabs(p.vr_skewer_load_main_x - VR_Skewer_Mass(g)) < 0.01 && p.vr_skewer_load_main_x > 0,
		t0 = E(p)->vr_skewer_load_main.x;
		t0 = qbi::fabs(t0 - qc::VR_Skewer_Mass(g_)) < 0.00999999978f && E(p)->vr_skewer_load_main.x > 0.0f;
		// sprintf("its weight in the hand: %.2f kg (its %.2f)", p.vr_skewer_load_main_x, VR_Skewer_Mass(g)));
		F(OFS_RETURN) = qc::VR_Skewer_Mass(g_);
		QBUILTIN(qb::sprintf, QSTR(59486, "its weight in the hand: %.2f kg (its %.2f)"), E(p)->vr_skewer_load_main.x, F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// vector unturned = (g.absmin + g.absmax) * 0.5;
		unturned = (E(g_)->absmin + E(g_)->absmax) * 0.5f;
		// VR_Test_Check(vlen(VR_Gib_Middle(g) - g.vr_skewer_c) < 2, sprintf("case %g: a burst's blood would come where it rides (%.1f units off; its unturned box's middle
		QSETV(OFS_RETURN, qc::VR_Gib_Middle(g_));
		t0 = qbi::vlen(QV(OFS_RETURN) - E(g_)->vr_skewer_c) < 2.0f;
		// vr_et_case, vlen(VR_Gib_Middle(g) - g.vr_skewer_c), vlen(unturned - g.vr_skewer_c), vlen(g.vr_skewer_c - (p.origin + p.view_ofs)) / cm));
		QSETV(OFS_RETURN, qc::VR_Gib_Middle(g_));
		t5 = qbi::vlen(QV(OFS_RETURN) - E(g_)->vr_skewer_c);
		t6 = qbi::vlen(unturned - E(g_)->vr_skewer_c);
		t8 = qbi::vlen(E(g_)->vr_skewer_c - (E(p)->origin + E(p)->view_ofs)) / cm;
		QBUILTIN(qb::sprintf, QSTR(59487, "case %g: a burst's blood would come where it rides (%.1f uni..."), G->vr_et_case, t5, t6, t8);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// vr_la_h0 = VRGetHandPos(cVR_MainHand);
		G->vr_la_h0 = (E(G->self)->handpos * 1.0f) + (E(G->self)->offhandpos * 0.0f);
		// if(vr_et_case <= 1)
		if (G->vr_et_case <= 1.0f)
		{
			// localcmd("screenshot\n"); // (the picture: the head, then the limb, on the axe)
			QBUILTIN(qb::localcmd, QSTR(58264, "screenshot\n"));
		}
		// if(vr_et_case == 1)
		if (G->vr_et_case == 1.0f)
		{
			// vr_et_at = g.vr_skewer_c;
			G->vr_et_at = E(g_)->vr_skewer_c;
			// localcmd(sprintf("vr_mock_hand_glide 0\nvr_mock_hand_to off %v\n", vr_et_at));
			QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(59381, "vr_mock_hand_glide 0\nvr_mock_hand_to off %v\n"), G->vr_et_at));
			// VR_ET_To(13);
			qc::VR_ET_To(13.0f);
			// return;
			return;
		}
		// float sp = 8; // (past Fling Speed, 4 m/s since 2026-11-08: a hard swing, a hard shake)
		sp = 8.0f;
		// float go = 40;
		go = 40.0f;
		// VR_EH_HandTo(vr_la_h0 + normalize(vr_la_side + '0 0 1') * go * cm, go * cm / VRMetersToUnits() / sp);
		v9 = qbi::normalize(G->vr_la_side + glm::vec3(0.0f, 0.0f, 1.0f)) * go;
		v9 = G->vr_la_h0 + (v9 * cm);
		t0 = go * cm;
		t0 = t0 / qc::VRMetersToUnits();
		qc::VR_EH_HandTo(v9, t0 / sp);
		// vr_la_peak = 0;
		G->vr_la_peak = 0.0f;
		// VR_ET_To(12);
		qc::VR_ET_To(12.0f);
		// return;
		return;
	}
	// if(vr_et_s == 12 && g != world)
	t5 = g_ != G->world.ofs ();
	if ((G->vr_et_s == 12.0f) && t5)
	{
		// vr_la_peak = max(vr_la_peak, g.vr_skewer_lastsp); // (its own speed as the fling reads it, the most)
		G->vr_la_peak = qbi::max_(G->vr_la_peak, E(g_)->vr_skewer_lastsp);
	}
	// if(vr_et_s == 12 && (g == world || t > 0.6))
	t0 = G->vr_et_s == 12.0f;
	if (QI(t0))
	{
		t6 = t > 0.600000024f;
		t5 = (g_ == G->world.ofs ()) || t6;
	}
	if (t0 && t5)
	{
		// entity off = world;
		off = G->world.ofs ();
		// for(entity e = nextent(world); e; e = nextent(e))
		e = QBUILTINI(qb::nextent, G->world);
		for (;;)
		{
			frame.loop (1);
			if (!e) break;
			// if(e.vr_gib && e.vr_skewer_p == world && e.vr_skewer_cutt > 0 && (off == world || e.vr_skewer_cutt > off.vr_skewer_cutt))
			t0 = E(e)->vr_gib;
			t5 = t0 != 0.0f;
			if (QI(t5))
			{
				t5 = E(e)->vr_skewer_p == G->world;
			}
			t0 = t0 && t5;
			if (QI(t0))
			{
				t5 = E(e)->vr_skewer_cutt > 0.0f;
			}
			t0 = t0 && t5;
			if (QI(t0))
			{
				t5 = off == G->world.ofs ();
				if (!QI(t5))
				{
					t6 = E(e)->vr_skewer_cutt > E(off)->vr_skewer_cutt;
				}
				t5 = t5 || t6;
			}
			if (t0 && t5)
			{
				// off = e;
				off = e;
			}
			// }
			e = QBUILTINI(qb::nextent, e);
		}
		// VR_Test_Check(g == world && off != world && vlen(off.velocity) > 1.5 * VRMetersToUnits(),
		t5 = off != G->world.ofs ();
		t0 = (g_ == G->world.ofs ()) && t5;
		if (QI(t0))
		{
			t5 = qbi::vlen(E(off)->velocity);
			t6 = 1.5f * qc::VRMetersToUnits();
			t5 = t5 > t6;
		}
		t0 = t0 && t5;
		// vr_et_case == 2 ? "hard swing (8 m/s)" : "fast move (8 m/s)", g != world, vlen(off.velocity) / VRMetersToUnits(), vr_la_peak, cvar_hget(cvarh_vr_embed_cuton_fli
		if (G->vr_et_case == 2.0f)
		{
			ternary_77532 = QSTR(59489, "hard swing (8 m/s)");
		}
		else
		{
			ternary_77532 = QSTR(59490, "fast move (8 m/s)");
		}
		t5 = g_ != G->world.ofs ();
		t6 = qbi::vlen(E(off)->velocity);
		t6 = t6 / qc::VRMetersToUnits();
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed_cuton_fling);
		QBUILTIN(qb::sprintf, QSTR(59488, "a %s that stops: it flies off the blade (on it %g, going %.1..."), ternary_77532, t5, t6, G->vr_la_peak, F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_LA_Next();
		qc::VR_LA_Next();
		// return;
		return;
	}
	// if(vr_et_s == 13 && vlen(VRGetHandPos(cVR_OffHand) - vr_et_at) < 1 && vlen(VRGetEntHandVel(p, cVR_OffHand)) < 0.5)
	t0 = G->vr_et_s == 13.0f;
	if (QI(t0))
	{
		t5 = qbi::vlen(((E(G->self)->handpos * 0.0f) + (E(G->self)->offhandpos * 1.0f)) - G->vr_et_at) < 1.0f;
	}
	t0 = t0 && t5;
	if (QI(t0))
	{
		t5 = qbi::vlen((E(p)->handvel * 0.0f) + (E(p)->offhandvel * 1.0f)) < 0.5f;
	}
	if (t0 && t5)
	{
		// localcmd("+graboff\n");
		QBUILTIN(qb::localcmd, QSTR(59093, "+graboff\n"));
		// VR_ET_To(15);
		qc::VR_ET_To(15.0f);
		// return;
		return;
	}
	// if(vr_et_s == 15 && (g.vr_skewer_grip == cVR_OffHand + 1 || t > 1))
	t0 = G->vr_et_s == 15.0f;
	if (QI(t0))
	{
		t5 = (E(g_)->vr_skewer_grip == 1.0f) || (t > 1.0f);
	}
	if (t0 && t5)
	{
		// VR_Test_Check(g.vr_skewer_grip == cVR_OffHand + 1 && g.vr_skewer_p == p, "the other hand's grip holds it, still on the blade");
		t0 = E(g_)->vr_skewer_grip == 1.0f;
		if (QI(t0))
		{
			t5 = E(g_)->vr_skewer_p.ofs () == p;
		}
		qc::VR_Test_Check(float(t0 && t5), QSTR(59491, "the other hand's grip holds it, still on the blade"));
		// VR_EH_HandTo(vr_la_h0, 0); // (the axe's hand stays)
		qc::VR_EH_HandTo(G->vr_la_h0, 0.0f);
		// localcmd(sprintf("vr_mock_hand_glide 0.35\nvr_mock_hand_to off %v\n", vr_et_at - vr_eh_fw * 35 * cm));
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(59492, "vr_mock_hand_glide 0.35\nvr_mock_hand_to off %v\n"), G->vr_et_at - ((G->vr_eh_fw * 35.0f) * cm)));
		// VR_ET_To(16);
		qc::VR_ET_To(16.0f);
		// return;
		return;
	}
	// if(vr_et_s == 16 && (g == world || t > 1))
	t0 = G->vr_et_s == 16.0f;
	if (QI(t0))
	{
		t5 = (g_ == G->world.ofs ()) || (t > 1.0f);
	}
	if (t0 && t5)
	{
		// entity held = VR_Carry_Held(p, cVR_OffHand);
		held = qc::VR_Carry_Held(p, G->cVR_OffHand);
		// VR_Test_Check(g == world && held != world && held.vr_gib && held.vr_skewer_p == world, sprintf("a 35 cm tug: off, in that hand (holds %s)", held.classname));
		t0 = (g_ == G->world.ofs ()) && (held != G->world.ofs ());
		t5 = E(held)->vr_gib;
		t0 = (t0 && t5) && E(held)->vr_skewer_p == G->world;
		QBUILTIN(qb::sprintf, QSTR(59493, "a 35 cm tug: off, in that hand (holds %s)"), E(held)->classname.bits ());
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_LA_Next();
		qc::VR_LA_Next();
		// return;
		return;
	}
	// };
}

// vr_embed_test.qc:4353
float VR_FS_Deg (float xI)
{
	const FnFrame frame (fnum::VR_FS_Deg, 2);
	float ternary, ternary_77501, ternary_77502;
	// return xI == 0 ? 6 : (xI == 1 ? 12 : (xI == 2 ? 25 : 44));
	if (xI == 0.0f)
	{
		ternary = 6.0f;
		return ternary;
	}
	if (xI == 1.0f)
	{
		ternary_77501 = 12.0f;
	}
	else
	{
		if (xI == 2.0f)
		{
			ternary_77502 = 25.0f;
		}
		else
		{
			ternary_77502 = 44.0f;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_embed_test.qc:4357
void VR_FS_Step ()
{
	QCPP_ENTERF(4197, 5);
	float t, on, burst, t0, t1, t2;
	int p, g_, ternary, ternary_77508, t3;
	glm::vec3 at, v0;
	// entity p = self;
	p = G->self.ofs ();
	// entity g = vr_fs_g;
	g_ = G->vr_fs_g.ofs ();
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// if(vr_et_s == 0)
	if (G->vr_et_s == 0.0f)
	{
		// VR_EH_Give(WID_AXE, 0);
		qc::VR_EH_Give(2.0f, 0.0f);
		// VR_ET_To(1);
		qc::VR_ET_To(1.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_et_s == 1 && t > 0.2 && VR_Melee_Line(p, cVR_MainHand, VR_Melee_Thing(p, cVR_MainHand)))
	t0 = (G->vr_et_s == 1.0f) && (t > 0.200000003f);
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VR_Melee_Thing(p, G->TRUE_);
		F(OFS_RETURN) = qc::VR_Melee_Line(p, G->TRUE_, F(OFS_RETURN));
	}
	if (t0 && F(OFS_RETURN))
	{
		// vector at = vr_mline_far - normalize(vr_mline_far - vr_mline_grip) * 2;
		v0 = qbi::normalize(G->vr_mline_far - G->vr_mline_grip) * 2.0f;
		at = G->vr_mline_far - v0;
		// vr_fs_g = VR_ETS_Head(p, at);
		G->vr_fs_g = Ent (qc::VR_ETS_Head(p, at));
		// float on = VR_Skewer_CutOn(vr_fs_g, world, p, QVR_DECAP_SWING, at);
		on = qc::VR_Skewer_CutOn(G->vr_fs_g.ofs (), G->world.ofs (), p, G->TRUE_, at);
		// VR_Test_Check(on && vr_fs_g.vr_skewer_p == p && vr_fs_g.vr_skewer_cut, sprintf("a head on the axe's edge in the main hand (flat screen %g)", VR_FlatPlay(p)));
		t0 = on != 0.0f;
		if (QI(t0))
		{
			t0 = E(G->vr_fs_g)->vr_skewer_p.ofs () == p;
		}
		t0 = (on && t0) && E(G->vr_fs_g)->vr_skewer_cut;
		F(OFS_RETURN) = qc::VR_FlatPlay(p);
		QBUILTIN(qb::sprintf, QSTR(59494, "a head on the axe's edge in the main hand (flat screen %g)"), F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// if(!on)
		if (!QI(on))
		{
			// VR_Test_Verdict();
			qc::VR_Test_Verdict();
			// vr_et_on = 0;
			G->vr_et_on = 0.0f;
			// return;
			QCPP_LEAVE(); return;
		}
		// vr_fs_i = 0;
		G->vr_fs_i = 0.0f;
		// VR_ET_To(2);
		qc::VR_ET_To(2.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_et_s == 2 && t > 0.5) // (past VR_SKEWER_CUT_SETTLE)
	t1 = t > 0.5f;
	if ((G->vr_et_s == 2.0f) && t1)
	{
		// localcmd(sprintf("vr_flat_flick_test 36 %g\n", VR_FS_Deg(vr_fs_i)));
		F(OFS_RETURN) = qc::VR_FS_Deg(G->vr_fs_i);
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(59495, "vr_flat_flick_test 36 %g\n"), F(OFS_RETURN)));
		// vr_fs_peak = 0;
		G->vr_fs_peak = 0.0f;
		// vr_fs_synth = 0;
		G->vr_fs_synth = 0.0f;
		// vr_fs_n = 0;
		G->vr_fs_n = 0.0f;
		// VR_ET_To(3);
		qc::VR_ET_To(3.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_et_s == 3)
	if (G->vr_et_s == 3.0f)
	{
		// if(g.vr_skewer_p == p)
		if (E(g_)->vr_skewer_p.ofs () == p)
		{
			// vr_fs_peak = max(vr_fs_peak, g.vr_skewer_lastsp);
			G->vr_fs_peak = qbi::max_(G->vr_fs_peak, E(g_)->vr_skewer_lastsp);
			// vr_fs_n = vr_fs_n + 1;
			G->vr_fs_n = G->vr_fs_n + 1.0f;
			// if(!VR_HandMotionTracked(p, cVR_MainHand))
			t0 = qc::VR_HandMotionTracked(p, G->TRUE_);
			if (!QI(t0))
			{
				// vr_fs_synth = vr_fs_synth + 1;
				G->vr_fs_synth = G->vr_fs_synth + 1.0f;
			}
			// if(g.vr_skewer_p != p || t > 74 / 72)
		}
		if ((E(g_)->vr_skewer_p.ofs () != p) || (t > 1.02777779f))
		{
			// VR_Test_Check(g.vr_gib && g.vr_skewer_p == p && g.vr_skewer_cut,
			t0 = E(g_)->vr_gib;
			t1 = t0 != 0.0f;
			if (QI(t1))
			{
				t1 = E(g_)->vr_skewer_p.ofs () == p;
			}
			t0 = t0 && t1;
			t0 = t0 && E(g_)->vr_skewer_cut;
			// VR_FS_Deg(vr_fs_i), VR_FS_Deg(vr_fs_i) * 72, g.vr_skewer_p == p, vr_fs_peak, cvar_hget(cvarh_vr_embed_cuton_fling), vr_fs_synth, vr_fs_n));
			F(OFS_RETURN) = qc::VR_FS_Deg(G->vr_fs_i);
			t1 = F(OFS_RETURN);
			t2 = qc::VR_FS_Deg(G->vr_fs_i) * 72.0f;
			t3 = QI(E(g_)->vr_skewer_p.ofs () == p);
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed_cuton_fling);
			QBUILTIN(qb::sprintf, QSTR(59497, "flicks of %g degrees a frame (%.0f a second): the head stays..."), t1, t2, t3, G->vr_fs_peak, F(OFS_RETURN), G->vr_fs_synth, G->vr_fs_n);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// vr_fs_i = vr_fs_i + 1;
			G->vr_fs_i = G->vr_fs_i + 1.0f;
			// if(g.vr_skewer_p != p)
			if (E(g_)->vr_skewer_p.ofs () != p)
			{
				// VR_Test_Verdict();
				qc::VR_Test_Verdict();
				// vr_et_on = 0;
				G->vr_et_on = 0.0f;
				// return;
				QCPP_LEAVE(); return;
			}
			// if(vr_fs_i < 4)
			if (G->vr_fs_i < 4.0f)
			{
				// VR_ET_To(2);
				qc::VR_ET_To(2.0f);
				// return;
				QCPP_LEAVE(); return;
			}
			// localcmd("vr_flat_punch main\n");
			QBUILTIN(qb::localcmd, QSTR(59498, "vr_flat_punch main\n"));
			// vr_fs_peak = 0;
			G->vr_fs_peak = 0.0f;
			// VR_ET_To(4);
			qc::VR_ET_To(4.0f);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_et_s == 4)
	if (G->vr_et_s == 4.0f)
	{
		// if(g.vr_skewer_p == p)
		if (E(g_)->vr_skewer_p.ofs () == p)
		{
			// vr_fs_peak = max(vr_fs_peak, g.vr_skewer_lastsp);
			G->vr_fs_peak = qbi::max_(G->vr_fs_peak, E(g_)->vr_skewer_lastsp);
		}
		// float burst = !g.vr_gib || !g.modelindex;
		t0 = !E(g_)->vr_gib;
		if (!QI(t0))
		{
			t1 = !E(g_)->modelindex;
		}
		burst = t0 || t1;
		// if(g.vr_skewer_p != p || burst || t > 1.5) // (the swing: 0.8 s)
		if (((E(g_)->vr_skewer_p.ofs () != p) || burst) || (t > 1.5f))
		{
			// VR_Test_Check(g.vr_skewer_p != p || burst, sprintf("the swing (the mouse button's): the head comes off the axe (%s; going %.1f m/s; its own speed read at most %
			t0 = (E(g_)->vr_skewer_p.ofs () != p) || burst;
			// g.vr_skewer_p == p ? "still on" : (burst ? "burst" : "flung off"), vlen(g.velocity) / VRMetersToUnits(), vr_fs_peak));
			if (E(g_)->vr_skewer_p.ofs () == p)
			{
				ternary = QSTR(59500, "still on");
			}
			else
			{
				if (burst != 0.0f)
				{
					ternary_77508 = QSTR(54220, "burst");
				}
				else
				{
					ternary_77508 = QSTR(59501, "flung off");
				}
				ternary = ternary_77508;
			}
			t1 = qbi::vlen(E(g_)->velocity);
			t1 = t1 / qc::VRMetersToUnits();
			QBUILTIN(qb::sprintf, QSTR(59499, "the swing (the mouse button's): the head comes off the axe (..."), ternary, t1, G->vr_fs_peak);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// VR_Test_Verdict();
			qc::VR_Test_Verdict();
			// vr_et_on = 0;
			G->vr_et_on = 0.0f;
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// vr_embed_test.qc:4464
void VR_Embed_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_TestFrame, 2);
	float t1 = F(77508); // (read before written on a path: the VM's slot)
	float ask, ternary_77502, ternary_77503, ternary_77504, t0;
	int ternary, ternary_77501, p, oself;
	glm::vec3 v0;
	// if(vr_skl_phase == 1 && vr_skewer_rebuilds == vr_skl_reb + 1 && VR_Player() != world)
	t0 = G->vr_skl_phase == 1.0f;
	if (QI(t0))
	{
		t1 = G->vr_skewer_rebuilds == (G->vr_skl_reb + 1.0f);
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		QBUILTIN(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		t1 = I(OFS_RETURN) != G->world.ofs ();
	}
	if (t0 && t1)
	{
		// vr_skl_phase = 2; // (vr_embed_test 50's save loaded: OnLoadGame made the list again)
		G->vr_skl_phase = 2.0f;
		// vr_skl_reb = time + 1; // (the check once the client has begun again: a broadcast before reaches nobody)
		G->vr_skl_reb = G->time + 1.0f;
		// else if(vr_skl_phase == 2 && time > vr_skl_reb)
	}
	else
	{
		t1 = G->time > G->vr_skl_reb;
		if ((G->vr_skl_phase == 2.0f) && t1)
		{
			// VR_SKL_AfterLoad();
			qc::VR_SKL_AfterLoad();
		}
		// float ask = cvar_hget(cvarh_vr_embed_test);
	}
	ask = qbi::cvar_hget(G->cvarh_vr_embed_test);
	// if(ask)
	if (ask != 0.0f)
	{
		// cvar_set("vr_embed_test", "0");
		QBUILTIN(qb::cvar_set, QSTR(52104, "vr_embed_test"), QSTR(53525, "0"));
		// if(ask == 49 || ask == 50)
		if ((ask == 49.0f) || (ask == 50.0f))
		{
			// cvar_set("vr_embed", "1");
			QBUILTIN(qb::cvar_set, QSTR(51991, "vr_embed"), QSTR(54853, "1"));
			// VR_SKL_Begin();
			qc::VR_SKL_Begin();
			// vr_skl_save = ask == 50;
			G->vr_skl_save = ask == 50.0f;
			// return;
			return;
		}
		// if(ask == 51)
		if (ask == 51.0f)
		{
			// VR_SKL_AfterLoad();
			qc::VR_SKL_AfterLoad();
			// return;
			return;
		}
		// if(ask == 28)
		if (ask == 28.0f)
		{
			// cvar_set("vr_embed", "1");
			QBUILTIN(qb::cvar_set, QSTR(51991, "vr_embed"), QSTR(54853, "1"));
			// VR_E8_Begin();
			qc::VR_E8_Begin();
			// return;
			return;
		}
		// if(ask == 29)
		if (ask == 29.0f)
		{
			// cvar_set("vr_embed", "1");
			QBUILTIN(qb::cvar_set, QSTR(51991, "vr_embed"), QSTR(54853, "1"));
			// VR_E9_Begin();
			qc::VR_E9_Begin();
			// return;
			return;
		}
		// if(ask == 30)
		if (ask == 30.0f)
		{
			// cvar_set("vr_embed", "1");
			QBUILTIN(qb::cvar_set, QSTR(51991, "vr_embed"), QSTR(54853, "1"));
			// VR_EP_Begin();
			qc::VR_EP_Begin();
			// return;
			return;
		}
		// if(ask == 34)
		if (ask == 34.0f)
		{
			// cvar_set("vr_embed", "1");
			QBUILTIN(qb::cvar_set, QSTR(51991, "vr_embed"), QSTR(54853, "1"));
			// VR_EQ_Begin();
			qc::VR_EQ_Begin();
			// return;
			return;
		}
		// if(ask == 52)
		if (ask == 52.0f)
		{
			// cvar_set("vr_embed", "1");
			QBUILTIN(qb::cvar_set, QSTR(51991, "vr_embed"), QSTR(54853, "1"));
			// VR_ED_Begin();
			qc::VR_ED_Begin();
			// return;
			return;
		}
		// if(ask == 13 || ask == 14 || ask == 15 || ask == 16 || ask == 17 || ask == 18 || ask == 19 || ask == 20)
		t0 = (ask == 13.0f) || (ask == 14.0f);
		t0 = t0 || (ask == 15.0f);
		t0 = t0 || (ask == 16.0f);
		t0 = t0 || (ask == 17.0f);
		t0 = t0 || (ask == 18.0f);
		t0 = t0 || (ask == 19.0f);
		if (t0 || (ask == 20.0f))
		{
			// VR_EE_Ask(ask);
			qc::VR_EE_Ask(ask);
		}
		// if(ask == 21)
		if (ask == 21.0f)
		{
			// VR_Test_BeginFlags("embedskewer", VR_TEST_LOUD);
			qc::VR_Test_BeginFlags(QSTR(59502, "embedskewer"), G->TRUE_);
			// cvar_set("vr_embed_probe", "reset");
			QBUILTIN(qb::cvar_set, QSTR(59351, "vr_embed_probe"), QSTR(59352, "reset"));
			// vr_et_on = 21;
			G->vr_et_on = 21.0f;
			// VR_ET_To(0);
			qc::VR_ET_To(0.0f);
		}
		// if(ask == 31)
		if (ask == 31.0f)
		{
			// VR_Test_BeginFlags("embedburst", VR_TEST_LOUD);
			qc::VR_Test_BeginFlags(QSTR(59503, "embedburst"), G->TRUE_);
			// vr_et_on = 31;
			G->vr_et_on = 31.0f;
			// VR_ET_To(0);
			qc::VR_ET_To(0.0f);
		}
		// if(ask == 32)
		if (ask == 32.0f)
		{
			// VR_Test_BeginFlags("flatskewer", VR_TEST_LOUD);
			qc::VR_Test_BeginFlags(QSTR(59504, "flatskewer"), G->TRUE_);
			// cvar_set("vr_embed", "1");
			QBUILTIN(qb::cvar_set, QSTR(51991, "vr_embed"), QSTR(54853, "1"));
			// vr_et_on = 32;
			G->vr_et_on = 32.0f;
			// VR_ET_To(0);
			qc::VR_ET_To(0.0f);
		}
		// if(ask == 22)
		if (ask == 22.0f)
		{
			// VR_Test_BeginFlags("embedstream", VR_TEST_LOUD);
			qc::VR_Test_BeginFlags(QSTR(59505, "embedstream"), G->TRUE_);
			// cvar_set("vr_embed", "1");
			QBUILTIN(qb::cvar_set, QSTR(51991, "vr_embed"), QSTR(54853, "1"));
			// vr_et_on = 22;
			G->vr_et_on = 22.0f;
			// VR_ET_To(0);
			qc::VR_ET_To(0.0f);
		}
		// cvar_set("vr_embed", "1"); // (off by default for 1.1, on in his config: with it off blades don't stick and these all fail)
		QBUILTIN(qb::cvar_set, QSTR(51991, "vr_embed"), QSTR(54853, "1"));
		// if(ask == 47)
		if (ask == 47.0f)
		{
			// VR_TP_Begin(); // (thrown swords and daggers settle point first: vr_throwpoint_test.qc)
			qc::VR_TP_Begin();
		}
		// if(ask == 73)
		if (ask == 73.0f)
		{
			// VR_RT_Begin(); // (reverse grip throws settle point first: vr_revthrow_test.qc)
			qc::VR_RT_Begin();
		}
		// if(ask == 83)
		if (ask == 83.0f)
		{
			// VR_FA_Begin(); // (a thrown axe whose host goes falls, never floats: vr_floataxe_test.qc)
			qc::VR_FA_Begin();
		}
		// if(ask == 48)
		if (ask == 48.0f)
		{
			// VR_AS_Begin(); // (a gib tossed up skewered in the air: vr_airskewer_test.qc)
			qc::VR_AS_Begin();
		}
		// if(ask == 41)
		if (ask == 41.0f)
		{
			// VR_TG_Begin(); // (thrown blades that kill whole: vr_throwgib_test.qc)
			qc::VR_TG_Begin();
		}
		// if(ask == 40)
		if (ask == 40.0f)
		{
			// VR_DG_Begin(); // (the dagger: vr_dagger_test.qc)
			qc::VR_DG_Begin();
		}
		// if(ask == 53)
		if (ask == 53.0f)
		{
			// VR_SP_Begin(); // (the spear: vr_spear_test.qc)
			qc::VR_SP_Begin();
		}
		// if(ask == 58)
		if (ask == 58.0f)
		{
			// VR_FT_Begin(58); // (flat V thrusts with the stabbing blades: vr_flatthrust_test.qc)
			qc::VR_FT_Begin(58.0f);
		}
		// if(ask == 59)
		if (ask == 59.0f)
		{
			// VR_FT_Begin(59); // (flat V thrusts with what the hand holds: vr_flatthrust_test.qc)
			qc::VR_FT_Begin(59.0f);
		}
		// if(ask == 60)
		if (ask == 60.0f)
		{
			// VR_FM5_Begin(); // (flatmelee5: 2H equip, inverted throw angle, flipped attacks, close-range tip hits: vr_flatthrust_test.qc)
			qc::VR_FM5_Begin();
		}
		// if(ask == 64)
		if (ask == 64.0f)
		{
			// VR_FW_Begin(); // (flat: walking away from a stuck blade: vr_flatembedwalk_test.qc)
			qc::VR_FW_Begin();
		}
		// if(ask == 71 || ask == 72)
		if ((ask == 71.0f) || (ask == 72.0f))
		{
			// VR_PE_Begin(ask); // (flat: the pole's other hand in four states; a held blade's ragdoll smoothing: vr_poleembed_test.qc)
			qc::VR_PE_Begin(ask);
		}
		// if(ask == 75 || ask == 76)
		if ((ask == 75.0f) || (ask == 76.0f))
		{
			// VR_VS_Begin(ask); // (VR: the pole's other hand round the shaft, fixed on it, through a stab that sticks: vr_poleembed_test.qc)
			qc::VR_VS_Begin(ask);
		}
		// if(ask == 77 || ask == 78)
		if ((ask == 77.0f) || (ask == 78.0f))
		{
			// VR_EF_Begin(ask); // (the Crystal Lance fired while stuck in a body, VR and flat: vr_embedfire_test.qc)
			qc::VR_EF_Begin(ask);
		}
		// if(ask == 96 || ask == 97 || ask == 89)
		t0 = (ask == 96.0f) || (ask == 97.0f);
		if (t0 || (ask == 89.0f))
		{
			// VR_AT_Begin(ask); // (bayomounts: the bayonet on every other gun that takes one; 97 embedrate: each fired stuck as in the hand; flat: vr_attach_test.qc)
			qc::VR_AT_Begin(ask);
		}
		// if(ask == 79 || ask == 80 || ask == 84 || ask == 85 || ask == 86 || ask == 87)
		t0 = (ask == 79.0f) || (ask == 80.0f);
		t0 = t0 || (ask == 84.0f);
		t0 = t0 || (ask == 85.0f);
		t0 = t0 || (ask == 86.0f);
		if (t0 || (ask == 87.0f))
		{
			// VR_AT_Begin(ask); // (the bayonet on the shotguns, VR and flat; 84/85 the dagger as one; 86/87 J's hand trip: vr_attach_test.qc)
			qc::VR_AT_Begin(ask);
		}
		// if(ask == 81)
		if (ask == 81.0f)
		{
			// VR_AT_PersistSet(); // (the bayonets carried for a level change or a save: vr_attach_test.qc)
			qc::VR_AT_PersistSet();
		}
		// if(ask == 82)
		if (ask == 82.0f)
		{
			// VR_AT_PersistCheck(); // (... still on after it)
			qc::VR_AT_PersistCheck();
		}
		// if(ask == 98)
		if (ask == 98.0f)
		{
			// VR_AREC_Set(); // (embedbay: dagger nailguns' records for the sweep and a save: vr_attach_test.qc)
			qc::VR_AREC_Set();
		}
		// if(ask == 99)
		if (ask == 99.0f)
		{
			// VR_AREC_Check(); // (... the same records after them, the broken one repaired at the load)
			qc::VR_AREC_Check();
		}
		// if(ask == 88)
		if (ask == 88.0f)
		{
			// VR_AT_HolsterSet(); // (holsterattach: the holstered guns' bayonets as drawn: vr_attach_test.qc)
			qc::VR_AT_HolsterSet();
		}
		// if(ask == 42)
		if (ask == 42.0f)
		{
			// vr_rg_scene = FALSE;
			G->vr_rg_scene = G->cVR_OffHand;
			// VR_RG_Begin(); // (the reverse grip: vr_revgrip_test.qc)
			qc::VR_RG_Begin();
		}
		// if(ask == 43)
		if (ask == 43.0f)
		{
			// vr_rg_scene = TRUE;
			G->vr_rg_scene = G->TRUE_;
			// VR_RG_Begin(); // (the reverse grip's pictures: vr_revgrip_test.qc)
			qc::VR_RG_Begin();
		}
		// if(ask == 44)
		if (ask == 44.0f)
		{
			// vr_rg_scene = FALSE;
			G->vr_rg_scene = G->cVR_OffHand;
			// VR_FG_Begin(); // (the flip grip: vr_flipgrip_test.qc)
			qc::VR_FG_Begin();
		}
		// if(ask == 45)
		if (ask == 45.0f)
		{
			// vr_rg_scene = FALSE;
			G->vr_rg_scene = G->cVR_OffHand;
			// VR_FGT_Begin(); // (the flip grip's gate: vr_flipgate_test.qc)
			qc::VR_FGT_Begin();
		}
		// if(ask == 1)
		if (ask == 1.0f)
		{
			// VR_Test_BeginFlags("embedtest", VR_TEST_LOUD);
			qc::VR_Test_BeginFlags(QSTR(59506, "embedtest"), G->TRUE_);
			// vr_et_on = 1;
			G->vr_et_on = 1.0f;
			// vr_et_case = 0;
			G->vr_et_case = 0.0f;
			// VR_ET_To(0);
			qc::VR_ET_To(0.0f);
		}
		// if(ask == 2)
		if (ask == 2.0f)
		{
			// vr_et_on = 2;
			G->vr_et_on = 2.0f;
			// VR_ET_To(0);
			qc::VR_ET_To(0.0f);
		}
		// if(ask == 3)
		if (ask == 3.0f)
		{
			// vr_et_on = 3;
			G->vr_et_on = 3.0f;
			// VR_ET_To(0);
			qc::VR_ET_To(0.0f);
		}
		// if(ask == 4)
		if (ask == 4.0f)
		{
			// VR_ET_AfterLoad();
			qc::VR_ET_AfterLoad();
		}
		// if(ask == 6)
		if (ask == 6.0f)
		{
			// VR_Test_BeginFlags("embedkinds", VR_TEST_LOUD);
			qc::VR_Test_BeginFlags(QSTR(59507, "embedkinds"), G->TRUE_);
			// vr_et_on = 6;
			G->vr_et_on = 6.0f;
			// vr_et_case = 0;
			G->vr_et_case = 0.0f;
			// VR_ET_To(0);
			qc::VR_ET_To(0.0f);
		}
		// if(ask == 7)
		if (ask == 7.0f)
		{
			// VR_Test_BeginFlags("embedheld", VR_TEST_LOUD);
			qc::VR_Test_BeginFlags(QSTR(59508, "embedheld"), G->TRUE_);
			// cvar_set("vr_knockdown", "0"); // (a blow's chance of one takes the body from the hand)
			QBUILTIN(qb::cvar_set, QSTR(52552, "vr_knockdown"), QSTR(53525, "0"));
			// vr_eh_keep_speed = cvar_hget(cvarh_vr_embed_stab_speed);
			G->vr_eh_keep_speed = qbi::cvar_hget(G->cvarh_vr_embed_stab_speed);
			// vr_eh_keep_angle = cvar_hget(cvarh_vr_embed_stab_angle);
			G->vr_eh_keep_angle = qbi::cvar_hget(G->cvarh_vr_embed_stab_angle);
			// localcmd("tune vr_embed_stab_speed 3.5\ntune vr_embed_stab_angle 35\n");
			QBUILTIN(qb::localcmd, QSTR(59509, "tune vr_embed_stab_speed 3.5\ntune vr_embed_stab_angle 35\n"));
			// vr_eh_home = VR_Player().origin;
			G->vr_eh_home = E(QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player")))->origin;
			// localcmd("vr_mock_hand_to_absolute 1\n");
			QBUILTIN(qb::localcmd, QSTR(59510, "vr_mock_hand_to_absolute 1\n"));
			// vr_et_on = 7;
			G->vr_et_on = 7.0f;
			// vr_et_case = 0;
			G->vr_et_case = 0.0f;
			// VR_ET_To(0);
			qc::VR_ET_To(0.0f);
		}
		// if(ask == 11 || ask == 23 || ask == 27 || ask == 33) // (23: its last cases alone, the fist run into a grunt; 27: how closely a body follows; 33: the hand on th
		t0 = (ask == 11.0f) || (ask == 23.0f);
		t0 = t0 || (ask == 27.0f);
		t1 = ask == 33.0f;
		if (t0 || t1)
		{
			// VR_Test_BeginFlags(ask == 33 ? "embedgrip" : (ask == 27 ? "embedforce" : "embedmove"), VR_TEST_LOUD);
			if (ask == 33.0f)
			{
				ternary = QSTR(59511, "embedgrip");
			}
			else
			{
				if (ask == 27.0f)
				{
					ternary_77501 = QSTR(59512, "embedforce");
				}
				else
				{
					ternary_77501 = QSTR(59513, "embedmove");
				}
				ternary = ternary_77501;
			}
			qc::VR_Test_BeginFlags(ternary, G->TRUE_);
			// vr_eg_on = ask == 33;
			G->vr_eg_on = ask == 33.0f;
			// vr_ef_strength = cvar_hget(cvarh_vr_embed_hold_strength);
			G->vr_ef_strength = qbi::cvar_hget(G->cvarh_vr_embed_hold_strength);
			// cvar_set("vr_hit_stagger", "0"); // (a blow's own chances: it's the blade's stagger here)
			QBUILTIN(qb::cvar_set, QSTR(52436, "vr_hit_stagger"), QSTR(53525, "0"));
			// cvar_set("vr_kdtrig", "0");
			QBUILTIN(qb::cvar_set, QSTR(52469, "vr_kdtrig"), QSTR(53525, "0"));
			// vr_eh_home = VR_Player().origin;
			G->vr_eh_home = E(QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player")))->origin;
			// localcmd("vr_mock_hand_to_absolute 1\n");
			QBUILTIN(qb::localcmd, QSTR(59510, "vr_mock_hand_to_absolute 1\n"));
			// vr_em_share = 1;
			G->vr_em_share = 1.0f;
			// vr_et_up = 6;
			G->vr_et_up = 6.0f;
			// vr_eh_ahead = 48;
			G->vr_eh_ahead = 48.0f;
			// localcmd("tune vr_embed_stagger_axe_speed 8\ntune vr_embed_stagger_push 0\ntune vr_embed_stagger_sword 0.6\ntune vr_embed_stagger_axe 0.3\ntune vr_embed_stagger
			QBUILTIN(qb::localcmd, QSTR(59514, "tune vr_embed_stagger_axe_speed 8\ntune vr_embed_stagger_push..."));
			// vr_et_on = 11;
			G->vr_et_on = 11.0f;
			// vr_et_case = ask == 23 ? 32 : (ask == 27 ? 35 : (ask == 33 ? 46 : 0));
			if (ask == 23.0f)
			{
				ternary_77502 = 32.0f;
			}
			else
			{
				if (ask == 27.0f)
				{
					ternary_77503 = 35.0f;
				}
				else
				{
					if (ask == 33.0f)
					{
						ternary_77504 = 46.0f;
					}
					else
					{
						ternary_77504 = 0.0f;
					}
					ternary_77503 = ternary_77504;
				}
				ternary_77502 = ternary_77503;
			}
			G->vr_et_case = ternary_77502;
			// VR_ET_To(0);
			qc::VR_ET_To(0.0f);
		}
		// if(ask == 24)
		if (ask == 24.0f)
		{
			// VR_Test_BeginFlags("embedfeel", VR_TEST_LOUD);
			qc::VR_Test_BeginFlags(QSTR(59515, "embedfeel"), G->TRUE_);
			// cvar_set("vr_knockdown", "0"); // (as test 7: a blow's chance of one takes the body from the hand)
			QBUILTIN(qb::cvar_set, QSTR(52552, "vr_knockdown"), QSTR(53525, "0"));
			// vr_eh_home = VR_Player().origin;
			G->vr_eh_home = E(QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player")))->origin;
			// localcmd("vr_mock_hand_to_absolute 1\n");
			QBUILTIN(qb::localcmd, QSTR(59510, "vr_mock_hand_to_absolute 1\n"));
			// vr_et_on = 24;
			G->vr_et_on = 24.0f;
			// vr_et_case = 0;
			G->vr_et_case = 0.0f;
			// VR_ET_To(0);
			qc::VR_ET_To(0.0f);
		}
		// if(ask == 25)
		if (ask == 25.0f)
		{
			// VR_Test_BeginFlags("embedfix", VR_TEST_LOUD);
			qc::VR_Test_BeginFlags(QSTR(59516, "embedfix"), G->TRUE_);
			// cvar_set("vr_knockdown", "0"); // (as test 7: a blow's chance of one takes the body from the hand)
			QBUILTIN(qb::cvar_set, QSTR(52552, "vr_knockdown"), QSTR(53525, "0"));
			// cvar_set("vr_decap_pop_roll", "0"); // (a cut's chance always wins)
			QBUILTIN(qb::cvar_set, QSTR(51855, "vr_decap_pop_roll"), QSTR(53525, "0"));
			// vr_eh_home = VR_Player().origin;
			G->vr_eh_home = E(QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player")))->origin;
			// localcmd("vr_mock_hand_to_absolute 1\n");
			QBUILTIN(qb::localcmd, QSTR(59510, "vr_mock_hand_to_absolute 1\n"));
			// vr_et_on = 25;
			G->vr_et_on = 25.0f;
			// vr_et_case = 0;
			G->vr_et_case = 0.0f;
			// VR_ET_To(0);
			qc::VR_ET_To(0.0f);
		}
		// if(ask == 26)
		if (ask == 26.0f)
		{
			// VR_Test_BeginFlags("limbonaxe", VR_TEST_LOUD);
			qc::VR_Test_BeginFlags(QSTR(59517, "limbonaxe"), G->TRUE_);
			// cvar_set("vr_knockdown", "0"); // (as test 25)
			QBUILTIN(qb::cvar_set, QSTR(52552, "vr_knockdown"), QSTR(53525, "0"));
			// cvar_set("vr_decap_pop_roll", "0"); // (a cut's chance always wins)
			QBUILTIN(qb::cvar_set, QSTR(51855, "vr_decap_pop_roll"), QSTR(53525, "0"));
			// cvar_set("vr_embed_cuton", "1");
			QBUILTIN(qb::cvar_set, QSTR(51996, "vr_embed_cuton"), QSTR(54853, "1"));
			// vr_eh_home = VR_Player().origin;
			G->vr_eh_home = E(QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player")))->origin;
			// vr_la_home = vr_eh_home;
			G->vr_la_home = G->vr_eh_home;
			// vr_ee_target = world;
			G->vr_ee_target = G->world;
			// vr_eh_down = 0;
			G->vr_eh_down = 0.0f;
			// vr_ec_tries = 0;
			G->vr_ec_tries = 0.0f;
			// localcmd("vr_mock_hand_to_absolute 1\n");
			QBUILTIN(qb::localcmd, QSTR(59510, "vr_mock_hand_to_absolute 1\n"));
			// vr_et_on = 26;
			G->vr_et_on = 26.0f;
			// vr_et_case = 0;
			G->vr_et_case = 0.0f;
			// VR_ET_To(0);
			qc::VR_ET_To(0.0f);
		}
		// if(ask == 12)
		if (ask == 12.0f)
		{
			// cvar_set("vr_hit_stagger", "0");
			QBUILTIN(qb::cvar_set, QSTR(52436, "vr_hit_stagger"), QSTR(53525, "0"));
			// cvar_set("vr_kdtrig", "0");
			QBUILTIN(qb::cvar_set, QSTR(52469, "vr_kdtrig"), QSTR(53525, "0"));
			// vr_eh_home = VR_Player().origin;
			G->vr_eh_home = E(QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player")))->origin;
			// localcmd("vr_mock_hand_to_absolute 1\n");
			QBUILTIN(qb::localcmd, QSTR(59510, "vr_mock_hand_to_absolute 1\n"));
			// vr_et_on = 12;
			G->vr_et_on = 12.0f;
			// VR_ET_To(0);
			qc::VR_ET_To(0.0f);
		}
		// if(ask == 8)
		if (ask == 8.0f)
		{
			// vr_eh_home = VR_Player().origin;
			G->vr_eh_home = E(QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player")))->origin;
			// localcmd("vr_mock_hand_to_absolute 1\n");
			QBUILTIN(qb::localcmd, QSTR(59510, "vr_mock_hand_to_absolute 1\n"));
			// vr_et_on = 8;
			G->vr_et_on = 8.0f;
			// VR_ET_To(0);
			qc::VR_ET_To(0.0f);
		}
		// if(ask == 9)
		if (ask == 9.0f)
		{
			// bprint(sprintf("embedshot: going to let go: its hilt %v, tip %v, the hand %v\n", vr_et_w.origin, weaponmuzzle(vr_et_w), VRGetEntHandPos(VR_Player(), cVR_MainHan
			v0 = qc::weaponmuzzle(G->vr_et_w.ofs ());
			t0 = QBUILTINF(qb::find, G->world, fld::classname, QSTR(53483, "player"));
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(59518, "embedshot: going to let go: its hilt %v, tip %v, the hand %v..."), E(G->vr_et_w)->origin, v0, (E(QI(t0))->handpos * 1.0f) + (E(QI(t0))->offhandpos * 0.0f)));
			// localcmd("-grabmain\nvr_mock_hand_aim main off\nwait40\nscreenshot\nwait2\nvr_embed_test 10\n");
			QBUILTIN(qb::localcmd, QSTR(59519, "-grabmain\nvr_mock_hand_aim main off\nwait40\nscreenshot\nwait2\n..."));
		}
		// if(ask == 10)
		if (ask == 10.0f)
		{
			// bprint(sprintf("embedshot: let go: its hilt %v, tip %v, kind %g\n", vr_et_w.origin, weaponmuzzle(vr_et_w), vr_et_w.vr_stick_kind));
			QSETV(OFS_RETURN, qc::weaponmuzzle(G->vr_et_w.ofs ()));
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(59520, "embedshot: let go: its hilt %v, tip %v, kind %g\n"), E(G->vr_et_w)->origin, QV(OFS_RETURN), E(G->vr_et_w)->vr_stick_kind));
			// bprint("embedshot: done\n");
			QBUILTIN(qb::bprint, QSTR(59373, "embedshot: done\n"));
		}
		// if(ask == 5)
		if (ask == 5.0f)
		{
			// VR_ET_View(VR_Player(), vr_et_w2.vr_stick_at, 100, 0); // (far enough back to see it on the floor: the head isn't ours to tilt)
			QBUILTIN(qb::find, G->world, fld::classname, QSTR(53483, "player"));
			qc::VR_ET_View(QI(F(OFS_RETURN)), E(G->vr_et_w2)->vr_stick_at, 100.0f, 0.0f);
		}
		// if(!vr_et_on)
	}
	if (!QI(G->vr_et_on))
	{
		// return;
		return;
	}
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// if(p == world)
	if (p == G->world.ofs ())
	{
		// return;
		return;
	}
	// entity oself = self;
	oself = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// if(VR_EE_Frame(p))
	t0 = qc::VR_EE_Frame(p) != 0.0f;
	if (QI(t0))
	{
		// self = oself;
		G->self = Ent (oself);
		// return;
		return;
	}
	// if(vr_et_on == 1)
	switch (qcpp_case(G->vr_et_on))
	{
	case 1:
		// if(time - vr_et_t0 > VR_ET_GIVEUP)
		if ((G->time - G->vr_et_t0) > G->MOVETYPE_BOUNCE_)
		{
			// VR_Test_Check(FALSE, sprintf("timed out: case %g state %g", vr_et_case, vr_et_s));
			QBUILTIN(qb::sprintf, QSTR(59521, "timed out: case %g state %g"), G->vr_et_case, G->vr_et_s);
			qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
			// cvar_set("vr_embed", "1");
			QBUILTIN(qb::cvar_set, QSTR(51991, "vr_embed"), QSTR(54853, "1"));
			// VR_ET_NextCase();
			qc::VR_ET_NextCase();
		}
		// VR_ET_Step();
		qc::VR_ET_Step();
		// else if(vr_et_on == 31)
		break;
	case 31:
		// if(time - vr_et_t0 > VR_ET_GIVEUP)
		if ((G->time - G->vr_et_t0) > G->MOVETYPE_BOUNCE_)
		{
			// VR_Test_Check(FALSE, sprintf("timed out: state %g", vr_et_s));
			QBUILTIN(qb::sprintf, QSTR(59522, "timed out: state %g"), G->vr_et_s);
			qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
			// localcmd("-grabmain\n");
			QBUILTIN(qb::localcmd, QSTR(59186, "-grabmain\n"));
			// VR_Test_Verdict();
			qc::VR_Test_Verdict();
			// vr_et_on = 0;
			G->vr_et_on = 0.0f;
			// else
			// VR_ETB_Step();
		}
		else
		{
			qc::VR_ETB_Step();
			// else if(vr_et_on == 32)
		}
		break;
	case 32:
		// if(time - vr_et_t0 > VR_ET_GIVEUP)
		if ((G->time - G->vr_et_t0) > G->MOVETYPE_BOUNCE_)
		{
			// VR_Test_Check(FALSE, sprintf("timed out: state %g", vr_et_s));
			QBUILTIN(qb::sprintf, QSTR(59522, "timed out: state %g"), G->vr_et_s);
			qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
			// VR_Test_Verdict();
			qc::VR_Test_Verdict();
			// vr_et_on = 0;
			G->vr_et_on = 0.0f;
			// else
			// VR_FS_Step();
		}
		else
		{
			qc::VR_FS_Step();
			// else if(vr_et_on == 21)
		}
		break;
	case 21:
		// if(time - vr_et_t0 > VR_ET_GIVEUP)
		if ((G->time - G->vr_et_t0) > G->MOVETYPE_BOUNCE_)
		{
			// VR_Test_Check(FALSE, sprintf("timed out: state %g (the gib's fastest %.1f m/s, now %v, the blade %v going %v, stuck %g, on %g)", vr_et_s, vr_ets_peak, vr_ets_r.
			QBUILTIN(qb::sprintf, QSTR(59523, "timed out: state %g (the gib's fastest %.1f m/s, now %v, the..."), G->vr_et_s, G->vr_ets_peak, E(G->vr_ets_r)->origin, E(G->vr_et_w)->origin, E(G->vr_et_w)->velocity, E(G->vr_et_w)->vr_stick_kind, float(E(G->vr_ets_r)->vr_skewer_w == G->vr_et_w));
			qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
			// VR_Test_Check(cvar_hget(cvarh_vr_embed_probe_gibctl) > 0.5 && cvar_hget(cvarh_vr_embed_probe_gib) < 0.25,
			t0 = qbi::cvar_hget(G->cvarh_vr_embed_probe_gibctl) > 0.5f && qbi::cvar_hget(G->cvarh_vr_embed_probe_gib) < 0.25f;
			// sprintf("the hand on a skewered gib is drawn on it: %.2f cm off where it took hold (its controller up to %.1f)", cvar_hget(cvarh_vr_embed_probe_gib), cvar_hget(
			t1 = qbi::cvar_hget(G->cvarh_vr_embed_probe_gib);
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed_probe_gibctl);
			QBUILTIN(qb::sprintf, QSTR(59426, "the hand on a skewered gib is drawn on it: %.2f cm off where..."), t1, F(OFS_RETURN));
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// localcmd("vr_embed_probe \"\"\n");
			QBUILTIN(qb::localcmd, QSTR(59461, "vr_embed_probe \"\"\n"));
			// cvar_set("vr_embed", "1");
			QBUILTIN(qb::cvar_set, QSTR(51991, "vr_embed"), QSTR(54853, "1"));
			// VR_Test_Verdict();
			qc::VR_Test_Verdict();
			// vr_et_on = 0;
			G->vr_et_on = 0.0f;
			// else
			// VR_ETS_Step();
		}
		else
		{
			qc::VR_ETS_Step();
			// else if(vr_et_on == 22)
		}
		break;
	case 22:
		// if(time - vr_et_t0 > max(VR_ET_GIVEUP, cvar_hget(cvarh_vr_gore_streams_time) * 1.25 + 2))
		t0 = G->time - G->vr_et_t0;
		t1 = qbi::cvar_hget(G->cvarh_vr_gore_streams_time) * 1.25f;
		t0 = t0 > qbi::max_(G->MOVETYPE_BOUNCE_, t1 + 2.0f);
		if (QI(t0))
		{
			// VR_Test_Check(FALSE, sprintf("timed out: state %g", vr_et_s));
			QBUILTIN(qb::sprintf, QSTR(59522, "timed out: state %g"), G->vr_et_s);
			qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
			// VR_Test_Verdict();
			qc::VR_Test_Verdict();
			// vr_et_on = 0;
			G->vr_et_on = 0.0f;
			// else
			// VR_ETW_Step();
		}
		else
		{
			qc::VR_ETW_Step();
			// else if(vr_et_on == 6)
		}
		break;
	case 6:
		// VR_ET_Kinds();
		qc::VR_ET_Kinds();
		// else if(vr_et_on == 47)
		break;
	case 47:
		// VR_TP_Frame(); // (thrown swords and daggers settle point first: vr_throwpoint_test.qc)
		qc::VR_TP_Frame();
		// else if(vr_et_on == 73)
		break;
	case 73:
		// VR_RT_Frame(); // (reverse grip throws settle point first: vr_revthrow_test.qc)
		qc::VR_RT_Frame();
		// else if(vr_et_on == 83)
		break;
	case 83:
		// VR_FA_Frame(); // (a thrown axe whose host goes falls, never floats: vr_floataxe_test.qc)
		qc::VR_FA_Frame();
		// else if(vr_et_on == 48)
		break;
	case 48:
		// VR_AS_Frame(); // (a gib tossed up skewered in the air: vr_airskewer_test.qc)
		qc::VR_AS_Frame();
		// else if(vr_et_on == 41)
		break;
	case 41:
		// VR_TG_Frame(); // (thrown blades that kill whole: vr_throwgib_test.qc)
		qc::VR_TG_Frame();
		// else if(vr_et_on == 40)
		break;
	case 40:
		// VR_DG_Frame(); // (the dagger: vr_dagger_test.qc)
		qc::VR_DG_Frame();
		// else if(vr_et_on == 53)
		break;
	case 53:
		// VR_SP_Frame(); // (the spear: vr_spear_test.qc)
		qc::VR_SP_Frame();
		// else if(vr_et_on == 58 || vr_et_on == 59)
		break;
	default:
		if ((G->vr_et_on == 58.0f) || (G->vr_et_on == 59.0f))
		{
			// VR_FT_Frame(); // (flat V thrusts: vr_flatthrust_test.qc)
			qc::VR_FT_Frame();
			// else if(vr_et_on == 60)
		}
		else if (G->vr_et_on == 60.0f)
		{
			// VR_FM5_Frame(); // (flatmelee5: vr_flatthrust_test.qc)
			qc::VR_FM5_Frame();
			// else if(vr_et_on == 64)
		}
		else if (G->vr_et_on == 64.0f)
		{
			// VR_FW_Frame(); // (flat: walking away from a stuck blade: vr_flatembedwalk_test.qc)
			qc::VR_FW_Frame();
			// else if(vr_et_on == 71)
		}
		else if (G->vr_et_on == 71.0f)
		{
			// VR_PE_PoleFrame(); // (flat: the pole's other hand in four states: vr_poleembed_test.qc)
			qc::VR_PE_PoleFrame();
			// else if(vr_et_on == 72)
		}
		else if (G->vr_et_on == 72.0f)
		{
			// VR_PE_JitterFrame(); // (flat: a held blade's ragdoll smoothing: vr_poleembed_test.qc)
			qc::VR_PE_JitterFrame();
			// else if(vr_et_on == 75)
		}
		else if (G->vr_et_on == 75.0f)
		{
			// VR_VS_Frame(); // (VR: the pole's other hand on the shaft: vr_poleembed_test.qc)
			qc::VR_VS_Frame();
			// else if(vr_et_on == 77 || vr_et_on == 78)
		}
		else if ((G->vr_et_on == 77.0f) || (G->vr_et_on == 78.0f))
		{
			// VR_EF_Frame(); // (the Crystal Lance fired while stuck: vr_embedfire_test.qc)
			qc::VR_EF_Frame();
			// else if(vr_et_on == 79 || vr_et_on == 84)
		}
		else if ((G->vr_et_on == 79.0f) || (G->vr_et_on == 84.0f))
		{
			// VR_AT_Frame(); // (the bayonet on the shotguns, VR: vr_attach_test.qc)
			qc::VR_AT_Frame();
			// else if(vr_et_on == 80 || vr_et_on == 85)
		}
		else if ((G->vr_et_on == 80.0f) || (G->vr_et_on == 85.0f))
		{
			// VR_AT_FlatFrame(); // (the bayonet on the shotguns, flat: vr_attach_test.qc)
			qc::VR_AT_FlatFrame();
			// else if(vr_et_on == 96)
		}
		else if (G->vr_et_on == 96.0f)
		{
			// VR_ATG_Frame(); // (bayomounts: the bayonet on every other gun, flat: vr_attach_test.qc)
			qc::VR_ATG_Frame();
			// else if(vr_et_on == 97 || vr_et_on == 89)
		}
		else if ((G->vr_et_on == 97.0f) || (G->vr_et_on == 89.0f))
		{
			// VR_AER_Frame(); // (embedfire2: every bayonet gun fired stuck as in the hand, flat: vr_attach_test.qc)
			qc::VR_AER_Frame();
			// else if(vr_et_on == 86 || vr_et_on == 87)
		}
		else if ((G->vr_et_on == 86.0f) || (G->vr_et_on == 87.0f))
		{
			// VR_AT_AnimFrame(); // (flatattachanim: J's hand trip, flat: vr_attach_test.qc)
			qc::VR_AT_AnimFrame();
			// else if(vr_et_on == 42)
		}
		else if (G->vr_et_on == 42.0f)
		{
			// VR_RG_Frame(); // (the reverse grip: vr_revgrip_test.qc)
			qc::VR_RG_Frame();
			// else if(vr_et_on == 44)
		}
		else if (G->vr_et_on == 44.0f)
		{
			// VR_FG_Frame(); // (the flip grip: vr_flipgrip_test.qc)
			qc::VR_FG_Frame();
			// else if(vr_et_on == 45)
		}
		else if (G->vr_et_on == 45.0f)
		{
			// VR_FGT_Frame(); // (the flip grip's gate: vr_flipgate_test.qc)
			qc::VR_FGT_Frame();
			// else if(vr_et_on == 7)
		}
		else if (G->vr_et_on == 7.0f)
		{
			// if(time - vr_et_t0 > VR_ET_GIVEUP)
			if ((G->time - G->vr_et_t0) > G->MOVETYPE_BOUNCE_)
			{
				// VR_Test_Check(FALSE, sprintf("timed out: case %g state %g", vr_et_case, vr_et_s));
				QBUILTIN(qb::sprintf, QSTR(59521, "timed out: case %g state %g"), G->vr_et_case, G->vr_et_s);
				qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
				// cvar_set("vr_embed", "1");
				QBUILTIN(qb::cvar_set, QSTR(51991, "vr_embed"), QSTR(54853, "1"));
				// VR_EH_NextCase();
				qc::VR_EH_NextCase();
			}
			// VR_EH_Step();
			qc::VR_EH_Step();
			// else if(vr_et_on == 24)
		}
		else if (G->vr_et_on == 24.0f)
		{
			// if(time - vr_et_t0 > VR_ET_GIVEUP)
			if ((G->time - G->vr_et_t0) > G->MOVETYPE_BOUNCE_)
			{
				// VR_Test_Check(FALSE, sprintf("timed out: case %g state %g", vr_et_case, vr_et_s));
				QBUILTIN(qb::sprintf, QSTR(59521, "timed out: case %g state %g"), G->vr_et_case, G->vr_et_s);
				qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
				// cvar_set("vr_embed", "1");
				QBUILTIN(qb::cvar_set, QSTR(51991, "vr_embed"), QSTR(54853, "1"));
				// VR_EH_NextCase();
				qc::VR_EH_NextCase();
			}
			// VR_EF_Step();
			qc::VR_EF_Step();
			// else if(vr_et_on == 25)
		}
		else if (G->vr_et_on == 25.0f)
		{
			// if(time - vr_et_t0 > VR_ET_GIVEUP)
			if ((G->time - G->vr_et_t0) > G->MOVETYPE_BOUNCE_)
			{
				// VR_Test_Check(FALSE, sprintf("timed out: case %g state %g", vr_et_case, vr_et_s));
				QBUILTIN(qb::sprintf, QSTR(59521, "timed out: case %g state %g"), G->vr_et_case, G->vr_et_s);
				qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
				// cvar_set("vr_embed", "1");
				QBUILTIN(qb::cvar_set, QSTR(51991, "vr_embed"), QSTR(54853, "1"));
				// VR_EH_NextCase();
				qc::VR_EH_NextCase();
			}
			// VR_EC_Step();
			qc::VR_EC_Step();
			// else if(vr_et_on == 26)
		}
		else if (G->vr_et_on == 26.0f)
		{
			// if(time - vr_et_t0 > VR_ET_GIVEUP)
			if ((G->time - G->vr_et_t0) > G->MOVETYPE_BOUNCE_)
			{
				// VR_Test_Check(FALSE, sprintf("timed out: case %g state %g", vr_et_case, vr_et_s));
				QBUILTIN(qb::sprintf, QSTR(59521, "timed out: case %g state %g"), G->vr_et_case, G->vr_et_s);
				qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
				// VR_LA_Next();
				qc::VR_LA_Next();
			}
			// VR_LA_Step();
			qc::VR_LA_Step();
			// else if(vr_et_on == 28)
		}
		else if (G->vr_et_on == 28.0f)
		{
			// if(time - vr_et_t0 > VR_ET_GIVEUP)
			if ((G->time - G->vr_et_t0) > G->MOVETYPE_BOUNCE_)
			{
				// VR_Test_Check(FALSE, sprintf("timed out: case %g state %g", vr_et_case, vr_et_s));
				QBUILTIN(qb::sprintf, QSTR(59521, "timed out: case %g state %g"), G->vr_et_case, G->vr_et_s);
				qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
				// VR_EH_NextCase();
				qc::VR_EH_NextCase();
			}
			// VR_E8_Step();
			qc::VR_E8_Step();
			// else if(vr_et_on == 49)
		}
		else if (G->vr_et_on == 49.0f)
		{
			// if(time - vr_et_t0 > VR_ET_GIVEUP)
			if ((G->time - G->vr_et_t0) > G->MOVETYPE_BOUNCE_)
			{
				// VR_Test_Check(FALSE, sprintf("timed out: state %g", vr_et_s));
				QBUILTIN(qb::sprintf, QSTR(59522, "timed out: state %g"), G->vr_et_s);
				qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
				// VR_SKL_End();
				qc::VR_SKL_End();
				// else
				// VR_SKL_Step();
			}
			else
			{
				qc::VR_SKL_Step();
				// else if(vr_et_on == 29)
			}
		}
		else if (G->vr_et_on == 29.0f)
		{
			// if(time - vr_et_t0 > VR_ET_GIVEUP)
			if ((G->time - G->vr_et_t0) > G->MOVETYPE_BOUNCE_)
			{
				// VR_Test_Check(FALSE, sprintf("timed out: case %g state %g", vr_et_case, vr_et_s));
				QBUILTIN(qb::sprintf, QSTR(59521, "timed out: case %g state %g"), G->vr_et_case, G->vr_et_s);
				qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
				// VR_E9_Next();
				qc::VR_E9_Next();
			}
			// VR_E9_Step();
			qc::VR_E9_Step();
			// else if(vr_et_on == 34)
		}
		else if (G->vr_et_on == 34.0f)
		{
			// if(time - vr_et_t0 > VR_ET_GIVEUP)
			if ((G->time - G->vr_et_t0) > G->MOVETYPE_BOUNCE_)
			{
				// VR_Test_Check(FALSE, sprintf("timed out: case %g state %g", vr_et_case, vr_et_s));
				QBUILTIN(qb::sprintf, QSTR(59521, "timed out: case %g state %g"), G->vr_et_case, G->vr_et_s);
				qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
				// VR_EP_Next();
				qc::VR_EP_Next();
			}
			// VR_EQ_Step();
			qc::VR_EQ_Step();
			// else if(vr_et_on == 52)
		}
		else if (G->vr_et_on == 52.0f)
		{
			// if(time - vr_et_t0 > VR_ET_GIVEUP)
			if ((G->time - G->vr_et_t0) > G->MOVETYPE_BOUNCE_)
			{
				// VR_Test_Check(FALSE, sprintf("timed out: case %g state %g", vr_et_case, vr_et_s));
				QBUILTIN(qb::sprintf, QSTR(59521, "timed out: case %g state %g"), G->vr_et_case, G->vr_et_s);
				qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
				// VR_ED_Next();
				qc::VR_ED_Next();
			}
			// VR_ED_Step();
			qc::VR_ED_Step();
			// else if(vr_et_on == 30)
		}
		else if (G->vr_et_on == 30.0f)
		{
			// if(time - vr_et_t0 > VR_ET_GIVEUP)
			if ((G->time - G->vr_et_t0) > G->MOVETYPE_BOUNCE_)
			{
				// VR_Test_Check(FALSE, sprintf("timed out: case %g state %g", vr_et_case, vr_et_s));
				QBUILTIN(qb::sprintf, QSTR(59521, "timed out: case %g state %g"), G->vr_et_case, G->vr_et_s);
				qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
				// VR_EP_Next();
				qc::VR_EP_Next();
			}
			// VR_EP_Step();
			qc::VR_EP_Step();
			// else if(vr_et_on == 8)
		}
		else if (G->vr_et_on == 8.0f)
		{
			// VR_EH_Scene();
			qc::VR_EH_Scene();
			// else if(vr_et_on == 11)
		}
		else if (G->vr_et_on == 11.0f)
		{
			// if(time - vr_et_t0 > VR_ET_GIVEUP)
			if ((G->time - G->vr_et_t0) > G->MOVETYPE_BOUNCE_)
			{
				// VR_Test_Check(FALSE, sprintf("timed out: case %g state %g", vr_et_case, vr_et_s));
				QBUILTIN(qb::sprintf, QSTR(59521, "timed out: case %g state %g"), G->vr_et_case, G->vr_et_s);
				qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
				// cvar_set("vr_embed", "1");
				QBUILTIN(qb::cvar_set, QSTR(51991, "vr_embed"), QSTR(54853, "1"));
				// VR_EM_NextCase();
				qc::VR_EM_NextCase();
			}
			// VR_EM_Step();
			qc::VR_EM_Step();
			// else if(vr_et_on == 12)
		}
		else if (G->vr_et_on == 12.0f)
		{
			// VR_EM_Scene();
			qc::VR_EM_Scene();
			// else
			// VR_ET_Scene();
		}
		else
		{
			qc::VR_ET_Scene();
			// self = oself;
		}
		break;
	}
	G->self = Ent (oself);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_vr_ets_g ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_vr_ets_g (F(OFS_PARM0));
}
void ArraySet_vr_ets_g ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_vr_ets_g (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_ET_To ()
{
	float *const qg = qcvm->globals;
	qc::VR_ET_To (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_ET_Clean ()
{
	float *const qg = qcvm->globals;
	qc::VR_ET_Clean ();
	QCPP_DONEG();
}
void VR_ET_NextCase ()
{
	float *const qg = qcvm->globals;
	qc::VR_ET_NextCase ();
	QCPP_DONEG();
}
void VR_ET_ThrowSword ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_ET_ThrowSword (F(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2), QV(OFS_PARM3), F(OFS_PARM4));
}
void VR_ET_ThrowAxe ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_ET_ThrowAxe (QV(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2));
}
void VR_ET_SwordAt ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_ET_SwordAt (QV(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void VR_ET_Resolved ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_ET_Resolved (I(OFS_PARM0));
}
void VR_ET_Grunt ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_ET_Grunt (F(OFS_PARM0));
}
void VR_ET_Chest ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_ET_Chest (I(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VR_ET_FaceWall ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_ET_FaceWall (F(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VR_ET_CheckTip ()
{
	float *const qg = qcvm->globals;
	qc::VR_ET_CheckTip (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_ET_Step ()
{
	float *const qg = qcvm->globals;
	qc::VR_ET_Step ();
	QCPP_DONEG();
}
void VR_ET_Kinds ()
{
	float *const qg = qcvm->globals;
	qc::VR_ET_Kinds ();
	QCPP_DONEG();
}
void VR_ET_View ()
{
	float *const qg = qcvm->globals;
	qc::VR_ET_View (I(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void VR_ET_Scene ()
{
	float *const qg = qcvm->globals;
	qc::VR_ET_Scene ();
	QCPP_DONEG();
}
void VR_ET_AfterLoad ()
{
	float *const qg = qcvm->globals;
	qc::VR_ET_AfterLoad ();
	QCPP_DONEG();
}
void VR_EH_Give ()
{
	float *const qg = qcvm->globals;
	qc::VR_EH_Give (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_EH_HandTo ()
{
	float *const qg = qcvm->globals;
	qc::VR_EH_HandTo (QV(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_EH_Blade ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_EH_Blade ();
}
void VR_EH_Target ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_EH_Target (I(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VR_EH_Blow ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_EH_Blow (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
}
void VR_EH_ClearGibs ()
{
	float *const qg = qcvm->globals;
	qc::VR_EH_ClearGibs ();
	QCPP_DONEG();
}
void VR_EH_NextCase ()
{
	float *const qg = qcvm->globals;
	qc::VR_EH_NextCase ();
	QCPP_DONEG();
}
void VR_EH_Step ()
{
	float *const qg = qcvm->globals;
	qc::VR_EH_Step ();
	QCPP_DONEG();
}
void VR_EH_Scene ()
{
	float *const qg = qcvm->globals;
	qc::VR_EH_Scene ();
	QCPP_DONEG();
}
void VR_EM_InHand ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_EM_InHand (QV(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VR_EM_Speed ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_EM_Speed (I(OFS_PARM0));
}
void VR_EM_Walk ()
{
	float *const qg = qcvm->globals;
	qc::VR_EM_Walk (QV(OFS_PARM0));
	QCPP_DONEG();
}
void VR_EM_Blow ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_EM_Blow (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void VR_EM_NextCase ()
{
	float *const qg = qcvm->globals;
	qc::VR_EM_NextCase ();
	QCPP_DONEG();
}
void VR_EM_Step ()
{
	float *const qg = qcvm->globals;
	qc::VR_EM_Step ();
	QCPP_DONEG();
}
void VR_EM_Scene ()
{
	float *const qg = qcvm->globals;
	qc::VR_EM_Scene ();
	QCPP_DONEG();
}
void VR_ETS_Gib ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_ETS_Gib (I(OFS_PARM0), QV(OFS_PARM1));
}
void VR_ETS_OnLine ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_ETS_OnLine (F(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VR_ETB_Step ()
{
	float *const qg = qcvm->globals;
	qc::VR_ETB_Step ();
	QCPP_DONEG();
}
void VR_ETS_Head ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_ETS_Head (I(OFS_PARM0), QV(OFS_PARM1));
}
void VR_ETS_Gripped ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_ETS_Gripped ();
}
void VR_ETS_Side ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_ETS_Side (QV(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VR_ETS_OffHandOn ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_ETS_OffHandOn (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QSETV(OFS_RETURN, r);
}
void VR_ETS_OffHandStep ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_ETS_OffHandStep (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void VR_ETS_PutOn ()
{
	float *const qg = qcvm->globals;
	qc::VR_ETS_PutOn (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_ETS_Blow ()
{
	float *const qg = qcvm->globals;
	qc::VR_ETS_Blow (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void VR_ETS_Off ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_ETS_Off (I(OFS_PARM0), I(OFS_PARM1));
}
void VR_ETS_LetGo ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_ETS_LetGo (I(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2));
}
void VR_ETS_Contact ()
{
	float *const qg = qcvm->globals;
	qc::VR_ETS_Contact (I(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_ETS_ToEmbedOff ()
{
	float *const qg = qcvm->globals;
	qc::VR_ETS_ToEmbedOff (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_ETS_Step ()
{
	float *const qg = qcvm->globals;
	qc::VR_ETS_Step ();
	QCPP_DONEG();
}
void VR_ETW_Blade ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_ETW_Blade (I(OFS_PARM0));
}
void VR_ETW_Step ()
{
	float *const qg = qcvm->globals;
	qc::VR_ETW_Step ();
	QCPP_DONEG();
}
void VR_EF_Pull ()
{
	float *const qg = qcvm->globals;
	qc::VR_EF_Pull (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_EF_Step ()
{
	float *const qg = qcvm->globals;
	qc::VR_EF_Step ();
	QCPP_DONEG();
}
void VR_EC_Next ()
{
	float *const qg = qcvm->globals;
	qc::VR_EC_Next ();
	QCPP_DONEG();
}
void VR_EC_Again ()
{
	float *const qg = qcvm->globals;
	qc::VR_EC_Again (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_EC_Step ()
{
	float *const qg = qcvm->globals;
	qc::VR_EC_Step ();
	QCPP_DONEG();
}
void VR_LA_Gib ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_LA_Gib ();
}
void VR_LA_Again ()
{
	float *const qg = qcvm->globals;
	qc::VR_LA_Again (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_LA_Next ()
{
	float *const qg = qcvm->globals;
	qc::VR_LA_Next ();
	QCPP_DONEG();
}
void VR_LA_Step ()
{
	float *const qg = qcvm->globals;
	qc::VR_LA_Step ();
	QCPP_DONEG();
}
void VR_FS_Deg ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FS_Deg (F(OFS_PARM0));
}
void VR_FS_Step ()
{
	float *const qg = qcvm->globals;
	qc::VR_FS_Step ();
	QCPP_DONEG();
}
void VR_Embed_TestFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_Embed_TestFrame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
