// ad_mon_bossxxshub.cpp -- the game code of QuakeC's ad/ad_mon_bossxxshub.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_bossxxshub.h"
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
constexpr int ad_walkframe = 3033;
constexpr int ad_pos3_z = 3077;
constexpr int angles_x = 19;
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_xxshub_FindTarget = 18766;
constexpr int ad_xxshub_WaveSetupHP = 18767;
constexpr int ad_xxshub_WaveCheck = 18768;
constexpr int ad_xxshub_idleframe = 18769;
constexpr int ad_xxshub_idle = 18770;
constexpr int ad_xxshub_attack1 = 18771;
constexpr int ad_xxshub_shakeattack = 18772;
constexpr int ad_xxshub_shakeframe = 18773;
constexpr int ad_xxshub_attack2 = 18774;
constexpr int ad_xxshub_pain = 18775;
constexpr int ad_xxshub_explode = 18776;
constexpr int ad_xxshub_deathframe = 18777;
constexpr int ad_xxshub_die = 18778;
constexpr int ad_xxshub_wakeup = 18779;
constexpr int ad_xxshub_start = 18780;
constexpr int ad_monster_shub = 18781;
constexpr int ad_monster_shubupsd = 18782;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm became_one_with_shub_niggurath_nl {56661}; // " became one with Shub-Niggurath\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm hp {67610}; // ") HP ("
constexpr game::StrImm missing_trigger_name_nl {70051}; // "...... Missing trigger name!\n"
constexpr game::StrImm nl {62831}; // ")\n"
constexpr game::StrImm progs_oldone_mdl {62020}; // "progs/oldone.mdl"
constexpr game::StrImm shub_attack1_wav {70033}; // "shub/attack1.wav"
constexpr game::StrImm shub_attack2_wav {70034}; // "shub/attack2.wav"
constexpr game::StrImm shub_bounce_wav {67667}; // "shub/bounce.wav"
constexpr game::StrImm shub_death1_wav {70036}; // "shub/death1.wav"
constexpr game::StrImm shub_explode_death_wav {70035}; // "shub/explode_death.wav"
constexpr game::StrImm shub_idle1_wav {70037}; // "shub/idle1.wav"
constexpr game::StrImm shub_idle2_wav {70038}; // "shub/idle2.wav"
constexpr game::StrImm shub_pain1_wav {70039}; // "shub/pain1.wav"
constexpr game::StrImm shub_pain2_wav {70040}; // "shub/pain2.wav"
constexpr game::StrImm shub_sight1_wav {70041}; // "shub/sight1.wav"
constexpr game::StrImm space_slash_space {66996}; // " / "
constexpr game::StrImm trig {67612}; // ") Trig ("
constexpr game::StrImm wave {69817}; // "...... Wave ("
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_bossxxshub.qc:30
float ad_xxshub_FindTarget (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxshub_FindTarget);
	int ad_client;
	// if (self.health < 1) return ad_FALSE;
	if (self->health < 1.0f)
	{
		return 0.0f;
	}
	// if (ad_intermission_running > 0) return ad_FALSE;
	if (G->ad_intermission_running > 0.0f)
	{
		return 0.0f;
	}
	// if (ad_cinematic_running > 0) return ad_FALSE;
	if (G->ad_cinematic_running > 0.0f)
	{
		return 0.0f;
	}
	// ad_client = checkclient ();
	ad_client = bi::checkclient ().ofs ();
	// if (!ad_client) return ad_FALSE;
	if (!ad_client)
	{
		return 0.0f;
	}
	// if (!(ad_client.flags & ad_FL_CLIENT)) return ad_FALSE;
	if (!QI ((float)((int)E (ad_client)->flags & (int)G->FL_CLIENT_)))
	{
		return 0.0f;
	}
	// if (ad_client.flags & ad_FL_NOTARGET) return ad_FALSE;
	if ((float)((int)E (ad_client)->flags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		return 0.0f;
	}
	// if (ad_client.items & ad_IT_INVISIBILITY) return ad_FALSE;
	if ((float)((int)E (ad_client)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f)
	{
		return 0.0f;
	}
	// ad_enemy_vis = ad_visible(ad_client);
	G->ad_enemy_vis = qc::ad_visible (self, Ent (ad_client));
	// if (!ad_enemy_vis) return ad_FALSE;
	if (!QI (G->ad_enemy_vis))
	{
		return 0.0f;
	}
	// self.enemy = ad_client;
	self.set (&qfields::enemy, Ent (ad_client));
	// self.goalentity = self.enemy;
	self.set (&qfields::goalentity, self->enemy);
	// return ad_TRUE;
	return G->TRUE_;
}

// ad/ad_mon_bossxxshub.qc:63
void ad_xxshub_WaveSetupHP (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxshub_WaveSetupHP);
	float t0;
	// if (self.ad_bosswave >= self.ad_bosswavetotal) {
	if (self->ad_bosswave >= self->ad_bosswavetotal)
	{
		// self.health = self.ad_bosswaveqty;
		self.set (&qfields::health, self->ad_bosswaveqty);
		// self.ad_bosswavetrig = -1000;
		self.set (&qfields::ad_bosswavetrig, -1000.0f);
		// else {
		// self.health = ((self.ad_bosswavetotal - self.ad_bosswave) + 1) * self.ad_bosswaveqty;
	}
	else
	{
		t0 = (self->ad_bosswavetotal - self->ad_bosswave) + 1.0f;
		t0 = t0 * self->ad_bosswaveqty;
		self.set (&qfields::health, t0);
		// self.ad_bosswavetrig = self.health - self.ad_bosswaveqty;
		t0 = self->health - self->ad_bosswaveqty;
		self.set (&qfields::ad_bosswavetrig, t0);
		// dprint("\b[BOSS]\b Wave ("); dprint(ftos(self.ad_bosswave));
	}
	// dprint(" / "); dprint(ftos(self.ad_bosswavetotal));
	// dprint(") HP ("); dprint(ftos(self.health));
	// dprint(") Trig ("); dprint(ftos(self.ad_bosswavetrig));
	// dprint(")\n");
	game::dprint (qstr::wave,
	              self->ad_bosswave,
	              qstr::space_slash_space,
	              self->ad_bosswavetotal,
	              qstr::hp,
	              self->health,
	              qstr::trig,
	              self->ad_bosswavetrig,
	              qstr::nl);
	// };
}

