// weapons_test.cpp -- the game code of QuakeC's weapons_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/weapons.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/orig_mon_enforcer.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "gview/weapons_test.h"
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
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Test_HitRay = 3303;
constexpr int VR_Test_HitsMode = 3304;
constexpr int VR_Test_Hits = 3305;
constexpr int VR_Test_MissileTouch = 3306;
constexpr int VR_Test_Missiles = 3307;
constexpr int VR_Test_MissilesReport = 3308;
constexpr int VR_Test_Fire = 3309;
constexpr int VR_Test_FireFrom = 3310;
constexpr int VR_GrenShot_TestShoot = 3311;
constexpr int VR_Test_HeldProp = 3312;
constexpr int VR_GrenShot_TestDud = 3313;
constexpr int VR_Test_CrateCover = 3314;
constexpr int VR_Test_CrateCoverReport = 3315;
constexpr int VR_TestSpawn_FacingYaw = 3316;
constexpr int VR_Test_Fling = 3317;
constexpr int VR_Throw_Test2H_Print = 3318;
constexpr int VR_Throw_Test2H = 3319;
constexpr int VR_Throw_TestUp = 3320;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm asleep {57667}; // "asleep"
constexpr game::StrImm awake_after_you {57666}; // "awake, after you"
constexpr game::StrImm away_from_it {57670}; // ", away from it"
constexpr game::StrImm can_t_see {57665}; // "can't see"
constexpr game::StrImm chest_ring_d_24_on_it {57638}; // " chest ring %d/24 on it (%d head, %d limb, %d legs);"
constexpr game::StrImm cover_test_large_crate_at_v {57660}; // "cover test: large crate at %v (box %v .. %v), grunt at %v..."
constexpr game::StrImm cover_test_no_grunt_crate_cover {57662}; // "cover test: no grunt (Crate Cover first)\n"
constexpr game::StrImm cover_test_the_grunt_s_you {57663}; // "cover test: the grunt %s you (your head %.0f units up), %s\n"
constexpr game::StrImm crouch_behind_the_large_crate_nl {57661}; // "Crouch behind the large crate:\nthe grunt shouldn't see y..."
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm f_startsolid_d_its_solid_d {57630}; // " (%f, startsolid %d, its solid %d)"
constexpr game::StrImm fling_test_no_monster_or_no {57668}; // "fling test: no monster or no prop\n"
constexpr game::StrImm fling_test_s_1f_kg_at {57669}; // "fling test: %s (%.1f kg) at %s, %.1f m/s (%.0f u/s)%s; it..."
constexpr game::StrImm grapple_corners_d_6_middle_d {57636}; // " grapple corners %d/6, middle %d/1; melee corners %d/6, m..."
constexpr game::StrImm grenade {53559}; // "grenade"
constexpr game::StrImm hit_s_at_3f_3f_3f {57648}; // "hit %s at %.3f %.3f %.3f\n"
constexpr game::StrImm hittest_head_ray_d_the_rest {57633}; // "hittest head ray %d: the rest point %f from the head's mi..."
constexpr game::StrImm hittest_no_monster_nl {57640}; // "hittest: no monster\n"
constexpr game::StrImm hittest_s_at_v_size_v {57628}; // "hittest %s at %v size %v %v, solid %d;"
constexpr game::StrImm hittest_s_s_corner_rays_d {57635}; // "hittest %s %s: corner rays %d/6 on it (%d on to the world..."
constexpr game::StrImm hittest_s_s_d {57642}; // "hittest %s: %s %d:"
constexpr game::StrImm hook {54432}; // "hook"
constexpr game::StrImm it {57643}; // "it"
constexpr game::StrImm item_shells {51081}; // "item_shells"
constexpr game::StrImm main {53500}; // "main"
constexpr game::StrImm melee_head_ring_d_24_on {57639}; // " melee head ring %d/24 on it (%d head)\n"
constexpr game::StrImm missile {55215}; // "missile"
constexpr game::StrImm model {57634}; // "model"
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm n2h_test_2f_s_after_the {57671}; // "2h test: %.2f s after the throw: main hand strikes %g, of..."
constexpr game::StrImm n2h_test_before_main_hand_strikes {57673}; // "2h test: before: main hand strikes %g, off hand %g, the g..."
constexpr game::StrImm n2h_test_the_off_hand_let {57674}; // "2h test: the off hand let go first: main hand strikes %g,..."
constexpr game::StrImm nail {57641}; // "nail"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm nothing {54842}; // "nothing"
constexpr game::StrImm off {53501}; // "off"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm progs_grenade_mdl {54214}; // "progs/grenade.mdl"
constexpr game::StrImm progs_missile_mdl {56739}; // "progs/missile.mdl"
constexpr game::StrImm progs_s_spike_mdl {57018}; // "progs/s_spike.mdl"
constexpr game::StrImm rocket {53558}; // "rocket"
constexpr game::StrImm sees {57664}; // "SEES"
constexpr game::StrImm something_else {57644}; // "something else"
constexpr game::StrImm spike {55218}; // "spike"
constexpr game::StrImm test_a_dud_hand_grenade_on {57659}; // "test: a dud hand grenade on the floor at %v, %.0f units a..."
constexpr game::StrImm test_a_hand_grenade_in_the {57651}; // "test: a hand grenade in the main hand\n"
constexpr game::StrImm test_a_hand_grenade_in_the_2 {57652}; // "test: a hand grenade in the off hand\n"
constexpr game::StrImm test_fire_shot_from_3f_3f {57646}; // "test fire: shot from %.3f %.3f %.3f dir %.5f %.5f %.5f "
constexpr game::StrImm test_gib {57672}; // "test_gib"
constexpr game::StrImm test_no_crate_or_barrel_nl {57653}; // "test: no crate or barrel\n"
constexpr game::StrImm test_no_grenade_to_shoot_nl {57649}; // "test: no grenade to shoot\n"
constexpr game::StrImm test_no_hand_grenade_taken_nl {57658}; // "test: no hand grenade taken\n"
constexpr game::StrImm test_no_s_nl {57655}; // "test: no %s\n"
constexpr game::StrImm test_s_health_0f_in_the {57654}; // "test: %s (health %.0f) in the off hand\n"
constexpr game::StrImm test_s_s_in_the_s {57656}; // "test: %s (%s) in the %s hand\n"
constexpr game::StrImm test_shooting_s_s_s_at {57650}; // "test: shooting %s (%s's) at %v, %.0f units away, %.0f u/s..."
constexpr game::StrImm test_the_off_hand_isn_t {57657}; // "test: the off hand isn't empty\n"
constexpr game::StrImm the_middle_ray_from_v_met {57629}; // " the middle ray from %v met %s (at %v) at %v"
constexpr game::StrImm the_world {55813}; // "the world"
constexpr game::StrImm through_d_teleporter_s_in_at {57647}; // "through %d teleporter(s) (in at %v, out at %v, on along %v) "
constexpr game::StrImm throw_test_no_prop_nl {57675}; // "throw test: no prop\n"
constexpr game::StrImm throw_test_s_thrown_up_from {57682}; // "throw test: %s thrown up from %v at %.1f m/s; your health..."
constexpr game::StrImm thrown_corners_d_6_middle_d {57637}; // " thrown corners %d/6, middle %d/1; head ring %d/24 on it ..."
constexpr game::StrImm touched_s_nl {57645}; // " touched %s\n"
constexpr game::StrImm vr_bayonet {55084}; // "vr_bayonet"
constexpr game::StrImm vr_brick {55070}; // "vr_brick"
constexpr game::StrImm vr_rock {55071}; // "vr_rock"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// weapons_test.qc:14
float VR_Test_HitRay (Ent self, Ent xTarget, glm::vec3 xFrom, glm::vec3 xTo, float xFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Test_HitRay);
	// traceline(xFrom, xTo, xFlags, self);
	bi::traceline (xFrom, xTo, xFlags, self);
	// return trace_ent == xTarget;
	return G->trace_ent == xTarget;
}

