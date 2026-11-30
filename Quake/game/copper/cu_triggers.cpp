// cu_triggers.cpp -- the game code of QuakeC's copper/cu_triggers.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_triggers.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int count = 527;
constexpr int target = 90;
constexpr int velocity = 16;
constexpr int targetname = 91;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
} // namespace fld
namespace qb
{
constexpr int setmodel = 4;
constexpr int setorigin = 3;
constexpr int setsize = 5;
constexpr int remove = 14;
constexpr int dprint = 22;
constexpr int makevectors = 2;
constexpr int objerror = 10;
constexpr int find = 17;
constexpr int cvar_set = 49;
constexpr int cvar = 38;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_trigger_reactivate = 22409;
constexpr int cu_CheckValidTouch = 22410;
constexpr int cu_InitTrigger = 22411;
constexpr int cu_InitTriggerBounds = 22412;
constexpr int cu_InitTriggerSounds = 22413;
constexpr int cu_multi_wait = 22414;
constexpr int cu_multi_trigger = 22415;
constexpr int cu_multi_trigger_coop = 22416;
constexpr int cu_multi_killed = 22417;
constexpr int cu_multi_use = 22418;
constexpr int cu_multi_touch = 22419;
constexpr int cu_init_trigger_multiple = 22420;
constexpr int cu_trigger_multiple = 22421;
constexpr int cu_trigger_multiple_box = 22422;
constexpr int cu_trigger_once = 22423;
constexpr int cu_trigger_once_box = 22424;
constexpr int cu_secret_use = 22425;
constexpr int cu_trigger_secret_setup = 22426;
constexpr int cu_target_secret_check = 22427;
constexpr int cu_target_secret = 22428;
constexpr int cu_trigger_secret = 22429;
constexpr int cu_trigger_secret_box = 22430;
constexpr int cu_skill_set = 22431;
constexpr int cu_target_setskill_use = 22432;
constexpr int cu_target_setskill = 22433;
constexpr int cu_trigger_skill_touch = 22434;
constexpr int cu_trigger_setskill = 22435;
constexpr int cu_trigger_onlyregistered_touch = 22436;
constexpr int cu_trigger_onlyregistered = 22437;
constexpr int cu_hurt_on = 22438;
constexpr int cu_hurt_retouch = 22439;
constexpr int cu_hurt_touch = 22440;
constexpr int cu_trigger_hurt = 22441;
constexpr int cu_trigger_hurt_box = 22442;
constexpr int cu_trigger_push_touch = 22443;
constexpr int cu_trigger_push_find = 22444;
constexpr int cu_trigger_push = 22445;
constexpr int cu_trigger_monsterjump_touch = 22446;
constexpr int cu_trigger_monsterjump_init = 22447;
constexpr int cu_trigger_monsterjump = 22448;
constexpr int cu_trigger_monsterjump_box = 22449;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// copper/cu_triggers.qc:60
void cu_trigger_reactivate ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_reactivate, 3);
	const Ent self = game::self ();
	// if (self.max_health)
	if (self->max_health != 0.0f)
	{
		// self.solid = cu_SOLID_BBOX;
		self.set (&qfields::solid, G->VR_ATT_DAGGER_);
		// else
		// self.solid = cu_SOLID_TRIGGER;
	}
	else
	{
		self.set (&qfields::solid, G->TRUE_);
		// self.use = self.cu_think1;
	}
	self.set (&qfields::use, self->cu_think1);
	// force_retouch = 2;  // make sure even still objects get hit
	G->force_retouch = 2.0f;
	// }
}

// copper/cu_triggers.qc:78
float cu_CheckValidTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_CheckValidTouch, 3);
	// if (other.classname != "player")
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player"))))
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (other.health <= 0)
	if (E(G->other)->health <= 0.0f)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (other.movetype == cu_MOVETYPE_NOCLIP)
	if (E(G->other)->movetype == G->FL_CLIENT_)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (other.flags & cu_CFL_LIMBO)
	if ((float)((int)E(G->other)->flags & (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_) != 0.0f)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// return cu_TRUE;
	return G->TRUE_;
}

// copper/cu_triggers.qc:98
void cu_InitTrigger ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_InitTrigger, 3);
	const Ent self = game::self ();
	// if (self.angles != '0 0 0')
	if (qvne(self->angles, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// cu_SetMovedir ();
		qc::cu_SetMovedir();
	}
	// if (!self.health)
	if (!QI(self->health))
	{
		// self.solid = cu_SOLID_TRIGGER;
		self.set (&qfields::solid, G->TRUE_);
	}
	// setmodel (self, self.model); // set size and link into world
	QBUILTIN(qb::setmodel, G->self, self->model.bits ());
	// self.movetype = cu_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// if (self.spawnflags & cu_SPAWNFLAG_TRIGGER_FIRST)
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.solid = cu_SOLID_NOT;
		self.set (&qfields::solid, 0.0f);
		// self.cu_think1 = self.use;
		self.set (&qfields::cu_think1, self->use);
		// self.use = cu_trigger_reactivate;
		self.set (&qfields::use, G->cu_trigger_reactivate);
	}
	// if (self.distance > 1)
	if (self->distance > 1.0f)
	{
		// self.distance = cu_cos(self.distance / 2);
		F(OFS_RETURN) = qc::cu_cos(self->distance / 2.0f);
		self.set (&qfields::distance, F(OFS_RETURN));
	}
	// self.modelindex = 0;
	self.set (&qfields::modelindex, 0.0f);
	// self.model = cu_string_null;
	self.set (&qfields::model, G->cu_string_null);
	// }
}

// copper/cu_triggers.qc:132
void cu_InitTriggerBounds ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_InitTriggerBounds, 2);
	const Ent self = game::self ();
	// if (!self.health)
	if (!QI(self->health))
	{
		// self.solid = cu_SOLID_TRIGGER;
		self.set (&qfields::solid, G->TRUE_);
	}
	// setorigin (self, self.origin);
	QBUILTIN(qb::setorigin, G->self, self->origin);
	// if (self.size != '0 0 0')
	if (qvne(self->size, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// setsize (self, self.size * -0.5, self.size * 0.5);
		QBUILTIN(qb::setsize, G->self, self->size * -0.5f, self->size * 0.5f);
		// else if (self.mangle != '0 0 0')
	}
	else if (qvne(self->mangle, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// setsize (self, self.mangle * -0.5, self.mangle * 0.5);
		QBUILTIN(qb::setsize, G->self, self->mangle * -0.5f, self->mangle * 0.5f);
		// self.mangle = '0 0 0'; // so setMoveDir doesn't think our mangle is our angle
		self.set (&qfields::mangle, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	// if (self.angles != '0 0 0')
	if (qvne(self->angles, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// cu_SetMovedir ();
		qc::cu_SetMovedir();
	}
	// if (self.distance > 1)
	if (self->distance > 1.0f)
	{
		// self.distance = cu_cos(self.distance / 2);
		F(OFS_RETURN) = qc::cu_cos(self->distance / 2.0f);
		self.set (&qfields::distance, F(OFS_RETURN));
	}
	// if (self.spawnflags & cu_SPAWNFLAG_TRIGGER_FIRST)
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.solid = cu_SOLID_NOT;
		self.set (&qfields::solid, 0.0f);
		// self.cu_think1 = self.use;
		self.set (&qfields::cu_think1, self->use);
		// self.use = cu_trigger_reactivate;
		self.set (&qfields::use, G->cu_trigger_reactivate);
	}
	// self.movetype = cu_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// }
}

// copper/cu_triggers.qc:175
void cu_InitTriggerSounds ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_InitTriggerSounds, 3);
	const Ent self = game::self ();
	// if (!self.noise)
	if (QCPP_SNOT(self->noise))
	{
		// if (self.sounds == 1)
		switch (qcpp_case(self->sounds))
		{
		case 1:
			// self.noise = "misc/secret.wav";
			self.set (&qfields::noise, game::Str (QSTR(56845, "misc/secret.wav")));
			// else if (self.sounds == 2)
			break;
		case 2:
			// self.noise = "misc/talk.wav";
			self.set (&qfields::noise, game::Str (QSTR(54050, "misc/talk.wav")));
			// else if (self.sounds == 3)
			break;
		case 3:
			// self.noise = "misc/trigger1.wav";
			self.set (&qfields::noise, game::Str (QSTR(56846, "misc/trigger1.wav")));
			break;
		}
		// if (self.noise)
	}
	if (self->noise.id ())
	{
		// cu_precache_sound_safe (self.noise);
		qc::cu_precache_sound_safe(QI(self->noise.bits ()));
	}
	// if (self.noise2)
	if (self->noise2.id ())
	{
		// cu_precache_sound_safe (self.noise2);
		qc::cu_precache_sound_safe(QI(self->noise2.bits ()));
	}
	// }
}

// copper/cu_triggers.qc:196
void cu_multi_wait ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_multi_wait, 3);
	const Ent self = game::self ();
	// if (self.max_health)
	if (self->max_health != 0.0f)
	{
		// self.health = self.max_health;
		self.set (&qfields::health, self->max_health);
		// self.takedamage = cu_DAMAGE_YES;
		self.set (&qfields::takedamage, G->TRUE_);
		// self.solid = cu_SOLID_BBOX;
		self.set (&qfields::solid, G->VR_ATT_DAGGER_);
	}
	// }
}

