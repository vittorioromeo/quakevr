// ad_mon_seeker.cpp -- the game code of QuakeC's ad/ad_mon_seeker.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/ad_mon.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_seeker.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace fld
{
constexpr int nextthink = 46;
constexpr int pos1 = 530;
constexpr int frame = 30;
constexpr int ad_attack_speed = 3422;
constexpr int pos1_y = 531;
constexpr int pos1_z = 532;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_seek_sparks_fade1 = 17017;
constexpr int ad_seek_sparks_fade2 = 17018;
constexpr int ad_seek_sparks_fade3 = 17019;
constexpr int ad_seek_sparks_fade4 = 17020;
constexpr int ad_seek_spark = 17021;
constexpr int ad_seek_create_attachment = 17022;
constexpr int ad_seek_finish_attachment = 17023;
constexpr int ad_seek_remove_attachment = 17024;
constexpr int ad_seek_setup_attachment = 17025;
constexpr int ad_seek_update_attachment = 17026;
constexpr int ad_seek_standframe = 17027;
constexpr int ad_seek_stand = 17028;
constexpr int ad_seek_walkframe = 17029;
constexpr int ad_seek_walk = 17030;
constexpr int ad_seek_run = 17031;
constexpr int ad_seek_punch = 17032;
constexpr int ad_seek_melee1 = 17033;
constexpr int ad_seek_melee2 = 17034;
constexpr int ad_seek_melee3 = 17035;
constexpr int ad_seek_melee4 = 17036;
constexpr int ad_seek_melee5 = 17037;
constexpr int ad_seek_melee6 = 17038;
constexpr int ad_seek_melee7 = 17039;
constexpr int ad_seek_melee8 = 17040;
constexpr int ad_seek_melee9 = 17041;
constexpr int ad_seek_melee10 = 17042;
constexpr int ad_seek_attack = 17043;
constexpr int ad_seek_fireframe = 17044;
constexpr int ad_seek_fire = 17045;
constexpr int ad_seek_arm_explode = 17046;
constexpr int ad_seek_pain = 17047;
constexpr int ad_seek_explode = 17048;
constexpr int ad_seek_dieframe = 17049;
constexpr int ad_seek_die = 17050;
constexpr int ad_seek_shield = 17051;
constexpr int ad_seek_wakeup = 17052;
constexpr int ad_monster_seeker = 17053;
constexpr int ad_monster_juggernaut = 17054;
constexpr int ad_SUB_Remove = 9731;
constexpr int ad_SUB_Null = 9730;
constexpr int ad_SeekerCheckAttack = 10267;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm ambience_power_off_wav {68379}; // "ambience/power_off.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm misc_spark_wav {68440}; // "misc/spark.wav"
constexpr game::StrImm progs_gib_metal1_mdl {69037}; // "progs/gib_metal1.mdl"
constexpr game::StrImm progs_gib_metal3_mdl {69038}; // "progs/gib_metal3.mdl"
constexpr game::StrImm progs_gib_seekarm_mdl {69467}; // "progs/gib_seekarm.mdl"
constexpr game::StrImm progs_gib_seekchunk_mdl {69466}; // "progs/gib_seekchunk.mdl"
constexpr game::StrImm progs_h_seeker_mdl {69464}; // "progs/h_seeker.mdl"
constexpr game::StrImm progs_misc_spark_mdl {68439}; // "progs/misc_spark.mdl"
constexpr game::StrImm progs_mon_seeker_glow_mdl {69465}; // "progs/mon_seeker_glow.mdl"
constexpr game::StrImm progs_mon_seeker_mdl {69463}; // "progs/mon_seeker.mdl"
constexpr game::StrImm seeker_death1_wav {69456}; // "seeker/death1.wav"
constexpr game::StrImm seeker_explode_major_wav {69041}; // "seeker/explode_major.wav"
constexpr game::StrImm seeker_explode_minor_wav {69455}; // "seeker/explode_minor.wav"
constexpr game::StrImm seeker_footstep1_wav {69474}; // "seeker/footstep1.wav"
constexpr game::StrImm seeker_footstep2_wav {69475}; // "seeker/footstep2.wav"
constexpr game::StrImm seeker_footstep3_wav {69476}; // "seeker/footstep3.wav"
constexpr game::StrImm seeker_idle1_wav {69468}; // "seeker/idle1.wav"
constexpr game::StrImm seeker_idle2_wav {69469}; // "seeker/idle2.wav"
constexpr game::StrImm seeker_melee1_wav {69426}; // "seeker/melee1.wav"
constexpr game::StrImm seeker_pain1_wav {69470}; // "seeker/pain1.wav"
constexpr game::StrImm seeker_pain2_wav {69471}; // "seeker/pain2.wav"
constexpr game::StrImm seeker_punch1_wav {69425}; // "seeker/punch1.wav"
constexpr game::StrImm seeker_range_laser_wav {69429}; // "seeker/range_laser.wav"
constexpr game::StrImm seeker_range_plasma_wav {69428}; // "seeker/range_plasma.wav"
constexpr game::StrImm seeker_range_rocket_wav {69430}; // "seeker/range_rocket.wav"
constexpr game::StrImm seeker_rocket_fire_wav {69427}; // "seeker/rocket_fire.wav"
constexpr game::StrImm seeker_rocket_hit_wav {67651}; // "seeker/rocket_hit.wav"
constexpr game::StrImm seeker_sight1_wav {69472}; // "seeker/sight1.wav"
constexpr game::StrImm was_destroyed_by_a_seeker_nl {69473}; // " was destroyed by a Seeker\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_seeker.qc:94
static void ad_seek_sparks_fade1_act (Ent self)
{
	QCPP_VM ();
	self.set (&qfields::alpha, 0.800000012f);
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// ad/ad_mon_seeker.qc:95
static void ad_seek_sparks_fade2_act (Ent self)
{
	QCPP_VM ();
	self.set (&qfields::alpha, 0.600000024f);
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// ad/ad_mon_seeker.qc:96
static void ad_seek_sparks_fade3_act (Ent self)
{
	QCPP_VM ();
	self.set (&qfields::alpha, 0.400000006f);
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// ad/ad_mon_seeker.qc:97
static void ad_seek_sparks_fade4_act (Ent self)
{
	QCPP_VM ();
	self.set (&qfields::alpha, 0.200000003f);
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// ad/ad_mon_seeker.qc:100
void ad_seek_spark (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_spark);
	glm::vec3 v0;
	if (self->state == qk::ad_SEEKER_ARMS_BOTH)
	{
		return;
	}
	if ((qbi::random () > 0.100000001f) && QCPP_ENOT (self->enemy))
	{
		return;
	}
	if ((qbi::random () > 0.400000006f) && self->enemy.bits ())
	{
		return;
	}
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	qc::sound (self, qk::CHAN_BODY, self->noise3, 1.0f, qk::ATTN_STATIC);
	bi::makevectors (self->angles);
	if (self->state == qk::ad_SEEKER_ARMS_LEFT)
	{
		v0 = self->origin;
		self.set (&qfields::pos1, v0 + qc::ad_attack_vector (glm::vec3 (-4.0f, -30.0f, 48.0f)));
		self.set (&qfields::pos2, (glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_right) * 25.0f);
	}
	else
	{
		v0 = self->origin;
		self.set (&qfields::pos1, v0 + qc::ad_attack_vector (glm::vec3 (-4.0f, 30.0f, 48.0f)));
		self.set (&qfields::pos2, G->v_right * 25.0f);
	}
	float ad_loopvar = qbi::rint (5.0f + (qbi::random () * 5.0f));
	while (frame.turn () && (ad_loopvar > 0.0f))
	{
		int ad_spark = bi::spawn ().ofs ();
		Ent (ad_spark).set (&qfields::ad_classtype, qk::ad_CT_TEMPSPARK);
		Ent (ad_spark).set (&qfields::ad_classgroup, qk::ad_CG_TEMPENT);
		Ent (ad_spark).set (&qfields::owner, self);
		Ent (ad_spark).set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
		Ent (ad_spark).set (&qfields::solid, qk::SOLID_TRIGGER);
		bi::setmodel (Ent (ad_spark), self->noise2);
		bi::setorigin (Ent (ad_spark), self->pos1);
		bi::setsize (Ent (ad_spark), qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		Ent (ad_spark).set (&qfields::skin, qbi::rint (qbi::random () * 3.0f));
		Ent (ad_spark).set (&qfields::gravity, 0.300000012f);
		Ent (ad_spark).set (&qfields::velocity, qc::ad_vecrand (0.0f, 25.0f, 1.0f));
		Ent (ad_spark).set (&qfields::velocity, E (ad_spark)->velocity + self->pos2);
		Ent (ad_spark).set (&qfields::avelocity, glm::vec3 (300.0f, 300.0f, 300.0f));
		Ent (ad_spark).set (&qfields::nextthink, (G->time + 0.5f) + (1.5f * qbi::random ()));
		Ent (ad_spark).set (&qfields::think, game::Fn (fnum::ad_seek_sparks_fade1));
		if (G->ad_engine == qk::ad_ENG_DPEXT)
		{
			Ent (ad_spark).set (&qfields::effects, E (ad_spark)->effects + qk::ad_EF_NOSHADOW);
		}
		ad_loopvar = ad_loopvar - 1.0f;
	}
}

// ad/ad_mon_seeker.qc:156
void ad_seek_create_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_create_attachment);
	if (!self->ad_attachment)
	{
		self.set (&qfields::ad_attachment, bi::spawn ());
		self->ad_attachment.set (&qfields::owner, self);
		self->ad_attachment.set (&qfields::ad_classtype, qk::ad_CT_ATTACHMENT);
	}
}

// ad/ad_mon_seeker.qc:167
void ad_seek_finish_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_finish_attachment);
	if (self->ad_attachment)
	{
		bi::setmodel (self->ad_attachment, qstr::empty);
		self->ad_attachment.set (&qfields::state, qk::ad_STATE_OFF);
	}
}

// ad/ad_mon_seeker.qc:176
void ad_seek_remove_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_remove_attachment);
	if (self->ad_attachment)
	{
		self->ad_attachment.set (&qfields::think, game::Fn (fnum::ad_SUB_Remove));
		self->ad_attachment.set (&qfields::nextthink, G->time + 0.100000001f);
	}
}

