// orig_mon_soldier.cpp -- the game code of QuakeC's orig_mon_soldier.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/orig_mon_soldier.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/items.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_mg3.h"
#include "decls/weapons.h"
#include "gview/orig_mon_soldier.h"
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
constexpr int army_stand1 = 5988;
constexpr int army_stand2 = 5989;
constexpr int army_stand3 = 5990;
constexpr int army_stand4 = 5991;
constexpr int army_stand5 = 5992;
constexpr int army_stand6 = 5993;
constexpr int army_stand7 = 5994;
constexpr int army_stand8 = 5995;
constexpr int army_walk1 = 5996;
constexpr int army_walk2 = 5997;
constexpr int army_walk3 = 5998;
constexpr int army_walk4 = 5999;
constexpr int army_walk5 = 6000;
constexpr int army_walk6 = 6001;
constexpr int army_walk7 = 6002;
constexpr int army_walk8 = 6003;
constexpr int army_walk9 = 6004;
constexpr int army_walk10 = 6005;
constexpr int army_walk11 = 6006;
constexpr int army_walk12 = 6007;
constexpr int army_walk13 = 6008;
constexpr int army_walk14 = 6009;
constexpr int army_walk15 = 6010;
constexpr int army_walk16 = 6011;
constexpr int army_walk17 = 6012;
constexpr int army_walk18 = 6013;
constexpr int army_walk19 = 6014;
constexpr int army_walk20 = 6015;
constexpr int army_walk21 = 6016;
constexpr int army_walk22 = 6017;
constexpr int army_walk23 = 6018;
constexpr int army_walk24 = 6019;
constexpr int army_run1 = 6020;
constexpr int army_run2 = 6021;
constexpr int army_run3 = 6022;
constexpr int army_run4 = 6023;
constexpr int army_run5 = 6024;
constexpr int army_run6 = 6025;
constexpr int army_run7 = 6026;
constexpr int army_run8 = 6027;
constexpr int army_atk1 = 6028;
constexpr int army_atk2 = 6029;
constexpr int army_atk3 = 6030;
constexpr int army_atk4 = 6031;
constexpr int army_atk5 = 6032;
constexpr int army_atk6 = 6033;
constexpr int army_atk7 = 6034;
constexpr int army_atk8 = 6035;
constexpr int army_atk9 = 6036;
constexpr int army_shove1 = 6037;
constexpr int army_shove2 = 6038;
constexpr int army_shove3 = 6039;
constexpr int army_shove4 = 6040;
constexpr int army_shove5 = 6041;
constexpr int army_shove6 = 6042;
constexpr int army_pain1 = 6043;
constexpr int army_pain2 = 6044;
constexpr int army_pain3 = 6045;
constexpr int army_pain4 = 6046;
constexpr int army_pain5 = 6047;
constexpr int army_pain6 = 6048;
constexpr int army_painb1 = 6049;
constexpr int army_painb2 = 6050;
constexpr int army_painb3 = 6051;
constexpr int army_painb4 = 6052;
constexpr int army_painb5 = 6053;
constexpr int army_painb6 = 6054;
constexpr int army_painb7 = 6055;
constexpr int army_painb8 = 6056;
constexpr int army_painb9 = 6057;
constexpr int army_painb10 = 6058;
constexpr int army_painb11 = 6059;
constexpr int army_painb12 = 6060;
constexpr int army_painb13 = 6061;
constexpr int army_painb14 = 6062;
constexpr int army_painc1 = 6063;
constexpr int army_painc2 = 6064;
constexpr int army_painc3 = 6065;
constexpr int army_painc4 = 6066;
constexpr int army_painc5 = 6067;
constexpr int army_painc6 = 6068;
constexpr int army_painc7 = 6069;
constexpr int army_painc8 = 6070;
constexpr int army_painc9 = 6071;
constexpr int army_painc10 = 6072;
constexpr int army_painc11 = 6073;
constexpr int army_painc12 = 6074;
constexpr int army_painc13 = 6075;
constexpr int army_pain = 6076;
constexpr int army_burst_round = 6077;
constexpr int army_burst = 6078;
constexpr int army_fire = 6079;
constexpr int SoldierDrop = 6080;
constexpr int army_die1 = 6081;
constexpr int army_die2 = 6082;
constexpr int army_die3 = 6083;
constexpr int army_die4 = 6084;
constexpr int army_die5 = 6085;
constexpr int army_die6 = 6086;
constexpr int army_die7 = 6087;
constexpr int army_die8 = 6088;
constexpr int army_die9 = 6089;
constexpr int army_die10 = 6090;
constexpr int army_cdie1 = 6091;
constexpr int army_cdie2 = 6092;
constexpr int army_cdie3 = 6093;
constexpr int army_cdie4 = 6094;
constexpr int army_cdie5 = 6095;
constexpr int army_cdie6 = 6096;
constexpr int army_cdie7 = 6097;
constexpr int army_cdie8 = 6098;
constexpr int army_cdie9 = 6099;
constexpr int army_cdie10 = 6100;
constexpr int army_cdie11 = 6101;
constexpr int army_die = 6102;
constexpr int monster_army_precache = 6103;
constexpr int monster_army = 6104;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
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
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// orig_mon_soldier.qc:58
static void army_walk1_act (Ent)
{
	QCPP_VM ();
	// void()    army_walk1    =[    $prowl_1,    army_walk2    ] {
	bool t0;
	// if(random() < 0.2)
	t0 = qbi::random () < 0.200000003f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "soldier/idle.wav", 1, ATTN_IDLE);
		qc::sound (G->self, qk::CHAN_VOICE, qstr::soldier_idle_wav, 1.0f, qk::ATTN_IDLE);
	}
	// ai_walk(1);};
	qc::ai_walk (1.0f);
}

