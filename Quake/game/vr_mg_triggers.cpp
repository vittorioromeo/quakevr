// vr_mg_triggers.cpp -- the game code of QuakeC's vr_mg_triggers.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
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
namespace fld
{
constexpr int classname = 28;
constexpr int targetname = 91;
constexpr int delay = 512;
} // namespace fld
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
constexpr int SUB_Null = 879;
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
	if (!QI (qc::MG_WorldGuard (self)))
	{
		return 0.0f;
	}
	return float (!qc::VR_SF_SpawnInhibited (self));
}

// vr_mg_triggers.qc:26
float MG_MessageAll (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_MessageAll);
	float ternary;
	if (!QI (qc::MG_WorldCampaign ()))
	{
		return 0.0f;
	}
	if (qc::MG3_Campaign () != 0.0f)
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
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && p)
	{
		qc::centerprint (Ent (p), text);
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
}

// vr_mg_triggers.qc:34
float MG_CountTargets (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_CountTargets);
	float count = 0.0f;
	int t = bi::find (G->world, fld::targetname, E (e)->target).ofs ();
	while (frame.turn () && t)
	{
		if (QI (QCPP_SNE (E (t)->classname, qstr::delayeduse)))
		{
			count = count + 1.0f;
		}
		t = bi::find (Ent (t), fld::targetname, E (e)->target).ofs ();
	}
	return count;
}

// vr_mg_triggers.qc:40
void MG_CounterMessage (Ent self, float count)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_CounterMessage);
	if ((QCPP_SNE (E (G->activator)->classname, qstr::player) && !qc::MG_MessageAll (self)) ||
	    (float)((int)self->spawnflags & (int)1.0f))
	{
		return;
	}
	if (count >= 4.0f)
	{
		qc::MG_PrintAll (qstr::qc_more_go);
		return;
	}
	if (count == 3.0f)
	{
		qc::MG_PrintAll (qstr::qc_three_more);
		return;
	}
	if (count == 2.0f)
	{
		qc::MG_PrintAll (qstr::qc_two_more);
		return;
	}
	if (count == 1.0f)
	{
		qc::MG_PrintAll (qstr::qc_one_more);
		return;
	}
	qc::MG_PrintAll (qstr::qc_sequence_completed);
}

// vr_mg_triggers.qc:48
void MG_counter_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_counter_use);
	const Ent self = game::self ();
	self.set (&qfields::count, self->count + -1.0f);
	if (self->count < 0.0f)
	{
		return;
	}
	qc::MG_CounterMessage (self, self->count);
	if (self->count != 0.0f)
	{
		return;
	}
	self.set (&qfields::enemy, G->activator);
	if ((float)((int)self->spawnflags & (int)2.0f) != 0.0f)
	{
		self.set (&qfields::count, self->wait);
	}
	qc::multi_trigger ();
}

// vr_mg_triggers.qc:57
void MG_counter_timed_think (Ent self)
{
	const FnFrame frame (fnum::MG_counter_timed_think);
	self.set (&qfields::count, self->cnt);
}

// vr_mg_triggers.qc:58
void MG_counter_timed_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_counter_timed_use);
	const Ent self = game::self ();
	self.set (&qfields::count, self->count + -1.0f);
	if (self->count < 0.0f)
	{
		return;
	}
	self.set (&qfields::nextthink, G->time + self->delay);
	qc::MG_CounterMessage (self, self->count);
	if (self->count != 0.0f)
	{
		return;
	}
	self.set (&qfields::enemy, G->activator);
	self.set (&qfields::delay, 0.0f);
	self.set (&qfields::nextthink, -1.0f);
	self.set (&qfields::think, game::Fn (fnum::SUB_Null));
	qc::multi_trigger ();
	bi::remove (G->self);
}

/*QUAKED trigger_counter_timed (.5 .5 .5) (-8 -8 -8) (8 8 8) nomessage
Authored timed sequence. Count defaults to 2, delay is the inactivity timeout (default 2 seconds); completion fires targets immediately once.
*/
// vr_mg_triggers.qc:74
void trigger_counter_timed (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_counter_timed);
	if (!QI (qc::MG_TriggerGuard (self)))
	{
		return;
	}
	self.set (&qfields::wait, -1.0f);
	if (!QI (self->count))
	{
		self.set (&qfields::count, 2.0f);
	}
	if (!QI (self->delay))
	{
		self.set (&qfields::delay, 2.0f);
	}
	self.set (&qfields::cnt, self->count);
	self.set (&qfields::use, game::Fn (fnum::MG_counter_timed_use));
	self.set (&qfields::think, game::Fn (fnum::MG_counter_timed_think));
}

