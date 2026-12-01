// cu_buttons.cpp -- the game code of QuakeC's copper/cu_buttons.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_buttons.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int cu_target2 = 4275;
constexpr int cu_target4 = 4277;
constexpr int cu_target3 = 4276;
constexpr int target = 90;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_button_wait = 22386;
constexpr int cu_button_done = 22387;
constexpr int cu_button_return = 22388;
constexpr int cu_button_blocked = 22389;
constexpr int cu_button_fire = 22390;
constexpr int cu_button_use = 22391;
constexpr int cu_button_touch = 22392;
constexpr int cu_button_done_unlock = 22393;
constexpr int cu_button_lock = 22394;
constexpr int cu_button_killed = 22395;
constexpr int cu_button_force = 22396;
constexpr int cu_button_sounds = 22397;
constexpr int cu_func_button = 22398;
constexpr int cu_func_button_spawn = 22399;
constexpr int cu_skillbutton_go_up = 22400;
constexpr int cu_skillbutton_hit_top = 22401;
constexpr int cu_skillbutton_go_down = 22402;
constexpr int cu_skillbutton_hit_bottom = 22403;
constexpr int cu_skillbutton_activate = 22404;
constexpr int cu_skillbutton_touch = 22405;
constexpr int cu_skillbutton_use = 22406;
constexpr int cu_skillbutton_die = 22407;
constexpr int cu_func_button_skill = 22408;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm buttons_airbut1_wav {56434}; // "buttons/airbut1.wav"
constexpr game::StrImm buttons_switch02_wav {56436}; // "buttons/switch02.wav"
constexpr game::StrImm buttons_switch04_wav {56437}; // "buttons/switch04.wav"
constexpr game::StrImm buttons_switch21_wav {56435}; // "buttons/switch21.wav"
constexpr game::StrImm easy_skill_selected {75934}; // "EASY skill selected"
constexpr game::StrImm hard_skill_selected {75935}; // "HARD skill selected"
constexpr game::StrImm misc_trigger1_wav {56846}; // "misc/trigger1.wav"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n2 {54925}; // "2"
constexpr game::StrImm n3 {54890}; // "3"
constexpr game::StrImm normal_skill_selected {75937}; // "NORMAL skill selected"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm skill_selected {75936}; // "......... skill selected"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_buttons.qc:15
void cu_button_wait ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_button_wait);
	const Ent self = game::self ();
	int t0;
	// self.state = cu_STATE_TOP;
	self.set (&qfields::state, 0.0f);
	// self.nextthink = self.ltime + self.wait;
	t0 = QI (self->ltime + self->wait);
	self.set (&qfields::nextthink, QF (t0));
	// self.think = cu_button_return;
	self.set (&qfields::think, G->cu_button_return);
	// cu_activator = self.enemy;
	G->cu_activator = self->enemy;
	// self.frame = 1;   // use alternate textures
	self.set (&qfields::frame, 1.0f);
	// if (self.cu_customflags & cu_CFL_LOCKED) return;
	if ((float)((int)self->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		return;
	}
	// if (!cu_SUB_UseTargetsAlt(cu_target2))
	t0 = QI (qc::cu_SUB_UseTargetsAlt (fld::cu_target2));
	if (!t0)
	{
		// cu_SUB_UseTargets();
		qc::cu_SUB_UseTargets ();
	}
	// }
}

// copper/cu_buttons.qc:27
void cu_button_done ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_button_done);
	const Ent self = game::self ();
	// self.frame = 0;   // use normal textures
	self.set (&qfields::frame, 0.0f);
	// self.state = cu_STATE_BOTTOM;
	self.set (&qfields::state, G->TRUE_);
	// if (self.cu_customflags & cu_CFL_LOCKED) return;
	if ((float)((int)self->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		return;
	}
	// cu_SUB_UseTargetsAlt(cu_target4);
	qc::cu_SUB_UseTargetsAlt (fld::cu_target4);
	// }
}

