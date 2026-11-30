// vr_axestick_test.cpp -- the game code of QuakeC's vr_axestick_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_reload.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_axestick_test.h"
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
constexpr int velocity_z = 18;
constexpr int classname = 28;
constexpr int vr_foegrab_hands = 725;
constexpr int vrbits0 = 343;
constexpr int vr_stick_kind = 355;
constexpr int carry_player = 1096;
} // namespace fld
namespace qb
{
constexpr int nextent = 41;
constexpr int makevectors = 2;
constexpr int dprint = 22;
constexpr int setorigin = 3;
constexpr int vectoangles = 44;
constexpr int sprintf = 65;
constexpr int traceline = 15;
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int remove = 14;
constexpr int forcegrabpoint = 74;
constexpr int tracebox = 208;
constexpr int cvar_set = 49;
constexpr int find = 17;
constexpr int physicspush = 148;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AxeStick_TestTarget = 3821;
constexpr int VR_AxeStick_TestThrow = 3822;
constexpr int VR_AxeStick_TestReach = 3823;
constexpr int VR_AxeStick_TestHost = 3824;
constexpr int VR_AxeStick_TestReport = 3825;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_axestick_test.qc:13
int VR_AxeStick_TestTarget (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_TestTarget, 4);
	const Ent self = game::self ();
	float t1 = F(83710); // (read before written on a path: the VM's slot)
	float bestDist, ok, d, t0;
	int best, e;
	glm::vec3 v0;
	// entity best = world;
	best = G->world.ofs ();
	// float bestDist = 100000;
	bestDist = 100000.0f;
	// for(entity e = nextent(world); e; e = nextent(e))
	e = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// float ok = FALSE;
		ok = 0.0f;
		// if(xKind == 1)
		switch (qcpp_case(xKind))
		{
		case 1:
			// ok = ((e.flags & FL_MONSTER) && e.health > 0);
			t0 = (float)((int)E(e)->flags & (int)G->FL_MONSTER_);
			t1 = t0 != 0.0f;
			if (QI(t1))
			{
				t1 = E(e)->health > 0.0f;
			}
			ok = t0 && t1;
			// else if(xKind == 2)
			break;
		case 2:
			// ok = (e.classname == "door" || e.classname == "func_door"); // (doors.qc names them "door")
			t0 = QCPP_SEQ(E(e)->classname, QSTR(55536, "door"));
			if (!QI(t0))
			{
				t1 = QCPP_SEQ(E(e)->classname, QSTR(56900, "func_door"));
			}
			ok = t0 || t1;
			// else if(xKind == 3)
			break;
		case 3:
			// ok = (e.vr_rigid && (e.movetype == MOVETYPE_TOSS || e.movetype == MOVETYPE_BOUNCE) && e.classname != "thrown_weapon");
			t0 = E(e)->vr_rigid;
			t1 = t0 != 0.0f;
			if (QI(t1))
			{
				t1 = E(e)->movetype == G->QVR_HS_RIGHT_HIP_HOLSTER_ || E(e)->movetype == G->MOVETYPE_BOUNCE_;
			}
			t0 = t0 && t1;
			if (QI(t0))
			{
				t1 = QCPP_SNE(E(e)->classname, QSTR(53762, "thrown_weapon"));
			}
			ok = t0 && t1;
			// else if(xKind == 4)
			break;
		case 4:
			// ok = (e.classname == "func_button" && !e.health); // (a shot button: shot, not pressed by a throw)
			t0 = QCPP_SEQ(E(e)->classname, QSTR(54047, "func_button"));
			if (QI(t0))
			{
				t1 = !E(e)->health;
			}
			ok = t0 && t1;
			break;
		}
		// float d = vlen((e.absmin + e.absmax) * 0.5 - self.origin);
		v0 = (E(e)->absmin + E(e)->absmax) * 0.5f;
		d = qbi::vlen(v0 - self->origin);
		// if(ok && d < bestDist)
		if (ok && (d < bestDist))
		{
			// best = e;
			best = e;
			// bestDist = d;
			bestDist = d;
		}
		// }
		e = QBUILTINI(qb::nextent, e);
	}
	// return best;
	return best;
}