// orig_mon_soldier.qc:86
static void army_run1_act (Ent)
{
	QCPP_VM ();
	// void()    army_run1    =[    $run1,        army_run2    ] {
	bool t0;
	// if(random() < 0.2)
	t0 = qbi::random () < 0.200000003f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "soldier/idle.wav", 1, ATTN_IDLE);
		qc::sound (G->self, qk::CHAN_VOICE, qstr::soldier_idle_wav, 1.0f, qk::ATTN_IDLE);
	}
	// ai_run(11);};
	qc::ai_run (11.0f);
}

// orig_mon_soldier.qc:102
static void army_atk5_act (Ent)
{
	QCPP_VM ();
	// void()    army_atk5    =[    $shoot5,    army_atk6    ] {ai_face();
	float t0;
	qc::ai_face (game::self ());
	// if(VR_AimCone_Wait(army_atk5, VR_AIM_NARROW)) return; // QVR: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (game::self (), G->army_atk5, qk::VR_AIM_NARROW) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// army_fire();
	qc::army_fire ();
	// self.effects = self.effects | EF_MUZZLEFLASH;};
	game::self ().set (&qfields::effects, (float)((int)E (G->self)->effects | (int)qk::EF_MUZZLEFLASH));
}

// orig_mon_soldier.qc:157
void army_pain (Ent self, Ent, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_pain);
	float r, t0;
	// if(self.pain_finished > time)
	if (self->pain_finished > G->time)
	{
		// return;
		return;
	}
	// if(MG3_ShrugsOff(100, damage))
	t0 = qc::MG3_ShrugsOff (100.0f, damage) != 0.0f;
	if (QI (t0))
	{
		// return; // QVR: Dawn of the Machine's skill 3 (vr_mg3_bn.qc)
		return;
	}
	// r = random();
	r = qbi::random ();
	// if(r < 0.2)
	if (r < 0.200000003f)
	{
		// self.pain_finished = time + 0.6;
		self.set (&qfields::pain_finished, G->time + 0.600000024f);
		// army_pain1();
		game::playFrame (G->army_pain1);
		// sound(self, CHAN_VOICE, "soldier/pain1.wav", 1, ATTN_NORM);
		qc::sound (self, qk::CHAN_VOICE, qstr::soldier_pain1_wav, 1.0f, qk::ATTN_NORM);
		// };
		return;
	}
	// else if(r < 0.6)
	if (r < 0.600000024f)
	{
		// self.pain_finished = time + 1.1;
		self.set (&qfields::pain_finished, G->time + 1.10000002f);
		// army_painb1();
		game::playFrame (G->army_painb1);
		// sound(self, CHAN_VOICE, "soldier/pain2.wav", 1, ATTN_NORM);
		qc::sound (self, qk::CHAN_VOICE, qstr::soldier_pain2_wav, 1.0f, qk::ATTN_NORM);
		// };
		return;
	}
	// self.pain_finished = time + 1.1;
	self.set (&qfields::pain_finished, G->time + 1.10000002f);
	// army_painc1();
	game::playFrame (G->army_painc1);
	// sound(self, CHAN_VOICE, "soldier/pain2.wav", 1, ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, qstr::soldier_pain2_wav, 1.0f, qk::ATTN_NORM);
	// };
}