// copper/cu_buttons.qc:35
void cu_button_return ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_button_return);
	const Ent self = game::self ();
	// if (self.cu_customflags & cu_CFL_LOCKED) return;
	if ((float)((int)self->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		return;
	}
	// self.state = cu_STATE_DOWN;
	self.set (&qfields::state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// cu_SUB_CalcMove (self.pos1, self.speed, cu_button_done);
	qc::cu_SUB_CalcMove (self, self->pos1, self->speed, G->cu_button_done);
	// self.frame = 0;   // use normal textures
	self.set (&qfields::frame, 0.0f);
	// if (self.health)
	if (self->health != 0.0f)
	{
		// self.takedamage = cu_DAMAGE_YES; // can be shot again
		self.set (&qfields::takedamage, G->TRUE_);
	}
	// cu_SUB_UseTargetsAlt(cu_target3);
	qc::cu_SUB_UseTargetsAlt (fld::cu_target3);
	// }
}

// copper/cu_buttons.qc:47
void cu_button_blocked ()
{
	const FnFrame frame (fnum::cu_button_blocked);
	// }
}

// copper/cu_buttons.qc:52
void cu_button_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_button_fire);
	const Ent self = game::self ();
	// if (self.cu_customflags & cu_CFL_LOCKED) return;
	if ((float)((int)self->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		return;
	}
	// if (self.state == cu_STATE_UP || self.state == cu_STATE_TOP)
	if (self->state == G->VR_ATT_DAGGER_ || self->state == G->cVR_OffHand)
	{
		// return;
		return;
	}
	// if (self.noise != cu_string_null)
	if (QI (QCPP_SNE (self->noise, G->cu_string_null)))
	{
		// sound (self, cu_CHAN_VOICE, self.noise, 1, cu_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, self->noise, 1.0f, G->TRUE_);
	}
	// self.state = cu_STATE_UP;
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
	// cu_SUB_UseTargetsAlt(target);
	qc::cu_SUB_UseTargetsAlt (fld::target);
	// cu_SUB_CalcMove (self.pos2, self.speed, cu_button_wait);
	qc::cu_SUB_CalcMove (self, self->pos2, self->speed, G->cu_button_wait);
	// }
}

// copper/cu_buttons.qc:67
void cu_button_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_button_use);
	const Ent self = game::self ();
	// if (self.cu_customflags & cu_CFL_LOCKED) return;
	if ((float)((int)self->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		return;
	}
	// self.enemy = cu_activator;
	self.set (&qfields::enemy, G->cu_activator);
	// if (self.state == cu_STATE_UP || self.state == cu_STATE_DOWN)
	if (self->state == G->VR_ATT_DAGGER_ || self->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// return;
		return;
	}
	// cu_button_fire ();
	qc::cu_button_fire ();
	// }
}

