// cu_triggers.cpp -- the game code of QuakeC's copper/cu_triggers.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_triggers.h"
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
constexpr int count = 527;
constexpr int target = 90;
constexpr int velocity = 16;
constexpr int targetname = 91;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
} // namespace fld
namespace qb
{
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
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm ambience_windfly_wav {56865}; // "ambience/windfly.wav"
constexpr game::StrImm ammo {53584}; // "ammo"
constexpr game::StrImm armor {75732}; // "armor"
constexpr game::StrImm found_a_secret_area_nl {75942}; // " found a secret area\n"
constexpr game::StrImm gib {54301}; // "gib"
constexpr game::StrImm grenade {53559}; // "grenade"
constexpr game::StrImm head {57789}; // "head"
constexpr game::StrImm health {58767}; // "health"
constexpr game::StrImm init_trigger_allclients_and_health_don {
    75940}; // "init_trigger: allclients and health don't make sense toge..."
constexpr game::StrImm init_trigger_allclients_and_notouch_don {
    75941}; // "init_trigger: allclients and notouch don't make sense tog..."
constexpr game::StrImm init_trigger_health_and_notouch_don {75939}; // "init_trigger: health and notouch don't make sense together\n"
constexpr game::StrImm misc_secret_wav {56845}; // "misc/secret.wav"
constexpr game::StrImm misc_talk_wav {54050}; // "misc/talk.wav"
constexpr game::StrImm misc_trigger1_wav {56846}; // "misc/trigger1.wav"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm registered {51097}; // "registered"
constexpr game::StrImm skill {51107}; // "skill"
constexpr game::StrImm target_secret_targeted_by_something_the {
    75944}; // "........ target_secret targeted by something the player m..."
constexpr game::StrImm trigger_hurt {62268}; // "trigger_hurt"
constexpr game::StrImm trigger_is_locked_not_firing_nl {75938}; // "  trigger is locked: not firing\n"
constexpr game::StrImm trigger_monsterjump {75945}; // "trigger_monsterjump"
constexpr game::StrImm trigger_secret {55125}; // "trigger_secret"
constexpr game::StrImm you_found_a_secret_area {75943}; // "You found a .... secret area!"
constexpr game::StrImm you_found_a_secret_area_2 {56848}; // "You found a secret area!"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// copper/cu_triggers.qc:60
void cu_trigger_reactivate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_reactivate);
	// if (self.max_health)
	if (self->max_health != 0.0f)
	{
		// self.solid = cu_SOLID_BBOX;
		self.set (&qfields::solid, qk::SOLID_BBOX);
		// else
		// self.solid = cu_SOLID_TRIGGER;
	}
	else
	{
		self.set (&qfields::solid, qk::SOLID_TRIGGER);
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
	const FnFrame frame (fnum::cu_CheckValidTouch);
	// if (other.classname != "player")
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (other.health <= 0)
	if (E (G->other)->health <= 0.0f)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (other.movetype == cu_MOVETYPE_NOCLIP)
	if (E (G->other)->movetype == qk::MOVETYPE_NOCLIP)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (other.flags & cu_CFL_LIMBO)
	if ((float)((int)E (G->other)->flags & (int)qk::cu_CFL_LIMBO) != 0.0f)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// return cu_TRUE;
	return 1.0f;
}

// copper/cu_triggers.qc:98
void cu_InitTrigger (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_InitTrigger);
	// if (self.angles != '0 0 0')
	if (qvne (self->angles, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// cu_SetMovedir ();
		qc::cu_SetMovedir (self);
	}
	// if (!self.health)
	if (!QI (self->health))
	{
		// self.solid = cu_SOLID_TRIGGER;
		self.set (&qfields::solid, qk::SOLID_TRIGGER);
	}
	// setmodel (self, self.model); // set size and link into world
	bi::setmodel (self, self->model);
	// self.movetype = cu_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// if (self.spawnflags & cu_SPAWNFLAG_TRIGGER_FIRST)
	if ((float)((int)self->spawnflags & (int)qk::cu_SPAWNFLAG_TRIGGER_FIRST) != 0.0f)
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
		self.set (&qfields::distance, qc::cu_cos (self->distance / 2.0f));
	}
	// self.modelindex = 0;
	self.set (&qfields::modelindex, 0.0f);
	// self.model = cu_string_null;
	self.set (&qfields::model, G->cu_string_null);
	// }
}