// orig_mon_soldier.qc:195
void army_burst_round ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_burst_round);
	glm::vec3 dir, v0;
	// ai_face();
	qc::ai_face (game::self ());
	// if(self.enemy == world)
	if (E (G->self)->enemy == G->world)
	{
		// return;
		return;
	}
	// sound(self, CHAN_AUTO, VR_BurstSound(), 1, ATTN_NORM); // (not its weapon channel: each round's tail rings on)
	I (OFS_RETURN) = qc::VR_BurstSound ().id ();
	qc::sound (G->self, qk::CHAN_AUTO, game::Str (QI (F (OFS_RETURN))), 1.0f, qk::ATTN_NORM);
	// dir = self.enemy.origin - self.enemy.velocity * 0.2; // as the shotgun: aimed a little behind a moving target
	v0 = E (E (G->self)->enemy)->origin;
	dir = v0 - (E (E (G->self)->enemy)->velocity * 0.200000003f);
	// dir = normalize(dir - self.origin);
	dir = qbi::normalize (dir - E (G->self)->origin);
	// vr_pellet_damage = cvar_hget(cvarh_vr_grunt_burst_damage);
	G->vr_pellet_damage = qbi::cvar_hget (G->cvarh_vr_grunt_burst_damage);
	// EnemyFireBullets(1, dir, VR_GRUNT_BURST_SPREAD);
	qc::EnemyFireBullets (1.0f, dir, qk::VR_GRUNT_BURST_SPREAD);
	// vr_pellet_damage = 0;
	G->vr_pellet_damage = 0.0f;
	// vr_agr_shots_grunt = vr_agr_shots_grunt + 1; // (the tests: vr_armedrepl_test.qc)
	G->vr_agr_shots_grunt = G->vr_agr_shots_grunt + 1.0f;
	// self.damage_weapon = IT_SHOTGUN; // HONEY
	game::self ().set (&qfields::damage_weapon, qk::IT_SHOTGUN);
	// };
}

// orig_mon_soldier.qc:215
void army_burst ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_burst);
	float t0;
	// if(!cvar_hget(cvarh_vr_grunt_burst))
	t0 = qbi::cvar_hget (G->cvarh_vr_grunt_burst);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// army_burst_round();
	qc::army_burst_round ();
	// self.effects = self.effects | EF_MUZZLEFLASH;
	game::self ().set (&qfields::effects, (float)((int)E (G->self)->effects | (int)qk::EF_MUZZLEFLASH));
	// };
}

// orig_mon_soldier.qc:225
void army_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_fire);
	float t0;
	int en;
	glm::vec3 dir;
	// if(cvar_hget(cvarh_vr_grunt_burst))
	t0 = qbi::cvar_hget (G->cvarh_vr_grunt_burst) != 0.0f;
	if (QI (t0))
	{
		// army_burst_round();
		qc::army_burst_round ();
		// return;
		return;
	}
	// ai_face();
	qc::ai_face (game::self ());
	// sound(self, CHAN_WEAPON, "soldier/sattck1.wav", 1, ATTN_NORM);
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::soldier_sattck1_wav, 1.0f, qk::ATTN_NORM);
	// en = self.enemy;
	en = E (G->self)->enemy.ofs ();
	// dir = en.origin - en.velocity*0.2;
	dir = E (en)->origin - (E (en)->velocity * 0.200000003f);
	// dir = normalize(dir - self.origin);
	dir = qbi::normalize (dir - E (G->self)->origin);
	// EnemyFireBullets(4, dir, '0.1 0.1 0');
	qc::EnemyFireBullets (4.0f, dir, glm::vec3 (0.100000001f, 0.100000001f, 0.0f));
	// vr_agr_shots_grunt = vr_agr_shots_grunt + 1; // (the tests: vr_armedrepl_test.qc)
	G->vr_agr_shots_grunt = G->vr_agr_shots_grunt + 1.0f;
	// self.damage_weapon = IT_SHOTGUN;
	game::self ().set (&qfields::damage_weapon, qk::IT_SHOTGUN);
	// };
}

