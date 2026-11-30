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
#include "gview/vr_mg_triggers.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int targetname = 91;
constexpr int delay = 512;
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
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG_TriggerGuard = 1784;
constexpr int MG_MessageAll = 1785;
constexpr int MG_PrintAll = 1786;
constexpr int MG_CountTargets = 1787;
constexpr int MG_CounterMessage = 1788;
constexpr int MG_counter_use = 1789;
constexpr int MG_counter_timed_think = 1790;
constexpr int MG_counter_timed_use = 1791;
constexpr int trigger_counter_timed = 1792;
constexpr int MG_repeater_think = 1793;
constexpr int MG_repeater_use = 1794;
constexpr int trigger_repeater = 1795;
constexpr int MG_changetarget_use = 1796;
constexpr int trigger_changetarget = 1797;
constexpr int MG_cleanup_corpses_use = 1798;
constexpr int trigger_cleanup_corpses = 1799;
constexpr int MG_T_Shake = 1800;
constexpr int MG_screenshake_use = 1801;
constexpr int trigger_screenshake = 1802;
constexpr int MG_trigger_sound_play = 1803;
constexpr int trigger_sound = 1804;
constexpr int MG_NextLightningTarget = 1805;
constexpr int MG_play_lightning = 1806;
constexpr int trigger_lightning = 1807;
constexpr int MG_SUB_FadeTargets = 1808;
constexpr int MG_spawn_fade_manager = 1809;
constexpr int trigger_fade = 1810;
constexpr int MG_SUB_FreezeTargets = 1813;
constexpr int trigger_freeze = 1814;
constexpr int MG_ButtonCanTouch = 1815;
constexpr int MG_ButtonInit = 1816;
constexpr int MG_trigger_explosion_activate = 1817;
constexpr int MG_trigger_explosion_use = 1818;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_mg_triggers.qc:22
float MG_TriggerGuard ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_TriggerGuard, 1);
	float t0;
	// if(!MG_WorldGuard()) return FALSE;
	t0 = qc::MG_WorldGuard();
	if (!QI(t0))
	{
		return 0.0f;
	}
	// return !VR_SF_SpawnInhibited();
	t0 = !qc::VR_SF_SpawnInhibited();
	return t0;
}

// vr_mg_triggers.qc:26
float MG_MessageAll (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_MessageAll, 1);
	float ternary, t0;
	// if(!MG_WorldCampaign()) return FALSE;
	t0 = qc::MG_WorldCampaign();
	if (!QI(t0))
	{
		return 0.0f;
	}
	// return MG3_Campaign() ? (e.spawnflags & 8388608) : (e.spawnflags & 2097152);
	t0 = qc::MG3_Campaign() != 0.0f;
	if (QI(t0))
	{
		ternary = (float)((int)E(e)->spawnflags & (int)8388608.0f);
		return ternary;
	}
	ternary = (float)((int)E(e)->spawnflags & (int)2097152.0f);
	return ternary;
}

// vr_mg_triggers.qc:30
void MG_PrintAll (int text)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_PrintAll, 4);
	int p;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// while(p) { centerprint(p, text); p = VR_NextPlayer(p); }
	for (;;)
	{
		frame.loop (1);
		if (!p) break;
		qc::centerprint(p, text);
		p = QBUILTINI(qb::find, p, fld::classname, QSTR(53483, "player"));
	}
	// };
}

// vr_mg_triggers.qc:34
float MG_CountTargets (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_CountTargets, 5);
	float count;
	int t;
	// float count = 0;
	count = 0.0f;
	// entity t = find(world, targetname, e.target);
	t = QBUILTINI(qb::find, G->world, fld::targetname, E(e)->target.bits ());
	// while(t) { if(t.classname != "DelayedUse") count++; t = find(t, targetname, e.target); }
	for (;;)
	{
		frame.loop (1);
		if (!t) break;
		if (QI(QCPP_SNE(E(t)->classname, QSTR(54049, "DelayedUse"))))
		{
			count = count + 1.0f;
		}
		t = QBUILTINI(qb::find, t, fld::targetname, E(e)->target.bits ());
	}
	// return count;
	return count;
}