// copper/cu_triggers.qc:209
float cu_multi_trigger ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_multi_trigger, 3);
	const Ent self = game::self ();
	// if (self.nextthink > time)
	if (self->nextthink > G->time)
	{
		// return cu_FALSE;  // already been triggered
		return 0.0f;
	}
	// if (self.cu_customflags & cu_CFL_LOCKED)
	if ((float)((int)self->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// cu_activator = self.enemy;
	G->cu_activator = self->enemy;
	// if (self.classname == "trigger_secret")
	if (QCPP_SEQ(self->classname, QSTR(55125, "trigger_secret")))
	{
		// cu_SUB_UseTargetsSilent();
		qc::cu_SUB_UseTargetsSilent();
		// cu_secret_use();
		qc::cu_secret_use();
		// return cu_FALSE;
		return 0.0f;
	}
	// cu_playercount_convert(count);
	qc::cu_playercount_convert(fld::count);
	// if (self.count > 0)
	if (self->count > 0.0f)
	{
		// self.count -= 1;
		self.set (&qfields::count, self->count - 1.0f);
		// if (self.count == 0)
		if (self->count == 0.0f)
		{
			// remove(self);
			QBUILTIN(qb::remove, G->self);
		}
		// cu_SUB_UseTargets();
	}
	qc::cu_SUB_UseTargets();
	// if (self.noise != cu_string_null)
	if (QI(QCPP_SNE(self->noise, G->cu_string_null)))
	{
		// cu_sound_delayed (self, cu_CHAN_VOICE, self.noise, 1, cu_ATTN_NORM, self.delay);
		qc::cu_sound_delayed(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise.bits ()), 1.0f, G->TRUE_, self->delay);
	}
	// self.takedamage = cu_DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// if (self.wait > 0)
	if (self->wait > 0.0f)
	{
		// self.think = cu_multi_wait;
		self.set (&qfields::think, G->cu_multi_wait);
		// self.nextthink = time + self.wait;
		self.set (&qfields::nextthink, G->time + self->wait);
		// return cu_TRUE;
		return G->TRUE_;
	}
	// self.touch = cu_SUB_Null;
	self.set (&qfields::touch, G->cu_SUB_Null);
	// cu_SUB_RemoveSoon();
	qc::cu_SUB_RemoveSoon();
	// return cu_TRUE;
	return G->TRUE_;
}

// copper/cu_triggers.qc:262
float cu_multi_trigger_coop ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_multi_trigger_coop, 4);
	const Ent self = game::self ();
	// if (self.cu_customflags & cu_CFL_LOCKED)
	if ((float)((int)self->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// dprint("  trigger is locked: not firing\n");
		QBUILTIN(qb::dprint, QSTR(75938, "  trigger is locked: not firing\n"));
		// return cu_FALSE;
		return 0.0f;
	}
	// if (time != self.cu_dmgtime)
	if (G->time != self->cu_dmgtime)
	{
		// if (time < self.cu_attack_finished)
		if (G->time < self->cu_attack_finished)
		{
			// return cu_FALSE;
			return 0.0f;
		}
		// cu_playercount_convert(count);
	}
	qc::cu_playercount_convert(fld::count);
	// if (self.count > 0)
	if (self->count > 0.0f)
	{
		// self.count -= 1;
		self.set (&qfields::count, self->count - 1.0f);
		// if (self.count == 0)
		if (self->count == 0.0f)
		{
			// remove(self);
			QBUILTIN(qb::remove, G->self);
		}
		// cu_activator = self.enemy;
	}
	G->cu_activator = self->enemy;
	// cu_SUB_UseTargets();
	qc::cu_SUB_UseTargets();
	// if (self.noise)
	if (self->noise.id ())
	{
		// sound (self, cu_CHAN_VOICE, self.noise, 1, cu_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise.bits ()), 1.0f, G->TRUE_);
	}
	// if (self.spawnflags & cu_SPAWNFLAG_ALL_CLIENTS)
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// self.cu_dmgtime = time;
		self.set (&qfields::cu_dmgtime, G->time);
	}
	// self.cu_attack_finished = time + self.wait;
	self.set (&qfields::cu_attack_finished, G->time + self->wait);
	// return cu_TRUE;
	return G->TRUE_;
}

// copper/cu_triggers.qc:298
void cu_multi_killed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_multi_killed, 3);
	const Ent self = game::self ();
	// self.enemy = cu_damage_attacker;
	self.set (&qfields::enemy, G->cu_damage_attacker);
	// cu_multi_trigger();
	qc::cu_multi_trigger();
	// }
}

// copper/cu_triggers.qc:304
void cu_multi_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_multi_use, 3);
	const Ent self = game::self ();
	// self.enemy = cu_activator;
	self.set (&qfields::enemy, G->cu_activator);
	// cu_multi_trigger();
	qc::cu_multi_trigger();
	// }
}

// copper/cu_triggers.qc:310
void cu_multi_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_multi_touch, 4);
	float t0;
	int t1 = I(87872); // (read before written on a path: the VM's slot)
	// if (self.spawnflags & cu_SPAWNFLAG_TRIGGER_MONSTERS)
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// if (!(other.flags & cu_FL_MONSTER))
		if (!QI((float)((int)E(G->other)->flags & (int)G->FL_MONSTER_)))
		{
			// return;
			return;
		}
		// if (!(other.enemy != world || other.goalentity != world))
		t0 = E(G->other)->enemy != G->world;
		if (!QI(t0))
		{
			t1 = QI(E(G->other)->goalentity != G->world);
		}
		if (t0 || QF(t1)) goto s802575;
		// return;
		return;
	}
	// else if (!cu_CheckValidTouch())
	t0 = qc::cu_CheckValidTouch();
	if (!QI(t0))
	{
		// return;
		return;
	}
	// if (self.movedir != '0 0 0')
s802575:
	if (qvne(E(G->self)->movedir, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// makevectors (other.v_angle);
		QBUILTIN(qb::makevectors, E(G->other)->v_angle);
		// if (v_forward * self.movedir < self.distance)
		if (qdot(G->v_forward, E(G->self)->movedir) < E(G->self)->distance)
		{
			// return;  // not facing the right way
			return;
		}
		// self.enemy = other;
	}
	game::self ().set (&qfields::enemy, G->other);
	// if (!self.cu_th_checkattack)
	if (!E(G->self)->cu_th_checkattack)
	{
		// self.cu_th_checkattack = cu_multi_trigger;
		game::self ().set (&qfields::cu_th_checkattack, G->cu_multi_trigger);
	}
	// self.cu_th_checkattack();
	QCALLD(E(G->self)->cu_th_checkattack);
	// }
}

// copper/cu_triggers.qc:341
void cu_init_trigger_multiple ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_init_trigger_multiple, 2);
	const Ent self = game::self ();
	// if (!self.wait)
	if (!QI(self->wait))
	{
		// self.wait = 0.2;
		self.set (&qfields::wait, 0.200000003f);
	}
	// self.use = cu_multi_use;
	self.set (&qfields::use, G->cu_multi_use);
	// if (self.health)
	if (self->health != 0.0f)
	{
		// if (self.spawnflags & cu_SPAWNFLAG_NOTOUCH)
		if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			// objerror ("init_trigger: health and notouch don't make sense together\n");
			QBUILTIN(qb::objerror, QSTR(75939, "init_trigger: health and notouch don't make sense together\n"));
		}
		// if (self.spawnflags & cu_SPAWNFLAG_ALL_CLIENTS)
		if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
		{
			// objerror ("init_trigger: allclients and health don't make sense together\n");
			QBUILTIN(qb::objerror, QSTR(75940, "init_trigger: allclients and health don't make sense togethe..."));
		}
		// self.max_health = self.health;
		self.set (&qfields::max_health, self->health);
		// self.cu_th_die = cu_multi_killed;
		self.set (&qfields::cu_th_die, G->cu_multi_killed);
		// self.takedamage = cu_DAMAGE_YES;
		self.set (&qfields::takedamage, G->TRUE_);
		// self.solid = cu_SOLID_BBOX;
		self.set (&qfields::solid, G->VR_ATT_DAGGER_);
		// setorigin (self, self.origin); // make sure it links into the world
		QBUILTIN(qb::setorigin, G->self, self->origin);
		// }
		return;
	}
	// self.solid = cu_SOLID_TRIGGER;
	self.set (&qfields::solid, G->TRUE_);
	// if (self.spawnflags & cu_SPAWNFLAG_ALL_CLIENTS)
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// if (self.spawnflags & cu_SPAWNFLAG_NOTOUCH)
		if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			// objerror ("init_trigger: allclients and notouch don't make sense together\n");
			QBUILTIN(qb::objerror, QSTR(75941, "init_trigger: allclients and notouch don't make sense togeth..."));
		}
		// self.cu_th_checkattack = cu_multi_trigger_coop;
		self.set (&qfields::cu_th_checkattack, G->cu_multi_trigger_coop);
	}
	// if ( !(self.spawnflags & cu_SPAWNFLAG_NOTOUCH) )
	if (!QI((float)((int)self->spawnflags & (int)G->TRUE_)))
	{
		// self.touch = cu_multi_touch;
		self.set (&qfields::touch, G->cu_multi_touch);
	}
	// }
}

