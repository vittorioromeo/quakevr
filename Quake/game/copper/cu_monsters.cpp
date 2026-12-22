// cu_monsters.cpp -- the game code of QuakeC's copper/cu_monsters.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
#include "decls/copper_cu_t.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_monsters.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"
#include "../vr_radiuslist.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int flags = 76;
constexpr int spawnflags = 89;
constexpr int cu_rmovedir = 4326;
constexpr int targetname = 91;
constexpr int target = 90;
constexpr int cu_target2 = 4275;
constexpr int cu_target3 = 4276;
constexpr int cu_target4 = 4277;
constexpr int ideal_yaw = 85;
constexpr int origin_z = 12;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_TallyHitpoints = 22318;
constexpr int cu_monster_spawnsetup_go = 22319;
constexpr int cu_monster_spawnsetup = 22320;
constexpr int cu_addmonster = 22321;
constexpr int cu_monster_check_enemy_activator = 22322;
constexpr int cu_monster_check_enemy_inheritance = 22323;
constexpr int cu_find_touching = 22324;
constexpr int cu_mon_spawner_tryspawn = 22325;
constexpr int cu_mon_spawner_use = 22326;
constexpr int cu_monster_kill = 22327;
constexpr int cu_monster_use = 22328;
constexpr int cu_monster_alt_use = 22329;
constexpr int cu_monster_death_use = 22330;
constexpr int cu_monster_start = 22331;
constexpr int cu_monster_start_go = 22332;
constexpr int cu_walkmonster_start_go = 22333;
constexpr int cu_walkmonster_start = 22334;
constexpr int cu_flymonster_start_go = 22335;
constexpr int cu_flymonster_start = 22336;
constexpr int cu_swimmonster_start_go = 22337;
constexpr int cu_swimmonster_start = 22338;
constexpr int cu_nomonster_findtarget = 22339;
constexpr int cu_nomonster_sleep = 22340;
constexpr int cu_nomonster_find = 22341;
constexpr int cu_nomonster_go = 22342;
constexpr int cu_nomonster = 22343;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm at {75920}; // "' at "
constexpr game::StrImm at_2 {53810}; // " at "
constexpr game::StrImm can_t_find_target_nl {75921}; // " can't find target\n"
constexpr game::StrImm coop {56024}; // "coop"
constexpr game::StrImm delayeduse {54049}; // "DelayedUse"
constexpr game::StrImm developer {51092}; // "developer"
constexpr game::StrImm flymonster_in_wall_at {75923}; // "flymonster in wall at: "
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm monster_boss {53517}; // "monster_boss"
constexpr game::StrImm monster_ogre {53624}; // "monster_ogre"
constexpr game::StrImm monster_oldone {53858}; // "monster_oldone"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm nomonsters {68086}; // "nomonsters"
constexpr game::StrImm path_corner {55363}; // "path_corner"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm removed_triggered_spawn {75916}; // "........ removed triggered-spawn "
constexpr game::StrImm triggered_spawn {75918}; // "........ triggered-spawn "
constexpr game::StrImm walkmonster_in_wall_at {75922}; // "walkmonster in wall at: "
constexpr game::StrImm with_no_targetname_at {75917}; // " with no targetname at "
constexpr game::StrImm with_unmatched_targetname {75919}; // " with unmatched targetname '"
constexpr game::StrImm zombie {55627}; // "zombie"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_monsters.qc:38
void cu_TallyHitpoints (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_TallyHitpoints);
	float cu_num, t0;
	int t1 = I (87872); // (read before written on a path: the VM's slot)
	// if (!cvar("developer")) return;
	t0 = bi::cvar (qstr::developer);
	if (!QI (t0))
	{
		return;
	}
	// if (self.classname == "monster_boss" || self.classname == "monster_oldone")
	t0 = QCPP_SEQ (self->classname, qstr::monster_boss);
	if (!QI (t0))
	{
		t1 = QI (QCPP_SEQ (self->classname, qstr::monster_oldone));
	}
	if (t0 || QF (t1))
	{
		// return;
		return;
	}
	// cu_num = 1;
	cu_num = 1.0f;
	// if (self.spawnflags & cu_SPAWN_TRIGGERED)
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// if (self.count > 1)
		if (self->count > 1.0f)
		{
			// cu_num = self.count;
			cu_num = self->count;
		}
		// if (self.cu_type == "zombie")
	}
	if (QCPP_SEQ (self->cu_type, qstr::zombie))
	{
		// if ( !( self.spawnflags & cu_SPAWN_CRUCIFIED ) )
		if (!QI ((float)((int)self->spawnflags & (int)G->FL_FORCEGRABBABLE_)))
		{
			// cu_num_zombies += cu_num;
			G->cu_num_zombies = G->cu_num_zombies + cu_num;
		}
		// else
		// cu_monster_health += self.health * cu_num;
	}
	else
	{
		G->cu_monster_health = G->cu_monster_health + (self->health * cu_num);
		// if (self.classname == "monster_army")
	}
	if (QCPP_SEQ (self->classname, qstr::monster_army))
	{
		// cu_ammo_total += 5 * cu_DEBUG_DMG_PER_SHELL;
		G->cu_ammo_total = G->cu_ammo_total + 120.0f;
	}
	// if (self.classname == "monster_ogre")
	if (QCPP_SEQ (self->classname, qstr::monster_ogre))
	{
		// cu_num_rockets += 1;
		G->cu_num_rockets = G->cu_num_rockets + 1.0f;
	}
	// }
}

// copper/cu_monsters.qc:100
void cu_monster_spawnsetup_go (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_spawnsetup_go);
	int t0;
	// self.think = cu_SUB_Null;  // just to tidy up after ourselves
	self.set (&qfields::think, G->cu_SUB_Null);
	// if (self.targetname == cu_string_null)
	if (QCPP_SEQ (self->targetname, G->cu_string_null))
	{
		// " with no targetname at ", vtos(self.origin), "\n");
		qc::cu_dprint5 (qstr::removed_triggered_spawn,
		                self->classname,
		                qstr::with_no_targetname_at,
		                game::Str (QI (bi::vtos (self->origin).bits ())),
		                qstr::nl);
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// if (cvar("developer"))
	t0 = QI (bi::cvar (qstr::developer) != 0.0f);
	if (t0)
	{
		// if (!cu_SUB_VerifyTriggerable())
		t0 = QI (qc::cu_SUB_VerifyTriggerable (self));
		if (!t0)
		{
			// " with unmatched targetname '", self.targetname);
			qc::cu_dprint4 (qstr::triggered_spawn, self->classname, qstr::with_unmatched_targetname, self->targetname);
			// cu_dprint3("' at ", vtos(self.origin), "\n");
			qc::cu_dprint3 (qstr::at, game::Str (QI (bi::vtos (self->origin).bits ())), qstr::nl);
			// return;
			return;
		}
		// self.cu_customflags |= cu_CFL_SPAWNER;
	}
	self.set (&qfields::cu_customflags, (float)((int)self->cu_customflags | (int)G->VR_HANDGUARD_MAIN_));
	// self.use = self.cu_think1;
	self.set (&qfields::use, self->cu_think1);
	// self.cu_think1 = cu_SUB_Null;  // just to tidy up after ourselves
	self.set (&qfields::cu_think1, G->cu_SUB_Null);
	// if (!self.count)
	if (!QI (self->count))
	{
		// self.count = 1;
		self.set (&qfields::count, 1.0f);
	}
	// if (self.count == -1)
	if (self->count == -1.0f)
	{
		// self.count = 0;
		self.set (&qfields::count, 0.0f);
	}
	// if (self.count != -4)
	if (self->count != -4.0f)
	{
		// cu_addmonster(self.count); // this count gets added late
		qc::cu_addmonster (self, self->count);
	}
	// };
}

