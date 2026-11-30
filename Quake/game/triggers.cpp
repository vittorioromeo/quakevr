// triggers.cpp -- the game code of QuakeC's triggers.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_mg.h"
#include "decls/vr_mg3.h"
#include "decls/vr_stealth.h"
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
constexpr int health = 48;
constexpr int takedamage = 59;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int touch = 42;
constexpr int cnt = 519;
constexpr int enemy = 75;
constexpr int noise = 101;
constexpr int spawnflags = 89;
constexpr int sounds = 100;
constexpr int use = 43;
constexpr int wait = 511;
constexpr int max_health = 79;
constexpr int th_die = 468;
constexpr int message = 99;
constexpr int oldenemy = 469;
constexpr int count = 527;
constexpr int origin = 10;
constexpr int classname = 28;
constexpr int movetype = 8;
constexpr int angles = 19;
constexpr int owner = 95;
constexpr int targetname = 91;
constexpr int velocity = 16;
constexpr int fog_active_fog_trigger = 1968;
constexpr int fixangle = 69;
constexpr int teleport_time = 80;
constexpr int flags = 76;
constexpr int mangle = 497;
constexpr int model = 29;
constexpr int attack_finished = 475;
constexpr int dmg = 518;
constexpr int fly_sound = 488;
constexpr int speed = 470;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
constexpr int height = 536;
} // namespace fld
namespace qb
{
constexpr int remove = 14;
constexpr int makevectors = 2;
constexpr int precache_sound = 18;
constexpr int objerror = 10;
constexpr int setorigin = 3;
constexpr int spawn = 13;
constexpr int WriteVec3 = 273;
constexpr int setsize = 5;
constexpr int portal_handles = 250;
constexpr int find = 17;
constexpr int ambientsound = 50;
constexpr int cvar_set = 49;
} // namespace qb
} // namespace

