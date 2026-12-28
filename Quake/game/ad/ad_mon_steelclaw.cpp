// ad_mon_steelclaw.cpp -- the game code of QuakeC's ad/ad_mon_steelclaw.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/ad_mon_steelclaw.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_steelclaw.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int ad_movespeed = 3089;
constexpr int pos1 = 530;
constexpr int ad_pain_finished = 3035;
constexpr int ad_jumprange_x = 3540;
constexpr int ad_jumprange_y = 3541;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_steelc_idle1 = 17354;
constexpr int ad_steelc_idle2 = 17355;
constexpr int ad_steelc_idle3 = 17356;
constexpr int ad_steelc_idle4 = 17357;
constexpr int ad_steelc_idle5 = 17358;
constexpr int ad_steelc_idle6 = 17359;
constexpr int ad_steelc_idle7 = 17360;
constexpr int ad_steelc_idle8 = 17361;
constexpr int ad_steelc_idle9 = 17362;
constexpr int ad_steelc_idle10 = 17363;
constexpr int ad_steelc_idle11 = 17364;
constexpr int ad_steelc_idle12 = 17365;
constexpr int ad_steelc_idle13 = 17366;
constexpr int ad_steelc_walk1 = 17367;
constexpr int ad_steelc_walk2 = 17368;
constexpr int ad_steelc_walk3 = 17369;
constexpr int ad_steelc_walk4 = 17370;
constexpr int ad_steelc_walk5 = 17371;
constexpr int ad_steelc_walk6 = 17372;
constexpr int ad_steelc_walk7 = 17373;
constexpr int ad_steelc_walk8 = 17374;
constexpr int ad_steelc_runpause = 17375;
constexpr int ad_steelc_runp1 = 17376;
constexpr int ad_steelc_runp2 = 17377;
constexpr int ad_steelc_runp3 = 17378;
constexpr int ad_steelc_runp4 = 17379;
constexpr int ad_steelc_runp5 = 17380;
constexpr int ad_steelc_runp6 = 17381;
constexpr int ad_steelc_runp7 = 17382;
constexpr int ad_steelc_runp8 = 17383;
constexpr int ad_steelc_runp9 = 17384;
constexpr int ad_steelc_runp10 = 17385;
constexpr int ad_steelc_runp11 = 17386;
constexpr int ad_steelc_runp12 = 17387;
constexpr int ad_steelc_runp13 = 17388;
constexpr int ad_steelc_checkpause = 17389;
constexpr int ad_steelc_run1 = 17390;
constexpr int ad_steelc_run2 = 17391;
constexpr int ad_steelc_run3 = 17392;
constexpr int ad_steelc_run4 = 17393;
constexpr int ad_steelc_run5 = 17394;
constexpr int ad_steelc_run6 = 17395;
constexpr int ad_steelc_run7 = 17396;
constexpr int ad_steelc_run8 = 17397;
constexpr int ad_steelc_slide1 = 17398;
constexpr int ad_steelc_slide2 = 17399;
constexpr int ad_steelc_slide3 = 17400;
constexpr int ad_steelc_slide4 = 17401;
constexpr int ad_steelc_slide5 = 17402;
constexpr int ad_steelc_slide6 = 17403;
constexpr int ad_steelc_slide7 = 17404;
constexpr int ad_steelc_slide8 = 17405;
constexpr int ad_steelc_melee = 17406;
constexpr int ad_steelc_bite1 = 17407;
constexpr int ad_steelc_bite2 = 17408;
constexpr int ad_steelc_bite3 = 17409;
constexpr int ad_steelc_bite4 = 17410;
constexpr int ad_steelc_bite5 = 17411;
constexpr int ad_steelc_bite6 = 17412;
constexpr int ad_steelc_bite7 = 17413;
constexpr int ad_steelc_bite8 = 17414;
constexpr int ad_steelc_bite9 = 17415;
constexpr int ad_steelc_JumpTouch = 17416;
constexpr int ad_steelc_leap1 = 17417;
constexpr int ad_steelc_leap2 = 17418;
constexpr int ad_steelc_leap3 = 17419;
constexpr int ad_steelc_leap4 = 17420;
constexpr int ad_steelc_leap5 = 17421;
constexpr int ad_steelc_leap6 = 17422;
constexpr int ad_steelc_leap7 = 17423;
constexpr int ad_steelc_leap8 = 17424;
constexpr int ad_steelc_leap9 = 17425;
constexpr int ad_steelc_leap10 = 17426;
constexpr int ad_steelc_paind1 = 17427;
constexpr int ad_steelc_paind2 = 17428;
constexpr int ad_steelc_paind3 = 17429;
constexpr int ad_steelc_paind4 = 17430;
constexpr int ad_steelc_paind5 = 17431;
constexpr int ad_steelc_painu1 = 17432;
constexpr int ad_steelc_painu2 = 17433;
constexpr int ad_steelc_painu3 = 17434;
constexpr int ad_steelc_painu4 = 17435;
constexpr int ad_steelc_pain = 17436;
constexpr int ad_steelc_die1 = 17437;
constexpr int ad_steelc_die2 = 17438;
constexpr int ad_steelc_die3 = 17439;
constexpr int ad_steelc_die4 = 17440;
constexpr int ad_steelc_die5 = 17441;
constexpr int ad_steelc_die6 = 17442;
constexpr int ad_steelc_die7 = 17443;
constexpr int ad_steelc_die8 = 17444;
constexpr int ad_steelc_die9 = 17445;
constexpr int ad_steelc_die10 = 17446;
constexpr int ad_steelc_die = 17447;
constexpr int ad_monster_steelclaw = 17448;
constexpr int ad_SUB_Null = 9730;
constexpr int ad_SteelclawCheckAttack = 10310;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm progs_gib_steelbody_mdl {69573}; // "progs/gib_steelbody.mdl"
constexpr game::StrImm progs_gib_steelleg_mdl {69572}; // "progs/gib_steelleg.mdl"
constexpr game::StrImm progs_h_steelclaw_mdl {69571}; // "progs/h_steelclaw.mdl"
constexpr game::StrImm progs_mon_steelclaw_mdl {69570}; // "progs/mon_steelclaw.mdl"
constexpr game::StrImm steelclaw_attackmunch_wav {69565}; // "steelclaw/attackmunch.wav"
constexpr game::StrImm steelclaw_attacktear_wav {69566}; // "steelclaw/attacktear.wav"
constexpr game::StrImm steelclaw_death1_wav {69578}; // "steelclaw/death1.wav"
constexpr game::StrImm steelclaw_idle1_wav {69574}; // "steelclaw/idle1.wav"
constexpr game::StrImm steelclaw_idle2_wav {69575}; // "steelclaw/idle2.wav"
constexpr game::StrImm steelclaw_jumpattack1_wav {69568}; // "steelclaw/jumpattack1.wav"
constexpr game::StrImm steelclaw_jumpattack2_wav {69569}; // "steelclaw/jumpattack2.wav"
constexpr game::StrImm steelclaw_jumphit_wav {69567}; // "steelclaw/jumphit.wav"
constexpr game::StrImm steelclaw_jumpland_wav {69579}; // "steelclaw/jumpland.wav"
constexpr game::StrImm steelclaw_pain1_wav {69576}; // "steelclaw/pain1.wav"
constexpr game::StrImm steelclaw_pain2_wav {69577}; // "steelclaw/pain2.wav"
constexpr game::StrImm steelclaw_sight1_wav {69580}; // "steelclaw/sight1.wav"
constexpr game::StrImm was_bled_out_by_a_steelclaw {69581}; // " was bled out by a Steelclaw\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_mon_steelclaw.qc:72
void ad_steelc_runpause ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_steelc_runpause);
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

