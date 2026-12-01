// cu_t_ctrl.cpp -- the game code of QuakeC's copper/cu_t_ctrl.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu_t.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_t_ctrl.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int cu_target3 = 4276;
constexpr int cu_target4 = 4277;
constexpr int target = 90;
constexpr int cu_target2 = 4275;
constexpr int count = 527;
constexpr int targetname = 91;
constexpr int cu_rand = 1085;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_trigger_relay_msg = 22493;
constexpr int cu_trigger_relay_release = 22494;
constexpr int cu_trigger_relay_use = 22495;
constexpr int cu_trigger_relay = 22496;
constexpr int cu_target_state_compare = 22497;
constexpr int cu_target_state_use = 22498;
constexpr int cu_target_state = 22499;
constexpr int cu_target_lock_do = 22500;
constexpr int cu_lock_targets = 22501;
constexpr int cu_unlock_targets = 22502;
constexpr int cu_target_lock_use = 22503;
constexpr int cu_target_lock = 22504;
constexpr int cu_counter_reset = 22505;
constexpr int cu_counter_use = 22506;
constexpr int cu_trigger_counter = 22507;
constexpr int cu_timer_think = 22508;
constexpr int cu_timer_use = 22509;
constexpr int cu_trigger_timer = 22510;
constexpr int cu_target_playercount_go = 22511;
constexpr int cu_target_playercount_go_delay = 22512;
constexpr int cu_target_playercount_use = 22513;
constexpr int cu_target_playercount = 22514;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm comparing_to {75960}; // "' comparing to '"
constexpr game::StrImm counter_has_reset {75968}; // "Counter has reset!"
constexpr game::StrImm in_timer_use_nl {75975}; // "in timer_use\n"
constexpr game::StrImm is_locked_nl {75966}; // " is locked\n"
constexpr game::StrImm is_unlocked_nl {75967}; // " is unlocked\n"
constexpr game::StrImm misc_talk_wav {54050}; // "misc/talk.wav"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm not_targeted_by_anything_nl {75958}; // "not targeted by anything\n"
constexpr game::StrImm only_1_more_to_go {75974}; // "Only 1 more to go ..."
constexpr game::StrImm only_2_more_to_go {75973}; // "Only 2 more to go ..."
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm quote_colon_space {75961}; // "': "
constexpr game::StrImm sequence_completed {56853}; // "Sequence completed!"
constexpr game::StrImm target_state_not_targeted_by_anything {75963}; // "target_state not targeted by anything"
constexpr game::StrImm target_state_relay_has_no_include {75964}; // "target_state relay has no include"
constexpr game::StrImm there_are_3_more_to_go {75972}; // "There are 3 more to go ..."
constexpr game::StrImm there_are_4_more_to_go {75971}; // "There are 4 more to go ..."
constexpr game::StrImm there_are_5_more_to_go {75970}; // "There are 5 more to go ..."
constexpr game::StrImm there_are_more_to_go {75969}; // "There are more to go ..."
constexpr game::StrImm trigger_relay_at {75957}; // "........  trigger_relay at "
constexpr game::StrImm trigger_relay_is_locked_not_relaying {75956}; // "  trigger_relay is locked: not relaying\n"
constexpr game::StrImm tstate {75959}; // "tstate '"
constexpr game::StrImm vs {75962}; // " vs "
constexpr game::StrImm with_targetname {75965}; // " with targetname "
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// copper/cu_t_ctrl.qc:23
void cu_trigger_relay_msg (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_relay_msg);
	// cu_activator = self.enemy;
	G->cu_activator = self->enemy;
	// cu_SUB_PrintMessage();
	qc::cu_SUB_PrintMessage (self);
	// if (self.noise)
	if (self->noise.id ())
	{
		// sound (self, cu_CHAN_VOICE, self.noise, 1, cu_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, self->noise, 1.0f, G->TRUE_);
	}
	// if (self.spawnflags & cu_SPAWN_RELAY_MSGONCE)
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.message = cu_string_null;
		self.set (&qfields::message, G->cu_string_null);
	}
	// }
}

// copper/cu_t_ctrl.qc:35
void cu_trigger_relay_release ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_relay_release);
	const Ent self = game::self ();
	// cu_activator = self.enemy;
	G->cu_activator = self->enemy;
	// self.cu_attack_finished = 0;
	self.set (&qfields::cu_attack_finished, 0.0f);
	// if (self.spawnflags & cu_SPAWN_ALT_TARG)
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_HANDSTRACKED_) != 0.0f)
	{
		// cu_SUB_UseTargetsAlt(cu_target3);
		qc::cu_SUB_UseTargetsAlt (fld::cu_target3);
		// cu_SUB_UseTargetsAlt(cu_target4);
		qc::cu_SUB_UseTargetsAlt (fld::cu_target4);
		// else cu_SUB_UseTargets();
	}
	else
	{
		qc::cu_SUB_UseTargets ();
		// if (self.noise2 != cu_string_null)
	}
	if (QI (QCPP_SNE (self->noise2, G->cu_string_null)))
	{
		// if (self.delay > 0)
		if (self->delay > 0.0f)
		{
			// cu_sound_delayed(self, cu_CHAN_VOICE, self.noise2, 1, cu_ATTN_NORM, self.delay);
			qc::cu_sound_delayed (G->self, G->VR_ATT_DAGGER_, self->noise2, 1.0f, G->TRUE_, self->delay);
			// }
			return;
		}
		// sound (self, cu_CHAN_VOICE, self.noise2, 1, cu_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, self->noise2, 1.0f, G->TRUE_);
	}
	// }
}