// vr_axestick_test.qc:46
void VR_AxeStick_TestThrow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_TestThrow, 3);
	float t15 = F(83710); // (read before written on a path: the VM's slot)
	float dist, atKind, ternary, ternary_77512, mode, ternary_77538, speed, hurt, wid, g_, ternary_77553, what, t0;
	int target, axe, thing, oldSelf, ternary_77557, ternary_77558, ternary_77559, ternary_77560;
	glm::vec3 F_, eye, c, U_, L_, bf, hp, a, spin, t, w, fw, up, from, v0, v1;
	// makevectors('0 1 0' * self.v_viewangle_y);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(G->self)->v_viewangle.y);
	// vector F = v_forward;
	F_ = G->v_forward;
	// float dist = cvar_hget(cvarh_vr_test_axe_dist);
	dist = qbi::cvar_hget(G->cvarh_vr_test_axe_dist);
	// float atKind = cvar_hget(cvarh_vr_test_axe_at);
	atKind = qbi::cvar_hget(G->cvarh_vr_test_axe_at);
	// entity target = world;
	target = G->world.ofs ();
	// vector eye = self.origin + '0 0 22';
	eye = E(G->self)->origin + glm::vec3(0.0f, 0.0f, 22.0f);
	// if(atKind > 0)
	if (atKind > 0.0f)
	{
		// target = VR_AxeStick_TestTarget(atKind);
		target = qc::VR_AxeStick_TestTarget(atKind);
		// if(target == world)
		if (target == G->world.ofs ())
		{
			// dprint("axe test: no target of that kind\n");
			QBUILTIN(qb::dprint, QSTR(58422, "axe test: no target of that kind\n"));
			// return;
			return;
		}
		// vector c = (target.absmin + target.absmax) * 0.5 + '0 0 1' * cvar_hget(cvarh_vr_test_axe_up); // (_up: above its middle)
		v0 = (E(target)->absmin + E(target)->absmax) * 0.5f;
		v1 = glm::vec3(0.0f, 0.0f, 1.0f) * qbi::cvar_hget(G->cvarh_vr_test_axe_up);
		c = v0 + v1;
		// F = c - eye;
		F_ = c - eye;
		// if(atKind == 4 && (target.movedir_x || target.movedir_y))
		t0 = atKind == 4.0f;
		if (QI(t0))
		{
			t15 = E(target)->movedir.x;
			t15 = t15 || E(target)->movedir.y;
		}
		if (t0 && t15)
		{
			// F = target.movedir; // (into the wall: the way it is pressed)
			F_ = E(target)->movedir;
			// else if(atKind == 2)
		}
		else if (atKind == 2.0f)
		{
			// if(target.size_x <= target.size_y)
			if (E(target)->size.x <= E(target)->size.y)
			{
				// F = '1 0 0' * (F_x >= 0 ? 1 : -1);
				if (F_.x >= 0.0f)
				{
					ternary = 1.0f;
				}
				else
				{
					ternary = -1.0f;
				}
				F_ = glm::vec3(1.0f, 0.0f, 0.0f) * ternary;
				// else
				// F = '0 1 0' * (F_y >= 0 ? 1 : -1);
			}
			else
			{
				if (F_.y >= 0.0f)
				{
					ternary_77512 = 1.0f;
				}
				else
				{
					ternary_77512 = -1.0f;
				}
				F_ = glm::vec3(0.0f, 1.0f, 0.0f) * ternary_77512;
				// F_z = 0;
			}
		}
		F_.z = 0.0f;
		// F = normalize(F);
		F_ = qbi::normalize(F_);
		// if(dist <= 0)
		if (dist <= 0.0f)
		{
			// dist = vlen(c - eye);
			dist = qbi::vlen(c - eye);
		}
		// eye = c - F * dist;
		eye = c - (F_ * dist);
		// setorigin(self, eye - '0 0 22');
		QBUILTIN(qb::setorigin, G->self, eye - glm::vec3(0.0f, 0.0f, 22.0f));
		// self.velocity = '0 0 0';
		game::self ().set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// dist = 0;
		dist = 0.0f;
	}
	// vector U = '0 0 1';
	U_ = glm::vec3(0.0f, 0.0f, 1.0f);
	// L_x = -F_y;
	L_.x = 0.0f - F_.y;
	// L_y = F_x;
	L_.y = F_.x;
	// L_z = 0;
	L_.z = 0.0f;
	// float mode = cvar_hget(cvarh_vr_test_axe);
	mode = qbi::cvar_hget(G->cvarh_vr_test_axe);
	// vector bf = F;
	bf = F_;
	// vector hp = U;
	hp = U_;
	// if(mode == 2)
	if (mode == 2.0f)
	{
		// bf = U;
		bf = U_;
		// hp = F * -1; // the handle's end ahead
		hp = F_ * -1.0f;
	}
	// vector a = vectoangles(bf * 0.9398 + hp * 0.3417);
	a = QBUILTINV(qb::vectoangles, (bf * 0.939800024f) + (hp * 0.341699988f));
	// if(mode == 2)
	if (mode == 2.0f)
	{
		// a_z = 180; // (its forward tilted back past the upright: vectoangles turns it round, the roll turns it back)
		a.z = 180.0f;
	}
	// if(mode == 1)
	if (mode == 1.0f)
	{
		// a = vectoangles(L * -1); // its forward to the right: its left (y, across the blade) ahead
		a = QBUILTINV(qb::vectoangles, L_ * -1.0f);
	}
	// a_x = a_x * -1; // (MakeThrown turns a view's pitch into a model's)
	a.x = a.x * -1.0f;
	// vector spin = '0 0 0';
	spin = glm::vec3(0.0f, 0.0f, 0.0f);
	// if(mode >= 4)
	if (mode >= 4.0f)
	{
		// vector t = '0 0 0'; // roll, pitch, yaw
		t = glm::vec3(0.0f, 0.0f, 0.0f);
		// vector w = '0 0 0'; // about F, L, U
		w = glm::vec3(0.0f, 0.0f, 0.0f);
		// if(mode == 4) // overhand: end over end
		switch (qcpp_case(mode))
		{
		case 4:
			// t = randomVec(1) * 15;
			t = qc::randomVec(1.0f) * 15.0f;
			// t_y = crandom() * 30;
			t.y = qc::crandom() * 30.0f;
			// w_y = 8 + random() * 8;
			t0 = qbi::random() * 8.0f;
			w.y = 8.0f + t0;
			// w_x = crandom() * 1.5;
			w.x = qc::crandom() * 1.5f;
			// w_z = crandom() * 1.5;
			w.z = qc::crandom() * 1.5f;
			// else if(mode == 5) // sidearm: the blade level, spun about the upright either way
			break;
		case 5:
			// t_x = 90 + crandom() * 15;
			t0 = qc::crandom() * 15.0f;
			t.x = 90.0f + t0;
			// t_y = crandom() * 10;
			t.y = qc::crandom() * 10.0f;
			// t_z = crandom() * 30;
			t.z = qc::crandom() * 30.0f;
			// w_z = (random() < 0.5 ? -1 : 1) * (8 + random() * 8);
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				ternary_77538 = -1.0f;
			}
			else
			{
				ternary_77538 = 1.0f;
			}
			t0 = qbi::random() * 8.0f;
			w.z = ternary_77538 * (8.0f + t0);
			// w_x = crandom() * 1.5;
			w.x = qc::crandom() * 1.5f;
			// w_y = crandom() * 1.5;
			w.y = qc::crandom() * 1.5f;
			// else if(mode == 6) // sloppy: turned and spun any way, end over end the most
			break;
		case 6:
			// t = randomVec(1) * 45;
			t = qc::randomVec(1.0f) * 45.0f;
			// w = randomVec(1) * 6;
			w = qc::randomVec(1.0f) * 6.0f;
			// w_y = w_y + 4 + random() * 8;
			t0 = w.y + 4.0f;
			t15 = qbi::random() * 8.0f;
			w.y = t0 + t15;
			// else if(mode == 8) // upright: the handle upright, the blade ahead, pushed (a little turn either way)
			break;
		case 8:
			// t = randomVec(1) * 12;
			t = qc::randomVec(1.0f) * 12.0f;
			// w = randomVec(1) * 1.5;
			w = qc::randomVec(1.0f) * 1.5f;
			// w_y = w_y + crandom() * 3;
			t0 = qc::crandom() * 3.0f;
			w.y = w.y + t0;
			// else if(mode == 9) // knife-style (a throwing knife's blade grip): the handle ahead, the edge up, flicked end over end
			break;
		case 9:
			// bf = U;
			bf = U_;
			// hp = F * -1;
			hp = F_ * -1.0f;
			// t = randomVec(1) * 15;
			t = qc::randomVec(1.0f) * 15.0f;
			// t_y = crandom() * 20;
			t.y = qc::crandom() * 20.0f;
			// w_y = 6 + random() * 8;
			t0 = qbi::random() * 8.0f;
			w.y = 6.0f + t0;
			// w_x = crandom() * 1.5;
			w.x = qc::crandom() * 1.5f;
			// w_z = crandom() * 1.5;
			w.z = qc::crandom() * 1.5f;
			// else if(mode == 10) // spear-like: the head ahead, the handle pointing at it, the blade turned any way about it
			break;
		case 10:
			// hp = F;
			hp = F_;
			// bf = VR_AxeStick_Turn(U, F, random() * 360);
			t0 = qbi::random() * 360.0f;
			bf = qc::VR_AxeStick_Turn(U_, F_, t0);
			// t = randomVec(1) * 12;
			t = qc::randomVec(1.0f) * 12.0f;
			// w = randomVec(1) * 1.5;
			w = qc::randomVec(1.0f) * 1.5f;
			// else if(mode == 11) // flat: the blade's side ahead, its plane square to the way it goes, spun in that plane
			break;
		case 11:
			// bf = L * -1;
			bf = L_ * -1.0f;
			// hp = U;
			hp = U_;
			// t = randomVec(1) * 15;
			t = qc::randomVec(1.0f) * 15.0f;
			// w = randomVec(1) * 1.5;
			w = qc::randomVec(1.0f) * 1.5f;
			// w_x = crandom() * 10;
			w.x = qc::crandom() * 10.0f;
			// else if(mode == 12) // handle first: the handle's end ahead, the edge up, hardly turning
			break;
		case 12:
			// bf = U;
			bf = U_;
			// hp = F * -1;
			hp = F_ * -1.0f;
			// t = randomVec(1) * 15;
			t = qc::randomVec(1.0f) * 15.0f;
			// w = randomVec(1) * 1.5;
			w = qc::randomVec(1.0f) * 1.5f;
			break;
		}
		// vector fw = bf * 0.9398 + hp * 0.3417;
		fw = (bf * 0.939800024f) + (hp * 0.341699988f);
		// vector up = hp * 0.9398 - bf * 0.3417;
		up = (hp * 0.939800024f) - (bf * 0.341699988f);
		// fw = VR_AxeStick_Turn(VR_AxeStick_Turn(VR_AxeStick_Turn(fw, F, t_x), L, t_y), U, t_z);
		fw = qc::VR_AxeStick_Turn(qc::VR_AxeStick_Turn(qc::VR_AxeStick_Turn(fw, F_, t.x), L_, t.y), U_, t.z);
		// up = VR_AxeStick_Turn(VR_AxeStick_Turn(VR_AxeStick_Turn(up, F, t_x), L, t_y), U, t_z);
		up = qc::VR_AxeStick_Turn(qc::VR_AxeStick_Turn(qc::VR_AxeStick_Turn(up, F_, t.x), L_, t.y), U_, t.z);
		// a = VR_AxeStick_Angles(fw, up);
		a = qc::VR_AxeStick_Angles(fw, up);
		// spin = F * w_x + L * w_y + U * w_z;
		v0 = (F_ * w.x) + (L_ * w.y);
		spin = v0 + (U_ * w.z);
		// t_z, w_x, w_y, w_z));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58425, "axe test: hand throw roll %.0f pitch %.0f yaw %.0f, spin %.1..."), t.x, t.y, t.z, w.x, w.y, w.z));
	}
	// if(dist > 0)
	if (dist > 0.0f)
	{
		// traceline(self.origin + '0 0 22', self.origin + '0 0 22' + F * 4000, TRUE, self);
		QBUILTIN(qb::traceline, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 22.0f), (E(G->self)->origin + glm::vec3(0.0f, 0.0f, 22.0f)) + (F_ * 4000.0f), G->TRUE_, G->self);
		// if(trace_fraction < 1)
		if (G->trace_fraction < 1.0f)
		{
			// setorigin(self, self.origin + F * (4000 * trace_fraction - dist));
			QBUILTIN(qb::setorigin, G->self, E(G->self)->origin + (F_ * ((4000.0f * G->trace_fraction) - dist)));
			// self.velocity = '0 0 0';
			game::self ().set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		}
		// vector from = self.origin + '0 0 22' + F * 40 + L * cvar_hget(cvarh_vr_test_axe_side); // (clear of your body)
	}
	v0 = (E(G->self)->origin + glm::vec3(0.0f, 0.0f, 22.0f)) + (F_ * 40.0f);
	v1 = L_ * qbi::cvar_hget(G->cvarh_vr_test_axe_side);
	from = v0 + v1;
	// float speed = cvar_hget(cvarh_vr_test_axe_speed) * VRMetersToUnits();
	t0 = qbi::cvar_hget(G->cvarh_vr_test_axe_speed);
	speed = t0 * qc::VRMetersToUnits();
	// float hurt = cvar_hget(cvarh_vr_test_axe_damage) != 0;
	hurt = qbi::cvar_hget(G->cvarh_vr_test_axe_damage) != 0.0f;
	// float wid = cvar_hget(cvarh_vr_test_axe_weapon);
	wid = qbi::cvar_hget(G->cvarh_vr_test_axe_weapon);
	// if(wid <= 0)
	if (wid <= 0.0f)
	{
		// wid = WID_AXE;
		wid = 2.0f;
	}
	// entity axe = CreateThrownWeapon(self, wid, 0, WeaponInst_New(0), from, a, F * speed - self.velocity * VR_Throw_Inherit(self), '0 0 0',
	I(OFS_RETURN) = qc::WeaponInst_New(0.0f);
	v0 = F_ * speed;
	v1 = E(G->self)->velocity;
	t0 = F(OFS_RETURN);
	v1 = v1 * qc::VR_Throw_Inherit(G->self.ofs ());
	v0 = v0 - v1;
	// FALSE, hurt, WeaponIdToThrowDamage(wid));
	F(OFS_RETURN) = qc::WeaponIdToThrowDamage(wid);
	F(54559) = G->cVR_OffHand;
	F(54562) = hurt;
	F(54605) = F(OFS_RETURN);
	axe = QCALLI(qc::CreateThrownWeapon, G->self, wid, 0.0f, t0, from, a, v0, glm::vec3(0.0f, 0.0f, 0.0f));
	// if(cvar_hget(cvarh_vr_test_axe_weapon) > 0)
	t0 = qbi::cvar_hget(G->cvarh_vr_test_axe_weapon) > 0.0f;
	if (QI(t0))
	{
		// axe.throwdmgspeed = 700 * VRMetersToUnits() / 120;
		t0 = 700.0f * qc::VRMetersToUnits();
		Ent (axe).set (&qfields::throwdmgspeed, t0 / 120.0f);
	}
	// if(mode >= 4 && cvar_hget(cvarh_vr_test_axe_loft) && speed > 0)
	t0 = mode >= 4.0f;
	if (QI(t0))
	{
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_test_axe_loft);
	}
	if ((t0 && F(OFS_RETURN)) && (speed > 0.0f))
	{
		// traceline(from, from + F * 4000, TRUE, self);
		QBUILTIN(qb::traceline, from, from + (F_ * 4000.0f), G->TRUE_, G->self);
		// float g = (axe.gravity ? axe.gravity : 1) * cvar_hget(cvarh_sv_gravity);
		if (E(axe)->gravity != 0.0f)
		{
			ternary_77553 = E(axe)->gravity;
		}
		else
		{
			ternary_77553 = 1.0f;
		}
		g_ = ternary_77553 * qbi::cvar_hget(G->cvarh_sv_gravity);
		// if(trace_fraction < 1) // (nothing ahead: not lofted, or it went up at 140 m/s)
		if (G->trace_fraction < 1.0f)
		{
			// axe.velocity_z = axe.velocity_z + 0.5 * g * (4000 * trace_fraction / speed);
			t0 = E(axe)->velocity.z + ((0.5f * g_) * ((4000.0f * G->trace_fraction) / speed));
			QSETF(axe, fld::velocity_z, 258963, t0);
		}
		// if(mode == 3)
	}
	if (mode == 3.0f)
	{
		// axe.vr_spin = L * 12; // end over end (rad/s), its top going ahead, the blade coming down
		Ent (axe).set (&qfields::vr_spin, L_ * 12.0f);
	}
	// if(mode >= 4)
	if (mode >= 4.0f)
	{
		// axe.vr_spin = spin;
		Ent (axe).set (&qfields::vr_spin, spin);
	}
	// float what = cvar_hget(cvarh_vr_test_axe_what);
	what = qbi::cvar_hget(G->cvarh_vr_test_axe_what);
	// if(what == 1 || what == 2)
	if ((what == 1.0f) || (what == 2.0f))
	{
		// entity thing = world;
		thing = G->world.ofs ();
		// if(what == 1)
		if (what == 1.0f)
		{
			// thing = spawn();
			thing = QBUILTINI(qb::spawn);
			// thing.classname = "test_gib";
			Ent (thing).set (&qfields::classname, game::Str (QSTR(57672, "test_gib")));
			// setmodel(thing, "progs/gib1.mdl");
			QBUILTIN(qb::setmodel, thing, QSTR(53702, "progs/gib1.mdl"));
			// setsize(thing, '0 0 0', '0 0 0');
			QBUILTIN(qb::setsize, thing, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
			// thing.movetype = MOVETYPE_BOUNCE;
			Ent (thing).set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
			// thing.solid = SOLID_NOT;
			Ent (thing).set (&qfields::solid, 0.0f);
			// thing.vr_rigid = 1;
			Ent (thing).set (&qfields::vr_rigid, 1.0f);
			// setorigin(thing, from);
			QBUILTIN(qb::setorigin, thing, from);
			// else
			// entity oldSelf = self;
		}
		else
		{
			oldSelf = G->self.ofs ();
			// self = spawn();
			G->self = Ent (QBUILTINI(qb::spawn));
			// setorigin(self, from - '16 16 32');
			QBUILTIN(qb::setorigin, G->self, from - glm::vec3(16.0f, 16.0f, 32.0f));
			// misc_explobox();
			qc::misc_explobox();
			// thing = self;
			thing = G->self.ofs ();
			// self = oldSelf;
			G->self = Ent (oldSelf);
			// thing.takedamage = DAMAGE_NO;
			Ent (thing).set (&qfields::takedamage, 0.0f);
			// setorigin(thing, from - '16 16 32');
			QBUILTIN(qb::setorigin, thing, from - glm::vec3(16.0f, 16.0f, 32.0f));
			// thing.flags = thing.flags - (thing.flags & FL_ONGROUND);
			t0 = E(thing)->flags - (float)((int)E(thing)->flags & (int)G->FL_ONGROUND_);
			Ent (thing).set (&qfields::flags, t0);
			// thing.angles = axe.angles;
		}
		Ent (thing).set (&qfields::angles, E(axe)->angles);
		// thing.velocity = axe.velocity;
		Ent (thing).set (&qfields::velocity, E(axe)->velocity);
		// thing.vr_spin = axe.vr_spin;
		Ent (thing).set (&qfields::vr_spin, E(axe)->vr_spin);
		// thing.owner = self;
		Ent (thing).set (&qfields::owner, G->self);
		// remove(axe);
		QBUILTIN(qb::remove, axe);
		// axe = thing;
		axe = thing;
	}
	// traceline(from, from + F * 2000, FALSE, self);
	QBUILTIN(qb::traceline, from, from + (F_ * 2000.0f), G->cVR_OffHand, G->self);
	// mode == 1 ? "flat" : mode == 2 ? "handle first" : mode == 3 ? "spinning" : "blade first",
	if (mode == 1.0f)
	{
		ternary_77557 = QSTR(57420, "flat");
	}
	else
	{
		if (mode == 2.0f)
		{
			ternary_77558 = QSTR(58427, "handle first");
		}
		else
		{
			if (mode == 3.0f)
			{
				ternary_77559 = QSTR(58428, "spinning");
			}
			else
			{
				ternary_77559 = QSTR(53764, "blade first");
			}
			ternary_77558 = ternary_77559;
		}
		ternary_77557 = ternary_77558;
		// cvar_hget(cvarh_vr_test_axe_speed), speed, from, axe.angles, trace_ent == world ? "the level" : trace_ent.classname,
	}
	t15 = qbi::cvar_hget(G->cvarh_vr_test_axe_speed);
	if (G->trace_ent == G->world)
	{
		ternary_77560 = QSTR(54288, "the level");
	}
	else
	{
		ternary_77560 = E(G->trace_ent)->classname.id ();
		// 2000 * trace_fraction));
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58426, "axe test: thrown %s at %.1f m/s (%.0f u/s) from %v, angles %..."), ternary_77557, t15, speed, from, E(axe)->angles, ternary_77560, 2000.0f * G->trace_fraction));
	// };
}