// copper/cu_monsters.qc:149
float cu_monster_spawnsetup (Ent self, game::Fn cu_spawnthink)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_spawnsetup);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	float t0;
	// cu_TallyHitpoints();
	qc::cu_TallyHitpoints (self);
	// if (!(self.spawnflags & cu_SPAWN_TRIGGERED))
	if (!QI ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)))
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (self.count == -4 && !cvar("coop"))
	if (self->count == -4.0f && !bi::cvar (qstr::coop))
	{
		// self.count = 0;
		self.set (&qfields::count, 0.0f);
	}
	// self.cu_think1 = cu_spawnthink;
	self.set (&qfields::cu_think1, cu_spawnthink);
	// self.think = cu_monster_spawnsetup_go;
	self.set (&qfields::think, G->cu_monster_spawnsetup_go);
	// self.nextthink = time + 0.1 + random() * 0.05; // spread thinks to not ram quake to death with sub_verifytriggerable checks
	t0 = G->time + 0.100000001f;
	t1 = qbi::random () * 0.0500000007f;
	t0 = t0 + t1;
	self.set (&qfields::nextthink, t0);
	// return cu_TRUE;
	return G->TRUE_;
}

// copper/cu_monsters.qc:169
void cu_addmonster (Ent self, float cu_num)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_addmonster);
	// if (!self.cu_th_checkattack)
	if (!self->cu_th_checkattack)
	{
		// self.cu_th_checkattack = cu_CheckAttack;
		self.set (&qfields::cu_th_checkattack, G->cu_CheckAttack);
	}
	// if (!cu_num) return;
	if (!QI (cu_num))
	{
		return;
	}
	// total_monsters = total_monsters + cu_num;
	G->total_monsters = G->total_monsters + cu_num;
	// WriteByte (cu_MSG_ALL, cu_SVC_UPDATESTAT);
	qc::WriteByte (to::everyone (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteByte (cu_MSG_ALL, cu_STAT_TOTALMONSTERS);
	qc::WriteByte (to::everyone (), G->IID_EMPATHY_SHIELDS_);
	// WriteLong (cu_MSG_ALL, total_monsters);
	qc::WriteLong (to::everyone (), G->total_monsters);
	// }
}

// copper/cu_monsters.qc:182
float cu_monster_check_enemy_activator (Ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_check_enemy_activator);
	float t0;
	bool t1;
	// if ((cu_activator.flags & (cu_FL_CLIENT|cu_FL_MONSTER)) && !cu_alive(cu_activator))
	t0 = (float)((int)E (G->cu_activator)->flags & (int)40.0f);
	t1 = t0 != 0.0f;
	if (t1)
	{
		t1 = !qc::cu_alive (G->cu_activator);
	}
	if (t0 && t1)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// return cu_TRUE;
	return G->TRUE_;
}

// copper/cu_monsters.qc:189
float cu_monster_check_enemy_inheritance (Ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_check_enemy_inheritance);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	float t0;
	// if (!(cu_activator.flags & cu_FL_MONSTER))
	if (!QI ((float)((int)E (G->cu_activator)->flags & (int)G->FL_MONSTER_)))
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (!cu_alive(cu_activator.enemy) && !cu_alive(cu_activator.cu_oldenemy))
	t0 = !qc::cu_alive (Ent (QI (E (G->cu_activator)->enemy.bits ())));
	if (QI (t0))
	{
		t1 = !qc::cu_alive (Ent (QI (E (G->cu_activator)->cu_oldenemy.bits ())));
	}
	if (t0 && t1)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (!(cu_activator.enemy.classname == "player" || cu_activator.cu_oldenemy.classname == "player"))
	t0 = QCPP_SEQ (E (E (G->cu_activator)->enemy)->classname, qstr::player);
	if (!QI (t0))
	{
		t1 = QCPP_SEQ (E (E (G->cu_activator)->cu_oldenemy)->classname, qstr::player);
	}
	if (!(t0 || t1))
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// return cu_TRUE;
	return G->TRUE_;
}

// copper/cu_monsters.qc:201
Ent cu_find_touching (Ent self, float cu_onlymonsters)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_find_touching);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	float t0;
	int cu_head;
	// entity cu_head = findradius(cu_BoundsCenter(self), self.size_z + 64);
	QSETV (OFS_RETURN, qc::cu_BoundsCenter (self));
	RadiusList inRange (QV (OFS_RETURN), self->size.z + 64.0f);
	cu_head = inRange.next ();
	// while (cu_head != world)
	for (;;)
	{
		frame.loop ();
		if (!(cu_head != G->world.ofs ()))
		{
			return G->world;
		}
		// if (cu_head.health <= 0 ||
		t0 = E (cu_head)->health <= 0.0f;
		if (!QI (t0))
		{
			// (cu_head.solid == cu_SOLID_NOT || cu_head.solid == cu_SOLID_TRIGGER) ||
			t1 = E (cu_head)->solid == G->cVR_OffHand || E (cu_head)->solid == G->TRUE_;
		}
		t0 = t0 || t1;
		if (!QI (t0))
		{
			// !cu_BoundsTouching(self.absmin, self.absmax, cu_head.absmin, cu_head.absmax, 2) ||
			t1 = !qc::cu_BoundsTouching (self->absmin, self->absmax, E (cu_head)->absmin, E (cu_head)->absmax, 2.0f);
		}
		t0 = t0 || t1;
		if (!QI (t0))
		{
			// (cu_onlymonsters && !(cu_head.flags & cu_FL_MONSTER)) )
			t1 = cu_onlymonsters != 0.0f;
			if (QI (t1))
			{
				t1 = !(float)((int)E (cu_head)->flags & (int)G->FL_MONSTER_);
			}
			t1 = cu_onlymonsters && t1;
		}
		if (!(t0 || t1))
			break;
		// cu_head = cu_head.chain;
		cu_head = inRange.next ();
	}
	// else return cu_head;
	return Ent (cu_head);
	// return world;
	return G->world;
}

// copper/cu_monsters.qc:218
void cu_mon_spawner_tryspawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_mon_spawner_tryspawn);
	float t0;
	// if (cu_find_touching(cu_TRUE))
	t0 = qc::cu_find_touching (game::self (), G->TRUE_).bits ();
	if (QI (t0))
	{
		// self.nextthink = time + 0.25;
		game::self ().set (&qfields::nextthink, G->time + 0.25f);
		// return;
		return;
	}
	// if (!(self.spawnflags & cu_SPAWN_NO_TFOG))
	if (!QI ((float)((int)E (G->self)->spawnflags & (int)G->FL_MONSTER_)))
	{
		// cu_teleport_flash();
		qc::cu_teleport_flash (game::self ());
	}
	// self.cu_think1();
	QCALLD (E (G->self)->cu_think1);
	// }
}

