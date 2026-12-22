// ad_subs.cpp -- the game code of QuakeC's ad/ad_subs.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_subs.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int targetname = 91;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_SUB_Null = 9730;
constexpr int ad_SUB_Remove = 9731;
constexpr int ad_SUB_Null_pain = 9732;
constexpr int ad_TargetMovedir = 9733;
constexpr int ad_TargetMovedirReturn = 9734;
constexpr int ad_SetMovedir = 9735;
constexpr int ad_InitTrigger = 9736;
constexpr int ad_SUB_FacingAngle_Tick = 9737;
constexpr int ad_SUB_FacingAngle_Setup = 9738;
constexpr int ad_SUB_CalcMove = 9739;
constexpr int ad_SUB_CalcMoveDone = 9740;
constexpr int ad_SUB_MoveEntityDone = 9742;
constexpr int ad_SUB_CalcAngleMove = 9744;
constexpr int ad_SUB_CalcAngleMoveDone = 9745;
constexpr int ad_DelayThink = 9747;
constexpr int ad_SUB_UseTargets = 9748;
constexpr int ad_SUB_AttackFinished = 9749;
constexpr int ad_SUB_CheckRefire = 9750;
constexpr int ad_play_teleport = 9751;
constexpr int ad_spawn_tfog = 9752;
constexpr int ad_tdeath_touch = 9753;
constexpr int ad_spawn_tdeath = 9754;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm at {66927}; // ") at "
constexpr game::StrImm cannot_kill_boss_nl {66933}; // ") cannot kill boss!\n"
constexpr game::StrImm delayeduse {54049}; // "DelayedUse"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm kill {66930}; // ") kill ("
constexpr game::StrImm misc_r_tele1_wav {56854}; // "misc/r_tele1.wav"
constexpr game::StrImm misc_r_tele2_wav {56855}; // "misc/r_tele2.wav"
constexpr game::StrImm misc_r_tele3_wav {56856}; // "misc/r_tele3.wav"
constexpr game::StrImm misc_r_tele4_wav {53948}; // "misc/r_tele4.wav"
constexpr game::StrImm misc_r_tele5_wav {56857}; // "misc/r_tele5.wav"
constexpr game::StrImm nl_nl {66925}; // "\n----------------------------------------\n"
constexpr game::StrImm nl_nl_2 {66931}; // ")\n----------------------------------------\n"
constexpr game::StrImm nl_targ {66928}; // "\ntarg ("
constexpr game::StrImm space_lp {54256}; // " ("
constexpr game::StrImm sub_calc_angle_no_speed_is {66924}; // "[SUB_CALC_ANGLE] No speed is defined!"
constexpr game::StrImm targ2 {66929}; // ") targ2 ("
constexpr game::StrImm target_targetname_really_bad_nl {66926}; // "............ target == targetname, really bad!!!\n"
constexpr game::StrImm teledeath {56628}; // "teledeath"
constexpr game::StrImm teledeath2 {56630}; // "teledeath2"
constexpr game::StrImm telefrag_entity {66932}; // "[TELEFRAG] Entity ("
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_subs.qc:8
void ad_SUB_Null ()
{
	const FnFrame frame (fnum::ad_SUB_Null);
	// void() ad_SUB_Null = {};
}

// ad/ad_subs.qc:9
void ad_SUB_Remove (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SUB_Remove);
	// void() ad_SUB_Remove = {remove(self);};
	bi::remove (self);
}

// ad/ad_subs.qc:10
void ad_SUB_Null_pain (Ent, Ent, float)
{
	const FnFrame frame (fnum::ad_SUB_Null_pain);
	// void(entity ad_inflictor, entity ad_attacker, float ad_damage) ad_SUB_Null_pain = {};
}

// ad/ad_subs.qc:28
void ad_TargetMovedir (Ent self, Ent ad_targ, float ad_return_target)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_TargetMovedir);
	int ad_angle_dest;
	glm::vec3 ad_targ_origin, ad_angle_dest_origin;
	// if (ad_targ.ad_angletarget == "") return;
	if (QCPP_SEQ (E (ad_targ)->ad_angletarget, qstr::empty))
	{
		return;
	}
	// ad_angle_dest = find(world, targetname, ad_targ.ad_angletarget);
	ad_angle_dest = bi::find (G->world, fld::targetname, E (ad_targ)->ad_angletarget).ofs ();
	// if (ad_angle_dest) {
	if (ad_angle_dest)
	{
		// if (ad_targ.ad_bsporigin) ad_targ_origin = ad_bmodel_origin(ad_targ);
		if (E (ad_targ)->ad_bsporigin != 0.0f)
		{
			ad_targ_origin = qc::ad_bmodel_origin (ad_targ);
			// else ad_targ_origin = ad_targ.origin;
		}
		else
		{
			ad_targ_origin = E (ad_targ)->origin;
			// if (ad_angle_dest.ad_bsporigin) ad_angle_dest_origin = ad_bmodel_origin(ad_angle_dest);
		}
		if (E (ad_angle_dest)->ad_bsporigin != 0.0f)
		{
			ad_angle_dest_origin = qc::ad_bmodel_origin (Ent (ad_angle_dest));
			// else ad_angle_dest_origin = ad_angle_dest.origin;
		}
		else
		{
			ad_angle_dest_origin = E (ad_angle_dest)->origin;
			// self.movedir = normalize(ad_angle_dest_origin - ad_targ_origin);
		}
		self.set (&qfields::movedir, qbi::normalize (ad_angle_dest_origin - ad_targ_origin));
		// if (ad_return_target) {
		if (ad_return_target != 0.0f)
		{
			// self.ad_movetarget = ad_angle_dest; // Target entity
			self.set (&qfields::ad_movetarget, Ent (ad_angle_dest));
			// self.dest1 = ad_angle_dest_origin; // Target origin
			self.set (&qfields::dest1, ad_angle_dest_origin);
		}
		// };
	}
}