// copper/cu_t_ctrl.qc:55
void cu_trigger_relay_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_relay_use);
	const Ent self = game::self ();
	float t0, t1;
	int cu_dly;
	// if (self.cu_customflags & cu_CFL_LOCKED)
	if ((float)((int)self->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// dprint("  trigger_relay is locked: not relaying\n");
		bi::dprint (qstr::trigger_relay_is_locked_not_relaying);
		// return;
		return;
	}
	// if (self.spawnflags & cu_SPAWN_RELAY_HOLD && self.cu_attack_finished > time)
	t0 = (float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = self->cu_attack_finished > G->time;
	}
	if (t0 && t1)
	{
		// self.cu_attack_finished = time + self.wait;
		self.set (&qfields::cu_attack_finished, G->time + self->wait);
		// self.nextthink = time + self.wait;
		self.set (&qfields::nextthink, G->time + self->wait);
		// return;
		return;
	}
	// self.enemy = cu_activator;
	self.set (&qfields::enemy, G->cu_activator);
	// if (self.spawnflags & cu_SPAWN_RELAY_RANDOM)
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// cu_SUB_CountTargets();
		qc::cu_SUB_CountTargets (self);
		// cu_SUB_UseRandomTarget();
		qc::cu_SUB_UseRandomTarget ();
		// else if ((self.spawnflags & cu_SPAWN_RELAY_HOLD) && (self.spawnflags & cu_SPAWN_ALT_TARG))
	}
	else
	{
		t0 = (float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_HANDSTRACKED_);
		}
		if (t0 && t1)
		{
			// cu_SUB_PrintMessage();
			qc::cu_SUB_PrintMessage (self);
			// cu_SUB_UseTargetsAlt(target);
			qc::cu_SUB_UseTargetsAlt (fld::target);
			// cu_SUB_UseTargetsAlt(cu_target2);
			qc::cu_SUB_UseTargetsAlt (fld::cu_target2);
			// else
			// cu_dly = cu_SUB_UseTargets();
		}
		else
		{
			cu_dly = qc::cu_SUB_UseTargets ().ofs ();
			// if (cu_dly)
			if (cu_dly)
			{
				// cu_dly.sounds = self.sounds;
				Ent (cu_dly).set (&qfields::sounds, self->sounds);
			}
			// if (self.spawnflags & cu_SPAWN_RELAY_MSGONCE)
		}
	}
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.message = cu_string_null;
		self.set (&qfields::message, G->cu_string_null);
	}
	// if (self.noise != cu_string_null)
	if (QI (QCPP_SNE (self->noise, G->cu_string_null)))
	{
		// if (self.delay > 0)
		if (self->delay > 0.0f)
		{
			// cu_sound_delayed(self, cu_CHAN_VOICE, self.noise, 1, cu_ATTN_NORM, self.delay);
			qc::cu_sound_delayed (G->self, G->VR_ATT_DAGGER_, self->noise, 1.0f, G->TRUE_, self->delay);
			// else
			// sound (self, cu_CHAN_VOICE, self.noise, 1, cu_ATTN_NORM);
		}
		else
		{
			qc::sound (G->self, G->VR_ATT_DAGGER_, self->noise, 1.0f, G->TRUE_);
			// cu_playercount_convert(count);
		}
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
		// if (self.spawnflags & cu_SPAWN_RELAY_HOLD)
	}
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.cu_attack_finished = time + self.wait;
		self.set (&qfields::cu_attack_finished, G->time + self->wait);
		// self.nextthink = time + self.wait;
		self.set (&qfields::nextthink, G->time + self->wait);
		// self.think = cu_trigger_relay_release;
		self.set (&qfields::think, G->cu_trigger_relay_release);
	}
	// }
}

/*cu:QUAKED trigger_relay (.5 .0 .5) (-8 -8 -8) (8 8 8) MSG_ONCE RANDOM HOLD
This fixed size trigger cannot be touched, it can only be fired by other events.  Target this with a target_lock to selectively disable/reenable it for logic fun.

Keys:
"delay" delay before firing (after trigger)
"killtarget" removes target
"message" displayed when fired
"target/2/3/4" fires target when triggered
"targetname"  entity name (required)
"sounds" same as other triggers, plays after 'delay'
"noise" or, pick any wav
"count" only fire this many times, then auto self-destruct

Spawnflags:
"MSG_ONCE"	only print its message on the first firing, otherwise it prints every time
"RANDOM"	randomly fire one of its targets (and/or kill one of its killtargets) instead of them all
"HOLD"		fire only the first time triggered (toggle on), and fire again after 'wait' seconds have passed without being triggered (toggle off)

Alt Target Pattern: If 'Hold', 'target'/'target2' on first trigger, 'target3'/'target4' on end trigger
*/
// copper/cu_t_ctrl.qc:156
void cu_trigger_relay (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_relay);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// if (self.targetname == cu_string_null)
	if (QCPP_SEQ (self->targetname, G->cu_string_null))
	{
		// cu_dprint3("\bwarning:\b  trigger_relay at ", vtos(self.origin), "not targeted by anything\n");
		qc::cu_dprint3 (qstr::trigger_relay_at, Str (QI (bi::vtos (self->origin).bits ())), qstr::not_targeted_by_anything_nl);
	}
	// self.use = cu_trigger_relay_use;
	self.set (&qfields::use, G->cu_trigger_relay_use);
	// cu_InitTriggerSounds();
	qc::cu_InitTriggerSounds (self);
	// }
}

