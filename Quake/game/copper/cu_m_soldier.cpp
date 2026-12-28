// cu_m_soldier.cpp -- the game code of QuakeC's copper/cu_m_soldier.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/copper_cu_m_soldier.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_m_soldier.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_army_stand1 = 23227;
constexpr int cu_army_stand2 = 23228;
constexpr int cu_army_stand3 = 23229;
constexpr int cu_army_stand4 = 23230;
constexpr int cu_army_stand5 = 23231;
constexpr int cu_army_stand6 = 23232;
constexpr int cu_army_stand7 = 23233;
constexpr int cu_army_stand8 = 23234;
constexpr int cu_army_walk1 = 23235;
constexpr int cu_army_walk2 = 23236;
constexpr int cu_army_walk3 = 23237;
constexpr int cu_army_walk4 = 23238;
constexpr int cu_army_walk5 = 23239;
constexpr int cu_army_walk6 = 23240;
constexpr int cu_army_walk7 = 23241;
constexpr int cu_army_walk8 = 23242;
constexpr int cu_army_walk9 = 23243;
constexpr int cu_army_walk10 = 23244;
constexpr int cu_army_walk11 = 23245;
constexpr int cu_army_walk12 = 23246;
constexpr int cu_army_walk13 = 23247;
constexpr int cu_army_walk14 = 23248;
constexpr int cu_army_walk15 = 23249;
constexpr int cu_army_walk16 = 23250;
constexpr int cu_army_walk17 = 23251;
constexpr int cu_army_walk18 = 23252;
constexpr int cu_army_walk19 = 23253;
constexpr int cu_army_walk20 = 23254;
constexpr int cu_army_walk21 = 23255;
constexpr int cu_army_walk22 = 23256;
constexpr int cu_army_walk23 = 23257;
constexpr int cu_army_walk24 = 23258;
constexpr int cu_army_run1 = 23259;
constexpr int cu_army_run2 = 23260;
constexpr int cu_army_run3 = 23261;
constexpr int cu_army_run4 = 23262;
constexpr int cu_army_run5 = 23263;
constexpr int cu_army_run6 = 23264;
constexpr int cu_army_run7 = 23265;
constexpr int cu_army_run8 = 23266;
constexpr int cu_army_atk1 = 23267;
constexpr int cu_army_atk2 = 23268;
constexpr int cu_army_atk3 = 23269;
constexpr int cu_army_atk4 = 23270;
constexpr int cu_army_atk5 = 23271;
constexpr int cu_army_atk6 = 23272;
constexpr int cu_army_atk7 = 23273;
constexpr int cu_army_atk8 = 23274;
constexpr int cu_army_atk9 = 23275;
constexpr int cu_army_pain1 = 23276;
constexpr int cu_army_pain2 = 23277;
constexpr int cu_army_pain3 = 23278;
constexpr int cu_army_pain4 = 23279;
constexpr int cu_army_pain5 = 23280;
constexpr int cu_army_pain6 = 23281;
constexpr int cu_army_painb1 = 23282;
constexpr int cu_army_painb2 = 23283;
constexpr int cu_army_painb3 = 23284;
constexpr int cu_army_painb4 = 23285;
constexpr int cu_army_painb5 = 23286;
constexpr int cu_army_painb6 = 23287;
constexpr int cu_army_painb7 = 23288;
constexpr int cu_army_painb8 = 23289;
constexpr int cu_army_painb9 = 23290;
constexpr int cu_army_painb10 = 23291;
constexpr int cu_army_painb11 = 23292;
constexpr int cu_army_painb12 = 23293;
constexpr int cu_army_painb13 = 23294;
constexpr int cu_army_painb14 = 23295;
constexpr int cu_army_painc1 = 23296;
constexpr int cu_army_painc2 = 23297;
constexpr int cu_army_painc3 = 23298;
constexpr int cu_army_painc4 = 23299;
constexpr int cu_army_painc5 = 23300;
constexpr int cu_army_painc6 = 23301;
constexpr int cu_army_painc7 = 23302;
constexpr int cu_army_painc8 = 23303;
constexpr int cu_army_painc9 = 23304;
constexpr int cu_army_painc10 = 23305;
constexpr int cu_army_painc11 = 23306;
constexpr int cu_army_painc12 = 23307;
constexpr int cu_army_painc13 = 23308;
constexpr int cu_army_pain = 23309;
constexpr int cu_army_aim = 23310;
constexpr int cu_army_fire = 23311;
constexpr int cu_SoldierCheckAttack = 23312;
constexpr int cu_army_die1 = 23313;
constexpr int cu_army_die2 = 23314;
constexpr int cu_army_die3 = 23315;
constexpr int cu_army_die4 = 23316;
constexpr int cu_army_die5 = 23317;
constexpr int cu_army_die6 = 23318;
constexpr int cu_army_die7 = 23319;
constexpr int cu_army_die8 = 23320;
constexpr int cu_army_die9 = 23321;
constexpr int cu_army_die10 = 23322;
constexpr int cu_army_cdie1 = 23323;
constexpr int cu_army_cdie2 = 23324;
constexpr int cu_army_cdie3 = 23325;
constexpr int cu_army_cdie4 = 23326;
constexpr int cu_army_cdie5 = 23327;
constexpr int cu_army_cdie6 = 23328;
constexpr int cu_army_cdie7 = 23329;
constexpr int cu_army_cdie8 = 23330;
constexpr int cu_army_cdie9 = 23331;
constexpr int cu_army_cdie10 = 23332;
constexpr int cu_army_cdie11 = 23333;
constexpr int cu_army_die = 23334;
constexpr int cu_monster_army_spawn = 23335;
constexpr int cu_monster_army_spawner = 23336;
constexpr int cu_monster_army = 23337;
constexpr int cu_SUB_Null = 21828;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm player_udeath_wav {53745}; // "player/udeath.wav"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm progs_gib2_mdl {53703}; // "progs/gib2.mdl"
constexpr game::StrImm progs_gib3_mdl {53704}; // "progs/gib3.mdl"
constexpr game::StrImm progs_h_guard_mdl {53705}; // "progs/h_guard.mdl"
constexpr game::StrImm progs_soldier_mdl {55480}; // "progs/soldier.mdl"
constexpr game::StrImm soldier_death1_wav {55582}; // "soldier/death1.wav"
constexpr game::StrImm soldier_idle_wav {55583}; // "soldier/idle.wav"
constexpr game::StrImm soldier_pain1_wav {55584}; // "soldier/pain1.wav"
constexpr game::StrImm soldier_pain2_wav {55585}; // "soldier/pain2.wav"
constexpr game::StrImm soldier_sattck1_wav {55586}; // "soldier/sattck1.wav"
constexpr game::StrImm soldier_sight1_wav {53652}; // "soldier/sight1.wav"
constexpr game::StrImm was_shot_by_a_grunt {76056}; // "was shot by a Grunt"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_m_soldier.qc:59
static void cu_army_walk1_act (Ent)
{
	QCPP_VM ();
	// void() cu_army_walk1 =[ $prowl_1, cu_army_walk2 ] {
	bool t0;
	// if (random() < 0.2)
	t0 = qbi::random () < 0.200000003f;
	if (t0)
	{
		// sound (self, cu_CHAN_VOICE, "soldier/idle.wav", 1, cu_ATTN_IDLE);
		qc::sound (G->self, qk::CHAN_VOICE, qstr::soldier_idle_wav, 1.0f, qk::ATTN_IDLE);
	}
	// cu_ai_walk(1);}
	qc::cu_ai_walk (1.0f);
}

