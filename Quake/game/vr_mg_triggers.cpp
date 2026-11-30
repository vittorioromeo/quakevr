// vr_mg_triggers.cpp -- the game code of QuakeC's vr_mg_triggers.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_mg.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/vr_mg3.h"
#include "decls/weapons.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int targetname = 91;
constexpr int count = 527;
constexpr int enemy = 75;
constexpr int nextthink = 46;
constexpr int delay = 512;
constexpr int think = 44;
constexpr int wait = 511;
constexpr int cnt = 519;
constexpr int use = 43;
constexpr int spawnflags = 89;
constexpr int target = 90;
constexpr int MG_storednextthink = 1984;
constexpr int noise = 101;
constexpr int noise1 = 102;
constexpr int dmg = 518;
constexpr int style = 461;
constexpr int volume = 540;
constexpr int alpha = 662;
constexpr int state = 529;
constexpr int MG_storedthink = 1985;
constexpr int MG_is_frozen = 1986;
constexpr int attack_finished = 475;
constexpr int items = 58;
constexpr int worldtype = 458;
constexpr int noise3 = 104;
constexpr int noise4 = 514;
} // namespace fld
namespace qb
{
constexpr int find = 17;
constexpr int remove = 14;
constexpr int objerror = 10;
constexpr int nextent = 41;
constexpr int haptic = 71;
constexpr int precache_sound = 18;
constexpr int dprint = 22;
constexpr int traceline = 15;
constexpr int spawn = 13;
constexpr int WriteVec3 = 273;
} // namespace qb
} // namespace

