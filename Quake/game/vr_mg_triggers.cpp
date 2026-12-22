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
#include "vr_to.h"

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
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm delayeduse {54049}; // "DelayedUse"
constexpr game::StrImm doors_basetry_wav {55510}; // "doors/basetry.wav"
constexpr game::StrImm doors_baseuse_wav {55511}; // "doors/baseuse.wav"
constexpr game::StrImm doors_medtry_wav {55514}; // "doors/medtry.wav"
constexpr game::StrImm doors_meduse_wav {55515}; // "doors/meduse.wav"
constexpr game::StrImm doors_runetry_wav {55512}; // "doors/runetry.wav"
constexpr game::StrImm doors_runeuse_wav {55513}; // "doors/runeuse.wav"
constexpr game::StrImm fade_complete_removing {55500}; // "fade complete, removing "
constexpr game::StrImm lightning_has_no_target_nl {55498}; // "lightning has no target!\n"
constexpr game::StrImm misc_power_wav {55499}; // "misc/power.wav"
constexpr game::StrImm misc_quake_wav {55496}; // "misc/quake.wav"
constexpr game::StrImm misc_quakeend_wav {55497}; // "misc/quakeend.wav"
constexpr game::StrImm missing_target {55493}; // "Missing target."
constexpr game::StrImm missing_target_to_change_to {55494}; // "Missing target to change to."
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm qc_more_go {55488}; // "$qc_more_go"
constexpr game::StrImm qc_need_gold_key {55505}; // "$qc_need_gold_key"
constexpr game::StrImm qc_need_gold_keycard {55507}; // "$qc_need_gold_keycard"
constexpr game::StrImm qc_need_gold_runekey {55509}; // "$qc_need_gold_runekey"
constexpr game::StrImm qc_need_silver_key {55504}; // "$qc_need_silver_key"
constexpr game::StrImm qc_need_silver_keycard {55506}; // "$qc_need_silver_keycard"
constexpr game::StrImm qc_need_silver_runekey {55508}; // "$qc_need_silver_runekey"
constexpr game::StrImm qc_one_more {55491}; // "$qc_one_more"
constexpr game::StrImm qc_sequence_completed {55492}; // "$qc_sequence_completed"
constexpr game::StrImm qc_three_more {55489}; // "$qc_three_more"
constexpr game::StrImm qc_two_more {55490}; // "$qc_two_more"
constexpr game::StrImm removed_fade_manager_nl {55502}; // "removed fade manager\n"
constexpr game::StrImm spawn_fade_manager_nl {55503}; // "spawn fade manager\n"
constexpr game::StrImm target_is_still_alive_nl {55501}; // "target is still alive\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_mg_triggers.qc:22
float MG_TriggerGuard (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_TriggerGuard);
	float t0;
	// if(!MG_WorldGuard()) return FALSE;
	t0 = qc::MG_WorldGuard (self);
	if (!QI (t0))
	{
		return 0.0f;
	}
	// return !VR_SF_SpawnInhibited();
	t0 = !qc::VR_SF_SpawnInhibited (self);
	return t0;
}

// vr_mg_triggers.qc:26
float MG_MessageAll (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_MessageAll);
	float ternary, t0;
	// if(!MG_WorldCampaign()) return FALSE;
	t0 = qc::MG_WorldCampaign ();
	if (!QI (t0))
	{
		return 0.0f;
	}
	// return MG3_Campaign() ? (e.spawnflags & 8388608) : (e.spawnflags & 2097152);
	t0 = qc::MG3_Campaign () != 0.0f;
	if (QI (t0))
	{
		ternary = (float)((int)E (e)->spawnflags & (int)8388608.0f);
		return ternary;
	}
	ternary = (float)((int)E (e)->spawnflags & (int)2097152.0f);
	return ternary;
}

// vr_mg_triggers.qc:30
void MG_PrintAll (Str text)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_PrintAll);
	int p;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// while(p) { centerprint(p, text); p = VR_NextPlayer(p); }
	for (;;)
	{
		frame.loop ();
		if (!p)
			break;
		qc::centerprint (Ent (p), text);
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	// };
}

// vr_mg_triggers.qc:34
float MG_CountTargets (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_CountTargets);
	float count;
	int t;
	// float count = 0;
	count = 0.0f;
	// entity t = find(world, targetname, e.target);
	t = bi::find (G->world, fld::targetname, E (e)->target).ofs ();
	// while(t) { if(t.classname != "DelayedUse") count++; t = find(t, targetname, e.target); }
	for (;;)
	{
		frame.loop ();
		if (!t)
			break;
		if (QI (QCPP_SNE (E (t)->classname, qstr::delayeduse)))
		{
			count = count + 1.0f;
		}
		t = bi::find (Ent (t), fld::targetname, E (e)->target).ofs ();
	}
	// return count;
	return count;
}

