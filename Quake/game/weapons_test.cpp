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
namespace fld
{
constexpr int classname = 28;
constexpr int angles_y = 20;
} // namespace fld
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
constexpr int T_MissileTouch = 2856;
constexpr int GrenadeExplode = 2872;
constexpr int GrenadeTouch = 2873;
constexpr int superspike_touch = 2889;
constexpr int forcegrabbable_touch = 3016;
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
	bi::traceline (xFrom, xTo, xFlags, self);
	return G->trace_ent == xTarget;
}

// weapons_test.qc:20
void VR_Test_HitsMode (Ent self, Ent t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Test_HitsMode);
	float mt, mb;
	glm::vec3 side, r;
	glm::vec3 lo = E (t)->origin + E (t)->mins;
	glm::vec3 hi = E (t)->origin + E (t)->maxs;
	glm::vec3 c = (lo + hi) * 0.5f;
	glm::vec3 dir = c - self->origin;
	dir.z = 0.0f;
	dir = qbi::normalize (dir);
	side.x = 0.0f - dir.y;
	side.y = dir.x;
	side.z = 0.0f;
	float halfw = ((E (t)->maxs.x - E (t)->mins.x) * 0.5f) - 2.0f;
	float halfh = ((E (t)->maxs.z - E (t)->mins.z) * 0.5f) - 2.0f;
	// float gunFlags = MOVE_HITGIBS | MOVE_HITMODEL;
	float gunFlags = 768.0f;
	float onC = 0.0f;
	float behindC = 0.0f;
	float onB = 0.0f;
	float meleeC = 0.0f;
	float meleeB = 0.0f;
	float thrownC = 0.0f;
	float thrownB = 0.0f;
	float grappleC = 0.0f;
	float grappleB = 0.0f;
	float k = 0.0f;
	while (frame.turn () && (k < 6.0f))
	{
		float sx = 1.0f;
		float sz = 1.0f;
		if ((float)((int)k & (int)1.0f) != 0.0f)
		{
			sx = -1.0f;
		}
		// (low: beside the legs, above the floor)
		if (k >= 4.0f)
		{
			sz = 0.0f;
		}
		else if (k >= 2.0f)
		{
			sz = -0.5f;
		}
		glm::vec3 at = (c + ((side * halfw) * sx)) + ((glm::vec3 (0.0f, 0.0f, 1.0f) * halfh) * sz);
		if (qc::VR_Test_HitRay (self, t, at - (dir * 64.0f), at + (dir * 128.0f), gunFlags) != 0.0f)
		{
			onC = onC + 1.0f;
		}
		else if ((G->trace_fraction < 1.0f) && (G->trace_ent == G->world))
		{
			behindC = behindC + 1.0f;
		}
		if (qc::VR_Test_HitRay (self, t, at - (dir * 64.0f), at + (dir * 128.0f), qk::MOVE_HITMODEL_GRAPPLE) != 0.0f)
		{
			grappleC = grappleC + 1.0f;
		}
		if (bi::hitmodel_target (t) != 0.0f)
		{
			mt = bi::hitmodel_segment (t, at - (dir * 24.0f), at + (dir * 24.0f), 3.0f, qk::HITCLASS_MELEE);
		}
		else
		{
			mt = qc::VR_SegmentBox (at - (dir * 24.0f),
			                        at + (dir * 24.0f),
			                        lo - glm::vec3 (3.0f, 3.0f, 3.0f),
			                        hi + glm::vec3 (3.0f, 3.0f, 3.0f));
		}
		if (mt >= 0.0f)
		{
			meleeC = meleeC + 1.0f;
		}
		bi::tracebox (at - (dir * 64.0f),
		              glm::vec3 (-6.0f, -6.0f, -6.0f),
		              glm::vec3 (6.0f, 6.0f, 6.0f),
		              at + (dir * 128.0f),
		              qk::MOVE_HITMODEL_THROWN,
		              self);
		if (G->trace_ent == t)
		{
			thrownC = thrownC + 1.0f;
		}
		k = k + 1.0f;
	}
	float heads = 0.0f;
	float headOn = 0.0f;
	float chestOn = 0.0f;
	float chestHead = 0.0f;
	float chestLimb = 0.0f;
	float chestLegs = 0.0f;
	float meleeHeadOn = 0.0f;
	float meleeHeads = 0.0f;
	glm::vec3 chest = c + ((glm::vec3 (0.0f, 0.0f, 1.0f) * halfh) * 0.349999994f);
	if (qc::VR_Test_HitRay (self, t, chest - (dir * 64.0f), chest + (dir * 128.0f), gunFlags) != 0.0f)
	{
		onB = onB + 1.0f;
	}
	bi::dprint (bi::sprintf (qstr::hittest_s_at_v_size_v,
	                         E (t)->classname.bits (),
	                         E (t)->origin,
	                         E (t)->mins,
	                         E (t)->maxs,
	                         E (t)->solid));
	bi::dprint (bi::sprintf (qstr::the_middle_ray_from_v_met,
	                         chest - (dir * 64.0f),
	                         E (G->trace_ent)->classname.bits (),
	                         E (G->trace_ent)->origin,
	                         G->trace_endpos));
	bi::dprint (
	    bi::sprintf (qstr::f_startsolid_d_its_solid_d, G->trace_fraction, G->trace_startsolid, E (G->trace_ent)->solid));
	bi::dprint (qstr::nl);
	if (qc::VR_Test_HitRay (self, t, chest - (dir * 64.0f), chest + (dir * 128.0f), qk::MOVE_HITMODEL_GRAPPLE) != 0.0f)
	{
		grappleB = grappleB + 1.0f;
	}
	if (bi::hitmodel_target (t) != 0.0f)
	{
		mb = bi::hitmodel_segment (t, chest - (dir * 24.0f), chest + (dir * 24.0f), 3.0f, qk::HITCLASS_MELEE);
	}
	else
	{
		mb = qc::VR_SegmentBox (chest - (dir * 24.0f),
		                        chest + (dir * 24.0f),
		                        lo - glm::vec3 (3.0f, 3.0f, 3.0f),
		                        hi + glm::vec3 (3.0f, 3.0f, 3.0f));
	}
	if (mb >= 0.0f)
	{
		meleeB = meleeB + 1.0f;
	}
	bi::tracebox (chest - (dir * 64.0f),
	              glm::vec3 (-6.0f, -6.0f, -6.0f),
	              glm::vec3 (6.0f, 6.0f, 6.0f),
	              chest + (dir * 128.0f),
	              qk::MOVE_HITMODEL_THROWN,
	              self);
	if (G->trace_ent == t)
	{
		thrownB = thrownB + 1.0f;
	}
	float hasHead = qc::PositionalHead (t);
	glm::vec3 head = E (t)->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * G->xHeadUp);
	float yaw = E (t)->angles.y * 0.0174532924f;
	head.x = head.x + (qbi::cos (yaw) * G->xHeadForward);
	head.y = head.y + (qbi::sin (yaw) * G->xHeadForward);
	glm::vec3 v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * qbi::cos (yaw);
	glm::vec3 v1 = glm::vec3 (0.0f, 1.0f, 0.0f) * qbi::sin (yaw);
	head = head + qc::VR_HeadSide (v0 + v1);
	k = 0.0f;
	while (frame.turn () && (k < 24.0f))
	{
		float a = k * 0.261799395f;
		r.x = qbi::cos (a);
		r.y = qbi::sin (a);
		r.z = 0.0f;
		if (hasHead != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_Test_HitRay (self, t, head - (r * 64.0f), head + (r * 128.0f), gunFlags);
		}
		if (hasHead && F (OFS_RETURN))
		{
			headOn = headOn + 1.0f;
			if (qc::PositionalRegion (t, G->trace_endpos, r) == 1.0f)
			{
				heads = heads + 1.0f;
			}
			if (qbi::cvar_hget (G->cvarh_developer) > 1.0f)
			{
				F (OFS_RETURN) = qbi::vlen (bi::hitmodel_rest (t, G->trace_endpos) - head);
				bi::dprint (bi::sprintf (qstr::hittest_head_ray_d_the_rest, k, F (OFS_RETURN), G->xHeadRadius));
			}
		}
		if (hasHead != 0.0f)
		{
			bi::hitmodel_target (t);
		}
		if (hasHead && F (OFS_RETURN))
		{
			float mt_77555 = bi::hitmodel_segment (t, head - (r * 24.0f), head, 3.0f, qk::HITCLASS_MELEE);
			if (mt_77555 > 0.0f)
			{
				meleeHeadOn = meleeHeadOn + 1.0f;
				if (qc::PositionalRegion (t, (head - (r * 24.0f)) + ((r * 24.0f) * mt_77555), r) == 1.0f)
				{
					meleeHeads = meleeHeads + 1.0f;
				}
			}
		}
		if (qc::VR_Test_HitRay (self, t, chest - (r * 64.0f), chest + (r * 128.0f), gunFlags) != 0.0f)
		{
			chestOn = chestOn + 1.0f;
			float reg = qc::PositionalRegion (t, G->trace_endpos, r);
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
		}
		k = k + 1.0f;
	}
	int mode = qstr::model.id ();
	bi::dprint (bi::sprintf (qstr::hittest_s_s_corner_rays_d, E (t)->classname.bits (), mode, onC, behindC, onB));
	bi::dprint (bi::sprintf (qstr::grapple_corners_d_6_middle_d, grappleC, grappleB, meleeC, meleeB));
	bi::dprint (bi::sprintf (qstr::thrown_corners_d_6_middle_d, thrownC, thrownB, headOn, heads));
	bi::dprint (bi::sprintf (qstr::chest_ring_d_24_on_it, chestOn, chestHead, chestLimb, chestLegs));
	bi::dprint (bi::sprintf (qstr::melee_head_ring_d_24_on, meleeHeadOn, meleeHeads));
}