// copper/cu_monsters.qc:231
Ent cu_mon_spawner_use (game::Fn cu_spawnthink)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_mon_spawner_use);
	const Ent self = game::self ();
	float cu_pause, t0;
	int cu_mon, t1;
	// if (self.count == -4)
	if (self->count == -4.0f)
	{
		// self.count = cu_clients;
		self.set (&qfields::count, G->cu_clients);
		// cu_addmonster(cu_clients);
		qc::cu_addmonster (self, G->cu_clients);
	}
	// cu_mon = spawn();
	cu_mon = bi::spawn ().ofs ();
	// cu_mon.flags |= cu_FL_MONSTER;
	Ent (cu_mon).set (&qfields::flags, (float)((int)E (cu_mon)->flags | (int)G->FL_MONSTER_));
	// setorigin(cu_mon, self.origin);
	bi::setorigin (Ent (cu_mon), self->origin);
	// cu_mon.angles = self.angles;
	Ent (cu_mon).set (&qfields::angles, self->angles);
	// cu_pause = self.wait + random() * self.cu_rand;
	t0 = self->wait;
	F (OFS_RETURN) = qbi::random ();
	cu_pause = t0 + (F (OFS_RETURN) * self->healamount);
	// cu_mon.nextthink = time + cu_pause;
	Ent (cu_mon).set (&qfields::nextthink, G->time + cu_pause);
	// cu_mon.spawnflags = self.spawnflags;
	Ent (cu_mon).set (&qfields::spawnflags, self->spawnflags);
	// cu_mon.movedir = self.movedir;
	Ent (cu_mon).set (&qfields::movedir, self->movedir);
	// cu_mon.cu_rmovedir = self.cu_rmovedir;
	QSETV3 (cu_mon, fld::cu_rmovedir, 799138, self->cu_finaldest);
	// cu_mon.lip = self.lip;
	Ent (cu_mon).set (&qfields::lip, self->lip);
	// cu_mon.state = self.state;
	Ent (cu_mon).set (&qfields::state, self->state);
	// cu_mon.alpha = self.alpha;
	Ent (cu_mon).set (&qfields::alpha, self->alpha);
	// cu_mon.skin = self.skin;
	Ent (cu_mon).set (&qfields::skin, self->skin);
	// cu_mon.effects = self.effects;
	Ent (cu_mon).set (&qfields::effects, self->effects);
	// cu_mon.armortype = self.armortype;
	Ent (cu_mon).set (&qfields::armortype, self->armortype);
	// cu_mon.armorvalue = self.armorvalue;
	Ent (cu_mon).set (&qfields::armorvalue, self->armorvalue);
	// cu_mon.items = self.items;
	Ent (cu_mon).set (&qfields::items, self->items);
	// cu_mon.gravity = self.gravity;
	Ent (cu_mon).set (&qfields::gravity, self->gravity);
	// cu_mon.cu_invincible_finished = self.cu_invincible_finished;
	Ent (cu_mon).set (&qfields::cu_invincible_finished, self->cu_invincible_finished);
	// cu_mon.cu_invisible_finished = self.cu_invisible_finished;
	Ent (cu_mon).set (&qfields::cu_invisible_finished, self->cu_invisible_finished);
	// cu_mon.cu_super_damage_finished = self.cu_super_damage_finished;
	Ent (cu_mon).set (&qfields::cu_super_damage_finished, self->cu_super_damage_finished);
	// cu_mon.cu_radsuit_finished = self.cu_radsuit_finished;
	Ent (cu_mon).set (&qfields::cu_radsuit_finished, self->cu_radsuit_finished);
	// cu_mon.health = self.health;
	Ent (cu_mon).set (&qfields::health, self->health);
	// cu_mon.delay = self.delay;
	Ent (cu_mon).set (&qfields::delay, self->delay);
	// cu_mon.message = self.message;
	Ent (cu_mon).set (&qfields::message, self->message);
	// cu_mon.deathtype = self.deathtype;
	Ent (cu_mon).set (&qfields::deathtype, self->deathtype);
	// cu_SUB_CopyTargets(cu_mon);
	qc::cu_SUB_CopyTargets (self, Ent (cu_mon));
	// cu_mon.targetname = self.netname;
	t1 = QCPP_ADDRESS (cu_mon, fld::targetname, 799194);
	QCPP_STOREP (t1, self->netname);
	// if ( (self.spawnflags & cu_SPAWN_NO_TFRAG) )
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// setsize(cu_mon,self.mins,self.maxs);
		bi::setsize (Ent (cu_mon), self->mins, self->maxs);
		// cu_mon.think = cu_mon_spawner_tryspawn;
		Ent (cu_mon).set (&qfields::think, G->cu_mon_spawner_tryspawn);
		// cu_mon.cu_think1 = cu_spawnthink;
		Ent (cu_mon).set (&qfields::cu_think1, cu_spawnthink);
		// cu_mon.spawnflags |= cu_SPAWN_NO_TFRAG;
		t1 = QCPP_ADDRESS (cu_mon, fld::spawnflags, 799210);
		QCPP_STOREP (t1, QI ((float)((int)E (cu_mon)->spawnflags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_)));
		// else
		// cu_mon.think = cu_spawnthink;
	}
	else
	{
		Ent (cu_mon).set (&qfields::think, cu_spawnthink);
		// if (!(self.spawnflags & cu_SPAWN_NO_TFOG))
		if (!QI ((float)((int)self->spawnflags & (int)G->FL_MONSTER_)))
		{
			// cu_teleport_flash_delay(cu_pause);
			qc::cu_teleport_flash_delay (self, cu_pause);
		}
		// if ( !self.enemy && (self.spawnflags & cu_SPAWN_INSTAWAKE) && cu_monster_check_enemy_activator(cu_mon) )
	}
	t0 = QCPP_ENOT (self->enemy);
	if (QI (t0))
	{
		t1 = QI ((float)((int)self->spawnflags & (int)G->VR_HANDGUARD_MAIN_));
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::cu_monster_check_enemy_activator (Ent (cu_mon));
	}
	if (t0 && F (OFS_RETURN))
	{
		// if (cu_monster_check_enemy_inheritance(cu_mon))
		t0 = qc::cu_monster_check_enemy_inheritance (Ent (cu_mon)) != 0.0f;
		if (QI (t0))
		{
			// cu_mon.enemy = cu_activator.enemy;
			Ent (cu_mon).set (&qfields::enemy, E (G->cu_activator)->enemy);
			// cu_mon.cu_oldenemy = cu_activator.cu_oldenemy;
			Ent (cu_mon).set (&qfields::cu_oldenemy, E (G->cu_activator)->cu_oldenemy);
			// else
			// cu_mon.enemy = nextent(world); // just blame player1
		}
		else
		{
			Ent (cu_mon).set (&qfields::enemy, bi::nextent (G->world));
			// if (self.count > 0)
		}
	}
	if (self->count > 0.0f)
	{
		// self.count = self.count - 1;
		self.set (&qfields::count, self->count - 1.0f);
		// if (self.count == 0)
		if (self->count == 0.0f)
		{
			// cu_SUB_Remove();
			qc::cu_SUB_Remove (self);
		}
		// else
		// cu_addmonster(1); // add them one at a time if this is an unlimited spawner
	}
	else
	{
		qc::cu_addmonster (self, 1.0f);
		// if (cu_pause == 0)
	}
	if (cu_pause == 0.0f)
	{
		// cu_SUB_CallAsSelf(cu_mon.think, cu_mon);
		qc::cu_SUB_CallAsSelf (E (cu_mon)->think, Ent (cu_mon));
	}
	// return cu_mon;
	return Ent (cu_mon);
}