/*cu:QUAKED trigger_multiple (.5 .0 .5) ? NOTOUCH ? TRIGGER_FIRST MONSTERS ALL_CLIENTS
Variable sized repeatable trigger.
Must be targeted at one or more entities.

Flags:
"notouch" only triggered by other entities, not by touching
"all_clients" will trigger once per client touching it on the same frame before waiting (default behavior is to trigger only for the first touch event, ie the lowest-numbered client). use if you want to trigger a target_items or target_heal and have every client in the trigger affected by the result.
"trigger_first" won't be touchable until triggered once by something else
"monsters" monsters will fire this trigger (and count as activator, so be careful)

Keys:
"angle" the trigger will only fire when someone is facing the direction of the angle, use 360 for angle 0.
"distance" degrees of tolerance on facing angle if 'angle' is set
"delay" delay before firing (after trigger)
"health" solid, must be killed to activate
"message" message to display when triggered
"sounds"
    1 = secret
    2 = beep beep
	3 = large switch
	4 = it is a mysteryyy
	-1 = silent
"noise"	choose your own .wav
"target"  entity to trigger (required)
"targetname"  entity name
"wait" delay between triggerings (default: 0.2) (NOTE: wait -1 with all_clients will not work like you think.)
*/
// copper/cu_triggers.qc:415
void cu_trigger_multiple ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_multiple, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// cu_InitTriggerSounds();
	qc::cu_InitTriggerSounds();
	// cu_init_trigger_multiple();
	qc::cu_init_trigger_multiple();
	// cu_InitTrigger ();
	qc::cu_InitTrigger();
	// }
}

/*cu:QUAKED trigger_multiple_box (.5 .5 0) (-8 -8 -8) (8 8 8) ? ? TRIGGER_FIRST MONSTERS ALL_CLIENTS
Trigger multiple. Variable sized repeatable trigger. Must be targeted at one or more entities.

Quoth2-style edict-saving bounding box trigger: define size with 'size', and the trigger volume will be that size centered on the trigger's origin.

Flags:
"all_clients" will trigger once per client touching it on the same frame before waiting (default behavior is to trigger only for the first touch event, ie the lowest-numbered client). use if you want to trigger a target_items or target_heal and have every client in the trigger affected by the result.
"trigger_first" won't be touchable until triggered once by something else
"monsters" monsters will fire this trigger (and count as activator, so be careful)

Keys:
"angle" the trigger will only fire when someone is facing the direction of the angle, use "360" for angle 0.
"distance" dot product result to compare "angle" against. 0 is 90 degrees off (default), 0.7 is 45 degrees.
"delay" delay before firing (after trigger)
"health" button must be killed to activate
"message" message to display when triggered
"sounds"
    1 = secret
    2 = beep beep
	3 = large switch
	4 = it is a mysteryyy
	-1 = silent
"noise"	choose your own .wav
"target"  entity to trigger (required)
"targetname"  entity name
"wait" delay between triggerings (default: 0.2) (NOTE: wait -1 with all_clients will not work like you think.)
*/
// copper/cu_triggers.qc:468
void cu_trigger_multiple_box ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_multiple_box, 1);
	const Ent self = game::self ();
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// cu_InitTriggerSounds();
	qc::cu_InitTriggerSounds();
	// cu_init_trigger_multiple();
	qc::cu_init_trigger_multiple();
	// setorigin (self, self.origin); // make sure it links into the world
	QBUILTIN(qb::setorigin, G->self, self->origin);
	// cu_InitTriggerBounds ();
	qc::cu_InitTriggerBounds();
	// }
}

/*cu:QUAKED trigger_once (.5 .0 .5) ? NOTOUCH ? TRIGGER_FIRST MONSTERS
Variable sized trigger. Triggers once, then removes itself. You must set the key "target" to the name of another object in the level that has a matching "targetname". If notouch is set, the trigger is only fired by other entities, not by touching.

Wait is always -1.

Flags:
"notouch" only triggered by other entities, not by touching
"trigger_first" won't be touchable until triggered once by something else
"monsters" monsters will fire this trigger (and count as activator, so be careful)

Keys:
"angle" the trigger will only fire when someone is facing the direction of the angle, use "360" for angle 0.
"distance" dot product result to compare "angle" against. 0 is 90 degrees off (default), 0.7 is 45 degrees.
"delay" delay before firing (after trigger)
"health" button must be killed to activate
"message" message to display when triggered
"sounds"
    1 = secret
    2 = beep beep
	3 = large switch
	4 = it is a mysteryyy
	-1 = silent
"noise"	choose your own .wav
"target"  entity to trigger (required)
"targetname"  entity name
*/
// copper/cu_triggers.qc:517
void cu_trigger_once ()
{
	const FnFrame frame (fnum::cu_trigger_once, 3);
	const Ent self = game::self ();
	// self.wait = -1;
	self.set (&qfields::wait, -1.0f);
	// cu_trigger_multiple();
	qc::cu_trigger_multiple();
	// }
}

/*cu:QUAKED trigger_once_box (.5 .0 .5) ? ? ? TRIGGER_FIRST MONSTERS
Quoth2-style cache-saving bounding box triggers: define size with "mangle", as total dimensions in xyz - trigger volume will be that size centered on the trigger_multiple_box's origin.  otherwise acts like a normal trigger.

Wait is always -1.

Quoth2-style edict-saving bounding box trigger: define size with 'size', and the trigger volume will be that size centered on the trigger's origin.

Flags:
"trigger_first" won't be touchable until triggered once by something else
"monsters" monsters will fire this trigger (and count as activator, so be careful)

Keys:
"angle" the trigger will only fire when someone is facing the direction of the angle, use "360" for angle 0.
"distance" dot product result to compare "angle" against. 0 is 90 degrees off (default), 0.7 is 45 degrees.
"delay" delay before firing (after trigger)
"health" button must be killed to activate
"message" message to display when triggered
"sounds"
    1 = secret
    2 = beep beep
	3 = large switch
	4 = it is a mysteryyy
	-1 = silent
"noise"	choose your own .wav
"target"  entity to trigger (required)
"targetname"  entity name
*/
// copper/cu_triggers.qc:564
void cu_trigger_once_box ()
{
	const FnFrame frame (fnum::cu_trigger_once_box, 3);
	const Ent self = game::self ();
	// self.wait = -1;
	self.set (&qfields::wait, -1.0f);
	// cu_trigger_multiple_box();
	qc::cu_trigger_multiple_box();
	// }
}

// copper/cu_triggers.qc:590
void cu_secret_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_secret_use, 3);
	const Ent self = game::self ();
	// if (cu_activator.classname != "player")
	if (QI(QCPP_SNE(E(G->cu_activator)->classname, QSTR(53483, "player"))))
	{
		// return;
		return;
	}
	// if (self.noise)
	if (self->noise.id ())
	{
		// sound (self, cu_CHAN_VOICE, self.noise, 1, cu_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise.bits ()), 1.0f, G->TRUE_);
	}
	// if (self.spawnflags & cu_SPAWNFLAG_SUPERSECRET)
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// total_secrets = total_secrets + 1;
		G->total_secrets = G->total_secrets + 1.0f;
		// WriteByte (cu_MSG_ALL, cu_SVC_UPDATESTAT);
		qc::WriteByte(G->VR_ATT_DAGGER_, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// WriteByte (cu_MSG_ALL, cu_STAT_TOTALSECRETS);
		qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_WETSUIT_);
		// WriteLong (cu_MSG_ALL, total_secrets);
		qc::WriteLong(G->VR_ATT_DAGGER_, G->total_secrets);
	}
	// found_secrets = found_secrets + 1;
	G->found_secrets = G->found_secrets + 1.0f;
	// WriteByte (cu_MSG_ALL, cu_SVC_FOUNDSECRET);
	qc::WriteByte(G->VR_ATT_DAGGER_, G->SVC_FOUNDSECRET_);
	// cu_SUB_PrintMessage();
	qc::cu_SUB_PrintMessage();
	// cu_sprint2_to_others(cu_activator.netname, " found a secret area\n", cu_activator);
	qc::cu_sprint2_to_others(QI(E(G->cu_activator)->netname.bits ()), QSTR(75942, " found a secret area\n"), G->cu_activator.ofs ());
	// self.touch = cu_SUB_Null;
	self.set (&qfields::touch, G->cu_SUB_Null);
	// cu_SUB_RemoveSoon();
	qc::cu_SUB_RemoveSoon();
	// }
}