// ad/ad_subs.qc:56
void ad_TargetMovedirReturn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_TargetMovedirReturn);
	// void() ad_TargetMovedirReturn = { ad_TargetMovedir(self, ad_TRUE); };
	qc::ad_TargetMovedir (self, self, G->TRUE_);
}

// ad/ad_subs.qc:63
void ad_SetMovedir (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SetMovedir);
	// if (self.angles == '0 -1 0') self.movedir = '0 0 1';
	if (qveq (self->angles, glm::vec3 (0.0f, -1.0f, 0.0f)))
	{
		self.set (&qfields::movedir, glm::vec3 (0.0f, 0.0f, 1.0f));
		// else if (self.angles == '0 -2 0') self.movedir = '0 0 -1';
	}
	else if (qveq (self->angles, glm::vec3 (0.0f, -2.0f, 0.0f)))
	{
		self.set (&qfields::movedir, glm::vec3 (0.0f, 0.0f, -1.0f));
		// else {
		// makevectors (self.angles);
	}
	else
	{
		bi::makevectors (self->angles);
		// self.movedir = v_forward;
		self.set (&qfields::movedir, G->v_forward);
		// self.angles = '0 0 0';
	}
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	// };
}

// ad/ad_subs.qc:78
void ad_InitTrigger (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_InitTrigger);
	float t0;
	// if (!ad_CheckZeroVector(self.angles)) ad_SetMovedir();
	t0 = qc::ad_CheckZeroVector (self->angles);
	if (!QI (t0))
	{
		qc::ad_SetMovedir (self);
	}
	// self.solid = ad_SOLID_TRIGGER;
	self.set (&qfields::solid, G->TRUE_);
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.mdl = self.model;  // Save model for later
	self.set (&qfields::mdl, self->model);
	// setmodel (self, self.mdl); // set size and link into world
	bi::setmodel (self, self->mdl);
	// self.ad_bbmins = self.mins; // Save bmodel bounds for later
	self.set (&qfields::ad_bbmins, self->mins);
	// self.ad_bbmaxs = self.maxs;
	self.set (&qfields::ad_bbmaxs, self->maxs);
	// self.ad_bsporigin = ad_TRUE;  // bmodel origin 0,0,0
	self.set (&qfields::ad_bsporigin, G->TRUE_);
	// self.modelindex = 0;
	self.set (&qfields::modelindex, 0.0f);
	// self.model = "";   // hide bmodel surface
	self.set (&qfields::model, qstr::empty);
	// };
}

// ad/ad_subs.qc:100
void ad_SUB_FacingAngle_Tick ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SUB_FacingAngle_Tick);
	float t0;
	// self.ad_faceangle_time = self.ad_faceangle_time - self.ad_faceangle_div;
	t0 = E (G->self)->ad_faceangle_time - E (G->self)->ad_faceangle_div;
	game::self ().set (&qfields::ad_faceangle_time, t0);
	// if (self.ad_faceangle_time <= 0) ad_SUB_CalcMoveDone();
	if (E (G->self)->ad_faceangle_time <= 0.0f)
	{
		qc::ad_SUB_CalcMoveDone ();
		// };
		return;
	}
	// self.angles = self.angles + self.ad_faceangle_inc;
	game::self ().set (&qfields::angles, E (G->self)->angles + E (G->self)->ad_faceangle_inc);
	// if (self.ad_faceangle_time < self.ad_faceangle_div)
	if (E (G->self)->ad_faceangle_time < E (G->self)->ad_faceangle_div)
	{
		// self.nextthink = time + self.ad_faceangle_time;
		game::self ().set (&qfields::nextthink, G->time + E (G->self)->ad_faceangle_time);
		// else self.nextthink = time + self.ad_faceangle_div;
	}
	else
	{
		game::self ().set (&qfields::nextthink, G->time + E (G->self)->ad_faceangle_div);
		// self.think = ad_SUB_FacingAngle_Tick;
	}
	game::self ().set (&qfields::think, G->ad_SUB_FacingAngle_Tick);
	// };
}

// ad/ad_subs.qc:120
void ad_SUB_FacingAngle_Setup (Ent self, float ad_movetime)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SUB_FacingAngle_Setup);
	float ad_divtime;
	glm::vec3 ad_facediff, v0;
	// ad_facediff = ad_vectormod(self.finalangle - self.angles);
	ad_facediff = qc::ad_vectormod (self->finalangle - self->angles);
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
	if (self->ad_faceangle_div < 0.0199999996f)
	{
		self.set (&qfields::ad_faceangle_div, 0.0500000007f);
	}
	// ad_divtime = ad_movetime / self.ad_faceangle_div;
	ad_divtime = ad_movetime / self->ad_faceangle_div;
	// self.ad_faceangle_inc = ad_facediff / ad_divtime;
	v0 = ad_facediff * (1.0f / ad_divtime);
	self.set (&qfields::ad_faceangle_inc, v0);
	// self.ad_faceangle_time = ad_movetime;
	self.set (&qfields::ad_faceangle_time, ad_movetime);
	// self.nextthink = time + self.ad_faceangle_div;
	self.set (&qfields::nextthink, G->time + self->ad_faceangle_div);
	// self.think = ad_SUB_FacingAngle_Tick;
	self.set (&qfields::think, G->ad_SUB_FacingAngle_Tick);
	// };
}