// copper/cu_m_soldier.qc:87
static void cu_army_run1_act (Ent)
{
	QCPP_VM ();
	// void() cu_army_run1 =[ $run1,  cu_army_run2 ] {
	// if (random() < 0.2 && time > self.cu_show_hostile)
	if (qbi::random () < 0.200000003f && G->time > E (G->self)->cu_show_hostile)
	{
		// sound (self, cu_CHAN_VOICE, "soldier/idle.wav", 1, cu_ATTN_IDLE);
		qc::sound (G->self, qk::CHAN_VOICE, qstr::soldier_idle_wav, 1.0f, qk::ATTN_IDLE);
	}
	// cu_ai_run(11);}
	qc::cu_ai_run (11.0f);
}

// copper/cu_m_soldier.qc:106
static void cu_army_atk8_act (Ent self)
{
	// void() cu_army_atk8 =[ $shoot8, cu_army_atk9 ] {cu_ai_face(); cu_ai_attack_finished (0.3 + random() + random());}
	float t0;
	qc::cu_ai_face (self);
	t0 = 0.300000012f + qbi::random ();
	qc::cu_ai_attack_finished (self, t0 + qbi::random ());
}

// copper/cu_m_soldier.qc:147
void cu_army_pain (Ent self, Ent, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_pain);
	float cu_r;
	// if (self.cu_pain_finished > time)
	if (self->cu_pain_finished > G->time)
	{
		// return;
		return;
	}
	// cu_r = random();
	cu_r = qbi::random ();
	// if (cu_r < 0.2)
	if (cu_r < 0.200000003f)
	{
		// cu_PainFinished(0.6);
		qc::cu_PainFinished (self, 0.600000024f);
		// cu_army_pain1 ();
		game::playFrame (G->cu_army_pain1);
		// sound (self, cu_CHAN_VOICE, "soldier/pain1.wav", 1, cu_ATTN_NORM);
		qc::sound (self, qk::CHAN_VOICE, qstr::soldier_pain1_wav, 1.0f, qk::ATTN_NORM);
		// }
		return;
	}
	// else if (cu_r < 0.6)
	if (cu_r < 0.600000024f)
	{
		// cu_PainFinished(1.1);
		qc::cu_PainFinished (self, 1.10000002f);
		// cu_army_painb1 ();
		game::playFrame (G->cu_army_painb1);
		// sound (self, cu_CHAN_VOICE, "soldier/pain2.wav", 1, cu_ATTN_NORM);
		qc::sound (self, qk::CHAN_VOICE, qstr::soldier_pain2_wav, 1.0f, qk::ATTN_NORM);
		// }
		return;
	}
	// cu_PainFinished(1.1);
	qc::cu_PainFinished (self, 1.10000002f);
	// cu_army_painc1 ();
	game::playFrame (G->cu_army_painc1);
	// sound (self, cu_CHAN_VOICE, "soldier/pain2.wav", 1, cu_ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, qstr::soldier_pain2_wav, 1.0f, qk::ATTN_NORM);
	// }
}