// vr_mg_triggers.qc:83
void MG_repeater_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_repeater_think);
	const Ent self = game::self ();
	G->activator = self->enemy;
	qc::SUB_UseTargets ();
	self.set (&qfields::nextthink, (G->time + self->wait) + (self->pausetime * qbi::random ()));
}

// vr_mg_triggers.qc:88
void MG_repeater_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_repeater_use);
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		self.set (&qfields::spawnflags, self->spawnflags - 1.0f);
		self.set (&qfields::nextthink, 0.0f);
		self.set (&qfields::think, game::Fn (fnum::SUB_Null));
		return;
	}
	self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)1.0f));
	self.set (&qfields::enemy, G->activator);
	self.set (&qfields::nextthink, (G->time + self->wait) + (self->pausetime * qbi::random ()));
	self.set (&qfields::think, game::Fn (fnum::MG_repeater_think));
}

/*QUAKED trigger_repeater (.5 .5 .5) (-8 -8 -8) (8 8 8) start_on
Toggle target repeater. Wait defaults to 1 second; pausetime adds random interval jitter. Start-on schedules its first activation after that interval.
*/
// vr_mg_triggers.qc:102
void trigger_repeater (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_repeater);
	if (!QI (qc::MG_TriggerGuard (self)))
	{
		return;
	}
	if (!QI (self->wait))
	{
		self.set (&qfields::wait, 1.0f);
	}
	self.set (&qfields::use, game::Fn (fnum::MG_repeater_use));
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		self.set (&qfields::nextthink, (G->time + self->wait) + (self->pausetime * qbi::random ()));
		self.set (&qfields::think, game::Fn (fnum::MG_repeater_think));
		return;
	}
	self.set (&qfields::nextthink, 0.0f);
	self.set (&qfields::think, game::Fn (fnum::SUB_Null));
}

// vr_mg_triggers.qc:111
void MG_changetarget_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_changetarget_use);
	int e = bi::find (G->world, fld::targetname, self->target).ofs ();
	while (frame.turn () && e)
	{
		Ent (e).set (&qfields::target, self->killtarget);
		e = bi::find (Ent (e), fld::targetname, self->target).ofs ();
	}
}

/*QUAKED trigger_changetarget (.5 .5 .5) (-8 -8 -8) (8 8 8)
Rewrite the target field of all entities named target to killtarget. Does not destroy those entities.
*/
// vr_mg_triggers.qc:118
void trigger_changetarget (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_changetarget);
	if (!QI (qc::MG_TriggerGuard (self)))
	{
		return;
	}
	if (QCPP_SNOT (self->target))
	{
		bi::objerror (qstr::missing_target);
	}
	if (QCPP_SNOT (self->killtarget))
	{
		bi::objerror (qstr::missing_target_to_change_to);
	}
	self.set (&qfields::use, game::Fn (fnum::MG_changetarget_use));
}

// vr_mg_triggers.qc:124
void MG_cleanup_corpses_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_cleanup_corpses_use);
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		int n = bi::nextent (Ent (e)).ofs ();
		if ((float)((int)E (e)->flags & (int)qk::FL_MONSTER) && (E (e)->health <= 0.0f))
		{
			bi::remove (Ent (e));
		}
		e = n;
	}
	bi::remove (self);
}

/*QUAKED trigger_cleanup_corpses (.5 .5 .5) (-8 -8 -8) (8 8 8)
Cooperative-only one-shot cleanup of dead monsters, including native ragdoll bodies; living monsters and players remain.
*/
// vr_mg_triggers.qc:136
void trigger_cleanup_corpses (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_cleanup_corpses);
	if (!QI (qc::MG_TriggerGuard (self)))
	{
		return;
	}
	if (!QI (G->coop))
	{
		bi::remove (self);
		return;
	}
	self.set (&qfields::use, game::Fn (fnum::MG_cleanup_corpses_use));
}

