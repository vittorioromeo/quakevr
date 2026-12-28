// bot_nav.cpp -- the game code of QuakeC's frikbot/bot_nav.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/frikbot.h"
#include "gview/frikbot/bot_nav.h"
#include "game_fields.h"
#include "game_ent.h"
#include "../vr_radiuslist.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int BotNav_StackGoal = 9611;
constexpr int BotNav_Why = 9612;
constexpr int BotNav_NoteSeen = 9613;
constexpr int BotNav_Note = 9614;
constexpr int BotNav_FoeOk = 9615;
constexpr int BotNav_Needs = 9616;
constexpr int BotNav_Stop = 9617;
constexpr int BotNav_Take = 9618;
constexpr int BotNav_Look = 9619;
constexpr int BotNav_Step = 9620;
constexpr int BotShaft = 9621;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm botnav_s_navmesh_to_s_s {64127}; // "botnav: %s navmesh to %s (%s: path %.0f, route %.0f)\n"
constexpr game::StrImm botnav_s_navmesh_to_s_s_2 {64133}; // "botnav: %s navmesh to %s (%s)\n"
constexpr game::StrImm botnav_s_waypoints_s_nl {64126}; // "botnav: %s waypoints (%s)\n"
constexpr game::StrImm item_armor {64125}; // "item_armor"
constexpr game::StrImm item_artifact {64124}; // "item_artifact_"
constexpr game::StrImm item_health {54263}; // "item_health"
constexpr game::StrImm its_goal_reached_or_dropped {64132}; // "its goal reached or dropped"
constexpr game::StrImm no_navmesh_path {64134}; // "no navmesh path"
constexpr game::StrImm no_route {64122}; // "no route"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm seen {64121}; // "seen"
constexpr game::StrImm shorter {64123}; // "shorter"
constexpr game::StrImm temp_waypoint {64009}; // "temp_waypoint"
constexpr game::StrImm the_player_in_sight {64128}; // "the player in sight"
constexpr game::StrImm the_player_lost_or_far {64131}; // "the player lost or far"
constexpr game::StrImm water_or_a_waypoint_s_way {64130}; // "water or a waypoint's way"
constexpr game::StrImm waypoint {64006}; // "waypoint"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// frikbot/bot_nav.qc:12
Ent BotNav_StackGoal (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotNav_StackGoal);
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	int t0 = self->target1.ofs ();
	if (t0)
	{
		t1 = QI (QCPP_SNE (E (self->target1)->classname, qstr::waypoint));
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		t1 = QI (QCPP_SNE (E (self->target1)->classname, qstr::temp_waypoint));
	}
	if (QF (t0) && QF (t1))
	{
		return self->target1;
	}
	t0 = self->target2.ofs ();
	if (t0)
	{
		t1 = QI (QCPP_SNE (E (self->target2)->classname, qstr::waypoint));
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		t1 = QI (QCPP_SNE (E (self->target2)->classname, qstr::temp_waypoint));
	}
	if (QF (t0) && QF (t1))
	{
		return self->target2;
	}
	t0 = self->target3.ofs ();
	if (t0)
	{
		t1 = QI (QCPP_SNE (E (self->target3)->classname, qstr::waypoint));
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		t1 = QI (QCPP_SNE (E (self->target3)->classname, qstr::temp_waypoint));
	}
	if (QF (t0) && QF (t1))
	{
		return self->target3;
	}
	t0 = self->target4.ofs ();
	if (t0)
	{
		t1 = QI (QCPP_SNE (E (self->target4)->classname, qstr::waypoint));
	}
	if (QF (t0) && QF (t1) && QCPP_SNE (E (self->target4)->classname, qstr::temp_waypoint))
	{
		return self->target4;
	}
	return G->world;
}

// frikbot/bot_nav.qc:21
game::Str BotNav_Why (float why)
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotNav_Why);
	if (why == 1.0f)
	{
		return qstr::seen;
	}
	if (why == 2.0f)
	{
		return qstr::no_route;
	}
	return qstr::shorter;
}

