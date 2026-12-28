// ad_mon_voreling.cpp -- the game code of QuakeC's ad/ad_mon_voreling.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/ad_mon_voreling.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_voreling.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int ad_movespeed = 3089;
constexpr int origin_z = 12;
constexpr int view_ofs_z = 64;
constexpr int angles_y = 20;
constexpr int ad_jumprange_x = 3540;
constexpr int ad_jumprange_y = 3541;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_voreling_idle1 = 17566;
constexpr int ad_voreling_idle2 = 17567;
constexpr int ad_voreling_idle3 = 17568;
constexpr int ad_voreling_idle4 = 17569;
constexpr int ad_voreling_idle5 = 17570;
constexpr int ad_voreling_idle6 = 17571;
constexpr int ad_voreling_idle7 = 17572;
constexpr int ad_voreling_idle8 = 17573;
constexpr int ad_voreling_idle9 = 17574;
constexpr int ad_voreling_idle10 = 17575;
constexpr int ad_voreling_idle11 = 17576;
constexpr int ad_voreling_idle12 = 17577;
constexpr int ad_voreling_idle13 = 17578;
constexpr int ad_voreling_walk1 = 17579;
constexpr int ad_voreling_walk2 = 17580;
constexpr int ad_voreling_walk3 = 17581;
constexpr int ad_voreling_walk4 = 17582;
constexpr int ad_voreling_walk5 = 17583;
constexpr int ad_voreling_runpause = 17584;
constexpr int ad_voreling_runp1 = 17585;
constexpr int ad_voreling_runp2 = 17586;
constexpr int ad_voreling_runp3 = 17587;
constexpr int ad_voreling_runp4 = 17588;
constexpr int ad_voreling_runp5 = 17589;
constexpr int ad_voreling_runp6 = 17590;
constexpr int ad_voreling_runp7 = 17591;
constexpr int ad_voreling_runp8 = 17592;
constexpr int ad_voreling_runp9 = 17593;
constexpr int ad_voreling_runp10 = 17594;
constexpr int ad_voreling_runp11 = 17595;
constexpr int ad_voreling_runp12 = 17596;
constexpr int ad_voreling_runp13 = 17597;
constexpr int ad_voreling_checkpause = 17598;
constexpr int ad_voreling_run1 = 17599;
constexpr int ad_voreling_run2 = 17600;
constexpr int ad_voreling_run3 = 17601;
constexpr int ad_voreling_run4 = 17602;
constexpr int ad_voreling_run5 = 17603;
constexpr int ad_voreling_run6 = 17604;
constexpr int ad_voreling_run7 = 17605;
constexpr int ad_voreling_run8 = 17606;
constexpr int ad_voreling_slide1 = 17607;
constexpr int ad_voreling_slide2 = 17608;
constexpr int ad_voreling_slide3 = 17609;
constexpr int ad_voreling_slide4 = 17610;
constexpr int ad_voreling_slide5 = 17611;
constexpr int ad_voreling_spitacid = 17612;
constexpr int ad_voreling_spit1 = 17613;
constexpr int ad_voreling_spit2 = 17614;
constexpr int ad_voreling_spit3 = 17615;
constexpr int ad_voreling_spit4 = 17616;
constexpr int ad_voreling_spit5 = 17617;
constexpr int ad_voreling_spit6 = 17618;
constexpr int ad_voreling_spit7 = 17619;
constexpr int ad_voreling_spit8 = 17620;
constexpr int ad_voreling_spit9 = 17621;
constexpr int ad_voreling_melee = 17622;
constexpr int ad_voreling_bite1 = 17623;
constexpr int ad_voreling_bite2 = 17624;
constexpr int ad_voreling_bite3 = 17625;
constexpr int ad_voreling_bite4 = 17626;
constexpr int ad_voreling_bite5 = 17627;
constexpr int ad_voreling_bite6 = 17628;
constexpr int ad_voreling_bite7 = 17629;
constexpr int ad_Voreling_JumpTouch = 17630;
constexpr int ad_voreling_leap1 = 17631;
constexpr int ad_voreling_leap2 = 17632;
constexpr int ad_voreling_leap3 = 17633;
constexpr int ad_voreling_leap4 = 17634;
constexpr int ad_voreling_leap5 = 17635;
constexpr int ad_voreling_leap6 = 17636;
constexpr int ad_voreling_leap7 = 17637;
constexpr int ad_voreling_leap8 = 17638;
constexpr int ad_voreling_leap9 = 17639;
constexpr int ad_voreling_idleup1 = 17640;
constexpr int ad_voreling_idleup2 = 17641;
constexpr int ad_voreling_idleup3 = 17642;
constexpr int ad_voreling_idleup4 = 17643;
constexpr int ad_voreling_idleup5 = 17644;
constexpr int ad_voreling_idleup6 = 17645;
constexpr int ad_voreling_droptouch = 17646;
constexpr int ad_voreling_drop1 = 17647;
constexpr int ad_voreling_drop2 = 17648;
constexpr int ad_voreling_drop3 = 17649;
constexpr int ad_voreling_drop4 = 17650;
constexpr int ad_voreling_drop5 = 17651;
constexpr int ad_voreling_wakeup = 17652;
constexpr int ad_voreling_growangle = 17653;
constexpr int ad_voreling_grow1 = 17654;
constexpr int ad_voreling_grow2 = 17655;
constexpr int ad_voreling_grow3 = 17656;
constexpr int ad_voreling_grow4 = 17657;
constexpr int ad_voreling_grow5 = 17658;
constexpr int ad_voreling_grow6 = 17659;
constexpr int ad_voreling_grow7 = 17660;
constexpr int ad_voreling_grow8 = 17661;
constexpr int ad_voreling_grow9 = 17662;
constexpr int ad_voreling_grow10 = 17663;
constexpr int ad_voreling_grow = 17664;
constexpr int ad_voreling_pain1 = 17665;
constexpr int ad_voreling_pain2 = 17666;
constexpr int ad_voreling_pain = 17667;
constexpr int ad_voreling_die1 = 17668;
constexpr int ad_voreling_die2 = 17669;
constexpr int ad_voreling_die3 = 17670;
constexpr int ad_voreling_die4 = 17671;
constexpr int ad_voreling_die5 = 17672;
constexpr int ad_voreling_die6 = 17673;
constexpr int ad_voreling_dieB1 = 17674;
constexpr int ad_voreling_dieB2 = 17675;
constexpr int ad_voreling_dieB3 = 17676;
constexpr int ad_voreling_dieB4 = 17677;
constexpr int ad_voreling_dieB5 = 17678;
constexpr int ad_voreling_dieB6 = 17679;
constexpr int ad_voreling_dieB7 = 17680;
constexpr int ad_voreling_die = 17681;
constexpr int ad_monster_voreling = 17682;
constexpr int ad_monster_shalrathminion = 17683;
constexpr int ad_setup_voreling = 17684;
constexpr int ad_minion_voreling = 17685;
constexpr int ad_SUB_Null = 9730;
constexpr int ad_VorelingCheckAttack = 10312;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm monster_voreling {57081}; // "monster_voreling"
constexpr game::StrImm progs_gib_voreleg_mdl {69610}; // "progs/gib_voreleg.mdl"
constexpr game::StrImm progs_gib_vorelegp_mdl {69608}; // "progs/gib_vorelegp.mdl"
constexpr game::StrImm progs_mon_voreling_mdl {69609}; // "progs/mon_voreling.mdl"
constexpr game::StrImm progs_mon_vorelingp_mdl {69607}; // "progs/mon_vorelingp.mdl"
constexpr game::StrImm voreling_attackmunch_wav {69604}; // "voreling/attackmunch.wav"
constexpr game::StrImm voreling_attacktear_wav {69605}; // "voreling/attacktear.wav"
constexpr game::StrImm voreling_death_wav {69606}; // "voreling/death.wav"
constexpr game::StrImm voreling_hiss2_wav {69603}; // "voreling/hiss2.wav"
constexpr game::StrImm voreling_idle_wav {69611}; // "voreling/idle.wav"
constexpr game::StrImm voreling_jumpland_wav {69613}; // "voreling/jumpland.wav"
constexpr game::StrImm voreling_miss_wav {67640}; // "voreling/miss.wav"
constexpr game::StrImm voreling_pain_wav {69612}; // "voreling/pain.wav"
constexpr game::StrImm voreling_sight_wav {69614}; // "voreling/sight.wav"
constexpr game::StrImm was_nibbled_by_a_voreling_nl {69615}; // " was nibbled by a Voreling\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_voreling.qc:63
void ad_voreling_runpause ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_runpause);
	if (!E (G->self)->enemy)
	{
		return;
	}
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	if (E (G->self)->jump_flag < G->time)
	{
		QCALLD (E (G->self)->ad_th_run);
	}
	float t90 = qc::ad_range_distance (game::self (), Ent (QI (E (G->self)->enemy.bits ())), 0.0f);
	game::self ().set (&qfields::ad_enemydist, t90);
	if (E (G->self)->ad_enemydist < qk::ad_MONAI_RUNPAUSE)
	{
		QCALLD (E (G->self)->ad_th_run);
	}
}

