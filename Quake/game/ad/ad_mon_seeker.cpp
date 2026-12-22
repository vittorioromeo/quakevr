// ad_mon_seeker.cpp -- the game code of QuakeC's ad/ad_mon_seeker.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
namespace g
{
} // namespace g
namespace fld
{
constexpr int nextthink = 46;
constexpr int pos1 = 530;
constexpr int frame = 30;
constexpr int ad_attack_speed = 3422;
constexpr int pos1_y = 531;
constexpr int pos1_z = 532;
} // namespace fld
namespace qb
{
} // namespace qb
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
void ad_seek_sparks_fade1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_sparks_fade1);
	// void() ad_seek_sparks_fade1 = [0, ad_seek_sparks_fade2] {self.alpha = 0.8; self.nextthink = time + 0.05;};
	self.state (0.0f, G->ad_seek_sparks_fade2);
	self.set (&qfields::alpha, 0.800000012f);
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// ad/ad_mon_seeker.qc:95
void ad_seek_sparks_fade2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_sparks_fade2);
	// void() ad_seek_sparks_fade2 = [0, ad_seek_sparks_fade3] {self.alpha = 0.6; self.nextthink = time + 0.05;};
	self.state (0.0f, G->ad_seek_sparks_fade3);
	self.set (&qfields::alpha, 0.600000024f);
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// ad/ad_mon_seeker.qc:96
void ad_seek_sparks_fade3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_sparks_fade3);
	// void() ad_seek_sparks_fade3 = [0, ad_seek_sparks_fade4] {self.alpha = 0.4; self.nextthink = time + 0.05;};
	self.state (0.0f, G->ad_seek_sparks_fade4);
	self.set (&qfields::alpha, 0.400000006f);
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// ad/ad_mon_seeker.qc:97
void ad_seek_sparks_fade4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_sparks_fade4);
	// void() ad_seek_sparks_fade4 = [0, ad_SUB_Remove] {self.alpha = 0.2; self.nextthink = time + 0.05;};
	self.state (0.0f, G->ad_SUB_Remove);
	self.set (&qfields::alpha, 0.200000003f);
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// ad/ad_mon_seeker.qc:100
void ad_seek_spark (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_spark);
	float ad_loopvar, t0;
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	int ad_spark;
	glm::vec3 v0;
	// if (self.state == ad_SEEKER_ARMS_BOTH) return;
	if (self->state == G->cVR_OffHand)
	{
		return;
	}
	// if (random() > 0.1 && !self.enemy) return;
	t0 = qbi::random () > 0.100000001f;
	if (QI (t0))
	{
		t1 = QI (QCPP_ENOT (self->enemy));
	}
	if (t0 && QF (t1))
	{
		return;
	}
	// if (random() > 0.4 && self.enemy) return;
	t0 = qbi::random () > 0.400000006f;
	if (t0 && self->enemy.bits ())
	{
		return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_BODY, self.noise3, 1, ad_ATTN_STATIC);
	qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, self->noise3, 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// if (self.state == ad_SEEKER_ARMS_LEFT) {
	if (self->state == G->TRUE_)
	{
		// self.pos1 = self.origin + ad_attack_vector('-4 -30 48');
		v0 = self->origin;
		v0 = v0 + qc::ad_attack_vector (glm::vec3 (-4.0f, -30.0f, 48.0f));
		self.set (&qfields::pos1, v0);
		// self.pos2 = -v_right*25;
		self.set (&qfields::pos2, (glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_right) * 25.0f);
		// else {
		// self.pos1 = self.origin + ad_attack_vector('-4 30 48');
	}
	else
	{
		v0 = self->origin;
		v0 = v0 + qc::ad_attack_vector (glm::vec3 (-4.0f, 30.0f, 48.0f));
		self.set (&qfields::pos1, v0);
		// self.pos2 = v_right*25;
		self.set (&qfields::pos2, G->v_right * 25.0f);
		// ad_loopvar = rint(5 + random()*5);
	}
	t0 = qbi::random () * 5.0f;
	ad_loopvar = qbi::rint (5.0f + t0);
	// while (ad_loopvar > 0) {
	for (;;)
	{
		frame.loop ();
		if (!(ad_loopvar > 0.0f))
			break;
		// ad_spark = spawn();
		ad_spark = bi::spawn ().ofs ();
		// ad_spark.ad_classtype = ad_CT_TEMPSPARK;
		Ent (ad_spark).set (&qfields::ad_classtype, G->ad_CT_TEMPSPARK);
		// ad_spark.ad_classgroup = ad_CG_TEMPENT;
		Ent (ad_spark).set (&qfields::ad_classgroup, G->ad_CG_TEMPENT);
		// ad_spark.owner = self;
		Ent (ad_spark).set (&qfields::owner, self);
		// ad_spark.movetype = ad_MOVETYPE_BOUNCE;
		Ent (ad_spark).set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
		// ad_spark.solid = ad_SOLID_TRIGGER;
		Ent (ad_spark).set (&qfields::solid, G->TRUE_);
		// setmodel (ad_spark, self.noise2);
		bi::setmodel (Ent (ad_spark), self->noise2);
		// setorigin (ad_spark, self.pos1);
		bi::setorigin (Ent (ad_spark), self->pos1);
		// setsize (ad_spark, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		bi::setsize (Ent (ad_spark), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// ad_spark.skin = rint(random()*3);
		Ent (ad_spark).set (&qfields::skin, qbi::rint (qbi::random () * 3.0f));
		// ad_spark.gravity = 0.3;
		Ent (ad_spark).set (&qfields::gravity, 0.300000012f);
		// ad_spark.velocity = ad_vecrand(0,25,ad_TRUE);
		Ent (ad_spark).set (&qfields::velocity, qc::ad_vecrand (0.0f, 25.0f, G->TRUE_));
		// ad_spark.velocity = ad_spark.velocity + self.pos2;
		Ent (ad_spark).set (&qfields::velocity, E (ad_spark)->velocity + self->pos2);
		// ad_spark.avelocity = '300 300 300';
		Ent (ad_spark).set (&qfields::avelocity, glm::vec3 (300.0f, 300.0f, 300.0f));
		// ad_spark.nextthink = time + 0.5 + 1.5*random();
		t0 = G->time + 0.5f;
		t1 = QI (1.5f * qbi::random ());
		t0 = t0 + QF (t1);
		Ent (ad_spark).set (&qfields::nextthink, t0);
		// ad_spark.think = ad_seek_sparks_fade1;
		Ent (ad_spark).set (&qfields::think, G->ad_seek_sparks_fade1);
		// if (ad_engine == ad_ENG_DPEXT) ad_spark.effects = ad_spark.effects + ad_EF_NOSHADOW;
		if (G->ad_engine == G->VR_ATT_DAGGER_)
		{
			Ent (ad_spark).set (&qfields::effects, E (ad_spark)->effects + G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		}
		// ad_loopvar = ad_loopvar - 1;
		ad_loopvar = ad_loopvar - 1.0f;
	}
	// }
	// };
}

// ad/ad_mon_seeker.qc:156
void ad_seek_create_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_create_attachment);
	// if (!self.ad_attachment) {
	if (!self->ad_attachment)
	{
		// self.ad_attachment = spawn();
		self.set (&qfields::ad_attachment, bi::spawn ());
		// self.ad_attachment.owner = self;
		self->ad_attachment.set (&qfields::owner, self);
		// self.ad_attachment.ad_classtype = ad_CT_ATTACHMENT;
		self->ad_attachment.set (&qfields::ad_classtype, G->VR_WZ_REACH_);
	}
	// };
}

// ad/ad_mon_seeker.qc:167
void ad_seek_finish_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_finish_attachment);
	// if (self.ad_attachment) {
	if (self->ad_attachment)
	{
		// setmodel(self.ad_attachment, "");
		bi::setmodel (self->ad_attachment, qstr::empty);
		// self.ad_attachment.state = ad_STATE_OFF;
		self->ad_attachment.set (&qfields::state, G->VR_ATT_DAGGER_);
	}
	// };
}

// ad/ad_mon_seeker.qc:176
void ad_seek_remove_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_remove_attachment);
	// if (self.ad_attachment) {
	if (self->ad_attachment)
	{
		// self.ad_attachment.think = ad_SUB_Remove;
		self->ad_attachment.set (&qfields::think, G->ad_SUB_Remove);
		// self.ad_attachment.nextthink = time + 0.1;
		self->ad_attachment.set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// }
}

// ad/ad_mon_seeker.qc:185
void ad_seek_setup_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_setup_attachment);
	// if (!self.ad_attachment) ad_seek_create_attachment();
	if (!self->ad_attachment)
	{
		qc::ad_seek_create_attachment (self);
	}
	// self.ad_attachment.state = ad_STATE_ON;
	self->ad_attachment.set (&qfields::state, G->TRUE_);
	// setmodel(self.ad_attachment, self.ad_weaponglow);
	bi::setmodel (self->ad_attachment, self->ad_weaponglow);
	// self.ad_attachment.skin = 0;
	self->ad_attachment.set (&qfields::skin, 0.0f);
	// }
}