// vr_mg_triggers.qc:40
void MG_CounterMessage (Ent self, float count)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_CounterMessage);
	float t1 = F (80529); // (read before written on a path: the VM's slot)
	int t0;
	// if((activator.classname != "player" && !MG_MessageAll(self)) || (self.spawnflags & 1)) return;
	t0 = QI (QCPP_SNE (E (G->activator)->classname, qstr::player));
	if (t0)
	{
		t1 = !qc::MG_MessageAll (self);
	}
	t0 = QI (QF (t0) && t1);
	if (!t0)
	{
		t1 = (float)((int)self->spawnflags & (int)1.0f);
	}
	if (QF (t0) || t1)
	{
		return;
	}
	// if(count >= 4) MG_PrintAll("$qc_more_go");
	if (count >= 4.0f)
	{
		qc::MG_PrintAll (qstr::qc_more_go);
		// };
		return;
	}
	// else if(count == 3) MG_PrintAll("$qc_three_more");
	if (count == 3.0f)
	{
		qc::MG_PrintAll (qstr::qc_three_more);
		// };
		return;
	}
	// else if(count == 2) MG_PrintAll("$qc_two_more");
	if (count == 2.0f)
	{
		qc::MG_PrintAll (qstr::qc_two_more);
		// };
		return;
	}
	// else if(count == 1) MG_PrintAll("$qc_one_more");
	if (count == 1.0f)
	{
		qc::MG_PrintAll (qstr::qc_one_more);
		// };
		return;
	}
	// else MG_PrintAll("$qc_sequence_completed");
	qc::MG_PrintAll (qstr::qc_sequence_completed);
	// };
}

// vr_mg_triggers.qc:48
void MG_counter_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_counter_use);
	const Ent self = game::self ();
	// self.count--;
	self.set (&qfields::count, self->count + -1.0f);
	// if(self.count < 0) return;
	if (self->count < 0.0f)
	{
		return;
	}
	// MG_CounterMessage(self.count);
	qc::MG_CounterMessage (self, self->count);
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
	qc::multi_trigger ();
	// };
}

// vr_mg_triggers.qc:57
void MG_counter_timed_think (Ent self)
{
	const FnFrame frame (fnum::MG_counter_timed_think);
	// void() MG_counter_timed_think = { self.count = self.cnt; };
	self.set (&qfields::count, self->cnt);
}

// vr_mg_triggers.qc:58
void MG_counter_timed_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_counter_timed_use);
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
	qc::MG_CounterMessage (self, self->count);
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
	qc::multi_trigger ();
	// remove(self);
	bi::remove (G->self);
	// };
}

/*QUAKED trigger_counter_timed (.5 .5 .5) (-8 -8 -8) (8 8 8) nomessage
Authored timed sequence. Count defaults to 2, delay is the inactivity timeout (default 2 seconds); completion fires targets immediately once.
*/
// vr_mg_triggers.qc:74
void trigger_counter_timed (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_counter_timed);
	float t0;
	// if(!MG_TriggerGuard()) return;
	t0 = qc::MG_TriggerGuard (self);
	if (!QI (t0))
	{
		return;
	}
	// self.wait = -1;
	self.set (&qfields::wait, -1.0f);
	// if(!self.count) self.count = 2;
	if (!QI (self->count))
	{
		self.set (&qfields::count, 2.0f);
	}
	// if(!self.delay) self.delay = 2;
	if (!QI (self->delay))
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
	const FnFrame frame (fnum::MG_repeater_think);
	const Ent self = game::self ();
	float t0, t1;
	// activator = self.enemy;
	G->activator = self->enemy;
	// SUB_UseTargets();
	qc::SUB_UseTargets ();
	// self.nextthink = time + self.wait + self.pausetime * random();
	t0 = G->time + self->wait;
	t1 = self->pausetime;
	t1 = t1 * qbi::random ();
	t0 = t0 + t1;
	self.set (&qfields::nextthink, t0);
	// };
}

// vr_mg_triggers.qc:88
void MG_repeater_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_repeater_use);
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
	t1 = QI (self->pausetime);
	t1 = QI (QF (t1) * qbi::random ());
	t0 = t0 + QF (t1);
	self.set (&qfields::nextthink, t0);
	// self.think = MG_repeater_think;
	self.set (&qfields::think, G->MG_repeater_think);
	// };
}

/*QUAKED trigger_repeater (.5 .5 .5) (-8 -8 -8) (8 8 8) start_on
Toggle target repeater. Wait defaults to 1 second; pausetime adds random interval jitter. Start-on schedules its first activation after that interval.
*/
// vr_mg_triggers.qc:102
void trigger_repeater (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_repeater);
	float t0, t1;
	// if(!MG_TriggerGuard()) return;
	t0 = qc::MG_TriggerGuard (self);
	if (!QI (t0))
	{
		return;
	}
	// if(!self.wait) self.wait = 1;
	if (!QI (self->wait))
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
		t1 = t1 * qbi::random ();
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
void MG_changetarget_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_changetarget_use);
	int e;
	// entity e = find(world, targetname, self.target);
	e = bi::find (G->world, fld::targetname, self->target).ofs ();
	// while(e) { e.target = self.killtarget; e = find(e, targetname, self.target); }
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		Ent (e).set (&qfields::target, self->killtarget);
		e = bi::find (Ent (e), fld::targetname, self->target).ofs ();
	}
	// };
}