// ad/ad_mon_bossxxshub.qc:89
float ad_xxshub_WaveCheck ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxshub_WaveCheck);
	const Ent self = game::self ();
	// if (self.health > 1 && self.health < self.ad_bosswavetrig) {
	if (self->health > 1.0f && self->health < self->ad_bosswavetrig)
	{
		// self.noise = "";
		self.set (&qfields::noise, qstr::empty);
		// if (self.ad_bosswave == 1) self.noise = self.noise1;
		switch (qcpp_case (self->ad_bosswave))
		{
			case 1:
				self.set (&qfields::noise, self->noise1);
				// else if(self.ad_bosswave == 2) self.noise = self.noise2;
				break;
			case 2:
				self.set (&qfields::noise, self->noise2);
				// else if(self.ad_bosswave == 3) self.noise = self.noise3;
				break;
			case 3:
				self.set (&qfields::noise, self->noise3);
				// else if(self.ad_bosswave == 4) self.noise = self.noise4;
				break;
			case 4:
				self.set (&qfields::noise, self->noise4);
				break;
		}
		// if (self.noise != "") ad_trigger_strs(self.noise, self);
		if (QI (QCPP_SNE (self->noise, qstr::empty)))
		{
			qc::ad_trigger_strs (self->noise, G->self);
		}
		// self.ad_bosswave = self.ad_bosswave + 1;
		self.set (&qfields::ad_bosswave, self->ad_bosswave + 1.0f);
		// ad_xxshub_WaveSetupHP();  // Reset trigger/hp
		qc::ad_xxshub_WaveSetupHP (self);
		// self.style = ad_SHUB_PHASE3; // Frenzy mode
		self.set (&qfields::style, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return ad_TRUE;
		return G->TRUE_;
	}
	// return ad_FALSE;
	return 0.0f;
}

// ad/ad_mon_bossxxshub.qc:115
void ad_xxshub_idleframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxshub_idleframe);
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (self.ad_walkframe == 0) ad_monster_idle_sound();
	switch (qcpp_case (E (G->self)->ad_walkframe))
	{
		case 0:
			qc::ad_monster_idle_sound (game::self ());
			// else if (self.ad_walkframe == 12) ad_monster_idle_sound();
			break;
		case 12:
			qc::ad_monster_idle_sound (game::self ());
			// else if (self.ad_walkframe == 24) ad_monster_idle_sound();
			break;
		case 24:
			qc::ad_monster_idle_sound (game::self ());
			// else if (self.ad_walkframe == 36) ad_monster_idle_sound();
			break;
		case 36:
			qc::ad_monster_idle_sound (game::self ());
			break;
	}
	// self.ad_walkframe = self.ad_walkframe + 1;
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 45) self.ad_walkframe = 0;
	if (E (G->self)->ad_walkframe > 45.0f)
	{
		game::self ().set (&qfields::ad_walkframe, 0.0f);
	}
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_xxshub_idleframe;
	game::self ().set (&qfields::think, G->ad_xxshub_idleframe);
	// self.frame = $idle1 + self.ad_walkframe;
	game::self ().set (&qfields::frame, E (G->self)->ad_walkframe);
	// if (ad_xxshub_WaveCheck() == ad_TRUE) self.ad_th_missile();
	F (OFS_RETURN) = qc::ad_xxshub_WaveCheck ();
	if (F (OFS_RETURN) == G->TRUE_)
	{
		QCALLD (E (G->self)->ad_th_missile);
	}
	// if (self.style == ad_SHUB_PHASE2) {
	if (E (G->self)->style == G->VR_ATT_DAGGER_)
	{
		// if (self.enemy.health < 1) self.enemy = world;
		if (E (E (G->self)->enemy)->health < 1.0f)
		{
			game::self ().set (&qfields::enemy, G->world);
			// else if (ad_intermission_running > 0) self.enemy = world;
		}
		else if (G->ad_intermission_running > 0.0f)
		{
			game::self ().set (&qfields::enemy, G->world);
			// else if (ad_cinematic_running > 0) self.enemy = world;
		}
		else if (G->ad_cinematic_running > 0.0f)
		{
			game::self ().set (&qfields::enemy, G->world);
			// else if (self.enemy.flags & ad_FL_NOTARGET) self.enemy = world;
		}
		else if ((float)((int)E (E (G->self)->enemy)->flags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
		{
			game::self ().set (&qfields::enemy, G->world);
			// else if (self.enemy.items & ad_IT_INVISIBILITY) self.enemy = world;
		}
		else if ((float)((int)E (E (G->self)->enemy)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f)
		{
			game::self ().set (&qfields::enemy, G->world);
		}
		// if (!self.enemy) ad_xxshub_FindTarget();
		if (!E (G->self)->enemy)
		{
			qc::ad_xxshub_FindTarget (game::self ());
		}
		// if (self.enemy) self.ad_th_melee();
		if (E (G->self)->enemy)
		{
			QCALLD (E (G->self)->ad_th_melee);
		}
		// };
	}
}

// ad/ad_mon_bossxxshub.qc:154
void ad_xxshub_idle ()
{
	const FnFrame frame (fnum::ad_xxshub_idle);
	// void() ad_xxshub_idle ={ self.ad_walkframe = 0; ad_xxshub_idleframe(); };
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	qc::ad_xxshub_idleframe ();
}

// ad/ad_mon_bossxxshub.qc:160
void ad_xxshub_attack1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxshub_attack1);
	float t0;
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked (self, self->enemy) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < self->ad_attack_finished)
	{
		return;
	}
	// ad_SUB_AttackFinished (2 + 2*random());
	t0 = 2.0f * qbi::random ();
	qc::ad_SUB_AttackFinished (self, 2.0f + t0);
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, "shub/attack1.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::shub_attack1_wav, 1.0f, G->TRUE_);
	// self.ad_attack_speed = self.pos1_x + (ad_skill*self.pos1_y);
	t0 = self->pos1.x + (G->ad_skill * self->pos1.y);
	self.set (&qfields::ad_attack_speed, t0);
	// ad_Launch_HomingMissile (self.dest1, '0 0 10', ad_CT_PROJ_SHUB1, self.ad_attack_speed);
	qc::ad_Launch_HomingMissile (self, self->dest1, glm::vec3 (0.0f, 0.0f, 10.0f), G->ad_CT_PROJ_SHUB1, self->ad_attack_speed);
	// };
}