// ad/ad_mon_voreling.qc:91
void ad_voreling_checkpause (float ad_dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_checkpause);
	if (!E (G->self)->enemy)
	{
		return;
	}
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	QSETF (G->self, fld::ad_movespeed, 586923, E (G->self)->ad_movespeed + 1.0f);
	qc::ad_ai_run (ad_dist + E (G->self)->ad_movespeed);
	// Too close
	if (E (G->self)->ad_enemydist < qk::ad_MONAI_RUNPAUSE)
	{
		return;
	}
	if ((E (G->self)->ad_movespeed > 7.0f) && (qbi::random () < 0.200000003f))
	{
		game::self ().set (&qfields::jump_flag, G->time + qbi::random ());
		game::self ().set (&qfields::think, game::Fn (fnum::ad_voreling_runp1));
	}
}

// ad/ad_mon_voreling.qc:110
static void ad_voreling_run1_act (Ent)
{
	// void() ad_voreling_run1 =[ $run1, ad_voreling_run2 ] {self.ad_movespeed = 0;
	game::self ().set (&qfields::ad_movespeed, 0.0f);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_voreling_checkpause (8.0f);
	qc::ad_ai_resetangles (game::self ());
}

// ad/ad_mon_voreling.qc:136
void ad_voreling_spitacid (Ent self, float ad_sideang)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_spitacid);
	if (!self->enemy)
	{
		return;
	}
	if (self->health < 1.0f)
	{
		return;
	}
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	if (ad_sideang < 0.0f)
	{
		qc::sound (self, qk::CHAN_WEAPON, qstr::voreling_hiss2_wav, 1.0f, qk::ATTN_NORM);
	}
	bi::makevectors (self->angles);
	glm::vec3 v0 = self->origin;
	glm::vec3 ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset);
	glm::vec3 ad_ang = bi::vectoangles (E (self->enemy)->origin - ad_org);
	// Negative = upwards angle
	ad_ang.x = 0.0f - self->ad_attack_elev;
	bi::makevectors (ad_ang);
	glm::vec3 ad_dir = (G->v_forward + (G->v_right * ad_sideang)) * qk::ad_SPEED_VORELING;
	glm::vec3 ad_avel = qc::ad_vecrand (100.0f, 200.0f, 0.0f);
	qc::ad_Launch_Grenade (self, ad_org, ad_dir, ad_avel, qk::ad_CT_PROJ_VORE);
}

// ad/ad_mon_voreling.qc:161
static void ad_voreling_spit1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_voreling_spit1 = [ $pain1, ad_voreling_spit2 ] {ad_ai_face();
	qc::ad_ai_face (self);
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, qk::ad_ELEV_DEFAULT, self->origin, E (self->enemy)->origin, qk::ad_SPEED_VORELING));
}

// ad/ad_mon_voreling.qc:163
static void ad_voreling_spit2_act (Ent self)
{
	QCPP_VM ();
	// void() ad_voreling_spit2 = [ $pain2, ad_voreling_spit3 ] {ad_ai_face();
	qc::ad_ai_face (self);
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, self->ad_attack_elev, self->origin, E (self->enemy)->origin, qk::ad_SPEED_VORELING));
}

// ad/ad_mon_voreling.qc:165
static void ad_voreling_spit3_act (Ent self)
{
	QCPP_VM ();
	// void() ad_voreling_spit3 = [ $bite1, ad_voreling_spit4 ] {ad_ai_face();
	qc::ad_ai_face (self);
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, self->ad_attack_elev, self->origin, E (self->enemy)->origin, qk::ad_SPEED_VORELING));
}

// ad/ad_mon_voreling.qc:167
static void ad_voreling_spit4_act (Ent self)
{
	QCPP_VM ();
	// void() ad_voreling_spit4 = [ $bite2, ad_voreling_spit5 ] {
	// AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	if (qc::VR_AimCone_Wait (self, game::Fn (fnum::ad_voreling_spit4), qk::VR_AIM_WIDE) != 0.0f)
	{
		return;
	}
	qc::ad_voreling_spitacid (self, -0.100000001f);
}