// copper/cu_buttons.qc:78
void cu_button_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_button_touch);
	const Ent self = game::self ();
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.cu_customflags & cu_CFL_LOCKED) return;
	if ((float)((int)self->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		return;
	}
	// if (other.classname != "player" || other.health <= 0)
	t0 = QCPP_SNE (E (G->other)->classname, qstr::player);
	if (!QI (t0))
	{
		t1 = E (G->other)->health <= 0.0f;
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// self.enemy = other;
	self.set (&qfields::enemy, G->other);
	// cu_button_fire ();
	qc::cu_button_fire ();
	// }
}

// copper/cu_buttons.qc:89
void cu_button_done_unlock ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_button_done_unlock);
	const Ent self = game::self ();
	// cu_button_done();
	qc::cu_button_done ();
	// self.cu_customflags = cu_not(self.cu_customflags,cu_CFL_LOCKED);
	self.set (&qfields::cu_customflags, qc::cu_not (self->cu_customflags, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	// }
}

// copper/cu_buttons.qc:95
void cu_button_lock (Ent self, float cu_unlock)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_button_lock);
	// if (cu_unlock)
	if (cu_unlock != 0.0f)
	{
		// if (self.max_health)
		if (self->max_health != 0.0f)
		{
			// self.takedamage = cu_DAMAGE_YES;
			self.set (&qfields::takedamage, G->TRUE_);
			// self.health = self.max_health;
			self.set (&qfields::health, self->max_health);
		}
		// self.frame = 0;   // use normal textures
		self.set (&qfields::frame, 0.0f);
		// self.state = cu_STATE_DOWN;
		self.set (&qfields::state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// cu_SUB_CalcMove (self.pos1, self.speed, cu_button_done_unlock);
		qc::cu_SUB_CalcMove (self, self->pos1, self->speed, G->cu_button_done_unlock);
		// }
		return;
	}
	// self.cu_customflags |= cu_CFL_LOCKED;
	self.set (&qfields::cu_customflags, (float)((int)self->cu_customflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	// if (self.max_health)
	if (self->max_health != 0.0f)
	{
		// self.takedamage = cu_DAMAGE_NO;
		self.set (&qfields::takedamage, 0.0f);
	}
	// self.state = cu_STATE_UP;
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
	// cu_SUB_CalcMove (self.pos2, self.speed, cu_button_wait);
	qc::cu_SUB_CalcMove (self, self->pos2, self->speed, G->cu_button_wait);
	// }
}

// copper/cu_buttons.qc:149
void cu_button_killed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_button_killed);
	const Ent self = game::self ();
	// if (self.cu_customflags & cu_CFL_LOCKED) return;
	if ((float)((int)self->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		return;
	}
	// self.enemy = cu_damage_attacker;
	self.set (&qfields::enemy, G->cu_damage_attacker);
	// self.health = self.max_health;
	self.set (&qfields::health, self->max_health);
	// self.takedamage = cu_DAMAGE_NO; // wil be reset upon return
	self.set (&qfields::takedamage, 0.0f);
	// cu_button_fire();
	qc::cu_button_fire ();
	// }
}

// copper/cu_buttons.qc:158
void cu_button_force (Ent cu_b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_button_force);
	// cu_b.enemy = self;
	cu_b.set (&qfields::enemy, G->self);
	// cu_SUB_CallAsSelf(cu_button_fire, cu_b);
	qc::cu_SUB_CallAsSelf (G->cu_button_fire, cu_b);
	// }
}

// copper/cu_buttons.qc:164
void cu_button_sounds (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_button_sounds);
	// if (self.sounds == 0)
	switch (qcpp_case (self->sounds))
	{
		case 0:
			// self.noise = "buttons/airbut1.wav";
			self.set (&qfields::noise, qstr::buttons_airbut1_wav);
			// else if (self.sounds == 1)
			break;
		case 1:
			// self.noise = "buttons/switch21.wav";
			self.set (&qfields::noise, qstr::buttons_switch21_wav);
			// else if (self.sounds == 2)
			break;
		case 2:
			// self.noise = "buttons/switch02.wav";
			self.set (&qfields::noise, qstr::buttons_switch02_wav);
			// else if (self.sounds == 3)
			break;
		case 3:
			// self.noise = "buttons/switch04.wav";
			self.set (&qfields::noise, qstr::buttons_switch04_wav);
			// else if (self.sounds == 4)
			break;
		case 4:
			// self.noise = "misc/trigger1.wav";
			self.set (&qfields::noise, qstr::misc_trigger1_wav);
			break;
	}
	// cu_precache_sound_safe (self.noise);
	qc::cu_precache_sound_safe (self->noise);
	// }
}

/*cu:QUAKED func_button (0 .5 .8) ? - - - - - - - START_INVIS
When a button is touched, it moves some distance in the direction of its angle, triggers all of its targets, waits some time, then returns to its original position where it can be triggered again.
Acts as if touched when triggered. Will depress itself when locked by a target_lock to look inactive.

"angle"		determines the opening direction
"target"	all entities with a matching targetname will be used
"speed"		override the default 40 speed
"wait"		override the default 1 second wait (-1 = never return)
"lip"		override the default 4 pixel lip remaining at end of move
"health"	if set, the button must be killed instead of touched
"sounds"
0) steam metal
1) wooden clunk
2) metallic click
3) in-out
4) trigger noise (big light switch)

Alt Target Pattern: 'target' when touched, 'target2' when fully depressed, 'target3' when returning, 'target4' when fully out.
*/
// copper/cu_buttons.qc:233
void cu_func_button (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_button);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// cu_button_sounds();
	qc::cu_button_sounds (self);
	// cu_SetMovedir ();
	qc::cu_SetMovedir (self);
	// if (!self.speed)
	if (!QI (self->speed))
	{
		// self.speed = 40;
		self.set (&qfields::speed, 40.0f);
	}
	// if (!self.wait)
	if (!QI (self->wait))
	{
		// self.wait = 1;
		self.set (&qfields::wait, 1.0f);
	}
	// if (!self.lip)
	if (!QI (self->lip))
	{
		// self.lip = 4;
		self.set (&qfields::lip, 4.0f);
	}
	// self.state = cu_STATE_BOTTOM;
	self.set (&qfields::state, G->TRUE_);
	// if (self.spawnflags & 128)
	if ((float)((int)self->spawnflags & (int)128.0f) != 0.0f)
	{
		// self.use = cu_func_button_spawn;
		self.set (&qfields::use, G->cu_func_button_spawn);
		// }
		return;
	}
	// cu_func_button_spawn();
	qc::cu_func_button_spawn (self);
	// }
}

