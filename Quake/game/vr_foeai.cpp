// vr_foeai.cpp -- foe tactics (docs/vr-port/FOE_TACTICS.md): what the armed humanoids do beside walking up to you and
// firing. This file has what the tactics share (the hooks the armed humanoids' code calls, the stance asked for, the
// glide over the floor) and the plainest of them, the crouch in the open; the others are in vr_foeai_*.cpp.
//
// A tactic asks for a stance (.vr_fa_crouch, .vr_fa_lunge, .vr_fa_tuck, .vr_fa_lean, .vr_fa_pitch, a roll); the engine
// follows it, poses the body by it and moves the weapons with it (vr_agstance.hpp). Its state is in the monster's
// fields: a save keeps it.
#include "game_rt.h"
#include "game_consts.h"
#include "game_bi.h"
#include "decls/vr_foeai.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "gview/vr_foeai.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_armedkinds.h"
#include "vr/vr_agpose_shared.h"
#include "vr/vr_agstance.hpp"

namespace
{
using game::Ent;
namespace bi = game::bi;

constexpr float kLost = 1.2f; // s without seeing you before it gets up

float FoeFlat (glm::vec3 v)
{
	v.z = 0.0f;
	return qbi::vlen (v);
}

glm::vec3 Flat (glm::vec3 v)
{
	v.z = 0.0f;
	return v;
}

// The stances held for a look (vr_foeai_show), one after the other's number.
void ShowStance (Ent g)
{
	QCPP_VM ();
	const int show = (int)qvr::vr_foeai_show.value;
	const float beat = G->time - qbi::floor (G->time / 2.0f) * 2.0f;
	qc::VR_FA_Stand (g);
	switch (show)
	{
		case 1:
		case 2:
		case 3:
			g.set (&qfields::vr_fa_crouch, 1.0f);
			g.set (&qfields::vr_fa_lean, show == 2 ? 1.0f : show == 3 ? -1.0f : 0.0f);
			break;
		case 4:
		case 5:
			g.set (&qfields::vr_fa_lean, show == 4 ? 1.0f : -1.0f);
			break;
		case 6:
			g.set (&qfields::vr_fa_lunge, 1.0f);
			g.set (&qfields::vr_fa_pitch, 24.0f);
			break;
		case 7:
			g.set (&qfields::vr_fa_tuck, 0.7f);
			g.set (&qfields::vr_fa_pitch, 14.0f);
			break;
		case 11:
			g.set (&qfields::vr_fa_pitch, 30.0f);
			break;
		case 12:
			g.set (&qfields::vr_fa_pitch, -18.0f);
			break;
		default:
			if (show >= 8 && show <= 10)
			{
				const float takes = qbi::max_ (0.2f, qvr::vr_foeai_roll_time.value);
				if (beat < G->frametime * 1.5f || g->vr_fa_roll_at <= 0.0f)
				{
					g.set (&qfields::vr_fa_roll_at, G->time);
					g.set (&qfields::vr_fa_roll_for, takes);
				}
				g.set (&qfields::vr_fa_roll_yaw, g->angles.y + (show == 9 ? 90.0f : show == 10 ? -90.0f : 0.0f));
			}
			break;
	}
}

// Its eyes come down with it, and out with its lean: what it sees, and what it shoots over and past, from there.
void FollowEyes (Ent g)
{
	QCPP_VM ();
	if (g->vr_fa_crouch_n <= 0.0f && g->vr_fa_lean_n == 0.0f)
	{
		if (g->vr_fa_eye != 0.0f)
		{
			g.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, g->vr_fa_eye));
			g.set (&qfields::vr_fa_eye, 0.0f);
		}
		return;
	}
	if (g->vr_fa_eye == 0.0f)
	{
		g.set (&qfields::vr_fa_eye, g->view_ofs.z);
	}
	const float down = qbi::max_ (0.0f, qvr::vr_foeai_crouch_depth.value) * 24.0f * g->vr_fa_crouch_n;
	const float yaw = g->angles.y * 0.0174532925f;
	constexpr float headOut = 1.45f; // (its head goes further out than its chest)
	const float aside = g->vr_fa_lean_n == 0.0f ? 0.0f : qc::VR_FA_Held (g, 0.0f, g->vr_fa_lean_n).y * headOut;
	g.set (&qfields::view_ofs, glm::vec3 (qbi::sin (yaw) * -aside, qbi::cos (yaw) * aside, g->vr_fa_eye - down));
}