// copper/cu_triggers.qc:132
void cu_InitTriggerBounds (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_InitTriggerBounds);
	// if (!self.health)
	if (!QI (self->health))
	{
		// self.solid = cu_SOLID_TRIGGER;
		self.set (&qfields::solid, qk::SOLID_TRIGGER);
	}
	// setorigin (self, self.origin);
	bi::setorigin (self, self->origin);
	// if (self.size != '0 0 0')
	if (qvne (self->size, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// setsize (self, self.size * -0.5, self.size * 0.5);
		bi::setsize (self, self->size * -0.5f, self->size * 0.5f);
		// else if (self.mangle != '0 0 0')
	}
	else if (qvne (self->mangle, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// setsize (self, self.mangle * -0.5, self.mangle * 0.5);
		bi::setsize (self, self->mangle * -0.5f, self->mangle * 0.5f);
		// self.mangle = '0 0 0'; // so setMoveDir doesn't think our mangle is our angle
		self.set (&qfields::mangle, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// if (self.angles != '0 0 0')
	if (qvne (self->angles, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// cu_SetMovedir ();
		qc::cu_SetMovedir (self);
	}
	// if (self.distance > 1)
	if (self->distance > 1.0f)
	{
		// self.distance = cu_cos(self.distance / 2);
		self.set (&qfields::distance, qc::cu_cos (self->distance / 2.0f));
	}
	// if (self.spawnflags & cu_SPAWNFLAG_TRIGGER_FIRST)
	if ((float)((int)self->spawnflags & (int)qk::cu_SPAWNFLAG_TRIGGER_FIRST) != 0.0f)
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
void cu_InitTriggerSounds (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_InitTriggerSounds);
	// if (!self.noise)
	if (QCPP_SNOT (self->noise))
	{
		// if (self.sounds == 1)
		switch (qcpp_case (self->sounds))
		{
			case 1:
				// self.noise = "misc/secret.wav";
				self.set (&qfields::noise, qstr::misc_secret_wav);
				// else if (self.sounds == 2)
				break;
			case 2:
				// self.noise = "misc/talk.wav";
				self.set (&qfields::noise, qstr::misc_talk_wav);
				// else if (self.sounds == 3)
				break;
			case 3:
				// self.noise = "misc/trigger1.wav";
				self.set (&qfields::noise, qstr::misc_trigger1_wav);
				break;
		}
		// if (self.noise)
	}
	if (self->noise.id ())
	{
		// cu_precache_sound_safe (self.noise);
		qc::cu_precache_sound_safe (self->noise);
	}
	// if (self.noise2)
	if (self->noise2.id ())
	{
		// cu_precache_sound_safe (self.noise2);
		qc::cu_precache_sound_safe (self->noise2);
	}
	// }
}

// copper/cu_triggers.qc:196
void cu_multi_wait (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_multi_wait);
	// if (self.max_health)
	if (self->max_health != 0.0f)
	{
		// self.health = self.max_health;
		self.set (&qfields::health, self->max_health);
		// self.takedamage = cu_DAMAGE_YES;
		self.set (&qfields::takedamage, qk::DAMAGE_YES);
		// self.solid = cu_SOLID_BBOX;
		self.set (&qfields::solid, qk::SOLID_BBOX);
	}
	// }
}

// copper/cu_triggers.qc:209
float cu_multi_trigger ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_multi_trigger);
	const Ent self = game::self ();
	// if (self.nextthink > time)
	if (self->nextthink > G->time)
	{
		// return cu_FALSE;  // already been triggered
		return 0.0f;
	}
	// if (self.cu_customflags & cu_CFL_LOCKED)
	if ((float)((int)self->cu_customflags & (int)qk::cu_CFL_LOCKED) != 0.0f)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// cu_activator = self.enemy;
	G->cu_activator = self->enemy;
	// if (self.classname == "trigger_secret")
	if (QCPP_SEQ (self->classname, qstr::trigger_secret))
	{
		// cu_SUB_UseTargetsSilent();
		qc::cu_SUB_UseTargetsSilent ();
		// cu_secret_use();
		qc::cu_secret_use (self);
		// return cu_FALSE;
		return 0.0f;
	}
	// cu_playercount_convert(count);
	qc::cu_playercount_convert (self, fld::count);
	// if (self.count > 0)
	if (self->count > 0.0f)
	{
		// self.count -= 1;
		self.set (&qfields::count, self->count - 1.0f);
		// if (self.count == 0)
		if (self->count == 0.0f)
		{
			// remove(self);
			bi::remove (G->self);
		}
		// cu_SUB_UseTargets();
	}
	qc::cu_SUB_UseTargets ();
	// if (self.noise != cu_string_null)
	if (QI (QCPP_SNE (self->noise, G->cu_string_null)))
	{
		// cu_sound_delayed (self, cu_CHAN_VOICE, self.noise, 1, cu_ATTN_NORM, self.delay);
		qc::cu_sound_delayed (G->self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM, self->delay);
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
		return 1.0f;
	}
	// self.touch = cu_SUB_Null;
	self.set (&qfields::touch, G->cu_SUB_Null);
	// cu_SUB_RemoveSoon();
	qc::cu_SUB_RemoveSoon (self);
	// return cu_TRUE;
	return 1.0f;
}

// copper/cu_triggers.qc:262
float cu_multi_trigger_coop ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_multi_trigger_coop);
	const Ent self = game::self ();
	// if (self.cu_customflags & cu_CFL_LOCKED)
	if ((float)((int)self->cu_customflags & (int)qk::cu_CFL_LOCKED) != 0.0f)
	{
		// dprint("  trigger is locked: not firing\n");
		bi::dprint (qstr::trigger_is_locked_not_firing_nl);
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
	qc::cu_playercount_convert (self, fld::count);
	// if (self.count > 0)
	if (self->count > 0.0f)
	{
		// self.count -= 1;
		self.set (&qfields::count, self->count - 1.0f);
		// if (self.count == 0)
		if (self->count == 0.0f)
		{
			// remove(self);
			bi::remove (G->self);
		}
		// cu_activator = self.enemy;
	}
	G->cu_activator = self->enemy;
	// cu_SUB_UseTargets();
	qc::cu_SUB_UseTargets ();
	// if (self.noise)
	if (self->noise.id ())
	{
		// sound (self, cu_CHAN_VOICE, self.noise, 1, cu_ATTN_NORM);
		qc::sound (G->self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	}
	// if (self.spawnflags & cu_SPAWNFLAG_ALL_CLIENTS)
	if ((float)((int)self->spawnflags & (int)qk::cu_SPAWNFLAG_ALL_CLIENTS) != 0.0f)
	{
		// self.cu_dmgtime = time;
		self.set (&qfields::cu_dmgtime, G->time);
	}
	// self.cu_attack_finished = time + self.wait;
	self.set (&qfields::cu_attack_finished, G->time + self->wait);
	// return cu_TRUE;
	return 1.0f;
}

// copper/cu_triggers.qc:298
void cu_multi_killed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_multi_killed);
	const Ent self = game::self ();
	// self.enemy = cu_damage_attacker;
	self.set (&qfields::enemy, G->cu_damage_attacker);
	// cu_multi_trigger();
	qc::cu_multi_trigger ();
	// }
}

// copper/cu_triggers.qc:304
void cu_multi_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_multi_use);
	const Ent self = game::self ();
	// self.enemy = cu_activator;
	self.set (&qfields::enemy, G->cu_activator);
	// cu_multi_trigger();
	qc::cu_multi_trigger ();
	// }
}

// copper/cu_triggers.qc:310
void cu_multi_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_multi_touch);
	float t0;
	int t1 = I (87872); // (read before written on a path: the VM's slot)
	// if (self.spawnflags & cu_SPAWNFLAG_TRIGGER_MONSTERS)
	if ((float)((int)E (G->self)->spawnflags & (int)qk::cu_SPAWNFLAG_TRIGGER_MONSTERS) != 0.0f)
	{
		// if (!(other.flags & cu_FL_MONSTER))
		if (!QI ((float)((int)E (G->other)->flags & (int)qk::FL_MONSTER)))
		{
			// return;
			return;
		}
		// if (!(other.enemy != world || other.goalentity != world))
		t0 = E (G->other)->enemy != G->world;
		if (!QI (t0))
		{
			t1 = QI (E (G->other)->goalentity != G->world);
		}
		if (t0 || QF (t1))
			goto s802575;
		// return;
		return;
	}
	// else if (!cu_CheckValidTouch())
	t0 = qc::cu_CheckValidTouch ();
	if (!QI (t0))
	{
		// return;
		return;
	}
	// if (self.movedir != '0 0 0')
