// rogue_newplats.cpp -- the game code of QuakeC's rogue_newplats.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/rogue.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/rogue_newplats.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int elevatorDestination_z = 2800;
constexpr int pos2_z = 535;
constexpr int pos1_z = 532;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int dn_and_wait_hit_top = 7940;
constexpr int dn_and_wait_hit_bottom = 7941;
constexpr int dn_and_wait_go_down = 7942;
constexpr int dn_and_wait_go_up = 7943;
constexpr int dn_and_wait_crush = 7944;
constexpr int dn_and_wait_use = 7945;
constexpr int toggle_hit_top = 7946;
constexpr int toggle_hit_bottom = 7947;
constexpr int toggle_go_down = 7948;
constexpr int toggle_go_up = 7949;
constexpr int toggle_crush = 7950;
constexpr int toggle_use = 7951;
constexpr int elvtr_stop = 7952;
constexpr int elvtr_go = 7953;
constexpr int elvtr_crush = 7954;
constexpr int elvtr_use = 7955;
constexpr int plat2_spawn_inside_trigger = 7956;
constexpr int plat2_hit_top = 7957;
constexpr int plat2_hit_bottom = 7958;
constexpr int plat2_go_down = 7959;
constexpr int plat2_go_up = 7960;
constexpr int plat2_use = 7961;
constexpr int plat2_center_touch = 7962;
constexpr int plat2_crush = 7963;
constexpr int func_new_plat = 7964;
constexpr int SUB_Null = 879;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm plat {56292}; // "plat"
constexpr game::StrImm plat2_crush_bad_self_state_nl {62445}; // "plat2_crush: bad self.state\n"
constexpr game::StrImm plat_new_crush_bad_self_state {62444}; // "plat_new_crush: bad self.state\n"
constexpr game::StrImm plats_medplat1_wav {56763}; // "plats/medplat1.wav"
constexpr game::StrImm plats_medplat2_wav {56764}; // "plats/medplat2.wav"
constexpr game::StrImm plats_plat1_wav {56761}; // "plats/plat1.wav"
constexpr game::StrImm plats_plat2_wav {56762}; // "plats/plat2.wav"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm rogue {62305}; // "Rogue"
constexpr game::StrImm sound_plats_medplat1_wav {62446}; // "sound/plats/medplat1.wav"
constexpr game::StrImm sound_plats_medplat2_wav {62447}; // "sound/plats/medplat2.wav"
constexpr game::StrImm sound_plats_plat1_wav {62448}; // "sound/plats/plat1.wav"
constexpr game::StrImm sound_plats_plat2_wav {62449}; // "sound/plats/plat2.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// rogue_newplats.qc:21
void dn_and_wait_hit_top (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dn_and_wait_hit_top);
	qc::sound (self, qk::CHAN_VOICE, self->noise1, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::state, qk::STATE_TOP);
}

// rogue_newplats.qc:27
void dn_and_wait_hit_bottom (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dn_and_wait_hit_bottom);
	qc::sound (self, qk::CHAN_VOICE, self->noise1, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::state, qk::STATE_BOTTOM);
	self.set (&qfields::think, game::Fn (fnum::dn_and_wait_go_up));
	self.set (&qfields::nextthink, self->ltime + self->health);
}

// rogue_newplats.qc:35
void dn_and_wait_go_down (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dn_and_wait_go_down);
	qc::sound (self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::state, qk::STATE_DOWN);
	qc::SUB_CalcMove (self, self->pos2, self->speed, G->dn_and_wait_hit_bottom);
}

// rogue_newplats.qc:42
void dn_and_wait_go_up (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dn_and_wait_go_up);
	qc::sound (self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::state, qk::STATE_UP);
	qc::SUB_CalcMove (self, self->pos1, self->speed, game::Fn (fnum::dn_and_wait_hit_top));
}