// copper/cu_t_ctrl.qc:174
float cu_target_state_compare (Ent self, Ent cu_inc)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_state_compare);
	float cu_out, t0;
	// cu_dprint5("tstate '", self.targetname, "' comparing to '", self.cu_include,"': ");
	qc::cu_dprint5 (qstr::tstate, self->targetname, qstr::comparing_to, self->wad, qstr::quote_colon_space);
	// cu_dprint4(ftos(self.state), " vs ", ftos(cu_inc.state), "\n");
	t0 = bi::ftos (self->state).bits ();
	qc::cu_dprint4 (Str (QI (t0)), qstr::vs, Str (QI (bi::ftos (E (cu_inc)->state).bits ())), qstr::nl);
	// float cu_out = cu_FALSE;
	cu_out = 0.0f;
	// if (self.style & 1)
	if ((float)((int)self->style & (int)1.0f) != 0.0f)
	{
		// cu_out |= (cu_inc.state == self.state);
		cu_out = (float)((int)cu_out | (int)(E (cu_inc)->state == self->state));
	}
	// if (self.style & 2)
	if ((float)((int)self->style & (int)2.0f) != 0.0f)
	{
		// cu_out |= (cu_inc.state > self.state);
		cu_out = (float)((int)cu_out | (int)(E (cu_inc)->state > self->state));
		// else if (self.style & 4)
	}
	else if ((float)((int)self->style & (int)4.0f) != 0.0f)
	{
		// cu_out |= (cu_inc.state < self.state);
		cu_out = (float)((int)cu_out | (int)(E (cu_inc)->state < self->state));
	}
	// if (self.spawnflags & 2) return !cu_out;
	if ((float)((int)self->spawnflags & (int)2.0f) != 0.0f)
	{
		return !cu_out;
	}
	// return cu_out;
	return cu_out;
}

// copper/cu_t_ctrl.qc:190
void cu_target_state_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_state_use);
	const Ent self = game::self ();
	float cu_mx, t0;
	int cu_inc;
	// if (self.cu_customflags & cu_CFL_LOCKED)
	if ((float)((int)self->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// return;
		return;
	}
	// if (self.spawnflags & 1)
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		// cu_inc = find(world, targetname, self.cu_include);
		cu_inc = bi::find (G->world, fld::targetname, self->wad).ofs ();
		// if (cu_inc)
		if (cu_inc)
		{
			// if (cu_target_state_compare(cu_inc))
			t0 = qc::cu_target_state_compare (self, Ent (cu_inc)) != 0.0f;
			if (QI (t0))
			{
				// cu_SUB_UseTargets();
				qc::cu_SUB_UseTargets ();
			}
			// return;
		}
		return;
	}
	// cu_playercount_convert(count);
	qc::cu_playercount_convert (self, fld::count);
	// float cu_mx = cu_max(1, self.count);
	cu_mx = qc::cu_max (1.0f, self->count);
	// if (self.spawnflags & 2)
	if ((float)((int)self->spawnflags & (int)2.0f) != 0.0f)
	{
		// self.state = self.state - 1;
		self.set (&qfields::state, self->state - 1.0f);
		// if (self.state < 0) self.state = cu_mx;
		if (!(self->state < 0.0f))
		{
			return;
		}
		self.set (&qfields::state, cu_mx);
		// }
		return;
	}
	// self.state = self.state + 1;
	self.set (&qfields::state, self->state + 1.0f);
	// if (self.state > cu_mx) self.state = 0;
	if (self->state > cu_mx)
	{
		self.set (&qfields::state, 0.0f);
	}
	// }
}