// copper/cu_triggers.qc:619
void cu_trigger_secret_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_secret_setup, 3);
	const Ent self = game::self ();
	// if (!(self.spawnflags & cu_SPAWNFLAG_SUPERSECRET))
	if (!QI((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_)))
	{
		// total_secrets = total_secrets + 1;
		G->total_secrets = G->total_secrets + 1.0f;
	}
	// self.spawnflags = cu_not(self.spawnflags, cu_SPAWNFLAG_TRIGGER_MONSTERS); // jic of old stale spawnflags 8
	F(OFS_RETURN) = qc::cu_not(self->spawnflags, G->FL_CLIENT_);
	self.set (&qfields::spawnflags, F(OFS_RETURN));
	// self.wait = -1;
	self.set (&qfields::wait, -1.0f);
	// self.classname = "trigger_secret";
	self.set (&qfields::classname, game::Str (QSTR(55125, "trigger_secret")));
	// if (self.message == cu_string_null)
	if (QCPP_SEQ(self->message, G->cu_string_null))
	{
		// if (self.spawnflags & cu_SPAWNFLAG_SUPERSECRET)
		if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// self.message = "You found a \bvery\b secret area!";
			self.set (&qfields::message, game::Str (QSTR(75943, "You found a .... secret area!")));
			// else
			// self.message = "You found a secret area!";
		}
		else
		{
			self.set (&qfields::message, game::Str (QSTR(56848, "You found a secret area!")));
			// if (!self.sounds)
		}
	}
	if (!QI(self->sounds))
	{
		// self.sounds = 1;
		self.set (&qfields::sounds, 1.0f);
	}
	// cu_InitTriggerSounds();
	qc::cu_InitTriggerSounds();
	// }
}

// copper/cu_triggers.qc:644
void cu_target_secret_check ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_secret_check, 4);
	const Ent self = game::self ();
	float t2 = F(87873); // (read before written on a path: the VM's slot)
	int t1 = I(87872); // (read before written on a path: the VM's slot)
	int cu_w, t0;
	// cu_w = find(world, target, self.targetname);
	cu_w = QBUILTINI(qb::find, G->world, fld::target, self->targetname.bits ());
	// if (cu_w)
	if (cu_w)
	{
		// if (cu_w.cu_type == "ammo" || cu_w.cu_type == "armor" || ( cu_w.cu_type == "health" && !(cu_w.spawnflags & 2)) )
		t0 = QI(QCPP_SEQ(E(cu_w)->cu_type, QSTR(53584, "ammo")));
		if (!t0)
		{
			t1 = QI(QCPP_SEQ(E(cu_w)->cu_type, QSTR(75732, "armor")));
		}
		t0 = QI(QF(t0) || QF(t1));
		if (!t0)
		{
			t1 = QI(QCPP_SEQ(E(cu_w)->cu_type, QSTR(58767, "health")));
			if (t1)
			{
				t2 = !(float)((int)E(cu_w)->spawnflags & (int)2.0f);
			}
			t1 = QI(QF(t1) && t2);
		}
		if (QF(t0) || QF(t1))
		{
			// dprint("\bwarning:\b target_secret targeted by something the player might not be able to grab\n");
			QBUILTIN(qb::dprint, QSTR(75944, "........ target_secret targeted by something the player migh..."));
		}
		// }
	}
}

/*cu:QUAKED target_secret (.65 .0 .65) (-8 -8 -8) (8 8 8) ? SUPERSECRET
Secret counter trigger.  Player gets a secret credit when triggered.  Note when using a target_secret: if triggered by touching an item, and the item can't be picked up (because of health/armor/ammo limits already being met, etc), it won't fire its targets and thus the target_secret won't give credit. Use a trigger in that case.

Set "SUPERSECRET" to hide its existence in the total until it's found. Think very carefully if you actually want to use this.
Keys:
"message" message to display when triggered
"sounds"
    1 = secret
    2 = beep beep
	3 = large switch
	4 = it is a mysteryyy
	-1 = silent
"noise"	choose your own .wav
*/
// copper/cu_triggers.qc:675
void cu_target_secret ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_secret, 1);
	const Ent self = game::self ();
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// if (deathmatch) { remove(self); return; }
	if (G->deathmatch != 0.0f)
	{
		QBUILTIN(qb::remove, G->self);
		return;
	}
	// cu_trigger_secret_setup();
	qc::cu_trigger_secret_setup();
	// self.use = cu_secret_use;
	self.set (&qfields::use, G->cu_secret_use);
	// self.think = cu_target_secret_check;
	self.set (&qfields::think, G->cu_target_secret_check);
	// self.nextthink = time + 0.2;
	self.set (&qfields::nextthink, G->time + 0.200000003f);
	// }
}

/*cu:QUAKED trigger_secret (.5 .0 .5) ? NOTOUCH SUPERSECRET TRIGGER_FIRST
Secret counter trigger.  Player gets a secret credit when touched.  Set "SUPERSECRET" to hide its existence in the total until found.
Keys:
"message" message to display when triggered
"sounds"
    1 = secret
    2 = beep beep
	3 = large switch
	4 = it is a mysteryyy
	-1 = silent
"noise"	choose your own .wav

Flags:
"SUPERSECRET" hide its existence in the total until it's found
"trigger_first" won't be touchable until triggered once by something else
*/
// copper/cu_triggers.qc:710
void cu_trigger_secret ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_secret, 1);
	const Ent self = game::self ();
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// if (deathmatch) { remove(self); return; }
	if (G->deathmatch != 0.0f)
	{
		QBUILTIN(qb::remove, G->self);
		return;
	}
	// if (self.spawnflags & cu_SPAWNFLAG_NOTOUCH)
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// cu_target_secret();
		qc::cu_target_secret();
		// return;
		return;
	}
	// cu_init_trigger_multiple();
	qc::cu_init_trigger_multiple();
	// cu_InitTrigger();
	qc::cu_InitTrigger();
	// cu_trigger_secret_setup();
	qc::cu_trigger_secret_setup();
	// }
}

/*cu:QUAKED trigger_secret_box (.5 .0 .5) (-8 -8 -8) (8 8 8) ? SUPERSECRET TRIGGER_FIRST
Secret counter trigger.  Player gets a secret credit when touched.  Set "SUPERSECRET" to hide its existence in the total until found.

Quoth2-style edict-saving bounding box trigger: define size with 'size', and the trigger volume will be that size centered on the trigger's origin.

Keys:
"message" message to display when triggered
"sounds"
    1 = secret
    2 = beep beep
	3 = large switch
	4 = it is a mysteryyy
	-1 = silent
"noise"	choose your own .wav

Flags:
"SUPERSECRET" hide its existence in the total until it's found
"trigger_first" won't be touchable until triggered once by something else
*/
// copper/cu_triggers.qc:747
void cu_trigger_secret_box ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_secret_box, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// if (deathmatch) { remove(self); return; }
	if (G->deathmatch != 0.0f)
	{
		QBUILTIN(qb::remove, G->self);
		return;
	}
	// cu_init_trigger_multiple();
	qc::cu_init_trigger_multiple();
	// cu_InitTriggerBounds();
	qc::cu_InitTriggerBounds();
	// cu_trigger_secret_setup();
	qc::cu_trigger_secret_setup();
	// }
}

// copper/cu_triggers.qc:767
void cu_skill_set (int cu_sk)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_skill_set, 3);
	// cvar_set ("skill", cu_sk);
	QBUILTIN(qb::cvar_set, QSTR(51107, "skill"), cu_sk);
	// cu_skill_str = cu_sk;
	G->cu_skill_str = game::Str (cu_sk);
	// }
}

// copper/cu_triggers.qc:774
void cu_target_setskill_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_setskill_use, 2);
	const Ent self = game::self ();
	// cu_skill_set(self.message);
	F(OFS_PARM0) = self->message.bits ();
	QCPP_CALL(802827, 1, qct::cu_skill_set);
	// }
}