// rogue_newplats.qc:49
void dn_and_wait_crush ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dn_and_wait_crush);
	// QVR: a monster in the way walks out of the shaft (vr_ai_props.qc); the bounce is Rogue's
	qc::VR_Shaft_Blocked (G->other);
	qc::T_Damage (G->other, G->self, G->self, 1.0f);
	if (E (G->self)->state == qk::STATE_UP)
	{
		qc::dn_and_wait_go_down (game::self ());
		return;
	}
	if (E (G->self)->state == qk::STATE_DOWN)
	{
		qc::dn_and_wait_go_up (game::self ());
		return;
	}
	bi::objerror (qstr::plat_new_crush_bad_self_state);
}

// rogue_newplats.qc:62
void dn_and_wait_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dn_and_wait_use);
	if (self->state != qk::STATE_TOP)
	{
		return;
	}
	qc::dn_and_wait_go_down (self);
}

// rogue_newplats.qc:78
void toggle_hit_top (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::toggle_hit_top);
	qc::sound (self, qk::CHAN_VOICE, self->noise1, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::state, qk::STATE_TOP);
}

// rogue_newplats.qc:84
void toggle_hit_bottom (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::toggle_hit_bottom);
	qc::sound (self, qk::CHAN_VOICE, self->noise1, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::state, qk::STATE_BOTTOM);
}

// rogue_newplats.qc:90
void toggle_go_down (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::toggle_go_down);
	qc::sound (self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::state, qk::STATE_DOWN);
	qc::SUB_CalcMove (self, self->pos2, self->speed, game::Fn (fnum::toggle_hit_bottom));
}

// rogue_newplats.qc:97
void toggle_go_up (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::toggle_go_up);
	qc::sound (self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::state, qk::STATE_UP);
	qc::SUB_CalcMove (self, self->pos1, self->speed, game::Fn (fnum::toggle_hit_top));
}

// rogue_newplats.qc:104
void toggle_crush ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::toggle_crush);
	// QVR: a monster in the way walks out of the shaft (vr_ai_props.qc); the bounce is Rogue's
	qc::VR_Shaft_Blocked (G->other);
	qc::T_Damage (G->other, G->self, G->self, 1.0f);
	if (E (G->self)->state == qk::STATE_UP)
	{
		qc::toggle_go_down (game::self ());
		return;
	}
	if (E (G->self)->state == qk::STATE_DOWN)
	{
		qc::toggle_go_up (game::self ());
		return;
	}
	bi::objerror (qstr::plat_new_crush_bad_self_state);
}

// rogue_newplats.qc:117
void toggle_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::toggle_use);
	if (self->state == qk::STATE_TOP)
	{
		qc::toggle_go_down (self);
		return;
	}
	if (self->state == qk::STATE_BOTTOM)
	{
		qc::toggle_go_up (self);
	}
}

// rogue_newplats.qc:131
void elvtr_stop (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::elvtr_stop);
	self.set (&qfields::elevatorOnFloor, self->elevatorToFloor);
	qc::sound (self, qk::CHAN_VOICE, self->noise1, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::state, qk::STATE_BOTTOM);
	self.set (&qfields::elevatorLastUse, G->time);
}

// rogue_newplats.qc:139
void elvtr_go (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::elvtr_go);
	self.set (&qfields::elevatorDestination, self->pos2);
	QSETF (self, fld::elevatorDestination_z, 387777, self->pos2.z + (self->height * self->elevatorToFloor));
	qc::sound (self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::state, qk::STATE_UP);
	qc::SUB_CalcMove (self, self->elevatorDestination, self->speed, game::Fn (fnum::elvtr_stop));
	self.set (&qfields::elevatorLastUse, G->time);
}

// rogue_newplats.qc:150
void elvtr_crush (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::elvtr_crush);
	// QVR: a monster in the way walks out of the shaft (vr_ai_props.qc); the bounce is Rogue's
	qc::VR_Shaft_Blocked (G->other);
	self.set (&qfields::elevatorToFloor, self->elevatorOnFloor);
	qc::elvtr_go (self);
}