// ad/ad_mon_seeker.qc:195
void ad_seek_update_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_update_attachment);
	int t0, t1;
	// setorigin(self.ad_attachment, self.origin);
	bi::setorigin (self->ad_attachment, self->origin);
	// self.ad_attachment.angles = self.angles;
	self->ad_attachment.set (&qfields::angles, self->angles);
	// self.ad_attachment.frame = self.frame;
	self->ad_attachment.set (&qfields::frame, self->frame);
	// self.ad_attachment.alpha = 0.3 + random()*0.7;
	t0 = self->ad_attachment.ofs ();
	t1 = QI (qbi::random () * 0.699999988f);
	Ent (t0).set (&qfields::alpha, 0.300000012f + QF (t1));
	// };
}

// ad/ad_mon_seeker.qc:204
void ad_seek_standframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_standframe);
	// self.ad_attack_timer = ad_SEEKER_IDLE;
	game::self ().set (&qfields::ad_attack_timer, 0.0f);
	// if (self.state == ad_SEEKER_ARMS_LEFT) self.frame = $standL1 + self.ad_walkframe;
	if (E (G->self)->state == G->TRUE_)
	{
		game::self ().set (&qfields::frame, 209.0f + E (G->self)->ad_walkframe);
		// else if (self.state == ad_SEEKER_ARMS_RIGHT) self.frame = $standR1 + self.ad_walkframe;
	}
	else if (E (G->self)->state == G->VR_ATT_DAGGER_)
	{
		game::self ().set (&qfields::frame, 228.0f + E (G->self)->ad_walkframe);
		// else self.frame = $stand1 + self.ad_walkframe;
	}
	else
	{
		game::self ().set (&qfields::frame, 71.0f + E (G->self)->ad_walkframe);
		// if (self.ad_walkframe == 0) ad_monster_idle_sound();
	}
	if (E (G->self)->ad_walkframe == 0.0f)
	{
		qc::ad_monster_idle_sound (game::self ());
		// else if (self.ad_walkframe == 4) ad_seek_spark();
	}
	else if (E (G->self)->ad_walkframe == 4.0f)
	{
		qc::ad_seek_spark (game::self ());
	}
	// self.ad_walkframe = self.ad_walkframe + 1;
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 18) self.ad_walkframe = 0;
	if (E (G->self)->ad_walkframe > 18.0f)
	{
		game::self ().set (&qfields::ad_walkframe, 0.0f);
	}
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_seek_standframe;
	game::self ().set (&qfields::think, G->ad_seek_standframe);
	// if (self.spawnflags & ad_MON_SEEK_SHIELD) ad_seek_update_attachment();
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		qc::ad_seek_update_attachment (game::self ());
		// };
		return;
	}
	// else ad_ai_stand();
	qc::ad_ai_stand ();
	// };
}

// ad/ad_mon_seeker.qc:228
void ad_seek_stand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_stand);
	// self.ad_walkframe = 0;
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	// if (self.spawnflags & ad_MON_SEEK_SHIELD) ad_seek_setup_attachment();
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		qc::ad_seek_setup_attachment (game::self ());
	}
	// ad_seek_standframe();
	qc::ad_seek_standframe ();
	// };
}

// ad/ad_mon_seeker.qc:236
void ad_seek_walkframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_walkframe);
	float t0;
	int t1;
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// self.ad_attack_timer = ad_SEEKER_WALK;
	game::self ().set (&qfields::ad_attack_timer, G->TRUE_);
	// if (self.state == ad_SEEKER_ARMS_LEFT) self.frame = $runL1 + self.ad_walkframe;
	if (E (G->self)->state == G->TRUE_)
	{
		t1 = QCPP_ADDRESS (G->self, fld::frame, 580295);
		QCPP_STOREP (t1, QI (90.0f + E (G->self)->ad_walkframe));
		// else if (self.state == ad_SEEKER_ARMS_RIGHT) self.frame = $runR1 + self.ad_walkframe;
	}
	else if (E (G->self)->state == G->VR_ATT_DAGGER_)
	{
		t1 = QCPP_ADDRESS (G->self, fld::frame, 580303);
		QCPP_STOREP (t1, QI (109.0f + E (G->self)->ad_walkframe));
		// else self.frame = $run1 + self.ad_walkframe;
	}
	else
	{
		t1 = QCPP_ADDRESS (G->self, fld::frame, 580307);
		QCPP_STOREP (t1, QI (E (G->self)->ad_walkframe));
		// if (self.ad_walkframe == 0) ad_monster_idle_sound();
	}
	if (E (G->self)->ad_walkframe == 0.0f)
	{
		qc::ad_monster_idle_sound (game::self ());
	}
	// if (self.ad_walkframe == 2 || self.ad_walkframe == 12) ad_monster_footstep(ad_FALSE);
	t0 = E (G->self)->ad_walkframe == 2.0f;
	if (!QI (t0))
	{
		t1 = QI (E (G->self)->ad_walkframe == 12.0f);
	}
	if (t0 || QF (t1))
	{
		qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	}
	// if (self.ad_walkframe == 4) ad_seek_spark();
	if (E (G->self)->ad_walkframe == 4.0f)
	{
		qc::ad_seek_spark (game::self ());
	}
	// self.ad_walkframe = self.ad_walkframe + 1;
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 18) self.ad_walkframe = 0;
	if (E (G->self)->ad_walkframe > 18.0f)
	{
		game::self ().set (&qfields::ad_walkframe, 0.0f);
	}
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_seek_walkframe;
	game::self ().set (&qfields::think, G->ad_seek_walkframe);
	// if (self.ad_walkframe == 1) self.distance = 0;
	switch (qcpp_case (E (G->self)->ad_walkframe))
	{
		case 1:
			game::self ().set (&qfields::distance, 0.0f);
			// else if (self.ad_walkframe == 2) self.distance = 5;
			break;
		case 2:
			game::self ().set (&qfields::distance, 5.0f);
			// else if (self.ad_walkframe == 3) self.distance = 5;
			break;
		case 3:
			game::self ().set (&qfields::distance, 5.0f);
			// else if (self.ad_walkframe == 4) self.distance = 15;
			break;
		case 4:
			game::self ().set (&qfields::distance, 15.0f);
			// else if (self.ad_walkframe == 5) self.distance = 5;
			break;
		case 5:
			game::self ().set (&qfields::distance, 5.0f);
			// else if (self.ad_walkframe == 6) self.distance = 7;
			break;
		case 6:
			game::self ().set (&qfields::distance, 7.0f);
			// else if (self.ad_walkframe == 7) self.distance = 12;
			break;
		case 7:
			game::self ().set (&qfields::distance, 12.0f);
			// else if (self.ad_walkframe == 8) self.distance = 7;
			break;
		case 8:
			game::self ().set (&qfields::distance, 7.0f);
			// else if (self.ad_walkframe == 9) self.distance = 5;
			break;
		case 9:
			game::self ().set (&qfields::distance, 5.0f);
			// else if (self.ad_walkframe == 10) self.distance = 3;
			break;
		case 10:
			game::self ().set (&qfields::distance, 3.0f);
			// else if (self.ad_walkframe == 11) self.distance = 0;
			break;
		case 11:
			game::self ().set (&qfields::distance, 0.0f);
			// else if (self.ad_walkframe == 12) self.distance = 5;
			break;
		case 12:
			game::self ().set (&qfields::distance, 5.0f);
			// else if (self.ad_walkframe == 13) self.distance = 5;
			break;
		case 13:
			game::self ().set (&qfields::distance, 5.0f);
			// else if (self.ad_walkframe == 14) self.distance = 15;
			break;
		case 14:
			game::self ().set (&qfields::distance, 15.0f);
			// else if (self.ad_walkframe == 15) self.distance = 3;
			break;
		case 15:
			game::self ().set (&qfields::distance, 3.0f);
			// else if (self.ad_walkframe == 16) self.distance = 7;
			break;
		case 16:
			game::self ().set (&qfields::distance, 7.0f);
			// else if (self.ad_walkframe == 17) self.distance = 12;
			break;
		case 17:
			game::self ().set (&qfields::distance, 12.0f);
			// else if (self.ad_walkframe == 18) self.distance = 7;
			break;
		case 18:
			game::self ().set (&qfields::distance, 7.0f);
			// else if (self.ad_walkframe == 0) self.distance = 8;
			break;
		case 0:
			game::self ().set (&qfields::distance, 8.0f);
			break;
	}
	// if (self.lefty == ad_FALSE) ad_ai_walk(self.distance);
	if (E (G->self)->lefty == G->cVR_OffHand)
	{
		qc::ad_ai_walk (E (G->self)->distance);
		// };
		return;
	}
	// else ad_ai_run(self.distance*2);
	qc::ad_ai_run (E (G->self)->distance * 2.0f);
	// };
}

// ad/ad_mon_seeker.qc:287
void ad_seek_walk ()
{
	const FnFrame frame (fnum::ad_seek_walk);
	// void() ad_seek_walk = { self.ad_walkframe = 0; self.lefty = ad_FALSE; ad_seek_walkframe(); };
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	game::self ().set (&qfields::lefty, 0.0f);
	qc::ad_seek_walkframe ();
}

// ad/ad_mon_seeker.qc:288
void ad_seek_run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_run);
	// void() ad_seek_run = { self.ad_walkframe = 0; self.lefty = ad_TRUE; ad_seek_walkframe(); };
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	game::self ().set (&qfields::lefty, G->TRUE_);
	qc::ad_seek_walkframe ();
}