// weapons_test.qc:117
void VR_Test_Hits (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Test_Hits);
	int t = G->world.ofs ();
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		if ((float)((int)E (e)->flags & (int)qk::FL_MONSTER) && (e != self.ofs ()))
		{
			t = e;
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	if (t == G->world.ofs ())
	{
		bi::dprint (qstr::hittest_no_monster_nl);
		return;
	}
	qc::VR_Test_HitsMode (self, Ent (t));
	glm::vec3 at = E (t)->origin;
	e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		float t0 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
		bool t1 = e != self.ofs ();
		if (t0 && t1 && (qbi::vlen (E (e)->origin - at) < 64.0f))
		{
			bi::remove (Ent (e));
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
}

// weapons_test.qc:149
void VR_Test_MissileTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Test_MissileTouch);
	if (G->other == G->vr_test_target)
	{
		G->vr_test_on = G->vr_test_on + 1.0f;
	}
	else if (G->other == G->world)
	{
		G->vr_test_world = G->vr_test_world + 1.0f;
	}
	else
	{
		G->vr_test_other = G->vr_test_other + 1.0f;
	}
	if (QCPP_SEQ (E (G->self)->classname, qstr::spike))
	{
		qc::spike_touch ();
		return;
	}
	qc::T_MissileTouch ();
}

