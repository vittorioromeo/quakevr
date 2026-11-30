// ad_subs.cpp -- the game code of QuakeC's ad/ad_subs.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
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
constexpr int targetname = 91;
constexpr int movedir = 96;
constexpr int ad_movetarget = 3064;
constexpr int dest1 = 505;
constexpr int angles = 19;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int mdl = 496;
constexpr int ad_bbmins = 3203;
constexpr int ad_bbmaxs = 3206;
constexpr int ad_bsporigin = 3191;
constexpr int modelindex = 0;
constexpr int model = 29;
constexpr int ad_faceangle_time = 3323;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int ad_faceangle_div = 3322;
constexpr int ad_faceangle_inc = 3324;
constexpr int ad_think1 = 3067;
constexpr int ad_finaldest = 3068;
constexpr int ad_faceangle = 3317;
constexpr int velocity = 16;
constexpr int ad_classmove = 3228;
constexpr int avelocity = 22;
constexpr int finalangle = 524;
constexpr int classname = 28;
constexpr int ad_classtype = 3226;
constexpr int owner = 95;
constexpr int enemy = 75;
constexpr int message = 99;
constexpr int killtarget = 459;
constexpr int target = 90;
constexpr int ad_target2 = 3220;
constexpr int noise = 101;
constexpr int ad_entno_unique = 3264;
constexpr int ad_activate = 3200;
constexpr int cnt = 519;
constexpr int ad_attack_finished = 3034;
constexpr int lip = 528;
constexpr int origin = 10;
constexpr int touch = 42;
} // namespace fld
namespace qb
{
constexpr int find = 17;
constexpr int makevectors = 2;
constexpr int setmodel = 4;
constexpr int setorigin = 3;
constexpr int dprint = 22;
constexpr int vtos = 24;
constexpr int spawn = 13;
constexpr int remove = 14;
constexpr int setsize = 5;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_subs.qc:8
void ad_SUB_Null ()
{
	QCPP_ENTERF(9730, 1);
	// void() ad_SUB_Null = {};
	QCPP_LEAVE(); return;
}

// ad/ad_subs.qc:9
void ad_SUB_Remove ()
{
	QCPP_ENTERF(9731, 2);
	// void() ad_SUB_Remove = {remove(self);};
	I(OFS_PARM0) = G->self;
	QCPP_BUILTIN(444432, 1, 14); // remove
	QCPP_LEAVE(); return;
}

// ad/ad_subs.qc:10
void ad_SUB_Null_pain (int, int, float)
{
	QCPP_ENTERF(9732, 1);
	// void(entity ad_inflictor, entity ad_attacker, float ad_damage) ad_SUB_Null_pain = {};
	QCPP_LEAVE(); return;
}

// ad/ad_subs.qc:28
void ad_TargetMovedir (int ad_targ, float ad_return_target)
{
	QCPP_ENTERF(9733, 3);
	int ad_angle_dest;
	glm::vec3 ad_targ_origin, ad_angle_dest_origin;
	// if (ad_targ.ad_angletarget == "") return;
	if (QCPP_SEQ(E(ad_targ)->ad_angletarget, QSTR(53425, "")))
	{
		QCPP_LEAVE(); return;
	}
	// ad_angle_dest = find(world, targetname, ad_targ.ad_angletarget);
	ad_angle_dest = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(ad_targ)->ad_angletarget));
	// if (ad_angle_dest) {
	if (ad_angle_dest)
	{
		// if (ad_targ.ad_bsporigin) ad_targ_origin = ad_bmodel_origin(ad_targ);
		if (E(ad_targ)->ad_bsporigin != 0.0f)
		{
			ad_targ_origin = qc::ad_bmodel_origin(ad_targ);
			// else ad_targ_origin = ad_targ.origin;
		}
		else
		{
			ad_targ_origin = E(ad_targ)->origin;
			// if (ad_angle_dest.ad_bsporigin) ad_angle_dest_origin = ad_bmodel_origin(ad_angle_dest);
		}
		if (E(ad_angle_dest)->ad_bsporigin != 0.0f)
		{
			ad_angle_dest_origin = qc::ad_bmodel_origin(ad_angle_dest);
			// else ad_angle_dest_origin = ad_angle_dest.origin;
		}
		else
		{
			ad_angle_dest_origin = E(ad_angle_dest)->origin;
			// self.movedir = normalize(ad_angle_dest_origin - ad_targ_origin);
		}
		QSETV(OFS_RETURN, qbi::normalize(ad_angle_dest_origin - ad_targ_origin));
		QSETV3(G->self, fld::movedir, 444463, QV(OFS_RETURN));
		// if (ad_return_target) {
		if (ad_return_target != 0.0f)
		{
			// self.ad_movetarget = ad_angle_dest; // Target entity
			QSETI(G->self, fld::ad_movetarget, 444467, ad_angle_dest);
			// self.dest1 = ad_angle_dest_origin; // Target origin
			QSETV3(G->self, fld::dest1, 444469, ad_angle_dest_origin);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_subs.qc:56
void ad_TargetMovedirReturn ()
{
	QCPP_ENTERF(9734, 3);
	// void() ad_TargetMovedirReturn = { ad_TargetMovedir(self, ad_TRUE); };
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->TRUE_;
	QCPP_CALL(444474, 2, qct::ad_TargetMovedir);
	QCPP_LEAVE(); return;
}

// ad/ad_subs.qc:63
void ad_SetMovedir ()
{
	QCPP_ENTERF(9735, 3);
	// if (self.angles == '0 -1 0') self.movedir = '0 0 1';
	if (qveq(E(G->self)->angles, glm::vec3(0.0f, -1.0f, 0.0f)))
	{
		QSETV3(G->self, fld::movedir, 444479, glm::vec3(0.0f, 0.0f, 1.0f));
		// else if (self.angles == '0 -2 0') self.movedir = '0 0 -1';
	}
	else if (qveq(E(G->self)->angles, glm::vec3(0.0f, -2.0f, 0.0f)))
	{
		QSETV3(G->self, fld::movedir, 444485, glm::vec3(0.0f, 0.0f, -1.0f));
		// else {
		// makevectors (self.angles);
	}
	else
	{
		QBUILTIN(qb::makevectors, E(G->self)->angles);
		// self.movedir = v_forward;
		QSETV3(G->self, fld::movedir, 444490, G->v_forward);
		// self.angles = '0 0 0';
	}
	QSETV3(G->self, fld::angles, 444492, glm::vec3(0.0f, 0.0f, 0.0f));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_subs.qc:78
void ad_InitTrigger ()
{
	QCPP_ENTERF(9736, 2);
	float t0;
	// if (!ad_CheckZeroVector(self.angles)) ad_SetMovedir();
	t0 = qc::ad_CheckZeroVector(E(G->self)->angles);
	if (!QI(t0))
	{
		qc::ad_SetMovedir();
	}
	// self.solid = ad_SOLID_TRIGGER;
	QSETF(G->self, fld::solid, 444500, G->TRUE_);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 444502, 0.0f);
	// self.mdl = self.model;  // Save model for later
	QSETI(G->self, fld::mdl, 444505, E(G->self)->model);
	// setmodel (self, self.mdl); // set size and link into world
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// self.ad_bbmins = self.mins; // Save bmodel bounds for later
	QSETV3(G->self, fld::ad_bbmins, 444511, E(G->self)->mins);
	// self.ad_bbmaxs = self.maxs;
	QSETV3(G->self, fld::ad_bbmaxs, 444514, E(G->self)->maxs);
	// self.ad_bsporigin = ad_TRUE;  // bmodel origin 0,0,0
	QSETF(G->self, fld::ad_bsporigin, 444516, G->TRUE_);
	// self.modelindex = 0;
	QSETF(G->self, fld::modelindex, 444518, 0.0f);
	// self.model = "";   // hide bmodel surface
	QSETI(G->self, fld::model, 444520, QSTR(53425, ""));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_subs.qc:100
void ad_SUB_FacingAngle_Tick ()
{
	QCPP_ENTERF(9737, 8);
	float t0;
	// self.ad_faceangle_time = self.ad_faceangle_time - self.ad_faceangle_div;
	t0 = E(G->self)->ad_faceangle_time - E(G->self)->ad_faceangle_div;
	QSETF(G->self, fld::ad_faceangle_time, 444526, t0);
	// if (self.ad_faceangle_time <= 0) ad_SUB_CalcMoveDone();
	if (E(G->self)->ad_faceangle_time <= 0.0f)
	{
		qc::ad_SUB_CalcMoveDone();
		// };
		QCPP_LEAVE(); return;
	}
	// self.angles = self.angles + self.ad_faceangle_inc;
	QSETV3(G->self, fld::angles, 444536, E(G->self)->angles + E(G->self)->ad_faceangle_inc);
	// if (self.ad_faceangle_time < self.ad_faceangle_div)
	if (E(G->self)->ad_faceangle_time < E(G->self)->ad_faceangle_div)
	{
		// self.nextthink = time + self.ad_faceangle_time;
		QSETF(G->self, fld::nextthink, 444544, G->time + E(G->self)->ad_faceangle_time);
		// else self.nextthink = time + self.ad_faceangle_div;
	}
	else
	{
		QSETF(G->self, fld::nextthink, 444549, G->time + E(G->self)->ad_faceangle_div);
		// self.think = ad_SUB_FacingAngle_Tick;
	}
	QSETI(G->self, fld::think, 444551, G->ad_SUB_FacingAngle_Tick);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_subs.qc:120
void ad_SUB_FacingAngle_Setup (float ad_movetime)
{
	QCPP_ENTERF(9738, 4);
	float ad_divtime;
	glm::vec3 ad_facediff, v0;
	// ad_facediff = ad_vectormod(self.finalangle - self.angles);
	ad_facediff = qc::ad_vectormod(E(G->self)->finalangle - E(G->self)->angles);
	// if (ad_facediff_x > 180) ad_facediff_x = ad_facediff_x - 360;
	if (ad_facediff.x > 180.0f)
	{
		ad_facediff.x = ad_facediff.x - 360.0f;
	}
	// if (ad_facediff_y > 180) ad_facediff_y = ad_facediff_y - 360;
	if (ad_facediff.y > 180.0f)
	{
		ad_facediff.y = ad_facediff.y - 360.0f;
	}
	// if (ad_facediff_z > 180) ad_facediff_z = ad_facediff_z - 360;
	if (ad_facediff.z > 180.0f)
	{
		ad_facediff.z = ad_facediff.z - 360.0f;
	}
	// if (self.ad_faceangle_div < 0.02) self.ad_faceangle_div = 0.05;
	if (E(G->self)->ad_faceangle_div < 0.0199999996f)
	{
		QSETF(G->self, fld::ad_faceangle_div, 444571, 0.0500000007f);
	}
	// ad_divtime = ad_movetime / self.ad_faceangle_div;
	ad_divtime = ad_movetime / E(G->self)->ad_faceangle_div;
	// self.ad_faceangle_inc = ad_facediff / ad_divtime;
	v0 = ad_facediff * (1.0f / ad_divtime);
	QSETV3(G->self, fld::ad_faceangle_inc, 444577, v0);
	// self.ad_faceangle_time = ad_movetime;
	QSETF(G->self, fld::ad_faceangle_time, 444579, ad_movetime);
	// self.nextthink = time + self.ad_faceangle_div;
	QSETF(G->self, fld::nextthink, 444583, G->time + E(G->self)->ad_faceangle_div);
	// self.think = ad_SUB_FacingAngle_Tick;
	QSETI(G->self, fld::think, 444585, G->ad_SUB_FacingAngle_Tick);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_subs.qc:144
void ad_SUB_CalcMove (glm::vec3 ad_tdest, float ad_tspeed, int ad_func)
{
	QCPP_ENTERF(9739, 1);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float ad_len, ad_traveltime;
	int t0;
	glm::vec3 ad_vdestdelta, v0;
	// if (!ad_tspeed) ad_tspeed = 40;   // Create default speed if none specified
	if (!QI(ad_tspeed))
	{
		ad_tspeed = 40.0f;
	}
	// self.ad_think1 = ad_func;     // Finished moving function
	QSETI(G->self, fld::ad_think1, 444590, ad_func);
	// self.ad_finaldest = ad_tdest;    // Final origin (Overwrite existing values)
	QSETV3(G->self, fld::ad_finaldest, 444592, ad_tdest);
	// self.think = ad_SUB_CalcMoveDone;  // Tidy up function
	QSETI(G->self, fld::think, 444594, G->ad_SUB_CalcMoveDone);
	// ad_vdestdelta = ad_tdest - self.origin; // set destdelta to the vector needed to move
	ad_vdestdelta = ad_tdest - E(G->self)->origin;
	// ad_len = vlen (ad_vdestdelta);   // calculate length of vector
	ad_len = qbi::vlen(ad_vdestdelta);
	// ad_traveltime = ad_len / ad_tspeed;   // divide by speed to get time to reach dest
	ad_traveltime = ad_len / ad_tspeed;
	// if (self.ad_faceangle > 0 && self.ad_bsporigin > 0) self.ad_faceangle = ad_FALSE;
	t0 = QI(E(G->self)->ad_faceangle > 0.0f);
	if (t0)
	{
		t1 = E(G->self)->ad_bsporigin > 0.0f;
	}
	if (QF(t0) && t1)
	{
		QSETF(G->self, fld::ad_faceangle, 444609, 0.0f);
	}
	// if (ad_traveltime < 0.1 || ad_tdest == self.origin) {
	t0 = QI(ad_traveltime < 0.100000001f);
	if (!t0)
	{
		t1 = qveq(ad_tdest, E(G->self)->origin);
	}
	if (QF(t0) || t1)
	{
		// if (self.ad_faceangle > 0) self.angles = self.finalangle;
		if (E(G->self)->ad_faceangle > 0.0f)
		{
			QSETV3(G->self, fld::angles, 444621, E(G->self)->finalangle);
		}
		// self.velocity = '0 0 0';
		QSETV3(G->self, fld::velocity, 444623, glm::vec3(0.0f, 0.0f, 0.0f));
		// if (self.ad_bsporigin > 0) self.nextthink = self.ltime + 0.1;
		if (E(G->self)->ad_bsporigin > 0.0f)
		{
			QSETF(G->self, fld::nextthink, 444630, E(G->self)->ltime + 0.100000001f);
			// return;
			QCPP_LEAVE(); return;
		}
		// else self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 444634, G->time + 0.100000001f);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.velocity = ad_vdestdelta * (1/ad_traveltime); // qcc won't take vec/float
	v0 = ad_vdestdelta * (1.0f / ad_traveltime);
	QSETV3(G->self, fld::velocity, 444639, v0);
	// if (self.ad_bsporigin > 0) self.nextthink = self.ltime + ad_traveltime;
	if (E(G->self)->ad_bsporigin > 0.0f)
	{
		QSETF(G->self, fld::nextthink, 444646, E(G->self)->ltime + ad_traveltime);
		// else self.nextthink = time + ad_traveltime;
	}
	else
	{
		QSETF(G->self, fld::nextthink, 444650, G->time + ad_traveltime);
		// if (self.ad_faceangle > 0) ad_SUB_FacingAngle_Setup(ad_traveltime);
	}
	if (E(G->self)->ad_faceangle > 0.0f)
	{
		qc::ad_SUB_FacingAngle_Setup(ad_traveltime);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_subs.qc:182
void ad_SUB_CalcMoveDone ()
{
	QCPP_ENTERF(9740, 5);
	// self.velocity = '0 0 0';
	QSETV3(G->self, fld::velocity, 444658, glm::vec3(0.0f, 0.0f, 0.0f));
	// setorigin(self, self.ad_finaldest);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->ad_finaldest);
	// self.nextthink = -1;
	QSETF(G->self, fld::nextthink, 444663, -1.0f);
	// if (self.ad_think1) self.ad_think1();
	if (E(G->self)->ad_think1)
	{
		QCALLD(E(G->self)->ad_think1);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_subs.qc:193
void ad_SUB_CalcMoveEnt (int ad_ent, glm::vec3 ad_tdest, float ad_tspeed, int ad_func)
{
	QCPP_ENTERF(9741, 6);
	int ad_stemp;
	// ad_stemp = self;
	ad_stemp = G->self;
	// self = ad_ent;
	G->self = ad_ent;
	// ad_SUB_CalcMove (ad_tdest, ad_tspeed, ad_func);
	qc::ad_SUB_CalcMove(ad_tdest, ad_tspeed, ad_func);
	// self = ad_stemp;
	G->self = ad_stemp;
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_subs.qc:209
void ad_SUB_MoveEntityDone ()
{
	QCPP_ENTERF(9742, 4);
	// self.movetype = self.ad_classmove;
	QSETF(G->self, fld::movetype, 444679, E(G->self)->ad_classmove);
	// ad_SUB_CalcMoveDone();
	qc::ad_SUB_CalcMoveDone();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_subs.qc:216
void ad_SUB_CalcMoveEntity (glm::vec3 ad_tdest, float ad_tspeed, int ad_func)
{
	QCPP_ENTERF(9743, 1);
	float ad_traveltime;
	glm::vec3 ad_vdestdelta;
	// if (!ad_tspeed) ad_tspeed = 4;   // Create default travel time if none specified
	if (!QI(ad_tspeed))
	{
		ad_tspeed = 4.0f;
	}
	// self.ad_classmove = self.movetype;  // save previous movetype
	QSETF(G->self, fld::ad_classmove, 444686, E(G->self)->movetype);
	// self.movetype = ad_MOVETYPE_FLY;  // Allow entity to move smoothly
	QSETF(G->self, fld::movetype, 444688, G->AID_LAVA_NAILS_);
	// self.ad_think1 = ad_func;     // Store final function
	QSETI(G->self, fld::ad_think1, 444690, ad_func);
	// self.ad_finaldest = ad_tdest;    // Store final destination
	QSETV3(G->self, fld::ad_finaldest, 444692, ad_tdest);
	// ad_vdestdelta = ad_tdest - self.origin; // set destdelta to the vector needed to move
	ad_vdestdelta = ad_tdest - E(G->self)->origin;
	// ad_traveltime = 1 / ad_tspeed;     // Work out percentage travel velocity
	ad_traveltime = 1.0f / ad_tspeed;
	// self.velocity = ad_vdestdelta * ad_traveltime; // Calc time travel fraction
	QSETV3(G->self, fld::velocity, 444698, ad_vdestdelta * ad_traveltime);
	// self.nextthink = time + ad_tspeed;
	QSETF(G->self, fld::nextthink, 444701, G->time + ad_tspeed);
	// self.think = ad_SUB_MoveEntityDone;
	QSETI(G->self, fld::think, 444703, G->ad_SUB_MoveEntityDone);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_subs.qc:243
void ad_SUB_CalcAngleMove (glm::vec3 ad_destangle, float ad_tspeed, int ad_func)
{
	QCPP_ENTERF(9744, 1);
	float ad_len, ad_traveltime;
	glm::vec3 ad_destdelta, v0;
	// if (!ad_tspeed)  dprint("[SUB_CALC_ANGLE] No speed is defined!");
	if (!QI(ad_tspeed))
	{
		QBUILTIN(qb::dprint, QSTR(66924, "[SUB_CALC_ANGLE] No speed is defined!"));
	}
	// ad_destdelta = ad_destangle - self.angles;
	ad_destdelta = ad_destangle - E(G->self)->angles;
	// ad_len = vlen (ad_destdelta);
	ad_len = qbi::vlen(ad_destdelta);
	// ad_traveltime = ad_len / ad_tspeed;
	ad_traveltime = ad_len / ad_tspeed;
	// self.nextthink = self.ltime + ad_traveltime;
	QSETF(G->self, fld::nextthink, 444717, E(G->self)->ltime + ad_traveltime);
	// self.avelocity = ad_destdelta * (1 / ad_traveltime);
	v0 = ad_destdelta * (1.0f / ad_traveltime);
	QSETV3(G->self, fld::avelocity, 444721, v0);
	// self.ad_think1 = ad_func;
	QSETI(G->self, fld::ad_think1, 444723, ad_func);
	// self.finalangle = ad_destangle;
	QSETV3(G->self, fld::finalangle, 444725, ad_destangle);
	// self.think = ad_SUB_CalcAngleMoveDone;
	QSETI(G->self, fld::think, 444727, G->ad_SUB_CalcAngleMoveDone);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_subs.qc:273
void ad_SUB_CalcAngleMoveDone ()
{
	QCPP_ENTERF(9745, 9);
	// self.angles = self.finalangle;
	QSETV3(G->self, fld::angles, 444731, E(G->self)->finalangle);
	// self.avelocity = '0 0 0';
	QSETV3(G->self, fld::avelocity, 444733, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.nextthink = -1;
	QSETF(G->self, fld::nextthink, 444735, -1.0f);
	// if (self.ad_think1)
	if (E(G->self)->ad_think1)
	{
		// self.ad_think1();
		QCALLD(E(G->self)->ad_think1);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_subs.qc:285
void ad_SUB_CalcAngleMoveEnt (int ad_ent, glm::vec3 ad_destangle, float ad_tspeed, int ad_func)
{
	QCPP_ENTERF(9746, 6);
	int ad_stemp;
	// ad_stemp = self;
	ad_stemp = G->self;
	// self = ad_ent;
	G->self = ad_ent;
	// ad_SUB_CalcAngleMove (ad_destangle, ad_tspeed, ad_func);
	qc::ad_SUB_CalcAngleMove(ad_destangle, ad_tspeed, ad_func);
	// self = ad_stemp;
	G->self = ad_stemp;
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_subs.qc:295
void ad_DelayThink ()
{
	QCPP_ENTERF(9747, 2);
	// ad_activator = self.enemy;
	G->ad_activator = E(G->self)->enemy;
	// ad_SUB_UseTargets ();
	QCPP_CALL(444751, 0, qct::ad_SUB_UseTargets);
	// remove(self);
	I(OFS_PARM0) = G->self;
	QCPP_BUILTIN(444753, 1, 14); // remove
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_subs.qc:319
void ad_SUB_UseTargets ()
{
	QCPP_ENTERF(9748, 3);
	int ad_t, ad_stemp, ad_otemp, ad_act, t0, t1;
	// if (self.targetname != "") {
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		// if (self.targetname == self.target || self.targetname == self.ad_target2) {
		t1 = E(G->self)->target;
		t0 = QI(QCPP_SEQ(E(G->self)->targetname, t1));
		if (!t0)
		{
			t1 = QI(QCPP_SEQ(E(G->self)->targetname, E(G->self)->ad_target2));
		}
		if (QF(t0) || QF(t1))
		{
			// dprint("\n----------------------------------------\n");
			QBUILTIN(qb::dprint, QSTR(66925, "\n----------------------------------------\n"));
			// dprint("\b[USE_TARGET]\b target == targetname, really bad!!!\n");
			QBUILTIN(qb::dprint, QSTR(66926, "............ target == targetname, really bad!!!\n"));
			// dprint(self.classname);
			QBUILTIN(qb::dprint, QF(E(G->self)->classname));
			// dprint(" ("); dprint(self.targetname); dprint(") at ");
			QBUILTIN(qb::dprint, QSTR(54256, " ("));
			QBUILTIN(qb::dprint, QF(E(G->self)->targetname));
			QBUILTIN(qb::dprint, QSTR(66927, ") at "));
			// if (self.ad_bsporigin) dprint(vtos(ad_bmodel_origin(self)));
			if (E(G->self)->ad_bsporigin != 0.0f)
			{
				QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, qc::ad_bmodel_origin(G->self)));
				// else dprint(vtos(self.origin));
			}
			else
			{
				QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, E(G->self)->origin));
				// dprint("\ntarg ("); dprint(self.target);
			}
			QBUILTIN(qb::dprint, QSTR(66928, "\ntarg ("));
			QBUILTIN(qb::dprint, QF(E(G->self)->target));
			// dprint(") targ2 ("); dprint(self.ad_target2);
			QBUILTIN(qb::dprint, QSTR(66929, ") targ2 ("));
			QBUILTIN(qb::dprint, QF(E(G->self)->ad_target2));
			// dprint(") kill ("); dprint(self.killtarget);
			QBUILTIN(qb::dprint, QSTR(66930, ") kill ("));
			QBUILTIN(qb::dprint, QF(E(G->self)->killtarget));
			// dprint(")\n----------------------------------------\n");
			QBUILTIN(qb::dprint, QSTR(66931, ")\n----------------------------------------\n"));
			// return;
			QCPP_LEAVE(); return;
		}
		// if (self.delay) {
	}
	if (E(G->self)->delay != 0.0f)
	{
		// ad_t = spawn();
		ad_t = QBUILTINI(qb::spawn);
		// ad_t.classname = "DelayedUse";
		QSETI(ad_t, fld::classname, 444813, QSTR(54049, "DelayedUse"));
		// ad_t.ad_classtype = ad_CT_TRIGRELAYDELAY;
		QSETF(ad_t, fld::ad_classtype, 444815, G->ad_CT_TRIGRELAYDELAY);
		// ad_t.owner = self;
		QSETI(ad_t, fld::owner, 444817, G->self);
		// ad_t.nextthink = time + self.delay;
		QSETF(ad_t, fld::nextthink, 444821, G->time + E(G->self)->delay);
		// ad_t.think = ad_DelayThink;
		QSETI(ad_t, fld::think, 444823, G->ad_DelayThink);
		// ad_t.enemy = ad_activator;
		QSETI(ad_t, fld::enemy, 444825, G->ad_activator);
		// ad_t.message = self.message;
		QSETI(ad_t, fld::message, 444828, E(G->self)->message);
		// ad_t.killtarget = self.killtarget;
		QSETI(ad_t, fld::killtarget, 444831, E(G->self)->killtarget);
		// ad_t.target = self.target;
		QSETI(ad_t, fld::target, 444834, E(G->self)->target);
		// ad_t.ad_target2 = self.ad_target2;
		QSETI(ad_t, fld::ad_target2, 444837, E(G->self)->ad_target2);
		// ad_t.noise = self.noise;
		QSETI(ad_t, fld::noise, 444840, E(G->self)->noise);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_classtype == ad_CT_TRIGRELAYDELAY) {
	if (E(G->self)->ad_classtype == G->ad_CT_TRIGRELAYDELAY)
	{
		// if (self.owner.ad_estate & ad_ESTATE_DISABLE) return;
		if ((float)((int)E(E(G->self)->owner)->ad_estate & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			QCPP_LEAVE(); return;
		}
		// if (ad_activator.flags & ad_FL_CLIENT && self.message != "") {
	}
	t0 = QI((float)((int)E(G->ad_activator)->flags & (int)G->FL_CLIENT_));
	t1 = QI(QF(t0) != 0.0f);
	if (t1)
	{
		t1 = QI(QCPP_SNE(E(G->self)->message, QSTR(53425, "")));
	}
	if (QF(t0) && QF(t1))
	{
		// if (coop > 0) {
		if (G->coop > 0.0f)
		{
			// msg_entity = self;
			G->msg_entity = G->self;
			// WriteByte (ad_MSG_ALL, ad_SVC_CENTERPRINT);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_CELLS_);
			// WriteString (ad_MSG_ALL, self.message);
			qc::WriteString(G->VR_ATT_DAGGER_, QI(QF(E(G->self)->message)));
			// else ad_centerprint (ad_activator, self.message);
		}
		else
		{
			qc::ad_centerprint(G->ad_activator, QI(QF(E(G->self)->message)));
			// if (self.noise == "")
		}
		if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
		{
			// sound (ad_activator, ad_CHAN_VOICE, ad_SOUND_TALK, 1, ad_ATTN_NORM);
			qc::sound(G->ad_activator, G->VR_ATT_DAGGER_, G->ad_SOUND_TALK, 1.0f, G->TRUE_);
		}
		// if (self.killtarget != "") {
	}
	if (QI(QCPP_SNE(E(G->self)->killtarget, QSTR(53425, ""))))
	{
		// ad_t = find (world, targetname, self.killtarget);
		ad_t = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->killtarget));
		// while(ad_t) {
		for (;;)
		{
			QCPP_LOOP(1);
			if (!ad_t) break;
			// if (ad_t.flags & ad_FL_MONSTER && ad_t.health > 0) {
			t0 = QI((float)((int)E(ad_t)->flags & (int)G->FL_MONSTER_));
			t1 = QI(QF(t0) != 0.0f);
			if (t1)
			{
				t1 = QI(E(ad_t)->health > 0.0f);
			}
			if (QF(t0) && QF(t1))
			{
				// if (ad_t.ad_nomonstercount) {
				if (E(ad_t)->ad_nomonstercount != 0.0f)
				{
					// total_monsters = total_monsters + 1;
					G->total_monsters = G->total_monsters + 1.0f;
					// ad_update_hud_totals(ad_HUD_MONSTERS);
					qc::ad_update_hud_totals(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
				}
				// killed_monsters = killed_monsters + 1;
				G->killed_monsters = G->killed_monsters + 1.0f;
				// WriteByte (ad_MSG_ALL, ad_SVC_KILLEDMONSTER);
				qc::WriteByte(G->VR_ATT_DAGGER_, G->SVC_KILLEDMONSTER_);
			}
			// if (!(ad_t.flags & ad_FL_CLIENT)) {
			if (!QI((float)((int)E(ad_t)->flags & (int)G->FL_CLIENT_)))
			{
				// if (ad_t.ad_attachment) remove(ad_t.ad_attachment);
				if (E(ad_t)->ad_attachment)
				{
					QBUILTIN(qb::remove, QF(E(ad_t)->ad_attachment));
				}
				// if (ad_t.ad_attachment2) remove(ad_t.ad_attachment2);
				if (E(ad_t)->ad_attachment2)
				{
					QBUILTIN(qb::remove, QF(E(ad_t)->ad_attachment2));
				}
				// if (ad_t.ad_attachment3) remove(ad_t.ad_attachment3);
				if (E(ad_t)->ad_attachment3)
				{
					QBUILTIN(qb::remove, QF(E(ad_t)->ad_attachment3));
				}
				// if (ad_t.ad_entno_unique > 0) ad_t.ad_entno_unique = 0;
				if (E(ad_t)->ad_entno_unique > 0.0f)
				{
					QSETF(ad_t, fld::ad_entno_unique, 444927, 0.0f);
				}
				// remove (ad_t);
				QBUILTIN(qb::remove, ad_t);
			}
			// ad_t = find (ad_t, targetname, self.killtarget);
			ad_t = QBUILTINI(qb::find, ad_t, fld::targetname, QF(E(G->self)->killtarget));
		}
		// }
	}
	// if (self.target != "") {
	if (QI(QCPP_SNE(E(G->self)->target, QSTR(53425, ""))))
	{
		// ad_act = ad_activator; // ID Code - Never switch around, not sure why it is here?
		ad_act = G->ad_activator;
		// ad_t = find (world, targetname, self.target);
		ad_t = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
		// ad_stemp = self; ad_otemp = other;  // Store self/other
		ad_stemp = G->self;
		ad_otemp = G->other;
		// while(ad_t) {
		for (;;)
		{
			QCPP_LOOP(1);
			if (!ad_t) break;
			// if (ad_t.use != ad_SUB_Null) {
			if (E(ad_t)->use != G->ad_SUB_Null)
			{
				// if (ad_t.use) {
				if (E(ad_t)->use)
				{
					// self = ad_t; other = ad_stemp;  // Switch self/other
					G->self = ad_t;
					G->other = ad_stemp;
					// self.ad_activate = ad_stemp;   // used by the breakable system
					QSETI(G->self, fld::ad_activate, 444956, ad_stemp);
					// self.use ();     // fire trigger
					QCALLD(E(G->self)->use);
					// self = ad_stemp; other = ad_otemp; // restore self/other
					G->self = ad_stemp;
					G->other = ad_otemp;
					// ad_activator = ad_act;  // ID code - Never changed, why restore it?
					G->ad_activator = ad_act;
				}
				// ad_t = find (ad_t, targetname, self.target);
			}
			ad_t = QBUILTINI(qb::find, ad_t, fld::targetname, QF(E(G->self)->target));
		}
		// }
	}
	// if (self.ad_target2 != "") {
	if (QI(QCPP_SNE(E(G->self)->ad_target2, QSTR(53425, ""))))
	{
		// ad_act = ad_activator; // ID Code - Never switch around, not sure why it is here?
		ad_act = G->ad_activator;
		// ad_t = find (world, targetname, self.ad_target2);
		ad_t = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->ad_target2));
		// ad_stemp = self; ad_otemp = other;  // Store self/other
		ad_stemp = G->self;
		ad_otemp = G->other;
		// while(ad_t) {
		for (;;)
		{
			QCPP_LOOP(1);
			if (!ad_t) break;
			// if (ad_t.use != ad_SUB_Null) {
			if (E(ad_t)->use != G->ad_SUB_Null)
			{
				// if (ad_t.use) {
				if (E(ad_t)->use)
				{
					// self = ad_t; other = ad_stemp;// Switch self/other
					G->self = ad_t;
					G->other = ad_stemp;
					// self.ad_activate = ad_stemp; // used mostly by the breakable system
					QSETI(G->self, fld::ad_activate, 444988, ad_stemp);
					// self.use ();   // fire trigger
					QCALLD(E(G->self)->use);
					// self = ad_stemp; other = ad_otemp; // restore self/other
					G->self = ad_stemp;
					G->other = ad_otemp;
					// ad_activator = ad_act;  // ID code - Never changed, why restore it?
					G->ad_activator = ad_act;
				}
				// ad_t = find (ad_t, targetname, self.ad_target2);
			}
			ad_t = QBUILTINI(qb::find, ad_t, fld::targetname, QF(E(G->self)->ad_target2));
		}
		// }
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_subs.qc:471
void ad_SUB_AttackFinished (float ad_normal)
{
	QCPP_ENTERF(9749, 4);
	float ad_nightadj;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	int t0;
	// self.cnt = 0;   // reset checkfire counter
	QSETF(G->self, fld::cnt, 445002, 0.0f);
	// if (ad_skill == ad_SKILL_NIGHTMARE && self.enemy.ad_bossflag == ad_FALSE) {
	t0 = QI(G->ad_skill == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	if (t0)
	{
		t1 = QI(E(E(G->self)->enemy)->ad_bossflag == G->cVR_OffHand);
	}
	if (QF(t0) && QF(t1))
	{
		// ad_nightadj = 0.5 + (random()*0.25);
		t0 = QI(qbi::random() * 0.25f);
		ad_nightadj = 0.5f + QF(t0);
		// if (self.ad_minion_active) ad_nightadj = ad_nightadj + 0.25;
		if (E(G->self)->ad_minion_active != 0.0f)
		{
			ad_nightadj = ad_nightadj + 0.25f;
		}
		// if (self.ad_classtype == ad_CT_MONSHAM) ad_nightadj = 0.4;
		if (E(G->self)->ad_classtype == G->ad_CT_MONSHAM)
		{
			ad_nightadj = 0.400000006f;
		}
		// self.ad_attack_finished = time + (ad_normal*ad_nightadj);
		QSETF(G->self, fld::ad_attack_finished, 445024, G->time + (ad_normal * ad_nightadj));
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_attack_finished = time + ad_normal;
	QSETF(G->self, fld::ad_attack_finished, 445028, G->time + ad_normal);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_subs.qc:509
void ad_SUB_CheckRefire (int ad_thinkst)
{
	QCPP_ENTERF(9750, 2);
	float t0;
	// if (ad_skill != ad_SKILL_NIGHTMARE) return;
	if (G->ad_skill != G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.cnt == 1) return;
	if (E(G->self)->cnt == 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (!ad_visible (self.enemy)) return;
	t0 = qc::ad_visible(QI(QF(E(G->self)->enemy)));
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.cnt = 1;
	QSETF(G->self, fld::cnt, 445043, 1.0f);
	// self.think = ad_thinkst;
	QSETI(G->self, fld::think, 445045, ad_thinkst);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_subs.qc:573
void ad_play_teleport ()
{
	QCPP_ENTERF(9751, 1);
	float t0;
	// self.lip = random() * 5;
	t0 = qbi::random() * 5.0f;
	QSETF(G->self, fld::lip, 445050, t0);
	// if (self.lip < 1) self.noise = "misc/r_tele1.wav";
	if (E(G->self)->lip < 1.0f)
	{
		QSETI(G->self, fld::noise, 445055, QSTR(56854, "misc/r_tele1.wav"));
		// else if (self.lip < 2) self.noise = "misc/r_tele2.wav";
	}
	else if (E(G->self)->lip < 2.0f)
	{
		QSETI(G->self, fld::noise, 445061, QSTR(56855, "misc/r_tele2.wav"));
		// else if (self.lip < 3) self.noise = "misc/r_tele3.wav";
	}
	else if (E(G->self)->lip < 3.0f)
	{
		QSETI(G->self, fld::noise, 445067, QSTR(56856, "misc/r_tele3.wav"));
		// else if (self.lip < 4) self.noise = "misc/r_tele4.wav";
	}
	else if (E(G->self)->lip < 4.0f)
	{
		QSETI(G->self, fld::noise, 445073, QSTR(53948, "misc/r_tele4.wav"));
		// else self.noise = "misc/r_tele5.wav";
	}
	else
	{
		QSETI(G->self, fld::noise, 445076, QSTR(56857, "misc/r_tele5.wav"));
		// sound (self, ad_CHAN_VOICE, self.noise, 1, ad_ATTN_NORM);
	}
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	// self.nextthink = time + 2; // Allow time for the sound to finish
	QSETF(G->self, fld::nextthink, 445085, G->time + 2.0f);
	// self.think = ad_SUB_Remove; // tidy up function
	QSETI(G->self, fld::think, 445087, G->ad_SUB_Remove);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_subs.qc:588
void ad_spawn_tfog (glm::vec3 ad_org)
{
	QCPP_ENTERF(9752, 1);
	int ad_spawneffect;
	// ad_spawneffect = spawn ();
	ad_spawneffect = QBUILTINI(qb::spawn);
	// ad_spawneffect.origin = ad_org;
	QSETV3(ad_spawneffect, fld::origin, 445092, ad_org);
	// ad_spawneffect.nextthink = time + 0.2;
	QSETF(ad_spawneffect, fld::nextthink, 445095, G->time + 0.200000003f);
	// ad_spawneffect.think = ad_play_teleport;
	QSETI(ad_spawneffect, fld::think, 445097, G->ad_play_teleport);
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_TELEPORT);
	qc::WriteByte(G->cVR_OffHand, G->IID_WETSUIT_);
	// WriteCoord (ad_MSG_BROADCAST, ad_org_x);
	qc::WriteCoord(G->cVR_OffHand, ad_org.x);
	// WriteCoord (ad_MSG_BROADCAST, ad_org_y);
	qc::WriteCoord(G->cVR_OffHand, ad_org.y);
	// WriteCoord (ad_MSG_BROADCAST, ad_org_z);
	qc::WriteCoord(G->cVR_OffHand, ad_org.z);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_subs.qc:605
void ad_tdeath_touch ()
{
	QCPP_ENTERF(9753, 3);
	int t0;
	// if (other == self.owner) return;
	if (G->other == E(G->self)->owner)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_finished < time) return;
	if (E(G->self)->ad_attack_finished < G->time)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_ai_foundbreakable(self, other, ad_FALSE)) return;
	t0 = QI(qc::ad_ai_foundbreakable(G->self, G->other, G->cVR_OffHand) != 0.0f);
	if (t0)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.ad_bossflag == ad_TRUE) {
	if (E(G->other)->ad_bossflag == G->TRUE_)
	{
		// if (other.ad_classtype == ad_CT_MONIDSHUB) {
		if (E(G->other)->ad_classtype == G->ad_CT_MONIDSHUB)
		{
			// ad_T_Damage (other, self, self, ad_MEGADEATH, ad_NOARMOR);
			qc::ad_T_Damage(G->other, G->self, G->self, G->ad_MEGADEATH, G->VR_ATT_DAGGER_);
			// return;
			QCPP_LEAVE(); return;
		}
		// dprint("[TELEFRAG] Entity ("); dprint(self.owner.classname);
		QBUILTIN(qb::dprint, QSTR(66932, "[TELEFRAG] Entity ("));
		QBUILTIN(qb::dprint, QF(E(E(G->self)->owner)->classname));
		// dprint(") cannot kill boss!\n");
		QBUILTIN(qb::dprint, QSTR(66933, ") cannot kill boss!\n"));
		// ad_T_Damage (self.owner, self, self, ad_MEGADEATH, ad_NOARMOR);
		qc::ad_T_Damage(QI(QF(E(G->self)->owner)), G->self, G->self, G->ad_MEGADEATH, G->VR_ATT_DAGGER_);
		// self.ad_attack_finished = 0;
		QSETF(G->self, fld::ad_attack_finished, 445156, 0.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (other.flags & ad_FL_CLIENT) {
	if ((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// if (other.ad_invincible_finished > time) self.classname = "teledeath2";
		if (E(G->other)->ad_invincible_finished > G->time)
		{
			QSETI(G->self, fld::classname, 445166, QSTR(56630, "teledeath2"));
		}
		// if ( !(self.owner.flags & ad_FL_CLIENT) ) {
		if (!QI((float)((int)E(E(G->self)->owner)->flags & (int)G->FL_CLIENT_)))
		{
			// ad_T_Damage (self.owner, self, self, ad_MEGADEATH, ad_NOARMOR);
			qc::ad_T_Damage(QI(QF(E(G->self)->owner)), G->self, G->self, G->ad_MEGADEATH, G->VR_ATT_DAGGER_);
			// return;
			QCPP_LEAVE(); return;
		}
		// if (other.health) ad_T_Damage (other, self, self, ad_MEGADEATH, ad_NOARMOR);
	}
	if (E(G->other)->health != 0.0f)
	{
		qc::ad_T_Damage(G->other, G->self, G->self, G->ad_MEGADEATH, G->VR_ATT_DAGGER_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_subs.qc:652
void ad_spawn_tdeath (glm::vec3 ad_org, int ad_death_owner)
{
	QCPP_ENTERF(9754, 1);
	int ad_death;
	// ad_death = spawn();
	ad_death = QBUILTINI(qb::spawn);
	// ad_death.classname = "teledeath";
	QSETI(ad_death, fld::classname, 445191, QSTR(56628, "teledeath"));
	// ad_death.owner = ad_death_owner;
	QSETI(ad_death, fld::owner, 445193, ad_death_owner);
	// ad_death.movetype = ad_MOVETYPE_NONE;
	QSETF(ad_death, fld::movetype, 445195, 0.0f);
	// ad_death.solid = ad_SOLID_TRIGGER;
	QSETF(ad_death, fld::solid, 445197, G->TRUE_);
	// ad_death.angles = '0 0 0';
	QSETV3(ad_death, fld::angles, 445199, glm::vec3(0.0f, 0.0f, 0.0f));
	// setsize (ad_death, ad_death_owner.mins - '1 1 1', ad_death_owner.maxs + '1 1 1');
	QBUILTIN(qb::setsize, ad_death, E(ad_death_owner)->mins - glm::vec3(1.0f, 1.0f, 1.0f), E(ad_death_owner)->maxs + glm::vec3(1.0f, 1.0f, 1.0f));
	// setorigin (ad_death, ad_org);
	QBUILTIN(qb::setorigin, ad_death, ad_org);
	// ad_death.touch = ad_tdeath_touch;
	QSETI(ad_death, fld::touch, 445212, G->ad_tdeath_touch);
	// ad_death.nextthink = time + 0.2;
	QSETF(ad_death, fld::nextthink, 445215, G->time + 0.200000003f);
	// ad_death.ad_attack_finished = time + 0.3;
	QSETF(ad_death, fld::ad_attack_finished, 445218, G->time + 0.300000012f);
	// ad_death.think = ad_SUB_Remove;
	QSETI(ad_death, fld::think, 445220, G->ad_SUB_Remove);
	// force_retouch = 2;
	G->force_retouch = 2.0f;
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_SUB_Null ()
{
	float *const qg = qcvm->globals;
	qc::ad_SUB_Null ();
	QCPP_DONEG();
}
void ad_SUB_Remove ()
{
	float *const qg = qcvm->globals;
	qc::ad_SUB_Remove ();
	QCPP_DONEG();
}
void ad_SUB_Null_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_SUB_Null_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_TargetMovedir ()
{
	float *const qg = qcvm->globals;
	qc::ad_TargetMovedir (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_TargetMovedirReturn ()
{
	float *const qg = qcvm->globals;
	qc::ad_TargetMovedirReturn ();
	QCPP_DONEG();
}
void ad_SetMovedir ()
{
	float *const qg = qcvm->globals;
	qc::ad_SetMovedir ();
	QCPP_DONEG();
}
void ad_InitTrigger ()
{
	float *const qg = qcvm->globals;
	qc::ad_InitTrigger ();
	QCPP_DONEG();
}
void ad_SUB_FacingAngle_Tick ()
{
	float *const qg = qcvm->globals;
	qc::ad_SUB_FacingAngle_Tick ();
	QCPP_DONEG();
}
void ad_SUB_FacingAngle_Setup ()
{
	float *const qg = qcvm->globals;
	qc::ad_SUB_FacingAngle_Setup (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_SUB_CalcMove ()
{
	float *const qg = qcvm->globals;
	qc::ad_SUB_CalcMove (QV(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void ad_SUB_CalcMoveDone ()
{
	float *const qg = qcvm->globals;
	qc::ad_SUB_CalcMoveDone ();
	QCPP_DONEG();
}
void ad_SUB_CalcMoveEnt ()
{
	float *const qg = qcvm->globals;
	qc::ad_SUB_CalcMoveEnt (I(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2), I(OFS_PARM3));
	QCPP_DONEG();
}
void ad_SUB_MoveEntityDone ()
{
	float *const qg = qcvm->globals;
	qc::ad_SUB_MoveEntityDone ();
	QCPP_DONEG();
}
void ad_SUB_CalcMoveEntity ()
{
	float *const qg = qcvm->globals;
	qc::ad_SUB_CalcMoveEntity (QV(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void ad_SUB_CalcAngleMove ()
{
	float *const qg = qcvm->globals;
	qc::ad_SUB_CalcAngleMove (QV(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void ad_SUB_CalcAngleMoveDone ()
{
	float *const qg = qcvm->globals;
	qc::ad_SUB_CalcAngleMoveDone ();
	QCPP_DONEG();
}
void ad_SUB_CalcAngleMoveEnt ()
{
	float *const qg = qcvm->globals;
	qc::ad_SUB_CalcAngleMoveEnt (I(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2), I(OFS_PARM3));
	QCPP_DONEG();
}
void ad_DelayThink ()
{
	float *const qg = qcvm->globals;
	qc::ad_DelayThink ();
	QCPP_DONEG();
}
void ad_SUB_UseTargets ()
{
	float *const qg = qcvm->globals;
	qc::ad_SUB_UseTargets ();
	QCPP_DONEG();
}
void ad_SUB_AttackFinished ()
{
	float *const qg = qcvm->globals;
	qc::ad_SUB_AttackFinished (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_SUB_CheckRefire ()
{
	float *const qg = qcvm->globals;
	qc::ad_SUB_CheckRefire (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_play_teleport ()
{
	float *const qg = qcvm->globals;
	qc::ad_play_teleport ();
	QCPP_DONEG();
}
void ad_spawn_tfog ()
{
	float *const qg = qcvm->globals;
	qc::ad_spawn_tfog (QV(OFS_PARM0));
	QCPP_DONEG();
}
void ad_tdeath_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_tdeath_touch ();
	QCPP_DONEG();
}
void ad_spawn_tdeath ()
{
	float *const qg = qcvm->globals;
	qc::ad_spawn_tdeath (QV(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
} // namespace qct
