// cu_buttons.cpp -- the game code of QuakeC's copper/cu_buttons.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_buttons.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int cu_target2 = 4275;
constexpr int cu_target4 = 4277;
constexpr int cu_target3 = 4276;
constexpr int target = 90;
} // namespace fld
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
	self.set (&qfields::state, qk::STATE_TOP);
	self.set (&qfields::nextthink, self->ltime + self->wait);
	self.set (&qfields::think, game::Fn (fnum::cu_button_return));
	G->cu_activator = self->enemy;
	// use alternate textures
	self.set (&qfields::frame, 1.0f);
	if ((float)((int)self->cu_customflags & (int)qk::cu_CFL_LOCKED) != 0.0f)
	{
		return;
	}
	if (!QI (qc::cu_SUB_UseTargetsAlt (fld::cu_target2)))
	{
		qc::cu_SUB_UseTargets ();
	}
}

// copper/cu_buttons.qc:27
void cu_button_done ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_button_done);
	const Ent self = game::self ();
	// use normal textures
	self.set (&qfields::frame, 0.0f);
	self.set (&qfields::state, qk::STATE_BOTTOM);
	if ((float)((int)self->cu_customflags & (int)qk::cu_CFL_LOCKED) != 0.0f)
	{
		return;
	}
	qc::cu_SUB_UseTargetsAlt (fld::cu_target4);
}

// copper/cu_buttons.qc:35
void cu_button_return ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_button_return);
	const Ent self = game::self ();
	if ((float)((int)self->cu_customflags & (int)qk::cu_CFL_LOCKED) != 0.0f)
	{
		return;
	}
	self.set (&qfields::state, qk::STATE_DOWN);
	qc::cu_SUB_CalcMove (self, self->pos1, self->speed, game::Fn (fnum::cu_button_done));
	// use normal textures
	self.set (&qfields::frame, 0.0f);
	if (self->health != 0.0f)
	{
		// can be shot again
		self.set (&qfields::takedamage, qk::DAMAGE_YES);
	}
	qc::cu_SUB_UseTargetsAlt (fld::cu_target3);
}

// copper/cu_buttons.qc:47
void cu_button_blocked ()
{
	const FnFrame frame (fnum::cu_button_blocked);
}

// copper/cu_buttons.qc:52
void cu_button_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_button_fire);
	const Ent self = game::self ();
	if ((float)((int)self->cu_customflags & (int)qk::cu_CFL_LOCKED) != 0.0f)
	{
		return;
	}
	if (self->state == qk::STATE_UP || self->state == qk::STATE_TOP)
	{
		return;
	}
	if (QI (QCPP_SNE (self->noise, G->cu_string_null)))
	{
		qc::sound (G->self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	}
	self.set (&qfields::state, qk::STATE_UP);
	qc::cu_SUB_UseTargetsAlt (fld::target);
	qc::cu_SUB_CalcMove (self, self->pos2, self->speed, game::Fn (fnum::cu_button_wait));
}

// copper/cu_buttons.qc:67
void cu_button_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_button_use);
	const Ent self = game::self ();
	if ((float)((int)self->cu_customflags & (int)qk::cu_CFL_LOCKED) != 0.0f)
	{
		return;
	}
	self.set (&qfields::enemy, G->cu_activator);
	if (self->state == qk::STATE_UP || self->state == qk::STATE_DOWN)
	{
		return;
	}
	qc::cu_button_fire ();
}

// copper/cu_buttons.qc:78
void cu_button_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_button_touch);
	const Ent self = game::self ();
	if ((float)((int)self->cu_customflags & (int)qk::cu_CFL_LOCKED) != 0.0f)
	{
		return;
	}
	if (QCPP_SNE (E (G->other)->classname, qstr::player) || (E (G->other)->health <= 0.0f))
	{
		return;
	}
	self.set (&qfields::enemy, G->other);
	qc::cu_button_fire ();
}

// copper/cu_buttons.qc:89
void cu_button_done_unlock ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_button_done_unlock);
	const Ent self = game::self ();
	qc::cu_button_done ();
	self.set (&qfields::cu_customflags, qc::cu_not (self->cu_customflags, qk::cu_CFL_LOCKED));
}