/*cu:QUAKED target_setskill (.65 .0 .65) (-8 -8 -8) (8 8 8)
Sets skill level to the value of "message". Only used on start map.

Keys:
"message"
    sets skill level
    0 = easy
    1 = normal
    2 = hard
    3 = nightmare
*/
// copper/cu_triggers.qc:804
void cu_target_setskill ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_setskill, 3);
	const Ent self = game::self ();
	// self.use = cu_target_setskill_use;
	self.set (&qfields::use, G->cu_target_setskill_use);
	// }
}

// copper/cu_triggers.qc:809
void cu_trigger_skill_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_skill_touch, 1);
	const Ent self = game::self ();
	float t0;
	// if (!cu_CheckValidTouch()) return;
	t0 = qc::cu_CheckValidTouch();
	if (!QI(t0))
	{
		return;
	}
	// if (self.cu_customflags & cu_CFL_LOCKED) return;
	if ((float)((int)self->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		return;
	}
	// cu_skill_set(self.message);
	qc::cu_skill_set(QI(self->message.bits ()));
	// }
}

/*cu:QUAKED trigger_setskill (.5 .0 .5) ? ? ? TRIGGER_FIRST
Sets skill level to the value of "message". Only used on start map.

Flags:
"trigger_first" won't be touchable until triggered once by something else

Keys:
"message"
    sets skill level
    0 = easy
    1 = normal
    2 = hard
    3 = nightmare
*/
// copper/cu_triggers.qc:834
void cu_trigger_setskill ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_setskill, 1);
	const Ent self = game::self ();
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// cu_InitTrigger ();
	qc::cu_InitTrigger();
	// self.touch = cu_trigger_skill_touch;
	self.set (&qfields::touch, G->cu_trigger_skill_touch);
	// }
}

// copper/cu_triggers.qc:844
void cu_trigger_onlyregistered_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_onlyregistered_touch, 1);
	const Ent self = game::self ();
	float t0;
	// if (!cu_CheckValidTouch()) return;
	t0 = qc::cu_CheckValidTouch();
	if (!QI(t0))
	{
		return;
	}
	// if (self.cu_attack_finished > time)
	if (self->cu_attack_finished > G->time)
	{
		// return;
		return;
	}
	// self.cu_attack_finished = time + 2;
	self.set (&qfields::cu_attack_finished, G->time + 2.0f);
	// if (cvar("registered"))
	t0 = QBUILTINF(qb::cvar, QSTR(51097, "registered")) != 0.0f;
	if (QI(t0))
	{
		// self.message = cu_string_null;
		self.set (&qfields::message, G->cu_string_null);
		// cu_activator = other;
		G->cu_activator = G->other;
		// cu_SUB_UseTargets ();
		qc::cu_SUB_UseTargets();
		// remove (self);
		QBUILTIN(qb::remove, G->self);
		// }
		return;
	}
	// if (self.message != cu_string_null)
	if (QI(QCPP_SNE(self->message, G->cu_string_null)))
	{
		// centerprint (other, self.message);
		qc::centerprint(G->other.ofs (), QI(self->message.bits ()));
		// sound (other, cu_CHAN_BODY, "misc/talk.wav", 1, cu_ATTN_NORM);
		qc::sound(G->other.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(54050, "misc/talk.wav"), 1.0f, G->TRUE_);
	}
	// }
}

/*cu:QUAKED trigger_onlyregistered (.5 .0 .5) ?
Only fires if playing the registered version, otherwise prints the message
*/
// copper/cu_triggers.qc:875
void cu_trigger_onlyregistered ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_onlyregistered, 2);
	const Ent self = game::self ();
	// cu_precache_sound_safe ("misc/talk.wav");
	qc::cu_precache_sound_safe(QSTR(54050, "misc/talk.wav"));
	// cu_InitTrigger ();
	qc::cu_InitTrigger();
	// self.touch = cu_trigger_onlyregistered_touch;
	self.set (&qfields::touch, G->cu_trigger_onlyregistered_touch);
	// }
}

// copper/cu_triggers.qc:887
void cu_hurt_on ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_hurt_on, 5);
	const Ent self = game::self ();
	// self.solid = cu_SOLID_TRIGGER;
	self.set (&qfields::solid, G->TRUE_);
	// self.nextthink = -1;
	self.set (&qfields::nextthink, -1.0f);
	// }
}

// copper/cu_triggers.qc:893
void cu_hurt_retouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_hurt_retouch, 2);
	// force_retouch = 2;
	G->force_retouch = 2.0f;
	// }
}

// copper/cu_triggers.qc:898
void cu_hurt_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_hurt_touch, 4);
	float t0, t1;
	// if (self.cu_customflags & cu_CFL_LOCKED)
	if ((float)((int)E(G->self)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// return;
		QCPP_DONE(); return;
	}
	// if (!other.takedamage)
	if (!QI(E(G->other)->takedamage))
	{
		// return;
		QCPP_DONE(); return;
	}
	// if (other.classname == "player")
	if (QCPP_SEQ(E(G->other)->classname, QSTR(53483, "player")))
	{
		// if (other.movetype == cu_MOVETYPE_NOCLIP)
		if (E(G->other)->movetype == G->FL_CLIENT_)
		{
			// return cu_FALSE;
			I(OFS_RETURN) = I(616); return;
		}
		// if (other.health <= 0)
	}
	if (E(G->other)->health <= 0.0f)
	{
		// return cu_FALSE;
		I(OFS_RETURN) = I(616); return;
	}
	// if ((self.spawnflags & 8) && (other.flags & cu_FL_MONSTER))
	t0 = (float)((int)E(G->self)->spawnflags & (int)8.0f);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = (float)((int)E(G->other)->flags & (int)G->FL_MONSTER_);
	}
	if (t0 && t1)
	{
		// return;
		QCPP_DONE(); return;
	}
	// if ((self.spawnflags & 2) && (other.cu_radsuit_finished > time))
	t0 = (float)((int)E(G->self)->spawnflags & (int)2.0f);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->other)->cu_radsuit_finished > G->time;
	}
	if (t0 && t1)
	{
		// return;
		QCPP_DONE(); return;
	}
	// if (time != self.cu_dmgtime)
	if (G->time != E(G->self)->cu_dmgtime)
	{
		// if (time < self.cu_attack_finished)
		if (G->time < E(G->self)->cu_attack_finished)
		{
			// return;
			QCPP_DONE(); return;
		}
		// if (self.spawnflags & 1)
	}
	if ((float)((int)E(G->self)->spawnflags & (int)1.0f) != 0.0f)
	{
		// cu_T_Damage (other, self, self, other.health + cu_min(other.armorvalue, other.health / other.armortype) + 5);
		t0 = E(G->other)->health;
		t0 = t0 + qc::cu_min(E(G->other)->armorvalue, E(G->other)->health / E(G->other)->armortype);
		qc::cu_T_Damage(G->other.ofs (), G->self.ofs (), G->self.ofs (), t0 + 5.0f, 0.0f);
		// else
		// cu_T_Damage (other, self, self, self.dmg);
	}
	else
	{
		qc::cu_T_Damage(G->other.ofs (), G->self.ofs (), G->self.ofs (), E(G->self)->dmg, 0.0f);
		// self.cu_dmgtime = time;
	}
	game::self ().set (&qfields::cu_dmgtime, G->time);
	// self.cu_attack_finished = time + self.delay;
	game::self ().set (&qfields::cu_attack_finished, G->time + E(G->self)->delay);
	// if (other.flags & cu_FL_MONSTER)
	if ((float)((int)E(G->other)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// self.think = cu_hurt_retouch;
		game::self ().set (&qfields::think, G->cu_hurt_retouch);
		// self.nextthink = time + self.delay;
		game::self ().set (&qfields::nextthink, G->time + E(G->self)->delay);
	}
	// }
	QCPP_DONE(); return;
}

/*cu:QUAKED trigger_hurt (.5 .0 .5) ? KILL BIOSUIT TRIGGER_FIRST NO_MONSTERS
any entity touching this will be hurt / to see if it still feels

Keys:
"dmg" sets damage, default is 5
"delay" frequency of damage in seconds, default 1

Flags:
"kill" always do enough damage to kill instantly
"biosuit" the biosuit protects against this trigger
"trigger_first" won't be touchable until triggered once by something else
"no_monsters" trigger will only hurt players
*/
// copper/cu_triggers.qc:976
void cu_trigger_hurt ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_hurt, 1);
	const Ent self = game::self ();
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// cu_InitTrigger ();
	qc::cu_InitTrigger();
	// self.touch = cu_hurt_touch;
	self.set (&qfields::touch, G->cu_hurt_touch);
	// self.dmg = cu_zeroconvertdefault(self.dmg,5);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(self->dmg, 5.0f);
	self.set (&qfields::dmg, F(OFS_RETURN));
	// if (!self.delay)
	if (!QI(self->delay))
	{
		// self.delay = 1;
		self.set (&qfields::delay, 1.0f);
	}
	// }
}