// weapons_test.qc:20
void VR_Test_HitsMode (Ent self, Ent t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Test_HitsMode);
	float halfw, halfh, gunFlags, onC, behindC, onB, meleeC, meleeB, thrownC, thrownB, grappleC, grappleB, k, sx, sz,
	    mt, heads, headOn, chestOn, chestHead, chestLimb, chestLegs, meleeHeadOn, meleeHeads, mb, hasHead, yaw, a,
	    mt_77555, reg, t11;
	int mode;
	glm::vec3 lo, hi, c, dir, side, at, chest, head, r, v0, v1;
	// vector lo = t.origin + t.mins;
	lo = E (t)->origin + E (t)->mins;
	// vector hi = t.origin + t.maxs;
	hi = E (t)->origin + E (t)->maxs;
	// vector c = (lo + hi) * 0.5;
	c = (lo + hi) * 0.5f;
	// vector dir = c - self.origin;
	dir = c - self->origin;
	// dir_z = 0;
	dir.z = 0.0f;
	// dir = normalize(dir);
	dir = qbi::normalize (dir);
	// side_x = -dir_y;
	side.x = 0.0f - dir.y;
	// side_y = dir_x;
	side.y = dir.x;
	// side_z = 0;
	side.z = 0.0f;
	// float halfw = (t.maxs_x - t.mins_x) * 0.5 - 2;
	halfw = ((E (t)->maxs.x - E (t)->mins.x) * 0.5f) - 2.0f;
	// float halfh = (t.maxs_z - t.mins_z) * 0.5 - 2;
	halfh = ((E (t)->maxs.z - E (t)->mins.z) * 0.5f) - 2.0f;
	// float gunFlags = MOVE_HITGIBS | MOVE_HITMODEL;
	gunFlags = 768.0f;
	// float onC = 0, behindC = 0, onB = 0, meleeC = 0, meleeB = 0, thrownC = 0, thrownB = 0, grappleC = 0, grappleB = 0;
	onC = 0.0f;
	behindC = 0.0f;
	onB = 0.0f;
	meleeC = 0.0f;
	meleeB = 0.0f;
	thrownC = 0.0f;
	thrownB = 0.0f;
	grappleC = 0.0f;
	grappleB = 0.0f;
	// for(k = 0; k < 6; ++k)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < 6.0f))
			break;
		// float sx = 1, sz = 1;
		sx = 1.0f;
		sz = 1.0f;
		// if(k & 1) { sx = -1; }
		if ((float)((int)k & (int)1.0f) != 0.0f)
		{
			sx = -1.0f;
		}
		// if(k >= 4) { sz = 0; } else if(k >= 2) { sz = -0.5; } // (low: beside the legs, above the floor)
		if (k >= 4.0f)
		{
			sz = 0.0f;
		}
		else if (k >= 2.0f)
		{
			sz = -0.5f;
		}
		// at = c + side * halfw * sx + '0 0 1' * halfh * sz;
		at = (c + ((side * halfw) * sx)) + ((glm::vec3 (0.0f, 0.0f, 1.0f) * halfh) * sz);
		// if(VR_Test_HitRay(t, at - dir * 64, at + dir * 128, gunFlags)) { onC++; }
		t11 = qc::VR_Test_HitRay (self, t, at - (dir * 64.0f), at + (dir * 128.0f), gunFlags) != 0.0f;
		if (QI (t11))
		{
			onC = onC + 1.0f;
			// else if(trace_fraction < 1 && trace_ent == world) { behindC++; }
		}
		else if ((G->trace_fraction < 1.0f) && (G->trace_ent == G->world))
		{
			behindC = behindC + 1.0f;
		}
		// if(VR_Test_HitRay(t, at - dir * 64, at + dir * 128, MOVE_HITMODEL_GRAPPLE)) { grappleC++; }
		t11 = qc::VR_Test_HitRay (self, t, at - (dir * 64.0f), at + (dir * 128.0f), qk::MOVE_HITMODEL_GRAPPLE) != 0.0f;
		if (QI (t11))
		{
			grappleC = grappleC + 1.0f;
		}
		// if(hitmodel_target(t)) { mt = hitmodel_segment(t, at - dir * 24, at + dir * 24, 3, HITCLASS_MELEE); }
		t11 = bi::hitmodel_target (t) != 0.0f;
		if (QI (t11))
		{
			mt = bi::hitmodel_segment (t, at - (dir * 24.0f), at + (dir * 24.0f), 3.0f, qk::HITCLASS_MELEE);
			// else { mt = VR_SegmentBox(at - dir * 24, at + dir * 24, lo - '3 3 3', hi + '3 3 3'); }
		}
		else
		{
			mt = qc::VR_SegmentBox (at - (dir * 24.0f),
			                        at + (dir * 24.0f),
			                        lo - glm::vec3 (3.0f, 3.0f, 3.0f),
			                        hi + glm::vec3 (3.0f, 3.0f, 3.0f));
			// if(mt >= 0) { meleeC++; }
		}
		if (mt >= 0.0f)
		{
			meleeC = meleeC + 1.0f;
		}
		// tracebox(at - dir * 64, '-6 -6 -6', '6 6 6', at + dir * 128, MOVE_HITMODEL_THROWN, self);
		bi::tracebox (at - (dir * 64.0f),
		              glm::vec3 (-6.0f, -6.0f, -6.0f),
		              glm::vec3 (6.0f, 6.0f, 6.0f),
		              at + (dir * 128.0f),
		              qk::MOVE_HITMODEL_THROWN,
		              self);
		// if(trace_ent == t) { thrownC++; }
		if (G->trace_ent == t)
		{
			thrownC = thrownC + 1.0f;
		}
		// }
		k = k + 1.0f;
	}
	// float heads = 0, headOn = 0, chestOn = 0, chestHead = 0, chestLimb = 0, chestLegs = 0, meleeHeadOn = 0, meleeHeads = 0;
	heads = 0.0f;
	headOn = 0.0f;
	chestOn = 0.0f;
	chestHead = 0.0f;
	chestLimb = 0.0f;
	chestLegs = 0.0f;
	meleeHeadOn = 0.0f;
	meleeHeads = 0.0f;
	// vector chest = c + '0 0 1' * halfh * 0.35;
	chest = c + ((glm::vec3 (0.0f, 0.0f, 1.0f) * halfh) * 0.349999994f);
	// if(VR_Test_HitRay(t, chest - dir * 64, chest + dir * 128, gunFlags)) { onB++; }
	t11 = qc::VR_Test_HitRay (self, t, chest - (dir * 64.0f), chest + (dir * 128.0f), gunFlags) != 0.0f;
	if (QI (t11))
	{
		onB = onB + 1.0f;
	}
	// dprint(sprintf("hittest %s at %v size %v %v, solid %d;", t.classname, t.origin, t.mins, t.maxs, t.solid));
	bi::dprint (bi::sprintf (qstr::hittest_s_at_v_size_v,
	                         E (t)->classname.bits (),
	                         E (t)->origin,
	                         E (t)->mins,
	                         E (t)->maxs,
	                         E (t)->solid));
	// dprint(sprintf(" the middle ray from %v met %s (at %v) at %v", chest - dir * 64, trace_ent.classname, trace_ent.origin, trace_endpos));
	bi::dprint (bi::sprintf (qstr::the_middle_ray_from_v_met,
	                         chest - (dir * 64.0f),
	                         E (G->trace_ent)->classname.bits (),
	                         E (G->trace_ent)->origin,
	                         G->trace_endpos));
	// dprint(sprintf(" (%f, startsolid %d, its solid %d)", trace_fraction, trace_startsolid, trace_ent.solid));
	bi::dprint (
	    bi::sprintf (qstr::f_startsolid_d_its_solid_d, G->trace_fraction, G->trace_startsolid, E (G->trace_ent)->solid));
	// dprint("\n");
	bi::dprint (qstr::nl);
	// if(VR_Test_HitRay(t, chest - dir * 64, chest + dir * 128, MOVE_HITMODEL_GRAPPLE)) { grappleB++; }
	t11 = qc::VR_Test_HitRay (self, t, chest - (dir * 64.0f), chest + (dir * 128.0f), qk::MOVE_HITMODEL_GRAPPLE) != 0.0f;
	if (QI (t11))
	{
		grappleB = grappleB + 1.0f;
	}
	// if(hitmodel_target(t)) { mb = hitmodel_segment(t, chest - dir * 24, chest + dir * 24, 3, HITCLASS_MELEE); }
	t11 = bi::hitmodel_target (t) != 0.0f;
	if (QI (t11))
	{
		mb = bi::hitmodel_segment (t, chest - (dir * 24.0f), chest + (dir * 24.0f), 3.0f, qk::HITCLASS_MELEE);
		// else { mb = VR_SegmentBox(chest - dir * 24, chest + dir * 24, lo - '3 3 3', hi + '3 3 3'); }
	}
	else
	{
		mb = qc::VR_SegmentBox (chest - (dir * 24.0f),
		                        chest + (dir * 24.0f),
		                        lo - glm::vec3 (3.0f, 3.0f, 3.0f),
		                        hi + glm::vec3 (3.0f, 3.0f, 3.0f));
		// if(mb >= 0) { meleeB++; }
	}
	if (mb >= 0.0f)
	{
		meleeB = meleeB + 1.0f;
	}
	// tracebox(chest - dir * 64, '-6 -6 -6', '6 6 6', chest + dir * 128, MOVE_HITMODEL_THROWN, self);
	bi::tracebox (chest - (dir * 64.0f),
	              glm::vec3 (-6.0f, -6.0f, -6.0f),
	              glm::vec3 (6.0f, 6.0f, 6.0f),
	              chest + (dir * 128.0f),
	              qk::MOVE_HITMODEL_THROWN,
	              self);
	// if(trace_ent == t) { thrownB++; }
	if (G->trace_ent == t)
	{
		thrownB = thrownB + 1.0f;
	}
	// float hasHead = PositionalHead(t);
	hasHead = qc::PositionalHead (t);
	// vector head = t.origin + '0 0 1' * xHeadUp;
	head = E (t)->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * G->xHeadUp);
	// float yaw = t.angles_y * (3.14159265 / 180);
	yaw = E (t)->angles.y * 0.0174532924f;
	// head_x = head_x + cos(yaw) * xHeadForward;
	head.x = head.x + (qbi::cos (yaw) * G->xHeadForward);
	// head_y = head_y + sin(yaw) * xHeadForward;
	head.y = head.y + (qbi::sin (yaw) * G->xHeadForward);
	// head = head + VR_HeadSide('1 0 0' * cos(yaw) + '0 1 0' * sin(yaw));
	v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * qbi::cos (yaw);
	v1 = glm::vec3 (0.0f, 1.0f, 0.0f) * qbi::sin (yaw);
	head = head + qc::VR_HeadSide (v0 + v1);
	// for(k = 0; k < 24; ++k)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < 24.0f))
			break;
		// float a = k * (3.14159265 * 2 / 24);
		a = k * 0.261799395f;
		// r_x = cos(a);
		r.x = qbi::cos (a);
		// r_y = sin(a);
		r.y = qbi::sin (a);
		// r_z = 0;
		r.z = 0.0f;
		// if(hasHead && VR_Test_HitRay(t, head - r * 64, head + r * 128, gunFlags))
		if (hasHead != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_Test_HitRay (self, t, head - (r * 64.0f), head + (r * 128.0f), gunFlags);
		}
		if (hasHead && F (OFS_RETURN))
		{
			// headOn++;
			headOn = headOn + 1.0f;
			// if(PositionalRegion(t, trace_endpos, r) == 1) { heads++; }
			t11 = qc::PositionalRegion (t, G->trace_endpos, r) == 1.0f;
			if (QI (t11))
			{
				heads = heads + 1.0f;
			}
			// if(cvar_hget(cvarh_developer) > 1)
			t11 = qbi::cvar_hget (G->cvarh_developer) > 1.0f;
			if (QI (t11))
			{
				// vlen(hitmodel_rest(t, trace_endpos) - head), xHeadRadius));
				F (OFS_RETURN) = qbi::vlen (bi::hitmodel_rest (t, G->trace_endpos) - head);
				bi::dprint (bi::sprintf (qstr::hittest_head_ray_d_the_rest, k, F (OFS_RETURN), G->xHeadRadius));
			}
			// if(hasHead && hitmodel_target(t))
		}
		if (hasHead != 0.0f)
		{
			bi::hitmodel_target (t);
		}
		if (hasHead && F (OFS_RETURN))
		{
			// float mt = hitmodel_segment(t, head - r * 24, head, 3, HITCLASS_MELEE);
			mt_77555 = bi::hitmodel_segment (t, head - (r * 24.0f), head, 3.0f, qk::HITCLASS_MELEE);
			// if(mt > 0)
			if (mt_77555 > 0.0f)
			{
				// meleeHeadOn++;
				meleeHeadOn = meleeHeadOn + 1.0f;
				// if(PositionalRegion(t, head - r * 24 + r * 24 * mt, r) == 1) { meleeHeads++; }
				t11 = qc::PositionalRegion (t, (head - (r * 24.0f)) + ((r * 24.0f) * mt_77555), r) == 1.0f;
				if (QI (t11))
				{
					meleeHeads = meleeHeads + 1.0f;
				}
				// if(VR_Test_HitRay(t, chest - r * 64, chest + r * 128, gunFlags))
			}
		}
		t11 = qc::VR_Test_HitRay (self, t, chest - (r * 64.0f), chest + (r * 128.0f), gunFlags) != 0.0f;
		if (QI (t11))
		{
			// chestOn++;
			chestOn = chestOn + 1.0f;
			// float reg = PositionalRegion(t, trace_endpos, r);
			reg = qc::PositionalRegion (t, G->trace_endpos, r);
			// if(reg == 1) { chestHead++; } else if(reg == 2) { chestLimb++; } else if(reg == 3) { chestLegs++; }
			switch (qcpp_case (reg))
			{
				case 1:
					chestHead = chestHead + 1.0f;
					break;
				case 2:
					chestLimb = chestLimb + 1.0f;
					break;
				case 3:
					chestLegs = chestLegs + 1.0f;
					break;
			}
			// }
		}
		k = k + 1.0f;
	}
	// string mode = "model";
	mode = qstr::model.id ();
	// dprint(sprintf("hittest %s %s: corner rays %d/6 on it (%d on to the world), middle %d/1;", t.classname, mode, onC, behindC, onB));
	bi::dprint (bi::sprintf (qstr::hittest_s_s_corner_rays_d, E (t)->classname.bits (), mode, onC, behindC, onB));
	// dprint(sprintf(" grapple corners %d/6, middle %d/1; melee corners %d/6, middle %d/1;", grappleC, grappleB, meleeC, meleeB));
	bi::dprint (bi::sprintf (qstr::grapple_corners_d_6_middle_d, grappleC, grappleB, meleeC, meleeB));
	// dprint(sprintf(" thrown corners %d/6, middle %d/1; head ring %d/24 on it (%d headshots);", thrownC, thrownB, headOn, heads));
	bi::dprint (bi::sprintf (qstr::thrown_corners_d_6_middle_d, thrownC, thrownB, headOn, heads));
	// dprint(sprintf(" chest ring %d/24 on it (%d head, %d limb, %d legs);", chestOn, chestHead, chestLimb, chestLegs));
	bi::dprint (bi::sprintf (qstr::chest_ring_d_24_on_it, chestOn, chestHead, chestLimb, chestLegs));
	// dprint(sprintf(" melee head ring %d/24 on it (%d head)\n", meleeHeadOn, meleeHeads));
	bi::dprint (bi::sprintf (qstr::melee_head_ring_d_24_on, meleeHeadOn, meleeHeads));
	// };
}