// ad/ad_mon_seeker.qc:185
void ad_seek_setup_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_setup_attachment);
	if (!self->ad_attachment)
	{
		qc::ad_seek_create_attachment (self);
	}
	self->ad_attachment.set (&qfields::state, qk::ad_STATE_ON);
	bi::setmodel (self->ad_attachment, self->ad_weaponglow);
	self->ad_attachment.set (&qfields::skin, 0.0f);
}

// ad/ad_mon_seeker.qc:195
void ad_seek_update_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_update_attachment);
	bi::setorigin (self->ad_attachment, self->origin);
	self->ad_attachment.set (&qfields::angles, self->angles);
	self->ad_attachment.set (&qfields::frame, self->frame);
	int t0 = self->ad_attachment.ofs ();
	Ent (t0).set (&qfields::alpha, 0.300000012f + (qbi::random () * 0.699999988f));
}

// ad/ad_mon_seeker.qc:204
void ad_seek_standframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_standframe);
	// self.ad_attack_timer = ad_SEEKER_IDLE;
	game::self ().set (&qfields::ad_attack_timer, 0.0f);
	// if (self.state == ad_SEEKER_ARMS_LEFT) self.frame = $standL1 + self.ad_walkframe;
	if (E (G->self)->state == qk::ad_SEEKER_ARMS_LEFT)
	{
		game::self ().set (&qfields::frame, 209.0f + E (G->self)->ad_walkframe);
		// else if (self.state == ad_SEEKER_ARMS_RIGHT) self.frame = $standR1 + self.ad_walkframe;
	}
	else if (E (G->self)->state == qk::ad_SEEKER_ARMS_RIGHT)
	{
		game::self ().set (&qfields::frame, 228.0f + E (G->self)->ad_walkframe);
		// else self.frame = $stand1 + self.ad_walkframe;
	}
	else
	{
		game::self ().set (&qfields::frame, 71.0f + E (G->self)->ad_walkframe);
	}
	if (E (G->self)->ad_walkframe == 0.0f)
	{
		qc::ad_monster_idle_sound (game::self ());
	}
	else if (E (G->self)->ad_walkframe == 4.0f)
	{
		qc::ad_seek_spark (game::self ());
	}
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	if (E (G->self)->ad_walkframe > 18.0f)
	{
		game::self ().set (&qfields::ad_walkframe, 0.0f);
	}
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	game::self ().set (&qfields::think, game::Fn (fnum::ad_seek_standframe));
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_SEEK_SHIELD) != 0.0f)
	{
		qc::ad_seek_update_attachment (game::self ());
		return;
	}
	qc::ad_ai_stand ();
}