// ad/ad_mon_bossxxshub.qc:179
void ad_xxshub_shakeattack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxshub_shakeattack);
	glm::vec3 ad_org, ad_dir, ad_ang, ad_avel, v0;
	// self.ad_attack_speed = self.ad_pos3_x;
	self.set (&qfields::ad_attack_speed, self->ad_pos3.x);
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(self.dest2);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (self->dest2);
	// ad_ang = '0 0 0';
	ad_ang = glm::vec3 (0.0f, 0.0f, 0.0f);
	// ad_ang_y = rint(random()*360);
	ad_ang.y = qbi::rint (qbi::random () * 360.0f);
	// makevectors(ad_ang);
	bi::makevectors (ad_ang);
	// ad_dir = v_forward * self.ad_attack_speed;
	ad_dir = G->v_forward * self->ad_attack_speed;
	// ad_dir_z = self.ad_pos3_y;
	ad_dir.z = self->ad_pos3.y;
	// ad_avel = ad_vecrand(100,200,ad_FALSE);
	ad_avel = qc::ad_vecrand (100.0f, 200.0f, G->cVR_OffHand);
	// ad_Launch_Grenade(ad_org, ad_dir, ad_avel, ad_CT_PROJ_SHUB2);
	qc::ad_Launch_Grenade (self, ad_org, ad_dir, ad_avel, G->ad_CT_PROJ_SHUB2);
	// };
}

// ad/ad_mon_bossxxshub.qc:203
void ad_xxshub_shakeframe (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxshub_shakeframe);
	float t0;
	int t1;
	// if (random() < 0.5) ad_xxshub_shakeattack();
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		qc::ad_xxshub_shakeattack (self);
	}
	// if (self.ad_walkframe == 0) {
	if (self->ad_walkframe == 0.0f)
	{
		// sound (self, ad_CHAN_WEAPON, "shub/attack2.wav", 1, ad_ATTN_NORM);
		qc::sound (self, G->TRUE_, qstr::shub_attack2_wav, 1.0f, G->TRUE_);
		// self.effects = self.effects | ad_EF_MUZZLEFLASH;
		self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	}
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_xxshub_shakeframe;
	self.set (&qfields::think, G->ad_xxshub_shakeframe);
	// self.ad_walkframe = self.ad_walkframe + 1;
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 14) {
	if (self->ad_walkframe > 14.0f)
	{
		// self.ad_walkframe = 0;
		self.set (&qfields::ad_walkframe, 0.0f);
		// self.count = self.count + 1;
		self.set (&qfields::count, self->count + 1.0f);
		// if (self.count > 2) {
		if (!(self->count > 2.0f))
		{
			return;
		}
		// self.ad_attack_finished = time + 2 + 2*random();
		t0 = G->time + 2.0f;
		t1 = QI (2.0f * qbi::random ());
		t0 = t0 + QF (t1);
		self.set (&qfields::ad_attack_finished, t0);
		// ad_Resist_ChangeType(self, ad_FALSE);
		qc::ad_Resist_ChangeType (self, G->cVR_OffHand);
		// self.style = ad_SHUB_PHASE2;
		self.set (&qfields::style, G->VR_ATT_DAGGER_);
		// self.think = self.ad_th_stand;
		self.set (&qfields::think, self->ad_th_stand);
		// };
		return;
	}
	// else self.frame = $shake1 + self.ad_walkframe;
	self.set (&qfields::frame, 46.0f + self->ad_walkframe);
	// };
}