// copper/cu_buttons.qc:95
void cu_button_lock (Ent self, float cu_unlock)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_button_lock);
	if (cu_unlock != 0.0f)
	{
		if (self->max_health != 0.0f)
		{
			self.set (&qfields::takedamage, qk::DAMAGE_YES);
			self.set (&qfields::health, self->max_health);
		}
		// use normal textures
		self.set (&qfields::frame, 0.0f);
		self.set (&qfields::state, qk::STATE_DOWN);
		qc::cu_SUB_CalcMove (self, self->pos1, self->speed, game::Fn (fnum::cu_button_done_unlock));
		return;
	}
	self.set (&qfields::cu_customflags, (float)((int)self->cu_customflags | (int)qk::cu_CFL_LOCKED));
	if (self->max_health != 0.0f)
	{
		self.set (&qfields::takedamage, qk::DAMAGE_NO);
	}
	self.set (&qfields::state, qk::STATE_UP);
	qc::cu_SUB_CalcMove (self, self->pos2, self->speed, game::Fn (fnum::cu_button_wait));
}

// copper/cu_buttons.qc:149
void cu_button_killed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_button_killed);
	const Ent self = game::self ();
	if ((float)((int)self->cu_customflags & (int)qk::cu_CFL_LOCKED) != 0.0f)
	{
		return;
	}
	self.set (&qfields::enemy, G->cu_damage_attacker);
	self.set (&qfields::health, self->max_health);
	// wil be reset upon return
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
	qc::cu_button_fire ();
}

// copper/cu_buttons.qc:158
void cu_button_force (Ent cu_b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_button_force);
	cu_b.set (&qfields::enemy, G->self);
	qc::cu_SUB_CallAsSelf (game::Fn (fnum::cu_button_fire), cu_b);
}

// copper/cu_buttons.qc:164
void cu_button_sounds (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_button_sounds);
	switch (qcpp_case (self->sounds))
	{
		case 0:
			self.set (&qfields::noise, qstr::buttons_airbut1_wav);
			break;
		case 1:
			self.set (&qfields::noise, qstr::buttons_switch21_wav);
			break;
		case 2:
			self.set (&qfields::noise, qstr::buttons_switch02_wav);
			break;
		case 3:
			self.set (&qfields::noise, qstr::buttons_switch04_wav);
			break;
		case 4:
			self.set (&qfields::noise, qstr::misc_trigger1_wav);
			break;
	}
	qc::cu_precache_sound_safe (self->noise);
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
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	qc::cu_button_sounds (self);
	qc::cu_SetMovedir (self);
	if (!QI (self->speed))
	{
		self.set (&qfields::speed, 40.0f);
	}
	if (!QI (self->wait))
	{
		self.set (&qfields::wait, 1.0f);
	}
	if (!QI (self->lip))
	{
		self.set (&qfields::lip, 4.0f);
	}
	self.set (&qfields::state, qk::STATE_BOTTOM);
	if ((float)((int)self->spawnflags & (int)128.0f) != 0.0f)
	{
		self.set (&qfields::use, game::Fn (fnum::cu_func_button_spawn));
		return;
	}
	qc::cu_func_button_spawn (self);
}

// copper/cu_buttons.qc:254
void cu_func_button_spawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_button_spawn);
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	self.set (&qfields::solid, qk::SOLID_BSP);
	bi::setmodel (self, self->model);
	self.set (&qfields::distance,
	          qc::cu_zeroconvertdefault (self->distance, qbi::fabs (qdot (self->movedir, self->size)) - self->lip));
	self.set (&qfields::pos1, self->origin);
	self.set (&qfields::pos2, self->pos1 + (self->movedir * self->distance));
	self.set (&qfields::blocked, game::Fn (fnum::cu_button_blocked));
	self.set (&qfields::use, game::Fn (fnum::cu_button_use));
	self.set (&qfields::cu_lock, game::Fn (fnum::cu_button_lock));
	if (self->health != 0.0f)
	{
		self.set (&qfields::max_health, self->health);
		self.set (&qfields::cu_th_die, game::Fn (fnum::cu_button_killed));
		self.set (&qfields::takedamage, qk::DAMAGE_YES);
	}
	else
	{
		self.set (&qfields::touch, game::Fn (fnum::cu_button_touch));
	}
	if ((float)((int)self->cu_customflags & (int)qk::cu_CFL_LOCKED) != 0.0f)
	{
		qc::cu_button_lock (self, 0.0f);
	}
}

