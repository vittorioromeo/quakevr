// vr_leanaim.cpp -- the game code of QuakeC's vr_leanaim.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt.h"
#include "decls/weapons.h"
#include "gview/vr_leanaim.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
} // namespace qb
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
	// if(i == 2)
	if (i == 2.0f)
	{
		// return 6;
		return 6.0f;
	}
	// if(i <= 1)
	if (i <= 1.0f)
	{
		// return 3;
		return 3.0f;
	}
	// return i <= 4 ? 2 : 1;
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
	float seen, total, bestw, share, i, ternary_77518, w, ternary_77520;
	glm::vec3 q, ternary, p, v0;
	// float seen = 0;
	seen = 0.0f;
	// float total = 0;
	total = 0.0f;
	// float bestw = 0;
	bestw = 0.0f;
	// float share = cvar_hget(cvarh_vr_qc_scan_share);
	share = qbi::cvar_hget (G->cvarh_vr_qc_scan_share);
	// for(float i = 0; i < VR_LEAN_POINTS; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->AID_PLASMA_))
			break;
		// vector q = (i > 0 && share == 2) ? playerbodypoint(t, i + 16) : '0 0 0';
		if ((i > 0.0f) && (share == 2.0f))
		{
			v0 = bi::playerbodypoint (t, i + 16.0f);
			ternary = v0;
		}
		else
		{
			ternary = glm::vec3 (0.0f, 0.0f, 0.0f);
		}
		q = ternary;
		// vector p = playerbodypoint(t, (i > 0 && share == 1) ? i + 16 : i);
		if ((i > 0.0f) && (share == 1.0f))
		{
			ternary_77518 = i + 16.0f;
		}
		else
		{
			ternary_77518 = i;
		}
		p = bi::playerbodypoint (t, ternary_77518);
		// if(i > 0 && share == 2)
		if ((i > 0.0f) && (share == 2.0f))
		{
			// VR_ScanShare_Check(q != p);
			qc::VR_ScanShare_Check (float (qvne (q, p)));
		}
		// if(p == '0 0 0')
		if (qveq (p, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			// return 0;
			return 0.0f;
		}
		// float w = VR_Lean_Weight(i);
		w = qc::VR_Lean_Weight (i);
		// total = total + w;
		total = total + w;
		// traceline(eye, p, TRUE, m);
		bi::traceline (eye, p, G->TRUE_, m);
		// if(trace_fraction == 1 && !trace_startsolid)
		if ((G->trace_fraction == 1.0f) && (!G->trace_startsolid))
		{
			// seen = seen + w;
			seen = seen + w;
			// if(w > bestw)
			if (w > bestw)
			{
				// bestw = w;
				bestw = w;
				// vr_lean_best = p;
				G->vr_lean_best = p;
			}
			// }
		}
		i = i + 1.0f;
	}
	// return total > 0 ? seen / total : 0;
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
	float t1 = F (77998); // (read before written on a path: the VM's slot)
	float expo, t0;
	// if(!cvar_hget(cvarh_vr_monster_lean) || !(self.flags & FL_MONSTER) || client.classname != "player" ||
	t0 = !qbi::cvar_hget (G->cvarh_vr_monster_lean);
	if (!QI (t0))
	{
		t1 = !(float)((int)self->flags & (int)G->FL_MONSTER_);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = QCPP_SNE (E (client)->classname, qstr::player);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// client.health <= 0 || vlen(client.origin - self.origin) > VR_LEAN_RANGE)
		t1 = E (client)->health <= 0.0f;
	}
	if ((t0 || t1) || qbi::vlen (E (client)->origin - self->origin) > G->VR_LEAN_RANGE_)
	{
		// return FALSE;
		return 0.0f;
	}
	// float expo = VR_Lean_Scan(self, client, spot1);
	expo = qc::VR_Lean_Scan (self, client, spot1);
	// if(expo <= 0)
	if (expo <= 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(time - self.vr_lean_seen > VR_LEAN_GAP)
	if ((G->time - self->vr_lean_seen) > G->TRUE_)
	{
		// self.vr_lean_since = time; // (a new exposure)
		self.set (&qfields::vr_lean_since, G->time);
	}
	// self.vr_lean_seen = time;
	self.set (&qfields::vr_lean_seen, G->time);
	// self.vr_lean_expo = expo;
	self.set (&qfields::vr_lean_expo, expo);
	// return time - self.vr_lean_since >= cvar_hget(cvarh_vr_monster_lean_react);
	t0 = G->time - self->vr_lean_since;
	t0 = t0 >= qbi::cvar_hget (G->cvarh_vr_monster_lean_react);
	return t0;
}

// vr_leanaim.qc:101
float VR_Lean_Clear (Ent self, Ent targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Lean_Clear);
	float t1 = F (77501); // (read before written on a path: the VM's slot)
	int t0;
	// return targ == self.enemy && self.vr_lean_seen == time && time - self.vr_lean_since >= cvar_hget(cvarh_vr_monster_lean_react);
	t0 = QI (targ == self->enemy);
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
	// if(!cvar_hget(cvarh_vr_monster_lean) || time - m.vr_lean_seen > VR_LEAN_GAP)
	if (!qbi::cvar_hget (G->cvarh_vr_monster_lean) || (G->time - E (m)->vr_lean_seen) > G->TRUE_)
	{
		// return 0;
		return 0.0f;
	}
	// return max(0, cvar_hget(cvarh_vr_monster_lean_spread)) * (1 - 0.5 * m.vr_lean_expo);
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_monster_lean_spread);
	F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
	return F (OFS_RETURN) * (1.0f - (0.5f * E (m)->vr_lean_expo));
}