// Crouched in the open: still, turning with you, its gun on you; up again in time, or for a reason.
bool CrouchStep (Ent self)
{
	QCPP_VM ();
	const Ent foe = self->enemy;
	const bool sees = qc::visible (self, foe) != 0.0f;
	const float far = FoeFlat (foe->origin - self->origin);
	if (sees)
	{
		self.set (&qfields::vr_fa_seen, G->time);
	}
	if (self->vr_fa_stance_till > 0.0f)
	{
		if (G->time < self->vr_fa_stance_till && far > qvr::vr_foeai_crouch_up.value &&
		    G->time - self->vr_fa_seen < kLost && !qc::VR_AG_Rushing (self))
		{
			qc::ai_run (0.0f); // (it fires as its run does: VR_FA_Hold)
			return true;
		}
		self.set (&qfields::vr_fa_stance_till, 0.0f);
		self.set (&qfields::vr_fa_crouch, 0.0f);
		self.set (&qfields::vr_fa_next, G->time + qvr::vr_foeai_crouch_every.value * (1.0f + qbi::random ()));
		return false;
	}
	if (G->time < self->vr_fa_next)
	{
		return false;
	}
	self.set (&qfields::vr_fa_next, G->time + qvr::vr_foeai_crouch_every.value * (0.6f + 0.8f * qbi::random ()));
	if (!sees || far < qvr::vr_foeai_crouch_near.value || far > qvr::vr_foeai_crouch_far.value ||
	    !qc::VR_FA_Shoots (self) || qc::VR_AG_Rushing (self) || !qc::VR_FA_On (qvr::vr_foeai_crouch.value) ||
	    !qc::VR_FA_Chance (qvr::vr_foeai_crouch_chance.value))
	{
		return false;
	}
	const float least = qbi::max_ (0.5f, qvr::vr_foeai_crouch_for.value);
	self.set (&qfields::vr_fa_stance_till, G->time + least * (1.0f + qbi::random ()));
	self.set (&qfields::vr_fa_crouch, 1.0f);
	qc::VR_AG_Log (QS ("foeai: down on one knee"));
	return true;
}
} // namespace

