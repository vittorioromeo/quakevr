// rogue_elevatr.cpp -- the game code of QuakeC's rogue_elevatr.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/rogue.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/rogue_elevatr.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int elvtr_button_wait = 7311;
constexpr int elvtr_button_done = 7312;
constexpr int elvtr_button_return = 7313;
constexpr int elvtr_button_blocked = 7314;
constexpr int elvtr_button_fire = 7315;
constexpr int elvtr_button_use = 7316;
constexpr int elvtr_button_touch = 7317;
constexpr int elvtr_button_killed = 7318;
constexpr int func_elvtr_button = 7319;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm buttons_airbut1_wav {56434}; // "buttons/airbut1.wav"
constexpr game::StrImm buttons_switch02_wav {56436}; // "buttons/switch02.wav"
constexpr game::StrImm buttons_switch04_wav {56437}; // "buttons/switch04.wav"
constexpr game::StrImm buttons_switch21_wav {56435}; // "buttons/switch21.wav"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm rogue {62305}; // "Rogue"
constexpr game::StrImm sound_buttons_airbut1_wav {62374}; // "sound/buttons/airbut1.wav"
constexpr game::StrImm sound_buttons_switch02_wav {62375}; // "sound/buttons/switch02.wav"
constexpr game::StrImm sound_buttons_switch04_wav {62376}; // "sound/buttons/switch04.wav"
constexpr game::StrImm sound_buttons_switch21_wav {62377}; // "sound/buttons/switch21.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// rogue_elevatr.qc:8
void elvtr_button_wait ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::elvtr_button_wait);
	const Ent self = game::self ();
	float t0;
	// ELV_BUTN_DIR = 0;
	G->ELV_BUTN_DIR_ = 0.0f;
	// if(self.spawnflags & ELVTR_DOWN)
	if ((float)((int)self->spawnflags & (int)qk::ELVTR_DOWN) != 0.0f)
	{
		// ELV_BUTN_DIR = -1;
		G->ELV_BUTN_DIR_ = -1.0f;
		// else
		// ELV_BUTN_DIR = 1;
	}
	else
	{
		G->ELV_BUTN_DIR_ = 1.0f;
		// self.state = STATE_TOP;
	}
	self.set (&qfields::state, 0.0f);
	// self.nextthink = self.ltime + self.wait;
	t0 = self->ltime + self->wait;
	self.set (&qfields::nextthink, t0);
	// self.think = elvtr_button_return;
	self.set (&qfields::think, G->elvtr_button_return);
	// activator = self.enemy;
	G->activator = self->enemy;
	// SUB_UseTargets();
	qc::SUB_UseTargets ();
	// self.frame = 1;            // use alternate textures
	self.set (&qfields::frame, 1.0f);
	// };
}

// rogue_elevatr.qc:24
void elvtr_button_done (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::elvtr_button_done);
	// self.state = STATE_BOTTOM;
	self.set (&qfields::state, qk::STATE_BOTTOM);
	// };
}

// rogue_elevatr.qc:29
void elvtr_button_return (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::elvtr_button_return);
	// self.state = STATE_DOWN;
	self.set (&qfields::state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// SUB_CalcMove (self.pos1, self.speed, elvtr_button_done);
	qc::SUB_CalcMove (self, self->pos1, self->speed, G->elvtr_button_done);
	// self.frame = 0;            // use normal textures
	self.set (&qfields::frame, 0.0f);
	// if(self.health)
	if (self->health != 0.0f)
	{
		// self.takedamage = DAMAGE_YES;    // can be shot again
		self.set (&qfields::takedamage, qk::DAMAGE_YES);
	}
	// };
}

// rogue_elevatr.qc:39
void elvtr_button_blocked ()
{
	const FnFrame frame (fnum::elvtr_button_blocked);
	// };
}