// vr_axestick_test.qc:284
void VR_AxeStick_TestReach ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_TestReach, 2);
	const Ent self = game::self ();
	float hand, ternary, up, t0, t1;
	int e, ternary_77506, ternary_77507;
	glm::vec3 d, v3;
	// entity e = VR_AxeStick_Nearest(self.origin);
	e = qc::VR_AxeStick_Nearest(self->origin);
	// if(e == world)
	if (e == G->world.ofs ())
	{
		// dprint("axe test: no stuck axe\n");
		QBUILTIN(qb::dprint, QSTR(58429, "axe test: no stuck axe\n"));
		// return;
		return;
	}
	// float hand = VRIsHandEmpty(self, cVR_MainHand) ? cVR_MainHand : cVR_OffHand; // (an empty one takes it)
	t0 = qc::VRIsHandEmpty(G->self.ofs (), G->TRUE_) != 0.0f;
	if (QI(t0))
	{
		ternary = G->TRUE_;
	}
	else
	{
		ternary = G->cVR_OffHand;
	}
	hand = ternary;
	// vector d = forcegrabpoint(e) - VRGetHandPos(hand);
	v3 = QBUILTINV(qb::forcegrabpoint, e);
	d = v3 - ((self->handpos * float(hand != G->cVR_OffHand)) + (self->offhandpos * float(hand == G->cVR_OffHand)));
	// float up = d_z;
	up = d.z;
	// d_z = 0;
	d.z = 0.0f;
	// tracebox(self.origin, self.mins, self.maxs, self.origin + d, FALSE, self);
	QBUILTIN(qb::tracebox, self->origin, self->mins, self->maxs, self->origin + d, G->cVR_OffHand, G->self);
	// d_z = up;
	d.z = up;
	// setorigin(self, trace_endpos);
	QBUILTIN(qb::setorigin, G->self, G->trace_endpos);
	// self.velocity = '0 0 0';
	self.set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// trace_fraction * 100, hand == cVR_MainHand ? "main" : "off", e.netname, e.vr_stick_ent == world ? "the level" : e.vr_stick_ent.classname, forcegrabpoint(e)));
	t1 = G->trace_fraction * 100.0f;
	if (hand == G->TRUE_)
	{
		ternary_77506 = QSTR(53500, "main");
	}
	else
	{
		ternary_77506 = QSTR(53501, "off");
	}
	if (E(e)->vr_stick_ent == G->world)
	{
		ternary_77507 = QSTR(54288, "the level");
	}
	else
	{
		ternary_77507 = E(E(e)->vr_stick_ent)->classname.id ();
	}
	QBUILTIN(qb::forcegrabpoint, e);
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58430, "axe test: you moved %v (%.0f%% of the way), your %s hand on ..."), d, t1, ternary_77506, E(e)->netname.bits (), ternary_77507, QV(OFS_RETURN)));
	// };
}