namespace qc
{

bool VR_FA_On (float setting)
{
	return qvr::vr_foeai.value > 0.0f && setting != 0.0f;
}

bool VR_FA_Chance (float share)
{
	QCPP_VM ();
	return qbi::random () < share * qvr::vr_foeai.value * qc::VR_AGAI_Skill (0.7f, 1.15f, 1.3f);
}

bool VR_FA_Shoots (Ent g)
{
	QCPP_VM ();
	const float c = qc::VR_AG_Class (g->vr_ag_wid);
	return g->vr_ag_prop && g->vr_ag_kind != armed::ogre && qc::VR_AG_Stream (g->vr_ag_wid) == 0.0f &&
	       (c == VR_AG_CLASS_GUN || c == VR_AG_CLASS_BURST || c == VR_AG_CLASS_AUTO);
}

bool VR_FA_Busy (Ent g)
{
	return g->vr_fa_act != 0.0f || g->vr_fa_crouch != 0.0f || g->vr_fa_crouch_n != 0.0f || g->vr_fa_lunge_n != 0.0f ||
	       g->vr_fa_tuck_n != 0.0f || g->vr_fa_lean != 0.0f || g->vr_fa_lean_n != 0.0f || g->vr_fa_pitch_n != 0.0f ||
	       qvr::vr_foeai_show.value != 0.0f;
}

bool VR_FA_Planted (Ent g)
{
	return g->vr_fa_act != 0.0f || g->vr_fa_crouch != 0.0f || g->vr_fa_crouch_n > 0.35f;
}

bool VR_FA_Hold (Ent self)
{
	QCPP_VM ();
	if (self->vr_ag == 0.0f || (self->vr_fa_crouch == 0.0f && self->vr_fa_act != (float)foeai::inCover))
	{
		return qc::VR_FA_MeleeWeave (self);
	}
	self.set (&qfields::ideal_yaw, G->enemy_yaw);
	bi::ChangeYaw ();
	self.set (&qfields::frame, qc::VR_AM_StandFrame (self, qbi::floor (G->time * 10.0f)));
	return true;
}

bool VR_FA_Strikes (Ent g)
{
	const int act = (int)g->vr_fa_act;
	return act == foeai::lunge || act == foeai::runBy || act == foeai::leap || act == foeai::charge;
}

float VR_FA_Accuracy (Ent g)
{
	return 1.0f + qbi::max_ (0.0f, qvr::vr_foeai_crouch_accuracy.value) * g->vr_fa_crouch_n;
}

void VR_FA_Begin (Ent g, foeai::Act act, float seconds)
{
	QCPP_VM ();
	g.set (&qfields::vr_fa_act, (float)act);
	g.set (&qfields::vr_fa_act_at, G->time);
	g.set (&qfields::vr_fa_act_till, G->time + seconds);
}

void VR_FA_Stand (Ent g)
{
	g.set (&qfields::vr_fa_crouch, 0.0f);
	g.set (&qfields::vr_fa_lunge, 0.0f);
	g.set (&qfields::vr_fa_tuck, 0.0f);
	g.set (&qfields::vr_fa_lean, 0.0f);
	g.set (&qfields::vr_fa_pitch, 0.0f);
	g.set (&qfields::vr_fa_stance_till, 0.0f);
}

void VR_FA_End (Ent g)
{
	qc::VR_FA_Stand (g);
	g.set (&qfields::vr_fa_act, 0.0f);
	g.set (&qfields::vr_fa_speed, 0.0f);
	g.set (&qfields::vr_fa_roll_at, 0.0f);
}

void VR_FA_Glide (Ent g, glm::vec3 way, float speed, float seconds)
{
	QCPP_VM ();
	way.z = 0.0f;
	g.set (&qfields::vr_fa_way, qbi::normalize (way));
	g.set (&qfields::vr_fa_speed, speed);
	g.set (&qfields::vr_fa_glide_at, G->time);
	g.set (&qfields::vr_fa_glide_till, G->time + seconds);
}

foeai::Glide VR_FA_GlideFrame (Ent g)
{
	QCPP_VM ();
	if (g->vr_fa_speed <= 0.0f)
	{
		return foeai::Glide::off;
	}
	const float till = qbi::min_ (G->time, g->vr_fa_glide_till);
	const float far = g->vr_fa_speed * qbi::min_ (0.1f, till - g->vr_fa_glide_at);
	g.set (&qfields::vr_fa_glide_at, G->time);
	const game::SelfScope scope (g);
	if (far > 0.0f && bi::walkmove (bi::vectoyaw (g->vr_fa_way), far) == 0.0f)
	{
		return foeai::Glide::blocked;
	}
	if (G->time < g->vr_fa_glide_till)
	{
		return foeai::Glide::going;
	}
	g.set (&qfields::vr_fa_speed, 0.0f);
	return foeai::Glide::done;
}

glm::vec3 VR_FA_Held (Ent g, float crouch, float lean)
{
	namespace st = qvr::agstance;
	const int kind = (int)qbi::max_ (0.0f, qbi::min_ (g->vr_ag_kind, (float)(st::kinds - 1)));
	const st::Body& b = st::bodies[kind];
	st::Stance s;
	s.crouch = crouch;
	s.lean = lean;
	const glm::vec3 chest = b.waist + glm::vec3 (0.0f, 0.0f, st::chestOver * b.hips);
	return st::carried (s, b, chest, st::crouchDrop (b, kind, qvr::vr_foeai_crouch_depth.value));
}

bool VR_FA_Level (Ent g, glm::vec3 to, float step, bool walls)
{
	QCPP_VM ();
	const glm::vec3 from = g->origin;
	to.z = from.z;
	bi::tracebox (from + glm::vec3 (0.0f, 0.0f, step), g->mins, g->maxs, to + glm::vec3 (0.0f, 0.0f, step), walls ? 1.0f : 0.0f, g);
	if (G->trace_fraction < 1.0f || G->trace_startsolid != 0.0f)
	{
		return false;
	}
	// (the floor at the end of it and half way there)
	constexpr float shares[] = {0.5f, 1.0f};
	for (const float share : shares)
	{
		const glm::vec3 at = from + (to - from) * share + glm::vec3 (0.0f, 0.0f, g->mins.z + step);
		bi::traceline (at, at - glm::vec3 (0.0f, 0.0f, step * 2.0f + 2.0f), 1.0f, g);
		if (G->trace_fraction >= 1.0f)
		{
			return false;
		}
	}
	return true;
}

bool VR_FA_Goes (Ent g, glm::vec3 way, float far, float at, bool charge)
{
	QCPP_VM ();
	constexpr float step = 18.0f;
	constexpr float kSlopeUp = 0.9f; // the floor's own up: the steepest it uses
	constexpr float kFoot = 24.0f; // units from one look at the floor to the next
	constexpr float kRise = 12.0f; // ... the most it goes up or down between
	constexpr float kEdge = 6.0f; // ... and the most of that its slope doesn't tell: no stairs, no edge
	constexpr float kFeetApart = 8.0f; // units to the left and to the right of its way it looks, in turn
	constexpr float kYours = 26.0f; // units your feet may be over or under the floor it ends on
	constexpr float kYoursRough = 42.0f; // ... you in a hole its grenades blew
	constexpr float kHigher = 12.0f; // units up it may end at most, a rough floor between
	constexpr float kRough = 0.5f; // the floor's own up, in a hole's sides
	constexpr int looks = 2; // at the floor, for each box moved on
	const glm::vec3 up (0.0f, 0.0f, step);
	// (its box on a slope touches with a corner: its middle is over the floor by `lies`)
	const glm::vec3 under = g->origin + glm::vec3 (0.0f, 0.0f, g->mins.z);
	bi::traceline (under + up * 0.1f, under - up, 1.0f, g);
	const float lies = under.z - G->trace_endpos.z;
	if (G->trace_fraction >= 1.0f || lies > qbi::max_ (kRise, g->maxs.x * 0.5f) || G->trace_plane_normal.z < kSlopeUp)
	{
		return false;
	}
	const float feet = g->mins.z - lies;
	const float yours = at >= 0.0f ? g->enemy->origin.z + g->enemy->mins.z : 0.0f;
	glm::vec3 from = g->origin;
	float gone = 0.0f;
	float side = kFeetApart;
	bool met = false;
	bool rough = false;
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
			const float stands = G->trace_plane_normal.z;
			if (G->trace_fraction >= 1.0f || G->trace_startsolid != 0.0f || stands < (charge ? kRough : kSlopeUp) ||
			    qbi::fabs (rise) > (charge ? step : kRise))
			{
				return false;
			}
			const glm::vec3 n = G->trace_plane_normal;
			const glm::vec3 moved = G->trace_endpos - was;
			const float tells = -0.5f * (qdot (Flat (slope), moved) / slope.z + qdot (Flat (n), moved) / n.z);
			if (qbi::fabs (moved.z - tells) > kEdge || stands < kSlopeUp)
			{
				if (!charge)
				{
					return false;
				}
				rough = true;
			}
			was = G->trace_endpos;
			slope = n;
			// (the floor under its middle)
			to.z += rise + qdot (Flat (n), Flat (foot - to)) / n.z;
			if (at >= 0.0f && !met && gone >= at)
			{
				met = true;
				if (qbi::fabs (to.z + feet - yours) > (rough ? kYoursRough : kYours))
				{
					return false;
				}
			}
		}
		bi::tracebox (from + up, g->mins, g->maxs, to + up, charge ? 1.0f : 0.0f, g);
		if (G->trace_fraction < 1.0f || G->trace_startsolid != 0.0f)
		{
			return false;
		}
		from = to;
	}
	// (a rough floor that ends higher, or lower than you in a hole: stairs)
	const float ends = from.z - g->origin.z;
	return !rough || (ends <= kHigher && ends >= -kYoursRough);
}