// ad/ad_mon_voreling.qc:180
void ad_voreling_melee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_melee);
	if (!E (G->self)->enemy)
	{
		return;
	}
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// Get closer for extra bite
	qc::ad_ai_charge (game::self (), 10.0f);
	// Damage any breakables
	qc::ad_ai_damagebreakable (10.0f);
	// Too far away // AD support: reach and melee arc (fight.qc V
	F (OFS_PARM0) = qc::ad_ai_checkmelee (game::self (), qk::ad_MONAI_MELEEVORELING, 0.0f);
	F (OFS_PARM1) = 0.0f;
	F (OFS_PARM2) = 0.0f;
	QCPP_CALL (587129, 3, game::entrySelf<qc::VR_MeleeBlow>);
	if (!QI (F (OFS_RETURN)))
	{
		return;
	}
	if (!QI (E (E (G->self)->enemy)->takedamage))
	{
		return;
	}
	if (qbi::random () < 0.5f)
	{
		qc::sound (G->self, qk::CHAN_VOICE, qstr::voreling_attackmunch_wav, 1.0f, 1.0f);
	}
	else
	{
		qc::sound (G->self, qk::CHAN_VOICE, qstr::voreling_attacktear_wav, 1.0f, 1.0f);
	}
	int t0 = QI (qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	float ad_ldmg = (QF (t0) + qbi::random ()) * 3.0f;
	if (ad_ldmg < 1.0f)
	{
		ad_ldmg = 1.0f;
	}
	qc::ad_T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ad_ldmg, qk::ad_DAMARMOR);
	qc::ad_spawn_touchblood (G->self, Ent (QI (E (G->self)->enemy.bits ())), ad_ldmg * 3.0f);
}

// ad/ad_mon_voreling.qc:212
static void ad_voreling_bite6_act (Ent self)
{
	QCPP_VM ();
	// void() ad_voreling_bite6 =[ $bite6, ad_voreling_bite7 ] {
	if (qc::ad_ai_checkmelee (self, qk::ad_MONAI_MELEEVORELING, 0.0f) && (E (self->enemy)->health > 0.0f))
	{
		self.set (&qfields::think, game::Fn (fnum::ad_voreling_bite2));
	}
}

// ad/ad_mon_voreling.qc:221
void ad_Voreling_JumpTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Voreling_JumpTouch);
	if (E (G->self)->health <= 0.0f)
	{
		return;
	}
	// Damage any breakables
	qc::ad_ai_jumpbreakable (20.0f);
	// No more touching
	game::self ().set (&qfields::touch, game::Fn (fnum::ad_SUB_Null));
	// Total amount of touch jumps
	game::self ().set (&qfields::count, E (G->self)->count + 1.0f);
	// Exit frame
	game::self ().set (&qfields::think, E (G->self)->ad_th_jumpexit);
	// Keep track of touch target
	game::self ().set (&qfields::ad_jumptouch, G->other);
	if ((E (G->self)->ad_classgroup != E (G->other)->ad_classgroup) && E (G->other)->takedamage)
	{
		if (qbi::vlen (E (G->self)->velocity) > 300.0f)
		{
			float ad_ldmg = 5.0f + (5.0f * qbi::random ());
			qc::ad_T_Damage (G->other, G->self, G->self, ad_ldmg, qk::ad_DAMARMOR);
			qc::ad_spawn_touchblood (G->self, Ent (QI (E (G->self)->enemy.bits ())), ad_ldmg * 3.0f);
		}
		// QVR: dead of its own blow (a barrel's blast): its death's frames stand (VR_Leap_BlowEnded)
	}
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	if (!QI (bi::checkbottom (G->self)))
	{
		if ((float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND) != 0.0f)
		{
			if (E (G->self)->count < 2.0f)
			{
				game::self ().set (&qfields::think, E (G->self)->ad_th_jump);
			}
		}
	}
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
}

// ad/ad_mon_voreling.qc:257
static void ad_voreling_leap1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_voreling_leap1 =[ $jump1, ad_voreling_leap2 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// Stop jumping so much
	self.set (&qfields::jump_flag, G->time + qk::ad_MONAI_JUMPTIMEOUT);
	qc::ad_monster_idle_sound (self);
}

// ad/ad_mon_voreling.qc:262
static void ad_voreling_leap3_act (Ent self)
{
	QCPP_VM ();
	// void() ad_voreling_leap3 =[ $jump3, ad_voreling_leap4 ] {
	qc::ad_ai_face (self);
	// Stop jumping so much
	self.set (&qfields::jump_flag, G->time + qk::ad_MONAI_JUMPTIMEOUT);
	self.set (&qfields::touch, game::Fn (fnum::ad_Voreling_JumpTouch));
	bi::makevectors (self->angles);
	self.set (&qfields::velocity,
	          (G->v_forward * self->ad_jumpdist.x) + (glm::vec3 (0.0f, 0.0f, 1.0f) * self->ad_jumpdist.z));
	QSETF (self, fld::origin_z, 587297, self->origin.z + 4.0f);
	self.set (&qfields::flags, self->flags - (float)((int)self->flags & (int)qk::FL_ONGROUND));
	self.set (&qfields::oldorigin, self->origin);
}

// ad/ad_mon_voreling.qc:276
static void ad_voreling_leap6_act (Ent self)
{
	QCPP_VM ();
	// void() ad_voreling_leap6 =[ $jump6, ad_voreling_leap7 ] {
	if (qc::ad_CheckZeroVector (self->velocity) || qveq (self->oldorigin, self->origin))
	{
		// random jump angle
		self.set (&qfields::ideal_yaw, qbi::random () * 360.0f);
		self.set (&qfields::think, game::Fn (fnum::ad_voreling_leap3));
	}
	self.set (&qfields::oldorigin, self->origin);
}

