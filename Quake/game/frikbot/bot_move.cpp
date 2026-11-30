// bot_move.cpp -- the game code of QuakeC's frikbot/bot_move.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/frikbot.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int button2 = 67;
constexpr int keys = 2963;
constexpr int b_aiflags = 2976;
constexpr int obs_dir = 3005;
constexpr int wallhug = 2962;
constexpr int origin = 10;
constexpr int flags = 76;
constexpr int b_angle_y = 2997;
} // namespace fld
namespace qb
{
constexpr int traceline = 15;
constexpr int vectoangles = 44;
constexpr int pointcontents = 36;
constexpr int vectoyaw = 12;
constexpr int walkmove = 29;
constexpr int makeforward = 200;
constexpr int anglemod = 283;
} // namespace qb
} // namespace

namespace qc
{

// frikbot/bot_move.qc:46
void bot_jump ()
{
	QCPP_ENTERF(9601, 3);
	// self.button2 = TRUE;
	QSETF(G->self, fld::button2, 436003, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_move.qc:52
float bot_can_rj (int e)
{
	QCPP_ENTERF(9602, 3);
	float t0, t1;
	// if(e.b_skill == 0)
	if (E(e)->b_skill == 0.0f)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// if(e.items & 4194304)
	if ((float)((int)E(e)->items & (int)4194304.0f) != 0.0f)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// if(!((e.items & 32) && (e.ammo_rockets > 0)))
	t0 = (float)((int)E(e)->items & (int)32.0f);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(e)->ammo_rockets > 0.0f;
	}
	if (!(t0 && t1))
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// if(e.items & 1048576)
	if ((float)((int)E(e)->items & (int)1048576.0f) != 0.0f)
	{
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// if(e.health > 50)
	if (E(e)->health > 50.0f)
	{
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// return FALSE;
	return QRET(0.0f);
}

// frikbot/bot_move.qc:81
float frik_recognize_plat (float flag)
{
	QCPP_ENTERF(9603, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	int t0;
	// if((self.classname != "waypoint") && !(self.flags & FL_ONGROUND))
	t0 = QI(QCPP_SNE(E(G->self)->classname, QSTR(64006, "waypoint")));
	if (t0)
	{
		t1 = !(float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
	}
	if (QF(t0) && t1)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// traceline(self.origin, self.origin - '0 0 64', TRUE, self);
	QBUILTIN(qb::traceline, E(G->self)->origin, E(G->self)->origin - glm::vec3(0.0f, 0.0f, 64.0f), G->TRUE_, G->self);
	// if(trace_ent != world)
	if (G->trace_ent != G->world)
	{
		// if(flag) // afect bot movement too
		if (flag != 0.0f)
		{
			// if(self.keys & KEY_MOVEUP)
			if ((float)((int)E(G->self)->keys & (int)G->TRUE_) != 0.0f)
			{
				// if(trace_ent.velocity_z > 0)
				if (!(E(G->trace_ent)->velocity.z > 0.0f)) goto s436077;
				// self.keys = self.keys & 960; // 960 is all view keys
				QSETF(G->self, fld::keys, 436063, (float)((int)E(G->self)->keys & (int)960.0f));
				// return TRUE;
				return QRET(G->TRUE_);
			}
			// else if(self.keys & KEY_MOVEDOWN)
			if ((float)((int)E(G->self)->keys & (int)G->VR_ATT_DAGGER_) != 0.0f)
			{
				// if(trace_ent.velocity_z < 0)
				if (E(G->trace_ent)->velocity.z < 0.0f)
				{
					// self.keys = self.keys & 960;
					QSETF(G->self, fld::keys, 436075, (float)((int)E(G->self)->keys & (int)960.0f));
				}
				// return TRUE;
			}
		}
s436077:
		return QRET(G->TRUE_);
	}
	// return FALSE;
	return QRET(0.0f);
}

// frikbot/bot_move.qc:107
float frik_KeysForDir (glm::vec3 sdir)
{
	QCPP_ENTERF(9604, 4);
	float outkeys, tang;
	glm::vec3 keydir;
	bool t1;
	// outkeys = 0;
	outkeys = 0.0f;
	// if(sdir_x || sdir_y)
	if (sdir.x || sdir.y)
	{
		// keydir = vectoangles(sdir);
		keydir = QBUILTINV(qb::vectoangles, sdir);
		// tang = angcomp(keydir_y, self.v_angle_y);
		tang = qc::angcomp(keydir.y, E(G->self)->v_angle.y);
		// if((tang <= 150) && (tang >= 30))
		if ((tang <= 150.0f) && (tang >= 30.0f))
		{
			// outkeys = outkeys + KEY_MOVELEFT;
			outkeys = outkeys + G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
			// else if((tang >= -150) && (tang <= -30))
		}
		else if ((tang >= -150.0f) && (tang <= -30.0f))
		{
			// outkeys = outkeys + KEY_MOVERIGHT;
			outkeys = outkeys + G->FL_CLIENT_;
		}
		// if(fabs(tang) <= 60)
		t1 = qbi::fabs(tang) <= 60.0f;
		if (t1)
		{
			// outkeys = outkeys + KEY_MOVEFORWARD;
			outkeys = outkeys + G->QVR_VRBITS0_MAINHAND_PREVGRABBING_;
			// else if(fabs(tang) >= 120)
		}
		else
		{
			t1 = qbi::fabs(tang) >= 120.0f;
			if (t1)
			{
				// outkeys = outkeys + KEY_MOVEBACK;
				outkeys = outkeys + G->FL_MONSTER_;
			}
			// if(sdir_z > 0)
		}
	}
	if (sdir.z > 0.0f)
	{
		// outkeys = outkeys + KEY_MOVEUP;
		outkeys = outkeys + G->TRUE_;
		// return outkeys;
		return QRET(outkeys);
	}
	// else if(sdir_z < 0)
	if (sdir.z < 0.0f)
	{
		// outkeys = outkeys + KEY_MOVEDOWN;
		outkeys = outkeys + G->VR_ATT_DAGGER_;
	}
	// return outkeys;
	return QRET(outkeys);
}

// frikbot/bot_move.qc:150
void frik_obstructed (glm::vec3 whichway, float danger)
{
	QCPP_ENTERF(9605, 5);
	float dist, t2;
	glm::vec3 disway, org;
	// vector disway = '0 0 0';
	disway = glm::vec3(0.0f, 0.0f, 0.0f);
	// if(self.b_aiflags & AI_BLIND)
	if ((float)((int)E(G->self)->b_aiflags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// vector org = realorigin(self.target1);
	org = qc::realorigin(QI(QF(E(G->self)->target1)));
	// if(danger)
	if (danger != 0.0f)
	{
		// self.b_aiflags = self.b_aiflags | AI_DANGER;
		QSETF(G->self, fld::b_aiflags, 436133, (float)((int)E(G->self)->b_aiflags | (int)G->FL_CLIENT_));
		// self.keys = frik_KeysForDir('0 0 0' - whichway);
		F(OFS_RETURN) = qc::frik_KeysForDir(glm::vec3(0.0f, 0.0f, 0.0f) - whichway);
		QSETF(G->self, fld::keys, 436137, F(OFS_RETURN));
	}
	// if(self.b_aiflags & AI_PRECISION)
	if ((float)((int)E(G->self)->b_aiflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.target1)
	if (E(G->self)->target1)
	{
		// if(self.b_aiflags & AI_OBSTRUCTED)
		if ((float)((int)E(G->self)->b_aiflags & (int)G->TRUE_) != 0.0f)
		{
			// if(!(self.b_aiflags & AI_DANGER))
			if (!QI((float)((int)E(G->self)->b_aiflags & (int)G->FL_CLIENT_)))
			{
				// self.b_aiflags = self.b_aiflags - AI_OBSTRUCTED;
				QSETF(G->self, fld::b_aiflags, 436155, E(G->self)->b_aiflags - G->TRUE_);
				// return;
				QCPP_LEAVE(); return;
			}
			// else if(!danger)
			if (!QI(danger))
			{
				// return;
				QCPP_LEAVE(); return;
			}
			// self.obs_dir = whichway;
		}
		QSETV3(G->self, fld::obs_dir, 436160, whichway);
		// disway_x = whichway_y * -1;
		disway.x = whichway.y * -1.0f;
		// disway_y = whichway_x;
		disway.y = whichway.x;
		// dist = vlen(org - (self.origin + disway));
		dist = qbi::vlen(org - (E(G->self)->origin + disway));
		// disway_x = whichway_y;
		disway.x = whichway.y;
		// disway_y = whichway_x * -1;
		disway.y = whichway.x * -1.0f;
		// self.wallhug = vlen(org - (self.origin + disway)) > dist;
		t2 = qbi::vlen(org - (E(G->self)->origin + disway)) > dist;
		QSETF(G->self, fld::wallhug, 436176, t2);
		// self.b_aiflags = self.b_aiflags | AI_OBSTRUCTED;
		QSETF(G->self, fld::b_aiflags, 436180, (float)((int)E(G->self)->b_aiflags | (int)G->TRUE_));
		// };
		QCPP_LEAVE(); return;
	}
	// disway_x = whichway_y * -1;
	disway.x = whichway.y * -1.0f;
	// disway_y = whichway_x;
	disway.y = whichway.x;
	// dist = vlen(disway - self.obs_dir);
	dist = qbi::vlen(disway - E(G->self)->obs_dir);
	// disway_x = whichway_y;
	disway.x = whichway.y;
	// disway_y = whichway_x * -1;
	disway.y = whichway.x * -1.0f;
	// self.wallhug = vlen(disway - self.obs_dir) < dist;
	t2 = qbi::vlen(disway - E(G->self)->obs_dir) < dist;
	QSETF(G->self, fld::wallhug, 436195, t2);
	// self.obs_dir = whichway;
	QSETV3(G->self, fld::obs_dir, 436197, whichway);
	// self.b_aiflags = self.b_aiflags | AI_OBSTRUCTED;
	QSETF(G->self, fld::b_aiflags, 436201, (float)((int)E(G->self)->b_aiflags | (int)G->TRUE_));
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_move.qc:218
void frik_obstacles ()
{
	QCPP_ENTERF(9606, 3);
	float test, conts, dist, hgt, t0;
	glm::vec3 start, stop, ang;
	// if(!(self.flags & FL_ONGROUND))
	if (!QI((float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_)))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// ang = normalize(self.velocity);
	ang = qbi::normalize(E(G->self)->velocity);
	// ang_z = 0;
	ang.z = 0.0f;
	// start = self.origin + ang * 32; // ahem
	start = E(G->self)->origin + (ang * 32.0f);
	// start_z = self.origin_z + self.maxs_z;
	start.z = E(G->self)->origin.z + E(G->self)->maxs.z;
	// stop = start;
	stop = start;
	// stop_z = self.origin_z + self.mins_z;
	stop.z = E(G->self)->origin.z + E(G->self)->mins.z;
	// traceline(start, stop - '0 0 256', TRUE, self);
	QBUILTIN(qb::traceline, start, stop - glm::vec3(0.0f, 0.0f, 256.0f), G->TRUE_, G->self);
	// if(trace_allsolid || trace_startsolid)
	if (G->trace_allsolid || G->trace_startsolid)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// hgt = trace_endpos_z - stop_z;
	hgt = G->trace_endpos.z - stop.z;
	// if(hgt < 0)
	if (hgt < 0.0f)
	{
		// conts = pointcontents(trace_endpos + '0 0 4');
		conts = QBUILTINF(qb::pointcontents, G->trace_endpos + glm::vec3(0.0f, 0.0f, 4.0f));
		// if(trace_fraction == 1 && conts == CONTENT_EMPTY)
		if ((G->trace_fraction == 1.0f) && (conts == G->MGH_HORDE_SQUAD_CAT_ERROR_))
		{
			// traceline(trace_endpos, trace_endpos - '0 0 1024', TRUE, self);
			QBUILTIN(qb::traceline, G->trace_endpos, G->trace_endpos - glm::vec3(0.0f, 0.0f, 1024.0f), G->TRUE_, G->self);
			// conts = pointcontents(trace_endpos + '0 0 4');
			conts = QBUILTINF(qb::pointcontents, G->trace_endpos + glm::vec3(0.0f, 0.0f, 4.0f));
		}
		// if(conts < CONTENT_WATER)
		if (conts < G->CONTENT_WATER_)
		{
			// self.b_aiflags = self.b_aiflags - (self.b_aiflags & AI_BLIND);
			t0 = E(G->self)->b_aiflags - (float)((int)E(G->self)->b_aiflags & (int)G->VR_HANDGUARD_MAIN_);
			QSETF(G->self, fld::b_aiflags, 436257, t0);
			// frik_obstructed(ang, TRUE);
			qc::frik_obstructed(ang, G->TRUE_);
			// return;
			QCPP_LEAVE(); return;
		}
		// if(self.b_aiflags & AI_BLIND)
	}
	if ((float)((int)E(G->self)->b_aiflags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(hgt > 18)
	if (hgt > 18.0f)
	{
		// bot_jump();
		qc::bot_jump();
		// return;
		QCPP_LEAVE(); return;
	}
	// if(hgt >= 0)
	if (hgt >= 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// conts = pointcontents(trace_endpos + '0 0 4');
	conts = QBUILTINF(qb::pointcontents, G->trace_endpos + glm::vec3(0.0f, 0.0f, 4.0f));
	// start = stop - '0 0 8';
	start = stop - glm::vec3(0.0f, 0.0f, 8.0f);
	// stop = start + ang *  256;
	stop = start + (ang * 256.0f);
	// traceline(start, stop, TRUE, self);
	QBUILTIN(qb::traceline, start, stop, G->TRUE_, G->self);
	// test = vlen(trace_endpos - start);
	test = qbi::vlen(G->trace_endpos - start);
	// if(test <= 20)
	if (test <= 20.0f)
	{
		// return; // it's a walkable gap, do nothing
		QCPP_LEAVE(); return;
	}
	// ang_x = self.velocity_y * -1;
	ang.x = E(G->self)->velocity.y * -1.0f;
	// ang_y = self.velocity_x;
	ang.y = E(G->self)->velocity.x;
	// ang = normalize(ang);
	ang = qbi::normalize(ang);
	// traceline(start - (ang * 10), start + (ang * 10), TRUE, self);
	QBUILTIN(qb::traceline, start - (ang * 10.0f), start + (ang * 10.0f), G->TRUE_, G->self);
	// if((trace_fraction != 1) || trace_startsolid)
	if ((G->trace_fraction != 1.0f) || G->trace_startsolid)
	{
		// return; // gap is only 20 wide, walkable
		QCPP_LEAVE(); return;
	}
	// ang = self.velocity;
	ang = E(G->self)->velocity;
	// ang_z = 0;
	ang.z = 0.0f;
	// dist = ((540 / sv_gravity) * vlen(ang))/* + 32./;
	t0 = 540.0f / G->sv_gravity;
	dist = t0 * qbi::vlen(ang);
	// if(test > dist) // I can't make it
	if (test > dist)
	{
		// if(conts < -3) // bad stuff down dare
		if (conts < -3.0f)
		{
			// frik_obstructed(ang, TRUE);
			qc::frik_obstructed(ang, G->TRUE_);
			// return;
			QCPP_LEAVE(); return;
		}
		// if(self.target1)
		if (E(G->self)->target1)
		{
			// stop = realorigin(self.target1);
			stop = qc::realorigin(QI(QF(E(G->self)->target1)));
			// if((stop_z - self.origin_z) < -32)
			if ((stop.z - E(G->self)->origin.z) < -32.0f)
			{
				// return; // safe to fall
				QCPP_LEAVE(); return;
			}
			// frik_obstructed(ang, FALSE);
		}
		qc::frik_obstructed(ang, G->cVR_OffHand);
		// return;
		QCPP_LEAVE(); return;
	}
	// ang = normalize(ang);
	ang = qbi::normalize(ang);
	// traceline(self.origin, self.origin + (ang * (test + 20)), TRUE, self);
	QBUILTIN(qb::traceline, E(G->self)->origin, E(G->self)->origin + (ang * (test + 20.0f)), G->TRUE_, G->self);
	// if(trace_fraction != 1)
	if (G->trace_fraction != 1.0f)
	{
		// if(conts < -3) // bad stuff down dare
		if (conts < -3.0f)
		{
			// frik_obstructed(ang, TRUE);
			qc::frik_obstructed(ang, G->TRUE_);
			// return;
			QCPP_LEAVE(); return;
		}
		// if(self.target1)
		if (E(G->self)->target1)
		{
			// stop = realorigin(self.target1);
			stop = qc::realorigin(QI(QF(E(G->self)->target1)));
			// if((stop_z - self.origin_z) < -32)
			if ((stop.z - E(G->self)->origin.z) < -32.0f)
			{
				// return; // safe to fall
				QCPP_LEAVE(); return;
			}
			// frik_obstructed(ang, FALSE);
		}
		qc::frik_obstructed(ang, G->cVR_OffHand);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.target1)
	if (E(G->self)->target1)
	{
		// test = vlen(self.target1.origin - (ang + self.origin));
		test = qbi::vlen(E(E(G->self)->target1)->origin - (ang + E(G->self)->origin));
		// if(test > vlen(self.target1.origin - self.origin))
		t0 = test > qbi::vlen(E(E(G->self)->target1)->origin - E(G->self)->origin);
		if (QI(t0))
		{
			// if(conts < -3) // bad stuff down dare
			if (conts < -3.0f)
			{
				// frik_obstructed(ang, TRUE);
				qc::frik_obstructed(ang, G->TRUE_);
				// return;
				QCPP_LEAVE(); return;
			}
			// frik_obstructed(ang, FALSE);
			qc::frik_obstructed(ang, G->cVR_OffHand);
			// return;
			QCPP_LEAVE(); return;
		}
		// if(hgt < -18)
	}
	if (hgt < -18.0f)
	{
		// if(conts < -3) // bad stuff down dare
		if (conts < -3.0f)
		{
			// frik_obstructed(ang, TRUE);
			qc::frik_obstructed(ang, G->TRUE_);
			// return;
			QCPP_LEAVE(); return;
		}
		// if(self.target1)
		if (E(G->self)->target1)
		{
			// stop = realorigin(self.target1);
			stop = qc::realorigin(QI(QF(E(G->self)->target1)));
			// if((stop_z - self.origin_z) < -32)
			if ((stop.z - E(G->self)->origin.z) < -32.0f)
			{
				// return; // safe to fall
				QCPP_LEAVE(); return;
			}
			// bot_jump();
		}
		qc::bot_jump();
	}
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_move.qc:379
void frik_dodge_obstruction ()
{
	QCPP_ENTERF(9607, 3);
	float oflags, yaw, t0, t3;
	glm::vec3 way = QV(77499); // (read before written on a path: the VM's slot)
	glm::vec3 org;
	// if(!(self.b_aiflags & AI_OBSTRUCTED))
	if (!QI((float)((int)E(G->self)->b_aiflags & (int)G->TRUE_)))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if((self.b_aiflags & (AI_BLIND | AI_PRECISION)) || !(self.flags & FL_ONGROUND))
	t0 = (float)((int)E(G->self)->b_aiflags & (int)160.0f);
	t3 = t0 != 0.0f;
	if (!QI(t3))
	{
		t3 = !(float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
	}
	if (t0 || t3)
	{
		// self.b_aiflags = self.b_aiflags - AI_OBSTRUCTED;
		QSETF(G->self, fld::b_aiflags, 436434, E(G->self)->b_aiflags - G->TRUE_);
		// return;
		QCPP_LEAVE(); return;
	}
	// oflags = self.flags;
	oflags = E(G->self)->flags;
	// org = self.origin;
	org = E(G->self)->origin;
	// yaw = vectoyaw(self.obs_dir);
	yaw = QBUILTINF(qb::vectoyaw, E(G->self)->obs_dir);
	// if(walkmove(yaw, 32))
	t0 = QBUILTINF(qb::walkmove, yaw, 32.0f) != 0.0f;
	if (QI(t0))
	{
		// self.b_aiflags = self.b_aiflags - AI_OBSTRUCTED;
		QSETF(G->self, fld::b_aiflags, 436449, E(G->self)->b_aiflags - G->TRUE_);
		// else
		// if(self.b_aiflags & AI_DANGER)
	}
	else
	{
		if ((float)((int)E(G->self)->b_aiflags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// way = '0 0 0' - self.obs_dir;
			way = glm::vec3(0.0f, 0.0f, 0.0f) - E(G->self)->obs_dir;
			// else if(self.wallhug)
		}
		else if (E(G->self)->wallhug != 0.0f)
		{
			// way_x = self.obs_dir_y * -1;
			way.x = E(G->self)->obs_dir.y * -1.0f;
			// way_y = self.obs_dir_x;
			way.y = E(G->self)->obs_dir.x;
			// else
			// way_x = self.obs_dir_y;
		}
		else
		{
			way.x = E(G->self)->obs_dir.y;
			// way_y = self.obs_dir_x * -1;
			way.y = E(G->self)->obs_dir.x * -1.0f;
			// self.keys = (self.keys & 960) + frik_KeysForDir(way);
		}
		t0 = (float)((int)E(G->self)->keys & (int)960.0f);
		t0 = t0 + qc::frik_KeysForDir(way);
		QSETF(G->self, fld::keys, 436474, t0);
		// self.origin = org;
	}
	QSETV3(G->self, fld::origin, 436476, org);
	// self.flags = oflags;
	QSETF(G->self, fld::flags, 436478, oflags);
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_move.qc:437
void frik_movetogoal ()
{
	QCPP_ENTERF(9608, 3);
	float g_;
	int t0;
	glm::vec3 way;
	// if(self.target1 == world)
	if (E(G->self)->target1 == G->world)
	{
		// makeforward(self.v_angle);
		QBUILTIN(qb::makeforward, E(G->self)->v_angle);
		// frik_walkmove(v_forward);
		qc::frik_walkmove(G->v_forward);
		// return;
		QCPP_LEAVE(); return;
	}
	// way = realorigin(self.target1) - self.origin;
	QSETV(OFS_RETURN, qc::realorigin(QI(QF(E(G->self)->target1))));
	way = QV(OFS_RETURN) - E(G->self)->origin;
	// if(vlen(way) < 25)
	t0 = QI(qbi::vlen(way) < 25.0f);
	if (t0)
	{
		// self.keys = self.keys & 960;
		QSETF(G->self, fld::keys, 436499, (float)((int)E(G->self)->keys & (int)960.0f));
		// return;
		QCPP_LEAVE(); return;
	}
	// way = normalize(way);
	way = qbi::normalize(way);
	// self.keys = (self.keys & 960) + frik_KeysForDir(way);
	t0 = QI((float)((int)E(G->self)->keys & (int)960.0f));
	t0 = QI(QF(t0) + qc::frik_KeysForDir(way));
	QSETF(G->self, fld::keys, 436510, QF(t0));
	// frik_dodge_obstruction();
	qc::frik_dodge_obstruction();
	// frik_recognize_plat(TRUE);
	qc::frik_recognize_plat(G->TRUE_);
	// if(self.b_aiflags & AI_PRECISION)
	if ((float)((int)E(G->self)->b_aiflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// g = angcomp(self.v_angle_x, self.b_angle_x);
		g_ = qc::angcomp(E(G->self)->v_angle.x, E(G->self)->b_angle.x);
		// if(fabs(g) > 10)
		t0 = QI(qbi::fabs(g_) > 10.0f);
		if (t0)
		{
			// self.keys = self.keys & 960;
			QSETF(G->self, fld::keys, 436529, (float)((int)E(G->self)->keys & (int)960.0f));
		}
		// g = angcomp(self.v_angle_y, self.b_angle_y);
		g_ = qc::angcomp(E(G->self)->v_angle.y, E(G->self)->b_angle.y);
		// if(fabs(g) > 10)
		t0 = QI(qbi::fabs(g_) > 10.0f);
		if (t0)
		{
			// self.keys = self.keys & 960;
			QSETF(G->self, fld::keys, 436541, (float)((int)E(G->self)->keys & (int)960.0f));
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// frikbot/bot_move.qc:479
float frik_walkmove (glm::vec3 weird)
{
	QCPP_ENTERF(9609, 4);
	float t0;
	// self.keys = (self.keys & 960) + frik_KeysForDir(weird);
	t0 = (float)((int)E(G->self)->keys & (int)960.0f);
	t0 = t0 + qc::frik_KeysForDir(weird);
	QSETF(G->self, fld::keys, 436549, t0);
	// frik_dodge_obstruction();
	qc::frik_dodge_obstruction();
	// frik_recognize_plat(TRUE);
	qc::frik_recognize_plat(G->TRUE_);
	// if(self.b_aiflags & AI_OBSTRUCTED)
	if ((float)((int)E(G->self)->b_aiflags & (int)G->TRUE_) != 0.0f)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// return TRUE;
	return QRET(G->TRUE_);
}

// frikbot/bot_move.qc:508
void frik_bot_roam ()
{
	QCPP_ENTERF(9610, 2);
	float loopcount, flag, dist, t0, t4;
	glm::vec3 org, ang, org1;
	// loopcount = 26;
	loopcount = 26.0f;
	// flag = FALSE;
	flag = G->cVR_OffHand;
	// while((loopcount > 0) && !flag)
	for (;;)
	{
		QCPP_LOOP(4);
		if (!((loopcount > 0.0f) && (!flag))) break;
		// loopcount = loopcount - 1;
		loopcount = loopcount - 1.0f;
		// org = self.origin + self.view_ofs;
		org = E(G->self)->origin + E(G->self)->view_ofs;
		// ang = self.angles;
		ang = E(G->self)->angles;
		// ang_y = anglemod(ang_y - 90 + (random() * 180));
		t0 = ang.y - 90.0f;
		t4 = qbi::random() * 180.0f;
		ang.y = QBUILTINF(qb::anglemod, t0 + t4);
		// ang_x = 0; // avoid upward sloping
		ang.x = 0.0f;
		// makeforward(ang);
		QBUILTIN(qb::makeforward, ang);
		// traceline(org, org + v_forward * 2300, TRUE, self);
		QBUILTIN(qb::traceline, org, org + (G->v_forward * 2300.0f), G->TRUE_, G->self);
		// if(trace_fraction != 1)
		if (!(G->trace_fraction != 1.0f)) continue;
		// org1 = trace_endpos;
		org1 = G->trace_endpos;
		// ang = normalize(trace_plane_normal);
		ang = qbi::normalize(G->trace_plane_normal);
		// ang_z = 0; // avoid upward sloping
		ang.z = 0.0f;
		// traceline(org1, org1 + (ang * 2300), TRUE, self);
		QBUILTIN(qb::traceline, org1, org1 + (ang * 2300.0f), G->TRUE_, G->self);
		// if((trace_fraction != 1) && (vlen(trace_endpos - org1) >= 64))
		t0 = G->trace_fraction != 1.0f;
		if (QI(t0))
		{
			t4 = qbi::vlen(G->trace_endpos - org1) >= 64.0f;
		}
		if (!(t0 && t4)) continue;
		// org = trace_endpos;
		org = G->trace_endpos;
		// traceline(org, self.origin + self.view_ofs, TRUE, self);
		QBUILTIN(qb::traceline, org, E(G->self)->origin + E(G->self)->view_ofs, G->TRUE_, G->self);
		// if(trace_fraction != 1)
		if (!(G->trace_fraction != 1.0f)) continue;
		// dist = vlen(org1 - org) /2;
		dist = qbi::vlen(org1 - org) / 2.0f;
		// org = org1 + (ang * dist);
		org = org1 + (ang * dist);
		// traceline(org, org - '0 0 48', TRUE, self);
		QBUILTIN(qb::traceline, org, org - glm::vec3(0.0f, 0.0f, 48.0f), G->TRUE_, G->self);
		// if(trace_fraction != 1)
		if (!(G->trace_fraction != 1.0f)) continue;
		// SpawnTempWaypoint(org);
		qc::SpawnTempWaypoint(org);
		// flag = TRUE;
		flag = G->TRUE_;
	}
	// }
	// self.b_angle_y = self.v_angle_y + 10;
	QSETF(G->self, fld::b_angle_y, 436638, E(G->self)->v_angle.y + 10.0f);
	// frik_walkmove(v_forward);
	qc::frik_walkmove(G->v_forward);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void bot_jump ()
{
	float *const qg = qcvm->globals;
	qc::bot_jump ();
	QCPP_DONEG();
}
void bot_can_rj ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::bot_can_rj (I(OFS_PARM0));
}
void frik_recognize_plat ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::frik_recognize_plat (F(OFS_PARM0));
}
void frik_KeysForDir ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::frik_KeysForDir (QV(OFS_PARM0));
}
void frik_obstructed ()
{
	float *const qg = qcvm->globals;
	qc::frik_obstructed (QV(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void frik_obstacles ()
{
	float *const qg = qcvm->globals;
	qc::frik_obstacles ();
	QCPP_DONEG();
}
void frik_dodge_obstruction ()
{
	float *const qg = qcvm->globals;
	qc::frik_dodge_obstruction ();
	QCPP_DONEG();
}
void frik_movetogoal ()
{
	float *const qg = qcvm->globals;
	qc::frik_movetogoal ();
	QCPP_DONEG();
}
void frik_walkmove ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::frik_walkmove (QV(OFS_PARM0));
}
void frik_bot_roam ()
{
	float *const qg = qcvm->globals;
	qc::frik_bot_roam ();
	QCPP_DONEG();
}
} // namespace qct
