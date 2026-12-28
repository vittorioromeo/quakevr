// ad_subs.cpp -- the game code of QuakeC's ad/ad_subs.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_subs.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace fld
{
constexpr int targetname = 91;
} // namespace fld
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
}

// ad/ad_subs.qc:9
void ad_SUB_Remove (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SUB_Remove);
	bi::remove (self);
}

// ad/ad_subs.qc:10
void ad_SUB_Null_pain (Ent, Ent, float)
{
	const FnFrame frame (fnum::ad_SUB_Null_pain);
}

// ad/ad_subs.qc:28
void ad_TargetMovedir (Ent self, Ent ad_targ, float ad_return_target)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_TargetMovedir);
	glm::vec3 ad_targ_origin, ad_angle_dest_origin;
	if (QCPP_SEQ (E (ad_targ)->ad_angletarget, qstr::empty))
	{
		return;
	}
	int ad_angle_dest = bi::find (G->world, fld::targetname, E (ad_targ)->ad_angletarget).ofs ();
	if (ad_angle_dest)
	{
		if (E (ad_targ)->ad_bsporigin != 0.0f)
		{
			ad_targ_origin = qc::ad_bmodel_origin (ad_targ);
		}
		else
		{
			ad_targ_origin = E (ad_targ)->origin;
		}
		if (E (ad_angle_dest)->ad_bsporigin != 0.0f)
		{
			ad_angle_dest_origin = qc::ad_bmodel_origin (Ent (ad_angle_dest));
		}
		else
		{
			ad_angle_dest_origin = E (ad_angle_dest)->origin;
		}
		self.set (&qfields::movedir, qbi::normalize (ad_angle_dest_origin - ad_targ_origin));
		if (ad_return_target != 0.0f)
		{
			// Target entity
			self.set (&qfields::ad_movetarget, Ent (ad_angle_dest));
			// Target origin
			self.set (&qfields::dest1, ad_angle_dest_origin);
		}
	}
}

// ad/ad_subs.qc:56
void ad_TargetMovedirReturn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_TargetMovedirReturn);
	qc::ad_TargetMovedir (self, self, 1.0f);
}

// ad/ad_subs.qc:63
void ad_SetMovedir (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SetMovedir);
	if (qveq (self->angles, glm::vec3 (0.0f, -1.0f, 0.0f)))
	{
		self.set (&qfields::movedir, glm::vec3 (0.0f, 0.0f, 1.0f));
	}
	else if (qveq (self->angles, glm::vec3 (0.0f, -2.0f, 0.0f)))
	{
		self.set (&qfields::movedir, glm::vec3 (0.0f, 0.0f, -1.0f));
	}
	else
	{
		bi::makevectors (self->angles);
		self.set (&qfields::movedir, G->v_forward);
	}
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
}

// ad/ad_subs.qc:78
void ad_InitTrigger (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_InitTrigger);
	if (!QI (qc::ad_CheckZeroVector (self->angles)))
	{
		qc::ad_SetMovedir (self);
	}
	self.set (&qfields::solid, qk::SOLID_TRIGGER);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	// Save model for later
	self.set (&qfields::mdl, self->model);
	// set size and link into world
	bi::setmodel (self, self->mdl);
	// Save bmodel bounds for later
	self.set (&qfields::ad_bbmins, self->mins);
	self.set (&qfields::ad_bbmaxs, self->maxs);
	// bmodel origin 0,0,0
	self.set (&qfields::ad_bsporigin, 1.0f);
	self.set (&qfields::modelindex, 0.0f);
	// hide bmodel surface
	self.set (&qfields::model, qstr::empty);
}