// copper/cu_monsters.qc:324
void cu_monster_kill (Ent cu_m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_kill);
	// cu_T_Damage(cu_m, self, self, cu_m.health + 100, cu_DMGTYPE_SCRIPT | cu_DMGTYPE_NOARMOR);
	qc::cu_T_Damage (cu_m, G->self, G->self, E (cu_m)->health + 100.0f, 2052.0f);
	// }
}

// copper/cu_monsters.qc:337
void cu_monster_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_use);
	float t0;
	// if (self.health <= 0)
	if (self->health <= 0.0f)
	{
		// return;
		return;
	}
	// if (self.enemy)
	if (self->enemy)
	{
		// return;
		return;
	}
	// if (cu_has_invis(cu_activator))
	t0 = qc::cu_has_invis (G->cu_activator) != 0.0f;
	if (QI (t0))
	{
		// return;
		return;
	}
	// if (cu_activator.flags & cu_FL_NOTARGET)
	if ((float)((int)E (G->cu_activator)->flags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		// return;
		return;
	}
	// if (!cu_monster_check_enemy_activator(self)) return;
	t0 = qc::cu_monster_check_enemy_activator (self);
	if (!QI (t0))
	{
		return;
	}
	// if (cu_monster_check_enemy_inheritance(self))
	t0 = qc::cu_monster_check_enemy_inheritance (self) != 0.0f;
	if (QI (t0))
	{
		// self.enemy = cu_activator.enemy;
		self.set (&qfields::enemy, E (G->cu_activator)->enemy);
		// self.cu_oldenemy = cu_activator.cu_oldenemy;
		self.set (&qfields::cu_oldenemy, E (G->cu_activator)->cu_oldenemy);
		// else
		// self.enemy = nextent(world); // just blame player1
	}
	else
	{
		self.set (&qfields::enemy, bi::nextent (G->world));
		// self.nextthink = time + 0.1;
	}
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = cu_FoundTarget;
	self.set (&qfields::think, G->cu_FoundTarget);
	// }
}

// copper/cu_monsters.qc:389
float cu_monster_alt_use (float cu_wake, float cu_hurt, float cu_bloody, float cu_dead)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_alt_use);
	const Ent self = game::self ();
	int cu_t, cu_oact;
	// if (!(self.spawnflags & cu_SPAWN_ALT_TARG))
	if (!QI ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_HANDSTRACKED_)))
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// entity cu_oact = cu_activator;
	cu_oact = G->cu_activator.ofs ();
	// if (self.delay)
	if (self->delay != 0.0f)
	{
		// if (cu_wake||cu_hurt||cu_bloody)
		if ((cu_wake || cu_hurt) || cu_bloody)
		{
			// cu_t = spawn();
			cu_t = bi::spawn ().ofs ();
			// cu_t.classname = "DelayedUse";
			Ent (cu_t).set (&qfields::classname, qstr::delayeduse);
			// cu_t.nextthink = time + self.delay;
			Ent (cu_t).set (&qfields::nextthink, G->time + self->delay);
			// cu_t.think = cu_SUB_UseTargetsGo;
			Ent (cu_t).set (&qfields::think, G->cu_SUB_UseTargetsGo);
			// cu_t.enemy = self;
			Ent (cu_t).set (&qfields::enemy, G->self);
			// if (cu_wake)
			if (cu_wake != 0.0f)
			{
				// cu_t.target = self.target;
				Ent (cu_t).set (&qfields::target, self->target);
				// self.target = cu_string_null;
				self.set (&qfields::target, G->cu_string_null);
			}
			// if (cu_hurt)
			if (cu_hurt != 0.0f)
			{
				// cu_t.cu_target2 = self.cu_target2;
				Ent (cu_t).set (&qfields::cu_target2, self->cu_target2);
				// self.cu_target2 = cu_string_null;
				self.set (&qfields::cu_target2, G->cu_string_null);
			}
			// if (cu_bloody)
			if (cu_bloody != 0.0f)
			{
				// cu_t.cu_target3 = self.cu_target3;
				Ent (cu_t).set (&qfields::cu_target3, self->cu_target3);
				// self.cu_target3 = cu_string_null;
				self.set (&qfields::cu_target3, G->cu_string_null);
			}
			// if (cu_dead)
		}
		if (cu_dead != 0.0f)
		{
			// cu_t = spawn();
			cu_t = bi::spawn ().ofs ();
			// cu_t.classname = "DelayedUse";
			Ent (cu_t).set (&qfields::classname, qstr::delayeduse);
			// cu_t.nextthink = time + self.delay;
			Ent (cu_t).set (&qfields::nextthink, G->time + self->delay);
			// cu_t.think = cu_SUB_UseTargetsGo;
			Ent (cu_t).set (&qfields::think, G->cu_SUB_UseTargetsGo);
			// cu_t.enemy = cu_activator;
			Ent (cu_t).set (&qfields::enemy, G->cu_activator);
			// cu_t.message = self.message;
			Ent (cu_t).set (&qfields::message, self->message);
			// cu_t.target = self.cu_target4;
			Ent (cu_t).set (&qfields::target, self->cu_target4);
			// cu_t.killtarget = self.killtarget;
			Ent (cu_t).set (&qfields::killtarget, self->killtarget);
		}
		// else
		// cu_activator = self;
	}
	else
	{
		G->cu_activator = G->self;
		// if (cu_wake)
		if (cu_wake != 0.0f)
		{
			// cu_SUB_UseTargetsByField(target);
			qc::cu_SUB_UseTargetsByField (fld::target);
			// self.target = cu_string_null;
			self.set (&qfields::target, G->cu_string_null);
		}
		// if (cu_hurt)
		if (cu_hurt != 0.0f)
		{
			// cu_SUB_UseTargetsByField(cu_target2);
			qc::cu_SUB_UseTargetsByField (fld::cu_target2);
			// self.cu_target2 = cu_string_null;
			self.set (&qfields::cu_target2, G->cu_string_null);
		}
		// if (cu_bloody)
		if (cu_bloody != 0.0f)
		{
			// cu_SUB_UseTargetsByField(cu_target3);
			qc::cu_SUB_UseTargetsByField (fld::cu_target3);
			// self.cu_target3 = cu_string_null;
			self.set (&qfields::cu_target3, G->cu_string_null);
		}
		// if (cu_dead)
		if (cu_dead != 0.0f)
		{
			// cu_activator = cu_oact;
			G->cu_activator = Ent (cu_oact);
			// cu_SUB_PrintMessage();
			qc::cu_SUB_PrintMessage (self);
			// cu_SUB_UseTargetsByField(cu_target4);
			qc::cu_SUB_UseTargetsByField (fld::cu_target4);
			// cu_SUB_KillTargets(self.killtarget);
			qc::cu_SUB_KillTargets (self, self->killtarget);
		}
		// cu_activator = cu_oact;
	}
	G->cu_activator = Ent (cu_oact);
	// return cu_TRUE;
	return G->TRUE_;
}

