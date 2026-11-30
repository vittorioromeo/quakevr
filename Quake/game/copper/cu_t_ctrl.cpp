// cu_t_ctrl.cpp -- the game code of QuakeC's copper/cu_t_ctrl.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu_t.h"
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
constexpr int message = 99;
constexpr int cu_attack_finished = 4290;
constexpr int cu_target3 = 4276;
constexpr int cu_target4 = 4277;
constexpr int nextthink = 46;
constexpr int enemy = 75;
constexpr int target = 90;
constexpr int cu_target2 = 4275;
constexpr int sounds = 100;
constexpr int count = 527;
constexpr int think = 44;
constexpr int use = 43;
constexpr int targetname = 91;
constexpr int state = 529;
constexpr int style = 461;
constexpr int cu_customflags = 4335;
constexpr int wait = 511;
constexpr int owner = 95;
constexpr int cu_rand = 1085;
constexpr int spawnflags = 89;
} // namespace fld
namespace qb
{
constexpr int dprint = 22;
constexpr int remove = 14;
constexpr int vtos = 24;
constexpr int ftos = 23;
constexpr int find = 17;
constexpr int objerror = 10;
constexpr int nextent = 41;
constexpr int spawn = 13;
} // namespace qb
} // namespace

namespace qc
{

// copper/cu_t_ctrl.qc:23
void cu_trigger_relay_msg ()
{
	QCPP_ENTERF(22493, 2);
	// cu_activator = self.enemy;
	G->cu_activator = E(G->self)->enemy;
	// cu_SUB_PrintMessage();
	qc::cu_SUB_PrintMessage();
	// if (self.noise)
	if (E(G->self)->noise)
	{
		// sound (self, cu_CHAN_VOICE, self.noise, 1, cu_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	}
	// if (self.spawnflags & cu_SPAWN_RELAY_MSGONCE)
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.message = cu_string_null;
		QSETI(G->self, fld::message, 804934, G->cu_string_null);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_ctrl.qc:35
void cu_trigger_relay_release ()
{
	QCPP_ENTERF(22494, 7);
	// cu_activator = self.enemy;
	G->cu_activator = E(G->self)->enemy;
	// self.cu_attack_finished = 0;
	QSETF(G->self, fld::cu_attack_finished, 804938, 0.0f);
	// if (self.spawnflags & cu_SPAWN_ALT_TARG)
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_HANDSTRACKED_) != 0.0f)
	{
		// cu_SUB_UseTargetsAlt(cu_target3);
		qc::cu_SUB_UseTargetsAlt(fld::cu_target3);
		// cu_SUB_UseTargetsAlt(cu_target4);
		qc::cu_SUB_UseTargetsAlt(fld::cu_target4);
		// else cu_SUB_UseTargets();
	}
	else
	{
		qc::cu_SUB_UseTargets();
		// if (self.noise2 != cu_string_null)
	}
	if (QI(QCPP_SNE(E(G->self)->noise2, G->cu_string_null)))
	{
		// if (self.delay > 0)
		if (E(G->self)->delay > 0.0f)
		{
			// cu_sound_delayed(self, cu_CHAN_VOICE, self.noise2, 1, cu_ATTN_NORM, self.delay);
			qc::cu_sound_delayed(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise2)), 1.0f, G->TRUE_, E(G->self)->delay);
			// }
			QCPP_LEAVE(); return;
		}
		// sound (self, cu_CHAN_VOICE, self.noise2, 1, cu_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise2)), 1.0f, G->TRUE_);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_ctrl.qc:55
void cu_trigger_relay_use ()
{
	QCPP_ENTERF(22495, 4);
	float t0, t1;
	int cu_dly;
	// if (self.cu_customflags & cu_CFL_LOCKED)
	if ((float)((int)E(G->self)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// dprint("  trigger_relay is locked: not relaying\n");
		QBUILTIN(qb::dprint, QSTR(75956, "  trigger_relay is locked: not relaying\n"));
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & cu_SPAWN_RELAY_HOLD && self.cu_attack_finished > time)
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->self)->cu_attack_finished > G->time;
	}
	if (t0 && t1)
	{
		// self.cu_attack_finished = time + self.wait;
		QSETF(G->self, fld::cu_attack_finished, 804988, G->time + E(G->self)->wait);
		// self.nextthink = time + self.wait;
		QSETF(G->self, fld::nextthink, 804992, G->time + E(G->self)->wait);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.enemy = cu_activator;
	QSETI(G->self, fld::enemy, 804995, G->cu_activator);
	// if (self.spawnflags & cu_SPAWN_RELAY_RANDOM)
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// cu_SUB_CountTargets();
		qc::cu_SUB_CountTargets();
		// cu_SUB_UseRandomTarget();
		qc::cu_SUB_UseRandomTarget();
		// else if ((self.spawnflags & cu_SPAWN_RELAY_HOLD) && (self.spawnflags & cu_SPAWN_ALT_TARG))
	}
	else
	{
		t0 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_HANDSTRACKED_);
		}
		if (t0 && t1)
		{
			// cu_SUB_PrintMessage();
			qc::cu_SUB_PrintMessage();
			// cu_SUB_UseTargetsAlt(target);
			qc::cu_SUB_UseTargetsAlt(fld::target);
			// cu_SUB_UseTargetsAlt(cu_target2);
			qc::cu_SUB_UseTargetsAlt(fld::cu_target2);
			// else
			// cu_dly = cu_SUB_UseTargets();
		}
		else
		{
			cu_dly = qc::cu_SUB_UseTargets();
			// if (cu_dly)
			if (cu_dly)
			{
				// cu_dly.sounds = self.sounds;
				QSETF(cu_dly, fld::sounds, 805022, E(G->self)->sounds);
			}
			// if (self.spawnflags & cu_SPAWN_RELAY_MSGONCE)
		}
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.message = cu_string_null;
		QSETI(G->self, fld::message, 805028, G->cu_string_null);
	}
	// if (self.noise != cu_string_null)
	if (QI(QCPP_SNE(E(G->self)->noise, G->cu_string_null)))
	{
		// if (self.delay > 0)
		if (E(G->self)->delay > 0.0f)
		{
			// cu_sound_delayed(self, cu_CHAN_VOICE, self.noise, 1, cu_ATTN_NORM, self.delay);
			qc::cu_sound_delayed(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_, E(G->self)->delay);
			// else
			// sound (self, cu_CHAN_VOICE, self.noise, 1, cu_ATTN_NORM);
		}
		else
		{
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
			// cu_playercount_convert(count);
		}
	}
	qc::cu_playercount_convert(fld::count);
	// if (self.count > 0)
	if (E(G->self)->count > 0.0f)
	{
		// self.count -= 1;
		QSETF(G->self, fld::count, 805057, E(G->self)->count - 1.0f);
		// if (self.count == 0)
		if (E(G->self)->count == 0.0f)
		{
			// remove(self);
			QBUILTIN(qb::remove, G->self);
		}
		// if (self.spawnflags & cu_SPAWN_RELAY_HOLD)
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.cu_attack_finished = time + self.wait;
		QSETF(G->self, fld::cu_attack_finished, 805070, G->time + E(G->self)->wait);
		// self.nextthink = time + self.wait;
		QSETF(G->self, fld::nextthink, 805074, G->time + E(G->self)->wait);
		// self.think = cu_trigger_relay_release;
		QSETI(G->self, fld::think, 805076, G->cu_trigger_relay_release);
	}
	// }
	QCPP_LEAVE(); return;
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
void cu_trigger_relay ()
{
	QCPP_ENTERF(22496, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.targetname == cu_string_null)
	if (QCPP_SEQ(E(G->self)->targetname, G->cu_string_null))
	{
		// cu_dprint3("\bwarning:\b  trigger_relay at ", vtos(self.origin), "not targeted by anything\n");
		QBUILTIN(qb::vtos, E(G->self)->origin);
		qc::cu_dprint3(QSTR(75957, "........  trigger_relay at "), QI(F(OFS_RETURN)), QSTR(75958, "not targeted by anything\n"));
	}
	// self.use = cu_trigger_relay_use;
	QSETI(G->self, fld::use, 805092, G->cu_trigger_relay_use);
	// cu_InitTriggerSounds();
	qc::cu_InitTriggerSounds();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_ctrl.qc:174
float cu_target_state_compare (int cu_inc)
{
	QCPP_ENTERF(22497, 6);
	float cu_out, t0;
	// cu_dprint5("tstate '", self.targetname, "' comparing to '", self.cu_include,"': ");
	qc::cu_dprint5(QSTR(75959, "tstate '"), QI(QF(E(G->self)->targetname)), QSTR(75960, "' comparing to '"), QI(QF(E(G->self)->wad)), QSTR(75961, "': "));
	// cu_dprint4(ftos(self.state), " vs ", ftos(cu_inc.state), "\n");
	QBUILTIN(qb::ftos, E(G->self)->state);
	t0 = F(OFS_RETURN);
	QBUILTIN(qb::ftos, E(cu_inc)->state);
	qc::cu_dprint4(QI(t0), QSTR(75962, " vs "), QI(F(OFS_RETURN)), QSTR(53510, "\n"));
	// float cu_out = cu_FALSE;
	cu_out = 0.0f;
	// if (self.style & 1)
	if ((float)((int)E(G->self)->style & (int)1.0f) != 0.0f)
	{
		// cu_out |= (cu_inc.state == self.state);
		cu_out = (float)((int)cu_out | (int)(E(cu_inc)->state == E(G->self)->state));
	}
	// if (self.style & 2)
	if ((float)((int)E(G->self)->style & (int)2.0f) != 0.0f)
	{
		// cu_out |= (cu_inc.state > self.state);
		cu_out = (float)((int)cu_out | (int)(E(cu_inc)->state > E(G->self)->state));
		// else if (self.style & 4)
	}
	else if ((float)((int)E(G->self)->style & (int)4.0f) != 0.0f)
	{
		// cu_out |= (cu_inc.state < self.state);
		cu_out = (float)((int)cu_out | (int)(E(cu_inc)->state < E(G->self)->state));
	}
	// if (self.spawnflags & 2) return !cu_out;
	if ((float)((int)E(G->self)->spawnflags & (int)2.0f) != 0.0f)
	{
		return QRET(!cu_out);
	}
	// return cu_out;
	return QRET(cu_out);
}

// copper/cu_t_ctrl.qc:190
void cu_target_state_use ()
{
	QCPP_ENTERF(22498, 4);
	float cu_mx, t0;
	int cu_inc;
	// if (self.cu_customflags & cu_CFL_LOCKED)
	if ((float)((int)E(G->self)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & 1)
	if ((float)((int)E(G->self)->spawnflags & (int)1.0f) != 0.0f)
	{
		// cu_inc = find(world, targetname, self.cu_include);
		cu_inc = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->wad));
		// if (cu_inc)
		if (cu_inc)
		{
			// if (cu_target_state_compare(cu_inc))
			t0 = qc::cu_target_state_compare(cu_inc) != 0.0f;
			if (QI(t0))
			{
				// cu_SUB_UseTargets();
				qc::cu_SUB_UseTargets();
			}
			// return;
		}
		QCPP_LEAVE(); return;
	}
	// cu_playercount_convert(count);
	qc::cu_playercount_convert(fld::count);
	// float cu_mx = cu_max(1, self.count);
	cu_mx = qc::cu_max(1.0f, E(G->self)->count);
	// if (self.spawnflags & 2)
	if ((float)((int)E(G->self)->spawnflags & (int)2.0f) != 0.0f)
	{
		// self.state = self.state - 1;
		QSETF(G->self, fld::state, 805178, E(G->self)->state - 1.0f);
		// if (self.state < 0) self.state = cu_mx;
		if (!(E(G->self)->state < 0.0f)) goto s805195;
		QSETF(G->self, fld::state, 805183, cu_mx);
		// }
		QCPP_LEAVE(); return;
	}
	// self.state = self.state + 1;
	QSETF(G->self, fld::state, 805188, E(G->self)->state + 1.0f);
	// if (self.state > cu_mx) self.state = 0;
	if (E(G->self)->state > cu_mx)
	{
		QSETF(G->self, fld::state, 805193, 0.0f);
	}
	// }
s805195:
	QCPP_LEAVE(); return;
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
void cu_target_state ()
{
	QCPP_ENTERF(22499, 1);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.targetname == cu_string_null && !self.impulse)
	if (QCPP_SEQ(E(G->self)->targetname, G->cu_string_null) && !E(G->self)->impulse)
	{
		// objerror("target_state not targeted by anything");
		QBUILTIN(qb::objerror, QSTR(75963, "target_state not targeted by anything"));
	}
	// if (self.spawnflags & 1 && self.cu_include == cu_string_null)
	t0 = (float)((int)E(G->self)->spawnflags & (int)1.0f);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = QCPP_SEQ(E(G->self)->wad, G->cu_string_null);
	}
	if (t0 && t1)
	{
		// objerror("target_state relay has no include");
		QBUILTIN(qb::objerror, QSTR(75964, "target_state relay has no include"));
	}
	// if (self.style < 1 || self.style > 5)
	if (E(G->self)->style < 1.0f || E(G->self)->style > 5.0f)
	{
		// self.style = 1;
		QSETF(G->self, fld::style, 805226, 1.0f);
	}
	// self.use = cu_target_state_use;
	QSETI(G->self, fld::use, 805228, G->cu_target_state_use);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_ctrl.qc:300
