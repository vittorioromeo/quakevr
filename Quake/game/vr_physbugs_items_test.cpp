// vr_physbugs_items_test.cpp -- vr_physbugs_items_test <n>: the item and gib bugs of the physics review
// (docs/vr-port/BOX3D_REVIEW_2026-12-31.md), one number a bug; Misc/quakevr/physbugs_items_test.sh runs them all.
//   1. A pickup buzzes the hand that took it; so do a gib gripped on a blade, one bursting on it, and a cut-off head
//      staying on it; an item walked over buzzes both. Counted in what leaves the server for the player.
//   2. A gib stuck on a wall, stabbed off it, stays on the blade past the time it would have fallen from the wall; one
//      stabbed in its flight doesn't stick to a wall from the blade, and let off it falls.
//   3. A crate's board carried for longer than boards last lies about for its full time once let go of, then fades.
//   4. Flat-screen: a health box that an Arcane Dimensions map keeps hidden doesn't heal who walks over it, after a load
//      neither; its trigger shows it and then it does, and a box of shells the same.
//   5. A health box held in both hands stays with the hand held still when the other is yanked away, whichever hand and
//      whichever way round the box lies; pushed into a wall by both it stays in both.
//   6. A weapon's settings changed in the running game are its blade's at once: an axe thrown at a wall sticks, with its
//      blade set not to stick it bounces off, set back it sticks again; a shotgun's point moves with its bayonet's offset.
// Ends on "physbugs_items: N passed, M failed". The mock headset's hands.
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/honey.h"
#include "decls/items.h"
#include "decls/vr_carry.h"
#include "decls/vr_embed.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "gview/vr_physbugs_items_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "game_test.h"
#include "server.h"
#include "vr/vr_axestick.hpp"
#include "vr/vr_protocol.hpp"
#include "vr/vr_weapon_ids.h"
#include "vr/vr_weapons.hpp"

#ifdef QVR_TESTS