s802575:
	if (qvne (E (G->self)->movedir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// makevectors (other.v_angle);
		bi::makevectors (E (G->other)->v_angle);
		// if (v_forward * self.movedir < self.distance)
		if (qdot (G->v_forward, E (G->self)->movedir) < E (G->self)->distance)
		{
			// return;  // not facing the right way
			return;
		}
		// self.enemy = other;
	}
	game::self ().set (&qfields::enemy, G->other);
	// if (!self.cu_th_checkattack)
	if (!E (G->self)->cu_th_checkattack)
	{
		// self.cu_th_checkattack = cu_multi_trigger;
		game::self ().set (&qfields::cu_th_checkattack, G->cu_multi_trigger);
	}
	// self.cu_th_checkattack();
	QCALLD (E (G->self)->cu_th_checkattack);
	// }
}

// copper/cu_triggers.qc:341
void cu_init_trigger_multiple (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_init_trigger_multiple);
	// if (!self.wait)
	if (!QI (self->wait))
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
		if ((float)((int)self->spawnflags & (int)qk::SPAWNFLAG_NOTOUCH) != 0.0f)
		{
			// objerror ("init_trigger: health and notouch don't make sense together\n");
			bi::objerror (qstr::init_trigger_health_and_notouch_don);
		}
		// if (self.spawnflags & cu_SPAWNFLAG_ALL_CLIENTS)
		if ((float)((int)self->spawnflags & (int)qk::cu_SPAWNFLAG_ALL_CLIENTS) != 0.0f)
		{
			// objerror ("init_trigger: allclients and health don't make sense together\n");
			bi::objerror (qstr::init_trigger_allclients_and_health_don);
		}
		// self.max_health = self.health;
		self.set (&qfields::max_health, self->health);
		// self.cu_th_die = cu_multi_killed;
		self.set (&qfields::cu_th_die, G->cu_multi_killed);
		// self.takedamage = cu_DAMAGE_YES;
		self.set (&qfields::takedamage, qk::DAMAGE_YES);
		// self.solid = cu_SOLID_BBOX;
		self.set (&qfields::solid, qk::SOLID_BBOX);
		// setorigin (self, self.origin); // make sure it links into the world
		bi::setorigin (self, self->origin);
		// }
		return;
	}
	// self.solid = cu_SOLID_TRIGGER;
	self.set (&qfields::solid, qk::SOLID_TRIGGER);
	// if (self.spawnflags & cu_SPAWNFLAG_ALL_CLIENTS)
	if ((float)((int)self->spawnflags & (int)qk::cu_SPAWNFLAG_ALL_CLIENTS) != 0.0f)
	{
		// if (self.spawnflags & cu_SPAWNFLAG_NOTOUCH)
		if ((float)((int)self->spawnflags & (int)qk::SPAWNFLAG_NOTOUCH) != 0.0f)
		{
			// objerror ("init_trigger: allclients and notouch don't make sense together\n");
			bi::objerror (qstr::init_trigger_allclients_and_notouch_don);
		}
		// self.cu_th_checkattack = cu_multi_trigger_coop;
		self.set (&qfields::cu_th_checkattack, G->cu_multi_trigger_coop);
	}
	// if ( !(self.spawnflags & cu_SPAWNFLAG_NOTOUCH) )
	if (!QI ((float)((int)self->spawnflags & (int)qk::SPAWNFLAG_NOTOUCH)))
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
void cu_trigger_multiple (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_multiple);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// cu_InitTriggerSounds();
	qc::cu_InitTriggerSounds (self);
	// cu_init_trigger_multiple();
	qc::cu_init_trigger_multiple (self);
	// cu_InitTrigger ();
	qc::cu_InitTrigger (self);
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
void cu_trigger_multiple_box (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_multiple_box);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// cu_InitTriggerSounds();
	qc::cu_InitTriggerSounds (self);
	// cu_init_trigger_multiple();
	qc::cu_init_trigger_multiple (self);
	// setorigin (self, self.origin); // make sure it links into the world
	bi::setorigin (self, self->origin);
	// cu_InitTriggerBounds ();
	qc::cu_InitTriggerBounds (self);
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
void cu_trigger_once (Ent self)
{
	const FnFrame frame (fnum::cu_trigger_once);
	// self.wait = -1;
	self.set (&qfields::wait, -1.0f);
	// cu_trigger_multiple();
	qc::cu_trigger_multiple (self);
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
void cu_trigger_once_box (Ent self)
{
	const FnFrame frame (fnum::cu_trigger_once_box);
	// self.wait = -1;
	self.set (&qfields::wait, -1.0f);
	// cu_trigger_multiple_box();
	qc::cu_trigger_multiple_box (self);
	// }
}

// copper/cu_triggers.qc:590
void cu_secret_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_secret_use);
	// if (cu_activator.classname != "player")
	if (QI (QCPP_SNE (E (G->cu_activator)->classname, qstr::player)))
	{
		// return;
		return;
	}
	// if (self.noise)
	if (self->noise.id ())
	{
		// sound (self, cu_CHAN_VOICE, self.noise, 1, cu_ATTN_NORM);
		qc::sound (self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	}
	// if (self.spawnflags & cu_SPAWNFLAG_SUPERSECRET)
	if ((float)((int)self->spawnflags & (int)qk::cu_SPAWNFLAG_SUPERSECRET) != 0.0f)
	{
		// total_secrets = total_secrets + 1;
		G->total_secrets = G->total_secrets + 1.0f;
		// WriteByte (cu_MSG_ALL, cu_SVC_UPDATESTAT);
		qc::WriteByte (to::everyone (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// WriteByte (cu_MSG_ALL, cu_STAT_TOTALSECRETS);
		qc::WriteByte (to::everyone (), qk::STAT_TOTALSECRETS);
		// WriteLong (cu_MSG_ALL, total_secrets);
		qc::WriteLong (to::everyone (), G->total_secrets);
	}
	// found_secrets = found_secrets + 1;
	G->found_secrets = G->found_secrets + 1.0f;
	// WriteByte (cu_MSG_ALL, cu_SVC_FOUNDSECRET);
	qc::WriteByte (to::everyone (), qk::SVC_FOUNDSECRET);
	// cu_SUB_PrintMessage();
	qc::cu_SUB_PrintMessage (self);
	// cu_sprint2_to_others(cu_activator.netname, " found a secret area\n", cu_activator);
	qc::cu_sprint2_to_others (Str (QI (E (G->cu_activator)->netname.bits ())), qstr::found_a_secret_area_nl, G->cu_activator);
	// self.touch = cu_SUB_Null;
	self.set (&qfields::touch, G->cu_SUB_Null);
	// cu_SUB_RemoveSoon();
	qc::cu_SUB_RemoveSoon (self);
	// }
}

// copper/cu_triggers.qc:619
void cu_trigger_secret_setup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_secret_setup);
	// if (!(self.spawnflags & cu_SPAWNFLAG_SUPERSECRET))
	if (!QI ((float)((int)self->spawnflags & (int)qk::cu_SPAWNFLAG_SUPERSECRET)))
	{
		// total_secrets = total_secrets + 1;
		G->total_secrets = G->total_secrets + 1.0f;
	}
	// self.spawnflags = cu_not(self.spawnflags, cu_SPAWNFLAG_TRIGGER_MONSTERS); // jic of old stale spawnflags 8
	self.set (&qfields::spawnflags, qc::cu_not (self->spawnflags, 8.0f));
	// self.wait = -1;
	self.set (&qfields::wait, -1.0f);
	// self.classname = "trigger_secret";
	self.set (&qfields::classname, qstr::trigger_secret);
	// if (self.message == cu_string_null)
	if (QCPP_SEQ (self->message, G->cu_string_null))
	{
		// if (self.spawnflags & cu_SPAWNFLAG_SUPERSECRET)
		if ((float)((int)self->spawnflags & (int)qk::cu_SPAWNFLAG_SUPERSECRET) != 0.0f)
		{
			// self.message = "You found a \bvery\b secret area!";
			self.set (&qfields::message, qstr::you_found_a_secret_area);
			// else
			// self.message = "You found a secret area!";
		}
		else
		{
			self.set (&qfields::message, qstr::you_found_a_secret_area_2);
			// if (!self.sounds)
		}
	}
	if (!QI (self->sounds))
	{
		// self.sounds = 1;
		self.set (&qfields::sounds, 1.0f);
	}
	// cu_InitTriggerSounds();
	qc::cu_InitTriggerSounds (self);
	// }
}