// frikbot/bot_nav.qc:29
void BotNav_NoteSeen (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotNav_NoteSeen);
	int p = G->world.ofs ();
	int t0 = QI (QCPP_SEQ (E (self->enemy)->classname, qstr::player));
	if (t0)
	{
		p = self->enemy.ofs ();
	}
	else
	{
		int g_ = qc::BotNav_StackGoal (self).ofs ();
		t0 = QI (QCPP_SEQ (E (g_)->classname, qstr::player) && qc::fisible (self, Ent (g_)));
		if (t0)
		{
			p = g_;
		}
	}
	if (p)
	{
		t0 = QI (E (p)->health > 0.0f);
	}
	if (QF (p) && QF (t0))
	{
		self.set (&qfields::vr_botnav_foe, Ent (p));
		self.set (&qfields::vr_botnav_seen, G->time);
	}
}

// frikbot/bot_nav.qc:52
void BotNav_Note (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotNav_Note);
	if (qbi::cvar_hget (G->cvarh_vr_bot_navmesh) != 0.0f)
	{
		qc::BotNav_NoteSeen (self);
	}
}

// frikbot/bot_nav.qc:61
float BotNav_FoeOk (Ent self, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotNav_FoeOk);
	if ((QCPP_ENOT (p) || (p == self) || QCPP_SNE (E (p)->classname, qstr::player) || (E (p)->health <= 0.0f)) ||
	    !E (p)->modelindex)
	{
		return 0.0f;
	}
	if ((G->time - self->vr_botnav_seen) > qbi::cvar_hget (G->cvarh_vr_bot_navmesh_memory))
	{
		return 0.0f;
	}
	return float (qbi::vlen (E (p)->origin - self->origin) <= qbi::cvar_hget (G->cvarh_vr_bot_navmesh_range));
}

// frikbot/bot_nav.qc:75
float BotNav_Needs (Ent self, Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotNav_Needs);
	if (!QI ((float)((int)E (g_)->flags & (int)qk::FL_ITEM)))
	{
		return 0.0f;
	}
	if (QCPP_SEQ (bi::substring (E (g_)->classname, 0.0f, 14.0f).id (), qstr::item_artifact))
	{
		return 1.0f;
	}
	return (self->health < 60.0f) && (QCPP_SEQ (bi::substring (E (g_)->classname, 0.0f, 11.0f).id (), qstr::item_health) ||
	                                  QCPP_SEQ (bi::substring (E (g_)->classname, 0.0f, 10.0f).id (), qstr::item_armor));
}

// frikbot/bot_nav.qc:89
void BotNav_Stop (Ent self, game::Str why)
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotNav_Stop);
	if (!self->vr_botnav)
	{
		return;
	}
	bi::dprint (bi::sprintf (qstr::botnav_s_waypoints_s_nl, self->netname.bits (), why));
	bi::navbot (self, G->world, 2.0f);
	self.set (&qfields::vr_botnav, G->world);
	self.set (&qfields::vr_botnav_why, 0.0f);
	qc::ClearMyRoute (self);
	self.set (&qfields::last_way, qc::FindWayPoint (self, self->current_way));
}

// frikbot/bot_nav.qc:105
float BotNav_Take (Ent self, Ent g_, float why, float route)
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotNav_Take);
	float t0 = !qbi::cvar_hget (G->cvarh_vr_bot_navmesh);
	float t3 = QCPP_ENOT (g_);
	t0 = t0 || t3;
	if (!QI (t0))
	{
		t3 = self->waterlevel >= 2.0f;
	}
	if (t0 || t3)
	{
		return 0.0f;
	}
	glm::vec3 pr = bi::navbot (self, g_, 3.0f);
	if (pr.x != 1.0f)
	{
		return 0.0f;
	}
	t0 = why == 3.0f;
	if (QI (t0))
	{
		t3 = pr.y * qbi::cvar_hget (G->cvarh_vr_bot_navmesh_detour);
		t3 = route <= (t3 + 128.0f);
	}
	if (t0 && t3)
	{
		return 0.0f;
	}
	if (!QI (qc::target_onstack (self, g_)))
	{
		qc::target_add (self, g_);
	}
	if (self->vr_botnav != g_)
	{
		int t90 = qc::BotNav_Why (why).id ();
		bi::dprint (
		    bi::sprintf (qstr::botnav_s_navmesh_to_s_s, self->netname.bits (), E (g_)->classname.bits (), QF (t90), pr.y, route));
	}
	bi::navbot (self, G->world, 2.0f);
	self.set (&qfields::vr_botnav, g_);
	self.set (&qfields::vr_botnav_why, why);
	self.set (&qfields::vr_botnav_left, 100000.0f);
	return 1.0f;
}