namespace
{
using game::check;
using game::checkf;
using game::Ent;
using game::SelfScope;
using game::Str;
namespace bi = game::bi;

// the test's state (not saved: a test's run)
struct PhysbugsState
{
	void (*run) (Ent) = nullptr; // the number's steps; nullptr: not running
	int step = 0;
	float at = 0.0f; // when the step began
	float n = 0.0f;
	float most = 0.0f, stuckTill = 0.0f;
	Ent gib {}, box {}, shells {}, victim {};
	glm::vec3 spot {}, way {}, home {};
};
PhysbugsState pb;

constexpr float giveUp = 8.0f; // s in one step

void next ()
{
	QG_VIEW& g = game::glob<QG_VIEW> ();
	++pb.step;
	pb.at = g.time;
}

float since ()
{
	return game::glob<QG_VIEW> ().time - pb.at;
}

void finish ()
{
	pb.run = nullptr;
	bi::localcmd (QS ("-grabmain\n-graboff\n"));
	qc::VR_Test_Verdict ();
}

// what waits in the player's own message, sent at the frame's end
int sentBytes (Ent p)
{
	return svs.clients[NUM_FOR_EDICT (p.ed ()) - 1].message.cursize;
}

// The buzzes of `hand` the server has written for the player since `from` (sentBytes).
int buzzes (Ent p, int from, float hand)
{
	const sizebuf_t& msg = svs.clients[NUM_FOR_EDICT (p.ed ()) - 1].message;
	constexpr int size = 3 + 4 * 4; // (QVR_SVC_HAPTIC: the hand and four floats)
	int n = 0;
	for (int i = from; i + size <= msg.cursize; ++i)
	{
		if (msg.data[i] == qvr::protocol::svc_quakevr && msg.data[i + 1] == qvr::protocol::QVR_SVC_HAPTIC &&
		    msg.data[i + 2] == (int)hand)
		{
			++n;
			i += size - 1;
		}
	}
	return n;
}

// a hand's touch on an item, as the engine calls it: the item is self
void touch (Ent p, Ent item, float hand)
{
	QG_VIEW& g = game::glob<QG_VIEW> ();
	const SelfScope scope (item);
	const Ent other = g.other;
	p.set (&qfields::touchinghand, hand);
	item.set (&qfields::handtouch_hand, hand);
	item.set (&qfields::handtouch_ent, p);
	g.other = p;
	qc::itemTouch ();
	g.other = other;
}

// the gib's own think, as the engine calls it: the gib is self
void thinkGib ()
{
	const SelfScope scope (pb.gib);
	qc::VR_Skewer_Think ();
}

bool grabbing (Ent p, float hand)
{
	const float bit = hand == qk::cVR_MainHand ? qk::QVR_VRBITS0_MAINHAND_GRABBING : qk::QVR_VRBITS0_OFFHAND_GRABBING;
	return ((int)p->vrbits0 & (int)bit) != 0;
}

// a blade in the main hand; its line comes with the next frame's melee (bladeReady)
void giveBlade (Ent p, float weapon)
{
	qc::VR_EH_Give (p, weapon, 0.0f);
	qc::VR_Blow (p, qk::cVR_MainHand).set (&qfields::mh_far, glm::vec3 (0.0f));
}

bool bladeReady (Ent p)
{
	return qc::VR_Blow (p, qk::cVR_MainHand)->mh_far != glm::vec3 (0.0f);
}

// a gib stabbed onto the main hand's sword, near its tip
void stab (Ent p)
{
	qc::VR_ETS_PutOn (pb.gib, 0.0f);
	qc::VR_ETS_Blow (p, pb.gib, qk::VR_MKIND_STAB, 6.0f);
}

void startBuzz (Ent p)
{
	const glm::vec3 far_ = p->origin + glm::vec3 (0.0f, 0.0f, 80.0f);
	pb.box = qc::VR_ITT_Spawn (Str::engine ("item_health"), far_, 0.0f);
	pb.shells = qc::VR_ITT_Spawn (Str::engine ("item_shells"), far_, 0.0f);
	pb.victim = qc::VR_ITT_Spawn (Str::engine ("item_health"), far_, 0.0f);
	bi::cvar_set (QS ("vr_embed"), QS ("1"));
	bi::localcmd (QS ("+grabmain\n"));
}

void stepBuzz (Ent p)
{
	QG_VIEW& g = game::glob<QG_VIEW> ();
	switch (pb.step)
	{
		case 0: // (the boxes placed, theirs the hand's touch)
		{
			if (since () < 1.0f || !grabbing (p, qk::cVR_MainHand))
				return;
			p.set (&qfields::health, 50.0f);
			p.set (&qfields::ammo_shells, 0.0f);
			int from = sentBytes (p);
			touch (p, pb.box, qk::cVR_OffHand);
			check (p->health > 50.0f, "a health box touched with the off hand is taken");
			checkf (buzzes (p, from, qk::cVR_OffHand) == 1,
			        QS ("... and that hand buzzes (%g buzzes sent to the player)"),
			        (float)buzzes (p, from, qk::cVR_OffHand));
			from = sentBytes (p);
			touch (p, pb.shells, qk::cVR_MainHand);
			check (p->ammo_shells > 0.0f, "a box of shells touched with the main hand is taken");
			checkf (buzzes (p, from, qk::cVR_MainHand) == 1,
			        QS ("... and that hand buzzes (%g buzzes sent to the player)"),
			        (float)buzzes (p, from, qk::cVR_MainHand));
			from = sentBytes (p);
			touch (p, pb.victim, qk::cVR_FakeHand);
			checkf (buzzes (p, from, qk::cVR_MainHand) == 1 && buzzes (p, from, qk::cVR_OffHand) == 1,
			        QS ("a health box walked over buzzes both hands (main %g, off %g)"),
			        (float)buzzes (p, from, qk::cVR_MainHand),
			        (float)buzzes (p, from, qk::cVR_OffHand));
			giveBlade (p, WID_SWORD);
			next ();
			return;
		}
		case 1:
			if (!bladeReady (p))
				return;
			pb.gib = qc::VR_ETS_Gib (p, qc::VR_ETS_OnLine (p, 0.0f));
			next ();
			return;
		case 2:
			if (pb.gib->takedamage == 0.0f)
				return;
			stab (p);
			check (pb.gib->vr_skewer_p == p, "a gib stabbed is on the blade");
			next ();
			return;
		case 3: // (the off hand to it, empty)
			if (since () < 0.2f)
				return;
			qc::VRSetHandEmpty (p, qk::cVR_OffHand);
			pb.spot = qc::VR_ETS_OffHandOn (pb.gib, qc::VR_Skewer_Back (pb.gib, qc::VR_Skewer_Line (pb.gib)), 0.0f);
			next ();
			return;
		case 4:
			if (qbi::vlen (p->offhandpos - pb.spot) > 1.0f || qbi::vlen (p->offhandvel) > 0.5f)
				return;
			bi::localcmd (QS ("+graboff\n"));
			next ();
			return;
		case 5: // (its grip closed: this frame's think takes hold)
		{
			if (!grabbing (p, qk::cVR_OffHand))
				return;
			const int from = sentBytes (p);
			thinkGib ();
			if (pb.gib->vr_skewer_grip == 0.0f)
				return;
			checkf (buzzes (p, from, qk::cVR_OffHand) == 1,
			        QS ("the off hand takes hold of the gib on the blade: that hand buzzes (%g)"),
			        (float)buzzes (p, from, qk::cVR_OffHand));
			bi::localcmd (QS ("-graboff\n"));
			next ();
			return;
		}
		case 6: // (by a wall on the right)
		{
			if (grabbing (p, qk::cVR_OffHand) || since () < 0.2f)
				return;
			bi::makevectors (glm::vec3 (0.0f, p->v_viewangle.y, 0.0f));
			pb.way = g.v_right;
			const glm::vec3 eye = p->origin + glm::vec3 (0.0f, 0.0f, 22.0f);
			bi::traceline (eye, eye + pb.way * 4000.0f, 1.0f, p);
			bi::setorigin (p, p->origin + pb.way * (4000.0f * g.trace_fraction - 50.0f));
			p.set (&qfields::velocity, glm::vec3 (0.0f));
			next ();
			return;
		}
		case 7:
			if (since () < 0.8f)
				return;
			pb.spot = p->handpos;
			pb.n = 0.0f;
			next ();
			return;
		case 8: // (swung into it, 2.5 units a frame)
		{
			pb.n += 1.0f;
			bi::localcmd (bi::sprintf (QS ("vr_mock_hand_to main %v\n"), pb.spot + pb.way * (pb.n * 2.5f)));
			const int from = sentBytes (p);
			thinkGib ();
			if (pb.gib->vr_gib != 0.0f)
				return;
			checkf (buzzes (p, from, qk::cVR_MainHand) == 1,
			        QS ("the gib on the blade bursts on the wall: the blade's hand buzzes (%g)"),
			        (float)buzzes (p, from, qk::cVR_MainHand));
			bi::localcmd (bi::sprintf (QS ("vr_mock_hand_to main %v\n"), pb.spot));
			giveBlade (p, WID_AXE);
			next ();
			return;
		}
		case 9: // (a head cut off: self is who it came from, as in its killing)
		{
			if (!bladeReady (p) || since () < 0.3f || !qc::VR_Melee_Line (p, 1.0f, qc::VR_Melee_Thing (p, 1.0f)))
				return;
			const glm::vec3 cut = g.vr_mline_far - qbi::normalize (g.vr_mline_far - g.vr_mline_grip) * 2.0f;
			pb.gib = qc::VR_ETS_Head (p, cut);
			pb.victim = bi::spawn ();
			const int from = sentBytes (p);
			float on;
			{
				const SelfScope scope (pb.victim);
				on = qc::VR_Skewer_CutOn (pb.gib, pb.victim, p, qk::QVR_DECAP_SWING, cut);
			}
			check (on != 0.0f && pb.gib->vr_skewer_p == p, "a head the axe cuts off stays on it");
			checkf (buzzes (p, from, qk::cVR_MainHand) == 1,
			        QS ("... and the axe's hand buzzes (%g)"),
			        (float)buzzes (p, from, qk::cVR_MainHand));
			finish ();
			return;
		}
	}
}


void startWallGib (Ent)
{
	QG_VIEW& g = game::glob<QG_VIEW> ();
	g.vr_gore_stick_thrown = 1.0f; // (every gib sticks)
	bi::cvar_set (QS ("vr_embed"), QS ("1"));
	bi::cvar_set (QS ("vr_gore"), QS ("2"));
	bi::tune_set (QS ("vr_gore_stick"), QS ("2"));
	bi::localcmd (QS ("+grabmain\n"));
}

// how far the gib is from its place on the blade; far off when it is on none
float offBlade (Ent p)
{
	return pb.gib->vr_skewer_p == p ? qc::VR_ETS_Off (p, pb.gib) : 1000.0f;
}

void stepWallGib (Ent p)
{
	QG_VIEW& g = game::glob<QG_VIEW> ();
	switch (pb.step)
	{
		case 0:
			if (!grabbing (p, qk::cVR_MainHand))
				return;
			giveBlade (p, WID_SWORD);
			next ();
			return;
		case 1: // (its tip a little from the wall ahead)
		{
			if (!bladeReady (p) || since () < 0.5f)
				return;
			bi::makevectors (glm::vec3 (0.0f, p->v_viewangle.y, 0.0f));
			pb.way = g.v_forward;
			const glm::vec3 tip = qc::VR_Blow (p, qk::cVR_MainHand)->mh_far;
			bi::traceline (tip, tip + pb.way * 4000.0f, 1.0f, p);
			bi::setorigin (p, p->origin + pb.way * (4000.0f * g.trace_fraction - 12.0f));
			p.set (&qfields::velocity, glm::vec3 (0.0f));
			next ();
			return;
		}
		case 2:
			if (since () < 0.5f)
				return;
			pb.gib = qc::VR_ETS_Gib (p, qc::VR_ETS_OnLine (p, 0.0f));
			next ();
			return;
		case 3:
		{
			if (pb.gib->takedamage == 0.0f)
				return;
			const glm::vec3 tip = qc::VR_Blow (p, qk::cVR_MainHand)->mh_far;
			const float stuck = qc::VR_Gore_Stick (pb.gib, tip, -pb.way, 400.0f);
			pb.stuckTill = pb.gib->vr_gib_stuck;
			check (stuck != 0.0f && pb.stuckTill > g.time, "a gib thrown at the wall sticks there");
			next ();
			return;
		}
		case 4:
			if (since () < 0.4f)
				return;
			stab (p);
			check (pb.gib->vr_skewer_p == p, "stabbed there, it is on the blade");
			next ();
			return;
		case 5:
			if (since () < 0.1f)
				return;
			pb.most = qbi::max_ (pb.most, offBlade (p));
			if (g.time < pb.stuckTill + 1.5f)
				return;
			checkf (pb.most < 2.0f,
			        QS ("it stays on the blade when its time on the wall is over (at most %.1f units off its place)"),
			        pb.most);
			qc::VR_Gib_Burst (pb.gib, pb.way);
			pb.gib = qc::VR_ETS_Gib (p, qc::VR_ETS_OnLine (p, 0.0f));
			pb.most = 0.0f;
			next ();
			return;
		case 6: // (flying at the wall, stabbed in the air)
			if (pb.gib->takedamage == 0.0f)
				return;
			pb.gib.set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
			pb.gib.set (&qfields::velocity, pb.way * 400.0f);
			qc::VR_Gore_WatchFling (pb.gib);
			stab (p);
			check (pb.gib->vr_skewer_p == p, "a gib flying at the wall is stabbed: on the blade");
			next ();
			return;
		case 7:
			if (since () < 0.1f)
				return;
			pb.most = qbi::max_ (pb.most, offBlade (p));
			if (since () < 5.0f)
				return;
			checkf (pb.most < 2.0f, QS ("it stays there, by the wall (at most %.1f units off its place)"), pb.most);
			pb.spot = pb.gib->origin;
			qc::VR_Skewer_Off (pb.gib);
			next ();
			return;
		case 8:
			if (since () < 1.0f)
				return;
			checkf (pb.gib->vr_skewer_p == g.world && pb.gib->origin.z < pb.spot.z - 10.0f,
			        QS ("let off the blade, it falls (%.1f units)"),
			        pb.spot.z - pb.gib->origin.z);
			finish ();
			return;
	}
}

constexpr float boardLife = 3.0f;

void startBoard (Ent p)
{
	bi::tune_set (QS ("vr_crate_piece_time"), bi::sprintf (QS ("%g"), boardLife));
	pb.box = bi::spawn ();
	bi::setmodel (pb.box, QS ("progs/vr_plank1.mdl"));
	bi::setorigin (pb.box, p->offhandpos);
	qc::VR_CratePiece_Setup (pb.box);
	bi::localcmd (QS ("+graboff\n"));
}

bool boardThere ()
{
	return !pb.box.ed ()->free && pb.box->classname == Str::engine ("vr_crate_piece");
}

void stepBoard (Ent p)
{
	QG_VIEW& g = game::glob<QG_VIEW> ();
	switch (pb.step)
	{
		case 0:
			if (!grabbing (p, qk::cVR_OffHand))
				return;
			qc::VR_Carry_Start (p, qk::cVR_OffHand, pb.box);
			next ();
			return;
		case 1:
			if (since () < boardLife + 1.5f)
				return;
			check (boardThere () && pb.box->carry_player == p,
			       "a crate's board is still in the hand after longer than boards last");
			bi::localcmd (QS ("-graboff\n"));
			next ();
			return;
		case 2:
			if (boardThere () && pb.box->carry_player == p)
				return;
			next ();
			return;
		case 3:
			if (since () < boardLife * 0.5f)
				return;
			checkf (boardThere () && pb.box->carry_player == g.world && pb.box->alpha == 0.0f,
			        QS ("let go of, it lies there solid %.1f s later (there %g, alpha %.2f, 0: solid)"),
			        since (),
			        (float)boardThere (),
			        boardThere () ? (float)pb.box->alpha : 0.0f);
			next ();
			return;
		case 4:
			if (since () < boardLife + 2.5f)
				return;
			check (!boardThere (), "its time over, it is gone");
			finish ();
			return;
	}
}

// one of the map's items that waits hidden for its trigger, as AD's spawnflags say it
Ent spawnHidden (const char* classname, void (*spawn) (Ent), glm::vec3 at)
{
	const Ent e = bi::spawn ();
	bi::setorigin (e, at);
	e.set (&qfields::classname, Str::engine (classname));
	e.set (&qfields::targetname, Str::engine ("pbi_boxes"));
	e.set (&qfields::spawnflags, 64.0f);
	const SelfScope scope (e);
	spawn (e);
	return e;
}

void startHidden (Ent p)
{
	QG_VIEW& g = game::glob<QG_VIEW> ();
	Cvar_SetROM ("vr_ruleset", "2"); // (Arcane Dimensions', as on its maps)
	bi::makevectors (glm::vec3 (0.0f, p->v_viewangle.y, 0.0f));
	const glm::vec3 ahead = p->origin + g.v_forward * 80.0f;
	pb.home = p->origin;
	pb.box = spawnHidden ("item_health", qc::item_health, ahead - g.v_right * 32.0f);
	pb.shells = spawnHidden ("item_shells", qc::item_shells, ahead + g.v_right * 32.0f);
	p.set (&qfields::health, 50.0f);
	p.set (&qfields::ammo_shells, 0.0f);
}

// The player walks over the one box, then over the other, and back; true once that is done.
bool walkOverBoth (Ent p)
{
	if (since () < 0.3f)
		return false;
	const Ent to = pb.n == 0.0f ? pb.box : pb.shells;
	bi::setorigin (p, pb.n == 2.0f ? pb.home : glm::vec3 (to->origin.x, to->origin.y, pb.home.z));
	pb.at = game::glob<QG_VIEW> ().time;
	pb.n = pb.n == 2.0f ? 0.0f : pb.n + 1.0f;
	return pb.n == 0.0f;
}

bool unseen ()
{
	return pb.box->model == Str {} && pb.shells->model == Str {};
}

void stepHidden (Ent p)
{
	switch (pb.step)
	{
		case 0: // (past the force grab's set-up of the boxes, 0.75 s after they spawn)
			if (since () < 1.5f)
				return;
			check (unseen (), "a health box and a box of shells wait for their trigger, unseen");
			next ();
			return;
		case 1:
		case 5:
			if (!walkOverBoth (p))
				return;
			checkf (p->health == 50.0f && p->ammo_shells == 0.0f,
			        pb.step == 1 ? QS ("walked over, they give nothing (health %g, was 50; shells %g)")
			                     : QS ("walked over after the load, they give nothing (health %g, was 50; shells %g)"),
			        p->health,
			        p->ammo_shells);
			p.set (&qfields::health, 50.0f);
			next ();
			return;
		case 2:
			bi::localcmd (QS ("save pbi_hidden\n"));
			next ();
			return;
		case 3:
			if (since () < 0.5f)
				return;
			bi::localcmd (QS ("load pbi_hidden\n"));
			next ();
			return;
		case 4: // (the time goes back to the save's)
			if (since () < 1.0f)
				return;
			check (unseen (), "after a load they still wait unseen");
			next ();
			return;
		case 6: // (their trigger)
		{
			const Ent trigger = bi::spawn ();
			trigger.set (&qfields::target, Str::engine ("pbi_boxes"));
			const SelfScope scope (trigger);
			qc::SUB_UseTargets ();
			next ();
			return;
		}
		case 7:
			if (since () < 1.0f)
				return;
			check (pb.box->model != Str {} && pb.shells->model != Str {}, "their trigger shows them");
			check (((int)pb.box->flags & (int)qk::FL_FORCEGRABBABLE) && ((int)pb.shells->flags & (int)qk::FL_FORCEGRABBABLE),
			       "... as objects that the hands can take");
			next ();
			return;
		case 8:
			if (!walkOverBoth (p))
				return;
			checkf (p->health > 50.0f && p->ammo_shells > 0.0f,
			        QS ("walked over now, they are taken (health %g, was 50; shells %g)"),
			        p->health,
			        p->ammo_shells);
			finish ();
			return;
	}
}

// case 5's round (pb.n): 0, 1: the main hand yanked, the off hand; 2, 3: the same, the box turned round; 4: both hands
// push it into the wall ahead
constexpr float yankRounds = 5.0f;
constexpr float pushRound = 4.0f;

float yanked ()
{
	return ((int)pb.n & 1) ? qk::cVR_OffHand : qk::cVR_MainHand;
}

// a hand on its side of the box, `away` units further out, `ahead` units further on
void handBeside (float hand, float away, float ahead = 0.0f)
{
	const bool off = hand == qk::cVR_OffHand;
	bi::localcmd (bi::sprintf (QS ("vr_mock_hand_to %s %v\n"),
	                           off ? QS ("off") : QS ("main"),
	                           pb.spot + pb.way * ((off ? -1.0f : 1.0f) * (4.0f + away)) + pb.home * ahead));
}

void startYank (Ent p)
{
	QG_VIEW& g = game::glob<QG_VIEW> ();
	if (pb.n == 0.0f)
	{
		qc::VRSetHandEmpty (p, qk::cVR_MainHand);
		qc::VRSetHandEmpty (p, qk::cVR_OffHand);
		bi::makevectors (glm::vec3 (0.0f, p->v_viewangle.y, 0.0f));
		pb.way = g.v_right;
		pb.home = g.v_forward;
		pb.spot = p->origin + g.v_forward * 20.0f + glm::vec3 (0.0f, 0.0f, 12.0f);
	}
	if (pb.n == pushRound) // (the wall 12 units past the box)
	{
		bi::traceline (pb.spot, pb.spot + pb.home * 4000.0f, 1.0f, p);
		const glm::vec3 on = pb.home * (4000.0f * g.trace_fraction - 12.0f);
		bi::setorigin (p, p->origin + on);
		pb.spot = pb.spot + on;
	}
	pb.box = bi::spawn ();
	bi::setorigin (pb.box, p->origin + pb.home * (pb.n == pushRound ? 10.0f : 40.0f));
	pb.box.set (&qfields::classname, Str::engine ("item_health"));
	const SelfScope scope (pb.box);
	qc::item_health (pb.box);
}

void stepYank (Ent p)
{
	const float other = yanked () == qk::cVR_MainHand ? qk::cVR_OffHand : qk::cVR_MainHand;
	const auto name = [] (float hand) { return hand == qk::cVR_MainHand ? QS ("main") : QS ("off"); };
	switch (pb.step)
	{
		case 0: // (set up for the hands 0.75 s after it spawns)
			if (since () < 1.0f)
				return;
			handBeside (qk::cVR_MainHand, 0.0f);
			handBeside (qk::cVR_OffHand, 8.0f);
			next ();
			return;
		case 1:
			if (since () < 0.3f)
				return;
			bi::localcmd (QS ("+grabmain\n"));
			next ();
			return;
		case 2:
			if (!grabbing (p, qk::cVR_MainHand))
				return;
			pb.box.set (&qfields::angles, glm::vec3 (0.0f, bi::vectoyaw (pb.way) + (pb.n >= 2.0f ? 180.0f : 0.0f), 0.0f));
			bi::setorigin (pb.box, pb.spot);
			qc::VR_Carry_Start (p, qk::cVR_MainHand, pb.box);
			next ();
			return;
		case 3:
			if (since () < 0.3f)
				return;
			handBeside (qk::cVR_OffHand, 0.0f);
			next ();
			return;
		case 4:
			if (since () < 0.3f)
				return;
			bi::localcmd (QS ("+graboff\n"));
			next ();
			return;
		case 5:
			if (since () < 0.5f)
				return;
			check (qc::VR_Carry_Held (p, qk::cVR_MainHand) == pb.box && qc::VR_Carry_Held (p, qk::cVR_OffHand) == pb.box,
			       "a health box is held in both hands");
			next ();
			return;
		case 6:
			if (pb.n == pushRound)
			{
				handBeside (qk::cVR_MainHand, 0.0f, qbi::min_ (since () / 0.3f, 1.0f) * 20.0f);
				handBeside (qk::cVR_OffHand, 0.0f, qbi::min_ (since () / 0.3f, 1.0f) * 20.0f);
				if (since () < 0.8f)
					return;
				checkf (qc::VR_Carry_Held (p, qk::cVR_MainHand) == pb.box && qc::VR_Carry_Held (p, qk::cVR_OffHand) == pb.box,
				        QS ("pushed into a wall by both hands, it stays in both (main hand has it: %g, off hand: %g; it is %.1f "
				            "units on)"),
				        float (qc::VR_Carry_Held (p, qk::cVR_MainHand) == pb.box),
				        float (qc::VR_Carry_Held (p, qk::cVR_OffHand) == pb.box),
				        qdot (pb.box->origin - pb.spot, pb.home));
				bi::localcmd (QS ("-grabmain\n-graboff\n"));
				next ();
				return;
			}
			handBeside (yanked (), qbi::min_ (since () / 0.2f, 1.0f) * 24.0f);
			if (since () < 0.6f)
				return;
			checkf (qc::VR_Carry_Held (p, other) == pb.box && qc::VR_Carry_Held (p, yanked ()) != pb.box,
			        QS ("the %s hand yanked off it%s: it stays in the other (main hand has it: %g, off hand: %g)"),
			        name (yanked ()),
			        pb.n >= 2.0f ? QS (", the box turned round") : QS (""),
			        float (qc::VR_Carry_Held (p, qk::cVR_MainHand) == pb.box),
			        float (qc::VR_Carry_Held (p, qk::cVR_OffHand) == pb.box));
			bi::localcmd (QS ("-grabmain\n-graboff\n"));
			next ();
			return;
		case 7:
			if (since () < 0.5f)
				return;
			bi::remove (pb.box);
			if (++pb.n == yankRounds)
			{
				finish ();
				return;
			}
			startYank (p);
			next ();
			pb.step = 0;
			return;
	}
}

// how the axe's blade sticks (0: not at all), as its page in the Weapon Studio sets it; what it was
float setAxeEmbed (Ent axe, float how)
{
	const int slot = qvr::weapons::slotForModel (sv.models[(int)axe->modelindex]);
	const float was = qvr::weapons::value (slot, qvr::weapons::Key::Embed);
	bi::cvar_set (Str::engine (qvr::weapons::cvar (slot, qvr::weapons::Key::Embed)->name), bi::sprintf (QS ("%g"), how));
	return was;
}

// a weapon thrown blade first at the wall 80 units ahead
void throwAtWall (Ent p, float weapon)
{
	bi::cvar_set (QS ("vr_test_axe_weapon"), bi::sprintf (QS ("%g"), weapon));
	bi::cvar_set (QS ("vr_test_axe_dist"), QS ("80"));
	qc::VR_AxeStick_TestThrow ();
	pb.box = {};
	for (Ent e = bi::nextent (p); e; e = bi::nextent (e))
		if (QCPP_SEQ (e->classname, QS ("thrown_weapon")) && qbi::vlen (e->velocity) > 100.0f)
			pb.box = e; // (the one in flight)
}

float pointReach ()
{
	glm::vec3 hand (0.0f), tip (0.0f);
	return qvr::axestick::pointLine (pb.box.ed (), hand, tip) ? qbi::vlen (tip - hand) : 0.0f;
}

void stepTuned (Ent p)
{
	constexpr float mostFlight = 1.0f; // s
	switch (pb.step)
	{
		case 0:
			throwAtWall (p, 0.0f);
			next ();
			return;
		case 1:
		case 2:
		case 3:
		{
			if (since () < mostFlight)
				return;
			const bool stuck = qc::VR_AxeStick_IsStuck (pb.box) != 0.0f;
			if (pb.step == 1)
				check (stuck, "an axe thrown at a wall sticks");
			else if (pb.step == 2)
				check (!stuck, "its blade set not to stick, the next one thrown bounces off");
			else
				check (stuck, "set back, the next one sticks again");
			if (pb.step < 3)
				pb.n = setAxeEmbed (pb.box, pb.n); // (none, then as it was)
			bi::remove (pb.box);
			if (pb.step == 3)
			{
				throwAtWall (p, WID_SHOTGUN);
				pb.box->weaponinst.set (&qfields::wi_attach, qk::VR_ATT_BAYONET);
			}
			else
				throwAtWall (p, 0.0f);
			next ();
			return;
		}
		case 4:
		{
			if (since () < mostFlight)
				return;
			const float was = pointReach ();
			bi::cvar_set (QS ("vr_attach_bayonet_x"), QS ("6"));
			const float is = pointReach ();
			bi::cvar_set (QS ("vr_attach_bayonet_x"), QS ("0"));
			checkf (was > 1.0f && is > was + 1.0f,
			        QS ("a shotgun's point moves with its bayonet's offset (%.1f units from the hand, then %.1f)"),
			        was,
			        is);
			finish ();
			return;
		}
	}
}
} // namespace