// vr_mg_triggers.qc:40
void MG_CounterMessage (float count)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_CounterMessage, 3);
	const Ent self = game::self ();
	float t1 = F(80529); // (read before written on a path: the VM's slot)
	int t0;
	// if((activator.classname != "player" && !MG_MessageAll(self)) || (self.spawnflags & 1)) return;
	t0 = QI(QCPP_SNE(E(G->activator)->classname, QSTR(53483, "player")));
	if (t0)
	{
		t1 = !qc::MG_MessageAll(G->self.ofs ());
	}
	t0 = QI(QF(t0) && t1);
	if (!t0)
	{
		t1 = (float)((int)self->spawnflags & (int)1.0f);
	}
	if (QF(t0) || t1)
	{
		return;
	}
	// if(count >= 4) MG_PrintAll("$qc_more_go");
	if (count >= 4.0f)
	{
		qc::MG_PrintAll(QSTR(55488, "$qc_more_go"));
		// };
		return;
	}
	// else if(count == 3) MG_PrintAll("$qc_three_more");
	if (count == 3.0f)
	{
		qc::MG_PrintAll(QSTR(55489, "$qc_three_more"));
		// };
		return;
	}
	// else if(count == 2) MG_PrintAll("$qc_two_more");
	if (count == 2.0f)
	{
		qc::MG_PrintAll(QSTR(55490, "$qc_two_more"));
		// };
		return;
	}
	// else if(count == 1) MG_PrintAll("$qc_one_more");
	if (count == 1.0f)
	{
		qc::MG_PrintAll(QSTR(55491, "$qc_one_more"));
		// };
		return;
	}
	// else MG_PrintAll("$qc_sequence_completed");
	qc::MG_PrintAll(QSTR(55492, "$qc_sequence_completed"));
	// };
}

// vr_mg_triggers.qc:48
void MG_counter_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_counter_use, 7);
	const Ent self = game::self ();
	// self.count--;
	self.set (&qfields::count, self->count + -1.0f);
	// if(self.count < 0) return;
	if (self->count < 0.0f)
	{
		return;
	}
	// MG_CounterMessage(self.count);
	qc::MG_CounterMessage(self->count);
	// if(self.count) return;
	if (self->count != 0.0f)
	{
		return;
	}
	// self.enemy = activator;
	self.set (&qfields::enemy, G->activator);
	// if(self.spawnflags & 2) self.count = self.wait;
	if ((float)((int)self->spawnflags & (int)2.0f) != 0.0f)
	{
		self.set (&qfields::count, self->wait);
	}
	// multi_trigger();
	qc::multi_trigger();
	// };
}

// vr_mg_triggers.qc:57
void MG_counter_timed_think ()
{
	const FnFrame frame (fnum::MG_counter_timed_think, 4);
	const Ent self = game::self ();
	// void() MG_counter_timed_think = { self.count = self.cnt; };
	self.set (&qfields::count, self->cnt);
}

// vr_mg_triggers.qc:58
void MG_counter_timed_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_counter_timed_use, 7);
	const Ent self = game::self ();
	// self.count--;
	self.set (&qfields::count, self->count + -1.0f);
	// if(self.count < 0) return;
	if (self->count < 0.0f)
	{
		return;
	}
	// self.nextthink = time + self.delay;
	self.set (&qfields::nextthink, G->time + self->delay);
	// MG_CounterMessage(self.count);
	qc::MG_CounterMessage(self->count);
	// if(self.count) return;
	if (self->count != 0.0f)
	{
		return;
	}
	// self.enemy = activator;
	self.set (&qfields::enemy, G->activator);
	// self.delay = 0;
	self.set (&qfields::delay, 0.0f);
	// self.nextthink = -1;
	self.set (&qfields::nextthink, -1.0f);
	// self.think = SUB_Null;
	self.set (&qfields::think, G->SUB_Null);
	// multi_trigger();
	qc::multi_trigger();
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
}

/*QUAKED trigger_counter_timed (.5 .5 .5) (-8 -8 -8) (8 8 8) nomessage
Authored timed sequence. Count defaults to 2, delay is the inactivity timeout (default 2 seconds); completion fires targets immediately once.
*/
// vr_mg_triggers.qc:74
void trigger_counter_timed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_counter_timed, 1);
	const Ent self = game::self ();
	float t0;
	// if(!MG_TriggerGuard()) return;
	t0 = qc::MG_TriggerGuard();
	if (!QI(t0))
	{
		return;
	}
	// self.wait = -1;
	self.set (&qfields::wait, -1.0f);
	// if(!self.count) self.count = 2;
	if (!QI(self->count))
	{
		self.set (&qfields::count, 2.0f);
	}
	// if(!self.delay) self.delay = 2;
	if (!QI(self->delay))
	{
		self.set (&qfields::delay, 2.0f);
	}
	// self.cnt = self.count;
	self.set (&qfields::cnt, self->count);
	// self.use = MG_counter_timed_use;
	self.set (&qfields::use, G->MG_counter_timed_use);
	// self.think = MG_counter_timed_think;
	self.set (&qfields::think, G->MG_counter_timed_think);
	// };
}