// copper/cu_buttons.qc:254
void cu_func_button_spawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_button_spawn);
	glm::vec3 v0;
	// self.movetype = cu_MOVETYPE_PUSH;
	self.set (&qfields::movetype, G->AID_PLASMA_);
	// self.solid = cu_SOLID_BSP;
	self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel (self, self.model);
	bi::setmodel (self, self->model);
	// fabs(self.movedir*self.size) - self.lip);
	F (OFS_RETURN) = qbi::fabs (qdot (self->movedir, self->size));
	F (OFS_RETURN) = qc::cu_zeroconvertdefault (self->distance, F (OFS_RETURN) - self->lip);
	self.set (&qfields::distance, F (OFS_RETURN));
	// self.pos1 = self.origin;
	self.set (&qfields::pos1, self->origin);
	// self.pos2 = self.pos1 + self.movedir * self.distance;
	v0 = self->pos1 + (self->movedir * self->distance);
	self.set (&qfields::pos2, v0);
	// self.blocked = cu_button_blocked;
	self.set (&qfields::blocked, G->cu_button_blocked);
	// self.use = cu_button_use;
	self.set (&qfields::use, G->cu_button_use);
	// self.cu_lock = cu_button_lock;
	self.set (&qfields::cu_lock, G->cu_button_lock);
	// if (self.health)
	if (self->health != 0.0f)
	{
		// self.max_health = self.health;
		self.set (&qfields::max_health, self->health);
		// self.cu_th_die = cu_button_killed;
		self.set (&qfields::cu_th_die, G->cu_button_killed);
		// self.takedamage = cu_DAMAGE_YES;
		self.set (&qfields::takedamage, G->TRUE_);
		// else
		// self.touch = cu_button_touch;
	}
	else
	{
		self.set (&qfields::touch, G->cu_button_touch);
		// if (self.cu_customflags & cu_CFL_LOCKED)
	}
	if ((float)((int)self->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// cu_button_lock(cu_FALSE);
		qc::cu_button_lock (self, G->cVR_OffHand);
	}
	// }
}

// copper/cu_buttons.qc:300
void cu_skillbutton_go_up ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_skillbutton_go_up);
	const Ent self = game::self ();
	float cu_spd;
	// if (self.state == cu_STATE_UP || self.state == cu_STATE_TOP) return;
	if (self->state == G->VR_ATT_DAGGER_ || self->state == G->cVR_OffHand)
	{
		return;
	}
	// self.state = cu_STATE_UP;
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
	// self.frame = 1;
	self.set (&qfields::frame, 1.0f);
	// if (self.max_health)
	if (self->max_health != 0.0f)
	{
		// self.takedamage = cu_DAMAGE_NO;
		self.set (&qfields::takedamage, 0.0f);
	}
	// if (cu_initCleanup || time < 1.2)
	if (G->cu_initCleanup || (G->time < 1.20000005f))
	{
		// cu_spd = cu_A_SHITLOAD;
		cu_spd = G->cu_A_SHITLOAD;
		// else
		// if (self.noise != cu_string_null)
	}
	else
	{
		if (QI (QCPP_SNE (self->noise, G->cu_string_null)))
		{
			// sound (self, cu_CHAN_VOICE, self.noise, 1, cu_ATTN_NORM);
			qc::sound (G->self, G->VR_ATT_DAGGER_, self->noise, 1.0f, G->TRUE_);
		}
		// cu_spd = self.speed;
		cu_spd = self->speed;
		// cu_SUB_CalcMoveLight(self.pos1, self.pos2, cu_spd, cu_skillbutton_hit_top, cu_FALSE);
	}
	qc::cu_SUB_CalcMoveLight (self, self->pos1, self->pos2, cu_spd, G->cu_skillbutton_hit_top, G->cVR_OffHand);
	// cu_SUB_UseTargetsAlt(target);
	qc::cu_SUB_UseTargetsAlt (fld::target);
	// }
}

