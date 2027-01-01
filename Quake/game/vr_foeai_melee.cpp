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
#include "vr/vr_meleetell.hpp"

namespace
{
using game::Ent;
namespace bi = game::bi;

constexpr float kLevel = 30.0f; // you this far above or below it: none of these
constexpr float kShort = 44.0f; // units from you a lunge with a short weapon ends
constexpr float kLeadMost = 320.0f; // units a second of yours it reckons with
constexpr float kOneAtATime = 0.7f; // s between two foes' lunges at the same player, on Normal
constexpr float kStale = 0.2f; // s its blow's frames may be late: later, something else has it

// .vr_fm_phase
constexpr float kWindUp = 0.0f;
constexpr float kGoing = 1.0f;
constexpr float kSpent = 2.0f; // its blow done, still in its stride: your chance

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

// ---- The lunge

bool LungeBegin (Ent self, glm::vec3 dir, float d)
{
	QCPP_VM ();
	const float stop = StopsAt (self);
	const glm::vec3 eyes = self->origin + self->view_ofs * 0.5f;
	if ((d > stop + 8.0f && !qc::VR_FA_Level (self, self->origin + dir * (d - stop), 18.0f)) ||
	    qc::VR_AG_FriendHold (self, eyes, qc::VR_AG_FriendSpread (self->vr_ag_wid)) != 0.0f)
	{
		return false;
	}
	Start (self, foeai::lunge, qvr::vr_foeai_lunge_windup.value * qvr::meleetell::skillWindup (), -1, false);
	self.set (&qfields::vr_fa_crouch, 0.45f);
	self.set (&qfields::vr_fa_pitch, 10.0f);
	qc::VR_AG_Log (bi::sprintf (QS ("foeai: lunges from %.0f units"), d));
	return true;
}

// Off it goes: to where you will be, and from here on it turns after you no more.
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
	const float far = qbi::min_ (qbi::max_ (0.0f, qbi::vlen (way) - stop), qvr::vr_foeai_lunge_far.value * 1.3f);
	qc::VR_FA_Stand (g);
	g.set (&qfields::vr_fa_lunge, 1.0f);
	g.set (&qfields::vr_fa_pitch, 20.0f);
	g.set (&qfields::vr_fm_yaw, bi::vectoyaw (way));
	qc::VR_FA_Glide (g, way, far / takes, takes);
	Phase (g, kGoing, takes);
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
	if (qc::VR_FA_GlideFrame (g) == foeai::Glide::blocked)
	{
		g.set (&qfields::vr_fa_speed, 0.0f); // (against you, or a wall: its blow now)
		g.set (&qfields::vr_fm_till, G->time);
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
	if (g->vr_fm_ran > 0.0f)
	{
		g.set (&qfields::vr_fm_ran, g->vr_fm_ran + g->vr_fa_speed * G->frametime);
		g.set (&qfields::frame, VR_FA_BlowLegs (g));
	}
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
	float turn = bi::anglemod (yaw - g->angles.y);
	turn = turn > 180.0f ? turn - 360.0f : turn;
	const float most = speed * G->frametime;
	g.set (&qfields::angles,
	       glm::vec3 (g->angles.x, bi::anglemod (g->angles.y + qbi::max_ (-most, qbi::min_ (most, turn))), g->angles.z));
	g.set (&qfields::ideal_yaw, g->angles.y);
}

// ---- The hooks

bool VR_FA_MeleeStep (Ent self, float)
{
	const int act = (int)self->vr_fa_act;
	return act == foeai::lunge || act == foeai::runBy || act == foeai::leap; // (every server frame: below)
}

void VR_FA_MeleeFrame (Ent g)
{
	LungeFrame (g);
}

bool VR_FA_MeleeWeave (Ent)
{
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
	if (qbi::fabs (to.z) > kLevel || d < 1.0f || qc::VR_MeleeArc_Launch (self) == 0.0f)
	{
		return -1.0f;
	}
	const glm::vec3 dir = Flat (to) * (1.0f / d);
	const float leaves = qdot (FoeGoes (self), dir); // (units a second you back off at)
	if (d < qc::VR_AG_MeleeFrom (self) && leaves < 60.0f)
	{
		return -1.0f; // (its plain blow, from where it stands)
	}
	self.set (&qfields::vr_fm_next, G->time + 0.25f + 0.25f * qbi::random ());
	if (G->time - foe->vr_fm_struck < kOneAtATime * qvr::meleetell::skillWindup () && foe->vr_fm_struck <= G->time)
	{
		return -1.0f; // (one at a time)
	}
	if (d <= qvr::vr_foeai_lunge_far.value + leaves * 0.3f && VR_FA_On (qvr::vr_foeai_lunge.value) &&
	    VR_FA_Chance (qvr::vr_foeai_lunge_chance.value) && LungeBegin (self, dir, d))
	{
		return 1.0f;
	}
	return -1.0f;
}

} // namespace qc