// copper/cu_triggers.qc:644
void cu_target_secret_check (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_secret_check);
	float t2 = F (87873); // (read before written on a path: the VM's slot)
	int t1 = I (87872); // (read before written on a path: the VM's slot)
	int cu_w, t0;
	// cu_w = find(world, target, self.targetname);
	cu_w = bi::find (G->world, fld::target, self->targetname).ofs ();
	// if (cu_w)
	if (cu_w)
	{
		// if (cu_w.cu_type == "ammo" || cu_w.cu_type == "armor" || ( cu_w.cu_type == "health" && !(cu_w.spawnflags & 2)) )
		t0 = QI (QCPP_SEQ (E (cu_w)->cu_type, qstr::ammo));
		if (!t0)
		{
			t1 = QI (QCPP_SEQ (E (cu_w)->cu_type, qstr::armor));
		}
		t0 = QI (QF (t0) || QF (t1));
		if (!t0)
		{
			t1 = QI (QCPP_SEQ (E (cu_w)->cu_type, qstr::health));
			if (t1)
			{
				t2 = !(float)((int)E (cu_w)->spawnflags & (int)2.0f);
			}
			t1 = QI (QF (t1) && t2);
		}
		if (QF (t0) || QF (t1))
		{
			// dprint("\bwarning:\b target_secret targeted by something the player might not be able to grab\n");
			bi::dprint (qstr::target_secret_targeted_by_something_the);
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
void cu_target_secret (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_secret);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// if (deathmatch) { remove(self); return; }
	if (G->deathmatch != 0.0f)
	{
		bi::remove (self);
		return;
	}
	// cu_trigger_secret_setup();
	qc::cu_trigger_secret_setup (self);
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
void cu_trigger_secret (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_secret);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// if (deathmatch) { remove(self); return; }
	if (G->deathmatch != 0.0f)
	{
		bi::remove (self);
		return;
	}
	// if (self.spawnflags & cu_SPAWNFLAG_NOTOUCH)
	if ((float)((int)self->spawnflags & (int)qk::SPAWNFLAG_NOTOUCH) != 0.0f)
	{
		// cu_target_secret();
		qc::cu_target_secret (self);
		// return;
		return;
	}
	// cu_init_trigger_multiple();
	qc::cu_init_trigger_multiple (self);
	// cu_InitTrigger();
	qc::cu_InitTrigger (self);
	// cu_trigger_secret_setup();
	qc::cu_trigger_secret_setup (self);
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
void cu_trigger_secret_box (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_secret_box);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// if (deathmatch) { remove(self); return; }
	if (G->deathmatch != 0.0f)
	{
		bi::remove (self);
		return;
	}
	// cu_init_trigger_multiple();
	qc::cu_init_trigger_multiple (self);
	// cu_InitTriggerBounds();
	qc::cu_InitTriggerBounds (self);
	// cu_trigger_secret_setup();
	qc::cu_trigger_secret_setup (self);
	// }
}

// copper/cu_triggers.qc:767
void cu_skill_set (Str cu_sk)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_skill_set);
	// cvar_set ("skill", cu_sk);
	bi::cvar_set (qstr::skill, cu_sk);
	// cu_skill_str = cu_sk;
	G->cu_skill_str = cu_sk;
	// }
}

// copper/cu_triggers.qc:774
void cu_target_setskill_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_setskill_use);
	// cu_skill_set(self.message);
	qc::cu_skill_set (Str (QI (self->message.bits ())));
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
void cu_target_setskill (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_setskill);
	// self.use = cu_target_setskill_use;
	self.set (&qfields::use, G->cu_target_setskill_use);
	// }
}

// copper/cu_triggers.qc:809
void cu_trigger_skill_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_skill_touch);
	float t0;
	// if (!cu_CheckValidTouch()) return;
	t0 = qc::cu_CheckValidTouch ();
	if (!QI (t0))
	{
		return;
	}
	// if (self.cu_customflags & cu_CFL_LOCKED) return;
	if ((float)((int)self->cu_customflags & (int)qk::cu_CFL_LOCKED) != 0.0f)
	{
		return;
	}
	// cu_skill_set(self.message);
	qc::cu_skill_set (self->message);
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
void cu_trigger_setskill (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_setskill);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// cu_InitTrigger ();
	qc::cu_InitTrigger (self);
	// self.touch = cu_trigger_skill_touch;
	self.set (&qfields::touch, G->cu_trigger_skill_touch);
	// }
}

// copper/cu_triggers.qc:844
void cu_trigger_onlyregistered_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_onlyregistered_touch);
	const Ent self = game::self ();
	float t0;
	// if (!cu_CheckValidTouch()) return;
	t0 = qc::cu_CheckValidTouch ();
	if (!QI (t0))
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
	t0 = bi::cvar (qstr::registered) != 0.0f;
	if (QI (t0))
	{
		// self.message = cu_string_null;
		self.set (&qfields::message, G->cu_string_null);
		// cu_activator = other;
		G->cu_activator = G->other;
		// cu_SUB_UseTargets ();
		qc::cu_SUB_UseTargets ();
		// remove (self);
		bi::remove (G->self);
		// }
		return;
	}
	// if (self.message != cu_string_null)
	if (QI (QCPP_SNE (self->message, G->cu_string_null)))
	{
		// centerprint (other, self.message);
		qc::centerprint (G->other, self->message);
		// sound (other, cu_CHAN_BODY, "misc/talk.wav", 1, cu_ATTN_NORM);
		qc::sound (G->other, qk::CHAN_BODY, qstr::misc_talk_wav, 1.0f, qk::ATTN_NORM);
	}
	// }
}