// frikbot/bot_nav.qc:138
float BotNav_Look ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotNav_Look);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0 = !qbi::cvar_hget (G->cvarh_vr_bot_navmesh);
	if (!QI (t0))
	{
		t1 = E (G->self)->waterlevel >= 2.0f;
	}
	if (t0 || t1)
	{
		return 0.0f;
	}
	int best = G->world.ofs ();
	float bestp = 1.0f;
	RadiusList inRange (E (G->self)->origin, qbi::cvar_hget (G->cvarh_vr_bot_navmesh_range));
	int e = inRange.next ();
	while (frame.turn () && e)
	{
		t0 = QCPP_SEQ (E (e)->classname, qstr::player);
		if (QI (t0))
		{
			t1 = !qc::fisible (game::self (), Ent (e));
		}
		if (t0 && t1)
		{
		}
		else
		{
			float p = qc::priority_for_thing (Ent (e));
			if (p > bestp)
			{
				bestp = p;
				best = e;
			}
		}
		e = inRange.next ();
	}
	if (!best)
	{
		return 0.0f;
	}
	if (qc::BotNav_Take (game::self (), Ent (best), 2.0f, 0.0f) != 0.0f)
	{
		return 1.0f;
	}
	if (QI (QCPP_SNE (E (best)->classname, qstr::player)))
	{
		Ent (best).set (&qfields::search_time, G->time + 5.0f);
	}
	return 0.0f;
}

// frikbot/bot_nav.qc:176
float BotNav_Step (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotNav_Step);
	if (!QI (qbi::cvar_hget (G->cvarh_vr_bot_navmesh)))
	{
		if (self->vr_botnav)
		{
			bi::navbot (self, G->world, 2.0f);
			self.set (&qfields::vr_botnav, G->world);
		}
		return 0.0f;
	}
	int g_ = qc::BotNav_StackGoal (self).ofs ();
	int goal = G->world.ofs ();
	float why = 0.0f;
	if (qc::BotNav_FoeOk (self, self->vr_botnav_foe) && !qc::BotNav_Needs (self, Ent (g_)))
	{
		if (self->vr_botnav_seen != G->time)
		{
			goal = self->vr_botnav_foe.ofs ();
			why = 1.0f;
		}
		else if (self->vr_botnav_why == 1.0f)
		{
			qc::BotNav_Stop (self, qstr::the_player_in_sight);
			return 0.0f;
		}
	}
	float t0 = (QCPP_ENOT (goal) && self->vr_botnav.bits () && (self->vr_botnav.ofs () == g_)) &&
	           self->vr_botnav_why != 1.0f;
	if (QI (t0))
	{
		goal = g_;
		why = self->vr_botnav_why;
	}
	// if(goal && (self.waterlevel >= 2 || (self.b_aiflags & (AI_RIDE_TRAIN | AI_SUPER_JUMP | AI_SURFACE))))
	if (goal)
	{
		t0 = self->waterlevel >= 2.0f || (float)((int)self->b_aiflags & (int)6208.0f);
	}
	if (QF (goal) && t0)
	{
		qc::BotNav_Stop (self, qstr::water_or_a_waypoint_s_way);
		return 0.0f;
	}
	if (!goal)
	{
		qc::BotNav_Stop (self,
		                 game::Str (self->vr_botnav_why == 1.0f ? qstr::the_player_lost_or_far.id ()
		                                                        : qstr::its_goal_reached_or_dropped.id ()));
		return 0.0f;
	}
	if (goal != self->vr_botnav.ofs ())
	{
		int ternary_77503 = QCPP_SEQ (E (goal)->classname, qstr::player) ? E (goal)->netname.id ()
		                                                                 : E (goal)->classname.id ();
		int t90 = qc::BotNav_Why (why).id ();
		bi::dprint (bi::sprintf (qstr::botnav_s_navmesh_to_s_s_2, self->netname.bits (), ternary_77503, QF (t90)));
		bi::navbot (self, G->world, 2.0f);
		self.set (&qfields::vr_botnav, Ent (goal));
		self.set (&qfields::vr_botnav_why, why);
		self.set (&qfields::vr_botnav_left, 100000.0f);
	}
	glm::vec3 c = bi::navbot (self, Ent (goal), 0.0f);
	glm::vec3 st = bi::navbot (self, Ent (goal), 1.0f);
	if (st.x == 2.0f)
	{
		// (the navmesh for its size building: FrikBot's walk meanwhile)
		return 0.0f;
	}
	if (st.x != 1.0f)
	{
		qc::BotNav_Stop (self, qstr::no_navmesh_path);
		if (why == 1.0f)
		{
			self.set (&qfields::vr_botnav_foe, G->world);
			return 0.0f;
		}
		qc::bot_lost (self, Ent (goal), 0.0f);
		return 0.0f;
	}
	// (no waypoint's flags: AI_WAIT would hold it still)
	self.set (&qfields::b_aiflags, (float)((int)self->b_aiflags & (int)qk::AI_DANGER));
	if ((float)((int)st.y & (int)4.0f) != 0.0f)
	{
		self.set (&qfields::keys, (float)((int)self->keys & (int)960.0f));
	}
	else
	{
		glm::vec3 way = c - self->origin;
		way.z = 0.0f;
		t0 = (float)((int)self->keys & (int)960.0f);
		self.set (&qfields::keys, t0 + qc::frik_KeysForDir (self, way));
	}
	t0 = (float)((int)st.y & (int)2.0f);
	float t5 = t0 != 0.0f;
	if (QI (t5))
	{
		t5 = (float)((int)self->flags & (int)qk::FL_ONGROUND);
	}
	if (t0 && t5)
	{
		qc::bot_jump (self);
	}
	if (st.z < (self->vr_botnav_left - 8.0f))
	{
		self.set (&qfields::vr_botnav_left, st.z);
		// (a long walk that gets on is not given up at 5 s)
		self.set (&qfields::search_time, G->time + 5.0f);
	}
	if (why != 1.0f)
	{
		// (an item reached or taken; FrikBot's other rules)
		qc::bot_check_lost (self, Ent (goal));
	}
	return 1.0f;
}