// ad/ad_mon_seeker.qc:228
void ad_seek_stand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_stand);
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_SEEK_SHIELD) != 0.0f)
	{
		qc::ad_seek_setup_attachment (game::self ());
	}
	qc::ad_seek_standframe ();
}

// ad/ad_mon_seeker.qc:236
void ad_seek_walkframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_walkframe);
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	game::self ().set (&qfields::ad_attack_timer, qk::ad_SEEKER_WALK);
	// if (self.state == ad_SEEKER_ARMS_LEFT) self.frame = $runL1 + self.ad_walkframe;
	if (E (G->self)->state == qk::ad_SEEKER_ARMS_LEFT)
	{
		QSETF (G->self, fld::frame, 580295, 90.0f + E (G->self)->ad_walkframe);
		// else if (self.state == ad_SEEKER_ARMS_RIGHT) self.frame = $runR1 + self.ad_walkframe;
	}
	else if (E (G->self)->state == qk::ad_SEEKER_ARMS_RIGHT)
	{
		QSETF (G->self, fld::frame, 580303, 109.0f + E (G->self)->ad_walkframe);
		// else self.frame = $run1 + self.ad_walkframe;
	}
	else
	{
		QSETF (G->self, fld::frame, 580307, E (G->self)->ad_walkframe);
	}
	if (E (G->self)->ad_walkframe == 0.0f)
	{
		qc::ad_monster_idle_sound (game::self ());
	}
	if ((E (G->self)->ad_walkframe == 2.0f) || (E (G->self)->ad_walkframe == 12.0f))
	{
		qc::ad_monster_footstep (game::self (), 0.0f);
	}
	if (E (G->self)->ad_walkframe == 4.0f)
	{
		qc::ad_seek_spark (game::self ());
	}
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	if (E (G->self)->ad_walkframe > 18.0f)
	{
		game::self ().set (&qfields::ad_walkframe, 0.0f);
	}
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	game::self ().set (&qfields::think, game::Fn (fnum::ad_seek_walkframe));
	switch (qcpp_case (E (G->self)->ad_walkframe))
	{
		case 1:
			game::self ().set (&qfields::distance, 0.0f);
			break;
		case 2:
			game::self ().set (&qfields::distance, 5.0f);
			break;
		case 3:
			game::self ().set (&qfields::distance, 5.0f);
			break;
		case 4:
			game::self ().set (&qfields::distance, 15.0f);
			break;
		case 5:
			game::self ().set (&qfields::distance, 5.0f);
			break;
		case 6:
			game::self ().set (&qfields::distance, 7.0f);
			break;
		case 7:
			game::self ().set (&qfields::distance, 12.0f);
			break;
		case 8:
			game::self ().set (&qfields::distance, 7.0f);
			break;
		case 9:
			game::self ().set (&qfields::distance, 5.0f);
			break;
		case 10:
			game::self ().set (&qfields::distance, 3.0f);
			break;
		case 11:
			game::self ().set (&qfields::distance, 0.0f);
			break;
		case 12:
			game::self ().set (&qfields::distance, 5.0f);
			break;
		case 13:
			game::self ().set (&qfields::distance, 5.0f);
			break;
		case 14:
			game::self ().set (&qfields::distance, 15.0f);
			break;
		case 15:
			game::self ().set (&qfields::distance, 3.0f);
			break;
		case 16:
			game::self ().set (&qfields::distance, 7.0f);
			break;
		case 17:
			game::self ().set (&qfields::distance, 12.0f);
			break;
		case 18:
			game::self ().set (&qfields::distance, 7.0f);
			break;
		case 0:
			game::self ().set (&qfields::distance, 8.0f);
			break;
	}
	if (E (G->self)->lefty == 0.0f)
	{
		qc::ad_ai_walk (E (G->self)->distance);
		return;
	}
	qc::ad_ai_run (E (G->self)->distance * 2.0f);
}

// ad/ad_mon_seeker.qc:287
void ad_seek_walk ()
{
	const FnFrame frame (fnum::ad_seek_walk);
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	game::self ().set (&qfields::lefty, 0.0f);
	qc::ad_seek_walkframe ();
}

// ad/ad_mon_seeker.qc:288
void ad_seek_run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_run);
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	game::self ().set (&qfields::lefty, 1.0f);
	qc::ad_seek_walkframe ();
}

// ad/ad_mon_seeker.qc:294
void ad_seek_punch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_punch);
	if (!E (G->self)->enemy)
	{
		return;
	}
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// AD support: melee arc: the swing's turn held (fight.qc)      // Turn towards enemy target
	qc::VR_MeleeArc_TurnBegin (game::self ());
	qc::ad_ai_face (game::self ());
	qc::VR_MeleeArc_TurnEnd (game::self ());
	// Damage any breakables
	qc::ad_ai_damagebreakable (50.0f);
	// Too far away // AD support: reach and melee arc (f
	F (OFS_PARM0) = qc::ad_ai_checkmelee (game::self (), qk::ad_MONAI_MELEESEEKER, qk::ad_MONAI_MELEEZTALL);
	F (OFS_PARM1) = 0.0f;
	F (OFS_PARM2) = 0.0f;
	QCPP_CALL (580493, 3, game::entrySelf<qc::VR_MeleeBlow>);
	if (!QI (F (OFS_RETURN)))
	{
		return;
	}
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::seeker_punch1_wav, 1.0f, qk::ATTN_NORM);
	int t0 = QI (qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	float ad_ldmg = (QF (t0) + qbi::random ()) * 20.0f;
	if (ad_ldmg < 1.0f)
	{
		ad_ldmg = 1.0f;
	}
	qc::ad_T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ad_ldmg, qk::ad_DAMARMOR);
	qc::ad_SpawnMeatSpray (G->self, Ent (QI (E (G->self)->enemy.bits ())), -150.0f);
	qc::ad_SpawnMeatSpray (G->self, Ent (QI (E (G->self)->enemy.bits ())), -150.0f);
}