// weapons_test.qc:117
void VR_Test_Hits (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Test_Hits);
	float t0;
	int t, e;
	glm::vec3 at;
	bool t1;
	// entity t = world;
	t = G->world.ofs ();
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if((e.flags & FL_MONSTER) && e != self)
		t0 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
		if (t0 && (e != self.ofs ()))
		{
			// t = e;
			t = e;
		}
		// e = nextent(e);
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// if(t == world)
	if (t == G->world.ofs ())
	{
		// dprint("hittest: no monster\n");
		bi::dprint (qstr::hittest_no_monster_nl);
		// return;
		return;
	}
	// VR_Test_HitsMode(t);
	qc::VR_Test_HitsMode (self, Ent (t));
	// vector at = t.origin;
	at = E (t)->origin;
	// e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if((e.flags & FL_MONSTER) && e != self && vlen(e.origin - at) < 64)
		t0 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
		t1 = e != self.ofs ();
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = qbi::vlen (E (e)->origin - at) < 64.0f;
		}
		if (t0 && t1)
		{
			// remove(e);
			bi::remove (Ent (e));
		}
		// e = nextent(e);
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// };
}

// weapons_test.qc:149
void VR_Test_MissileTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Test_MissileTouch);
	// if(other == vr_test_target) { vr_test_on++; }
	if (G->other == G->vr_test_target)
	{
		G->vr_test_on = G->vr_test_on + 1.0f;
		// else if(other == world) { vr_test_world++; }
	}
	else if (G->other == G->world)
	{
		G->vr_test_world = G->vr_test_world + 1.0f;
		// else { vr_test_other++; }
	}
	else
	{
		G->vr_test_other = G->vr_test_other + 1.0f;
		// if(self.classname == "spike") { spike_touch(); }
	}
	if (QCPP_SEQ (E (G->self)->classname, qstr::spike))
	{
		qc::spike_touch ();
		// };
		return;
	}
	// else { T_MissileTouch(); }
	qc::T_MissileTouch ();
	// };
}

// weapons_test.qc:158
void VR_Test_Missiles (float xRockets)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Test_Missiles);
	const Ent self = game::self ();
	float halfw, halfh, k, sx, sz, t6;
	int t, e, m, kind;
	glm::vec3 lo, hi, c, dir, side, at;
	// entity t = world;
	t = G->world.ofs ();
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if((e.flags & FL_MONSTER) && e != self) { t = e; }
		t6 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
		if (t6 && (e != G->self.ofs ()))
		{
			t = e;
		}
		// e = nextent(e);
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// if(t == world) { dprint("hittest: no monster\n"); return; }
	if (t == G->world.ofs ())
	{
		bi::dprint (qstr::hittest_no_monster_nl);
		return;
	}
	// if(t != vr_test_target)
	if (t != G->vr_test_target.ofs ())
	{
		// vr_test_target = t;
		G->vr_test_target = Ent (t);
		// vr_test_home = t.origin;
		G->vr_test_home = E (t)->origin;
		// vr_test_shot = 0;
		G->vr_test_shot = 0.0f;
	}
	// setorigin(t, vr_test_home);
	bi::setorigin (Ent (t), G->vr_test_home);
	// t.velocity = '0 0 0';
	Ent (t).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// t.takedamage = DAMAGE_NO; // (no pain, no shove: it stands as it was)
	Ent (t).set (&qfields::takedamage, 0.0f);
	// vr_test_on = vr_test_world = vr_test_other = 0;
	G->vr_test_other = 0.0f;
	G->vr_test_world = 0.0f;
	G->vr_test_on = 0.0f;
	// vector lo = t.origin + t.mins;
	lo = E (t)->origin + E (t)->mins;
	// vector hi = t.origin + t.maxs;
	hi = E (t)->origin + E (t)->maxs;
	// vector c = (lo + hi) * 0.5;
	c = (lo + hi) * 0.5f;
	// vector dir = c - self.origin;
	dir = c - self->origin;
	// dir_z = 0;
	dir.z = 0.0f;
	// dir = normalize(dir);
	dir = qbi::normalize (dir);
	// side_x = -dir_y;
	side.x = 0.0f - dir.y;
	// side_y = dir_x;
	side.y = dir.x;
	// side_z = 0;
	side.z = 0.0f;
	// float halfw = (t.maxs_x - t.mins_x) * 0.5 - 2;
	halfw = ((E (t)->maxs.x - E (t)->mins.x) * 0.5f) - 2.0f;
	// float halfh = (t.maxs_z - t.mins_z) * 0.5 - 2;
	halfh = ((E (t)->maxs.z - E (t)->mins.z) * 0.5f) - 2.0f;
	// float k = vr_test_shot;
	k = G->vr_test_shot;
	// vr_test_shot = (vr_test_shot + 1) % 7;
	G->vr_test_shot = qc::mod (G->vr_test_shot + 1.0f, 7.0f);
	// float sx = 1, sz = 1;
	sx = 1.0f;
	sz = 1.0f;
	// if(k & 1) { sx = -1; }
	if ((float)((int)k & (int)1.0f) != 0.0f)
	{
		sx = -1.0f;
	}
	// if(k >= 4) { sz = 0; } else if(k >= 2) { sz = -0.5; }
	if (k >= 4.0f)
	{
		sz = 0.0f;
	}
	else if (k >= 2.0f)
	{
		sz = -0.5f;
	}
	// vector at = c + side * halfw * sx + '0 0 1' * halfh * sz;
	at = (c + ((side * halfw) * sx)) + ((glm::vec3 (0.0f, 0.0f, 1.0f) * halfh) * sz);
	// if(k == 6) { at = c + '0 0 1' * halfh * 0.35; } // the middle (chest height)
	if (k == 6.0f)
	{
		at = c + ((glm::vec3 (0.0f, 0.0f, 1.0f) * halfh) * 0.349999994f);
	}
	// entity m = launch_spike(at - dir * 64, dir); // (in front of the player's hands, which it would meet)
	m = qc::launch_spike (at - (dir * 64.0f), dir).ofs ();
	// if(xRockets == 2)
	if (xRockets == 2.0f)
	{
		// m.vr_hitclass = HITCLASS_GRAPPLE; // the grappling hook's class (its tolerance): a hook's hit test
		Ent (m).set (&qfields::vr_hitclass, qk::HITCLASS_GRAPPLE);
		// else if(xRockets)
	}
	else if (xRockets != 0.0f)
	{
		// m.classname = "missile";
		Ent (m).set (&qfields::classname, qstr::missile);
		// setmodel(m, "progs/missile.mdl");
		bi::setmodel (Ent (m), qstr::progs_missile_mdl);
		// setsize(m, '0 0 0', '0 0 0');
		bi::setsize (Ent (m), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
		// m.velocity = dir * 1000;
		Ent (m).set (&qfields::velocity, dir * 1000.0f);
	}
	// m.touch = VR_Test_MissileTouch;
	Ent (m).set (&qfields::touch, G->VR_Test_MissileTouch);
	// string kind = "nail";
	kind = qstr::nail.id ();
	// if(xRockets == 2) { kind = "hook"; } else if(xRockets) { kind = "rocket"; }
	if (xRockets == 2.0f)
	{
		kind = qstr::hook.id ();
	}
	else if (xRockets != 0.0f)
	{
		kind = qstr::rocket.id ();
	}
	// dprint(sprintf("hittest %s: %s %d:", t.classname, kind, k));
	bi::dprint (bi::sprintf (qstr::hittest_s_s_d, E (t)->classname.bits (), kind, k));
	// };
}

