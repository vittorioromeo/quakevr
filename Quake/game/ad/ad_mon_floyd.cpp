// ad_mon_floyd.cpp -- the game code of QuakeC's ad/ad_mon_floyd.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_floyd.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_floyd.h"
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
constexpr int frame = 30;
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_floyd_sleep = 15323;
constexpr int ad_floyd_standframe = 15324;
constexpr int ad_floyd_stand1 = 15325;
constexpr int ad_floyd_walkframe = 15326;
constexpr int ad_floyd_walk1 = 15327;
constexpr int ad_floyd_runframe = 15328;
constexpr int ad_floyd_run1 = 15329;
constexpr int ad_floyd_run5 = 15330;
constexpr int ad_floyd_fire = 15331;
constexpr int ad_floyd_ready1 = 15332;
constexpr int ad_floyd_ready2 = 15333;
constexpr int ad_floyd_ready3 = 15334;
constexpr int ad_floyd_ready4 = 15335;
constexpr int ad_floyd_attack1 = 15336;
constexpr int ad_floyd_attack2 = 15337;
constexpr int ad_floyd_attack3 = 15338;
constexpr int ad_floyd_attack4 = 15339;
constexpr int ad_floyd_attack5 = 15340;
constexpr int ad_floyd_attack6 = 15341;
constexpr int ad_floyd_attack7 = 15342;
constexpr int ad_floyd_attack8 = 15343;
constexpr int ad_floyd_attack9 = 15344;
constexpr int ad_floyd_paina1 = 15345;
constexpr int ad_floyd_paina2 = 15346;
constexpr int ad_floyd_paina3 = 15347;
constexpr int ad_floyd_paina4 = 15348;
constexpr int ad_floyd_paina5 = 15349;
constexpr int ad_floyd_paina6 = 15350;
constexpr int ad_floyd_painb1 = 15351;
constexpr int ad_floyd_painb2 = 15352;
constexpr int ad_floyd_painb3 = 15353;
constexpr int ad_floyd_painb4 = 15354;
constexpr int ad_floyd_painb5 = 15355;
constexpr int ad_floyd_painb6 = 15356;
constexpr int ad_floyd_painb7 = 15357;
constexpr int ad_floyd_painb8 = 15358;
constexpr int ad_floyd_painb9 = 15359;
constexpr int ad_floyd_painb10 = 15360;
constexpr int ad_floyd_painc1 = 15361;
constexpr int ad_floyd_painc2 = 15362;
constexpr int ad_floyd_painc3 = 15363;
constexpr int ad_floyd_painc4 = 15364;
constexpr int ad_floyd_painc5 = 15365;
constexpr int ad_floyd_painc6 = 15366;
constexpr int ad_floyd_painc7 = 15367;
constexpr int ad_floyd_painc8 = 15368;
constexpr int ad_floyd_painc9 = 15369;
constexpr int ad_floyd_painc10 = 15370;
constexpr int ad_floyd_painc11 = 15371;
constexpr int ad_floyd_painc12 = 15372;
constexpr int ad_floyd_painc13 = 15373;
constexpr int ad_floyd_painc14 = 15374;
constexpr int ad_floyd_pain = 15375;
constexpr int ad_floyd_explode = 15376;
constexpr int ad_floyd_death2 = 15377;
constexpr int ad_floyd_death3 = 15378;
constexpr int ad_floyd_death4 = 15379;
constexpr int ad_floyd_death5 = 15380;
constexpr int ad_floyd_death6 = 15381;
constexpr int ad_floyd_death7 = 15382;
constexpr int ad_floyd_death8 = 15383;
constexpr int ad_floyd_death9 = 15384;
constexpr int ad_floyd_death10 = 15385;
constexpr int ad_floyd_death11 = 15386;
constexpr int ad_floyd_death12 = 15387;
constexpr int ad_floyd_death13 = 15388;
constexpr int ad_floyd_death14 = 15389;
constexpr int ad_floyd_death15 = 15390;
constexpr int ad_floyd_die = 15391;
constexpr int ad_floyd_default_state = 15392;
constexpr int ad_floyd_awake = 15393;
constexpr int ad_floyd_painawake = 15394;
constexpr int ad_floyd_roll = 15395;
constexpr int ad_test_moos_angle = 15396;
constexpr int ad_get_floyd_mins = 15397;
constexpr int ad_get_floyd_maxs = 15398;
constexpr int ad_monster_floyd = 15399;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm floyd_death_wav {69040}; // "floyd/death.wav"
constexpr game::StrImm floyd_fire_wav {69030}; // "floyd/fire.wav"
constexpr game::StrImm floyd_idle_wav {69039}; // "floyd/idle.wav"
constexpr game::StrImm floyd_pain_wav {69042}; // "floyd/pain.wav"
constexpr game::StrImm floyd_sight_wav {69043}; // "floyd/sight.wav"
constexpr game::StrImm progs_gib_floyd1_mdl {69036}; // "progs/gib_floyd1.mdl"
constexpr game::StrImm progs_gib_metal1_mdl {69037}; // "progs/gib_metal1.mdl"
constexpr game::StrImm progs_gib_metal3_mdl {69038}; // "progs/gib_metal3.mdl"
constexpr game::StrImm progs_h_floyd_mdl {69035}; // "progs/h_floyd.mdl"
constexpr game::StrImm progs_mon_floyd_mdl {69034}; // "progs/mon_floyd.mdl"
constexpr game::StrImm seeker_explode_major_wav {69041}; // "seeker/explode_major.wav"
constexpr game::StrImm was_made_obsolete_by_an_automaton {69044}; // " was made obsolete by an Automaton\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_floyd.qc:44
void ad_floyd_standframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_standframe);
	// if (self.health < 0) return;
	if (E (G->self)->health < 0.0f)
	{
		return;
	}
	// self.frame = $idle1;
	game::self ().set (&qfields::frame, 1.0f);
	// if (self.ad_walkframe == 0) ad_monster_idle_sound();
	if (E (G->self)->ad_walkframe == 0.0f)
	{
		qc::ad_monster_idle_sound (game::self ());
	}
	// self.ad_walkframe = self.ad_walkframe + 1;
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 9) self.ad_walkframe = 0;
	if (E (G->self)->ad_walkframe > 9.0f)
	{
		game::self ().set (&qfields::ad_walkframe, 0.0f);
	}
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_floyd_standframe;
	game::self ().set (&qfields::think, G->ad_floyd_standframe);
	// ad_ai_stand();
	qc::ad_ai_stand ();
	// };
}