// vr_mg_triggers.qc:151
void MG_T_Shake ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_T_Shake);
	float hit;
	float starttime = E (G->self)->MG_storednextthink - E (G->self)->wait;
	if (G->intermission_running != 0.0f)
	{
		return;
	}
	if (G->time > E (G->self)->MG_storednextthink)
	{
		if (!QI ((float)((int)E (G->self)->spawnflags & (int)qk::MG_SILENT_SHAKE)))
		{
			qc::sound (G->self, qk::CHAN_VOICE, Str (QI (E (G->self)->noise1.bits ())), 1.0f, qk::ATTN_NORM);
		}
		return;
	}
	if (G->time < E (G->self)->delay)
	{
		hit = (G->time - starttime) / (E (G->self)->wait / 3.0f);
	}
	else
	{
		hit = 1.0f;
	}
	hit = E (G->self)->dmg * hit;
	int t = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && t)
	{
		if (E (t)->ishuman != 0.0f)
		{
			const SelfScope selfScope {Ent (t)};
			float intensity = qbi::min_ (1.0f, qbi::max_ (0.0f, hit / 10.0f));
			bi::haptic (qk::cVR_MainHand, 0.0f, 0.0549999997f, 35.0f, intensity);
			bi::haptic (qk::cVR_OffHand, 0.0f, 0.0549999997f, 35.0f, intensity);
		}
		t = bi::find (Ent (t), fld::classname, qstr::player).ofs ();
	}
	game::self ().set (&qfields::nextthink, G->time + 0.0500000007f);
}

// vr_mg_triggers.qc:206
void MG_screenshake_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_screenshake_use);
	// when to end
	self.set (&qfields::MG_storednextthink, G->time + self->wait);
	// how long to ramp up
	self.set (&qfields::delay, G->time + (self->wait / 3.0f));
	if (!QI ((float)((int)self->spawnflags & (int)qk::MG_SILENT_SHAKE)))
	{
		qc::sound (self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	}
	self.set (&qfields::think, game::Fn (fnum::MG_T_Shake));
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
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
	if (!QI (qc::MG_TriggerGuard (self)))
	{
		return;
	}
	if (!QI ((float)((int)self->spawnflags & (int)qk::MG_SILENT_SHAKE)))
	{
		self.set (&qfields::noise, qstr::misc_quake_wav);
		self.set (&qfields::noise1, qstr::misc_quakeend_wav);
		bi::precache_sound (self->noise);
		bi::precache_sound (self->noise1);
	}
	// no duration!
	if (!QI (self->wait))
	{
		self.set (&qfields::wait, 2.0f);
	}
	// no intensity!
	if (!QI (self->dmg))
	{
		self.set (&qfields::dmg, 3.0f);
	}
	self.set (&qfields::use, game::Fn (fnum::MG_screenshake_use));
}

// vr_mg_triggers.qc:250
void MG_trigger_sound_play (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_trigger_sound_play);
	if (QCPP_SNOT (self->noise))
	{
		return;
	}
	qc::sound (self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
}

/*QUAKED trigger_sound
*/
// vr_mg_triggers.qc:259
void trigger_sound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_sound);
	if (!QI (qc::MG_TriggerGuard (self)))
	{
		return;
	}
	if (QCPP_SNOT (self->noise))
	{
		bi::remove (self);
		return;
	}
	bi::precache_sound (self->noise);
	self.set (&qfields::use, game::Fn (fnum::MG_trigger_sound_play));
}

// vr_mg_triggers.qc:279
Ent MG_NextLightningTarget (Ent start, Str name)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_NextLightningTarget);
	int t0 = I (80525); // (read before written on a path: the VM's slot)
	int e = bi::find (start, fld::targetname, name).ofs ();
	while (frame.turn ())
	{
		if (e)
		{
			t0 = QI (QCPP_SEQ (E (e)->classname, qstr::delayeduse));
		}
		t0 = QI (QF (e) && QF (t0));
		if (!t0)
			break;
		e = bi::find (Ent (e), fld::targetname, name).ofs ();
	}
	return Ent (e);
}