void VR_FA_Frame (Ent g)
{
	QCPP_VM ();
	if (qvr::vr_foeai_show.value != 0.0f)
	{
		ShowStance (g);
		return;
	}
	if (g->vr_fa_act != 0.0f || g->vr_fa_crouch != 0.0f)
	{
		if (g->health <= 0.0f || g->vr_knockdown != 0.0f || !g->enemy || qvr::vr_foeai.value <= 0.0f || g->vr_ag_tug_pl)
		{
			qc::VR_FA_End (g); // (down, or nobody to do it for)
		}
		else if (g->vr_ag_took_at > 0.0f && g->vr_fa_act == 0.0f)
		{
			qc::VR_FA_Stand (g); // (picking up a weapon)
		}
	}
	if (g->vr_fa_ev_at > 0.0f)
	{
		qc::VR_FA_EvadeWatch (g); // (a grenade or a rocket noticed: vr_foeai_evade.cpp)
	}
	switch ((int)g->vr_fa_act)
	{
		case foeai::roll:
		case foeai::sidestep:
			qc::VR_FA_EvadeFrame (g);
			break;
		case foeai::toCover:
		case foeai::inCover:
			qc::VR_FA_CoverFrame (g);
			break;
		case foeai::lunge:
		case foeai::runBy:
		case foeai::leap:
			qc::VR_FA_MeleeFrame (g);
			break;
		case foeai::charge:
			qc::VR_FA_ChargeFrame (g);
			break;
		default:
			break;
	}
	FollowEyes (g);
}

bool VR_FA_Step (Ent self, float d)
{
	QCPP_VM ();
	if (qvr::vr_foeai.value <= 0.0f || qvr::vr_foeai_show.value != 0.0f)
	{
		return false;
	}
	// (a blast coming goes before everything else but another way out of it)
	if (qc::VR_FA_EvadeStep (self, d) || qc::VR_FA_ChargeStep (self, d) || qc::VR_FA_MeleeStep (self, d) ||
	    qc::VR_FA_CoverStep (self, d))
	{
		return true;
	}
	return self->vr_fa_act == 0.0f && CrouchStep (self);
}

float VR_FA_CheckAttack (Ent self, float d)
{
	switch ((int)self->vr_fa_act)
	{
		case foeai::none:
			return qvr::vr_foeai.value > 0.0f ? qc::VR_FA_MeleeAttack (self, d) : -1.0f;
		case foeai::inCover:
			return qc::VR_FA_CoverAttack (self, d);
		default:
			return 0.0f; // (on its way: its manoeuvre strikes, or nothing does)
	}
}

bool VR_FA_Reload (Ent self)
{
	return qvr::vr_foeai.value > 0.0f && qc::VR_FA_CoverReload (self);
}

} // namespace qc