// frikbot/bot_nav.qc:280
void BotShaft (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotShaft);
	if (!qbi::cvar_hget (G->cvarh_vr_shaft) || (self->waterlevel >= 3.0f))
	{
		// (swimming; wading counts, off the ground in it too: e1m1's lift comes down into water)
		return;
	}
	int g_ = self->target1.ofs ();
	if (QCPP_SEQ (E (g_)->classname, qstr::waypoint) || QCPP_SEQ (E (g_)->classname, qstr::temp_waypoint))
	{
		// (a point on its route, never a reason to stand under a lift)
		g_ = G->world.ofs ();
	}
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * self->v_angle.y);
	glm::vec3 wish = glm::vec3 (0.0f, 0.0f, 0.0f);
	if ((float)((int)self->keys & (int)qk::KEY_MOVEFORWARD) != 0.0f)
	{
		wish = wish + G->v_forward;
	}
	if ((float)((int)self->keys & (int)qk::KEY_MOVEBACK) != 0.0f)
	{
		wish = wish - G->v_forward;
	}
	if ((float)((int)self->keys & (int)qk::KEY_MOVERIGHT) != 0.0f)
	{
		wish = wish + G->v_right;
	}
	if ((float)((int)self->keys & (int)qk::KEY_MOVELEFT) != 0.0f)
	{
		wish = wish - G->v_right;
	}
	float r = bi::navshaftbot (self, Ent (g_), wish, float (G->time < self->vr_shaft_flee));
	if (r == -2.0f)
	{
		// (all but the view keys: it waits at the edge)
		self.set (&qfields::keys, (float)((int)self->keys & (int)960.0f));
		return;
	}
	if (r >= 0.0f)
	{
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * r);
		float t0 = (float)((int)self->keys & (int)960.0f);
		self.set (&qfields::keys, t0 + qc::frik_KeysForDir (self, G->v_forward));
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