// vr_mg_triggers.qc:285
void MG_play_lightning ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_play_lightning);
	float t7 = F (80529); // (read before written on a path: the VM's slot)
	glm::vec3 endpos, startpos;
	if (QCPP_SNOT (E (G->self)->target))
	{
		bi::dprint (qstr::lightning_has_no_target_nl);
		return;
	}
	float rt = 0.0f;
	if ((float)((int)E (G->self)->spawnflags & (int)qk::MG_LIGHTNING_RANDOM_TARGET) != 0.0f)
	{
		float cnt = qc::MG_CountTargets (G->self);
		if (cnt == 0.0f)
		{
			return;
		}
		rt = qbi::floor (cnt * qbi::random ());
	}
	// Note boolean reversal
	float triggertwice = (float)((int)E (G->self)->spawnflags & (int)qk::MG_LIGHTNING_TRIGGER_TARGETS_ONCE) != 0.0f
	                         ? 0.0f
	                         : 1.0f;
	// Note boolean reversal
	float activatetargets = (float)((int)E (G->self)->spawnflags & (int)qk::MG_LIGHTNING_NO_ACTIVATE_TARGET) != 0.0f
	                            ? 0.0f
	                            : 1.0f;
	int lightning_actor = G->activator.ofs ();
	float i = 0.0f;
	int t = qc::MG_NextLightningTarget (G->world, Str (QI (E (G->self)->target.bits ()))).ofs ();
	while (frame.turn () && t)
	{
		if ((float)((int)E (G->self)->spawnflags & (int)qk::MG_LIGHTNING_RANDOM_TARGET) != 0.0f)
		{
			if (i < rt)
			{
				t = qc::MG_NextLightningTarget (Ent (t), Str (QI (E (G->self)->target.bits ()))).ofs ();
				i = i + 1.0f;
				continue;
			}
			if (i > rt)
			{
				return;
			}
			i = i + 1.0f;
		}
		if ((float)((int)E (G->self)->spawnflags & (int)qk::MG_LIGHTNING_TRACE_BACKWARDS) != 0.0f)
		{
			bi::traceline (E (t)->origin, E (G->self)->origin, 1.0f, G->self);
			endpos = G->trace_endpos;
			startpos = E (t)->origin;
		}
		else
		{
			bi::traceline (E (G->self)->origin, E (t)->origin, 1.0f, G->self);
			endpos = G->trace_endpos;
			startpos = E (G->self)->origin;
		}
		int t6 = QI (!qc::MG3_Campaign ());
		if (!t6)
		{
			t7 = !(float)((int)E (G->self)->spawnflags & (int)qk::MG_LIGHTNING_SILENT);
		}
		if (QF (t6) || t7)
		{
			// Changed to CHAN_AUTO to allow more overlapping sounds
			qc::sound (Ent (t), qk::CHAN_AUTO, Str (QI (E (G->self)->noise.bits ())), E (G->self)->volume, qk::ATTN_NORM);
		}
		qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), E (G->self)->style);
		qc::WriteEntity (to::everyoneLossy (), Ent (t));
		// Native VR beam protocol disambiguator; world endpoint, no hand remap.
		qc::WriteByte (to::everyoneLossy (), 0.0f);
		qc::WriteCoord (to::everyoneLossy (), startpos.x);
		qc::WriteCoord (to::everyoneLossy (), startpos.y);
		qc::WriteCoord (to::everyoneLossy (), startpos.z);
		qc::WriteCoord (to::everyoneLossy (), endpos.x);
		qc::WriteCoord (to::everyoneLossy (), endpos.y);
		qc::WriteCoord (to::everyoneLossy (), endpos.z);
		if (E (G->self)->dmg != 0.0f)
		{
			qc::LightningDamage (startpos, endpos, G->self, E (G->self)->dmg);
		}
		if (activatetargets && E (t)->target.bits ())
		{
			{
				const SelfScope selfScope {Ent (t)};
				G->activator = Ent (lightning_actor);
				qc::SUB_UseTargets ();
				if (triggertwice != 0.0f)
				{
					float odelay = E (G->self)->delay;
					t7 = QF (QCPP_ADDRESS (G->self, fld::delay, 151048));
					QCPP_STOREP (QI (t7), QI (odelay + 0.200000003f));
					// Quickly turn on and off
					qc::SUB_UseTargets ();
					game::self ().set (&qfields::delay, odelay);
				}
			}
			G->activator = Ent (lightning_actor);
		}
		t = qc::MG_NextLightningTarget (Ent (t), Str (QI (E (G->self)->target.bits ()))).ofs ();
	}
}