// ad/ad_mon_steelclaw.qc:100
void ad_steelc_checkpause (float ad_dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_steelc_checkpause);
	if (!E (G->self)->enemy)
	{
		return;
	}
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	QSETF (G->self, fld::ad_movespeed, 585035, E (G->self)->ad_movespeed + 1.0f);
	qc::ad_ai_run (ad_dist + E (G->self)->ad_movespeed);
	if (E (G->self)->ad_enemydist < qk::ad_MONAI_RUNPAUSE)
	{
		return;
	}
	if ((E (G->self)->ad_movespeed > 7.0f) && (qbi::random () < 0.200000003f))
	{
		game::self ().set (&qfields::jump_flag, G->time + qbi::random ());
		game::self ().set (&qfields::think, game::Fn (fnum::ad_steelc_runp1));
	}
}

// ad/ad_mon_steelclaw.qc:120
static void ad_steelc_run1_act (Ent)
{
	// void() ad_steelc_run1 =[ $walk1, ad_steelc_run2 ] {self.ad_movespeed = 0; ad_monster_idle_sound();ad_steelc_checkpause(8);};
	game::self ().set (&qfields::ad_movespeed, 0.0f);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_steelc_checkpause (8.0f);
}

// ad/ad_mon_steelclaw.qc:143
void ad_steelc_melee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_steelc_melee);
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
	// Too far away // AD support: reach and melee arc (fight.qc
	F (OFS_PARM0) = qc::ad_ai_checkmelee (game::self (), qk::ad_MONAI_MELEESTEELCLAW, 0.0f);
	F (OFS_PARM1) = 0.0f;
	F (OFS_PARM2) = 0.0f;
	QCPP_CALL (585147, 3, game::entrySelf<qc::VR_MeleeBlow>);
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
		qc::sound (G->self, qk::CHAN_WEAPON, qstr::steelclaw_attackmunch_wav, 1.0f, 1.0f);
	}
	else
	{
		qc::sound (G->self, qk::CHAN_WEAPON, qstr::steelclaw_attacktear_wav, 1.0f, 1.0f);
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

// ad/ad_mon_steelclaw.qc:172
static void ad_steelc_bite3_act (Ent self)
{
	QCPP_VM ();
	// void() ad_steelc_bite3 = [ $atkup7, ad_steelc_bite4 ] {ad_ai_face();
	qc::ad_ai_face (self);
	if (!qc::ad_ai_checkmelee (self, qk::ad_MONAI_MELEESPIDER, 0.0f) && self->health > 0.0f)
	{
		self.set (&qfields::think, game::Fn (fnum::ad_steelc_bite9));
	}
}

// ad/ad_mon_steelclaw.qc:186
void ad_steelc_JumpTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_steelc_JumpTouch);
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
		qc::sound (G->self, qk::CHAN_VOICE, qstr::steelclaw_jumphit_wav, 1.0f, qk::ATTN_NORM);
		qc::ad_BleedDeBuff (G->other);
		qc::ad_spawn_touchblood (G->self, Ent (QI (E (G->self)->enemy.bits ())), 100.0f);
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