// ad/ad_mon_floyd.qc:70
void ad_floyd_walkframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_walkframe);
	// if (self.health < 0) return;
	if (E (G->self)->health < 0.0f)
	{
		return;
	}
	// self.frame = $walk1 + self.ad_walkframe;
	game::self ().set (&qfields::frame, 2.0f + E (G->self)->ad_walkframe);
	// if (self.ad_walkframe == 0) ad_monster_idle_sound();
	switch (qcpp_case (E (G->self)->ad_walkframe))
	{
		case 0:
			qc::ad_monster_idle_sound (game::self ());
			// else if (self.ad_walkframe == 3) ad_monster_footstep(ad_FALSE);
			break;
		case 3:
			qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
			// else if (self.ad_walkframe == 11) ad_monster_footstep(ad_FALSE);
			break;
		case 11:
			qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
			break;
	}
	// self.ad_walkframe = self.ad_walkframe + 1;
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 15) self.ad_walkframe = 0;
	if (E (G->self)->ad_walkframe > 15.0f)
	{
		game::self ().set (&qfields::ad_walkframe, 0.0f);
	}
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_floyd_walkframe;
	game::self ().set (&qfields::think, G->ad_floyd_walkframe);
	// ad_ai_walk(1.875);
	qc::ad_ai_walk (1.875f);
	// };
}

// ad/ad_mon_floyd.qc:98
void ad_floyd_runframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_runframe);
	// if (self.health < 0) return;
	if (E (G->self)->health < 0.0f)
	{
		return;
	}
	// self.frame = $run1 + self.ad_walkframe;
	game::self ().set (&qfields::frame, 18.0f + E (G->self)->ad_walkframe);
	// if (self.ad_walkframe == 0) ad_monster_idle_sound();
	switch (qcpp_case (E (G->self)->ad_walkframe))
	{
		case 0:
			qc::ad_monster_idle_sound (game::self ());
			// else if (self.ad_walkframe == 1) ad_monster_footstep(ad_FALSE);
			break;
		case 1:
			qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
			// else if (self.ad_walkframe == 5) ad_monster_footstep(ad_FALSE);
			break;
		case 5:
			qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
			break;
	}
	// self.ad_walkframe = self.ad_walkframe + 1;
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 7) self.ad_walkframe = 0;
	if (E (G->self)->ad_walkframe > 7.0f)
	{
		game::self ().set (&qfields::ad_walkframe, 0.0f);
	}
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_floyd_runframe;
	game::self ().set (&qfields::think, G->ad_floyd_runframe);
	// ad_ai_run(3.75);
	qc::ad_ai_run (3.75f);
	// };
}

// ad/ad_mon_floyd.qc:129
void ad_floyd_fire (Ent self, float ad_muzzle)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_fire);
	glm::vec3 ad_org, ad_targ_org, ad_dir, ad_muzoff, v0;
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
	// self.ad_attack_speed = ad_SPEED_FLOYDBOLT + (ad_skill * ad_SPEED_FLOYDSKILL);
	self.set (&qfields::ad_attack_speed, G->VR_SHOVE_FRICTION_ + (G->ad_skill * G->MIN_CHARMER_DISTANCE_));
	// sound (self, ad_CHAN_WEAPON, "floyd/fire.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::floyd_fire_wav, 1.0f, G->TRUE_);
	// ad_muzoff = '0 0 0'; ad_muzoff_y = ad_muzzle;
	ad_muzoff = glm::vec3 (0.0f, 0.0f, 0.0f);
	ad_muzoff.y = ad_muzzle;
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset + ad_muzoff);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset + ad_muzoff);
	// if (self.enemy.flags & ad_FL_CLIENT) ad_targ_org = self.enemy.origin - '0 0 20';
	if ((float)((int)E (self->enemy)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		ad_targ_org = E (self->enemy)->origin - glm::vec3 (0.0f, 0.0f, 20.0f);
		// else ad_targ_org = self.enemy.origin - self.enemy.view_ofs;
	}
	else
	{
		v0 = E (self->enemy)->origin;
		ad_targ_org = v0 - E (self->enemy)->view_ofs;
		// ad_dir = normalize(ad_targ_org - self.origin);
	}
	ad_dir = qbi::normalize (ad_targ_org - self->origin);
	// ad_launch_plasma(ad_org, ad_dir, ad_CT_MONFLOYD, self.ad_attack_speed);
	qc::ad_launch_plasma (self, ad_org, ad_dir, G->ad_CT_MONFLOYD, self->ad_attack_speed);
	// };
}

// ad/ad_mon_floyd.qc:157
static void ad_floyd_ready4_act (Ent self)
{
	QCPP_VM ();
	// void() ad_floyd_ready4 =[$run4, ad_floyd_attack1] {
	float t0;
	// ad_ai_face();
	qc::ad_ai_face (self);
	// if (ad_visblocked_wide(self.enemy, self.ad_attack_offset, '0 0 0'))
	t0 = qc::ad_visblocked_wide (self, self->enemy, self->ad_attack_offset, glm::vec3 (0.0f, 0.0f, 0.0f)) != 0.0f;
	if (QI (t0))
	{
		// self.think = ad_floyd_run5;
		self.set (&qfields::think, G->ad_floyd_run5);
	}
	// };
}