// vr_leanaim.qc:120
glm::vec3 VR_Lean_Aim (Ent m, glm::vec3 dir, float lobbed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Lean_Aim);
	float expo, s, len, flat, tf, t9, t10;
	int t;
	glm::vec3 eye, to, right, ternary, up, v0, v1;
	// entity t = m.enemy;
	t = E (m)->enemy.ofs ();
	// if(!cvar_hget(cvarh_vr_monster_lean) || !t || t.classname != "player" || time - m.vr_lean_seen > VR_LEAN_GAP ||
	t9 = !qbi::cvar_hget (G->cvarh_vr_monster_lean);
	t10 = QCPP_ENOT (t);
	t9 = t9 || t10;
	if (!QI (t9))
	{
		t10 = QCPP_SNE (E (t)->classname, qstr::player);
	}
	t9 = t9 || t10;
	if (!QI (t9))
	{
		t10 = (G->time - E (m)->vr_lean_seen) > G->TRUE_;
	}
	t9 = t9 || t10;
	if (!QI (t9))
	{
		// m.vr_ai_gate > 0)
		t10 = E (m)->vr_ai_gate > 0.0f;
	}
	if (t9 || t10)
	{
		// return dir;
		return dir;
	}
	// vector eye = m.origin + m.view_ofs;
	eye = E (m)->origin + E (m)->view_ofs;
	// traceline(eye, t.origin + t.view_ofs, TRUE, m);
	bi::traceline (eye, E (t)->origin + E (t)->view_ofs, G->TRUE_, m);
	// if(trace_fraction == 1)
	if (G->trace_fraction == 1.0f)
	{
		// return dir; // (out in the open now: as aimed)
		return dir;
	}
	// float expo = VR_Lean_Scan(m, t, eye);
	expo = qc::VR_Lean_Scan (m, Ent (t), eye);
	// if(expo <= 0)
	if (expo <= 0.0f)
	{
		// return dir;
		return dir;
	}
	// m.vr_lean_expo = expo;
	m.set (&qfields::vr_lean_expo, expo);
	// vr_lean_reaims = vr_lean_reaims + 1;
	G->vr_lean_reaims = G->vr_lean_reaims + 1.0f;
	// vector to = normalize(vr_lean_best - eye);
	to = qbi::normalize (G->vr_lean_best - eye);
	// float s = VR_Lean_Spread(m);
	s = qc::VR_Lean_Spread (m);
	// if(s > 0)
	if (s > 0.0f)
	{
		// right_x = to_y;
		right.x = to.y;
		// right_y = -to_x;
		right.y = 0.0f - to.x;
		// right_z = 0;
		right.z = 0.0f;
		// right = vlen(right) > 0.0001 ? normalize(right) : '0 1 0';
		t9 = qbi::vlen (right) > 9.99999975e-05f;
		if (QI (t9))
		{
			v0 = qbi::normalize (right);
			ternary = v0;
		}
		else
		{
			ternary = glm::vec3 (0.0f, 1.0f, 0.0f);
		}
		right = ternary;
		// up_x = right_y * to_z;
		up.x = right.y * to.z;
		// up_y = -right_x * to_z;
		up.y = (0.0f - right.x) * to.z;
		// up_z = right_x * to_y - right_y * to_x;
		up.z = (right.x * to.y) - (right.y * to.x);
		// to = normalize(to + right * crandom() * s + up * crandom() * s);
		v0 = right * qc::crandom ();
		v0 = to + (v0 * s);
		v1 = up * qc::crandom ();
		to = qbi::normalize (v0 + (v1 * s));
	}
	// float len = vlen(dir);
	len = qbi::vlen (dir);
	// if(lobbed)
	if (lobbed != 0.0f)
	{
		// float flat = sqrt(dir_x * dir_x + dir_y * dir_y);
		flat = qbi::sqrt ((dir.x * dir.x) + (dir.y * dir.y));
		// float tf = sqrt(to_x * to_x + to_y * to_y);
		tf = qbi::sqrt ((to.x * to.x) + (to.y * to.y));
		// if(tf > 0.0001)
		if (tf > 9.99999975e-05f)
		{
			// dir_x = to_x / tf * flat;
			dir.x = (to.x / tf) * flat;
			// dir_y = to_y / tf * flat;
			dir.y = (to.y / tf) * flat;
		}
		// return dir;
		return dir;
	}
	// return to * len;
	return to * len;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Lean_Weight ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Lean_Weight (F (OFS_PARM0));
}
void VR_Lean_Scan ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Lean_Scan (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), QV (OFS_PARM2));
}
void VR_Lean_Sight ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Lean_Sight (game::self (), Ent (I (OFS_PARM0)), QV (OFS_PARM1));
}
void VR_Lean_Clear ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Lean_Clear (game::self (), Ent (I (OFS_PARM0)));
}
void VR_Lean_Spread ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Lean_Spread (Ent (I (OFS_PARM0)));
}
void VR_Lean_Aim ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Lean_Aim (Ent (I (OFS_PARM0)), QV (OFS_PARM1), F (OFS_PARM2));
	QSETV (OFS_RETURN, r);
}
} // namespace qct