// ad/ad_mon_voreling.qc:301
void ad_voreling_droptouch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_droptouch);
	if (!QI (bi::checkbottom (self)))
	{
		if ((float)((int)self->flags & (int)qk::FL_ONGROUND) != 0.0f)
		{
			self.set (&qfields::flags, self->flags - qk::FL_ONGROUND);
			QSETF (self, fld::origin_z, 587378, self->origin.z + 8.0f);
			// raise up
			bi::setorigin (self, self->origin);
			// reset timer
			self.set (&qfields::ad_attack_timer, G->time + 1.0f);
			bi::makevectors (self->angles);
			self.set (&qfields::velocity, (G->v_forward * 100.0f) + glm::vec3 (0.0f, 0.0f, 200.0f));
		}
		return;
	}
	self.set (&qfields::solid, qk::SOLID_SLIDEBOX);
	self.set (&qfields::movetype, qk::MOVETYPE_STEP);
	bi::setsize (self, self->ad_bbmins, self->ad_bbmaxs);
	self.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 0.0f));
	QSETF (self, fld::view_ofs_z, 587405, self->maxs.z * 0.5f);
	// No more jump touching
	self.set (&qfields::touch, game::Fn (fnum::ad_SUB_Null));
	// Setup goals and warn other monsters
	qc::ad_FoundHuntTarget (self, 1.0f);
	if ((float)((int)E (self->enemy)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		qc::ad_monster_sightsound (self);
	}
	self.set (&qfields::ad_th_stand, game::Fn (fnum::ad_voreling_idle1));
	self.set (&qfields::ad_th_walk, game::Fn (fnum::ad_voreling_walk1));
	self.set (&qfields::ad_th_run, game::Fn (fnum::ad_voreling_run1));
	self.set (&qfields::ad_th_slide, game::Fn (fnum::ad_voreling_slide1));
	self.set (&qfields::ad_th_melee, game::Fn (fnum::ad_voreling_bite1));
	if ((float)((int)self->spawnflags & (int)qk::ad_MON_VORELING_LARGE) != 0.0f)
	{
		self.set (&qfields::ad_th_missile, game::Fn (fnum::ad_voreling_spit1));
	}
	else
	{
		self.set (&qfields::ad_th_jump, game::Fn (fnum::ad_voreling_leap1));
	}
	if (!self->enemy)
	{
		self.set (&qfields::think, self->ad_th_stand);
	}
	else
	{
		self.set (&qfields::think, self->ad_th_run);
	}
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// ad/ad_mon_voreling.qc:352
static void ad_voreling_drop5_act (Ent self)
{
	QCPP_VM ();
	// void() ad_voreling_drop5 =[ $drop5, ad_voreling_drop5 ] {
	if (self->ad_attack_timer < G->time || self->velocity.z == 0.0f)
	{
		qc::ad_voreling_droptouch (self);
	}
}

// ad/ad_mon_voreling.qc:358
void ad_voreling_wakeup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_wakeup);
	if (self->health < 1.0f)
	{
		return;
	}
	self.set (&qfields::ad_th_slide, game::Fn (fnum::ad_SUB_Null));
	self.set (&qfields::ad_th_run, game::Fn (fnum::ad_SUB_Null));
	self.set (&qfields::ad_th_walk, game::Fn (fnum::ad_SUB_Null));
	self.set (&qfields::spawnflags, self->spawnflags - (float)((int)self->spawnflags & (int)qk::ad_MON_VORELING_CEILING));
	// reset flags
	self.set (&qfields::flags, qk::FL_MONSTER);
	if (G->ad_engine == qk::ad_ENG_FITZ)
	{
		QSETF (self, fld::origin_z, 587489, self->origin.z - 8.0f);
		// Unstick from ceiling
	}
	else
	{
		QSETF (self, fld::origin_z, 587494, self->origin.z - 32.0f);
		// Move down slightly
	}
	bi::setorigin (self, self->origin);
	// Affected by gravity
	self.set (&qfields::movetype, qk::MOVETYPE_TOSS);
	self.set (&qfields::solid, qk::SOLID_SLIDEBOX);
	// Stuck timer
	self.set (&qfields::ad_attack_timer, G->time + 1.0f);
	// Back to walking/running
	self.set (&qfields::ad_classmove, qk::ad_MON_MOVEWALK);
	// No pain
	self.set (&qfields::ad_pain_finished, G->time + 1.5f);
	// No attacking
	qc::ad_SUB_AttackFinished (self, 2.0f + qbi::random ());
	// Move towards face direction
	bi::makevectors (self->angles);
	// Slight nudge forward
	self.set (&qfields::velocity, G->v_forward * 50.0f);
	// Touch something?
	self.set (&qfields::touch, game::Fn (fnum::ad_voreling_droptouch));
	if (!QI (self->jump_flag))
	{
		// Don't jump straight away
		self.set (&qfields::jump_flag, (G->time + 1.0f) + (qbi::random () * 2.0f));
	}
	// Turn around, cat tricks!
	game::playFrame (game::Fn (fnum::ad_voreling_drop1));
}

// ad/ad_mon_voreling.qc:394
void ad_voreling_growangle (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_growangle);
	QSETF (self, fld::angles_y, 587534, self->angles.y + self->lefty);
}

// ad/ad_mon_voreling.qc:404
static void ad_voreling_grow10_act (Ent self)
{
	QCPP_VM ();
	// void() ad_voreling_grow10= [ $grow10, ad_voreling_run1 ] {
	if (bi::pointcontents (self->origin) == qk::CONTENT_SOLID)
	{
		self.set (&qfields::health, self->ad_gibhealth);
		qc::ad_Killed (G->self, G->self);
		return;
	}
	QSETF (G->self, fld::angles_y, 587578, self->angles.y + self->lefty);
	qc::ad_FoundHuntTarget (self, 1.0f);
	self.set (&qfields::ad_th_stand, game::Fn (fnum::ad_voreling_idle1));
	self.set (&qfields::ad_th_walk, game::Fn (fnum::ad_voreling_walk1));
	self.set (&qfields::ad_th_run, game::Fn (fnum::ad_voreling_run1));
	self.set (&qfields::ad_th_slide, game::Fn (fnum::ad_voreling_slide1));
	self.set (&qfields::ad_th_melee, game::Fn (fnum::ad_voreling_bite1));
	if ((float)((int)self->spawnflags & (int)qk::ad_MON_VORELING_LARGE) != 0.0f)
	{
		self.set (&qfields::ad_th_missile, game::Fn (fnum::ad_voreling_spit1));
		return;
	}
	self.set (&qfields::ad_th_jump, game::Fn (fnum::ad_voreling_leap1));
	self.set (&qfields::ad_th_jumpexit, game::Fn (fnum::ad_voreling_leap7));
}

// ad/ad_mon_voreling.qc:433
void ad_voreling_grow (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_grow);
	self.set (&qfields::ad_th_run, game::Fn (fnum::ad_SUB_Null));
	self.set (&qfields::ad_th_walk, game::Fn (fnum::ad_SUB_Null));
	self.set (&qfields::ad_th_stand, game::Fn (fnum::ad_SUB_Null));
	if (qbi::random () < 0.5f)
	{
		self.set (&qfields::lefty, 36.0f);
	}
	else
	{
		self.set (&qfields::lefty, -36.0f);
	}
	qc::ad_monster_sightsound (self);
	game::playFrame (game::Fn (fnum::ad_voreling_grow1));
}

// ad/ad_mon_voreling.qc:448
void ad_voreling_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_pain);
	if ((float)((int)self->spawnflags & (int)qk::ad_MON_VORELING_CEILING) != 0.0f)
	{
		self.set (&qfields::ad_pain_finished, G->time + 1.0f);
		qc::ad_voreling_wakeup (self);
		return;
	}
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	if (self->ad_pain_check > 0.0f)
	{
		qc::sound (self, qk::CHAN_VOICE, self->ad_pain_sound, 1.0f, qk::ATTN_NORM);
		self.set (&qfields::ad_pain_finished, G->time + 1.0f);
		if (self->ad_pain_check == 1.0f)
		{
			game::playFrame (game::Fn (fnum::ad_voreling_pain1));
			return;
		}
		if (self->ad_pain_check == 2.0f)
		{
			self.set (&qfields::ad_pain_finished, G->time + 0.200000003f);
			self.set (&qfields::ad_axhitme, 0.0f);
			game::playFrame (game::Fn (fnum::ad_voreling_pain1));
		}
	}
}

// ad/ad_mon_voreling.qc:495
void ad_voreling_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_die);
	game::self ().set (&qfields::max_health, qk::ad_MON_NOGIBVELOCITY);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_VORELING_CEILING) != 0.0f)
	{
		game::self ().set (&qfields::ad_gibondeath, 1.0f);
	}
	qc::ad_monster_death_precheck ();
	if (!QI (E (G->self)->ad_gibbed))
	{
		qc::sound (G->self, qk::CHAN_VOICE, qstr::voreling_death_wav, 1.0f, qk::ATTN_NORM);
		if (qbi::random () < 0.600000024f)
		{
			game::playFrame (game::Fn (fnum::ad_voreling_die1));
			return;
		}
		game::playFrame (game::Fn (fnum::ad_voreling_dieB1));
	}
}