// vr_mg_triggers.qc:83
void MG_repeater_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_repeater_think, 2);
	const Ent self = game::self ();
	float t0, t1;
	// activator = self.enemy;
	G->activator = self->enemy;
	// SUB_UseTargets();
	qc::SUB_UseTargets();
	// self.nextthink = time + self.wait + self.pausetime * random();
	t0 = G->time + self->wait;
	t1 = self->pausetime;
	t1 = t1 * qbi::random();
	t0 = t0 + t1;
	self.set (&qfields::nextthink, t0);
	// };
}

// vr_mg_triggers.qc:88
void MG_repeater_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_repeater_use, 4);
	const Ent self = game::self ();
	float t0;
	int t1;
	// if(self.spawnflags & 1) {
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - 1;
		self.set (&qfields::spawnflags, self->spawnflags - 1.0f);
		// self.nextthink = 0; self.think = SUB_Null;
		self.set (&qfields::nextthink, 0.0f);
		self.set (&qfields::think, G->SUB_Null);
		// };
		return;
	}
	// self.spawnflags = self.spawnflags | 1;
	self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)1.0f));
	// self.enemy = activator;
	self.set (&qfields::enemy, G->activator);
	// self.nextthink = time + self.wait + self.pausetime * random();
	t0 = G->time + self->wait;
	t1 = QI(self->pausetime);
	t1 = QI(QF(t1) * qbi::random());
	t0 = t0 + QF(t1);
	self.set (&qfields::nextthink, t0);
	// self.think = MG_repeater_think;
	self.set (&qfields::think, G->MG_repeater_think);
	// };
}

/*QUAKED trigger_repeater (.5 .5 .5) (-8 -8 -8) (8 8 8) start_on
Toggle target repeater. Wait defaults to 1 second; pausetime adds random interval jitter. Start-on schedules its first activation after that interval.
*/
// vr_mg_triggers.qc:102
void trigger_repeater ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_repeater, 1);
	const Ent self = game::self ();
	float t0, t1;
	// if(!MG_TriggerGuard()) return;
	t0 = qc::MG_TriggerGuard();
	if (!QI(t0))
	{
		return;
	}
	// if(!self.wait) self.wait = 1;
	if (!QI(self->wait))
	{
		self.set (&qfields::wait, 1.0f);
	}
	// self.use = MG_repeater_use;
	self.set (&qfields::use, G->MG_repeater_use);
	// if(self.spawnflags & 1) {
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		// self.nextthink = time + self.wait + self.pausetime * random();
		t0 = G->time + self->wait;
		t1 = self->pausetime;
		t1 = t1 * qbi::random();
		t0 = t0 + t1;
		self.set (&qfields::nextthink, t0);
		// self.think = MG_repeater_think;
		self.set (&qfields::think, G->MG_repeater_think);
		// };
		return;
	}
	// } else { self.nextthink = 0; self.think = SUB_Null; }
	self.set (&qfields::nextthink, 0.0f);
	self.set (&qfields::think, G->SUB_Null);
	// };
}

// vr_mg_triggers.qc:111
void MG_changetarget_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_changetarget_use, 4);
	const Ent self = game::self ();
	int e;
	// entity e = find(world, targetname, self.target);
	e = QBUILTINI(qb::find, G->world, fld::targetname, self->target.bits ());
	// while(e) { e.target = self.killtarget; e = find(e, targetname, self.target); }
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		Ent (e).set (&qfields::target, self->killtarget);
		e = QBUILTINI(qb::find, e, fld::targetname, self->target.bits ());
	}
	// };
}

/*QUAKED trigger_changetarget (.5 .5 .5) (-8 -8 -8) (8 8 8)
Rewrite the target field of all entities named target to killtarget. Does not destroy those entities.
*/
// vr_mg_triggers.qc:118
void trigger_changetarget ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_changetarget, 1);
	const Ent self = game::self ();
	float t0;
	// if(!MG_TriggerGuard()) return;
	t0 = qc::MG_TriggerGuard();
	if (!QI(t0))
	{
		return;
	}
	// if(!self.target) objerror("Missing target.");
	if (QCPP_SNOT(self->target))
	{
		QBUILTIN(qb::objerror, QSTR(55493, "Missing target."));
	}
	// if(!self.killtarget) objerror("Missing target to change to.");
	if (QCPP_SNOT(self->killtarget))
	{
		QBUILTIN(qb::objerror, QSTR(55494, "Missing target to change to."));
	}
	// self.use = MG_changetarget_use;
	self.set (&qfields::use, G->MG_changetarget_use);
	// };
}

// vr_mg_triggers.qc:124
void MG_cleanup_corpses_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_cleanup_corpses_use, 2);
	float t0, t1;
	int e, n;
	// entity e = nextent(world);
	e = QBUILTINI(qb::nextent, G->world);
	// while(e) {
	for (;;)
	{
		frame.loop (1);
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
}