// copper/cu_buttons.qc:300
void cu_skillbutton_go_up ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_skillbutton_go_up);
	const Ent self = game::self ();
	float cu_spd;
	if (self->state == qk::STATE_UP || self->state == qk::STATE_TOP)
	{
		return;
	}
	self.set (&qfields::state, qk::STATE_UP);
	self.set (&qfields::frame, 1.0f);
	if (self->max_health != 0.0f)
	{
		self.set (&qfields::takedamage, qk::DAMAGE_NO);
	}
	if (G->cu_initCleanup || (G->time < 1.20000005f))
	{
		cu_spd = qk::cu_A_SHITLOAD;
	}
	else
	{
		if (QI (QCPP_SNE (self->noise, G->cu_string_null)))
		{
			qc::sound (G->self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
		}
		cu_spd = self->speed;
	}
	qc::cu_SUB_CalcMoveLight (self, self->pos1, self->pos2, cu_spd, game::Fn (fnum::cu_skillbutton_hit_top), 0.0f);
	qc::cu_SUB_UseTargetsAlt (fld::target);
}

// copper/cu_buttons.qc:324
void cu_skillbutton_hit_top ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_skillbutton_hit_top);
	const Ent self = game::self ();
	int t1 = I (87872); // (read before written on a path: the VM's slot)
	self.set (&qfields::state, qk::STATE_TOP);
	if (!QI (qc::cu_SUB_UseTargetsAlt (fld::cu_target2)))
	{
		qc::cu_SUB_UseTargetsSilent ();
	}
	qc::cu_bmodel_lightstyle (G->self, 0.0f);
	int t0 = self->enemy.ofs ();
	if (t0)
	{
		t1 = QI (QCPP_SEQ (E (self->enemy)->classname, qstr::player));
	}
	if (QF (t0) && QF (t1))
	{
		qc::cu_centerprintall (self->message);
		self.set (&qfields::enemy, G->world);
	}
}

// copper/cu_buttons.qc:342
void cu_skillbutton_go_down ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_skillbutton_go_down);
	const Ent self = game::self ();
	float cu_spd;
	if (self->state == qk::STATE_DOWN || self->state == qk::STATE_BOTTOM)
	{
		return;
	}
	self.set (&qfields::state, qk::STATE_DOWN);
	self.set (&qfields::enemy, G->world);
	if (G->cu_initCleanup || (G->time < 1.20000005f))
	{
		cu_spd = qk::cu_A_SHITLOAD;
	}
	else
	{
		cu_spd = self->speed2;
	}
	qc::cu_SUB_CalcMoveLight (self, self->pos2, self->pos1, cu_spd, game::Fn (fnum::cu_skillbutton_hit_bottom), 1.0f);
	qc::cu_SUB_UseTargetsAlt (fld::cu_target3);
}

// copper/cu_buttons.qc:360
void cu_skillbutton_hit_bottom ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_skillbutton_hit_bottom);
	const Ent self = game::self ();
	self.set (&qfields::state, qk::STATE_BOTTOM);
	self.set (&qfields::frame, 0.0f);
	qc::cu_bmodel_lightstyle (G->self, 1.0f);
	if (self->max_health != 0.0f)
	{
		self.set (&qfields::takedamage, qk::DAMAGE_YES);
		self.set (&qfields::health, self->max_health);
	}
	qc::cu_SUB_UseTargetsAlt (fld::cu_target4);
}

// copper/cu_buttons.qc:373
void cu_skillbutton_activate ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_skillbutton_activate);
	const Ent self = game::self ();
	float cu_match = (QCPP_SEQ (G->cu_skill_str, G->cu_string_null) && (G->cu_skill == self->cu_strength)) ||
	                 (QCPP_SNE (G->cu_skill_str, G->cu_string_null) && QCPP_SEQ (G->cu_skill_str, self->netname));
	if (cu_match != 0.0f)
	{
		qc::cu_skillbutton_go_up ();
		return;
	}
	qc::cu_skillbutton_go_down ();
}

