// vr_leanaim.cpp -- the game code of QuakeC's vr_leanaim.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt.h"
#include "decls/weapons.h"
#include "gview/vr_leanaim.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Lean_Weight = 606;
constexpr int VR_Lean_Scan = 607;
constexpr int VR_Lean_Sight = 608;
constexpr int VR_Lean_Clear = 609;
constexpr int VR_Lean_Spread = 610;
constexpr int VR_Lean_Aim = 611;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm player {53483}; // "player"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_leanaim.qc:26
float VR_Lean_Weight (float i)
{
	const FnFrame frame (fnum::VR_Lean_Weight);
	float ternary;
	if (i == 2.0f)
	{
		return 6.0f;
	}
	if (i <= 1.0f)
	{
		return 3.0f;
	}
	if (i <= 4.0f)
	{
		ternary = 2.0f;
		return ternary;
	}
	ternary = 1.0f;
	return ternary;
}

// vr_leanaim.qc:41
float VR_Lean_Scan (Ent m, Ent t, glm::vec3 eye)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Lean_Scan);
	float ternary_77518, ternary_77520;
	float seen = 0.0f;
	float total = 0.0f;
	float bestw = 0.0f;
	float share = qbi::cvar_hget (G->cvarh_vr_qc_scan_share);
	float i = 0.0f;
	while (frame.turn () && (i < qk::VR_LEAN_POINTS))
	{
		// vector p = playerbodypoint(t, (i > 0 && share) ? i + 16 : i);
		if ((i > 0.0f) && (share != 0.0f))
		{
			ternary_77518 = i + 16.0f;
		}
		else
		{
			ternary_77518 = i;
		}
		glm::vec3 p = bi::playerbodypoint (t, ternary_77518);
		if (qveq (p, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			return 0.0f;
		}
		float w = qc::VR_Lean_Weight (i);
		total = total + w;
		bi::traceline (eye, p, 1.0f, m);
		if ((G->trace_fraction == 1.0f) && (!G->trace_startsolid))
		{
			seen = seen + w;
			if (w > bestw)
			{
				bestw = w;
				G->vr_lean_best = p;
			}
		}
		i = i + 1.0f;
	}
	if (total > 0.0f)
	{
		ternary_77520 = seen / total;
		return ternary_77520;
	}
	ternary_77520 = 0.0f;
	return ternary_77520;
}

// vr_leanaim.qc:79
float VR_Lean_Sight (Ent self, Ent client, glm::vec3 spot1)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Lean_Sight);
	if ((!qbi::cvar_hget (G->cvarh_vr_monster_lean) || !(float)((int)self->flags & (int)qk::FL_MONSTER) ||
	     QCPP_SNE (E (client)->classname, qstr::player) || (E (client)->health <= 0.0f)) ||
	    qbi::vlen (E (client)->origin - self->origin) > qk::VR_LEAN_RANGE)
	{
		return 0.0f;
	}
	float expo = qc::VR_Lean_Scan (self, client, spot1);
	if (expo <= 0.0f)
	{
		return 0.0f;
	}
	if ((G->time - self->vr_lean_seen) > qk::VR_LEAN_GAP)
	{
		// (a new exposure)
		self.set (&qfields::vr_lean_since, G->time);
	}
	self.set (&qfields::vr_lean_seen, G->time);
	self.set (&qfields::vr_lean_expo, expo);
	return float ((G->time - self->vr_lean_since) >= qbi::cvar_hget (G->cvarh_vr_monster_lean_react));
}

// vr_leanaim.qc:101
float VR_Lean_Clear (Ent self, Ent targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Lean_Clear);
	float t1 = F (77501); // (read before written on a path: the VM's slot)
	int t0 = QI (targ == self->enemy);
	if (t0)
	{
		t1 = self->vr_lean_seen == G->time;
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		t1 = G->time - self->vr_lean_since;
		t1 = t1 >= qbi::cvar_hget (G->cvarh_vr_monster_lean_react);
	}
	return QF (t0) && t1;
}

// vr_leanaim.qc:107
float VR_Lean_Spread (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Lean_Spread);
	if (!qbi::cvar_hget (G->cvarh_vr_monster_lean) || (G->time - E (m)->vr_lean_seen) > qk::VR_LEAN_GAP)
	{
		return 0.0f;
	}
	return qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_monster_lean_spread)) * (1.0f - (0.5f * E (m)->vr_lean_expo));
}

// vr_leanaim.qc:120
glm::vec3 VR_Lean_Aim (Ent m, glm::vec3 dir, float lobbed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Lean_Aim);
	glm::vec3 right, up;
	int t = E (m)->enemy.ofs ();
	if (!qbi::cvar_hget (G->cvarh_vr_monster_lean) || QCPP_ENOT (t) || QCPP_SNE (E (t)->classname, qstr::player) ||
	    ((G->time - E (m)->vr_lean_seen) > qk::VR_LEAN_GAP) || (E (m)->vr_ai_gate > 0.0f))
	{
		return dir;
	}
	glm::vec3 eye = E (m)->origin + E (m)->view_ofs;
	bi::traceline (eye, E (t)->origin + E (t)->view_ofs, 1.0f, m);
	if (G->trace_fraction == 1.0f)
	{
		// (out in the open now: as aimed)
		return dir;
	}
	float expo = qc::VR_Lean_Scan (m, Ent (t), eye);
	if (expo <= 0.0f)
	{
		return dir;
	}
	m.set (&qfields::vr_lean_expo, expo);
	G->vr_lean_reaims = G->vr_lean_reaims + 1.0f;
	glm::vec3 to = qbi::normalize (G->vr_lean_best - eye);
	float s = qc::VR_Lean_Spread (m);
	if (s > 0.0f)
	{
		right.x = to.y;
		right.y = 0.0f - to.x;
		right.z = 0.0f;
		right = qbi::vlen (right) > 9.99999975e-05f ? qbi::normalize (right) : glm::vec3 (0.0f, 1.0f, 0.0f);
		up.x = right.y * to.z;
		up.y = (0.0f - right.x) * to.z;
		up.z = (right.x * to.y) - (right.y * to.x);
		glm::vec3 v0 = right * qc::crandom ();
		v0 = to + (v0 * s);
		glm::vec3 v1 = up * qc::crandom ();
		to = qbi::normalize (v0 + (v1 * s));
	}
	float len = qbi::vlen (dir);
	if (lobbed != 0.0f)
	{
		float flat = qbi::sqrt ((dir.x * dir.x) + (dir.y * dir.y));
		float tf = qbi::sqrt ((to.x * to.x) + (to.y * to.y));
		if (tf > 9.99999975e-05f)
		{
			dir.x = (to.x / tf) * flat;
			dir.y = (to.y / tf) * flat;
		}
		return dir;
	}
	return to * len;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