/*cu:QUAKED trigger_hurt_box (.5 .0 .5) (-8 -8 -8) (8 8 8) KILL BIOSUIT TRIGGER_FIRST NO_MONSTERS
Any creature touching this will be damaged.
Quoth2-style edict-saving bounding box trigger: define size with 'size', and the trigger volume will be that size centered on the trigger's origin.
Resist the urge to put a tiny one of these on every light_flame.

Keys:
"dmg" sets damage, default is 5
"delay" frequency of damage in seconds, default 1. use -1 for maximum host_framerate pain spam.

Flags:
"kill" always do enough damage to kill instantly
"biosuit" the biosuit protects against this trigger
"trigger_first" won't be touchable until triggered once by something else
"no_monsters" trigger will only hurt players
*/
// copper/cu_triggers.qc:1006
void cu_trigger_hurt_box ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_hurt_box, 1);
	const Ent self = game::self ();
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// cu_InitTriggerBounds ();
	qc::cu_InitTriggerBounds();
	// self.touch = cu_hurt_touch;
	self.set (&qfields::touch, G->cu_hurt_touch);
	// self.dmg = cu_zeroconvertdefault(self.dmg,5);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(self->dmg, 5.0f);
	self.set (&qfields::dmg, F(OFS_RETURN));
	// self.delay = cu_zeroconvertdefault(self.delay,1);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(self->delay, 1.0f);
	self.set (&qfields::delay, F(OFS_RETURN));
	// self.classname = "trigger_hurt";
	self.set (&qfields::classname, game::Str (QSTR(62268, "trigger_hurt")));
	// }
}

// copper/cu_triggers.qc:1024
void cu_trigger_push_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_push_touch, 3);
	const Ent self = game::self ();
	float cu_overspeed, t0;
	int t1 = I(87872); // (read before written on a path: the VM's slot)
	glm::vec3 cu_suck, v0;
	// if (other.movetype == cu_MOVETYPE_NOCLIP)
	if (E(G->other)->movetype == G->FL_CLIENT_)
	{
		// return;
		return;
	}
	// if (self.cu_customflags & cu_CFL_LOCKED)
	if ((float)((int)self->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// return;
		return;
	}
	// if (!(other.health > 0 || other.cu_type == "grenade" ||
	t0 = E(G->other)->health > 0.0f;
	if (!QI(t0))
	{
		t1 = QI(QCPP_SEQ(E(G->other)->cu_type, QSTR(53559, "grenade")));
	}
	t0 = t0 || QF(t1);
	if (!QI(t0))
	{
		// other.cu_type == "gib" || other.cu_type == "head")) // suck up gibs too, why not
		t1 = QI(QCPP_SEQ(E(G->other)->cu_type, QSTR(54301, "gib")));
	}
	t0 = t0 || QF(t1);
	if (!QI(t0))
	{
		t1 = QI(QCPP_SEQ(E(G->other)->cu_type, QSTR(57789, "head")));
	}
	if (!(t0 || QF(t1)))
	{
		// return;
		return;
	}
	// if (self.spawnflags & cu_PUSH_ADD_VEL)
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (time != self.cu_dmgtime)
		if (G->time != self->cu_dmgtime)
		{
			// if (time < self.cu_attack_finished)
			if (G->time < self->cu_attack_finished)
			{
				// return;
				return;
			}
			// if (self.speed2 > 0)
		}
		if (self->speed2 > 0.0f)
		{
			// cu_overspeed = (other.velocity * self.movedir) - self.speed2;
			cu_overspeed = qdot(E(G->other)->velocity, self->movedir) - self->speed2;
			// if (cu_overspeed < 0)
			if (cu_overspeed < 0.0f)
			{
				// other.velocity += cu_min(cu_overspeed * -1, self.speed) * self.movedir;
				F(OFS_RETURN) = qc::cu_min(cu_overspeed * -1.0f, self->speed);
				Ent (G->other).set (&qfields::velocity, E(G->other)->velocity + (F(OFS_RETURN) * self->movedir));
			}
			// else
			// other.velocity += self.speed * self.movedir;
		}
		else
		{
			v0 = E(G->other)->velocity + (self->speed * self->movedir);
			Ent (G->other).set (&qfields::velocity, v0);
			// self.cu_dmgtime = time;
		}
		self.set (&qfields::cu_dmgtime, G->time);
		// self.cu_attack_finished = time + 0.05;
		self.set (&qfields::cu_attack_finished, G->time + 0.0500000007f);
		// else
		// other.velocity = self.speed * self.movedir * 10;
	}
	else
	{
		v0 = (self->speed * self->movedir) * 10.0f;
		Ent (G->other).set (&qfields::velocity, v0);
		// if (other.classname == "player")
	}
	if (QCPP_SEQ(E(G->other)->classname, QSTR(53483, "player")))
	{
		// if (other.cu_nextmovesound < time)
		if (E(G->other)->cu_nextmovesound < G->time)
		{
			// other.cu_nextmovesound = time + 1.5;
			Ent (G->other).set (&qfields::cu_nextmovesound, G->time + 1.5f);
			// sound (other, cu_CHAN_AUTO, self.noise, 1, cu_ATTN_NORM);
			qc::sound(G->other.ofs (), G->cVR_OffHand, QI(self->noise.bits ()), 1.0f, G->TRUE_);
		}
		// if (self.spawnflags & cu_PUSH_TUNNEL)
		if ((float)((int)self->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// cu_suck = cu_BoundsCenter(self) - other.origin;
			QSETV(OFS_RETURN, qc::cu_BoundsCenter(G->self.ofs ()));
			cu_suck = QV(OFS_RETURN) - E(G->other)->origin;
			// cu_suck -= self.movedir * (cu_suck * self.movedir);
			cu_suck = cu_suck - (self->movedir * qdot(cu_suck, self->movedir));
			// other.velocity += cu_suck * self.speed * 0.1;
			v0 = E(G->other)->velocity + ((cu_suck * self->speed) * 0.100000001f);
			Ent (G->other).set (&qfields::velocity, v0);
		}
		// if (self.spawnflags & cu_PUSH_ONCE)
	}
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// cu_SUB_Remove();
		qc::cu_SUB_Remove();
	}
	// }
}

// copper/cu_triggers.qc:1082
void cu_trigger_push_find ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_push_find, 4);
	const Ent self = game::self ();
	int cu_n;
	glm::vec3 v0;
	// cu_n = find(world, targetname, self.target);
	cu_n = QBUILTINI(qb::find, G->world, fld::targetname, self->target.bits ());
	// if (!cu_n) return;
	if (!cu_n)
	{
		return;
	}
	// self.movedir = normalize(cu_n.origin - cu_BoundsCenter(self));
	v0 = E(cu_n)->origin;
	QSETV(OFS_RETURN, qbi::normalize(v0 - qc::cu_BoundsCenter(G->self.ofs ())));
	self.set (&qfields::movedir, QV(OFS_RETURN));
	// }
}