// ad/ad_mon_voreling.qc:519
void ad_monster_voreling ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_voreling);
	const Ent self = game::self ();
	if (qc::ad_monster_checkspawn (self) == 1.0f)
	{
		return;
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_MON_VORELING_LARGE) != 0.0f)
	{
		self.set (&qfields::mdl, qstr::progs_mon_vorelingp_mdl);
		// Single Leg
		self.set (&qfields::ad_gib1mdl, qstr::progs_gib_vorelegp_mdl);
		bi::precache_model (self->mdl);
		bi::precache_model (self->ad_gib1mdl);
		// Spit Projectile
		bi::precache_model (Str (G->ad_MODEL_PROJ_VORE));
	}
	if (!(float)((int)self->spawnflags & (int)qk::ad_MON_VORELING_LARGE) || (self->ad_classtype == qk::ad_CT_CACHEVORELING))
	{
		self.set (&qfields::mdl, qstr::progs_mon_voreling_mdl);
		// Single Leg
		self.set (&qfields::ad_gib1mdl, qstr::progs_gib_voreleg_mdl);
		bi::precache_model (self->mdl);
		bi::precache_model (self->ad_gib1mdl);
	}
	self.set (&qfields::ad_idle_sound, qstr::voreling_idle_wav);
	bi::precache_sound (self->ad_idle_sound);
	bi::precache_sound (qstr::voreling_death_wav);
	self.set (&qfields::ad_pain_sound, qstr::voreling_pain_wav);
	bi::precache_sound (self->ad_pain_sound);
	// Spit misses
	bi::precache_sound (qstr::voreling_miss_wav);
	// Spit attack
	bi::precache_sound (qstr::voreling_hiss2_wav);
	bi::precache_sound (qstr::voreling_attackmunch_wav);
	bi::precache_sound (qstr::voreling_attacktear_wav);
	bi::precache_sound (qstr::voreling_jumpland_wav);
	self.set (&qfields::ad_sight_sound, qstr::voreling_sight_wav);
	bi::precache_sound (self->ad_sight_sound);
	if (self->ad_classtype != qk::ad_CT_CACHEVORELING)
	{
		qc::ad_setup_voreling ();
	}
}

// ad/ad_mon_voreling.qc:563
void ad_monster_shalrathminion ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_shalrathminion);
	const Ent self = game::self ();
	self.set (&qfields::ad_classtype, qk::ad_CT_CACHEVORELING);
	// Precache both vorelings
	self.set (&qfields::spawnflags, qk::ad_MON_VORELING_LARGE);
	qc::ad_monster_voreling ();
}

// ad/ad_mon_voreling.qc:571
void ad_setup_voreling ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_setup_voreling);
	const Ent self = game::self ();
	// No interaction with world
	self.set (&qfields::solid, qk::SOLID_NOT);
	// Static item, no movement
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, qk::ad_BBOX_TINY);
	}
	self.set (&qfields::ad_gibbed, 0.0f);
	// Always flinch
	self.set (&qfields::ad_pain_flinch, 10.0f);
	self.set (&qfields::ad_steptype, qk::ad_FS_TYPELIGHT);
	// can be chopped with shadow axe
	self.set (&qfields::ad_pain_longanim, 1.0f);
	// No humanoid death sound
	self.set (&qfields::ad_blockudeath, 1.0f);
	// Bite attack offset
	self.set (&qfields::ad_meleeoffset, glm::vec3 (20.0f, 0.0f, 0.0f));
	// Used by purple voreling, at jaws
	self.set (&qfields::ad_attack_offset, glm::vec3 (14.0f, 0.0f, 8.0f));
	// Can never be a turret
	self.set (&qfields::ad_movespeed, 1.0f);
	// Use swamplings if wanting poison
	self.set (&qfields::ad_poisonous, 0.0f);
	self.set (&qfields::ad_deathstring, qstr::was_nibbled_by_a_voreling_nl);
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	self.set (&qfields::ad_th_checkattack, game::Fn (fnum::ad_VorelingCheckAttack));
	self.set (&qfields::ad_th_pain, game::Fn (fnum::ad_voreling_pain));
	self.set (&qfields::ad_th_die, game::Fn (fnum::ad_voreling_die));
	if (!QI (self->ad_classtype))
	{
		self.set (&qfields::ad_classtype, qk::ad_CT_MONVORELING);
	}
	self.set (&qfields::ad_classgroup, qk::ad_CG_SPIDER);
	self.set (&qfields::ad_classmove, qk::ad_MON_MOVEWALK);
	if ((float)((int)self->spawnflags & (int)qk::ad_MON_VORELING_LARGE) != 0.0f)
	{
		if (self->health < 1.0f)
		{
			self.set (&qfields::health, 60.0f);
		}
		self.set (&qfields::ad_gibhealth, -25.0f);
		self.set (&qfields::ad_th_missile, game::Fn (fnum::ad_voreling_spit1));
	}
	else
	{
		if (self->health < 1.0f)
		{
			self.set (&qfields::health, 30.0f);
		}
		self.set (&qfields::ad_gibhealth, -20.0f);
		self.set (&qfields::ad_th_jump, game::Fn (fnum::ad_voreling_leap1));
		self.set (&qfields::ad_th_jumpexit, game::Fn (fnum::ad_voreling_leap7));
		if (qc::ad_CheckZeroVector (self->ad_jumpdist) != 0.0f)
		{
			self.set (&qfields::ad_jumpdist, glm::vec3 (500.0f, 0.0f, 200.0f));
		}
		if (self->ad_jumprange.x <= 0.0f)
		{
			QSETF (G->self, fld::ad_jumprange_x, 587880, qk::ad_MONAI_JUMPVORELINGNEAR);
		}
		if (self->ad_jumprange.y <= self->ad_jumprange.x)
		{
			QSETF (G->self, fld::ad_jumprange_y, 587886, qk::ad_MONAI_JUMPVORELINGFAR);
		}
	}
	if (self->ad_dangle != 0.0f)
	{
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_MON_VORELING_CEILING));
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_MON_VORELING_CEILING) != 0.0f)
	{
		self.set (&qfields::ad_th_walk, game::Fn (fnum::ad_voreling_idleup1));
		self.set (&qfields::ad_th_stand, game::Fn (fnum::ad_voreling_idleup1));
		self.set (&qfields::ad_th_slide, game::Fn (fnum::ad_voreling_wakeup));
		self.set (&qfields::ad_th_run, game::Fn (fnum::ad_voreling_wakeup));
		self.set (&qfields::ad_th_jump, game::Fn (fnum::ad_voreling_wakeup));
		self.set (&qfields::ad_th_missile, game::Fn (fnum::ad_voreling_wakeup));
		self.set (&qfields::ad_th_melee, game::Fn (fnum::ad_voreling_wakeup));
	}
	else if (self->ad_classtype == qk::ad_CT_MINIONVORELING)
	{
		self.set (&qfields::ad_th_run, game::Fn (fnum::ad_voreling_grow));
		self.set (&qfields::ad_th_walk, game::Fn (fnum::ad_voreling_grow));
		self.set (&qfields::ad_th_stand, game::Fn (fnum::ad_voreling_grow));
		self.set (&qfields::ad_th_slide, game::Fn (fnum::ad_SUB_Null));
		self.set (&qfields::ad_th_melee, game::Fn (fnum::ad_SUB_Null));
		self.set (&qfields::ad_th_jump, game::Fn (fnum::ad_SUB_Null));
		self.set (&qfields::ad_th_missile, game::Fn (fnum::ad_SUB_Null));
	}
	else
	{
		self.set (&qfields::ad_th_stand, game::Fn (fnum::ad_voreling_idle1));
		self.set (&qfields::ad_th_walk, game::Fn (fnum::ad_voreling_walk1));
		self.set (&qfields::ad_th_run, game::Fn (fnum::ad_voreling_run1));
		self.set (&qfields::ad_th_melee, game::Fn (fnum::ad_voreling_bite1));
		self.set (&qfields::ad_th_slide, game::Fn (fnum::ad_voreling_slide1));
	}
	qc::ad_monster_start ();
}