// weapons_test.qc:158
void VR_Test_Missiles (float xRockets)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Test_Missiles);
	const Ent self = game::self ();
	glm::vec3 side;
	int t = G->world.ofs ();
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		if ((float)((int)E (e)->flags & (int)qk::FL_MONSTER) && (e != G->self.ofs ()))
		{
			t = e;
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	if (t == G->world.ofs ())
	{
		bi::dprint (qstr::hittest_no_monster_nl);
		return;
	}
	if (t != G->vr_test_target.ofs ())
	{
		G->vr_test_target = Ent (t);
		G->vr_test_home = E (t)->origin;
		G->vr_test_shot = 0.0f;
	}
	bi::setorigin (Ent (t), G->vr_test_home);
	Ent (t).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// (no pain, no shove: it stands as it was)
	Ent (t).set (&qfields::takedamage, qk::DAMAGE_NO);
	G->vr_test_other = 0.0f;
	G->vr_test_world = 0.0f;
	G->vr_test_on = 0.0f;
	glm::vec3 lo = E (t)->origin + E (t)->mins;
	glm::vec3 hi = E (t)->origin + E (t)->maxs;
	glm::vec3 c = (lo + hi) * 0.5f;
	glm::vec3 dir = c - self->origin;
	dir.z = 0.0f;
	dir = qbi::normalize (dir);
	side.x = 0.0f - dir.y;
	side.y = dir.x;
	side.z = 0.0f;
	float halfw = ((E (t)->maxs.x - E (t)->mins.x) * 0.5f) - 2.0f;
	float halfh = ((E (t)->maxs.z - E (t)->mins.z) * 0.5f) - 2.0f;
	float k = G->vr_test_shot;
	G->vr_test_shot = qc::mod (G->vr_test_shot + 1.0f, 7.0f);
	float sx = 1.0f;
	float sz = 1.0f;
	if ((float)((int)k & (int)1.0f) != 0.0f)
	{
		sx = -1.0f;
	}
	if (k >= 4.0f)
	{
		sz = 0.0f;
	}
	else if (k >= 2.0f)
	{
		sz = -0.5f;
	}
	glm::vec3 at = (c + ((side * halfw) * sx)) + ((glm::vec3 (0.0f, 0.0f, 1.0f) * halfh) * sz);
	// the middle (chest height)
	if (k == 6.0f)
	{
		at = c + ((glm::vec3 (0.0f, 0.0f, 1.0f) * halfh) * 0.349999994f);
	}
	// (in front of the player's hands, which it would meet)
	int m = qc::launch_spike (at - (dir * 64.0f), dir).ofs ();
	if (xRockets == 2.0f)
	{
		// the grappling hook's class (its tolerance): a hook's hit test
		Ent (m).set (&qfields::vr_hitclass, qk::HITCLASS_GRAPPLE);
	}
	else if (xRockets != 0.0f)
	{
		Ent (m).set (&qfields::classname, qstr::missile);
		bi::setmodel (Ent (m), qstr::progs_missile_mdl);
		bi::setsize (Ent (m), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
		Ent (m).set (&qfields::velocity, dir * 1000.0f);
	}
	Ent (m).set (&qfields::touch, game::Fn (fnum::VR_Test_MissileTouch));
	int kind = qstr::nail.id ();
	if (xRockets == 2.0f)
	{
		kind = qstr::hook.id ();
	}
	else if (xRockets != 0.0f)
	{
		kind = qstr::rocket.id ();
	}
	bi::dprint (bi::sprintf (qstr::hittest_s_s_d, E (t)->classname.bits (), kind, k));
}

// weapons_test.qc:215
void VR_Test_MissilesReport ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Test_MissilesReport);
	int what = qstr::nothing.id ();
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
	bi::dprint (bi::sprintf (qstr::touched_s_nl, what));
}