// ad/ad_mon_floyd.qc:217
void ad_floyd_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_pain);
	float t0;
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
		// if (self.spawnflags & ad_MON_FLOYDROLL) return;
		if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			return;
		}
		// if (self.ad_meleeattack) {
		if (self->ad_meleeattack != 0.0f)
		{
			// self.ad_meleeattack = ad_FALSE;
			self.set (&qfields::ad_meleeattack, 0.0f);
			// self.ad_pain_finished = time + 1;
			self.set (&qfields::ad_pain_finished, G->time + 1.0f);
			// };
			return;
		}
		// if (self.ad_pain_check == 1 || self.ad_pain_check == 2) {
		t0 = self->ad_pain_check == 1.0f;
		if (!QI (t0))
		{
			t1 = QI (self->ad_pain_check == 2.0f);
		}
		if (t0 || QF (t1))
		{
			// self.lip = ad_anglemod(self.angles_y - self.ideal_yaw);
			t1 = QI (self->ideal_yaw);
			self.set (&qfields::lip, qc::ad_anglemod (self->angles.y - QF (t1)));
			// if (self.lip > 90 && self.lip < 270) {
			t0 = self->lip > 90.0f;
			if (QI (t0))
			{
				t1 = QI (self->lip < 270.0f);
			}
			if (t0 && QF (t1))
			{
				// ad_floyd_painc1 ();
				game::playFrame (G->ad_floyd_painc1);
				// self.ad_pain_finished = time + 2;
				self.set (&qfields::ad_pain_finished, G->time + 2.0f);
				// };
				return;
			}
			// else if (random() < 0.4) {
			t0 = qbi::random () < 0.400000006f;
			if (QI (t0))
			{
				// ad_floyd_paina1 ();
				game::playFrame (G->ad_floyd_paina1);
				// self.ad_pain_finished = time + 1;
				self.set (&qfields::ad_pain_finished, G->time + 1.0f);
				// };
				return;
			}
			// ad_floyd_painb1 ();
			game::playFrame (G->ad_floyd_painb1);
			// self.ad_pain_finished = time + 2;
			self.set (&qfields::ad_pain_finished, G->time + 2.0f);
		}
		// };
	}
}

// ad/ad_mon_floyd.qc:258
void ad_floyd_explode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_explode);
	int t0;
	// ad_entity_hide (self);
	qc::ad_entity_hide (G->self);
	// self.max_health = ad_MON_GIBFOUNTAIN;
	game::self ().set (&qfields::max_health, G->CONTENT_WATER_);
	// self.health = -100;
	game::self ().set (&qfields::health, -100.0f);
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
	// ad_SpawnExplosion(ad_EXPLODE_BIG, self.origin, self.ad_death_sound2);
	qc::ad_SpawnExplosion (G->QVR_HS_LEFT_SHOULDER_HOLSTER_,
	                       E (G->self)->origin,
	                       Str (QI (E (G->self)->ad_death_sound2.bits ())));
	// ad_SpawnProjectileSmoke(self.origin, 200, 250, 100);
	qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 200.0f, 250.0f, 100.0f);
	// ad_SpawnProjectileSmoke(self.origin, 200, 250, 100);
	qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 200.0f, 250.0f, 100.0f);
	// if (self.ad_gibbed) ad_ThrowGib(25, 1);
	if (E (G->self)->ad_gibbed != 0.0f)
	{
		qc::ad_ThrowGib (game::self (), 25.0f, 1.0f);
	}
	// self.ad_gibtype = ad_GIBTYPE_METAL;
	game::self ().set (&qfields::ad_gibtype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_ThrowGib(11, 2 + rint(random()*2));
	t0 = QI (2.0f + qbi::rint (qbi::random () * 2.0f));
	qc::ad_ThrowGib (game::self (), 11.0f, QF (t0));
	// ad_ThrowGib(12, 4 + rint(random()*2));
	t0 = QI (4.0f + qbi::rint (qbi::random () * 2.0f));
	qc::ad_ThrowGib (game::self (), 12.0f, QF (t0));
	// ad_ThrowGib(13, 4 + rint(random()*2));
	t0 = QI (4.0f + qbi::rint (qbi::random () * 2.0f));
	qc::ad_ThrowGib (game::self (), 13.0f, QF (t0));
	// };
}

// ad/ad_mon_floyd.qc:307
void ad_floyd_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_die);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// if (self.spawnflags & ad_MON_FLOYDROLL) ad_floyd_explode();
	if ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		qc::ad_floyd_explode ();
		// };
		return;
	}
	// if ( self.health < -35 || self.ad_gibondeath) self.ad_gibbed = ad_TRUE;
	if ((E (G->self)->health < -35.0f) || E (G->self)->ad_gibondeath)
	{
		game::self ().set (&qfields::ad_gibbed, G->TRUE_);
	}
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, Str (QI (E (G->self)->ad_death_sound.bits ())), 1.0f, G->TRUE_);
		// ad_floyd_death2 ();
		game::playFrame (G->ad_floyd_death2);
		// };
		return;
	}
	// else ad_floyd_explode();
	qc::ad_floyd_explode ();
	// };
}

// ad/ad_mon_floyd.qc:331
void ad_floyd_default_state (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_default_state);
	// self.ad_pain_timeout = 1.5;
	self.set (&qfields::ad_pain_timeout, 1.5f);
	// self.ad_pain_flinch = 150;
	self.set (&qfields::ad_pain_flinch, 150.0f);
	// self.ad_th_stand = ad_floyd_stand1;
	self.set (&qfields::ad_th_stand, G->ad_floyd_stand1);
	// self.ad_th_walk = ad_floyd_walk1;
	self.set (&qfields::ad_th_walk, G->ad_floyd_walk1);
	// self.ad_th_run = ad_floyd_run1;
	self.set (&qfields::ad_th_run, G->ad_floyd_run1);
	// self.ad_th_missile = ad_floyd_ready1;
	self.set (&qfields::ad_th_missile, G->ad_floyd_ready1);
	// self.ad_th_pain = ad_floyd_pain;
	self.set (&qfields::ad_th_pain, G->ad_floyd_pain);
	// };
}

