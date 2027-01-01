// vr_foeai_melee.cpp -- foe tactics (docs/vr-port/FOE_TACTICS.md): with a blade. An armed humanoid comes at you from side
// to side, lunges the last stretch with its blow in the lunge, runs past you with a slash, or leaps.
//
// Under all of them is the blow on the move: a blow's own clock (.vr_ag_act_at) is held where its arms are drawn back for
// as long as its body is under way, and let run again so that the blade lands as the body arrives.
#include "game_rt.h"
#include "game_consts.h"
#include "game_bi.h"
#include "decls/vr_foeai.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_armedgrunt_pose.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "gview/vr_foeai_melee.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_armedkinds.h"
#include "vr_radiuslist.h"
#include "vr/vr_meleetell.hpp"

namespace
{
using game::Ent;
namespace bi = game::bi;

constexpr float kLevel = 30.0f; // you this far above or below it: none of these, but for
constexpr float kGentle = 0.45f; // ... a slope between: units up a unit along, the steepest they use
constexpr float kSlopeUp = 0.9f; // ... its plane's own up
constexpr float kFoot = 24.0f; // units from one look at the floor to the next
constexpr float kRise = 12.0f; // ... the most it goes up or down between
constexpr float kEdge = 6.0f; // ... and the most of that its slope doesn't tell: no stairs, no edge
constexpr float kFeetApart = 8.0f; // units to the left and to the right of its way it looks, in turn
constexpr float kYours = 26.0f; // units your feet may be over or under the floor it ends on
constexpr float kShort = 44.0f; // units from you a lunge with a short weapon ends
constexpr float kLeadMost = 320.0f; // units a second of yours it reckons with
constexpr float kStale = 0.2f; // s its blow's frames may be late: later, something else has it

// .vr_fm_phase
constexpr float kWindUp = 0.0f;
constexpr float kGoing = 1.0f;
constexpr float kSpent = 2.0f; // its blow done, still in its stride: your chance
constexpr float kComing = 3.0f; // running at you, its side and its blow not shown yet

constexpr float kDriveLong = 1.3f; // a lunge's driving steps, times its run's own
constexpr float kPassEarly = 30.0f; // units before it is beside you its blade lands
constexpr float kLeapMost = 400.0f; // units a second over the floor, at most
constexpr float kLeapRise = 38.0f; // units up it leaps at most
constexpr float kLeapOver = 18.0f; // ... and this much over where it lands
constexpr float kLeapEarly = 0.05f; // s before its feet are down its blade lands
constexpr float kDegToRad = 0.0174532925f;

glm::vec3 Flat (glm::vec3 v)
{
	v.z = 0.0f;
	return v;
}

// A weapon of the melee class it swings, in the hands of anybody but an ogre.
bool Bladed (Ent g)
{
	return g->vr_ag != 0.0f && g->vr_ag_prop && g->vr_ag_kind != armed::ogre && g->vr_ag_wid != armed::chainsaw &&
	       qc::VR_AG_Class (g->vr_ag_wid) == armed::classMelee;
}

// Where you are going: your velocity, seen from above, as far as it reckons with it.
glm::vec3 FoeGoes (Ent g)
{
	const glm::vec3 v = Flat (g->enemy->velocity);
	const float speed = qbi::vlen (v);
	return speed > kLeadMost ? v * (kLeadMost / speed) : v;
}

// Degrees from yaw `b` to yaw `a`, -180 to 180.
float Turned (float a, float b)
{
	const float turn = bi::anglemod (a - b);
	return turn > 180.0f ? turn - 360.0f : turn;
}

// You are no higher and no lower than a gentle slope between would make you.
bool InReachUp (float up, float d)
{
	return qbi::fabs (up) <= kLevel + kGentle * d;
}

// The floor goes on from it for `far` units along `way`: level or a gentle slope, no stair, no edge, nobody and nothing in
// its way; and `at` units on it is the one you stand on.
bool Goes (Ent g, glm::vec3 way, float far, float at)
{
	QCPP_VM ();
	constexpr float step = 18.0f;
	constexpr int looks = 2; // at the floor, for each box moved on
	const glm::vec3 up (0.0f, 0.0f, step);
	// (its box on a slope touches with a corner: its middle is over the floor by `lies`)
	const glm::vec3 under = g->origin + glm::vec3 (0.0f, 0.0f, g->mins.z);
	bi::traceline (under + up * 0.1f, under - up, 1.0f, g);
	const float lies = under.z - G->trace_endpos.z;
	if (G->trace_fraction >= 1.0f || lies > kRise || G->trace_plane_normal.z < kSlopeUp)
	{
		return false;
	}
	const float feet = g->mins.z - lies;
	const float yours = g->enemy->origin.z + g->enemy->mins.z;
	glm::vec3 from = g->origin;
	float gone = 0.0f;
	float side = kFeetApart;
	bool met = false;
	glm::vec3 was = under - glm::vec3 (0.0f, 0.0f, lies); // (the last place looked at, its slope)
	glm::vec3 slope = G->trace_plane_normal;
	while (gone < far)
	{
		glm::vec3 to = from;
		for (int i = 0; i < looks && gone < far; i++)
		{
			const float on = qbi::min_ (kFoot, far - gone);
			gone += on;
			to = to + way * on;
			side = -side;
			const glm::vec3 foot = to + glm::vec3 (-way.y * side, way.x * side, feet);
			bi::traceline (foot + up, foot - up, 1.0f, g);
			const float rise = G->trace_endpos.z - foot.z;
			if (G->trace_fraction >= 1.0f || G->trace_startsolid != 0.0f || G->trace_plane_normal.z < kSlopeUp ||
			    qbi::fabs (rise) > kRise)
			{
				return false;
			}
			const glm::vec3 n = G->trace_plane_normal;
			const glm::vec3 moved = G->trace_endpos - was;
			const float tells = -0.5f * (qdot (Flat (slope), moved) / slope.z + qdot (Flat (n), moved) / n.z);
			if (qbi::fabs (moved.z - tells) > kEdge)
			{
				return false;
			}
			was = G->trace_endpos;
			slope = n;
			// (the floor under its middle)
			to.z += rise + qdot (Flat (n), Flat (foot - to)) / n.z;
			if (!met && gone >= at)
			{
				met = true;
				if (qbi::fabs (to.z + feet - yours) > kYours)
				{
					return false;
				}
			}
		}
		bi::tracebox (from + up, g->mins, g->maxs, to + up, 0.0f, g);
		if (G->trace_fraction < 1.0f || G->trace_startsolid != 0.0f)
		{
			return false;
		}
		from = to;
	}
	return true;
}

// Its legs run on, so far as it has gone since the last frame.
void Runs (Ent g)
{
	QCPP_VM ();
	if (g->vr_fm_ran > 0.0f)
	{
		const float share = g->vr_fa_act == (float)foeai::lunge ? 1.0f / kDriveLong : 1.0f;
		g.set (&qfields::vr_fm_ran, g->vr_fm_ran + g->vr_fa_speed * G->frametime * share);
		g.set (&qfields::frame, qc::VR_FA_BlowLegs (g));
	}
}

// How far from your middle its own is to be as its blow lands.
float StopsAt (Ent g)
{
	return qbi::max_ (kShort, qc::VR_AG_MeleeStandoff (g) * 0.85f);
}

// When, on its blow's clock, its arms are all the way back, and when it lands. VR_AGP_Times first.
struct Clock
{
	float drawn; // its arms back in their chamber
	float ready; // ... its own pause there over: the strike begins
	float lands;
	float struck; // the strike's end
};

Clock ClockOf (Ent g)
{
	QCPP_VM ();
	qc::VR_AGP_Times (g);
	const float tw = G->vr_agp_tw, ts = G->vr_agp_ts;
	if (g->vr_ag_act != qk::VR_AGP_SWING)
	{
		return {tw, tw, tw, tw + ts + G->vr_agp_th};
	}
	// (windFrac is linear till the chamber: its value half way tells where that is)
	const float half = qvr::meleetell::windFrac (tw * 0.25f, tw, qc::VR_AGP_TellClass (g));
	const float drawn = half > 0.25f ? tw * 0.25f / half : tw;
	return {drawn, tw, tw + ts * qvr::meleetell::blowShare (), tw + ts};
}

// Something else has its body: a parry's stagger, pain, a knockdown.
bool Stopped (Ent g)
{
	QCPP_VM ();
	return g->vr_parry_stagger_until > G->time || g->vr_kd_stagger != 0.0f || g->vr_knockdown != 0.0f ||
	       (g->vr_ag_act != 0.0f && G->time - g->vr_ag_act_tick > kStale);
}

void Phase (Ent g, float phase, float seconds)
{
	QCPP_VM ();
	g.set (&qfields::vr_fm_phase, phase);
	g.set (&qfields::vr_fm_till, G->time + seconds);
}

// A manoeuvre begun: its blow drawn back in the same breath.
void Start (Ent g, foeai::Act act, float windup, int stroke, bool runs)
{
	QCPP_VM ();
	qc::VR_FA_Begin (g, act, 4.0f);
	Phase (g, kWindUp, windup);
	qc::VR_FA_BlowBegin (g, stroke, runs);
	g->enemy.set (&qfields::vr_fm_struck, G->time);
}

// Its blow spent or lost: no other for a moment, its manoeuvre over.
void Finish (Ent g, game::Str how)
{
	QCPP_VM ();
	qc::VR_FA_End (g);
	g.set (&qfields::vr_fm_ran, 0.0f);
	qc::VR_AGAI_AttackFinished (g, 0.5f + 0.5f * qbi::random ());
	qc::VR_AG_Log (how);
}

// ---- The lunge: a short crouch, a driving step or two, then the long stride with its blow

// The longest it goes, whatever you do.
float LungeMost ()
{
	return qbi::max_ (40.0f, qvr::vr_foeai_lunge_far.value);
}

bool LungeBegin (Ent self, glm::vec3 dir, float d, float leaves)
{
	QCPP_VM ();
	const float stop = StopsAt (self);
	// (you backing off: only when it would still get to you)
	const float speed = qbi::max_ (50.0f, qvr::vr_foeai_lunge_speed.value);
	const float waits = qvr::vr_foeai_lunge_windup.value * qvr::meleetell::skillWindup ();
	const float far = d - stop + qbi::max_ (0.0f, leaves) * (waits + qbi::max_ (0.0f, d - stop) / speed);
	const glm::vec3 eyes = self->origin + self->view_ofs * 0.5f;
	const float looks = qbi::max_ (kFoot, far); // (its long stride wants an even floor too)
	if (far > LungeMost () || !Goes (self, dir, looks, looks) ||
	    qc::VR_AG_FriendHold (self, eyes, qc::VR_AG_FriendSpread (self->vr_ag_wid)) != 0.0f)
	{
		return false;
	}
	Start (self, foeai::lunge, qvr::vr_foeai_lunge_windup.value * qvr::meleetell::skillWindup (), -1, false);
	self.set (&qfields::vr_fa_crouch, 0.4f);
	self.set (&qfields::vr_fa_pitch, 22.0f);
	qc::VR_AG_Log (bi::sprintf (QS ("foeai: lunges from %.0f units"), d));
	return true;
}

// Off it goes: to where you will be, no further than it may, and from here on it turns after you no more.
void LungeGo (Ent g)
{
	QCPP_VM ();
	const glm::vec3 to = Flat (qc::VR_AI_Origin (g, g->enemy) - g->origin);
	const glm::vec3 goes = FoeGoes (g);
	const float speed = qbi::max_ (50.0f, qvr::vr_foeai_lunge_speed.value);
	const float stop = StopsAt (g);
	const float least = qc::VR_FA_BlowTakes (g); // (no quicker than its blade)
	float takes = least;
	for (int i = 0; i < 3; i++)
	{
		takes = qbi::max_ (least, (qbi::vlen (to + goes * takes) - stop) / speed);
	}
	const glm::vec3 way = to + goes * takes;
	const float far = qbi::min_ (qbi::max_ (0.0f, qbi::vlen (way) - stop), LungeMost ());
	takes = qbi::max_ (least, far / speed);
	qc::VR_FA_Stand (g);
	g.set (&qfields::vr_fa_pitch, 46.0f);
	g.set (&qfields::vr_fm_ran, 0.01f);
	g.set (&qfields::vr_fm_gone, G->time);
	g.set (&qfields::vr_fm_yaw, bi::vectoyaw (way));
	qc::VR_FA_Glide (g, way, far / takes, takes);
	Phase (g, kGoing, takes);
	qc::VR_AG_Log (bi::sprintf (QS ("foeai: its lunge goes %.0f units in %.2f s"), far, takes));
}

// On its way: up out of its crouch into its run, and into the long stride so that its foot is down as it arrives.
void LungeStride (Ent g)
{
	QCPP_VM ();
	constexpr float unfolds = 0.1f; // s from its crouch
	g.set (&qfields::vr_fa_crouch_n, qbi::max_ (0.0f, g->vr_fa_crouch_n - G->frametime / unfolds));
	if (g->vr_fa_lunge == 0.0f && g->vr_fm_till - G->time <= qbi::max_ (0.02f, qvr::vr_foeai_lunge_time.value))
	{
		g.set (&qfields::vr_fa_lunge, 1.0f);
		g.set (&qfields::vr_fa_pitch, 26.0f);
	}
}

void LungeFrame (Ent g)
{
	QCPP_VM ();
	if (g->vr_fm_phase == kWindUp)
	{
		const glm::vec3 to = Flat (qc::VR_AI_Origin (g, g->enemy) - g->origin) + FoeGoes (g) * 0.2f;
		qc::VR_FA_TurnTo (g, bi::vectoyaw (to), 300.0f);
		const foeai::Blow blow = qc::VR_FA_BlowOnTheMove (g, 10.0f);
		if (blow >= foeai::Blow::landed)
		{
			Finish (g, QS ("foeai: its lunge stopped as it wound up"));
		}
		else if (blow == foeai::Blow::held && G->time >= g->vr_fm_till)
		{
			LungeGo (g);
		}
		return;
	}
	if (g->vr_fm_phase == kGoing)
	{
		if (qc::VR_FA_GlideFrame (g) == foeai::Glide::blocked)
		{
			g.set (&qfields::vr_fa_speed, 0.0f); // (against you, or a wall: its blow now)
			g.set (&qfields::vr_fm_till, G->time);
		}
		LungeStride (g);
	}
	qc::VR_FA_TurnTo (g, g->vr_fm_yaw, 500.0f);
	const foeai::Blow blow = qc::VR_FA_BlowOnTheMove (g, g->vr_fm_till - G->time);
	if (blow >= foeai::Blow::over)
	{
		Finish (g, blow == foeai::Blow::lost ? QS ("foeai: its lunge stopped") : QS ("foeai: its lunge over"));
		return;
	}
	if (g->vr_fm_phase == kGoing)
	{
		if (blow == foeai::Blow::landed && g->vr_fa_speed <= 0.0f)
		{
			Phase (g, kSpent, qbi::max_ (0.0f, qvr::vr_foeai_lunge_recover.value) * qvr::meleetell::skillRecover ());
		}
		else if (G->time > g->vr_fm_till + 1.0f)
		{
			Finish (g, QS ("foeai: its lunge took too long"));
		}
		return;
	}
	if (G->time < g->vr_fm_till)
	{
		qc::VR_FA_BlowStays (g);
		return;
	}
	Finish (g, QS ("foeai: its lunge over"));
}

// ---- The strike in passing: a run at you, then past one side of you or the other, its blade drawn back on that side

// Beside you, seen along `dir`: you go by on its weapon's side, or on the other one for a backhand; as near as your two
// bodies let it (two boxes, never turned).
glm::vec3 Beside (Ent g, glm::vec3 you, glm::vec3 dir)
{
	constexpr float boxes = 32.0f;
	const bool left = g->vr_ag_prop2 && g->vr_ag_act_hand == 1.0f;
	const float least = boxes * (qbi::fabs (dir.x) + qbi::fabs (dir.y)) + 2.0f;
	const float side = qbi::max_ (least, qvr::vr_foeai_runby_side.value) * (left ? -1.0f : 1.0f) * g->vr_fm_side;
	return you + glm::vec3 (-dir.y, dir.x, 0.0f) * side;
}

bool PassBegin (Ent self, glm::vec3 dir, float d)
{
	QCPP_VM ();
	const glm::vec3 you = self->origin + dir * d;
	const float far = d + qvr::vr_foeai_runby_past.value;
	self.set (&qfields::vr_fm_side, qbi::random () < qvr::vr_foeai_runby_backhand.value ? -1.0f : 1.0f);
	if (!Goes (self, qbi::normalize (Flat (Beside (self, you, dir) - self->origin)), far, d))
	{
		// (no room there: the other side)
		self.set (&qfields::vr_fm_side, -self->vr_fm_side);
		if (!Goes (self, qbi::normalize (Flat (Beside (self, you, dir) - self->origin)), far, d))
		{
			return false;
		}
	}
	qc::VR_FA_Begin (self, foeai::runBy, 4.0f);
	Phase (self, kComing, 4.0f);
	self->enemy.set (&qfields::vr_fm_struck, G->time);
	self.set (&qfields::vr_fm_ran, 0.01f);
	qc::VR_FA_Glide (self, dir, qvr::vr_foeai_runby_speed.value, 4.0f);
	self.set (&qfields::vr_fa_pitch, 12.0f);
	qc::VR_AG_Log (bi::sprintf (QS ("foeai: runs past from %.0f units"), d));
	return true;
}

// Still straight at you: nothing tells which side it will take. True: it has shown it now.
bool PassComes (Ent g)
{
	QCPP_VM ();
	const foeai::Glide glide = qc::VR_FA_GlideFrame (g);
	const glm::vec3 you = Flat (qc::VR_AI_Origin (g, g->enemy) - g->origin);
	const float d = qbi::vlen (you);
	const glm::vec3 want = qbi::normalize (you + FoeGoes (g) * (0.5f * d / qbi::max_ (50.0f, g->vr_fa_speed)));
	g.set (&qfields::vr_fa_way,
	       qbi::normalize (g->vr_fa_way + (want - g->vr_fa_way) * qbi::min_ (1.0f, G->frametime * 4.0f)));
	qc::VR_FA_TurnTo (g, bi::vectoyaw (g->vr_fa_way), 300.0f);
	Runs (g);
	if (Stopped (g) || glide == foeai::Glide::blocked || G->time - g->vr_fa_act_at > 4.0f)
	{
		Finish (g, QS ("foeai: its strike in passing stopped"));
		return false;
	}
	if (d > qvr::vr_foeai_runby_tell.value)
	{
		return false;
	}
	constexpr int kFlat = 2; // from its weapon's side across
	constexpr int kBackhand = 3;
	const float ran = g->vr_fm_ran;
	Phase (g, kWindUp, 0.0f);
	qc::VR_FA_BlowBegin (g, g->vr_fm_side > 0.0f ? kFlat : kBackhand, true);
	g.set (&qfields::vr_fm_ran, ran);
	qc::VR_AG_Log (g->vr_fm_side > 0.0f ? QS ("foeai: past you, forehand") : QS ("foeai: past you, backhand"));
	return true;
}

void PassFrame (Ent g)
{
	QCPP_VM ();
	if (g->vr_fm_phase == kComing)
	{
		PassComes (g);
		return;
	}
	const foeai::Glide glide = qc::VR_FA_GlideFrame (g);
	const glm::vec3 you = Flat (qc::VR_AI_Origin (g, g->enemy) - g->origin);
	const float speed = qbi::max_ (50.0f, qvr::vr_foeai_runby_speed.value);
	float ahead = qdot (you, g->vr_fa_way);
	if (g->vr_fm_phase == kWindUp && ahead > qvr::vr_foeai_runby_lock.value)
	{
		// (after where you will be, in a long curve: a share of the turn a frame)
		const float takes = ahead / speed;
		const glm::vec3 to = you + FoeGoes (g) * (takes * 0.8f);
		const glm::vec3 want = qbi::normalize (Flat (Beside (g, to, qbi::normalize (to))));
		const float share = qbi::min_ (1.0f, G->frametime * 8.0f);
		g.set (&qfields::vr_fa_way, qbi::normalize (g->vr_fa_way + (want - g->vr_fa_way) * share));
		ahead = qdot (you, g->vr_fa_way);
	}
	else if (g->vr_fm_phase == kWindUp)
	{
		Phase (g, kGoing, (ahead + qvr::vr_foeai_runby_past.value) / speed);
	}
	// (its front turned to you as far as its legs let it, its run straight on)
	const float way = bi::vectoyaw (g->vr_fa_way);
	const float off = Turned (bi::vectoyaw (you), way);
	const bool past = ahead < 0.0f;
	qc::VR_FA_TurnTo (g, way + (past ? 0.0f : qbi::max_ (-45.0f, qbi::min_ (45.0f, off))), 260.0f);

	const bool stuck = glide == foeai::Glide::blocked;
	const foeai::Blow blow = qc::VR_FA_BlowOnTheMove (g, stuck ? 0.0f : (ahead - kPassEarly) / speed);
	if (blow == foeai::Blow::lost)
	{
		Finish (g, QS ("foeai: its strike in passing stopped"));
		return;
	}
	if (stuck)
	{
		g.set (&qfields::vr_fa_speed, 0.0f); // (you, or a wall, in its way: its blow where it stands)
		g.set (&qfields::vr_fm_ran, 0.0f);
		g.set (&qfields::vr_fm_till, 0.0f);
	}
	const bool struck = blow == foeai::Blow::landed || blow == foeai::Blow::over;
	if (struck && (g->vr_fm_phase == kGoing && G->time >= g->vr_fm_till))
	{
		Finish (g, QS ("foeai: past you"));
	}
	else if (G->time - g->vr_fa_act_at > 4.0f)
	{
		Finish (g, QS ("foeai: its strike in passing took too long"));
	}
}

// ---- The jump slash

float Gravity ()
{
	return qbi::max_ (100.0f, ::sv_gravity.value);
}

// How hard it jumps up to get to a floor `rise` higher.
float LeapUp (float rise)
{
	return qbi::max_ (qvr::vr_foeai_leap_up.value, qbi::sqrt (2.0f * Gravity () * qbi::max_ (0.0f, rise + kLeapOver)));
}

bool LeapBegin (Ent self, glm::vec3 dir, float d)
{
	QCPP_VM ();
	const glm::vec3 from = self->origin;
	const float rise = self->enemy->origin.z + self->enemy->mins.z - (from.z + self->mins.z);
	const float far = d - StopsAt (self);
	const glm::vec3 lands = from + dir * far + glm::vec3 (0.0f, 0.0f, qbi::max_ (0.0f, rise));
	if (rise > kLeapRise || !Goes (self, dir, far, far))
	{
		return false;
	}
	// (room over its head, up and across)
	const float up = LeapUp (rise);
	const glm::vec3 top (0.0f, 0.0f, up * up / (2.0f * Gravity ()) + 10.0f);
	bi::tracebox (from, self->mins, self->maxs, from + top, 1.0f, self);
	if (G->trace_fraction < 1.0f)
	{
		return false;
	}
	bi::tracebox (from + top, self->mins, self->maxs, lands + top, 1.0f, self);
	if (G->trace_fraction < 1.0f)
	{
		return false;
	}
	constexpr int kOverhead = 0;
	Start (self, foeai::leap, qvr::vr_foeai_leap_windup.value * qvr::meleetell::skillWindup (), kOverhead, false);
	self.set (&qfields::vr_fa_crouch, 0.7f);
	self.set (&qfields::vr_fa_pitch, 6.0f);
	qc::VR_AG_Log (bi::sprintf (QS ("foeai: leaps from %.0f units"), d));
	return true;
}

void LeapGo (Ent g)
{
	QCPP_VM ();
	// (up or down a slope to you: there a little sooner, or later)
	const float rise = qbi::min_ (kLeapRise, g->enemy->origin.z + g->enemy->mins.z - (g->origin.z + g->mins.z));
	const float up = qbi::max_ (60.0f, LeapUp (rise));
	const float takes = (up + qbi::sqrt (qbi::max_ (0.0f, up * up - 2.0f * Gravity () * rise))) / Gravity ();
	const glm::vec3 way = Flat (qc::VR_AI_Origin (g, g->enemy) - g->origin) + FoeGoes (g) * takes;
	const float far = qbi::max_ (0.0f, qbi::vlen (way) - StopsAt (g));
	const glm::vec3 over = qbi::normalize (way) * qbi::min_ (kLeapMost, far / takes);
	qc::VR_FA_Stand (g);
	g.set (&qfields::vr_fa_tuck, 0.8f);
	g.set (&qfields::vr_fa_pitch, -14.0f); // (arched back and wound up: agstance's chestTurn)
	g.set (&qfields::vr_fm_gone, G->time);
	g.set (&qfields::vr_fm_yaw, bi::vectoyaw (way));
	bi::setorigin (g, g->origin + glm::vec3 (0.0f, 0.0f, 1.0f));
	g.set (&qfields::velocity, glm::vec3 (over.x, over.y, up));
	g.set (&qfields::flags, (float)((int)g->flags & ~(int)qk::FL_ONGROUND));
	Phase (g, kGoing, takes);
}

void LeapFrame (Ent g)
{
	QCPP_VM ();
	const bool stands = ((int)g->flags & (int)qk::FL_ONGROUND) != 0;
	if (g->vr_fm_phase == kWindUp)
	{
		qc::VR_FA_TurnTo (g, bi::vectoyaw (Flat (qc::VR_AI_Origin (g, g->enemy) - g->origin) + FoeGoes (g) * 0.3f), 300.0f);
		const foeai::Blow blow = qc::VR_FA_BlowOnTheMove (g, 10.0f);
		if (blow >= foeai::Blow::landed || !stands)
		{
			Finish (g, QS ("foeai: its leap stopped as it wound up"));
		}
		else if (blow == foeai::Blow::held && G->time >= g->vr_fm_till)
		{
			LeapGo (g);
		}
		return;
	}
	qc::VR_FA_TurnTo (g, g->vr_fm_yaw, 500.0f);
	if (g->vr_fm_phase == kSpent)
	{
		const foeai::Blow blow = qc::VR_FA_BlowOnTheMove (g, 0.0f);
		if (blow == foeai::Blow::lost || blow == foeai::Blow::over || G->time >= g->vr_fm_till)
		{
			Finish (g, QS ("foeai: its leap over"));
		}
		else if (blow == foeai::Blow::landed)
		{
			qc::VR_FA_BlowStays (g);
		}
		return;
	}
	const float up = G->time - g->vr_fm_gone; // (s in the air)
	const bool down = stands && up > 0.1f;
	const foeai::Blow blow = qc::VR_FA_BlowOnTheMove (g, down ? 0.0f : g->vr_fm_till - kLeapEarly - G->time);
	if (blow >= foeai::Blow::striking && g->vr_fa_pitch < 0.0f)
	{
		g.set (&qfields::vr_fa_pitch, 30.0f); // (its whole chest comes round and down with the blade)
	}
	if (G->time > g->vr_fm_till - 0.12f && g->vr_fa_tuck != 0.0f)
	{
		g.set (&qfields::vr_fa_tuck, 0.0f); // (its feet out for the floor, into the stride it lands in)
		g.set (&qfields::vr_fa_lunge, 0.7f);
		g.set (&qfields::vr_fa_pitch, 24.0f);
	}
	if (blow == foeai::Blow::lost)
	{
		Finish (g, QS ("foeai: its leap stopped"));
		return;
	}
	if (down)
	{
		g.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		g.set (&qfields::vr_fa_tuck, 0.0f);
		g.set (&qfields::vr_fa_lunge, 0.7f);
		Phase (g, kSpent, qbi::max_ (0.1f, qvr::vr_foeai_leap_recover.value) * qvr::meleetell::skillRecover ());
	}
	else if (up > 2.5f)
	{
		Finish (g, QS ("foeai: its leap took too long"));
	}
}
// ---- Round you: those with blades that come at you share the sides of you out, each to the nearest one left

constexpr int kRoundMost = 8;
constexpr float kThere = 14.0f; // degrees off its side: there
constexpr float kLate = 36.0f; // degrees the last of them may be off as the first strikes

// Who comes, in the order they are in round you, from behind the widest gap between two of them on; then each to its place
// in a fan about where they are now on average: nobody crosses another's way, nobody goes further than it has to.
void ShareOut (Ent self)
{
	QCPP_VM ();
	struct Comes
	{
		float at; // degrees round you
		bool me;
	};
	self.set (&qfields::vr_fm_seat_next, G->time + 0.35f + 0.15f * qbi::random ());
	const Ent foe = self->enemy;
	const glm::vec3 you = qc::VR_AI_Origin (self, foe);
	Comes all[kRoundMost];
	int n = 0;
	all[n++] = {bi::vectoyaw (Flat (self->origin - you)), true};
	RadiusList near (you, qvr::vr_foeai_weave_far.value);
	for (int e = near.next (); e && n < kRoundMost; e = near.next ())
	{
		const Ent m (e);
		if (m == self || m->enemy != foe || m->health <= 0.0f || m->vr_knockdown != 0.0f || m->vr_ag == 0.0f || !Bladed (m))
		{
			continue;
		}
		all[n++] = {bi::vectoyaw (Flat (m->origin - you)), false};
	}
	self.set (&qfields::vr_fm_seats, (float)n);
	self.set (&qfields::vr_fm_late, 0.0f);
	if (n < 2)
	{
		return;
	}
	for (int i = 1; i < n; i++)
	{
		for (int k = i; k > 0 && all[k].at < all[k - 1].at; k--)
		{
			const Comes was = all[k];
			all[k] = all[k - 1];
			all[k - 1] = was;
		}
	}
	int first = 0;
	float widest = 0.0f;
	for (int i = 0; i < n; i++)
	{
		const float gap = all[i].at - all[(i + n - 1) % n].at + (i == 0 ? 360.0f : 0.0f);
		if (gap > widest)
		{
			widest = gap;
			first = i;
		}
	}
	float middle = 0.0f;
	const float most = qvr::vr_foeai_round_apart.value * (n == 2 ? 1.3f : 1.0f);
	const float apart = qbi::max_ (0.0f, qbi::min_ (360.0f / (float)n, most));
	float fan[kRoundMost];
	for (int i = 0; i < n; i++)
	{
		const int k = (first + i) % n;
		fan[i] = all[k].at + (k < first ? 360.0f : 0.0f);
		middle += fan[i] / (float)n;
	}
	float late = 0.0f;
	for (int i = 0; i < n; i++)
	{
		const float seat = middle + ((float)i - 0.5f * (float)(n - 1)) * apart;
		late = qbi::max_ (late, qbi::fabs (seat - fan[i]));
		if (all[(first + i) % n].me)
		{
			self.set (&qfields::vr_fm_seat, bi::anglemod (seat));
		}
	}
	self.set (&qfields::vr_fm_late, late);
}

// Not at its side of you yet, or another not at its own: no lunge, no run past you, no leap, for a while.
bool OnItsWay (Ent g)
{
	QCPP_VM ();
	return g->vr_fm_seats > 1.0f && g->vr_fm_round_at > 0.0f && G->time - g->vr_fm_round_last < 0.5f &&
	       G->time - g->vr_fm_round_at < qvr::vr_foeai_round_patience.value && g->vr_fm_late > kLate;
}

// A step of it: on a wide curve that gets to its side of you as it gets near, then straight in.
bool RoundStep (Ent self, glm::vec3 to, float d)
{
	QCPP_VM ();
	if (self->vr_fm_round_at <= 0.0f || G->time - self->vr_fm_round_last > 2.0f || d > qvr::vr_foeai_weave_far.value * 0.6f)
	{
		self.set (&qfields::vr_fm_round_at, G->time);
	}
	self.set (&qfields::vr_fm_round_last, G->time);
	const float ring = qvr::vr_foeai_round_ring.value;
	const float off = Turned (self->vr_fm_seat, bi::vectoyaw (Flat (to) * -1.0f)); // (degrees round you it has left to go)
	const float left = qbi::fabs (off);
	const bool waits = OnItsWay (self);
	float aside = 0.0f; // degrees off the straight way to you
	float share = 1.0f; // of its step
	if (left > kThere)
	{
		const float round = left * kDegToRad * d;
		const float in = qbi::max_ (0.0f, d - ring);
		aside = qbi::min_ (88.0f, bi::vectoyaw (glm::vec3 (qbi::max_ (1.0f, in), round, 0.0f)));
		aside = d < ring - 20.0f ? 100.0f : aside;
		share = 1.0f + (qbi::max_ (1.0f, qvr::vr_foeai_round_speed.value) - 1.0f) * qbi::min_ (1.0f, left / 40.0f);
		aside = off > 0.0f ? -aside : aside;
	}
	else if (waits && d < ring + 90.0f)
	{
		// (there first: to and fro before you till the others are)
		const float turns = G->time / 2.2f + (float)NUM_FOR_EDICT (self.ed ()) * 0.381966f;
		aside = turns - qbi::floor (turns) < 0.5f ? 80.0f : -80.0f;
		share = 0.6f;
	}
	else
	{
		const float turns = G->time / qbi::max_ (0.3f, qvr::vr_foeai_weave_time.value) +
		                    (float)NUM_FOR_EDICT (self.ed ()) * 0.381966f;
		aside = 0.6f * qvr::vr_foeai_weave_angle.value * qbi::sin (turns * 360.0f * kDegToRad);
		share = waits ? 0.8f : 1.0f;
	}
	// (far off it runs where it goes; near, its front is to you)
	const float turned = d > ring + 60.0f ? qbi::max_ (0.0f, qbi::fabs (aside) - 35.0f) * 0.8f : 0.0f;
	self.set (&qfields::ideal_yaw, bi::anglemod (G->enemy_yaw + (aside > 0.0f ? turned : -turned)));
	bi::ChangeYaw ();
	const float step = G->movedist * share;
	if (qc::VR_AG_Walk (self, G->enemy_yaw + aside, step) != 0.0f ||
	    qc::VR_AG_Walk (self, G->enemy_yaw + aside * 0.5f, step) != 0.0f)
	{
		return true;
	}
	self.set (&qfields::vr_fm_straight, G->time + 1.0f); // (a wall, a ledge, somebody: its path, as before)
	return false;
}
} // namespace