// weapons_test.qc:229
Ent VR_Test_Fire (float xKind, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Test_Fire);
	glm::vec3 from = E (G->self)->origin + E (G->self)->view_ofs;
	glm::vec3 dir = qbi::normalize (xAt - from);
	// (ahead of your hands)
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
	if (xKind == 10.0f)
	{
		// traceline(from, from + dir * 2048, MOVE_HITGIBS | MOVE_HITMODEL | MOVE_PORTALS, self); // (a pellet's: FireBulletsImpl)
		bi::traceline (from, from + (dir * 2048.0f), 4864.0f, G->self);
		what = qstr::nothing.id ();
		if (G->trace_ent != G->world)
		{
			what = E (G->trace_ent)->classname.id ();
		}
		else if (G->trace_fraction < 1.0f)
		{
			what = qstr::the_world.id ();
		}
		bi::dprint (bi::sprintf (qstr::test_fire_shot_from_3f_3f, from.x, from.y, from.z, dir.x, dir.y, dir.z));
		t0 = bi::portal_crossings () > 0.0f;
		if (QI (t0))
		{
			t0 = bi::portal_crossings ();
			v0 = bi::portal_entry (0.0f);
			v1 = bi::portal_exit (bi::portal_crossings () - 1.0f);
			bi::portal_turn (dir);
			bi::dprint (bi::sprintf (qstr::through_d_teleporter_s_in_at, t0, v0, v1, QV (OFS_RETURN)));
		}
		bi::dprint (bi::sprintf (qstr::hit_s_at_3f_3f_3f, what, G->trace_endpos.x, G->trace_endpos.y, G->trace_endpos.z));
		G->vr_tracer_hand = -1.0f;
		G->vr_tracer_from = from;
		// (and the shot itself)
		qc::FireBulletsImpl (1.0f, dir, glm::vec3 (0.0f, 0.0f, 0.0f), from, 2048.0f, 0.0f);
		return G->world;
	}
	if (xKind == 2.0f)
	{
		m = bi::spawn ().ofs ();
		Ent (m).set (&qfields::owner, G->self);
		Ent (m).set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
		Ent (m).set (&qfields::solid, qk::SOLID_BBOX);
		Ent (m).set (&qfields::classname, qstr::grenade);
		Ent (m).set (&qfields::touch, game::Fn (fnum::GrenadeTouch));
		Ent (m).set (&qfields::nextthink, G->time + 2.5f);
		Ent (m).set (&qfields::think, game::Fn (fnum::GrenadeExplode));
		bi::setmodel (Ent (m), qstr::progs_grenade_mdl);
		bi::setsize (Ent (m), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
		bi::setorigin (Ent (m), from);
		Ent (m).set (&qfields::velocity, dir * 600.0f);
		// (as the launcher's: W_FireGrenade)
		qc::VR_Grenade_Make (Ent (m), game::Fn (fnum::GrenadeExplode), 2.5f, 1.0f);
	}
	else if (xKind == 4.0f)
	{
		m = qc::LaunchLaser (game::self (), from, dir).ofs ();
	}
	else
	{
		if (xKind >= 5.0f)
		{
			// (the other games' projectiles: vr_projhit_test.qc)
			m = qc::VR_ProjTest_Launch (game::self (), xKind, from, dir).ofs ();
			if (!(m == G->world.ofs ()))
				goto s224802;
			return G->world;
		}
		m = qc::launch_spike (from, dir).ofs ();
		if (xKind == 0.0f)
		{
			Ent (m).set (&qfields::classname, qstr::missile);
			Ent (m).set (&qfields::touch, game::Fn (fnum::T_MissileTouch));
			Ent (m).set (&qfields::vr_shot_push_kind, 0.0f);
			bi::setmodel (Ent (m), qstr::progs_missile_mdl);
			Ent (m).set (&qfields::velocity, dir * 1000.0f);
		}
		else if (xKind == 3.0f)
		{
			Ent (m).set (&qfields::touch, game::Fn (fnum::superspike_touch));
			Ent (m).set (&qfields::vr_shot_push_kind, qk::QVR_SHOTPUSH_SUPERNAIL);
			bi::setmodel (Ent (m), qstr::progs_s_spike_mdl);
		}
		bi::setsize (Ent (m), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	}
s224802:
	Ent (m).set (&qfields::angles, bi::vectoangles (E (m)->velocity));
	return Ent (m);
}

// weapons_test.qc:310
void VR_GrenShot_TestShoot ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GrenShot_TestShoot);
	int best = G->world.ofs ();
	float bestDist = 4000.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		if (qc::VR_GrenShot_Is (Ent (e)) && E (e)->takedamage &&
		    (qbi::vlen (E (e)->origin - E (G->self)->origin) < bestDist))
		{
			best = e;
			bestDist = qbi::vlen (E (e)->origin - E (G->self)->origin);
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	if (best == G->world.ofs ())
	{
		bi::dprint (qstr::test_no_grenade_to_shoot_nl);
		return;
	}
	glm::vec3 at = E (best)->origin + ((E (best)->mins + E (best)->maxs) * 0.5f);
	float kind = qbi::cvar_hget (G->cvarh_vr_test_grenade_shot);
	float t0 = E (best)->owner.bits ();
	float t1 = qbi::vlen (at - (E (G->self)->origin + E (G->self)->view_ofs));
	bi::dprint (bi::sprintf (qstr::test_shooting_s_s_s_at,
	                         E (best)->classname.bits (),
	                         E (QI (t0))->classname.bits (),
	                         at,
	                         t1,
	                         qbi::vlen (E (best)->velocity),
	                         E (best)->vr_shot_radius,
	                         kind));
	qc::VR_Test_Fire (kind, at);
}