// weapons_test.qc:215
void VR_Test_MissilesReport ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Test_MissilesReport);
	int what;
	// string what = "nothing";
	what = qstr::nothing.id ();
	// if(vr_test_on) { what = "it"; } else if(vr_test_world) { what = "the world"; } else if(vr_test_other) { what = "something else"; }
	if (G->vr_test_on != 0.0f)
	{
		what = qstr::it.id ();
	}
	else if (G->vr_test_world != 0.0f)
	{
		what = qstr::the_world.id ();
	}
	else if (G->vr_test_other != 0.0f)
	{
		what = qstr::something_else.id ();
	}
	// dprint(sprintf(" touched %s\n", what));
	bi::dprint (bi::sprintf (qstr::touched_s_nl, what));
	// };
}

// weapons_test.qc:229
Ent VR_Test_Fire (float xKind, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Test_Fire);
	glm::vec3 from, dir;
	// vector from = self.origin + self.view_ofs;
	from = E (G->self)->origin + E (G->self)->view_ofs;
	// vector dir = normalize(xAt - from);
	dir = qbi::normalize (xAt - from);
	// return VR_Test_FireFrom(xKind, from + dir * 24, dir); // (ahead of your hands)
	return qc::VR_Test_FireFrom (xKind, from + (dir * 24.0f), dir);
}

// weapons_test.qc:237
Ent VR_Test_FireFrom (float xKind, glm::vec3 from, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Test_FireFrom);
	float t0;
	int what, m;
	glm::vec3 v0, v1;
	// if(xKind == 10)
	if (xKind == 10.0f)
	{
		// traceline(from, from + dir * 2048, MOVE_HITGIBS | MOVE_HITMODEL | MOVE_PORTALS, self); // (a pellet's: FireBulletsImpl)
		bi::traceline (from, from + (dir * 2048.0f), 4864.0f, G->self);
		// string what = "nothing";
		what = qstr::nothing.id ();
		// if(trace_ent != world) { what = trace_ent.classname; } else if(trace_fraction < 1) { what = "the world"; }
		if (G->trace_ent != G->world)
		{
			what = E (G->trace_ent)->classname.id ();
		}
		else if (G->trace_fraction < 1.0f)
		{
			what = qstr::the_world.id ();
		}
		// dprint(sprintf("test fire: shot from %.3f %.3f %.3f dir %.5f %.5f %.5f ", from_x, from_y, from_z, dir_x, dir_y, dir_z));
		bi::dprint (bi::sprintf (qstr::test_fire_shot_from_3f_3f, from.x, from.y, from.z, dir.x, dir.y, dir.z));
		// if(portal_crossings() > 0)
		t0 = bi::portal_crossings () > 0.0f;
		if (QI (t0))
		{
			// dprint(sprintf("through %d teleporter(s) (in at %v, out at %v, on along %v) ", portal_crossings(), portal_entry(0),
			t0 = bi::portal_crossings ();
			// portal_exit(portal_crossings() - 1), portal_turn(dir)));
			v0 = bi::portal_entry (0.0f);
			v1 = bi::portal_exit (bi::portal_crossings () - 1.0f);
			bi::portal_turn (dir);
			bi::dprint (bi::sprintf (qstr::through_d_teleporter_s_in_at, t0, v0, v1, QV (OFS_RETURN)));
		}
		// dprint(sprintf("hit %s at %.3f %.3f %.3f\n", what, trace_endpos_x, trace_endpos_y, trace_endpos_z));
		bi::dprint (bi::sprintf (qstr::hit_s_at_3f_3f_3f, what, G->trace_endpos.x, G->trace_endpos.y, G->trace_endpos.z));
		// vr_tracer_hand = -1;
		G->vr_tracer_hand = -1.0f;
		// vr_tracer_from = from;
		G->vr_tracer_from = from;
		// FireBulletsImpl(1, dir, '0 0 0', from, 2048, FALSE); // (and the shot itself)
		qc::FireBulletsImpl (1.0f, dir, glm::vec3 (0.0f, 0.0f, 0.0f), from, 2048.0f, 0.0f);
		// return world;
		return G->world;
	}
	// if(xKind == 2)
	if (xKind == 2.0f)
	{
		// m = spawn();
		m = bi::spawn ().ofs ();
		// m.owner = self;
		Ent (m).set (&qfields::owner, G->self);
		// m.movetype = MOVETYPE_BOUNCE;
		Ent (m).set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
		// m.solid = SOLID_BBOX;
		Ent (m).set (&qfields::solid, qk::SOLID_BBOX);
		// m.classname = "grenade";
		Ent (m).set (&qfields::classname, qstr::grenade);
		// m.touch = GrenadeTouch;
		Ent (m).set (&qfields::touch, G->GrenadeTouch);
		// m.nextthink = time + 2.5;
		Ent (m).set (&qfields::nextthink, G->time + 2.5f);
		// m.think = GrenadeExplode;
		Ent (m).set (&qfields::think, G->GrenadeExplode);
		// setmodel(m, "progs/grenade.mdl");
		bi::setmodel (Ent (m), qstr::progs_grenade_mdl);
		// setsize(m, '0 0 0', '0 0 0');
		bi::setsize (Ent (m), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
		// setorigin(m, from);
		bi::setorigin (Ent (m), from);
		// m.velocity = dir * 600;
		Ent (m).set (&qfields::velocity, dir * 600.0f);
		// VR_Grenade_Make(m, GrenadeExplode, 2.5, TRUE); // (as the launcher's: W_FireGrenade)
		qc::VR_Grenade_Make (Ent (m), G->GrenadeExplode, 2.5f, 1.0f);
		// else if(xKind == 4)
	}
	else if (xKind == 4.0f)
	{
		// m = LaunchLaser(from, dir);
		m = qc::LaunchLaser (game::self (), from, dir).ofs ();
		// else if(xKind >= 5)
	}
	else
	{
		if (xKind >= 5.0f)
		{
			// m = VR_ProjTest_Launch(xKind, from, dir); // (the other games' projectiles: vr_projhit_test.qc)
			m = qc::VR_ProjTest_Launch (game::self (), xKind, from, dir).ofs ();
			// if(m == world)
			if (!(m == G->world.ofs ()))
				goto s224802;
			// return world;
			return G->world;
		}
		// m = launch_spike(from, dir);
		m = qc::launch_spike (from, dir).ofs ();
		// if(xKind == 0)
		if (xKind == 0.0f)
		{
			// m.classname = "missile";
			Ent (m).set (&qfields::classname, qstr::missile);
			// m.touch = T_MissileTouch;
			Ent (m).set (&qfields::touch, G->T_MissileTouch);
			// m.vr_shot_push_kind = 0;
			Ent (m).set (&qfields::vr_shot_push_kind, 0.0f);
			// setmodel(m, "progs/missile.mdl");
			bi::setmodel (Ent (m), qstr::progs_missile_mdl);
			// m.velocity = dir * 1000;
			Ent (m).set (&qfields::velocity, dir * 1000.0f);
			// else if(xKind == 3)
		}
		else if (xKind == 3.0f)
		{
			// m.touch = superspike_touch;
			Ent (m).set (&qfields::touch, G->superspike_touch);
			// m.vr_shot_push_kind = QVR_SHOTPUSH_SUPERNAIL;
			Ent (m).set (&qfields::vr_shot_push_kind, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// setmodel(m, "progs/s_spike.mdl");
			bi::setmodel (Ent (m), qstr::progs_s_spike_mdl);
		}
		// setsize(m, '0 0 0', '0 0 0');
		bi::setsize (Ent (m), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
		// m.angles = vectoangles(m.velocity);
	}
s224802:
	Ent (m).set (&qfields::angles, bi::vectoangles (E (m)->velocity));
	// return m;
	return Ent (m);
}

// weapons_test.qc:310
void VR_GrenShot_TestShoot ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GrenShot_TestShoot);
	float bestDist, kind, t0, t1;
	int best, e;
	glm::vec3 at;
	// entity best = world;
	best = G->world.ofs ();
	// float bestDist = 4000;
	bestDist = 4000.0f;
	// for(entity e = nextent(world); e; e = nextent(e))
	e = bi::nextent (G->world).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(VR_GrenShot_Is(e) && e.takedamage && vlen(e.origin - self.origin) < bestDist)
		t0 = qc::VR_GrenShot_Is (Ent (e));
		t1 = E (e)->takedamage;
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = qbi::vlen (E (e)->origin - E (G->self)->origin) < bestDist;
		}
		if (t0 && t1)
		{
			// best = e;
			best = e;
			// bestDist = vlen(e.origin - self.origin);
			bestDist = qbi::vlen (E (e)->origin - E (G->self)->origin);
		}
		// }
		e = bi::nextent (Ent (e)).ofs ();
	}
	// if(best == world)
	if (best == G->world.ofs ())
	{
		// dprint("test: no grenade to shoot\n");
		bi::dprint (qstr::test_no_grenade_to_shoot_nl);
		// return;
		return;
	}
	// vector at = best.origin + (best.mins + best.maxs) * 0.5;
	at = E (best)->origin + ((E (best)->mins + E (best)->maxs) * 0.5f);
	// float kind = cvar_hget(cvarh_vr_test_grenade_shot);
	kind = qbi::cvar_hget (G->cvarh_vr_test_grenade_shot);
	// best.owner.classname, at, vlen(at - (self.origin + self.view_ofs)), vlen(best.velocity), best.vr_shot_radius, kind));
	t0 = E (best)->owner.bits ();
	t1 = qbi::vlen (at - (E (G->self)->origin + E (G->self)->view_ofs));
	F (OFS_RETURN) = qbi::vlen (E (best)->velocity);
	bi::dprint (bi::sprintf (qstr::test_shooting_s_s_s_at,
	                         E (best)->classname.bits (),
	                         E (QI (t0))->classname.bits (),
	                         at,
	                         t1,
	                         F (OFS_RETURN),
	                         E (best)->vr_shot_radius,
	                         kind));
	// VR_Test_Fire(kind, at);
	qc::VR_Test_Fire (kind, at);
	// };
}