namespace qc
{

// vr_mg_triggers.qc:22
float MG_TriggerGuard ()
{
	QCPP_ENTERF(1784, 1);
	float t0;
	// if(!MG_WorldGuard()) return FALSE;
	t0 = qc::MG_WorldGuard();
	if (!QI(t0))
	{
		return QRET(0.0f);
	}
	// return !VR_SF_SpawnInhibited();
	t0 = !qc::VR_SF_SpawnInhibited();
	return QRET(t0);
}

// vr_mg_triggers.qc:26
float MG_MessageAll (int e)
{
	QCPP_ENTERF(1785, 1);
	float ternary, t0;
	// if(!MG_WorldCampaign()) return FALSE;
	t0 = qc::MG_WorldCampaign();
	if (!QI(t0))
	{
		return QRET(0.0f);
	}
	// return MG3_Campaign() ? (e.spawnflags & 8388608) : (e.spawnflags & 2097152);
	t0 = qc::MG3_Campaign() != 0.0f;
	if (QI(t0))
	{
		ternary = (float)((int)E(e)->spawnflags & (int)8388608.0f);
		return QRET(ternary);
	}
	ternary = (float)((int)E(e)->spawnflags & (int)2097152.0f);
	return QRET(ternary);
}

// vr_mg_triggers.qc:30
void MG_PrintAll (int text)
{
	QCPP_ENTERF(1786, 4);
	int p;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// while(p) { centerprint(p, text); p = VR_NextPlayer(p); }
	for (;;)
	{
		QCPP_LOOP(1);
		if (!p) break;
		qc::centerprint(p, text);
		p = QBUILTINI(qb::find, p, fld::classname, QSTR(53483, "player"));
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_mg_triggers.qc:34
float MG_CountTargets (int e)
{
	QCPP_ENTERF(1787, 5);
	float count;
	int t;
	// float count = 0;
	count = 0.0f;
	// entity t = find(world, targetname, e.target);
	t = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(e)->target));
	// while(t) { if(t.classname != "DelayedUse") count++; t = find(t, targetname, e.target); }
	for (;;)
	{
		QCPP_LOOP(1);
		if (!t) break;
		if (QI(QCPP_SNE(E(t)->classname, QSTR(54049, "DelayedUse"))))
		{
			count = count + 1.0f;
		}
		t = QBUILTINI(qb::find, t, fld::targetname, QF(E(e)->target));
	}
	// return count;
	return QRET(count);
}

// vr_mg_triggers.qc:40
void MG_CounterMessage (float count)
{
	QCPP_ENTERF(1788, 3);
	float t1 = F(80529); // (read before written on a path: the VM's slot)
	int t0;
	// if((activator.classname != "player" && !MG_MessageAll(self)) || (self.spawnflags & 1)) return;
	t0 = QI(QCPP_SNE(E(G->activator)->classname, QSTR(53483, "player")));
	if (t0)
	{
		t1 = !qc::MG_MessageAll(G->self);
	}
	t0 = QI(QF(t0) && t1);
	if (!t0)
	{
		t1 = (float)((int)E(G->self)->spawnflags & (int)1.0f);
	}
	if (QF(t0) || t1)
	{
		QCPP_LEAVE(); return;
	}
	// if(count >= 4) MG_PrintAll("$qc_more_go");
	if (count >= 4.0f)
	{
		qc::MG_PrintAll(QSTR(55488, "$qc_more_go"));
		// };
		QCPP_LEAVE(); return;
	}
	// else if(count == 3) MG_PrintAll("$qc_three_more");
	if (count == 3.0f)
	{
		qc::MG_PrintAll(QSTR(55489, "$qc_three_more"));
		// };
		QCPP_LEAVE(); return;
	}
	// else if(count == 2) MG_PrintAll("$qc_two_more");
	if (count == 2.0f)
	{
		qc::MG_PrintAll(QSTR(55490, "$qc_two_more"));
		// };
		QCPP_LEAVE(); return;
	}
	// else if(count == 1) MG_PrintAll("$qc_one_more");
	if (count == 1.0f)
	{
		qc::MG_PrintAll(QSTR(55491, "$qc_one_more"));
		// };
		QCPP_LEAVE(); return;
	}
	// else MG_PrintAll("$qc_sequence_completed");
	qc::MG_PrintAll(QSTR(55492, "$qc_sequence_completed"));
	// };
	QCPP_LEAVE(); return;
}

// vr_mg_triggers.qc:48
void MG_counter_use ()
{
	QCPP_ENTERF(1789, 7);
	// self.count--;
	QSETF(G->self, fld::count, 150524, E(G->self)->count + -1.0f);
	// if(self.count < 0) return;
	if (E(G->self)->count < 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// MG_CounterMessage(self.count);
	qc::MG_CounterMessage(E(G->self)->count);
	// if(self.count) return;
	if (E(G->self)->count != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.enemy = activator;
	QSETI(G->self, fld::enemy, 150536, G->activator);
	// if(self.spawnflags & 2) self.count = self.wait;
	if ((float)((int)E(G->self)->spawnflags & (int)2.0f) != 0.0f)
	{
		QSETF(G->self, fld::count, 150543, E(G->self)->wait);
	}
	// multi_trigger();
	qc::multi_trigger();
	// };
	QCPP_LEAVE(); return;
}

// vr_mg_triggers.qc:57
void MG_counter_timed_think ()
{
	QCPP_ENTERF(1790, 4);
	// void() MG_counter_timed_think = { self.count = self.cnt; };
	QSETF(G->self, fld::count, 150548, E(G->self)->cnt);
	QCPP_LEAVE(); return;
}

// vr_mg_triggers.qc:58
void MG_counter_timed_use ()
{
	QCPP_ENTERF(1791, 7);
	// self.count--;
	QSETF(G->self, fld::count, 150553, E(G->self)->count + -1.0f);
	// if(self.count < 0) return;
	if (E(G->self)->count < 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + self.delay;
	QSETF(G->self, fld::nextthink, 150561, G->time + E(G->self)->delay);
	// MG_CounterMessage(self.count);
	qc::MG_CounterMessage(E(G->self)->count);
	// if(self.count) return;
	if (E(G->self)->count != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.enemy = activator;
	QSETI(G->self, fld::enemy, 150569, G->activator);
	// self.delay = 0;
	QSETF(G->self, fld::delay, 150571, 0.0f);
	// self.nextthink = -1;
	QSETF(G->self, fld::nextthink, 150573, -1.0f);
	// self.think = SUB_Null;
	QSETI(G->self, fld::think, 150575, G->SUB_Null);
	// multi_trigger();
	qc::multi_trigger();
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED trigger_counter_timed (.5 .5 .5) (-8 -8 -8) (8 8 8) nomessage
Authored timed sequence. Count defaults to 2, delay is the inactivity timeout (default 2 seconds); completion fires targets immediately once.
*/
// vr_mg_triggers.qc:74
void trigger_counter_timed ()
{
	QCPP_ENTERF(1792, 1);
	float t0;
	// if(!MG_TriggerGuard()) return;
	t0 = qc::MG_TriggerGuard();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.wait = -1;
	QSETF(G->self, fld::wait, 150585, -1.0f);
	// if(!self.count) self.count = 2;
	if (!QI(E(G->self)->count))
	{
		QSETF(G->self, fld::count, 150589, 2.0f);
	}
	// if(!self.delay) self.delay = 2;
	if (!QI(E(G->self)->delay))
	{
		QSETF(G->self, fld::delay, 150593, 2.0f);
	}
	// self.cnt = self.count;
	QSETF(G->self, fld::cnt, 150596, E(G->self)->count);
	// self.use = MG_counter_timed_use;
	QSETI(G->self, fld::use, 150598, G->MG_counter_timed_use);
	// self.think = MG_counter_timed_think;
	QSETI(G->self, fld::think, 150600, G->MG_counter_timed_think);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg_triggers.qc:83
void MG_repeater_think ()
{
	QCPP_ENTERF(1793, 2);
	float t0, t1;
	// activator = self.enemy;
	G->activator = E(G->self)->enemy;
	// SUB_UseTargets();
	qc::SUB_UseTargets();
	// self.nextthink = time + self.wait + self.pausetime * random();
	t0 = G->time + E(G->self)->wait;
	t1 = E(G->self)->pausetime;
	t1 = t1 * qbi::random();
	t0 = t0 + t1;
	QSETF(G->self, fld::nextthink, 150611, t0);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg_triggers.qc:88
void MG_repeater_use ()
{
	QCPP_ENTERF(1794, 4);
	float t0;
	int t1;
	// if(self.spawnflags & 1) {
	if ((float)((int)E(G->self)->spawnflags & (int)1.0f) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - 1;
		QSETF(G->self, fld::spawnflags, 150620, E(G->self)->spawnflags - 1.0f);
		// self.nextthink = 0; self.think = SUB_Null;
		QSETF(G->self, fld::nextthink, 150622, 0.0f);
		QSETI(G->self, fld::think, 150624, G->SUB_Null);
		// };
		QCPP_LEAVE(); return;
	}
	// self.spawnflags = self.spawnflags | 1;
	QSETF(G->self, fld::spawnflags, 150629, (float)((int)E(G->self)->spawnflags | (int)1.0f));
	// self.enemy = activator;
	QSETI(G->self, fld::enemy, 150631, G->activator);
	// self.nextthink = time + self.wait + self.pausetime * random();
	t0 = G->time + E(G->self)->wait;
	t1 = QI(E(G->self)->pausetime);
	t1 = QI(QF(t1) * qbi::random());
	t0 = t0 + QF(t1);
	QSETF(G->self, fld::nextthink, 150639, t0);
	// self.think = MG_repeater_think;
	QSETI(G->self, fld::think, 150641, G->MG_repeater_think);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED trigger_repeater (.5 .5 .5) (-8 -8 -8) (8 8 8) start_on
Toggle target repeater. Wait defaults to 1 second; pausetime adds random interval jitter. Start-on schedules its first activation after that interval.
*/
// vr_mg_triggers.qc:102
void trigger_repeater ()
{
	QCPP_ENTERF(1795, 1);
	float t0, t1;
	// if(!MG_TriggerGuard()) return;
	t0 = qc::MG_TriggerGuard();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(!self.wait) self.wait = 1;
	if (!QI(E(G->self)->wait))
	{
		QSETF(G->self, fld::wait, 150650, 1.0f);
	}
	// self.use = MG_repeater_use;
	QSETI(G->self, fld::use, 150652, G->MG_repeater_use);
	// if(self.spawnflags & 1) {
	if ((float)((int)E(G->self)->spawnflags & (int)1.0f) != 0.0f)
	{
		// self.nextthink = time + self.wait + self.pausetime * random();
		t0 = G->time + E(G->self)->wait;
		t1 = E(G->self)->pausetime;
		t1 = t1 * qbi::random();
		t0 = t0 + t1;
		QSETF(G->self, fld::nextthink, 150664, t0);
		// self.think = MG_repeater_think;
		QSETI(G->self, fld::think, 150666, G->MG_repeater_think);
		// };
		QCPP_LEAVE(); return;
	}
	// } else { self.nextthink = 0; self.think = SUB_Null; }
	QSETF(G->self, fld::nextthink, 150669, 0.0f);
	QSETI(G->self, fld::think, 150671, G->SUB_Null);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg_triggers.qc:111
void MG_changetarget_use ()
{
	QCPP_ENTERF(1796, 4);
	int e;
	// entity e = find(world, targetname, self.target);
	e = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
	// while(e) { e.target = self.killtarget; e = find(e, targetname, self.target); }
	for (;;)
	{
		QCPP_LOOP(1);
		if (!e) break;
		QSETI(e, fld::target, 150681, E(G->self)->killtarget);
		e = QBUILTINI(qb::find, e, fld::targetname, QF(E(G->self)->target));
	}
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED trigger_changetarget (.5 .5 .5) (-8 -8 -8) (8 8 8)
Rewrite the target field of all entities named target to killtarget. Does not destroy those entities.
*/
// vr_mg_triggers.qc:118
void trigger_changetarget ()
{
	QCPP_ENTERF(1797, 1);
	float t0;
	// if(!MG_TriggerGuard()) return;
	t0 = qc::MG_TriggerGuard();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(!self.target) objerror("Missing target.");
	if (QCPP_SNOT(E(G->self)->target))
	{
		QBUILTIN(qb::objerror, QSTR(55493, "Missing target."));
	}
	// if(!self.killtarget) objerror("Missing target to change to.");
	if (QCPP_SNOT(E(G->self)->killtarget))
	{
		QBUILTIN(qb::objerror, QSTR(55494, "Missing target to change to."));
	}
	// self.use = MG_changetarget_use;
	QSETI(G->self, fld::use, 150704, G->MG_changetarget_use);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg_triggers.qc:124
void MG_cleanup_corpses_use ()
{
	QCPP_ENTERF(1798, 2);
	float t0, t1;
	int e, n;
	// entity e = nextent(world);
	e = QBUILTINI(qb::nextent, G->world);
	// while(e) {
	for (;;)
	{
		QCPP_LOOP(1);
		if (!e) break;
		// entity n = nextent(e);
		n = QBUILTINI(qb::nextent, e);
		// if((e.flags & FL_MONSTER) && e.health <= 0) remove(e);
		t0 = (float)((int)E(e)->flags & (int)G->FL_MONSTER_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = E(e)->health <= 0.0f;
		}
		if (t0 && t1)
		{
			QBUILTIN(qb::remove, e);
		}
		// e = n;
		e = n;
	}
	// }
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED trigger_cleanup_corpses (.5 .5 .5) (-8 -8 -8) (8 8 8)
Cooperative-only one-shot cleanup of dead monsters, including native ragdoll bodies; living monsters and players remain.
*/
// vr_mg_triggers.qc:136
void trigger_cleanup_corpses ()
{
	QCPP_ENTERF(1799, 1);
	float t0;
	// if(!MG_TriggerGuard()) return;
	t0 = qc::MG_TriggerGuard();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(!coop) { remove(self); return; }
	if (!QI(G->coop))
	{
		QBUILTIN(qb::remove, G->self);
		QCPP_LEAVE(); return;
	}
	// self.use = MG_cleanup_corpses_use;
	QSETI(G->self, fld::use, 150737, G->MG_cleanup_corpses_use);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg_triggers.qc:151
void MG_T_Shake ()
{
	QCPP_ENTERF(1800, 5);
	float starttime, hit, intensity;
	int t, shaker;
	// starttime = self.MG_storednextthink - self.wait;
	starttime = E(G->self)->MG_storednextthink - E(G->self)->wait;
	// if (intermission_running)
	if (G->intermission_running != 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if (time > self.MG_storednextthink)
	if (G->time > E(G->self)->MG_storednextthink)
	{
		// if (!(self.spawnflags & MG_SILENT_SHAKE))
		if (!QI((float)((int)E(G->self)->spawnflags & (int)G->TRUE_)))
		{
			// sound (self, CHAN_VOICE, self.noise1, 1, ATTN_NORM);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), 1.0f, G->TRUE_);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if (time < self.delay)
	if (G->time < E(G->self)->delay)
	{
		// hit = (time - starttime) / (self.wait/3);
		hit = (G->time - starttime) / (E(G->self)->wait / 3.0f);
		// else
		// hit = 1;
	}
	else
	{
		hit = 1.0f;
		// hit = self.dmg * hit;
	}
	hit = E(G->self)->dmg * hit;
	// t = VR_Player();
	t = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// while (t)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!t) break;
		// if(t.ishuman) {
		if (E(t)->ishuman != 0.0f)
		{
			// entity shaker = self;
			shaker = G->self;
			// self = t;
			G->self = t;
			// float intensity = min(1, max(0, hit / 10));
			intensity = qbi::min_(1.0f, qbi::max_(0.0f, hit / 10.0f));
			// haptic(cVR_MainHand, 0, 0.055, 35, intensity);
			QBUILTIN(qb::haptic, G->TRUE_, 0.0f, 0.0549999997f, 35.0f, intensity);
			// haptic(cVR_OffHand, 0, 0.055, 35, intensity);
			QBUILTIN(qb::haptic, G->cVR_OffHand, 0.0f, 0.0549999997f, 35.0f, intensity);
			// self = shaker;
			G->self = shaker;
		}
		// t = VR_NextPlayer(t);
		t = QBUILTINI(qb::find, t, fld::classname, QSTR(53483, "player"));
	}
	// }
	// self.nextthink = time + 0.05;
	QSETF(G->self, fld::nextthink, 150809, G->time + 0.0500000007f);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg_triggers.qc:206
void MG_screenshake_use ()
{
	QCPP_ENTERF(1801, 12);
	// self.MG_storednextthink = time + self.wait; // when to end
	QSETF(G->self, fld::MG_storednextthink, 150814, G->time + E(G->self)->wait);
	// self.delay = time + (self.wait / 3); // how long to ramp up
	QSETF(G->self, fld::delay, 150819, G->time + (E(G->self)->wait / 3.0f));
	// if (!(self.spawnflags & MG_SILENT_SHAKE))
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->TRUE_)))
	{
		// sound (self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	}
	// self.think = MG_T_Shake;
	QSETI(G->self, fld::think, 150830, G->MG_T_Shake);
	// self.nextthink = time + 0.05;
	QSETF(G->self, fld::nextthink, 150833, G->time + 0.0500000007f);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED trigger_screenshake

wait is duration of the shake
dmg is the intensity of the shake
*/
// vr_mg_triggers.qc:223
void trigger_screenshake ()
{
	QCPP_ENTERF(1802, 1);
	float t0;
	// if (!MG_TriggerGuard()) return;
	t0 = qc::MG_TriggerGuard();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (!(self.spawnflags & MG_SILENT_SHAKE))
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->TRUE_)))
	{
		// self.noise = "misc/quake.wav";
		QSETI(G->self, fld::noise, 150843, QSTR(55496, "misc/quake.wav"));
		// self.noise1 = "misc/quakeend.wav";
		QSETI(G->self, fld::noise1, 150845, QSTR(55497, "misc/quakeend.wav"));
		// precache_sound(self.noise);
		QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
		// precache_sound(self.noise1);
		QBUILTIN(qb::precache_sound, QF(E(G->self)->noise1));
	}
	// if (!self.wait) // no duration!
	if (!QI(E(G->self)->wait))
	{
		// self.wait = 2;
		QSETF(G->self, fld::wait, 150853, 2.0f);
	}
	// if (!self.dmg) // no intensity!
	if (!QI(E(G->self)->dmg))
	{
		// self.dmg = 3;
		QSETF(G->self, fld::dmg, 150857, 3.0f);
	}
	// self.use = MG_screenshake_use;
	QSETI(G->self, fld::use, 150859, G->MG_screenshake_use);
	// }
	QCPP_LEAVE(); return;
}

// vr_mg_triggers.qc:250
void MG_trigger_sound_play ()
{
	QCPP_ENTERF(1803, 3);
	// if (!self.noise)
	if (QCPP_SNOT(E(G->self)->noise))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED trigger_sound
*/
// vr_mg_triggers.qc:259
void trigger_sound ()
{
	QCPP_ENTERF(1804, 1);
	float t0;
	// if (!MG_TriggerGuard()) return;
	t0 = qc::MG_TriggerGuard();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.noise) { remove(self); return; }
	if (QCPP_SNOT(E(G->self)->noise))
	{
		QBUILTIN(qb::remove, G->self);
		QCPP_LEAVE(); return;
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// self.use = MG_trigger_sound_play;
	QSETI(G->self, fld::use, 150885, G->MG_trigger_sound_play);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg_triggers.qc:279
int MG_NextLightningTarget (int start, int name)
{
	QCPP_ENTERF(1805, 4);
	int t0 = I(80525); // (read before written on a path: the VM's slot)
	int e;
	// entity e = find(start,targetname,name);
	e = QBUILTINI(qb::find, start, fld::targetname, name);
	// while(e && e.classname == "DelayedUse") e = find(e,targetname,name);
	for (;;)
	{
		QCPP_LOOP(1);
		if (e)
		{
			t0 = QI(QCPP_SEQ(E(e)->classname, QSTR(54049, "DelayedUse")));
		}
		t0 = QI(QF(e) && QF(t0));
		if (!t0) break;
		e = QBUILTINI(qb::find, e, fld::targetname, name);
	}
	// return e;
	return QRET(e);
}

// vr_mg_triggers.qc:285
void MG_play_lightning ()
{
	QCPP_ENTERF(1806, 3);
	float t7 = F(80529); // (read before written on a path: the VM's slot)
	float rt, cnt, triggertwice, ternary, activatetargets, ternary_77504, i, odelay;
	int t, oself, lightning_actor, t6;
	glm::vec3 endpos, startpos;
	// if (!self.target)
	if (QCPP_SNOT(E(G->self)->target))
	{
		// dprint("lightning has no target!\n");
		QBUILTIN(qb::dprint, QSTR(55498, "lightning has no target!\n"));
		// return;
		QCPP_LEAVE(); return;
	}
	// float rt = 0;
	rt = 0.0f;
	// if(self.spawnflags & MG_LIGHTNING_RANDOM_TARGET)
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// float cnt = MG_CountTargets(self);
		cnt = qc::MG_CountTargets(G->self);
		// if(cnt == 0) return;
		if (cnt == 0.0f)
		{
			QCPP_LEAVE(); return;
		}
		// rt = floor(cnt * random());
		rt = qbi::floor(cnt * qbi::random());
	}
	// float triggertwice = (self.spawnflags & MG_LIGHTNING_TRIGGER_TARGETS_ONCE) ? FALSE : TRUE; //Note boolean reversal
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		ternary = G->cVR_OffHand;
	}
	else
	{
		ternary = G->TRUE_;
	}
	triggertwice = ternary;
	// float activatetargets = (self.spawnflags & MG_LIGHTNING_NO_ACTIVATE_TARGET) ? FALSE : TRUE; //Note boolean reversal
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		ternary_77504 = G->cVR_OffHand;
	}
	else
	{
		ternary_77504 = G->TRUE_;
	}
	activatetargets = ternary_77504;
	// entity lightning_actor = activator;
	lightning_actor = G->activator;
	// float i = 0;
	i = 0.0f;
	// t = MG_NextLightningTarget(world, self.target);
	t = qc::MG_NextLightningTarget(G->world, QI(QF(E(G->self)->target)));
	// while(t)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!t) break;
		// if(self.spawnflags & MG_LIGHTNING_RANDOM_TARGET)
		if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			// if (i < rt){
			if (i < rt)
			{
				// t = MG_NextLightningTarget(t, self.target);
				t = qc::MG_NextLightningTarget(t, QI(QF(E(G->self)->target)));
				// i++;
				i = i + 1.0f;
				// continue;
				continue;
			}
			// if (i > rt) return;
			if (i > rt)
			{
				QCPP_LEAVE(); return;
			}
			// i++;
			i = i + 1.0f;
		}
		// if(self.spawnflags & MG_LIGHTNING_TRACE_BACKWARDS)
		if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// traceline(t.origin, self.origin, TRUE, self);
			QBUILTIN(qb::traceline, E(t)->origin, E(G->self)->origin, G->TRUE_, G->self);
			// endpos = trace_endpos;
			endpos = G->trace_endpos;
			// startpos = t.origin;
			startpos = E(t)->origin;
			// else
			// traceline(self.origin, t.origin, TRUE, self);
		}
		else
		{
			QBUILTIN(qb::traceline, E(G->self)->origin, E(t)->origin, G->TRUE_, G->self);
			// endpos = trace_endpos;
			endpos = G->trace_endpos;
			// startpos = self.origin;
			startpos = E(G->self)->origin;
			// if (!MG3_Campaign() || !(self.spawnflags & MG_LIGHTNING_SILENT))
		}
		t6 = QI(!qc::MG3_Campaign());
		if (!t6)
		{
			t7 = !(float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
		}
		if (QF(t6) || t7)
		{
			// sound (t, CHAN_AUTO, self.noise, self.volume, ATTN_NORM); //Changed to CHAN_AUTO to allow more overlapping sounds
			qc::sound(t, G->cVR_OffHand, QI(QF(E(G->self)->noise)), E(G->self)->volume, G->TRUE_);
		}
		// WriteByte (MSG_BROADCAST, SVC_TEMPENTITY);
		qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
		// WriteByte (MSG_BROADCAST, self.style);
		qc::WriteByte(G->cVR_OffHand, E(G->self)->style);
		// WriteEntity (MSG_BROADCAST, t);
		qc::WriteEntity(G->cVR_OffHand, t);
		// WriteByte(MSG_BROADCAST, 0); // Native VR beam protocol disambiguator; world endpoint, no hand remap.
		qc::WriteByte(G->cVR_OffHand, 0.0f);
		// WriteCoord (MSG_BROADCAST, startpos_x);
		qc::WriteCoord(G->cVR_OffHand, startpos.x);
		// WriteCoord (MSG_BROADCAST, startpos_y);
		qc::WriteCoord(G->cVR_OffHand, startpos.y);
		// WriteCoord (MSG_BROADCAST, startpos_z);
		qc::WriteCoord(G->cVR_OffHand, startpos.z);
		// WriteCoord (MSG_BROADCAST, endpos_x);
		qc::WriteCoord(G->cVR_OffHand, endpos.x);
		// WriteCoord (MSG_BROADCAST, endpos_y);
		qc::WriteCoord(G->cVR_OffHand, endpos.y);
		// WriteCoord (MSG_BROADCAST, endpos_z);
		qc::WriteCoord(G->cVR_OffHand, endpos.z);
		// if(self.dmg)
		if (E(G->self)->dmg != 0.0f)
		{
			// LightningDamage (startpos, endpos, self, self.dmg);
			qc::LightningDamage(startpos, endpos, G->self, E(G->self)->dmg);
		}
		// if(activatetargets && t.target)
		if (activatetargets && QF(E(t)->target))
		{
			// oself = self;
			oself = G->self;
			// self = t;
			G->self = t;
			// activator = lightning_actor;
			G->activator = lightning_actor;
			// SUB_UseTargets();
			qc::SUB_UseTargets();
			// if(triggertwice)
			if (triggertwice != 0.0f)
			{
				// float odelay = self.delay;
				odelay = E(G->self)->delay;
				// self.delay = odelay + 0.2;
				t7 = QF(QCPP_ADDRESS(G->self, fld::delay, 151048));
				QCPP_STOREP(QI(t7), QI(odelay + 0.200000003f));
				// SUB_UseTargets(); //Quickly turn on and off
				qc::SUB_UseTargets();
				// self.delay = odelay;
				QSETF(G->self, fld::delay, 151051, odelay);
			}
			// self = oself;
			G->self = oself;
			// activator = lightning_actor;
			G->activator = lightning_actor;
		}
		// t = MG_NextLightningTarget(t, self.target);
		t = qc::MG_NextLightningTarget(t, QI(QF(E(G->self)->target)));
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// vr_mg_triggers.qc:377
void trigger_lightning ()
{
	QCPP_ENTERF(1807, 1);
	float t0, t1;
	// if (!MG_TriggerGuard()) return;
	t0 = qc::MG_TriggerGuard();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(!self.noise) self.noise = "misc/power.wav";
	if (QCPP_SNOT(E(G->self)->noise))
	{
		QSETI(G->self, fld::noise, 151068, QSTR(55499, "misc/power.wav"));
	}
	// precache_sound(self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// self.use = MG_play_lightning;
	QSETI(G->self, fld::use, 151072, G->MG_play_lightning);
	// switch(self.style)
	t0 = E(G->self)->style;
	goto s151085;
	// self.style = TE_LIGHTNING3;
	for (;;)
	{
		QCPP_LOOP(3);
		QSETF(G->self, fld::style, 151076, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
		// break;
		break;
		// self.style = TE_LIGHTNING1;
s151079:
		QCPP_LOOP(3);
		QSETF(G->self, fld::style, 151079, G->AID_LAVA_NAILS_);
		// break;
		break;
		// self.style = TE_LIGHTNING2;
s151082:
		QCPP_LOOP(3);
		QSETF(G->self, fld::style, 151082, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// break;
		break;
		// switch(self.style)
s151085:
		if (!(t0 != 0.0f)) continue;
		if (t0 == 1.0f) goto s151079;
		if (t0 == 2.0f) goto s151082;
	}
	// if(!self.volume)
	if (!QI(E(G->self)->volume))
	{
		// self.volume = 1;
		QSETF(G->self, fld::volume, 151094, 1.0f);
	}
	// if(MG3_Campaign() && (self.spawnflags & MG_LIGHTNING_SILENT))
	t0 = qc::MG3_Campaign();
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	}
	if (t0 && t1)
	{
		// self.volume = 0;
		QSETF(G->self, fld::volume, 151104, 0.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_mg_triggers.qc:411
void MG_SUB_FadeTargets ()
{
	QCPP_ENTERF(1808, 4);
	float count;
	int t;
	// count = 0;
	count = 0.0f;
	// if (self.target != NULLSTR)
	if (QI(QCPP_SNE(E(G->self)->target, I(616))))
	{
		// if(!self.state)
		if (!QI(E(G->self)->state))
		{
			// t = world;
			t = G->world;
			// t = find (t, targetname, self.target);
			t = QBUILTINI(qb::find, t, fld::targetname, QF(E(G->self)->target));
			// while (t)
			for (;;)
			{
				QCPP_LOOP(1);
				if (!t) break;
				// t.alpha = 1.0;
				QSETF(t, fld::alpha, 151120, 1.0f);
				// t = find (t, targetname, self.target);
				t = QBUILTINI(qb::find, t, fld::targetname, QF(E(G->self)->target));
			}
			// }
			// self.state = 1; // Don't repeat this initialization after the first think.
			QSETF(G->self, fld::state, 151128, 1.0f);
		}
		// t = world;
		t = G->world;
		// t = find (t, targetname, self.target);
		t = QBUILTINI(qb::find, t, fld::targetname, QF(E(G->self)->target));
		// while (t)
		for (;;)
		{
			QCPP_LOOP(1);
			if (!t) break;
			// if (t.health <= 0)
			if (E(t)->health <= 0.0f)
			{
				// if (t.alpha > 0.001)
				if (E(t)->alpha > 0.00100000005f)
				{
					// t.alpha = max(0.001, t.alpha - (frametime/self.delay));
					F(OFS_RETURN) = qbi::max_(0.00100000005f, E(t)->alpha - (G->frametime / E(G->self)->delay));
					QSETF(t, fld::alpha, 151150, F(OFS_RETURN));
					// count = count + 1;
					count = count + 1.0f;
					// else
					// dprint("fade complete, removing ");
				}
				else
				{
					QBUILTIN(qb::dprint, QSTR(55500, "fade complete, removing "));
					// dprint(t.classname);
					QBUILTIN(qb::dprint, QF(E(t)->classname));
					// dprint("\n");
					QBUILTIN(qb::dprint, QSTR(53510, "\n"));
					// remove(t);
					QBUILTIN(qb::remove, t);
					// else
					// dprint ("target is still alive\n");
				}
			}
			else
			{
				QBUILTIN(qb::dprint, QSTR(55501, "target is still alive\n"));
				// t = find (t, targetname, self.target);
			}
			t = QBUILTINI(qb::find, t, fld::targetname, QF(E(G->self)->target));
		}
		// }
	}
	// if (count > 0)
	if (count > 0.0f)
	{
		// self.nextthink = time;
		QSETF(G->self, fld::nextthink, 151173, G->time);
		// };
		QCPP_LEAVE(); return;
	}
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// dprint("removed fade manager\n");
	QBUILTIN(qb::dprint, QSTR(55502, "removed fade manager\n"));
	// };
	QCPP_LEAVE(); return;
}

// vr_mg_triggers.qc:469
void MG_spawn_fade_manager ()
{
	QCPP_ENTERF(1809, 1);
	int fademanager;
	// fademanager = spawn();
	fademanager = QBUILTINI(qb::spawn);
	// dprint("spawn fade manager\n");
	QBUILTIN(qb::dprint, QSTR(55503, "spawn fade manager\n"));
	// fademanager.think = MG_SUB_FadeTargets;
	QSETI(fademanager, fld::think, 151185, G->MG_SUB_FadeTargets);
	// fademanager.nextthink = time;
	QSETF(fademanager, fld::nextthink, 151187, G->time);
	// fademanager.target = self.target;
	QSETI(fademanager, fld::target, 151190, E(G->self)->target);
	// fademanager.delay = self.delay; // use delay to determine fade time, default to 1
	QSETF(fademanager, fld::delay, 151193, E(G->self)->delay);
	// }
	QCPP_LEAVE(); return;
}

// vr_mg_triggers.qc:480
void trigger_fade ()
{
	QCPP_ENTERF(1810, 1);
	float t0;
	// if (!MG_TriggerGuard()) return;
	t0 = qc::MG_TriggerGuard();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.use = MG_spawn_fade_manager;
	QSETI(G->self, fld::use, 151200, G->MG_spawn_fade_manager);
	// if (!self.delay)
	if (!QI(E(G->self)->delay))
	{
		// self.delay = 1; // delay determines fade time
		QSETF(G->self, fld::delay, 151204, 1.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_mg_triggers.qc:496
void MG_SUB_Freeze ()
{
	QCPP_ENTERF(1811, 13);
	// self.MG_storednextthink = self.nextthink;
	QSETF(G->self, fld::MG_storednextthink, 151208, E(G->self)->nextthink);
	// self.MG_storedthink = self.think;
	QSETI(G->self, fld::MG_storedthink, 151211, E(G->self)->think);
	// self.nextthink = time;
	QSETF(G->self, fld::nextthink, 151213, G->time);
	// self.think = SUB_Null;
	QSETI(G->self, fld::think, 151215, G->SUB_Null);
	// self.MG_is_frozen = 1;
	QSETF(G->self, fld::MG_is_frozen, 151217, 1.0f);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg_triggers.qc:505
void MG_SUB_Unfreeze ()
{
	QCPP_ENTERF(1812, 11);
	// self.nextthink = self.MG_storednextthink;
	QSETF(G->self, fld::nextthink, 151221, E(G->self)->MG_storednextthink);
	// self.think = self.MG_storedthink;
	QSETI(G->self, fld::think, 151224, E(G->self)->MG_storedthink);
	// self.MG_storednextthink = -1;
	QSETF(G->self, fld::MG_storednextthink, 151226, -1.0f);
	// self.MG_is_frozen = 0;
	QSETF(G->self, fld::MG_is_frozen, 151228, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg_triggers.qc:513
void MG_SUB_FreezeTargets ()
{
	QCPP_ENTERF(1813, 3);
	int t;
	// if (self.target != NULLSTR)
	if (QI(QCPP_SNE(E(G->self)->target, I(616))))
	{
		// t = world;
		t = G->world;
		// t = find (t, targetname, self.target);
		for (;;)
		{
			QCPP_LOOP(4);
			t = QBUILTINI(qb::find, t, fld::targetname, QF(E(G->self)->target));
			// if (!t)
			if (!t)
			{
				// return;
				QCPP_LEAVE(); return;
			}
			// if (!(t.MG_is_frozen)) // check if already frozen
			if (!QI(E(t)->MG_is_frozen))
			{
				// t.MG_storednextthink = t.nextthink;
				QSETF(t, fld::MG_storednextthink, 151245, E(t)->nextthink);
				// t.MG_storedthink = t.think;
				QSETI(t, fld::MG_storedthink, 151248, E(t)->think);
				// t.nextthink = time;
				QSETF(t, fld::nextthink, 151250, G->time);
				// t.think = SUB_Null;
				QSETI(t, fld::think, 151252, G->SUB_Null);
				// t.MG_is_frozen = 1;
				QSETF(t, fld::MG_is_frozen, 151254, 1.0f);
				// else
				continue;
			}
			// t.nextthink = t.MG_storednextthink;
			QSETF(t, fld::nextthink, 151258, E(t)->MG_storednextthink);
			// t.think = t.MG_storedthink;
			QSETI(t, fld::think, 151261, E(t)->MG_storedthink);
			// t.MG_storednextthink = -1;
			QSETF(t, fld::MG_storednextthink, 151263, -1.0f);
			// t.MG_is_frozen = 0;
			QSETF(t, fld::MG_is_frozen, 151265, 0.0f);
		}
		// } while (1);
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_mg_triggers.qc:551
void trigger_freeze ()
{
	QCPP_ENTERF(1814, 1);
	float t0;
	// if (!MG_TriggerGuard()) return;
	t0 = qc::MG_TriggerGuard();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.use = MG_SUB_FreezeTargets;
	QSETI(G->self, fld::use, 151273, G->MG_SUB_FreezeTargets);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg_triggers.qc:559
float MG_ButtonCanTouch (int player)
{
	QCPP_ENTERF(1815, 1);
	float t1 = F(80529); // (read before written on a path: the VM's slot)
	float t0;
	int text, ternary, ternary_77502, ternary_77503;
	// if(!MG_WorldCampaign() || !self.items) return TRUE;
	t0 = !qc::MG_WorldCampaign();
	if (!QI(t0))
	{
		t1 = !E(G->self)->items;
	}
	if (t0 || t1)
	{
		return QRET(G->TRUE_);
	}
	// if(player.classname != "player" || (self.items & player.items) != self.items) {
	t0 = QCPP_SNE(E(player)->classname, QSTR(53483, "player"));
	if (!QI(t0))
	{
		t1 = (float)((int)E(G->self)->items & (int)E(player)->items);
		t1 = t1 != E(G->self)->items;
	}
	if (t0 || t1)
	{
		// if(time >= self.attack_finished) {
		if (G->time >= E(G->self)->attack_finished)
		{
			// self.attack_finished = time + 2;
			QSETF(G->self, fld::attack_finished, 151298, G->time + 2.0f);
			// sound(self, CHAN_VOICE, self.noise3, 1, ATTN_NORM);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise3)), 1.0f, G->TRUE_);
			// if(player.classname == "player") {
			if (QCPP_SEQ(E(player)->classname, QSTR(53483, "player")))
			{
				// string text = self.items == IT_KEY1 ? "$qc_need_silver_key" : "$qc_need_gold_key";
				if (E(G->self)->items == G->SPAWNFLAG_SF_AI_BBOX_CHECK_)
				{
					ternary = QSTR(55504, "$qc_need_silver_key");
				}
				else
				{
					ternary = QSTR(55505, "$qc_need_gold_key");
				}
				text = ternary;
				// if(self.worldtype == 2) text = self.items == IT_KEY1 ? "$qc_need_silver_keycard" : "$qc_need_gold_keycard";
				if (E(G->self)->worldtype == 2.0f)
				{
					if (E(G->self)->items == G->SPAWNFLAG_SF_AI_BBOX_CHECK_)
					{
						ternary_77502 = QSTR(55506, "$qc_need_silver_keycard");
					}
					else
					{
						ternary_77502 = QSTR(55507, "$qc_need_gold_keycard");
					}
					text = ternary_77502;
					// else if(self.worldtype == 1) text = self.items == IT_KEY1 ? "$qc_need_silver_runekey" : "$qc_need_gold_runekey";
				}
				else if (E(G->self)->worldtype == 1.0f)
				{
					if (E(G->self)->items == G->SPAWNFLAG_SF_AI_BBOX_CHECK_)
					{
						ternary_77503 = QSTR(55508, "$qc_need_silver_runekey");
					}
					else
					{
						ternary_77503 = QSTR(55509, "$qc_need_gold_runekey");
					}
					text = ternary_77503;
				}
				// centerprint(player, text);
				qc::centerprint(player, text);
			}
			// return FALSE;
		}
		return QRET(0.0f);
	}
	// if(!MGH_Active()) player.items = player.items - self.items;
	t0 = qc::MGH_Active();
	if (!QI(t0))
	{
		t0 = E(player)->items - E(G->self)->items;
		QSETF(player, fld::items, 151347, t0);
	}
	// return TRUE;
	return QRET(G->TRUE_);
}

// vr_mg_triggers.qc:577
void MG_ButtonInit ()
{
	QCPP_ENTERF(1816, 4);
	// if(self.spawnflags & 16) self.items = IT_KEY1;
	if ((float)((int)E(G->self)->spawnflags & (int)16.0f) != 0.0f)
	{
		QSETF(G->self, fld::items, 151354, G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
	}
	// if(self.spawnflags & 8) self.items = IT_KEY2;
	if ((float)((int)E(G->self)->spawnflags & (int)8.0f) != 0.0f)
	{
		QSETF(G->self, fld::items, 151360, G->QVR_VRBITS0_MAINHAND_BUSY_);
	}
	// self.worldtype = world.worldtype;
	QSETF(G->self, fld::worldtype, 151363, E(G->world)->worldtype);
	// if(self.worldtype == 2) { self.noise3 = "doors/basetry.wav"; self.noise4 = "doors/baseuse.wav"; }
	if (E(G->self)->worldtype == 2.0f)
	{
		QSETI(G->self, fld::noise3, 151368, QSTR(55510, "doors/basetry.wav"));
		QSETI(G->self, fld::noise4, 151370, QSTR(55511, "doors/baseuse.wav"));
		// else if(self.worldtype == 1) { self.noise3 = "doors/runetry.wav"; self.noise4 = "doors/runeuse.wav"; }
	}
	else if (E(G->self)->worldtype == 1.0f)
	{
		QSETI(G->self, fld::noise3, 151376, QSTR(55512, "doors/runetry.wav"));
		QSETI(G->self, fld::noise4, 151378, QSTR(55513, "doors/runeuse.wav"));
		// else { self.noise3 = "doors/medtry.wav"; self.noise4 = "doors/meduse.wav"; }
	}
	else
	{
		QSETI(G->self, fld::noise3, 151381, QSTR(55514, "doors/medtry.wav"));
		QSETI(G->self, fld::noise4, 151383, QSTR(55515, "doors/meduse.wav"));
		// precache_sound(self.noise3); precache_sound(self.noise4);
	}
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise3));
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise4));
	// };
	QCPP_LEAVE(); return;
}

// vr_mg_triggers.qc:590
void MG_trigger_explosion_activate ()
{
	QCPP_ENTERF(1817, 4);
	// activator = self.enemy;
	G->activator = E(G->self)->enemy;
	// self.delay = 0;
	QSETF(G->self, fld::delay, 151391, 0.0f);
	// SUB_UseTargets();
	qc::SUB_UseTargets();
	// if(!(self.spawnflags & 1)) T_RadiusDamage(self, world, 120, self);
	if (!QI((float)((int)E(G->self)->spawnflags & (int)1.0f)))
	{
		qc::T_RadiusDamage(G->self, G->world, 120.0f, G->self);
	}
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
	qc::WriteByte(G->cVR_OffHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(G->self)->origin);
	// BecomeExplosion();
	qc::BecomeExplosion();
	// };
	QCPP_LEAVE(); return;
}

// vr_mg_triggers.qc:602
void MG_trigger_explosion_use ()
{
	QCPP_ENTERF(1818, 5);
	// self.enemy = activator;
	QSETI(G->self, fld::enemy, 151413, G->activator);
	// if(self.delay > 0) { self.think = MG_trigger_explosion_activate; self.nextthink = time + self.delay; }
	if (E(G->self)->delay > 0.0f)
	{
		QSETI(G->self, fld::think, 151418, G->MG_trigger_explosion_activate);
		QSETF(G->self, fld::nextthink, 151422, G->time + E(G->self)->delay);
		// };
		QCPP_LEAVE(); return;
	}
	// else MG_trigger_explosion_activate();
	qc::MG_trigger_explosion_activate();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG_TriggerGuard ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG_TriggerGuard ();
}
void MG_MessageAll ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG_MessageAll (I(OFS_PARM0));
}
void MG_PrintAll ()
{
	float *const qg = qcvm->globals;
	qc::MG_PrintAll (I(OFS_PARM0));
	QCPP_DONEG();
}
void MG_CountTargets ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG_CountTargets (I(OFS_PARM0));
}
void MG_CounterMessage ()
{
	float *const qg = qcvm->globals;
	qc::MG_CounterMessage (F(OFS_PARM0));
	QCPP_DONEG();
}
void MG_counter_use ()
{
	float *const qg = qcvm->globals;
	qc::MG_counter_use ();
	QCPP_DONEG();
}
void MG_counter_timed_think ()
{
	float *const qg = qcvm->globals;
	qc::MG_counter_timed_think ();
	QCPP_DONEG();
}
void MG_counter_timed_use ()
{
	float *const qg = qcvm->globals;
	qc::MG_counter_timed_use ();
	QCPP_DONEG();
}
void trigger_counter_timed ()
{
	float *const qg = qcvm->globals;
	qc::trigger_counter_timed ();
	QCPP_DONEG();
}
void MG_repeater_think ()
{
	float *const qg = qcvm->globals;
	qc::MG_repeater_think ();
	QCPP_DONEG();
}
void MG_repeater_use ()
{
	float *const qg = qcvm->globals;
	qc::MG_repeater_use ();
	QCPP_DONEG();
}
void trigger_repeater ()
{
	float *const qg = qcvm->globals;
	qc::trigger_repeater ();
	QCPP_DONEG();
}
void MG_changetarget_use ()
{
	float *const qg = qcvm->globals;
	qc::MG_changetarget_use ();
	QCPP_DONEG();
}
void trigger_changetarget ()
{
	float *const qg = qcvm->globals;
	qc::trigger_changetarget ();
	QCPP_DONEG();
}
void MG_cleanup_corpses_use ()
{
	float *const qg = qcvm->globals;
	qc::MG_cleanup_corpses_use ();
	QCPP_DONEG();
}
void trigger_cleanup_corpses ()
{
	float *const qg = qcvm->globals;
	qc::trigger_cleanup_corpses ();
	QCPP_DONEG();
}
void MG_T_Shake ()
{
	float *const qg = qcvm->globals;
	qc::MG_T_Shake ();
	QCPP_DONEG();
}
void MG_screenshake_use ()
{
	float *const qg = qcvm->globals;
	qc::MG_screenshake_use ();
	QCPP_DONEG();
}
void trigger_screenshake ()
{
	float *const qg = qcvm->globals;
	qc::trigger_screenshake ();
	QCPP_DONEG();
}
void MG_trigger_sound_play ()
{
	float *const qg = qcvm->globals;
	qc::MG_trigger_sound_play ();
	QCPP_DONEG();
}
void trigger_sound ()
{
	float *const qg = qcvm->globals;
	qc::trigger_sound ();
	QCPP_DONEG();
}
void MG_NextLightningTarget ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::MG_NextLightningTarget (I(OFS_PARM0), I(OFS_PARM1));
}
void MG_play_lightning ()
{
	float *const qg = qcvm->globals;
	qc::MG_play_lightning ();
	QCPP_DONEG();
}
void trigger_lightning ()
{
	float *const qg = qcvm->globals;
	qc::trigger_lightning ();
	QCPP_DONEG();
}
void MG_SUB_FadeTargets ()
{
	float *const qg = qcvm->globals;
	qc::MG_SUB_FadeTargets ();
	QCPP_DONEG();
}
void MG_spawn_fade_manager ()
{
	float *const qg = qcvm->globals;
	qc::MG_spawn_fade_manager ();
	QCPP_DONEG();
}
void trigger_fade ()
{
	float *const qg = qcvm->globals;
	qc::trigger_fade ();
	QCPP_DONEG();
}
void MG_SUB_Freeze ()
{
	float *const qg = qcvm->globals;
	qc::MG_SUB_Freeze ();
	QCPP_DONEG();
}
void MG_SUB_Unfreeze ()
{
	float *const qg = qcvm->globals;
	qc::MG_SUB_Unfreeze ();
	QCPP_DONEG();
}
void MG_SUB_FreezeTargets ()
{
	float *const qg = qcvm->globals;
	qc::MG_SUB_FreezeTargets ();
	QCPP_DONEG();
}
void trigger_freeze ()
{
	float *const qg = qcvm->globals;
	qc::trigger_freeze ();
	QCPP_DONEG();
}
void MG_ButtonCanTouch ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG_ButtonCanTouch (I(OFS_PARM0));
}
void MG_ButtonInit ()
{
	float *const qg = qcvm->globals;
	qc::MG_ButtonInit ();
	QCPP_DONEG();
}
void MG_trigger_explosion_activate ()
{
	float *const qg = qcvm->globals;
	qc::MG_trigger_explosion_activate ();
	QCPP_DONEG();
}
void MG_trigger_explosion_use ()
{
	float *const qg = qcvm->globals;
	qc::MG_trigger_explosion_use ();
	QCPP_DONEG();
}
} // namespace qct