// copper/cu_m_soldier.qc:185
void cu_army_aim (Ent self)
{
	const FnFrame frame (fnum::cu_army_aim);
	glm::vec3 v0;
	// self.dest = cu_enemy_vispos() + cu_enemy_aim_vertical() - self.origin;
	v0 = qc::cu_enemy_vispos (self);
	v0 = v0 + qc::cu_enemy_aim_vertical (self);
	self.set (&qfields::dest, v0 - self->origin);
	// }
}

// copper/cu_m_soldier.qc:191
void cu_army_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_fire);
	glm::vec3 cu_dir;
	// cu_ai_face();
	qc::cu_ai_face (game::self ());
	// self.effects = self.effects | cu_EF_MUZZLEFLASH;
	game::self ().set (&qfields::effects, (float)((int)E (G->self)->effects | (int)qk::EF_MUZZLEFLASH));
	// sound (self, cu_CHAN_WEAPON, "soldier/sattck1.wav", 1, cu_ATTN_NORM);
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::soldier_sattck1_wav, 1.0f, qk::ATTN_NORM);
	// cu_dir = normalize (self.dest);
	cu_dir = qbi::normalize (E (G->self)->dest);
	// cu_ClearMultiDamage ();
	qc::cu_ClearMultiDamage ();
	// cu_FireBullets (4, cu_dir, '0.1 0.1 0');
	qc::cu_FireBullets (game::self (), 4.0f, cu_dir, glm::vec3 (0.100000001f, 0.100000001f, 0.0f));
	// cu_ApplyMultiDamage ();
	qc::cu_ApplyMultiDamage (0.0f);
	// }
}

// copper/cu_m_soldier.qc:219
float cu_SoldierCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SoldierCheckAttack);
	float cu_chance, t0;
	// if (time < self.cu_attack_finished)
	if (G->time < self->cu_attack_finished)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (cu_enemy_range >= cu_RANGE_FAR)
	if (G->cu_enemy_range >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (!cu_CheckClearAttack()) return cu_FALSE;
	t0 = qc::cu_CheckClearAttack (self);
	if (!QI (t0))
	{
		return 0.0f;
	}
	// if (cu_enemy_range == cu_RANGE_MELEE)
	if (G->cu_enemy_range == qk::RANGE_MELEE)
	{
		// cu_chance = 0.9;
		cu_chance = 0.899999976f;
		// else if (cu_enemy_range == cu_RANGE_NEAR)
	}
	else if (G->cu_enemy_range == qk::RANGE_NEAR)
	{
		// cu_chance = 0.4;
		cu_chance = 0.400000006f;
		// else if (cu_enemy_range == cu_RANGE_MID)
	}
	else if (G->cu_enemy_range == qk::RANGE_MID)
	{
		// cu_chance = 0.05;
		cu_chance = 0.0500000007f;
		// else
		// cu_chance = 0;
	}
	else
	{
		cu_chance = 0.0f;
		// if (random () < cu_chance)
	}
	t0 = qbi::random () < cu_chance;
	if (QI (t0))
	{
		// self.cu_attack_state = cu_AS_MISSILE;
		self.set (&qfields::cu_attack_state, qk::AS_MISSILE);
		// cu_ai_attack_finished (1 + random() + random());
		t0 = 1.0f + qbi::random ();
		qc::cu_ai_attack_finished (self, t0 + qbi::random ());
		// return cu_TRUE;
		return 1.0f;
	}
	// return cu_FALSE;
	return 0.0f;
}