// rogue_newplats.qc:163
void elvtr_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::elvtr_use);
	if ((self->elevatorLastUse + 2.0f) > G->time)
	{
		return;
	}
	self.set (&qfields::elevatorLastUse, G->time);
	// if(ELV_BUTN_DIR == 0)
	if (G->ELV_BUTN_DIR_ == 0.0f)
	{
		return;
	}
	float elvPos = (self->absmin.z + self->absmax.z) * 0.5f;
	float btnPos = (E (G->other)->absmin.z + E (G->other)->absmax.z) * 0.5f;
	if (elvPos > btnPos)
	{
		self.set (&qfields::elevatorToFloor, self->elevatorOnFloor - qbi::ceil ((elvPos - btnPos) / self->height));
		qc::elvtr_go (self);
		return;
	}
	float t0 = btnPos - elvPos;
	if (t0 > self->height)
	{
		self.set (&qfields::elevatorToFloor, self->elevatorOnFloor + qbi::floor (t0 / self->height));
		qc::elvtr_go (self);
		return;
	}
	// if(ELV_BUTN_DIR == -1)
	if (G->ELV_BUTN_DIR_ == -1.0f)
	{
		if (!(self->elevatorOnFloor > 0.0f))
		{
			return;
		}
		self.set (&qfields::elevatorToFloor, self->elevatorOnFloor - 1.0f);
		qc::elvtr_go (self);
		return;
	}
	// else if(ELV_BUTN_DIR == 1)
	if (G->ELV_BUTN_DIR_ == 1.0f)
	{
		if (self->elevatorOnFloor < (self->cnt - 1.0f))
		{
			self.set (&qfields::elevatorToFloor, self->elevatorOnFloor + 1.0f);
			qc::elvtr_go (self);
		}
	}
}

// rogue_newplats.qc:226
void plat2_spawn_inside_trigger (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::plat2_spawn_inside_trigger);
	int trigger = bi::spawn ().ofs ();
	Ent (trigger).set (&qfields::touch, game::Fn (fnum::plat2_center_touch));
	Ent (trigger).set (&qfields::movetype, qk::MOVETYPE_NONE);
	Ent (trigger).set (&qfields::solid, qk::SOLID_TRIGGER);
	Ent (trigger).set (&qfields::enemy, self);
	glm::vec3 tmin = self->mins + glm::vec3 (25.0f, 25.0f, 0.0f);
	glm::vec3 tmax = self->maxs - glm::vec3 (25.0f, 25.0f, -8.0f);
	tmin.z = tmax.z - ((self->pos1.z - self->pos2.z) + 8.0f);
	if ((float)((int)self->spawnflags & (int)qk::PLAT_LOW_TRIGGER) != 0.0f)
	{
		tmax.z = tmin.z + 8.0f;
	}
	if (self->size.x <= 50.0f)
	{
		tmin.x = (self->mins.x + self->maxs.x) / 2.0f;
		tmax.x = tmin.x + 1.0f;
	}
	if (self->size.y <= 50.0f)
	{
		tmin.y = (self->mins.y + self->maxs.y) / 2.0f;
		tmax.y = tmin.y + 1.0f;
	}
	bi::setsize (Ent (trigger), tmin, tmax);
}

// rogue_newplats.qc:261
void plat2_hit_top (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::plat2_hit_top);
	qc::sound (self, qk::CHAN_VOICE, self->noise1, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::state, qk::STATE_TOP);
	self.set (&qfields::plat2LastMove, G->time);
	if (self->plat2Called == 1.0f)
	{
		self.set (&qfields::think, game::Fn (fnum::plat2_go_down));
		self.set (&qfields::nextthink, self->ltime + 1.5f);
		self.set (&qfields::plat2Called, 0.0f);
		// allow immediate move
		self.set (&qfields::plat2LastMove, 0.0f);
		return;
	}
	if (!QI ((float)((int)self->spawnflags & (int)qk::START_AT_TOP)))
	{
		self.set (&qfields::think, game::Fn (fnum::plat2_go_down));
		self.set (&qfields::nextthink, self->ltime + self->delay);
		self.set (&qfields::plat2Called, 0.0f);
	}
}