// ad/ad_mon_seeker.qc:294
void ad_seek_punch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_punch);
	float ad_ldmg;
	int t0;
	// if (!self.enemy) return;
	if (!E (G->self)->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// VR_MeleeArc_TurnBegin(); ad_ai_face (); VR_MeleeArc_TurnEnd(); // AD support: melee arc: the swing's turn held (fight.qc)      // Turn towards enemy target
	qc::VR_MeleeArc_TurnBegin (game::self ());
	qc::ad_ai_face (game::self ());
	qc::VR_MeleeArc_TurnEnd (game::self ());
	// ad_ai_damagebreakable(50);   // Damage any breakables
	qc::ad_ai_damagebreakable (50.0f);
	// if (!VR_MeleeBlow(ad_ai_checkmelee(ad_MONAI_MELEESEEKER, ad_MONAI_MELEEZTALL), ad_FALSE, ad_FALSE)) return;// Too far away // AD support: reach and melee arc (f
	F (OFS_PARM0) = qc::ad_ai_checkmelee (game::self (), G->VR_TD_FROM_, G->QVR_VRBITS0_OFFHAND_RELOADING_);
	F (OFS_PARM1) = G->cVR_OffHand;
	F (OFS_PARM2) = G->cVR_OffHand;
	QCPP_CALL (580493, 3, qct::VR_MeleeBlow);
	if (!QI (F (OFS_RETURN)))
	{
		return;
	}
	// sound (self, ad_CHAN_WEAPON, "seeker/punch1.wav", 1, ad_ATTN_NORM);
	qc::sound (G->self, G->TRUE_, qstr::seeker_punch1_wav, 1.0f, G->TRUE_);
	// ad_ldmg = (random() + random() + random()) * 20;
	t0 = QI (qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	ad_ldmg = QF (t0) * 20.0f;
	// if (ad_ldmg < 1) ad_ldmg = 1;
	if (ad_ldmg < 1.0f)
	{
		ad_ldmg = 1.0f;
	}
	// ad_T_Damage (self.enemy, self, self, ad_ldmg, ad_DAMARMOR);
	qc::ad_T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ad_ldmg, G->TRUE_);
	// ad_SpawnMeatSpray (self, self.enemy, -150);
	qc::ad_SpawnMeatSpray (G->self, Ent (QI (E (G->self)->enemy.bits ())), -150.0f);
	// ad_SpawnMeatSpray (self, self.enemy, -150);
	qc::ad_SpawnMeatSpray (G->self, Ent (QI (E (G->self)->enemy.bits ())), -150.0f);
	// };
}

// ad/ad_mon_seeker.qc:314
void ad_seek_melee1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_melee1);
	// void() ad_seek_melee1 = [ $punch1, ad_seek_melee2 ] {ad_ai_face();
	self.state (49.0f, G->ad_seek_melee2);
	qc::ad_ai_face (self);
	// self.ad_pain_finished = time + 1; // Block pain animation
	self.set (&qfields::ad_pain_finished, G->time + 1.0f);
	// sound (self, ad_CHAN_VOICE, "seeker/melee1.wav", 1, ad_ATTN_NORM);};
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::seeker_melee1_wav, 1.0f, G->TRUE_);
}

// ad/ad_mon_seeker.qc:317
void ad_seek_melee2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_melee2);
	// void() ad_seek_melee2 = [ $punch2, ad_seek_melee3 ] {ad_ai_charge(15);};
	self.state (50.0f, G->ad_seek_melee3);
	qc::ad_ai_charge (self, 15.0f);
}

// ad/ad_mon_seeker.qc:318
void ad_seek_melee3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_melee3);
	// void() ad_seek_melee3 = [ $punch3, ad_seek_melee4 ] {ad_ai_charge(20);};
	self.state (51.0f, G->ad_seek_melee4);
	qc::ad_ai_charge (self, 20.0f);
}

// ad/ad_mon_seeker.qc:319
void ad_seek_melee4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_melee4);
	// void() ad_seek_melee4 = [ $punch4, ad_seek_melee5 ] {ad_ai_charge(25);};
	self.state (52.0f, G->ad_seek_melee5);
	qc::ad_ai_charge (self, 25.0f);
}

// ad/ad_mon_seeker.qc:320
void ad_seek_melee5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_melee5);
	// void() ad_seek_melee5 = [ $punch5, ad_seek_melee6 ] {ad_ai_charge(30);};
	self.state (53.0f, G->ad_seek_melee6);
	qc::ad_ai_charge (self, 30.0f);
}

// ad/ad_mon_seeker.qc:321
void ad_seek_melee6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_melee6);
	// void() ad_seek_melee6 = [ $punch6, ad_seek_melee7 ] {ad_ai_charge(30);};
	self.state (54.0f, G->ad_seek_melee7);
	qc::ad_ai_charge (self, 30.0f);
}

// ad/ad_mon_seeker.qc:322
void ad_seek_melee7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_melee7);
	// void() ad_seek_melee7 = [ $punch7, ad_seek_melee8 ] {ad_ai_charge(30);ad_seek_punch();};
	game::self ().state (55.0f, G->ad_seek_melee8);
	qc::ad_ai_charge (game::self (), 30.0f);
	qc::ad_seek_punch ();
}

// ad/ad_mon_seeker.qc:323
void ad_seek_melee8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_melee8);
	// void() ad_seek_melee8 = [ $punch8, ad_seek_melee9 ] {};
	game::self ().state (56.0f, G->ad_seek_melee9);
}

// ad/ad_mon_seeker.qc:324
void ad_seek_melee9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_melee9);
	// void() ad_seek_melee9 = [ $punch9, ad_seek_melee10 ] {};
	game::self ().state (57.0f, G->ad_seek_melee10);
}

// ad/ad_mon_seeker.qc:325
void ad_seek_melee10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_melee10);
	// void() ad_seek_melee10 = [ $punch10, ad_seek_run ] {};
	game::self ().state (58.0f, G->ad_seek_run);
}