// orig_mon_soldier.qc:256
void SoldierDrop ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SoldierDrop);
	const Ent self = game::self ();
	int entPlayer, t0;
	// entPlayer = FindEntPlayerForDrop();
	entPlayer = qc::FindEntPlayerForDrop ().ofs ();
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// if(VR_AG_SoldierDrop())
	t0 = QI (qc::VR_AG_SoldierDrop (self) != 0.0f);
	if (t0)
	{
		// return; // VR: an armed grunt's loot: its reserve's ammo (vr_armedgrunt.qc; its weapon fell as it died)
		return;
	}
	// if(self.vr_dummy_dead)
	if (self->vr_dummy_dead != 0.0f)
	{
		// return; // VR: the firing range's training dummy killed as a grunt (vr_dummy.qc): no loot
		return;
	}
	// self.ammo_shells = 5;
	self.set (&qfields::ammo_shells, 5.0f);
	// DropBackpack();
	qc::DropBackpack (self);
	// if(entPlayer != world && ShouldDropEnemyWpn(0.45))
	t0 = QI (entPlayer != G->world.ofs ());
	if (t0)
	{
		F (OFS_RETURN) = qc::ShouldDropEnemyWpn (0.449999988f);
	}
	if (QF (t0) && F (OFS_RETURN))
	{
		// if(!TryEnemyDrop(self, entPlayer, WID_AXE, 0.2))
		t0 = QI (qc::TryEnemyDrop (G->self, Ent (entPlayer), 2.0f, 0.200000003f));
		if (!t0)
		{
			// if(!TryEnemyDrop(self, entPlayer, WID_SHOTGUN, 0.4))
			t0 = QI (qc::TryEnemyDrop (G->self, Ent (entPlayer), 4.0f, 0.400000006f));
			if (!t0)
			{
				// if(!TryEnemyDrop(self, entPlayer, WID_SUPER_SHOTGUN, 0.6))
				t0 = QI (qc::TryEnemyDrop (G->self, Ent (entPlayer), 5.0f, 0.600000024f));
				if (!t0)
				{
				}
				// }
			}
		}
	}
}

// orig_mon_soldier.qc:313
void army_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_die);
	const Ent self = game::self ();
	float t0;
	// if(!VR_AG_Dying())
	t0 = qc::VR_AG_Dying ();
	if (!QI (t0))
	{
		// VR_DropEnemyGun(WID_GRUNTGUN);
		qc::VR_DropEnemyGun (self, 15.0f);
	}
	// if(self.health < -35)
	if (self->health < -35.0f)
	{
		// sound(self, CHAN_VOICE, "player/udeath.wav", 1, ATTN_NORM);
		qc::sound (G->self, qk::CHAN_VOICE, qstr::player_udeath_wav, 1.0f, qk::ATTN_NORM);
		// ThrowHead ("progs/h_guard.mdl", self.health);
		qc::ThrowHead (self, qstr::progs_h_guard_mdl, self->health);
		// ThrowGib("progs/gib1.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib1_mdl, self->health);
		// ThrowGib("progs/gib2.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib2_mdl, self->health);
		// ThrowGib("progs/gib3.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib3_mdl, self->health);
		// SoldierDrop();
		qc::SoldierDrop ();
		// return;
		return;
	}
	// sound(self, CHAN_VOICE, "soldier/death1.wav", 1, ATTN_NORM);
	qc::sound (G->self, qk::CHAN_VOICE, qstr::soldier_death1_wav, 1.0f, qk::ATTN_NORM);
	// if(random() < 0.5)
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		// army_die1();
		game::playFrame (G->army_die1);
		// };
		return;
	}
	// army_cdie1();
	game::playFrame (G->army_cdie1);
	// };
}

// orig_mon_soldier.qc:343
void monster_army_precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_army_precache);
	// precache_model("progs/soldier.mdl");
	bi::precache_model (qstr::progs_soldier_mdl);
	// precache_model("progs/h_guard.mdl");
	bi::precache_model (qstr::progs_h_guard_mdl);
	// precache_model("progs/gib1.mdl");
	bi::precache_model (qstr::progs_gib1_mdl);
	// precache_model("progs/gib2.mdl");
	bi::precache_model (qstr::progs_gib2_mdl);
	// precache_model("progs/gib3.mdl");
	bi::precache_model (qstr::progs_gib3_mdl);
	// precache_sound("soldier/death1.wav");
	bi::precache_sound (qstr::soldier_death1_wav);
	// precache_sound("soldier/idle.wav");
	bi::precache_sound (qstr::soldier_idle_wav);
	// precache_sound("soldier/pain1.wav");
	bi::precache_sound (qstr::soldier_pain1_wav);
	// precache_sound("soldier/pain2.wav");
	bi::precache_sound (qstr::soldier_pain2_wav);
	// precache_sound("soldier/sattck1.wav");
	bi::precache_sound (qstr::soldier_sattck1_wav);
	// precache_sound("soldier/sight1.wav");
	bi::precache_sound (qstr::soldier_sight1_wav);
	// precache_sound("player/udeath.wav");        // gib death
	bi::precache_sound (qstr::player_udeath_wav);
	// }
}