/*QUAKED trigger_changetarget (.5 .5 .5) (-8 -8 -8) (8 8 8)
Rewrite the target field of all entities named target to killtarget. Does not destroy those entities.
*/
// vr_mg_triggers.qc:118
void trigger_changetarget (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_changetarget);
	float t0;
	// if(!MG_TriggerGuard()) return;
	t0 = qc::MG_TriggerGuard (self);
	if (!QI (t0))
	{
		return;
	}
	// if(!self.target) objerror("Missing target.");
	if (QCPP_SNOT (self->target))
	{
		bi::objerror (qstr::missing_target);
	}
	// if(!self.killtarget) objerror("Missing target to change to.");
	if (QCPP_SNOT (self->killtarget))
	{
		bi::objerror (qstr::missing_target_to_change_to);
	}
	// self.use = MG_changetarget_use;
	self.set (&qfields::use, G->MG_changetarget_use);
	// };
}

// vr_mg_triggers.qc:124
void MG_cleanup_corpses_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_cleanup_corpses_use);
	float t0, t1;
	int e, n;
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e) {
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// entity n = nextent(e);
		n = bi::nextent (Ent (e)).ofs ();
		// if((e.flags & FL_MONSTER) && e.health <= 0) remove(e);
		t0 = (float)((int)E (e)->flags & (int)G->FL_MONSTER_);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (e)->health <= 0.0f;
		}
		if (t0 && t1)
		{
			bi::remove (Ent (e));
		}
		// e = n;
		e = n;
	}
	// }
	// remove(self);
	bi::remove (self);
	// };
}

/*QUAKED trigger_cleanup_corpses (.5 .5 .5) (-8 -8 -8) (8 8 8)
Cooperative-only one-shot cleanup of dead monsters, including native ragdoll bodies; living monsters and players remain.
*/
// vr_mg_triggers.qc:136
void trigger_cleanup_corpses (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_cleanup_corpses);
	float t0;
	// if(!MG_TriggerGuard()) return;
	t0 = qc::MG_TriggerGuard (self);
	if (!QI (t0))
	{
		return;
	}
	// if(!coop) { remove(self); return; }
	if (!QI (G->coop))
	{
		bi::remove (self);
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
	const FnFrame frame (fnum::MG_T_Shake);
	float starttime, hit, intensity;
	int t;
	// starttime = self.MG_storednextthink - self.wait;
	starttime = E (G->self)->MG_storednextthink - E (G->self)->wait;
	// if (intermission_running)
	if (G->intermission_running != 0.0f)
	{
		// return;
		return;
	}
	// if (time > self.MG_storednextthink)
	if (G->time > E (G->self)->MG_storednextthink)
	{
		// if (!(self.spawnflags & MG_SILENT_SHAKE))
		if (!QI ((float)((int)E (G->self)->spawnflags & (int)G->TRUE_)))
		{
			// sound (self, CHAN_VOICE, self.noise1, 1, ATTN_NORM);
			qc::sound (G->self, G->VR_ATT_DAGGER_, Str (QI (E (G->self)->noise1.bits ())), 1.0f, G->TRUE_);
		}
		// return;
		return;
	}
	// if (time < self.delay)
	if (G->time < E (G->self)->delay)
	{
		// hit = (time - starttime) / (self.wait/3);
		hit = (G->time - starttime) / (E (G->self)->wait / 3.0f);
		// else
		// hit = 1;
	}
	else
	{
		hit = 1.0f;
		// hit = self.dmg * hit;
	}
	hit = E (G->self)->dmg * hit;
	// t = VR_Player();
	t = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// while (t)
	for (;;)
	{
		frame.loop ();
		if (!t)
			break;
		// if(t.ishuman) {
		if (E (t)->ishuman != 0.0f)
		{
			// entity shaker = self;
			// self = t;
			const SelfScope selfScope {Ent (t)};
			// float intensity = min(1, max(0, hit / 10));
			intensity = qbi::min_ (1.0f, qbi::max_ (0.0f, hit / 10.0f));
			// haptic(cVR_MainHand, 0, 0.055, 35, intensity);
			bi::haptic (G->TRUE_, 0.0f, 0.0549999997f, 35.0f, intensity);
			// haptic(cVR_OffHand, 0, 0.055, 35, intensity);
			bi::haptic (G->cVR_OffHand, 0.0f, 0.0549999997f, 35.0f, intensity);
			// self = shaker;
		}
		// t = VR_NextPlayer(t);
		t = bi::find (Ent (t), fld::classname, qstr::player).ofs ();
	}
	// }
	// self.nextthink = time + 0.05;
	game::self ().set (&qfields::nextthink, G->time + 0.0500000007f);
	// };
}