// ad/ad_subs.qc:100
void ad_SUB_FacingAngle_Tick ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SUB_FacingAngle_Tick);
	game::self ().set (&qfields::ad_faceangle_time, E (G->self)->ad_faceangle_time - E (G->self)->ad_faceangle_div);
	if (E (G->self)->ad_faceangle_time <= 0.0f)
	{
		qc::ad_SUB_CalcMoveDone ();
		return;
	}
	game::self ().set (&qfields::angles, E (G->self)->angles + E (G->self)->ad_faceangle_inc);
	if (E (G->self)->ad_faceangle_time < E (G->self)->ad_faceangle_div)
	{
		game::self ().set (&qfields::nextthink, G->time + E (G->self)->ad_faceangle_time);
	}
	else
	{
		game::self ().set (&qfields::nextthink, G->time + E (G->self)->ad_faceangle_div);
	}
	game::self ().set (&qfields::think, game::Fn (fnum::ad_SUB_FacingAngle_Tick));
}

// ad/ad_subs.qc:120
void ad_SUB_FacingAngle_Setup (Ent self, float ad_movetime)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SUB_FacingAngle_Setup);
	glm::vec3 ad_facediff = qc::ad_vectormod (self->finalangle - self->angles);
	if (ad_facediff.x > 180.0f)
	{
		ad_facediff.x = ad_facediff.x - 360.0f;
	}
	if (ad_facediff.y > 180.0f)
	{
		ad_facediff.y = ad_facediff.y - 360.0f;
	}
	if (ad_facediff.z > 180.0f)
	{
		ad_facediff.z = ad_facediff.z - 360.0f;
	}
	if (self->ad_faceangle_div < 0.0199999996f)
	{
		self.set (&qfields::ad_faceangle_div, 0.0500000007f);
	}
	float ad_divtime = ad_movetime / self->ad_faceangle_div;
	glm::vec3 v0 = ad_facediff * (1.0f / ad_divtime);
	self.set (&qfields::ad_faceangle_inc, v0);
	self.set (&qfields::ad_faceangle_time, ad_movetime);
	self.set (&qfields::nextthink, G->time + self->ad_faceangle_div);
	self.set (&qfields::think, game::Fn (fnum::ad_SUB_FacingAngle_Tick));
}

// ad/ad_subs.qc:144
void ad_SUB_CalcMove (Ent self, glm::vec3 ad_tdest, float ad_tspeed, game::Fn ad_func)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SUB_CalcMove);
	// Create default speed if none specified
	if (!QI (ad_tspeed))
	{
		ad_tspeed = 40.0f;
	}
	// Finished moving function
	self.set (&qfields::ad_think1, ad_func);
	// Final origin (Overwrite existing values)
	self.set (&qfields::ad_finaldest, ad_tdest);
	// Tidy up function
	self.set (&qfields::think, game::Fn (fnum::ad_SUB_CalcMoveDone));
	// set destdelta to the vector needed to move
	glm::vec3 ad_vdestdelta = ad_tdest - self->origin;
	// calculate length of vector
	float ad_len = qbi::vlen (ad_vdestdelta);
	// divide by speed to get time to reach dest
	float ad_traveltime = ad_len / ad_tspeed;
	if ((self->ad_faceangle > 0.0f) && (self->ad_bsporigin > 0.0f))
	{
		self.set (&qfields::ad_faceangle, 0.0f);
	}
	if ((ad_traveltime < 0.100000001f) || qveq (ad_tdest, self->origin))
	{
		if (self->ad_faceangle > 0.0f)
		{
			self.set (&qfields::angles, self->finalangle);
		}
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		if (self->ad_bsporigin > 0.0f)
		{
			self.set (&qfields::nextthink, self->ltime + 0.100000001f);
			return;
		}
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		return;
	}
	// qcc won't take vec/float
	glm::vec3 v0 = ad_vdestdelta * (1.0f / ad_traveltime);
	self.set (&qfields::velocity, v0);
	if (self->ad_bsporigin > 0.0f)
	{
		self.set (&qfields::nextthink, self->ltime + ad_traveltime);
	}
	else
	{
		self.set (&qfields::nextthink, G->time + ad_traveltime);
	}
	if (self->ad_faceangle > 0.0f)
	{
		qc::ad_SUB_FacingAngle_Setup (self, ad_traveltime);
	}
}