// vr_mg_triggers.qc:377
void trigger_lightning (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_lightning);
	float t0, t1;
	t0 = qc::MG_TriggerGuard (self);
	if (!QI (t0))
	{
		return;
	}
	if (QCPP_SNOT (self->noise))
	{
		self.set (&qfields::noise, qstr::misc_power_wav);
	}
	bi::precache_sound (self->noise);
	self.set (&qfields::use, game::Fn (fnum::MG_play_lightning));
	t0 = self->style;
	goto s151085;
	for (;;)
	{
		frame.loop ();
		self.set (&qfields::style, TE_LIGHTNING3);
		break;
	s151079:
		frame.loop ();
		self.set (&qfields::style, TE_LIGHTNING1);
		break;
	s151082:
		frame.loop ();
		self.set (&qfields::style, TE_LIGHTNING2);
		break;
	s151085:
		if (!(t0 != 0.0f))
			continue;
		if (t0 == 1.0f)
			goto s151079;
		if (t0 == 2.0f)
			goto s151082;
	}
	if (!QI (self->volume))
	{
		self.set (&qfields::volume, 1.0f);
	}
	t0 = qc::MG3_Campaign ();
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)self->spawnflags & (int)qk::MG_LIGHTNING_SILENT);
	}
	if (t0 && t1)
	{
		self.set (&qfields::volume, 0.0f);
	}
}

// vr_mg_triggers.qc:411
void MG_SUB_FadeTargets (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_SUB_FadeTargets);
	int t;
	float count = 0.0f;
	if (QI (QCPP_SNE (self->target, I (616))))
	{
		if (!QI (self->state))
		{
			t = G->world.ofs ();
			t = bi::find (Ent (t), fld::targetname, self->target).ofs ();
			while (frame.turn () && t)
			{
				Ent (t).set (&qfields::alpha, 1.0f);
				t = bi::find (Ent (t), fld::targetname, self->target).ofs ();
			}
			// Don't repeat this initialization after the first think.
			self.set (&qfields::state, 1.0f);
		}
		t = G->world.ofs ();
		t = bi::find (Ent (t), fld::targetname, self->target).ofs ();
		while (frame.turn () && t)
		{
			if (E (t)->health <= 0.0f)
			{
				if (E (t)->alpha > 0.00100000005f)
				{
					Ent (t).set (&qfields::alpha, qbi::max_ (0.00100000005f, E (t)->alpha - (G->frametime / self->delay)));
					count = count + 1.0f;
				}
				else
				{
					bi::dprint (qstr::fade_complete_removing);
					bi::dprint (E (t)->classname);
					bi::dprint (qstr::nl);
					bi::remove (Ent (t));
				}
			}
			else
			{
				bi::dprint (qstr::target_is_still_alive_nl);
			}
			t = bi::find (Ent (t), fld::targetname, self->target).ofs ();
		}
	}
	if (count > 0.0f)
	{
		self.set (&qfields::nextthink, G->time);
		return;
	}
	bi::remove (self);
	bi::dprint (qstr::removed_fade_manager_nl);
}

// vr_mg_triggers.qc:469
void MG_spawn_fade_manager (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_spawn_fade_manager);
	int fademanager = bi::spawn ().ofs ();
	bi::dprint (qstr::spawn_fade_manager_nl);
	Ent (fademanager).set (&qfields::think, game::Fn (fnum::MG_SUB_FadeTargets));
	Ent (fademanager).set (&qfields::nextthink, G->time);
	Ent (fademanager).set (&qfields::target, self->target);
	// use delay to determine fade time, default to 1
	Ent (fademanager).set (&qfields::delay, self->delay);
}

// vr_mg_triggers.qc:480
void trigger_fade (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_fade);
	if (!QI (qc::MG_TriggerGuard (self)))
	{
		return;
	}
	self.set (&qfields::use, game::Fn (fnum::MG_spawn_fade_manager));
	if (!QI (self->delay))
	{
		// delay determines fade time
		self.set (&qfields::delay, 1.0f);
	}
}

// vr_mg_triggers.qc:513
void MG_SUB_FreezeTargets (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_SUB_FreezeTargets);
	if (QI (QCPP_SNE (self->target, I (616))))
	{
		int t = G->world.ofs ();
		while (frame.turn ())
		{
			t = bi::find (Ent (t), fld::targetname, self->target).ofs ();
			if (!t)
			{
				return;
			}
			// check if already frozen
			if (!QI (E (t)->MG_is_frozen))
			{
				Ent (t).set (&qfields::MG_storednextthink, E (t)->nextthink);
				Ent (t).set (&qfields::MG_storedthink, E (t)->think);
				Ent (t).set (&qfields::nextthink, G->time);
				Ent (t).set (&qfields::think, game::Fn (fnum::SUB_Null));
				Ent (t).set (&qfields::MG_is_frozen, 1.0f);
				continue;
			}
			Ent (t).set (&qfields::nextthink, E (t)->MG_storednextthink);
			Ent (t).set (&qfields::think, E (t)->MG_storedthink);
			Ent (t).set (&qfields::MG_storednextthink, -1.0f);
			Ent (t).set (&qfields::MG_is_frozen, 0.0f);
		}
	}
}