// ad/ad_subs.qc:144
void ad_SUB_CalcMove (Ent self, glm::vec3 ad_tdest, float ad_tspeed, game::Fn ad_func)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SUB_CalcMove);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float ad_len, ad_traveltime;
	int t0;
	glm::vec3 ad_vdestdelta, v0;
	// if (!ad_tspeed) ad_tspeed = 40;   // Create default speed if none specified
	if (!QI (ad_tspeed))
	{
		ad_tspeed = 40.0f;
	}
	// self.ad_think1 = ad_func;     // Finished moving function
	self.set (&qfields::ad_think1, ad_func);
	// self.ad_finaldest = ad_tdest;    // Final origin (Overwrite existing values)
	self.set (&qfields::ad_finaldest, ad_tdest);
	// self.think = ad_SUB_CalcMoveDone;  // Tidy up function
	self.set (&qfields::think, G->ad_SUB_CalcMoveDone);
	// ad_vdestdelta = ad_tdest - self.origin; // set destdelta to the vector needed to move
	ad_vdestdelta = ad_tdest - self->origin;
	// ad_len = vlen (ad_vdestdelta);   // calculate length of vector
	ad_len = qbi::vlen (ad_vdestdelta);
	// ad_traveltime = ad_len / ad_tspeed;   // divide by speed to get time to reach dest
	ad_traveltime = ad_len / ad_tspeed;
	// if (self.ad_faceangle > 0 && self.ad_bsporigin > 0) self.ad_faceangle = ad_FALSE;
	t0 = QI (self->ad_faceangle > 0.0f);
	if (t0)
	{
		t1 = self->ad_bsporigin > 0.0f;
	}
	if (QF (t0) && t1)
	{
		self.set (&qfields::ad_faceangle, 0.0f);
	}
	// if (ad_traveltime < 0.1 || ad_tdest == self.origin) {
	t0 = QI (ad_traveltime < 0.100000001f);
	if (!t0)
	{
		t1 = qveq (ad_tdest, self->origin);
	}
	if (QF (t0) || t1)
	{
		// if (self.ad_faceangle > 0) self.angles = self.finalangle;
		if (self->ad_faceangle > 0.0f)
		{
			self.set (&qfields::angles, self->finalangle);
		}
		// self.velocity = '0 0 0';
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// if (self.ad_bsporigin > 0) self.nextthink = self.ltime + 0.1;
		if (self->ad_bsporigin > 0.0f)
		{
			self.set (&qfields::nextthink, self->ltime + 0.100000001f);
			// return;
			return;
		}
		// else self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// return;
		return;
	}
	// self.velocity = ad_vdestdelta * (1/ad_traveltime); // qcc won't take vec/float
	v0 = ad_vdestdelta * (1.0f / ad_traveltime);
	self.set (&qfields::velocity, v0);
	// if (self.ad_bsporigin > 0) self.nextthink = self.ltime + ad_traveltime;
	if (self->ad_bsporigin > 0.0f)
	{
		self.set (&qfields::nextthink, self->ltime + ad_traveltime);
		// else self.nextthink = time + ad_traveltime;
	}
	else
	{
		self.set (&qfields::nextthink, G->time + ad_traveltime);
		// if (self.ad_faceangle > 0) ad_SUB_FacingAngle_Setup(ad_traveltime);
	}
	if (self->ad_faceangle > 0.0f)
	{
		qc::ad_SUB_FacingAngle_Setup (self, ad_traveltime);
	}
	// };
}

// ad/ad_subs.qc:182
void ad_SUB_CalcMoveDone ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SUB_CalcMoveDone);
	// self.velocity = '0 0 0';
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// setorigin(self, self.ad_finaldest);
	bi::setorigin (G->self, E (G->self)->ad_finaldest);
	// self.nextthink = -1;
	game::self ().set (&qfields::nextthink, -1.0f);
	// if (self.ad_think1) self.ad_think1();
	if (E (G->self)->ad_think1)
	{
		QCALLD (E (G->self)->ad_think1);
	}
	// };
}

// ad/ad_subs.qc:209
void ad_SUB_MoveEntityDone ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SUB_MoveEntityDone);
	// self.movetype = self.ad_classmove;
	game::self ().set (&qfields::movetype, E (G->self)->ad_classmove);
	// ad_SUB_CalcMoveDone();
	qc::ad_SUB_CalcMoveDone ();
	// };
}

// ad/ad_subs.qc:243
void ad_SUB_CalcAngleMove (Ent self, glm::vec3 ad_destangle, float ad_tspeed, game::Fn ad_func)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SUB_CalcAngleMove);
	float ad_len, ad_traveltime;
	glm::vec3 ad_destdelta, v0;
	// if (!ad_tspeed)  dprint("[SUB_CALC_ANGLE] No speed is defined!");
	if (!QI (ad_tspeed))
	{
		bi::dprint (qstr::sub_calc_angle_no_speed_is);
	}
	// ad_destdelta = ad_destangle - self.angles;
	ad_destdelta = ad_destangle - self->angles;
	// ad_len = vlen (ad_destdelta);
	ad_len = qbi::vlen (ad_destdelta);
	// ad_traveltime = ad_len / ad_tspeed;
	ad_traveltime = ad_len / ad_tspeed;
	// self.nextthink = self.ltime + ad_traveltime;
	self.set (&qfields::nextthink, self->ltime + ad_traveltime);
	// self.avelocity = ad_destdelta * (1 / ad_traveltime);
	v0 = ad_destdelta * (1.0f / ad_traveltime);
	self.set (&qfields::avelocity, v0);
	// self.ad_think1 = ad_func;
	self.set (&qfields::ad_think1, ad_func);
	// self.finalangle = ad_destangle;
	self.set (&qfields::finalangle, ad_destangle);
	// self.think = ad_SUB_CalcAngleMoveDone;
	self.set (&qfields::think, G->ad_SUB_CalcAngleMoveDone);
	// };
}