/*cu:QUAKED target_state (.5 .0 .5) (-8 -8 -8) (8 8 8) RELAY INVERSE 
Holds a numeric variable, or tests other entities for theirs before firing targets. Set 'state' to initial value. triggering this will cycle the value (swapping 0 and 1).

If "RELAY" is checked, it acts as a relay instead of holding state. It fires its targets based on the value of the 'state' member of another entity, specified by setting 'state' to the value it has to match and 'include' to that entity's targetname. This can be another target_state, or any other entity which has a 'state', such as doors or plats.
	0: off (lights/etc)/top (plats)/open (doors)/pushed (buttons)
	1: on (lights/etc)/bottom (plats)/closed (doors)/unpushed (buttons)
	2: going up (plats)/opening (doors)/pushing (buttons)
	3: going down (plats)/closing (doors)/unpushing (buttons)
A trigger_counter's 'state' is its current trigger count.

Keys:
"style" comparison to make if RELAY
	1: self = include (default)
	2: self < include
	3: self <= include
	4: self > include
	5: self >= include
"count" if > 1, state will be incremented on each trigger to a maximum of 'count' before cycling to 0
"delay" delay before firing (after trigger)
"target2/3/4/kill" targets to fire if RELAY

Spawnflags:
"INVERSE"	if RELAY, will fire if state is anything other than a match. otherwise, will decrement when triggered instead of increment
*/
// copper/cu_t_ctrl.qc:276
void cu_target_state (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_state);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// if (self.targetname == cu_string_null && !self.impulse)
	if (QCPP_SEQ (self->targetname, G->cu_string_null) && !self->impulse)
	{
		// objerror("target_state not targeted by anything");
		bi::objerror (qstr::target_state_not_targeted_by_anything);
	}
	// if (self.spawnflags & 1 && self.cu_include == cu_string_null)
	t0 = (float)((int)self->spawnflags & (int)1.0f);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = QCPP_SEQ (self->wad, G->cu_string_null);
	}
	if (t0 && t1)
	{
		// objerror("target_state relay has no include");
		bi::objerror (qstr::target_state_relay_has_no_include);
	}
	// if (self.style < 1 || self.style > 5)
	if (self->style < 1.0f || self->style > 5.0f)
	{
		// self.style = 1;
		self.set (&qfields::style, 1.0f);
	}
	// self.use = cu_target_state_use;
	self.set (&qfields::use, G->cu_target_state_use);
	// }
}

// copper/cu_t_ctrl.qc:300
void cu_target_lock_do (Str cu_tname, float cu_locking)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_lock_do);
	int cu_t;
	// if (cu_tname == cu_string_null) return;
	if (QCPP_SEQ (cu_tname, G->cu_string_null))
	{
		return;
	}
	// cu_t = world;
	cu_t = G->world.ofs ();
	// cu_t = find (cu_t, targetname, cu_tname);
	do
	{
		frame.loop ();
		cu_t = bi::find (Ent (cu_t), fld::targetname, cu_tname).ofs ();
		// if (!cu_t) break;
		if (!cu_t)
		{
			// }
			return;
		}
		// if (cu_t.cu_lock)
		if (E (cu_t)->cu_lock)
		{
			// cu_oself = self;
			// self = cu_t;
			const SelfScope selfScope {Ent (cu_t)};
			// self.cu_lock(!cu_locking);
			QCALLD (E (G->self)->cu_lock, float (!cu_locking));
			// self = cu_oself;
			// else
			// if (cu_locking)
		}
		else if (cu_locking != 0.0f)
		{
			// cu_t.cu_customflags |= cu_CFL_LOCKED;
			Ent (cu_t).set (&qfields::cu_customflags,
			                (float)((int)E (cu_t)->cu_customflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
			// else
			// cu_t.cu_customflags = cu_not(cu_t.cu_customflags, cu_CFL_LOCKED);
		}
		else
		{
			Ent (cu_t).set (&qfields::cu_customflags,
			                qc::cu_not (E (cu_t)->cu_customflags, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
			// if (cu_locking)
		}
		if (cu_locking != 0.0f)
		{
			// cu_dprint4(cu_t.classname, " with targetname ", cu_t.targetname, " is locked\n");
			qc::cu_dprint4 (E (cu_t)->classname, qstr::with_targetname, E (cu_t)->targetname, qstr::is_locked_nl);
			// else
			// cu_dprint4(cu_t.classname, " with targetname ", cu_t.targetname, " is unlocked\n");
		}
		else
		{
			qc::cu_dprint4 (E (cu_t)->classname, qstr::with_targetname, E (cu_t)->targetname, qstr::is_unlocked_nl);
			// } while ( cu_t );
		}
	} while (cu_t);
	// }
}

// copper/cu_t_ctrl.qc:333
void cu_lock_targets ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_lock_targets);
	const Ent self = game::self ();
	// cu_target_lock_do(self.target,  cu_TRUE);
	qc::cu_target_lock_do (self->target, G->TRUE_);
	// cu_target_lock_do(self.cu_target2, cu_TRUE);
	qc::cu_target_lock_do (self->cu_target2, G->TRUE_);
	// cu_target_lock_do(self.cu_target3, cu_TRUE);
	qc::cu_target_lock_do (self->cu_target3, G->TRUE_);
	// cu_target_lock_do(self.cu_target4, cu_TRUE);
	qc::cu_target_lock_do (self->cu_target4, G->TRUE_);
	// self.state = cu_TRUE;
	self.set (&qfields::state, G->TRUE_);
	// }
}

// copper/cu_t_ctrl.qc:341
void cu_unlock_targets ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_unlock_targets);
	const Ent self = game::self ();
	// cu_target_lock_do(self.target,  cu_FALSE);
	qc::cu_target_lock_do (self->target, G->cVR_OffHand);
	// cu_target_lock_do(self.cu_target2, cu_FALSE);
	qc::cu_target_lock_do (self->cu_target2, G->cVR_OffHand);
	// cu_target_lock_do(self.cu_target3, cu_FALSE);
	qc::cu_target_lock_do (self->cu_target3, G->cVR_OffHand);
	// cu_target_lock_do(self.cu_target4, cu_FALSE);
	qc::cu_target_lock_do (self->cu_target4, G->cVR_OffHand);
	// self.state = cu_FALSE;
	self.set (&qfields::state, 0.0f);
	// }
}