// ad/ad_mon_floyd.qc:346
void ad_floyd_awake (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_awake);
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// ad_floyd_default_state(); // Restore default monster states
	qc::ad_floyd_default_state (self);
	// self.skin = 0;   // Default (light on) skin
	self.set (&qfields::skin, 0.0f);
	// self.think = self.ad_th_stand;  // Default is idle/stand
	self.set (&qfields::think, self->ad_th_stand);
	// self.nextthink = time + 0.1; // Next frame
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// ad_monster_targets();  // Find target (angry/path_corner)
	qc::ad_monster_targets (self);
	// };
}

// ad/ad_mon_floyd.qc:359
void ad_floyd_painawake (Ent self, Ent, Ent ad_attacker, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_painawake);
	// if (ad_attacker.ad_classgroup == ad_CG_ROBOT) return;
	if (E (ad_attacker)->ad_classgroup == G->ad_CG_ROBOT)
	{
		return;
	}
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// ad_floyd_default_state(); // Restore default monster states
	qc::ad_floyd_default_state (self);
	// self.skin = 0;   // Default (light on) skin
	self.set (&qfields::skin, 0.0f);
	// self.enemy = ad_attacker; // Attack the inflictor of pain
	self.set (&qfields::enemy, ad_attacker);
	// self.think = ad_FoundTarget;  // Find the pain attacker
	self.set (&qfields::think, G->ad_FoundTarget);
	// self.nextthink = time + 0.1; // Next frame
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.ad_pain_finished = time + 2; // no more pain for a while
	self.set (&qfields::ad_pain_finished, G->time + 2.0f);
	// };
}

// ad/ad_mon_floyd.qc:375
void ad_floyd_roll (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_roll);
	float t0;
	int t1;
	// self.frame = self.frame + 1;
	t1 = QCPP_ADDRESS (self, fld::frame, 565565);
	QCPP_STOREP (t1, QI (self->frame + 1.0f));
	// if (self.frame > $death15 || self.frame < $death10) {
	t0 = self->frame > 79.0f;
	if (!QI (t0))
	{
		t1 = QI (self->frame < 74.0f);
	}
	if (t0 || QF (t1))
	{
		// self.frame = $death10;
		self.set (&qfields::frame, 74.0f);
		// ad_monster_idle_sound();
		qc::ad_monster_idle_sound (self);
	}
	// self.think = ad_floyd_roll;
	self.set (&qfields::think, G->ad_floyd_roll);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_floyd.qc:393
glm::vec3 ad_test_moos_angle (glm::vec3 ad_testmoos, float ad_testang, float ad_testradius, float ad_minmax)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_test_moos_angle);
	glm::vec3 ad_testangs, ad_floyd_moos;
	// ad_floyd_moos = ad_testmoos;
	ad_floyd_moos = ad_testmoos;
	// ad_testangs = '0 0 0';
	ad_testangs = glm::vec3 (0.0f, 0.0f, 0.0f);
	// ad_testangs_y = ad_testang;
	ad_testangs.y = ad_testang;
	// makevectors(ad_testangs);
	bi::makevectors (ad_testangs);
	// v_forward_y = v_forward_y * ad_testradius;
	G->v_forward.y = G->v_forward.y * ad_testradius;
	// v_forward_x = v_forward_x * ad_testradius;
	G->v_forward.x = G->v_forward.x * ad_testradius;
	// if (ad_minmax == 1) //1 for maxes, 0 for mins
	if (ad_minmax == 1.0f)
	{
		// if (v_forward_y > ad_floyd_moos_y) ad_floyd_moos_y = v_forward_y;
		if (G->v_forward.y > ad_floyd_moos.y)
		{
			ad_floyd_moos.y = G->v_forward.y;
		}
		// if (v_forward_x > ad_floyd_moos_x) ad_floyd_moos_x = v_forward_x;
		if (!(G->v_forward.x > ad_floyd_moos.x))
		{
			return ad_floyd_moos;
		}
		ad_floyd_moos.x = G->v_forward.x;
		// return ad_floyd_moos;
		return ad_floyd_moos;
	}
	// if (v_forward_y < ad_floyd_moos_y) ad_floyd_moos_y = v_forward_y;
	if (G->v_forward.y < ad_floyd_moos.y)
	{
		ad_floyd_moos.y = G->v_forward.y;
	}
	// if (v_forward_x < ad_floyd_moos_x) ad_floyd_moos_x = v_forward_x;
	if (G->v_forward.x < ad_floyd_moos.x)
	{
		ad_floyd_moos.x = G->v_forward.x;
	}
	// return ad_floyd_moos;
	return ad_floyd_moos;
}

// ad/ad_mon_floyd.qc:414
glm::vec3 ad_get_floyd_mins (Ent ad_floyd)
{
	const FnFrame frame (fnum::ad_get_floyd_mins);
	float ad_feetyaw;
	glm::vec3 ad_floyd_mins;
	// ad_floyd_mins = '0 0 -24';
	ad_floyd_mins = glm::vec3 (0.0f, 0.0f, -24.0f);
	// ad_feetyaw = ad_anglemod(ad_floyd.angles_y);
	ad_feetyaw = qc::ad_anglemod (E (ad_floyd)->angles.y);
	// ad_floyd_mins = ad_test_moos_angle(ad_floyd_mins, ad_feetyaw + 17.4, 38, 0);  //foot
	ad_floyd_mins = qc::ad_test_moos_angle (ad_floyd_mins, ad_feetyaw + 17.3999996f, 38.0f, 0.0f);
	// ad_floyd_mins = ad_test_moos_angle(ad_floyd_mins, ad_feetyaw + 180 - 17.4, 38, 0); //shoulder
	ad_floyd_mins = qc::ad_test_moos_angle (ad_floyd_mins, (ad_feetyaw + 180.0f) - 17.3999996f, 38.0f, 0.0f);
	// ad_floyd_mins = ad_test_moos_angle(ad_floyd_mins, ad_feetyaw + 180, 40, 0);   //head
	ad_floyd_mins = qc::ad_test_moos_angle (ad_floyd_mins, ad_feetyaw + 180.0f, 40.0f, 0.0f);
	// ad_floyd_mins = ad_test_moos_angle(ad_floyd_mins, ad_feetyaw + 180 + 17.4, 38, 0); //shoulder
	ad_floyd_mins = qc::ad_test_moos_angle (ad_floyd_mins, (ad_feetyaw + 180.0f) + 17.3999996f, 38.0f, 0.0f);
	// ad_floyd_mins = ad_test_moos_angle(ad_floyd_mins, ad_feetyaw + 360 - 17.4, 38, 0); //foot
	ad_floyd_mins = qc::ad_test_moos_angle (ad_floyd_mins, (ad_feetyaw + 360.0f) - 17.3999996f, 38.0f, 0.0f);
	// return ad_floyd_mins;
	return ad_floyd_mins;
}