// ad/ad_subs.qc:273
void ad_SUB_CalcAngleMoveDone ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SUB_CalcAngleMoveDone);
	// self.angles = self.finalangle;
	game::self ().set (&qfields::angles, E (G->self)->finalangle);
	// self.avelocity = '0 0 0';
	game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.nextthink = -1;
	game::self ().set (&qfields::nextthink, -1.0f);
	// if (self.ad_think1)
	if (E (G->self)->ad_think1)
	{
		// self.ad_think1();
		QCALLD (E (G->self)->ad_think1);
	}
	// };
}

// ad/ad_subs.qc:295
void ad_DelayThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_DelayThink);
	const Ent self = game::self ();
	// ad_activator = self.enemy;
	G->ad_activator = self->enemy;
	// ad_SUB_UseTargets ();
	qc::ad_SUB_UseTargets ();
	// remove(self);
	bi::remove (G->self);
	// };
}

// ad/ad_subs.qc:319
void ad_SUB_UseTargets ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SUB_UseTargets);
	int ad_t, ad_stemp, ad_otemp, ad_act, t0, t1;
	// if (self.targetname != "") {
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		// if (self.targetname == self.target || self.targetname == self.ad_target2) {
		t1 = E (G->self)->target.id ();
		t0 = QI (QCPP_SEQ (E (G->self)->targetname, t1));
		if (!t0)
		{
			t1 = QI (QCPP_SEQ (E (G->self)->targetname, E (G->self)->ad_target2));
		}
		if (QF (t0) || QF (t1))
		{
			// dprint("\n----------------------------------------\n");
			// dprint("\b[USE_TARGET]\b target == targetname, really bad!!!\n");
			// dprint(self.classname);
			// dprint(" ("); dprint(self.targetname); dprint(") at ");
			game::dprint (qstr::nl_nl,
			              qstr::target_targetname_really_bad_nl,
			              E (G->self)->classname,
			              qstr::space_lp,
			              E (G->self)->targetname,
			              qstr::at);
			// if (self.ad_bsporigin) dprint(vtos(ad_bmodel_origin(self)));
			if (E (G->self)->ad_bsporigin != 0.0f)
			{
				bi::dprint (bi::vtos (qc::ad_bmodel_origin (G->self)));
				// else dprint(vtos(self.origin));
			}
			else
			{
				game::dprint (E (G->self)->origin);
				// dprint("\ntarg ("); dprint(self.target);
			}
			// dprint(") targ2 ("); dprint(self.ad_target2);
			// dprint(") kill ("); dprint(self.killtarget);
			// dprint(")\n----------------------------------------\n");
			game::dprint (qstr::nl_targ,
			              E (G->self)->target,
			              qstr::targ2,
			              E (G->self)->ad_target2,
			              qstr::kill,
			              E (G->self)->killtarget,
			              qstr::nl_nl_2);
			// return;
			return;
		}
		// if (self.delay) {
	}
	if (E (G->self)->delay != 0.0f)
	{
		// ad_t = spawn();
		ad_t = bi::spawn ().ofs ();
		// ad_t.classname = "DelayedUse";
		Ent (ad_t).set (&qfields::classname, qstr::delayeduse);
		// ad_t.ad_classtype = ad_CT_TRIGRELAYDELAY;
		Ent (ad_t).set (&qfields::ad_classtype, G->ad_CT_TRIGRELAYDELAY);
		// ad_t.owner = self;
		Ent (ad_t).set (&qfields::owner, G->self);
		// ad_t.nextthink = time + self.delay;
		Ent (ad_t).set (&qfields::nextthink, G->time + E (G->self)->delay);
		// ad_t.think = ad_DelayThink;
		Ent (ad_t).set (&qfields::think, G->ad_DelayThink);
		// ad_t.enemy = ad_activator;
		Ent (ad_t).set (&qfields::enemy, G->ad_activator);
		// ad_t.message = self.message;
		Ent (ad_t).set (&qfields::message, E (G->self)->message);
		// ad_t.killtarget = self.killtarget;
		Ent (ad_t).set (&qfields::killtarget, E (G->self)->killtarget);
		// ad_t.target = self.target;
		Ent (ad_t).set (&qfields::target, E (G->self)->target);
		// ad_t.ad_target2 = self.ad_target2;
		Ent (ad_t).set (&qfields::ad_target2, E (G->self)->ad_target2);
		// ad_t.noise = self.noise;
		Ent (ad_t).set (&qfields::noise, E (G->self)->noise);
		// return;
		return;
	}
	// if (self.ad_classtype == ad_CT_TRIGRELAYDELAY) {
	if (E (G->self)->ad_classtype == G->ad_CT_TRIGRELAYDELAY)
	{
		// if (self.owner.ad_estate & ad_ESTATE_DISABLE) return;
		if ((float)((int)E (E (G->self)->owner)->ad_estate & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			return;
		}
		// if (ad_activator.flags & ad_FL_CLIENT && self.message != "") {
	}
	t0 = QI ((float)((int)E (G->ad_activator)->flags & (int)G->FL_CLIENT_));
	t1 = QI (QF (t0) != 0.0f);
	if (t1)
	{
		t1 = QI (QCPP_SNE (E (G->self)->message, qstr::empty));
	}
	if (QF (t0) && QF (t1))
	{
		// if (coop > 0) {
		if (G->coop > 0.0f)
		{
			// msg_entity = self; (the message is everyone's)
			// WriteByte (ad_MSG_ALL, ad_SVC_CENTERPRINT);
			qc::WriteByte (to::everyone (), G->IID_CELLS_);
			// WriteString (ad_MSG_ALL, self.message);
			qc::WriteString (to::everyone (), game::Str (QI (E (G->self)->message.bits ())));
			// else ad_centerprint (ad_activator, self.message);
		}
		else
		{
			qc::ad_centerprint (G->ad_activator, game::Str (QI (E (G->self)->message.bits ())));
			// if (self.noise == "")
		}
		if (QCPP_SEQ (E (G->self)->noise, qstr::empty))
		{
			// sound (ad_activator, ad_CHAN_VOICE, ad_SOUND_TALK, 1, ad_ATTN_NORM);
			qc::sound (G->ad_activator, G->VR_ATT_DAGGER_, game::Str (G->ad_SOUND_TALK), 1.0f, G->TRUE_);
		}
		// if (self.killtarget != "") {
	}
	if (QI (QCPP_SNE (E (G->self)->killtarget, qstr::empty)))
	{
		// ad_t = find (world, targetname, self.killtarget);
		ad_t = bi::find (G->world, fld::targetname, E (G->self)->killtarget).ofs ();
		// while(ad_t) {
		for (;;)
		{
			frame.loop ();
			if (!ad_t)
				break;
			// if (ad_t.flags & ad_FL_MONSTER && ad_t.health > 0) {
			t0 = QI ((float)((int)E (ad_t)->flags & (int)G->FL_MONSTER_));
			t1 = QI (QF (t0) != 0.0f);
			if (t1)
			{
				t1 = QI (E (ad_t)->health > 0.0f);
			}
			if (QF (t0) && QF (t1))
			{
				// if (ad_t.ad_nomonstercount) {
				if (E (ad_t)->ad_nomonstercount != 0.0f)
				{
					// total_monsters = total_monsters + 1;
					G->total_monsters = G->total_monsters + 1.0f;
					// ad_update_hud_totals(ad_HUD_MONSTERS);
					qc::ad_update_hud_totals (G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
				}
				// killed_monsters = killed_monsters + 1;
				G->killed_monsters = G->killed_monsters + 1.0f;
				// WriteByte (ad_MSG_ALL, ad_SVC_KILLEDMONSTER);
				qc::WriteByte (to::everyone (), G->SVC_KILLEDMONSTER_);
			}
			// if (!(ad_t.flags & ad_FL_CLIENT)) {
			if (!QI ((float)((int)E (ad_t)->flags & (int)G->FL_CLIENT_)))
			{
				// if (ad_t.ad_attachment) remove(ad_t.ad_attachment);
				if (E (ad_t)->ad_attachment)
				{
					bi::remove (E (ad_t)->ad_attachment);
				}
				// if (ad_t.ad_attachment2) remove(ad_t.ad_attachment2);
				if (E (ad_t)->ad_attachment2)
				{
					bi::remove (E (ad_t)->ad_attachment2);
				}
				// if (ad_t.ad_attachment3) remove(ad_t.ad_attachment3);
				if (E (ad_t)->ad_attachment3)
				{
					bi::remove (E (ad_t)->ad_attachment3);
				}
				// if (ad_t.ad_entno_unique > 0) ad_t.ad_entno_unique = 0;
				if (E (ad_t)->ad_entno_unique > 0.0f)
				{
					Ent (ad_t).set (&qfields::ad_entno_unique, 0.0f);
				}
				// remove (ad_t);
				bi::remove (Ent (ad_t));
			}
			// ad_t = find (ad_t, targetname, self.killtarget);
			ad_t = bi::find (Ent (ad_t), fld::targetname, E (G->self)->killtarget).ofs ();
		}
		// }
	}
	// if (self.target != "") {
	if (QI (QCPP_SNE (E (G->self)->target, qstr::empty)))
	{
		// ad_act = ad_activator; // ID Code - Never switch around, not sure why it is here?
		ad_act = G->ad_activator.ofs ();
		// ad_t = find (world, targetname, self.target);
		ad_t = bi::find (G->world, fld::targetname, E (G->self)->target).ofs ();
		// ad_stemp = self; ad_otemp = other;  // Store self/other
		ad_stemp = G->self.ofs ();
		ad_otemp = G->other.ofs ();
		// while(ad_t) {
		for (;;)
		{
			frame.loop ();
			if (!ad_t)
				break;
			// if (ad_t.use != ad_SUB_Null) {
			if (E (ad_t)->use != G->ad_SUB_Null)
			{
				// if (ad_t.use) {
				if (E (ad_t)->use)
				{
					// self = ad_t; other = ad_stemp;  // Switch self/other
					G->self = Ent (ad_t);
					G->other = Ent (ad_stemp);
					// self.ad_activate = ad_stemp;   // used by the breakable system
					game::self ().set (&qfields::ad_activate, Ent (ad_stemp));
					// self.use ();     // fire trigger
					QCALLD (E (G->self)->use);
					// self = ad_stemp; other = ad_otemp; // restore self/other
					G->self = Ent (ad_stemp);
					G->other = Ent (ad_otemp);
					// ad_activator = ad_act;  // ID code - Never changed, why restore it?
					G->ad_activator = Ent (ad_act);
				}
				// ad_t = find (ad_t, targetname, self.target);
			}
			ad_t = bi::find (Ent (ad_t), fld::targetname, E (G->self)->target).ofs ();
		}
		// }
	}
	// if (self.ad_target2 != "") {
	if (QI (QCPP_SNE (E (G->self)->ad_target2, qstr::empty)))
	{
		// ad_act = ad_activator; // ID Code - Never switch around, not sure why it is here?
		ad_act = G->ad_activator.ofs ();
		// ad_t = find (world, targetname, self.ad_target2);
		ad_t = bi::find (G->world, fld::targetname, E (G->self)->ad_target2).ofs ();
		// ad_stemp = self; ad_otemp = other;  // Store self/other
		ad_stemp = G->self.ofs ();
		ad_otemp = G->other.ofs ();
		// while(ad_t) {
		for (;;)
		{
			frame.loop ();
			if (!ad_t)
				break;
			// if (ad_t.use != ad_SUB_Null) {
			if (E (ad_t)->use != G->ad_SUB_Null)
			{
				// if (ad_t.use) {
				if (E (ad_t)->use)
				{
					// self = ad_t; other = ad_stemp;// Switch self/other
					G->self = Ent (ad_t);
					G->other = Ent (ad_stemp);
					// self.ad_activate = ad_stemp; // used mostly by the breakable system
					game::self ().set (&qfields::ad_activate, Ent (ad_stemp));
					// self.use ();   // fire trigger
					QCALLD (E (G->self)->use);
					// self = ad_stemp; other = ad_otemp; // restore self/other
					G->self = Ent (ad_stemp);
					G->other = Ent (ad_otemp);
					// ad_activator = ad_act;  // ID code - Never changed, why restore it?
					G->ad_activator = Ent (ad_act);
				}
				// ad_t = find (ad_t, targetname, self.ad_target2);
			}
			ad_t = bi::find (Ent (ad_t), fld::targetname, E (G->self)->ad_target2).ofs ();
		}
		// }
	}
	// };
}

// ad/ad_subs.qc:471
void ad_SUB_AttackFinished (Ent self, float ad_normal)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SUB_AttackFinished);
	float ad_nightadj;
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	int t0;
	// self.cnt = 0;   // reset checkfire counter
	self.set (&qfields::cnt, 0.0f);
	// if (ad_skill == ad_SKILL_NIGHTMARE && self.enemy.ad_bossflag == ad_FALSE) {
	t0 = QI (G->ad_skill == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	if (t0)
	{
		t1 = QI (E (self->enemy)->ad_bossflag == G->cVR_OffHand);
	}
	if (QF (t0) && QF (t1))
	{
		// ad_nightadj = 0.5 + (random()*0.25);
		t0 = QI (qbi::random () * 0.25f);
		ad_nightadj = 0.5f + QF (t0);
		// if (self.ad_minion_active) ad_nightadj = ad_nightadj + 0.25;
		if (self->ad_minion_active != 0.0f)
		{
			ad_nightadj = ad_nightadj + 0.25f;
		}
		// if (self.ad_classtype == ad_CT_MONSHAM) ad_nightadj = 0.4;
		if (self->ad_classtype == G->ad_CT_MONSHAM)
		{
			ad_nightadj = 0.400000006f;
		}
		// self.ad_attack_finished = time + (ad_normal*ad_nightadj);
		self.set (&qfields::ad_attack_finished, G->time + (ad_normal * ad_nightadj));
		// };
		return;
	}
	// else self.ad_attack_finished = time + ad_normal;
	self.set (&qfields::ad_attack_finished, G->time + ad_normal);
	// };
}