// ad/ad_mon_steelclaw.qc:215
static void ad_steelc_leap1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_steelc_leap1 =[ $jump1, ad_steelc_leap2 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// Stop jumping so much
	self.set (&qfields::jump_flag, G->time + qk::ad_MONAI_JUMPSTEELTIME);
	if (qbi::random () > 0.5f)
	{
		self.set (&qfields::volume, 0.5f + (qbi::random () * 0.5f));
		if (self->lefty < 1.0f)
		{
			qc::sound (self, qk::CHAN_VOICE, qstr::steelclaw_jumpattack1_wav, self->volume, qk::ATTN_NORM);
		}
		else
		{
			qc::sound (self, qk::CHAN_VOICE, qstr::steelclaw_jumpattack2_wav, self->volume, qk::ATTN_NORM);
		}
		self.set (&qfields::lefty, 1.0f - self->lefty);
	}
}

// ad/ad_mon_steelclaw.qc:225
static void ad_steelc_leap3_act (Ent self)
{
	QCPP_VM ();
	// void() ad_steelc_leap3 =[ $jump5, ad_steelc_leap4 ] {ad_ai_face();
	qc::ad_ai_face (self);
	self.set (&qfields::ad_attack_speed, self->ad_jumpdist.x + (qbi::random () * self->ad_jumpdist.z));
	self.set (&qfields::pos2, E (self->enemy)->origin + glm::vec3 (0.0f, 0.0f, 24.0f));
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, qk::ad_ELEV_DEFAULT, self->origin, self->pos2, self->ad_attack_speed));
	self.set (&qfields::pos1, bi::vectoangles (self->pos2 - self->origin));
	QSETF (self, fld::pos1, 585347, 0.0f - self->ad_attack_elev);
	bi::makevectors (self->pos1);
	self.set (&qfields::velocity, G->v_forward * self->ad_attack_speed);
	// Stop jumping so much
	self.set (&qfields::jump_flag, G->time + qk::ad_MONAI_JUMPSTEELTIME);
	self.set (&qfields::touch, game::Fn (fnum::ad_steelc_JumpTouch));
	self.set (&qfields::flags, self->flags - (float)((int)self->flags & (int)qk::FL_ONGROUND));
	self.set (&qfields::oldorigin, self->origin);
}