// vr_axestick_test.qc:309
void VR_AxeStick_TestHost ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_TestHost, 2);
	float t1 = F(83711); // (read before written on a path: the VM's slot)
	float what, pushed, t0;
	int p, e, h;
	glm::vec3 v0;
	// float what = cvar_hget(cvarh_vr_test_axe_host);
	what = qbi::cvar_hget(G->cvarh_vr_test_axe_host);
	// cvar_set("vr_test_axe_host", "0");
	QBUILTIN(qb::cvar_set, QSTR(53278, "vr_test_axe_host"), QSTR(53525, "0"));
	// entity p = self;
	p = G->self.ofs ();
	// for(entity e = find(world, classname, "thrown_weapon"); e; e = find(e, classname, "thrown_weapon"))
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// entity h = e.vr_stick_ent;
		h = E(e)->vr_stick_ent.ofs ();
		// if(e.weapon != WID_AXE || e.vr_stick_kind != AXESTICK_PROP || h == world)
		t0 = E(e)->weapon != 2.0f || E(e)->vr_stick_kind != G->VR_ATT_DAGGER_;
		t1 = h == G->world.ofs ();
		if (t0 || t1)
		{
			// continue;
			// if(what == 1)
		}
		else if (what == 1.0f)
		{
			// makevectors('0 1 0' * p.v_viewangle_y);
			QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->v_viewangle.y);
			// float pushed = physicspush(h, (h.absmin + h.absmax) * 0.5, v_right * 140 + '0 0 140');
			v0 = (E(h)->absmin + E(h)->absmax) * 0.5f;
			pushed = QBUILTINF(qb::physicspush, h, v0, (G->v_right * 140.0f) + glm::vec3(0.0f, 0.0f, 140.0f));
			// dprint(sprintf("axe test: %s pushed (%g) from %v\n", h.classname, pushed, h.origin));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58434, "axe test: %s pushed (%g) from %v\n"), E(h)->classname.bits (), pushed, E(h)->origin));
			// else if(what == 2)
		}
		else if (what == 2.0f)
		{
			// dprint(sprintf("axe test: breaking %s (health %g, takedamage %g)\n", h.classname, h.health, h.takedamage));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58435, "axe test: breaking %s (health %g, takedamage %g)\n"), E(h)->classname.bits (), E(h)->health, E(h)->takedamage));
			// if(h.takedamage)
			if (E(h)->takedamage != 0.0f)
			{
				// T_Damage(h, p, p, 1000);
				qc::T_Damage(h, p, p, 1000.0f);
				// else if(h.touch)
			}
			else if (E(h)->touch)
			{
				// p.health = 10;
				Ent (p).set (&qfields::health, 10.0f);
				// other = p;
				G->other = Ent (p);
				// self = h;
				G->self = Ent (h);
				// self.touch();
				QCALLD(E(G->self)->touch);
				// self = p;
				G->self = Ent (p);
				// p.health = 100;
				Ent (p).set (&qfields::health, 100.0f);
			}
			// }
		}
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(53762, "thrown_weapon"));
	}
	// };
}