// copper/cu_monsters.qc:481
void cu_monster_death_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_death_use);
	const Ent self = game::self ();
	int t1 = I (87872); // (read before written on a path: the VM's slot)
	int t0;
	// if (!self.target && !self.cu_target2 && !self.cu_target3 && !self.cu_target4 && !self.killtarget)
	t0 = QI (QCPP_SNOT (self->target));
	if (t0)
	{
		t1 = QI (QCPP_SNOT (self->cu_target2));
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		t1 = QI (QCPP_SNOT (self->cu_target3));
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		t1 = QI (QCPP_SNOT (self->cu_target4));
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		t1 = QI (QCPP_SNOT (self->killtarget));
	}
	if (QF (t0) && QF (t1))
	{
		// return;
		return;
	}
	// if (self.enemy.classname != "player")
	if (QI (QCPP_SNE (E (self->enemy)->classname, qstr::player)))
	{
		// if (self.cu_oldenemy.classname == "player")
		if (QCPP_SEQ (E (self->cu_oldenemy)->classname, qstr::player))
		{
			// cu_activator = self.cu_oldenemy;
			G->cu_activator = self->cu_oldenemy;
			// else
			// cu_activator = cu_get_closest_client();
		}
		else
		{
			G->cu_activator = qc::cu_get_closest_client (self);
			// else cu_activator = self.enemy;
		}
	}
	else
	{
		G->cu_activator = self->enemy;
		// if (cu_monster_alt_use((self.enemy.flags & cu_FL_CLIENT), cu_TRUE, cu_TRUE, cu_TRUE))
	}
	t0 = QI (qc::cu_monster_alt_use ((float)((int)E (self->enemy)->flags & (int)G->FL_CLIENT_), G->TRUE_, G->TRUE_, G->TRUE_) !=
	         0.0f);
	if (t0)
	{
		// return;
		return;
	}
	// cu_SUB_UseTargets ();
	qc::cu_SUB_UseTargets ();
	// }
}

// copper/cu_monsters.qc:511
void cu_monster_start (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_start);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	float t0;
	int cu_tdeath;
	glm::vec3 v0;
	// if (self.cu_rmovedir != cu_VEC_ORIGIN)
	if (qvne (self->cu_finaldest, G->VEC_ORIGIN_))
	{
		// makevectors(self.angles);
		bi::makevectors (self->angles);
		// self.movedir = v_forward * self.cu_rmovedir_x + v_right * self.cu_rmovedir_y + v_up * self.cu_rmovedir_z;
		v0 = G->v_forward * self->cu_finaldest.x;
		v0 = v0 + (G->v_right * self->cu_finaldest.y);
		v0 = v0 + (G->v_up * self->cu_finaldest.z);
		self.set (&qfields::movedir, v0);
	}
	// if (time > 2)
	if (G->time > 2.0f)
	{
		// if ((self.cu_type != "zombie" || !(self.spawnflags & cu_SPAWN_LYING))) // lying zombies are nonsolid
		t0 = QCPP_SNE (self->cu_type, qstr::zombie);
		if (!QI (t0))
		{
			t1 = !(float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_);
		}
		t0 = t0 || t1;
		if (QI (t0))
		{
			// entity cu_tdeath = cu_spawn_tdeath(self.origin, self);
			cu_tdeath = qc::cu_spawn_tdeath (self->origin, self).ofs ();
			// if (cu_tdeath && self.spawnflags & cu_SPAWN_NO_TFRAG)
			if (cu_tdeath)
			{
				t0 = (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
			}
			if (QF (cu_tdeath) && t0)
			{
				// cu_tdeath.nextthink = time + 0.05;
				Ent (cu_tdeath).set (&qfields::nextthink, G->time + 0.0500000007f);
			}
			// self.nextthink = 1.15;
		}
	}
	self.set (&qfields::nextthink, 1.14999998f);
	// if (self.cu_type == cu_string_null)
	if (QCPP_SEQ (self->cu_type, G->cu_string_null))
	{
		// self.cu_type = self.classname;
		self.set (&qfields::cu_type, self->classname);
	}
	// self.max_health = self.health;
	self.set (&qfields::max_health, self->health);
	// }
}

// copper/cu_monsters.qc:561
void cu_monster_start_go ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_start_go);
	int cu_pathgoal, t2, t3;
	glm::vec3 cu_wtt;
	// self.takedamage = cu_DAMAGE_AIM;
	game::self ().set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.ideal_yaw = self.angles * '0 1 0';
	QSETF (G->self, fld::ideal_yaw, 799515, qdot (E (G->self)->angles, glm::vec3 (0.0f, 1.0f, 0.0f)));
	// self.use = cu_monster_use;
	game::self ().set (&qfields::use, G->cu_monster_use);
	// self.flags = self.flags | cu_FL_MONSTER;
	game::self ().set (&qfields::flags, (float)((int)E (G->self)->flags | (int)G->FL_MONSTER_));
	// if (!self.cu_walkframe)
	if (!QI (E (G->self)->cu_walkframe))
	{
		// if (cu_skill == 3) self.cu_walkframe = 0.075;
		if (G->cu_skill == 3.0f)
		{
			game::self ().set (&qfields::cu_walkframe, 0.075000003f);
			// else self.cu_walkframe = 0.1;
		}
		else
		{
			game::self ().set (&qfields::cu_walkframe, 0.100000001f);
			// cu_wtt = cu_WaterTest();
		}
	}
	cu_wtt = qc::cu_WaterTest (game::self ());
	// if (cu_wtt_x)
	if (cu_wtt.x != 0.0f)
	{
		// if (cu_wtt_y == cu_CONTENT_LAVA || cu_wtt_y == cu_CONTENT_SLIME)
		if ((cu_wtt.y == G->CONTENT_LAVA_) || (cu_wtt.y == G->CONTENT_SLIME_))
		{
			// self.cu_customflags |= cu_CFL_LIQUID_IMMUNE;
			game::self ().set (&qfields::cu_customflags, (float)((int)E (G->self)->cu_customflags | (int)G->FL_ONGROUND_));
		}
		// if (self.enemy.flags & cu_FL_NOTARGET || self.enemy.movetype == cu_MOVETYPE_NOCLIP)
	}
	t2 = QI ((float)((int)E (E (G->self)->enemy)->flags & (int)G->VR_HANDGUARD_MAIN_));
	t3 = QI (QF (t2) != 0.0f);
	if (!t3)
	{
		t3 = QI (E (E (G->self)->enemy)->movetype == G->FL_CLIENT_);
	}
	if (QF (t2) || QF (t3))
	{
		// self.enemy = world;
		game::self ().set (&qfields::enemy, G->world);
	}
	// if (self.enemy)
	if (E (G->self)->enemy)
	{
		// self.cu_th_stand();
		QCALLD (E (G->self)->cu_th_stand);
		// self.think = cu_FoundTarget;
		game::self ().set (&qfields::think, G->cu_FoundTarget);
		// else if (self.target)
	}
	else if (E (G->self)->target.id ())
	{
		// cu_pathgoal = find(world, targetname, self.target);
		cu_pathgoal = bi::find (G->world, fld::targetname, E (G->self)->target).ofs ();
		// if (!cu_pathgoal)
		if (!cu_pathgoal)
		{
			// dprint (self.classname);
			// dprint (" at ");
			// dprint (vtos(self.origin));
			// dprint (" can't find target\n");
			game::dprint (E (G->self)->classname, qstr::at_2, E (G->self)->origin, qstr::can_t_find_target_nl);
		}
		// if (cu_pathgoal.classname == "path_corner")
		if (QCPP_SEQ (E (cu_pathgoal)->classname, qstr::path_corner))
		{
			// self.goalentity = cu_pathgoal;
			game::self ().set (&qfields::goalentity, Ent (cu_pathgoal));
			// self.ideal_yaw = vectoyaw(self.goalentity.origin - self.origin);
			game::self ().set (&qfields::ideal_yaw,
			                   bi::vectoyaw (E (E (G->self)->goalentity)->origin - E (G->self)->origin));
			// self.cu_th_walk ();
			QCALLD (E (G->self)->cu_th_walk);
			// else
			// self.pausetime = time + cu_A_SHITLOAD;
		}
		else
		{
			game::self ().set (&qfields::pausetime, G->time + G->cu_A_SHITLOAD);
			// self.cu_th_stand ();
			QCALLD (E (G->self)->cu_th_stand);
			// else
			// self.pausetime = time + cu_A_SHITLOAD;
		}
	}
	else
	{
		game::self ().set (&qfields::pausetime, G->time + G->cu_A_SHITLOAD);
		// self.cu_th_stand ();
		QCALLD (E (G->self)->cu_th_stand);
		// self.nextthink = time + random()*0.1 + 0.05;
	}
	t2 = QI (qbi::random () * 0.100000001f);
	game::self ().set (&qfields::nextthink, (G->time + QF (t2)) + 0.0500000007f);
	// }
}