// ad/ad_subs.qc:509
void ad_SUB_CheckRefire (Ent self, game::Fn ad_thinkst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SUB_CheckRefire);
	float t0;
	// if (ad_skill != ad_SKILL_NIGHTMARE) return;
	if (G->ad_skill != G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return;
	}
	// if (self.cnt == 1) return;
	if (self->cnt == 1.0f)
	{
		return;
	}
	// if (!ad_visible (self.enemy)) return;
	t0 = qc::ad_visible (self, self->enemy);
	if (!QI (t0))
	{
		return;
	}
	// self.cnt = 1;
	self.set (&qfields::cnt, 1.0f);
	// self.think = ad_thinkst;
	self.set (&qfields::think, ad_thinkst);
	// };
}

// ad/ad_subs.qc:573
void ad_play_teleport (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_play_teleport);
	float t0;
	// self.lip = random() * 5;
	t0 = qbi::random () * 5.0f;
	self.set (&qfields::lip, t0);
	// if (self.lip < 1) self.noise = "misc/r_tele1.wav";
	if (self->lip < 1.0f)
	{
		self.set (&qfields::noise, qstr::misc_r_tele1_wav);
		// else if (self.lip < 2) self.noise = "misc/r_tele2.wav";
	}
	else if (self->lip < 2.0f)
	{
		self.set (&qfields::noise, qstr::misc_r_tele2_wav);
		// else if (self.lip < 3) self.noise = "misc/r_tele3.wav";
	}
	else if (self->lip < 3.0f)
	{
		self.set (&qfields::noise, qstr::misc_r_tele3_wav);
		// else if (self.lip < 4) self.noise = "misc/r_tele4.wav";
	}
	else if (self->lip < 4.0f)
	{
		self.set (&qfields::noise, qstr::misc_r_tele4_wav);
		// else self.noise = "misc/r_tele5.wav";
	}
	else
	{
		self.set (&qfields::noise, qstr::misc_r_tele5_wav);
		// sound (self, ad_CHAN_VOICE, self.noise, 1, ad_ATTN_NORM);
	}
	qc::sound (self, G->VR_ATT_DAGGER_, self->noise, 1.0f, G->TRUE_);
	// self.nextthink = time + 2; // Allow time for the sound to finish
	self.set (&qfields::nextthink, G->time + 2.0f);
	// self.think = ad_SUB_Remove; // tidy up function
	self.set (&qfields::think, G->ad_SUB_Remove);
	// };
}