// vr_axestick_test.qc:348
void VR_AxeStick_TestReport ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_TestReport, 2);
	float t0;
	int e, ternary;
	// if(cvar_hget(cvarh_vr_test_axe_host))
	t0 = qbi::cvar_hget(G->cvarh_vr_test_axe_host) != 0.0f;
	if (QI(t0))
	{
		// VR_AxeStick_TestHost();
		qc::VR_AxeStick_TestHost();
	}
	// dprint(sprintf("axe test: you at %v, head %v, view %v\n", self.origin, VRGetHeadPos(self), self.v_viewangle));
	QSETV(OFS_RETURN, qc::VRGetHeadPos(G->self.ofs ()));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58436, "axe test: you at %v, head %v, view %v\n"), E(G->self)->origin, QV(OFS_RETURN), E(G->self)->v_viewangle));
	// for(entity e = find(world, classname, "thrown_weapon"); e; e = find(e, classname, "thrown_weapon"))
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.weapon != WID_AXE)
		if (E(e)->weapon != 2.0f)
		{
			// continue;
			// e.vr_stick_kind, e.vr_stick_ent == world ? "the level" : e.vr_stick_ent.classname,
		}
		else
		{
			if (E(e)->vr_stick_ent == G->world)
			{
				ternary = QSTR(54288, "the level");
			}
			else
			{
				ternary = E(E(e)->vr_stick_ent)->classname.id ();
				// e.vr_stick_ent.health, e.vr_stick_ent.origin, e.origin, e.angles, e.movetype));
			}
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58437, "axe test: kind %g in %s (health %g, at %v), origin %v angles..."), E(e)->vr_stick_kind, ternary, E(E(e)->vr_stick_ent)->health, E(E(e)->vr_stick_ent)->origin, E(e)->origin, E(e)->angles, E(e)->movetype));
			// dprint(sprintf("axe test:   its edge at %v facing %v\n", e.vr_stick_at, e.vr_stick_dir));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58438, "axe test:   its edge at %v facing %v\n"), E(e)->vr_stick_at, E(e)->vr_stick_dir));
			// }
		}
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(53762, "thrown_weapon"));
	}
	// };
}