namespace qc
{
void VR_PhysbugsItemsTest_Frame ()
{
	QG_VIEW& g = game::glob<QG_VIEW> ();
	const float ask = qvr::vr_physbugs_items_test.value;
	const Ent p = qc::VR_Player ();
	if ((ask == 0.0f && !pb.run) || p == g.world)
		return;
	const SelfScope scope (p); // (the hands' getters read self)
	if (ask != 0.0f)
	{
		bi::cvar_set (QS ("vr_physbugs_items_test"), QS ("0"));
		qc::VR_Test_BeginFlags (Str::engine ("physbugs_items"), qk::VR_TEST_LOUD);
		pb = {};
		pb.at = g.time;
		switch (qcpp_case (ask))
		{
			case 1:
				startBuzz (p);
				pb.run = stepBuzz;
				return;
			case 2:
				startWallGib (p);
				pb.run = stepWallGib;
				return;
			case 3:
				startBoard (p);
				pb.run = stepBoard;
				return;
			case 4:
				startHidden (p);
				pb.run = stepHidden;
				return;
			case 5:
				startYank (p);
				pb.run = stepYank;
				return;
			case 6:
				pb.run = stepTuned;
				return;
		}
		check (false, "no such number");
		finish ();
		return;
	}
	if (since () > giveUp)
	{
		checkf (0.0f, QS ("timed out in step %g"), (float)pb.step);
		finish ();
		return;
	}
	pb.run (p);
}
} // namespace qc

#endif // QVR_TESTS