/*cu:QUAKED trigger_onlyregistered (.5 .0 .5) ?
Only fires if playing the registered version, otherwise prints the message
*/
// copper/cu_triggers.qc:875
void cu_trigger_onlyregistered (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_onlyregistered);
	// cu_precache_sound_safe ("misc/talk.wav");
	qc::cu_precache_sound_safe (qstr::misc_talk_wav);
	// cu_InitTrigger ();
	qc::cu_InitTrigger (self);
	// self.touch = cu_trigger_onlyregistered_touch;
	self.set (&qfields::touch, G->cu_trigger_onlyregistered_touch);
	// }
}

// copper/cu_triggers.qc:887
void cu_hurt_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_hurt_on);
	// self.solid = cu_SOLID_TRIGGER;
	self.set (&qfields::solid, qk::SOLID_TRIGGER);
	// self.nextthink = -1;
	self.set (&qfields::nextthink, -1.0f);
	// }
}

// copper/cu_triggers.qc:893
void cu_hurt_retouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_hurt_retouch);
	// force_retouch = 2;
	G->force_retouch = 2.0f;
	// }
}

// copper/cu_triggers.qc:898
void cu_hurt_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_hurt_touch);
	float t0, t1;
	// if (self.cu_customflags & cu_CFL_LOCKED)
	if ((float)((int)E (G->self)->cu_customflags & (int)qk::cu_CFL_LOCKED) != 0.0f)
	{
		// return;
		QCPP_DONE ();
		return;
	}
	// if (!other.takedamage)
	if (!QI (E (G->other)->takedamage))
	{
		// return;
		QCPP_DONE ();
		return;
	}
	// if (other.classname == "player")
	if (QCPP_SEQ (E (G->other)->classname, qstr::player))
	{
		// if (other.movetype == cu_MOVETYPE_NOCLIP)
		if (E (G->other)->movetype == qk::MOVETYPE_NOCLIP)
		{
			// return cu_FALSE;
			I (OFS_RETURN) = I (616);
			return;
		}
		// if (other.health <= 0)
	}
	if (E (G->other)->health <= 0.0f)
	{
		// return cu_FALSE;
		I (OFS_RETURN) = I (616);
		return;
	}
	// if ((self.spawnflags & 8) && (other.flags & cu_FL_MONSTER))
	t0 = (float)((int)E (G->self)->spawnflags & (int)8.0f);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (G->other)->flags & (int)qk::FL_MONSTER);
	}
	if (t0 && t1)
	{
		// return;
		QCPP_DONE ();
		return;
	}
	// if ((self.spawnflags & 2) && (other.cu_radsuit_finished > time))
	t0 = (float)((int)E (G->self)->spawnflags & (int)2.0f);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (G->other)->cu_radsuit_finished > G->time;
	}
	if (t0 && t1)
	{
		// return;
		QCPP_DONE ();
		return;
	}
	// if (time != self.cu_dmgtime)
	if (G->time != E (G->self)->cu_dmgtime)
	{
		// if (time < self.cu_attack_finished)
		if (G->time < E (G->self)->cu_attack_finished)
		{
			// return;
			QCPP_DONE ();
			return;
		}
		// if (self.spawnflags & 1)
	}
	if ((float)((int)E (G->self)->spawnflags & (int)1.0f) != 0.0f)
	{
		// cu_T_Damage (other, self, self, other.health + cu_min(other.armorvalue, other.health / other.armortype) + 5);
		t0 = E (G->other)->health;
		t0 = t0 + qc::cu_min (E (G->other)->armorvalue, E (G->other)->health / E (G->other)->armortype);
		qc::cu_T_Damage (G->other, G->self, G->self, t0 + 5.0f, 0.0f);
		// else
		// cu_T_Damage (other, self, self, self.dmg);
	}
	else
	{
		qc::cu_T_Damage (G->other, G->self, G->self, E (G->self)->dmg, 0.0f);
		// self.cu_dmgtime = time;
	}
	game::self ().set (&qfields::cu_dmgtime, G->time);
	// self.cu_attack_finished = time + self.delay;
	game::self ().set (&qfields::cu_attack_finished, G->time + E (G->self)->delay);
	// if (other.flags & cu_FL_MONSTER)
	if ((float)((int)E (G->other)->flags & (int)qk::FL_MONSTER) != 0.0f)
	{
		// self.think = cu_hurt_retouch;
		game::self ().set (&qfields::think, G->cu_hurt_retouch);
		// self.nextthink = time + self.delay;
		game::self ().set (&qfields::nextthink, G->time + E (G->self)->delay);
	}
	// }
	QCPP_DONE ();
	return;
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
void cu_trigger_hurt (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_hurt);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// cu_InitTrigger ();
	qc::cu_InitTrigger (self);
	// self.touch = cu_hurt_touch;
	self.set (&qfields::touch, G->cu_hurt_touch);
	// self.dmg = cu_zeroconvertdefault(self.dmg,5);
	self.set (&qfields::dmg, qc::cu_zeroconvertdefault (self->dmg, 5.0f));
	// if (!self.delay)
	if (!QI (self->delay))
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
void cu_trigger_hurt_box (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_hurt_box);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// cu_InitTriggerBounds ();
	qc::cu_InitTriggerBounds (self);
	// self.touch = cu_hurt_touch;
	self.set (&qfields::touch, G->cu_hurt_touch);
	// self.dmg = cu_zeroconvertdefault(self.dmg,5);
	self.set (&qfields::dmg, qc::cu_zeroconvertdefault (self->dmg, 5.0f));
	// self.delay = cu_zeroconvertdefault(self.delay,1);
	self.set (&qfields::delay, qc::cu_zeroconvertdefault (self->delay, 1.0f));
	// self.classname = "trigger_hurt";
	self.set (&qfields::classname, qstr::trigger_hurt);
	// }
}