// copper/cu_monsters.qc:638
void cu_walkmonster_start_go ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_walkmonster_start_go);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	int t0;
	glm::vec3 v0;
	// self.movetype = cu_MOVETYPE_STEP;
	game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// if (self.cu_rmovedir != cu_VEC_ORIGIN)
	if (qvne (E (G->self)->cu_finaldest, G->VEC_ORIGIN_))
	{
		// makevectors(self.angles);
		bi::makevectors (E (G->self)->angles);
		// self.movedir = v_forward * self.cu_rmovedir_x + v_right * self.cu_rmovedir_y + v_up * self.cu_rmovedir_z;
		v0 = G->v_forward * E (G->self)->cu_finaldest.x;
		v0 = v0 + (G->v_right * E (G->self)->cu_finaldest.y);
		v0 = v0 + (G->v_up * E (G->self)->cu_finaldest.z);
		game::self ().set (&qfields::movedir, v0);
		// self.cu_rmovedir = cu_VEC_ORIGIN;
		QSETV3 (G->self, fld::cu_rmovedir, 799631, G->VEC_ORIGIN_);
	}
	// if (self.movedir == cu_VEC_ORIGIN && !(self.spawnflags & cu_SPAWN_TRIGGERED) ) // always put telespawned monsters where the mapper wants
	t0 = QI (qveq (E (G->self)->movedir, G->VEC_ORIGIN_));
	if (t0)
	{
		t1 = !(float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	}
	if (QF (t0) && t1)
	{
		// self.origin_z = self.origin_z + 1; // raise off floor a bit
		QSETF (G->self, fld::origin_z, 799643, E (G->self)->origin.z + 1.0f);
		// droptofloor();
		bi::droptofloor ();
	}
	// if (!walkmove(0,0))
	t0 = QI (bi::walkmove (0.0f, 0.0f));
	if (!t0)
	{
		// dprint ("walkmonster in wall at: ");
		bi::dprint (qstr::walkmonster_in_wall_at);
		// dprint (vtos(self.origin));
		bi::dprint (bi::vtos (E (G->self)->origin));
		// dprint ("\n");
		bi::dprint (qstr::nl);
	}
	// if (!self.yaw_speed)
	if (!QI (E (G->self)->yaw_speed))
	{
		// self.yaw_speed = 20;
		game::self ().set (&qfields::yaw_speed, 20.0f);
	}
	// self.view_ofs = '0 0 25';
	game::self ().set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 25.0f));
	// if (self.spawnflags & cu_SPAWN_TRIGGERED && self.movedir != cu_VEC_ORIGIN)
	t0 = QI ((float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	t1 = QF (t0) != 0.0f;
	if (QI (t1))
	{
		t1 = qvne (E (G->self)->movedir, G->VEC_ORIGIN_);
	}
	if (QF (t0) && t1)
	{
		// self.velocity = self.movedir;
		game::self ().set (&qfields::velocity, E (G->self)->movedir);
		// self.movedir = cu_VEC_ORIGIN;
		game::self ().set (&qfields::movedir, G->VEC_ORIGIN_);
	}
	// cu_monster_start_go();
	qc::cu_monster_start_go ();
	// }
}

// copper/cu_monsters.qc:679
void cu_walkmonster_start ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_walkmonster_start);
	// cu_monster_start();
	qc::cu_monster_start (game::self ());
	// if (self.nextthink <= time)
	if (E (G->self)->nextthink <= G->time)
	{
		// cu_walkmonster_start_go();
		qc::cu_walkmonster_start_go ();
		// }
		return;
	}
	// self.think = cu_walkmonster_start_go;
	game::self ().set (&qfields::think, G->cu_walkmonster_start_go);
	// }
}

// copper/cu_monsters.qc:700
void cu_flymonster_start_go ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_flymonster_start_go);
	int t0;
	// self.movetype = cu_MOVETYPE_FLY;
	game::self ().set (&qfields::movetype, G->AID_LAVA_NAILS_);
	// if (self.oldorigin != cu_VEC_ORIGIN)
	if (qvne (E (G->self)->oldorigin, G->VEC_ORIGIN_))
	{
		// setorigin(self,self.oldorigin);
		bi::setorigin (G->self, E (G->self)->oldorigin);
	}
	// if (!self.yaw_speed)
	if (!QI (E (G->self)->yaw_speed))
	{
		// self.yaw_speed = 10;
		game::self ().set (&qfields::yaw_speed, 10.0f);
	}
	// self.view_ofs = '0 0 25';
	game::self ().set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 25.0f));
	// if (!walkmove(0,0))
	t0 = QI (bi::walkmove (0.0f, 0.0f));
	if (!t0)
	{
		// dprint ("flymonster in wall at: ");
		// dprint (vtos(self.origin));
		// dprint ("\n");
		game::dprint (qstr::flymonster_in_wall_at, E (G->self)->origin, qstr::nl);
	}
	// cu_monster_start_go();
	qc::cu_monster_start_go ();
	// }
}

