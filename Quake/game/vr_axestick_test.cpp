// vr_axestick_test.cpp -- the game code of QuakeC's vr_axestick_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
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
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int velocity_z = 18;
constexpr int classname = 28;
constexpr int vr_foegrab_hands = 725;
constexpr int vrbits0 = 343;
constexpr int vr_stick_kind = 355;
constexpr int carry_player = 1096;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AxeStick_TestTarget = 3821;
constexpr int VR_AxeStick_TestThrow = 3822;
constexpr int VR_AxeStick_TestReach = 3823;
constexpr int VR_AxeStick_TestHost = 3824;
constexpr int VR_AxeStick_TestReport = 3825;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_busy_hand_is_empty {58441}; // "a busy hand is empty"
constexpr game::StrImm a_busy_hand_takes_nothing {58442}; // "a busy hand takes nothing"
constexpr game::StrImm a_carry_s_release_keeps_the {58443}; // "a carry's release keeps the busy kind"
constexpr game::StrImm a_hand_holding_an_enemy_takes {58448}; // "a hand holding an enemy takes only its hand-over"
constexpr game::StrImm a_hand_holding_the_flashlight_takes {58450}; // "a hand holding the flashlight takes nothing"
constexpr game::StrImm a_stale_fore_end_grip_ends {58446}; // "a stale fore-end grip ends"
constexpr game::StrImm a_stale_tug_ends {58456}; // "a stale tug ends"
constexpr game::StrImm a_tug_makes_the_hand_busy {58453}; // "a tug makes the hand busy"
constexpr game::StrImm an_unarmed_pouch_grenade_held_a {58457}; // "an unarmed pouch grenade held: a round"
constexpr game::StrImm another_kind_s_unbusy_keeps_it {58444}; // "another kind's unbusy keeps it"
constexpr game::StrImm armed_the_hand_s_kind_a {58459}; // "armed: the hand's kind a grenade's at once"
constexpr game::StrImm axe_test_breaking_s_health_g {58435}; // "axe test: breaking %s (health %g, takedamage %g)\n"
constexpr game::StrImm axe_test_hand_throw_roll_0f {58425}; // "axe test: hand throw roll %.0f pitch %.0f yaw %.0f, spin ..."
constexpr game::StrImm axe_test_its_edge_at_v {58438}; // "axe test:   its edge at %v facing %v\n"
constexpr game::StrImm axe_test_kind_g_in_s {58437}; // "axe test: kind %g in %s (health %g, at %v), origin %v ang..."
constexpr game::StrImm axe_test_no_stuck_axe_nl {58429}; // "axe test: no stuck axe\n"
constexpr game::StrImm axe_test_no_target_of_that {58422}; // "axe test: no target of that kind\n"
constexpr game::StrImm axe_test_s_pushed_g_from {58434}; // "axe test: %s pushed (%g) from %v\n"
constexpr game::StrImm axe_test_thrown_s_at_1f {58426}; // "axe test: thrown %s at %.1f m/s (%.0f u/s) from %v, angle..."
constexpr game::StrImm axe_test_you_at_v_head {58436}; // "axe test: you at %v, head %v, view %v\n"
constexpr game::StrImm axe_test_you_moved_v_0f {58430}; // "axe test: you moved %v (%.0f%% of the way), your %s hand ..."
constexpr game::StrImm blade_first {53764}; // "blade first"
constexpr game::StrImm door {55536}; // "door"
constexpr game::StrImm flat {57420}; // "flat"
constexpr game::StrImm func_button {54047}; // "func_button"
constexpr game::StrImm func_door {56900}; // "func_door"
constexpr game::StrImm handle_first {58427}; // "handle first"
constexpr game::StrImm handslot_test {58439}; // "handslot test"
constexpr game::StrImm its_unbusy_frees_it {58445}; // "its unbusy frees it"
constexpr game::StrImm let_go_of_the_hand_empty {58461}; // "let go of: the hand empty and free"
constexpr game::StrImm main {53500}; // "main"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm off {53501}; // "off"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm slot_test {58458}; // "slot test"
constexpr game::StrImm slottest_axe {58452}; // "slottest_axe"
constexpr game::StrImm spinning {58428}; // "spinning"
constexpr game::StrImm test {54850}; // "test"
constexpr game::StrImm test_gib {57672}; // "test_gib"
constexpr game::StrImm the_bits_gone_free_again {58451}; // "the bits gone: free again"
constexpr game::StrImm the_flashlight_s_bit {58449}; // "the flashlight's bit"
constexpr game::StrImm the_foe_grab_s_bit_1 {58447}; // "the foe grab's bit 1: the off hand holds an enemy"
constexpr game::StrImm the_frame_s_check_agrees {58460}; // "the frame's check agrees"
constexpr game::StrImm the_level {54288}; // "the level"
constexpr game::StrImm the_off_hand_may_take_to {58440}; // "the off hand may take to start"
constexpr game::StrImm the_tug_holds_through_the_frame {58454}; // "the tug holds through the frame's check"
constexpr game::StrImm the_tug_over_the_hand_free {58455}; // "the tug over: the hand free"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm vr_test_axe_host {53278}; // "vr_test_axe_host"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_axestick_test.qc:13
Ent VR_AxeStick_TestTarget (Ent self, float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_TestTarget);
	float bestDist, ok, d;
	int best, e;
	glm::vec3 v0;
	// entity best = world;
	best = G->world.ofs ();
	// float bestDist = 100000;
	bestDist = 100000.0f;
	// for(entity e = nextent(world); e; e = nextent(e))
	e = bi::nextent (G->world).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// float ok = FALSE;
		ok = 0.0f;
		// if(xKind == 1)
		switch (qcpp_case (xKind))
		{
			case 1:
				// ok = ((e.flags & FL_MONSTER) && e.health > 0);
				ok = (float)((int)E (e)->flags & (int)qk::FL_MONSTER) && (E (e)->health > 0.0f);
				// else if(xKind == 2)
				break;
			case 2:
				// ok = (e.classname == "door" || e.classname == "func_door"); // (doors.qc names them "door")
				ok = QCPP_SEQ (E (e)->classname, qstr::door) || QCPP_SEQ (E (e)->classname, qstr::func_door);
				// else if(xKind == 3)
				break;
			case 3:
				// ok = (e.vr_rigid && (e.movetype == MOVETYPE_TOSS || e.movetype == MOVETYPE_BOUNCE) && e.classname != "thrown_weapon");
				ok = E (e)->vr_rigid && (E (e)->movetype == qk::MOVETYPE_TOSS || E (e)->movetype == qk::MOVETYPE_BOUNCE) &&
				     QCPP_SNE (E (e)->classname, qstr::thrown_weapon);
				// else if(xKind == 4)
				break;
			case 4:
				// ok = (e.classname == "func_button" && !e.health); // (a shot button: shot, not pressed by a throw)
				ok = QCPP_SEQ (E (e)->classname, qstr::func_button) && !E (e)->health;
				break;
		}
		// float d = vlen((e.absmin + e.absmax) * 0.5 - self.origin);
		v0 = (E (e)->absmin + E (e)->absmax) * 0.5f;
		d = qbi::vlen (v0 - self->origin);
		// if(ok && d < bestDist)
		if (ok && (d < bestDist))
		{
			// best = e;
			best = e;
			// bestDist = d;
			bestDist = d;
		}
		// }
		e = bi::nextent (Ent (e)).ofs ();
	}
	// return best;
	return Ent (best);
}