// weapons_test.qc:337
void VR_Test_HeldProp (float xPick, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Test_HeldProp);
	const Ent self = game::self ();
	float t1 = F (82555); // (read before written on a path: the VM's slot)
	float crateDist, heldDist, t0;
	int ternary, crateNear, crateE, heldClass, ternary_77506, ternary_77507, ternary_77508, heldNear, heldE, ternary_77512;
	glm::vec3 v4;
	// if(xPick == 10)
	if (xPick == 10.0f)
	{
		// if(self.ammo_rockets < 1)
		if (self->ammo_rockets < 1.0f)
		{
			// self.ammo_rockets = 1;
			self.set (&qfields::ammo_rockets, 1.0f);
		}
		// VR_HandGrenade_Take(xHand);
		qc::VR_HandGrenade_Take (xHand);
		// dprint(xHand == cVR_MainHand ? "test: a hand grenade in the main hand\n" : "test: a hand grenade in the off hand\n");
		if (xHand == qk::cVR_MainHand)
		{
			ternary = qstr::test_a_hand_grenade_in_the.id ();
		}
		else
		{
			ternary = qstr::test_a_hand_grenade_in_the_2.id ();
		}
		bi::dprint (Str (ternary));
		// return;
		return;
	}
	// if(xPick == 13)
	if (xPick == 13.0f)
	{
		// entity crateNear = world;
		crateNear = G->world.ofs ();
		// float crateDist = 512;
		crateDist = 512.0f;
		// for(entity crateE = nextent(world); crateE; crateE = nextent(crateE))
		crateE = bi::nextent (G->world).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!crateE)
				break;
			// if(VR_Crate_Is(crateE) && crateE.carry_player == world && vlen(crateE.origin - self.origin) < crateDist)
			t0 = qc::VR_Crate_Is (Ent (crateE));
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = E (crateE)->carry_player == G->world;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = qbi::vlen (E (crateE)->origin - self->origin) < crateDist;
			}
			if (t0 && t1)
			{
				// crateNear = crateE;
				crateNear = crateE;
				// crateDist = vlen(crateE.origin - self.origin);
				crateDist = qbi::vlen (E (crateE)->origin - self->origin);
			}
			// }
			crateE = bi::nextent (Ent (crateE)).ofs ();
		}
		// if(crateNear == world)
		if (crateNear == G->world.ofs ())
		{
			// dprint("test: no crate or barrel\n");
			bi::dprint (qstr::test_no_crate_or_barrel_nl);
			// return;
			return;
		}
		// setorigin(crateNear, (VRGetHandPos(cVR_OffHand) + VRGetHandPos(cVR_MainHand)) * 0.5 - (crateNear.mins + crateNear.maxs) * 0.5);
		v4 = (self->handpos * 0.0f) + (self->offhandpos * 1.0f);
		v4 = (v4 + ((self->handpos * 1.0f) + (self->offhandpos * 0.0f))) * 0.5f;
		bi::setorigin (Ent (crateNear), v4 - ((E (crateNear)->mins + E (crateNear)->maxs) * 0.5f));
		// VR_Carry_Start(self, cVR_OffHand, crateNear);
		qc::VR_Carry_Start (G->self, qk::cVR_OffHand, Ent (crateNear));
		// dprint(sprintf("test: %s (health %.0f) in the off hand\n", crateNear.model, crateNear.health));
		bi::dprint (bi::sprintf (qstr::test_s_health_0f_in_the, E (crateNear)->model.bits (), E (crateNear)->health));
		// return;
		return;
	}
	// string heldClass = xPick == 9 ? "vr_rock" : (xPick == 11 ? "item_shells" : (xPick == 14 ? "vr_bayonet" : "vr_brick"));
	if (xPick == 9.0f)
	{
		ternary_77506 = qstr::vr_rock.id ();
	}
	else
	{
		if (xPick == 11.0f)
		{
			ternary_77507 = qstr::item_shells.id ();
		}
		else
		{
			if (xPick == 14.0f)
			{
				ternary_77508 = qstr::vr_bayonet.id ();
			}
			else
			{
				ternary_77508 = qstr::vr_brick.id ();
			}
			ternary_77507 = ternary_77508;
		}
		ternary_77506 = ternary_77507;
	}
	heldClass = ternary_77506;
	// entity heldNear = world;
	heldNear = G->world.ofs ();
	// float heldDist = 100000;
	heldDist = 100000.0f;
	// for(entity heldE = find(world, classname, heldClass); heldE; heldE = find(heldE, classname, heldClass))
	heldE = bi::find (G->world, fld::classname, Str (heldClass)).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!heldE)
			break;
		// if(heldE.carry_player == world && heldE.model != string_null && vlen(heldE.origin - self.origin) < heldDist)
		t0 = E (heldE)->carry_player == G->world;
		if (QI (t0))
		{
			t1 = QCPP_SNE (E (heldE)->model, G->string_null);
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = qbi::vlen (E (heldE)->origin - self->origin) < heldDist;
		}
		if (t0 && t1)
		{
			// heldNear = heldE;
			heldNear = heldE;
			// heldDist = vlen(heldE.origin - self.origin);
			heldDist = qbi::vlen (E (heldE)->origin - self->origin);
		}
		// }
		heldE = bi::find (Ent (heldE), fld::classname, Str (heldClass)).ofs ();
	}
	// if(heldNear == world)
	if (heldNear == G->world.ofs ())
	{
		// dprint(sprintf("test: no %s\n", heldClass));
		bi::dprint (bi::sprintf (qstr::test_no_s_nl, heldClass));
		// return;
		return;
	}
	// setorigin(heldNear, VRGetHandPos(xHand));
	bi::setorigin (Ent (heldNear),
	               (self->handpos * float (xHand != qk::cVR_OffHand)) +
	                   (self->offhandpos * float (xHand == qk::cVR_OffHand)));
	// VR_Carry_Start(self, xHand, heldNear);
	qc::VR_Carry_Start (G->self, xHand, Ent (heldNear));
	// dprint(sprintf("test: %s (%s) in the %s hand\n", heldNear.model, heldClass, xHand == cVR_MainHand ? "main" : "off"));
	if (xHand == qk::cVR_MainHand)
	{
		ternary_77512 = qstr::main.id ();
	}
	else
	{
		ternary_77512 = qstr::off.id ();
	}
	bi::dprint (bi::sprintf (qstr::test_s_s_in_the_s, E (heldNear)->model.bits (), heldClass, ternary_77512));
	// };
}

