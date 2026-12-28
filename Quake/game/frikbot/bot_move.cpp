// bot_move.cpp -- the game code of QuakeC's frikbot/bot_move.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/frikbot.h"
#include "gview/frikbot/bot_move.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int b_angle_y = 2997;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int bot_jump = 9601;
constexpr int bot_can_rj = 9602;
constexpr int frik_recognize_plat = 9603;
constexpr int frik_KeysForDir = 9604;
constexpr int frik_obstructed = 9605;
constexpr int frik_obstacles = 9606;
constexpr int frik_dodge_obstruction = 9607;
constexpr int frik_movetogoal = 9608;
constexpr int frik_walkmove = 9609;
constexpr int frik_bot_roam = 9610;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm waypoint {64006}; // "waypoint"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// frikbot/bot_move.qc:46
void bot_jump (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_jump);
	self.set (&qfields::button2, 1.0f);
}

// frikbot/bot_move.qc:52
float bot_can_rj (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_can_rj);
	if (E (e)->b_skill == 0.0f)
	{
		return 0.0f;
	}
	if ((float)((int)E (e)->items & (int)4194304.0f) != 0.0f)
	{
		return 0.0f;
	}
	if (!((float)((int)E (e)->items & (int)32.0f) && (E (e)->ammo_rockets > 0.0f)))
	{
		return 0.0f;
	}
	if ((float)((int)E (e)->items & (int)1048576.0f) != 0.0f)
	{
		return 1.0f;
	}
	if (E (e)->health > 50.0f)
	{
		return 1.0f;
	}
	return 0.0f;
}

// frikbot/bot_move.qc:81
float frik_recognize_plat (Ent self, float flag)
{
	QCPP_VM ();
	const FnFrame frame (fnum::frik_recognize_plat);
	if (QCPP_SNE (self->classname, qstr::waypoint) && !(float)((int)self->flags & (int)qk::FL_ONGROUND))
	{
		return 0.0f;
	}
	bi::traceline (self->origin, self->origin - glm::vec3 (0.0f, 0.0f, 64.0f), 1.0f, self);
	if (G->trace_ent != G->world)
	{
		// afect bot movement too
		if (flag != 0.0f)
		{
			if ((float)((int)self->keys & (int)qk::KEY_MOVEUP) != 0.0f)
			{
				if (!(E (G->trace_ent)->velocity.z > 0.0f))
				{
					return 1.0f;
				}
				// 960 is all view keys
				self.set (&qfields::keys, (float)((int)self->keys & (int)960.0f));
				return 1.0f;
			}
			if ((float)((int)self->keys & (int)qk::KEY_MOVEDOWN) != 0.0f)
			{
				if (E (G->trace_ent)->velocity.z < 0.0f)
				{
					self.set (&qfields::keys, (float)((int)self->keys & (int)960.0f));
				}
			}
		}
		return 1.0f;
	}
	return 0.0f;
}

// frikbot/bot_move.qc:107
float frik_KeysForDir (Ent self, glm::vec3 sdir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::frik_KeysForDir);
	float outkeys = 0.0f;
	if (sdir.x || sdir.y)
	{
		glm::vec3 keydir = bi::vectoangles (sdir);
		float tang = qc::angcomp (keydir.y, self->v_angle.y);
		if ((tang <= 150.0f) && (tang >= 30.0f))
		{
			outkeys = outkeys + qk::KEY_MOVELEFT;
		}
		else if ((tang >= -150.0f) && (tang <= -30.0f))
		{
			outkeys = outkeys + qk::KEY_MOVERIGHT;
		}
		if (qbi::fabs (tang) <= 60.0f)
		{
			outkeys = outkeys + qk::KEY_MOVEFORWARD;
		}
		else
		{
			if (qbi::fabs (tang) >= 120.0f)
			{
				outkeys = outkeys + qk::KEY_MOVEBACK;
			}
		}
	}
	if (sdir.z > 0.0f)
	{
		outkeys = outkeys + qk::KEY_MOVEUP;
		return outkeys;
	}
	if (sdir.z < 0.0f)
	{
		outkeys = outkeys + qk::KEY_MOVEDOWN;
	}
	return outkeys;
}