// copper/cu_buttons.qc:324
void cu_skillbutton_hit_top ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_skillbutton_hit_top);
	const Ent self = game::self ();
	int t1 = I (87872); // (read before written on a path: the VM's slot)
	int t0;
	// self.state = cu_STATE_TOP;
	self.set (&qfields::state, 0.0f);
	// if (!cu_SUB_UseTargetsAlt(cu_target2))
	t0 = QI (qc::cu_SUB_UseTargetsAlt (fld::cu_target2));
	if (!t0)
	{
		// cu_SUB_UseTargetsSilent();
		qc::cu_SUB_UseTargetsSilent ();
	}
	// cu_bmodel_lightstyle(self, 0);
	qc::cu_bmodel_lightstyle (G->self, 0.0f);
	// if (self.enemy && self.enemy.classname == "player")
	t0 = self->enemy.ofs ();
	if (t0)
	{
		t1 = QI (QCPP_SEQ (E (self->enemy)->classname, qstr::player));
	}
	if (QF (t0) && QF (t1))
	{
		// cu_centerprintall(self.message);
		qc::cu_centerprintall (self->message);
		// self.enemy = world;
		self.set (&qfields::enemy, G->world);
	}
	// }
}

// copper/cu_buttons.qc:342
void cu_skillbutton_go_down ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_skillbutton_go_down);
	const Ent self = game::self ();
	float cu_spd;
	// if (self.state == cu_STATE_DOWN || self.state == cu_STATE_BOTTOM) return;
	if (self->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_ || self->state == G->TRUE_)
	{
		return;
	}
	// self.state = cu_STATE_DOWN;
	self.set (&qfields::state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.enemy = world;
	self.set (&qfields::enemy, G->world);
	// if (cu_initCleanup || time < 1.2)
	if (G->cu_initCleanup || (G->time < 1.20000005f))
	{
		// cu_spd = cu_A_SHITLOAD;
		cu_spd = G->cu_A_SHITLOAD;
		// else
		// cu_spd = self.speed2;
	}
	else
	{
		cu_spd = self->speed2;
		// cu_SUB_CalcMoveLight(self.pos2, self.pos1, cu_spd, cu_skillbutton_hit_bottom, cu_TRUE);
	}
	qc::cu_SUB_CalcMoveLight (self, self->pos2, self->pos1, cu_spd, G->cu_skillbutton_hit_bottom, G->TRUE_);
	// cu_SUB_UseTargetsAlt(cu_target3);
	qc::cu_SUB_UseTargetsAlt (fld::cu_target3);
	// }
}

// copper/cu_buttons.qc:360
void cu_skillbutton_hit_bottom ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_skillbutton_hit_bottom);
	const Ent self = game::self ();
	// self.state = cu_STATE_BOTTOM;
	self.set (&qfields::state, G->TRUE_);
	// self.frame = 0;
	self.set (&qfields::frame, 0.0f);
	// cu_bmodel_lightstyle(self, 1);
	qc::cu_bmodel_lightstyle (G->self, 1.0f);
	// if (self.max_health)
	if (self->max_health != 0.0f)
	{
		// self.takedamage = cu_DAMAGE_YES;
		self.set (&qfields::takedamage, G->TRUE_);
		// self.health = self.max_health;
		self.set (&qfields::health, self->max_health);
	}
	// cu_SUB_UseTargetsAlt(cu_target4);
	qc::cu_SUB_UseTargetsAlt (fld::cu_target4);
	// }
}