// ad/ad_mon_seeker.qc:331
void ad_seek_attack (Ent self, glm::vec3 ad_leftofs, glm::vec3 ad_rightofs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_attack);
	int t0, t1;
	glm::vec3 ad_org, ad_dir, ad_vec, v0;
	// if (!self.enemy) return;
	if (!self->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// if (self.ad_weaponstate == ad_TRUE)
	if (self->ad_weaponstate == G->TRUE_)
	{
		// self.ad_attack_speed = ad_SPEED_SEEKLAZ + (ad_skill * ad_SPEED_SEEKLAZSKILL);
		t1 = QCPP_ADDRESS (self, fld::ad_attack_speed, 580587);
		QCPP_STOREP (t1, QI (G->GH_HOLD_SPEED_ + (G->ad_skill * G->ad_CG_PROJGRENADES)));
		// else
		// self.ad_attack_speed = ad_SPEED_SEEKROCK + (ad_skill * ad_SPEED_SEEKROCKSKILL);
	}
	else
	{
		t1 = QCPP_ADDRESS (self, fld::ad_attack_speed, 580592);
		QCPP_STOREP (t1, QI (G->ad_SPEED_ARMYROCKPROJ + (G->ad_skill * G->VR_PROP_BREAK_HEALTH_)));
		// ad_ai_face();
	}
	qc::ad_ai_face (self);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// if (self.state == ad_SEEKER_ARMS_BOTH || self.state == ad_SEEKER_ARMS_LEFT) {
	t0 = QI (self->state == G->cVR_OffHand);
	if (!t0)
	{
		t1 = QI (self->state == G->TRUE_);
	}
	if (QF (t0) || QF (t1))
	{
		// ad_org = self.origin + ad_attack_vector(ad_leftofs);
		v0 = self->origin;
		ad_org = v0 + qc::ad_attack_vector (ad_leftofs);
		// ad_vec = v_right*(10+random()*10);
		t0 = QI (qbi::random () * 10.0f);
		ad_vec = G->v_right * (10.0f + QF (t0));
		// ad_dir = normalize((self.enemy.origin + ad_vec) - ad_org);
		ad_dir = qbi::normalize ((E (self->enemy)->origin + ad_vec) - ad_org);
		// if (ad_visxray(self.enemy, ad_leftofs, '0 0 0', ad_FALSE)) {
		t0 = QI (qc::ad_visxray (self, self->enemy, ad_leftofs, glm::vec3 (0.0f, 0.0f, 0.0f), G->cVR_OffHand) != 0.0f);
		if (t0)
		{
			// if (self.ad_weaponstate == ad_TRUE) {
			if (self->ad_weaponstate == G->TRUE_)
			{
				// if (ad_skill > ad_SKILL_NORMAL) {
				if (G->ad_skill > G->TRUE_)
				{
					// sound (self, ad_CHAN_WEAPON, ad_SOUND_PLASMA_FIRE, 1, ad_ATTN_NORM);
					qc::sound (self, G->TRUE_, Str (G->ad_SOUND_PLASMA_FIRE), 1.0f, G->TRUE_);
					// ad_launch_plasma(ad_org, ad_dir, ad_CT_MONSEEKER, self.ad_attack_speed);
					qc::ad_launch_plasma (self, ad_org, ad_dir, G->ad_CT_MONSEEKER, self->ad_attack_speed);
					// else {
					// sound (self, ad_CHAN_WEAPON, ad_SOUND_LASER_FIRE, 1, ad_ATTN_NORM);
				}
				else
				{
					qc::sound (self, G->TRUE_, Str (G->ad_SOUND_LASER_FIRE), 1.0f, G->TRUE_);
					// ad_launch_projectile(ad_org, ad_dir, ad_CT_PROJ_LASER, self.ad_attack_speed);
					qc::ad_launch_projectile (self, ad_org, ad_dir, G->ad_CT_PROJ_LASER, self->ad_attack_speed);
					// else {
					// sound (self, ad_CHAN_WEAPON, "seeker/rocket_fire.wav", 1, ad_ATTN_NORM);
				}
			}
			else
			{
				qc::sound (self, G->TRUE_, qstr::seeker_rocket_fire_wav, 1.0f, G->TRUE_);
				// ad_Launch_Missile (ad_org, ad_dir, '0 0 0', ad_CT_PROJ_SEEKER, self.ad_attack_speed);
				qc::ad_Launch_Missile (self, ad_org, ad_dir, glm::vec3 (0.0f, 0.0f, 0.0f), G->ad_CT_PROJ_SEEKER, self->ad_attack_speed);
				// if (self.state == ad_SEEKER_ARMS_BOTH || self.state == ad_SEEKER_ARMS_RIGHT) {
			}
		}
	}
	t0 = QI (self->state == G->cVR_OffHand);
	if (!t0)
	{
		t1 = QI (self->state == G->VR_ATT_DAGGER_);
	}
	if (QF (t0) || QF (t1))
	{
		// ad_org = self.origin + ad_attack_vector(ad_rightofs);
		v0 = self->origin;
		ad_org = v0 + qc::ad_attack_vector (ad_rightofs);
		// ad_vec = v_right*(10+random()*10);
		t0 = QI (qbi::random () * 10.0f);
		ad_vec = G->v_right * (10.0f + QF (t0));
		// ad_dir = normalize((self.enemy.origin - ad_vec) - ad_org);
		ad_dir = qbi::normalize ((E (self->enemy)->origin - ad_vec) - ad_org);
		// if (ad_visxray(self.enemy, ad_rightofs, '0 0 0', ad_FALSE)) {
		t0 = QI (qc::ad_visxray (self, self->enemy, ad_rightofs, glm::vec3 (0.0f, 0.0f, 0.0f), G->cVR_OffHand) != 0.0f);
		if (t0)
		{
			// if (self.ad_weaponstate == ad_TRUE) {
			if (self->ad_weaponstate == G->TRUE_)
			{
				// if (ad_skill > ad_SKILL_NORMAL) {
				if (G->ad_skill > G->TRUE_)
				{
					// sound (self, ad_CHAN_WEAPON, ad_SOUND_PLASMA_FIRE, 1, ad_ATTN_NORM);
					qc::sound (self, G->TRUE_, Str (G->ad_SOUND_PLASMA_FIRE), 1.0f, G->TRUE_);
					// ad_launch_plasma(ad_org, ad_dir, ad_CT_PROJ_PLASMA, self.ad_attack_speed);
					qc::ad_launch_plasma (self, ad_org, ad_dir, G->ad_CT_PROJ_PLASMA, self->ad_attack_speed);
					// else {
					return;
				}
				// sound (self, ad_CHAN_WEAPON, ad_SOUND_LASER_FIRE, 1, ad_ATTN_NORM);
				qc::sound (self, G->TRUE_, Str (G->ad_SOUND_LASER_FIRE), 1.0f, G->TRUE_);
				// ad_launch_projectile(ad_org, ad_dir, ad_CT_PROJ_LASER, self.ad_attack_speed);
				qc::ad_launch_projectile (self, ad_org, ad_dir, G->ad_CT_PROJ_LASER, self->ad_attack_speed);
				// };
				return;
			}
			// sound (self, ad_CHAN_WEAPON, "seeker/rocket_fire.wav", 1, ad_ATTN_NORM);
			qc::sound (self, G->TRUE_, qstr::seeker_rocket_fire_wav, 1.0f, G->TRUE_);
			// ad_Launch_Missile (ad_org, ad_dir, '0 0 0', ad_CT_PROJ_SEEKER, self.ad_attack_speed);
			qc::ad_Launch_Missile (self, ad_org, ad_dir, glm::vec3 (0.0f, 0.0f, 0.0f), G->ad_CT_PROJ_SEEKER, self->ad_attack_speed);
		}
		// };
	}
}

// ad/ad_mon_seeker.qc:402
void ad_seek_fireframe (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_fireframe);
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// self.ad_attack_timer = ad_SEEKER_FIRE;
	self.set (&qfields::ad_attack_timer, G->VR_ATT_DAGGER_);
	// if (self.state == ad_SEEKER_ARMS_LEFT) self.frame = $fireL1 + self.ad_walkframe;
	if (self->state == G->TRUE_)
	{
		self.set (&qfields::frame, 128.0f + self->ad_walkframe);
		// else if (self.state == ad_SEEKER_ARMS_RIGHT) self.frame = $fireR1 + self.ad_walkframe;
	}
	else if (self->state == G->VR_ATT_DAGGER_)
	{
		self.set (&qfields::frame, 139.0f + self->ad_walkframe);
		// else self.frame = $fireB1 + self.ad_walkframe;
	}
	else
	{
		self.set (&qfields::frame, 150.0f + self->ad_walkframe);
		// if (self.ad_walkframe == 0) {
	}
	switch (qcpp_case (self->ad_walkframe))
	{
		case 0:
			// self.ad_enemydist = ad_range_distance(self.enemy, ad_TRUE);
			self.set (&qfields::ad_enemydist, qc::ad_range_distance (self, self->enemy, G->TRUE_));
			// if (self.ad_enemydist < ad_MONAI_RANGESWSEEKER) {
			if (self->ad_enemydist < G->VR_GRENSHOT_KNOCK_MIN_)
			{
				// if (ad_skill > ad_SKILL_NORMAL)
				if (G->ad_skill > G->TRUE_)
				{
					// sound (self, ad_CHAN_VOICE, "seeker/range_plasma.wav", 1, ad_ATTN_NORM);
					qc::sound (self, G->VR_ATT_DAGGER_, qstr::seeker_range_plasma_wav, 1.0f, G->TRUE_);
					// else sound (self, ad_CHAN_VOICE, "seeker/range_laser.wav", 1, ad_ATTN_NORM);
				}
				else
				{
					qc::sound (self, G->VR_ATT_DAGGER_, qstr::seeker_range_laser_wav, 1.0f, G->TRUE_);
					// self.ad_weaponstate = ad_TRUE;
				}
				self.set (&qfields::ad_weaponstate, G->TRUE_);
				// else {
				// sound (self, ad_CHAN_VOICE, "seeker/range_rocket.wav", 1, ad_ATTN_NORM);
			}
			else
			{
				qc::sound (self, G->VR_ATT_DAGGER_, qstr::seeker_range_rocket_wav, 1.0f, G->TRUE_);
				// self.ad_weaponstate = ad_FALSE;
				self.set (&qfields::ad_weaponstate, 0.0f);
				// else if (self.ad_walkframe == 5) ad_seek_attack('40 33 30','25 -23 25');
			}
			break;
		case 5:
			qc::ad_seek_attack (self, glm::vec3 (40.0f, 33.0f, 30.0f), glm::vec3 (25.0f, -23.0f, 25.0f));
			// else if (self.ad_walkframe == 7) ad_seek_attack('33 30 28','23 -30 25');
			break;
		case 7:
			qc::ad_seek_attack (self, glm::vec3 (33.0f, 30.0f, 28.0f), glm::vec3 (23.0f, -30.0f, 25.0f));
			// else if (self.ad_walkframe == 9) ad_seek_attack('33 36 27','35 -26 26');
			break;
		case 9:
			qc::ad_seek_attack (self, glm::vec3 (33.0f, 36.0f, 27.0f), glm::vec3 (35.0f, -26.0f, 26.0f));
			// else ad_ai_face();
			break;
		default:
			qc::ad_ai_face (self);
			// self.ad_walkframe = self.ad_walkframe + 1;
			break;
	}
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// if (self.ad_walkframe > 10) self.think = ad_seek_run;
	if (self->ad_walkframe > 10.0f)
	{
		self.set (&qfields::think, G->ad_seek_run);
		// };
		return;
	}
	// else self.think = ad_seek_fireframe;
	self.set (&qfields::think, G->ad_seek_fireframe);
	// };
}

// ad/ad_mon_seeker.qc:444
void ad_seek_fire (Ent self)
{
	const FnFrame frame (fnum::ad_seek_fire);
	// void() ad_seek_fire = { self.ad_walkframe = 0; ad_seek_fireframe(); };
	self.set (&qfields::ad_walkframe, 0.0f);
	qc::ad_seek_fireframe (self);
}