// vr_axestick_test.qc:46
void VR_AxeStick_TestThrow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_TestThrow);
	float t91;
	int t90;
	float dist, atKind, mode, ternary_77538, speed, hurt, wid, g_, what, t0;
	int target, axe, thing, oldSelf, ternary_77557;
	glm::vec3 F_, eye, c, U_, L_, bf, hp, a, spin, t, w, fw, up, from, v0, v1;
	// makevectors('0 1 0' * self.v_viewangle_y);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (G->self)->v_viewangle.y);
	// vector F = v_forward;
	F_ = G->v_forward;
	// float dist = cvar_hget(cvarh_vr_test_axe_dist);
	dist = qbi::cvar_hget (G->cvarh_vr_test_axe_dist);
	// float atKind = cvar_hget(cvarh_vr_test_axe_at);
	atKind = qbi::cvar_hget (G->cvarh_vr_test_axe_at);
	// entity target = world;
	target = G->world.ofs ();
	// vector eye = self.origin + '0 0 22';
	eye = E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 22.0f);
	// if(atKind > 0)
	if (atKind > 0.0f)
	{
		// target = VR_AxeStick_TestTarget(atKind);
		target = qc::VR_AxeStick_TestTarget (game::self (), atKind).ofs ();
		// if(target == world)
		if (target == G->world.ofs ())
		{
			// dprint("axe test: no target of that kind\n");
			bi::dprint (qstr::axe_test_no_target_of_that);
			// return;
			return;
		}
		// vector c = (target.absmin + target.absmax) * 0.5 + '0 0 1' * cvar_hget(cvarh_vr_test_axe_up); // (_up: above its middle)
		c = ((E (target)->absmin + E (target)->absmax) * 0.5f) +
		    (glm::vec3 (0.0f, 0.0f, 1.0f) * qbi::cvar_hget (G->cvarh_vr_test_axe_up));
		// F = c - eye;
		F_ = c - eye;
		// if(atKind == 4 && (target.movedir_x || target.movedir_y))
		if ((atKind == 4.0f) && (E (target)->movedir.x || E (target)->movedir.y))
		{
			// F = target.movedir; // (into the wall: the way it is pressed)
			F_ = E (target)->movedir;
			// else if(atKind == 2)
		}
		else if (atKind == 2.0f)
		{
			// if(target.size_x <= target.size_y)
			if (E (target)->size.x <= E (target)->size.y)
			{
				// F = '1 0 0' * (F_x >= 0 ? 1 : -1);
				F_ = glm::vec3 (1.0f, 0.0f, 0.0f) * (F_.x >= 0.0f ? 1.0f : -1.0f);
				// else
				// F = '0 1 0' * (F_y >= 0 ? 1 : -1);
			}
			else
			{
				F_ = glm::vec3 (0.0f, 1.0f, 0.0f) * (F_.y >= 0.0f ? 1.0f : -1.0f);
				// F_z = 0;
			}
		}
		F_.z = 0.0f;
		// F = normalize(F);
		F_ = qbi::normalize (F_);
		// if(dist <= 0)
		if (dist <= 0.0f)
		{
			// dist = vlen(c - eye);
			dist = qbi::vlen (c - eye);
		}
		// eye = c - F * dist;
		eye = c - (F_ * dist);
		// setorigin(self, eye - '0 0 22');
		bi::setorigin (G->self, eye - glm::vec3 (0.0f, 0.0f, 22.0f));
		// self.velocity = '0 0 0';
		game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// dist = 0;
		dist = 0.0f;
	}
	// vector U = '0 0 1';
	U_ = glm::vec3 (0.0f, 0.0f, 1.0f);
	// L_x = -F_y;
	L_.x = 0.0f - F_.y;
	// L_y = F_x;
	L_.y = F_.x;
	// L_z = 0;
	L_.z = 0.0f;
	// float mode = cvar_hget(cvarh_vr_test_axe);
	mode = qbi::cvar_hget (G->cvarh_vr_test_axe);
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
	a = bi::vectoangles ((bf * 0.939800024f) + (hp * 0.341699988f));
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
		a = bi::vectoangles (L_ * -1.0f);
	}
	// a_x = a_x * -1; // (MakeThrown turns a view's pitch into a model's)
	a.x = a.x * -1.0f;
	// vector spin = '0 0 0';
	spin = glm::vec3 (0.0f, 0.0f, 0.0f);
	// if(mode >= 4)
	if (mode >= 4.0f)
	{
		// vector t = '0 0 0'; // roll, pitch, yaw
		t = glm::vec3 (0.0f, 0.0f, 0.0f);
		// vector w = '0 0 0'; // about F, L, U
		w = glm::vec3 (0.0f, 0.0f, 0.0f);
		// if(mode == 4) // overhand: end over end
		switch (qcpp_case (mode))
		{
			case 4:
				// t = randomVec(1) * 15;
				t = qc::randomVec (1.0f) * 15.0f;
				// t_y = crandom() * 30;
				t.y = qc::crandom () * 30.0f;
				// w_y = 8 + random() * 8;
				w.y = 8.0f + (qbi::random () * 8.0f);
				// w_x = crandom() * 1.5;
				w.x = qc::crandom () * 1.5f;
				// w_z = crandom() * 1.5;
				w.z = qc::crandom () * 1.5f;
				// else if(mode == 5) // sidearm: the blade level, spun about the upright either way
				break;
			case 5:
				// t_x = 90 + crandom() * 15;
				t.x = 90.0f + (qc::crandom () * 15.0f);
				// t_y = crandom() * 10;
				t.y = qc::crandom () * 10.0f;
				// t_z = crandom() * 30;
				t.z = qc::crandom () * 30.0f;
				// w_z = (random() < 0.5 ? -1 : 1) * (8 + random() * 8);
				ternary_77538 = qbi::random () < 0.5f ? -1.0f : 1.0f;
				w.z = ternary_77538 * (8.0f + (qbi::random () * 8.0f));
				// w_x = crandom() * 1.5;
				w.x = qc::crandom () * 1.5f;
				// w_y = crandom() * 1.5;
				w.y = qc::crandom () * 1.5f;
				// else if(mode == 6) // sloppy: turned and spun any way, end over end the most
				break;
			case 6:
				// t = randomVec(1) * 45;
				t = qc::randomVec (1.0f) * 45.0f;
				// w = randomVec(1) * 6;
				w = qc::randomVec (1.0f) * 6.0f;
				// w_y = w_y + 4 + random() * 8;
				w.y = (w.y + 4.0f) + (qbi::random () * 8.0f);
				// else if(mode == 8) // upright: the handle upright, the blade ahead, pushed (a little turn either way)
				break;
			case 8:
				// t = randomVec(1) * 12;
				t = qc::randomVec (1.0f) * 12.0f;
				// w = randomVec(1) * 1.5;
				w = qc::randomVec (1.0f) * 1.5f;
				// w_y = w_y + crandom() * 3;
				w.y = w.y + (qc::crandom () * 3.0f);
				// else if(mode == 9) // knife-style (a throwing knife's blade grip): the handle ahead, the edge up, flicked end over end
				break;
			case 9:
				// bf = U;
				bf = U_;
				// hp = F * -1;
				hp = F_ * -1.0f;
				// t = randomVec(1) * 15;
				t = qc::randomVec (1.0f) * 15.0f;
				// t_y = crandom() * 20;
				t.y = qc::crandom () * 20.0f;
				// w_y = 6 + random() * 8;
				w.y = 6.0f + (qbi::random () * 8.0f);
				// w_x = crandom() * 1.5;
				w.x = qc::crandom () * 1.5f;
				// w_z = crandom() * 1.5;
				w.z = qc::crandom () * 1.5f;
				// else if(mode == 10) // spear-like: the head ahead, the handle pointing at it, the blade turned any way about it
				break;
			case 10:
				// hp = F;
				hp = F_;
				// bf = VR_AxeStick_Turn(U, F, random() * 360);
				bf = qc::VR_AxeStick_Turn (U_, F_, qbi::random () * 360.0f);
				// t = randomVec(1) * 12;
				t = qc::randomVec (1.0f) * 12.0f;
				// w = randomVec(1) * 1.5;
				w = qc::randomVec (1.0f) * 1.5f;
				// else if(mode == 11) // flat: the blade's side ahead, its plane square to the way it goes, spun in that plane
				break;
			case 11:
				// bf = L * -1;
				bf = L_ * -1.0f;
				// hp = U;
				hp = U_;
				// t = randomVec(1) * 15;
				t = qc::randomVec (1.0f) * 15.0f;
				// w = randomVec(1) * 1.5;
				w = qc::randomVec (1.0f) * 1.5f;
				// w_x = crandom() * 10;
				w.x = qc::crandom () * 10.0f;
				// else if(mode == 12) // handle first: the handle's end ahead, the edge up, hardly turning
				break;
			case 12:
				// bf = U;
				bf = U_;
				// hp = F * -1;
				hp = F_ * -1.0f;
				// t = randomVec(1) * 15;
				t = qc::randomVec (1.0f) * 15.0f;
				// w = randomVec(1) * 1.5;
				w = qc::randomVec (1.0f) * 1.5f;
				break;
		}
		// vector fw = bf * 0.9398 + hp * 0.3417;
		fw = (bf * 0.939800024f) + (hp * 0.341699988f);
		// vector up = hp * 0.9398 - bf * 0.3417;
		up = (hp * 0.939800024f) - (bf * 0.341699988f);
		// fw = VR_AxeStick_Turn(VR_AxeStick_Turn(VR_AxeStick_Turn(fw, F, t_x), L, t_y), U, t_z);
		fw = qc::VR_AxeStick_Turn (qc::VR_AxeStick_Turn (qc::VR_AxeStick_Turn (fw, F_, t.x), L_, t.y), U_, t.z);
		// up = VR_AxeStick_Turn(VR_AxeStick_Turn(VR_AxeStick_Turn(up, F, t_x), L, t_y), U, t_z);
		up = qc::VR_AxeStick_Turn (qc::VR_AxeStick_Turn (qc::VR_AxeStick_Turn (up, F_, t.x), L_, t.y), U_, t.z);
		// a = VR_AxeStick_Angles(fw, up);
		a = qc::VR_AxeStick_Angles (fw, up);
		// spin = F * w_x + L * w_y + U * w_z;
		spin = ((F_ * w.x) + (L_ * w.y)) + (U_ * w.z);
		// t_z, w_x, w_y, w_z));
		bi::dprint (bi::sprintf (qstr::axe_test_hand_throw_roll_0f, t.x, t.y, t.z, w.x, w.y, w.z));
	}
	// if(dist > 0)
	if (dist > 0.0f)
	{
		// traceline(self.origin + '0 0 22', self.origin + '0 0 22' + F * 4000, TRUE, self);
		bi::traceline (E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 22.0f),
		               (E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 22.0f)) + (F_ * 4000.0f),
		               1.0f,
		               G->self);
		// if(trace_fraction < 1)
		if (G->trace_fraction < 1.0f)
		{
			// setorigin(self, self.origin + F * (4000 * trace_fraction - dist));
			bi::setorigin (G->self, E (G->self)->origin + (F_ * ((4000.0f * G->trace_fraction) - dist)));
			// self.velocity = '0 0 0';
			game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		}
		// vector from = self.origin + '0 0 22' + F * 40 + L * cvar_hget(cvarh_vr_test_axe_side); // (clear of your body)
	}
	from = ((E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 22.0f)) + (F_ * 40.0f)) +
	       (L_ * qbi::cvar_hget (G->cvarh_vr_test_axe_side));
	// float speed = cvar_hget(cvarh_vr_test_axe_speed) * VRMetersToUnits();
	t0 = qbi::cvar_hget (G->cvarh_vr_test_axe_speed);
	speed = t0 * qc::VRMetersToUnits ();
	// float hurt = cvar_hget(cvarh_vr_test_axe_damage) != 0;
	hurt = qbi::cvar_hget (G->cvarh_vr_test_axe_damage) != 0.0f;
	// float wid = cvar_hget(cvarh_vr_test_axe_weapon);
	wid = qbi::cvar_hget (G->cvarh_vr_test_axe_weapon);
	// if(wid <= 0)
	if (wid <= 0.0f)
	{
		// wid = WID_AXE;
		wid = WID_AXE;
	}
	// entity axe = CreateThrownWeapon(self, wid, 0, WeaponInst_New(0), from, a, F * speed - self.velocity * VR_Throw_Inherit(self), '0 0 0',
	t90 = qc::WeaponInst_New (0.0f).ofs ();
	v0 = F_ * speed;
	v1 = E (G->self)->velocity;
	t0 = QF (t90);
	v0 = v0 - (v1 * qc::VR_Throw_Inherit (G->self));
	// FALSE, hurt, WeaponIdToThrowDamage(wid));
	t91 = qc::WeaponIdToThrowDamage (wid);
	F (54559) = 0.0f;
	F (54562) = hurt;
	F (54605) = t91;
	axe = QCALLI (qc::CreateThrownWeapon, G->self, wid, 0.0f, t0, from, a, v0, glm::vec3 (0.0f, 0.0f, 0.0f));
	// if(cvar_hget(cvarh_vr_test_axe_weapon) > 0)
	if (qbi::cvar_hget (G->cvarh_vr_test_axe_weapon) > 0.0f)
	{
		// axe.throwdmgspeed = 700 * VRMetersToUnits() / 120;
		Ent (axe).set (&qfields::throwdmgspeed, (700.0f * qc::VRMetersToUnits ()) / 120.0f);
	}
	// if(mode >= 4 && cvar_hget(cvarh_vr_test_axe_loft) && speed > 0)
	if (((mode >= 4.0f) && qbi::cvar_hget (G->cvarh_vr_test_axe_loft)) && (speed > 0.0f))
	{
		// traceline(from, from + F * 4000, TRUE, self);
		bi::traceline (from, from + (F_ * 4000.0f), 1.0f, G->self);
		// float g = (axe.gravity ? axe.gravity : 1) * cvar_hget(cvarh_sv_gravity);
		g_ = (E (axe)->gravity != 0.0f ? E (axe)->gravity : 1.0f) * qbi::cvar_hget (G->cvarh_sv_gravity);
		// if(trace_fraction < 1) // (nothing ahead: not lofted, or it went up at 140 m/s)
		if (G->trace_fraction < 1.0f)
		{
			// axe.velocity_z = axe.velocity_z + 0.5 * g * (4000 * trace_fraction / speed);
			QSETF (axe, fld::velocity_z, 258963, E (axe)->velocity.z + ((0.5f * g_) * ((4000.0f * G->trace_fraction) / speed)));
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
	what = qbi::cvar_hget (G->cvarh_vr_test_axe_what);
	// if(what == 1 || what == 2)
	if ((what == 1.0f) || (what == 2.0f))
	{
		// entity thing = world;
		thing = G->world.ofs ();
		// if(what == 1)
		if (what == 1.0f)
		{
			// thing = spawn();
			thing = bi::spawn ().ofs ();
			// thing.classname = "test_gib";
			Ent (thing).set (&qfields::classname, qstr::test_gib);
			// setmodel(thing, "progs/gib1.mdl");
			bi::setmodel (Ent (thing), qstr::progs_gib1_mdl);
			// setsize(thing, '0 0 0', '0 0 0');
			bi::setsize (Ent (thing), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
			// thing.movetype = MOVETYPE_BOUNCE;
			Ent (thing).set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
			// thing.solid = SOLID_NOT;
			Ent (thing).set (&qfields::solid, qk::SOLID_NOT);
			// thing.vr_rigid = 1;
			Ent (thing).set (&qfields::vr_rigid, 1.0f);
			// setorigin(thing, from);
			bi::setorigin (Ent (thing), from);
			// else
			// entity oldSelf = self;
		}
		else
		{
			oldSelf = G->self.ofs ();
			// self = spawn();
			G->self = Ent (bi::spawn ().ofs ());
			// setorigin(self, from - '16 16 32');
			bi::setorigin (G->self, from - glm::vec3 (16.0f, 16.0f, 32.0f));
			// misc_explobox();
			qc::misc_explobox (game::self ());
			// thing = self;
			thing = G->self.ofs ();
			// self = oldSelf;
			G->self = Ent (oldSelf);
			// thing.takedamage = DAMAGE_NO;
			Ent (thing).set (&qfields::takedamage, qk::DAMAGE_NO);
			// setorigin(thing, from - '16 16 32');
			bi::setorigin (Ent (thing), from - glm::vec3 (16.0f, 16.0f, 32.0f));
			// thing.flags = thing.flags - (thing.flags & FL_ONGROUND);
			Ent (thing).set (&qfields::flags, E (thing)->flags - (float)((int)E (thing)->flags & (int)qk::FL_ONGROUND));
			// thing.angles = axe.angles;
		}
		Ent (thing).set (&qfields::angles, E (axe)->angles);
		// thing.velocity = axe.velocity;
		Ent (thing).set (&qfields::velocity, E (axe)->velocity);
		// thing.vr_spin = axe.vr_spin;
		Ent (thing).set (&qfields::vr_spin, E (axe)->vr_spin);
		// thing.owner = self;
		Ent (thing).set (&qfields::owner, G->self);
		// remove(axe);
		bi::remove (Ent (axe));
		// axe = thing;
		axe = thing;
	}
	// traceline(from, from + F * 2000, FALSE, self);
	bi::traceline (from, from + (F_ * 2000.0f), 0.0f, G->self);
	// mode == 1 ? "flat" : mode == 2 ? "handle first" : mode == 3 ? "spinning" : "blade first",
	// cvar_hget(cvarh_vr_test_axe_speed), speed, from, axe.angles, trace_ent == world ? "the level" : trace_ent.classname,
	ternary_77557 = mode == 1.0f ? qstr::flat.id ()
	                             : (mode == 2.0f ? qstr::handle_first.id ()
	                                             : (mode == 3.0f ? qstr::spinning.id () : qstr::blade_first.id ()));
	// 2000 * trace_fraction));
	bi::dprint (bi::sprintf (qstr::axe_test_thrown_s_at_1f,
	                         ternary_77557,
	                         qbi::cvar_hget (G->cvarh_vr_test_axe_speed),
	                         speed,
	                         from,
	                         E (axe)->angles,
	                         G->trace_ent == G->world ? qstr::the_level.id () : E (G->trace_ent)->classname.id (),
	                         2000.0f * G->trace_fraction));
	// };
}

// vr_axestick_test.qc:284
void VR_AxeStick_TestReach (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_TestReach);
	float hand, up, t1;
	int e, ternary_77506, ternary_77507;
	glm::vec3 d, v3;
	// entity e = VR_AxeStick_Nearest(self.origin);
	e = qc::VR_AxeStick_Nearest (self->origin).ofs ();
	// if(e == world)
	if (e == G->world.ofs ())
	{
		// dprint("axe test: no stuck axe\n");
		bi::dprint (qstr::axe_test_no_stuck_axe_nl);
		// return;
		return;
	}
	// float hand = VRIsHandEmpty(self, cVR_MainHand) ? cVR_MainHand : cVR_OffHand; // (an empty one takes it)
	hand = qc::VRIsHandEmpty (self, qk::cVR_MainHand) != 0.0f ? qk::cVR_MainHand : qk::cVR_OffHand;
	// vector d = forcegrabpoint(e) - VRGetHandPos(hand);
	v3 = bi::forcegrabpoint (Ent (e));
	d = v3 - ((self->handpos * float (hand != qk::cVR_OffHand)) + (self->offhandpos * float (hand == qk::cVR_OffHand)));
	// float up = d_z;
	up = d.z;
	// d_z = 0;
	d.z = 0.0f;
	// tracebox(self.origin, self.mins, self.maxs, self.origin + d, FALSE, self);
	bi::tracebox (self->origin, self->mins, self->maxs, self->origin + d, 0.0f, self);
	// d_z = up;
	d.z = up;
	// setorigin(self, trace_endpos);
	bi::setorigin (self, G->trace_endpos);
	// self.velocity = '0 0 0';
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// trace_fraction * 100, hand == cVR_MainHand ? "main" : "off", e.netname, e.vr_stick_ent == world ? "the level" : e.vr_stick_ent.classname, forcegrabpoint(e)));
	t1 = G->trace_fraction * 100.0f;
	ternary_77506 = hand == qk::cVR_MainHand ? qstr::main.id () : qstr::off.id ();
	ternary_77507 = E (e)->vr_stick_ent == G->world ? qstr::the_level.id () : E (E (e)->vr_stick_ent)->classname.id ();
	bi::forcegrabpoint (Ent (e));
	bi::dprint (
	    bi::sprintf (qstr::axe_test_you_moved_v_0f, d, t1, ternary_77506, E (e)->netname.bits (), ternary_77507, QV (OFS_RETURN)));
	// };
}

// vr_axestick_test.qc:309
void VR_AxeStick_TestHost ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_TestHost);
	float what, pushed;
	int p, e, h;
	// float what = cvar_hget(cvarh_vr_test_axe_host);
	what = qbi::cvar_hget (G->cvarh_vr_test_axe_host);
	// cvar_set("vr_test_axe_host", "0");
	bi::cvar_set (qstr::vr_test_axe_host, qstr::n0);
	// entity p = self;
	p = G->self.ofs ();
	// for(entity e = find(world, classname, "thrown_weapon"); e; e = find(e, classname, "thrown_weapon"))
	e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// entity h = e.vr_stick_ent;
		h = E (e)->vr_stick_ent.ofs ();
		// if(e.weapon != WID_AXE || e.vr_stick_kind != AXESTICK_PROP || h == world)
		if (E (e)->weapon != WID_AXE || E (e)->vr_stick_kind != qk::AXESTICK_PROP || (h == G->world.ofs ()))
		{
			// continue;
			// if(what == 1)
		}
		else if (what == 1.0f)
		{
			// makevectors('0 1 0' * p.v_viewangle_y);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_viewangle.y);
			// float pushed = physicspush(h, (h.absmin + h.absmax) * 0.5, v_right * 140 + '0 0 140');
			pushed = bi::physicspush (Ent (h),
			                          (E (h)->absmin + E (h)->absmax) * 0.5f,
			                          (G->v_right * 140.0f) + glm::vec3 (0.0f, 0.0f, 140.0f));
			// dprint(sprintf("axe test: %s pushed (%g) from %v\n", h.classname, pushed, h.origin));
			bi::dprint (bi::sprintf (qstr::axe_test_s_pushed_g_from, E (h)->classname.bits (), pushed, E (h)->origin));
			// else if(what == 2)
		}
		else if (what == 2.0f)
		{
			// dprint(sprintf("axe test: breaking %s (health %g, takedamage %g)\n", h.classname, h.health, h.takedamage));
			bi::dprint (
			    bi::sprintf (qstr::axe_test_breaking_s_health_g, E (h)->classname.bits (), E (h)->health, E (h)->takedamage));
			// if(h.takedamage)
			if (E (h)->takedamage != 0.0f)
			{
				// T_Damage(h, p, p, 1000);
				qc::T_Damage (Ent (h), Ent (p), Ent (p), 1000.0f);
				// else if(h.touch)
			}
			else if (E (h)->touch)
			{
				// p.health = 10;
				Ent (p).set (&qfields::health, 10.0f);
				// other = p;
				G->other = Ent (p);
				// self = h;
				G->self = Ent (h);
				// self.touch();
				QCALLD (E (G->self)->touch);
				// self = p;
				G->self = Ent (p);
				// p.health = 100;
				Ent (p).set (&qfields::health, 100.0f);
			}
			// }
		}
		e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
	}
	// };
}