// ad/ad_mon_bossxxshub.qc:238
void ad_xxshub_attack2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxshub_attack2);
	// ad_Resist_ChangeType(self, ad_TRUE);
	qc::ad_Resist_ChangeType (self, G->TRUE_);
	// self.ad_walkframe = self.count = 0;
	self.set (&qfields::count, 0.0f);
	self.set (&qfields::ad_walkframe, 0.0f);
	// ad_xxshub_shakeframe();
	qc::ad_xxshub_shakeframe (self);
	// };
}

// ad/ad_mon_bossxxshub.qc:248
void ad_xxshub_pain (Ent ad_inflictor, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxshub_pain);
	float t0, t1;
	// if (self.style == ad_SHUB_PHASE1) {self.use(); return;}
	if (E (G->self)->style == G->TRUE_)
	{
		QCALLD (E (G->self)->use);
		return;
	}
	// self.ad_pain_finished = time + 2 + random()*2;
	t0 = G->time + 2.0f;
	t1 = qbi::random () * 2.0f;
	t0 = t0 + t1;
	game::self ().set (&qfields::ad_pain_finished, t0);
	// if (ad_xxshub_WaveCheck() == ad_TRUE) {self.ad_th_missile(); return;}
	F (OFS_RETURN) = qc::ad_xxshub_WaveCheck ();
	if (F (OFS_RETURN) == G->TRUE_)
	{
		QCALLD (E (G->self)->ad_th_missile);
		return;
	}
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (game::self (), ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (E (G->self)->ad_pain_check > 0.0f)
	{
		// ad_SpawnProjectileSmoke(ad_inflictor.origin, 200, 50, 150);
		qc::ad_SpawnProjectileSmoke (E (ad_inflictor)->origin, 200.0f, 50.0f, 150.0f);
		// if (ad_damage > 30) ad_SpawnProjectileSmoke(ad_inflictor.origin, 200, 50, 250);
		if (ad_damage > 30.0f)
		{
			qc::ad_SpawnProjectileSmoke (E (ad_inflictor)->origin, 200.0f, 50.0f, 250.0f);
		}
		// if (random() < 0.5)
		t0 = qbi::random () < 0.5f;
		if (QI (t0))
		{
			// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
			qc::sound (G->self, G->VR_ATT_DAGGER_, Str (QI (E (G->self)->ad_pain_sound.bits ())), 1.0f, G->TRUE_);
			// };
			return;
		}
		// else sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, Str (QI (E (G->self)->ad_pain_sound2.bits ())), 1.0f, G->TRUE_);
	}
	// };
}

// ad/ad_mon_bossxxshub.qc:275
void ad_xxshub_explode (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxshub_explode);
	float t0;
	// ad_entity_hide(self);
	qc::ad_entity_hide (self);
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_EXPLOSION2);
	qc::WriteByte (to::everyoneLossy (), G->IID_EMPATHY_SHIELDS_);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
	qc::WriteCoord (to::everyoneLossy (), self->origin.x);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
	qc::WriteCoord (to::everyoneLossy (), self->origin.y);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
	qc::WriteCoord (to::everyoneLossy (), self->origin.z);
	// WriteByte (ad_MSG_BROADCAST, 35);
	qc::WriteByte (to::everyoneLossy (), 35.0f);
	// WriteByte (ad_MSG_BROADCAST, 8);
	qc::WriteByte (to::everyoneLossy (), 8.0f);
	// ad_SpawnExplosion(ad_EXPLODE_BIG, self.origin, "shub/explode_death.wav");
	qc::ad_SpawnExplosion (G->QVR_HS_LEFT_SHOULDER_HOLSTER_, self->origin, qstr::shub_explode_death_wav);
	// ad_ThrowGib(11, 10 + rint(random()*10)); // large blobs
	t0 = 10.0f + qbi::rint (qbi::random () * 10.0f);
	qc::ad_ThrowGib (self, 11.0f, t0);
	// ad_ThrowGib(4, 5 + rint(random()*3));  // Some flesh bits
	t0 = 5.0f + qbi::rint (qbi::random () * 3.0f);
	qc::ad_ThrowGib (self, 4.0f, t0);
	// ad_ThrowGib(5, 10 + rint(random()*3));
	t0 = 10.0f + qbi::rint (qbi::random () * 3.0f);
	qc::ad_ThrowGib (self, 5.0f, t0);
	// };
}