// frikbot/bot_move.qc:150
void frik_obstructed (Ent self, glm::vec3 whichway, float danger)
{
	QCPP_VM ();
	const FnFrame frame (fnum::frik_obstructed);
	float dist;
	glm::vec3 disway = glm::vec3 (0.0f, 0.0f, 0.0f);
	if ((float)((int)self->b_aiflags & (int)qk::AI_BLIND) != 0.0f)
	{
		return;
	}
	glm::vec3 org = qc::realorigin (self->target1);
	if (danger != 0.0f)
	{
		self.set (&qfields::b_aiflags, (float)((int)self->b_aiflags | (int)qk::AI_DANGER));
		self.set (&qfields::keys, qc::frik_KeysForDir (self, glm::vec3 (0.0f, 0.0f, 0.0f) - whichway));
	}
	if ((float)((int)self->b_aiflags & (int)qk::AI_PRECISION) != 0.0f)
	{
		return;
	}
	if (self->target1)
	{
		if ((float)((int)self->b_aiflags & (int)qk::AI_OBSTRUCTED) != 0.0f)
		{
			if (!QI ((float)((int)self->b_aiflags & (int)qk::AI_DANGER)))
			{
				self.set (&qfields::b_aiflags, self->b_aiflags - qk::AI_OBSTRUCTED);
				return;
			}
			if (!QI (danger))
			{
				return;
			}
		}
		self.set (&qfields::obs_dir, whichway);
		disway.x = whichway.y * -1.0f;
		disway.y = whichway.x;
		dist = qbi::vlen (org - (self->origin + disway));
		disway.x = whichway.y;
		disway.y = whichway.x * -1.0f;
		self.set (&qfields::wallhug, float (qbi::vlen (org - (self->origin + disway)) > dist));
		self.set (&qfields::b_aiflags, (float)((int)self->b_aiflags | (int)qk::AI_OBSTRUCTED));
		return;
	}
	disway.x = whichway.y * -1.0f;
	disway.y = whichway.x;
	dist = qbi::vlen (disway - self->obs_dir);
	disway.x = whichway.y;
	disway.y = whichway.x * -1.0f;
	self.set (&qfields::wallhug, float (qbi::vlen (disway - self->obs_dir) < dist));
	self.set (&qfields::obs_dir, whichway);
	self.set (&qfields::b_aiflags, (float)((int)self->b_aiflags | (int)qk::AI_OBSTRUCTED));
}