/*QUAKED trigger_cleanup_corpses (.5 .5 .5) (-8 -8 -8) (8 8 8)
Cooperative-only one-shot cleanup of dead monsters, including native ragdoll bodies; living monsters and players remain.
*/
// vr_mg_triggers.qc:136
void trigger_cleanup_corpses ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_cleanup_corpses, 1);
	const Ent self = game::self ();
	float t0;
	// if(!MG_TriggerGuard()) return;
	t0 = qc::MG_TriggerGuard();
	if (!QI(t0))
	{
		return;
	}
	// if(!coop) { remove(self); return; }
	if (!QI(G->coop))
	{
		QBUILTIN(qb::remove, G->self);
		return;
	}
	// self.use = MG_cleanup_corpses_use;
	self.set (&qfields::use, G->MG_cleanup_corpses_use);
	// };
}

// vr_mg_triggers.qc:151
void MG_T_Shake ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_T_Shake, 5);
	float starttime, hit, intensity;
	int t, shaker;
	// starttime = self.MG_storednextthink - self.wait;
	starttime = E(G->self)->MG_storednextthink - E(G->self)->wait;
	// if (intermission_running)
	if (G->intermission_running != 0.0f)
	{
		// return;
		return;
	}
	// if (time > self.MG_storednextthink)
	if (G->time > E(G->self)->MG_storednextthink)
	{
		// if (!(self.spawnflags & MG_SILENT_SHAKE))
		if (!QI((float)((int)E(G->self)->spawnflags & (int)G->TRUE_)))
		{
			// sound (self, CHAN_VOICE, self.noise1, 1, ATTN_NORM);
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(E(G->self)->noise1.bits ()), 1.0f, G->TRUE_);
		}
		// return;
		return;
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
		frame.loop (1);
		if (!t) break;
		// if(t.ishuman) {
		if (E(t)->ishuman != 0.0f)
		{
			// entity shaker = self;
			shaker = G->self.ofs ();
			// self = t;
			G->self = Ent (t);
			// float intensity = min(1, max(0, hit / 10));
			intensity = qbi::min_(1.0f, qbi::max_(0.0f, hit / 10.0f));
			// haptic(cVR_MainHand, 0, 0.055, 35, intensity);
			QBUILTIN(qb::haptic, G->TRUE_, 0.0f, 0.0549999997f, 35.0f, intensity);
			// haptic(cVR_OffHand, 0, 0.055, 35, intensity);
			QBUILTIN(qb::haptic, G->cVR_OffHand, 0.0f, 0.0549999997f, 35.0f, intensity);
			// self = shaker;
			G->self = Ent (shaker);
		}
		// t = VR_NextPlayer(t);
		t = QBUILTINI(qb::find, t, fld::classname, QSTR(53483, "player"));
	}
	// }
	// self.nextthink = time + 0.05;
	game::self ().set (&qfields::nextthink, G->time + 0.0500000007f);
	// };
}

// vr_mg_triggers.qc:206
void MG_screenshake_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_screenshake_use, 12);
	const Ent self = game::self ();
	// self.MG_storednextthink = time + self.wait; // when to end
	self.set (&qfields::MG_storednextthink, G->time + self->wait);
	// self.delay = time + (self.wait / 3); // how long to ramp up
	self.set (&qfields::delay, G->time + (self->wait / 3.0f));
	// if (!(self.spawnflags & MG_SILENT_SHAKE))
	if (!QI((float)((int)self->spawnflags & (int)G->TRUE_)))
	{
		// sound (self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise.bits ()), 1.0f, G->TRUE_);
	}
	// self.think = MG_T_Shake;
	self.set (&qfields::think, G->MG_T_Shake);
	// self.nextthink = time + 0.05;
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
	// };
}

/*QUAKED trigger_screenshake

wait is duration of the shake
dmg is the intensity of the shake
*/
// vr_mg_triggers.qc:223
void trigger_screenshake ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_screenshake, 1);
	const Ent self = game::self ();
	float t0;
	// if (!MG_TriggerGuard()) return;
	t0 = qc::MG_TriggerGuard();
	if (!QI(t0))
	{
		return;
	}
	// if (!(self.spawnflags & MG_SILENT_SHAKE))
	if (!QI((float)((int)self->spawnflags & (int)G->TRUE_)))
	{
		// self.noise = "misc/quake.wav";
		self.set (&qfields::noise, game::Str (QSTR(55496, "misc/quake.wav")));
		// self.noise1 = "misc/quakeend.wav";
		self.set (&qfields::noise1, game::Str (QSTR(55497, "misc/quakeend.wav")));
		// precache_sound(self.noise);
		QBUILTIN(qb::precache_sound, self->noise.bits ());
		// precache_sound(self.noise1);
		QBUILTIN(qb::precache_sound, self->noise1.bits ());
	}
	// if (!self.wait) // no duration!
	if (!QI(self->wait))
	{
		// self.wait = 2;
		self.set (&qfields::wait, 2.0f);
	}
	// if (!self.dmg) // no intensity!
	if (!QI(self->dmg))
	{
		// self.dmg = 3;
		self.set (&qfields::dmg, 3.0f);
	}
	// self.use = MG_screenshake_use;
	self.set (&qfields::use, G->MG_screenshake_use);
	// }
}