// vr_mg_triggers.qc:551
void trigger_freeze (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_freeze);
	if (!QI (qc::MG_TriggerGuard (self)))
	{
		return;
	}
	self.set (&qfields::use, game::Fn (fnum::MG_SUB_FreezeTargets));
}

// vr_mg_triggers.qc:559
float MG_ButtonCanTouch (Ent self, Ent player)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_ButtonCanTouch);
	float t1 = F (80529); // (read before written on a path: the VM's slot)
	float t0 = !qc::MG_WorldCampaign ();
	if (!QI (t0))
	{
		t1 = !self->items;
	}
	if (t0 || t1)
	{
		return 1.0f;
	}
	t0 = QCPP_SNE (E (player)->classname, qstr::player);
	if (!QI (t0))
	{
		t1 = (float)((int)self->items & (int)E (player)->items);
		t1 = t1 != self->items;
	}
	if (t0 || t1)
	{
		if (G->time >= self->attack_finished)
		{
			self.set (&qfields::attack_finished, G->time + 2.0f);
			qc::sound (self, qk::CHAN_VOICE, self->noise3, 1.0f, qk::ATTN_NORM);
			if (QCPP_SEQ (E (player)->classname, qstr::player))
			{
				int text = self->items == qk::IT_KEY1 ? qstr::qc_need_silver_key.id () : qstr::qc_need_gold_key.id ();
				if (self->worldtype == 2.0f)
				{
					text = self->items == qk::IT_KEY1 ? qstr::qc_need_silver_keycard.id ()
					                                  : qstr::qc_need_gold_keycard.id ();
				}
				else if (self->worldtype == 1.0f)
				{
					text = self->items == qk::IT_KEY1 ? qstr::qc_need_silver_runekey.id ()
					                                  : qstr::qc_need_gold_runekey.id ();
				}
				qc::centerprint (player, Str (text));
			}
		}
		return 0.0f;
	}
	if (!QI (qc::MGH_Active ()))
	{
		player.set (&qfields::items, E (player)->items - self->items);
	}
	return 1.0f;
}

// vr_mg_triggers.qc:577
void MG_ButtonInit (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_ButtonInit);
	if ((float)((int)self->spawnflags & (int)16.0f) != 0.0f)
	{
		self.set (&qfields::items, qk::IT_KEY1);
	}
	if ((float)((int)self->spawnflags & (int)8.0f) != 0.0f)
	{
		self.set (&qfields::items, qk::IT_KEY2);
	}
	self.set (&qfields::worldtype, E (G->world)->worldtype);
	if (self->worldtype == 2.0f)
	{
		self.set (&qfields::noise3, qstr::doors_basetry_wav);
		self.set (&qfields::noise4, qstr::doors_baseuse_wav);
	}
	else if (self->worldtype == 1.0f)
	{
		self.set (&qfields::noise3, qstr::doors_runetry_wav);
		self.set (&qfields::noise4, qstr::doors_runeuse_wav);
	}
	else
	{
		self.set (&qfields::noise3, qstr::doors_medtry_wav);
		self.set (&qfields::noise4, qstr::doors_meduse_wav);
	}
	bi::precache_sound (self->noise3);
	bi::precache_sound (self->noise4);
}

// vr_mg_triggers.qc:590
void MG_trigger_explosion_activate ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_trigger_explosion_activate);
	G->activator = E (G->self)->enemy;
	game::self ().set (&qfields::delay, 0.0f);
	qc::SUB_UseTargets ();
	if (!QI ((float)((int)E (G->self)->spawnflags & (int)1.0f)))
	{
		qc::T_RadiusDamage (G->self, G->world, 120.0f, G->self);
	}
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION);
	qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	qc::BecomeExplosion (game::self ());
}

// vr_mg_triggers.qc:602
void MG_trigger_explosion_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_trigger_explosion_use);
	game::self ().set (&qfields::enemy, G->activator);
	if (E (G->self)->delay > 0.0f)
	{
		game::self ().set (&qfields::think, game::Fn (fnum::MG_trigger_explosion_activate));
		game::self ().set (&qfields::nextthink, G->time + E (G->self)->delay);
		return;
	}
	qc::MG_trigger_explosion_activate ();
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