// rogue_elevatr.qc:44
void elvtr_button_fire (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::elvtr_button_fire);
	// if(self.state == STATE_UP || self.state == STATE_TOP)
	if (self->state == qk::STATE_UP || self->state == qk::STATE_TOP)
	{
		// return;
		return;
	}
	// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	// self.state = STATE_UP;
	self.set (&qfields::state, qk::STATE_UP);
	// SUB_CalcMove (self.pos2, self.speed, elvtr_button_wait);
	qc::SUB_CalcMove (self, self->pos2, self->speed, G->elvtr_button_wait);
	// };
}

// rogue_elevatr.qc:56
void elvtr_button_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::elvtr_button_use);
	// self.enemy = activator;
	self.set (&qfields::enemy, G->activator);
	// elvtr_button_fire ();
	qc::elvtr_button_fire (self);
	// };
}

// rogue_elevatr.qc:62
void elvtr_button_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::elvtr_button_touch);
	// if(other.classname != "player")
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		// return;
		return;
	}
	// self.enemy = other;
	self.set (&qfields::enemy, G->other);
	// elvtr_button_fire ();
	qc::elvtr_button_fire (self);
	// };
}

// rogue_elevatr.qc:70
void elvtr_button_killed (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::elvtr_button_killed);
	// self.enemy = damage_attacker;
	self.set (&qfields::enemy, G->damage_attacker);
	// self.health = self.max_health;
	self.set (&qfields::health, self->max_health);
	// self.takedamage = DAMAGE_NO;    // wil be reset upon return
	self.set (&qfields::takedamage, 0.0f);
	// elvtr_button_fire ();
	qc::elvtr_button_fire (self);
	// };
}