namespace qc
{

// ---- The blow on the move

void VR_FA_BlowBegin (Ent g, int stroke, bool runs)
{
	QCPP_VM ();
	const game::SelfScope scope (g);
	g.set (&qfields::vr_melee_begun, G->time); // (one attack's blows, one parry)
	G->vr_melee_begun_last = G->time;
	g.set (&qfields::vr_fm_let, 0.0f);
	g.set (&qfields::vr_fm_ran, runs ? 0.01f : 0.0f);
	qc::VR_AGP_Attack ();
	if (stroke >= 0 && g->vr_ag_act == qk::VR_AGP_SWING)
	{
		g.set (&qfields::vr_ag_act_kind, (float)stroke);
	}
}

foeai::Blow VR_FA_BlowOnTheMove (Ent g, float arrives)
{
	QCPP_VM ();
	Runs (g);
	if (Stopped (g))
	{
		return foeai::Blow::lost;
	}
	if (g->vr_ag_act == 0.0f)
	{
		return foeai::Blow::over;
	}
	const Clock clock = ClockOf (g);
	const float s = G->time - g->vr_ag_act_at;
	if (g->vr_fm_let > 0.0f)
	{
		return s < clock.lands ? foeai::Blow::striking : foeai::Blow::landed;
	}
	if (s < clock.drawn)
	{
		return foeai::Blow::drawing;
	}
	if (arrives <= clock.lands - clock.ready)
	{
		g.set (&qfields::vr_ag_act_at, G->time - clock.ready);
		g.set (&qfields::vr_fm_let, G->time);
		if (g->vr_ag_act == qk::VR_AGP_SWING)
		{
			qc::VR_AGP_Whoosh (g);
		}
		return foeai::Blow::striking;
	}
	g.set (&qfields::vr_ag_act_at, qbi::max_ (g->vr_ag_act_at, G->time - clock.ready + 0.001f));
	return foeai::Blow::held;
}

float VR_FA_BlowTakes (Ent g)
{
	const Clock clock = ClockOf (g);
	return clock.lands - clock.ready;
}

void VR_FA_BlowStays (Ent g)
{
	QCPP_VM ();
	const Clock clock = ClockOf (g);
	g.set (&qfields::vr_ag_act_at, qbi::max_ (g->vr_ag_act_at, G->time - clock.struck));
}

float VR_FA_BlowLegs (Ent g)
{
	QCPP_VM ();
	if (g->vr_fm_ran <= 0.0f)
	{
		return qc::VR_AM_StandFrame (g, 0.0f);
	}
	qc::VR_AM_Row (g->vr_ag_kind);
	float way = 0.0f;
	for (const float step : G->vr_am_rund)
	{
		way += step;
	}
	const float strides = g->vr_fm_ran / qbi::max_ (8.0f, way); // (its eight frames' steps, as far as they go)
	return G->vr_am_f_run + qbi::floor ((strides - qbi::floor (strides)) * 8.0f);
}

float VR_FA_BlowArc (Ent g)
{
	switch ((int)g->vr_fa_act)
	{
		case foeai::lunge:
			return 0.7f; // (straight ahead: out of its line, it misses)
		case foeai::runBy:
			return 1.6f; // (across, to its side)
		default:
			return 1.0f;
	}
}

void VR_FA_TurnTo (Ent g, float yaw, float speed)
{
	QCPP_VM ();
	const float turn = Turned (yaw, g->angles.y);
	const float most = speed * G->frametime;
	g.set (&qfields::angles,
	       glm::vec3 (g->angles.x, bi::anglemod (g->angles.y + qbi::max_ (-most, qbi::min_ (most, turn))), g->angles.z));
	g.set (&qfields::ideal_yaw, g->angles.y);
}

// ---- The hooks

bool VR_FA_MeleeStep (Ent self, float)
{
	const int act = (int)self->vr_fa_act;
	if (act != foeai::lunge && act != foeai::runBy && act != foeai::leap)
	{
		return false;
	}
	if (self->vr_fm_ran > 0.0f)
	{
		self.set (&qfields::frame, VR_FA_BlowLegs (self)); // (its run's own, by the way it has gone)
	}
	return true; // (every server frame: below)
}

void VR_FA_MeleeFrame (Ent g)
{
	switch ((int)g->vr_fa_act)
	{
		case foeai::runBy:
			PassFrame (g);
			break;
		case foeai::leap:
			LeapFrame (g);
			break;
		default:
			LungeFrame (g);
			break;
	}
}

// It comes at you: alone in long curves from side to side, several of them round you, each to its own side.
bool VR_FA_MeleeWeave (Ent self)
{
	QCPP_VM ();
	if (self->vr_fa_act != 0.0f || !VR_FA_On (qvr::vr_foeai_weave.value) || !G->enemy_vis || !Bladed (self) ||
	    G->time < self->vr_fm_straight || self->vr_ag_seek || self->vr_ag_tug_pl || self->vr_ai_gate > 0.0f)
	{
		return false;
	}
	const glm::vec3 to = qc::VR_AI_Origin (self, self->enemy) - self->origin;
	const float d = qbi::vlen (Flat (to));
	if (d < qvr::vr_foeai_weave_near.value || d > qvr::vr_foeai_weave_far.value || !InReachUp (to.z, d))
	{
		return false;
	}
	if (G->time >= self->vr_fm_seat_next)
	{
		ShareOut (self);
	}
	if (self->vr_fm_seats > 1.0f)
	{
		return RoundStep (self, to, d);
	}
	const float turns = G->time / qbi::max_ (0.3f, qvr::vr_foeai_weave_time.value) +
	                    (float)NUM_FOR_EDICT (self.ed ()) * 0.381966f;
	const float most = qvr::vr_foeai_weave_angle.value * qbi::min_ (1.0f, (d - qvr::vr_foeai_weave_near.value) / 80.0f);
	self.set (&qfields::ideal_yaw, G->enemy_yaw);
	bi::ChangeYaw ();
	if (qc::VR_AG_Walk (self, G->enemy_yaw + most * qbi::sin (turns * 360.0f * kDegToRad), G->movedist) != 0.0f)
	{
		return true;
	}
	self.set (&qfields::vr_fm_straight, G->time + 1.5f); // (a wall, a ledge, somebody: its path, as before)
	return false;
}

float VR_FA_MeleeAttack (Ent self, float)
{
	QCPP_VM ();
	if (!Bladed (self) || !G->enemy_vis || G->time < self->vr_fm_next || G->time < self->attack_finished ||
	    self->vr_ag_seek || self->vr_ag_tug_pl || Stopped (self) || qc::VR_AGG_HoldFire (self) != 0.0f)
	{
		return -1.0f;
	}
	const Ent foe = self->enemy;
	const glm::vec3 to = qc::VR_AI_Origin (self, foe) - self->origin;
	const float d = qbi::vlen (Flat (to));
	if (!InReachUp (to.z, d) || d < 1.0f || qc::VR_MeleeArc_Launch (self) == 0.0f)
	{
		return -1.0f;
	}
	const glm::vec3 dir = Flat (to) * (1.0f / d);
	const float leaves = qdot (FoeGoes (self), dir); // (units a second you back off at)
	if (d < qc::VR_AG_MeleeFrom (self) && leaves < 60.0f)
	{
		return -1.0f; // (its plain blow, from where it stands)
	}
	if (d > qvr::vr_foeai_weave_near.value && OnItsWay (self))
	{
		return -1.0f; // (round you first)
	}
	self.set (&qfields::vr_fm_next, G->time + 0.25f + 0.25f * qbi::random ());
	if (G->time - foe->vr_fm_struck < qvr::vr_foeai_blades_apart.value * qvr::meleetell::skillWindup () &&
	    foe->vr_fm_struck <= G->time)
	{
		return -1.0f; // (one at a time)
	}
	if (d >= qvr::vr_foeai_runby_near.value && d <= qvr::vr_foeai_runby_far.value && VR_FA_On (qvr::vr_foeai_runby.value) &&
	    VR_FA_Chance (qvr::vr_foeai_runby_chance.value) && PassBegin (self, dir, d))
	{
		return 1.0f;
	}
	if (d >= qvr::vr_foeai_leap_near.value && d <= qvr::vr_foeai_leap_far.value && VR_FA_On (qvr::vr_foeai_leap.value) &&
	    VR_FA_Chance (qvr::vr_foeai_leap_chance.value) && LeapBegin (self, dir, d))
	{
		return 1.0f;
	}
	if (d - StopsAt (self) <= LungeMost () && VR_FA_On (qvr::vr_foeai_lunge.value) &&
	    VR_FA_Chance (qvr::vr_foeai_lunge_chance.value) && LungeBegin (self, dir, d, leaves))
	{
		return 1.0f;
	}
	return -1.0f;
}

} // namespace qc
