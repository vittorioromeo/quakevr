// cu_triggers.cpp -- the game code of QuakeC's copper/cu_triggers.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int solid = 9;
constexpr int use = 43;
constexpr int movetype = 8;
constexpr int cu_think1 = 4329;
constexpr int distance = 539;
constexpr int modelindex = 0;
constexpr int model = 29;
constexpr int mangle = 497;
constexpr int noise = 101;
constexpr int health = 48;
constexpr int takedamage = 59;
constexpr int count = 527;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int touch = 42;
constexpr int cu_dmgtime = 4336;
constexpr int cu_attack_finished = 4290;
constexpr int enemy = 75;
constexpr int cu_th_checkattack = 4288;
constexpr int wait = 511;
constexpr int max_health = 79;
constexpr int cu_th_die = 4287;
constexpr int spawnflags = 89;
constexpr int classname = 28;
constexpr int message = 99;
constexpr int sounds = 100;
constexpr int target = 90;
constexpr int dmg = 518;
constexpr int delay = 512;
constexpr int velocity = 16;
constexpr int cu_nextmovesound = 4306;
constexpr int targetname = 91;
constexpr int movedir = 96;
constexpr int angles = 19;
constexpr int speed = 470;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
constexpr int flags = 76;
constexpr int height = 536;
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
} // namespace