// copper/cu_triggers.qc:1024
void cu_trigger_push_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_push_touch);
	float cu_overspeed, t0;
	int t1 = I (87872); // (read before written on a path: the VM's slot)
	glm::vec3 cu_suck, v0;
	// if (other.movetype == cu_MOVETYPE_NOCLIP)
	if (E (G->other)->movetype == qk::MOVETYPE_NOCLIP)
	{
		// return;
		return;
	}
	// if (self.cu_customflags & cu_CFL_LOCKED)
	if ((float)((int)self->cu_customflags & (int)qk::cu_CFL_LOCKED) != 0.0f)
	{
		// return;
		return;
	}
	// if (!(other.health > 0 || other.cu_type == "grenade" ||
	t0 = E (G->other)->health > 0.0f;
	if (!QI (t0))
	{
		t1 = QI (QCPP_SEQ (E (G->other)->cu_type, qstr::grenade));
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		// other.cu_type == "gib" || other.cu_type == "head")) // suck up gibs too, why not
		t1 = QI (QCPP_SEQ (E (G->other)->cu_type, qstr::gib));
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (QCPP_SEQ (E (G->other)->cu_type, qstr::head));
	}
	if (!(t0 || QF (t1)))
	{
		// return;
		return;
	}
	// if (self.spawnflags & cu_PUSH_ADD_VEL)
	if ((float)((int)self->spawnflags & (int)qk::cu_PUSH_ADD_VEL) != 0.0f)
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
			cu_overspeed = qdot (E (G->other)->velocity, self->movedir) - self->speed2;
			// if (cu_overspeed < 0)
			if (cu_overspeed < 0.0f)
			{
				// other.velocity += cu_min(cu_overspeed * -1, self.speed) * self.movedir;
				F (OFS_RETURN) = qc::cu_min (cu_overspeed * -1.0f, self->speed);
				G->other.set (&qfields::velocity, E (G->other)->velocity + (F (OFS_RETURN) * self->movedir));
			}
			// else
			// other.velocity += self.speed * self.movedir;
		}
		else
		{
			v0 = E (G->other)->velocity + (self->speed * self->movedir);
			G->other.set (&qfields::velocity, v0);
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
		G->other.set (&qfields::velocity, v0);
		// if (other.classname == "player")
	}
	if (QCPP_SEQ (E (G->other)->classname, qstr::player))
	{
		// if (other.cu_nextmovesound < time)
		if (E (G->other)->cu_nextmovesound < G->time)
		{
			// other.cu_nextmovesound = time + 1.5;
			G->other.set (&qfields::cu_nextmovesound, G->time + 1.5f);
			// sound (other, cu_CHAN_AUTO, self.noise, 1, cu_ATTN_NORM);
			qc::sound (G->other, qk::CHAN_AUTO, self->noise, 1.0f, qk::ATTN_NORM);
		}
		// if (self.spawnflags & cu_PUSH_TUNNEL)
		if ((float)((int)self->spawnflags & (int)qk::cu_PUSH_TUNNEL) != 0.0f)
		{
			// cu_suck = cu_BoundsCenter(self) - other.origin;
			QSETV (OFS_RETURN, qc::cu_BoundsCenter (self));
			cu_suck = QV (OFS_RETURN) - E (G->other)->origin;
			// cu_suck -= self.movedir * (cu_suck * self.movedir);
			cu_suck = cu_suck - (self->movedir * qdot (cu_suck, self->movedir));
			// other.velocity += cu_suck * self.speed * 0.1;
			v0 = E (G->other)->velocity + ((cu_suck * self->speed) * 0.100000001f);
			G->other.set (&qfields::velocity, v0);
		}
		// if (self.spawnflags & cu_PUSH_ONCE)
	}
	if ((float)((int)self->spawnflags & (int)qk::PUSH_ONCE) != 0.0f)
	{
		// cu_SUB_Remove();
		qc::cu_SUB_Remove (self);
	}
	// }
}