// weapons_test.qc:337
void VR_Test_HeldProp (float xPick, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Test_HeldProp);
	const Ent self = game::self ();
	float t1 = F (82555); // (read before written on a path: the VM's slot)
	if (xPick == 10.0f)
	{
		if (self->ammo_rockets < 1.0f)
		{
			self.set (&qfields::ammo_rockets, 1.0f);
		}
		qc::VR_HandGrenade_Take (xHand);
		bi::dprint (Str (xHand == qk::cVR_MainHand ? qstr::test_a_hand_grenade_in_the.id ()
		                                           : qstr::test_a_hand_grenade_in_the_2.id ()));
		return;
	}
	if (xPick == 13.0f)
	{
		int crateNear = G->world.ofs ();
		float crateDist = 512.0f;
		int crateE = bi::nextent (G->world).ofs ();
		while (frame.turn () && crateE)
		{
			if (qc::VR_Crate_Is (Ent (crateE)) && (E (crateE)->carry_player == G->world) &&
			    (qbi::vlen (E (crateE)->origin - self->origin) < crateDist))
			{
				crateNear = crateE;
				crateDist = qbi::vlen (E (crateE)->origin - self->origin);
			}
			crateE = bi::nextent (Ent (crateE)).ofs ();
		}
		if (crateNear == G->world.ofs ())
		{
			bi::dprint (qstr::test_no_crate_or_barrel_nl);
			return;
		}
		// setorigin(crateNear, (VRGetHandPos(cVR_OffHand) + VRGetHandPos(cVR_MainHand)) * 0.5 - (crateNear.mins + crateNear.maxs) * 0.5);
		glm::vec3 v4 = (self->handpos * 0.0f) + (self->offhandpos * 1.0f);
		v4 = (v4 + ((self->handpos * 1.0f) + (self->offhandpos * 0.0f))) * 0.5f;
		bi::setorigin (Ent (crateNear), v4 - ((E (crateNear)->mins + E (crateNear)->maxs) * 0.5f));
		qc::VR_Carry_Start (G->self, qk::cVR_OffHand, Ent (crateNear));
		bi::dprint (bi::sprintf (qstr::test_s_health_0f_in_the, E (crateNear)->model.bits (), E (crateNear)->health));
		return;
	}
	int heldClass = xPick == 9.0f ? qstr::vr_rock.id ()
	                              : (xPick == 11.0f ? qstr::item_shells.id ()
	                                                : (xPick == 14.0f ? qstr::vr_bayonet.id () : qstr::vr_brick.id ()));
	int heldNear = G->world.ofs ();
	float heldDist = 100000.0f;
	int heldE = bi::find (G->world, fld::classname, Str (heldClass)).ofs ();
	while (frame.turn () && heldE)
	{
		float t0 = E (heldE)->carry_player == G->world;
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
			heldNear = heldE;
			heldDist = qbi::vlen (E (heldE)->origin - self->origin);
		}
		heldE = bi::find (Ent (heldE), fld::classname, Str (heldClass)).ofs ();
	}
	if (heldNear == G->world.ofs ())
	{
		bi::dprint (bi::sprintf (qstr::test_no_s_nl, heldClass));
		return;
	}
	bi::setorigin (Ent (heldNear),
	               (self->handpos * float (xHand != qk::cVR_OffHand)) +
	                   (self->offhandpos * float (xHand == qk::cVR_OffHand)));
	qc::VR_Carry_Start (G->self, xHand, Ent (heldNear));
	bi::dprint (bi::sprintf (qstr::test_s_s_in_the_s,
	                         E (heldNear)->model.bits (),
	                         heldClass,
	                         xHand == qk::cVR_MainHand ? qstr::main.id () : qstr::off.id ()));
}

// weapons_test.qc:395
void VR_GrenShot_TestDud ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GrenShot_TestDud);
	const Ent self = game::self ();
	float t1 = F (82583); // (read before written on a path: the VM's slot)
	float t0 = !qc::VRIsHandEmpty (G->self, qk::cVR_OffHand);
	if (!QI (t0))
	{
		int t90 = qc::VR_Carry_Held (G->self, qk::cVR_OffHand).ofs ();
		t1 = t90 != G->world.ofs ();
	}
	if (t0 || t1)
	{
		bi::dprint (qstr::test_the_off_hand_isn_t);
		return;
	}
	if (self->ammo_rockets < 1.0f)
	{
		self.set (&qfields::ammo_rockets, 1.0f);
	}
	qc::VR_HandGrenade_Take (qk::cVR_OffHand);
	int g_ = qc::VR_Carry_Held (G->self, qk::cVR_OffHand).ofs ();
	if (g_ == G->world.ofs () || !E (g_)->vr_hgren)
	{
		bi::dprint (qstr::test_no_hand_grenade_taken_nl);
		return;
	}
	qc::VR_Carry_Release (qk::cVR_OffHand, Ent (g_));
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * self->v_viewangle.y);
	glm::vec3 ahead = self->origin + (G->v_forward * qbi::cvar_hget (G->cvarh_vr_test_grenade_dist));
	bi::traceline (ahead + glm::vec3 (0.0f, 0.0f, 16.0f), ahead - glm::vec3 (0.0f, 0.0f, 256.0f), 1.0f, G->self);
	bi::setorigin (Ent (g_),
	               (G->trace_endpos - E (g_)->mins) +
	                   (glm::vec3 (0.0f, 0.0f, 1.0f) *
	                    (1.0f + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_test_grenade_height)))));
	Ent (g_).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	Ent (g_).set (&qfields::vr_spin, glm::vec3 (0.0f, 0.0f, 0.0f));
	Ent (g_).set (&qfields::vr_gren_lastvel, glm::vec3 (0.0f, 0.0f, 0.0f));
	Ent (g_).set (&qfields::vr_gren_lastorg, E (g_)->origin);
	if (!QI (qbi::cvar_hget (G->cvarh_vr_test_grenade_yours)))
	{
		// (nobody's, as an enemy's lying about: your blows meet it, VR_Blow_Strikable)
		Ent (g_).set (&qfields::owner, G->world);
	}
	bi::dprint (bi::sprintf (qstr::test_a_dud_hand_grenade_on,
	                         E (g_)->origin,
	                         qbi::vlen (E (g_)->origin - self->origin),
	                         E (g_)->vr_hgren_armed,
	                         E (g_)->vr_gren_fuse));
}