// ad/ad_mon_bossxxshub.qc:299
void ad_xxshub_deathframe (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxshub_deathframe);
	int t0, t1;
	// self.ad_pos3 = ad_vecrand(100,100,ad_TRUE);
	self.set (&qfields::ad_pos3, qc::ad_vecrand (100.0f, 100.0f, G->TRUE_));
	// self.ad_pos3_z = 128 + random()*128;
	t0 = QI (qbi::random () * 128.0f);
	QSETF (self, fld::ad_pos3_z, 603452, 128.0f + QF (t0));
	// ad_SpawnProjectileSmoke(self.origin+self.ad_pos3, 200, 50, 150);
	qc::ad_SpawnProjectileSmoke (self->origin + self->ad_pos3, 200.0f, 50.0f, 150.0f);
	// if (random() < 0.25)
	t0 = QI (qbi::random () < 0.25f);
	if (t0)
	{
		// ad_SpawnExplosion(ad_EXPLODE_MED, self.origin+self.ad_pos3, ad_SOUND_REXP3);
		qc::ad_SpawnExplosion (G->VR_ATT_DAGGER_, self->origin + self->ad_pos3, Str (G->ad_SOUND_REXP3));
	}
	// self.ad_walkframe = self.ad_walkframe + 1;
	t1 = QCPP_ADDRESS (self, fld::ad_walkframe, 603473);
	QCPP_STOREP (t1, QI (self->ad_walkframe + 1.0f));
	// if (self.ad_walkframe > 15 && self.count < 3) {
	t0 = QI (self->ad_walkframe > 15.0f);
	if (t0)
	{
		t1 = QI (self->count < 3.0f);
	}
	if (QF (t0) && QF (t1))
	{
		// self.ad_walkframe = 0;
		self.set (&qfields::ad_walkframe, 0.0f);
		// self.count = self.count + 1;
		self.set (&qfields::count, self->count + 1.0f);
	}
	// if (self.ad_walkframe > 19) ad_xxshub_explode();
	if (self->ad_walkframe > 19.0f)
	{
		qc::ad_xxshub_explode (self);
		// };
		return;
	}
	// self.frame = $shake1 + self.ad_walkframe;
	self.set (&qfields::frame, 46.0f + self->ad_walkframe);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_xxshub_deathframe;
	self.set (&qfields::think, G->ad_xxshub_deathframe);
	// };
}

// ad/ad_mon_bossxxshub.qc:327
void ad_xxshub_die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxshub_die);
	// self.style = ad_SHUB_PHASE4;  // Game Over for Shub!
	self.set (&qfields::style, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.deadflag = ad_DEAD_DEAD;  // the rock finally crashed
	self.set (&qfields::deadflag, G->VR_ATT_DAGGER_);
	// self.effects = 0;    // Remove effects on death
	self.set (&qfields::effects, 0.0f);
	// self.solid = ad_SOLID_NOT;   // no longer need to block
	self.set (&qfields::solid, 0.0f);
	// self.max_health = ad_MON_GIBEXPLOSION;
	self.set (&qfields::max_health, G->CONTENT_SLIME_);
	// sound (self, ad_CHAN_VOICE, "shub/death1.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::shub_death1_wav, 1.0f, G->TRUE_);
	// self.ad_walkframe = self.count = 0;
	self.set (&qfields::count, 0.0f);
	self.set (&qfields::ad_walkframe, 0.0f);
	// ad_xxshub_deathframe();
	qc::ad_xxshub_deathframe (self);
	// };
}

// ad/ad_mon_bossxxshub.qc:343
void ad_xxshub_wakeup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxshub_wakeup);
	float t1;
	int t0;
	// self.use = ad_SUB_Null;   // No more triggers
	self.set (&qfields::use, G->ad_SUB_Null);
	// self.style = ad_SHUB_PHASE2;  // Start fighting
	self.set (&qfields::style, G->VR_ATT_DAGGER_);
	// ad_Resist_ChangeType(self, ad_FALSE); // Default resistance
	qc::ad_Resist_ChangeType (self, G->cVR_OffHand);
	// sound (self, ad_CHAN_VOICE, self.ad_sight_sound, 1, ad_ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, self->ad_sight_sound, 1.0f, G->TRUE_);
	// self.ad_pain_flinch = 400;   // Shambler level
	self.set (&qfields::ad_pain_flinch, 400.0f);
	// self.ad_pain_timeout = 2;   // Stop constant pain
	self.set (&qfields::ad_pain_timeout, 2.0f);
	// self.ad_pain_finished = time + 2 + random()*2;
	t0 = QI (G->time + 2.0f);
	t1 = qbi::random () * 2.0f;
	t0 = QI (QF (t0) + t1);
	self.set (&qfields::ad_pain_finished, QF (t0));
	// self.ad_attack_finished = time + 2;
	self.set (&qfields::ad_attack_finished, G->time + 2.0f);
	// if (ad_activator.flags & ad_FL_CLIENT) self.enemy = ad_activator;
	if ((float)((int)E (G->ad_activator)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		self.set (&qfields::enemy, G->ad_activator);
	}
	// };
}