// copper/cu_m_soldier.qc:267
static void cu_army_cdie3_act (Ent self)
{
	// void() cu_army_cdie3 =[ $deathc3, cu_army_cdie4 ]
	// {self.solid = cu_SOLID_NOT;self.ammo_shells = 5;cu_DropBackpack();cu_ai_back(4);}
	self.set (&qfields::solid, 0.0f);
	self.set (&qfields::ammo_shells, 5.0f);
	qc::cu_DropBackpack (self);
	qc::cu_ai_back (self, 4.0f);
}

// copper/cu_m_soldier.qc:280
void cu_army_die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_die);
	float t0;
	// if (self.health < -35)
	if (self->health < -35.0f)
	{
		// cu_Gib("progs/h_guard.mdl", self.health);
		qc::cu_Gib (self, qstr::progs_h_guard_mdl, self->health);
		// self.ammo_shells = 5;
		self.set (&qfields::ammo_shells, 5.0f);
		// cu_DropBackpack();
		qc::cu_DropBackpack (self);
		// return;
		return;
	}
	// sound (self, cu_CHAN_VOICE, "soldier/death1.wav", 1, cu_ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, qstr::soldier_death1_wav, 1.0f, qk::ATTN_NORM);
	// if (random() < 0.5)
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		// cu_army_die1 ();
		game::playFrame (G->cu_army_die1);
		// }
		return;
	}
	// cu_army_cdie1 ();
	game::playFrame (G->cu_army_cdie1);
	// }
}

// copper/cu_m_soldier.qc:299
void cu_monster_army_spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_army_spawn);
	// self.classname = "monster_army";
	game::self ().set (&qfields::classname, qstr::monster_army);
	// self.solid = cu_SOLID_SLIDEBOX;
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// setmodel (self, "progs/soldier.mdl");
	bi::setmodel (G->self, qstr::progs_soldier_mdl);
	// setsize (self, '-16 -16 -24', '16 16 40');
	bi::setsize (G->self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 40.0f));
	// self.health = 35;
	game::self ().set (&qfields::health, 35.0f);
	// self.cu_th_stand = cu_army_stand1;
	game::self ().set (&qfields::cu_th_stand, G->cu_army_stand1);
	// self.cu_th_walk = cu_army_walk1;
	game::self ().set (&qfields::cu_th_walk, G->cu_army_walk1);
	// self.cu_th_run = cu_army_run1;
	game::self ().set (&qfields::cu_th_run, G->cu_army_run1);
	// self.cu_th_missile = cu_army_atk1;
	game::self ().set (&qfields::cu_th_missile, G->cu_army_atk1);
	// self.cu_th_pain = cu_army_pain;
	game::self ().set (&qfields::cu_th_pain, G->cu_army_pain);
	// self.cu_th_die = cu_army_die;
	game::self ().set (&qfields::cu_th_die, G->cu_army_die);
	// self.cu_th_checkattack = cu_SoldierCheckAttack;
	game::self ().set (&qfields::cu_th_checkattack, G->cu_SoldierCheckAttack);
	// if (self.deathtype == cu_string_null)
	if (QCPP_SEQ (E (G->self)->deathtype, G->cu_string_null))
	{
		// self.deathtype = "was shot by a Grunt";
		game::self ().set (&qfields::deathtype, qstr::was_shot_by_a_grunt);
	}
	// cu_walkmonster_start ();
	qc::cu_walkmonster_start ();
	// }
}

// copper/cu_m_soldier.qc:324
void cu_monster_army_spawner ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_army_spawner);
	// void() cu_monster_army_spawner = {cu_mon_spawner_use(cu_monster_army_spawn);}
	qc::cu_mon_spawner_use (G->cu_monster_army_spawn);
}