// ad/ad_subs.qc:182
void ad_SUB_CalcMoveDone ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SUB_CalcMoveDone);
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::setorigin (G->self, E (G->self)->ad_finaldest);
	game::self ().set (&qfields::nextthink, -1.0f);
	if (E (G->self)->ad_think1)
	{
		QCALLD (E (G->self)->ad_think1);
	}
}

// ad/ad_subs.qc:209
void ad_SUB_MoveEntityDone ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SUB_MoveEntityDone);
	game::self ().set (&qfields::movetype, E (G->self)->ad_classmove);
	qc::ad_SUB_CalcMoveDone ();
}

// ad/ad_subs.qc:243
void ad_SUB_CalcAngleMove (Ent self, glm::vec3 ad_destangle, float ad_tspeed, game::Fn ad_func)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SUB_CalcAngleMove);
	if (!QI (ad_tspeed))
	{
		bi::dprint (qstr::sub_calc_angle_no_speed_is);
	}
	glm::vec3 ad_destdelta = ad_destangle - self->angles;
	float ad_len = qbi::vlen (ad_destdelta);
	float ad_traveltime = ad_len / ad_tspeed;
	self.set (&qfields::nextthink, self->ltime + ad_traveltime);
	glm::vec3 v0 = ad_destdelta * (1.0f / ad_traveltime);
	self.set (&qfields::avelocity, v0);
	self.set (&qfields::ad_think1, ad_func);
	self.set (&qfields::finalangle, ad_destangle);
	self.set (&qfields::think, game::Fn (fnum::ad_SUB_CalcAngleMoveDone));
}

// ad/ad_subs.qc:273
void ad_SUB_CalcAngleMoveDone ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SUB_CalcAngleMoveDone);
	game::self ().set (&qfields::angles, E (G->self)->finalangle);
	game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::nextthink, -1.0f);
	if (E (G->self)->ad_think1)
	{
		QCALLD (E (G->self)->ad_think1);
	}
}

// ad/ad_subs.qc:295
void ad_DelayThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_DelayThink);
	const Ent self = game::self ();
	G->ad_activator = self->enemy;
	qc::ad_SUB_UseTargets ();
	bi::remove (G->self);
}