// ad/ad_mon_seeker.qc:450
void ad_seek_arm_explode (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_arm_explode);
	float t0;
	glm::vec3 v0;
	// ad_particle_dust(self.pos2, 10+random()*10, 16, ad_PARTICLE_BURST_YELLOW);
	t0 = qbi::random () * 10.0f;
	qc::ad_particle_dust (self, self->pos2, 10.0f + t0, 16.0f, G->TRUE_);
	// ad_SpawnExplosion(ad_EXPLODE_BIG, self.pos2, "seeker/explode_major.wav");
	qc::ad_SpawnExplosion (G->QVR_HS_LEFT_SHOULDER_HOLSTER_, self->pos2, qstr::seeker_explode_major_wav);
	// ad_SpawnProjectileSmoke(self.pos2, 150, 50, 150);
	qc::ad_SpawnProjectileSmoke (self->pos2, 150.0f, 50.0f, 150.0f);
	// ad_SpawnProjectileSmoke(self.pos2, 150, 50, 150);
	qc::ad_SpawnProjectileSmoke (self->pos2, 150.0f, 50.0f, 150.0f);
	// ad_SpawnProjectileSmoke(self.pos2, 150, 50, 150);
	qc::ad_SpawnProjectileSmoke (self->pos2, 150.0f, 50.0f, 150.0f);
	// self.ad_gib1origin = self.ad_gib2origin = self.pos2;
	v0 = self->pos2;
	self.set (&qfields::ad_gib2origin, v0);
	self.set (&qfields::ad_gib1origin, v0);
	// ad_ThrowGib(11, 2);
	qc::ad_ThrowGib (self, 11.0f, 2.0f);
	// ad_ThrowGib(12, 1);
	qc::ad_ThrowGib (self, 12.0f, 1.0f);
	// if (self.ad_attack_timer == ad_SEEKER_WALK) self.think = ad_seek_walkframe;
	if (self->ad_attack_timer == G->TRUE_)
	{
		self.set (&qfields::think, G->ad_seek_walkframe);
		// else if (self.ad_attack_timer == ad_SEEKER_FIRE) self.think = ad_seek_fireframe;
	}
	else if (self->ad_attack_timer == G->VR_ATT_DAGGER_)
	{
		self.set (&qfields::think, G->ad_seek_fireframe);
		// else self.think = self.ad_th_run;
	}
	else
	{
		self.set (&qfields::think, self->ad_th_run);
		// self.nextthink = time + 0.1;
	}
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_seeker.qc:471
void ad_seek_pain (Ent self, Ent ad_inflictor, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_pain);
	float t0, t1;
	glm::vec3 v0;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// if (random() < 0.5) sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		t0 = qbi::random () < 0.5f;
		if (QI (t0))
		{
			qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
			// else sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
		}
		else
		{
			qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound2, 1.0f, G->TRUE_);
			// if (self.state == ad_SEEKER_ARMS_BOTH) {
		}
		if (self->state == G->cVR_OffHand)
		{
			// self.pos1_x = self.health / self.max_health;
			t0 = self->health / self->max_health;
			QSETF (self, fld::pos1, 580927, t0);
			// self.pos1_y = ad_skill / 10;
			QSETF (self, fld::pos1_y, 580930, G->ad_skill / 10.0f);
			// self.pos1_z = self.pos1_x + self.pos1_y;
			t0 = self->pos1.x + self->pos1.y;
			t1 = QF (QCPP_ADDRESS (self, fld::pos1_z, 580935));
			QCPP_STOREP (QI (t1), QI (t0));
			// if (ad_damage > 25 && random() > self.pos1_z) {
			t0 = ad_damage > 25.0f;
			if (QI (t0))
			{
				F (OFS_RETURN) = qbi::random ();
				t1 = F (OFS_RETURN) > self->pos1.z;
			}
			if (t0 && t1)
			{
				// if (random() > 0.5) {
				t0 = qbi::random () > 0.5f;
				if (QI (t0))
				{
					// self.state = ad_SEEKER_ARMS_LEFT;
					self.set (&qfields::state, G->TRUE_);
					// makevectors (self.angles);
					bi::makevectors (self->angles);
					// self.pos2 = self.origin + ad_attack_vector('0 -35 44');
					v0 = self->origin;
					v0 = v0 + qc::ad_attack_vector (glm::vec3 (0.0f, -35.0f, 44.0f));
					self.set (&qfields::pos2, v0);
					// ad_seek_arm_explode();
					qc::ad_seek_arm_explode (self);
					// else {
					return;
				}
				// self.state = ad_SEEKER_ARMS_RIGHT;
				self.set (&qfields::state, G->VR_ATT_DAGGER_);
				// makevectors (self.angles);
				bi::makevectors (self->angles);
				// self.pos2 = self.origin + ad_attack_vector('0 35 44');
				v0 = self->origin;
				v0 = v0 + qc::ad_attack_vector (glm::vec3 (0.0f, 35.0f, 44.0f));
				self.set (&qfields::pos2, v0);
				// ad_seek_arm_explode();
				qc::ad_seek_arm_explode (self);
				// else {
				return;
			}
			// ad_particle_dust(ad_inflictor.origin, 10+random()*10, 16, ad_PARTICLE_BURST_YELLOW);
			t0 = qbi::random () * 10.0f;
			qc::ad_particle_dust (self, E (ad_inflictor)->origin, 10.0f + t0, 16.0f, G->TRUE_);
			// ad_SpawnProjectileSmoke(ad_inflictor.origin, 150, 50, 150);
			qc::ad_SpawnProjectileSmoke (E (ad_inflictor)->origin, 150.0f, 50.0f, 150.0f);
			// ad_SpawnProjectileSmoke(ad_inflictor.origin, 150, 50, 150);
			qc::ad_SpawnProjectileSmoke (E (ad_inflictor)->origin, 150.0f, 50.0f, 150.0f);
			// ad_SpawnProjectileSmoke(ad_inflictor.origin, 150, 50, 150);
			qc::ad_SpawnProjectileSmoke (E (ad_inflictor)->origin, 150.0f, 50.0f, 150.0f);
			// };
			return;
		}
		// ad_particle_dust(ad_inflictor.origin, 10+random()*10, 16, ad_PARTICLE_BURST_YELLOW);
		t0 = qbi::random () * 10.0f;
		qc::ad_particle_dust (self, E (ad_inflictor)->origin, 10.0f + t0, 16.0f, G->TRUE_);
		// ad_SpawnProjectileSmoke(ad_inflictor.origin, 150, 50, 150);
		qc::ad_SpawnProjectileSmoke (E (ad_inflictor)->origin, 150.0f, 50.0f, 150.0f);
		// ad_SpawnProjectileSmoke(ad_inflictor.origin, 150, 50, 150);
		qc::ad_SpawnProjectileSmoke (E (ad_inflictor)->origin, 150.0f, 50.0f, 150.0f);
		// ad_SpawnProjectileSmoke(ad_inflictor.origin, 150, 50, 150);
		qc::ad_SpawnProjectileSmoke (E (ad_inflictor)->origin, 150.0f, 50.0f, 150.0f);
	}
	// };
}

// ad/ad_mon_seeker.qc:526
void ad_seek_explode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_explode);
	float t0;
	// ad_entity_hide(self);
	qc::ad_entity_hide (G->self);
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_EXPLOSION);
	qc::WriteByte (to::everyoneLossy (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
	// ad_T_RadiusDamage (self, self, self.ad_death_dmg, world, ad_DAMAGEALL);
	qc::ad_T_RadiusDamage (G->self, G->self, E (G->self)->ad_death_dmg, G->world, G->FL_CLIENT_);
	// ad_SpawnExplosion(ad_EXPLODE_BIG, self.origin, "seeker/explode_major.wav");
	qc::ad_SpawnExplosion (G->QVR_HS_LEFT_SHOULDER_HOLSTER_, E (G->self)->origin, qstr::seeker_explode_major_wav);
	// ad_SpawnProjectileSmoke(self.origin, 150, 150, 150);
	qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 150.0f, 150.0f, 150.0f);
	// ad_SpawnProjectileSmoke(self.origin, 150, 150, 150);
	qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 150.0f, 150.0f, 150.0f);
	// ad_SpawnProjectileSmoke(self.origin, 150, 150, 150);
	qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 150.0f, 150.0f, 150.0f);
	// if (random() < 0.5) ad_ThrowGib(11, 1);
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		qc::ad_ThrowGib (game::self (), 11.0f, 1.0f);
		// else ad_ThrowGib(11, 2);
	}
	else
	{
		qc::ad_ThrowGib (game::self (), 11.0f, 2.0f);
		// if (self.state != ad_SEEKER_ARMSLESS) ad_ThrowGib(12, 1);
	}
	if (E (G->self)->state != G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		qc::ad_ThrowGib (game::self (), 12.0f, 1.0f);
	}
	// ad_ThrowGib(13, 5 + rint(random()*5));
	t0 = 5.0f + qbi::rint (qbi::random () * 5.0f);
	qc::ad_ThrowGib (game::self (), 13.0f, t0);
	// ad_ThrowGib(14, 5 + rint(random()*5));
	t0 = 5.0f + qbi::rint (qbi::random () * 5.0f);
	qc::ad_ThrowGib (game::self (), 14.0f, t0);
	// if (self.state != ad_SEEKER_HEADLESS) ad_ThrowGib(25, 1);
	if (E (G->self)->state != G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		qc::ad_ThrowGib (game::self (), 25.0f, 1.0f);
	}
	// };
}