namespace qc
{

// triggers.qc:2
void trigger_reactivate ()
{
	QCPP_ENTERF(2638, 3);
	// self.solid = SOLID_TRIGGER;
	QSETF(G->self, fld::solid, 189695, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// triggers.qc:14
void multi_wait ()
{
	QCPP_ENTERF(2639, 3);
	// if(self.max_health)
	if (E(G->self)->max_health != 0.0f)
	{
		// self.health = self.max_health;
		QSETF(G->self, fld::health, 189702, E(G->self)->max_health);
		// self.takedamage = DAMAGE_YES;
		QSETF(G->self, fld::takedamage, 189704, G->TRUE_);
		// self.solid = SOLID_BBOX;
		QSETF(G->self, fld::solid, 189706, G->VR_ATT_DAGGER_);
	}
	// };
	QCPP_LEAVE(); return;
}

// triggers.qc:28
void multi_trigger ()
{
	QCPP_ENTERF(2640, 3);
	// if(self.nextthink > time)
	if (E(G->self)->nextthink > G->time)
	{
		// return;        // allready been triggered
		QCPP_LEAVE(); return;
	}
	// if(self.classname == "trigger_secret")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(55125, "trigger_secret")))
	{
		// if(self.enemy.classname != "player")
		if (QI(QCPP_SNE(E(E(G->self)->enemy)->classname, QSTR(53483, "player"))))
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// found_secrets = found_secrets + 1;
		G->found_secrets = G->found_secrets + 1.0f;
		// WriteByte(MSG_ALL, SVC_FOUNDSECRET);
		qc::WriteByte(G->VR_ATT_DAGGER_, G->SVC_FOUNDSECRET_);
		// self.think = SUB_Null;
		QSETI(G->self, fld::think, 189725, G->SUB_Null);
		// if(skill == 0){
		if (G->skill == 0.0f)
		{
			// remove(self.oldenemy);
			QBUILTIN(qb::remove, QF(E(G->self)->oldenemy));
		}
		// if(self.noise != NULLSTR)
	}
	if (QI(QCPP_SNE(E(G->self)->noise, I(616))))
	{
		// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	}
	// self.takedamage = DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 189740, 0.0f);
	// activator = self.enemy;
	G->activator = E(G->self)->enemy;
	// SUB_UseTargets();
	qc::SUB_UseTargets();
	// if(self.wait > 0)
	if (E(G->self)->wait > 0.0f)
	{
		// self.think = multi_wait;
		QSETI(G->self, fld::think, 189747, G->multi_wait);
		// self.nextthink = time + self.wait;
		QSETF(G->self, fld::nextthink, 189751, G->time + E(G->self)->wait);
		// else
		// self.touch = SUB_Null;
	}
	else
	{
		QSETI(G->self, fld::touch, 189754, G->SUB_Null);
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 189757, G->time + 0.100000001f);
		// self.think = SUB_Remove;
		QSETI(G->self, fld::think, 189759, G->SUB_Remove);
		// if(self.cnt > 0)
	}
	if (E(G->self)->cnt > 0.0f)
	{
		// self.cnt = self.cnt - 1;
		QSETF(G->self, fld::cnt, 189766, E(G->self)->cnt - 1.0f);
		// if(self.cnt == 0)
		if (E(G->self)->cnt == 0.0f)
		{
			// self.touch = SUB_Null;
			QSETI(G->self, fld::touch, 189771, G->SUB_Null);
			// self.nextthink = time + 0.1;
			QSETF(G->self, fld::nextthink, 189774, G->time + 0.100000001f);
			// self.think = SUB_Remove;
			QSETI(G->self, fld::think, 189776, G->SUB_Remove);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// triggers.qc:87
void multi_killed ()
{
	QCPP_ENTERF(2641, 3);
	// self.enemy = damage_attacker;
	QSETI(G->self, fld::enemy, 189779, G->damage_attacker);
	// multi_trigger();
	qc::multi_trigger();
	// };
	QCPP_LEAVE(); return;
}

// triggers.qc:93
void multi_use ()
{
	QCPP_ENTERF(2642, 3);
	// self.enemy = activator;
	QSETI(G->self, fld::enemy, 189783, G->activator);
	// multi_trigger();
	qc::multi_trigger();
	// };
	QCPP_LEAVE(); return;
}

// triggers.qc:99
void multi_touch ()
{
	QCPP_ENTERF(2643, 3);
	// if(other.classname != "player")
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player"))))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.movedir != '0 0 0')
	if (qvne(E(G->self)->movedir, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// makevectors(other.angles);
		QBUILTIN(qb::makevectors, E(G->other)->angles);
		// if(v_forward * self.movedir < 0)
		if (qdot(G->v_forward, E(G->self)->movedir) < 0.0f)
		{
			// return;        // not facing the right way
			QCPP_LEAVE(); return;
		}
		// self.enemy = other;
	}
	QSETI(G->self, fld::enemy, 189801, G->other);
	// multi_trigger();
	qc::multi_trigger();
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED trigger_multiple (.5 .5 .5) ? notouch
Variable sized repeatable trigger.  Must be targeted at one or more entities.  If "health" is set, the trigger must be killed to activate each time.
If "delay" is set, the trigger waits some time after activating before firing.
"wait" : Seconds between triggerings. (.2 default)
"cnt" how many times it can be triggered (infinite default)
If notouch is set, the trigger is only fired by other entities, not by touching.
NOTOUCH has been obsoleted by trigger_relay!
sounds
1)    secret
2)    beep beep
3)    large switch
4)
set "message" to text string
*/
// triggers.qc:131
void trigger_multiple ()
{
	QCPP_ENTERF(2644, 1);
	float t0, t1;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(self.sounds == 1)
	switch (qcpp_case(E(G->self)->sounds))
	{
	case 1:
		// precache_sound("misc/secret.wav");
		QBUILTIN(qb::precache_sound, QSTR(56845, "misc/secret.wav"));
		// self.noise = "misc/secret.wav";
		QSETI(G->self, fld::noise, 189814, QSTR(56845, "misc/secret.wav"));
		// else if(self.sounds == 2)
		break;
	case 2:
		// precache_sound("misc/talk.wav");
		QBUILTIN(qb::precache_sound, QSTR(54050, "misc/talk.wav"));
		// self.noise = "misc/talk.wav";
		QSETI(G->self, fld::noise, 189822, QSTR(54050, "misc/talk.wav"));
		// else if(self.sounds == 3)
		break;
	case 3:
		// precache_sound("misc/trigger1.wav");
		QBUILTIN(qb::precache_sound, QSTR(56846, "misc/trigger1.wav"));
		// self.noise = "misc/trigger1.wav";
		QSETI(G->self, fld::noise, 189830, QSTR(56846, "misc/trigger1.wav"));
		break;
	}
	// if((MG1_Campaign() || MG3_Campaign()) && (self.spawnflags & SPAWNFLAG_TRIGGER_FIRST))
	t0 = qc::MG1_Campaign();
	t1 = t0 != 0.0f;
	if (!QI(t1))
	{
		F(OFS_RETURN) = qc::MG3_Campaign();
	}
	t0 = t0 || F(OFS_RETURN);
	if (QI(t0))
	{
		t1 = (float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_);
	}
	if (t0 && t1)
	{
		// self.spawnflags = self.spawnflags - SPAWNFLAG_TRIGGER_FIRST;
		QSETF(G->self, fld::spawnflags, 189845, E(G->self)->spawnflags - G->VR_ATT_DAGGER_);
		// self.sounds = 0; // (its noise is precached: not again outside the spawn functions)
		QSETF(G->self, fld::sounds, 189847, 0.0f);
		// self.use = trigger_multiple;
		QSETI(G->self, fld::use, 189849, G->trigger_multiple);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(!self.wait)
	if (!QI(E(G->self)->wait))
	{
		// self.wait = 0.2;
		QSETF(G->self, fld::wait, 189854, 0.200000003f);
	}
	// self.use = multi_use;
	QSETI(G->self, fld::use, 189856, G->multi_use);
	// InitTrigger();
	qc::InitTrigger();
	// if(self.health)
	if (E(G->self)->health != 0.0f)
	{
		// if(self.spawnflags & SPAWNFLAG_NOTOUCH)
		if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			// objerror ("health and notouch don't make sense\n");
			QBUILTIN(qb::objerror, QSTR(56847, "health and notouch don't make sense\n"));
		}
		// self.max_health = self.health;
		t1 = QF(QCPP_ADDRESS(G->self, fld::max_health, 189869));
		QCPP_STOREP(QI(t1), QI(E(G->self)->health));
		// self.th_die = multi_killed;
		QSETI(G->self, fld::th_die, 189871, G->multi_killed);
		// self.takedamage = DAMAGE_YES;
		QSETF(G->self, fld::takedamage, 189873, G->TRUE_);
		// self.solid = SOLID_BBOX;
		QSETF(G->self, fld::solid, 189875, G->VR_ATT_DAGGER_);
		// setorigin(self, self.origin);    // make sure it links into the world
		QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
		// else
		// if(!(self.spawnflags & SPAWNFLAG_NOTOUCH))
	}
	else if (!QI((float)((int)E(G->self)->spawnflags & (int)G->TRUE_)))
	{
		// self.touch = multi_touch;
		QSETI(G->self, fld::touch, 189884, G->multi_touch);
	}
	// if(self.cnt == 0)
	if (E(G->self)->cnt == 0.0f)
	{
		// self.cnt = -1;
		QSETF(G->self, fld::cnt, 189889, -1.0f);
	}
	// if(VR_GameUtil_EnableHoneyExtensions())
	t0 = qc::VR_GameUtil_EnableHoneyExtensions() != 0.0f;
	if (QI(t0))
	{
		// if(self.target == "" && self.message != "" && self.wait != 2)
		t0 = QCPP_SEQ(E(G->self)->target, QSTR(53425, ""));
		if (QI(t0))
		{
			t1 = QCPP_SNE(E(G->self)->message, QSTR(53425, ""));
		}
		if ((t0 && t1) && E(G->self)->wait != 2.0f)
		{
			// self.wait = 2;
			QSETF(G->self, fld::wait, 189905, 2.0f);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

/*QUAKED trigger_once (.5 .5 .5) ? notouch
Variable sized trigger. Triggers once, then removes itself.  You must set the key "target" to the name of another object in the level that has a matching
"targetname".  If "health" is set, the trigger must be killed to activate.
If notouch is set, the trigger is only fired by other entities, not by touching.
if "killtarget" is set, any objects that have a matching "target" will be removed when the trigger is fired.
if "angle" is set, the trigger will only fire when someone is facing the direction of the angle.  Use "360" for an angle of 0.
sounds
1)    secret
2)    beep beep
3)    large switch
4)
set "message" to text string
*/
// triggers.qc:217
void trigger_once ()
{
	QCPP_ENTERF(2645, 3);
	// self.wait = -1;
	QSETF(G->self, fld::wait, 189908, -1.0f);
	// trigger_multiple();
	qc::trigger_multiple();
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED trigger_relay (.5 .5 .5) (-8 -8 -8) (8 8 8)
This fixed size trigger cannot be touched, it can only be fired by other events.  It can contain killtargets, targets, delays, and messages.
*/
// triggers.qc:228
void trigger_relay ()
{
	QCPP_ENTERF(2646, 1);
	float t0;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.use = SUB_UseTargets;
	QSETI(G->self, fld::use, 189916, G->SUB_UseTargets);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED trigger_secret (.5 .5 .5) ?
secret counter trigger
sounds
1)    secret
2)    beep beep
3)
4)
set "message" to text string
*/
// triggers.qc:246
void trigger_secret ()
{
	QCPP_ENTERF(2647, 1);
	float sk, t0;
	int secamb;
	glm::vec3 o;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// total_secrets += 1;
	G->total_secrets = G->total_secrets + 1.0f;
	// self.wait = -1;
	QSETF(G->self, fld::wait, 189924, -1.0f);
	// if(!self.message)
	if (QCPP_SNOT(E(G->self)->message))
	{
		// self.message = "You found a secret area!";
		QSETI(G->self, fld::message, 189929, QSTR(56848, "You found a secret area!"));
	}
	// if(!self.sounds)
	if (!QI(E(G->self)->sounds))
	{
		// self.sounds = 1;
		QSETF(G->self, fld::sounds, 189933, 1.0f);
	}
	// if(self.sounds == 1)
	if (E(G->self)->sounds == 1.0f)
	{
		// precache_sound("misc/secret.wav");
		QBUILTIN(qb::precache_sound, QSTR(56845, "misc/secret.wav"));
		// self.noise = "misc/secret.wav";
		QSETI(G->self, fld::noise, 189940, QSTR(56845, "misc/secret.wav"));
		// else if(self.sounds == 2)
	}
	else if (E(G->self)->sounds == 2.0f)
	{
		// precache_sound("misc/talk.wav");
		QBUILTIN(qb::precache_sound, QSTR(54050, "misc/talk.wav"));
		// self.noise = "misc/talk.wav";
		QSETI(G->self, fld::noise, 189948, QSTR(54050, "misc/talk.wav"));
	}
	// trigger_multiple();
	qc::trigger_multiple();
	// sk = cvar_hget(cvarh_skill); // Stupid hack because the skill global isn't set
	sk = qbi::cvar_hget(G->cvarh_skill);
	// if(sk == 0)
	if (sk == 0.0f)
	{
		// o = (self.mins + self.maxs) * 0.5;
		o = (E(G->self)->mins + E(G->self)->maxs) * 0.5f;
		// secamb = ambient_secret_spawn(o);
		secamb = qc::ambient_secret_spawn(o);
		// self.oldenemy = secamb;
		QSETI(G->self, fld::oldenemy, 189963, secamb);
	}
	// };
	QCPP_LEAVE(); return;
}

// triggers.qc:290
void counter_use ()
{
	QCPP_ENTERF(2648, 7);
	float t0;
	int t1;
	// self.count = self.count - 1;
	t1 = QCPP_ADDRESS(G->self, fld::count, 189968);
	QCPP_STOREP(t1, QI(E(G->self)->count - 1.0f));
	// if(self.count < 0)
	if (E(G->self)->count < 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.count != 0)
	if (E(G->self)->count != 0.0f)
	{
		// if(activator.classname == "player"
		t0 = QCPP_SEQ(E(G->activator)->classname, QSTR(53483, "player"));
		// && (self.spawnflags & SPAWNFLAG_NOMESSAGE) == 0)
		if (QI(t0))
		{
			t1 = QI((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) == 0.0f);
		}
		if (t0 && QF(t1))
		{
			// if(self.count >= 4)
			if (E(G->self)->count >= 4.0f)
			{
				// centerprint(activator, "There are more to go...");
				qc::centerprint(G->activator, QSTR(56849, "There are more to go..."));
				// return;
				QCPP_LEAVE(); return;
			}
			// else if(self.count == 3)
			if (E(G->self)->count == 3.0f)
			{
				// centerprint(activator, "Only 3 more to go...");
				qc::centerprint(G->activator, QSTR(56850, "Only 3 more to go..."));
				// return;
				QCPP_LEAVE(); return;
			}
			// else if(self.count == 2)
			if (E(G->self)->count == 2.0f)
			{
				// centerprint(activator, "Only 2 more to go...");
				qc::centerprint(G->activator, QSTR(56851, "Only 2 more to go..."));
				// return;
				QCPP_LEAVE(); return;
			}
			// centerprint(activator, "Only 1 more to go...");
			qc::centerprint(G->activator, QSTR(56852, "Only 1 more to go..."));
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(activator.classname == "player"
	t0 = QCPP_SEQ(E(G->activator)->classname, QSTR(53483, "player"));
	// && (self.spawnflags & SPAWNFLAG_NOMESSAGE) == 0)
	if (QI(t0))
	{
		t1 = QI((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) == 0.0f);
	}
	if (t0 && QF(t1))
	{
		// centerprint(activator, "Sequence completed!");
		qc::centerprint(G->activator, QSTR(56853, "Sequence completed!"));
	}
	// self.enemy = activator;
	QSETI(G->self, fld::enemy, 190021, G->activator);
	// multi_trigger();
	qc::multi_trigger();
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED trigger_counter (.5 .5 .5) ? nomessage
Acts as an intermediary for an action that takes multiple inputs.

If nomessage is not set, t will print "1 more.. " etc when triggered and "sequence complete" when finished.

After the counter has been triggered "count" times (default 2), it will fire all of it's targets and remove itself.
*/
// triggers.qc:327
void trigger_counter ()
{
	QCPP_ENTERF(2649, 1);
	float t0;
	// if(MG_WorldCampaign()) {
	t0 = qc::MG_WorldCampaign() != 0.0f;
	if (QI(t0))
	{
		// if(VR_SF_SpawnInhibited()) return;
		t0 = qc::VR_SF_SpawnInhibited() != 0.0f;
		if (QI(t0))
		{
			QCPP_LEAVE(); return;
		}
		// if(!self.count) self.count = 2;
		if (!QI(E(G->self)->count))
		{
			QSETF(G->self, fld::count, 190034, 2.0f);
		}
		// if(!self.wait) self.wait = self.count;
		if (!QI(E(G->self)->wait))
		{
			QSETF(G->self, fld::wait, 190039, E(G->self)->count);
		}
		// self.use = MG_counter_use;
		QSETI(G->self, fld::use, 190041, G->MG_counter_use);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.wait = -1;
	QSETF(G->self, fld::wait, 190044, -1.0f);
	// if(!self.count)
	if (!QI(E(G->self)->count))
	{
		// self.count = 2;
		QSETF(G->self, fld::count, 190048, 2.0f);
	}
	// self.use = counter_use;
	QSETI(G->self, fld::use, 190050, G->counter_use);
	// };
	QCPP_LEAVE(); return;
}

// triggers.qc:357
void play_teleport ()
{
	QCPP_ENTERF(2650, 1);
	float v;
	int t0;
	// v = random() * 5;
	v = qbi::random() * 5.0f;
	// if(v < 1)
	if (v < 1.0f)
	{
		// tmpstr = "misc/r_tele1.wav";
		t0 = QSTR(56854, "misc/r_tele1.wav");
		// else if(v < 2)
	}
	else if (v < 2.0f)
	{
		// tmpstr = "misc/r_tele2.wav";
		t0 = QSTR(56855, "misc/r_tele2.wav");
		// else if(v < 3)
	}
	else if (v < 3.0f)
	{
		// tmpstr = "misc/r_tele3.wav";
		t0 = QSTR(56856, "misc/r_tele3.wav");
		// else if(v < 4)
	}
	else if (v < 4.0f)
	{
		// tmpstr = "misc/r_tele4.wav";
		t0 = QSTR(53948, "misc/r_tele4.wav");
		// else
		// tmpstr = "misc/r_tele5.wav";
	}
	else
	{
		t0 = QSTR(56857, "misc/r_tele5.wav");
		// sound(self, CHAN_VOICE, tmpstr, 1, ATTN_NORM);
	}
	qc::sound(G->self, G->VR_ATT_DAGGER_, t0, 1.0f, G->TRUE_);
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
	QCPP_LEAVE(); return;
}

// triggers.qc:378
void spawn_tfog (glm::vec3 org)
{
	QCPP_ENTERF(2651, 1);
	int s;
	// s = spawn();
	s = QBUILTINI(qb::spawn);
	// s.origin = org;
	QSETV3(s, fld::origin, 190083, org);
	// s.nextthink = time + 0.2;
	QSETF(s, fld::nextthink, 190086, G->time + 0.200000003f);
	// s.think = play_teleport;
	QSETI(s, fld::think, 190088, G->play_teleport);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_TELEPORT);
	qc::WriteByte(G->cVR_OffHand, G->IID_WETSUIT_);
	// WriteVec3(MSG_BROADCAST, org);
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, org);
	// };
	QCPP_LEAVE(); return;
}

// triggers.qc:392
void tdeath_touch ()
{
	QCPP_ENTERF(2652, 3);
	// if(other == self.owner)
	if (G->other == E(G->self)->owner)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(other.classname == "player")
	if (QCPP_SEQ(E(G->other)->classname, QSTR(53483, "player")))
	{
		// if(other.invincible_finished > time)
		if (E(G->other)->invincible_finished > G->time)
		{
			// self.classname = "teledeath2";
			QSETI(G->self, fld::classname, 190110, QSTR(56630, "teledeath2"));
		}
		// if(self.owner.classname != "player")
		if (QI(QCPP_SNE(E(E(G->self)->owner)->classname, QSTR(53483, "player"))))
		{
			// T_Damage(self.owner, self, self, 50000);
			qc::T_Damage(QI(QF(E(G->self)->owner)), G->self, G->self, 50000.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// if(other.health > 0)
	}
	if (E(G->other)->health > 0.0f)
	{
		// T_Damage(other, self, self, 50000);
		qc::T_Damage(G->other, G->self, G->self, 50000.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// triggers.qc:421
void spawn_tdeath (glm::vec3 org, int death_owner)
{
	QCPP_ENTERF(2653, 1);
	int death;
	// death = spawn();
	death = QBUILTINI(qb::spawn);
	// death.classname = "teledeath";
	QSETI(death, fld::classname, 190133, QSTR(56628, "teledeath"));
	// death.movetype = MOVETYPE_NONE;
	QSETF(death, fld::movetype, 190135, 0.0f);
	// death.solid = SOLID_TRIGGER;
	QSETF(death, fld::solid, 190137, G->TRUE_);
	// death.angles = '0 0 0';
	QSETV3(death, fld::angles, 190139, glm::vec3(0.0f, 0.0f, 0.0f));
	// setsize(death, death_owner.mins - '1 1 1', death_owner.maxs + '1 1 1');
	QBUILTIN(qb::setsize, death, E(death_owner)->mins - glm::vec3(1.0f, 1.0f, 1.0f), E(death_owner)->maxs + glm::vec3(1.0f, 1.0f, 1.0f));
	// setorigin(death, org);
	QBUILTIN(qb::setorigin, death, org);
	// death.touch = tdeath_touch;
	QSETI(death, fld::touch, 190152, G->tdeath_touch);
	// death.nextthink = time + 0.2;
	QSETF(death, fld::nextthink, 190155, G->time + 0.200000003f);
	// death.think = SUB_Remove;
	QSETI(death, fld::think, 190157, G->SUB_Remove);
	// death.owner = death_owner;
	QSETI(death, fld::owner, 190159, death_owner);
	// force_retouch = 2;        // make sure even still objects get hit
	G->force_retouch = 2.0f;
	// };
	QCPP_LEAVE(); return;
}

// triggers.qc:442
float VR_TeleportTakes (int t, int who)
{
	QCPP_ENTERF(2654, 3);
	float t1 = F(80793); // (read before written on a path: the VM's slot)
	float ignoreName, ternary;
	int t0;
	// if(t.targetname != NULLSTR)
	if (QI(QCPP_SNE(E(t)->targetname, I(616))))
	{
		// float ignoreName = MG_WorldCampaign() ? (t.spawnflags & 4) : (t.spawnflags & IGNORE_TARGETNAME);
		t0 = QI(qc::MG_WorldCampaign() != 0.0f);
		if (t0)
		{
			ternary = (float)((int)E(t)->spawnflags & (int)4.0f);
		}
		else
		{
			ternary = (float)((int)E(t)->spawnflags & (int)G->FL_CLIENT_);
		}
		ignoreName = ternary;
		// if(!ignoreName && t.nextthink < time)
		t0 = QI(!ignoreName);
		if (t0)
		{
			t1 = E(t)->nextthink < G->time;
		}
		if (QF(t0) && t1)
		{
			// return FALSE;        // not fired yet
			return QRET(0.0f);
		}
		// return !(t.spawnflags & PLAYER_ONLY) || who.classname == "player";
	}
	t0 = QI(!(float)((int)E(t)->spawnflags & (int)G->TRUE_));
	if (!t0)
	{
		t1 = QCPP_SEQ(E(who)->classname, QSTR(53483, "player"));
	}
	return QRET(QF(t0) || t1);
}

// triggers.qc:455
void teleport_touch ()
{
	QCPP_ENTERF(2655, 3);
	float t1 = F(80793); // (read before written on a path: the VM's slot)
	float t0;
	int t;
	glm::vec3 org, teleportedFrom, v0;
	// if(!VR_TeleportTakes(self, other))
	t0 = qc::VR_TeleportTakes(G->self, G->other);
	if (!QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(other.health <= 0 || other.solid != SOLID_SLIDEBOX)
	if (E(G->other)->health <= 0.0f || E(G->other)->solid != G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(portal_handles(self, other))
	t0 = QBUILTINF(qb::portal_handles, G->self, G->other) != 0.0f;
	if (QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// SUB_UseTargets();
	qc::SUB_UseTargets();
	// spawn_tfog (other.origin);
	qc::spawn_tfog(E(G->other)->origin);
	// t = find(world, targetname, self.target);
	t = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
	// if(!t)
	if (!t)
	{
		// objerror ("couldn't find target");
		QBUILTIN(qb::objerror, QSTR(56858, "couldn't find target"));
	}
	// makevectors(t.mangle);
	QBUILTIN(qb::makevectors, E(t)->mangle);
	// org = t.origin + 32 * v_forward;
	org = E(t)->origin + (32.0f * G->v_forward);
	// spawn_tfog (org);
	qc::spawn_tfog(org);
	// spawn_tdeath(t.origin, other);
	qc::spawn_tdeath(E(t)->origin, G->other);
	// if(!other.health)
	if (!QI(E(G->other)->health))
	{
		// other.origin = t.origin;
		QSETV3(G->other, fld::origin, 190234, E(t)->origin);
		// other.velocity = (v_forward * other.velocity_x) + (v_forward * other.velocity_y);
		v0 = G->v_forward * E(G->other)->velocity.x;
		v0 = v0 + (G->v_forward * E(G->other)->velocity.y);
		QSETV3(G->other, fld::velocity, 190241, v0);
		// return;
		QCPP_LEAVE(); return;
	}
	// vector teleportedFrom = other.origin; // QVR
	teleportedFrom = E(G->other)->origin;
	// if(MG_WorldCampaign() && other.classname == "player")
	t0 = qc::MG_WorldCampaign();
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = QCPP_SEQ(E(G->other)->classname, QSTR(53483, "player"));
	}
	if (t0 && t1)
	{
		// other.fog_active_fog_trigger = world;
		QSETI(G->other, fld::fog_active_fog_trigger, 190253, G->world);
		// VR_Fog_PushFrom(other, t, 0);
		qc::VR_Fog_PushFrom(G->other, t, 0.0f);
	}
	// setorigin(other, t.origin);
	QBUILTIN(qb::setorigin, G->other, E(t)->origin);
	// other.angles = t.mangle;
	QSETV3(G->other, fld::angles, 190263, E(t)->mangle);
	// if(other.classname == "player")
	if (QCPP_SEQ(E(G->other)->classname, QSTR(53483, "player")))
	{
		// VR_Carry_Teleported(other, teleportedFrom); // QVR: what the hands carry comes along (vr_carry.qc)
		qc::VR_Carry_Teleported(G->other, teleportedFrom);
		// VR_Stealth_Teleported(other, self); // QVR: his trail goes through it (a hunter follows, vr_stealth.qc)
		qc::VR_Stealth_Teleported(G->other, G->self);
		// other.fixangle = 1;        // turn this way immediately
		QSETF(G->other, fld::fixangle, 190274, 1.0f);
		// other.teleport_time = time + 0.7;
		QSETF(G->other, fld::teleport_time, 190277, G->time + 0.699999988f);
		// if(other.flags & FL_ONGROUND)
		if ((float)((int)E(G->other)->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// other.flags = other.flags - FL_ONGROUND;
			QSETF(G->other, fld::flags, 190285, E(G->other)->flags - G->FL_ONGROUND_);
		}
		// other.velocity = v_forward * 300;
		QSETV3(G->other, fld::velocity, 190288, G->v_forward * 300.0f);
	}
	// other.flags = other.flags - (other.flags & FL_ONGROUND);
	t0 = E(G->other)->flags - (float)((int)E(G->other)->flags & (int)G->FL_ONGROUND_);
	QSETF(G->other, fld::flags, 190294, t0);
	// };
	QCPP_LEAVE(); return;
}

// triggers.qc:524
void VR_Portal_Crossed (glm::vec3 xFrom, float xReturning, float xYaw, float xFace, float xBack)
{
	QCPP_ENTERF(2656, 3);
	int who;
	// entity who = other;
	who = G->other;
	// activator = other;
	G->activator = G->other;
	// if(!xReturning) { SUB_UseTargets(); }
	if (!QI(xReturning))
	{
		qc::SUB_UseTargets();
	}
	// VR_Carry_Teleported(who, xFrom);
	qc::VR_Carry_Teleported(who, xFrom);
	// if(who.classname == "player" && !xReturning)
	if (QCPP_SEQ(E(who)->classname, QSTR(53483, "player")) && (!xReturning))
	{
		// VR_Stealth_Teleported(who, self);
		qc::VR_Stealth_Teleported(who, G->self);
	}
	// VR_Stealth_Crossed(who, xFrom, xYaw, xFace, xBack);
	qc::VR_Stealth_Crossed(who, xFrom, xYaw, xFace, xBack);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED info_teleport_destination (.5 .5 .5) (-8 -8 -8) (8 8 32)
This is the destination marker for a teleporter.  It should have a "targetname" field with the same value as a teleporter's "target" field.
*/
// triggers.qc:540
void info_teleport_destination ()
{
	QCPP_ENTERF(2657, 14);
	// self.mangle = self.angles;
	QSETV3(G->self, fld::mangle, 190320, E(G->self)->angles);
	// self.angles = '0 0 0';
	QSETV3(G->self, fld::angles, 190322, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.model = "";
	QSETI(G->self, fld::model, 190324, QSTR(53425, ""));
	// self.origin = self.origin + '0 0 27';
	QSETV3(G->self, fld::origin, 190328, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 27.0f));
	// if(!self.targetname)
	if (QCPP_SNOT(E(G->self)->targetname))
	{
		// objerror ("no targetname");
		QBUILTIN(qb::objerror, QSTR(56862, "no targetname"));
	}
	// };
	QCPP_LEAVE(); return;
}

// triggers.qc:551
void teleport_use ()
{
	QCPP_ENTERF(2658, 7);
	// self.nextthink = time + 0.2;
	QSETF(G->self, fld::nextthink, 190337, G->time + 0.200000003f);
	// force_retouch = 2;        // make sure even still objects get hit
	G->force_retouch = 2.0f;
	// self.think = SUB_Null;
	QSETI(G->self, fld::think, 190340, G->SUB_Null);
	// };
	QCPP_LEAVE(); return;
}

// triggers.qc:559
void MG3_teleport_activate ()
{
	QCPP_ENTERF(2659, 5);
	// self.use = teleport_use;
	QSETI(G->self, fld::use, 190343, G->teleport_use);
	// self.touch = teleport_touch;
	QSETI(G->self, fld::touch, 190345, G->teleport_touch);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED trigger_teleport (.5 .5 .5) ? PLAYER_ONLY SILENT CTF_ONLY
Any object touching this will be transported to the corresponding info_teleport_destination entity. You must set the "target" field, and create an object with a "targetname" field that matches.

If the trigger_teleport has a targetname, it will only teleport entities when it has been fired.
*/
// triggers.qc:570
void trigger_teleport ()
{
	QCPP_ENTERF(2660, 1);
	float t1 = F(80793); // (read before written on a path: the VM's slot)
	float t0;
	glm::vec3 o;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN)){
	if (!qc::VR_OtherFlags() && (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_HANDSTRACKED_))
	{
		// self.use = trigger_teleport;
		QSETI(G->self, fld::use, 190359, G->trigger_teleport);
		// self.spawnflags = (self.spawnflags & PLAYER_ONLY) | SILENT | IGNORE_TARGETNAME;
		QSETF(G->self, fld::spawnflags, 190365, (float)((int)(float)((int)(float)((int)E(G->self)->spawnflags & (int)G->TRUE_) | (int)G->VR_ATT_DAGGER_) | (int)G->FL_CLIENT_));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(!VR_OtherFlags() && (self.spawnflags & CTF_ONLY))
	if (!qc::VR_OtherFlags() && (float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))
	{
		// if(teamplay < TEAM_CTF || teamplay > TEAM_CTF_ALT)
		if ((G->teamplay < G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) || (G->teamplay > G->QVR_HS_RIGHT_HIP_HOLSTER_))
		{
			// remove(self);
			QBUILTIN(qb::remove, G->self);
			// return;
			QCPP_LEAVE(); return;
		}
		// InitTrigger();
	}
	qc::InitTrigger();
	// self.touch = teleport_touch;
	QSETI(G->self, fld::touch, 190383, G->teleport_touch);
	// if(!self.target)
	if (QCPP_SNOT(E(G->self)->target))
	{
		// objerror ("no target");
		QBUILTIN(qb::objerror, QSTR(56863, "no target"));
	}
	// self.use = teleport_use;
	QSETI(G->self, fld::use, 190390, G->teleport_use);
	// if(MG3_Campaign() && (self.spawnflags & 8) && self.targetname != NULLSTR)
	t0 = qc::MG3_Campaign();
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = (float)((int)E(G->self)->spawnflags & (int)8.0f);
	}
	if ((t0 && t1) && QCPP_SNE(E(G->self)->targetname, I(616)))
	{
		// self.use = MG3_teleport_activate;
		QSETI(G->self, fld::use, 190404, G->MG3_teleport_activate);
		// self.touch = SUB_Null;
		QSETI(G->self, fld::touch, 190406, G->SUB_Null);
	}
	// if(!(self.spawnflags & SILENT))
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_)))
	{
		// precache_sound("ambience/hum1.wav");
		QBUILTIN(qb::precache_sound, QSTR(56864, "ambience/hum1.wav"));
		// o = (self.mins + self.maxs)*0.5;
		o = (E(G->self)->mins + E(G->self)->maxs) * 0.5f;
		// ambientsound(o, "ambience/hum1.wav",0.5 , ATTN_STATIC);
		QBUILTIN(qb::ambientsound, o, QSTR(56864, "ambience/hum1.wav"), 0.5f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	// };
	QCPP_LEAVE(); return;
}

// triggers.qc:622
void trigger_skill_touch ()
{
	QCPP_ENTERF(2661, 3);
	// if(other.classname != "player")
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player"))))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// cvar_set ("skill", self.message);
	QBUILTIN(qb::cvar_set, QSTR(51107, "skill"), QF(E(G->self)->message));
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED trigger_setskill (.5 .5 .5) ?
sets skill level to the value of "message".
Only used on start map.
*/
// triggers.qc:634
void trigger_setskill ()
{
	QCPP_ENTERF(2662, 1);
	// InitTrigger();
	qc::InitTrigger();
	// self.touch = trigger_skill_touch;
	QSETI(G->self, fld::touch, 190432, G->trigger_skill_touch);
	// };
	QCPP_LEAVE(); return;
}

// triggers.qc:649
void trigger_onlyregistered_touch ()
{
	QCPP_ENTERF(2663, 3);
	int t0;
	// if(other.classname != "player")
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player"))))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.attack_finished > time)
	if (E(G->self)->attack_finished > G->time)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.attack_finished = time + 2;
	QSETF(G->self, fld::attack_finished, 190444, G->time + 2.0f);
	// if(cvar_hget(cvarh_registered))
	t0 = QI(qbi::cvar_hget(G->cvarh_registered) != 0.0f);
	if (t0)
	{
		// self.message = "";
		QSETI(G->self, fld::message, 190450, QSTR(53425, ""));
		// SUB_UseTargets();
		qc::SUB_UseTargets();
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// };
		QCPP_LEAVE(); return;
	}
	// if(self.message != "")
	if (QI(QCPP_SNE(E(G->self)->message, QSTR(53425, ""))))
	{
		// centerprint(other, self.message);
		qc::centerprint(G->other, QI(QF(E(G->self)->message)));
		// sound(other, CHAN_BODY, "misc/talk.wav", 1, ATTN_NORM);
		qc::sound(G->other, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(54050, "misc/talk.wav"), 1.0f, G->TRUE_);
	}
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED trigger_onlyregistered (.5 .5 .5) ?
Only fires if playing the registered version, otherwise prints the message
*/
// triggers.qc:676
void trigger_onlyregistered ()
{
	QCPP_ENTERF(2664, 2);
	// precache_sound("misc/talk.wav");
	QBUILTIN(qb::precache_sound, QSTR(54050, "misc/talk.wav"));
	// InitTrigger();
	qc::InitTrigger();
	// self.touch = trigger_onlyregistered_touch;
	QSETI(G->self, fld::touch, 190472, G->trigger_onlyregistered_touch);
	// };
	QCPP_LEAVE(); return;
}

// triggers.qc:687
void hurt_setdamage (int ent, float amount)
{
	QCPP_ENTERF(2665, 3);
	// ent.dmg = amount;
	QSETF(ent, fld::dmg, 190475, amount);
	// if(!amount)
	if (!QI(amount))
	{
		// ent.solid = SOLID_NOT;
		QSETF(ent, fld::solid, 190478, 0.0f);
		// else
		// ent.solid = SOLID_TRIGGER;
	}
	else
	{
		QSETF(ent, fld::solid, 190481, G->TRUE_);
		// ent.nextthink = -1;
	}
	QSETF(ent, fld::nextthink, 190483, -1.0f);
	// };
	QCPP_LEAVE(); return;
}

// triggers.qc:701
void hurt_on ()
{
	QCPP_ENTERF(2666, 6);
	// self.solid = SOLID_TRIGGER;
	QSETF(G->self, fld::solid, 190486, G->TRUE_);
	// self.nextthink = -1;
	QSETF(G->self, fld::nextthink, 190488, -1.0f);
	// force_retouch = 2;
	G->force_retouch = 2.0f;
	// };
	QCPP_LEAVE(); return;
}

// triggers.qc:710
void hurt_touch ()
{
	QCPP_ENTERF(2667, 3);
	// if(other.takedamage)
	if (E(G->other)->takedamage != 0.0f)
	{
		// self.solid = SOLID_NOT;
		QSETF(G->self, fld::solid, 190495, 0.0f);
		// T_Damage(other, self, self, self.dmg);
		qc::T_Damage(G->other, G->self, G->self, E(G->self)->dmg);
		// self.think = hurt_on;
		QSETI(G->self, fld::think, 190502, G->hurt_on);
		// self.nextthink = time + 1;
		QSETF(G->self, fld::nextthink, 190505, G->time + 1.0f);
		// if(self.cnt > 0)
		if (E(G->self)->cnt > 0.0f)
		{
			// self.cnt = self.cnt - 1;
			QSETF(G->self, fld::cnt, 190512, E(G->self)->cnt - 1.0f);
			// if(self.cnt == 0)
			if (E(G->self)->cnt == 0.0f)
			{
				// self.touch = SUB_Null;
				QSETI(G->self, fld::touch, 190517, G->SUB_Null);
				// self.nextthink = time + 0.1;
				QSETF(G->self, fld::nextthink, 190520, G->time + 0.100000001f);
				// self.think = SUB_Remove;
				QSETI(G->self, fld::think, 190522, G->SUB_Remove);
			}
			// return;
		}
	}
	QCPP_LEAVE(); return;
}

/*QUAKED trigger_hurt (.5 .5 .5) ?
Any object touching this will be hurt
set dmg to damage amount
defalt dmg = 5
"cnt" default infinite, how many times to trigger
*/
// triggers.qc:743
void trigger_hurt ()
{
	QCPP_ENTERF(2668, 1);
	// InitTrigger();
	qc::InitTrigger();
	// self.touch = hurt_touch;
	QSETI(G->self, fld::touch, 190526, G->hurt_touch);
	// if(!self.dmg)
	if (!QI(E(G->self)->dmg))
	{
		// self.dmg = 5;
		QSETF(G->self, fld::dmg, 190530, 5.0f);
	}
	// if(self.cnt == 0)
	if (E(G->self)->cnt == 0.0f)
	{
		// self.cnt = -1;
		QSETF(G->self, fld::cnt, 190535, -1.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// triggers.qc:762
void trigger_push_touch ()
{
	QCPP_ENTERF(2669, 3);
	glm::vec3 v0;
	// if(!(self.spawnflags & PUSH_ACTIVE))
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(other.classname == "grenade")
	if (QCPP_SEQ(E(G->other)->classname, QSTR(53559, "grenade")))
	{
		// other.velocity = self.speed * self.movedir * 10;
		v0 = (E(G->self)->speed * E(G->self)->movedir) * 10.0f;
		QSETV3(G->other, fld::velocity, 190549, v0);
		// else if(other.classname == "MiniGrenade")
	}
	else if (QCPP_SEQ(E(G->other)->classname, QSTR(55217, "MiniGrenade")))
	{
		// other.velocity = self.speed * self.movedir * 10;
		v0 = (E(G->self)->speed * E(G->self)->movedir) * 10.0f;
		QSETV3(G->other, fld::velocity, 190559, v0);
		// else if(other.classname == "MultiGrenade")
	}
	else if (QCPP_SEQ(E(G->other)->classname, QSTR(54666, "MultiGrenade")))
	{
		// other.velocity = self.speed * self.movedir * 10;
		v0 = (E(G->self)->speed * E(G->self)->movedir) * 10.0f;
		QSETV3(G->other, fld::velocity, 190569, v0);
		// else if(other.health > 0)
	}
	else if (E(G->other)->health > 0.0f)
	{
		// other.velocity = self.speed * self.movedir * 10;
		v0 = (E(G->self)->speed * E(G->self)->movedir) * 10.0f;
		QSETV3(G->other, fld::velocity, 190579, v0);
		// if(other.classname == "player")
		if (QCPP_SEQ(E(G->other)->classname, QSTR(53483, "player")))
		{
			// if(other.fly_sound < time)
			if (E(G->other)->fly_sound < G->time)
			{
				// other.fly_sound = time + 1.5;
				QSETF(G->other, fld::fly_sound, 190588, G->time + 1.5f);
				// sound(other, CHAN_AUTO, "ambience/windfly.wav", 1, ATTN_NORM);
				qc::sound(G->other, G->cVR_OffHand, QSTR(56865, "ambience/windfly.wav"), 1.0f, G->TRUE_);
			}
			// if(self.spawnflags & PUSH_ONCE)
		}
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
	}
	// };
	QCPP_LEAVE(); return;
}

// triggers.qc:790
void trigger_push_use ()
{
	QCPP_ENTERF(2670, 4);
	// if(self.spawnflags & PUSH_ACTIVE)
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - PUSH_ACTIVE;
		QSETF(G->self, fld::spawnflags, 190609, E(G->self)->spawnflags - G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// };
		QCPP_LEAVE(); return;
	}
	// self.spawnflags = self.spawnflags + PUSH_ACTIVE;
	QSETF(G->self, fld::spawnflags, 190614, E(G->self)->spawnflags + G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED trigger_push (.5 .5 .5) ? PUSH_ONCE PUSH_TOGL PUSH_ACTIVE
Pushes the player.

speed: velocity of push. (default 1000)
*/
// triggers.qc:804
void trigger_push ()
{
	QCPP_ENTERF(2671, 4);
	// if(self.spawnflags & PUSH_TOGL)
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.use = trigger_push_use;
		QSETI(G->self, fld::use, 190621, G->trigger_push_use);
		// else
		// self.spawnflags = self.spawnflags + PUSH_ACTIVE;
	}
	else
	{
		QSETF(G->self, fld::spawnflags, 190626, E(G->self)->spawnflags + G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// InitTrigger();
	}
	qc::InitTrigger();
	// precache_sound("ambience/windfly.wav");
	QBUILTIN(qb::precache_sound, QSTR(56865, "ambience/windfly.wav"));
	// self.touch = trigger_push_touch;
	QSETI(G->self, fld::touch, 190631, G->trigger_push_touch);
	// if(!self.speed)
	if (!QI(E(G->self)->speed))
	{
		// self.speed = 1000;
		QSETF(G->self, fld::speed, 190635, 1000.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// triggers.qc:825
void trigger_monsterjump_touch ()
{
	QCPP_ENTERF(2672, 4);
	float t0;
	int t1 = I(80793); // (read before written on a path: the VM's slot)
	// if((other.flags & (FL_MONSTER | FL_FLY | FL_SWIM)) != FL_MONSTER)
	if ((float)((int)E(G->other)->flags & (int)35.0f) != G->FL_MONSTER_)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.message != "" && other.classname != self.message)
	t0 = QCPP_SNE(E(G->self)->message, QSTR(53425, ""));
	if (QI(t0))
	{
		t1 = QI(QCPP_SNE(E(G->other)->classname, E(G->self)->message));
	}
	if (t0 && QF(t1))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// other.velocity_x = self.movedir_x * self.speed;
	t0 = E(G->self)->movedir.x * E(G->self)->speed;
	QSETF(G->other, fld::velocity, 190655, t0);
	// other.velocity_y = self.movedir_y * self.speed;
	t0 = E(G->self)->movedir.y * E(G->self)->speed;
	QSETF(G->other, fld::velocity_y, 190660, t0);
	// if(!(other.flags & FL_ONGROUND)){
	if (!QI((float)((int)E(G->other)->flags & (int)G->FL_ONGROUND_)))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// other.flags = other.flags - FL_ONGROUND;
	QSETF(G->other, fld::flags, 190668, E(G->other)->flags - G->FL_ONGROUND_);
	// other.velocity_z = self.height;
	QSETF(G->other, fld::velocity_z, 190671, E(G->self)->height);
	// if(self.spawnflags & PUSH_ONCE){
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// if(self.delay){
		if (E(G->self)->delay != 0.0f)
		{
			// SUB_DoLater(SUB_Remove, self.delay);
			qc::SUB_DoLater(G->SUB_Remove, E(G->self)->delay);
			// }else{
			// SUB_Remove();
		}
		else
		{
			qc::SUB_Remove();
			// if(self.cnt>0)
		}
	}
	if (E(G->self)->cnt > 0.0f)
	{
		// self.cnt = self.cnt - 1;
		QSETF(G->self, fld::cnt, 190690, E(G->self)->cnt - 1.0f);
		// if(self.cnt == 0)
		if (E(G->self)->cnt == 0.0f)
		{
			// self.touch = SUB_Null;
			QSETI(G->self, fld::touch, 190695, G->SUB_Null);
			// self.nextthink = time + 0.1;
			QSETF(G->self, fld::nextthink, 190698, G->time + 0.100000001f);
			// self.think = SUB_Remove;
			QSETI(G->self, fld::think, 190700, G->SUB_Remove);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

/*QUAKED trigger_monsterjump (.5 .5 .5) ?
Walking monsters that touch this will jump in the direction of the trigger's angle
"speed" default to 200, the speed thrown forward
"height" default to 200, the speed thrown upwards
"cnt" default infinite, how many times to trigger
*/
// triggers.qc:876
void trigger_monsterjump ()
{
	QCPP_ENTERF(2673, 2);
	// if(!self.speed)
	if (!QI(E(G->self)->speed))
	{
		// self.speed = 200;
		QSETF(G->self, fld::speed, 190705, 200.0f);
	}
	// if(!self.height)
	if (!QI(E(G->self)->height))
	{
		// self.height = 200;
		QSETF(G->self, fld::height, 190709, 200.0f);
	}
	// if(self.angles == '0 0 0')
	if (qveq(E(G->self)->angles, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// self.angles = '0 360 0';
		QSETV3(G->self, fld::angles, 190714, glm::vec3(0.0f, 360.0f, 0.0f));
	}
	// if(self.cnt == 0)
	if (E(G->self)->cnt == 0.0f)
	{
		// self.cnt = -1;
		QSETF(G->self, fld::cnt, 190719, -1.0f);
	}
	// InitTrigger();
	qc::InitTrigger();
	// self.touch = trigger_monsterjump_touch;
	QSETI(G->self, fld::touch, 190722, G->trigger_monsterjump_touch);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void trigger_reactivate ()
{
	float *const qg = qcvm->globals;
	qc::trigger_reactivate ();
	QCPP_DONEG();
}
void multi_wait ()
{
	float *const qg = qcvm->globals;
	qc::multi_wait ();
	QCPP_DONEG();
}
void multi_trigger ()
{
	float *const qg = qcvm->globals;
	qc::multi_trigger ();
	QCPP_DONEG();
}
void multi_killed ()
{
	float *const qg = qcvm->globals;
	qc::multi_killed ();
	QCPP_DONEG();
}
void multi_use ()
{
	float *const qg = qcvm->globals;
	qc::multi_use ();
	QCPP_DONEG();
}
void multi_touch ()
{
	float *const qg = qcvm->globals;
	qc::multi_touch ();
	QCPP_DONEG();
}
void trigger_multiple ()
{
	float *const qg = qcvm->globals;
	qc::trigger_multiple ();
	QCPP_DONEG();
}
void trigger_once ()
{
	float *const qg = qcvm->globals;
	qc::trigger_once ();
	QCPP_DONEG();
}
void trigger_relay ()
{
	float *const qg = qcvm->globals;
	qc::trigger_relay ();
	QCPP_DONEG();
}
void trigger_secret ()
{
	float *const qg = qcvm->globals;
	qc::trigger_secret ();
	QCPP_DONEG();
}
void counter_use ()
{
	float *const qg = qcvm->globals;
	qc::counter_use ();
	QCPP_DONEG();
}
void trigger_counter ()
{
	float *const qg = qcvm->globals;
	qc::trigger_counter ();
	QCPP_DONEG();
}
void play_teleport ()
{
	float *const qg = qcvm->globals;
	qc::play_teleport ();
	QCPP_DONEG();
}
void spawn_tfog ()
{
	float *const qg = qcvm->globals;
	qc::spawn_tfog (QV(OFS_PARM0));
	QCPP_DONEG();
}
void tdeath_touch ()
{
	float *const qg = qcvm->globals;
	qc::tdeath_touch ();
	QCPP_DONEG();
}
void spawn_tdeath ()
{
	float *const qg = qcvm->globals;
	qc::spawn_tdeath (QV(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_TeleportTakes ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_TeleportTakes (I(OFS_PARM0), I(OFS_PARM1));
}
void teleport_touch ()
{
	float *const qg = qcvm->globals;
	qc::teleport_touch ();
	QCPP_DONEG();
}
void VR_Portal_Crossed ()
{
	float *const qg = qcvm->globals;
	qc::VR_Portal_Crossed (QV(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
	QCPP_DONEG();
}
void info_teleport_destination ()
{
	float *const qg = qcvm->globals;
	qc::info_teleport_destination ();
	QCPP_DONEG();
}
void teleport_use ()
{
	float *const qg = qcvm->globals;
	qc::teleport_use ();
	QCPP_DONEG();
}
void MG3_teleport_activate ()
{
	float *const qg = qcvm->globals;
	qc::MG3_teleport_activate ();
	QCPP_DONEG();
}
void trigger_teleport ()
{
	float *const qg = qcvm->globals;
	qc::trigger_teleport ();
	QCPP_DONEG();
}
void trigger_skill_touch ()
{
	float *const qg = qcvm->globals;
	qc::trigger_skill_touch ();
	QCPP_DONEG();
}
void trigger_setskill ()
{
	float *const qg = qcvm->globals;
	qc::trigger_setskill ();
	QCPP_DONEG();
}
void trigger_onlyregistered_touch ()
{
	float *const qg = qcvm->globals;
	qc::trigger_onlyregistered_touch ();
	QCPP_DONEG();
}
void trigger_onlyregistered ()
{
	float *const qg = qcvm->globals;
	qc::trigger_onlyregistered ();
	QCPP_DONEG();
}
void hurt_setdamage ()
{
	float *const qg = qcvm->globals;
	qc::hurt_setdamage (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void hurt_on ()
{
	float *const qg = qcvm->globals;
	qc::hurt_on ();
	QCPP_DONEG();
}
void hurt_touch ()
{
	float *const qg = qcvm->globals;
	qc::hurt_touch ();
	QCPP_DONEG();
}
void trigger_hurt ()
{
	float *const qg = qcvm->globals;
	qc::trigger_hurt ();
	QCPP_DONEG();
}
void trigger_push_touch ()
{
	float *const qg = qcvm->globals;
	qc::trigger_push_touch ();
	QCPP_DONEG();
}
void trigger_push_use ()
{
	float *const qg = qcvm->globals;
	qc::trigger_push_use ();
	QCPP_DONEG();
}
void trigger_push ()
{
	float *const qg = qcvm->globals;
	qc::trigger_push ();
	QCPP_DONEG();
}
void trigger_monsterjump_touch ()
{
	float *const qg = qcvm->globals;
	qc::trigger_monsterjump_touch ();
	QCPP_DONEG();
}
void trigger_monsterjump ()
{
	float *const qg = qcvm->globals;
	qc::trigger_monsterjump ();
	QCPP_DONEG();
}
} // namespace qct