// ad/ad_subs.qc:319
void ad_SUB_UseTargets ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SUB_UseTargets);
	int ad_t, ad_stemp, ad_otemp, ad_act;
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		if (QCPP_SEQ (E (G->self)->targetname, E (G->self)->target.id ()) ||
		    QCPP_SEQ (E (G->self)->targetname, E (G->self)->ad_target2))
		{
			game::dprint (qstr::nl_nl,
			              qstr::target_targetname_really_bad_nl,
			              E (G->self)->classname,
			              qstr::space_lp,
			              E (G->self)->targetname,
			              qstr::at);
			if (E (G->self)->ad_bsporigin != 0.0f)
			{
				bi::dprint (bi::vtos (qc::ad_bmodel_origin (G->self)));
			}
			else
			{
				game::dprint (E (G->self)->origin);
			}
			game::dprint (qstr::nl_targ,
			              E (G->self)->target,
			              qstr::targ2,
			              E (G->self)->ad_target2,
			              qstr::kill,
			              E (G->self)->killtarget,
			              qstr::nl_nl_2);
			return;
		}
	}
	if (E (G->self)->delay != 0.0f)
	{
		ad_t = bi::spawn ().ofs ();
		Ent (ad_t).set (&qfields::classname, qstr::delayeduse);
		Ent (ad_t).set (&qfields::ad_classtype, qk::ad_CT_TRIGRELAYDELAY);
		Ent (ad_t).set (&qfields::owner, G->self);
		Ent (ad_t).set (&qfields::nextthink, G->time + E (G->self)->delay);
		Ent (ad_t).set (&qfields::think, game::Fn (fnum::ad_DelayThink));
		Ent (ad_t).set (&qfields::enemy, G->ad_activator);
		Ent (ad_t).set (&qfields::message, E (G->self)->message);
		Ent (ad_t).set (&qfields::killtarget, E (G->self)->killtarget);
		Ent (ad_t).set (&qfields::target, E (G->self)->target);
		Ent (ad_t).set (&qfields::ad_target2, E (G->self)->ad_target2);
		Ent (ad_t).set (&qfields::noise, E (G->self)->noise);
		return;
	}
	if (E (G->self)->ad_classtype == qk::ad_CT_TRIGRELAYDELAY)
	{
		if ((float)((int)E (E (G->self)->owner)->ad_estate & (int)qk::ad_ESTATE_DISABLE) != 0.0f)
		{
			return;
		}
	}
	int t0 = QI ((float)((int)E (G->ad_activator)->flags & (int)qk::FL_CLIENT));
	int t1 = QI (QF (t0) != 0.0f);
	if (t1)
	{
		t1 = QI (QCPP_SNE (E (G->self)->message, qstr::empty));
	}
	if (QF (t0) && QF (t1))
	{
		if (G->coop > 0.0f)
		{
			// msg_entity = self; (the message is everyone's)
			qc::WriteByte (to::everyone (), qk::ad_SVC_CENTERPRINT);
			qc::WriteString (to::everyone (), game::Str (QI (E (G->self)->message.bits ())));
		}
		else
		{
			qc::ad_centerprint (G->ad_activator, game::Str (QI (E (G->self)->message.bits ())));
		}
		if (QCPP_SEQ (E (G->self)->noise, qstr::empty))
		{
			qc::sound (G->ad_activator, qk::CHAN_VOICE, game::Str (G->ad_SOUND_TALK), 1.0f, qk::ATTN_NORM);
		}
	}
	if (QI (QCPP_SNE (E (G->self)->killtarget, qstr::empty)))
	{
		ad_t = bi::find (G->world, fld::targetname, E (G->self)->killtarget).ofs ();
		while (frame.turn () && ad_t)
		{
			if ((float)((int)E (ad_t)->flags & (int)qk::FL_MONSTER) && (E (ad_t)->health > 0.0f))
			{
				if (E (ad_t)->ad_nomonstercount != 0.0f)
				{
					G->total_monsters = G->total_monsters + 1.0f;
					qc::ad_update_hud_totals (qk::ad_HUD_MONSTERS);
				}
				G->killed_monsters = G->killed_monsters + 1.0f;
				qc::WriteByte (to::everyone (), qk::SVC_KILLEDMONSTER);
			}
			if (!QI ((float)((int)E (ad_t)->flags & (int)qk::FL_CLIENT)))
			{
				if (E (ad_t)->ad_attachment)
				{
					bi::remove (E (ad_t)->ad_attachment);
				}
				if (E (ad_t)->ad_attachment2)
				{
					bi::remove (E (ad_t)->ad_attachment2);
				}
				if (E (ad_t)->ad_attachment3)
				{
					bi::remove (E (ad_t)->ad_attachment3);
				}
				if (E (ad_t)->ad_entno_unique > 0.0f)
				{
					Ent (ad_t).set (&qfields::ad_entno_unique, 0.0f);
				}
				bi::remove (Ent (ad_t));
			}
			ad_t = bi::find (Ent (ad_t), fld::targetname, E (G->self)->killtarget).ofs ();
		}
	}
	if (QI (QCPP_SNE (E (G->self)->target, qstr::empty)))
	{
		// ID Code - Never switch around, not sure why it is here?
		ad_act = G->ad_activator.ofs ();
		ad_t = bi::find (G->world, fld::targetname, E (G->self)->target).ofs ();
		// Store self/other
		ad_stemp = G->self.ofs ();
		ad_otemp = G->other.ofs ();
		while (frame.turn () && ad_t)
		{
			if (E (ad_t)->use != game::Fn (fnum::ad_SUB_Null))
			{
				if (E (ad_t)->use)
				{
					// Switch self/other
					G->self = Ent (ad_t);
					G->other = Ent (ad_stemp);
					// used by the breakable system
					game::self ().set (&qfields::ad_activate, Ent (ad_stemp));
					// fire trigger
					QCALLD (E (G->self)->use);
					// restore self/other
					G->self = Ent (ad_stemp);
					G->other = Ent (ad_otemp);
					// ID code - Never changed, why restore it?
					G->ad_activator = Ent (ad_act);
				}
			}
			ad_t = bi::find (Ent (ad_t), fld::targetname, E (G->self)->target).ofs ();
		}
	}
	if (QI (QCPP_SNE (E (G->self)->ad_target2, qstr::empty)))
	{
		// ID Code - Never switch around, not sure why it is here?
		ad_act = G->ad_activator.ofs ();
		ad_t = bi::find (G->world, fld::targetname, E (G->self)->ad_target2).ofs ();
		// Store self/other
		ad_stemp = G->self.ofs ();
		ad_otemp = G->other.ofs ();
		while (frame.turn () && ad_t)
		{
			if (E (ad_t)->use != game::Fn (fnum::ad_SUB_Null))
			{
				if (E (ad_t)->use)
				{
					// Switch self/other
					G->self = Ent (ad_t);
					G->other = Ent (ad_stemp);
					// used mostly by the breakable system
					game::self ().set (&qfields::ad_activate, Ent (ad_stemp));
					// fire trigger
					QCALLD (E (G->self)->use);
					// restore self/other
					G->self = Ent (ad_stemp);
					G->other = Ent (ad_otemp);
					// ID code - Never changed, why restore it?
					G->ad_activator = Ent (ad_act);
				}
			}
			ad_t = bi::find (Ent (ad_t), fld::targetname, E (G->self)->ad_target2).ofs ();
		}
	}
}