// vr_mg_triggers.qc:250
void MG_trigger_sound_play ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_trigger_sound_play, 3);
	const Ent self = game::self ();
	// if (!self.noise)
	if (QCPP_SNOT(self->noise))
	{
		// return;
		return;
	}
	// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise.bits ()), 1.0f, G->TRUE_);
	// };
}

/*QUAKED trigger_sound
*/
// vr_mg_triggers.qc:259
void trigger_sound ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_sound, 1);
	const Ent self = game::self ();
	float t0;
	// if (!MG_TriggerGuard()) return;
	t0 = qc::MG_TriggerGuard();
	if (!QI(t0))
	{
		return;
	}
	// if (!self.noise) { remove(self); return; }
	if (QCPP_SNOT(self->noise))
	{
		QBUILTIN(qb::remove, G->self);
		return;
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, self->noise.bits ());
	// self.use = MG_trigger_sound_play;
	self.set (&qfields::use, G->MG_trigger_sound_play);
	// };
}

// vr_mg_triggers.qc:279
int MG_NextLightningTarget (int start, int name)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_NextLightningTarget, 4);
	int t0 = I(80525); // (read before written on a path: the VM's slot)
	int e;
	// entity e = find(start,targetname,name);
	e = QBUILTINI(qb::find, start, fld::targetname, name);
	// while(e && e.classname == "DelayedUse") e = find(e,targetname,name);
	for (;;)
	{
		frame.loop (1);
		if (e)
		{
			t0 = QI(QCPP_SEQ(E(e)->classname, QSTR(54049, "DelayedUse")));
		}
		t0 = QI(QF(e) && QF(t0));
		if (!t0) break;
		e = QBUILTINI(qb::find, e, fld::targetname, name);
	}
	// return e;
	return e;
}

// vr_mg_triggers.qc:285
void MG_play_lightning ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_play_lightning, 3);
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
		return;
	}
	// float rt = 0;
	rt = 0.0f;
	// if(self.spawnflags & MG_LIGHTNING_RANDOM_TARGET)
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// float cnt = MG_CountTargets(self);
		cnt = qc::MG_CountTargets(G->self.ofs ());
		// if(cnt == 0) return;
		if (cnt == 0.0f)
		{
			return;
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
	lightning_actor = G->activator.ofs ();
	// float i = 0;
	i = 0.0f;
	// t = MG_NextLightningTarget(world, self.target);
	t = qc::MG_NextLightningTarget(G->world.ofs (), QI(E(G->self)->target.bits ()));
	// while(t)
	for (;;)
	{
		frame.loop (1);
		if (!t) break;
		// if(self.spawnflags & MG_LIGHTNING_RANDOM_TARGET)
		if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			// if (i < rt){
			if (i < rt)
			{
				// t = MG_NextLightningTarget(t, self.target);
				t = qc::MG_NextLightningTarget(t, QI(E(G->self)->target.bits ()));
				// i++;
				i = i + 1.0f;
				// continue;
				continue;
			}
			// if (i > rt) return;
			if (i > rt)
			{
				return;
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
			qc::sound(t, G->cVR_OffHand, QI(E(G->self)->noise.bits ()), E(G->self)->volume, G->TRUE_);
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
			qc::LightningDamage(startpos, endpos, G->self.ofs (), E(G->self)->dmg);
		}
		// if(activatetargets && t.target)
		if (activatetargets && E(t)->target.bits ())
		{
			// oself = self;
			oself = G->self.ofs ();
			// self = t;
			G->self = Ent (t);
			// activator = lightning_actor;
			G->activator = Ent (lightning_actor);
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
				game::self ().set (&qfields::delay, odelay);
			}
			// self = oself;
			G->self = Ent (oself);
			// activator = lightning_actor;
			G->activator = Ent (lightning_actor);
		}
		// t = MG_NextLightningTarget(t, self.target);
		t = qc::MG_NextLightningTarget(t, QI(E(G->self)->target.bits ()));
	}
	// }
	// };
}