// vr_axestick_test.qc:348
void VR_AxeStick_TestReport ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_TestReport);
	int e, ternary;
	// if(cvar_hget(cvarh_vr_test_axe_host))
	if (qbi::cvar_hget (G->cvarh_vr_test_axe_host) != 0.0f)
	{
		// VR_AxeStick_TestHost();
		qc::VR_AxeStick_TestHost ();
	}
	// dprint(sprintf("axe test: you at %v, head %v, view %v\n", self.origin, VRGetHeadPos(self), self.v_viewangle));
	QSETV (OFS_RETURN, qc::VRGetHeadPos (G->self));
	bi::dprint (bi::sprintf (qstr::axe_test_you_at_v_head, E (G->self)->origin, QV (OFS_RETURN), E (G->self)->v_viewangle));
	// for(entity e = find(world, classname, "thrown_weapon"); e; e = find(e, classname, "thrown_weapon"))
	e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.weapon != WID_AXE)
		if (E (e)->weapon != WID_AXE)
		{
			// continue;
			// e.vr_stick_kind, e.vr_stick_ent == world ? "the level" : e.vr_stick_ent.classname,
		}
		else
		{
			if (E (e)->vr_stick_ent == G->world)
			{
				ternary = qstr::the_level.id ();
			}
			else
			{
				ternary = E (E (e)->vr_stick_ent)->classname.id ();
				// e.vr_stick_ent.health, e.vr_stick_ent.origin, e.origin, e.angles, e.movetype));
			}
			bi::dprint (bi::sprintf (qstr::axe_test_kind_g_in_s,
			                         E (e)->vr_stick_kind,
			                         ternary,
			                         E (E (e)->vr_stick_ent)->health,
			                         E (E (e)->vr_stick_ent)->origin,
			                         E (e)->origin,
			                         E (e)->angles,
			                         E (e)->movetype));
			// dprint(sprintf("axe test:   its edge at %v facing %v\n", e.vr_stick_at, e.vr_stick_dir));
			bi::dprint (bi::sprintf (qstr::axe_test_its_edge_at_v, E (e)->vr_stick_at, E (e)->vr_stick_dir));
			// }
		}
		e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
	}
	// };
}