// ad/ad_mon_steelclaw.qc:244
static void ad_steelc_leap7_act (Ent self)
{
	QCPP_VM ();
	// void() ad_steelc_leap7 =[ $jump10, ad_steelc_leap8 ] {
	if (qc::ad_CheckZeroVector (self->velocity) || qveq (self->oldorigin, self->origin))
	{
		// random jump angle
		self.set (&qfields::ideal_yaw, qbi::random () * 360.0f);
		self.set (&qfields::think, game::Fn (fnum::ad_steelc_leap3));
	}
	self.set (&qfields::oldorigin, self->origin);
}

// ad/ad_mon_steelclaw.qc:274
void ad_steelc_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_steelc_pain);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	if (self->ad_pain_check > 0.0f)
	{
		if (qbi::random () < 0.5f)
		{
			qc::sound (self, qk::CHAN_VOICE, self->ad_pain_sound, 1.0f, qk::ATTN_NORM);
		}
		else
		{
			qc::sound (self, qk::CHAN_VOICE, self->ad_pain_sound2, 1.0f, qk::ATTN_NORM);
		}
		QSETF (self, fld::ad_pain_finished, 585449, G->time + 1.0f);
		if ((self->ad_pain_check == 1.0f) || (self->ad_pain_check == 2.0f))
		{
			if (self->ad_pain_check == 2.0f)
			{
				QSETF (self, fld::ad_pain_finished, 585462, G->time + 0.400000006f);
				self.set (&qfields::ad_axhitme, 0.0f);
			}
			// if ( self.frame > $atkup8 && self.frame < $atkloop10 ) ad_steelc_painu1();
			if ((self->frame > 65.0f) && (self->frame < 79.0f))
			{
				game::playFrame (game::Fn (fnum::ad_steelc_painu1));
				return;
			}
			game::playFrame (game::Fn (fnum::ad_steelc_paind1));
		}
	}
}

// ad/ad_mon_steelclaw.qc:312
void ad_steelc_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_steelc_die);
	game::self ().set (&qfields::max_health, qk::ad_MON_NOGIBVELOCITY);
	qc::ad_monster_death_precheck ();
	if (!QI (E (G->self)->ad_gibbed))
	{
		qc::sound (G->self, qk::CHAN_VOICE, game::Str (QI (E (G->self)->ad_death_sound.bits ())), 1.0f, qk::ATTN_NORM);
		game::playFrame (game::Fn (fnum::ad_steelc_die1));
	}
}