// frikbot/bot_move.qc:218
void frik_obstacles (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::frik_obstacles);
	float conts;
	if (!QI ((float)((int)self->flags & (int)qk::FL_ONGROUND)))
	{
		return;
	}
	glm::vec3 ang = qbi::normalize (self->velocity);
	ang.z = 0.0f;
	// ahem
	glm::vec3 start = self->origin + (ang * 32.0f);
	start.z = self->origin.z + self->maxs.z;
	glm::vec3 stop = start;
	stop.z = self->origin.z + self->mins.z;
	bi::traceline (start, stop - glm::vec3 (0.0f, 0.0f, 256.0f), 1.0f, self);
	if (G->trace_allsolid || G->trace_startsolid)
	{
		return;
	}
	float hgt = G->trace_endpos.z - stop.z;
	if (hgt < 0.0f)
	{
		conts = bi::pointcontents (G->trace_endpos + glm::vec3 (0.0f, 0.0f, 4.0f));
		if ((G->trace_fraction == 1.0f) && (conts == qk::CONTENT_EMPTY))
		{
			bi::traceline (G->trace_endpos, G->trace_endpos - glm::vec3 (0.0f, 0.0f, 1024.0f), 1.0f, self);
			conts = bi::pointcontents (G->trace_endpos + glm::vec3 (0.0f, 0.0f, 4.0f));
		}
		if (conts < qk::CONTENT_WATER)
		{
			self.set (&qfields::b_aiflags, self->b_aiflags - (float)((int)self->b_aiflags & (int)qk::AI_BLIND));
			qc::frik_obstructed (self, ang, 1.0f);
			return;
		}
	}
	if ((float)((int)self->b_aiflags & (int)qk::AI_BLIND) != 0.0f)
	{
		return;
	}
	if (hgt > 18.0f)
	{
		qc::bot_jump (self);
		return;
	}
	if (hgt >= 0.0f)
	{
		return;
	}
	conts = bi::pointcontents (G->trace_endpos + glm::vec3 (0.0f, 0.0f, 4.0f));
	start = stop - glm::vec3 (0.0f, 0.0f, 8.0f);
	stop = start + (ang * 256.0f);
	bi::traceline (start, stop, 1.0f, self);
	float test = qbi::vlen (G->trace_endpos - start);
	if (test <= 20.0f)
	{
		// it's a walkable gap, do nothing
		return;
	}
	ang.x = self->velocity.y * -1.0f;
	ang.y = self->velocity.x;
	ang = qbi::normalize (ang);
	bi::traceline (start - (ang * 10.0f), start + (ang * 10.0f), 1.0f, self);
	if ((G->trace_fraction != 1.0f) || G->trace_startsolid)
	{
		// gap is only 20 wide, walkable
		return;
	}
	ang = self->velocity;
	ang.z = 0.0f;
	// dist = ((540 / sv_gravity) * vlen(ang))/* + 32./;
	float dist = (540.0f / G->sv_gravity) * qbi::vlen (ang);
	// I can't make it
	if (test > dist)
	{
		// bad stuff down dare
		if (conts < -3.0f)
		{
			qc::frik_obstructed (self, ang, 1.0f);
			return;
		}
		if (self->target1)
		{
			stop = qc::realorigin (self->target1);
			if ((stop.z - self->origin.z) < -32.0f)
			{
				// safe to fall
				return;
			}
		}
		qc::frik_obstructed (self, ang, 0.0f);
		return;
	}
	ang = qbi::normalize (ang);
	bi::traceline (self->origin, self->origin + (ang * (test + 20.0f)), 1.0f, self);
	if (G->trace_fraction != 1.0f)
	{
		// bad stuff down dare
		if (conts < -3.0f)
		{
			qc::frik_obstructed (self, ang, 1.0f);
			return;
		}
		if (self->target1)
		{
			stop = qc::realorigin (self->target1);
			if ((stop.z - self->origin.z) < -32.0f)
			{
				// safe to fall
				return;
			}
		}
		qc::frik_obstructed (self, ang, 0.0f);
		return;
	}
	if (self->target1)
	{
		test = qbi::vlen (E (self->target1)->origin - (ang + self->origin));
		if (test > qbi::vlen (E (self->target1)->origin - self->origin))
		{
			// bad stuff down dare
			if (conts < -3.0f)
			{
				qc::frik_obstructed (self, ang, 1.0f);
				return;
			}
			qc::frik_obstructed (self, ang, 0.0f);
			return;
		}
	}
	if (hgt < -18.0f)
	{
		// bad stuff down dare
		if (conts < -3.0f)
		{
			qc::frik_obstructed (self, ang, 1.0f);
			return;
		}
		if (self->target1)
		{
			stop = qc::realorigin (self->target1);
			if ((stop.z - self->origin.z) < -32.0f)
			{
				// safe to fall
				return;
			}
		}
		qc::bot_jump (self);
	}
}

// frikbot/bot_move.qc:379
void frik_dodge_obstruction (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::frik_dodge_obstruction);
	glm::vec3 way = QV (77499); // (read before written on a path: the VM's slot)
	if (!QI ((float)((int)self->b_aiflags & (int)qk::AI_OBSTRUCTED)))
	{
		return;
	}
	// if((self.b_aiflags & (AI_BLIND | AI_PRECISION)) || !(self.flags & FL_ONGROUND))
	if ((float)((int)self->b_aiflags & (int)160.0f) || !(float)((int)self->flags & (int)qk::FL_ONGROUND))
	{
		self.set (&qfields::b_aiflags, self->b_aiflags - qk::AI_OBSTRUCTED);
		return;
	}
	float oflags = self->flags;
	glm::vec3 org = self->origin;
	float yaw = bi::vectoyaw (self->obs_dir);
	if (bi::walkmove (yaw, 32.0f) != 0.0f)
	{
		self.set (&qfields::b_aiflags, self->b_aiflags - qk::AI_OBSTRUCTED);
	}
	else
	{
		if ((float)((int)self->b_aiflags & (int)qk::AI_DANGER) != 0.0f)
		{
			way = glm::vec3 (0.0f, 0.0f, 0.0f) - self->obs_dir;
		}
		else if (self->wallhug != 0.0f)
		{
			way.x = self->obs_dir.y * -1.0f;
			way.y = self->obs_dir.x;
		}
		else
		{
			way.x = self->obs_dir.y;
			way.y = self->obs_dir.x * -1.0f;
		}
		float t0 = (float)((int)self->keys & (int)960.0f);
		self.set (&qfields::keys, t0 + qc::frik_KeysForDir (self, way));
	}
	bi::setorigin (self, org); // (player11: its box too: walkmove left it up to 32 units off, and others walked into it)
	self.set (&qfields::flags, oflags);
}