// copper/cu_t_ctrl.qc:350
void cu_target_lock_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_lock_use);
	const Ent self = game::self ();
	float cu_undoing = F (77399); // (read before written on a path: the VM's slot)
	float cu_locking, t0;
	// if (self.wait || self.cu_rand)
	t0 = self->wait;
	if (t0 || self->healamount)
	{
		// cu_undoing = cu_TRUE;
		cu_undoing = G->TRUE_;
		// self.nextthink = time + self.wait + random() * self.cu_rand;
		t0 = G->time + self->wait;
		F (OFS_RETURN) = qbi::random ();
		t0 = t0 + (F (OFS_RETURN) * self->healamount);
		self.set (&qfields::nextthink, t0);
	}
	// if (!(self.spawnflags & cu_SPAWN_LOCK_NOTOGGLE))
	if (!QI ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_)))
	{
		// self.state = !self.state;
		self.set (&qfields::state, !self->state);
		// cu_locking = self.state;
		cu_locking = self->state;
		// else if (self.spawnflags & cu_SPAWN_LOCK_LOCK_ONLY)
	}
	else if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// cu_locking = cu_TRUE;
		cu_locking = G->TRUE_;
		// else
		// cu_locking = cu_FALSE;
	}
	else
	{
		cu_locking = G->cVR_OffHand;
		// if (cu_locking)
	}
	if (cu_locking != 0.0f)
	{
		// cu_lock_targets();
		qc::cu_lock_targets ();
		// if (cu_undoing) self.think = cu_unlock_targets;
		if (cu_undoing != 0.0f)
		{
			self.set (&qfields::think, G->cu_unlock_targets);
		}
		// return;
		return;
	}
	// cu_unlock_targets();
	qc::cu_unlock_targets ();
	// if (cu_undoing) self.think = cu_lock_targets;
	if (cu_undoing != 0.0f)
	{
		self.set (&qfields::think, G->cu_lock_targets);
	}
	// }
}

/*cu:QUAKED target_lock (0 .5 .8) (-8 -8 -8) (8 8 8) START_LOCKED LOCK_ONLY UNLOCK_ONLY
Locks and unlocks targeted entities independent of their toggle/start_open/etc states.  Works on various entities:
  - A locked func_door won't respond to touches or triggers. Use this for doors behind temporary bars.
  - A locked func_plat behaves as an unreleased LOW_TRIGGER plat
  - A locked trigger_relay will not fire or evaluate at all
  - Locked path_corners are not considered valid patrol/train destinations
  - Locked trigger volumes (once/multi/teleport/secret/changelevel/push/monsterjump) will not activate when touched or triggered

If 'wait' or 'rand' are set, will automatically undo itself after 'wait' seconds plus up to 'rand' additional seconds.

Spawnflags:
"start_locked"	Targeted entities start out locked. 
"lock_only"		Will only lock its targets rather than toggling
"unlock_only"	Will only unlock its targets rather than toggling
*/
// copper/cu_t_ctrl.qc:418
void cu_target_lock (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_lock);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// self.use = cu_target_lock_use;
	self.set (&qfields::use, G->cu_target_lock_use);
	// self.state = 0;
	self.set (&qfields::state, 0.0f);
	// if (self.spawnflags & cu_SPAWN_LOCK_START)
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.think = cu_lock_targets;
		self.set (&qfields::think, G->cu_lock_targets);
		// self.nextthink = time + 0.25;
		self.set (&qfields::nextthink, G->time + 0.25f);
	}
	// }
}

// copper/cu_t_ctrl.qc:433
void cu_counter_reset (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_counter_reset);
	// self.state = 0;
	self.set (&qfields::state, 0.0f);
	// if (self.spawnflags & cu_SPAWNFLAG_NOMESSAGE)
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// return;
		return;
	}
	// centerprint (self.enemy, "Counter has reset!");
	qc::centerprint (self->enemy, qstr::counter_has_reset);
	// sound (self.enemy, cu_CHAN_VOICE, "misc/talk.wav", 1, cu_ATTN_NORM);
	qc::sound (self->enemy, G->VR_ATT_DAGGER_, qstr::misc_talk_wav, 1.0f, G->TRUE_);
	// }
}