// ad/ad_mon_bossxxshub.qc:369
void ad_xxshub_start ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxshub_start);
	int t0;
	// self.use = ad_SUB_Null;   // Suppress trigger events
	game::self ().set (&qfields::use, G->ad_SUB_Null);
	// self.style = ad_SHUB_PHASE1;  // Waiting for combat trigger
	game::self ().set (&qfields::style, G->TRUE_);
	// self.flags = ad_FL_MONSTER;  // Reset flag (no user settings)
	game::self ().set (&qfields::flags, G->FL_MONSTER_);
	// if (self.spawnflags & ad_MON_SHUB_UPSIDE) self.flags = self.flags | ad_FL_FLY;
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		game::self ().set (&qfields::flags, (float)((int)E (G->self)->flags | (int)G->TRUE_));
		// else self.flags = self.flags | ad_FL_ONGROUND;
	}
	else
	{
		game::self ().set (&qfields::flags, (float)((int)E (G->self)->flags | (int)G->FL_ONGROUND_));
		// self.solid = ad_SOLID_SLIDEBOX;
	}
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_STEP;
	game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, self.mdl);     // Setup model
	bi::setmodel (G->self, E (G->self)->mdl);
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs); // Restore BB size
	bi::setsize (G->self, E (G->self)->ad_bbmins, E (G->self)->ad_bbmaxs);
	// self.yaw_speed = 0;    // No turning speed
	game::self ().set (&qfields::yaw_speed, 0.0f);
	// self.velocity = '0 0 0';  // Make sure stationary
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.deadflag = ad_DEAD_NO;  // used to stop death re-triggering
	game::self ().set (&qfields::deadflag, 0.0f);
	// self.ad_liquidbase = self.ad_liquidcheck = 0;  // Used for liquid content damage
	game::self ().set (&qfields::ad_liquidcheck, 0.0f);
	game::self ().set (&qfields::ad_liquidbase, 0.0f);
	// self.ad_dmgcombined = self.ad_dmgtimeframe = 0; // combined damage over 0.1s
	game::self ().set (&qfields::ad_dmgtimeframe, 0.0f);
	game::self ().set (&qfields::ad_dmgcombined, 0.0f);
	// self.ad_pain_longanim = ad_FALSE;  // No axe advantage
	game::self ().set (&qfields::ad_pain_longanim, 0.0f);
	// self.takedamage = ad_DAMAGE_AIM; // Can receive damage
	game::self ().set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.ad_pain_flinch = 1;   // Pain is a start trigger
	game::self ().set (&qfields::ad_pain_flinch, 1.0f);
	// self.ad_movespeed = 1;    // Shub does not move!
	game::self ().set (&qfields::ad_movespeed, 1.0f);
	// self.ad_noinfighting = ad_TRUE;  // No infighting
	game::self ().set (&qfields::ad_noinfighting, G->TRUE_);
	// self.ad_gibhealth = -1000;   // Special death sequence
	game::self ().set (&qfields::ad_gibhealth, -1000.0f);
	// self.ad_pain_finished = self.ad_attack_finished = 0;
	game::self ().set (&qfields::ad_attack_finished, 0.0f);
	game::self ().set (&qfields::ad_pain_finished, 0.0f);
	// ad_Resist_CheckRange(self);  // Double check values
	qc::ad_Resist_CheckRange (G->self);
	// ad_Resist_Save(self);    // Save for Later
	qc::ad_Resist_Save (G->self);
	// if (!(self.spawnflags & ad_MON_SHUB_DMGTRIG))
	if (!QI ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_)))
	{
		// ad_Resist_ChangeType(self, ad_TRUE);
		qc::ad_Resist_ChangeType (G->self, G->TRUE_);
	}
	// if (self.ad_bosswave < 1) self.ad_bosswavetotal = 5;
	if (E (G->self)->ad_bosswave < 1.0f)
	{
		game::self ().set (&qfields::ad_bosswavetotal, 5.0f);
		// else self.ad_bosswavetotal = self.ad_bosswave;
	}
	else
	{
		game::self ().set (&qfields::ad_bosswavetotal, E (G->self)->ad_bosswave);
		// self.ad_bosswave = 1;
	}
	game::self ().set (&qfields::ad_bosswave, 1.0f);
	// if (self.ad_bosswaveqty < 1) self.ad_bosswaveqty = 500;
	if (E (G->self)->ad_bosswaveqty < 1.0f)
	{
		game::self ().set (&qfields::ad_bosswaveqty, 500.0f);
	}
	// self.max_health = self.ad_bosswavetotal * self.ad_bosswaveqty;
	t0 = QI (E (G->self)->ad_bosswavetotal * E (G->self)->ad_bosswaveqty);
	game::self ().set (&qfields::max_health, QF (t0));
	// ad_xxshub_WaveSetupHP();
	qc::ad_xxshub_WaveSetupHP (game::self ());
	// self.ad_th_stand = ad_xxshub_idle;
	game::self ().set (&qfields::ad_th_stand, G->ad_xxshub_idle);
	// self.ad_th_walk = ad_xxshub_idle;
	game::self ().set (&qfields::ad_th_walk, G->ad_xxshub_idle);
	// self.ad_th_run = ad_xxshub_idle;
	game::self ().set (&qfields::ad_th_run, G->ad_xxshub_idle);
	// self.ad_th_melee = ad_xxshub_attack1;
	game::self ().set (&qfields::ad_th_melee, G->ad_xxshub_attack1);
	// self.ad_th_missile = ad_xxshub_attack2;
	game::self ().set (&qfields::ad_th_missile, G->ad_xxshub_attack2);
	// self.ad_th_pain = ad_xxshub_pain;
	game::self ().set (&qfields::ad_th_pain, G->ad_xxshub_pain);
	// self.ad_th_die = ad_xxshub_die;
	game::self ().set (&qfields::ad_th_die, G->ad_xxshub_die);
	// self.use = ad_xxshub_wakeup;
	game::self ().set (&qfields::use, G->ad_xxshub_wakeup);
	// self.ad_th_stand();
	QCALLD (E (G->self)->ad_th_stand);
	// };
}