// frikbot/bot_move.qc:437
void frik_movetogoal (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::frik_movetogoal);
	if (self->target1 == G->world)
	{
		bi::makeforward (self->v_angle);
		qc::frik_walkmove (self, G->v_forward);
		return;
	}
	QSETV (OFS_RETURN, qc::realorigin (self->target1));
	glm::vec3 way = QV (OFS_RETURN) - self->origin;
	if (qbi::vlen (way) < 25.0f)
	{
		self.set (&qfields::keys, (float)((int)self->keys & (int)960.0f));
		return;
	}
	way = qbi::normalize (way);
	int t0 = QI ((float)((int)self->keys & (int)960.0f));
	t0 = QI (QF (t0) + qc::frik_KeysForDir (self, way));
	self.set (&qfields::keys, QF (t0));
	qc::frik_dodge_obstruction (self);
	qc::frik_recognize_plat (self, 1.0f);
	if ((float)((int)self->b_aiflags & (int)qk::AI_PRECISION) != 0.0f)
	{
		float g_ = qc::angcomp (self->v_angle.x, self->b_angle.x);
		if (qbi::fabs (g_) > 10.0f)
		{
			self.set (&qfields::keys, (float)((int)self->keys & (int)960.0f));
		}
		g_ = qc::angcomp (self->v_angle.y, self->b_angle.y);
		if (qbi::fabs (g_) > 10.0f)
		{
			self.set (&qfields::keys, (float)((int)self->keys & (int)960.0f));
		}
	}
}

// frikbot/bot_move.qc:479
float frik_walkmove (Ent self, glm::vec3 weird)
{
	QCPP_VM ();
	const FnFrame frame (fnum::frik_walkmove);
	float t0 = (float)((int)self->keys & (int)960.0f);
	self.set (&qfields::keys, t0 + qc::frik_KeysForDir (self, weird));
	qc::frik_dodge_obstruction (self);
	qc::frik_recognize_plat (self, 1.0f);
	if ((float)((int)self->b_aiflags & (int)qk::AI_OBSTRUCTED) != 0.0f)
	{
		return 0.0f;
	}
	return 1.0f;
}

// frikbot/bot_move.qc:508
void frik_bot_roam (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::frik_bot_roam);
	float loopcount = 26.0f;
	float flag = 0.0f;
	while (frame.turn () && (loopcount > 0.0f) && (!flag))
	{
		loopcount = loopcount - 1.0f;
		glm::vec3 org = self->origin + self->view_ofs;
		glm::vec3 ang = self->angles;
		float t0 = ang.y - 90.0f;
		float t4 = qbi::random () * 180.0f;
		ang.y = bi::anglemod (t0 + t4);
		// avoid upward sloping
		ang.x = 0.0f;
		bi::makeforward (ang);
		bi::traceline (org, org + (G->v_forward * 2300.0f), 1.0f, self);
		if (!(G->trace_fraction != 1.0f))
			continue;
		glm::vec3 org1 = G->trace_endpos;
		ang = qbi::normalize (G->trace_plane_normal);
		// avoid upward sloping
		ang.z = 0.0f;
		bi::traceline (org1, org1 + (ang * 2300.0f), 1.0f, self);
		t0 = G->trace_fraction != 1.0f;
		if (QI (t0))
		{
			t4 = qbi::vlen (G->trace_endpos - org1) >= 64.0f;
		}
		if (!(t0 && t4))
			continue;
		org = G->trace_endpos;
		bi::traceline (org, self->origin + self->view_ofs, 1.0f, self);
		if (!(G->trace_fraction != 1.0f))
			continue;
		float dist = qbi::vlen (org1 - org) / 2.0f;
		org = org1 + (ang * dist);
		bi::traceline (org, org - glm::vec3 (0.0f, 0.0f, 48.0f), 1.0f, self);
		if (!(G->trace_fraction != 1.0f))
			continue;
		qc::SpawnTempWaypoint (self, org);
		flag = 1.0f;
	}
	QSETF (self, fld::b_angle_y, 436638, self->v_angle.y + 10.0f);
	qc::frik_walkmove (self, G->v_forward);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