// copper/cu_t_ctrl.qc:443
void cu_counter_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_counter_use);
	const Ent self = game::self ();
	float cu_rem, t0;
	int t1;
	// cu_playercount_convert(count);
	qc::cu_playercount_convert (self, fld::count);
	// if (time < self.cu_attack_finished) return;
	if (G->time < self->cu_attack_finished)
	{
		return;
	}
	// self.enemy = cu_SUB_PlayerizeActivator();
	self.set (&qfields::enemy, qc::cu_SUB_PlayerizeActivator ());
	// if (self.spawnflags & 4)
	if ((float)((int)self->spawnflags & (int)4.0f) != 0.0f)
	{
		// self.think = cu_counter_reset;
		self.set (&qfields::think, G->cu_counter_reset);
		// self.nextthink = time + self.wait;
		self.set (&qfields::nextthink, G->time + self->wait);
	}
	// self.state = self.state + 1;
	self.set (&qfields::state, self->state + 1.0f);
	// if (self.state > self.count)
	if (self->state > self->count)
	{
		// return;
		return;
	}
	// if (self.state != self.count)
	t1 = QI (self->count);
	if (self->state != QF (t1))
	{
		// float cu_rem = self.count - self.state;
		t1 = QI (self->state);
		cu_rem = self->count - QF (t1);
		// if (self.enemy.classname == "player" && !(self.spawnflags & cu_SPAWNFLAG_NOMESSAGE))
		t0 = QCPP_SEQ (E (self->enemy)->classname, qstr::player);
		if (QI (t0))
		{
			t1 = QI (!(float)((int)self->spawnflags & (int)G->TRUE_));
		}
		if (t0 && QF (t1))
		{
			// if (cu_rem >= 6)
			if (cu_rem >= 6.0f)
			{
				// centerprint (self.enemy, "There are more to go ...");
				qc::centerprint (self->enemy, qstr::there_are_more_to_go);
				// return;
				return;
			}
			// else if (cu_rem == 5)
			if (cu_rem == 5.0f)
			{
				// centerprint (self.enemy, "There are 5 more to go ...");
				qc::centerprint (self->enemy, qstr::there_are_5_more_to_go);
				// return;
				return;
			}
			// else if (cu_rem == 4)
			if (cu_rem == 4.0f)
			{
				// centerprint (self.enemy, "There are 4 more to go ...");
				qc::centerprint (self->enemy, qstr::there_are_4_more_to_go);
				// return;
				return;
			}
			// else if (cu_rem == 3)
			if (cu_rem == 3.0f)
			{
				// centerprint (self.enemy, "There are 3 more to go ...");
				qc::centerprint (self->enemy, qstr::there_are_3_more_to_go);
				// return;
				return;
			}
			// else if (cu_rem == 2)
			if (cu_rem == 2.0f)
			{
				// centerprint (self.enemy, "Only 2 more to go ...");
				qc::centerprint (self->enemy, qstr::only_2_more_to_go);
				// return;
				return;
			}
			// centerprint (self.enemy, "Only 1 more to go ...");
			qc::centerprint (self->enemy, qstr::only_1_more_to_go);
		}
		// return;
		return;
	}
	// self.nextthink = 0;
	self.set (&qfields::nextthink, 0.0f);
	// if (self.enemy.classname == "player" && self.message != cu_string_null)
	t0 = QCPP_SEQ (E (self->enemy)->classname, qstr::player);
	if (QI (t0))
	{
		t1 = QI (QCPP_SNE (self->message, G->cu_string_null));
	}
	if (t0 && QF (t1))
	{
		// cu_SUB_PrintMessage();
		qc::cu_SUB_PrintMessage (self);
	}
	// if (self.wait >= 0)
	if (self->wait >= 0.0f)
	{
		// self.state = 0; // repeatable
		self.set (&qfields::state, 0.0f);
	}
	// cu_SUB_UseTargetsSilent();
	qc::cu_SUB_UseTargetsSilent ();
	// if (self.wait > 0)
	if (self->wait > 0.0f)
	{
		// self.cu_attack_finished = time + self.wait;
		self.set (&qfields::cu_attack_finished, G->time + self->wait);
	}
	// }
}

/*cu:QUAKED trigger_counter (.5 .0 .5) (-8 -8 -8) (8 8 8) NOMESSAGE REPEAT EAGER_RESET
Acts as an intermediary for an action that takes multiple inputs. 
If nomessage is not set, it will print "1 more.. " etc when triggered and "sequence complete" when finished. After the counter has been triggered "count" times, it will fire all of it's targets and remove itself, unless 'repeat' has been set, in which case it resets after 'wait' seconds.

Flags:
"nomessage" disables count display
"repeat" reusable
"eager reset" resets its own count 'wait' seconds after being triggered (for requiring multiple triggerings within a narrow window of time)

Keys:
"count" number of triggers needed to fire own target, default is 2
"target"  entity to trigger (required)
"targetname"  entity name (required)
"message"	specify text to print on completion (will always print - overrides 'nomessage' on completion)
*/
// copper/cu_t_ctrl.qc:528
void cu_trigger_counter (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_counter);
	float t0;
	int t1 = I (87872); // (read before written on a path: the VM's slot)
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// if (!self.wait)
	if (!QI (self->wait))
	{
		// if (self.spawnflags & 6) // 2 or 4
		if ((float)((int)self->spawnflags & (int)6.0f) != 0.0f)
		{
			// self.wait = 1;
			self.set (&qfields::wait, 1.0f);
			// else
			// self.wait = -1;
		}
		else
		{
			self.set (&qfields::wait, -1.0f);
			// if (!self.count)
		}
	}
	if (!QI (self->count))
	{
		// self.count = 2;
		self.set (&qfields::count, 2.0f);
	}
	// if (!(self.spawnflags & cu_SPAWNFLAG_NOMESSAGE) && self.message == cu_string_null)
	t0 = !(float)((int)self->spawnflags & (int)G->TRUE_);
	if (QI (t0))
	{
		t1 = QI (QCPP_SEQ (self->message, G->cu_string_null));
	}
	if (t0 && QF (t1))
	{
		// self.message = "Sequence completed!";
		self.set (&qfields::message, qstr::sequence_completed);
	}
	// self.use = cu_counter_use;
	self.set (&qfields::use, G->cu_counter_use);
	// }
}