// weapons_test.qc:395
void VR_GrenShot_TestDud ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GrenShot_TestDud);
	const Ent self = game::self ();
	float t1 = F (82583); // (read before written on a path: the VM's slot)
	float t0;
	int g_;
	glm::vec3 ahead, v0;
	// if(!VRIsHandEmpty(self, cVR_OffHand) || VR_Carry_Held(self, cVR_OffHand) != world)
	t0 = !qc::VRIsHandEmpty (G->self, qk::cVR_OffHand);
	if (!QI (t0))
	{
		I (OFS_RETURN) = qc::VR_Carry_Held (G->self, qk::cVR_OffHand).ofs ();
		t1 = I (OFS_RETURN) != G->world.ofs ();
	}
	if (t0 || t1)
	{
		// dprint("test: the off hand isn't empty\n");
		bi::dprint (qstr::test_the_off_hand_isn_t);
		// return;
		return;
	}
	// if(self.ammo_rockets < 1)
	if (self->ammo_rockets < 1.0f)
	{
		// self.ammo_rockets = 1;
		self.set (&qfields::ammo_rockets, 1.0f);
	}
	// VR_HandGrenade_Take(cVR_OffHand);
	qc::VR_HandGrenade_Take (qk::cVR_OffHand);
	// entity g = VR_Carry_Held(self, cVR_OffHand);
	g_ = qc::VR_Carry_Held (G->self, qk::cVR_OffHand).ofs ();
	// if(g == world || !g.vr_hgren)
	if (g_ == G->world.ofs () || !E (g_)->vr_hgren)
	{
		// dprint("test: no hand grenade taken\n");
		bi::dprint (qstr::test_no_hand_grenade_taken_nl);
		// return;
		return;
	}
	// VR_Carry_Release(cVR_OffHand, g);
	qc::VR_Carry_Release (qk::cVR_OffHand, Ent (g_));
	// makevectors('0 1 0' * self.v_viewangle_y);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * self->v_viewangle.y);
	// vector ahead = self.origin + v_forward * cvar_hget(cvarh_vr_test_grenade_dist);
	v0 = self->origin;
	ahead = v0 + (G->v_forward * qbi::cvar_hget (G->cvarh_vr_test_grenade_dist));
	// traceline(ahead + '0 0 16', ahead - '0 0 256', TRUE, self);
	bi::traceline (ahead + glm::vec3 (0.0f, 0.0f, 16.0f), ahead - glm::vec3 (0.0f, 0.0f, 256.0f), 1.0f, G->self);
	// setorigin(g, trace_endpos - g.mins + '0 0 1' * (1 + max(0, cvar_hget(cvarh_vr_test_grenade_height))));
	v0 = G->trace_endpos - E (g_)->mins;
	t0 = 1.0f + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_test_grenade_height));
	bi::setorigin (Ent (g_), v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * t0));
	// g.velocity = '0 0 0';
	Ent (g_).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// g.vr_spin = '0 0 0';
	Ent (g_).set (&qfields::vr_spin, glm::vec3 (0.0f, 0.0f, 0.0f));
	// g.vr_gren_lastvel = '0 0 0';
	Ent (g_).set (&qfields::vr_gren_lastvel, glm::vec3 (0.0f, 0.0f, 0.0f));
	// g.vr_gren_lastorg = g.origin;
	Ent (g_).set (&qfields::vr_gren_lastorg, E (g_)->origin);
	// if(!cvar_hget(cvarh_vr_test_grenade_yours))
	t0 = qbi::cvar_hget (G->cvarh_vr_test_grenade_yours);
	if (!QI (t0))
	{
		// g.owner = world; // (nobody's, as an enemy's lying about: your blows meet it, VR_Blow_Strikable)
		Ent (g_).set (&qfields::owner, G->world);
	}
	// vlen(g.origin - self.origin), g.vr_hgren_armed, g.vr_gren_fuse));
	bi::dprint (bi::sprintf (qstr::test_a_dud_hand_grenade_on,
	                         E (g_)->origin,
	                         qbi::vlen (E (g_)->origin - self->origin),
	                         E (g_)->vr_hgren_armed,
	                         E (g_)->vr_gren_fuse));
	// };
}

// weapons_test.qc:431
void VR_Test_CrateCover ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Test_CrateCover);
	float yaw;
	int player, cover, grunt;
	glm::vec3 fwd, right, at, from, v0;
	// entity player = self;
	player = G->self.ofs ();
	// float yaw = player.v_viewangle_y;
	yaw = E (player)->v_viewangle.y;
	// makevectors('0 1 0' * yaw);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * yaw);
	// vector fwd = v_forward;
	fwd = G->v_forward;
	// vector right = v_right;
	right = G->v_right;
	// vector at = player.origin + fwd * 56;
	at = E (player)->origin + (fwd * 56.0f);
	// traceline(at + '0 0 8', at - '0 0 256', TRUE, player); // (on the floor)
	bi::traceline (at + glm::vec3 (0.0f, 0.0f, 8.0f), at - glm::vec3 (0.0f, 0.0f, 256.0f), 1.0f, Ent (player));
	// entity cover = VR_Crate_TestSpawn(trace_endpos, 2, yaw, FALSE);
	cover = qc::VR_Crate_TestSpawn (G->trace_endpos, 2.0f, yaw, 0.0f).ofs ();
	// at = player.origin + right * 48 + fwd * 8;
	v0 = E (player)->origin + (right * 48.0f);
	at = v0 + (fwd * 8.0f);
	// traceline(at + '0 0 8', at - '0 0 256', TRUE, player);
	bi::traceline (at + glm::vec3 (0.0f, 0.0f, 8.0f), at - glm::vec3 (0.0f, 0.0f, 256.0f), 1.0f, Ent (player));
	// VR_Crate_TestSpawn(trace_endpos, 1, yaw + 15, FALSE);
	qc::VR_Crate_TestSpawn (G->trace_endpos, 1.0f, yaw + 15.0f, 0.0f);
	// vector from = player.origin + '0 0 16';
	from = E (player)->origin + glm::vec3 (0.0f, 0.0f, 16.0f);
	// traceline(from, from + fwd * 320, TRUE, player);
	bi::traceline (from, from + (fwd * 320.0f), 1.0f, Ent (player));
	// at = trace_endpos - fwd * 32 - '0 0 16';
	at = (G->trace_endpos - (fwd * 32.0f)) - glm::vec3 (0.0f, 0.0f, 16.0f);
	// entity grunt = VR_Test_Spawn(player, 0, at, -1);
	grunt = qc::VR_Test_Spawn (Ent (player), 0.0f, at, -1.0f).ofs ();
	// self = player;
	G->self = Ent (player);
	// if(!grunt)
	if (!grunt)
	{
		// vr_test_cover_grunt = world;
		G->vr_test_cover_grunt = G->world;
		// return;
		return;
	}
	// grunt.angles_y = yaw + 180;
	QSETF (grunt, fld::angles_y, 225203, yaw + 180.0f);
	// vr_test_cover_grunt = grunt;
	G->vr_test_cover_grunt = Ent (grunt);
	// cover.mins, cover.maxs, grunt.origin, vlen(grunt.origin - player.origin)));
	F (OFS_RETURN) = qbi::vlen (E (grunt)->origin - E (player)->origin);
	bi::dprint (bi::sprintf (qstr::cover_test_large_crate_at_v,
	                         E (cover)->origin,
	                         E (cover)->mins,
	                         E (cover)->maxs,
	                         E (grunt)->origin,
	                         F (OFS_RETURN)));
	// centerprint(player, "Crouch behind the large crate:\nthe grunt shouldn't see you.\nStand up, or hold up the small one:\nit should.");
	qc::centerprint (Ent (player), qstr::crouch_behind_the_large_crate_nl);
	// };
}

// weapons_test.qc:465
void VR_Test_CrateCoverReport ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Test_CrateCoverReport);
	float sees, t1;
	int t2 = I (82583); // (read before written on a path: the VM's slot)
	int player, grunt, msg, ternary, ternary_77507;
	glm::vec3 head;
	// entity player = self;
	player = G->self.ofs ();
	// entity grunt = vr_test_cover_grunt;
	grunt = G->vr_test_cover_grunt.ofs ();
	// if(grunt == world || grunt.classname != "monster_army" || grunt.health <= 0)
	t1 = grunt == G->world.ofs ();
	if (!QI (t1))
	{
		t2 = QI (QCPP_SNE (E (grunt)->classname, qstr::monster_army));
	}
	t1 = t1 || QF (t2);
	if (!QI (t1))
	{
		t2 = QI (E (grunt)->health <= 0.0f);
	}
	if (t1 || QF (t2))
	{
		// sprint(player, "cover test: no grunt (Crate Cover first)\n");
		qc::sprint (Ent (player), qstr::cover_test_no_grunt_crate_cover);
		// return;
		return;
	}
	// self = grunt;
	G->self = Ent (grunt);
	// float sees = visible(player);
	sees = qc::visible (game::self (), Ent (player));
	// self = player;
	G->self = Ent (player);
	// vector head = VRGetHeadPos(player);
	head = qc::VRGetHeadPos (Ent (player));
	// string msg = sprintf("cover test: the grunt %s you (your head %.0f units up), %s\n", sees ? "SEES" : "can't see",
	if (sees != 0.0f)
	{
		ternary = qstr::sees.id ();
	}
	else
	{
		ternary = qstr::can_t_see.id ();
		// head_z - (player.origin_z + player.mins_z), grunt.enemy == player ? "awake, after you" : "asleep");
	}
	t1 = head.z - (E (player)->origin.z + E (player)->mins.z);
	if (E (grunt)->enemy.ofs () == player)
	{
		ternary_77507 = qstr::awake_after_you.id ();
	}
	else
	{
		ternary_77507 = qstr::asleep.id ();
	}
	msg = bi::sprintf (qstr::cover_test_the_grunt_s_you, ternary, t1, ternary_77507).id ();
	// sprint(player, msg);
	qc::sprint (Ent (player), Str (msg));
	// centerprint(player, msg);
	qc::centerprint (Ent (player), Str (msg));
	// };
}