// copper/cu_buttons.qc:388
void cu_skillbutton_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_skillbutton_touch);
	if (!QI (qc::cu_CheckValidTouch ()))
	{
		return;
	}
	if (self->state != qk::STATE_BOTTOM)
	{
		return;
	}
	self.set (&qfields::enemy, G->other);
	qc::cu_skill_set (self->netname);
}

// copper/cu_buttons.qc:396
void cu_skillbutton_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_skillbutton_use);
	self.set (&qfields::enemy, G->cu_activator);
	qc::cu_skill_set (self->netname);
}

// copper/cu_buttons.qc:401
void cu_skillbutton_die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_skillbutton_die);
	self.set (&qfields::enemy, G->cu_damage_attacker);
	qc::cu_skill_set (self->netname);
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
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	qc::cu_button_sounds (self);
	qc::cu_SetMovedir (self);
	if (!QI (self->speed))
	{
		self.set (&qfields::speed, 40.0f);
	}
	if (!QI (self->speed2))
	{
		self.set (&qfields::speed2, self->speed);
	}
	if (!QI (self->lip))
	{
		self.set (&qfields::lip, 4.0f);
	}
	if (G->cu_skill_head)
	{
		self.set (&qfields::owner, G->cu_skill_head);
	}
	G->cu_skill_head = self;
	if (self->style || self->cu_switchshadstyle)
	{
		if (self->style < 0.0f)
		{
			self.set (&qfields::style, self->style * -1.0f);
			self.set (&qfields::cu_customflags, (float)((int)self->cu_customflags | (int)qk::cu_CFL_INVLIGHT));
		}
		qc::cu_bmodel_lightstyle (self, 1.0f);
	}
	self.set (&qfields::state, qk::STATE_BOTTOM);
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	self.set (&qfields::solid, qk::SOLID_BSP);
	bi::setmodel (self, self->model);
	self.set (&qfields::distance,
	          qc::cu_zeroconvertdefault (self->distance, qbi::fabs (qdot (self->movedir, self->size)) - self->lip));
	self.set (&qfields::pos1, self->origin);
	self.set (&qfields::pos2, self->pos1 + (self->movedir * self->distance));
	self.set (&qfields::blocked, game::Fn (fnum::cu_button_blocked));
	self.set (&qfields::use, game::Fn (fnum::cu_skillbutton_use));
	if (self->health != 0.0f)
	{
		self.set (&qfields::max_health, self->health);
		self.set (&qfields::cu_th_die, game::Fn (fnum::cu_skillbutton_die));
		self.set (&qfields::takedamage, qk::DAMAGE_YES);
	}
	else
	{
		self.set (&qfields::touch, game::Fn (fnum::cu_skillbutton_touch));
	}
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		self.set (&qfields::cu_strength, 0.0f);
		self.set (&qfields::netname, qstr::n0);
	}
	else if ((float)((int)self->spawnflags & (int)4.0f) != 0.0f)
	{
		self.set (&qfields::cu_strength, 2.0f);
		self.set (&qfields::netname, qstr::n2);
	}
	else if ((float)((int)self->spawnflags & (int)8.0f) != 0.0f)
	{
		self.set (&qfields::cu_strength, 3.0f);
		self.set (&qfields::netname, qstr::n3);
		// 2 or default
	}
	else
	{
		self.set (&qfields::cu_strength, 1.0f);
		self.set (&qfields::netname, qstr::n1);
		// silent
	}
	if ((float)((int)self->spawnflags & (int)16.0f) != 0.0f)
	{
		self.set (&qfields::message, G->cu_string_null);
	}
	else if (QCPP_SEQ (self->message, G->cu_string_null))
	{
		if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
		{
			self.set (&qfields::message, qstr::easy_skill_selected);
		}
		else if ((float)((int)self->spawnflags & (int)4.0f) != 0.0f)
		{
			self.set (&qfields::message, qstr::hard_skill_selected);
		}
		else if ((float)((int)self->spawnflags & (int)8.0f) != 0.0f)
		{
			self.set (&qfields::message, qstr::skill_selected);
			// 2 or default
		}
		else
		{
			self.set (&qfields::message, qstr::normal_skill_selected);
			// assume correct position and set up any related target states
		}
	}
	self.set (&qfields::think, game::Fn (fnum::cu_skillbutton_activate));
	self.set (&qfields::nextthink, self->ltime + 0.200000003f);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