// ad/ad_mon_seeker.qc:314
static void ad_seek_melee1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_seek_melee1 = [ $punch1, ad_seek_melee2 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// Block pain animation
	self.set (&qfields::ad_pain_finished, G->time + 1.0f);
	qc::sound (self, qk::CHAN_VOICE, qstr::seeker_melee1_wav, 1.0f, qk::ATTN_NORM);
}

// ad/ad_mon_seeker.qc:331
void ad_seek_attack (Ent self, glm::vec3 ad_leftofs, glm::vec3 ad_rightofs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_attack);
	glm::vec3 ad_org, ad_dir, ad_vec, v0;
	if (!self->enemy)
	{
		return;
	}
	if (self->health < 1.0f)
	{
		return;
	}
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	if (self->ad_weaponstate == 1.0f)
	{
		QSETF (self, fld::ad_attack_speed, 580587, qk::ad_SPEED_SEEKLAZ + (G->ad_skill * qk::ad_SPEED_SEEKLAZSKILL));
	}
	else
	{
		QSETF (self, fld::ad_attack_speed, 580592, qk::ad_SPEED_SEEKROCK + (G->ad_skill * qk::ad_SPEED_SEEKROCKSKILL));
	}
	qc::ad_ai_face (self);
	bi::makevectors (self->angles);
	if ((self->state == qk::ad_SEEKER_ARMS_BOTH) || (self->state == qk::ad_SEEKER_ARMS_LEFT))
	{
		v0 = self->origin;
		ad_org = v0 + qc::ad_attack_vector (ad_leftofs);
		ad_vec = G->v_right * (10.0f + (qbi::random () * 10.0f));
		ad_dir = qbi::normalize ((E (self->enemy)->origin + ad_vec) - ad_org);
		if (qc::ad_visxray (self, self->enemy, ad_leftofs, glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f) != 0.0f)
		{
			if (self->ad_weaponstate == 1.0f)
			{
				if (G->ad_skill > qk::ad_SKILL_NORMAL)
				{
					qc::sound (self, qk::CHAN_WEAPON, Str (G->ad_SOUND_PLASMA_FIRE), 1.0f, qk::ATTN_NORM);
					qc::ad_launch_plasma (self, ad_org, ad_dir, qk::ad_CT_MONSEEKER, self->ad_attack_speed);
				}
				else
				{
					qc::sound (self, qk::CHAN_WEAPON, Str (G->ad_SOUND_LASER_FIRE), 1.0f, qk::ATTN_NORM);
					qc::ad_launch_projectile (self, ad_org, ad_dir, qk::ad_CT_PROJ_LASER, self->ad_attack_speed);
				}
			}
			else
			{
				qc::sound (self, qk::CHAN_WEAPON, qstr::seeker_rocket_fire_wav, 1.0f, qk::ATTN_NORM);
				qc::ad_Launch_Missile (self, ad_org, ad_dir, glm::vec3 (0.0f, 0.0f, 0.0f), qk::ad_CT_PROJ_SEEKER, self->ad_attack_speed);
			}
		}
	}
	if ((self->state == qk::ad_SEEKER_ARMS_BOTH) || (self->state == qk::ad_SEEKER_ARMS_RIGHT))
	{
		v0 = self->origin;
		ad_org = v0 + qc::ad_attack_vector (ad_rightofs);
		ad_vec = G->v_right * (10.0f + (qbi::random () * 10.0f));
		ad_dir = qbi::normalize ((E (self->enemy)->origin - ad_vec) - ad_org);
		if (qc::ad_visxray (self, self->enemy, ad_rightofs, glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f) != 0.0f)
		{
			if (self->ad_weaponstate == 1.0f)
			{
				if (G->ad_skill > qk::ad_SKILL_NORMAL)
				{
					qc::sound (self, qk::CHAN_WEAPON, Str (G->ad_SOUND_PLASMA_FIRE), 1.0f, qk::ATTN_NORM);
					qc::ad_launch_plasma (self, ad_org, ad_dir, qk::ad_CT_PROJ_PLASMA, self->ad_attack_speed);
					return;
				}
				qc::sound (self, qk::CHAN_WEAPON, Str (G->ad_SOUND_LASER_FIRE), 1.0f, qk::ATTN_NORM);
				qc::ad_launch_projectile (self, ad_org, ad_dir, qk::ad_CT_PROJ_LASER, self->ad_attack_speed);
				return;
			}
			qc::sound (self, qk::CHAN_WEAPON, qstr::seeker_rocket_fire_wav, 1.0f, qk::ATTN_NORM);
			qc::ad_Launch_Missile (self, ad_org, ad_dir, glm::vec3 (0.0f, 0.0f, 0.0f), qk::ad_CT_PROJ_SEEKER, self->ad_attack_speed);
		}
	}
}

// ad/ad_mon_seeker.qc:402
void ad_seek_fireframe (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_fireframe);
	if (self->health < 1.0f)
	{
		return;
	}
	self.set (&qfields::ad_attack_timer, qk::ad_SEEKER_FIRE);
	// if (self.state == ad_SEEKER_ARMS_LEFT) self.frame = $fireL1 + self.ad_walkframe;
	if (self->state == qk::ad_SEEKER_ARMS_LEFT)
	{
		self.set (&qfields::frame, 128.0f + self->ad_walkframe);
		// else if (self.state == ad_SEEKER_ARMS_RIGHT) self.frame = $fireR1 + self.ad_walkframe;
	}
	else if (self->state == qk::ad_SEEKER_ARMS_RIGHT)
	{
		self.set (&qfields::frame, 139.0f + self->ad_walkframe);
		// else self.frame = $fireB1 + self.ad_walkframe;
	}
	else
	{
		self.set (&qfields::frame, 150.0f + self->ad_walkframe);
	}
	switch (qcpp_case (self->ad_walkframe))
	{
		case 0:
			self.set (&qfields::ad_enemydist, qc::ad_range_distance (self, self->enemy, 1.0f));
			if (self->ad_enemydist < qk::ad_MONAI_RANGESWSEEKER)
			{
				if (G->ad_skill > qk::ad_SKILL_NORMAL)
				{
					qc::sound (self, qk::CHAN_VOICE, qstr::seeker_range_plasma_wav, 1.0f, qk::ATTN_NORM);
				}
				else
				{
					qc::sound (self, qk::CHAN_VOICE, qstr::seeker_range_laser_wav, 1.0f, qk::ATTN_NORM);
				}
				self.set (&qfields::ad_weaponstate, 1.0f);
			}
			else
			{
				qc::sound (self, qk::CHAN_VOICE, qstr::seeker_range_rocket_wav, 1.0f, qk::ATTN_NORM);
				self.set (&qfields::ad_weaponstate, 0.0f);
			}
			break;
		case 5:
			qc::ad_seek_attack (self, glm::vec3 (40.0f, 33.0f, 30.0f), glm::vec3 (25.0f, -23.0f, 25.0f));
			break;
		case 7:
			qc::ad_seek_attack (self, glm::vec3 (33.0f, 30.0f, 28.0f), glm::vec3 (23.0f, -30.0f, 25.0f));
			break;
		case 9:
			qc::ad_seek_attack (self, glm::vec3 (33.0f, 36.0f, 27.0f), glm::vec3 (35.0f, -26.0f, 26.0f));
			break;
		default:
			qc::ad_ai_face (self);
			break;
	}
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	if (self->ad_walkframe > 10.0f)
	{
		self.set (&qfields::think, game::Fn (fnum::ad_seek_run));
		return;
	}
	self.set (&qfields::think, game::Fn (fnum::ad_seek_fireframe));
}