// rogue_newplats.qc:282
void plat2_hit_bottom (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::plat2_hit_bottom);
	qc::sound (self, qk::CHAN_VOICE, self->noise1, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::state, qk::STATE_BOTTOM);
	self.set (&qfields::plat2LastMove, G->time);
	if (self->plat2Called == 1.0f)
	{
		self.set (&qfields::think, game::Fn (fnum::plat2_go_up));
		self.set (&qfields::nextthink, self->ltime + 1.5f);
		self.set (&qfields::plat2Called, 0.0f);
		// allow immediate move
		self.set (&qfields::plat2LastMove, 0.0f);
		return;
	}
	if ((float)((int)self->spawnflags & (int)qk::START_AT_TOP) != 0.0f)
	{
		self.set (&qfields::think, game::Fn (fnum::plat2_go_up));
		self.set (&qfields::nextthink, self->ltime + self->delay);
		self.set (&qfields::plat2Called, 0.0f);
	}
}

// rogue_newplats.qc:303
void plat2_go_down (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::plat2_go_down);
	qc::sound (self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::state, qk::STATE_DOWN);
	qc::SUB_CalcMove (self, self->pos2, self->speed, game::Fn (fnum::plat2_hit_bottom));
}

// rogue_newplats.qc:310
void plat2_go_up (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::plat2_go_up);
	qc::sound (self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::state, qk::STATE_UP);
	qc::SUB_CalcMove (self, self->pos1, self->speed, game::Fn (fnum::plat2_hit_top));
}

// rogue_newplats.qc:317
void plat2_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::plat2_use);
	if (self->state > 4.0f)
	{
		self.set (&qfields::state, self->state - 10.0f);
	}
	self.set (&qfields::use, game::Fn (fnum::SUB_Null));
}

// rogue_newplats.qc:325
void plat2_center_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::plat2_center_touch);
	float otherState;
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		return;
	}
	if (E (G->other)->health <= 0.0f)
	{
		return;
	}
	G->self = E (G->self)->enemy;
	if ((E (G->self)->plat2LastMove + 2.0f) > G->time)
	{
		return;
	}
	// disabled.
	if (E (G->self)->state > 4.0f)
	{
		return;
	}
	if (E (G->self)->plat2GoTo > qk::STATE_BOTTOM)
	{
		if (E (G->self)->plat2GoTime < G->time)
		{
			if (E (G->self)->plat2GoTo == qk::STATE_UP)
			{
				qc::plat2_go_up (game::self ());
			}
			else
			{
				qc::plat2_go_down (game::self ());
			}
			game::self ().set (&qfields::plat2GoTo, 0.0f);
		}
		return;
	}
	// STATE_UP or STATE_DOWN
	if (E (G->self)->state > qk::STATE_BOTTOM)
	{
		return;
	}
	glm::vec3 platPosition = (E (G->self)->absmax + E (G->self)->absmin) * 0.5f;
	if (E (G->self)->state == qk::STATE_TOP)
	{
		otherState = qk::STATE_TOP;
		if (platPosition.z > E (G->other)->origin.z)
		{
			otherState = qk::STATE_BOTTOM;
		}
	}
	else
	{
		otherState = qk::STATE_BOTTOM;
		if ((E (G->other)->origin.z - platPosition.z) > E (G->self)->height)
		{
			otherState = qk::STATE_TOP;
		}
	}
	if (E (G->self)->state == otherState)
	{
		game::self ().set (&qfields::plat2Called, 0.0f);
		game::self ().set (&qfields::plat2GoTime, G->time + 0.5f);
	}
	else
	{
		game::self ().set (&qfields::plat2GoTime, G->time + 0.100000001f);
		game::self ().set (&qfields::plat2Called, 1.0f);
	}
	if (E (G->self)->state == qk::STATE_BOTTOM)
	{
		game::self ().set (&qfields::plat2GoTo, qk::STATE_UP);
		return;
	}
	if (E (G->self)->state == qk::STATE_TOP)
	{
		game::self ().set (&qfields::plat2GoTo, qk::STATE_DOWN);
	}
}

// rogue_newplats.qc:395
void plat2_crush ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::plat2_crush);
	// QVR: a monster in the way walks out of the shaft (vr_ai_props.qc); the bounce is Rogue's
	qc::VR_Shaft_Blocked (G->other);
	qc::T_Damage (G->other, G->self, G->self, 1.0f);
	if (E (G->self)->state == qk::STATE_UP)
	{
		qc::plat2_go_down (game::self ());
		return;
	}
	if (E (G->self)->state == qk::STATE_DOWN)
	{
		qc::plat2_go_up (game::self ());
		return;
	}
	bi::objerror (qstr::plat2_crush_bad_self_state_nl);
}