void cu_target_lock_do (int cu_tname, float cu_locking)
{
	QCPP_ENTERF(22500, 2);
	int cu_t, cu_oself;
	// if (cu_tname == cu_string_null) return;
	if (QCPP_SEQ(cu_tname, G->cu_string_null))
	{
		QCPP_LEAVE(); return;
	}
	// cu_t = world;
	cu_t = G->world;
	// cu_t = find (cu_t, targetname, cu_tname);
s805235:
	QCPP_LOOP(4);
	cu_t = QBUILTINI(qb::find, cu_t, fld::targetname, cu_tname);
	// if (!cu_t) break;
	if (!cu_t)
	{
		// }
		QCPP_LEAVE(); return;
	}
	// if (cu_t.cu_lock)
	if (E(cu_t)->cu_lock)
	{
		// cu_oself = self;
		cu_oself = G->self;
		// self = cu_t;
		G->self = cu_t;
		// self.cu_lock(!cu_locking);
		QCALLD(E(G->self)->cu_lock, float(!cu_locking));
		// self = cu_oself;
		G->self = cu_oself;
		// else
		// if (cu_locking)
	}
	else if (cu_locking != 0.0f)
	{
		// cu_t.cu_customflags |= cu_CFL_LOCKED;
		QSETF(cu_t, fld::cu_customflags, 805255, (float)((int)E(cu_t)->cu_customflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
		// else
		// cu_t.cu_customflags = cu_not(cu_t.cu_customflags, cu_CFL_LOCKED);
	}
	else
	{
		F(OFS_RETURN) = qc::cu_not(E(cu_t)->cu_customflags, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
		QSETF(cu_t, fld::cu_customflags, 805261, F(OFS_RETURN));
		// if (cu_locking)
	}
	if (cu_locking != 0.0f)
	{
		// cu_dprint4(cu_t.classname, " with targetname ", cu_t.targetname, " is locked\n");
		qc::cu_dprint4(QI(QF(E(cu_t)->classname)), QSTR(75965, " with targetname "), QI(QF(E(cu_t)->targetname)), QSTR(75966, " is locked\n"));
		// else
		// cu_dprint4(cu_t.classname, " with targetname ", cu_t.targetname, " is unlocked\n");
	}
	else
	{
		qc::cu_dprint4(QI(QF(E(cu_t)->classname)), QSTR(75965, " with targetname "), QI(QF(E(cu_t)->targetname)), QSTR(75967, " is unlocked\n"));
		// } while ( cu_t );
	}
	if (cu_t) goto s805235;
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_ctrl.qc:333
void cu_lock_targets ()
{
	QCPP_ENTERF(22501, 3);
	// cu_target_lock_do(self.target,  cu_TRUE);
	qc::cu_target_lock_do(QI(QF(E(G->self)->target)), G->TRUE_);
	// cu_target_lock_do(self.cu_target2, cu_TRUE);
	qc::cu_target_lock_do(QI(QF(E(G->self)->cu_target2)), G->TRUE_);
	// cu_target_lock_do(self.cu_target3, cu_TRUE);
	qc::cu_target_lock_do(QI(QF(E(G->self)->cu_target3)), G->TRUE_);
	// cu_target_lock_do(self.cu_target4, cu_TRUE);
	qc::cu_target_lock_do(QI(QF(E(G->self)->cu_target4)), G->TRUE_);
	// self.state = cu_TRUE;
	QSETF(G->self, fld::state, 805290, G->TRUE_);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_ctrl.qc:341
void cu_unlock_targets ()
{
	QCPP_ENTERF(22502, 3);
	// cu_target_lock_do(self.target,  cu_FALSE);
	qc::cu_target_lock_do(QI(QF(E(G->self)->target)), G->cVR_OffHand);
	// cu_target_lock_do(self.cu_target2, cu_FALSE);
	qc::cu_target_lock_do(QI(QF(E(G->self)->cu_target2)), G->cVR_OffHand);
	// cu_target_lock_do(self.cu_target3, cu_FALSE);
	qc::cu_target_lock_do(QI(QF(E(G->self)->cu_target3)), G->cVR_OffHand);
	// cu_target_lock_do(self.cu_target4, cu_FALSE);
	qc::cu_target_lock_do(QI(QF(E(G->self)->cu_target4)), G->cVR_OffHand);
	// self.state = cu_FALSE;
	QSETF(G->self, fld::state, 805305, 0.0f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_ctrl.qc:350
void cu_target_lock_use ()
{
	QCPP_ENTERF(22503, 5);
	float cu_undoing = F(77399); // (read before written on a path: the VM's slot)
	float cu_locking, t0;
	// if (self.wait || self.cu_rand)
	t0 = E(G->self)->wait;
	if (t0 || E(G->self)->healamount)
	{
		// cu_undoing = cu_TRUE;
		cu_undoing = G->TRUE_;
		// self.nextthink = time + self.wait + random() * self.cu_rand;
		t0 = G->time + E(G->self)->wait;
		F(OFS_RETURN) = qbi::random();
		t0 = t0 + (F(OFS_RETURN) * E(G->self)->healamount);
		QSETF(G->self, fld::nextthink, 805320, t0);
	}
	// if (!(self.spawnflags & cu_SPAWN_LOCK_NOTOGGLE))
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_)))
	{
		// self.state = !self.state;
		QSETF(G->self, fld::state, 805327, !E(G->self)->state);
		// cu_locking = self.state;
		cu_locking = E(G->self)->state;
		// else if (self.spawnflags & cu_SPAWN_LOCK_LOCK_ONLY)
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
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
		qc::cu_lock_targets();
		// if (cu_undoing) self.think = cu_unlock_targets;
		if (cu_undoing != 0.0f)
		{
			QSETI(G->self, fld::think, 805343, G->cu_unlock_targets);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_unlock_targets();
	qc::cu_unlock_targets();
	// if (cu_undoing) self.think = cu_lock_targets;
	if (cu_undoing != 0.0f)
	{
		QSETI(G->self, fld::think, 805349, G->cu_lock_targets);
	}
	// }
	QCPP_LEAVE(); return;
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
void cu_target_lock ()
{
	QCPP_ENTERF(22504, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.use = cu_target_lock_use;
	QSETI(G->self, fld::use, 805356, G->cu_target_lock_use);
	// self.state = 0;
	QSETF(G->self, fld::state, 805358, 0.0f);
	// if (self.spawnflags & cu_SPAWN_LOCK_START)
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.think = cu_lock_targets;
		QSETI(G->self, fld::think, 805364, G->cu_lock_targets);
		// self.nextthink = time + 0.25;
		QSETF(G->self, fld::nextthink, 805367, G->time + 0.25f);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_ctrl.qc:433
void cu_counter_reset ()
{
	QCPP_ENTERF(22505, 6);
	// self.state = 0;
	QSETF(G->self, fld::state, 805370, 0.0f);
	// if (self.spawnflags & cu_SPAWNFLAG_NOMESSAGE)
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// centerprint (self.enemy, "Counter has reset!");
	qc::centerprint(QI(QF(E(G->self)->enemy)), QSTR(75968, "Counter has reset!"));
	// sound (self.enemy, cu_CHAN_VOICE, "misc/talk.wav", 1, cu_ATTN_NORM);
	qc::sound(QI(QF(E(G->self)->enemy)), G->VR_ATT_DAGGER_, QSTR(54050, "misc/talk.wav"), 1.0f, G->TRUE_);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_ctrl.qc:443
void cu_counter_use ()
{
	QCPP_ENTERF(22506, 2);
	float cu_rem, t0;
	int t1;
	// cu_playercount_convert(count);
	qc::cu_playercount_convert(fld::count);
	// if (time < self.cu_attack_finished) return;
	if (G->time < E(G->self)->cu_attack_finished)
	{
		QCPP_LEAVE(); return;
	}
	// self.enemy = cu_SUB_PlayerizeActivator();
	I(OFS_RETURN) = qc::cu_SUB_PlayerizeActivator();
	QSETI(G->self, fld::enemy, 805394, I(OFS_RETURN));
	// if (self.spawnflags & 4)
	if ((float)((int)E(G->self)->spawnflags & (int)4.0f) != 0.0f)
	{
		// self.think = cu_counter_reset;
		QSETI(G->self, fld::think, 805400, G->cu_counter_reset);
		// self.nextthink = time + self.wait;
		QSETF(G->self, fld::nextthink, 805404, G->time + E(G->self)->wait);
	}
	// self.state = self.state + 1;
	QSETF(G->self, fld::state, 805408, E(G->self)->state + 1.0f);
	// if (self.state > self.count)
	if (E(G->self)->state > E(G->self)->count)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.state != self.count)
	t1 = QI(E(G->self)->count);
	if (E(G->self)->state != QF(t1))
	{
		// float cu_rem = self.count - self.state;
		t1 = QI(E(G->self)->state);
		cu_rem = E(G->self)->count - QF(t1);
		// if (self.enemy.classname == "player" && !(self.spawnflags & cu_SPAWNFLAG_NOMESSAGE))
		t0 = QCPP_SEQ(E(E(G->self)->enemy)->classname, QSTR(53483, "player"));
		if (QI(t0))
		{
			t1 = QI(!(float)((int)E(G->self)->spawnflags & (int)G->TRUE_));
		}
		if (t0 && QF(t1))
		{
			// if (cu_rem >= 6)
			if (cu_rem >= 6.0f)
			{
				// centerprint (self.enemy, "There are more to go ...");
				qc::centerprint(QI(QF(E(G->self)->enemy)), QSTR(75969, "There are more to go ..."));
				// return;
				QCPP_LEAVE(); return;
			}
			// else if (cu_rem == 5)
			if (cu_rem == 5.0f)
			{
				// centerprint (self.enemy, "There are 5 more to go ...");
				qc::centerprint(QI(QF(E(G->self)->enemy)), QSTR(75970, "There are 5 more to go ..."));
				// return;
				QCPP_LEAVE(); return;
			}
			// else if (cu_rem == 4)
			if (cu_rem == 4.0f)
			{
				// centerprint (self.enemy, "There are 4 more to go ...");
				qc::centerprint(QI(QF(E(G->self)->enemy)), QSTR(75971, "There are 4 more to go ..."));
				// return;
				QCPP_LEAVE(); return;
			}
			// else if (cu_rem == 3)
			if (cu_rem == 3.0f)
			{
				// centerprint (self.enemy, "There are 3 more to go ...");
				qc::centerprint(QI(QF(E(G->self)->enemy)), QSTR(75972, "There are 3 more to go ..."));
				// return;
				QCPP_LEAVE(); return;
			}
			// else if (cu_rem == 2)
			if (cu_rem == 2.0f)
			{
				// centerprint (self.enemy, "Only 2 more to go ...");
				qc::centerprint(QI(QF(E(G->self)->enemy)), QSTR(75973, "Only 2 more to go ..."));
				// return;
				QCPP_LEAVE(); return;
			}
			// centerprint (self.enemy, "Only 1 more to go ...");
			qc::centerprint(QI(QF(E(G->self)->enemy)), QSTR(75974, "Only 1 more to go ..."));
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// self.nextthink = 0;
	QSETF(G->self, fld::nextthink, 805465, 0.0f);
	// if (self.enemy.classname == "player" && self.message != cu_string_null)
	t0 = QCPP_SEQ(E(E(G->self)->enemy)->classname, QSTR(53483, "player"));
	if (QI(t0))
	{
		t1 = QI(QCPP_SNE(E(G->self)->message, G->cu_string_null));
	}
	if (t0 && QF(t1))
	{
		// cu_SUB_PrintMessage();
		qc::cu_SUB_PrintMessage();
	}
	// if (self.wait >= 0)
	if (E(G->self)->wait >= 0.0f)
	{
		// self.state = 0; // repeatable
		QSETF(G->self, fld::state, 805479, 0.0f);
	}
	// cu_SUB_UseTargetsSilent();
	qc::cu_SUB_UseTargetsSilent();
	// if (self.wait > 0)
	if (E(G->self)->wait > 0.0f)
	{
		// self.cu_attack_finished = time + self.wait;
		QSETF(G->self, fld::cu_attack_finished, 805487, G->time + E(G->self)->wait);
	}
	// }
	QCPP_LEAVE(); return;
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
void cu_trigger_counter ()
{
	QCPP_ENTERF(22507, 1);
	float t0;
	int t1 = I(87872); // (read before written on a path: the VM's slot)
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.wait)
	if (!QI(E(G->self)->wait))
	{
		// if (self.spawnflags & 6) // 2 or 4
		if ((float)((int)E(G->self)->spawnflags & (int)6.0f) != 0.0f)
		{
			// self.wait = 1;
			QSETF(G->self, fld::wait, 805500, 1.0f);
			// else
			// self.wait = -1;
		}
		else
		{
			QSETF(G->self, fld::wait, 805503, -1.0f);
			// if (!self.count)
		}
	}
	if (!QI(E(G->self)->count))
	{
		// self.count = 2;
		QSETF(G->self, fld::count, 805507, 2.0f);
	}
	// if (!(self.spawnflags & cu_SPAWNFLAG_NOMESSAGE) && self.message == cu_string_null)
	t0 = !(float)((int)E(G->self)->spawnflags & (int)G->TRUE_);
	if (QI(t0))
	{
		t1 = QI(QCPP_SEQ(E(G->self)->message, G->cu_string_null));
	}
	if (t0 && QF(t1))
	{
		// self.message = "Sequence completed!";
		QSETI(G->self, fld::message, 805517, QSTR(56853, "Sequence completed!"));
	}
	// self.use = cu_counter_use;
	QSETI(G->self, fld::use, 805519, G->cu_counter_use);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_ctrl.qc:555
void cu_timer_think ()
{
	QCPP_ENTERF(22508, 2);
	float t0;
	// cu_playercount_convert(count);
	qc::cu_playercount_convert(fld::count);
	// if (self.state == self.count) {
	if (E(G->self)->state == E(G->self)->count)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.nextthink > time) // turn off again
	if (E(G->self)->nextthink > G->time)
	{
		// self.nextthink = 0;
		QSETF(G->self, fld::nextthink, 805532, 0.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + self.wait + random() * self.cu_rand;
	t0 = G->time + E(G->self)->wait;
	F(OFS_RETURN) = qbi::random();
	t0 = t0 + (F(OFS_RETURN) * E(G->self)->healamount);
	QSETF(G->self, fld::nextthink, 805541, t0);
	// self.state += 1;
	QSETF(G->self, fld::state, 805545, E(G->self)->state + 1.0f);
	// cu_activator = self.owner;
	G->cu_activator = E(G->self)->owner;
	// cu_SUB_UseTargets();
	qc::cu_SUB_UseTargets();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_ctrl.qc:576
void cu_timer_use ()
{
	QCPP_ENTERF(22509, 2);
	// dprint("in timer_use\n");
	QBUILTIN(qb::dprint, QSTR(75975, "in timer_use\n"));
	// self.owner = cu_activator;
	QSETI(G->self, fld::owner, 805552, G->cu_activator);
	// self.state = 0;
	QSETF(G->self, fld::state, 805554, 0.0f);
	// cu_timer_think();
	qc::cu_timer_think();
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED trigger_timer (.5 .5 .5) (-16 -16 -16) (16 16 16) START_ON
Fires its targets once every "wait" seconds. If "count" is set, it will only fire that many times and then stop. Set "rand" to add a random extra delay to the wait interval.

SPAWNFLAGS
START_ON: do not wait until triggered to begin firing
*/
// copper/cu_t_ctrl.qc:603
void cu_trigger_timer ()
{
	QCPP_ENTERF(22510, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.wait)
	if (!QI(E(G->self)->wait))
	{
		// self.wait = 1;
		QSETF(G->self, fld::wait, 805564, 1.0f);
	}
	// if (self.cu_rand < 0)
	if (E(G->self)->healamount < 0.0f)
	{
		// self.cu_rand = 0;
		QSETF(G->self, fld::cu_rand, 805569, 0.0f);
	}
	// self.think = cu_timer_think;
	QSETI(G->self, fld::think, 805571, G->cu_timer_think);
	// self.use = cu_timer_use;
	QSETI(G->self, fld::use, 805573, G->cu_timer_use);
	// if (self.spawnflags & 1) // start on
	if ((float)((int)E(G->self)->spawnflags & (int)1.0f) != 0.0f)
	{
		// self.nextthink = time + self.wait;
		QSETF(G->self, fld::nextthink, 805581, G->time + E(G->self)->wait);
		// self.owner = nextent(world); // use first player as activator since we're never triggered by an activator
		QBUILTIN(qb::nextent, G->world);
		QSETI(G->self, fld::owner, 805585, I(OFS_RETURN));
	}
	// if (!self.count)
	if (!QI(E(G->self)->count))
	{
		// self.count = -1;
		QSETF(G->self, fld::count, 805589, -1.0f);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_ctrl.qc:629
void cu_target_playercount_go ()
{
	QCPP_ENTERF(22511, 4);
	float cu_f;
	// if (self.spawnflags & cu_SPAWN_TPC_BY_TWOS)
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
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
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// cu_SUB_UseTargetsByField(target);
		qc::cu_SUB_UseTargetsByField(fld::target);
		// if (cu_clients > 1 * cu_f) cu_SUB_UseTargetsByField(cu_target2);
		if (G->cu_clients > cu_f)
		{
			qc::cu_SUB_UseTargetsByField(fld::cu_target2);
		}
		// if (cu_clients > 2 * cu_f) cu_SUB_UseTargetsByField(cu_target3);
		if (G->cu_clients > (2.0f * cu_f))
		{
			qc::cu_SUB_UseTargetsByField(fld::cu_target3);
		}
		// if (cu_clients > 3 * cu_f) cu_SUB_UseTargetsByField(cu_target4);
		if (G->cu_clients > (3.0f * cu_f))
		{
			qc::cu_SUB_UseTargetsByField(fld::cu_target4);
		}
		// else
		// if (cu_clients <= 1 * cu_f) cu_SUB_UseTargetsByField(target);
	}
	else if (G->cu_clients <= cu_f)
	{
		qc::cu_SUB_UseTargetsByField(fld::target);
		// else if (cu_clients <= 2 * cu_f) cu_SUB_UseTargetsByField(cu_target2);
	}
	else if (G->cu_clients <= (2.0f * cu_f))
	{
		qc::cu_SUB_UseTargetsByField(fld::cu_target2);
		// else if (cu_clients <= 3 * cu_f) cu_SUB_UseTargetsByField(cu_target3);
	}
	else if (G->cu_clients <= (3.0f * cu_f))
	{
		qc::cu_SUB_UseTargetsByField(fld::cu_target3);
		// else if (cu_clients <= 4 * cu_f) cu_SUB_UseTargetsByField(cu_target4);
	}
	else if (G->cu_clients <= (4.0f * cu_f))
	{
		qc::cu_SUB_UseTargetsByField(fld::cu_target4);
	}
	// cu_SUB_KillTargets(self.killtarget);
	qc::cu_SUB_KillTargets(QI(QF(E(G->self)->killtarget)));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_ctrl.qc:655
void cu_target_playercount_go_delay ()
{
	QCPP_ENTERF(22512, 1);
	// cu_target_playercount_go();
	QCPP_CALL(805645, 0, qct::cu_target_playercount_go);
	// remove(self);
	I(OFS_PARM0) = G->self;
	QCPP_BUILTIN(805647, 1, 14); // remove
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_ctrl.qc:661
void cu_target_playercount_use ()
{
	QCPP_ENTERF(22513, 3);
	int cu_tpc;
	// if (self.delay > 0)
	if (E(G->self)->delay > 0.0f)
	{
		// cu_tpc = spawn();
		cu_tpc = QBUILTINI(qb::spawn);
		// cu_tpc.spawnflags = self.spawnflags;
		QSETF(cu_tpc, fld::spawnflags, 805655, E(G->self)->spawnflags);
		// cu_SUB_CopyTargets(cu_tpc);
		qc::cu_SUB_CopyTargets(cu_tpc);
		// cu_tpc.nextthink = time + self.delay;
		QSETF(cu_tpc, fld::nextthink, 805661, G->time + E(G->self)->delay);
		// cu_tpc.think = cu_target_playercount_go_delay;
		QSETI(cu_tpc, fld::think, 805663, G->cu_target_playercount_go_delay);
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_target_playercount_go();
	qc::cu_target_playercount_go();
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED target_playercount (.5 .5 .5) (-8 -8 -8) (8 8 8) LT_EQUAL BY_TWOS
Checks the number of players currently connected when triggered, and fires exclusively one of target/2/3/4 depending on the count. If one player is connected, it only fires 'target', if two are connected it fires 'target2', and so on. 

SPAWNFLAGS
LT_EQUAL: Fires all targetnames UP TO the current player count (so with four players connected, all four targets would fire instead of just target4)
BY_TWOS: require double the number of players for each threshhold (for scaling up to 8 players)
*/
// copper/cu_t_ctrl.qc:697
void cu_target_playercount ()
{
	QCPP_ENTERF(22514, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn())
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.use = cu_target_playercount_use;
	QSETI(G->self, fld::use, 805672, G->cu_target_playercount_use);
	// }
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_trigger_relay_msg ()
{
	float *const qg = qcvm->globals;
	qc::cu_trigger_relay_msg ();
	QCPP_DONEG();
}
void cu_trigger_relay_release ()
{
	float *const qg = qcvm->globals;
	qc::cu_trigger_relay_release ();
	QCPP_DONEG();
}
void cu_trigger_relay_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_trigger_relay_use ();
	QCPP_DONEG();
}
void cu_trigger_relay ()
{
	float *const qg = qcvm->globals;
	qc::cu_trigger_relay ();
	QCPP_DONEG();
}
void cu_target_state_compare ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_target_state_compare (I(OFS_PARM0));
}
void cu_target_state_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_state_use ();
	QCPP_DONEG();
}
void cu_target_state ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_state ();
	QCPP_DONEG();
}
void cu_target_lock_do ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_lock_do (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void cu_lock_targets ()
{
	float *const qg = qcvm->globals;
	qc::cu_lock_targets ();
	QCPP_DONEG();
}
void cu_unlock_targets ()
{
	float *const qg = qcvm->globals;
	qc::cu_unlock_targets ();
	QCPP_DONEG();
}
void cu_target_lock_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_lock_use ();
	QCPP_DONEG();
}
void cu_target_lock ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_lock ();
	QCPP_DONEG();
}
void cu_counter_reset ()
{
	float *const qg = qcvm->globals;
	qc::cu_counter_reset ();
	QCPP_DONEG();
}
void cu_counter_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_counter_use ();
	QCPP_DONEG();
}
void cu_trigger_counter ()
{
	float *const qg = qcvm->globals;
	qc::cu_trigger_counter ();
	QCPP_DONEG();
}
void cu_timer_think ()
{
	float *const qg = qcvm->globals;
	qc::cu_timer_think ();
	QCPP_DONEG();
}
void cu_timer_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_timer_use ();
	QCPP_DONEG();
}
void cu_trigger_timer ()
{
	float *const qg = qcvm->globals;
	qc::cu_trigger_timer ();
	QCPP_DONEG();
}
void cu_target_playercount_go ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_playercount_go ();
	QCPP_DONEG();
}
void cu_target_playercount_go_delay ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_playercount_go_delay ();
	QCPP_DONEG();
}
void cu_target_playercount_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_playercount_use ();
	QCPP_DONEG();
}
void cu_target_playercount ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_playercount ();
	QCPP_DONEG();
}
} // namespace qct