// vr_mg_triggers.qc:377
void trigger_lightning ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_lightning, 1);
	const Ent self = game::self ();
	float t0, t1;
	// if (!MG_TriggerGuard()) return;
	t0 = qc::MG_TriggerGuard();
	if (!QI(t0))
	{
		return;
	}
	// if(!self.noise) self.noise = "misc/power.wav";
	if (QCPP_SNOT(self->noise))
	{
		self.set (&qfields::noise, game::Str (QSTR(55499, "misc/power.wav")));
	}
	// precache_sound(self.noise);
	QBUILTIN(qb::precache_sound, self->noise.bits ());
	// self.use = MG_play_lightning;
	self.set (&qfields::use, G->MG_play_lightning);
	// switch(self.style)
	t0 = self->style;
	goto s151085;
	// self.style = TE_LIGHTNING3;
	for (;;)
	{
		frame.loop (3);
		self.set (&qfields::style, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
		// break;
		break;
		// self.style = TE_LIGHTNING1;
s151079:
		frame.loop (3);
		self.set (&qfields::style, G->AID_LAVA_NAILS_);
		// break;
		break;
		// self.style = TE_LIGHTNING2;
s151082:
		frame.loop (3);
		self.set (&qfields::style, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// break;
		break;
		// switch(self.style)
s151085:
		if (!(t0 != 0.0f)) continue;
		if (t0 == 1.0f) goto s151079;
		if (t0 == 2.0f) goto s151082;
	}
	// if(!self.volume)
	if (!QI(self->volume))
	{
		// self.volume = 1;
		self.set (&qfields::volume, 1.0f);
	}
	// if(MG3_Campaign() && (self.spawnflags & MG_LIGHTNING_SILENT))
	t0 = qc::MG3_Campaign();
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	}
	if (t0 && t1)
	{
		// self.volume = 0;
		self.set (&qfields::volume, 0.0f);
	}
	// };
}

// vr_mg_triggers.qc:411
void MG_SUB_FadeTargets ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_SUB_FadeTargets, 4);
	const Ent self = game::self ();
	float count;
	int t;
	// count = 0;
	count = 0.0f;
	// if (self.target != NULLSTR)
	if (QI(QCPP_SNE(self->target, I(616))))
	{
		// if(!self.state)
		if (!QI(self->state))
		{
			// t = world;
			t = G->world.ofs ();
			// t = find (t, targetname, self.target);
			t = QBUILTINI(qb::find, t, fld::targetname, self->target.bits ());
			// while (t)
			for (;;)
			{
				frame.loop (1);
				if (!t) break;
				// t.alpha = 1.0;
				Ent (t).set (&qfields::alpha, 1.0f);
				// t = find (t, targetname, self.target);
				t = QBUILTINI(qb::find, t, fld::targetname, self->target.bits ());
			}
			// }
			// self.state = 1; // Don't repeat this initialization after the first think.
			self.set (&qfields::state, 1.0f);
		}
		// t = world;
		t = G->world.ofs ();
		// t = find (t, targetname, self.target);
		t = QBUILTINI(qb::find, t, fld::targetname, self->target.bits ());
		// while (t)
		for (;;)
		{
			frame.loop (1);
			if (!t) break;
			// if (t.health <= 0)
			if (E(t)->health <= 0.0f)
			{
				// if (t.alpha > 0.001)
				if (E(t)->alpha > 0.00100000005f)
				{
					// t.alpha = max(0.001, t.alpha - (frametime/self.delay));
					F(OFS_RETURN) = qbi::max_(0.00100000005f, E(t)->alpha - (G->frametime / self->delay));
					Ent (t).set (&qfields::alpha, F(OFS_RETURN));
					// count = count + 1;
					count = count + 1.0f;
					// else
					// dprint("fade complete, removing ");
				}
				else
				{
					QBUILTIN(qb::dprint, QSTR(55500, "fade complete, removing "));
					// dprint(t.classname);
					QBUILTIN(qb::dprint, E(t)->classname.bits ());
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
			t = QBUILTINI(qb::find, t, fld::targetname, self->target.bits ());
		}
		// }
	}
	// if (count > 0)
	if (count > 0.0f)
	{
		// self.nextthink = time;
		self.set (&qfields::nextthink, G->time);
		// };
		return;
	}
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// dprint("removed fade manager\n");
	QBUILTIN(qb::dprint, QSTR(55502, "removed fade manager\n"));
	// };
}

// vr_mg_triggers.qc:469
void MG_spawn_fade_manager ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_spawn_fade_manager, 1);
	const Ent self = game::self ();
	int fademanager;
	// fademanager = spawn();
	fademanager = QBUILTINI(qb::spawn);
	// dprint("spawn fade manager\n");
	QBUILTIN(qb::dprint, QSTR(55503, "spawn fade manager\n"));
	// fademanager.think = MG_SUB_FadeTargets;
	Ent (fademanager).set (&qfields::think, G->MG_SUB_FadeTargets);
	// fademanager.nextthink = time;
	Ent (fademanager).set (&qfields::nextthink, G->time);
	// fademanager.target = self.target;
	Ent (fademanager).set (&qfields::target, self->target);
	// fademanager.delay = self.delay; // use delay to determine fade time, default to 1
	Ent (fademanager).set (&qfields::delay, self->delay);
	// }
}