namespace qc
{

// copper/cu_triggers.qc:60
void cu_trigger_reactivate ()
{
	QCPP_ENTERF(22409, 3);
	// if (self.max_health)
	if (E(G->self)->max_health != 0.0f)
	{
		// self.solid = cu_SOLID_BBOX;
		QSETF(G->self, fld::solid, 802277, G->VR_ATT_DAGGER_);
		// else
		// self.solid = cu_SOLID_TRIGGER;
	}
	else
	{
		QSETF(G->self, fld::solid, 802280, G->TRUE_);
		// self.use = self.cu_think1;
	}
	QSETI(G->self, fld::use, 802283, E(G->self)->cu_think1);
	// force_retouch = 2;  // make sure even still objects get hit
	G->force_retouch = 2.0f;
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_triggers.qc:78
float cu_CheckValidTouch ()
{
	QCPP_ENTERF(22410, 3);
	// if (other.classname != "player")
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player"))))
	{
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// if (other.health <= 0)
	if (E(G->other)->health <= 0.0f)
	{
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// if (other.movetype == cu_MOVETYPE_NOCLIP)
	if (E(G->other)->movetype == G->FL_CLIENT_)
	{
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// if (other.flags & cu_CFL_LIMBO)
	if ((float)((int)E(G->other)->flags & (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_) != 0.0f)
	{
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// return cu_TRUE;
	return QRET(G->TRUE_);
}

// copper/cu_triggers.qc:98
void cu_InitTrigger ()
{
	QCPP_ENTERF(22411, 3);
	// if (self.angles != '0 0 0')
	if (qvne(E(G->self)->angles, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// cu_SetMovedir ();
		qc::cu_SetMovedir();
	}
	// if (!self.health)
	if (!QI(E(G->self)->health))
	{
		// self.solid = cu_SOLID_TRIGGER;
		QSETF(G->self, fld::solid, 802311, G->TRUE_);
	}
	// setmodel (self, self.model); // set size and link into world
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// self.movetype = cu_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 802316, 0.0f);
	// if (self.spawnflags & cu_SPAWNFLAG_TRIGGER_FIRST)
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.solid = cu_SOLID_NOT;
		QSETF(G->self, fld::solid, 802322, 0.0f);
		// self.cu_think1 = self.use;
		QSETI(G->self, fld::cu_think1, 802325, E(G->self)->use);
		// self.use = cu_trigger_reactivate;
		QSETI(G->self, fld::use, 802327, G->cu_trigger_reactivate);
	}
	// if (self.distance > 1)
	if (E(G->self)->distance > 1.0f)
	{
		// self.distance = cu_cos(self.distance / 2);
		F(OFS_RETURN) = qc::cu_cos(E(G->self)->distance / 2.0f);
		QSETF(G->self, fld::distance, 802335, F(OFS_RETURN));
	}
	// self.modelindex = 0;
	QSETF(G->self, fld::modelindex, 802337, 0.0f);
	// self.model = cu_string_null;
	QSETI(G->self, fld::model, 802339, G->cu_string_null);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_triggers.qc:132
void cu_InitTriggerBounds ()
{
	QCPP_ENTERF(22412, 2);
	// if (!self.health)
	if (!QI(E(G->self)->health))
	{
		// self.solid = cu_SOLID_TRIGGER;
		QSETF(G->self, fld::solid, 802344, G->TRUE_);
	}
	// setorigin (self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// if (self.size != '0 0 0')
	if (qvne(E(G->self)->size, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// setsize (self, self.size * -0.5, self.size * 0.5);
		QBUILTIN(qb::setsize, G->self, E(G->self)->size * -0.5f, E(G->self)->size * 0.5f);
		// else if (self.mangle != '0 0 0')
	}
	else if (qvne(E(G->self)->mangle, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// setsize (self, self.mangle * -0.5, self.mangle * 0.5);
		QBUILTIN(qb::setsize, G->self, E(G->self)->mangle * -0.5f, E(G->self)->mangle * 0.5f);
		// self.mangle = '0 0 0'; // so setMoveDir doesn't think our mangle is our angle
		QSETV3(G->self, fld::mangle, 802372, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	// if (self.angles != '0 0 0')
	if (qvne(E(G->self)->angles, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// cu_SetMovedir ();
		qc::cu_SetMovedir();
	}
	// if (self.distance > 1)
	if (E(G->self)->distance > 1.0f)
	{
		// self.distance = cu_cos(self.distance / 2);
		F(OFS_RETURN) = qc::cu_cos(E(G->self)->distance / 2.0f);
		QSETF(G->self, fld::distance, 802384, F(OFS_RETURN));
	}
	// if (self.spawnflags & cu_SPAWNFLAG_TRIGGER_FIRST)
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.solid = cu_SOLID_NOT;
		QSETF(G->self, fld::solid, 802390, 0.0f);
		// self.cu_think1 = self.use;
		QSETI(G->self, fld::cu_think1, 802393, E(G->self)->use);
		// self.use = cu_trigger_reactivate;
		QSETI(G->self, fld::use, 802395, G->cu_trigger_reactivate);
	}
	// self.movetype = cu_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 802397, 0.0f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_triggers.qc:175
void cu_InitTriggerSounds ()
{
	QCPP_ENTERF(22413, 3);
	// if (!self.noise)
	if (QCPP_SNOT(E(G->self)->noise))
	{
		// if (self.sounds == 1)
		switch (qcpp_case(E(G->self)->sounds))
		{
		case 1:
			// self.noise = "misc/secret.wav";
			QSETI(G->self, fld::noise, 802406, QSTR(56845, "misc/secret.wav"));
			// else if (self.sounds == 2)
			break;
		case 2:
			// self.noise = "misc/talk.wav";
			QSETI(G->self, fld::noise, 802412, QSTR(54050, "misc/talk.wav"));
			// else if (self.sounds == 3)
			break;
		case 3:
			// self.noise = "misc/trigger1.wav";
			QSETI(G->self, fld::noise, 802418, QSTR(56846, "misc/trigger1.wav"));
			break;
		}
		// if (self.noise)
	}
	if (E(G->self)->noise)
	{
		// cu_precache_sound_safe (self.noise);
		qc::cu_precache_sound_safe(QI(QF(E(G->self)->noise)));
	}
	// if (self.noise2)
	if (E(G->self)->noise2)
	{
		// cu_precache_sound_safe (self.noise2);
		qc::cu_precache_sound_safe(QI(QF(E(G->self)->noise2)));
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_triggers.qc:196
void cu_multi_wait ()
{
	QCPP_ENTERF(22414, 3);
	// if (self.max_health)
	if (E(G->self)->max_health != 0.0f)
	{
		// self.health = self.max_health;
		QSETF(G->self, fld::health, 802433, E(G->self)->max_health);
		// self.takedamage = cu_DAMAGE_YES;
		QSETF(G->self, fld::takedamage, 802435, G->TRUE_);
		// self.solid = cu_SOLID_BBOX;
		QSETF(G->self, fld::solid, 802437, G->VR_ATT_DAGGER_);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_triggers.qc:209
float cu_multi_trigger ()
{
	QCPP_ENTERF(22415, 3);
	// if (self.nextthink > time)
	if (E(G->self)->nextthink > G->time)
	{
		// return cu_FALSE;  // already been triggered
		return QRET(0.0f);
	}
	// if (self.cu_customflags & cu_CFL_LOCKED)
	if ((float)((int)E(G->self)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// cu_activator = self.enemy;
	G->cu_activator = E(G->self)->enemy;
	// if (self.classname == "trigger_secret")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(55125, "trigger_secret")))
	{
		// cu_SUB_UseTargetsSilent();
		qc::cu_SUB_UseTargetsSilent();
		// cu_secret_use();
		qc::cu_secret_use();
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// cu_playercount_convert(count);
	qc::cu_playercount_convert(fld::count);
	// if (self.count > 0)
	if (E(G->self)->count > 0.0f)
	{
		// self.count -= 1;
		QSETF(G->self, fld::count, 802463, E(G->self)->count - 1.0f);
		// if (self.count == 0)
		if (E(G->self)->count == 0.0f)
		{
			// remove(self);
			QBUILTIN(qb::remove, G->self);
		}
		// cu_SUB_UseTargets();
	}
	qc::cu_SUB_UseTargets();
	// if (self.noise != cu_string_null)
	if (QI(QCPP_SNE(E(G->self)->noise, G->cu_string_null)))
	{
		// cu_sound_delayed (self, cu_CHAN_VOICE, self.noise, 1, cu_ATTN_NORM, self.delay);
		qc::cu_sound_delayed(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_, E(G->self)->delay);
	}
	// self.takedamage = cu_DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 802481, 0.0f);
	// if (self.wait > 0)
	if (E(G->self)->wait > 0.0f)
	{
		// self.think = cu_multi_wait;
		QSETI(G->self, fld::think, 802486, G->cu_multi_wait);
		// self.nextthink = time + self.wait;
		QSETF(G->self, fld::nextthink, 802490, G->time + E(G->self)->wait);
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// self.touch = cu_SUB_Null;
	QSETI(G->self, fld::touch, 802493, G->cu_SUB_Null);
	// cu_SUB_RemoveSoon();
	qc::cu_SUB_RemoveSoon();
	// return cu_TRUE;
	return QRET(G->TRUE_);
}

// copper/cu_triggers.qc:262
float cu_multi_trigger_coop ()
{
	QCPP_ENTERF(22416, 4);
	// if (self.cu_customflags & cu_CFL_LOCKED)
	if ((float)((int)E(G->self)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// dprint("  trigger is locked: not firing\n");
		QBUILTIN(qb::dprint, QSTR(75938, "  trigger is locked: not firing\n"));
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// if (time != self.cu_dmgtime)
	if (G->time != E(G->self)->cu_dmgtime)
	{
		// if (time < self.cu_attack_finished)
		if (G->time < E(G->self)->cu_attack_finished)
		{
			// return cu_FALSE;
			return QRET(0.0f);
		}
		// cu_playercount_convert(count);
	}
	qc::cu_playercount_convert(fld::count);
	// if (self.count > 0)
	if (E(G->self)->count > 0.0f)
	{
		// self.count -= 1;
		QSETF(G->self, fld::count, 802518, E(G->self)->count - 1.0f);
		// if (self.count == 0)
		if (E(G->self)->count == 0.0f)
		{
			// remove(self);
			QBUILTIN(qb::remove, G->self);
		}
		// cu_activator = self.enemy;
	}
	G->cu_activator = E(G->self)->enemy;
	// cu_SUB_UseTargets();
	qc::cu_SUB_UseTargets();
	// if (self.noise)
	if (E(G->self)->noise)
	{
		// sound (self, cu_CHAN_VOICE, self.noise, 1, cu_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	}
	// if (self.spawnflags & cu_SPAWNFLAG_ALL_CLIENTS)
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// self.cu_dmgtime = time;
		QSETF(G->self, fld::cu_dmgtime, 802539, G->time);
	}
	// self.cu_attack_finished = time + self.wait;
	QSETF(G->self, fld::cu_attack_finished, 802543, G->time + E(G->self)->wait);
	// return cu_TRUE;
	return QRET(G->TRUE_);
}

// copper/cu_triggers.qc:298
void cu_multi_killed ()
{
	QCPP_ENTERF(22417, 3);
	// self.enemy = cu_damage_attacker;
	QSETI(G->self, fld::enemy, 802546, G->cu_damage_attacker);
	// cu_multi_trigger();
	qc::cu_multi_trigger();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_triggers.qc:304
void cu_multi_use ()
{
	QCPP_ENTERF(22418, 3);
	// self.enemy = cu_activator;
	QSETI(G->self, fld::enemy, 802550, G->cu_activator);
	// cu_multi_trigger();
	qc::cu_multi_trigger();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_triggers.qc:310
void cu_multi_touch ()
{
	QCPP_ENTERF(22419, 4);
	float t0;
	int t1 = I(87872); // (read before written on a path: the VM's slot)
	// if (self.spawnflags & cu_SPAWNFLAG_TRIGGER_MONSTERS)
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// if (!(other.flags & cu_FL_MONSTER))
		if (!QI((float)((int)E(G->other)->flags & (int)G->FL_MONSTER_)))
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// if (!(other.enemy != world || other.goalentity != world))
		t0 = E(G->other)->enemy != G->world;
		if (!QI(t0))
		{
			t1 = QI(E(G->other)->goalentity != G->world);
		}
		if (t0 || QF(t1)) goto s802575;
		// return;
		QCPP_LEAVE(); return;
	}
	// else if (!cu_CheckValidTouch())
	t0 = qc::cu_CheckValidTouch();
	if (!QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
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
			QCPP_LEAVE(); return;
		}
		// self.enemy = other;
	}
	QSETI(G->self, fld::enemy, 802586, G->other);
	// if (!self.cu_th_checkattack)
	if (!E(G->self)->cu_th_checkattack)
	{
		// self.cu_th_checkattack = cu_multi_trigger;
		QSETI(G->self, fld::cu_th_checkattack, 802590, G->cu_multi_trigger);
	}
	// self.cu_th_checkattack();
	QCALLD(E(G->self)->cu_th_checkattack);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_triggers.qc:341
void cu_init_trigger_multiple ()
{
	QCPP_ENTERF(22420, 2);
	// if (!self.wait)
	if (!QI(E(G->self)->wait))
	{
		// self.wait = 0.2;
		QSETF(G->self, fld::wait, 802597, 0.200000003f);
	}
	// self.use = cu_multi_use;
	QSETI(G->self, fld::use, 802599, G->cu_multi_use);
	// if (self.health)
	if (E(G->self)->health != 0.0f)
	{
		// if (self.spawnflags & cu_SPAWNFLAG_NOTOUCH)
		if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			// objerror ("init_trigger: health and notouch don't make sense together\n");
			QBUILTIN(qb::objerror, QSTR(75939, "init_trigger: health and notouch don't make sense together\n"));
		}
		// if (self.spawnflags & cu_SPAWNFLAG_ALL_CLIENTS)
		if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
		{
			// objerror ("init_trigger: allclients and health don't make sense together\n");
			QBUILTIN(qb::objerror, QSTR(75940, "init_trigger: allclients and health don't make sense togethe..."));
		}
		// self.max_health = self.health;
		QSETF(G->self, fld::max_health, 802617, E(G->self)->health);
		// self.cu_th_die = cu_multi_killed;
		QSETI(G->self, fld::cu_th_die, 802619, G->cu_multi_killed);
		// self.takedamage = cu_DAMAGE_YES;
		QSETF(G->self, fld::takedamage, 802621, G->TRUE_);
		// self.solid = cu_SOLID_BBOX;
		QSETF(G->self, fld::solid, 802623, G->VR_ATT_DAGGER_);
		// setorigin (self, self.origin); // make sure it links into the world
		QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
		// }
		QCPP_LEAVE(); return;
	}
	// self.solid = cu_SOLID_TRIGGER;
	QSETF(G->self, fld::solid, 802629, G->TRUE_);
	// if (self.spawnflags & cu_SPAWNFLAG_ALL_CLIENTS)
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// if (self.spawnflags & cu_SPAWNFLAG_NOTOUCH)
		if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			// objerror ("init_trigger: allclients and notouch don't make sense together\n");
			QBUILTIN(qb::objerror, QSTR(75941, "init_trigger: allclients and notouch don't make sense togeth..."));
		}
		// self.cu_th_checkattack = cu_multi_trigger_coop;
		QSETI(G->self, fld::cu_th_checkattack, 802641, G->cu_multi_trigger_coop);
	}
	// if ( !(self.spawnflags & cu_SPAWNFLAG_NOTOUCH) )
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->TRUE_)))
	{
		// self.touch = cu_multi_touch;
		QSETI(G->self, fld::touch, 802646, G->cu_multi_touch);
	}
	// }
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(22421, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// cu_InitTriggerSounds();
	qc::cu_InitTriggerSounds();
	// cu_init_trigger_multiple();
	qc::cu_init_trigger_multiple();
	// cu_InitTrigger ();
	qc::cu_InitTrigger();
	// }
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(22422, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// cu_InitTriggerSounds();
	qc::cu_InitTriggerSounds();
	// cu_init_trigger_multiple();
	qc::cu_init_trigger_multiple();
	// setorigin (self, self.origin); // make sure it links into the world
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// cu_InitTriggerBounds ();
	qc::cu_InitTriggerBounds();
	// }
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(22423, 3);
	// self.wait = -1;
	QSETF(G->self, fld::wait, 802668, -1.0f);
	// cu_trigger_multiple();
	qc::cu_trigger_multiple();
	// }
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(22424, 3);
	// self.wait = -1;
	QSETF(G->self, fld::wait, 802672, -1.0f);
	// cu_trigger_multiple_box();
	qc::cu_trigger_multiple_box();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_triggers.qc:590
void cu_secret_use ()
{
	QCPP_ENTERF(22425, 3);
	// if (cu_activator.classname != "player")
	if (QI(QCPP_SNE(E(G->cu_activator)->classname, QSTR(53483, "player"))))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.noise)
	if (E(G->self)->noise)
	{
		// sound (self, cu_CHAN_VOICE, self.noise, 1, cu_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	}
	// if (self.spawnflags & cu_SPAWNFLAG_SUPERSECRET)
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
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
	qc::cu_sprint2_to_others(QI(QF(E(G->cu_activator)->netname)), QSTR(75942, " found a secret area\n"), G->cu_activator);
	// self.touch = cu_SUB_Null;
	QSETI(G->self, fld::touch, 802711, G->cu_SUB_Null);
	// cu_SUB_RemoveSoon();
	qc::cu_SUB_RemoveSoon();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_triggers.qc:619
void cu_trigger_secret_setup ()
{
	QCPP_ENTERF(22426, 3);
	// if (!(self.spawnflags & cu_SPAWNFLAG_SUPERSECRET))
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_)))
	{
		// total_secrets = total_secrets + 1;
		G->total_secrets = G->total_secrets + 1.0f;
	}
	// self.spawnflags = cu_not(self.spawnflags, cu_SPAWNFLAG_TRIGGER_MONSTERS); // jic of old stale spawnflags 8
	F(OFS_RETURN) = qc::cu_not(E(G->self)->spawnflags, G->FL_CLIENT_);
	QSETF(G->self, fld::spawnflags, 802722, F(OFS_RETURN));
	// self.wait = -1;
	QSETF(G->self, fld::wait, 802724, -1.0f);
	// self.classname = "trigger_secret";
	QSETI(G->self, fld::classname, 802726, QSTR(55125, "trigger_secret"));
	// if (self.message == cu_string_null)
	if (QCPP_SEQ(E(G->self)->message, G->cu_string_null))
	{
		// if (self.spawnflags & cu_SPAWNFLAG_SUPERSECRET)
		if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// self.message = "You found a \bvery\b secret area!";
			QSETI(G->self, fld::message, 802735, QSTR(75943, "You found a .... secret area!"));
			// else
			// self.message = "You found a secret area!";
		}
		else
		{
			QSETI(G->self, fld::message, 802738, QSTR(56848, "You found a secret area!"));
			// if (!self.sounds)
		}
	}
	if (!QI(E(G->self)->sounds))
	{
		// self.sounds = 1;
		QSETF(G->self, fld::sounds, 802742, 1.0f);
	}
	// cu_InitTriggerSounds();
	qc::cu_InitTriggerSounds();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_triggers.qc:644
void cu_target_secret_check ()
{
	QCPP_ENTERF(22427, 4);
	float t2 = F(87873); // (read before written on a path: the VM's slot)
	int t1 = I(87872); // (read before written on a path: the VM's slot)
	int cu_w, t0;
	// cu_w = find(world, target, self.targetname);
	cu_w = QBUILTINI(qb::find, G->world, fld::target, QF(E(G->self)->targetname));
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
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(22428, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (deathmatch) { remove(self); return; }
	if (G->deathmatch != 0.0f)
	{
		QBUILTIN(qb::remove, G->self);
		QCPP_LEAVE(); return;
	}
	// cu_trigger_secret_setup();
	qc::cu_trigger_secret_setup();
	// self.use = cu_secret_use;
	QSETI(G->self, fld::use, 802781, G->cu_secret_use);
	// self.think = cu_target_secret_check;
	QSETI(G->self, fld::think, 802783, G->cu_target_secret_check);
	// self.nextthink = time + 0.2;
	QSETF(G->self, fld::nextthink, 802786, G->time + 0.200000003f);
	// }
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(22429, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (deathmatch) { remove(self); return; }
	if (G->deathmatch != 0.0f)
	{
		QBUILTIN(qb::remove, G->self);
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & cu_SPAWNFLAG_NOTOUCH)
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// cu_target_secret();
		qc::cu_target_secret();
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_init_trigger_multiple();
	qc::cu_init_trigger_multiple();
	// cu_InitTrigger();
	qc::cu_InitTrigger();
	// cu_trigger_secret_setup();
	qc::cu_trigger_secret_setup();
	// }
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(22430, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (deathmatch) { remove(self); return; }
	if (G->deathmatch != 0.0f)
	{
		QBUILTIN(qb::remove, G->self);
		QCPP_LEAVE(); return;
	}
	// cu_init_trigger_multiple();
	qc::cu_init_trigger_multiple();
	// cu_InitTriggerBounds();
	qc::cu_InitTriggerBounds();
	// cu_trigger_secret_setup();
	qc::cu_trigger_secret_setup();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_triggers.qc:767
void cu_skill_set (int cu_sk)
{
	QCPP_ENTERF(22431, 3);
	// cvar_set ("skill", cu_sk);
	QBUILTIN(qb::cvar_set, QSTR(51107, "skill"), cu_sk);
	// cu_skill_str = cu_sk;
	G->cu_skill_str = cu_sk;
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_triggers.qc:774
void cu_target_setskill_use ()
{
	QCPP_ENTERF(22432, 2);
	// cu_skill_set(self.message);
	F(OFS_PARM0) = QF(E(G->self)->message);
	QCPP_CALL(802827, 1, qct::cu_skill_set);
	// }
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(22433, 3);
	// self.use = cu_target_setskill_use;
	QSETI(G->self, fld::use, 802829, G->cu_target_setskill_use);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_triggers.qc:809
void cu_trigger_skill_touch ()
{
	QCPP_ENTERF(22434, 1);
	float t0;
	// if (!cu_CheckValidTouch()) return;
	t0 = qc::cu_CheckValidTouch();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.cu_customflags & cu_CFL_LOCKED) return;
	if ((float)((int)E(G->self)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// cu_skill_set(self.message);
	qc::cu_skill_set(QI(QF(E(G->self)->message)));
	// }
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(22435, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// cu_InitTrigger ();
	qc::cu_InitTrigger();
	// self.touch = cu_trigger_skill_touch;
	QSETI(G->self, fld::touch, 802849, G->cu_trigger_skill_touch);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_triggers.qc:844
void cu_trigger_onlyregistered_touch ()
{
	QCPP_ENTERF(22436, 1);
	float t0;
	// if (!cu_CheckValidTouch()) return;
	t0 = qc::cu_CheckValidTouch();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.cu_attack_finished > time)
	if (E(G->self)->cu_attack_finished > G->time)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.cu_attack_finished = time + 2;
	QSETF(G->self, fld::cu_attack_finished, 802861, G->time + 2.0f);
	// if (cvar("registered"))
	t0 = QBUILTINF(qb::cvar, QSTR(51097, "registered")) != 0.0f;
	if (QI(t0))
	{
		// self.message = cu_string_null;
		QSETI(G->self, fld::message, 802867, G->cu_string_null);
		// cu_activator = other;
		G->cu_activator = G->other;
		// cu_SUB_UseTargets ();
		qc::cu_SUB_UseTargets();
		// remove (self);
		QBUILTIN(qb::remove, G->self);
		// }
		QCPP_LEAVE(); return;
	}
	// if (self.message != cu_string_null)
	if (QI(QCPP_SNE(E(G->self)->message, G->cu_string_null)))
	{
		// centerprint (other, self.message);
		qc::centerprint(G->other, QI(QF(E(G->self)->message)));
		// sound (other, cu_CHAN_BODY, "misc/talk.wav", 1, cu_ATTN_NORM);
		qc::sound(G->other, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(54050, "misc/talk.wav"), 1.0f, G->TRUE_);
	}
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED trigger_onlyregistered (.5 .0 .5) ?
Only fires if playing the registered version, otherwise prints the message
*/
// copper/cu_triggers.qc:875
void cu_trigger_onlyregistered ()
{
	QCPP_ENTERF(22437, 2);
	// cu_precache_sound_safe ("misc/talk.wav");
	qc::cu_precache_sound_safe(QSTR(54050, "misc/talk.wav"));
	// cu_InitTrigger ();
	qc::cu_InitTrigger();
	// self.touch = cu_trigger_onlyregistered_touch;
	QSETI(G->self, fld::touch, 802890, G->cu_trigger_onlyregistered_touch);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_triggers.qc:887
void cu_hurt_on ()
{
	QCPP_ENTERF(22438, 5);
	// self.solid = cu_SOLID_TRIGGER;
	QSETF(G->self, fld::solid, 802893, G->TRUE_);
	// self.nextthink = -1;
	QSETF(G->self, fld::nextthink, 802895, -1.0f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_triggers.qc:893
void cu_hurt_retouch ()
{
	QCPP_ENTERF(22439, 2);
	// force_retouch = 2;
	G->force_retouch = 2.0f;
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_triggers.qc:898
void cu_hurt_touch ()
{
	QCPP_ENTERF(22440, 4);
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
			I(OFS_RETURN) = I(616); QCPP_LEAVE(); return;
		}
		// if (other.health <= 0)
	}
	if (E(G->other)->health <= 0.0f)
	{
		// return cu_FALSE;
		I(OFS_RETURN) = I(616); QCPP_LEAVE(); return;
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
		qc::cu_T_Damage(G->other, G->self, G->self, t0 + 5.0f, 0.0f);
		// else
		// cu_T_Damage (other, self, self, self.dmg);
	}
	else
	{
		qc::cu_T_Damage(G->other, G->self, G->self, E(G->self)->dmg, 0.0f);
		// self.cu_dmgtime = time;
	}
	QSETF(G->self, fld::cu_dmgtime, 802970, G->time);
	// self.cu_attack_finished = time + self.delay;
	QSETF(G->self, fld::cu_attack_finished, 802974, G->time + E(G->self)->delay);
	// if (other.flags & cu_FL_MONSTER)
	if ((float)((int)E(G->other)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// self.think = cu_hurt_retouch;
		QSETI(G->self, fld::think, 802980, G->cu_hurt_retouch);
		// self.nextthink = time + self.delay;
		QSETF(G->self, fld::nextthink, 802984, G->time + E(G->self)->delay);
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
	QCPP_ENTERF(22441, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// cu_InitTrigger ();
	qc::cu_InitTrigger();
	// self.touch = cu_hurt_touch;
	QSETI(G->self, fld::touch, 802992, G->cu_hurt_touch);
	// self.dmg = cu_zeroconvertdefault(self.dmg,5);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->dmg, 5.0f);
	QSETF(G->self, fld::dmg, 802997, F(OFS_RETURN));
	// if (!self.delay)
	if (!QI(E(G->self)->delay))
	{
		// self.delay = 1;
		QSETF(G->self, fld::delay, 803001, 1.0f);
	}
	// }
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(22442, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// cu_InitTriggerBounds ();
	qc::cu_InitTriggerBounds();
	// self.touch = cu_hurt_touch;
	QSETI(G->self, fld::touch, 803009, G->cu_hurt_touch);
	// self.dmg = cu_zeroconvertdefault(self.dmg,5);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->dmg, 5.0f);
	QSETF(G->self, fld::dmg, 803014, F(OFS_RETURN));
	// self.delay = cu_zeroconvertdefault(self.delay,1);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->delay, 1.0f);
	QSETF(G->self, fld::delay, 803019, F(OFS_RETURN));
	// self.classname = "trigger_hurt";
	QSETI(G->self, fld::classname, 803021, QSTR(62268, "trigger_hurt"));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_triggers.qc:1024
void cu_trigger_push_touch ()
{
	QCPP_ENTERF(22443, 3);
	float cu_overspeed, t0;
	int t1 = I(87872); // (read before written on a path: the VM's slot)
	glm::vec3 cu_suck, v0;
	// if (other.movetype == cu_MOVETYPE_NOCLIP)
	if (E(G->other)->movetype == G->FL_CLIENT_)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.cu_customflags & cu_CFL_LOCKED)
	if ((float)((int)E(G->self)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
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
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & cu_PUSH_ADD_VEL)
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (time != self.cu_dmgtime)
		if (G->time != E(G->self)->cu_dmgtime)
		{
			// if (time < self.cu_attack_finished)
			if (G->time < E(G->self)->cu_attack_finished)
			{
				// return;
				QCPP_LEAVE(); return;
			}
			// if (self.speed2 > 0)
		}
		if (E(G->self)->speed2 > 0.0f)
		{
			// cu_overspeed = (other.velocity * self.movedir) - self.speed2;
			cu_overspeed = qdot(E(G->other)->velocity, E(G->self)->movedir) - E(G->self)->speed2;
			// if (cu_overspeed < 0)
			if (cu_overspeed < 0.0f)
			{
				// other.velocity += cu_min(cu_overspeed * -1, self.speed) * self.movedir;
				F(OFS_RETURN) = qc::cu_min(cu_overspeed * -1.0f, E(G->self)->speed);
				QSETV3(G->other, fld::velocity, 803078, E(G->other)->velocity + (F(OFS_RETURN) * E(G->self)->movedir));
			}
			// else
			// other.velocity += self.speed * self.movedir;
		}
		else
		{
			v0 = E(G->other)->velocity + (E(G->self)->speed * E(G->self)->movedir);
			QSETV3(G->other, fld::velocity, 803086, v0);
			// self.cu_dmgtime = time;
		}
		QSETF(G->self, fld::cu_dmgtime, 803088, G->time);
		// self.cu_attack_finished = time + 0.05;
		QSETF(G->self, fld::cu_attack_finished, 803091, G->time + 0.0500000007f);
		// else
		// other.velocity = self.speed * self.movedir * 10;
	}
	else
	{
		v0 = (E(G->self)->speed * E(G->self)->movedir) * 10.0f;
		QSETV3(G->other, fld::velocity, 803098, v0);
		// if (other.classname == "player")
	}
	if (QCPP_SEQ(E(G->other)->classname, QSTR(53483, "player")))
	{
		// if (other.cu_nextmovesound < time)
		if (E(G->other)->cu_nextmovesound < G->time)
		{
			// other.cu_nextmovesound = time + 1.5;
			QSETF(G->other, fld::cu_nextmovesound, 803107, G->time + 1.5f);
			// sound (other, cu_CHAN_AUTO, self.noise, 1, cu_ATTN_NORM);
			qc::sound(G->other, G->cVR_OffHand, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
		}
		// if (self.spawnflags & cu_PUSH_TUNNEL)
		if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// cu_suck = cu_BoundsCenter(self) - other.origin;
			QSETV(OFS_RETURN, qc::cu_BoundsCenter(G->self));
			cu_suck = QV(OFS_RETURN) - E(G->other)->origin;
			// cu_suck -= self.movedir * (cu_suck * self.movedir);
			cu_suck = cu_suck - (E(G->self)->movedir * qdot(cu_suck, E(G->self)->movedir));
			// other.velocity += cu_suck * self.speed * 0.1;
			v0 = E(G->other)->velocity + ((cu_suck * E(G->self)->speed) * 0.100000001f);
			QSETV3(G->other, fld::velocity, 803133, v0);
		}
		// if (self.spawnflags & cu_PUSH_ONCE)
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// cu_SUB_Remove();
		qc::cu_SUB_Remove();
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_triggers.qc:1082
void cu_trigger_push_find ()
{
	QCPP_ENTERF(22444, 4);
	int cu_n;
	glm::vec3 v0;
	// cu_n = find(world, targetname, self.target);
	cu_n = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
	// if (!cu_n) return;
	if (!cu_n)
	{
		QCPP_LEAVE(); return;
	}
	// self.movedir = normalize(cu_n.origin - cu_BoundsCenter(self));
	v0 = E(cu_n)->origin;
	QSETV(OFS_RETURN, qbi::normalize(v0 - qc::cu_BoundsCenter(G->self)));
	QSETV3(G->self, fld::movedir, 803153, QV(OFS_RETURN));
	// }
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(22445, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.angles == '0 0 0')
	if (qveq(E(G->self)->angles, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// self.angles = '0 360 0';
		QSETV3(G->self, fld::angles, 803163, glm::vec3(0.0f, 360.0f, 0.0f));
	}
	// cu_InitTrigger();
	qc::cu_InitTrigger();
	// if (self.noise == cu_string_null)
	if (QCPP_SEQ(E(G->self)->noise, G->cu_string_null))
	{
		// self.noise = "ambience/windfly.wav";
		QSETI(G->self, fld::noise, 803169, QSTR(56865, "ambience/windfly.wav"));
	}
	// cu_precache_sound_safe (self.noise);
	qc::cu_precache_sound_safe(QI(QF(E(G->self)->noise)));
	// self.touch = cu_trigger_push_touch;
	QSETI(G->self, fld::touch, 803173, G->cu_trigger_push_touch);
	// if (!self.speed)
	if (!QI(E(G->self)->speed))
	{
		// self.speed = 1000;
		QSETF(G->self, fld::speed, 803177, 1000.0f);
	}
	// if (self.target != cu_string_null)
	if (QI(QCPP_SNE(E(G->self)->target, G->cu_string_null)))
	{
		// self.think = cu_trigger_push_find;
		QSETI(G->self, fld::think, 803182, G->cu_trigger_push_find);
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 803185, G->time + 0.100000001f);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_triggers.qc:1156
void cu_trigger_monsterjump_touch ()
{
	QCPP_ENTERF(22446, 4);
	float t1;
	int t2 = I(87872); // (read before written on a path: the VM's slot)
	int t3;
	glm::vec3 cu_dir;
	// if (self.cu_customflags & cu_CFL_LOCKED) return;
	if ((float)((int)E(G->self)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.health <= 0) return;
	if (E(G->other)->health <= 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if ( (other.flags & (cu_FL_MONSTER | cu_FL_FLY | cu_FL_SWIM)) != cu_FL_MONSTER )
	if ((float)((int)E(G->other)->flags & (int)35.0f) != G->FL_MONSTER_)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if (time != self.cu_dmgtime)
	if (G->time != E(G->self)->cu_dmgtime)
	{
		// if (time < self.cu_attack_finished)
		if (G->time < E(G->self)->cu_attack_finished)
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// if (self.cu_include == cu_string_null ||
	}
	t1 = QCPP_SEQ(E(G->self)->wad, G->cu_string_null);
	if (!QI(t1))
	{
		// (other.classname != self.cu_include && other.targetname != self.cu_include)) // always allow this class/tname
		t3 = E(G->self)->wad;
		t2 = QI(QCPP_SNE(E(G->other)->classname, t3));
		if (t2)
		{
			t3 = QI(QCPP_SNE(E(G->other)->targetname, E(G->self)->wad));
		}
		t2 = QI(QF(t2) && QF(t3));
	}
	if (t1 || QF(t2))
	{
		// if (self.spawnflags & cu_SPAWN_MJUMP_NOLARGE && other.maxs_x >= 24) return;
		t1 = (float)((int)E(G->self)->spawnflags & (int)G->TRUE_);
		t2 = QI(t1 != 0.0f);
		if (t2)
		{
			t2 = QI(E(G->other)->maxs.x >= 24.0f);
		}
		if (t1 && QF(t2))
		{
			QCPP_LEAVE(); return;
		}
		// if (self.spawnflags & cu_SPAWN_MJUMP_NOSMALL && other.maxs_x < 24) return;
		t1 = (float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_);
		t2 = QI(t1 != 0.0f);
		if (t2)
		{
			t2 = QI(E(G->other)->maxs.x < 24.0f);
		}
		if (t1 && QF(t2))
		{
			QCPP_LEAVE(); return;
		}
		// if (self.spawnflags & cu_SPAWN_MJUMP_MELEES && !(other.cu_customflags & cu_CFL_MELEEONLY)) return;
		t1 = (float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_);
		t2 = QI(t1 != 0.0f);
		if (t2)
		{
			t2 = QI(!(float)((int)E(G->other)->cu_customflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_));
		}
		if (t1 && QF(t2))
		{
			QCPP_LEAVE(); return;
		}
		// if (self.cu_exclude != cu_string_null)
		if (QI(QCPP_SNE(E(G->self)->map, G->cu_string_null)))
		{
			// if (self.cu_exclude == other.classname || self.cu_exclude == other.targetname) return; // always exclude this class/tname
			t2 = E(G->other)->classname;
			t1 = QCPP_SEQ(E(G->self)->map, t2);
			if (!QI(t1))
			{
				t2 = QI(QCPP_SEQ(E(G->self)->map, E(G->other)->targetname));
			}
			if (t1 || QF(t2))
			{
				QCPP_LEAVE(); return;
			}
			// if (self.spawnflags & cu_SPAWN_MJUMP_ONLYBELOW)
		}
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// if (!other.enemy) return;
		if (!E(G->other)->enemy)
		{
			QCPP_LEAVE(); return;
		}
		// if (other.enemy.absmin_z > (other.absmin_z - 16)) return;
		if (E(E(G->other)->enemy)->absmin.z > (E(G->other)->absmin.z - 16.0f))
		{
			QCPP_LEAVE(); return;
		}
		// if (self.spawnflags & cu_SPAWN_MJUMP_ONLYFRONT)
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// if (!other.enemy) return;
		if (!E(G->other)->enemy)
		{
			QCPP_LEAVE(); return;
		}
		// cu_dir = other.enemy.origin - other.origin;
		cu_dir = E(E(G->other)->enemy)->origin - E(G->other)->origin;
		// cu_dir_z = 0;
		cu_dir.z = 0.0f;
		// cu_dir = normalize(cu_dir);
		cu_dir = qbi::normalize(cu_dir);
		// if (cu_dir * self.movedir < self.distance)
		if (qdot(cu_dir, E(G->self)->movedir) < E(G->self)->distance)
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// if (self.wait == -1)
	}
	if (E(G->self)->wait == -1.0f)
	{
		// cu_SUB_RemoveSoon();
		qc::cu_SUB_RemoveSoon();
		// else
		// self.cu_dmgtime = time;
	}
	else
	{
		QSETF(G->self, fld::cu_dmgtime, 803303, G->time);
		// self.cu_attack_finished = time + self.wait;
		QSETF(G->self, fld::cu_attack_finished, 803307, G->time + E(G->self)->wait);
		// if (self.spawnflags & cu_SPAWN_MJUMP_ADDVEL)
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// other.velocity_x += self.movedir_x * self.speed;
		t1 = E(G->self)->movedir.x * E(G->self)->speed;
		t1 = E(G->other)->velocity.x + t1;
		QSETF(G->other, fld::velocity, 803318, t1);
		// other.velocity_y += self.movedir_y * self.speed;
		t1 = E(G->self)->movedir.y * E(G->self)->speed;
		t1 = E(G->other)->velocity.y + t1;
		QSETF(G->other, fld::velocity_y, 803325, t1);
		// else
		// other.velocity_x = self.movedir_x * self.speed;
	}
	else
	{
		t1 = E(G->self)->movedir.x * E(G->self)->speed;
		QSETF(G->other, fld::velocity, 803331, t1);
		// other.velocity_y = self.movedir_y * self.speed;
		t1 = E(G->self)->movedir.y * E(G->self)->speed;
		QSETF(G->other, fld::velocity_y, 803336, t1);
		// if ( !(other.flags & cu_FL_ONGROUND) )
	}
	if (!QI((float)((int)E(G->other)->flags & (int)G->FL_ONGROUND_)))
	{
		// if (self.spawnflags & cu_SPAWN_MJUMP_ADDVEL)
		if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
		{
			// other.velocity_z += self.height;
			t1 = E(G->other)->velocity.z + E(G->self)->height;
			QSETF(G->other, fld::velocity_z, 803348, t1);
			// else
			// return;
		}
		else
		{
			QCPP_LEAVE(); return;
			// other.flags = cu_not(other.flags, cu_FL_ONGROUND);
		}
	}
	F(OFS_RETURN) = qc::cu_not(E(G->other)->flags, G->FL_ONGROUND_);
	QSETF(G->other, fld::flags, 803355, F(OFS_RETURN));
	// other.velocity_z = self.height;
	QSETF(G->other, fld::velocity_z, 803358, E(G->self)->height);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_triggers.qc:1232
void cu_trigger_monsterjump_init ()
{
	QCPP_ENTERF(22447, 3);
	// self.speed = cu_zeroconvertdefault(self.speed, 200);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->speed, 200.0f);
	QSETF(G->self, fld::speed, 803364, F(OFS_RETURN));
	// self.height = cu_zeroconvertdefault(self.height, 200);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->height, 200.0f);
	QSETF(G->self, fld::height, 803369, F(OFS_RETURN));
	// if (!self.distance)
	if (!QI(E(G->self)->distance))
	{
		// self.distance = 0.5;
		QSETF(G->self, fld::distance, 803373, 0.5f);
	}
	// if (self.angles == '0 0 0')
	if (qveq(E(G->self)->angles, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// self.angles = '0 360 0';
		QSETV3(G->self, fld::angles, 803378, glm::vec3(0.0f, 360.0f, 0.0f));
	}
	// self.touch = cu_trigger_monsterjump_touch;
	QSETI(G->self, fld::touch, 803380, G->cu_trigger_monsterjump_touch);
	// }
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(22448, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// cu_trigger_monsterjump_init();
	qc::cu_trigger_monsterjump_init();
	// cu_InitTrigger();
	qc::cu_InitTrigger();
	// }
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(22449, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// cu_trigger_monsterjump_init();
	qc::cu_trigger_monsterjump_init();
	// cu_InitTriggerBounds();
	qc::cu_InitTriggerBounds();
	// self.classname = "trigger_monsterjump";
	QSETI(G->self, fld::classname, 803396, QSTR(75945, "trigger_monsterjump"));
	// }
	QCPP_LEAVE(); return;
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