/*cu:QUAKED trigger_push (.5 .0 .5) ? PUSH_ONCE ADD_VEL TRIGGER_FIRST TUNNEL
Pushes the player, grenades, and gibs.

Flags:
"push_once" removes itself after firing
"trigger_first" won't be touchable until triggered once by something else
"add_vel" add to the player's velocity rather than overriding it (player can still move around and push against the current)
"tunnel" suck players towards the center of the brush in the direction of travel to avoid getting hung up on corners

Keys:
"angle" direction of push (-2 is down, -1 up)
"angles" specify a more exact direction (pitch yaw roll, positive pitch is down)
"speed" speed of push (default: 1000)
"speed2" in ADD_VEL
"noise" replace default wind blow sound
*/
// copper/cu_triggers.qc:1126
void cu_trigger_push ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_push, 1);
	const Ent self = game::self ();
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// if (self.angles == '0 0 0')
	if (qveq(self->angles, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// self.angles = '0 360 0';
		self.set (&qfields::angles, glm::vec3(0.0f, 360.0f, 0.0f));
	}
	// cu_InitTrigger();
	qc::cu_InitTrigger();
	// if (self.noise == cu_string_null)
	if (QCPP_SEQ(self->noise, G->cu_string_null))
	{
		// self.noise = "ambience/windfly.wav";
		self.set (&qfields::noise, game::Str (QSTR(56865, "ambience/windfly.wav")));
	}
	// cu_precache_sound_safe (self.noise);
	qc::cu_precache_sound_safe(QI(self->noise.bits ()));
	// self.touch = cu_trigger_push_touch;
	self.set (&qfields::touch, G->cu_trigger_push_touch);
	// if (!self.speed)
	if (!QI(self->speed))
	{
		// self.speed = 1000;
		self.set (&qfields::speed, 1000.0f);
	}
	// if (self.target != cu_string_null)
	if (QI(QCPP_SNE(self->target, G->cu_string_null)))
	{
		// self.think = cu_trigger_push_find;
		self.set (&qfields::think, G->cu_trigger_push_find);
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// }
}

// copper/cu_triggers.qc:1156
void cu_trigger_monsterjump_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_monsterjump_touch, 4);
	const Ent self = game::self ();
	float t1;
	int t2 = I(87872); // (read before written on a path: the VM's slot)
	int t3;
	glm::vec3 cu_dir;
	// if (self.cu_customflags & cu_CFL_LOCKED) return;
	if ((float)((int)self->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		return;
	}
	// if (other.health <= 0) return;
	if (E(G->other)->health <= 0.0f)
	{
		return;
	}
	// if ( (other.flags & (cu_FL_MONSTER | cu_FL_FLY | cu_FL_SWIM)) != cu_FL_MONSTER )
	if ((float)((int)E(G->other)->flags & (int)35.0f) != G->FL_MONSTER_)
	{
		// return;
		return;
	}
	// if (time != self.cu_dmgtime)
	if (G->time != self->cu_dmgtime)
	{
		// if (time < self.cu_attack_finished)
		if (G->time < self->cu_attack_finished)
		{
			// return;
			return;
		}
		// if (self.cu_include == cu_string_null ||
	}
	t1 = QCPP_SEQ(self->wad, G->cu_string_null);
	if (!QI(t1))
	{
		// (other.classname != self.cu_include && other.targetname != self.cu_include)) // always allow this class/tname
		t3 = self->wad.id ();
		t2 = QI(QCPP_SNE(E(G->other)->classname, t3));
		if (t2)
		{
			t3 = QI(QCPP_SNE(E(G->other)->targetname, self->wad));
		}
		t2 = QI(QF(t2) && QF(t3));
	}
	if (t1 || QF(t2))
	{
		// if (self.spawnflags & cu_SPAWN_MJUMP_NOLARGE && other.maxs_x >= 24) return;
		t1 = (float)((int)self->spawnflags & (int)G->TRUE_);
		t2 = QI(t1 != 0.0f);
		if (t2)
		{
			t2 = QI(E(G->other)->maxs.x >= 24.0f);
		}
		if (t1 && QF(t2))
		{
			return;
		}
		// if (self.spawnflags & cu_SPAWN_MJUMP_NOSMALL && other.maxs_x < 24) return;
		t1 = (float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_);
		t2 = QI(t1 != 0.0f);
		if (t2)
		{
			t2 = QI(E(G->other)->maxs.x < 24.0f);
		}
		if (t1 && QF(t2))
		{
			return;
		}
		// if (self.spawnflags & cu_SPAWN_MJUMP_MELEES && !(other.cu_customflags & cu_CFL_MELEEONLY)) return;
		t1 = (float)((int)self->spawnflags & (int)G->FL_CLIENT_);
		t2 = QI(t1 != 0.0f);
		if (t2)
		{
			t2 = QI(!(float)((int)E(G->other)->cu_customflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_));
		}
		if (t1 && QF(t2))
		{
			return;
		}
		// if (self.cu_exclude != cu_string_null)
		if (QI(QCPP_SNE(self->map, G->cu_string_null)))
		{
			// if (self.cu_exclude == other.classname || self.cu_exclude == other.targetname) return; // always exclude this class/tname
			t2 = E(G->other)->classname.id ();
			t1 = QCPP_SEQ(self->map, t2);
			if (!QI(t1))
			{
				t2 = QI(QCPP_SEQ(self->map, E(G->other)->targetname));
			}
			if (t1 || QF(t2))
			{
				return;
			}
			// if (self.spawnflags & cu_SPAWN_MJUMP_ONLYBELOW)
		}
	}
	if ((float)((int)self->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// if (!other.enemy) return;
		if (!E(G->other)->enemy)
		{
			return;
		}
		// if (other.enemy.absmin_z > (other.absmin_z - 16)) return;
		if (E(E(G->other)->enemy)->absmin.z > (E(G->other)->absmin.z - 16.0f))
		{
			return;
		}
		// if (self.spawnflags & cu_SPAWN_MJUMP_ONLYFRONT)
	}
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// if (!other.enemy) return;
		if (!E(G->other)->enemy)
		{
			return;
		}
		// cu_dir = other.enemy.origin - other.origin;
		cu_dir = E(E(G->other)->enemy)->origin - E(G->other)->origin;
		// cu_dir_z = 0;
		cu_dir.z = 0.0f;
		// cu_dir = normalize(cu_dir);
		cu_dir = qbi::normalize(cu_dir);
		// if (cu_dir * self.movedir < self.distance)
		if (qdot(cu_dir, self->movedir) < self->distance)
		{
			// return;
			return;
		}
		// if (self.wait == -1)
	}
	if (self->wait == -1.0f)
	{
		// cu_SUB_RemoveSoon();
		qc::cu_SUB_RemoveSoon();
		// else
		// self.cu_dmgtime = time;
	}
	else
	{
		self.set (&qfields::cu_dmgtime, G->time);
		// self.cu_attack_finished = time + self.wait;
		self.set (&qfields::cu_attack_finished, G->time + self->wait);
		// if (self.spawnflags & cu_SPAWN_MJUMP_ADDVEL)
	}
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// other.velocity_x += self.movedir_x * self.speed;
		t1 = self->movedir.x * self->speed;
		t1 = E(G->other)->velocity.x + t1;
		QSETF(G->other, fld::velocity, 803318, t1);
		// other.velocity_y += self.movedir_y * self.speed;
		t1 = self->movedir.y * self->speed;
		t1 = E(G->other)->velocity.y + t1;
		QSETF(G->other, fld::velocity_y, 803325, t1);
		// else
		// other.velocity_x = self.movedir_x * self.speed;
	}
	else
	{
		t1 = self->movedir.x * self->speed;
		QSETF(G->other, fld::velocity, 803331, t1);
		// other.velocity_y = self.movedir_y * self.speed;
		t1 = self->movedir.y * self->speed;
		QSETF(G->other, fld::velocity_y, 803336, t1);
		// if ( !(other.flags & cu_FL_ONGROUND) )
	}
	if (!QI((float)((int)E(G->other)->flags & (int)G->FL_ONGROUND_)))
	{
		// if (self.spawnflags & cu_SPAWN_MJUMP_ADDVEL)
		if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
		{
			// other.velocity_z += self.height;
			t1 = E(G->other)->velocity.z + self->height;
			QSETF(G->other, fld::velocity_z, 803348, t1);
			// else
			// return;
		}
		else
		{
			return;
			// other.flags = cu_not(other.flags, cu_FL_ONGROUND);
		}
	}
	F(OFS_RETURN) = qc::cu_not(E(G->other)->flags, G->FL_ONGROUND_);
	Ent (G->other).set (&qfields::flags, F(OFS_RETURN));
	// other.velocity_z = self.height;
	QSETF(G->other, fld::velocity_z, 803358, self->height);
	// }
}

// copper/cu_triggers.qc:1232
void cu_trigger_monsterjump_init ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_monsterjump_init, 3);
	const Ent self = game::self ();
	// self.speed = cu_zeroconvertdefault(self.speed, 200);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(self->speed, 200.0f);
	self.set (&qfields::speed, F(OFS_RETURN));
	// self.height = cu_zeroconvertdefault(self.height, 200);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(self->height, 200.0f);
	self.set (&qfields::height, F(OFS_RETURN));
	// if (!self.distance)
	if (!QI(self->distance))
	{
		// self.distance = 0.5;
		self.set (&qfields::distance, 0.5f);
	}
	// if (self.angles == '0 0 0')
	if (qveq(self->angles, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// self.angles = '0 360 0';
		self.set (&qfields::angles, glm::vec3(0.0f, 360.0f, 0.0f));
	}
	// self.touch = cu_trigger_monsterjump_touch;
	self.set (&qfields::touch, G->cu_trigger_monsterjump_touch);
	// }
}