// vr_mg_triggers.qc:480
void trigger_fade ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_fade, 1);
	const Ent self = game::self ();
	float t0;
	// if (!MG_TriggerGuard()) return;
	t0 = qc::MG_TriggerGuard();
	if (!QI(t0))
	{
		return;
	}
	// self.use = MG_spawn_fade_manager;
	self.set (&qfields::use, G->MG_spawn_fade_manager);
	// if (!self.delay)
	if (!QI(self->delay))
	{
		// self.delay = 1; // delay determines fade time
		self.set (&qfields::delay, 1.0f);
	}
	// };
}

// vr_mg_triggers.qc:513
void MG_SUB_FreezeTargets ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_SUB_FreezeTargets, 3);
	const Ent self = game::self ();
	int t;
	// if (self.target != NULLSTR)
	if (QI(QCPP_SNE(self->target, I(616))))
	{
		// t = world;
		t = G->world.ofs ();
		// t = find (t, targetname, self.target);
		for (;;)
		{
			frame.loop (4);
			t = QBUILTINI(qb::find, t, fld::targetname, self->target.bits ());
			// if (!t)
			if (!t)
			{
				// return;
				return;
			}
			// if (!(t.MG_is_frozen)) // check if already frozen
			if (!QI(E(t)->MG_is_frozen))
			{
				// t.MG_storednextthink = t.nextthink;
				Ent (t).set (&qfields::MG_storednextthink, E(t)->nextthink);
				// t.MG_storedthink = t.think;
				Ent (t).set (&qfields::MG_storedthink, E(t)->think);
				// t.nextthink = time;
				Ent (t).set (&qfields::nextthink, G->time);
				// t.think = SUB_Null;
				Ent (t).set (&qfields::think, G->SUB_Null);
				// t.MG_is_frozen = 1;
				Ent (t).set (&qfields::MG_is_frozen, 1.0f);
				// else
				continue;
			}
			// t.nextthink = t.MG_storednextthink;
			Ent (t).set (&qfields::nextthink, E(t)->MG_storednextthink);
			// t.think = t.MG_storedthink;
			Ent (t).set (&qfields::think, E(t)->MG_storedthink);
			// t.MG_storednextthink = -1;
			Ent (t).set (&qfields::MG_storednextthink, -1.0f);
			// t.MG_is_frozen = 0;
			Ent (t).set (&qfields::MG_is_frozen, 0.0f);
		}
		// } while (1);
	}
	// };
}

// vr_mg_triggers.qc:551
void trigger_freeze ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_freeze, 1);
	const Ent self = game::self ();
	float t0;
	// if (!MG_TriggerGuard()) return;
	t0 = qc::MG_TriggerGuard();
	if (!QI(t0))
	{
		return;
	}
	// self.use = MG_SUB_FreezeTargets;
	self.set (&qfields::use, G->MG_SUB_FreezeTargets);
	// };
}