/*cu:QUAKED monster_army (1 0 0) (-16 -16 -24) (16 16 40) AMBUSH ? ? ? TRIGGERED NOTFOG NOTELEFRAG INSTAWAKE
Grunt, 30 health points.

Flags:
"ambush" only wake up on seeing the player, not another monster getting angry

"Triggered"	will not spawn until triggered - triggering again will wake him up. Set 'count' to make this a multi-use spawner.
"NoTfog" 	supress teleport glitter when spawned with 'triggered'
"NoTelefrag" will silently fail to spawn if doing so would telefrag an existing monster. will try again automatically 2x/second until it succeeds.
"Instawake" spawn angry at activator

Keys:
"target" entity to trigger when killed
"targetname" entity name
"movedir" set to a velocity to make the monster jump on awakening
*/
// copper/cu_m_soldier.qc:346
void cu_monster_army ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_army);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (game::self ());
	if (!QI (t0))
	{
		return;
	}
	// if (cu_nomonster()) return;
	t0 = qc::cu_nomonster (game::self ()) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// precache_model ("progs/soldier.mdl");
	bi::precache_model (qstr::progs_soldier_mdl);
	// precache_model ("progs/h_guard.mdl");
	bi::precache_model (qstr::progs_h_guard_mdl);
	// precache_model ("progs/gib1.mdl");
	bi::precache_model (qstr::progs_gib1_mdl);
	// precache_model ("progs/gib2.mdl");
	bi::precache_model (qstr::progs_gib2_mdl);
	// precache_model ("progs/gib3.mdl");
	bi::precache_model (qstr::progs_gib3_mdl);
	// precache_sound ("soldier/death1.wav");
	bi::precache_sound (qstr::soldier_death1_wav);
	// precache_sound ("soldier/idle.wav");
	bi::precache_sound (qstr::soldier_idle_wav);
	// precache_sound ("soldier/pain1.wav");
	bi::precache_sound (qstr::soldier_pain1_wav);
	// precache_sound ("soldier/pain2.wav");
	bi::precache_sound (qstr::soldier_pain2_wav);
	// precache_sound ("soldier/sattck1.wav");
	bi::precache_sound (qstr::soldier_sattck1_wav);
	// precache_sound ("soldier/sight1.wav");
	bi::precache_sound (qstr::soldier_sight1_wav);
	// precache_sound ("player/udeath.wav");  // gib death
	bi::precache_sound (qstr::player_udeath_wav);
	// self.health = 35;
	game::self ().set (&qfields::health, 35.0f);
	// setsize (self, '-16 -16 -24', '16 16 40');
	bi::setsize (G->self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 40.0f));
	// if ( cu_monster_spawnsetup( cu_monster_army_spawner ) ) return;
	t0 = qc::cu_monster_spawnsetup (game::self (), G->cu_monster_army_spawner) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// cu_addmonster(1);
	qc::cu_addmonster (game::self (), 1.0f);
	// cu_monster_army_spawn();
	qc::cu_monster_army_spawn ();
	// }
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_cu_m_soldier[] = {
	// copper/cu_m_soldier.qc:50
	{fnum::cu_army_stand1, 0, fnum::cu_army_stand2, [] (Ent) { qc::cu_ai_stand (); }}, // $stand1
	{fnum::cu_army_stand2, 1, fnum::cu_army_stand3, [] (Ent) { qc::cu_ai_stand (); }}, // $stand2
	{fnum::cu_army_stand3, 2, fnum::cu_army_stand4, [] (Ent) { qc::cu_ai_stand (); }}, // $stand3
	{fnum::cu_army_stand4, 3, fnum::cu_army_stand5, [] (Ent) { qc::cu_ai_stand (); }}, // $stand4
	{fnum::cu_army_stand5, 4, fnum::cu_army_stand6, [] (Ent) { qc::cu_ai_stand (); }}, // $stand5
	{fnum::cu_army_stand6, 5, fnum::cu_army_stand7, [] (Ent) { qc::cu_ai_stand (); }}, // $stand6
	{fnum::cu_army_stand7, 6, fnum::cu_army_stand8, [] (Ent) { qc::cu_ai_stand (); }}, // $stand7
	{fnum::cu_army_stand8, 7, fnum::cu_army_stand1, [] (Ent) { qc::cu_ai_stand (); }}, // $stand8

	// copper/cu_m_soldier.qc:59
	{fnum::cu_army_walk1, 90, fnum::cu_army_walk2, cu_army_walk1_act}, // $prowl_1
	{fnum::cu_army_walk2, 91, fnum::cu_army_walk3, [] (Ent) { qc::cu_ai_walk (1.0f); }}, // $prowl_2
	{fnum::cu_army_walk3, 92, fnum::cu_army_walk4, [] (Ent) { qc::cu_ai_walk (1.0f); }}, // $prowl_3
	{fnum::cu_army_walk4, 93, fnum::cu_army_walk5, [] (Ent) { qc::cu_ai_walk (1.0f); }}, // $prowl_4
	{fnum::cu_army_walk5, 94, fnum::cu_army_walk6, [] (Ent) { qc::cu_ai_walk (2.0f); }}, // $prowl_5
	{fnum::cu_army_walk6, 95, fnum::cu_army_walk7, [] (Ent) { qc::cu_ai_walk (3.0f); }}, // $prowl_6
	{fnum::cu_army_walk7, 96, fnum::cu_army_walk8, [] (Ent) { qc::cu_ai_walk (4.0f); }}, // $prowl_7
	{fnum::cu_army_walk8, 97, fnum::cu_army_walk9, [] (Ent) { qc::cu_ai_walk (4.0f); }}, // $prowl_8
	{fnum::cu_army_walk9, 98, fnum::cu_army_walk10, [] (Ent) { qc::cu_ai_walk (2.0f); }}, // $prowl_9
	{fnum::cu_army_walk10, 99, fnum::cu_army_walk11, [] (Ent) { qc::cu_ai_walk (2.0f); }}, // $prowl_10
	{fnum::cu_army_walk11, 100, fnum::cu_army_walk12, [] (Ent) { qc::cu_ai_walk (2.0f); }}, // $prowl_11
	{fnum::cu_army_walk12, 101, fnum::cu_army_walk13, [] (Ent) { qc::cu_ai_walk (1.0f); }}, // $prowl_12
	{fnum::cu_army_walk13, 102, fnum::cu_army_walk14, [] (Ent) { qc::cu_ai_walk (0.0f); }}, // $prowl_13
	{fnum::cu_army_walk14, 103, fnum::cu_army_walk15, [] (Ent) { qc::cu_ai_walk (1.0f); }}, // $prowl_14
	{fnum::cu_army_walk15, 104, fnum::cu_army_walk16, [] (Ent) { qc::cu_ai_walk (1.0f); }}, // $prowl_15
	{fnum::cu_army_walk16, 105, fnum::cu_army_walk17, [] (Ent) { qc::cu_ai_walk (1.0f); }}, // $prowl_16
	{fnum::cu_army_walk17, 106, fnum::cu_army_walk18, [] (Ent) { qc::cu_ai_walk (3.0f); }}, // $prowl_17
	{fnum::cu_army_walk18, 107, fnum::cu_army_walk19, [] (Ent) { qc::cu_ai_walk (3.0f); }}, // $prowl_18
	{fnum::cu_army_walk19, 108, fnum::cu_army_walk20, [] (Ent) { qc::cu_ai_walk (3.0f); }}, // $prowl_19
	{fnum::cu_army_walk20, 109, fnum::cu_army_walk21, [] (Ent) { qc::cu_ai_walk (3.0f); }}, // $prowl_20
	{fnum::cu_army_walk21, 110, fnum::cu_army_walk22, [] (Ent) { qc::cu_ai_walk (2.0f); }}, // $prowl_21
	{fnum::cu_army_walk22, 111, fnum::cu_army_walk23, [] (Ent) { qc::cu_ai_walk (1.0f); }}, // $prowl_22
	{fnum::cu_army_walk23, 112, fnum::cu_army_walk24, [] (Ent) { qc::cu_ai_walk (1.0f); }}, // $prowl_23
	{fnum::cu_army_walk24, 113, fnum::cu_army_walk1, [] (Ent) { qc::cu_ai_walk (1.0f); }}, // $prowl_24

	// copper/cu_m_soldier.qc:87
	{fnum::cu_army_run1, 73, fnum::cu_army_run2, cu_army_run1_act}, // $run1
	{fnum::cu_army_run2, 74, fnum::cu_army_run3, [] (Ent) { qc::cu_ai_run (15.0f); }}, // $run2
	{fnum::cu_army_run3, 75, fnum::cu_army_run4, [] (Ent) { qc::cu_ai_run (10.0f); }}, // $run3
	{fnum::cu_army_run4, 76, fnum::cu_army_run5, [] (Ent) { qc::cu_ai_run (10.0f); }}, // $run4
	{fnum::cu_army_run5, 77, fnum::cu_army_run6, [] (Ent) { qc::cu_ai_run (8.0f); }}, // $run5
	{fnum::cu_army_run6, 78, fnum::cu_army_run7, [] (Ent) { qc::cu_ai_run (15.0f); }}, // $run6
	{fnum::cu_army_run7, 79, fnum::cu_army_run8, [] (Ent) { qc::cu_ai_run (10.0f); }}, // $run7
	{fnum::cu_army_run8, 80, fnum::cu_army_run1, [] (Ent) { qc::cu_ai_run (8.0f); }}, // $run8

	// copper/cu_m_soldier.qc:99
	{fnum::cu_army_atk1, 81, fnum::cu_army_atk2, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_face (self); }}, // $shoot1
	{fnum::cu_army_atk2, 82, fnum::cu_army_atk3, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_face (self); }}, // $shoot2
	{fnum::cu_army_atk3, 83, fnum::cu_army_atk4, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_face (self); qc::cu_army_aim (self); }}, // $shoot3
	{fnum::cu_army_atk4, 84, fnum::cu_army_atk5, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_face (self); }}, // $shoot4
	{fnum::cu_army_atk5, 85, fnum::cu_army_atk6, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_face (game::self ()); qc::cu_army_fire (); }}, // $shoot5
	{fnum::cu_army_atk6, 86, fnum::cu_army_atk7, [] (Ent self) { qc::cu_ai_face (self); }}, // $shoot6
	{fnum::cu_army_atk7, 87, fnum::cu_army_atk8, [] (Ent self) { QCPP_VM (); qc::cu_ai_face (self); qc::cu_ai_check_refire (self, G->cu_army_atk3); }}, // $shoot7
	{fnum::cu_army_atk8, 88, fnum::cu_army_atk9, cu_army_atk8_act}, // $shoot8
	{fnum::cu_army_atk9, 89, fnum::cu_army_run1, [] (Ent self) { qc::cu_ai_face (self); }}, // $shoot9

	// copper/cu_m_soldier.qc:110
	{fnum::cu_army_pain1, 40, fnum::cu_army_pain2}, // $pain1
	{fnum::cu_army_pain2, 41, fnum::cu_army_pain3}, // $pain2
	{fnum::cu_army_pain3, 42, fnum::cu_army_pain4}, // $pain3
	{fnum::cu_army_pain4, 43, fnum::cu_army_pain5}, // $pain4
	{fnum::cu_army_pain5, 44, fnum::cu_army_pain6}, // $pain5
	{fnum::cu_army_pain6, 45, fnum::cu_army_run1, [] (Ent self) { qc::cu_ai_pain (self, 1.0f); }}, // $pain6

	// copper/cu_m_soldier.qc:117
	{fnum::cu_army_painb1, 46, fnum::cu_army_painb2}, // $painb1
	{fnum::cu_army_painb2, 47, fnum::cu_army_painb3, [] (Ent self) { qc::cu_ai_painforward (self, 13.0f); }}, // $painb2
	{fnum::cu_army_painb3, 48, fnum::cu_army_painb4, [] (Ent self) { qc::cu_ai_painforward (self, 9.0f); }}, // $painb3
	{fnum::cu_army_painb4, 49, fnum::cu_army_painb5}, // $painb4
	{fnum::cu_army_painb5, 50, fnum::cu_army_painb6}, // $painb5
	{fnum::cu_army_painb6, 51, fnum::cu_army_painb7}, // $painb6
	{fnum::cu_army_painb7, 52, fnum::cu_army_painb8}, // $painb7
	{fnum::cu_army_painb8, 53, fnum::cu_army_painb9}, // $painb8
	{fnum::cu_army_painb9, 54, fnum::cu_army_painb10}, // $painb9
	{fnum::cu_army_painb10, 55, fnum::cu_army_painb11}, // $painb10
	{fnum::cu_army_painb11, 56, fnum::cu_army_painb12}, // $painb11
	{fnum::cu_army_painb12, 57, fnum::cu_army_painb13, [] (Ent self) { qc::cu_ai_pain (self, 2.0f); }}, // $painb12
	{fnum::cu_army_painb13, 58, fnum::cu_army_painb14}, // $painb13
	{fnum::cu_army_painb14, 59, fnum::cu_army_run1}, // $painb14

	// copper/cu_m_soldier.qc:132
	{fnum::cu_army_painc1, 60, fnum::cu_army_painc2}, // $painc1
	{fnum::cu_army_painc2, 61, fnum::cu_army_painc3, [] (Ent self) { qc::cu_ai_pain (self, 1.0f); }}, // $painc2
	{fnum::cu_army_painc3, 62, fnum::cu_army_painc4}, // $painc3
	{fnum::cu_army_painc4, 63, fnum::cu_army_painc5}, // $painc4
	{fnum::cu_army_painc5, 64, fnum::cu_army_painc6, [] (Ent self) { qc::cu_ai_painforward (self, 1.0f); }}, // $painc5
	{fnum::cu_army_painc6, 65, fnum::cu_army_painc7, [] (Ent self) { qc::cu_ai_painforward (self, 1.0f); }}, // $painc6
	{fnum::cu_army_painc7, 66, fnum::cu_army_painc8}, // $painc7
	{fnum::cu_army_painc8, 67, fnum::cu_army_painc9, [] (Ent self) { qc::cu_ai_pain (self, 1.0f); }}, // $painc8
	{fnum::cu_army_painc9, 68, fnum::cu_army_painc10, [] (Ent self) { qc::cu_ai_painforward (self, 4.0f); }}, // $painc9
	{fnum::cu_army_painc10, 69, fnum::cu_army_painc11, [] (Ent self) { qc::cu_ai_painforward (self, 3.0f); }}, // $painc10
	{fnum::cu_army_painc11, 70, fnum::cu_army_painc12, [] (Ent self) { qc::cu_ai_painforward (self, 6.0f); }}, // $painc11
	{fnum::cu_army_painc12, 71, fnum::cu_army_painc13, [] (Ent self) { qc::cu_ai_painforward (self, 8.0f); }}, // $painc12
	{fnum::cu_army_painc13, 72, fnum::cu_army_run1}, // $painc13

	// copper/cu_m_soldier.qc:253
	{fnum::cu_army_die1, 8, fnum::cu_army_die2}, // $death1
	{fnum::cu_army_die2, 9, fnum::cu_army_die3}, // $death2
	{fnum::cu_army_die3, 10, fnum::cu_army_die4, [] (Ent self) { self.set (&qfields::solid, 0.0f); self.set (&qfields::ammo_shells, 5.0f); qc::cu_DropBackpack (self); }}, // $death3
	{fnum::cu_army_die4, 11, fnum::cu_army_die5}, // $death4
	{fnum::cu_army_die5, 12, fnum::cu_army_die6}, // $death5
	{fnum::cu_army_die6, 13, fnum::cu_army_die7}, // $death6
	{fnum::cu_army_die7, 14, fnum::cu_army_die8}, // $death7
	{fnum::cu_army_die8, 15, fnum::cu_army_die9}, // $death8
	{fnum::cu_army_die9, 16, fnum::cu_army_die10}, // $death9
	{fnum::cu_army_die10, 17, fnum::cu_SUB_Null}, // $death10

	// copper/cu_m_soldier.qc:265
	{fnum::cu_army_cdie1, 18, fnum::cu_army_cdie2}, // $deathc1
	{fnum::cu_army_cdie2, 19, fnum::cu_army_cdie3, [] (Ent self) { qc::cu_ai_back (self, 5.0f); }}, // $deathc2
	{fnum::cu_army_cdie3, 20, fnum::cu_army_cdie4, cu_army_cdie3_act}, // $deathc3
	{fnum::cu_army_cdie4, 21, fnum::cu_army_cdie5, [] (Ent self) { qc::cu_ai_back (self, 13.0f); }}, // $deathc4
	{fnum::cu_army_cdie5, 22, fnum::cu_army_cdie6, [] (Ent self) { qc::cu_ai_back (self, 3.0f); }}, // $deathc5
	{fnum::cu_army_cdie6, 23, fnum::cu_army_cdie7, [] (Ent self) { qc::cu_ai_back (self, 4.0f); }}, // $deathc6
	{fnum::cu_army_cdie7, 24, fnum::cu_army_cdie8}, // $deathc7
	{fnum::cu_army_cdie8, 25, fnum::cu_army_cdie9}, // $deathc8
	{fnum::cu_army_cdie9, 26, fnum::cu_army_cdie10}, // $deathc9
	{fnum::cu_army_cdie10, 27, fnum::cu_army_cdie11}, // $deathc10
	{fnum::cu_army_cdie11, 28, fnum::cu_SUB_Null}, // $deathc11
};
// clang-format on
extern const game::FrameTable cu_m_soldier_frames {frames_cu_m_soldier, (int)Q_COUNTOF (frames_cu_m_soldier)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_army_pain ()
{
	float* const qg = qcvm->globals;
	qc::cu_army_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void cu_army_aim ()
{
	float* const qg = qcvm->globals;
	qc::cu_army_aim (game::self ());
	QCPP_DONEG ();
}
void cu_army_fire ()
{
	float* const qg = qcvm->globals;
	qc::cu_army_fire ();
	QCPP_DONEG ();
}
void cu_SoldierCheckAttack ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_SoldierCheckAttack (game::self ());
}
void cu_army_die ()
{
	float* const qg = qcvm->globals;
	qc::cu_army_die (game::self ());
	QCPP_DONEG ();
}
void cu_monster_army_spawn ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_army_spawn ();
	QCPP_DONEG ();
}
void cu_monster_army_spawner ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_army_spawner ();
	QCPP_DONEG ();
}
void cu_monster_army ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_army ();
	QCPP_DONEG ();
}
} // namespace qct