// ad/ad_mon_bossxxshub.qc:430
void ad_monster_shub (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_shub);
	float t0, t1;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/oldone.mdl";
	self.set (&qfields::mdl, qstr::progs_oldone_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (ad_MODEL_PROJ_SHUB1);  // Large Homing Missile
	bi::precache_model (Str (G->ad_MODEL_PROJ_SHUB1));
	// precache_model (ad_MODEL_PROJ_SHUB2);  // Large blob of blood
	bi::precache_model (Str (G->ad_MODEL_PROJ_SHUB2));
	// self.ad_gib1mdl = ad_MODEL_PROJ_SHUB2;
	self.set (&qfields::ad_gib1mdl, game::Str (G->ad_MODEL_PROJ_SHUB2));
	// self.ad_gib1frame = 9;
	self.set (&qfields::ad_gib1frame, 9.0f);
	// self.ad_idle_sound = "shub/idle1.wav";
	self.set (&qfields::ad_idle_sound, qstr::shub_idle1_wav);
	// self.ad_idle_sound2 = "shub/idle2.wav";
	self.set (&qfields::ad_idle_sound2, qstr::shub_idle2_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// precache_sound (self.ad_idle_sound2);
	bi::precache_sound (self->ad_idle_sound2);
	// precache_sound ("shub/attack1.wav");
	bi::precache_sound (qstr::shub_attack1_wav);
	// precache_sound ("shub/attack2.wav");
	bi::precache_sound (qstr::shub_attack2_wav);
	// precache_sound ("shub/bounce.wav");
	bi::precache_sound (qstr::shub_bounce_wav);
	// self.ad_pain_sound = "shub/pain1.wav";
	self.set (&qfields::ad_pain_sound, qstr::shub_pain1_wav);
	// self.ad_pain_sound2 = "shub/pain2.wav";
	self.set (&qfields::ad_pain_sound2, qstr::shub_pain2_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// precache_sound (self.ad_pain_sound2);
	bi::precache_sound (self->ad_pain_sound2);
	// precache_sound ("shub/death1.wav");
	bi::precache_sound (qstr::shub_death1_wav);
	// precache_sound ("shub/explode_death.wav");
	bi::precache_sound (qstr::shub_explode_death_wav);
	// self.ad_sight_sound = "shub/sight1.wav";
	self.set (&qfields::ad_sight_sound, qstr::shub_sight1_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// self.solid = ad_SOLID_NOT;   // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE; // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// self.ad_bbmins = '-96 -96 -24'; // has own entity setup
	self.set (&qfields::ad_bbmins, glm::vec3 (-96.0f, -96.0f, -24.0f));
	// self.ad_bbmaxs = '96 96 192';
	self.set (&qfields::ad_bbmaxs, glm::vec3 (96.0f, 96.0f, 192.0f));
	// self.ad_bboxtype = ad_BBOX_CUSTOM; // Custom BBox size
	self.set (&qfields::ad_bboxtype, G->ad_BBOX_CUSTOM);
	// self.flags = ad_FL_MONSTER;  // Reset flag (no user settings)
	self.set (&qfields::flags, G->FL_MONSTER_);
	// self.ad_bossflag = ad_TRUE;   // Boss flag (like FL_MONSTER)
	self.set (&qfields::ad_bossflag, G->TRUE_);
	// self.health = self.max_health = ad_MEGADEATH;
	self.set (&qfields::max_health, G->ad_MEGADEATH);
	self.set (&qfields::health, G->ad_MEGADEATH);
	// self.ad_pain_finished = ad_LARGE_TIMER;
	self.set (&qfields::ad_pain_finished, G->ad_LARGE_TIMER);
	// self.ad_no_liquiddmg = ad_TRUE;  // no slime/lava damage
	self.set (&qfields::ad_no_liquiddmg, G->TRUE_);
	// self.ad_idlemoreoften = ad_TRUE;  // More frequent idle sounds
	self.set (&qfields::ad_idlemoreoften, G->TRUE_);
	// self.ad_gibbed = ad_FALSE;   // Still in one piece
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_poisonous = ad_FALSE;   // Cannot be poisonous
	self.set (&qfields::ad_poisonous, 0.0f);
	// self.ad_deathstring = " became one with Shub-Niggurath\n";
	self.set (&qfields::ad_deathstring, qstr::became_one_with_shub_niggurath_nl);
	// self.ad_lastorigin = self.origin; // Origin for camera interpolation
	self.set (&qfields::ad_lastorigin, self->origin);
	// ad_setup_passivestate_boss(self);
	qc::ad_setup_passivestate_boss (self);
	// self.deadflag = ad_DEAD_NO;     // used to stop death re-triggering
	self.set (&qfields::deadflag, 0.0f);
	// self.ad_liquidbase = self.ad_liquidcheck = 0;  // Used for liquid content damage
	self.set (&qfields::ad_liquidcheck, 0.0f);
	self.set (&qfields::ad_liquidbase, 0.0f);
	// self.ad_dmgcombined = self.ad_dmgtimeframe = 0; // combined damage over 0.1s
	self.set (&qfields::ad_dmgtimeframe, 0.0f);
	self.set (&qfields::ad_dmgcombined, 0.0f);
	// self.takedamage = ad_DAMAGE_NO;    // Immune to damage
	self.set (&qfields::takedamage, 0.0f);
	// if (ad_CheckZeroVector(self.pos1)) self.pos1 = '200 20 0';
	t0 = qc::ad_CheckZeroVector (self->pos1) != 0.0f;
	if (QI (t0))
	{
		self.set (&qfields::pos1, glm::vec3 (200.0f, 20.0f, 0.0f));
	}
	// if (ad_CheckZeroVector(self.pos2)) self.pos2 = ad_DAMAGE_HMSHUB;
	t0 = qc::ad_CheckZeroVector (self->pos2) != 0.0f;
	if (QI (t0))
	{
		self.set (&qfields::pos2, G->ad_DAMAGE_HMSHAL);
	}
	// if (ad_CheckZeroVector(self.ad_pos3)) self.ad_pos3 = '300 500 40';
	t0 = qc::ad_CheckZeroVector (self->ad_pos3) != 0.0f;
	if (QI (t0))
	{
		self.set (&qfields::ad_pos3, glm::vec3 (300.0f, 500.0f, 40.0f));
	}
	// if (ad_CheckZeroVector(self.dest1)) self.dest1 = '0 0 128';
	t0 = qc::ad_CheckZeroVector (self->dest1) != 0.0f;
	if (QI (t0))
	{
		self.set (&qfields::dest1, glm::vec3 (0.0f, 0.0f, 128.0f));
	}
	// if (ad_CheckZeroVector(self.dest2)) self.dest2 = '0 0 128';
	t0 = qc::ad_CheckZeroVector (self->dest2) != 0.0f;
	if (QI (t0))
	{
		self.set (&qfields::dest2, glm::vec3 (0.0f, 0.0f, 128.0f));
	}
	// if (self.spawnflags & ad_MON_SHUB_UPSIDE) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.ad_bbmins = '-96 -96 -192'; // up side down version
		self.set (&qfields::ad_bbmins, glm::vec3 (-96.0f, -96.0f, -192.0f));
		// self.ad_bbmaxs = '96 96 24';
		self.set (&qfields::ad_bbmaxs, glm::vec3 (96.0f, 96.0f, 24.0f));
	}
	// self.ad_classtype = ad_CT_MONXXSHUB;
	self.set (&qfields::ad_classtype, G->ad_CT_MONXXSHUB);
	// self.ad_classgroup = ad_CG_BOSS;
	self.set (&qfields::ad_classgroup, G->ad_CG_BOSS);
	// self.style = 0;
	self.set (&qfields::style, 0.0f);
	// if (self.targetname == "") {
	if (QCPP_SEQ (self->targetname, qstr::empty))
	{
		// dprint("\b[SHUB]\b Missing trigger name!\n");
		bi::dprint (qstr::missing_trigger_name_nl);
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (self->origin, G->cVR_OffHand);
		// return;
		return;
	}
	// total_monsters = total_monsters + 1;
	G->total_monsters = G->total_monsters + 1.0f;
	// if (!(self.spawnflags & ad_MON_SPAWN_DELAY)) {
	if (!QI ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_)))
	{
		// self.nextthink = time + 0.1 + random()*0.4;
		t0 = G->time + 0.100000001f;
		t1 = qbi::random () * 0.400000006f;
		t0 = t0 + t1;
		self.set (&qfields::nextthink, t0);
		// self.think = ad_xxshub_start;
		self.set (&qfields::think, G->ad_xxshub_start);
		// };
		return;
	}
	// else self.use = ad_xxshub_start;
	self.set (&qfields::use, G->ad_xxshub_start);
	// };
}