// copper/cu_monsters.qc:722
void cu_flymonster_start ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_flymonster_start);
	// cu_monster_start();
	qc::cu_monster_start (game::self ());
	// self.flags = self.flags | cu_FL_FLY;
	game::self ().set (&qfields::flags, (float)((int)E (G->self)->flags | (int)G->TRUE_));
	// if (self.nextthink <= time)
	if (E (G->self)->nextthink <= G->time)
	{
		// cu_flymonster_start_go();
		qc::cu_flymonster_start_go ();
		// }
		return;
	}
	// self.think = cu_flymonster_start_go;
	game::self ().set (&qfields::think, G->cu_flymonster_start_go);
	// }
}

// copper/cu_monsters.qc:740
void cu_swimmonster_start_go ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_swimmonster_start_go);
	// self.movetype = cu_MOVETYPE_FLY;
	game::self ().set (&qfields::movetype, G->AID_LAVA_NAILS_);
	// if (self.oldorigin != cu_VEC_ORIGIN)
	if (qvne (E (G->self)->oldorigin, G->VEC_ORIGIN_))
	{
		// setorigin(self,self.oldorigin);
		bi::setorigin (G->self, E (G->self)->oldorigin);
	}
	// if (!self.yaw_speed)
	if (!QI (E (G->self)->yaw_speed))
	{
		// self.yaw_speed = 20;//10
		game::self ().set (&qfields::yaw_speed, 20.0f);
	}
	// self.view_ofs = '0 0 10';
	game::self ().set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 10.0f));
	// cu_monster_start_go();
	qc::cu_monster_start_go ();
	// }
}

// copper/cu_monsters.qc:757
void cu_swimmonster_start ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_swimmonster_start);
	// cu_monster_start();
	qc::cu_monster_start (game::self ());
	// self.flags = self.flags | cu_FL_SWIM;
	game::self ().set (&qfields::flags, (float)((int)E (G->self)->flags | (int)G->VR_ATT_DAGGER_));
	// if (self.nextthink <= time)
	if (E (G->self)->nextthink <= G->time)
	{
		// cu_swimmonster_start_go();
		qc::cu_swimmonster_start_go ();
		// }
		return;
	}
	// self.think = cu_swimmonster_start_go;
	game::self ().set (&qfields::think, G->cu_swimmonster_start_go);
	// }
}

// copper/cu_monsters.qc:778
float cu_nomonster_findtarget (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_nomonster_findtarget);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	float cu_r, t0;
	int cu_client;
	// if ( cu_sight_entity_time >= time - 0.1 && ( !(self.spawnflags & cu_SPAWN_AMBUSH ) ) )
	t0 = G->cu_sight_entity_time >= (G->time - 0.100000001f);
	if (QI (t0))
	{
		t1 = !(float)((int)self->spawnflags & (int)G->TRUE_);
	}
	if (t0 && t1)
	{
		// cu_client = cu_sight_entity;
		cu_client = G->cu_sight_entity.ofs ();
		// if (cu_client.enemy == self.enemy)
		if (!(E (cu_client)->enemy == self->enemy))
			goto s799779;
		// return cu_FALSE;
		return 0.0f;
	}
	// cu_client = checkclient();
	cu_client = bi::checkclient ().ofs ();
	// if (!cu_client)
	if (!cu_client)
	{
		// return cu_FALSE; // no check entities in PVS
		return 0.0f;
	}
	// if (!cu_FilterTarget(cu_client))
s799779:
	t0 = qc::cu_FilterTarget (self, Ent (cu_client));
	if (!QI (t0))
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (!cu_visible (cu_client))
	t0 = qc::cu_visible (self, Ent (cu_client));
	if (!QI (t0))
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// cu_r = cu_range(cu_client);
	cu_r = qc::cu_range (self, Ent (cu_client));
	// if (cu_r == cu_RANGE_TOOFAR)
	if (cu_r == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// return cu_TRUE;
	return G->TRUE_;
}

// copper/cu_monsters.qc:811
void cu_nomonster_sleep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_nomonster_sleep);
	const Ent self = game::self ();
	float t0;
	// if (cu_nomonster_findtarget())
	t0 = qc::cu_nomonster_findtarget (self) != 0.0f;
	if (QI (t0))
	{
		// cu_sight_entity = self;
		G->cu_sight_entity = G->self;
		// cu_sight_entity_time = time;
		G->cu_sight_entity_time = G->time;
		// self.cu_show_hostile = time + 1;
		self.set (&qfields::cu_show_hostile, G->time + 1.0f);
		// cu_SUB_UseTargets();
		qc::cu_SUB_UseTargets ();
		// self.think = cu_SUB_Remove;
		self.set (&qfields::think, G->cu_SUB_Remove);
	}
	// self.nextthink = time + 0.2;
	self.set (&qfields::nextthink, G->time + 0.200000003f);
	// }
}

// copper/cu_monsters.qc:826
void cu_nomonster_find (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_nomonster_find);
	int cu_e;
	// self.think = cu_nomonster_sleep;
	self.set (&qfields::think, G->cu_nomonster_sleep);
	// self.nextthink = time + 0.2;
	self.set (&qfields::nextthink, G->time + 0.200000003f);
	// if (self.target != cu_string_null)
	if (QI (QCPP_SNE (self->target, G->cu_string_null)))
	{
		// cu_e = find(world, targetname, self.target);
		cu_e = bi::find (G->world, fld::targetname, self->target).ofs ();
		// while(cu_e)
		for (;;)
		{
			frame.loop ();
			if (!cu_e)
				break;
			// if (cu_e.classname != "path_corner")
			if (QI (QCPP_SNE (E (cu_e)->classname, qstr::path_corner)))
			{
				// return;
				return;
			}
			// cu_e = find(cu_e, targetname, self.target);
			cu_e = bi::find (Ent (cu_e), fld::targetname, self->target).ofs ();
		}
		// }
	}
	// if (self.cu_target2 != cu_string_null)
	if (QI (QCPP_SNE (self->cu_target2, G->cu_string_null)))
	{
		// cu_e = find(world, targetname, self.cu_target2);
		cu_e = bi::find (G->world, fld::targetname, self->cu_target2).ofs ();
		// while(cu_e)
		for (;;)
		{
			frame.loop ();
			if (!cu_e)
				break;
			// if (cu_e.classname != "path_corner")
			if (QI (QCPP_SNE (E (cu_e)->classname, qstr::path_corner)))
			{
				// return;
				return;
			}
			// cu_e = find(cu_e, targetname, self.cu_target2);
			cu_e = bi::find (Ent (cu_e), fld::targetname, self->cu_target2).ofs ();
		}
		// }
	}
	// if (self.cu_target3 != cu_string_null)
	if (QI (QCPP_SNE (self->cu_target3, G->cu_string_null)))
	{
		// cu_e = find(world, targetname, self.cu_target3);
		cu_e = bi::find (G->world, fld::targetname, self->cu_target3).ofs ();
		// while(cu_e)
		for (;;)
		{
			frame.loop ();
			if (!cu_e)
				break;
			// if (cu_e.classname != "path_corner")
			if (QI (QCPP_SNE (E (cu_e)->classname, qstr::path_corner)))
			{
				// return;
				return;
			}
			// cu_e = find(cu_e, targetname, self.cu_target3);
			cu_e = bi::find (Ent (cu_e), fld::targetname, self->cu_target3).ofs ();
		}
		// }
	}
	// if (self.cu_target4 != cu_string_null)
	if (QI (QCPP_SNE (self->cu_target4, G->cu_string_null)))
	{
		// cu_e = find(world, targetname, self.cu_target4);
		cu_e = bi::find (G->world, fld::targetname, self->cu_target4).ofs ();
		// while(cu_e)
		for (;;)
		{
			frame.loop ();
			if (!cu_e)
				break;
			// if (cu_e.classname != "path_corner")
			if (QI (QCPP_SNE (E (cu_e)->classname, qstr::path_corner)))
			{
				// return;
				return;
			}
			// cu_e = find(cu_e, targetname, self.cu_target4);
			cu_e = bi::find (Ent (cu_e), fld::targetname, self->cu_target4).ofs ();
		}
		// }
	}
	// remove(self);
	bi::remove (self);
	// }
}