// ad/ad_subs.qc:471
void ad_SUB_AttackFinished (Ent self, float ad_normal)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SUB_AttackFinished);
	// reset checkfire counter
	self.set (&qfields::cnt, 0.0f);
	if ((G->ad_skill == qk::ad_SKILL_NIGHTMARE) && (E (self->enemy)->ad_bossflag == 0.0f))
	{
		float ad_nightadj = 0.5f + (qbi::random () * 0.25f);
		if (self->ad_minion_active != 0.0f)
		{
			ad_nightadj = ad_nightadj + 0.25f;
		}
		if (self->ad_classtype == qk::ad_CT_MONSHAM)
		{
			ad_nightadj = 0.400000006f;
		}
		self.set (&qfields::ad_attack_finished, G->time + (ad_normal * ad_nightadj));
		return;
	}
	self.set (&qfields::ad_attack_finished, G->time + ad_normal);
}

// ad/ad_subs.qc:509
void ad_SUB_CheckRefire (Ent self, game::Fn ad_thinkst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SUB_CheckRefire);
	if (G->ad_skill != qk::ad_SKILL_NIGHTMARE)
	{
		return;
	}
	if (self->cnt == 1.0f)
	{
		return;
	}
	if (!QI (qc::ad_visible (self, self->enemy)))
	{
		return;
	}
	self.set (&qfields::cnt, 1.0f);
	self.set (&qfields::think, ad_thinkst);
}

// ad/ad_subs.qc:573
void ad_play_teleport (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_play_teleport);
	self.set (&qfields::lip, qbi::random () * 5.0f);
	if (self->lip < 1.0f)
	{
		self.set (&qfields::noise, qstr::misc_r_tele1_wav);
	}
	else if (self->lip < 2.0f)
	{
		self.set (&qfields::noise, qstr::misc_r_tele2_wav);
	}
	else if (self->lip < 3.0f)
	{
		self.set (&qfields::noise, qstr::misc_r_tele3_wav);
	}
	else if (self->lip < 4.0f)
	{
		self.set (&qfields::noise, qstr::misc_r_tele4_wav);
	}
	else
	{
		self.set (&qfields::noise, qstr::misc_r_tele5_wav);
	}
	qc::sound (self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	// Allow time for the sound to finish
	self.set (&qfields::nextthink, G->time + 2.0f);
	// tidy up function
	self.set (&qfields::think, game::Fn (fnum::ad_SUB_Remove));
}