// ad/ad_mon_steelclaw.qc:328
void ad_monster_steelclaw ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_steelclaw);
	const Ent self = game::self ();
	if (qc::ad_monster_checkspawn (self) == 1.0f)
	{
		return;
	}
	self.set (&qfields::mdl, qstr::progs_mon_steelclaw_mdl);
	// Front Jaws
	self.set (&qfields::ad_headmdl, qstr::progs_h_steelclaw_mdl);
	// Single Leg
	self.set (&qfields::ad_gib1mdl, qstr::progs_gib_steelleg_mdl);
	// Back Body
	self.set (&qfields::ad_gib2mdl, qstr::progs_gib_steelbody_mdl);
	bi::precache_model (self->mdl);
	bi::precache_model (self->ad_headmdl);
	bi::precache_model (self->ad_gib1mdl);
	bi::precache_model (self->ad_gib2mdl);
	self.set (&qfields::ad_gib1frame, 9.0f);
	self.set (&qfields::ad_idle_sound, qstr::steelclaw_idle1_wav);
	self.set (&qfields::ad_idle_sound2, qstr::steelclaw_idle2_wav);
	bi::precache_sound (self->ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound2);
	self.set (&qfields::ad_pain_sound, qstr::steelclaw_pain1_wav);
	self.set (&qfields::ad_pain_sound2, qstr::steelclaw_pain2_wav);
	bi::precache_sound (self->ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound2);
	self.set (&qfields::ad_death_sound, qstr::steelclaw_death1_wav);
	bi::precache_sound (self->ad_death_sound);
	bi::precache_sound (qstr::steelclaw_attackmunch_wav);
	bi::precache_sound (qstr::steelclaw_attacktear_wav);
	bi::precache_sound (qstr::steelclaw_jumpattack1_wav);
	bi::precache_sound (qstr::steelclaw_jumpattack2_wav);
	bi::precache_sound (qstr::steelclaw_jumphit_wav);
	bi::precache_sound (qstr::steelclaw_jumpland_wav);
	self.set (&qfields::ad_sight_sound, qstr::steelclaw_sight1_wav);
	bi::precache_sound (self->ad_sight_sound);
	// No interaction with world
	self.set (&qfields::solid, qk::SOLID_NOT);
	// Static item, no movement
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, qk::ad_BBOX_TINY);
	}
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 75.0f);
	}
	self.set (&qfields::ad_gibhealth, -20.0f);
	self.set (&qfields::ad_gibbed, 0.0f);
	// More creepy idle sounds
	self.set (&qfields::ad_idlemoreoften, 1.0f);
	// Always flinch
	self.set (&qfields::ad_pain_flinch, 10.0f);
	self.set (&qfields::ad_steptype, qk::ad_FS_TYPELIGHT);
	// Never poisonous
	self.set (&qfields::ad_poisonous, 0.0f);
	// can be chopped with shadow axe
	self.set (&qfields::ad_pain_longanim, 1.0f);
	// No humanoid death sound
	self.set (&qfields::ad_blockudeath, 1.0f);
	// Bite attack offset
	self.set (&qfields::ad_meleeoffset, glm::vec3 (24.0f, 0.0f, 20.0f));
	// Can never be a turret
	self.set (&qfields::ad_movespeed, 1.0f);
	self.set (&qfields::ad_deathstring, qstr::was_bled_out_by_a_steelclaw);
	if (qc::ad_CheckZeroVector (self->ad_jumpdist) != 0.0f)
	{
		self.set (&qfields::ad_jumpdist, glm::vec3 (650.0f, 0.0f, 50.0f));
	}
	if (self->ad_jumprange.x <= 0.0f)
	{
		QSETF (G->self, fld::ad_jumprange_x, 585619, qk::ad_MONAI_JUMPSTEELNEAR);
	}
	if (self->ad_jumprange.y <= self->ad_jumprange.x)
	{
		QSETF (G->self, fld::ad_jumprange_y, 585625, qk::ad_MONAI_JUMPSTEELFAR);
	}
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	self.set (&qfields::ad_th_checkattack, game::Fn (fnum::ad_SteelclawCheckAttack));
	self.set (&qfields::ad_th_stand, game::Fn (fnum::ad_steelc_idle1));
	self.set (&qfields::ad_th_walk, game::Fn (fnum::ad_steelc_walk1));
	self.set (&qfields::ad_th_run, game::Fn (fnum::ad_steelc_run1));
	self.set (&qfields::ad_th_melee, game::Fn (fnum::ad_steelc_bite1));
	self.set (&qfields::ad_th_slide, game::Fn (fnum::ad_steelc_slide1));
	self.set (&qfields::ad_th_jump, game::Fn (fnum::ad_steelc_leap1));
	self.set (&qfields::ad_th_jumpexit, game::Fn (fnum::ad_steelc_leap9));
	self.set (&qfields::ad_th_pain, game::Fn (fnum::ad_steelc_pain));
	self.set (&qfields::ad_th_die, game::Fn (fnum::ad_steelc_die));
	self.set (&qfields::ad_classtype, qk::ad_CT_MONSTEELCLAW);
	self.set (&qfields::ad_classgroup, qk::ad_CG_SPIDER);
	self.set (&qfields::ad_classmove, qk::ad_MON_MOVEWALK);
	qc::ad_monster_start ();
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_steelclaw[] = {
	// ad/ad_mon_steelclaw.qc:46
	{fnum::ad_steelc_idle1, 0, fnum::ad_steelc_idle2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_stand (); }}, // $idle1
	{fnum::ad_steelc_idle2, 1, fnum::ad_steelc_idle3, [] (Ent) { qc::ad_ai_stand (); }}, // $idle2
	{fnum::ad_steelc_idle3, 2, fnum::ad_steelc_idle4, [] (Ent) { qc::ad_ai_stand (); }}, // $idle3
	{fnum::ad_steelc_idle4, 3, fnum::ad_steelc_idle5, [] (Ent) { qc::ad_ai_stand (); }}, // $idle4
	{fnum::ad_steelc_idle5, 4, fnum::ad_steelc_idle6, [] (Ent) { qc::ad_ai_stand (); }}, // $idle5
	{fnum::ad_steelc_idle6, 5, fnum::ad_steelc_idle7, [] (Ent) { qc::ad_ai_stand (); }}, // $idle6
	{fnum::ad_steelc_idle7, 6, fnum::ad_steelc_idle8, [] (Ent) { qc::ad_ai_stand (); }}, // $idle7
	{fnum::ad_steelc_idle8, 7, fnum::ad_steelc_idle9, [] (Ent) { qc::ad_ai_stand (); }}, // $idle8
	{fnum::ad_steelc_idle9, 8, fnum::ad_steelc_idle10, [] (Ent) { qc::ad_ai_stand (); }}, // $idle9
	{fnum::ad_steelc_idle10, 9, fnum::ad_steelc_idle11, [] (Ent) { qc::ad_ai_stand (); }}, // $idle10
	{fnum::ad_steelc_idle11, 10, fnum::ad_steelc_idle12, [] (Ent) { qc::ad_ai_stand (); }}, // $idle11
	{fnum::ad_steelc_idle12, 11, fnum::ad_steelc_idle13, [] (Ent) { qc::ad_ai_stand (); }}, // $idle12
	{fnum::ad_steelc_idle13, 12, fnum::ad_steelc_idle1, [] (Ent) { qc::ad_ai_stand (); }}, // $idle13

	// ad/ad_mon_steelclaw.qc:61
	{fnum::ad_steelc_walk1, 42, fnum::ad_steelc_walk2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_walk (4.0f); }}, // $walk1
	{fnum::ad_steelc_walk2, 44, fnum::ad_steelc_walk3, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); qc::ad_ai_walk (3.0f); }}, // $walk3
	{fnum::ad_steelc_walk3, 46, fnum::ad_steelc_walk4, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk5
	{fnum::ad_steelc_walk4, 48, fnum::ad_steelc_walk5, [] (Ent) { qc::ad_ai_walk (5.0f); }}, // $walk7
	{fnum::ad_steelc_walk5, 50, fnum::ad_steelc_walk6, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk9
	{fnum::ad_steelc_walk6, 52, fnum::ad_steelc_walk7, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); qc::ad_ai_walk (3.0f); }}, // $walk11
	{fnum::ad_steelc_walk7, 54, fnum::ad_steelc_walk8, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk13
	{fnum::ad_steelc_walk8, 56, fnum::ad_steelc_walk1, [] (Ent) { qc::ad_ai_walk (5.0f); }}, // $walk15

	// ad/ad_mon_steelclaw.qc:84
	{fnum::ad_steelc_runp1, 0, fnum::ad_steelc_runp2, [] (Ent) { qc::ad_steelc_runpause (); }}, // $idle1
	{fnum::ad_steelc_runp2, 1, fnum::ad_steelc_runp3, [] (Ent) { qc::ad_steelc_runpause (); }}, // $idle2
	{fnum::ad_steelc_runp3, 2, fnum::ad_steelc_runp4, [] (Ent) { qc::ad_steelc_runpause (); }}, // $idle3
	{fnum::ad_steelc_runp4, 3, fnum::ad_steelc_runp5, [] (Ent) { qc::ad_steelc_runpause (); }}, // $idle4
	{fnum::ad_steelc_runp5, 4, fnum::ad_steelc_runp6, [] (Ent) { qc::ad_steelc_runpause (); }}, // $idle5
	{fnum::ad_steelc_runp6, 5, fnum::ad_steelc_runp7, [] (Ent) { qc::ad_steelc_runpause (); }}, // $idle6
	{fnum::ad_steelc_runp7, 6, fnum::ad_steelc_runp8, [] (Ent) { qc::ad_steelc_runpause (); }}, // $idle7
	{fnum::ad_steelc_runp8, 7, fnum::ad_steelc_runp9, [] (Ent) { qc::ad_steelc_runpause (); }}, // $idle8
	{fnum::ad_steelc_runp9, 8, fnum::ad_steelc_runp10, [] (Ent) { qc::ad_steelc_runpause (); }}, // $idle9
	{fnum::ad_steelc_runp10, 9, fnum::ad_steelc_runp11, [] (Ent) { qc::ad_steelc_runpause (); }}, // $idle10
	{fnum::ad_steelc_runp11, 10, fnum::ad_steelc_runp12, [] (Ent) { qc::ad_steelc_runpause (); }}, // $idle11
	{fnum::ad_steelc_runp12, 11, fnum::ad_steelc_runp13, [] (Ent) { qc::ad_steelc_runpause (); }}, // $idle12
	{fnum::ad_steelc_runp13, 12, fnum::ad_steelc_runp1, [] (Ent) { qc::ad_steelc_runpause (); }}, // $idle13

	// ad/ad_mon_steelclaw.qc:120
	{fnum::ad_steelc_run1, 42, fnum::ad_steelc_run2, ad_steelc_run1_act}, // $walk1
	{fnum::ad_steelc_run2, 44, fnum::ad_steelc_run3, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); qc::ad_steelc_checkpause (6.0f); }}, // $walk3
	{fnum::ad_steelc_run3, 46, fnum::ad_steelc_run4, [] (Ent) { qc::ad_steelc_checkpause (8.0f); }}, // $walk5
	{fnum::ad_steelc_run4, 48, fnum::ad_steelc_run5, [] (Ent) { qc::ad_steelc_checkpause (10.0f); }}, // $walk7
	{fnum::ad_steelc_run5, 50, fnum::ad_steelc_run6, [] (Ent) { qc::ad_steelc_checkpause (8.0f); }}, // $walk9
	{fnum::ad_steelc_run6, 52, fnum::ad_steelc_run7, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); qc::ad_steelc_checkpause (6.0f); }}, // $walk11
	{fnum::ad_steelc_run7, 54, fnum::ad_steelc_run8, [] (Ent) { qc::ad_steelc_checkpause (8.0f); }}, // $walk13
	{fnum::ad_steelc_run8, 56, fnum::ad_steelc_run1, [] (Ent) { qc::ad_steelc_checkpause (10.0f); }}, // $walk15

	// ad/ad_mon_steelclaw.qc:130
	{fnum::ad_steelc_slide1, 42, fnum::ad_steelc_slide2, [] (Ent self) { qc::ad_ai_run_slide (self, 6.0f); qc::ad_monster_idle_sound (self); }}, // $walk1
	{fnum::ad_steelc_slide2, 44, fnum::ad_steelc_slide3, [] (Ent self) { qc::ad_ai_run_slide (self, 4.0f); }}, // $walk3
	{fnum::ad_steelc_slide3, 46, fnum::ad_steelc_slide4, [] (Ent self) { qc::ad_ai_run_slide (self, 6.0f); }}, // $walk5
	{fnum::ad_steelc_slide4, 48, fnum::ad_steelc_slide5, [] (Ent self) { qc::ad_ai_run_slide (self, 4.0f); }}, // $walk7
	{fnum::ad_steelc_slide5, 50, fnum::ad_steelc_slide6, [] (Ent self) { qc::ad_ai_run_slide (self, 6.0f); }}, // $walk9
	{fnum::ad_steelc_slide6, 52, fnum::ad_steelc_slide7, [] (Ent self) { qc::ad_ai_run_slide (self, 4.0f); }}, // $walk11
	{fnum::ad_steelc_slide7, 54, fnum::ad_steelc_slide8, [] (Ent self) { qc::ad_ai_run_slide (self, 6.0f); }}, // $walk13
	{fnum::ad_steelc_slide8, 56, fnum::ad_steelc_run1, [] (Ent) { qc::ad_ai_run (4.0f); }}, // $walk15

	// ad/ad_mon_steelclaw.qc:170
	{fnum::ad_steelc_bite1, 58, fnum::ad_steelc_bite2, [] (Ent self) { qc::ad_ai_face (self); }}, // $atkup1
	{fnum::ad_steelc_bite2, 62, fnum::ad_steelc_bite3, [] (Ent self) { qc::ad_ai_face (self); }}, // $atkup5
	{fnum::ad_steelc_bite3, 64, fnum::ad_steelc_bite4, ad_steelc_bite3_act}, // $atkup7
	{fnum::ad_steelc_bite4, 70, fnum::ad_steelc_bite5, [] (Ent self) { qc::ad_ai_face (self); }}, // $atkloop1
	{fnum::ad_steelc_bite5, 72, fnum::ad_steelc_bite6, [] (Ent self) { qc::ad_ai_face (self); }}, // $atkloop3
	{fnum::ad_steelc_bite6, 74, fnum::ad_steelc_bite7, [] (Ent) { qc::ad_steelc_melee (); }}, // $atkloop5
	{fnum::ad_steelc_bite7, 76, fnum::ad_steelc_bite8}, // $atkloop7
	{fnum::ad_steelc_bite8, 64, fnum::ad_steelc_bite9}, // $atkup7
	{fnum::ad_steelc_bite9, 60, fnum::ad_steelc_run1}, // $atkup3

	// ad/ad_mon_steelclaw.qc:215
	{fnum::ad_steelc_leap1, 80, fnum::ad_steelc_leap2, ad_steelc_leap1_act}, // $jump1
	{fnum::ad_steelc_leap2, 82, fnum::ad_steelc_leap3, [] (Ent self) { qc::ad_ai_face (self); }}, // $jump3
	{fnum::ad_steelc_leap3, 84, fnum::ad_steelc_leap4, ad_steelc_leap3_act}, // $jump5
	{fnum::ad_steelc_leap4, 86, fnum::ad_steelc_leap5}, // $jump7
	{fnum::ad_steelc_leap5, 87, fnum::ad_steelc_leap6}, // $jump8
	{fnum::ad_steelc_leap6, 88, fnum::ad_steelc_leap7}, // $jump9
	{fnum::ad_steelc_leap7, 89, fnum::ad_steelc_leap8, ad_steelc_leap7_act}, // $jump10
	{fnum::ad_steelc_leap8, 90, fnum::ad_steelc_leap9, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); }}, // $jump11
	{fnum::ad_steelc_leap9, 92, fnum::ad_steelc_leap10, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); }}, // $jump13
	{fnum::ad_steelc_leap10, 94, fnum::ad_steelc_run1, [] (Ent self) { qc::ad_ai_resetangles (self); }}, // $jump15

	// ad/ad_mon_steelclaw.qc:259
	{fnum::ad_steelc_paind1, 96, fnum::ad_steelc_paind2}, // $paindown1
	{fnum::ad_steelc_paind2, 98, fnum::ad_steelc_paind3}, // $paindown3
	{fnum::ad_steelc_paind3, 100, fnum::ad_steelc_paind4}, // $paindown5
	{fnum::ad_steelc_paind4, 102, fnum::ad_steelc_paind5}, // $paindown7
	{fnum::ad_steelc_paind5, 104, fnum::ad_steelc_run1}, // $paindown9

	// ad/ad_mon_steelclaw.qc:267
	{fnum::ad_steelc_painu1, 106, fnum::ad_steelc_painu2}, // $painup1
	{fnum::ad_steelc_painu2, 108, fnum::ad_steelc_painu3}, // $painup3
	{fnum::ad_steelc_painu3, 110, fnum::ad_steelc_painu4}, // $painup5
	{fnum::ad_steelc_painu4, 111, fnum::ad_steelc_run1}, // $painup6

	// ad/ad_mon_steelclaw.qc:298
	{fnum::ad_steelc_die1, 114, fnum::ad_steelc_die2}, // $death1
	{fnum::ad_steelc_die2, 116, fnum::ad_steelc_die3, [] (Ent) { qc::ad_monster_check_gib (); }}, // $death3
	{fnum::ad_steelc_die3, 118, fnum::ad_steelc_die4, [] (Ent) { qc::ad_monster_check_gib (); game::self ().set (&qfields::solid, 0.0f); }}, // $death5
	{fnum::ad_steelc_die4, 120, fnum::ad_steelc_die5}, // $death7
	{fnum::ad_steelc_die5, 122, fnum::ad_steelc_die6}, // $death9
	{fnum::ad_steelc_die6, 124, fnum::ad_steelc_die7}, // $death11
	{fnum::ad_steelc_die7, 126, fnum::ad_steelc_die8}, // $death13
	{fnum::ad_steelc_die8, 128, fnum::ad_steelc_die9}, // $death15
	{fnum::ad_steelc_die9, 130, fnum::ad_steelc_die10, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $death17
	{fnum::ad_steelc_die10, 132, fnum::ad_steelc_die10, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $death19
};
// clang-format on
extern const game::FrameTable ad_mon_steelclaw_frames {frames_ad_mon_steelclaw, (int)Q_COUNTOF (frames_ad_mon_steelclaw)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