// copper/cu_triggers.qc:1082
void cu_trigger_push_find (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_push_find);
	int cu_n;
	glm::vec3 v0;
	// cu_n = find(world, targetname, self.target);
	cu_n = bi::find (G->world, fld::targetname, self->target).ofs ();
	// if (!cu_n) return;
	if (!cu_n)
	{
		return;
	}
	// self.movedir = normalize(cu_n.origin - cu_BoundsCenter(self));
	v0 = E (cu_n)->origin;
	self.set (&qfields::movedir, qbi::normalize (v0 - qc::cu_BoundsCenter (self)));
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
void cu_trigger_push (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_push);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// if (self.angles == '0 0 0')
	if (qveq (self->angles, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// self.angles = '0 360 0';
		self.set (&qfields::angles, glm::vec3 (0.0f, 360.0f, 0.0f));
	}
	// cu_InitTrigger();
	qc::cu_InitTrigger (self);
	// if (self.noise == cu_string_null)
	if (QCPP_SEQ (self->noise, G->cu_string_null))
	{
		// self.noise = "ambience/windfly.wav";
		self.set (&qfields::noise, qstr::ambience_windfly_wav);
	}
	// cu_precache_sound_safe (self.noise);
	qc::cu_precache_sound_safe (self->noise);
	// self.touch = cu_trigger_push_touch;
	self.set (&qfields::touch, G->cu_trigger_push_touch);
	// if (!self.speed)
	if (!QI (self->speed))
	{
		// self.speed = 1000;
		self.set (&qfields::speed, 1000.0f);
	}
	// if (self.target != cu_string_null)
	if (QI (QCPP_SNE (self->target, G->cu_string_null)))
	{
		// self.think = cu_trigger_push_find;
		self.set (&qfields::think, G->cu_trigger_push_find);
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// }
}

// copper/cu_triggers.qc:1156
void cu_trigger_monsterjump_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_monsterjump_touch);
	float t1;
	int t2 = I (87872); // (read before written on a path: the VM's slot)
	int t3;
	glm::vec3 cu_dir;
	// if (self.cu_customflags & cu_CFL_LOCKED) return;
	if ((float)((int)self->cu_customflags & (int)qk::cu_CFL_LOCKED) != 0.0f)
	{
		return;
	}
	// if (other.health <= 0) return;
	if (E (G->other)->health <= 0.0f)
	{
		return;
	}
	// if ( (other.flags & (cu_FL_MONSTER | cu_FL_FLY | cu_FL_SWIM)) != cu_FL_MONSTER )
	if ((float)((int)E (G->other)->flags & (int)35.0f) != qk::FL_MONSTER)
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
	t1 = QCPP_SEQ (self->wad, G->cu_string_null);
	if (!QI (t1))
	{
		// (other.classname != self.cu_include && other.targetname != self.cu_include)) // always allow this class/tname
		t3 = self->wad.id ();
		t2 = QI (QCPP_SNE (E (G->other)->classname, t3));
		if (t2)
		{
			t3 = QI (QCPP_SNE (E (G->other)->targetname, self->wad));
		}
		t2 = QI (QF (t2) && QF (t3));
	}
	if (t1 || QF (t2))
	{
		// if (self.spawnflags & cu_SPAWN_MJUMP_NOLARGE && other.maxs_x >= 24) return;
		t1 = (float)((int)self->spawnflags & (int)qk::cu_SPAWN_MJUMP_NOLARGE);
		t2 = QI (t1 != 0.0f);
		if (t2)
		{
			t2 = QI (E (G->other)->maxs.x >= 24.0f);
		}
		if (t1 && QF (t2))
		{
			return;
		}
		// if (self.spawnflags & cu_SPAWN_MJUMP_NOSMALL && other.maxs_x < 24) return;
		t1 = (float)((int)self->spawnflags & (int)qk::cu_SPAWN_MJUMP_NOSMALL);
		t2 = QI (t1 != 0.0f);
		if (t2)
		{
			t2 = QI (E (G->other)->maxs.x < 24.0f);
		}
		if (t1 && QF (t2))
		{
			return;
		}
		// if (self.spawnflags & cu_SPAWN_MJUMP_MELEES && !(other.cu_customflags & cu_CFL_MELEEONLY)) return;
		t1 = (float)((int)self->spawnflags & (int)qk::cu_SPAWN_MJUMP_MELEES);
		t2 = QI (t1 != 0.0f);
		if (t2)
		{
			t2 = QI (!(float)((int)E (G->other)->cu_customflags & (int)qk::cu_CFL_MELEEONLY));
		}
		if (t1 && QF (t2))
		{
			return;
		}
		// if (self.cu_exclude != cu_string_null)
		if (QI (QCPP_SNE (self->map, G->cu_string_null)))
		{
			// if (self.cu_exclude == other.classname || self.cu_exclude == other.targetname) return; // always exclude this class/tname
			t2 = E (G->other)->classname.id ();
			t1 = QCPP_SEQ (self->map, t2);
			if (!QI (t1))
			{
				t2 = QI (QCPP_SEQ (self->map, E (G->other)->targetname));
			}
			if (t1 || QF (t2))
			{
				return;
			}
			// if (self.spawnflags & cu_SPAWN_MJUMP_ONLYBELOW)
		}
	}
	if ((float)((int)self->spawnflags & (int)qk::cu_SPAWN_MJUMP_ONLYBELOW) != 0.0f)
	{
		// if (!other.enemy) return;
		if (!E (G->other)->enemy)
		{
			return;
		}
		// if (other.enemy.absmin_z > (other.absmin_z - 16)) return;
		if (E (E (G->other)->enemy)->absmin.z > (E (G->other)->absmin.z - 16.0f))
		{
			return;
		}
		// if (self.spawnflags & cu_SPAWN_MJUMP_ONLYFRONT)
	}
	if ((float)((int)self->spawnflags & (int)qk::cu_SPAWN_MJUMP_ONLYFRONT) != 0.0f)
	{
		// if (!other.enemy) return;
		if (!E (G->other)->enemy)
		{
			return;
		}
		// cu_dir = other.enemy.origin - other.origin;
		cu_dir = E (E (G->other)->enemy)->origin - E (G->other)->origin;
		// cu_dir_z = 0;
		cu_dir.z = 0.0f;
		// cu_dir = normalize(cu_dir);
		cu_dir = qbi::normalize (cu_dir);
		// if (cu_dir * self.movedir < self.distance)
		if (qdot (cu_dir, self->movedir) < self->distance)
		{
			// return;
			return;
		}
		// if (self.wait == -1)
	}
	if (self->wait == -1.0f)
	{
		// cu_SUB_RemoveSoon();
		qc::cu_SUB_RemoveSoon (self);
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
	if ((float)((int)self->spawnflags & (int)qk::cu_SPAWN_MJUMP_ADDVEL) != 0.0f)
	{
		// other.velocity_x += self.movedir_x * self.speed;
		t1 = self->movedir.x * self->speed;
		t1 = E (G->other)->velocity.x + t1;
		QSETF (G->other, fld::velocity, 803318, t1);
		// other.velocity_y += self.movedir_y * self.speed;
		t1 = self->movedir.y * self->speed;
		t1 = E (G->other)->velocity.y + t1;
		QSETF (G->other, fld::velocity_y, 803325, t1);
		// else
		// other.velocity_x = self.movedir_x * self.speed;
	}
	else
	{
		t1 = self->movedir.x * self->speed;
		QSETF (G->other, fld::velocity, 803331, t1);
		// other.velocity_y = self.movedir_y * self.speed;
		t1 = self->movedir.y * self->speed;
		QSETF (G->other, fld::velocity_y, 803336, t1);
		// if ( !(other.flags & cu_FL_ONGROUND) )
	}
	if (!QI ((float)((int)E (G->other)->flags & (int)qk::FL_ONGROUND)))
	{
		// if (self.spawnflags & cu_SPAWN_MJUMP_ADDVEL)
		if ((float)((int)self->spawnflags & (int)qk::cu_SPAWN_MJUMP_ADDVEL) != 0.0f)
		{
			// other.velocity_z += self.height;
			t1 = E (G->other)->velocity.z + self->height;
			QSETF (G->other, fld::velocity_z, 803348, t1);
			// else
			// return;
		}
		else
		{
			return;
			// other.flags = cu_not(other.flags, cu_FL_ONGROUND);
		}
	}
	F (OFS_RETURN) = qc::cu_not (E (G->other)->flags, qk::FL_ONGROUND);
	G->other.set (&qfields::flags, F (OFS_RETURN));
	// other.velocity_z = self.height;
	QSETF (G->other, fld::velocity_z, 803358, self->height);
	// }
}