// ad/ad_mon_seeker.qc:444
void ad_seek_fire (Ent self)
{
	const FnFrame frame (fnum::ad_seek_fire);
	self.set (&qfields::ad_walkframe, 0.0f);
	qc::ad_seek_fireframe (self);
}

// ad/ad_mon_seeker.qc:450
void ad_seek_arm_explode (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_arm_explode);
	qc::ad_particle_dust (self, self->pos2, 10.0f + (qbi::random () * 10.0f), 16.0f, qk::ad_PARTICLE_BURST_YELLOW);
	qc::ad_SpawnExplosion (qk::ad_EXPLODE_BIG, self->pos2, qstr::seeker_explode_major_wav);
	qc::ad_SpawnProjectileSmoke (self->pos2, 150.0f, 50.0f, 150.0f);
	qc::ad_SpawnProjectileSmoke (self->pos2, 150.0f, 50.0f, 150.0f);
	qc::ad_SpawnProjectileSmoke (self->pos2, 150.0f, 50.0f, 150.0f);
	glm::vec3 v0 = self->pos2;
	self.set (&qfields::ad_gib2origin, v0);
	self.set (&qfields::ad_gib1origin, v0);
	qc::ad_ThrowGib (self, 11.0f, 2.0f);
	qc::ad_ThrowGib (self, 12.0f, 1.0f);
	if (self->ad_attack_timer == qk::ad_SEEKER_WALK)
	{
		self.set (&qfields::think, game::Fn (fnum::ad_seek_walkframe));
	}
	else if (self->ad_attack_timer == qk::ad_SEEKER_FIRE)
	{
		self.set (&qfields::think, game::Fn (fnum::ad_seek_fireframe));
	}
	else
	{
		self.set (&qfields::think, self->ad_th_run);
	}
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// ad/ad_mon_seeker.qc:471
void ad_seek_pain (Ent self, Ent ad_inflictor, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_pain);
	glm::vec3 v0;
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
		if (self->state == qk::ad_SEEKER_ARMS_BOTH)
		{
			QSETF (self, fld::pos1, 580927, self->health / self->max_health);
			QSETF (self, fld::pos1_y, 580930, G->ad_skill / 10.0f);
			QSETF (self, fld::pos1_z, 580935, self->pos1.x + self->pos1.y);
			if ((ad_damage > 25.0f) && (qbi::random () > self->pos1.z))
			{
				if (qbi::random () > 0.5f)
				{
					self.set (&qfields::state, qk::ad_SEEKER_ARMS_LEFT);
					bi::makevectors (self->angles);
					v0 = self->origin;
					self.set (&qfields::pos2, v0 + qc::ad_attack_vector (glm::vec3 (0.0f, -35.0f, 44.0f)));
					qc::ad_seek_arm_explode (self);
					return;
				}
				self.set (&qfields::state, qk::ad_SEEKER_ARMS_RIGHT);
				bi::makevectors (self->angles);
				v0 = self->origin;
				self.set (&qfields::pos2, v0 + qc::ad_attack_vector (glm::vec3 (0.0f, 35.0f, 44.0f)));
				qc::ad_seek_arm_explode (self);
				return;
			}
			qc::ad_particle_dust (self, E (ad_inflictor)->origin, 10.0f + (qbi::random () * 10.0f), 16.0f, qk::ad_PARTICLE_BURST_YELLOW);
			qc::ad_SpawnProjectileSmoke (E (ad_inflictor)->origin, 150.0f, 50.0f, 150.0f);
			qc::ad_SpawnProjectileSmoke (E (ad_inflictor)->origin, 150.0f, 50.0f, 150.0f);
			qc::ad_SpawnProjectileSmoke (E (ad_inflictor)->origin, 150.0f, 50.0f, 150.0f);
			return;
		}
		qc::ad_particle_dust (self, E (ad_inflictor)->origin, 10.0f + (qbi::random () * 10.0f), 16.0f, qk::ad_PARTICLE_BURST_YELLOW);
		qc::ad_SpawnProjectileSmoke (E (ad_inflictor)->origin, 150.0f, 50.0f, 150.0f);
		qc::ad_SpawnProjectileSmoke (E (ad_inflictor)->origin, 150.0f, 50.0f, 150.0f);
		qc::ad_SpawnProjectileSmoke (E (ad_inflictor)->origin, 150.0f, 50.0f, 150.0f);
	}
}

// ad/ad_mon_seeker.qc:526
void ad_seek_explode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_explode);
	qc::ad_entity_hide (G->self);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
	qc::ad_T_RadiusDamage (G->self, G->self, E (G->self)->ad_death_dmg, G->world, qk::ad_DAMAGEALL);
	qc::ad_SpawnExplosion (qk::ad_EXPLODE_BIG, E (G->self)->origin, qstr::seeker_explode_major_wav);
	qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 150.0f, 150.0f, 150.0f);
	qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 150.0f, 150.0f, 150.0f);
	qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 150.0f, 150.0f, 150.0f);
	if (qbi::random () < 0.5f)
	{
		qc::ad_ThrowGib (game::self (), 11.0f, 1.0f);
	}
	else
	{
		qc::ad_ThrowGib (game::self (), 11.0f, 2.0f);
	}
	if (E (G->self)->state != qk::ad_SEEKER_ARMSLESS)
	{
		qc::ad_ThrowGib (game::self (), 12.0f, 1.0f);
	}
	qc::ad_ThrowGib (game::self (), 13.0f, 5.0f + qbi::rint (qbi::random () * 5.0f));
	qc::ad_ThrowGib (game::self (), 14.0f, 5.0f + qbi::rint (qbi::random () * 5.0f));
	if (E (G->self)->state != qk::ad_SEEKER_HEADLESS)
	{
		qc::ad_ThrowGib (game::self (), 25.0f, 1.0f);
	}
}