// ad/ad_subs.qc:588
void ad_spawn_tfog (glm::vec3 ad_org)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_spawn_tfog);
	int ad_spawneffect = bi::spawn ().ofs ();
	Ent (ad_spawneffect).set (&qfields::origin, ad_org);
	Ent (ad_spawneffect).set (&qfields::nextthink, G->time + 0.200000003f);
	Ent (ad_spawneffect).set (&qfields::think, game::Fn (fnum::ad_play_teleport));
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_TELEPORT);
	qc::WriteCoord (to::everyoneLossy (), ad_org.x);
	qc::WriteCoord (to::everyoneLossy (), ad_org.y);
	qc::WriteCoord (to::everyoneLossy (), ad_org.z);
}

// ad/ad_subs.qc:605
void ad_tdeath_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_tdeath_touch);
	if (G->other == E (G->self)->owner)
	{
		return;
	}
	if (E (G->self)->ad_attack_finished < G->time)
	{
		return;
	}
	if (qc::ad_ai_foundbreakable (G->self, G->other, 0.0f) != 0.0f)
	{
		return;
	}
	if (E (G->other)->ad_bossflag == 1.0f)
	{
		if (E (G->other)->ad_classtype == qk::ad_CT_MONIDSHUB)
		{
			qc::ad_T_Damage (G->other, G->self, G->self, qk::ad_MEGADEATH, qk::ad_NOARMOR);
			return;
		}
		game::dprint (qstr::telefrag_entity, E (E (G->self)->owner)->classname, qstr::cannot_kill_boss_nl);
		qc::ad_T_Damage (Ent (QI (E (G->self)->owner.bits ())), G->self, G->self, qk::ad_MEGADEATH, qk::ad_NOARMOR);
		game::self ().set (&qfields::ad_attack_finished, 0.0f);
		return;
	}
	if ((float)((int)E (G->other)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		if (E (G->other)->ad_invincible_finished > G->time)
		{
			game::self ().set (&qfields::classname, qstr::teledeath2);
		}
		if (!QI ((float)((int)E (E (G->self)->owner)->flags & (int)qk::FL_CLIENT)))
		{
			qc::ad_T_Damage (Ent (QI (E (G->self)->owner.bits ())), G->self, G->self, qk::ad_MEGADEATH, qk::ad_NOARMOR);
			return;
		}
	}
	if (E (G->other)->health != 0.0f)
	{
		qc::ad_T_Damage (G->other, G->self, G->self, qk::ad_MEGADEATH, qk::ad_NOARMOR);
	}
}

// ad/ad_subs.qc:652
void ad_spawn_tdeath (glm::vec3 ad_org, Ent ad_death_owner)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_spawn_tdeath);
	int ad_death = bi::spawn ().ofs ();
	Ent (ad_death).set (&qfields::classname, qstr::teledeath);
	Ent (ad_death).set (&qfields::owner, ad_death_owner);
	Ent (ad_death).set (&qfields::movetype, qk::MOVETYPE_NONE);
	Ent (ad_death).set (&qfields::solid, qk::SOLID_TRIGGER);
	Ent (ad_death).set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::setsize (Ent (ad_death),
	             E (ad_death_owner)->mins - glm::vec3 (1.0f, 1.0f, 1.0f),
	             E (ad_death_owner)->maxs + glm::vec3 (1.0f, 1.0f, 1.0f));
	bi::setorigin (Ent (ad_death), ad_org);
	Ent (ad_death).set (&qfields::touch, game::Fn (fnum::ad_tdeath_touch));
	Ent (ad_death).set (&qfields::nextthink, G->time + 0.200000003f);
	Ent (ad_death).set (&qfields::ad_attack_finished, G->time + 0.300000012f);
	Ent (ad_death).set (&qfields::think, game::Fn (fnum::ad_SUB_Remove));
	G->force_retouch = 2.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