// ad/ad_mon_seeker.qc:558
void ad_seek_dieframe (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_dieframe);
	int t0, t1;
	glm::vec3 v0, v1;
	// self.ad_attack_timer = ad_SEEKER_DIE;
	self.set (&qfields::ad_attack_timer, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// if (self.ad_walkframe == 2) self.solid = ad_SOLID_NOT;
	if (self->ad_walkframe == 2.0f)
	{
		self.set (&qfields::solid, 0.0f);
	}
	// if (self.state == ad_SEEKER_ARMS_LEFT) self.frame = $deathL1 + self.ad_walkframe;
	if (self->state == G->TRUE_)
	{
		self.set (&qfields::frame, 161.0f + self->ad_walkframe);
		// else if (self.state == ad_SEEKER_ARMS_RIGHT) self.frame = $deathR1 + self.ad_walkframe;
	}
	else if (self->state == G->VR_ATT_DAGGER_)
	{
		self.set (&qfields::frame, 173.0f + self->ad_walkframe);
		// else if (self.state == ad_SEEKER_ARMSLESS) self.frame = $deathB1 + self.ad_walkframe;
	}
	else if (self->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		self.set (&qfields::frame, 185.0f + self->ad_walkframe);
		// else if (self.state == ad_SEEKER_HEADLESS) self.frame = $deathH1 + self.ad_walkframe;
	}
	else if (self->state == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		self.set (&qfields::frame, 197.0f + self->ad_walkframe);
		// else self.frame = $death1 + self.ad_walkframe;
	}
	else
	{
		self.set (&qfields::frame, 59.0f + self->ad_walkframe);
		// self.ad_walkframe = self.ad_walkframe + 1;
	}
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	// if (self.ad_walkframe < 12) {
	if (self->ad_walkframe < 12.0f)
	{
		// self.nextthink = time + 0.1;
		t1 = QCPP_ADDRESS (self, fld::nextthink, 581149);
		QCPP_STOREP (t1, QI (G->time + 0.100000001f));
		// self.think = ad_seek_dieframe;
		self.set (&qfields::think, G->ad_seek_dieframe);
		// else {
		// self.nextthink = time + 3 + random()*2;
	}
	else
	{
		t0 = QI (G->time + 3.0f);
		t1 = QI (qbi::random () * 2.0f);
		t0 = QI (QF (t0) + QF (t1));
		t1 = QCPP_ADDRESS (self, fld::nextthink, 581158);
		QCPP_STOREP (t1, t0);
		// self.think = ad_seek_explode;
		self.set (&qfields::think, G->ad_seek_explode);
		// if (self.ad_walkframe > 1 && random() < 0.5) {
	}
	t0 = QI (self->ad_walkframe > 1.0f);
	if (t0)
	{
		t1 = QI (qbi::random () < 0.5f);
	}
	if (QF (t0) && QF (t1))
	{
		// self.pos1 = self.origin + (ad_crandom()*'16 16 0') + (random()*'0 0 24');
		v0 = self->origin;
		v1 = qc::ad_crandom () * glm::vec3 (16.0f, 16.0f, 0.0f);
		v0 = v0 + v1;
		v1 = qbi::random () * glm::vec3 (0.0f, 0.0f, 24.0f);
		self.set (&qfields::pos1, v0 + v1);
		// ad_SpawnProjectileSmoke(self.pos1, 200, 250, 100);
		qc::ad_SpawnProjectileSmoke (self->pos1, 200.0f, 250.0f, 100.0f);
		// ad_SpawnProjectileSmoke(self.pos1, 200, 250, 100);
		qc::ad_SpawnProjectileSmoke (self->pos1, 200.0f, 250.0f, 100.0f);
		// if (random() < 0.5)
		t0 = QI (qbi::random () < 0.5f);
		if (t0)
		{
			// ad_SpawnExplosion(ad_EXPLODE_MED, self.pos1, "seeker/explode_minor.wav");
			qc::ad_SpawnExplosion (G->VR_ATT_DAGGER_, self->pos1, qstr::seeker_explode_minor_wav);
		}
		// };
	}
}

// ad/ad_mon_seeker.qc:596
void ad_seek_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_die);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	int t0;
	glm::vec3 v0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// sound (self, ad_CHAN_VOICE, "seeker/death1.wav", 1, ad_ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::seeker_death1_wav, 1.0f, G->TRUE_);
	// self.ad_gib1origin = self.ad_gib2origin = '0 0 0';
	game::self ().set (&qfields::ad_gib2origin, glm::vec3 (0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::ad_gib1origin, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.max_health = ad_MON_GIBFOUNTAIN;
	game::self ().set (&qfields::max_health, G->CONTENT_WATER_);
	// self.health = -100;
	game::self ().set (&qfields::health, -100.0f);
	// makevectors(self.angles);
	bi::makevectors (E (G->self)->angles);
	// self.pos1 = self.origin + ad_attack_vector('8 0 24');
	v0 = E (G->self)->origin;
	v0 = v0 + qc::ad_attack_vector (glm::vec3 (8.0f, 0.0f, 24.0f));
	game::self ().set (&qfields::pos1, v0);
	// ad_particle_dust(self.pos1, 10+random()*10, 16, ad_PARTICLE_BURST_YELLOW);
	t0 = QI (qbi::random () * 10.0f);
	qc::ad_particle_dust (game::self (), E (G->self)->pos1, 10.0f + QF (t0), 16.0f, G->TRUE_);
	// ad_SpawnExplosion(ad_EXPLODE_BIG, self.pos1, "seeker/explode_major.wav");
	qc::ad_SpawnExplosion (G->QVR_HS_LEFT_SHOULDER_HOLSTER_, E (G->self)->pos1, qstr::seeker_explode_major_wav);
	// ad_SpawnProjectileSmoke(self.pos1, 200, 250, 100);
	qc::ad_SpawnProjectileSmoke (E (G->self)->pos1, 200.0f, 250.0f, 100.0f);
	// if (self.state == ad_SEEKER_ARMS_BOTH && random() > 0.6) {
	t0 = QI (E (G->self)->state == G->cVR_OffHand);
	if (t0)
	{
		t1 = qbi::random () > 0.600000024f;
	}
	if (QF (t0) && t1)
	{
		// self.state = ad_SEEKER_HEADLESS;
		game::self ().set (&qfields::state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// ad_ThrowGib(25, 1);
		qc::ad_ThrowGib (game::self (), 25.0f, 1.0f);
		// else if (self.state < ad_SEEKER_ARMSLESS && random() > 0.9) {
	}
	else
	{
		t0 = QI (E (G->self)->state < G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		if (t0)
		{
			t1 = qbi::random () > 0.899999976f;
		}
		if (QF (t0) && t1)
		{
			// self.state = ad_SEEKER_ARMSLESS;
			game::self ().set (&qfields::state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// ad_ThrowGib(12, 1);
			qc::ad_ThrowGib (game::self (), 12.0f, 1.0f);
		}
		// self.ad_walkframe = 0;
	}
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	// ad_seek_dieframe ();
	qc::ad_seek_dieframe (game::self ());
	// };
}

// ad/ad_mon_seeker.qc:632
void ad_seek_shield ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_shield);
	// self.ad_part_active = ad_PARTICLE_STYLE_FFIELD;
	game::self ().set (&qfields::ad_part_active, G->IID_ROCKETS_);
	// self.ad_spr_frame = ad_PARTICLE_BURST_BLUE;
	game::self ().set (&qfields::ad_spr_frame, G->FL_CLIENT_);
	// self.ad_part_vol = '24 24 32';  // Bounding box volume
	game::self ().set (&qfields::ad_part_vol, glm::vec3 (24.0f, 24.0f, 32.0f));
	// self.ad_part_limit = 100;   // Large amount of particles
	game::self ().set (&qfields::ad_part_limit, 100.0f);
	// self.ad_part_life = 4;    // Longer lifetime
	game::self ().set (&qfields::ad_part_life, 4.0f);
	// self.ad_part_ofs = '0 0 32';  // Move up from monster origin
	game::self ().set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 32.0f));
	// self.ad_part_vel = '0 0 4';  // Move up from monster origin
	game::self ().set (&qfields::ad_part_vel, glm::vec3 (0.0f, 0.0f, 4.0f));
	// self.ad_part_emitter = ad_spawn_pemitter(self, self, self.ad_part_active, ad_PARTICLE_START_ON);
	I (OFS_RETURN) = qc::ad_spawn_pemitter (G->self, G->self, E (G->self)->ad_part_active, G->VR_ATT_DAGGER_).ofs ();
	game::self ().set (&qfields::ad_part_emitter, Ent (I (OFS_RETURN)));
	// ad_seek_stand();
	qc::ad_seek_stand ();
	// };
}