// ad/ad_mon_seeker.qc:558
void ad_seek_dieframe (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_dieframe);
	self.set (&qfields::ad_attack_timer, qk::ad_SEEKER_DIE);
	if (self->ad_walkframe == 2.0f)
	{
		self.set (&qfields::solid, qk::SOLID_NOT);
	}
	// if (self.state == ad_SEEKER_ARMS_LEFT) self.frame = $deathL1 + self.ad_walkframe;
	if (self->state == qk::ad_SEEKER_ARMS_LEFT)
	{
		self.set (&qfields::frame, 161.0f + self->ad_walkframe);
		// else if (self.state == ad_SEEKER_ARMS_RIGHT) self.frame = $deathR1 + self.ad_walkframe;
	}
	else if (self->state == qk::ad_SEEKER_ARMS_RIGHT)
	{
		self.set (&qfields::frame, 173.0f + self->ad_walkframe);
		// else if (self.state == ad_SEEKER_ARMSLESS) self.frame = $deathB1 + self.ad_walkframe;
	}
	else if (self->state == qk::ad_SEEKER_ARMSLESS)
	{
		self.set (&qfields::frame, 185.0f + self->ad_walkframe);
		// else if (self.state == ad_SEEKER_HEADLESS) self.frame = $deathH1 + self.ad_walkframe;
	}
	else if (self->state == qk::ad_SEEKER_HEADLESS)
	{
		self.set (&qfields::frame, 197.0f + self->ad_walkframe);
		// else self.frame = $death1 + self.ad_walkframe;
	}
	else
	{
		self.set (&qfields::frame, 59.0f + self->ad_walkframe);
	}
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	if (self->ad_walkframe < 12.0f)
	{
		QSETF (self, fld::nextthink, 581149, G->time + 0.100000001f);
		self.set (&qfields::think, game::Fn (fnum::ad_seek_dieframe));
	}
	else
	{
		QSETI (self, fld::nextthink, 581158, QI ((G->time + 3.0f) + (qbi::random () * 2.0f)));
		self.set (&qfields::think, game::Fn (fnum::ad_seek_explode));
	}
	if ((self->ad_walkframe > 1.0f) && (qbi::random () < 0.5f))
	{
		glm::vec3 v0 = self->origin;
		v0 = v0 + (qc::ad_crandom () * glm::vec3 (16.0f, 16.0f, 0.0f));
		self.set (&qfields::pos1, v0 + (qbi::random () * glm::vec3 (0.0f, 0.0f, 24.0f)));
		qc::ad_SpawnProjectileSmoke (self->pos1, 200.0f, 250.0f, 100.0f);
		qc::ad_SpawnProjectileSmoke (self->pos1, 200.0f, 250.0f, 100.0f);
		if (qbi::random () < 0.5f)
		{
			qc::ad_SpawnExplosion (qk::ad_EXPLODE_MED, self->pos1, qstr::seeker_explode_minor_wav);
		}
	}
}

// ad/ad_mon_seeker.qc:596
void ad_seek_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_die);
	qc::ad_monster_death_precheck ();
	qc::sound (G->self, qk::CHAN_VOICE, qstr::seeker_death1_wav, 1.0f, qk::ATTN_NORM);
	game::self ().set (&qfields::ad_gib2origin, glm::vec3 (0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::ad_gib1origin, glm::vec3 (0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::max_health, qk::ad_MON_GIBFOUNTAIN);
	game::self ().set (&qfields::health, -100.0f);
	bi::makevectors (E (G->self)->angles);
	glm::vec3 v0 = E (G->self)->origin;
	v0 = v0 + qc::ad_attack_vector (glm::vec3 (8.0f, 0.0f, 24.0f));
	game::self ().set (&qfields::pos1, v0);
	qc::ad_particle_dust (game::self (), E (G->self)->pos1, 10.0f + (qbi::random () * 10.0f), 16.0f, qk::ad_PARTICLE_BURST_YELLOW);
	qc::ad_SpawnExplosion (qk::ad_EXPLODE_BIG, E (G->self)->pos1, qstr::seeker_explode_major_wav);
	qc::ad_SpawnProjectileSmoke (E (G->self)->pos1, 200.0f, 250.0f, 100.0f);
	if ((E (G->self)->state == qk::ad_SEEKER_ARMS_BOTH) && (qbi::random () > 0.600000024f))
	{
		game::self ().set (&qfields::state, qk::ad_SEEKER_HEADLESS);
		qc::ad_ThrowGib (game::self (), 25.0f, 1.0f);
	}
	else
	{
		if ((E (G->self)->state < qk::ad_SEEKER_ARMSLESS) && (qbi::random () > 0.899999976f))
		{
			game::self ().set (&qfields::state, qk::ad_SEEKER_ARMSLESS);
			qc::ad_ThrowGib (game::self (), 12.0f, 1.0f);
		}
	}
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	qc::ad_seek_dieframe (game::self ());
}

// ad/ad_mon_seeker.qc:632
void ad_seek_shield ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_shield);
	game::self ().set (&qfields::ad_part_active, qk::ad_PARTICLE_STYLE_FFIELD);
	game::self ().set (&qfields::ad_spr_frame, qk::ad_PARTICLE_BURST_BLUE);
	// Bounding box volume
	game::self ().set (&qfields::ad_part_vol, glm::vec3 (24.0f, 24.0f, 32.0f));
	// Large amount of particles
	game::self ().set (&qfields::ad_part_limit, 100.0f);
	// Longer lifetime
	game::self ().set (&qfields::ad_part_life, 4.0f);
	// Move up from monster origin
	game::self ().set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 32.0f));
	// Move up from monster origin
	game::self ().set (&qfields::ad_part_vel, glm::vec3 (0.0f, 0.0f, 4.0f));
	int t90 = qc::ad_spawn_pemitter (G->self, G->self, E (G->self)->ad_part_active, qk::ad_PARTICLE_START_ON).ofs ();
	game::self ().set (&qfields::ad_part_emitter, Ent (t90));
	qc::ad_seek_stand ();
}