// ad/ad_mon_bossxxshub.qc:533
void ad_monster_shubupsd (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_shubupsd);
	float t0;
	// if (deathmatch) { remove(self); return; }
	if (G->deathmatch != 0.0f)
	{
		bi::remove (self);
		return;
	}
	// if (ad_CheckZeroVector(self.ad_pos3)) self.ad_pos3 = '600 0 40';
	t0 = qc::ad_CheckZeroVector (self->ad_pos3) != 0.0f;
	if (QI (t0))
	{
		self.set (&qfields::ad_pos3, glm::vec3 (600.0f, 0.0f, 40.0f));
	}
	// self.angles_x = 180;
	QSETF (self, fld::angles_x, 603842, 180.0f);
	// self.angles_y = ad_anglemod(self.angles_y + 180);
	F (OFS_RETURN) = qc::ad_anglemod (self->angles.y + 180.0f);
	QSETF (self, fld::angles_y, 603847, F (OFS_RETURN));
	// self.spawnflags = self.spawnflags | ad_MON_SHUB_UPSIDE;
	self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	// ad_monster_shub();
	qc::ad_monster_shub (self);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_xxshub_FindTarget ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_xxshub_FindTarget (game::self ());
}
void ad_xxshub_WaveSetupHP ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxshub_WaveSetupHP (game::self ());
	QCPP_DONEG ();
}
void ad_xxshub_WaveCheck ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_xxshub_WaveCheck ();
}
void ad_xxshub_idleframe ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxshub_idleframe ();
	QCPP_DONEG ();
}
void ad_xxshub_idle ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxshub_idle ();
	QCPP_DONEG ();
}
void ad_xxshub_attack1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxshub_attack1 (game::self ());
	QCPP_DONEG ();
}
void ad_xxshub_shakeattack ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxshub_shakeattack (game::self ());
	QCPP_DONEG ();
}
void ad_xxshub_shakeframe ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxshub_shakeframe (game::self ());
	QCPP_DONEG ();
}
void ad_xxshub_attack2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxshub_attack2 (game::self ());
	QCPP_DONEG ();
}
void ad_xxshub_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxshub_pain (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_xxshub_explode ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxshub_explode (game::self ());
	QCPP_DONEG ();
}
void ad_xxshub_deathframe ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxshub_deathframe (game::self ());
	QCPP_DONEG ();
}
void ad_xxshub_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxshub_die (game::self ());
	QCPP_DONEG ();
}
void ad_xxshub_wakeup ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxshub_wakeup (game::self ());
	QCPP_DONEG ();
}
void ad_xxshub_start ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxshub_start ();
	QCPP_DONEG ();
}
void ad_monster_shub ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_shub (game::self ());
	QCPP_DONEG ();
}
void ad_monster_shubupsd ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_shubupsd (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