// copper/cu_buttons.qc:373
void cu_skillbutton_activate ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_skillbutton_activate);
	const Ent self = game::self ();
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	float cu_match;
	int t2 = I (87873); // (read before written on a path: the VM's slot)
	bool t0;
	// cu_match = ((cu_skill_str == cu_string_null && cu_skill == self.cu_strength) ||
	t0 = QCPP_SEQ (G->cu_skill_str, G->cu_string_null);
	if (t0)
	{
		t1 = G->cu_skill == self->cu_strength;
	}
	t0 = t0 && t1;
	if (!t0)
	{
		// (cu_skill_str != cu_string_null && cu_skill_str == self.netname));
		t1 = QCPP_SNE (G->cu_skill_str, G->cu_string_null);
		if (QI (t1))
		{
			t2 = QI (QCPP_SEQ (G->cu_skill_str, self->netname));
		}
		t1 = t1 && QF (t2);
	}
	cu_match = t0 || t1;
	// if (cu_match)
	if (cu_match != 0.0f)
	{
		// cu_skillbutton_go_up();
		qc::cu_skillbutton_go_up ();
		// }
		return;
	}
	// cu_skillbutton_go_down();
	qc::cu_skillbutton_go_down ();
	// }
}

// copper/cu_buttons.qc:388
void cu_skillbutton_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_skillbutton_touch);
	float t0;
	// if (!cu_CheckValidTouch()) return;
	t0 = qc::cu_CheckValidTouch ();
	if (!QI (t0))
	{
		return;
	}
	// if (self.state != cu_STATE_BOTTOM) return;
	if (self->state != G->TRUE_)
	{
		return;
	}
	// self.enemy = other;
	self.set (&qfields::enemy, G->other);
	// cu_skill_set(self.netname);
	qc::cu_skill_set (self->netname);
	// }
}

// copper/cu_buttons.qc:396
void cu_skillbutton_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_skillbutton_use);
	// self.enemy = cu_activator;
	self.set (&qfields::enemy, G->cu_activator);
	// cu_skill_set(self.netname);
	qc::cu_skill_set (self->netname);
	// }
}

// copper/cu_buttons.qc:401
void cu_skillbutton_die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_skillbutton_die);
	// self.enemy = cu_damage_attacker;
	self.set (&qfields::enemy, G->cu_damage_attacker);
	// cu_skill_set(self.netname);
	qc::cu_skill_set (self->netname);
	// }
}