/*cu:QUAKED trigger_monsterjump (.5 .0 .5) ? NO_LARGE NO_SMALL TRIGGER_FIRST ONLY_MELEES ONLY_FRONT ONLY_BELOW ADD_VEL
Monsters that touch this will 'jump' in the direction of the trigger's angle, if they meet its conditions.

Flags:
NO_LARGE only monsters with 32x32 bounds
NO_SMALL only monsters with 64x64 bounds
TRIGGER_FIRST won't be touchable until triggered once by something else
ONLY_MELEES only monsters with no ranged attack (dogs/fiends/spawns)
ONLY_FRONT will only trigger if monster's enemy is in front of the monster relative to jump angle
ONLY_BELOW will only trigger if monster's enemy is below the monster
ADD_VEL add velocity to monster rather than setting it

Keys:
"angle" angle towards the monster jumps
"height" the speed thrown upwards (default: 200)
"speed" the speed thrown forward (default: 200)
"target"  entity to trigger
"targetname"  entity name
"include" allow this classname of monster, or monsters with this targetname, no matter what
"exclude" exclude this classname of monster, or monsters with this targetname, no matter what
"wait" don't allow a jump touch more often than this many seconds (-1 for once only)
"distance" width of cone (in degrees) that counts as 'in front' if ONLY_FRONT checked
*/
// copper/cu_triggers.qc:1289
void cu_trigger_monsterjump ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_monsterjump, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// cu_trigger_monsterjump_init();
	qc::cu_trigger_monsterjump_init();
	// cu_InitTrigger();
	qc::cu_InitTrigger();
	// }
}

/*cu:QUAKED trigger_monsterjump_box (.5 .0 .5) (-8 -8 -8) (8 8 8) NO_LARGE NO_SMALL TRIGGER_FIRST ONLY_MELEES ONLY_FRONT ONLY_BELOW ADD_VEL
Monsters that touch this will 'jump' in the direction of the trigger's angle, if they meet its conditions.

Quoth2-style edict-saving bounding box trigger: define bounds size with 'size' - trigger volume will be centered on the trigger's origin.

Flags:
NO_LARGE only monsters with 32x32 bounds
NO_SMALL only monsters with 64x64 bounds
TRIGGER_FIRST won't be touchable until triggered once by something else
ONLY_MELEES only monsters with no ranged attack (dogs/fiends/spawns)
ONLY_FRONT will only trigger if monster's enemy is in front of the monster relative to jump angle
ONLY_BELOW will only trigger if monster's enemy is below the monster
ADD_VEL add velocity to monster rather than setting it

Keys:
"angle" angle towards the monster jumps
"height" the speed thrown upwards (default: 200)
"speed" the speed thrown forward (default: 200)
"target"  entity to trigger
"targetname"  entity name
"include" allow this classname of monster, or monsters with this targetname, no matter what
"exclude" exclude this classname of monster, or monsters with this targetname, no matter what
*/
// copper/cu_triggers.qc:1329
void cu_trigger_monsterjump_box ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_monsterjump_box, 1);
	const Ent self = game::self ();
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// cu_trigger_monsterjump_init();
	qc::cu_trigger_monsterjump_init();
	// cu_InitTriggerBounds();
	qc::cu_InitTriggerBounds();
	// self.classname = "trigger_monsterjump";
	self.set (&qfields::classname, game::Str (QSTR(75945, "trigger_monsterjump")));
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_trigger_reactivate ()
{
	float *const qg = qcvm->globals;
	qc::cu_trigger_reactivate ();
	QCPP_DONEG();
}
void cu_CheckValidTouch ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_CheckValidTouch ();
}
void cu_InitTrigger ()
{
	float *const qg = qcvm->globals;
	qc::cu_InitTrigger ();
	QCPP_DONEG();
}
void cu_InitTriggerBounds ()
{
	float *const qg = qcvm->globals;
	qc::cu_InitTriggerBounds ();
	QCPP_DONEG();
}
void cu_InitTriggerSounds ()
{
	float *const qg = qcvm->globals;
	qc::cu_InitTriggerSounds ();
	QCPP_DONEG();
}
void cu_multi_wait ()
{
	float *const qg = qcvm->globals;
	qc::cu_multi_wait ();
	QCPP_DONEG();
}
void cu_multi_trigger ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_multi_trigger ();
}
void cu_multi_trigger_coop ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_multi_trigger_coop ();
}
void cu_multi_killed ()
{
	float *const qg = qcvm->globals;
	qc::cu_multi_killed ();
	QCPP_DONEG();
}
void cu_multi_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_multi_use ();
	QCPP_DONEG();
}
void cu_multi_touch ()
{
	float *const qg = qcvm->globals;
	qc::cu_multi_touch ();
	QCPP_DONEG();
}
void cu_init_trigger_multiple ()
{
	float *const qg = qcvm->globals;
	qc::cu_init_trigger_multiple ();
	QCPP_DONEG();
}
void cu_trigger_multiple ()
{
	float *const qg = qcvm->globals;
	qc::cu_trigger_multiple ();
	QCPP_DONEG();
}
void cu_trigger_multiple_box ()
{
	float *const qg = qcvm->globals;
	qc::cu_trigger_multiple_box ();
	QCPP_DONEG();
}
void cu_trigger_once ()
{
	float *const qg = qcvm->globals;
	qc::cu_trigger_once ();
	QCPP_DONEG();
}
void cu_trigger_once_box ()
{
	float *const qg = qcvm->globals;
	qc::cu_trigger_once_box ();
	QCPP_DONEG();
}
void cu_secret_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_secret_use ();
	QCPP_DONEG();
}
void cu_trigger_secret_setup ()
{
	float *const qg = qcvm->globals;
	qc::cu_trigger_secret_setup ();
	QCPP_DONEG();
}
void cu_target_secret_check ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_secret_check ();
	QCPP_DONEG();
}
void cu_target_secret ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_secret ();
	QCPP_DONEG();
}
void cu_trigger_secret ()
{
	float *const qg = qcvm->globals;
	qc::cu_trigger_secret ();
	QCPP_DONEG();
}
void cu_trigger_secret_box ()
{
	float *const qg = qcvm->globals;
	qc::cu_trigger_secret_box ();
	QCPP_DONEG();
}
void cu_skill_set ()
{
	float *const qg = qcvm->globals;
	qc::cu_skill_set (I(OFS_PARM0));
	QCPP_DONEG();
}
void cu_target_setskill_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_setskill_use ();
	QCPP_DONEG();
}
void cu_target_setskill ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_setskill ();
	QCPP_DONEG();
}
void cu_trigger_skill_touch ()
{
	float *const qg = qcvm->globals;
	qc::cu_trigger_skill_touch ();
	QCPP_DONEG();
}
void cu_trigger_setskill ()
{
	float *const qg = qcvm->globals;
	qc::cu_trigger_setskill ();
	QCPP_DONEG();
}
void cu_trigger_onlyregistered_touch ()
{
	float *const qg = qcvm->globals;
	qc::cu_trigger_onlyregistered_touch ();
	QCPP_DONEG();
}
void cu_trigger_onlyregistered ()
{
	float *const qg = qcvm->globals;
	qc::cu_trigger_onlyregistered ();
	QCPP_DONEG();
}
void cu_hurt_on ()
{
	float *const qg = qcvm->globals;
	qc::cu_hurt_on ();
	QCPP_DONEG();
}
void cu_hurt_retouch ()
{
	float *const qg = qcvm->globals;
	qc::cu_hurt_retouch ();
	QCPP_DONEG();
}
void cu_hurt_touch ()
{
	qc::cu_hurt_touch ();
}
void cu_trigger_hurt ()
{
	float *const qg = qcvm->globals;
	qc::cu_trigger_hurt ();
	QCPP_DONEG();
}
void cu_trigger_hurt_box ()
{
	float *const qg = qcvm->globals;
	qc::cu_trigger_hurt_box ();
	QCPP_DONEG();
}
void cu_trigger_push_touch ()
{
	float *const qg = qcvm->globals;
	qc::cu_trigger_push_touch ();
	QCPP_DONEG();
}
void cu_trigger_push_find ()
{
	float *const qg = qcvm->globals;
	qc::cu_trigger_push_find ();
	QCPP_DONEG();
}
void cu_trigger_push ()
{
	float *const qg = qcvm->globals;
	qc::cu_trigger_push ();
	QCPP_DONEG();
}
void cu_trigger_monsterjump_touch ()
{
	float *const qg = qcvm->globals;
	qc::cu_trigger_monsterjump_touch ();
	QCPP_DONEG();
}
void cu_trigger_monsterjump_init ()
{
	float *const qg = qcvm->globals;
	qc::cu_trigger_monsterjump_init ();
	QCPP_DONEG();
}
void cu_trigger_monsterjump ()
{
	float *const qg = qcvm->globals;
	qc::cu_trigger_monsterjump ();
	QCPP_DONEG();
}
void cu_trigger_monsterjump_box ()
{
	float *const qg = qcvm->globals;
	qc::cu_trigger_monsterjump_box ();
	QCPP_DONEG();
}
} // namespace qct