// vr_mg_triggers.qc:206
void MG_screenshake_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_screenshake_use);
	// self.MG_storednextthink = time + self.wait; // when to end
	self.set (&qfields::MG_storednextthink, G->time + self->wait);
	// self.delay = time + (self.wait / 3); // how long to ramp up
	self.set (&qfields::delay, G->time + (self->wait / 3.0f));
	// if (!(self.spawnflags & MG_SILENT_SHAKE))
	if (!QI ((float)((int)self->spawnflags & (int)G->TRUE_)))
	{
		// sound (self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, self->noise, 1.0f, G->TRUE_);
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
void trigger_screenshake (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_screenshake);
	float t0;
	// if (!MG_TriggerGuard()) return;
	t0 = qc::MG_TriggerGuard (self);
	if (!QI (t0))
	{
		return;
	}
	// if (!(self.spawnflags & MG_SILENT_SHAKE))
	if (!QI ((float)((int)self->spawnflags & (int)G->TRUE_)))
	{
		// self.noise = "misc/quake.wav";
		self.set (&qfields::noise, qstr::misc_quake_wav);
		// self.noise1 = "misc/quakeend.wav";
		self.set (&qfields::noise1, qstr::misc_quakeend_wav);
		// precache_sound(self.noise);
		bi::precache_sound (self->noise);
		// precache_sound(self.noise1);
		bi::precache_sound (self->noise1);
	}
	// if (!self.wait) // no duration!
	if (!QI (self->wait))
	{
		// self.wait = 2;
		self.set (&qfields::wait, 2.0f);
	}
	// if (!self.dmg) // no intensity!
	if (!QI (self->dmg))
	{
		// self.dmg = 3;
		self.set (&qfields::dmg, 3.0f);
	}
	// self.use = MG_screenshake_use;
	self.set (&qfields::use, G->MG_screenshake_use);
	// }
}

// vr_mg_triggers.qc:250
void MG_trigger_sound_play (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_trigger_sound_play);
	// if (!self.noise)
	if (QCPP_SNOT (self->noise))
	{
		// return;
		return;
	}
	// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, self->noise, 1.0f, G->TRUE_);
	// };
}

/*QUAKED trigger_sound
*/
// vr_mg_triggers.qc:259
void trigger_sound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_sound);
	float t0;
	// if (!MG_TriggerGuard()) return;
	t0 = qc::MG_TriggerGuard (self);
	if (!QI (t0))
	{
		return;
	}
	// if (!self.noise) { remove(self); return; }
	if (QCPP_SNOT (self->noise))
	{
		bi::remove (self);
		return;
	}
	// precache_sound (self.noise);
	bi::precache_sound (self->noise);
	// self.use = MG_trigger_sound_play;
	self.set (&qfields::use, G->MG_trigger_sound_play);
	// };
}

// vr_mg_triggers.qc:279
Ent MG_NextLightningTarget (Ent start, Str name)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_NextLightningTarget);
	int t0 = I (80525); // (read before written on a path: the VM's slot)
	int e;
	// entity e = find(start,targetname,name);
	e = bi::find (start, fld::targetname, name).ofs ();
	// while(e && e.classname == "DelayedUse") e = find(e,targetname,name);
	for (;;)
	{
		frame.loop ();
		if (e)
		{
			t0 = QI (QCPP_SEQ (E (e)->classname, qstr::delayeduse));
		}
		t0 = QI (QF (e) && QF (t0));
		if (!t0)
			break;
		e = bi::find (Ent (e), fld::targetname, name).ofs ();
	}
	// return e;
	return Ent (e);
}