// weapons_test.qc:487
float VR_TestSpawn_FacingYaw (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TestSpawn_FacingYaw);
	float f, ternary, t0;
	// float f = cvar_hget(cvarh_vr_test_spawn_facing);
	f = qbi::cvar_hget (G->cvarh_vr_test_spawn_facing);
	// if(f == 1)
	if (f == 1.0f)
	{
		// return anglemod(p.v_viewangle_y + 180);
		return bi::anglemod (E (p)->v_viewangle.y + 180.0f);
	}
	// if(f == 2)
	if (f == 2.0f)
	{
		// return anglemod(p.v_viewangle_y);
		return bi::anglemod (E (p)->v_viewangle.y);
	}
	// if(f == 4 || f == 5)
	if ((f == 4.0f) || (f == 5.0f))
	{
		// return anglemod(p.v_viewangle_y + (f == 4 ? 90 : -90));
		t0 = E (p)->v_viewangle.y;
		if (f == 4.0f)
		{
			ternary = 90.0f;
		}
		else
		{
			ternary = -90.0f;
		}
		return bi::anglemod (t0 + ternary);
	}
	// return -1;
	return -1.0f;
}

// weapons_test.qc:509
void VR_Test_Fling (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Test_Fling);
	float best, half, speed, t0, t1;
	int p, target, e, prop, ternary, t3;
	glm::vec3 mid, dir, at, vel;
	// entity p = self;
	p = self.ofs ();
	// entity target = p;
	target = p;
	// if(!cvar_hget(cvarh_vr_test_fling_at))
	t0 = qbi::cvar_hget (G->cvarh_vr_test_fling_at);
	if (!QI (t0))
	{
		// target = world;
		target = G->world.ofs ();
		// best = 100000;
		best = 100000.0f;
		// for(e = nextent(world); e != world; e = nextent(e))
		e = bi::nextent (G->world).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!(e != G->world.ofs ()))
				break;
			// if(e.flags & FL_MONSTER && e.health > 0 && vlen(e.origin - p.origin) < best)
			t0 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = E (e)->health > 0.0f;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = qbi::vlen (E (e)->origin - E (p)->origin) < best;
			}
			if (t0 && t1)
			{
				// best = vlen(e.origin - p.origin);
				best = qbi::vlen (E (e)->origin - E (p)->origin);
				// target = e;
				target = e;
			}
			// }
			e = bi::nextent (Ent (e)).ofs ();
		}
	}
	// entity prop = world;
	prop = G->world.ofs ();
	// best = 512;
	best = 512.0f;
	// for(e = nextent(world); e != world; e = nextent(e))
	e = bi::nextent (G->world).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!(e != G->world.ofs ()))
			break;
		// if(e.vr_rigid && e.carry_player == world && (e.touch == forcegrabbable_touch || e.vr_impact) &&
		t0 = E (e)->vr_rigid;
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (e)->carry_player == G->world;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = (E (e)->touch == G->forcegrabbable_touch) || E (e)->vr_impact.bits ();
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			// vlen(e.origin - p.origin) < best)
			t1 = qbi::vlen (E (e)->origin - E (p)->origin) < best;
		}
		if (t0 && t1)
		{
			// best = vlen(e.origin - p.origin);
			best = qbi::vlen (E (e)->origin - E (p)->origin);
			// prop = e;
			prop = e;
		}
		// }
		e = bi::nextent (Ent (e)).ofs ();
	}
	// if(target == world || prop == world)
	if ((target == G->world.ofs ()) || (prop == G->world.ofs ()))
	{
		// dprint("fling test: no monster or no prop\n");
		bi::dprint (qstr::fling_test_no_monster_or_no);
		// return;
		return;
	}
	// vector mid = 0.5 * (target.absmin + target.absmax);
	mid = 0.5f * (E (target)->absmin + E (target)->absmax);
	// if(target == p)
	if (target == p)
	{
		// makevectors('0 1 0' * p.v_viewangle_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_viewangle.y);
		// dir = -1 * v_forward; // (towards you from ahead)
		dir = -1.0f * G->v_forward;
		// else
		// dir = mid - p.origin;
	}
	else
	{
		dir = mid - E (p)->origin;
		// dir_z = 0;
		dir.z = 0.0f;
		// dir = normalize(dir);
		dir = qbi::normalize (dir);
		// float half = 0.5 * max(target.size_x, target.size_y);
	}
	half = 0.5f * qbi::max_ (E (target)->size.x, E (target)->size.y);
	// float speed = cvar_hget(cvarh_vr_test_fling_speed) * VRMetersToUnits();
	t0 = qbi::cvar_hget (G->cvarh_vr_test_fling_speed);
	speed = t0 * qc::VRMetersToUnits ();
	// vector at = mid - dir * (half + 40);
	at = mid - (dir * (half + 40.0f));
	// vector vel = dir * speed;
	vel = dir * speed;
	// if(cvar_hget(cvarh_vr_test_fling_away))
	t0 = qbi::cvar_hget (G->cvarh_vr_test_fling_away) != 0.0f;
	if (QI (t0))
	{
		// at = mid - dir * (half - 4);
		at = mid - (dir * (half - 4.0f));
		// vel = -1 * vel;
		vel = -1.0f * vel;
	}
	// prop.owner = world;
	Ent (prop).set (&qfields::owner, G->world);
	// prop.throwhit = 0;
	Ent (prop).set (&qfields::throwhit, 0.0f);
	// prop.carry_letgo = world;
	Ent (prop).set (&qfields::carry_letgo, G->world);
	// prop.vr_fling_hit = 0;
	Ent (prop).set (&qfields::vr_fling_hit, 0.0f);
	// prop.fg_state = 0;
	Ent (prop).set (&qfields::fg_state, 0.0f);
	// prop.flags = prop.flags - (prop.flags & FL_ONGROUND);
	t0 = E (prop)->flags - (float)((int)E (prop)->flags & (int)qk::FL_ONGROUND);
	Ent (prop).set (&qfields::flags, t0);
	// setorigin(prop, at - 0.5 * (prop.mins + prop.maxs));
	bi::setorigin (Ent (prop), at - (0.5f * (E (prop)->mins + E (prop)->maxs)));
	// prop.velocity = vel;
	Ent (prop).set (&qfields::velocity, vel);
	// VR_Thrown_Mass(prop), target.classname, cvar_hget(cvarh_vr_test_fling_speed), speed,
	t0 = qc::VR_Thrown_Mass (Ent (prop));
	// cvar_hget(cvarh_vr_test_fling_away) ? ", away from it" : "", target.health));
	t1 = qbi::cvar_hget (G->cvarh_vr_test_fling_speed);
	t3 = QI (qbi::cvar_hget (G->cvarh_vr_test_fling_away) != 0.0f);
	if (t3)
	{
		ternary = qstr::away_from_it.id ();
	}
	else
	{
		ternary = qstr::empty.id ();
	}
	bi::dprint (bi::sprintf (qstr::fling_test_s_1f_kg_at,
	                         E (prop)->classname.bits (),
	                         t0,
	                         E (target)->classname.bits (),
	                         t1,
	                         speed,
	                         ternary,
	                         E (target)->health));
	// };
}

// weapons_test.qc:582
void VR_Throw_Test2H_Print ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Throw_Test2H_Print);
	float t0, t1, t2;
	int g_, p;
	// entity g = self;
	g_ = G->self.ofs ();
	// entity p = g.vr_2h_thrower;
	p = E (g_)->vr_2h_thrower.ofs ();
	// self = p;
	G->self = Ent (p);
	// time - g.vr_2h_thrown, VR_Throw_HandMayStrike(p, cVR_MainHand), VR_Throw_HandMayStrike(p, cVR_OffHand),
	t0 = G->time - E (g_)->vr_2h_thrown;
	t1 = qc::VR_Throw_HandMayStrike (Ent (p), qk::cVR_MainHand);
	// VR_Blow_Strikable(g)));
	t2 = qc::VR_Throw_HandMayStrike (Ent (p), 0.0f);
	bi::dprint (bi::sprintf (qstr::n2h_test_2f_s_after_the, t0, t1, t2, qc::VR_Blow_Strikable (game::self (), Ent (g_))));
	// self = g;
	G->self = Ent (g_);
	// if(g.cnt)
	if (E (g_)->cnt != 0.0f)
	{
		// remove(g);
		bi::remove (Ent (g_));
		// return;
		return;
	}
	// g.cnt = 1;
	Ent (g_).set (&qfields::cnt, 1.0f);
	// g.nextthink = time + 0.5;
	Ent (g_).set (&qfields::nextthink, G->time + 0.5f);
	// };
}