// weapons_test.qc:431
void VR_Test_CrateCover ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Test_CrateCover);
	int player = G->self.ofs ();
	float yaw = E (player)->v_viewangle.y;
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * yaw);
	glm::vec3 fwd = G->v_forward;
	glm::vec3 right = G->v_right;
	glm::vec3 at = E (player)->origin + (fwd * 56.0f);
	// (on the floor)
	bi::traceline (at + glm::vec3 (0.0f, 0.0f, 8.0f), at - glm::vec3 (0.0f, 0.0f, 256.0f), 1.0f, Ent (player));
	int cover = qc::VR_Crate_TestSpawn (G->trace_endpos, 2.0f, yaw, 0.0f).ofs ();
	at = (E (player)->origin + (right * 48.0f)) + (fwd * 8.0f);
	bi::traceline (at + glm::vec3 (0.0f, 0.0f, 8.0f), at - glm::vec3 (0.0f, 0.0f, 256.0f), 1.0f, Ent (player));
	qc::VR_Crate_TestSpawn (G->trace_endpos, 1.0f, yaw + 15.0f, 0.0f);
	glm::vec3 from = E (player)->origin + glm::vec3 (0.0f, 0.0f, 16.0f);
	bi::traceline (from, from + (fwd * 320.0f), 1.0f, Ent (player));
	at = (G->trace_endpos - (fwd * 32.0f)) - glm::vec3 (0.0f, 0.0f, 16.0f);
	int grunt = qc::VR_Test_Spawn (Ent (player), 0.0f, at, -1.0f).ofs ();
	G->self = Ent (player);
	if (!grunt)
	{
		G->vr_test_cover_grunt = G->world;
		return;
	}
	QSETF (grunt, fld::angles_y, 225203, yaw + 180.0f);
	G->vr_test_cover_grunt = Ent (grunt);
	float t90 = qbi::vlen (E (grunt)->origin - E (player)->origin);
	bi::dprint (
	    bi::sprintf (qstr::cover_test_large_crate_at_v, E (cover)->origin, E (cover)->mins, E (cover)->maxs, E (grunt)->origin, t90));
	qc::centerprint (Ent (player), qstr::crouch_behind_the_large_crate_nl);
}

// weapons_test.qc:465
void VR_Test_CrateCoverReport ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Test_CrateCoverReport);
	int player = G->self.ofs ();
	int grunt = G->vr_test_cover_grunt.ofs ();
	if ((grunt == G->world.ofs ()) || QCPP_SNE (E (grunt)->classname, qstr::monster_army) || (E (grunt)->health <= 0.0f))
	{
		qc::sprint (Ent (player), qstr::cover_test_no_grunt_crate_cover);
		return;
	}
	G->self = Ent (grunt);
	float sees = qc::visible (game::self (), Ent (player));
	G->self = Ent (player);
	glm::vec3 head = qc::VRGetHeadPos (Ent (player));
	int ternary = sees != 0.0f ? qstr::sees.id () : qstr::can_t_see.id ();
	float t1 = head.z - (E (player)->origin.z + E (player)->mins.z);
	int msg = bi::sprintf (qstr::cover_test_the_grunt_s_you,
	                       ternary,
	                       t1,
	                       E (grunt)->enemy.ofs () == player ? qstr::awake_after_you.id () : qstr::asleep.id ())
	              .id ();
	qc::sprint (Ent (player), Str (msg));
	qc::centerprint (Ent (player), Str (msg));
}

// weapons_test.qc:487
float VR_TestSpawn_FacingYaw (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TestSpawn_FacingYaw);
	float f = qbi::cvar_hget (G->cvarh_vr_test_spawn_facing);
	if (f == 1.0f)
	{
		return bi::anglemod (E (p)->v_viewangle.y + 180.0f);
	}
	if (f == 2.0f)
	{
		return bi::anglemod (E (p)->v_viewangle.y);
	}
	if ((f == 4.0f) || (f == 5.0f))
	{
		return bi::anglemod (E (p)->v_viewangle.y + (f == 4.0f ? 90.0f : -90.0f));
	}
	return -1.0f;
}