// ad/ad_subs.qc:588
void ad_spawn_tfog (glm::vec3 ad_org)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_spawn_tfog);
	int ad_spawneffect;
	// ad_spawneffect = spawn ();
	ad_spawneffect = bi::spawn ().ofs ();
	// ad_spawneffect.origin = ad_org;
	Ent (ad_spawneffect).set (&qfields::origin, ad_org);
	// ad_spawneffect.nextthink = time + 0.2;
	Ent (ad_spawneffect).set (&qfields::nextthink, G->time + 0.200000003f);
	// ad_spawneffect.think = ad_play_teleport;
	Ent (ad_spawneffect).set (&qfields::think, G->ad_play_teleport);
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_TELEPORT);
	qc::WriteByte (to::everyoneLossy (), G->IID_WETSUIT_);
	// WriteCoord (ad_MSG_BROADCAST, ad_org_x);
	qc::WriteCoord (to::everyoneLossy (), ad_org.x);
	// WriteCoord (ad_MSG_BROADCAST, ad_org_y);
	qc::WriteCoord (to::everyoneLossy (), ad_org.y);
	// WriteCoord (ad_MSG_BROADCAST, ad_org_z);
	qc::WriteCoord (to::everyoneLossy (), ad_org.z);
	// };
}

// ad/ad_subs.qc:605
void ad_tdeath_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_tdeath_touch);
	int t0;
	// if (other == self.owner) return;
	if (G->other == E (G->self)->owner)
	{
		return;
	}
	// if (self.ad_attack_finished < time) return;
	if (E (G->self)->ad_attack_finished < G->time)
	{
		return;
	}
	// if (ad_ai_foundbreakable(self, other, ad_FALSE)) return;
	t0 = QI (qc::ad_ai_foundbreakable (G->self, G->other, G->cVR_OffHand) != 0.0f);
	if (t0)
	{
		return;
	}
	// if (other.ad_bossflag == ad_TRUE) {
	if (E (G->other)->ad_bossflag == G->TRUE_)
	{
		// if (other.ad_classtype == ad_CT_MONIDSHUB) {
		if (E (G->other)->ad_classtype == G->ad_CT_MONIDSHUB)
		{
			// ad_T_Damage (other, self, self, ad_MEGADEATH, ad_NOARMOR);
			qc::ad_T_Damage (G->other, G->self, G->self, G->ad_MEGADEATH, G->VR_ATT_DAGGER_);
			// return;
			return;
		}
		// dprint("[TELEFRAG] Entity ("); dprint(self.owner.classname);
		// dprint(") cannot kill boss!\n");
		game::dprint (qstr::telefrag_entity, E (E (G->self)->owner)->classname, qstr::cannot_kill_boss_nl);
		// ad_T_Damage (self.owner, self, self, ad_MEGADEATH, ad_NOARMOR);
		qc::ad_T_Damage (Ent (QI (E (G->self)->owner.bits ())), G->self, G->self, G->ad_MEGADEATH, G->VR_ATT_DAGGER_);
		// self.ad_attack_finished = 0;
		game::self ().set (&qfields::ad_attack_finished, 0.0f);
		// return;
		return;
	}
	// if (other.flags & ad_FL_CLIENT) {
	if ((float)((int)E (G->other)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// if (other.ad_invincible_finished > time) self.classname = "teledeath2";
		if (E (G->other)->ad_invincible_finished > G->time)
		{
			game::self ().set (&qfields::classname, qstr::teledeath2);
		}
		// if ( !(self.owner.flags & ad_FL_CLIENT) ) {
		if (!QI ((float)((int)E (E (G->self)->owner)->flags & (int)G->FL_CLIENT_)))
		{
			// ad_T_Damage (self.owner, self, self, ad_MEGADEATH, ad_NOARMOR);
			qc::ad_T_Damage (Ent (QI (E (G->self)->owner.bits ())), G->self, G->self, G->ad_MEGADEATH, G->VR_ATT_DAGGER_);
			// return;
			return;
		}
		// if (other.health) ad_T_Damage (other, self, self, ad_MEGADEATH, ad_NOARMOR);
	}
	if (E (G->other)->health != 0.0f)
	{
		qc::ad_T_Damage (G->other, G->self, G->self, G->ad_MEGADEATH, G->VR_ATT_DAGGER_);
	}
	// };
}