// ad/ad_mon_seeker.qc:647
void ad_seek_wakeup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_wakeup);
	const Ent self = game::self ();
	if (self->health < 0.0f)
	{
		return;
	}
	// no re-trigger
	self.set (&qfields::use, game::Fn (fnum::ad_SUB_Null));
	// Remove shield + spawnflag
	qc::ad_seek_finish_attachment (self);
	self.set (&qfields::spawnflags, self->spawnflags - (float)((int)self->spawnflags & (int)qk::ad_MON_SEEK_SHIELD));
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::ambience_power_off_wav, 1.0f, qk::ATTN_NORM);
	if (self->ad_part_emitter)
	{
		qc::ad_misc_particle_off (self, self->ad_part_emitter);
	}
	if (QI (QCPP_SNE (self->ad_target2, qstr::empty)))
	{
		qc::ad_trigger_strs (self->ad_target2, G->self);
	}
	self.set (&qfields::ad_target2, qstr::empty);
	self.set (&qfields::ad_th_stand, game::Fn (fnum::ad_seek_stand));
	self.set (&qfields::ad_th_walk, game::Fn (fnum::ad_seek_walk));
	self.set (&qfields::ad_th_run, game::Fn (fnum::ad_seek_run));
	// Punch attack
	self.set (&qfields::ad_th_melee, game::Fn (fnum::ad_seek_melee1));
	// Rockets incoming!
	self.set (&qfields::ad_th_missile, game::Fn (fnum::ad_seek_fire));
	self.set (&qfields::ad_th_pain, game::Fn (fnum::ad_seek_pain));
	self.set (&qfields::ad_th_die, game::Fn (fnum::ad_seek_die));
	// Can receive damage
	self.set (&qfields::takedamage, qk::DAMAGE_AIM);
	// Allow axe damage
	self.set (&qfields::ad_reflectaxe, 0.0f);
	// Check for targets
	qc::ad_monster_targets (self);
}

// ad/ad_mon_seeker.qc:681
void ad_monster_seeker ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_seeker);
	const Ent self = game::self ();
	if (qc::ad_monster_checkspawn (self) == 1.0f)
	{
		return;
	}
	self.set (&qfields::mdl, qstr::progs_mon_seeker_mdl);
	self.set (&qfields::ad_headmdl, qstr::progs_h_seeker_mdl);
	self.set (&qfields::ad_weaponglow, qstr::progs_mon_seeker_glow_mdl);
	// types 0-2
	self.set (&qfields::ad_gib1mdl, qstr::progs_gib_seekchunk_mdl);
	// arm only
	self.set (&qfields::ad_gib2mdl, qstr::progs_gib_seekarm_mdl);
	// Breakable metal
	self.set (&qfields::ad_gib3mdl, qstr::progs_gib_metal1_mdl);
	// Breakable metal
	self.set (&qfields::ad_gib4mdl, qstr::progs_gib_metal3_mdl);
	bi::precache_model (self->mdl);
	bi::precache_model (self->ad_headmdl);
	// Glowing blue shield
	bi::precache_model (self->ad_weaponglow);
	// gib chunks
	bi::precache_model (self->ad_gib1mdl);
	// Arms
	bi::precache_model (self->ad_gib2mdl);
	// Generic metal1_2
	bi::precache_model (self->ad_gib3mdl);
	// Generic metal1_2
	bi::precache_model (self->ad_gib4mdl);
	// 3 frames choose from
	self.set (&qfields::ad_gib1frame, 2.0f);
	// Metal impact sounds
	self.set (&qfields::ad_gibtype, qk::ad_GIBTYPE_METAL);
	self.set (&qfields::ad_idle_sound, qstr::seeker_idle1_wav);
	self.set (&qfields::ad_idle_sound2, qstr::seeker_idle2_wav);
	bi::precache_sound (self->ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound2);
	self.set (&qfields::ad_pain_sound, qstr::seeker_pain1_wav);
	self.set (&qfields::ad_pain_sound2, qstr::seeker_pain2_wav);
	bi::precache_sound (self->ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound2);
	bi::precache_sound (qstr::seeker_death1_wav);
	bi::precache_sound (qstr::seeker_explode_minor_wav);
	bi::precache_sound (qstr::seeker_explode_major_wav);
	bi::precache_sound (qstr::ambience_power_off_wav);
	bi::precache_sound (qstr::seeker_range_rocket_wav);
	bi::precache_sound (qstr::seeker_rocket_fire_wav);
	bi::precache_sound (qstr::seeker_rocket_hit_wav);
	bi::precache_model (Str (G->ad_MODEL_PROJ_LASER));
	bi::precache_sound (qstr::seeker_range_laser_wav);
	bi::precache_sound (Str (G->ad_SOUND_LASER_FIRE));
	bi::precache_sound (Str (G->ad_SOUND_LASER_HIT));
	bi::precache_model (Str (G->ad_MODEL_PROJ_PLASMA));
	bi::precache_sound (qstr::seeker_range_plasma_wav);
	bi::precache_sound (Str (G->ad_SOUND_PLASMA_FIRE));
	bi::precache_sound (Str (G->ad_SOUND_PLASMA_HIT));
	bi::precache_sound (qstr::seeker_melee1_wav);
	bi::precache_sound (qstr::seeker_punch1_wav);
	self.set (&qfields::noise2, qstr::progs_misc_spark_mdl);
	self.set (&qfields::noise3, qstr::misc_spark_wav);
	bi::precache_model (self->noise2);
	bi::precache_sound (self->noise3);
	self.set (&qfields::ad_sight_sound, qstr::seeker_sight1_wav);
	bi::precache_sound (self->ad_sight_sound);
	if (self->state < qk::ad_SEEKER_ARMS_LEFT || self->state > qk::ad_SEEKER_ARMS_RIGHT)
	{
		// Both arms are active
		self.set (&qfields::state, qk::ad_SEEKER_ARMS_BOTH);
	}
	// No interaction with world
	self.set (&qfields::solid, qk::SOLID_NOT);
	// Static item, no movement
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, qk::ad_BBOX_GIANT);
	}
	if (self->health < 1.0f)
	{
		if (self->state == qk::ad_SEEKER_ARMS_BOTH)
		{
			self.set (&qfields::health, 500.0f);
		}
		else
		{
			self.set (&qfields::health, 400.0f);
			// Cannot be gibbed by weapons
		}
	}
	self.set (&qfields::ad_gibhealth, qk::ad_MON_NEVERGIB);
	// Starts in one piece
	self.set (&qfields::ad_gibbed, 0.0f);
	// takes alot to pain
	self.set (&qfields::ad_pain_flinch, 400.0f);
	// High pain threshold
	self.set (&qfields::ad_pain_timeout, 2.0f);
	// no humanoid death sound
	self.set (&qfields::ad_blockudeath, 1.0f);
	// cannot be chopped with shadow axe
	self.set (&qfields::ad_pain_longanim, 0.0f);
	if (self->ad_death_dmg < 1.0f)
	{
		self.set (&qfields::ad_death_dmg, qk::ad_DAMAGE_SEEKER);
	}
	// Grenades bounce
	self.set (&qfields::ad_bouncegrenade, 1.0f);
	// Grey dust
	self.set (&qfields::ad_bleedcolour, qk::ad_MON_BCOLOR_WHITE);
	// Robots are not poisonous
	self.set (&qfields::ad_poisonous, 0.0f);
	self.set (&qfields::ad_deathstring, qstr::was_destroyed_by_a_seeker_nl);
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.5f);
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_stepc1, qstr::seeker_footstep1_wav);
	self.set (&qfields::ad_stepc2, qstr::seeker_footstep2_wav);
	self.set (&qfields::ad_stepc3, qstr::seeker_footstep1_wav);
	self.set (&qfields::ad_stepc4, qstr::seeker_footstep2_wav);
	self.set (&qfields::ad_stepc5, qstr::seeker_footstep3_wav);
	bi::precache_sound (self->ad_stepc1);
	bi::precache_sound (self->ad_stepc2);
	bi::precache_sound (self->ad_stepc3);
	bi::precache_sound (self->ad_stepc4);
	bi::precache_sound (self->ad_stepc5);
	self.set (&qfields::ad_steptype, qk::ad_FS_TYPECUSTOM);
	if ((float)((int)self->spawnflags & (int)qk::ad_MON_SEEK_SHIELD) != 0.0f)
	{
		// Prevent axe damage
		self.set (&qfields::ad_reflectaxe, 1.0f);
		// Setup Shield
		self.set (&qfields::ad_th_stand, game::Fn (fnum::ad_seek_shield));
		// Wakeup function when triggered
		self.set (&qfields::ad_think1, game::Fn (fnum::ad_seek_wakeup));
	}
	else
	{
		self.set (&qfields::ad_th_stand, game::Fn (fnum::ad_seek_stand));
		self.set (&qfields::ad_th_walk, game::Fn (fnum::ad_seek_walk));
		self.set (&qfields::ad_th_run, game::Fn (fnum::ad_seek_run));
		// Punch attack
		self.set (&qfields::ad_th_melee, game::Fn (fnum::ad_seek_melee1));
		// Rockets incoming!
		self.set (&qfields::ad_th_missile, game::Fn (fnum::ad_seek_fire));
		self.set (&qfields::ad_th_pain, game::Fn (fnum::ad_seek_pain));
		self.set (&qfields::ad_th_die, game::Fn (fnum::ad_seek_die));
	}
	self.set (&qfields::ad_th_checkattack, game::Fn (fnum::ad_SeekerCheckAttack));
	self.set (&qfields::ad_classtype, qk::ad_CT_MONSEEKER);
	self.set (&qfields::ad_classgroup, qk::ad_CG_ROBOT);
	self.set (&qfields::ad_classmove, qk::ad_MON_MOVEWALK);
	qc::ad_monster_start ();
}