// ad/ad_mon_seeker.qc:647
void ad_seek_wakeup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_seek_wakeup);
	const Ent self = game::self ();
	float t0;
	// if (self.health < 0) return;
	if (self->health < 0.0f)
	{
		return;
	}
	// self.use = ad_SUB_Null;    // no re-trigger
	self.set (&qfields::use, G->ad_SUB_Null);
	// ad_seek_finish_attachment();   // Remove shield + spawnflag
	qc::ad_seek_finish_attachment (self);
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_MON_SEEK_SHIELD);
	t0 = self->spawnflags - (float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	self.set (&qfields::spawnflags, t0);
	// sound (self, ad_CHAN_WEAPON, "ambience/power_off.wav", 1, ad_ATTN_NORM);
	qc::sound (G->self, G->TRUE_, qstr::ambience_power_off_wav, 1.0f, G->TRUE_);
	// if (self.ad_part_emitter) ad_misc_particle_off(self.ad_part_emitter);
	if (self->ad_part_emitter)
	{
		qc::ad_misc_particle_off (self, self->ad_part_emitter);
	}
	// if (self.ad_target2 != "") ad_trigger_strs(self.ad_target2, self);
	if (QI (QCPP_SNE (self->ad_target2, qstr::empty)))
	{
		qc::ad_trigger_strs (self->ad_target2, G->self);
	}
	// self.ad_target2 = "";
	self.set (&qfields::ad_target2, qstr::empty);
	// self.ad_th_stand = ad_seek_stand;
	self.set (&qfields::ad_th_stand, G->ad_seek_stand);
	// self.ad_th_walk = ad_seek_walk;
	self.set (&qfields::ad_th_walk, G->ad_seek_walk);
	// self.ad_th_run = ad_seek_run;
	self.set (&qfields::ad_th_run, G->ad_seek_run);
	// self.ad_th_melee = ad_seek_melee1;  // Punch attack
	self.set (&qfields::ad_th_melee, G->ad_seek_melee1);
	// self.ad_th_missile = ad_seek_fire;  // Rockets incoming!
	self.set (&qfields::ad_th_missile, G->ad_seek_fire);
	// self.ad_th_pain = ad_seek_pain;
	self.set (&qfields::ad_th_pain, G->ad_seek_pain);
	// self.ad_th_die = ad_seek_die;
	self.set (&qfields::ad_th_die, G->ad_seek_die);
	// self.takedamage = ad_DAMAGE_AIM;  // Can receive damage
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.ad_reflectaxe = ad_FALSE;   // Allow axe damage
	self.set (&qfields::ad_reflectaxe, 0.0f);
	// ad_monster_targets();     // Check for targets
	qc::ad_monster_targets (self);
	// };
}