// ad/ad_mon_floyd.qc:433
glm::vec3 ad_get_floyd_maxs (Ent ad_floyd)
{
	const FnFrame frame (fnum::ad_get_floyd_maxs);
	float ad_feetyaw;
	glm::vec3 ad_floyd_maxs;
	// ad_floyd_maxs = '0 0 12';
	ad_floyd_maxs = glm::vec3 (0.0f, 0.0f, 12.0f);
	// ad_feetyaw = ad_anglemod(ad_floyd.angles_y);
	ad_feetyaw = qc::ad_anglemod (E (ad_floyd)->angles.y);
	// ad_floyd_maxs = ad_test_moos_angle(ad_floyd_maxs, ad_feetyaw + 17.4, 38, 1);   //foot
	ad_floyd_maxs = qc::ad_test_moos_angle (ad_floyd_maxs, ad_feetyaw + 17.3999996f, 38.0f, 1.0f);
	// ad_floyd_maxs = ad_test_moos_angle(ad_floyd_maxs, ad_feetyaw + 180 - 17.4, 38, 1); //shoulder
	ad_floyd_maxs = qc::ad_test_moos_angle (ad_floyd_maxs, (ad_feetyaw + 180.0f) - 17.3999996f, 38.0f, 1.0f);
	// ad_floyd_maxs = ad_test_moos_angle(ad_floyd_maxs, ad_feetyaw + 180, 40, 1);   //head
	ad_floyd_maxs = qc::ad_test_moos_angle (ad_floyd_maxs, ad_feetyaw + 180.0f, 40.0f, 1.0f);
	// ad_floyd_maxs = ad_test_moos_angle(ad_floyd_maxs, ad_feetyaw + 180 + 17.4, 38, 1); //shoulder
	ad_floyd_maxs = qc::ad_test_moos_angle (ad_floyd_maxs, (ad_feetyaw + 180.0f) + 17.3999996f, 38.0f, 1.0f);
	// ad_floyd_maxs = ad_test_moos_angle(ad_floyd_maxs, ad_feetyaw + 360 - 17.4, 38, 1); //foot
	ad_floyd_maxs = qc::ad_test_moos_angle (ad_floyd_maxs, (ad_feetyaw + 360.0f) - 17.3999996f, 38.0f, 1.0f);
	// return ad_floyd_maxs;
	return ad_floyd_maxs;
}