/*QUAKED monster_army (1 0 0) (-16 -16 -24) (16 16 40) Ambush
*/
// orig_mon_soldier.qc:364
void monster_army ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_army);
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	float t0;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited (game::self ()) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// if(VR_AGR_Replace(0)) return; // VR: its armed version in its place, its own rifle (vr_agrunt_repl: vr_armedrepl.qc)
	t0 = qc::VR_AGR_Replace (0.0f) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// monster_army_precache();
	qc::monster_army_precache ();
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE)) && !self.cnt){
	t0 = !qc::VR_OtherFlags ();
	if (QI (t0))
	{
		t1 = (float)((int)E (G->self)->spawnflags & (int)qk::SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE);
	}
	if ((t0 && t1) && !E (G->self)->cnt)
	{
		// self.cnt = -1;
		game::self ().set (&qfields::cnt, -1.0f);
	}
	// self.health = 30;
	game::self ().set (&qfields::health, 30.0f);
	// self.th_stand = army_stand1;
	game::self ().set (&qfields::th_stand, G->army_stand1);
	// self.th_walk = army_walk1;
	game::self ().set (&qfields::th_walk, G->army_walk1);
	// self.th_run = army_run1;
	game::self ().set (&qfields::th_run, G->army_run1);
	// self.th_missile = army_atk1;
	game::self ().set (&qfields::th_missile, G->army_atk1);
	// self.th_vrshove = army_shove1;
	game::self ().set (&qfields::th_vrshove, G->army_shove1);
	// self.th_pain = army_pain;
	game::self ().set (&qfields::th_pain, G->army_pain);
	// self.th_die = army_die;
	game::self ().set (&qfields::th_die, G->army_die);
	// monster_add_to_counter();
	qc::monster_add_to_counter (game::self ());
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN)))
	if (!qc::VR_OtherFlags () && (float)((int)E (G->self)->spawnflags & (int)qk::SPAWNFLAG_TRIGGER_SPAWN))
	{
		// self.use = army_start;
		game::self ().set (&qfields::use, G->army_start);
		// return;
		return;
	}
	// self.solid = SOLID_SLIDEBOX;
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	game::self ().set (&qfields::movetype, qk::MOVETYPE_STEP);
	// setmodel(self, "progs/soldier.mdl");
	bi::setmodel (G->self, qstr::progs_soldier_mdl);
	// setsize(self, '-12 -12 -24', '12 12 27');
	bi::setsize (G->self, glm::vec3 (-12.0f, -12.0f, -24.0f), glm::vec3 (12.0f, 12.0f, 27.0f));
	// VR_Knockdown_SetupOwn(cvarh_vr_knockdown_chance_army, $painb7, army_painb7); // VR: knocked down (vr_knockdown.qc): sat on the floor: painb7 on rises
	qc::VR_Knockdown_SetupOwn (game::self (), G->cvarh_vr_knockdown_chance_army, 52.0f, G->army_painb7);
	// walkmonster_start();
	qc::walkmonster_start (game::self ());
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_orig_mon_soldier[] = {
	// orig_mon_soldier.qc:49
	{fnum::army_stand1, 0, fnum::army_stand2, [] (Ent) { qc::ai_stand (); }}, // $stand1
	{fnum::army_stand2, 1, fnum::army_stand3, [] (Ent) { qc::ai_stand (); }}, // $stand2
	{fnum::army_stand3, 2, fnum::army_stand4, [] (Ent) { qc::ai_stand (); }}, // $stand3
	{fnum::army_stand4, 3, fnum::army_stand5, [] (Ent) { qc::ai_stand (); }}, // $stand4
	{fnum::army_stand5, 4, fnum::army_stand6, [] (Ent) { qc::ai_stand (); }}, // $stand5
	{fnum::army_stand6, 5, fnum::army_stand7, [] (Ent) { qc::ai_stand (); }}, // $stand6
	{fnum::army_stand7, 6, fnum::army_stand8, [] (Ent) { qc::ai_stand (); }}, // $stand7
	{fnum::army_stand8, 7, fnum::army_stand1, [] (Ent) { qc::ai_stand (); }}, // $stand8

	// orig_mon_soldier.qc:58
	{fnum::army_walk1, 90, fnum::army_walk2, army_walk1_act}, // $prowl_1
	{fnum::army_walk2, 91, fnum::army_walk3, [] (Ent) { qc::ai_walk (1.0f); }}, // $prowl_2
	{fnum::army_walk3, 92, fnum::army_walk4, [] (Ent) { qc::ai_walk (1.0f); }}, // $prowl_3
	{fnum::army_walk4, 93, fnum::army_walk5, [] (Ent) { qc::ai_walk (1.0f); }}, // $prowl_4
	{fnum::army_walk5, 94, fnum::army_walk6, [] (Ent) { qc::ai_walk (2.0f); }}, // $prowl_5
	{fnum::army_walk6, 95, fnum::army_walk7, [] (Ent) { qc::ai_walk (3.0f); }}, // $prowl_6
	{fnum::army_walk7, 96, fnum::army_walk8, [] (Ent) { qc::ai_walk (4.0f); }}, // $prowl_7
	{fnum::army_walk8, 97, fnum::army_walk9, [] (Ent) { qc::ai_walk (4.0f); }}, // $prowl_8
	{fnum::army_walk9, 98, fnum::army_walk10, [] (Ent) { qc::ai_walk (2.0f); }}, // $prowl_9
	{fnum::army_walk10, 99, fnum::army_walk11, [] (Ent) { qc::ai_walk (2.0f); }}, // $prowl_10
	{fnum::army_walk11, 100, fnum::army_walk12, [] (Ent) { qc::ai_walk (2.0f); }}, // $prowl_11
	{fnum::army_walk12, 101, fnum::army_walk13, [] (Ent) { qc::ai_walk (1.0f); }}, // $prowl_12
	{fnum::army_walk13, 102, fnum::army_walk14, [] (Ent) { qc::ai_walk (0.0f); }}, // $prowl_13
	{fnum::army_walk14, 103, fnum::army_walk15, [] (Ent) { qc::ai_walk (1.0f); }}, // $prowl_14
	{fnum::army_walk15, 104, fnum::army_walk16, [] (Ent) { qc::ai_walk (1.0f); }}, // $prowl_15
	{fnum::army_walk16, 105, fnum::army_walk17, [] (Ent) { qc::ai_walk (1.0f); }}, // $prowl_16
	{fnum::army_walk17, 106, fnum::army_walk18, [] (Ent) { qc::ai_walk (3.0f); }}, // $prowl_17
	{fnum::army_walk18, 107, fnum::army_walk19, [] (Ent) { qc::ai_walk (3.0f); }}, // $prowl_18
	{fnum::army_walk19, 108, fnum::army_walk20, [] (Ent) { qc::ai_walk (3.0f); }}, // $prowl_19
	{fnum::army_walk20, 109, fnum::army_walk21, [] (Ent) { qc::ai_walk (3.0f); }}, // $prowl_20
	{fnum::army_walk21, 110, fnum::army_walk22, [] (Ent) { qc::ai_walk (2.0f); }}, // $prowl_21
	{fnum::army_walk22, 111, fnum::army_walk23, [] (Ent) { qc::ai_walk (1.0f); }}, // $prowl_22
	{fnum::army_walk23, 112, fnum::army_walk24, [] (Ent) { qc::ai_walk (1.0f); }}, // $prowl_23
	{fnum::army_walk24, 113, fnum::army_walk1, [] (Ent) { qc::ai_walk (1.0f); }}, // $prowl_24

	// orig_mon_soldier.qc:86
	{fnum::army_run1, 73, fnum::army_run2, army_run1_act}, // $run1
	{fnum::army_run2, 74, fnum::army_run3, [] (Ent) { qc::ai_run (15.0f); }}, // $run2
	{fnum::army_run3, 75, fnum::army_run4, [] (Ent) { qc::ai_run (10.0f); }}, // $run3
	{fnum::army_run4, 76, fnum::army_run5, [] (Ent) { qc::ai_run (10.0f); }}, // $run4
	{fnum::army_run5, 77, fnum::army_run6, [] (Ent) { qc::ai_run (8.0f); }}, // $run5
	{fnum::army_run6, 78, fnum::army_run7, [] (Ent) { qc::ai_run (15.0f); }}, // $run6
	{fnum::army_run7, 79, fnum::army_run8, [] (Ent) { qc::ai_run (10.0f); }}, // $run7
	{fnum::army_run8, 80, fnum::army_run1, [] (Ent) { qc::ai_run (8.0f); }}, // $run8

	// orig_mon_soldier.qc:98
	{fnum::army_atk1, 81, fnum::army_atk2, [] (Ent self) { qc::ai_face (self); }}, // $shoot1
	{fnum::army_atk2, 82, fnum::army_atk3, [] (Ent self) { qc::ai_face (self); }}, // $shoot2
	{fnum::army_atk3, 83, fnum::army_atk4, [] (Ent self) { qc::ai_face (self); }}, // $shoot3
	{fnum::army_atk4, 84, fnum::army_atk5, [] (Ent self) { qc::ai_face (self); }}, // $shoot4
	{fnum::army_atk5, 85, fnum::army_atk6, army_atk5_act}, // $shoot5
	{fnum::army_atk6, 86, fnum::army_atk7, [] (Ent self) { qc::ai_face (self); qc::army_burst (); }}, // $shoot6
	{fnum::army_atk7, 87, fnum::army_atk8, [] (Ent self) { QCPP_VM (); qc::ai_face (self); qc::army_burst (); qc::SUB_CheckRefire (game::self (), G->army_atk1); }}, // $shoot7
	{fnum::army_atk8, 88, fnum::army_atk9, [] (Ent self) { qc::ai_face (self); }}, // $shoot8
	{fnum::army_atk9, 89, fnum::army_run1, [] (Ent self) { qc::ai_face (self); }}, // $shoot9

	// orig_mon_soldier.qc:112
	{fnum::army_shove1, 114, fnum::army_shove2, [] (Ent self) { qc::ai_face (self); }}, // $shove1
	{fnum::army_shove2, 115, fnum::army_shove3, [] (Ent self) { qc::ai_face (self); }}, // $shove2
	{fnum::army_shove3, 116, fnum::army_shove4, [] (Ent self) { qc::ai_face (self); }}, // $shove3
	{fnum::army_shove4, 117, fnum::army_shove5, [] (Ent) { qc::VR_EnemyShove_Hit (); }}, // $shove4
	{fnum::army_shove5, 118, fnum::army_shove6}, // $shove5
	{fnum::army_shove6, 119, fnum::army_run1}, // $shove6

	// orig_mon_soldier.qc:120
	{fnum::army_pain1, 40, fnum::army_pain2}, // $pain1
	{fnum::army_pain2, 41, fnum::army_pain3}, // $pain2
	{fnum::army_pain3, 42, fnum::army_pain4}, // $pain3
	{fnum::army_pain4, 43, fnum::army_pain5}, // $pain4
	{fnum::army_pain5, 44, fnum::army_pain6}, // $pain5
	{fnum::army_pain6, 45, fnum::army_run1, [] (Ent self) { qc::ai_pain (self, 1.0f); }}, // $pain6

	// orig_mon_soldier.qc:127
	{fnum::army_painb1, 46, fnum::army_painb2}, // $painb1
	{fnum::army_painb2, 47, fnum::army_painb3, [] (Ent self) { qc::ai_painforward (self, 13.0f); }}, // $painb2
	{fnum::army_painb3, 48, fnum::army_painb4, [] (Ent self) { qc::ai_painforward (self, 9.0f); }}, // $painb3
	{fnum::army_painb4, 49, fnum::army_painb5}, // $painb4
	{fnum::army_painb5, 50, fnum::army_painb6}, // $painb5
	{fnum::army_painb6, 51, fnum::army_painb7}, // $painb6
	{fnum::army_painb7, 52, fnum::army_painb8}, // $painb7
	{fnum::army_painb8, 53, fnum::army_painb9}, // $painb8
	{fnum::army_painb9, 54, fnum::army_painb10}, // $painb9
	{fnum::army_painb10, 55, fnum::army_painb11}, // $painb10
	{fnum::army_painb11, 56, fnum::army_painb12}, // $painb11
	{fnum::army_painb12, 57, fnum::army_painb13, [] (Ent self) { qc::ai_pain (self, 2.0f); }}, // $painb12
	{fnum::army_painb13, 58, fnum::army_painb14}, // $painb13
	{fnum::army_painb14, 59, fnum::army_run1}, // $painb14

	// orig_mon_soldier.qc:142
	{fnum::army_painc1, 60, fnum::army_painc2}, // $painc1
	{fnum::army_painc2, 61, fnum::army_painc3, [] (Ent self) { qc::ai_pain (self, 1.0f); }}, // $painc2
	{fnum::army_painc3, 62, fnum::army_painc4}, // $painc3
	{fnum::army_painc4, 63, fnum::army_painc5}, // $painc4
	{fnum::army_painc5, 64, fnum::army_painc6, [] (Ent self) { qc::ai_painforward (self, 1.0f); }}, // $painc5
	{fnum::army_painc6, 65, fnum::army_painc7, [] (Ent self) { qc::ai_painforward (self, 1.0f); }}, // $painc6
	{fnum::army_painc7, 66, fnum::army_painc8}, // $painc7
	{fnum::army_painc8, 67, fnum::army_painc9, [] (Ent self) { qc::ai_pain (self, 1.0f); }}, // $painc8
	{fnum::army_painc9, 68, fnum::army_painc10, [] (Ent self) { qc::ai_painforward (self, 4.0f); }}, // $painc9
	{fnum::army_painc10, 69, fnum::army_painc11, [] (Ent self) { qc::ai_painforward (self, 3.0f); }}, // $painc10
	{fnum::army_painc11, 70, fnum::army_painc12, [] (Ent self) { qc::ai_painforward (self, 6.0f); }}, // $painc11
	{fnum::army_painc12, 71, fnum::army_painc13, [] (Ent self) { qc::ai_painforward (self, 8.0f); }}, // $painc12
	{fnum::army_painc13, 72, fnum::army_run1}, // $painc13

	// orig_mon_soldier.qc:281
	{fnum::army_die1, 8, fnum::army_die2}, // $death1
	{fnum::army_die2, 9, fnum::army_die3}, // $death2
	{fnum::army_die3, 10, fnum::army_die4, [] (Ent) { qc::SoldierDrop (); }}, // $death3
	{fnum::army_die4, 11, fnum::army_die5}, // $death4
	{fnum::army_die5, 12, fnum::army_die6}, // $death5
	{fnum::army_die6, 13, fnum::army_die7}, // $death6
	{fnum::army_die7, 14, fnum::army_die8}, // $death7
	{fnum::army_die8, 15, fnum::army_die9}, // $death8
	{fnum::army_die9, 16, fnum::army_die10}, // $death9
	{fnum::army_die10, 17, fnum::army_die10, [] (Ent) { qc::monster_check_remove_corpse (); }}, // $death10

	// orig_mon_soldier.qc:295
	{fnum::army_cdie1, 18, fnum::army_cdie2}, // $deathc1
	{fnum::army_cdie2, 19, fnum::army_cdie3, [] (Ent self) { qc::ai_back (self, 5.0f); }}, // $deathc2
	{fnum::army_cdie3, 20, fnum::army_cdie4, [] (Ent) { qc::SoldierDrop (); qc::ai_back (game::self (), 4.0f); }}, // $deathc3
	{fnum::army_cdie4, 21, fnum::army_cdie5, [] (Ent self) { qc::ai_back (self, 13.0f); }}, // $deathc4
	{fnum::army_cdie5, 22, fnum::army_cdie6, [] (Ent self) { qc::ai_back (self, 3.0f); }}, // $deathc5
	{fnum::army_cdie6, 23, fnum::army_cdie7, [] (Ent self) { qc::ai_back (self, 4.0f); }}, // $deathc6
	{fnum::army_cdie7, 24, fnum::army_cdie8}, // $deathc7
	{fnum::army_cdie8, 25, fnum::army_cdie9}, // $deathc8
	{fnum::army_cdie9, 26, fnum::army_cdie10}, // $deathc9
	{fnum::army_cdie10, 27, fnum::army_cdie11}, // $deathc10
	{fnum::army_cdie11, 28, fnum::army_cdie11, [] (Ent) { qc::monster_check_remove_corpse (); }}, // $deathc11
};
// clang-format on
extern const game::FrameTable orig_mon_soldier_frames {frames_orig_mon_soldier, (int)Q_COUNTOF (frames_orig_mon_soldier)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void army_pain ()
{
	float* const qg = qcvm->globals;
	qc::army_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void army_burst_round ()
{
	float* const qg = qcvm->globals;
	qc::army_burst_round ();
	QCPP_DONEG ();
}
void army_burst ()
{
	float* const qg = qcvm->globals;
	qc::army_burst ();
	QCPP_DONEG ();
}
void army_fire ()
{
	float* const qg = qcvm->globals;
	qc::army_fire ();
	QCPP_DONEG ();
}
void SoldierDrop ()
{
	float* const qg = qcvm->globals;
	qc::SoldierDrop ();
	QCPP_DONEG ();
}
void army_die ()
{
	float* const qg = qcvm->globals;
	qc::army_die ();
	QCPP_DONEG ();
}
void monster_army_precache ()
{
	float* const qg = qcvm->globals;
	qc::monster_army_precache ();
	QCPP_DONEG ();
}
void monster_army ()
{
	float* const qg = qcvm->globals;
	qc::monster_army ();
	QCPP_DONEG ();
}
} // namespace qct