// copper/cu_monsters.qc:876
void cu_nomonster_go (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_nomonster_go);
	int t0;
	// self.solid = cu_SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = cu_MOVETYPE_FLY;
	self.set (&qfields::movetype, G->AID_LAVA_NAILS_);
	// setsize(self, cu_VEC_HULL_MIN, cu_VEC_HULL_MAX);
	bi::setsize (self, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
	// self.think = cu_nomonster_find;
	self.set (&qfields::think, G->cu_nomonster_find);
	// self.view_ofs = '0 0 25';
	self.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 25.0f));
	// self.nextthink = time + 0.2 + random();
	t0 = QI (G->time + 0.200000003f);
	t0 = QI (QF (t0) + qbi::random ());
	self.set (&qfields::nextthink, QF (t0));
	// }
}

// copper/cu_monsters.qc:887
float cu_nomonster (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_nomonster);
	float t0;
	int t1 = I (87872); // (read before written on a path: the VM's slot)
	// if (cvar("nomonsters") == 0)
	t0 = bi::cvar (qstr::nomonsters) == 0.0f;
	if (QI (t0))
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (self.target == cu_string_null &&
	t0 = QCPP_SEQ (self->target, G->cu_string_null);
	if (QI (t0))
	{
		// self.cu_target2 == cu_string_null &&
		t1 = QI (QCPP_SEQ (self->cu_target2, G->cu_string_null));
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		// self.cu_target3 == cu_string_null &&
		t1 = QI (QCPP_SEQ (self->cu_target3, G->cu_string_null));
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		// self.cu_target4 == cu_string_null &&
		t1 = QI (QCPP_SEQ (self->cu_target4, G->cu_string_null));
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		// self.killtarget == cu_string_null)
		t1 = QI (QCPP_SEQ (self->killtarget, G->cu_string_null));
	}
	if (t0 && QF (t1))
	{
		// remove(self);
		bi::remove (self);
		// return cu_TRUE;
		return G->TRUE_;
	}
	// self.health = 1;
	self.set (&qfields::health, 1.0f);
	// self.flags += cu_FL_MONSTER;
	t1 = QCPP_ADDRESS (self, fld::flags, 799944);
	QCPP_STOREP (t1, QI (self->flags + G->FL_MONSTER_));
	// if (self.targetname != cu_string_null && self.spawnflags & cu_SPAWN_TRIGGERED)
	t0 = QCPP_SNE (self->targetname, G->cu_string_null);
	if (QI (t0))
	{
		t1 = QI ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	}
	if (t0 && QF (t1))
	{
		// self.use = cu_nomonster_go;
		self.set (&qfields::use, G->cu_nomonster_go);
		// return cu_TRUE;
		return G->TRUE_;
	}
	// cu_nomonster_go();
	qc::cu_nomonster_go (self);
	// return cu_TRUE;
	return G->TRUE_;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_TallyHitpoints ()
{
	float* const qg = qcvm->globals;
	qc::cu_TallyHitpoints (game::self ());
	QCPP_DONEG ();
}
void cu_monster_spawnsetup_go ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_spawnsetup_go (game::self ());
	QCPP_DONEG ();
}
void cu_monster_spawnsetup ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_monster_spawnsetup (game::self (), game::Fn (I (OFS_PARM0)));
}
void cu_addmonster ()
{
	float* const qg = qcvm->globals;
	qc::cu_addmonster (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void cu_monster_check_enemy_activator ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_monster_check_enemy_activator (Ent (I (OFS_PARM0)));
}
void cu_monster_check_enemy_inheritance ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_monster_check_enemy_inheritance (Ent (I (OFS_PARM0)));
}
void cu_find_touching ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::cu_find_touching (game::self (), F (OFS_PARM0)).ofs ();
}
void cu_mon_spawner_tryspawn ()
{
	float* const qg = qcvm->globals;
	qc::cu_mon_spawner_tryspawn ();
	QCPP_DONEG ();
}
void cu_mon_spawner_use ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::cu_mon_spawner_use (game::Fn (I (OFS_PARM0))).ofs ();
}
void cu_monster_kill ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_kill (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void cu_monster_use ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_use (game::self ());
	QCPP_DONEG ();
}
void cu_monster_alt_use ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_monster_alt_use (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
}
void cu_monster_death_use ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_death_use ();
	QCPP_DONEG ();
}
void cu_monster_start ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_start (game::self ());
	QCPP_DONEG ();
}
void cu_monster_start_go ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_start_go ();
	QCPP_DONEG ();
}
void cu_walkmonster_start_go ()
{
	float* const qg = qcvm->globals;
	qc::cu_walkmonster_start_go ();
	QCPP_DONEG ();
}
void cu_walkmonster_start ()
{
	float* const qg = qcvm->globals;
	qc::cu_walkmonster_start ();
	QCPP_DONEG ();
}
void cu_flymonster_start_go ()
{
	float* const qg = qcvm->globals;
	qc::cu_flymonster_start_go ();
	QCPP_DONEG ();
}
void cu_flymonster_start ()
{
	float* const qg = qcvm->globals;
	qc::cu_flymonster_start ();
	QCPP_DONEG ();
}
void cu_swimmonster_start_go ()
{
	float* const qg = qcvm->globals;
	qc::cu_swimmonster_start_go ();
	QCPP_DONEG ();
}
void cu_swimmonster_start ()
{
	float* const qg = qcvm->globals;
	qc::cu_swimmonster_start ();
	QCPP_DONEG ();
}
void cu_nomonster_findtarget ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_nomonster_findtarget (game::self ());
}
void cu_nomonster_sleep ()
{
	float* const qg = qcvm->globals;
	qc::cu_nomonster_sleep ();
	QCPP_DONEG ();
}
void cu_nomonster_find ()
{
	float* const qg = qcvm->globals;
	qc::cu_nomonster_find (game::self ());
	QCPP_DONEG ();
}
void cu_nomonster_go ()
{
	float* const qg = qcvm->globals;
	qc::cu_nomonster_go (game::self ());
	QCPP_DONEG ();
}
void cu_nomonster ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_nomonster (game::self ());
}
} // namespace qct