// ad/ad_mon_floyd.qc:454
void ad_monster_floyd ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_floyd);
	const Ent self = game::self ();
	glm::vec3 v0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (self.mdl == "") self.mdl = "progs/mon_floyd.mdl";   // Dusty the bin
	if (QCPP_SEQ (self->mdl, qstr::empty))
	{
		self.set (&qfields::mdl, qstr::progs_mon_floyd_mdl);
	}
	// if (self.ad_headmdl == "") self.ad_headmdl = "progs/h_floyd.mdl";  // Top part
	if (QCPP_SEQ (self->ad_headmdl, qstr::empty))
	{
		self.set (&qfields::ad_headmdl, qstr::progs_h_floyd_mdl);
	}
	// if (self.ad_gib1mdl == "") self.ad_gib1mdl = "progs/gib_floyd1.mdl"; // wreckage.mdl
	if (QCPP_SEQ (self->ad_gib1mdl, qstr::empty))
	{
		self.set (&qfields::ad_gib1mdl, qstr::progs_gib_floyd1_mdl);
	}
	// if (self.ad_gib2mdl == "") self.ad_gib2mdl = "progs/gib_metal1.mdl"; // Breakable metal
	if (QCPP_SEQ (self->ad_gib2mdl, qstr::empty))
	{
		self.set (&qfields::ad_gib2mdl, qstr::progs_gib_metal1_mdl);
	}
	// if (self.ad_gib3mdl == "") self.ad_gib3mdl = "progs/gib_metal3.mdl"; // Breakable metal
	if (QCPP_SEQ (self->ad_gib3mdl, qstr::empty))
	{
		self.set (&qfields::ad_gib3mdl, qstr::progs_gib_metal3_mdl);
	}
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (self->ad_headmdl);
	// precache_model (self.ad_gib1mdl);  // Large chunk of floyd metal
	bi::precache_model (self->ad_gib1mdl);
	// precache_model (self.ad_gib2mdl);  // Generic metal1_2
	bi::precache_model (self->ad_gib2mdl);
	// precache_model (self.ad_gib3mdl);  // Generic metal1_2
	bi::precache_model (self->ad_gib3mdl);
	// self.ad_idle_sound = "floyd/idle.wav";
	self.set (&qfields::ad_idle_sound, qstr::floyd_idle_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// precache_model (ad_MODEL_PROJ_LASERBLUE);
	bi::precache_model (Str (G->ad_MODEL_PROJ_LASERBLUE));
	// precache_sound("floyd/fire.wav");
	bi::precache_sound (qstr::floyd_fire_wav);
	// precache_sound (ad_SOUND_PLASMA_FIRE);
	bi::precache_sound (Str (G->ad_SOUND_PLASMA_FIRE));
	// precache_sound (ad_SOUND_PLASMA_HIT);
	bi::precache_sound (Str (G->ad_SOUND_PLASMA_HIT));
	// self.ad_death_sound = "floyd/death.wav";
	self.set (&qfields::ad_death_sound, qstr::floyd_death_wav);
	// self.ad_death_sound2 = "seeker/explode_major.wav";
	self.set (&qfields::ad_death_sound2, qstr::seeker_explode_major_wav);
	// precache_sound (self.ad_death_sound);
	bi::precache_sound (self->ad_death_sound);
	// precache_sound (self.ad_death_sound2);
	bi::precache_sound (self->ad_death_sound2);
	// self.ad_pain_sound = "floyd/pain.wav";
	self.set (&qfields::ad_pain_sound, qstr::floyd_pain_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// self.ad_sight_sound = "floyd/sight.wav";
	self.set (&qfields::ad_sight_sound, qstr::floyd_sight_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_XTALL;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	}
	// if (self.health < 1) {
	if (self->health < 1.0f)
	{
		// if (self.spawnflags & ad_MON_FLOYDROLL) self.health = 75;
		if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			self.set (&qfields::health, 75.0f);
			// else self.health = 175;
		}
		else
		{
			self.set (&qfields::health, 175.0f);
			// self.ad_gibhealth = ad_MON_NEVERGIB;  // Special explosion death
		}
	}
	self.set (&qfields::ad_gibhealth, G->ad_MON_NEVERGIB);
	// self.ad_gibbed = ad_FALSE;
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_steptype = ad_FS_TYPELARGE;  // Heavy robot feet
	self.set (&qfields::ad_steptype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.ad_pain_longanim = ad_FALSE;   // cannot be chopped with shadow axe
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// if (self.ad_death_dmg < 1) self.ad_death_dmg = ad_DAMAGE_FLOYD;
	if (self->ad_death_dmg < 1.0f)
	{
		self.set (&qfields::ad_death_dmg, G->MG3_BASE_HEALTH_);
	}
	// self.ad_blockudeath = ad_TRUE;   // no humanoid death sound
	self.set (&qfields::ad_blockudeath, G->TRUE_);
	// self.ad_poisonous = ad_FALSE;    // Robots are not poisonous
	self.set (&qfields::ad_poisonous, 0.0f);
	// self.ad_deathstring = " was made obsolete by an Automaton\n";
	self.set (&qfields::ad_deathstring, qstr::was_made_obsolete_by_an_automaton);
	// self.ad_no_liquiddmg = ad_TRUE;   // Immune to slime/lava
	self.set (&qfields::ad_no_liquiddmg, G->TRUE_);
	// self.ad_meleeattack = ad_TRUE;   // Always short pain first
	self.set (&qfields::ad_meleeattack, G->TRUE_);
	// self.ad_attack_offset = '24 0 30';  // Laser offset
	self.set (&qfields::ad_attack_offset, glm::vec3 (24.0f, 0.0f, 30.0f));
	// self.frame = 1;      // Frame 0 is special skin version
	self.set (&qfields::frame, 1.0f);
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_FloydCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_FloydCheckAttack);
	// self.ad_th_die = ad_floyd_die;
	self.set (&qfields::ad_th_die, G->ad_floyd_die);
	// self.ad_classtype = ad_CT_MONFLOYD;
	self.set (&qfields::ad_classtype, G->ad_CT_MONFLOYD);
	// self.ad_classgroup = ad_CG_ROBOT;
	self.set (&qfields::ad_classgroup, G->ad_CG_ROBOT);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, G->TRUE_);
	// if (self.spawnflags & ad_MON_FLOYDROLL) {
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (self.angles_y < 0) self.angles_y = rint(random()*359);
		if (self->angles.y < 0.0f)
		{
			F (OFS_RETURN) = qbi::rint (qbi::random () * 359.0f);
			QSETF (G->self, fld::angles_y, 565835, F (OFS_RETURN));
		}
		// setsize(self, ad_get_floyd_mins(self), ad_get_floyd_maxs(self));
		v0 = qc::ad_get_floyd_mins (G->self);
		QSETV (OFS_RETURN, qc::ad_get_floyd_maxs (G->self));
		bi::setsize (G->self, v0, QV (OFS_RETURN));
		// self.ad_bbmins = self.mins; self.ad_bbmaxs = self.maxs;
		self.set (&qfields::ad_bbmins, self->mins);
		self.set (&qfields::ad_bbmaxs, self->maxs);
		// self.ad_bboxtype = ad_BBOX_CUSTOM; // bbox override
		self.set (&qfields::ad_bboxtype, G->ad_BBOX_CUSTOM);
		// self.ad_classmove = ad_MON_MOVEFLY; // No drop to floor
		self.set (&qfields::ad_classmove, G->VR_ATT_DAGGER_);
		// self.ad_th_stand = ad_floyd_roll;
		self.set (&qfields::ad_th_stand, G->ad_floyd_roll);
		// self.ad_th_walk = ad_floyd_roll;
		self.set (&qfields::ad_th_walk, G->ad_floyd_roll);
		// self.ad_th_run = ad_floyd_roll;
		self.set (&qfields::ad_th_run, G->ad_floyd_roll);
		// self.ad_th_pain = ad_floyd_pain;
		self.set (&qfields::ad_th_pain, G->ad_floyd_pain);
		// self.ad_think1 = ad_floyd_roll;
		self.set (&qfields::ad_think1, G->ad_floyd_roll);
		// else if (self.spawnflags & ad_MON_FLOYDASLEEP) {
	}
	else if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.ad_th_stand = ad_floyd_sleep;
		self.set (&qfields::ad_th_stand, G->ad_floyd_sleep);
		// self.ad_th_walk = ad_floyd_sleep;
		self.set (&qfields::ad_th_walk, G->ad_floyd_sleep);
		// self.ad_th_run = ad_floyd_sleep;
		self.set (&qfields::ad_th_run, G->ad_floyd_sleep);
		// self.ad_th_missile = ad_floyd_sleep;
		self.set (&qfields::ad_th_missile, G->ad_floyd_sleep);
		// self.ad_th_pain = ad_floyd_painawake;
		self.set (&qfields::ad_th_pain, G->ad_floyd_painawake);
		// self.ad_think1 = ad_floyd_awake;
		self.set (&qfields::ad_think1, G->ad_floyd_awake);
		// self.ad_pain_finished = 0;  // Always wakeup on any pain
		self.set (&qfields::ad_pain_finished, 0.0f);
		// self.ad_pain_timeout = -1;  // Pain finished is never set
		self.set (&qfields::ad_pain_timeout, -1.0f);
		// self.ad_pain_flinch = -100; // Projectile shotguns are tricky
		self.set (&qfields::ad_pain_flinch, -100.0f);
		// self.ad_exactskin = 1;   // Lights off Skin
		self.set (&qfields::ad_exactskin, 1.0f);
		// else ad_floyd_default_state();
	}
	else
	{
		qc::ad_floyd_default_state (self);
		// ad_monster_start();
	}
	qc::ad_monster_start ();
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_floyd[] = {
	// ad/ad_mon_floyd.qc:40
	{fnum::ad_floyd_sleep, 1, fnum::ad_floyd_sleep}, // $idle1

	// ad/ad_mon_floyd.qc:64
	{fnum::ad_floyd_stand1, 1, fnum::ad_floyd_stand1, [] (Ent self) { self.set (&qfields::ad_walkframe, 0.0f); qc::ad_floyd_standframe (); }}, // $idle1

	// ad/ad_mon_floyd.qc:92
	{fnum::ad_floyd_walk1, 2, fnum::ad_floyd_walk1, [] (Ent self) { self.set (&qfields::ad_walkframe, 0.0f); qc::ad_floyd_walkframe (); }}, // $walk1

	// ad/ad_mon_floyd.qc:120
	{fnum::ad_floyd_run1, 18, fnum::ad_floyd_run1, [] (Ent self) { self.set (&qfields::ad_walkframe, 0.0f); qc::ad_floyd_runframe (); }}, // $run1
	{fnum::ad_floyd_run5, 22, fnum::ad_floyd_run5, [] (Ent self) { self.set (&qfields::ad_walkframe, 4.0f); qc::ad_floyd_runframe (); }}, // $run5

	// ad/ad_mon_floyd.qc:154
	{fnum::ad_floyd_ready1, 18, fnum::ad_floyd_ready2, [] (Ent self) { qc::ad_ai_face (self); }}, // $run1
	{fnum::ad_floyd_ready2, 19, fnum::ad_floyd_ready3, [] (Ent self) { qc::ad_ai_face (self); }}, // $run2
	{fnum::ad_floyd_ready3, 20, fnum::ad_floyd_ready4, [] (Ent self) { qc::ad_ai_face (self); }}, // $run3
	{fnum::ad_floyd_ready4, 21, fnum::ad_floyd_attack1, ad_floyd_ready4_act}, // $run4

	// ad/ad_mon_floyd.qc:163
	{fnum::ad_floyd_attack1, 26, fnum::ad_floyd_attack2, [] (Ent self) { qc::ad_floyd_fire (self, 6.0f); }}, // $attack1
	{fnum::ad_floyd_attack2, 27, fnum::ad_floyd_attack3, [] (Ent self) { qc::ad_ai_face (self); }}, // $attack2
	{fnum::ad_floyd_attack3, 28, fnum::ad_floyd_attack4, [] (Ent self) { qc::ad_ai_face (self); }}, // $attack3
	{fnum::ad_floyd_attack4, 29, fnum::ad_floyd_attack5, [] (Ent self) { qc::ad_floyd_fire (self, 0.0f); }}, // $attack4
	{fnum::ad_floyd_attack5, 30, fnum::ad_floyd_attack6, [] (Ent self) { qc::ad_ai_face (self); }}, // $attack5
	{fnum::ad_floyd_attack6, 31, fnum::ad_floyd_attack7, [] (Ent self) { qc::ad_ai_face (self); }}, // $attack6
	{fnum::ad_floyd_attack7, 32, fnum::ad_floyd_attack8, [] (Ent self) { qc::ad_floyd_fire (self, -6.0f); }}, // $attack7
	{fnum::ad_floyd_attack8, 33, fnum::ad_floyd_attack9, [] (Ent self) { qc::ad_ai_face (self); }}, // $attack8
	{fnum::ad_floyd_attack9, 34, fnum::ad_floyd_run1, [] (Ent self) { QCPP_VM (); qc::ad_ai_face (self); qc::ad_SUB_CheckRefire (self, G->ad_floyd_attack1); }}, // $attack9

	// ad/ad_mon_floyd.qc:178
	{fnum::ad_floyd_paina1, 35, fnum::ad_floyd_paina2}, // $paina1
	{fnum::ad_floyd_paina2, 36, fnum::ad_floyd_paina3}, // $paina2
	{fnum::ad_floyd_paina3, 37, fnum::ad_floyd_paina4}, // $paina3
	{fnum::ad_floyd_paina4, 38, fnum::ad_floyd_paina5}, // $paina4
	{fnum::ad_floyd_paina5, 39, fnum::ad_floyd_paina6}, // $paina5
	{fnum::ad_floyd_paina6, 40, fnum::ad_floyd_run1}, // $paina6

	// ad/ad_mon_floyd.qc:187
	{fnum::ad_floyd_painb1, 41, fnum::ad_floyd_painb2}, // $painb1
	{fnum::ad_floyd_painb2, 42, fnum::ad_floyd_painb3}, // $painb2
	{fnum::ad_floyd_painb3, 43, fnum::ad_floyd_painb4}, // $painb3
	{fnum::ad_floyd_painb4, 44, fnum::ad_floyd_painb5}, // $painb4
	{fnum::ad_floyd_painb5, 45, fnum::ad_floyd_painb6}, // $painb5
	{fnum::ad_floyd_painb6, 46, fnum::ad_floyd_painb7}, // $painb6
	{fnum::ad_floyd_painb7, 47, fnum::ad_floyd_painb8}, // $painb7
	{fnum::ad_floyd_painb8, 48, fnum::ad_floyd_painb9}, // $painb8
	{fnum::ad_floyd_painb9, 49, fnum::ad_floyd_painb10}, // $painb9
	{fnum::ad_floyd_painb10, 50, fnum::ad_floyd_run1}, // $painb10

	// ad/ad_mon_floyd.qc:200
	{fnum::ad_floyd_painc1, 51, fnum::ad_floyd_painc2}, // $painc1
	{fnum::ad_floyd_painc2, 52, fnum::ad_floyd_painc3}, // $painc2
	{fnum::ad_floyd_painc3, 53, fnum::ad_floyd_painc4}, // $painc3
	{fnum::ad_floyd_painc4, 54, fnum::ad_floyd_painc5}, // $painc4
	{fnum::ad_floyd_painc5, 55, fnum::ad_floyd_painc6}, // $painc5
	{fnum::ad_floyd_painc6, 56, fnum::ad_floyd_painc7}, // $painc6
	{fnum::ad_floyd_painc7, 57, fnum::ad_floyd_painc8, [] (Ent self) { qc::ad_ai_painforward (self, 1.25f); }}, // $painc7
	{fnum::ad_floyd_painc8, 58, fnum::ad_floyd_painc9, [] (Ent self) { qc::ad_ai_painforward (self, 1.25f); }}, // $painc8
	{fnum::ad_floyd_painc9, 59, fnum::ad_floyd_painc10, [] (Ent self) { qc::ad_ai_painforward (self, 1.25f); }}, // $painc9
	{fnum::ad_floyd_painc10, 60, fnum::ad_floyd_painc11, [] (Ent self) { qc::ad_ai_painforward (self, 1.25f); }}, // $painc10
	{fnum::ad_floyd_painc11, 61, fnum::ad_floyd_painc12, [] (Ent self) { qc::ad_ai_painforward (self, 1.25f); }}, // $painc11
	{fnum::ad_floyd_painc12, 62, fnum::ad_floyd_painc13, [] (Ent self) { qc::ad_ai_painforward (self, 1.25f); }}, // $painc12
	{fnum::ad_floyd_painc13, 63, fnum::ad_floyd_painc14, [] (Ent self) { qc::ad_ai_painforward (self, 1.25f); }}, // $painc13
	{fnum::ad_floyd_painc14, 64, fnum::ad_floyd_run1, [] (Ent self) { qc::ad_ai_painforward (self, 1.25f); }}, // $painc14

	// ad/ad_mon_floyd.qc:290
	{fnum::ad_floyd_death2, 66, fnum::ad_floyd_death3, [] (Ent self) { qc::ad_ai_painforward (self, -3.32999992f); }}, // $death2
	{fnum::ad_floyd_death3, 67, fnum::ad_floyd_death4, [] (Ent self) { qc::ad_ai_painforward (self, -3.33999991f); }}, // $death3
	{fnum::ad_floyd_death4, 68, fnum::ad_floyd_death5, [] (Ent self) { qc::ad_ai_painforward (self, -3.32999992f); }}, // $death4
	{fnum::ad_floyd_death5, 69, fnum::ad_floyd_death6, [] (Ent self) { qc::ad_ai_painforward (self, -5.0f); }}, // $death5
	{fnum::ad_floyd_death6, 70, fnum::ad_floyd_death7, [] (Ent self) { qc::ad_ai_painforward (self, -5.0f); }}, // $death6
	{fnum::ad_floyd_death7, 71, fnum::ad_floyd_death8, [] (Ent self) { qc::ad_ai_painforward (self, -8.0f); }}, // $death7
	{fnum::ad_floyd_death8, 72, fnum::ad_floyd_death9, [] (Ent self) { qc::ad_ai_painforward (self, -8.0f); }}, // $death8
	{fnum::ad_floyd_death9, 73, fnum::ad_floyd_death10, [] (Ent self) { qc::ad_ai_painforward (self, -8.0f); }}, // $death9
	{fnum::ad_floyd_death10, 74, fnum::ad_floyd_death11, [] (Ent self) { qc::ad_ai_painforward (self, -8.0f); }}, // $death10
	{fnum::ad_floyd_death11, 75, fnum::ad_floyd_death12}, // $death11
	{fnum::ad_floyd_death12, 76, fnum::ad_floyd_death13}, // $death12
	{fnum::ad_floyd_death13, 77, fnum::ad_floyd_death14}, // $death13
	{fnum::ad_floyd_death14, 78, fnum::ad_floyd_death15}, // $death14
	{fnum::ad_floyd_death15, 79, fnum::ad_floyd_explode}, // $death15
};
// clang-format on
extern const game::FrameTable ad_mon_floyd_frames {frames_ad_mon_floyd, (int)Q_COUNTOF (frames_ad_mon_floyd)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_floyd_standframe ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_standframe ();
	QCPP_DONEG ();
}
void ad_floyd_walkframe ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_walkframe ();
	QCPP_DONEG ();
}
void ad_floyd_runframe ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_runframe ();
	QCPP_DONEG ();
}
void ad_floyd_fire ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_fire (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_floyd_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_floyd_explode ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_explode ();
	QCPP_DONEG ();
}
void ad_floyd_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_die ();
	QCPP_DONEG ();
}
void ad_floyd_default_state ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_default_state (game::self ());
	QCPP_DONEG ();
}
void ad_floyd_awake ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_awake (game::self ());
	QCPP_DONEG ();
}
void ad_floyd_painawake ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_painawake (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_floyd_roll ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_roll (game::self ());
	QCPP_DONEG ();
}
void ad_test_moos_angle ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::ad_test_moos_angle (QV (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
	QSETV (OFS_RETURN, r);
}
void ad_get_floyd_mins ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::ad_get_floyd_mins (Ent (I (OFS_PARM0)));
	QSETV (OFS_RETURN, r);
}
void ad_get_floyd_maxs ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::ad_get_floyd_maxs (Ent (I (OFS_PARM0)));
	QSETV (OFS_RETURN, r);
}
void ad_monster_floyd ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_floyd ();
	QCPP_DONEG ();
}
} // namespace qct