// weapons_test.qc:509
void VR_Test_Fling (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Test_Fling);
	float best, t0, t1;
	int e;
	glm::vec3 dir;
	int p = self.ofs ();
	int target = p;
	if (!QI (qbi::cvar_hget (G->cvarh_vr_test_fling_at)))
	{
		target = G->world.ofs ();
		best = 100000.0f;
		e = bi::nextent (G->world).ofs ();
		while (frame.turn () && (e != G->world.ofs ()))
		{
			t0 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
			if (t0 && (t0 != 0.0f) && (E (e)->health > 0.0f) && (qbi::vlen (E (e)->origin - E (p)->origin) < best))
			{
				best = qbi::vlen (E (e)->origin - E (p)->origin);
				target = e;
			}
			e = bi::nextent (Ent (e)).ofs ();
		}
	}
	int prop = G->world.ofs ();
	best = 512.0f;
	e = bi::nextent (G->world).ofs ();
	while (frame.turn () && (e != G->world.ofs ()))
	{
		t0 = E (e)->vr_rigid;
		t1 = (t0 != 0.0f) && (E (e)->carry_player == G->world);
		if (t0 && t1 && ((E (e)->touch == game::Fn (fnum::forcegrabbable_touch)) || E (e)->vr_impact.bits ()) &&
		    (qbi::vlen (E (e)->origin - E (p)->origin) < best))
		{
			best = qbi::vlen (E (e)->origin - E (p)->origin);
			prop = e;
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	if ((target == G->world.ofs ()) || (prop == G->world.ofs ()))
	{
		bi::dprint (qstr::fling_test_no_monster_or_no);
		return;
	}
	glm::vec3 mid = 0.5f * (E (target)->absmin + E (target)->absmax);
	if (target == p)
	{
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_viewangle.y);
		// (towards you from ahead)
		dir = -1.0f * G->v_forward;
	}
	else
	{
		dir = mid - E (p)->origin;
		dir.z = 0.0f;
		dir = qbi::normalize (dir);
	}
	float half = 0.5f * qbi::max_ (E (target)->size.x, E (target)->size.y);
	t0 = qbi::cvar_hget (G->cvarh_vr_test_fling_speed);
	float speed = t0 * qc::VRMetersToUnits ();
	glm::vec3 at = mid - (dir * (half + 40.0f));
	glm::vec3 vel = dir * speed;
	if (qbi::cvar_hget (G->cvarh_vr_test_fling_away) != 0.0f)
	{
		at = mid - (dir * (half - 4.0f));
		vel = -1.0f * vel;
	}
	Ent (prop).set (&qfields::owner, G->world);
	Ent (prop).set (&qfields::throwhit, 0.0f);
	Ent (prop).set (&qfields::carry_letgo, G->world);
	Ent (prop).set (&qfields::vr_fling_hit, 0.0f);
	Ent (prop).set (&qfields::fg_state, 0.0f);
	Ent (prop).set (&qfields::flags, E (prop)->flags - (float)((int)E (prop)->flags & (int)qk::FL_ONGROUND));
	bi::setorigin (Ent (prop), at - (0.5f * (E (prop)->mins + E (prop)->maxs)));
	Ent (prop).set (&qfields::velocity, vel);
	t0 = qc::VR_Thrown_Mass (Ent (prop));
	t1 = qbi::cvar_hget (G->cvarh_vr_test_fling_speed);
	int ternary = qbi::cvar_hget (G->cvarh_vr_test_fling_away) != 0.0f ? qstr::away_from_it.id () : qstr::empty.id ();
	bi::dprint (bi::sprintf (qstr::fling_test_s_1f_kg_at,
	                         E (prop)->classname.bits (),
	                         t0,
	                         E (target)->classname.bits (),
	                         t1,
	                         speed,
	                         ternary,
	                         E (target)->health));
}

// weapons_test.qc:582
void VR_Throw_Test2H_Print ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Throw_Test2H_Print);
	int g_ = G->self.ofs ();
	int p = E (g_)->vr_2h_thrower.ofs ();
	G->self = Ent (p);
	// time - g.vr_2h_thrown, VR_Throw_HandMayStrike(p, cVR_MainHand), VR_Throw_HandMayStrike(p, cVR_OffHand),
	float t0 = G->time - E (g_)->vr_2h_thrown;
	float t1 = qc::VR_Throw_HandMayStrike (Ent (p), qk::cVR_MainHand);
	float t2 = qc::VR_Throw_HandMayStrike (Ent (p), 0.0f);
	bi::dprint (bi::sprintf (qstr::n2h_test_2f_s_after_the, t0, t1, t2, qc::VR_Blow_Strikable (game::self (), Ent (g_))));
	G->self = Ent (g_);
	if (E (g_)->cnt != 0.0f)
	{
		bi::remove (Ent (g_));
		return;
	}
	Ent (g_).set (&qfields::cnt, 1.0f);
	Ent (g_).set (&qfields::nextthink, G->time + 0.5f);
}