// weapons_test.qc:600
void VR_Throw_Test2H (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Throw_Test2H);
	float t1;
	int g_, t0;
	// makevectors(self.v_angle);
	bi::makevectors (self->v_angle);
	// entity g = spawn();
	g_ = bi::spawn ().ofs ();
	// g.classname = "test_gib";
	Ent (g_).set (&qfields::classname, qstr::test_gib);
	// setmodel(g, "progs/gib1.mdl");
	bi::setmodel (Ent (g_), qstr::progs_gib1_mdl);
	// setsize(g, '0 0 0', '0 0 0');
	bi::setsize (Ent (g_), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// g.movetype = MOVETYPE_NONE;
	Ent (g_).set (&qfields::movetype, 0.0f);
	// g.solid = SOLID_NOT_BUT_TOUCHABLE;
	Ent (g_).set (&qfields::solid, qk::SOLID_NOT_BUT_TOUCHABLE);
	// g.takedamage = DAMAGE_YES;
	Ent (g_).set (&qfields::takedamage, qk::DAMAGE_YES);
	// g.health = 10;
	Ent (g_).set (&qfields::health, 10.0f);
	// g.vr_gib = 1;
	Ent (g_).set (&qfields::vr_gib, 1.0f);
	// setorigin(g, self.origin + v_forward * 40 + '0 0 16');
	bi::setorigin (Ent (g_), (self->origin + (G->v_forward * 40.0f)) + glm::vec3 (0.0f, 0.0f, 16.0f));
	// VR_Throw_HandMayStrike(self, cVR_MainHand), VR_Throw_HandMayStrike(self, cVR_OffHand), VR_Blow_Strikable(g)));
	t0 = QI (qc::VR_Throw_HandMayStrike (self, qk::cVR_MainHand));
	t1 = qc::VR_Throw_HandMayStrike (self, qk::cVR_OffHand);
	bi::dprint (bi::sprintf (qstr::n2h_test_before_main_hand_strikes, t0, t1, qc::VR_Blow_Strikable (self, Ent (g_))));
	// self.vr_2h_letgo_hand = cVR_OffHand + 1;
	self.set (&qfields::vr_2h_letgo_hand, 1.0f);
	// self.vr_2h_letgo_time = time;
	self.set (&qfields::vr_2h_letgo_time, G->time);
	// VR_Throw_HandMayStrike(self, cVR_MainHand), VR_Throw_HandMayStrike(self, cVR_OffHand)));
	t0 = QI (qc::VR_Throw_HandMayStrike (self, qk::cVR_MainHand));
	bi::dprint (bi::sprintf (qstr::n2h_test_the_off_hand_let, t0, qc::VR_Throw_HandMayStrike (self, qk::cVR_OffHand)));
	// VR_Throw_TwoHanded(self, g);
	qc::VR_Throw_TwoHanded (self, Ent (g_));
	// g.think = VR_Throw_Test2H_Print;
	Ent (g_).set (&qfields::think, G->VR_Throw_Test2H_Print);
	// g.nextthink = time + 0.01;
	Ent (g_).set (&qfields::nextthink, G->time + 0.00999999978f);
	// };
}

// weapons_test.qc:628
void VR_Throw_TestUp (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Throw_TestUp);
	float best, t0, t2;
	int prop, e;
	glm::vec3 top, v0;
	// entity prop = world;
	prop = G->world.ofs ();
	// float best = 512;
	best = 512.0f;
	// for(entity e = nextent(world); e != world; e = nextent(e))
	e = bi::nextent (G->world).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!(e != G->world.ofs ()))
			break;
		// if(e.vr_rigid && e.carry_player == world && (e.touch == forcegrabbable_touch || e.vr_impact) &&
		t0 = E (e)->vr_rigid;
		t2 = t0 != 0.0f;
		if (QI (t2))
		{
			t2 = E (e)->carry_player == G->world;
		}
		t0 = t0 && t2;
		if (QI (t0))
		{
			t2 = (E (e)->touch == G->forcegrabbable_touch) || E (e)->vr_impact.bits ();
		}
		t0 = t0 && t2;
		if (QI (t0))
		{
			// vlen(e.origin - self.origin) < best)
			t2 = qbi::vlen (E (e)->origin - self->origin) < best;
		}
		if (t0 && t2)
		{
			// best = vlen(e.origin - self.origin);
			best = qbi::vlen (E (e)->origin - self->origin);
			// prop = e;
			prop = e;
		}
		// }
		e = bi::nextent (Ent (e)).ofs ();
	}
	// if(prop == world)
	if (prop == G->world.ofs ())
	{
		// dprint("throw test: no prop\n");
		bi::dprint (qstr::throw_test_no_prop_nl);
		// return;
		return;
	}
	// prop.throwhit = QVR_THROWHIT_HIT;
	Ent (prop).set (&qfields::throwhit, qk::QVR_THROWHIT_HIT);
	// prop.owner = world;
	Ent (prop).set (&qfields::owner, G->world);
	// prop.vr_fling_hit = 0;
	Ent (prop).set (&qfields::vr_fling_hit, 0.0f);
	// prop.fg_state = 0;
	Ent (prop).set (&qfields::fg_state, 0.0f);
	// prop.flags = prop.flags - (prop.flags & FL_ONGROUND);
	t0 = E (prop)->flags - (float)((int)E (prop)->flags & (int)qk::FL_ONGROUND);
	Ent (prop).set (&qfields::flags, t0);
	// vector top = VRGetHeadPos(self);
	top = qc::VRGetHeadPos (self);
	// top_z = max(top_z, self.absmax_z) + 4 - prop.mins_z; // (its bottom just over your head)
	t0 = qbi::max_ (top.z, self->absmax.z) + 4.0f;
	top.z = t0 - E (prop)->mins.z;
	// if(cvar_hget(cvarh_vr_test_throw_up_body))
	t0 = qbi::cvar_hget (G->cvarh_vr_test_throw_up_body) != 0.0f;
	if (QI (t0))
	{
		// top = self.origin + '0 0 16' - '0 0 0.5' * (prop.mins_z + prop.maxs_z); // (at your chest, in your box)
		top = (self->origin + glm::vec3 (0.0f, 0.0f, 16.0f)) -
		      (glm::vec3 (0.0f, 0.0f, 0.5f) * (E (prop)->mins.z + E (prop)->maxs.z));
	}
	// prop.carry_letgo = self; // (let go of by you: VR_Carry_Loose)
	Ent (prop).set (&qfields::carry_letgo, self);
	// prop.carry_letgo_time = time;
	Ent (prop).set (&qfields::carry_letgo_time, G->time);
	// setorigin(prop, top - '1 0 0' * 0.5 * (prop.mins_x + prop.maxs_x) - '0 1 0' * 0.5 * (prop.mins_y + prop.maxs_y));
	v0 = top - (glm::vec3 (0.5f, 0.0f, 0.0f) * (E (prop)->mins.x + E (prop)->maxs.x));
	bi::setorigin (Ent (prop), v0 - (glm::vec3 (0.0f, 0.5f, 0.0f) * (E (prop)->mins.y + E (prop)->maxs.y)));
	// prop.vr_spin = '0 0 0';
	Ent (prop).set (&qfields::vr_spin, glm::vec3 (0.0f, 0.0f, 0.0f));
	// prop.avelocity = '0 0 0';
	Ent (prop).set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// VR_Carry_Throw(prop, '0 0 1' * cvar_hget(cvarh_vr_test_throw_up_speed) * VRMetersToUnits());
	v0 = glm::vec3 (0.0f, 0.0f, 1.0f) * qbi::cvar_hget (G->cvarh_vr_test_throw_up_speed);
	v0 = v0 * qc::VRMetersToUnits ();
	qc::VR_Carry_Throw (self, Ent (prop), v0);
	// cvar_hget(cvarh_vr_test_throw_up_speed), self.health));
	bi::dprint (bi::sprintf (qstr::throw_test_s_thrown_up_from,
	                         E (prop)->classname.bits (),
	                         E (prop)->origin,
	                         qbi::cvar_hget (G->cvarh_vr_test_throw_up_speed),
	                         self->health));
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Test_HitRay ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Test_HitRay (game::self (), Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3));
}
void VR_Test_HitsMode ()
{
	float* const qg = qcvm->globals;
	qc::VR_Test_HitsMode (game::self (), Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Test_Hits ()
{
	float* const qg = qcvm->globals;
	qc::VR_Test_Hits (game::self ());
	QCPP_DONEG ();
}
void VR_Test_MissileTouch ()
{
	float* const qg = qcvm->globals;
	qc::VR_Test_MissileTouch ();
	QCPP_DONEG ();
}
void VR_Test_Missiles ()
{
	float* const qg = qcvm->globals;
	qc::VR_Test_Missiles (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Test_MissilesReport ()
{
	float* const qg = qcvm->globals;
	qc::VR_Test_MissilesReport ();
	QCPP_DONEG ();
}
void VR_Test_Fire ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Test_Fire (F (OFS_PARM0), QV (OFS_PARM1)).ofs ();
}
void VR_Test_FireFrom ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Test_FireFrom (F (OFS_PARM0), QV (OFS_PARM1), QV (OFS_PARM2)).ofs ();
}
void VR_GrenShot_TestShoot ()
{
	float* const qg = qcvm->globals;
	qc::VR_GrenShot_TestShoot ();
	QCPP_DONEG ();
}
void VR_Test_HeldProp ()
{
	float* const qg = qcvm->globals;
	qc::VR_Test_HeldProp (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_GrenShot_TestDud ()
{
	float* const qg = qcvm->globals;
	qc::VR_GrenShot_TestDud ();
	QCPP_DONEG ();
}
void VR_Test_CrateCover ()
{
	float* const qg = qcvm->globals;
	qc::VR_Test_CrateCover ();
	QCPP_DONEG ();
}
void VR_Test_CrateCoverReport ()
{
	float* const qg = qcvm->globals;
	qc::VR_Test_CrateCoverReport ();
	QCPP_DONEG ();
}
void VR_TestSpawn_FacingYaw ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_TestSpawn_FacingYaw (Ent (I (OFS_PARM0)));
}
void VR_Test_Fling ()
{
	float* const qg = qcvm->globals;
	qc::VR_Test_Fling (game::self ());
	QCPP_DONEG ();
}
void VR_Throw_Test2H_Print ()
{
	float* const qg = qcvm->globals;
	qc::VR_Throw_Test2H_Print ();
	QCPP_DONEG ();
}
void VR_Throw_Test2H ()
{
	float* const qg = qcvm->globals;
	qc::VR_Throw_Test2H (game::self ());
	QCPP_DONEG ();
}
void VR_Throw_TestUp ()
{
	float* const qg = qcvm->globals;
	qc::VR_Throw_TestUp (game::self ());
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