// vr_axestick_test.qc:372
void VR_SlotTest_Run ()
{
	QCPP_ENTERF(3826, 3);
	float t3 = F(83713); // (read before written on a path: the VM's slot)
	float h, ternary, ternary_77501, ternary_77502, ternary_77503, foeWas, bitsWas, ternary_77506, ternary_77508, ternary_77510, ternary_77511, ternary_77513, ternary_77516, ternary_77518, ternary_77519, ternary_77521, t0, t1, t2;
	int e, ternary_77509, ternary_77512, g_, ternary_77515, ternary_77517, ternary_77520;
	glm::vec3 v6;
	// float h = cVR_OffHand;
	h = 0.0f;
	// VR_Test_Begin("handslot test");
	qc::VR_Test_Begin(QSTR(58439, "handslot test"));
	// VR_Test_Check(VR_Hand_Free(self, h, 0), "the off hand may take to start");
	qc::VR_Test_Check(qc::VR_Hand_Free(G->self.ofs (), h, 0.0f), QSTR(58440, "the off hand may take to start"));
	// VR_Hand_Busy(self, h, VR_HOLD_SSGGRIP, world, "test");
	qc::VR_Hand_Busy(G->self.ofs (), h, G->FL_CLIENT_, G->world.ofs (), QSTR(54850, "test"));
	// VR_Test_Check(VRIsHandEmpty(self, h), "a busy hand is empty");
	qc::VR_Test_Check(qc::VRIsHandEmpty(G->self.ofs (), h), QSTR(58441, "a busy hand is empty"));
	// VR_Test_Check(!VR_Hand_Free(self, h, 0), "a busy hand takes nothing");
	qc::VR_Test_Check(float(!qc::VR_Hand_Free(G->self.ofs (), h, 0.0f)), QSTR(58442, "a busy hand takes nothing"));
	// VR_Hand_Release(self, h, "test");
	qc::VR_Hand_Release(G->self.ofs (), h, QSTR(54850, "test"));
	// VR_Test_Check(VR_Hand_Kind(self, h) == VR_HOLD_SSGGRIP, "a carry's release keeps the busy kind");
	if (h == G->cVR_OffHand)
	{
		ternary = E(G->self)->vr_hold_kind_off;
	}
	else
	{
		ternary = E(G->self)->vr_hold_kind_main;
	}
	qc::VR_Test_Check(float(ternary == G->FL_CLIENT_), QSTR(58443, "a carry's release keeps the busy kind"));
	// VR_Hand_Unbusy(self, h, VR_HOLD_MAGREHOLD, "test");
	qc::VR_Hand_Unbusy(G->self.ofs (), h, G->QVR_HS_RIGHT_UPPER_HOLSTER_, QSTR(54850, "test"));
	// VR_Test_Check(VR_Hand_Kind(self, h) == VR_HOLD_SSGGRIP, "another kind's unbusy keeps it");
	if (h == G->cVR_OffHand)
	{
		ternary_77501 = E(G->self)->vr_hold_kind_off;
	}
	else
	{
		ternary_77501 = E(G->self)->vr_hold_kind_main;
	}
	qc::VR_Test_Check(float(ternary_77501 == G->FL_CLIENT_), QSTR(58444, "another kind's unbusy keeps it"));
	// VR_Hand_Unbusy(self, h, VR_HOLD_SSGGRIP, "test");
	qc::VR_Hand_Unbusy(G->self.ofs (), h, G->FL_CLIENT_, QSTR(54850, "test"));
	// VR_Test_Check(VR_Hand_Kind(self, h) == VR_HOLD_NONE && VR_Hand_Free(self, h, 0), "its unbusy frees it");
	if (h == G->cVR_OffHand)
	{
		ternary_77502 = E(G->self)->vr_hold_kind_off;
	}
	else
	{
		ternary_77502 = E(G->self)->vr_hold_kind_main;
	}
	t0 = ternary_77502 == G->cVR_OffHand;
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VR_Hand_Free(G->self.ofs (), h, 0.0f);
	}
	qc::VR_Test_Check(float(t0 && F(OFS_RETURN)), QSTR(58445, "its unbusy frees it"));
	// if(!VR_Reload_SsgBreaks(self, cVR_MainHand))
	t0 = qc::VR_Reload_SsgBreaks(G->self.ofs (), G->TRUE_);
	if (!QI(t0))
	{
		// VR_Hand_Busy(self, h, VR_HOLD_SSGGRIP, world, "test");
		qc::VR_Hand_Busy(G->self.ofs (), h, G->FL_CLIENT_, G->world.ofs (), QSTR(54850, "test"));
		// VR_Hand_Check(self, h);
		qc::VR_Hand_Check(G->self.ofs (), h);
		// VR_Test_Check(VR_Hand_Kind(self, h) == VR_HOLD_NONE, "a stale fore-end grip ends");
		if (h == G->cVR_OffHand)
		{
			ternary_77503 = E(G->self)->vr_hold_kind_off;
		}
		else
		{
			ternary_77503 = E(G->self)->vr_hold_kind_main;
		}
		qc::VR_Test_Check(float(ternary_77503 == G->cVR_OffHand), QSTR(58446, "a stale fore-end grip ends"));
	}
	// float foeWas = self.vr_foegrab_hands;
	foeWas = E(G->self)->vr_foegrab_hands;
	// float bitsWas = self.vrbits0;
	bitsWas = E(G->self)->vrbits0;
	// self.vr_foegrab_hands = 1;
	QSETF(G->self, fld::vr_foegrab_hands, 259393, 1.0f);
	// VR_Hand_Derive(self);
	qc::VR_Hand_Derive(G->self.ofs ());
	// VR_Test_Check(VR_FoeGrab_HandHolds(self, h) && !VR_FoeGrab_HandHolds(self, cVR_MainHand),
	t0 = qc::VR_FoeGrab_HandHolds(G->self.ofs (), h);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = !qc::VR_FoeGrab_HandHolds(G->self.ofs (), G->TRUE_);
	}
	// "the foe grab's bit 1: the off hand holds an enemy");
	qc::VR_Test_Check(float(t0 && t1), QSTR(58447, "the foe grab's bit 1: the off hand holds an enemy"));
	// VR_Test_Check(!VR_Hand_Free(self, h, 0) && VR_Hand_Free(self, h, VR_HANDFREE_FOE),
	t0 = !qc::VR_Hand_Free(G->self.ofs (), h, 0.0f);
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VR_Hand_Free(G->self.ofs (), h, G->VR_ATT_DAGGER_);
	}
	// "a hand holding an enemy takes only its hand-over");
	qc::VR_Test_Check(float(t0 && F(OFS_RETURN)), QSTR(58448, "a hand holding an enemy takes only its hand-over"));
	// self.vr_foegrab_hands = 0;
	QSETF(G->self, fld::vr_foegrab_hands, 259423, 0.0f);
	// self.vrbits0 = self.vrbits0 | QVR_VRBITS0_OFFHAND_BUSY;
	QSETF(G->self, fld::vrbits0, 259427, (float)((int)E(G->self)->vrbits0 | (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_));
	// VR_Hand_Derive(self);
	qc::VR_Hand_Derive(G->self.ofs ());
	// VR_Test_Check(VR_Melee_HoldsTorch(self, h) && !VR_FoeGrab_HandHolds(self, h), "the flashlight's bit");
	t0 = qc::VR_Melee_HoldsTorch(G->self.ofs (), h);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = !qc::VR_FoeGrab_HandHolds(G->self.ofs (), h);
	}
	qc::VR_Test_Check(float(t0 && t1), QSTR(58449, "the flashlight's bit"));
	// VR_Test_Check(!VR_Hand_Free(self, h, 0), "a hand holding the flashlight takes nothing");
	qc::VR_Test_Check(float(!qc::VR_Hand_Free(G->self.ofs (), h, 0.0f)), QSTR(58450, "a hand holding the flashlight takes nothing"));
	// self.vrbits0 = self.vrbits0 - (self.vrbits0 & QVR_VRBITS0_OFFHAND_BUSY);
	t0 = E(G->self)->vrbits0 - (float)((int)E(G->self)->vrbits0 & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
	t1 = QF(QCPP_ADDRESS(G->self, fld::vrbits0, 259455));
	QCPP_STOREP(QI(t1), QI(t0));
	// VR_Hand_Derive(self);
	qc::VR_Hand_Derive(G->self.ofs ());
	// VR_Test_Check(VR_Hand_Kind(self, h) == VR_HOLD_NONE, "the bits gone: free again");
	if (h == G->cVR_OffHand)
	{
		ternary_77506 = E(G->self)->vr_hold_kind_off;
	}
	else
	{
		ternary_77506 = E(G->self)->vr_hold_kind_main;
	}
	qc::VR_Test_Check(float(ternary_77506 == G->cVR_OffHand), QSTR(58451, "the bits gone: free again"));
	// self.vr_foegrab_hands = foeWas;
	QSETF(G->self, fld::vr_foegrab_hands, 259467, foeWas);
	// self.vrbits0 = bitsWas;
	QSETF(G->self, fld::vrbits0, 259469, bitsWas);
	// VR_Hand_Derive(self);
	qc::VR_Hand_Derive(G->self.ofs ());
	// entity e = spawn();
	e = QBUILTINI(qb::spawn);
	// e.classname = "slottest_axe";
	QSETI(e, fld::classname, 259475, QSTR(58452, "slottest_axe"));
	// e.vr_stick_kind = AXESTICK_LEVEL;
	QSETF(e, fld::vr_stick_kind, 259477, G->TRUE_);
	// VR_AxeStick_Tug(e, self, h);
	qc::VR_AxeStick_Tug(e, G->self.ofs (), h);
	// VR_Test_Check(VR_Hand_Kind(self, h) == VR_HOLD_TUG && VR_Hand_BusyEnt(self, h) == e, "a tug makes the hand busy");
	if (h == G->cVR_OffHand)
	{
		ternary_77508 = E(G->self)->vr_hold_kind_off;
	}
	else
	{
		ternary_77508 = E(G->self)->vr_hold_kind_main;
	}
	t0 = ternary_77508 == G->MOVETYPE_BOUNCE_;
	if (QI(t0))
	{
		if (h == G->cVR_OffHand)
		{
			ternary_77509 = E(G->self)->vr_hold_ent_off.ofs ();
		}
		else
		{
			ternary_77509 = E(G->self)->vr_hold_ent_main.ofs ();
		}
		t1 = ternary_77509 == e;
	}
	qc::VR_Test_Check(float(t0 && t1), QSTR(58453, "a tug makes the hand busy"));
	// VR_Hand_Check(self, h);
	qc::VR_Hand_Check(G->self.ofs (), h);
	// VR_Test_Check(VR_Hand_Kind(self, h) == VR_HOLD_TUG, "the tug holds through the frame's check");
	if (h == G->cVR_OffHand)
	{
		ternary_77510 = E(G->self)->vr_hold_kind_off;
	}
	else
	{
		ternary_77510 = E(G->self)->vr_hold_kind_main;
	}
	qc::VR_Test_Check(float(ternary_77510 == G->MOVETYPE_BOUNCE_), QSTR(58454, "the tug holds through the frame's check"));
	// VR_AxeStick_EndTug(e);
	qc::VR_AxeStick_EndTug(e);
	// VR_Test_Check(VR_Hand_Kind(self, h) == VR_HOLD_NONE && VR_Hand_BusyEnt(self, h) == world, "the tug over: the hand free");
	if (h == G->cVR_OffHand)
	{
		ternary_77511 = E(G->self)->vr_hold_kind_off;
	}
	else
	{
		ternary_77511 = E(G->self)->vr_hold_kind_main;
	}
	t0 = ternary_77511 == G->cVR_OffHand;
	if (QI(t0))
	{
		if (h == G->cVR_OffHand)
		{
			ternary_77512 = E(G->self)->vr_hold_ent_off.ofs ();
		}
		else
		{
			ternary_77512 = E(G->self)->vr_hold_ent_main.ofs ();
		}
		t1 = ternary_77512 == G->world.ofs ();
	}
	qc::VR_Test_Check(float(t0 && t1), QSTR(58455, "the tug over: the hand free"));
	// VR_Hand_Busy(self, h, VR_HOLD_TUG, e, "test");
	qc::VR_Hand_Busy(G->self.ofs (), h, G->MOVETYPE_BOUNCE_, e, QSTR(54850, "test"));
	// VR_Hand_Check(self, h);
	qc::VR_Hand_Check(G->self.ofs (), h);
	// VR_Test_Check(VR_Hand_Kind(self, h) == VR_HOLD_NONE, "a stale tug ends");
	if (h == G->cVR_OffHand)
	{
		ternary_77513 = E(G->self)->vr_hold_kind_off;
	}
	else
	{
		ternary_77513 = E(G->self)->vr_hold_kind_main;
	}
	qc::VR_Test_Check(float(ternary_77513 == G->cVR_OffHand), QSTR(58456, "a stale tug ends"));
	// remove(e);
	QBUILTIN(qb::remove, e);
	// entity g = VR_HandGrenade_Make(self, WID_GRENADE_LAUNCHER, AID_ROCKETS, VRGetEntHandPos(self, h), VRGetEntHandRot(self, h));
	v6 = (E(G->self)->handpos * float(h != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(h == G->cVR_OffHand));
	g_ = qc::VR_HandGrenade_Make(G->self.ofs (), 8.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, v6, (E(G->self)->handrot * float(h != G->cVR_OffHand)) + (E(G->self)->offhandrot * float(h == G->cVR_OffHand)));
	// vr_carry_quiet = TRUE;
	G->vr_carry_quiet = G->TRUE_;
	// VR_Carry_Start(self, h, g);
	qc::VR_Carry_Start(G->self.ofs (), h, g_);
	// vr_carry_quiet = FALSE;
	G->vr_carry_quiet = G->cVR_OffHand;
	// VR_Test_Check(VR_Hand_Thing(self, h) == g && VR_Hand_Kind(self, h) == VR_HOLD_ROUND, "an unarmed pouch grenade held: a round");
	if (h == G->cVR_OffHand)
	{
		ternary_77515 = E(G->self)->offhand_held.ofs ();
	}
	else
	{
		ternary_77515 = E(G->self)->mainhand_held.ofs ();
	}
	t2 = ternary_77515 == g_;
	if (QI(t2))
	{
		if (h == G->cVR_OffHand)
		{
			ternary_77516 = E(G->self)->vr_hold_kind_off;
		}
		else
		{
			ternary_77516 = E(G->self)->vr_hold_kind_main;
		}
		t3 = ternary_77516 == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	qc::VR_Test_Check(float(t2 && t3), QSTR(58457, "an unarmed pouch grenade held: a round"));
	// VR_HandGrenade_Arm(g, h, "slot test");
	qc::VR_HandGrenade_Arm(g_, h, QSTR(58458, "slot test"));
	// VR_Test_Check(VR_Hand_Thing(self, h) == g && VR_Hand_Kind(self, h) == VR_HOLD_GRENADE, "armed: the hand's kind a grenade's at once");
	if (h == G->cVR_OffHand)
	{
		ternary_77517 = E(G->self)->offhand_held.ofs ();
	}
	else
	{
		ternary_77517 = E(G->self)->mainhand_held.ofs ();
	}
	t2 = ternary_77517 == g_;
	if (QI(t2))
	{
		if (h == G->cVR_OffHand)
		{
			ternary_77518 = E(G->self)->vr_hold_kind_off;
		}
		else
		{
			ternary_77518 = E(G->self)->vr_hold_kind_main;
		}
		t3 = ternary_77518 == G->AID_LAVA_NAILS_;
	}
	qc::VR_Test_Check(float(t2 && t3), QSTR(58459, "armed: the hand's kind a grenade's at once"));
	// VR_Hand_Check(self, h);
	qc::VR_Hand_Check(G->self.ofs (), h);
	// VR_Test_Check(VR_Hand_Kind(self, h) == VR_HOLD_GRENADE, "the frame's check agrees");
	if (h == G->cVR_OffHand)
	{
		ternary_77519 = E(G->self)->vr_hold_kind_off;
	}
	else
	{
		ternary_77519 = E(G->self)->vr_hold_kind_main;
	}
	qc::VR_Test_Check(float(ternary_77519 == G->AID_LAVA_NAILS_), QSTR(58460, "the frame's check agrees"));
	// VR_Hand_Release(self, h, "test");
	qc::VR_Hand_Release(G->self.ofs (), h, QSTR(54850, "test"));
	// g.carry_player = world;
	QSETI(g_, fld::carry_player, 259625, G->world);
	// VR_Test_Check(VR_Hand_Thing(self, h) == world && VR_Hand_Kind(self, h) == VR_HOLD_NONE && VR_Hand_Free(self, h, 0),
	if (h == G->cVR_OffHand)
	{
		ternary_77520 = E(G->self)->offhand_held.ofs ();
	}
	else
	{
		ternary_77520 = E(G->self)->mainhand_held.ofs ();
	}
	t2 = ternary_77520 == G->world.ofs ();
	if (QI(t2))
	{
		if (h == G->cVR_OffHand)
		{
			ternary_77521 = E(G->self)->vr_hold_kind_off;
		}
		else
		{
			ternary_77521 = E(G->self)->vr_hold_kind_main;
		}
		t3 = ternary_77521 == G->cVR_OffHand;
	}
	t2 = t2 && t3;
	if (QI(t2))
	{
		F(OFS_RETURN) = qc::VR_Hand_Free(G->self.ofs (), h, 0.0f);
	}
	// "let go of: the hand empty and free");
	qc::VR_Test_Check(float(t2 && F(OFS_RETURN)), QSTR(58461, "let go of: the hand empty and free"));
	// remove(g);
	QBUILTIN(qb::remove, g_);
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AxeStick_TestTarget ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_AxeStick_TestTarget (F(OFS_PARM0));
}
void VR_AxeStick_TestThrow ()
{
	float *const qg = qcvm->globals;
	qc::VR_AxeStick_TestThrow ();
	QCPP_DONEG();
}
void VR_AxeStick_TestReach ()
{
	float *const qg = qcvm->globals;
	qc::VR_AxeStick_TestReach ();
	QCPP_DONEG();
}
void VR_AxeStick_TestHost ()
{
	float *const qg = qcvm->globals;
	qc::VR_AxeStick_TestHost ();
	QCPP_DONEG();
}
void VR_AxeStick_TestReport ()
{
	float *const qg = qcvm->globals;
	qc::VR_AxeStick_TestReport ();
	QCPP_DONEG();
}
void VR_SlotTest_Run ()
{
	float *const qg = qcvm->globals;
	qc::VR_SlotTest_Run ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