// copper/cu_triggers.qc:1232
void cu_trigger_monsterjump_init (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_monsterjump_init);
	// self.speed = cu_zeroconvertdefault(self.speed, 200);
	self.set (&qfields::speed, qc::cu_zeroconvertdefault (self->speed, 200.0f));
	// self.height = cu_zeroconvertdefault(self.height, 200);
	self.set (&qfields::height, qc::cu_zeroconvertdefault (self->height, 200.0f));
	// if (!self.distance)
	if (!QI (self->distance))
	{
		// self.distance = 0.5;
		self.set (&qfields::distance, 0.5f);
	}
	// if (self.angles == '0 0 0')
	if (qveq (self->angles, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// self.angles = '0 360 0';
		self.set (&qfields::angles, glm::vec3 (0.0f, 360.0f, 0.0f));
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
void cu_trigger_monsterjump (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_monsterjump);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// cu_trigger_monsterjump_init();
	qc::cu_trigger_monsterjump_init (self);
	// cu_InitTrigger();
	qc::cu_InitTrigger (self);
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
void cu_trigger_monsterjump_box (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_monsterjump_box);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// cu_trigger_monsterjump_init();
	qc::cu_trigger_monsterjump_init (self);
	// cu_InitTriggerBounds();
	qc::cu_InitTriggerBounds (self);
	// self.classname = "trigger_monsterjump";
	self.set (&qfields::classname, qstr::trigger_monsterjump);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_trigger_reactivate ()
{
	float* const qg = qcvm->globals;
	qc::cu_trigger_reactivate (game::self ());
	QCPP_DONEG ();
}
void cu_CheckValidTouch ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_CheckValidTouch ();
}
void cu_InitTrigger ()
{
	float* const qg = qcvm->globals;
	qc::cu_InitTrigger (game::self ());
	QCPP_DONEG ();
}
void cu_InitTriggerBounds ()
{
	float* const qg = qcvm->globals;
	qc::cu_InitTriggerBounds (game::self ());
	QCPP_DONEG ();
}
void cu_InitTriggerSounds ()
{
	float* const qg = qcvm->globals;
	qc::cu_InitTriggerSounds (game::self ());
	QCPP_DONEG ();
}
void cu_multi_wait ()
{
	float* const qg = qcvm->globals;
	qc::cu_multi_wait (game::self ());
	QCPP_DONEG ();
}
void cu_multi_trigger ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_multi_trigger ();
}
void cu_multi_trigger_coop ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_multi_trigger_coop ();
}
void cu_multi_killed ()
{
	float* const qg = qcvm->globals;
	qc::cu_multi_killed ();
	QCPP_DONEG ();
}
void cu_multi_use ()
{
	float* const qg = qcvm->globals;
	qc::cu_multi_use ();
	QCPP_DONEG ();
}
void cu_multi_touch ()
{
	float* const qg = qcvm->globals;
	qc::cu_multi_touch ();
	QCPP_DONEG ();
}
void cu_init_trigger_multiple ()
{
	float* const qg = qcvm->globals;
	qc::cu_init_trigger_multiple (game::self ());
	QCPP_DONEG ();
}
void cu_trigger_multiple ()
{
	float* const qg = qcvm->globals;
	qc::cu_trigger_multiple (game::self ());
	QCPP_DONEG ();
}
void cu_trigger_multiple_box ()
{
	float* const qg = qcvm->globals;
	qc::cu_trigger_multiple_box (game::self ());
	QCPP_DONEG ();
}
void cu_trigger_once ()
{
	float* const qg = qcvm->globals;
	qc::cu_trigger_once (game::self ());
	QCPP_DONEG ();
}
void cu_trigger_once_box ()
{
	float* const qg = qcvm->globals;
	qc::cu_trigger_once_box (game::self ());
	QCPP_DONEG ();
}
void cu_secret_use ()
{
	float* const qg = qcvm->globals;
	qc::cu_secret_use (game::self ());
	QCPP_DONEG ();
}
void cu_trigger_secret_setup ()
{
	float* const qg = qcvm->globals;
	qc::cu_trigger_secret_setup (game::self ());
	QCPP_DONEG ();
}
void cu_target_secret_check ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_secret_check (game::self ());
	QCPP_DONEG ();
}
void cu_target_secret ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_secret (game::self ());
	QCPP_DONEG ();
}
void cu_trigger_secret ()
{
	float* const qg = qcvm->globals;
	qc::cu_trigger_secret (game::self ());
	QCPP_DONEG ();
}
void cu_trigger_secret_box ()
{
	float* const qg = qcvm->globals;
	qc::cu_trigger_secret_box (game::self ());
	QCPP_DONEG ();
}
void cu_skill_set ()
{
	float* const qg = qcvm->globals;
	qc::cu_skill_set (Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void cu_target_setskill_use ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_setskill_use (game::self ());
	QCPP_DONEG ();
}
void cu_target_setskill ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_setskill (game::self ());
	QCPP_DONEG ();
}
void cu_trigger_skill_touch ()
{
	float* const qg = qcvm->globals;
	qc::cu_trigger_skill_touch (game::self ());
	QCPP_DONEG ();
}
void cu_trigger_setskill ()
{
	float* const qg = qcvm->globals;
	qc::cu_trigger_setskill (game::self ());
	QCPP_DONEG ();
}
void cu_trigger_onlyregistered_touch ()
{
	float* const qg = qcvm->globals;
	qc::cu_trigger_onlyregistered_touch ();
	QCPP_DONEG ();
}
void cu_trigger_onlyregistered ()
{
	float* const qg = qcvm->globals;
	qc::cu_trigger_onlyregistered (game::self ());
	QCPP_DONEG ();
}
void cu_hurt_on ()
{
	float* const qg = qcvm->globals;
	qc::cu_hurt_on (game::self ());
	QCPP_DONEG ();
}
void cu_hurt_retouch ()
{
	float* const qg = qcvm->globals;
	qc::cu_hurt_retouch ();
	QCPP_DONEG ();
}
void cu_hurt_touch ()
{
	qc::cu_hurt_touch ();
}
void cu_trigger_hurt ()
{
	float* const qg = qcvm->globals;
	qc::cu_trigger_hurt (game::self ());
	QCPP_DONEG ();
}
void cu_trigger_hurt_box ()
{
	float* const qg = qcvm->globals;
	qc::cu_trigger_hurt_box (game::self ());
	QCPP_DONEG ();
}
void cu_trigger_push_touch ()
{
	float* const qg = qcvm->globals;
	qc::cu_trigger_push_touch (game::self ());
	QCPP_DONEG ();
}
void cu_trigger_push_find ()
{
	float* const qg = qcvm->globals;
	qc::cu_trigger_push_find (game::self ());
	QCPP_DONEG ();
}
void cu_trigger_push ()
{
	float* const qg = qcvm->globals;
	qc::cu_trigger_push (game::self ());
	QCPP_DONEG ();
}
void cu_trigger_monsterjump_touch ()
{
	float* const qg = qcvm->globals;
	qc::cu_trigger_monsterjump_touch (game::self ());
	QCPP_DONEG ();
}
void cu_trigger_monsterjump_init ()
{
	float* const qg = qcvm->globals;
	qc::cu_trigger_monsterjump_init (game::self ());
	QCPP_DONEG ();
}
void cu_trigger_monsterjump ()
{
	float* const qg = qcvm->globals;
	qc::cu_trigger_monsterjump (game::self ());
	QCPP_DONEG ();
}
void cu_trigger_monsterjump_box ()
{
	float* const qg = qcvm->globals;
	qc::cu_trigger_monsterjump_box (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