// ad/ad_mon_voreling.qc:655
void ad_minion_voreling (glm::vec3 ad_minion_org, Ent ad_minion_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_minion_voreling);
	const Ent self = game::self ();
	if (qc::ad_entity_pcontent (self, ad_minion_org) != 0.0f)
	{
		return;
	}
	// Update spawn counters
	qc::ad_update_minioncount (self->owner, 1.0f);
	int ad_minion = bi::spawn ().ofs ();
	// For function searching
	Ent (ad_minion).set (&qfields::classname, qstr::monster_voreling);
	// Move to new location
	bi::setorigin (Ent (ad_minion), ad_minion_org);
	// Spawner Parent Link
	Ent (ad_minion).set (&qfields::owner, self->owner);
	// Stop gibs interacting with minion
	self.set (&qfields::owner, Ent (ad_minion));
	// make sure are blank
	Ent (ad_minion).set (&qfields::flags, 0.0f);
	Ent (ad_minion).set (&qfields::effects, 0.0f);
	// Always gib on death
	Ent (ad_minion).set (&qfields::ad_gibondeath, 1.0f);
	// Special minion class
	Ent (ad_minion).set (&qfields::ad_classtype, qk::ad_CT_MINIONVORELING);
	// Target to attack
	Ent (ad_minion).set (&qfields::enemy, ad_minion_targ);
	Ent (ad_minion).set (&qfields::spawnflags, 0.0f);
	// Minion flag
	Ent (ad_minion).set (&qfields::ad_minion_active, 1.0f);
	// Get rid of body
	Ent (ad_minion).set (&qfields::ad_bodyfadeaway, 1.0f);
	if (qbi::random () < 0.200000003f)
	{
		Ent (ad_minion).set (&qfields::spawnflags, qk::ad_MON_VORELING_LARGE);
	}
	else
	{
		Ent (ad_minion).set (&qfields::spawnflags, 0.0f);
	}
	if ((float)((int)E (ad_minion)->spawnflags & (int)qk::ad_MON_VORELING_LARGE) != 0.0f)
	{
		// Purpler horror
		Ent (ad_minion).set (&qfields::mdl, qstr::progs_mon_vorelingp_mdl);
		// Single Leg
		Ent (ad_minion).set (&qfields::ad_gib1mdl, qstr::progs_gib_vorelegp_mdl);
		// Creamy delight
	}
	else
	{
		Ent (ad_minion).set (&qfields::mdl, qstr::progs_mon_voreling_mdl);
		// Single Leg
		Ent (ad_minion).set (&qfields::ad_gib1mdl, qstr::progs_gib_voreleg_mdl);
	}
	Ent (ad_minion).set (&qfields::ad_idle_sound, qstr::voreling_idle_wav);
	Ent (ad_minion).set (&qfields::ad_sight_sound, qstr::voreling_sight_wav);
	Ent (ad_minion).set (&qfields::ad_pain_sound, qstr::voreling_pain_wav);
	Ent (ad_minion).set (&qfields::nextthink, G->time + 0.00999999978f);
	Ent (ad_minion).set (&qfields::think, game::Fn (fnum::ad_setup_voreling));
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_voreling[] = {
	// ad/ad_mon_voreling.qc:40
	{fnum::ad_voreling_idle1, 0, fnum::ad_voreling_idle2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_stand (); }}, // $idle1
	{fnum::ad_voreling_idle2, 1, fnum::ad_voreling_idle3, [] (Ent) { qc::ad_ai_stand (); }}, // $idle2
	{fnum::ad_voreling_idle3, 2, fnum::ad_voreling_idle4, [] (Ent) { qc::ad_ai_stand (); }}, // $idle3
	{fnum::ad_voreling_idle4, 3, fnum::ad_voreling_idle5, [] (Ent) { qc::ad_ai_stand (); }}, // $idle4
	{fnum::ad_voreling_idle5, 4, fnum::ad_voreling_idle6, [] (Ent) { qc::ad_ai_stand (); }}, // $idle5
	{fnum::ad_voreling_idle6, 5, fnum::ad_voreling_idle7, [] (Ent) { qc::ad_ai_stand (); }}, // $idle6
	{fnum::ad_voreling_idle7, 6, fnum::ad_voreling_idle8, [] (Ent) { qc::ad_ai_stand (); }}, // $idle7
	{fnum::ad_voreling_idle8, 7, fnum::ad_voreling_idle9, [] (Ent) { qc::ad_ai_stand (); }}, // $idle8
	{fnum::ad_voreling_idle9, 8, fnum::ad_voreling_idle10, [] (Ent) { qc::ad_ai_stand (); }}, // $idle9
	{fnum::ad_voreling_idle10, 9, fnum::ad_voreling_idle11, [] (Ent) { qc::ad_ai_stand (); }}, // $idle10
	{fnum::ad_voreling_idle11, 10, fnum::ad_voreling_idle12, [] (Ent) { qc::ad_ai_stand (); }}, // $idle11
	{fnum::ad_voreling_idle12, 11, fnum::ad_voreling_idle13, [] (Ent) { qc::ad_ai_stand (); }}, // $idle12
	{fnum::ad_voreling_idle13, 12, fnum::ad_voreling_idle1, [] (Ent) { qc::ad_ai_stand (); }}, // $idle13

	// ad/ad_mon_voreling.qc:55
	{fnum::ad_voreling_walk1, 34, fnum::ad_voreling_walk2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_walk (4.0f); }}, // $walk1
	{fnum::ad_voreling_walk2, 35, fnum::ad_voreling_walk3, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); qc::ad_ai_walk (3.0f); }}, // $walk2
	{fnum::ad_voreling_walk3, 36, fnum::ad_voreling_walk4, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk3
	{fnum::ad_voreling_walk4, 37, fnum::ad_voreling_walk5, [] (Ent) { qc::ad_ai_walk (5.0f); }}, // $walk4
	{fnum::ad_voreling_walk5, 38, fnum::ad_voreling_walk1, [] (Ent) { qc::ad_ai_walk (5.0f); }}, // $walk5

	// ad/ad_mon_voreling.qc:75
	{fnum::ad_voreling_runp1, 0, fnum::ad_voreling_runp2, [] (Ent) { qc::ad_voreling_runpause (); }}, // $idle1
	{fnum::ad_voreling_runp2, 1, fnum::ad_voreling_runp3, [] (Ent) { qc::ad_voreling_runpause (); }}, // $idle2
	{fnum::ad_voreling_runp3, 2, fnum::ad_voreling_runp4, [] (Ent) { qc::ad_voreling_runpause (); }}, // $idle3
	{fnum::ad_voreling_runp4, 3, fnum::ad_voreling_runp5, [] (Ent) { qc::ad_voreling_runpause (); }}, // $idle4
	{fnum::ad_voreling_runp5, 4, fnum::ad_voreling_runp6, [] (Ent) { qc::ad_voreling_runpause (); }}, // $idle5
	{fnum::ad_voreling_runp6, 5, fnum::ad_voreling_runp7, [] (Ent) { qc::ad_voreling_runpause (); }}, // $idle6
	{fnum::ad_voreling_runp7, 6, fnum::ad_voreling_runp8, [] (Ent) { qc::ad_voreling_runpause (); }}, // $idle7
	{fnum::ad_voreling_runp8, 7, fnum::ad_voreling_runp9, [] (Ent) { qc::ad_voreling_runpause (); }}, // $idle8
	{fnum::ad_voreling_runp9, 8, fnum::ad_voreling_runp10, [] (Ent) { qc::ad_voreling_runpause (); }}, // $idle9
	{fnum::ad_voreling_runp10, 9, fnum::ad_voreling_runp11, [] (Ent) { qc::ad_voreling_runpause (); }}, // $idle10
	{fnum::ad_voreling_runp11, 10, fnum::ad_voreling_runp12, [] (Ent) { qc::ad_voreling_runpause (); }}, // $idle11
	{fnum::ad_voreling_runp12, 11, fnum::ad_voreling_runp13, [] (Ent) { qc::ad_voreling_runpause (); }}, // $idle12
	{fnum::ad_voreling_runp13, 12, fnum::ad_voreling_runp1, [] (Ent) { qc::ad_voreling_runpause (); }}, // $idle13

	// ad/ad_mon_voreling.qc:110
	{fnum::ad_voreling_run1, 39, fnum::ad_voreling_run2, ad_voreling_run1_act}, // $run1
	{fnum::ad_voreling_run2, 40, fnum::ad_voreling_run3, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); qc::ad_voreling_checkpause (6.0f); }}, // $run2
	{fnum::ad_voreling_run3, 41, fnum::ad_voreling_run4, [] (Ent) { qc::ad_voreling_checkpause (8.0f); }}, // $run3
	{fnum::ad_voreling_run4, 42, fnum::ad_voreling_run5, [] (Ent) { qc::ad_voreling_checkpause (10.0f); }}, // $run4
	{fnum::ad_voreling_run5, 39, fnum::ad_voreling_run6, [] (Ent) { qc::ad_voreling_checkpause (8.0f); }}, // $run1
	{fnum::ad_voreling_run6, 40, fnum::ad_voreling_run7, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); qc::ad_voreling_checkpause (6.0f); }}, // $run2
	{fnum::ad_voreling_run7, 41, fnum::ad_voreling_run8, [] (Ent) { qc::ad_voreling_checkpause (8.0f); }}, // $run3
	{fnum::ad_voreling_run8, 42, fnum::ad_voreling_run1, [] (Ent) { qc::ad_voreling_checkpause (10.0f); }}, // $run4

	// ad/ad_mon_voreling.qc:126
	{fnum::ad_voreling_slide1, 34, fnum::ad_voreling_slide2, [] (Ent self) { qc::ad_ai_run_slide (self, 6.0f); qc::ad_monster_idle_sound (self); }}, // $walk1
	{fnum::ad_voreling_slide2, 35, fnum::ad_voreling_slide3, [] (Ent self) { qc::ad_ai_run_slide (self, 4.0f); }}, // $walk2
	{fnum::ad_voreling_slide3, 36, fnum::ad_voreling_slide4, [] (Ent self) { qc::ad_ai_run_slide (self, 6.0f); }}, // $walk3
	{fnum::ad_voreling_slide4, 37, fnum::ad_voreling_slide5, [] (Ent self) { qc::ad_ai_run_slide (self, 4.0f); }}, // $walk4
	{fnum::ad_voreling_slide5, 38, fnum::ad_voreling_run1, [] (Ent) { qc::ad_ai_run (4.0f); }}, // $walk5

	// ad/ad_mon_voreling.qc:161
	{fnum::ad_voreling_spit1, 56, fnum::ad_voreling_spit2, ad_voreling_spit1_act}, // $pain1
	{fnum::ad_voreling_spit2, 57, fnum::ad_voreling_spit3, ad_voreling_spit2_act}, // $pain2
	{fnum::ad_voreling_spit3, 49, fnum::ad_voreling_spit4, ad_voreling_spit3_act}, // $bite1
	{fnum::ad_voreling_spit4, 50, fnum::ad_voreling_spit5, ad_voreling_spit4_act}, // $bite2
	{fnum::ad_voreling_spit5, 51, fnum::ad_voreling_spit6, [] (Ent self) { qc::ad_voreling_spitacid (self, 0.0f); }}, // $bite3
	{fnum::ad_voreling_spit6, 52, fnum::ad_voreling_spit7, [] (Ent self) { qc::ad_voreling_spitacid (self, 0.100000001f); }}, // $bite4
	{fnum::ad_voreling_spit7, 53, fnum::ad_voreling_spit8}, // $bite5
	{fnum::ad_voreling_spit8, 54, fnum::ad_voreling_spit9}, // $bite6
	{fnum::ad_voreling_spit9, 55, fnum::ad_voreling_run1}, // $bite7

	// ad/ad_mon_voreling.qc:206
	{fnum::ad_voreling_bite1, 49, fnum::ad_voreling_bite2, [] (Ent self) { qc::ad_ai_face (self); }}, // $bite1
	{fnum::ad_voreling_bite2, 50, fnum::ad_voreling_bite3, [] (Ent self) { qc::ad_ai_face (self); }}, // $bite2
	{fnum::ad_voreling_bite3, 51, fnum::ad_voreling_bite4, [] (Ent self) { qc::ad_ai_face (self); }}, // $bite3
	{fnum::ad_voreling_bite4, 52, fnum::ad_voreling_bite5, [] (Ent) { qc::ad_voreling_melee (); }}, // $bite4
	{fnum::ad_voreling_bite5, 53, fnum::ad_voreling_bite6}, // $bite5
	{fnum::ad_voreling_bite6, 54, fnum::ad_voreling_bite7, ad_voreling_bite6_act}, // $bite6
	{fnum::ad_voreling_bite7, 55, fnum::ad_voreling_run1}, // $bite7

	// ad/ad_mon_voreling.qc:257
	{fnum::ad_voreling_leap1, 43, fnum::ad_voreling_leap2, ad_voreling_leap1_act}, // $jump1
	{fnum::ad_voreling_leap2, 44, fnum::ad_voreling_leap3, [] (Ent self) { qc::ad_ai_face (self); }}, // $jump2
	{fnum::ad_voreling_leap3, 45, fnum::ad_voreling_leap4, ad_voreling_leap3_act}, // $jump3
	{fnum::ad_voreling_leap4, 46, fnum::ad_voreling_leap5}, // $jump4
	{fnum::ad_voreling_leap5, 47, fnum::ad_voreling_leap6}, // $jump5
	{fnum::ad_voreling_leap6, 48, fnum::ad_voreling_leap7, ad_voreling_leap6_act}, // $jump6
	{fnum::ad_voreling_leap7, 45, fnum::ad_voreling_leap8, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); }}, // $jump3
	{fnum::ad_voreling_leap8, 44, fnum::ad_voreling_leap9, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); }}, // $jump2
	{fnum::ad_voreling_leap9, 43, fnum::ad_voreling_run1, [] (Ent self) { qc::ad_ai_resetangles (self); }}, // $jump1

	// ad/ad_mon_voreling.qc:292
	{fnum::ad_voreling_idleup1, 13, fnum::ad_voreling_idleup2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_stand (); }}, // $idleup1
	{fnum::ad_voreling_idleup2, 14, fnum::ad_voreling_idleup3, [] (Ent) { qc::ad_ai_stand (); }}, // $idleup2
	{fnum::ad_voreling_idleup3, 15, fnum::ad_voreling_idleup4, [] (Ent) { qc::ad_ai_stand (); }}, // $idleup3
	{fnum::ad_voreling_idleup4, 16, fnum::ad_voreling_idleup5, [] (Ent) { qc::ad_ai_stand (); }}, // $idleup4
	{fnum::ad_voreling_idleup5, 17, fnum::ad_voreling_idleup6, [] (Ent) { qc::ad_ai_stand (); }}, // $idleup5
	{fnum::ad_voreling_idleup6, 18, fnum::ad_voreling_idleup1, [] (Ent) { qc::ad_ai_stand (); }}, // $idleup6

	// ad/ad_mon_voreling.qc:348
	{fnum::ad_voreling_drop1, 19, fnum::ad_voreling_drop2}, // $drop1
	{fnum::ad_voreling_drop2, 20, fnum::ad_voreling_drop3}, // $drop2
	{fnum::ad_voreling_drop3, 21, fnum::ad_voreling_drop4}, // $drop3
	{fnum::ad_voreling_drop4, 22, fnum::ad_voreling_drop5}, // $drop4
	{fnum::ad_voreling_drop5, 23, fnum::ad_voreling_drop5, ad_voreling_drop5_act}, // $drop5

	// ad/ad_mon_voreling.qc:395
	{fnum::ad_voreling_grow1, 24, fnum::ad_voreling_grow2}, // $grow1
	{fnum::ad_voreling_grow2, 25, fnum::ad_voreling_grow3, [] (Ent self) { qc::ad_voreling_growangle (self); }}, // $grow2
	{fnum::ad_voreling_grow3, 26, fnum::ad_voreling_grow4, [] (Ent self) { qc::ad_voreling_growangle (self); }}, // $grow3
	{fnum::ad_voreling_grow4, 27, fnum::ad_voreling_grow5, [] (Ent self) { qc::ad_voreling_growangle (self); }}, // $grow4
	{fnum::ad_voreling_grow5, 28, fnum::ad_voreling_grow6, [] (Ent self) { qc::ad_voreling_growangle (self); }}, // $grow5
	{fnum::ad_voreling_grow6, 29, fnum::ad_voreling_grow7, [] (Ent self) { qc::ad_voreling_growangle (self); }}, // $grow6
	{fnum::ad_voreling_grow7, 30, fnum::ad_voreling_grow8, [] (Ent self) { qc::ad_voreling_growangle (self); }}, // $grow7
	{fnum::ad_voreling_grow8, 31, fnum::ad_voreling_grow9, [] (Ent self) { qc::ad_voreling_growangle (self); }}, // $grow8
	{fnum::ad_voreling_grow9, 32, fnum::ad_voreling_grow10, [] (Ent self) { qc::ad_voreling_growangle (self); }}, // $grow9
	{fnum::ad_voreling_grow10, 33, fnum::ad_voreling_run1, ad_voreling_grow10_act}, // $grow10

	// ad/ad_mon_voreling.qc:443
	{fnum::ad_voreling_pain1, 56, fnum::ad_voreling_pain2}, // $pain1
	{fnum::ad_voreling_pain2, 57, fnum::ad_voreling_run1}, // $pain2

	// ad/ad_mon_voreling.qc:475
	{fnum::ad_voreling_die1, 58, fnum::ad_voreling_die2}, // $death1
	{fnum::ad_voreling_die2, 59, fnum::ad_voreling_die3, [] (Ent) { qc::ad_monster_check_gib (); }}, // $death2
	{fnum::ad_voreling_die3, 60, fnum::ad_voreling_die4, [] (Ent) { qc::ad_monster_check_gib (); game::self ().set (&qfields::solid, 0.0f); }}, // $death3
	{fnum::ad_voreling_die4, 61, fnum::ad_voreling_die5}, // $death4
	{fnum::ad_voreling_die5, 62, fnum::ad_voreling_die6, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $death5
	{fnum::ad_voreling_die6, 63, fnum::ad_voreling_die6, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $death6

	// ad/ad_mon_voreling.qc:484
	{fnum::ad_voreling_dieB1, 64, fnum::ad_voreling_dieB2}, // $deathB1
	{fnum::ad_voreling_dieB2, 65, fnum::ad_voreling_dieB3, [] (Ent) { qc::ad_monster_check_gib (); }}, // $deathB2
	{fnum::ad_voreling_dieB3, 66, fnum::ad_voreling_dieB4, [] (Ent) { qc::ad_monster_check_gib (); game::self ().set (&qfields::solid, 0.0f); }}, // $deathB3
	{fnum::ad_voreling_dieB4, 67, fnum::ad_voreling_dieB5}, // $deathB4
	{fnum::ad_voreling_dieB5, 68, fnum::ad_voreling_dieB6}, // $deathB5
	{fnum::ad_voreling_dieB6, 69, fnum::ad_voreling_dieB7, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $deathB6
	{fnum::ad_voreling_dieB7, 70, fnum::ad_voreling_dieB7, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $deathB7
};
// clang-format on
extern const game::FrameTable ad_mon_voreling_frames {frames_ad_mon_voreling, (int)Q_COUNTOF (frames_ad_mon_voreling)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