// vr_mg_triggers.qc:285
void MG_play_lightning ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_play_lightning);
	float t7 = F (80529); // (read before written on a path: the VM's slot)
	float rt, cnt, triggertwice, ternary, activatetargets, ternary_77504, i, odelay;
	int t, lightning_actor, t6;
	glm::vec3 endpos, startpos;
	// if (!self.target)
	if (QCPP_SNOT (E (G->self)->target))
	{
		// dprint("lightning has no target!\n");
		bi::dprint (qstr::lightning_has_no_target_nl);
		// return;
		return;
	}
	// float rt = 0;
	rt = 0.0f;
	// if(self.spawnflags & MG_LIGHTNING_RANDOM_TARGET)
	if ((float)((int)E (G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// float cnt = MG_CountTargets(self);
		cnt = qc::MG_CountTargets (G->self);
		// if(cnt == 0) return;
		if (cnt == 0.0f)
		{
			return;
		}
		// rt = floor(cnt * random());
		rt = qbi::floor (cnt * qbi::random ());
	}
	// float triggertwice = (self.spawnflags & MG_LIGHTNING_TRIGGER_TARGETS_ONCE) ? FALSE : TRUE; //Note boolean reversal
	if ((float)((int)E (G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		ternary = G->cVR_OffHand;
	}
	else
	{
		ternary = G->TRUE_;
	}
	triggertwice = ternary;
	// float activatetargets = (self.spawnflags & MG_LIGHTNING_NO_ACTIVATE_TARGET) ? FALSE : TRUE; //Note boolean reversal
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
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
	t = qc::MG_NextLightningTarget (G->world, Str (QI (E (G->self)->target.bits ()))).ofs ();
	// while(t)
	for (;;)
	{
		frame.loop ();
		if (!t)
			break;
		// if(self.spawnflags & MG_LIGHTNING_RANDOM_TARGET)
		if ((float)((int)E (G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			// if (i < rt){
			if (i < rt)
			{
				// t = MG_NextLightningTarget(t, self.target);
				t = qc::MG_NextLightningTarget (Ent (t), Str (QI (E (G->self)->target.bits ()))).ofs ();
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
		if ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// traceline(t.origin, self.origin, TRUE, self);
			bi::traceline (E (t)->origin, E (G->self)->origin, G->TRUE_, G->self);
			// endpos = trace_endpos;
			endpos = G->trace_endpos;
			// startpos = t.origin;
			startpos = E (t)->origin;
			// else
			// traceline(self.origin, t.origin, TRUE, self);
		}
		else
		{
			bi::traceline (E (G->self)->origin, E (t)->origin, G->TRUE_, G->self);
			// endpos = trace_endpos;
			endpos = G->trace_endpos;
			// startpos = self.origin;
			startpos = E (G->self)->origin;
			// if (!MG3_Campaign() || !(self.spawnflags & MG_LIGHTNING_SILENT))
		}
		t6 = QI (!qc::MG3_Campaign ());
		if (!t6)
		{
			t7 = !(float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
		}
		if (QF (t6) || t7)
		{
			// sound (t, CHAN_AUTO, self.noise, self.volume, ATTN_NORM); //Changed to CHAN_AUTO to allow more overlapping sounds
			qc::sound (Ent (t), G->cVR_OffHand, Str (QI (E (G->self)->noise.bits ())), E (G->self)->volume, G->TRUE_);
		}
		// WriteByte (MSG_BROADCAST, SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
		// WriteByte (MSG_BROADCAST, self.style);
		qc::WriteByte (to::everyoneLossy (), E (G->self)->style);
		// WriteEntity (MSG_BROADCAST, t);
		qc::WriteEntity (to::everyoneLossy (), Ent (t));
		// WriteByte(MSG_BROADCAST, 0); // Native VR beam protocol disambiguator; world endpoint, no hand remap.
		qc::WriteByte (to::everyoneLossy (), 0.0f);
		// WriteCoord (MSG_BROADCAST, startpos_x);
		qc::WriteCoord (to::everyoneLossy (), startpos.x);
		// WriteCoord (MSG_BROADCAST, startpos_y);
		qc::WriteCoord (to::everyoneLossy (), startpos.y);
		// WriteCoord (MSG_BROADCAST, startpos_z);
		qc::WriteCoord (to::everyoneLossy (), startpos.z);
		// WriteCoord (MSG_BROADCAST, endpos_x);
		qc::WriteCoord (to::everyoneLossy (), endpos.x);
		// WriteCoord (MSG_BROADCAST, endpos_y);
		qc::WriteCoord (to::everyoneLossy (), endpos.y);
		// WriteCoord (MSG_BROADCAST, endpos_z);
		qc::WriteCoord (to::everyoneLossy (), endpos.z);
		// if(self.dmg)
		if (E (G->self)->dmg != 0.0f)
		{
			// LightningDamage (startpos, endpos, self, self.dmg);
			qc::LightningDamage (startpos, endpos, G->self, E (G->self)->dmg);
		}
		// if(activatetargets && t.target)
		if (activatetargets && E (t)->target.bits ())
		{
			// oself = self;
			// self = t;
			{
				const SelfScope selfScope {Ent (t)};
				// activator = lightning_actor;
				G->activator = Ent (lightning_actor);
				// SUB_UseTargets();
				qc::SUB_UseTargets ();
				// if(triggertwice)
				if (triggertwice != 0.0f)
				{
					// float odelay = self.delay;
					odelay = E (G->self)->delay;
					// self.delay = odelay + 0.2;
					t7 = QF (QCPP_ADDRESS (G->self, fld::delay, 151048));
					QCPP_STOREP (QI (t7), QI (odelay + 0.200000003f));
					// SUB_UseTargets(); //Quickly turn on and off
					qc::SUB_UseTargets ();
					// self.delay = odelay;
					game::self ().set (&qfields::delay, odelay);
				}
				// self = oself;
			}
			// activator = lightning_actor;
			G->activator = Ent (lightning_actor);
		}
		// t = MG_NextLightningTarget(t, self.target);
		t = qc::MG_NextLightningTarget (Ent (t), Str (QI (E (G->self)->target.bits ()))).ofs ();
	}
	// }
	// };
}

// vr_mg_triggers.qc:377
void trigger_lightning (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_lightning);
	float t0, t1;
	// if (!MG_TriggerGuard()) return;
	t0 = qc::MG_TriggerGuard (self);
	if (!QI (t0))
	{
		return;
	}
	// if(!self.noise) self.noise = "misc/power.wav";
	if (QCPP_SNOT (self->noise))
	{
		self.set (&qfields::noise, qstr::misc_power_wav);
	}
	// precache_sound(self.noise);
	bi::precache_sound (self->noise);
	// self.use = MG_play_lightning;
	self.set (&qfields::use, G->MG_play_lightning);
	// switch(self.style)
	t0 = self->style;
	goto s151085;
	// self.style = TE_LIGHTNING3;
	for (;;)
	{
		frame.loop ();
		self.set (&qfields::style, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
		// break;
		break;
		// self.style = TE_LIGHTNING1;
	s151079:
		frame.loop ();
		self.set (&qfields::style, G->AID_LAVA_NAILS_);
		// break;
		break;
		// self.style = TE_LIGHTNING2;
	s151082:
		frame.loop ();
		self.set (&qfields::style, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// break;
		break;
		// switch(self.style)
	s151085:
		if (!(t0 != 0.0f))
			continue;
		if (t0 == 1.0f)
			goto s151079;
		if (t0 == 2.0f)
			goto s151082;
	}
	// if(!self.volume)
	if (!QI (self->volume))
	{
		// self.volume = 1;
		self.set (&qfields::volume, 1.0f);
	}
	// if(MG3_Campaign() && (self.spawnflags & MG_LIGHTNING_SILENT))
	t0 = qc::MG3_Campaign ();
	t1 = t0 != 0.0f;
	if (QI (t1))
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
void MG_SUB_FadeTargets (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_SUB_FadeTargets);
	float count;
	int t;
	// count = 0;
	count = 0.0f;
	// if (self.target != NULLSTR)
	if (QI (QCPP_SNE (self->target, I (616))))
	{
		// if(!self.state)
		if (!QI (self->state))
		{
			// t = world;
			t = G->world.ofs ();
			// t = find (t, targetname, self.target);
			t = bi::find (Ent (t), fld::targetname, self->target).ofs ();
			// while (t)
			for (;;)
			{
				frame.loop ();
				if (!t)
					break;
				// t.alpha = 1.0;
				Ent (t).set (&qfields::alpha, 1.0f);
				// t = find (t, targetname, self.target);
				t = bi::find (Ent (t), fld::targetname, self->target).ofs ();
			}
			// }
			// self.state = 1; // Don't repeat this initialization after the first think.
			self.set (&qfields::state, 1.0f);
		}
		// t = world;
		t = G->world.ofs ();
		// t = find (t, targetname, self.target);
		t = bi::find (Ent (t), fld::targetname, self->target).ofs ();
		// while (t)
		for (;;)
		{
			frame.loop ();
			if (!t)
				break;
			// if (t.health <= 0)
			if (E (t)->health <= 0.0f)
			{
				// if (t.alpha > 0.001)
				if (E (t)->alpha > 0.00100000005f)
				{
					// t.alpha = max(0.001, t.alpha - (frametime/self.delay));
					Ent (t).set (&qfields::alpha, qbi::max_ (0.00100000005f, E (t)->alpha - (G->frametime / self->delay)));
					// count = count + 1;
					count = count + 1.0f;
					// else
					// dprint("fade complete, removing ");
				}
				else
				{
					bi::dprint (qstr::fade_complete_removing);
					// dprint(t.classname);
					bi::dprint (E (t)->classname);
					// dprint("\n");
					bi::dprint (qstr::nl);
					// remove(t);
					bi::remove (Ent (t));
					// else
					// dprint ("target is still alive\n");
				}
			}
			else
			{
				bi::dprint (qstr::target_is_still_alive_nl);
				// t = find (t, targetname, self.target);
			}
			t = bi::find (Ent (t), fld::targetname, self->target).ofs ();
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
	bi::remove (self);
	// dprint("removed fade manager\n");
	bi::dprint (qstr::removed_fade_manager_nl);
	// };
}

// vr_mg_triggers.qc:469
void MG_spawn_fade_manager (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_spawn_fade_manager);
	int fademanager;
	// fademanager = spawn();
	fademanager = bi::spawn ().ofs ();
	// dprint("spawn fade manager\n");
	bi::dprint (qstr::spawn_fade_manager_nl);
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
void trigger_fade (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_fade);
	float t0;
	// if (!MG_TriggerGuard()) return;
	t0 = qc::MG_TriggerGuard (self);
	if (!QI (t0))
	{
		return;
	}
	// self.use = MG_spawn_fade_manager;
	self.set (&qfields::use, G->MG_spawn_fade_manager);
	// if (!self.delay)
	if (!QI (self->delay))
	{
		// self.delay = 1; // delay determines fade time
		self.set (&qfields::delay, 1.0f);
	}
	// };
}

// vr_mg_triggers.qc:513
void MG_SUB_FreezeTargets (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_SUB_FreezeTargets);
	int t;
	// if (self.target != NULLSTR)
	if (QI (QCPP_SNE (self->target, I (616))))
	{
		// t = world;
		t = G->world.ofs ();
		// t = find (t, targetname, self.target);
		for (;;)
		{
			frame.loop ();
			t = bi::find (Ent (t), fld::targetname, self->target).ofs ();
			// if (!t)
			if (!t)
			{
				// return;
				return;
			}
			// if (!(t.MG_is_frozen)) // check if already frozen
			if (!QI (E (t)->MG_is_frozen))
			{
				// t.MG_storednextthink = t.nextthink;
				Ent (t).set (&qfields::MG_storednextthink, E (t)->nextthink);
				// t.MG_storedthink = t.think;
				Ent (t).set (&qfields::MG_storedthink, E (t)->think);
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
			Ent (t).set (&qfields::nextthink, E (t)->MG_storednextthink);
			// t.think = t.MG_storedthink;
			Ent (t).set (&qfields::think, E (t)->MG_storedthink);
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
void trigger_freeze (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_freeze);
	float t0;
	// if (!MG_TriggerGuard()) return;
	t0 = qc::MG_TriggerGuard (self);
	if (!QI (t0))
	{
		return;
	}
	// self.use = MG_SUB_FreezeTargets;
	self.set (&qfields::use, G->MG_SUB_FreezeTargets);
	// };
}

// vr_mg_triggers.qc:559
float MG_ButtonCanTouch (Ent self, Ent player)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_ButtonCanTouch);
	float t1 = F (80529); // (read before written on a path: the VM's slot)
	float t0;
	int text, ternary, ternary_77502, ternary_77503;
	// if(!MG_WorldCampaign() || !self.items) return TRUE;
	t0 = !qc::MG_WorldCampaign ();
	if (!QI (t0))
	{
		t1 = !self->items;
	}
	if (t0 || t1)
	{
		return G->TRUE_;
	}
	// if(player.classname != "player" || (self.items & player.items) != self.items) {
	t0 = QCPP_SNE (E (player)->classname, qstr::player);
	if (!QI (t0))
	{
		t1 = (float)((int)self->items & (int)E (player)->items);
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
			qc::sound (self, G->VR_ATT_DAGGER_, self->noise3, 1.0f, G->TRUE_);
			// if(player.classname == "player") {
			if (QCPP_SEQ (E (player)->classname, qstr::player))
			{
				// string text = self.items == IT_KEY1 ? "$qc_need_silver_key" : "$qc_need_gold_key";
				if (self->items == G->SPAWNFLAG_SF_AI_BBOX_CHECK_)
				{
					ternary = qstr::qc_need_silver_key.id ();
				}
				else
				{
					ternary = qstr::qc_need_gold_key.id ();
				}
				text = ternary;
				// if(self.worldtype == 2) text = self.items == IT_KEY1 ? "$qc_need_silver_keycard" : "$qc_need_gold_keycard";
				if (self->worldtype == 2.0f)
				{
					if (self->items == G->SPAWNFLAG_SF_AI_BBOX_CHECK_)
					{
						ternary_77502 = qstr::qc_need_silver_keycard.id ();
					}
					else
					{
						ternary_77502 = qstr::qc_need_gold_keycard.id ();
					}
					text = ternary_77502;
					// else if(self.worldtype == 1) text = self.items == IT_KEY1 ? "$qc_need_silver_runekey" : "$qc_need_gold_runekey";
				}
				else if (self->worldtype == 1.0f)
				{
					if (self->items == G->SPAWNFLAG_SF_AI_BBOX_CHECK_)
					{
						ternary_77503 = qstr::qc_need_silver_runekey.id ();
					}
					else
					{
						ternary_77503 = qstr::qc_need_gold_runekey.id ();
					}
					text = ternary_77503;
				}
				// centerprint(player, text);
				qc::centerprint (player, Str (text));
			}
			// return FALSE;
		}
		return 0.0f;
	}
	// if(!MGH_Active()) player.items = player.items - self.items;
	t0 = qc::MGH_Active ();
	if (!QI (t0))
	{
		t0 = E (player)->items - self->items;
		player.set (&qfields::items, t0);
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_mg_triggers.qc:577
void MG_ButtonInit (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_ButtonInit);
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
	self.set (&qfields::worldtype, E (G->world)->worldtype);
	// if(self.worldtype == 2) { self.noise3 = "doors/basetry.wav"; self.noise4 = "doors/baseuse.wav"; }
	if (self->worldtype == 2.0f)
	{
		self.set (&qfields::noise3, qstr::doors_basetry_wav);
		self.set (&qfields::noise4, qstr::doors_baseuse_wav);
		// else if(self.worldtype == 1) { self.noise3 = "doors/runetry.wav"; self.noise4 = "doors/runeuse.wav"; }
	}
	else if (self->worldtype == 1.0f)
	{
		self.set (&qfields::noise3, qstr::doors_runetry_wav);
		self.set (&qfields::noise4, qstr::doors_runeuse_wav);
		// else { self.noise3 = "doors/medtry.wav"; self.noise4 = "doors/meduse.wav"; }
	}
	else
	{
		self.set (&qfields::noise3, qstr::doors_medtry_wav);
		self.set (&qfields::noise4, qstr::doors_meduse_wav);
		// precache_sound(self.noise3); precache_sound(self.noise4);
	}
	bi::precache_sound (self->noise3);
	bi::precache_sound (self->noise4);
	// };
}

// vr_mg_triggers.qc:590
void MG_trigger_explosion_activate ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_trigger_explosion_activate);
	// activator = self.enemy;
	G->activator = E (G->self)->enemy;
	// self.delay = 0;
	game::self ().set (&qfields::delay, 0.0f);
	// SUB_UseTargets();
	qc::SUB_UseTargets ();
	// if(!(self.spawnflags & 1)) T_RadiusDamage(self, world, 120, self);
	if (!QI ((float)((int)E (G->self)->spawnflags & (int)1.0f)))
	{
		qc::T_RadiusDamage (G->self, G->world, 120.0f, G->self);
	}
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
	qc::WriteByte (to::everyoneLossy (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	// BecomeExplosion();
	qc::BecomeExplosion (game::self ());
	// };
}

// vr_mg_triggers.qc:602
void MG_trigger_explosion_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_trigger_explosion_use);
	// self.enemy = activator;
	game::self ().set (&qfields::enemy, G->activator);
	// if(self.delay > 0) { self.think = MG_trigger_explosion_activate; self.nextthink = time + self.delay; }
	if (E (G->self)->delay > 0.0f)
	{
		game::self ().set (&qfields::think, G->MG_trigger_explosion_activate);
		game::self ().set (&qfields::nextthink, G->time + E (G->self)->delay);
		// };
		return;
	}
	// else MG_trigger_explosion_activate();
	qc::MG_trigger_explosion_activate ();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG_TriggerGuard ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG_TriggerGuard (game::self ());
}
void MG_MessageAll ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG_MessageAll (Ent (I (OFS_PARM0)));
}
void MG_PrintAll ()
{
	float* const qg = qcvm->globals;
	qc::MG_PrintAll (Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void MG_CountTargets ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG_CountTargets (Ent (I (OFS_PARM0)));
}
void MG_CounterMessage ()
{
	float* const qg = qcvm->globals;
	qc::MG_CounterMessage (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void MG_counter_use ()
{
	float* const qg = qcvm->globals;
	qc::MG_counter_use ();
	QCPP_DONEG ();
}
void MG_counter_timed_think ()
{
	float* const qg = qcvm->globals;
	qc::MG_counter_timed_think (game::self ());
	QCPP_DONEG ();
}
void MG_counter_timed_use ()
{
	float* const qg = qcvm->globals;
	qc::MG_counter_timed_use ();
	QCPP_DONEG ();
}
void trigger_counter_timed ()
{
	float* const qg = qcvm->globals;
	qc::trigger_counter_timed (game::self ());
	QCPP_DONEG ();
}
void MG_repeater_think ()
{
	float* const qg = qcvm->globals;
	qc::MG_repeater_think ();
	QCPP_DONEG ();
}
void MG_repeater_use ()
{
	float* const qg = qcvm->globals;
	qc::MG_repeater_use (game::self ());
	QCPP_DONEG ();
}
void trigger_repeater ()
{
	float* const qg = qcvm->globals;
	qc::trigger_repeater (game::self ());
	QCPP_DONEG ();
}
void MG_changetarget_use ()
{
	float* const qg = qcvm->globals;
	qc::MG_changetarget_use (game::self ());
	QCPP_DONEG ();
}
void trigger_changetarget ()
{
	float* const qg = qcvm->globals;
	qc::trigger_changetarget (game::self ());
	QCPP_DONEG ();
}
void MG_cleanup_corpses_use ()
{
	float* const qg = qcvm->globals;
	qc::MG_cleanup_corpses_use (game::self ());
	QCPP_DONEG ();
}
void trigger_cleanup_corpses ()
{
	float* const qg = qcvm->globals;
	qc::trigger_cleanup_corpses (game::self ());
	QCPP_DONEG ();
}
void MG_T_Shake ()
{
	float* const qg = qcvm->globals;
	qc::MG_T_Shake ();
	QCPP_DONEG ();
}
void MG_screenshake_use ()
{
	float* const qg = qcvm->globals;
	qc::MG_screenshake_use (game::self ());
	QCPP_DONEG ();
}
void trigger_screenshake ()
{
	float* const qg = qcvm->globals;
	qc::trigger_screenshake (game::self ());
	QCPP_DONEG ();
}
void MG_trigger_sound_play ()
{
	float* const qg = qcvm->globals;
	qc::MG_trigger_sound_play (game::self ());
	QCPP_DONEG ();
}
void trigger_sound ()
{
	float* const qg = qcvm->globals;
	qc::trigger_sound (game::self ());
	QCPP_DONEG ();
}
void MG_NextLightningTarget ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::MG_NextLightningTarget (Ent (I (OFS_PARM0)), Str (I (OFS_PARM1))).ofs ();
}
void MG_play_lightning ()
{
	float* const qg = qcvm->globals;
	qc::MG_play_lightning ();
	QCPP_DONEG ();
}
void trigger_lightning ()
{
	float* const qg = qcvm->globals;
	qc::trigger_lightning (game::self ());
	QCPP_DONEG ();
}
void MG_SUB_FadeTargets ()
{
	float* const qg = qcvm->globals;
	qc::MG_SUB_FadeTargets (game::self ());
	QCPP_DONEG ();
}
void MG_spawn_fade_manager ()
{
	float* const qg = qcvm->globals;
	qc::MG_spawn_fade_manager (game::self ());
	QCPP_DONEG ();
}
void trigger_fade ()
{
	float* const qg = qcvm->globals;
	qc::trigger_fade (game::self ());
	QCPP_DONEG ();
}
void MG_SUB_FreezeTargets ()
{
	float* const qg = qcvm->globals;
	qc::MG_SUB_FreezeTargets (game::self ());
	QCPP_DONEG ();
}
void trigger_freeze ()
{
	float* const qg = qcvm->globals;
	qc::trigger_freeze (game::self ());
	QCPP_DONEG ();
}
void MG_ButtonCanTouch ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG_ButtonCanTouch (game::self (), Ent (I (OFS_PARM0)));
}
void MG_ButtonInit ()
{
	float* const qg = qcvm->globals;
	qc::MG_ButtonInit (game::self ());
	QCPP_DONEG ();
}
void MG_trigger_explosion_activate ()
{
	float* const qg = qcvm->globals;
	qc::MG_trigger_explosion_activate ();
	QCPP_DONEG ();
}
void MG_trigger_explosion_use ()
{
	float* const qg = qcvm->globals;
	qc::MG_trigger_explosion_use ();
	QCPP_DONEG ();
}
} // namespace qct