/*QUAKED func_elvtr_button (0 .5 .8) ? ELVTR_DOWN
ELEVATOR BUTTON ONLY!

ELVTR_DOWN causes this to be a DOWN button.
Default is UP.

When a button is touched, it moves some distance in the direction of it's angle, triggers all of it's targets, waits some time, then returns to it's original position where it can be triggered again.

"angle"        determines the opening direction
"target"    all entities with a matching targetname will be used
"speed"        override the default 40 speed
"wait"        override the default 1 second wait (-1 = never return)
"lip"        override the default 4 pixel lip remaining at end of move
"health"    if set, the button must be killed instead of touched
"sounds"
0) steam metal
1) wooden clunk
2) metallic click
3) in-out
*/
// rogue_elevatr.qc:99
void func_elvtr_button (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_elvtr_button);
	float t0;
	glm::vec3 v0, v1;
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/buttons/airbut1.wav", "sound/buttons/switch02.wav", "sound/buttons/switch04.wav", "sound/buttons/switch21.wav"), "Rogue"
	t0 = qc::VR_Pack_RequireSpawn (self,
	                               qc::VR_Has4 (qstr::sound_buttons_airbut1_wav,
	                                            qstr::sound_buttons_switch02_wav,
	                                            qstr::sound_buttons_switch04_wav,
	                                            qstr::sound_buttons_switch21_wav),
	                               qstr::rogue);
	if (!QI (t0))
	{
		return;
	}
	// if(self.sounds == 0)
	if (self->sounds == 0.0f)
	{
		// precache_sound("buttons/airbut1.wav");
		bi::precache_sound (qstr::buttons_airbut1_wav);
		// self.noise = "buttons/airbut1.wav";
		self.set (&qfields::noise, qstr::buttons_airbut1_wav);
	}
	// if(self.sounds == 1)
	if (self->sounds == 1.0f)
	{
		// precache_sound("buttons/switch21.wav");
		bi::precache_sound (qstr::buttons_switch21_wav);
		// self.noise = "buttons/switch21.wav";
		self.set (&qfields::noise, qstr::buttons_switch21_wav);
	}
	// if(self.sounds == 2)
	if (self->sounds == 2.0f)
	{
		// precache_sound("buttons/switch02.wav");
		bi::precache_sound (qstr::buttons_switch02_wav);
		// self.noise = "buttons/switch02.wav";
		self.set (&qfields::noise, qstr::buttons_switch02_wav);
	}
	// if(self.sounds == 3)
	if (self->sounds == 3.0f)
	{
		// precache_sound("buttons/switch04.wav");
		bi::precache_sound (qstr::buttons_switch04_wav);
		// self.noise = "buttons/switch04.wav";
		self.set (&qfields::noise, qstr::buttons_switch04_wav);
	}
	// SetMovedir ();
	qc::SetMovedir (self);
	// self.movetype = MOVETYPE_PUSH;
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	// self.solid = SOLID_BSP;
	self.set (&qfields::solid, qk::SOLID_BSP);
	// setmodel(self, self.model);
	bi::setmodel (self, self->model);
	// self.blocked = elvtr_button_blocked;
	self.set (&qfields::blocked, G->elvtr_button_blocked);
	// self.use = elvtr_button_use;
	self.set (&qfields::use, G->elvtr_button_use);
	// if(self.health)
	if (self->health != 0.0f)
	{
		// self.max_health = self.health;
		self.set (&qfields::max_health, self->health);
		// self.th_die = elvtr_button_killed;
		self.set (&qfields::th_die, G->elvtr_button_killed);
		// self.takedamage = DAMAGE_YES;
		self.set (&qfields::takedamage, qk::DAMAGE_YES);
		// else
		// self.touch = elvtr_button_touch;
	}
	else
	{
		self.set (&qfields::touch, G->elvtr_button_touch);
		// if(!self.speed)
	}
	if (!QI (self->speed))
	{
		// self.speed = 40;
		self.set (&qfields::speed, 40.0f);
	}
	// if(!self.wait)
	if (!QI (self->wait))
	{
		// self.wait = 1;
		self.set (&qfields::wait, 1.0f);
	}
	// if(!self.lip)
	if (!QI (self->lip))
	{
		// self.lip = 4;
		self.set (&qfields::lip, 4.0f);
	}
	// self.state = STATE_BOTTOM;
	self.set (&qfields::state, qk::STATE_BOTTOM);
	// self.pos1 = self.origin;
	self.set (&qfields::pos1, self->origin);
	// self.pos2 = self.pos1 + self.movedir*(fabs(self.movedir*self.size) - self.lip);
	v0 = self->pos1;
	v1 = self->movedir;
	v0 = v0 + (v1 * (qbi::fabs (qdot (self->movedir, self->size)) - self->lip));
	self.set (&qfields::pos2, v0);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void elvtr_button_wait ()
{
	float* const qg = qcvm->globals;
	qc::elvtr_button_wait ();
	QCPP_DONEG ();
}
void elvtr_button_done ()
{
	float* const qg = qcvm->globals;
	qc::elvtr_button_done (game::self ());
	QCPP_DONEG ();
}
void elvtr_button_return ()
{
	float* const qg = qcvm->globals;
	qc::elvtr_button_return (game::self ());
	QCPP_DONEG ();
}
void elvtr_button_blocked ()
{
	float* const qg = qcvm->globals;
	qc::elvtr_button_blocked ();
	QCPP_DONEG ();
}
void elvtr_button_fire ()
{
	float* const qg = qcvm->globals;
	qc::elvtr_button_fire (game::self ());
	QCPP_DONEG ();
}
void elvtr_button_use ()
{
	float* const qg = qcvm->globals;
	qc::elvtr_button_use (game::self ());
	QCPP_DONEG ();
}
void elvtr_button_touch ()
{
	float* const qg = qcvm->globals;
	qc::elvtr_button_touch (game::self ());
	QCPP_DONEG ();
}
void elvtr_button_killed ()
{
	float* const qg = qcvm->globals;
	qc::elvtr_button_killed (game::self ());
	QCPP_DONEG ();
}
void func_elvtr_button ()
{
	float* const qg = qcvm->globals;
	qc::func_elvtr_button (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