/*cu:QUAKED func_button_skill (0 .5 .8) ? EASY NORMAL HARD NIGHTMARE SILENT
Special button for selecting skill level. Will always be pressed when the skill corresponding to the chosen spawnflag is set. Changes its state automatically when other skill buttons are pressed, when trigger_setskills are touched, or when skill is changed live at the console.

"message"	override message printed to clients when button is touched or used (or use SILENT spawnflag for no message)
"angle"		determines the opening direction
"target"	all entities with a matching targetname will be used
"speed"		override the default 40 speed
"wait"		override the default 1 second wait (-1 = never return)
"lip"		override the default 4 pixel lip remaining at end of move
"health"	if set, the button must be killed instead of touched
"sounds"
0) steam metal
1) wooden clunk
2) metallic click
3) in-out
4) trigger noise (big light switch)

Alt Target Pattern: 'target' when touched, 'target2' when fully depressed, 'target3' when returning, 'target4' when fully out.
*/
// copper/cu_buttons.qc:456
void cu_func_button_skill (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_button_skill);
	float t0;
	glm::vec3 v0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// cu_button_sounds();
	qc::cu_button_sounds (self);
	// cu_SetMovedir ();
	qc::cu_SetMovedir (self);
	// if (!self.speed)
	if (!QI (self->speed))
	{
		// self.speed = 40;
		self.set (&qfields::speed, 40.0f);
	}
	// if (!self.speed2)
	if (!QI (self->speed2))
	{
		// self.speed2 = self.speed;
		self.set (&qfields::speed2, self->speed);
	}
	// if (!self.lip)
	if (!QI (self->lip))
	{
		// self.lip = 4;
		self.set (&qfields::lip, 4.0f);
	}
	// if (cu_skill_head)
	if (G->cu_skill_head)
	{
		// self.owner = cu_skill_head;
		self.set (&qfields::owner, G->cu_skill_head);
	}
	// cu_skill_head = self;
	G->cu_skill_head = self;
	// if (self.style || self.cu_switchshadstyle)
	t0 = self->style;
	if (t0 || self->cu_switchshadstyle)
	{
		// if (self.style < 0)
		if (self->style < 0.0f)
		{
			// self.style *= -1;
			self.set (&qfields::style, self->style * -1.0f);
			// self.cu_customflags |= cu_CFL_INVLIGHT;
			self.set (&qfields::cu_customflags, (float)((int)self->cu_customflags | (int)G->TRUE_));
		}
		// cu_bmodel_lightstyle(self, 1);
		qc::cu_bmodel_lightstyle (self, 1.0f);
	}
	// self.state = cu_STATE_BOTTOM;
	self.set (&qfields::state, G->TRUE_);
	// self.movetype = cu_MOVETYPE_PUSH;
	self.set (&qfields::movetype, G->AID_PLASMA_);
	// self.solid = cu_SOLID_BSP;
	self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel (self, self.model);
	bi::setmodel (self, self->model);
	// fabs(self.movedir*self.size) - self.lip);
	F (OFS_RETURN) = qbi::fabs (qdot (self->movedir, self->size));
	F (OFS_RETURN) = qc::cu_zeroconvertdefault (self->distance, F (OFS_RETURN) - self->lip);
	self.set (&qfields::distance, F (OFS_RETURN));
	// self.pos1 = self.origin;
	self.set (&qfields::pos1, self->origin);
	// self.pos2 = self.pos1 + self.movedir * self.distance;
	v0 = self->pos1 + (self->movedir * self->distance);
	self.set (&qfields::pos2, v0);
	// self.blocked = cu_button_blocked;
	self.set (&qfields::blocked, G->cu_button_blocked);
	// self.use = cu_skillbutton_use;
	self.set (&qfields::use, G->cu_skillbutton_use);
	// if (self.health)
	if (self->health != 0.0f)
	{
		// self.max_health = self.health;
		self.set (&qfields::max_health, self->health);
		// self.cu_th_die = cu_skillbutton_die;
		self.set (&qfields::cu_th_die, G->cu_skillbutton_die);
		// self.takedamage = cu_DAMAGE_YES;
		self.set (&qfields::takedamage, G->TRUE_);
		// else
		// self.touch = cu_skillbutton_touch;
	}
	else
	{
		self.set (&qfields::touch, G->cu_skillbutton_touch);
		// if (self.spawnflags & 1)
	}
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		// self.cu_strength = 0;
		self.set (&qfields::cu_strength, 0.0f);
		// self.netname = "0";
		self.set (&qfields::netname, qstr::n0);
		// else if (self.spawnflags & 4)
	}
	else if ((float)((int)self->spawnflags & (int)4.0f) != 0.0f)
	{
		// self.cu_strength = 2;
		self.set (&qfields::cu_strength, 2.0f);
		// self.netname = "2";
		self.set (&qfields::netname, qstr::n2);
		// else if (self.spawnflags & 8)
	}
	else if ((float)((int)self->spawnflags & (int)8.0f) != 0.0f)
	{
		// self.cu_strength = 3;
		self.set (&qfields::cu_strength, 3.0f);
		// self.netname = "3";
		self.set (&qfields::netname, qstr::n3);
		// else // 2 or default
		// self.cu_strength = 1;
	}
	else
	{
		self.set (&qfields::cu_strength, 1.0f);
		// self.netname = "1";
		self.set (&qfields::netname, qstr::n1);
		// if (self.spawnflags & 16) // silent
	}
	if ((float)((int)self->spawnflags & (int)16.0f) != 0.0f)
	{
		// self.message = cu_string_null;
		self.set (&qfields::message, G->cu_string_null);
		// else if (self.message == cu_string_null)
	}
	else if (QCPP_SEQ (self->message, G->cu_string_null))
	{
		// if (self.spawnflags & 1)
		if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
		{
			// self.message = "EASY skill selected";
			self.set (&qfields::message, qstr::easy_skill_selected);
			// else if (self.spawnflags & 4)
		}
		else if ((float)((int)self->spawnflags & (int)4.0f) != 0.0f)
		{
			// self.message = "HARD skill selected";
			self.set (&qfields::message, qstr::hard_skill_selected);
			// else if (self.spawnflags & 8)
		}
		else if ((float)((int)self->spawnflags & (int)8.0f) != 0.0f)
		{
			// self.message = "\bNIGHTMARE\b skill selected";
			self.set (&qfields::message, qstr::skill_selected);
			// else // 2 or default
			// self.message = "NORMAL skill selected";
		}
		else
		{
			self.set (&qfields::message, qstr::normal_skill_selected);
			// self.think = cu_skillbutton_activate; // assume correct position and set up any related target states
		}
	}
	self.set (&qfields::think, G->cu_skillbutton_activate);
	// self.nextthink = self.ltime + 0.2;
	self.set (&qfields::nextthink, self->ltime + 0.200000003f);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_button_wait ()
{
	float* const qg = qcvm->globals;
	qc::cu_button_wait ();
	QCPP_DONEG ();
}
void cu_button_done ()
{
	float* const qg = qcvm->globals;
	qc::cu_button_done ();
	QCPP_DONEG ();
}
void cu_button_return ()
{
	float* const qg = qcvm->globals;
	qc::cu_button_return ();
	QCPP_DONEG ();
}
void cu_button_blocked ()
{
	float* const qg = qcvm->globals;
	qc::cu_button_blocked ();
	QCPP_DONEG ();
}
void cu_button_fire ()
{
	float* const qg = qcvm->globals;
	qc::cu_button_fire ();
	QCPP_DONEG ();
}
void cu_button_use ()
{
	float* const qg = qcvm->globals;
	qc::cu_button_use ();
	QCPP_DONEG ();
}
void cu_button_touch ()
{
	float* const qg = qcvm->globals;
	qc::cu_button_touch ();
	QCPP_DONEG ();
}
void cu_button_done_unlock ()
{
	float* const qg = qcvm->globals;
	qc::cu_button_done_unlock ();
	QCPP_DONEG ();
}
void cu_button_lock ()
{
	float* const qg = qcvm->globals;
	qc::cu_button_lock (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void cu_button_killed ()
{
	float* const qg = qcvm->globals;
	qc::cu_button_killed ();
	QCPP_DONEG ();
}
void cu_button_force ()
{
	float* const qg = qcvm->globals;
	qc::cu_button_force (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void cu_button_sounds ()
{
	float* const qg = qcvm->globals;
	qc::cu_button_sounds (game::self ());
	QCPP_DONEG ();
}
void cu_func_button ()
{
	float* const qg = qcvm->globals;
	qc::cu_func_button (game::self ());
	QCPP_DONEG ();
}
void cu_func_button_spawn ()
{
	float* const qg = qcvm->globals;
	qc::cu_func_button_spawn (game::self ());
	QCPP_DONEG ();
}
void cu_skillbutton_go_up ()
{
	float* const qg = qcvm->globals;
	qc::cu_skillbutton_go_up ();
	QCPP_DONEG ();
}
void cu_skillbutton_hit_top ()
{
	float* const qg = qcvm->globals;
	qc::cu_skillbutton_hit_top ();
	QCPP_DONEG ();
}
void cu_skillbutton_go_down ()
{
	float* const qg = qcvm->globals;
	qc::cu_skillbutton_go_down ();
	QCPP_DONEG ();
}
void cu_skillbutton_hit_bottom ()
{
	float* const qg = qcvm->globals;
	qc::cu_skillbutton_hit_bottom ();
	QCPP_DONEG ();
}
void cu_skillbutton_activate ()
{
	float* const qg = qcvm->globals;
	qc::cu_skillbutton_activate ();
	QCPP_DONEG ();
}
void cu_skillbutton_touch ()
{
	float* const qg = qcvm->globals;
	qc::cu_skillbutton_touch (game::self ());
	QCPP_DONEG ();
}
void cu_skillbutton_use ()
{
	float* const qg = qcvm->globals;
	qc::cu_skillbutton_use (game::self ());
	QCPP_DONEG ();
}
void cu_skillbutton_die ()
{
	float* const qg = qcvm->globals;
	qc::cu_skillbutton_die (game::self ());
	QCPP_DONEG ();
}
void cu_func_button_skill ()
{
	float* const qg = qcvm->globals;
	qc::cu_func_button_skill (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