// ad/ad_mon_seeker.qc:681
void ad_monster_seeker ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_seeker);
	const Ent self = game::self ();
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_seeker.mdl";
	self.set (&qfields::mdl, qstr::progs_mon_seeker_mdl);
	// self.ad_headmdl = "progs/h_seeker.mdl";
	self.set (&qfields::ad_headmdl, qstr::progs_h_seeker_mdl);
	// self.ad_weaponglow = "progs/mon_seeker_glow.mdl";
	self.set (&qfields::ad_weaponglow, qstr::progs_mon_seeker_glow_mdl);
	// self.ad_gib1mdl = "progs/gib_seekchunk.mdl"; // types 0-2
	self.set (&qfields::ad_gib1mdl, qstr::progs_gib_seekchunk_mdl);
	// self.ad_gib2mdl = "progs/gib_seekarm.mdl";  // arm only
	self.set (&qfields::ad_gib2mdl, qstr::progs_gib_seekarm_mdl);
	// self.ad_gib3mdl = "progs/gib_metal1.mdl";  // Breakable metal
	self.set (&qfields::ad_gib3mdl, qstr::progs_gib_metal1_mdl);
	// self.ad_gib4mdl = "progs/gib_metal3.mdl";  // Breakable metal
	self.set (&qfields::ad_gib4mdl, qstr::progs_gib_metal3_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (self->ad_headmdl);
	// precache_model (self.ad_weaponglow); // Glowing blue shield
	bi::precache_model (self->ad_weaponglow);
	// precache_model (self.ad_gib1mdl);  // gib chunks
	bi::precache_model (self->ad_gib1mdl);
	// precache_model (self.ad_gib2mdl);  // Arms
	bi::precache_model (self->ad_gib2mdl);
	// precache_model (self.ad_gib3mdl);  // Generic metal1_2
	bi::precache_model (self->ad_gib3mdl);
	// precache_model (self.ad_gib4mdl);  // Generic metal1_2
	bi::precache_model (self->ad_gib4mdl);
	// self.ad_gib1frame = 2;     // 3 frames choose from
	self.set (&qfields::ad_gib1frame, 2.0f);
	// self.ad_gibtype = ad_GIBTYPE_METAL;  // Metal impact sounds
	self.set (&qfields::ad_gibtype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_idle_sound = "seeker/idle1.wav";
	self.set (&qfields::ad_idle_sound, qstr::seeker_idle1_wav);
	// self.ad_idle_sound2 = "seeker/idle2.wav";
	self.set (&qfields::ad_idle_sound2, qstr::seeker_idle2_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// precache_sound (self.ad_idle_sound2);
	bi::precache_sound (self->ad_idle_sound2);
	// self.ad_pain_sound = "seeker/pain1.wav";
	self.set (&qfields::ad_pain_sound, qstr::seeker_pain1_wav);
	// self.ad_pain_sound2 = "seeker/pain2.wav";
	self.set (&qfields::ad_pain_sound2, qstr::seeker_pain2_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// precache_sound (self.ad_pain_sound2);
	bi::precache_sound (self->ad_pain_sound2);
	// precache_sound ("seeker/death1.wav");
	bi::precache_sound (qstr::seeker_death1_wav);
	// precache_sound ("seeker/explode_minor.wav");
	bi::precache_sound (qstr::seeker_explode_minor_wav);
	// precache_sound ("seeker/explode_major.wav");
	bi::precache_sound (qstr::seeker_explode_major_wav);
	// precache_sound ("ambience/power_off.wav");
	bi::precache_sound (qstr::ambience_power_off_wav);
	// precache_sound("seeker/range_rocket.wav");
	bi::precache_sound (qstr::seeker_range_rocket_wav);
	// precache_sound("seeker/rocket_fire.wav");
	bi::precache_sound (qstr::seeker_rocket_fire_wav);
	// precache_sound("seeker/rocket_hit.wav");
	bi::precache_sound (qstr::seeker_rocket_hit_wav);
	// precache_model (ad_MODEL_PROJ_LASER);
	bi::precache_model (Str (G->ad_MODEL_PROJ_LASER));
	// precache_sound("seeker/range_laser.wav");
	bi::precache_sound (qstr::seeker_range_laser_wav);
	// precache_sound (ad_SOUND_LASER_FIRE);
	bi::precache_sound (Str (G->ad_SOUND_LASER_FIRE));
	// precache_sound (ad_SOUND_LASER_HIT);
	bi::precache_sound (Str (G->ad_SOUND_LASER_HIT));
	// precache_model (ad_MODEL_PROJ_PLASMA);
	bi::precache_model (Str (G->ad_MODEL_PROJ_PLASMA));
	// precache_sound ("seeker/range_plasma.wav");
	bi::precache_sound (qstr::seeker_range_plasma_wav);
	// precache_sound (ad_SOUND_PLASMA_FIRE);
	bi::precache_sound (Str (G->ad_SOUND_PLASMA_FIRE));
	// precache_sound (ad_SOUND_PLASMA_HIT);
	bi::precache_sound (Str (G->ad_SOUND_PLASMA_HIT));
	// precache_sound ("seeker/melee1.wav");
	bi::precache_sound (qstr::seeker_melee1_wav);
	// precache_sound ("seeker/punch1.wav");
	bi::precache_sound (qstr::seeker_punch1_wav);
	// self.noise2 = "progs/misc_spark.mdl";
	self.set (&qfields::noise2, qstr::progs_misc_spark_mdl);
	// self.noise3 = "misc/spark.wav";
	self.set (&qfields::noise3, qstr::misc_spark_wav);
	// precache_model (self.noise2);
	bi::precache_model (self->noise2);
	// precache_sound (self.noise3);
	bi::precache_sound (self->noise3);
	// self.ad_sight_sound = "seeker/sight1.wav";
	self.set (&qfields::ad_sight_sound, qstr::seeker_sight1_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// if (self.state < ad_SEEKER_ARMS_LEFT || self.state > ad_SEEKER_ARMS_RIGHT)
	if (self->state < G->TRUE_ || self->state > G->VR_ATT_DAGGER_)
	{
		// self.state = ad_SEEKER_ARMS_BOTH; // Both arms are active
		self.set (&qfields::state, 0.0f);
	}
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_GIANT;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->FL_CLIENT_);
	}
	// if (self.health < 1) {
	if (self->health < 1.0f)
	{
		// if (self.state == ad_SEEKER_ARMS_BOTH) self.health = 500;
		if (self->state == G->cVR_OffHand)
		{
			self.set (&qfields::health, 500.0f);
			// else self.health = 400;
		}
		else
		{
			self.set (&qfields::health, 400.0f);
			// self.ad_gibhealth = ad_MON_NEVERGIB;  // Cannot be gibbed by weapons
		}
	}
	self.set (&qfields::ad_gibhealth, G->ad_MON_NEVERGIB);
	// self.ad_gibbed = ad_FALSE;    // Starts in one piece
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 400;    // takes alot to pain
	self.set (&qfields::ad_pain_flinch, 400.0f);
	// self.ad_pain_timeout = 2;    // High pain threshold
	self.set (&qfields::ad_pain_timeout, 2.0f);
	// self.ad_blockudeath = ad_TRUE;   // no humanoid death sound
	self.set (&qfields::ad_blockudeath, G->TRUE_);
	// self.ad_pain_longanim = ad_FALSE;   // cannot be chopped with shadow axe
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// if (self.ad_death_dmg < 1) self.ad_death_dmg = ad_DAMAGE_SEEKER;
	if (self->ad_death_dmg < 1.0f)
	{
		self.set (&qfields::ad_death_dmg, G->MG3_BASE_HEALTH_);
	}
	// self.ad_bouncegrenade = ad_TRUE;   // Grenades bounce
	self.set (&qfields::ad_bouncegrenade, G->TRUE_);
	// self.ad_bleedcolour = ad_MON_BCOLOR_WHITE; // Grey dust
	self.set (&qfields::ad_bleedcolour, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_poisonous = ad_FALSE;    // Robots are not poisonous
	self.set (&qfields::ad_poisonous, 0.0f);
	// self.ad_deathstring = " was destroyed by a Seeker\n";
	self.set (&qfields::ad_deathstring, qstr::was_destroyed_by_a_seeker_nl);
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = 0.5; self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_rockets, 0.5f);
	self.set (&qfields::ad_resist_cells, 0.0f);
	// self.ad_stepc1 = "seeker/footstep1.wav";
	self.set (&qfields::ad_stepc1, qstr::seeker_footstep1_wav);
	// self.ad_stepc2 = "seeker/footstep2.wav";
	self.set (&qfields::ad_stepc2, qstr::seeker_footstep2_wav);
	// self.ad_stepc3 = "seeker/footstep1.wav";
	self.set (&qfields::ad_stepc3, qstr::seeker_footstep1_wav);
	// self.ad_stepc4 = "seeker/footstep2.wav";
	self.set (&qfields::ad_stepc4, qstr::seeker_footstep2_wav);
	// self.ad_stepc5 = "seeker/footstep3.wav";
	self.set (&qfields::ad_stepc5, qstr::seeker_footstep3_wav);
	// precache_sound (self.ad_stepc1);
	bi::precache_sound (self->ad_stepc1);
	// precache_sound (self.ad_stepc2);
	bi::precache_sound (self->ad_stepc2);
	// precache_sound (self.ad_stepc3);
	bi::precache_sound (self->ad_stepc3);
	// precache_sound (self.ad_stepc4);
	bi::precache_sound (self->ad_stepc4);
	// precache_sound (self.ad_stepc5);
	bi::precache_sound (self->ad_stepc5);
	// self.ad_steptype = ad_FS_TYPECUSTOM;
	self.set (&qfields::ad_steptype, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// if (self.spawnflags & ad_MON_SEEK_SHIELD) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.ad_reflectaxe = ad_TRUE;   // Prevent axe damage
		self.set (&qfields::ad_reflectaxe, G->TRUE_);
		// self.ad_th_stand = ad_seek_shield; // Setup Shield
		self.set (&qfields::ad_th_stand, G->ad_seek_shield);
		// self.ad_think1 = ad_seek_wakeup;  // Wakeup function when triggered
		self.set (&qfields::ad_think1, G->ad_seek_wakeup);
		// else {
		// self.ad_th_stand = ad_seek_stand;
	}
	else
	{
		self.set (&qfields::ad_th_stand, G->ad_seek_stand);
		// self.ad_th_walk = ad_seek_walk;
		self.set (&qfields::ad_th_walk, G->ad_seek_walk);
		// self.ad_th_run = ad_seek_run;
		self.set (&qfields::ad_th_run, G->ad_seek_run);
		// self.ad_th_melee = ad_seek_melee1; // Punch attack
		self.set (&qfields::ad_th_melee, G->ad_seek_melee1);
		// self.ad_th_missile = ad_seek_fire; // Rockets incoming!
		self.set (&qfields::ad_th_missile, G->ad_seek_fire);
		// self.ad_th_pain = ad_seek_pain;
		self.set (&qfields::ad_th_pain, G->ad_seek_pain);
		// self.ad_th_die = ad_seek_die;
		self.set (&qfields::ad_th_die, G->ad_seek_die);
		// self.ad_th_checkattack = ad_SeekerCheckAttack;
	}
	self.set (&qfields::ad_th_checkattack, G->ad_SeekerCheckAttack);
	// self.ad_classtype = ad_CT_MONSEEKER;
	self.set (&qfields::ad_classtype, G->ad_CT_MONSEEKER);
	// self.ad_classgroup = ad_CG_ROBOT;
	self.set (&qfields::ad_classgroup, G->ad_CG_ROBOT);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}

// ad/ad_mon_seeker.qc:816
void ad_monster_juggernaut ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_juggernaut);
	// void() ad_monster_juggernaut = { ad_monster_seeker(); };
	qc::ad_monster_seeker ();
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_seek_sparks_fade1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_seek_sparks_fade1 (game::self ());
	QCPP_DONEG ();
}
void ad_seek_sparks_fade2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_seek_sparks_fade2 (game::self ());
	QCPP_DONEG ();
}
void ad_seek_sparks_fade3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_seek_sparks_fade3 (game::self ());
	QCPP_DONEG ();
}
void ad_seek_sparks_fade4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_seek_sparks_fade4 (game::self ());
	QCPP_DONEG ();
}
void ad_seek_spark ()
{
	float* const qg = qcvm->globals;
	qc::ad_seek_spark (game::self ());
	QCPP_DONEG ();
}
void ad_seek_create_attachment ()
{
	float* const qg = qcvm->globals;
	qc::ad_seek_create_attachment (game::self ());
	QCPP_DONEG ();
}
void ad_seek_finish_attachment ()
{
	float* const qg = qcvm->globals;
	qc::ad_seek_finish_attachment (game::self ());
	QCPP_DONEG ();
}
void ad_seek_remove_attachment ()
{
	float* const qg = qcvm->globals;
	qc::ad_seek_remove_attachment (game::self ());
	QCPP_DONEG ();
}
void ad_seek_setup_attachment ()
{
	float* const qg = qcvm->globals;
	qc::ad_seek_setup_attachment (game::self ());
	QCPP_DONEG ();
}
void ad_seek_update_attachment ()
{
	float* const qg = qcvm->globals;
	qc::ad_seek_update_attachment (game::self ());
	QCPP_DONEG ();
}
void ad_seek_standframe ()
{
	float* const qg = qcvm->globals;
	qc::ad_seek_standframe ();
	QCPP_DONEG ();
}
void ad_seek_stand ()
{
	float* const qg = qcvm->globals;
	qc::ad_seek_stand ();
	QCPP_DONEG ();
}
void ad_seek_walkframe ()
{
	float* const qg = qcvm->globals;
	qc::ad_seek_walkframe ();
	QCPP_DONEG ();
}
void ad_seek_walk ()
{
	float* const qg = qcvm->globals;
	qc::ad_seek_walk ();
	QCPP_DONEG ();
}
void ad_seek_run ()
{
	float* const qg = qcvm->globals;
	qc::ad_seek_run ();
	QCPP_DONEG ();
}
void ad_seek_punch ()
{
	float* const qg = qcvm->globals;
	qc::ad_seek_punch ();
	QCPP_DONEG ();
}
void ad_seek_melee1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_seek_melee1 (game::self ());
	QCPP_DONEG ();
}
void ad_seek_melee2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_seek_melee2 (game::self ());
	QCPP_DONEG ();
}
void ad_seek_melee3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_seek_melee3 (game::self ());
	QCPP_DONEG ();
}
void ad_seek_melee4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_seek_melee4 (game::self ());
	QCPP_DONEG ();
}
void ad_seek_melee5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_seek_melee5 (game::self ());
	QCPP_DONEG ();
}
void ad_seek_melee6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_seek_melee6 (game::self ());
	QCPP_DONEG ();
}
void ad_seek_melee7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_seek_melee7 ();
	QCPP_DONEG ();
}
void ad_seek_melee8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_seek_melee8 ();
	QCPP_DONEG ();
}
void ad_seek_melee9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_seek_melee9 ();
	QCPP_DONEG ();
}
void ad_seek_melee10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_seek_melee10 ();
	QCPP_DONEG ();
}
void ad_seek_attack ()
{
	float* const qg = qcvm->globals;
	qc::ad_seek_attack (game::self (), QV (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_seek_fireframe ()
{
	float* const qg = qcvm->globals;
	qc::ad_seek_fireframe (game::self ());
	QCPP_DONEG ();
}
void ad_seek_fire ()
{
	float* const qg = qcvm->globals;
	qc::ad_seek_fire (game::self ());
	QCPP_DONEG ();
}
void ad_seek_arm_explode ()
{
	float* const qg = qcvm->globals;
	qc::ad_seek_arm_explode (game::self ());
	QCPP_DONEG ();
}
void ad_seek_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_seek_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_seek_explode ()
{
	float* const qg = qcvm->globals;
	qc::ad_seek_explode ();
	QCPP_DONEG ();
}
void ad_seek_dieframe ()
{
	float* const qg = qcvm->globals;
	qc::ad_seek_dieframe (game::self ());
	QCPP_DONEG ();
}
void ad_seek_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_seek_die ();
	QCPP_DONEG ();
}
void ad_seek_shield ()
{
	float* const qg = qcvm->globals;
	qc::ad_seek_shield ();
	QCPP_DONEG ();
}
void ad_seek_wakeup ()
{
	float* const qg = qcvm->globals;
	qc::ad_seek_wakeup ();
	QCPP_DONEG ();
}
void ad_monster_seeker ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_seeker ();
	QCPP_DONEG ();
}
void ad_monster_juggernaut ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_juggernaut ();
	QCPP_DONEG ();
}
} // namespace qct