// ad/ad_subs.qc:652
void ad_spawn_tdeath (glm::vec3 ad_org, Ent ad_death_owner)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_spawn_tdeath);
	int ad_death;
	// ad_death = spawn();
	ad_death = bi::spawn ().ofs ();
	// ad_death.classname = "teledeath";
	Ent (ad_death).set (&qfields::classname, qstr::teledeath);
	// ad_death.owner = ad_death_owner;
	Ent (ad_death).set (&qfields::owner, ad_death_owner);
	// ad_death.movetype = ad_MOVETYPE_NONE;
	Ent (ad_death).set (&qfields::movetype, 0.0f);
	// ad_death.solid = ad_SOLID_TRIGGER;
	Ent (ad_death).set (&qfields::solid, G->TRUE_);
	// ad_death.angles = '0 0 0';
	Ent (ad_death).set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	// setsize (ad_death, ad_death_owner.mins - '1 1 1', ad_death_owner.maxs + '1 1 1');
	bi::setsize (Ent (ad_death),
	             E (ad_death_owner)->mins - glm::vec3 (1.0f, 1.0f, 1.0f),
	             E (ad_death_owner)->maxs + glm::vec3 (1.0f, 1.0f, 1.0f));
	// setorigin (ad_death, ad_org);
	bi::setorigin (Ent (ad_death), ad_org);
	// ad_death.touch = ad_tdeath_touch;
	Ent (ad_death).set (&qfields::touch, G->ad_tdeath_touch);
	// ad_death.nextthink = time + 0.2;
	Ent (ad_death).set (&qfields::nextthink, G->time + 0.200000003f);
	// ad_death.ad_attack_finished = time + 0.3;
	Ent (ad_death).set (&qfields::ad_attack_finished, G->time + 0.300000012f);
	// ad_death.think = ad_SUB_Remove;
	Ent (ad_death).set (&qfields::think, G->ad_SUB_Remove);
	// force_retouch = 2;
	G->force_retouch = 2.0f;
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_SUB_Null ()
{
	float* const qg = qcvm->globals;
	qc::ad_SUB_Null ();
	QCPP_DONEG ();
}
void ad_SUB_Remove ()
{
	float* const qg = qcvm->globals;
	qc::ad_SUB_Remove (game::self ());
	QCPP_DONEG ();
}
void ad_SUB_Null_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_SUB_Null_pain (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_TargetMovedir ()
{
	float* const qg = qcvm->globals;
	qc::ad_TargetMovedir (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_TargetMovedirReturn ()
{
	float* const qg = qcvm->globals;
	qc::ad_TargetMovedirReturn (game::self ());
	QCPP_DONEG ();
}
void ad_SetMovedir ()
{
	float* const qg = qcvm->globals;
	qc::ad_SetMovedir (game::self ());
	QCPP_DONEG ();
}
void ad_InitTrigger ()
{
	float* const qg = qcvm->globals;
	qc::ad_InitTrigger (game::self ());
	QCPP_DONEG ();
}
void ad_SUB_FacingAngle_Tick ()
{
	float* const qg = qcvm->globals;
	qc::ad_SUB_FacingAngle_Tick ();
	QCPP_DONEG ();
}
void ad_SUB_FacingAngle_Setup ()
{
	float* const qg = qcvm->globals;
	qc::ad_SUB_FacingAngle_Setup (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_SUB_CalcMove ()
{
	float* const qg = qcvm->globals;
	qc::ad_SUB_CalcMove (game::self (), QV (OFS_PARM0), F (OFS_PARM1), game::Fn (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void ad_SUB_CalcMoveDone ()
{
	float* const qg = qcvm->globals;
	qc::ad_SUB_CalcMoveDone ();
	QCPP_DONEG ();
}
void ad_SUB_MoveEntityDone ()
{
	float* const qg = qcvm->globals;
	qc::ad_SUB_MoveEntityDone ();
	QCPP_DONEG ();
}
void ad_SUB_CalcAngleMove ()
{
	float* const qg = qcvm->globals;
	qc::ad_SUB_CalcAngleMove (game::self (), QV (OFS_PARM0), F (OFS_PARM1), game::Fn (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void ad_SUB_CalcAngleMoveDone ()
{
	float* const qg = qcvm->globals;
	qc::ad_SUB_CalcAngleMoveDone ();
	QCPP_DONEG ();
}
void ad_DelayThink ()
{
	float* const qg = qcvm->globals;
	qc::ad_DelayThink ();
	QCPP_DONEG ();
}
void ad_SUB_UseTargets ()
{
	float* const qg = qcvm->globals;
	qc::ad_SUB_UseTargets ();
	QCPP_DONEG ();
}
void ad_SUB_AttackFinished ()
{
	float* const qg = qcvm->globals;
	qc::ad_SUB_AttackFinished (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_SUB_CheckRefire ()
{
	float* const qg = qcvm->globals;
	qc::ad_SUB_CheckRefire (game::self (), game::Fn (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void ad_play_teleport ()
{
	float* const qg = qcvm->globals;
	qc::ad_play_teleport (game::self ());
	QCPP_DONEG ();
}
void ad_spawn_tfog ()
{
	float* const qg = qcvm->globals;
	qc::ad_spawn_tfog (QV (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_tdeath_touch ()
{
	float* const qg = qcvm->globals;
	qc::ad_tdeath_touch ();
	QCPP_DONEG ();
}
void ad_spawn_tdeath ()
{
	float* const qg = qcvm->globals;
	qc::ad_spawn_tdeath (QV (OFS_PARM0), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
} // namespace qct