// vr_axestick_test.qc:372
void VR_SlotTest_Run ()
{
	QCPP_ENTERF (3826);
	float h, ternary_77502, foeWas, bitsWas, ternary_77511, t0, t1;
	int e, g_, ternary_77520;
	glm::vec3 v6;
	// float h = cVR_OffHand;
	h = qk::cVR_OffHand;
	// VR_Test_Begin("handslot test");
	qc::VR_Test_Begin (qstr::handslot_test);
	// VR_Test_Check(VR_Hand_Free(self, h, 0), "the off hand may take to start");
	qc::VR_Test_Check (qc::VR_Hand_Free (G->self, h, 0.0f), qstr::the_off_hand_may_take_to);
	// VR_Hand_Busy(self, h, VR_HOLD_SSGGRIP, world, "test");
	qc::VR_Hand_Busy (G->self, h, qk::VR_HOLD_SSGGRIP, G->world, qstr::test);
	// VR_Test_Check(VRIsHandEmpty(self, h), "a busy hand is empty");
	qc::VR_Test_Check (qc::VRIsHandEmpty (G->self, h), qstr::a_busy_hand_is_empty);
	// VR_Test_Check(!VR_Hand_Free(self, h, 0), "a busy hand takes nothing");
	qc::VR_Test_Check (float (!qc::VR_Hand_Free (G->self, h, 0.0f)), qstr::a_busy_hand_takes_nothing);
	// VR_Hand_Release(self, h, "test");
	qc::VR_Hand_Release (G->self, h, qstr::test);
	// VR_Test_Check(VR_Hand_Kind(self, h) == VR_HOLD_SSGGRIP, "a carry's release keeps the busy kind");
	qc::VR_Test_Check (float ((h == qk::cVR_OffHand ? E (G->self)->vr_hold_kind_off : E (G->self)->vr_hold_kind_main) ==
	                          qk::VR_HOLD_SSGGRIP),
	                   qstr::a_carry_s_release_keeps_the);
	// VR_Hand_Unbusy(self, h, VR_HOLD_MAGREHOLD, "test");
	qc::VR_Hand_Unbusy (G->self, h, qk::VR_HOLD_MAGREHOLD, qstr::test);
	// VR_Test_Check(VR_Hand_Kind(self, h) == VR_HOLD_SSGGRIP, "another kind's unbusy keeps it");
	qc::VR_Test_Check (float ((h == qk::cVR_OffHand ? E (G->self)->vr_hold_kind_off : E (G->self)->vr_hold_kind_main) ==
	                          qk::VR_HOLD_SSGGRIP),
	                   qstr::another_kind_s_unbusy_keeps_it);
	// VR_Hand_Unbusy(self, h, VR_HOLD_SSGGRIP, "test");
	qc::VR_Hand_Unbusy (G->self, h, qk::VR_HOLD_SSGGRIP, qstr::test);
	// VR_Test_Check(VR_Hand_Kind(self, h) == VR_HOLD_NONE && VR_Hand_Free(self, h, 0), "its unbusy frees it");
	ternary_77502 = h == qk::cVR_OffHand ? E (G->self)->vr_hold_kind_off : E (G->self)->vr_hold_kind_main;
	qc::VR_Test_Check (float ((ternary_77502 == qk::VR_HOLD_NONE) && qc::VR_Hand_Free (G->self, h, 0.0f)),
	                   qstr::its_unbusy_frees_it);
	// if(!VR_Reload_SsgBreaks(self, cVR_MainHand))
	if (!QI (qc::VR_Reload_SsgBreaks (G->self, qk::cVR_MainHand)))
	{
		// VR_Hand_Busy(self, h, VR_HOLD_SSGGRIP, world, "test");
		qc::VR_Hand_Busy (G->self, h, qk::VR_HOLD_SSGGRIP, G->world, qstr::test);
		// VR_Hand_Check(self, h);
		qc::VR_Hand_Check (G->self, h);
		// VR_Test_Check(VR_Hand_Kind(self, h) == VR_HOLD_NONE, "a stale fore-end grip ends");
		qc::VR_Test_Check (float ((h == qk::cVR_OffHand ? E (G->self)->vr_hold_kind_off : E (G->self)->vr_hold_kind_main) ==
		                          qk::VR_HOLD_NONE),
		                   qstr::a_stale_fore_end_grip_ends);
	}
	// float foeWas = self.vr_foegrab_hands;
	foeWas = E (G->self)->vr_foegrab_hands;
	// float bitsWas = self.vrbits0;
	bitsWas = E (G->self)->vrbits0;
	// self.vr_foegrab_hands = 1;
	QSETF (G->self, fld::vr_foegrab_hands, 259393, 1.0f);
	// VR_Hand_Derive(self);
	qc::VR_Hand_Derive (G->self);
	// VR_Test_Check(VR_FoeGrab_HandHolds(self, h) && !VR_FoeGrab_HandHolds(self, cVR_MainHand),
	// "the foe grab's bit 1: the off hand holds an enemy");
	qc::VR_Test_Check (float (qc::VR_FoeGrab_HandHolds (G->self, h) && !qc::VR_FoeGrab_HandHolds (G->self, qk::cVR_MainHand)),
	                   qstr::the_foe_grab_s_bit_1);
	// VR_Test_Check(!VR_Hand_Free(self, h, 0) && VR_Hand_Free(self, h, VR_HANDFREE_FOE),
	// "a hand holding an enemy takes only its hand-over");
	qc::VR_Test_Check (float (!qc::VR_Hand_Free (G->self, h, 0.0f) && qc::VR_Hand_Free (G->self, h, qk::VR_HANDFREE_FOE)),
	                   qstr::a_hand_holding_an_enemy_takes);
	// self.vr_foegrab_hands = 0;
	QSETF (G->self, fld::vr_foegrab_hands, 259423, 0.0f);
	// self.vrbits0 = self.vrbits0 | QVR_VRBITS0_OFFHAND_BUSY;
	QSETF (G->self, fld::vrbits0, 259427, (float)((int)E (G->self)->vrbits0 | (int)qk::QVR_VRBITS0_OFFHAND_BUSY));
	// VR_Hand_Derive(self);
	qc::VR_Hand_Derive (G->self);
	// VR_Test_Check(VR_Melee_HoldsTorch(self, h) && !VR_FoeGrab_HandHolds(self, h), "the flashlight's bit");
	qc::VR_Test_Check (float (qc::VR_Melee_HoldsTorch (G->self, h) && !qc::VR_FoeGrab_HandHolds (G->self, h)),
	                   qstr::the_flashlight_s_bit);
	// VR_Test_Check(!VR_Hand_Free(self, h, 0), "a hand holding the flashlight takes nothing");
	qc::VR_Test_Check (float (!qc::VR_Hand_Free (G->self, h, 0.0f)), qstr::a_hand_holding_the_flashlight_takes);
	// self.vrbits0 = self.vrbits0 - (self.vrbits0 & QVR_VRBITS0_OFFHAND_BUSY);
	t0 = E (G->self)->vrbits0 - (float)((int)E (G->self)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_BUSY);
	t1 = QF (QCPP_ADDRESS (G->self, fld::vrbits0, 259455));
	QCPP_STOREP (QI (t1), QI (t0));
	// VR_Hand_Derive(self);
	qc::VR_Hand_Derive (G->self);
	// VR_Test_Check(VR_Hand_Kind(self, h) == VR_HOLD_NONE, "the bits gone: free again");
	qc::VR_Test_Check (float ((h == qk::cVR_OffHand ? E (G->self)->vr_hold_kind_off : E (G->self)->vr_hold_kind_main) ==
	                          qk::VR_HOLD_NONE),
	                   qstr::the_bits_gone_free_again);
	// self.vr_foegrab_hands = foeWas;
	QSETF (G->self, fld::vr_foegrab_hands, 259467, foeWas);
	// self.vrbits0 = bitsWas;
	QSETF (G->self, fld::vrbits0, 259469, bitsWas);
	// VR_Hand_Derive(self);
	qc::VR_Hand_Derive (G->self);
	// entity e = spawn();
	e = bi::spawn ().ofs ();
	// e.classname = "slottest_axe";
	QSETI (e, fld::classname, 259475, qstr::slottest_axe.id ());
	// e.vr_stick_kind = AXESTICK_LEVEL;
	QSETF (e, fld::vr_stick_kind, 259477, qk::AXESTICK_LEVEL);
	// VR_AxeStick_Tug(e, self, h);
	qc::VR_AxeStick_Tug (Ent (e), G->self, h);
	// VR_Test_Check(VR_Hand_Kind(self, h) == VR_HOLD_TUG && VR_Hand_BusyEnt(self, h) == e, "a tug makes the hand busy");
	qc::VR_Test_Check (float (((h == qk::cVR_OffHand ? E (G->self)->vr_hold_kind_off : E (G->self)->vr_hold_kind_main) ==
	                           qk::VR_HOLD_TUG) &&
	                          ((h == qk::cVR_OffHand ? E (G->self)->vr_hold_ent_off.ofs ()
	                                                 : E (G->self)->vr_hold_ent_main.ofs ()) == e)),
	                   qstr::a_tug_makes_the_hand_busy);
	// VR_Hand_Check(self, h);
	qc::VR_Hand_Check (G->self, h);
	// VR_Test_Check(VR_Hand_Kind(self, h) == VR_HOLD_TUG, "the tug holds through the frame's check");
	qc::VR_Test_Check (float ((h == qk::cVR_OffHand ? E (G->self)->vr_hold_kind_off : E (G->self)->vr_hold_kind_main) ==
	                          qk::VR_HOLD_TUG),
	                   qstr::the_tug_holds_through_the_frame);
	// VR_AxeStick_EndTug(e);
	qc::VR_AxeStick_EndTug (Ent (e));
	// VR_Test_Check(VR_Hand_Kind(self, h) == VR_HOLD_NONE && VR_Hand_BusyEnt(self, h) == world, "the tug over: the hand free");
	ternary_77511 = h == qk::cVR_OffHand ? E (G->self)->vr_hold_kind_off : E (G->self)->vr_hold_kind_main;
	qc::VR_Test_Check (float ((ternary_77511 == qk::VR_HOLD_NONE) &&
	                          ((h == qk::cVR_OffHand ? E (G->self)->vr_hold_ent_off.ofs ()
	                                                 : E (G->self)->vr_hold_ent_main.ofs ()) == G->world.ofs ())),
	                   qstr::the_tug_over_the_hand_free);
	// VR_Hand_Busy(self, h, VR_HOLD_TUG, e, "test");
	qc::VR_Hand_Busy (G->self, h, qk::VR_HOLD_TUG, Ent (e), qstr::test);
	// VR_Hand_Check(self, h);
	qc::VR_Hand_Check (G->self, h);
	// VR_Test_Check(VR_Hand_Kind(self, h) == VR_HOLD_NONE, "a stale tug ends");
	qc::VR_Test_Check (float ((h == qk::cVR_OffHand ? E (G->self)->vr_hold_kind_off : E (G->self)->vr_hold_kind_main) ==
	                          qk::VR_HOLD_NONE),
	                   qstr::a_stale_tug_ends);
	// remove(e);
	bi::remove (Ent (e));
	// entity g = VR_HandGrenade_Make(self, WID_GRENADE_LAUNCHER, AID_ROCKETS, VRGetEntHandPos(self, h), VRGetEntHandRot(self, h));
	v6 = (E (G->self)->handpos * float (h != qk::cVR_OffHand)) + (E (G->self)->offhandpos * float (h == qk::cVR_OffHand));
	g_ = qc::VR_HandGrenade_Make (G->self,
	                              WID_GRENADE_LAUNCHER,
	                              qk::AID_ROCKETS,
	                              v6,
	                              (E (G->self)->handrot * float (h != qk::cVR_OffHand)) +
	                                  (E (G->self)->offhandrot * float (h == qk::cVR_OffHand)))
	         .ofs ();
	// vr_carry_quiet = TRUE;
	G->vr_carry_quiet = 1.0f;
	// VR_Carry_Start(self, h, g);
	qc::VR_Carry_Start (G->self, h, Ent (g_));
	// vr_carry_quiet = FALSE;
	G->vr_carry_quiet = 0.0f;
	// VR_Test_Check(VR_Hand_Thing(self, h) == g && VR_Hand_Kind(self, h) == VR_HOLD_ROUND, "an unarmed pouch grenade held: a round");
	qc::VR_Test_Check (float (((h == qk::cVR_OffHand ? E (G->self)->offhand_held.ofs ()
	                                                 : E (G->self)->mainhand_held.ofs ()) == g_) &&
	                          ((h == qk::cVR_OffHand ? E (G->self)->vr_hold_kind_off : E (G->self)->vr_hold_kind_main) ==
	                           qk::VR_HOLD_ROUND)),
	                   qstr::an_unarmed_pouch_grenade_held_a);
	// VR_HandGrenade_Arm(g, h, "slot test");
	qc::VR_HandGrenade_Arm (G->self, Ent (g_), h, qstr::slot_test);
	// VR_Test_Check(VR_Hand_Thing(self, h) == g && VR_Hand_Kind(self, h) == VR_HOLD_GRENADE, "armed: the hand's kind a grenade's at once");
	qc::VR_Test_Check (float (((h == qk::cVR_OffHand ? E (G->self)->offhand_held.ofs ()
	                                                 : E (G->self)->mainhand_held.ofs ()) == g_) &&
	                          ((h == qk::cVR_OffHand ? E (G->self)->vr_hold_kind_off : E (G->self)->vr_hold_kind_main) ==
	                           qk::VR_HOLD_GRENADE)),
	                   qstr::armed_the_hand_s_kind_a);
	// VR_Hand_Check(self, h);
	qc::VR_Hand_Check (G->self, h);
	// VR_Test_Check(VR_Hand_Kind(self, h) == VR_HOLD_GRENADE, "the frame's check agrees");
	qc::VR_Test_Check (float ((h == qk::cVR_OffHand ? E (G->self)->vr_hold_kind_off : E (G->self)->vr_hold_kind_main) ==
	                          qk::VR_HOLD_GRENADE),
	                   qstr::the_frame_s_check_agrees);
	// VR_Hand_Release(self, h, "test");
	qc::VR_Hand_Release (G->self, h, qstr::test);
	// g.carry_player = world;
	QSETI (g_, fld::carry_player, 259625, G->world);
	// VR_Test_Check(VR_Hand_Thing(self, h) == world && VR_Hand_Kind(self, h) == VR_HOLD_NONE && VR_Hand_Free(self, h, 0),
	ternary_77520 = h == qk::cVR_OffHand ? E (G->self)->offhand_held.ofs () : E (G->self)->mainhand_held.ofs ();
	// "let go of: the hand empty and free");
	qc::VR_Test_Check (float ((ternary_77520 == G->world.ofs ()) &&
	                          ((h == qk::cVR_OffHand ? E (G->self)->vr_hold_kind_off : E (G->self)->vr_hold_kind_main) == 0.0f) &&
	                          qc::VR_Hand_Free (G->self, h, 0.0f)),
	                   qstr::let_go_of_the_hand_empty);
	// remove(g);
	bi::remove (Ent (g_));
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// };
	QCPP_LEAVE ();
	return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