// ad/ad_mon_seeker.qc:816
void ad_monster_juggernaut ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_juggernaut);
	qc::ad_monster_seeker ();
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_seeker[] = {
	// ad/ad_mon_seeker.qc:94
	{fnum::ad_seek_sparks_fade1, 0, fnum::ad_seek_sparks_fade2, ad_seek_sparks_fade1_act},
	{fnum::ad_seek_sparks_fade2, 0, fnum::ad_seek_sparks_fade3, ad_seek_sparks_fade2_act},
	{fnum::ad_seek_sparks_fade3, 0, fnum::ad_seek_sparks_fade4, ad_seek_sparks_fade3_act},
	{fnum::ad_seek_sparks_fade4, 0, fnum::ad_SUB_Remove, ad_seek_sparks_fade4_act},

	// ad/ad_mon_seeker.qc:314
	{fnum::ad_seek_melee1, 49, fnum::ad_seek_melee2, ad_seek_melee1_act}, // $punch1
	{fnum::ad_seek_melee2, 50, fnum::ad_seek_melee3, [] (Ent self) { qc::ad_ai_charge (self, 15.0f); }}, // $punch2
	{fnum::ad_seek_melee3, 51, fnum::ad_seek_melee4, [] (Ent self) { qc::ad_ai_charge (self, 20.0f); }}, // $punch3
	{fnum::ad_seek_melee4, 52, fnum::ad_seek_melee5, [] (Ent self) { qc::ad_ai_charge (self, 25.0f); }}, // $punch4
	{fnum::ad_seek_melee5, 53, fnum::ad_seek_melee6, [] (Ent self) { qc::ad_ai_charge (self, 30.0f); }}, // $punch5
	{fnum::ad_seek_melee6, 54, fnum::ad_seek_melee7, [] (Ent self) { qc::ad_ai_charge (self, 30.0f); }}, // $punch6
	{fnum::ad_seek_melee7, 55, fnum::ad_seek_melee8, [] (Ent self) { qc::ad_ai_charge (self, 30.0f); qc::ad_seek_punch (); }}, // $punch7
	{fnum::ad_seek_melee8, 56, fnum::ad_seek_melee9}, // $punch8
	{fnum::ad_seek_melee9, 57, fnum::ad_seek_melee10}, // $punch9
	{fnum::ad_seek_melee10, 58, fnum::ad_seek_run}, // $punch10
};
// clang-format on
extern const game::FrameTable ad_mon_seeker_frames {frames_ad_mon_seeker, (int)Q_COUNTOF (frames_ad_mon_seeker)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