// weapons_test.qc:600
void VR_Throw_Test2H (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Throw_Test2H);
	bi::makevectors (self->v_angle);
	int g_ = bi::spawn ().ofs ();
	Ent (g_).set (&qfields::classname, qstr::test_gib);
	bi::setmodel (Ent (g_), qstr::progs_gib1_mdl);
	bi::setsize (Ent (g_), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	Ent (g_).set (&qfields::movetype, qk::MOVETYPE_NONE);
	Ent (g_).set (&qfields::solid, qk::SOLID_NOT_BUT_TOUCHABLE);
	Ent (g_).set (&qfields::takedamage, qk::DAMAGE_YES);
	Ent (g_).set (&qfields::health, 10.0f);
	Ent (g_).set (&qfields::vr_gib, 1.0f);
	bi::setorigin (Ent (g_), (self->origin + (G->v_forward * 40.0f)) + glm::vec3 (0.0f, 0.0f, 16.0f));
	int t0 = QI (qc::VR_Throw_HandMayStrike (self, qk::cVR_MainHand));
	float t1 = qc::VR_Throw_HandMayStrike (self, qk::cVR_OffHand);
	bi::dprint (bi::sprintf (qstr::n2h_test_before_main_hand_strikes, t0, t1, qc::VR_Blow_Strikable (self, Ent (g_))));
	// self.vr_2h_letgo_hand = cVR_OffHand + 1;
	self.set (&qfields::vr_2h_letgo_hand, 1.0f);
	self.set (&qfields::vr_2h_letgo_time, G->time);
	t0 = QI (qc::VR_Throw_HandMayStrike (self, qk::cVR_MainHand));
	bi::dprint (bi::sprintf (qstr::n2h_test_the_off_hand_let, t0, qc::VR_Throw_HandMayStrike (self, qk::cVR_OffHand)));
	qc::VR_Throw_TwoHanded (self, Ent (g_));
	Ent (g_).set (&qfields::think, game::Fn (fnum::VR_Throw_Test2H_Print));
	Ent (g_).set (&qfields::nextthink, G->time + 0.00999999978f);
}

// weapons_test.qc:628
void VR_Throw_TestUp (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Throw_TestUp);
	int prop = G->world.ofs ();
	float best = 512.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && (e != G->world.ofs ()))
	{
		float t0 = E (e)->vr_rigid;
		float t2 = (t0 != 0.0f) && (E (e)->carry_player == G->world);
		if (t0 && t2 && ((E (e)->touch == game::Fn (fnum::forcegrabbable_touch)) || E (e)->vr_impact.bits ()) &&
		    (qbi::vlen (E (e)->origin - self->origin) < best))
		{
			best = qbi::vlen (E (e)->origin - self->origin);
			prop = e;
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	if (prop == G->world.ofs ())
	{
		bi::dprint (qstr::throw_test_no_prop_nl);
		return;
	}
	Ent (prop).set (&qfields::throwhit, qk::QVR_THROWHIT_HIT);
	Ent (prop).set (&qfields::owner, G->world);
	Ent (prop).set (&qfields::vr_fling_hit, 0.0f);
	Ent (prop).set (&qfields::fg_state, 0.0f);
	Ent (prop).set (&qfields::flags, E (prop)->flags - (float)((int)E (prop)->flags & (int)qk::FL_ONGROUND));
	glm::vec3 top = qc::VRGetHeadPos (self);
	// (its bottom just over your head)
	top.z = (qbi::max_ (top.z, self->absmax.z) + 4.0f) - E (prop)->mins.z;
	if (qbi::cvar_hget (G->cvarh_vr_test_throw_up_body) != 0.0f)
	{
		// (at your chest, in your box)
		top = (self->origin + glm::vec3 (0.0f, 0.0f, 16.0f)) -
		      (glm::vec3 (0.0f, 0.0f, 0.5f) * (E (prop)->mins.z + E (prop)->maxs.z));
	}
	// (let go of by you: VR_Carry_Loose)
	Ent (prop).set (&qfields::carry_letgo, self);
	Ent (prop).set (&qfields::carry_letgo_time, G->time);
	glm::vec3 v0 = top - (glm::vec3 (0.5f, 0.0f, 0.0f) * (E (prop)->mins.x + E (prop)->maxs.x));
	bi::setorigin (Ent (prop), v0 - (glm::vec3 (0.0f, 0.5f, 0.0f) * (E (prop)->mins.y + E (prop)->maxs.y)));
	Ent (prop).set (&qfields::vr_spin, glm::vec3 (0.0f, 0.0f, 0.0f));
	Ent (prop).set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	v0 = glm::vec3 (0.0f, 0.0f, 1.0f) * qbi::cvar_hget (G->cvarh_vr_test_throw_up_speed);
	qc::VR_Carry_Throw (self, Ent (prop), v0 * qc::VRMetersToUnits ());
	bi::dprint (bi::sprintf (qstr::throw_test_s_thrown_up_from,
	                         E (prop)->classname.bits (),
	                         E (prop)->origin,
	                         qbi::cvar_hget (G->cvarh_vr_test_throw_up_speed),
	                         self->health));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