// copper/cu_t_ctrl.qc:555
void cu_timer_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_timer_think);
	const Ent self = game::self ();
	float t0;
	// cu_playercount_convert(count);
	qc::cu_playercount_convert (self, fld::count);
	// if (self.state == self.count) {
	if (self->state == self->count)
	{
		// return;
		return;
	}
	// if (self.nextthink > time) // turn off again
	if (self->nextthink > G->time)
	{
		// self.nextthink = 0;
		self.set (&qfields::nextthink, 0.0f);
		// return;
		return;
	}
	// self.nextthink = time + self.wait + random() * self.cu_rand;
	t0 = G->time + self->wait;
	F (OFS_RETURN) = qbi::random ();
	t0 = t0 + (F (OFS_RETURN) * self->healamount);
	self.set (&qfields::nextthink, t0);
	// self.state += 1;
	self.set (&qfields::state, self->state + 1.0f);
	// cu_activator = self.owner;
	G->cu_activator = self->owner;
	// cu_SUB_UseTargets();
	qc::cu_SUB_UseTargets ();
	// }
}

// copper/cu_t_ctrl.qc:576
void cu_timer_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_timer_use);
	const Ent self = game::self ();
	// dprint("in timer_use\n");
	bi::dprint (qstr::in_timer_use_nl);
	// self.owner = cu_activator;
	self.set (&qfields::owner, G->cu_activator);
	// self.state = 0;
	self.set (&qfields::state, 0.0f);
	// cu_timer_think();
	qc::cu_timer_think ();
	// }
}

/*cu:QUAKED trigger_timer (.5 .5 .5) (-16 -16 -16) (16 16 16) START_ON
Fires its targets once every "wait" seconds. If "count" is set, it will only fire that many times and then stop. Set "rand" to add a random extra delay to the wait interval.

SPAWNFLAGS
START_ON: do not wait until triggered to begin firing
*/
// copper/cu_t_ctrl.qc:603
void cu_trigger_timer (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_timer);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// if (!self.wait)
	if (!QI (self->wait))
	{
		// self.wait = 1;
		self.set (&qfields::wait, 1.0f);
	}
	// if (self.cu_rand < 0)
	if (self->healamount < 0.0f)
	{
		// self.cu_rand = 0;
		QSETF (self, fld::cu_rand, 805569, 0.0f);
	}
	// self.think = cu_timer_think;
	self.set (&qfields::think, G->cu_timer_think);
	// self.use = cu_timer_use;
	self.set (&qfields::use, G->cu_timer_use);
	// if (self.spawnflags & 1) // start on
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		// self.nextthink = time + self.wait;
		self.set (&qfields::nextthink, G->time + self->wait);
		// self.owner = nextent(world); // use first player as activator since we're never triggered by an activator
		self.set (&qfields::owner, bi::nextent (G->world));
	}
	// if (!self.count)
	if (!QI (self->count))
	{
		// self.count = -1;
		self.set (&qfields::count, -1.0f);
	}
	// }
}

// copper/cu_t_ctrl.qc:629
void cu_target_playercount_go ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_playercount_go);
	const Ent self = game::self ();
	float cu_f;
	// if (self.spawnflags & cu_SPAWN_TPC_BY_TWOS)
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// cu_f = 2;
		cu_f = 2.0f;
		// else
		// cu_f = 1;
	}
	else
	{
		cu_f = 1.0f;
		// if (self.spawnflags & cu_SPAWN_TPC_LT_EQUAL)
	}
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// cu_SUB_UseTargetsByField(target);
		qc::cu_SUB_UseTargetsByField (fld::target);
		// if (cu_clients > 1 * cu_f) cu_SUB_UseTargetsByField(cu_target2);
		if (G->cu_clients > cu_f)
		{
			qc::cu_SUB_UseTargetsByField (fld::cu_target2);
		}
		// if (cu_clients > 2 * cu_f) cu_SUB_UseTargetsByField(cu_target3);
		if (G->cu_clients > (2.0f * cu_f))
		{
			qc::cu_SUB_UseTargetsByField (fld::cu_target3);
		}
		// if (cu_clients > 3 * cu_f) cu_SUB_UseTargetsByField(cu_target4);
		if (G->cu_clients > (3.0f * cu_f))
		{
			qc::cu_SUB_UseTargetsByField (fld::cu_target4);
		}
		// else
		// if (cu_clients <= 1 * cu_f) cu_SUB_UseTargetsByField(target);
	}
	else if (G->cu_clients <= cu_f)
	{
		qc::cu_SUB_UseTargetsByField (fld::target);
		// else if (cu_clients <= 2 * cu_f) cu_SUB_UseTargetsByField(cu_target2);
	}
	else if (G->cu_clients <= (2.0f * cu_f))
	{
		qc::cu_SUB_UseTargetsByField (fld::cu_target2);
		// else if (cu_clients <= 3 * cu_f) cu_SUB_UseTargetsByField(cu_target3);
	}
	else if (G->cu_clients <= (3.0f * cu_f))
	{
		qc::cu_SUB_UseTargetsByField (fld::cu_target3);
		// else if (cu_clients <= 4 * cu_f) cu_SUB_UseTargetsByField(cu_target4);
	}
	else if (G->cu_clients <= (4.0f * cu_f))
	{
		qc::cu_SUB_UseTargetsByField (fld::cu_target4);
	}
	// cu_SUB_KillTargets(self.killtarget);
	qc::cu_SUB_KillTargets (self, self->killtarget);
	// }
}