/*QUAKED func_new_plat (0 .5 .8) ? DN_N_WAIT PLT_TOGGLE ELEVATOR START_AT_TOP PLAT2 P2_BOTTOM

--------------
DN_N_WAIT is a plat that starts at the top and when triggered, goes down, waits, then comes back up.
health - number of seconds to wait (default 5)

--------------
PLT_TOGGLE is a plat that will change between the top and bottom each time it is triggered.

--------------
ELEVATOR is an elevator plat. You can have as many levels as you want but they must be all the same distance away. Use elevator button entity as the trigger.
  cnt is the number of floors
  height is the distance between floors

START_AT_TOP is an optional flag for elevators. It just tells the elevator that it's position is the top floor. (Default is the bottom floor) USE THIS ONLY WITH ELEVATORS!

--------------
PLAT2 is a fixed version of the original plat. If you want the plat to start at the bottom and move to the top on demand, use a negative height. That will tell Quake to lower the plat at spawn time. Always place this plat type in the top position when making the map. This will ensure correct lighting, hopefully. If a plat2 is the target of a trigger, it will be disabled until it has been triggered. Delay is the wait before the plat returns to original position.

If you don't want to bother figuring out the height, don't put a
value in the height

delay        default 3
speed        default 150
cnt            default 2

P2_BOTTOM is an optional switch to have an auto-sized plat2 start at the bottom.
--------------
Plats are always drawn in the extended position, so they will light correctly.

If the plat is the target of another trigger or button, it will start out disabled in the extended position until it is trigger, when it will lower and become a normal plat.

If the "height" key is set, that will determine the amount the plat moves, instead of being implicitly determined by the model's height.
Set "sounds" to one of the following:
1) base fast
2) chain slow
*/
// rogue_newplats.qc:450
void func_new_plat (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_new_plat);
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/plats/medplat1.wav", "sound/plats/medplat2.wav", "sound/plats/plat1.wav", "sound/plats/plat2.wav"), "Rogue")) { return;
	if (!QI (qc::VR_Pack_RequireSpawn (self,
	                                   qc::VR_Has4 (qstr::sound_plats_medplat1_wav,
	                                                qstr::sound_plats_medplat2_wav,
	                                                qstr::sound_plats_plat1_wav,
	                                                qstr::sound_plats_plat2_wav),
	                                   qstr::rogue)))
	{
		return;
	}
	float negativeHeight = 0.0f;
	if (!QI (self->t_length))
	{
		self.set (&qfields::t_length, 80.0f);
	}
	if (!QI (self->t_width))
	{
		self.set (&qfields::t_width, 10.0f);
	}
	if (self->sounds == 0.0f)
	{
		self.set (&qfields::sounds, 2.0f);
	}
	if (self->sounds == 1.0f)
	{
		bi::precache_sound (qstr::plats_plat1_wav);
		bi::precache_sound (qstr::plats_plat2_wav);
		self.set (&qfields::noise, qstr::plats_plat1_wav);
		self.set (&qfields::noise1, qstr::plats_plat2_wav);
	}
	if (self->sounds == 2.0f)
	{
		bi::precache_sound (qstr::plats_medplat1_wav);
		bi::precache_sound (qstr::plats_medplat2_wav);
		self.set (&qfields::noise, qstr::plats_medplat1_wav);
		self.set (&qfields::noise1, qstr::plats_medplat2_wav);
	}
	self.set (&qfields::mangle, self->angles);
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::classname, qstr::plat);
	self.set (&qfields::solid, qk::SOLID_BSP);
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	bi::setorigin (self, self->origin);
	bi::setmodel (self, self->model);
	bi::setsize (self, self->mins, self->maxs);
	if (!QI (self->speed))
	{
		self.set (&qfields::speed, 150.0f);
	}
	self.set (&qfields::pos1, self->origin);
	self.set (&qfields::pos2, self->origin);
	if (self->height < 0.0f)
	{
		negativeHeight = 1.0f;
		self.set (&qfields::height, 0.0f - self->height);
	}
	if (self->height != 0.0f)
	{
		QSETF (self, fld::pos2_z, 388223, self->origin.z - self->height);
	}
	else
	{
		negativeHeight = 1.0f;
		self.set (&qfields::height, self->size.z - 8.0f);
		QSETF (self, fld::pos2_z, 388234, self->origin.z - self->height);
	}
	if ((float)((int)self->spawnflags & (int)qk::DN_N_WAIT) != 0.0f)
	{
		self.set (&qfields::use, game::Fn (fnum::dn_and_wait_use));
		self.set (&qfields::blocked, game::Fn (fnum::dn_and_wait_crush));
		if (negativeHeight == 1.0f)
		{
			self.set (&qfields::state, qk::STATE_BOTTOM);
			bi::setorigin (self, self->pos2);
		}
		else
		{
			self.set (&qfields::state, qk::STATE_TOP);
		}
		if (QI (self->health))
		{
			return;
		}
		self.set (&qfields::health, 5.0f);
		return;
	}
	if ((float)((int)self->spawnflags & (int)qk::PLT_TOGGLE) != 0.0f)
	{
		self.set (&qfields::use, game::Fn (fnum::toggle_use));
		self.set (&qfields::blocked, game::Fn (fnum::toggle_crush));
		if (negativeHeight == 1.0f)
		{
			bi::setorigin (self, self->pos2);
			self.set (&qfields::state, qk::STATE_BOTTOM);
			return;
		}
		self.set (&qfields::state, qk::STATE_TOP);
		return;
	}
	if ((float)((int)self->spawnflags & (int)qk::ELEVATOR) != 0.0f)
	{
		self.set (&qfields::elevatorOnFloor, 0.0f);
		self.set (&qfields::elevatorToFloor, 0.0f);
		self.set (&qfields::elevatorLastUse, 0.0f);
		if ((float)((int)self->spawnflags & (int)qk::START_AT_TOP) != 0.0f)
		{
			self.set (&qfields::pos1, self->origin);
			self.set (&qfields::pos2, self->origin);
			QSETF (self, fld::pos2_z, 388304, self->origin.z - (self->height * (self->cnt - 1.0f)));
			self.set (&qfields::elevatorOnFloor, self->cnt - 1.0f);
		}
		else
		{
			self.set (&qfields::pos1, self->origin);
			self.set (&qfields::pos2, self->origin);
			QSETF (self, fld::pos1_z, 388323, self->origin.z + (self->height * (self->cnt - 1.0f)));
			self.set (&qfields::elevatorOnFloor, 0.0f);
		}
		self.set (&qfields::use, game::Fn (fnum::elvtr_use));
		self.set (&qfields::blocked, game::Fn (fnum::elvtr_crush));
		return;
	}
	if ((float)((int)self->spawnflags & (int)qk::PLAT2) != 0.0f)
	{
		// the "start moving" trigger
		qc::plat2_spawn_inside_trigger (self);
		self.set (&qfields::plat2Called, 0.0f);
		self.set (&qfields::plat2LastMove, 0.0f);
		self.set (&qfields::plat2GoTo, 0.0f);
		self.set (&qfields::plat2GoTime, 0.0f);
		self.set (&qfields::blocked, G->plat2_crush);
		if (!QI (self->delay))
		{
			self.set (&qfields::delay, 3.0f);
		}
		if (negativeHeight == 1.0f)
		{
			self.set (&qfields::state, qk::STATE_BOTTOM);
			self.set (&qfields::spawnflags, qk::PLAT2);
			bi::setorigin (self, self->pos2);
		}
		else
		{
			self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::START_AT_TOP));
			self.set (&qfields::state, qk::STATE_TOP);
		}
		if (QI (QCPP_SNE (self->targetname, I (616))))
		{
			self.set (&qfields::use, game::Fn (fnum::plat2_use));
			self.set (&qfields::state, self->state + 10.0f);
		}
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