// vr_mg_triggers.qc:559
float MG_ButtonCanTouch (int player)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_ButtonCanTouch, 1);
	const Ent self = game::self ();
	float t1 = F(80529); // (read before written on a path: the VM's slot)
	float t0;
	int text, ternary, ternary_77502, ternary_77503;
	// if(!MG_WorldCampaign() || !self.items) return TRUE;
	t0 = !qc::MG_WorldCampaign();
	if (!QI(t0))
	{
		t1 = !self->items;
	}
	if (t0 || t1)
	{
		return G->TRUE_;
	}
	// if(player.classname != "player" || (self.items & player.items) != self.items) {
	t0 = QCPP_SNE(E(player)->classname, QSTR(53483, "player"));
	if (!QI(t0))
	{
		t1 = (float)((int)self->items & (int)E(player)->items);
		t1 = t1 != self->items;
	}
	if (t0 || t1)
	{
		// if(time >= self.attack_finished) {
		if (G->time >= self->attack_finished)
		{
			// self.attack_finished = time + 2;
			self.set (&qfields::attack_finished, G->time + 2.0f);
			// sound(self, CHAN_VOICE, self.noise3, 1, ATTN_NORM);
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise3.bits ()), 1.0f, G->TRUE_);
			// if(player.classname == "player") {
			if (QCPP_SEQ(E(player)->classname, QSTR(53483, "player")))
			{
				// string text = self.items == IT_KEY1 ? "$qc_need_silver_key" : "$qc_need_gold_key";
				if (self->items == G->SPAWNFLAG_SF_AI_BBOX_CHECK_)
				{
					ternary = QSTR(55504, "$qc_need_silver_key");
				}
				else
				{
					ternary = QSTR(55505, "$qc_need_gold_key");
				}
				text = ternary;
				// if(self.worldtype == 2) text = self.items == IT_KEY1 ? "$qc_need_silver_keycard" : "$qc_need_gold_keycard";
				if (self->worldtype == 2.0f)
				{
					if (self->items == G->SPAWNFLAG_SF_AI_BBOX_CHECK_)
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
				else if (self->worldtype == 1.0f)
				{
					if (self->items == G->SPAWNFLAG_SF_AI_BBOX_CHECK_)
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
		return 0.0f;
	}
	// if(!MGH_Active()) player.items = player.items - self.items;
	t0 = qc::MGH_Active();
	if (!QI(t0))
	{
		t0 = E(player)->items - self->items;
		Ent (player).set (&qfields::items, t0);
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_mg_triggers.qc:577
void MG_ButtonInit ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_ButtonInit, 4);
	const Ent self = game::self ();
	// if(self.spawnflags & 16) self.items = IT_KEY1;
	if ((float)((int)self->spawnflags & (int)16.0f) != 0.0f)
	{
		self.set (&qfields::items, G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
	}
	// if(self.spawnflags & 8) self.items = IT_KEY2;
	if ((float)((int)self->spawnflags & (int)8.0f) != 0.0f)
	{
		self.set (&qfields::items, G->QVR_VRBITS0_MAINHAND_BUSY_);
	}
	// self.worldtype = world.worldtype;
	self.set (&qfields::worldtype, E(G->world)->worldtype);
	// if(self.worldtype == 2) { self.noise3 = "doors/basetry.wav"; self.noise4 = "doors/baseuse.wav"; }
	if (self->worldtype == 2.0f)
	{
		self.set (&qfields::noise3, game::Str (QSTR(55510, "doors/basetry.wav")));
		self.set (&qfields::noise4, game::Str (QSTR(55511, "doors/baseuse.wav")));
		// else if(self.worldtype == 1) { self.noise3 = "doors/runetry.wav"; self.noise4 = "doors/runeuse.wav"; }
	}
	else if (self->worldtype == 1.0f)
	{
		self.set (&qfields::noise3, game::Str (QSTR(55512, "doors/runetry.wav")));
		self.set (&qfields::noise4, game::Str (QSTR(55513, "doors/runeuse.wav")));
		// else { self.noise3 = "doors/medtry.wav"; self.noise4 = "doors/meduse.wav"; }
	}
	else
	{
		self.set (&qfields::noise3, game::Str (QSTR(55514, "doors/medtry.wav")));
		self.set (&qfields::noise4, game::Str (QSTR(55515, "doors/meduse.wav")));
		// precache_sound(self.noise3); precache_sound(self.noise4);
	}
	QBUILTIN(qb::precache_sound, self->noise3.bits ());
	QBUILTIN(qb::precache_sound, self->noise4.bits ());
	// };
}

// vr_mg_triggers.qc:590
void MG_trigger_explosion_activate ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_trigger_explosion_activate, 4);
	// activator = self.enemy;
	G->activator = E(G->self)->enemy;
	// self.delay = 0;
	game::self ().set (&qfields::delay, 0.0f);
	// SUB_UseTargets();
	qc::SUB_UseTargets();
	// if(!(self.spawnflags & 1)) T_RadiusDamage(self, world, 120, self);
	if (!QI((float)((int)E(G->self)->spawnflags & (int)1.0f)))
	{
		qc::T_RadiusDamage(G->self.ofs (), G->world.ofs (), 120.0f, G->self.ofs ());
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
}

// vr_mg_triggers.qc:602
void MG_trigger_explosion_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_trigger_explosion_use, 5);
	// self.enemy = activator;
	game::self ().set (&qfields::enemy, G->activator);
	// if(self.delay > 0) { self.think = MG_trigger_explosion_activate; self.nextthink = time + self.delay; }
	if (E(G->self)->delay > 0.0f)
	{
		game::self ().set (&qfields::think, G->MG_trigger_explosion_activate);
		game::self ().set (&qfields::nextthink, G->time + E(G->self)->delay);
		// };
		return;
	}
	// else MG_trigger_explosion_activate();
	qc::MG_trigger_explosion_activate();
	// };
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