// copper/cu_t_ctrl.qc:655
void cu_target_playercount_go_delay ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_playercount_go_delay);
	// cu_target_playercount_go();
	qc::cu_target_playercount_go ();
	// remove(self);
	bi::remove (G->self);
	// }
}

// copper/cu_t_ctrl.qc:661
void cu_target_playercount_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_playercount_use);
	const Ent self = game::self ();
	int cu_tpc;
	// if (self.delay > 0)
	if (self->delay > 0.0f)
	{
		// cu_tpc = spawn();
		cu_tpc = bi::spawn ().ofs ();
		// cu_tpc.spawnflags = self.spawnflags;
		Ent (cu_tpc).set (&qfields::spawnflags, self->spawnflags);
		// cu_SUB_CopyTargets(cu_tpc);
		qc::cu_SUB_CopyTargets (self, Ent (cu_tpc));
		// cu_tpc.nextthink = time + self.delay;
		Ent (cu_tpc).set (&qfields::nextthink, G->time + self->delay);
		// cu_tpc.think = cu_target_playercount_go_delay;
		Ent (cu_tpc).set (&qfields::think, G->cu_target_playercount_go_delay);
		// return;
		return;
	}
	// cu_target_playercount_go();
	qc::cu_target_playercount_go ();
	// }
}

/*cu:QUAKED target_playercount (.5 .5 .5) (-8 -8 -8) (8 8 8) LT_EQUAL BY_TWOS
Checks the number of players currently connected when triggered, and fires exclusively one of target/2/3/4 depending on the count. If one player is connected, it only fires 'target', if two are connected it fires 'target2', and so on. 

SPAWNFLAGS
LT_EQUAL: Fires all targetnames UP TO the current player count (so with four players connected, all four targets would fire instead of just target4)
BY_TWOS: require double the number of players for each threshhold (for scaling up to 8 players)
*/
// copper/cu_t_ctrl.qc:697
void cu_target_playercount (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_playercount);
	float t0;
	// if (!cu_SUB_ShouldSpawn())
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// self.use = cu_target_playercount_use;
	self.set (&qfields::use, G->cu_target_playercount_use);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_trigger_relay_msg ()
{
	float* const qg = qcvm->globals;
	qc::cu_trigger_relay_msg (game::self ());
	QCPP_DONEG ();
}
void cu_trigger_relay_release ()
{
	float* const qg = qcvm->globals;
	qc::cu_trigger_relay_release ();
	QCPP_DONEG ();
}
void cu_trigger_relay_use ()
{
	float* const qg = qcvm->globals;
	qc::cu_trigger_relay_use ();
	QCPP_DONEG ();
}
void cu_trigger_relay ()
{
	float* const qg = qcvm->globals;
	qc::cu_trigger_relay (game::self ());
	QCPP_DONEG ();
}
void cu_target_state_compare ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_target_state_compare (game::self (), Ent (I (OFS_PARM0)));
}
void cu_target_state_use ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_state_use ();
	QCPP_DONEG ();
}
void cu_target_state ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_state (game::self ());
	QCPP_DONEG ();
}
void cu_target_lock_do ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_lock_do (Str (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void cu_lock_targets ()
{
	float* const qg = qcvm->globals;
	qc::cu_lock_targets ();
	QCPP_DONEG ();
}
void cu_unlock_targets ()
{
	float* const qg = qcvm->globals;
	qc::cu_unlock_targets ();
	QCPP_DONEG ();
}
void cu_target_lock_use ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_lock_use ();
	QCPP_DONEG ();
}
void cu_target_lock ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_lock (game::self ());
	QCPP_DONEG ();
}
void cu_counter_reset ()
{
	float* const qg = qcvm->globals;
	qc::cu_counter_reset (game::self ());
	QCPP_DONEG ();
}
void cu_counter_use ()
{
	float* const qg = qcvm->globals;
	qc::cu_counter_use ();
	QCPP_DONEG ();
}
void cu_trigger_counter ()
{
	float* const qg = qcvm->globals;
	qc::cu_trigger_counter (game::self ());
	QCPP_DONEG ();
}
void cu_timer_think ()
{
	float* const qg = qcvm->globals;
	qc::cu_timer_think ();
	QCPP_DONEG ();
}
void cu_timer_use ()
{
	float* const qg = qcvm->globals;
	qc::cu_timer_use ();
	QCPP_DONEG ();
}
void cu_trigger_timer ()
{
	float* const qg = qcvm->globals;
	qc::cu_trigger_timer (game::self ());
	QCPP_DONEG ();
}
void cu_target_playercount_go ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_playercount_go ();
	QCPP_DONEG ();
}
void cu_target_playercount_go_delay ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_playercount_go_delay ();
	QCPP_DONEG ();
}
void cu_target_playercount_use ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_playercount_use ();
	QCPP_DONEG ();
}
void cu_target_playercount ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_playercount (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
