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
namespace g
{
} // namespace g
namespace fld
{
constexpr int elevatorDestination_z = 2800;
constexpr int pos2_z = 535;
constexpr int pos1_z = 532;
} // namespace fld
namespace qb
{
} // namespace qb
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
	// sound(self, CHAN_VOICE, self.noise1, 1, ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, self->noise1, 1.0f, qk::ATTN_NORM);
	// self.state = STATE_TOP;
	self.set (&qfields::state, 0.0f);
	// };
}

// rogue_newplats.qc:27
void dn_and_wait_hit_bottom (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dn_and_wait_hit_bottom);
	int t0;
	// sound(self, CHAN_VOICE, self.noise1, 1, ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, self->noise1, 1.0f, qk::ATTN_NORM);
	// self.state = STATE_BOTTOM;
	self.set (&qfields::state, qk::STATE_BOTTOM);
	// self.think = dn_and_wait_go_up;
	self.set (&qfields::think, G->dn_and_wait_go_up);
	// self.nextthink = self.ltime + self.health;
	t0 = QI (self->ltime + self->health);
	self.set (&qfields::nextthink, QF (t0));
	// };
}

// rogue_newplats.qc:35
void dn_and_wait_go_down (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dn_and_wait_go_down);
	// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	// self.state = STATE_DOWN;
	self.set (&qfields::state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// SUB_CalcMove (self.pos2, self.speed, dn_and_wait_hit_bottom);
	qc::SUB_CalcMove (self, self->pos2, self->speed, G->dn_and_wait_hit_bottom);
	// };
}

// rogue_newplats.qc:42
void dn_and_wait_go_up (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dn_and_wait_go_up);
	// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	// self.state = STATE_UP;
	self.set (&qfields::state, qk::STATE_UP);
	// SUB_CalcMove (self.pos1, self.speed, dn_and_wait_hit_top);
	qc::SUB_CalcMove (self, self->pos1, self->speed, G->dn_and_wait_hit_top);
	// };
}

// rogue_newplats.qc:49
void dn_and_wait_crush ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dn_and_wait_crush);
	// VR_Shaft_Blocked(other); // QVR: a monster in the way walks out of the shaft (vr_ai_props.qc); the bounce is Rogue's
	qc::VR_Shaft_Blocked (G->other);
	// T_Damage(other, self, self, 1);
	qc::T_Damage (G->other, G->self, G->self, 1.0f);
	// if(self.state == STATE_UP)
	if (E (G->self)->state == qk::STATE_UP)
	{
		// dn_and_wait_go_down ();
		qc::dn_and_wait_go_down (game::self ());
		// };
		return;
	}
	// else if(self.state == STATE_DOWN)
	if (E (G->self)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// dn_and_wait_go_up ();
		qc::dn_and_wait_go_up (game::self ());
		// };
		return;
	}
	// objerror ("plat_new_crush: bad self.state\n");
	bi::objerror (qstr::plat_new_crush_bad_self_state);
	// };
}

// rogue_newplats.qc:62
void dn_and_wait_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dn_and_wait_use);
	// if(self.state != STATE_TOP)
	if (self->state != qk::STATE_TOP)
	{
		// return;
		return;
	}
	// dn_and_wait_go_down ();
	qc::dn_and_wait_go_down (self);
	// };
}

// rogue_newplats.qc:78
void toggle_hit_top (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::toggle_hit_top);
	// sound(self, CHAN_VOICE, self.noise1, 1, ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, self->noise1, 1.0f, qk::ATTN_NORM);
	// self.state = STATE_TOP;
	self.set (&qfields::state, 0.0f);
	// };
}

// rogue_newplats.qc:84
void toggle_hit_bottom (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::toggle_hit_bottom);
	// sound(self, CHAN_VOICE, self.noise1, 1, ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, self->noise1, 1.0f, qk::ATTN_NORM);
	// self.state = STATE_BOTTOM;
	self.set (&qfields::state, qk::STATE_BOTTOM);
	// };
}

// rogue_newplats.qc:90
void toggle_go_down (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::toggle_go_down);
	// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	// self.state = STATE_DOWN;
	self.set (&qfields::state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// SUB_CalcMove (self.pos2, self.speed, toggle_hit_bottom);
	qc::SUB_CalcMove (self, self->pos2, self->speed, G->toggle_hit_bottom);
	// };
}

// rogue_newplats.qc:97
void toggle_go_up (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::toggle_go_up);
	// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	// self.state = STATE_UP;
	self.set (&qfields::state, qk::STATE_UP);
	// SUB_CalcMove (self.pos1, self.speed, toggle_hit_top);
	qc::SUB_CalcMove (self, self->pos1, self->speed, G->toggle_hit_top);
	// };
}

// rogue_newplats.qc:104
void toggle_crush ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::toggle_crush);
	// VR_Shaft_Blocked(other); // QVR: a monster in the way walks out of the shaft (vr_ai_props.qc); the bounce is Rogue's
	qc::VR_Shaft_Blocked (G->other);
	// T_Damage(other, self, self, 1);
	qc::T_Damage (G->other, G->self, G->self, 1.0f);
	// if(self.state == STATE_UP)
	if (E (G->self)->state == qk::STATE_UP)
	{
		// toggle_go_down ();
		qc::toggle_go_down (game::self ());
		// };
		return;
	}
	// else if(self.state == STATE_DOWN)
	if (E (G->self)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// toggle_go_up ();
		qc::toggle_go_up (game::self ());
		// };
		return;
	}
	// objerror ("plat_new_crush: bad self.state\n");
	bi::objerror (qstr::plat_new_crush_bad_self_state);
	// };
}

// rogue_newplats.qc:117
void toggle_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::toggle_use);
	// if(self.state == STATE_TOP)
	if (self->state == qk::STATE_TOP)
	{
		// toggle_go_down ();
		qc::toggle_go_down (self);
		// };
		return;
	}
	// else if(self.state == STATE_BOTTOM)
	if (self->state == qk::STATE_BOTTOM)
	{
		// toggle_go_up ();
		qc::toggle_go_up (self);
	}
	// };
}

// rogue_newplats.qc:131
void elvtr_stop (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::elvtr_stop);
	// self.elevatorOnFloor = self.elevatorToFloor;
	self.set (&qfields::elevatorOnFloor, self->elevatorToFloor);
	// sound(self, CHAN_VOICE, self.noise1, 1, ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, self->noise1, 1.0f, qk::ATTN_NORM);
	// self.state = STATE_BOTTOM;
	self.set (&qfields::state, qk::STATE_BOTTOM);
	// self.elevatorLastUse = time;
	self.set (&qfields::elevatorLastUse, G->time);
	// };
}

// rogue_newplats.qc:139
void elvtr_go (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::elvtr_go);
	int t0;
	// self.elevatorDestination = self.pos2;
	self.set (&qfields::elevatorDestination, self->pos2);
	// self.elevatorDestination_z = self.pos2_z +
	// (self.height * self.elevatorToFloor);
	t0 = QI (self->pos2.z + (self->height * self->elevatorToFloor));
	QSETF (self, fld::elevatorDestination_z, 387777, QF (t0));
	// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	// self.state = STATE_UP;
	self.set (&qfields::state, qk::STATE_UP);
	// SUB_CalcMove (self.elevatorDestination, self.speed, elvtr_stop);
	qc::SUB_CalcMove (self, self->elevatorDestination, self->speed, G->elvtr_stop);
	// self.elevatorLastUse = time;
	self.set (&qfields::elevatorLastUse, G->time);
	// };
}

// rogue_newplats.qc:150
void elvtr_crush (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::elvtr_crush);
	// VR_Shaft_Blocked(other); // QVR: a monster in the way walks out of the shaft (vr_ai_props.qc); the bounce is Rogue's
	qc::VR_Shaft_Blocked (G->other);
	// self.elevatorToFloor = self.elevatorOnFloor;
	self.set (&qfields::elevatorToFloor, self->elevatorOnFloor);
	// elvtr_go ();
	qc::elvtr_go (self);
	// };
}

// rogue_newplats.qc:163
void elvtr_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::elvtr_use);
	float t0, elvPos, btnPos;
	// if((self.elevatorLastUse + 2) > time)
	if ((self->elevatorLastUse + 2.0f) > G->time)
	{
		// return;
		return;
	}
	// self.elevatorLastUse = time;
	self.set (&qfields::elevatorLastUse, G->time);
	// if(ELV_BUTN_DIR == 0)
	if (G->ELV_BUTN_DIR_ == 0.0f)
	{
		// return;
		return;
	}
	// elvPos = (self.absmin_z + self.absmax_z) * 0.5;
	elvPos = (self->absmin.z + self->absmax.z) * 0.5f;
	// btnPos = (other.absmin_z + other.absmax_z) * 0.5;
	btnPos = (E (G->other)->absmin.z + E (G->other)->absmax.z) * 0.5f;
	// if(elvPos > btnPos)
	if (elvPos > btnPos)
	{
		// tempDist = (elvPos - btnPos) / self.height;
		// tempDist = ceil (tempDist);
		t0 = qbi::ceil ((elvPos - btnPos) / self->height);
		// self.elevatorToFloor = self.elevatorOnFloor - tempDist;
		self.set (&qfields::elevatorToFloor, self->elevatorOnFloor - t0);
		// elvtr_go ();
		qc::elvtr_go (self);
		// return;
		return;
	}
	// tempDist = btnPos - elvPos;
	t0 = btnPos - elvPos;
	// if(tempDist > self.height)
	if (t0 > self->height)
	{
		// tempDist = tempDist / self.height;
		// tempDist = floor (tempDist);
		t0 = qbi::floor (t0 / self->height);
		// self.elevatorToFloor = self.elevatorOnFloor + tempDist;
		self.set (&qfields::elevatorToFloor, self->elevatorOnFloor + t0);
		// elvtr_go ();
		qc::elvtr_go (self);
		// return;
		return;
	}
	// if(ELV_BUTN_DIR == -1)
	if (G->ELV_BUTN_DIR_ == -1.0f)
	{
		// if(self.elevatorOnFloor > 0)
		if (!(self->elevatorOnFloor > 0.0f))
		{
			return;
		}
		// self.elevatorToFloor = self.elevatorOnFloor - 1;
		self.set (&qfields::elevatorToFloor, self->elevatorOnFloor - 1.0f);
		// elvtr_go ();
		qc::elvtr_go (self);
		// };
		return;
	}
	// else if(ELV_BUTN_DIR == 1)
	if (G->ELV_BUTN_DIR_ == 1.0f)
	{
		// if(self.elevatorOnFloor < (self.cnt - 1))
		if (self->elevatorOnFloor < (self->cnt - 1.0f))
		{
			// self.elevatorToFloor = self.elevatorOnFloor + 1;
			self.set (&qfields::elevatorToFloor, self->elevatorOnFloor + 1.0f);
			// elvtr_go ();
			qc::elvtr_go (self);
		}
		// };
	}
}

// rogue_newplats.qc:226
void plat2_spawn_inside_trigger (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::plat2_spawn_inside_trigger);
	int trigger;
	glm::vec3 tmin, tmax;
	// trigger = spawn();
	trigger = bi::spawn ().ofs ();
	// trigger.touch = plat2_center_touch;
	Ent (trigger).set (&qfields::touch, G->plat2_center_touch);
	// trigger.movetype = MOVETYPE_NONE;
	Ent (trigger).set (&qfields::movetype, 0.0f);
	// trigger.solid = SOLID_TRIGGER;
	Ent (trigger).set (&qfields::solid, qk::SOLID_TRIGGER);
	// trigger.enemy = self;
	Ent (trigger).set (&qfields::enemy, self);
	// tmin = self.mins + '25 25 0';
	tmin = self->mins + glm::vec3 (25.0f, 25.0f, 0.0f);
	// tmax = self.maxs - '25 25 -8';
	tmax = self->maxs - glm::vec3 (25.0f, 25.0f, -8.0f);
	// tmin_z = tmax_z - (self.pos1_z - self.pos2_z + 8);
	tmin.z = tmax.z - ((self->pos1.z - self->pos2.z) + 8.0f);
	// if(self.spawnflags & PLAT_LOW_TRIGGER)
	if ((float)((int)self->spawnflags & (int)qk::PLAT_LOW_TRIGGER) != 0.0f)
	{
		// tmax_z = tmin_z + 8;
		tmax.z = tmin.z + 8.0f;
	}
	// if(self.size_x <= 50)
	if (self->size.x <= 50.0f)
	{
		// tmin_x = (self.mins_x + self.maxs_x) / 2;
		tmin.x = (self->mins.x + self->maxs.x) / 2.0f;
		// tmax_x = tmin_x + 1;
		tmax.x = tmin.x + 1.0f;
	}
	// if(self.size_y <= 50)
	if (self->size.y <= 50.0f)
	{
		// tmin_y = (self.mins_y + self.maxs_y) / 2;
		tmin.y = (self->mins.y + self->maxs.y) / 2.0f;
		// tmax_y = tmin_y + 1;
		tmax.y = tmin.y + 1.0f;
	}
	// setsize(trigger, tmin, tmax);
	bi::setsize (Ent (trigger), tmin, tmax);
	// };
}

// rogue_newplats.qc:261
void plat2_hit_top (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::plat2_hit_top);
	int t0;
	// sound(self, CHAN_VOICE, self.noise1, 1, ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, self->noise1, 1.0f, qk::ATTN_NORM);
	// self.state = STATE_TOP;
	self.set (&qfields::state, 0.0f);
	// self.plat2LastMove = time;
	self.set (&qfields::plat2LastMove, G->time);
	// if(self.plat2Called == 1)
	if (self->plat2Called == 1.0f)
	{
		// self.think = plat2_go_down;
		self.set (&qfields::think, G->plat2_go_down);
		// self.nextthink = self.ltime + 1.5;
		self.set (&qfields::nextthink, self->ltime + 1.5f);
		// self.plat2Called = 0;
		self.set (&qfields::plat2Called, 0.0f);
		// self.plat2LastMove = 0; // allow immediate move
		self.set (&qfields::plat2LastMove, 0.0f);
		// };
		return;
	}
	// else if(!(self.spawnflags & START_AT_TOP))
	if (!QI ((float)((int)self->spawnflags & (int)qk::START_AT_TOP)))
	{
		// self.think = plat2_go_down;
		self.set (&qfields::think, G->plat2_go_down);
		// self.nextthink = self.ltime + self.delay;
		t0 = QI (self->ltime + self->delay);
		self.set (&qfields::nextthink, QF (t0));
		// self.plat2Called = 0;
		self.set (&qfields::plat2Called, 0.0f);
	}
	// };
}

// rogue_newplats.qc:282
void plat2_hit_bottom (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::plat2_hit_bottom);
	int t0;
	// sound(self, CHAN_VOICE, self.noise1, 1, ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, self->noise1, 1.0f, qk::ATTN_NORM);
	// self.state = STATE_BOTTOM;
	self.set (&qfields::state, qk::STATE_BOTTOM);
	// self.plat2LastMove = time;
	self.set (&qfields::plat2LastMove, G->time);
	// if(self.plat2Called == 1)
	if (self->plat2Called == 1.0f)
	{
		// self.think = plat2_go_up;
		self.set (&qfields::think, G->plat2_go_up);
		// self.nextthink = self.ltime + 1.5;
		self.set (&qfields::nextthink, self->ltime + 1.5f);
		// self.plat2Called = 0;
		self.set (&qfields::plat2Called, 0.0f);
		// self.plat2LastMove = 0; // allow immediate move
		self.set (&qfields::plat2LastMove, 0.0f);
		// };
		return;
	}
	// else if(self.spawnflags & START_AT_TOP)
	if ((float)((int)self->spawnflags & (int)qk::START_AT_TOP) != 0.0f)
	{
		// self.think = plat2_go_up;
		self.set (&qfields::think, G->plat2_go_up);
		// self.nextthink = self.ltime + self.delay;
		t0 = QI (self->ltime + self->delay);
		self.set (&qfields::nextthink, QF (t0));
		// self.plat2Called = 0;
		self.set (&qfields::plat2Called, 0.0f);
	}
	// };
}

// rogue_newplats.qc:303
void plat2_go_down (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::plat2_go_down);
	// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	// self.state = STATE_DOWN;
	self.set (&qfields::state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// SUB_CalcMove (self.pos2, self.speed, plat2_hit_bottom);
	qc::SUB_CalcMove (self, self->pos2, self->speed, G->plat2_hit_bottom);
	// };
}

// rogue_newplats.qc:310
void plat2_go_up (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::plat2_go_up);
	// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	// self.state = STATE_UP;
	self.set (&qfields::state, qk::STATE_UP);
	// SUB_CalcMove (self.pos1, self.speed, plat2_hit_top);
	qc::SUB_CalcMove (self, self->pos1, self->speed, G->plat2_hit_top);
	// };
}

// rogue_newplats.qc:317
void plat2_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::plat2_use);
	// if(self.state > 4)
	if (self->state > 4.0f)
	{
		// self.state = self.state - 10;
		self.set (&qfields::state, self->state - 10.0f);
	}
	// self.use = SUB_Null;
	self.set (&qfields::use, G->SUB_Null);
	// };
}

// rogue_newplats.qc:325
void plat2_center_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::plat2_center_touch);
	float otherState;
	glm::vec3 platPosition;
	// if(other.classname != "player")
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		// return;
		return;
	}
	// if(other.health <= 0)
	if (E (G->other)->health <= 0.0f)
	{
		// return;
		return;
	}
	// self = self.enemy;
	G->self = E (G->self)->enemy;
	// if((self.plat2LastMove + 2) > time)
	if ((E (G->self)->plat2LastMove + 2.0f) > G->time)
	{
		// return;
		return;
	}
	// if(self.state > 4)        // disabled.
	if (E (G->self)->state > 4.0f)
	{
		// return;
		return;
	}
	// if(self.plat2GoTo > STATE_BOTTOM)
	if (E (G->self)->plat2GoTo > qk::STATE_BOTTOM)
	{
		// if(self.plat2GoTime < time)
		if (E (G->self)->plat2GoTime < G->time)
		{
			// if(self.plat2GoTo == STATE_UP)
			if (E (G->self)->plat2GoTo == qk::STATE_UP)
			{
				// plat2_go_up();
				qc::plat2_go_up (game::self ());
				// else
				// plat2_go_down();
			}
			else
			{
				qc::plat2_go_down (game::self ());
				// self.plat2GoTo = 0;
			}
			game::self ().set (&qfields::plat2GoTo, 0.0f);
		}
		// return;
		return;
	}
	// if(self.state > STATE_BOTTOM)        // STATE_UP or STATE_DOWN
	if (E (G->self)->state > qk::STATE_BOTTOM)
	{
		// return;
		return;
	}
	// platPosition = (self.absmax + self.absmin) * 0.5;
	platPosition = (E (G->self)->absmax + E (G->self)->absmin) * 0.5f;
	// if(self.state == STATE_TOP)
	if (E (G->self)->state == qk::STATE_TOP)
	{
		// otherState = STATE_TOP;
		otherState = qk::STATE_TOP;
		// if(platPosition_z > other.origin_z)
		if (platPosition.z > E (G->other)->origin.z)
		{
			// otherState = STATE_BOTTOM;
			otherState = qk::STATE_BOTTOM;
		}
		// else
		// otherState = STATE_BOTTOM;
	}
	else
	{
		otherState = qk::STATE_BOTTOM;
		// if((other.origin_z - platPosition_z) > self.height)
		if ((E (G->other)->origin.z - platPosition.z) > E (G->self)->height)
		{
			// otherState = STATE_TOP;
			otherState = qk::STATE_TOP;
		}
		// if(self.state == otherState)
	}
	if (E (G->self)->state == otherState)
	{
		// self.plat2Called = 0;
		game::self ().set (&qfields::plat2Called, 0.0f);
		// self.plat2GoTime = time + 0.5;
		game::self ().set (&qfields::plat2GoTime, G->time + 0.5f);
		// else
		// self.plat2GoTime = time + 0.1;
	}
	else
	{
		game::self ().set (&qfields::plat2GoTime, G->time + 0.100000001f);
		// self.plat2Called = 1;
		game::self ().set (&qfields::plat2Called, 1.0f);
		// if(self.state == STATE_BOTTOM)
	}
	if (E (G->self)->state == qk::STATE_BOTTOM)
	{
		// self.plat2GoTo = STATE_UP;
		game::self ().set (&qfields::plat2GoTo, qk::STATE_UP);
		// };
		return;
	}
	// else if(self.state == STATE_TOP)
	if (E (G->self)->state == qk::STATE_TOP)
	{
		// self.plat2GoTo = STATE_DOWN;
		game::self ().set (&qfields::plat2GoTo, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	// };
}

// rogue_newplats.qc:395
void plat2_crush ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::plat2_crush);
	// VR_Shaft_Blocked(other); // QVR: a monster in the way walks out of the shaft (vr_ai_props.qc); the bounce is Rogue's
	qc::VR_Shaft_Blocked (G->other);
	// T_Damage(other, self, self, 1);
	qc::T_Damage (G->other, G->self, G->self, 1.0f);
	// if(self.state == STATE_UP)
	if (E (G->self)->state == qk::STATE_UP)
	{
		// plat2_go_down ();
		qc::plat2_go_down (game::self ());
		// };
		return;
	}
	// else if(self.state == STATE_DOWN)
	if (E (G->self)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// plat2_go_up ();
		qc::plat2_go_up (game::self ());
		// };
		return;
	}
	// objerror ("plat2_crush: bad self.state\n");
	bi::objerror (qstr::plat2_crush_bad_self_state_nl);
	// };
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
	float negativeHeight, t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/plats/medplat1.wav", "sound/plats/medplat2.wav", "sound/plats/plat1.wav", "sound/plats/plat2.wav"), "Rogue")) { return;
	t0 = qc::VR_Pack_RequireSpawn (self,
	                               qc::VR_Has4 (qstr::sound_plats_medplat1_wav,
	                                            qstr::sound_plats_medplat2_wav,
	                                            qstr::sound_plats_plat1_wav,
	                                            qstr::sound_plats_plat2_wav),
	                               qstr::rogue);
	if (!QI (t0))
	{
		return;
	}
	// negativeHeight = 0;
	negativeHeight = 0.0f;
	// if(!self.t_length)
	if (!QI (self->t_length))
	{
		// self.t_length = 80;
		self.set (&qfields::t_length, 80.0f);
	}
	// if(!self.t_width)
	if (!QI (self->t_width))
	{
		// self.t_width = 10;
		self.set (&qfields::t_width, 10.0f);
	}
	// if(self.sounds == 0)
	if (self->sounds == 0.0f)
	{
		// self.sounds = 2;
		self.set (&qfields::sounds, 2.0f);
	}
	// if(self.sounds == 1)
	if (self->sounds == 1.0f)
	{
		// precache_sound("plats/plat1.wav");
		bi::precache_sound (qstr::plats_plat1_wav);
		// precache_sound("plats/plat2.wav");
		bi::precache_sound (qstr::plats_plat2_wav);
		// self.noise = "plats/plat1.wav";
		self.set (&qfields::noise, qstr::plats_plat1_wav);
		// self.noise1 = "plats/plat2.wav";
		self.set (&qfields::noise1, qstr::plats_plat2_wav);
	}
	// if(self.sounds == 2)
	if (self->sounds == 2.0f)
	{
		// precache_sound("plats/medplat1.wav");
		bi::precache_sound (qstr::plats_medplat1_wav);
		// precache_sound("plats/medplat2.wav");
		bi::precache_sound (qstr::plats_medplat2_wav);
		// self.noise = "plats/medplat1.wav";
		self.set (&qfields::noise, qstr::plats_medplat1_wav);
		// self.noise1 = "plats/medplat2.wav";
		self.set (&qfields::noise1, qstr::plats_medplat2_wav);
	}
	// self.mangle = self.angles;
	self.set (&qfields::mangle, self->angles);
	// self.angles = '0 0 0';
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.classname = "plat";
	self.set (&qfields::classname, qstr::plat);
	// self.solid = SOLID_BSP;
	self.set (&qfields::solid, qk::SOLID_BSP);
	// self.movetype = MOVETYPE_PUSH;
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	// setorigin(self, self.origin);
	bi::setorigin (self, self->origin);
	// setmodel(self, self.model);
	bi::setmodel (self, self->model);
	// setsize(self, self.mins , self.maxs);
	bi::setsize (self, self->mins, self->maxs);
	// if(!self.speed)
	if (!QI (self->speed))
	{
		// self.speed = 150;
		self.set (&qfields::speed, 150.0f);
	}
	// self.pos1 = self.origin;
	self.set (&qfields::pos1, self->origin);
	// self.pos2 = self.origin;
	self.set (&qfields::pos2, self->origin);
	// if(self.height < 0)
	if (self->height < 0.0f)
	{
		// negativeHeight = 1;
		negativeHeight = 1.0f;
		// self.height = 0 - self.height;
		self.set (&qfields::height, 0.0f - self->height);
	}
	// if(self.height)
	if (self->height != 0.0f)
	{
		// self.pos2_z = self.origin_z - self.height;
		t0 = self->origin.z - self->height;
		QSETF (self, fld::pos2_z, 388223, t0);
		// else
		// negativeHeight = 1;
	}
	else
	{
		negativeHeight = 1.0f;
		// self.height = self.size_z - 8;
		self.set (&qfields::height, self->size.z - 8.0f);
		// self.pos2_z = self.origin_z - self.height;
		t0 = self->origin.z - self->height;
		QSETF (self, fld::pos2_z, 388234, t0);
		// if(self.spawnflags & DN_N_WAIT)
	}
	if ((float)((int)self->spawnflags & (int)qk::DN_N_WAIT) != 0.0f)
	{
		// self.use = dn_and_wait_use;
		self.set (&qfields::use, G->dn_and_wait_use);
		// self.blocked = dn_and_wait_crush;
		self.set (&qfields::blocked, G->dn_and_wait_crush);
		// if(negativeHeight == 1)
		if (negativeHeight == 1.0f)
		{
			// self.state = STATE_BOTTOM;
			self.set (&qfields::state, qk::STATE_BOTTOM);
			// setorigin(self, self.pos2);
			bi::setorigin (self, self->pos2);
			// else
			// self.state = STATE_TOP;
		}
		else
		{
			self.set (&qfields::state, 0.0f);
			// if(!self.health)
		}
		if (QI (self->health))
		{
			return;
		}
		// self.health = 5;
		self.set (&qfields::health, 5.0f);
		// };
		return;
	}
	// else if(self.spawnflags & PLT_TOGGLE)
	if ((float)((int)self->spawnflags & (int)qk::PLT_TOGGLE) != 0.0f)
	{
		// self.use = toggle_use;
		self.set (&qfields::use, G->toggle_use);
		// self.blocked = toggle_crush;
		self.set (&qfields::blocked, G->toggle_crush);
		// if(negativeHeight == 1)
		if (negativeHeight == 1.0f)
		{
			// setorigin(self, self.pos2);
			bi::setorigin (self, self->pos2);
			// self.state = STATE_BOTTOM;
			self.set (&qfields::state, qk::STATE_BOTTOM);
			// else
			return;
		}
		// self.state = STATE_TOP;
		self.set (&qfields::state, 0.0f);
		// };
		return;
	}
	// else if(self.spawnflags & ELEVATOR)
	if ((float)((int)self->spawnflags & (int)qk::ELEVATOR) != 0.0f)
	{
		// self.elevatorOnFloor = 0;
		self.set (&qfields::elevatorOnFloor, 0.0f);
		// self.elevatorToFloor = 0;
		self.set (&qfields::elevatorToFloor, 0.0f);
		// self.elevatorLastUse = 0;
		self.set (&qfields::elevatorLastUse, 0.0f);
		// if(self.spawnflags & START_AT_TOP)
		if ((float)((int)self->spawnflags & (int)qk::START_AT_TOP) != 0.0f)
		{
			// self.pos1 = self.origin;
			self.set (&qfields::pos1, self->origin);
			// self.pos2 = self.origin;
			self.set (&qfields::pos2, self->origin);
			// self.pos2_z = self.origin_z - (self.height * (self.cnt - 1));
			t0 = self->origin.z - (self->height * (self->cnt - 1.0f));
			QSETF (self, fld::pos2_z, 388304, t0);
			// self.elevatorOnFloor = self.cnt - 1;
			self.set (&qfields::elevatorOnFloor, self->cnt - 1.0f);
			// else
			// self.pos1 = self.origin;
		}
		else
		{
			self.set (&qfields::pos1, self->origin);
			// self.pos2 = self.origin;
			self.set (&qfields::pos2, self->origin);
			// self.pos1_z = self.origin_z + (self.height * (self.cnt - 1));
			t0 = self->origin.z + (self->height * (self->cnt - 1.0f));
			QSETF (self, fld::pos1_z, 388323, t0);
			// self.elevatorOnFloor = 0;
			self.set (&qfields::elevatorOnFloor, 0.0f);
			// self.use = elvtr_use;
		}
		self.set (&qfields::use, G->elvtr_use);
		// self.blocked = elvtr_crush;
		self.set (&qfields::blocked, G->elvtr_crush);
		// };
		return;
	}
	// else if(self.spawnflags & PLAT2)
	if ((float)((int)self->spawnflags & (int)qk::PLAT2) != 0.0f)
	{
		// plat2_spawn_inside_trigger ();    // the "start moving" trigger
		qc::plat2_spawn_inside_trigger (self);
		// self.plat2Called = 0;
		self.set (&qfields::plat2Called, 0.0f);
		// self.plat2LastMove = 0;
		self.set (&qfields::plat2LastMove, 0.0f);
		// self.plat2GoTo = 0;
		self.set (&qfields::plat2GoTo, 0.0f);
		// self.plat2GoTime = 0;
		self.set (&qfields::plat2GoTime, 0.0f);
		// self.blocked = plat2_crush;
		self.set (&qfields::blocked, G->plat2_crush);
		// if(!self.delay)
		if (!QI (self->delay))
		{
			// self.delay = 3;
			self.set (&qfields::delay, 3.0f);
		}
		// if(negativeHeight == 1)
		if (negativeHeight == 1.0f)
		{
			// self.state = STATE_BOTTOM;
			self.set (&qfields::state, qk::STATE_BOTTOM);
			// self.spawnflags = PLAT2;
			self.set (&qfields::spawnflags, qk::PLAT2);
			// setorigin(self, self.pos2);
			bi::setorigin (self, self->pos2);
			// else
			// self.spawnflags = self.spawnflags | START_AT_TOP;
		}
		else
		{
			self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::START_AT_TOP));
			// self.state = STATE_TOP;
			self.set (&qfields::state, 0.0f);
			// if(self.targetname != NULLSTR)
		}
		if (QI (QCPP_SNE (self->targetname, I (616))))
		{
			// self.use = plat2_use;
			self.set (&qfields::use, G->plat2_use);
			// self.state = self.state + 10;
			self.set (&qfields::state, self->state + 10.0f);
		}
		// };
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void dn_and_wait_hit_top ()
{
	float* const qg = qcvm->globals;
	qc::dn_and_wait_hit_top (game::self ());
	QCPP_DONEG ();
}
void dn_and_wait_hit_bottom ()
{
	float* const qg = qcvm->globals;
	qc::dn_and_wait_hit_bottom (game::self ());
	QCPP_DONEG ();
}
void dn_and_wait_go_down ()
{
	float* const qg = qcvm->globals;
	qc::dn_and_wait_go_down (game::self ());
	QCPP_DONEG ();
}
void dn_and_wait_go_up ()
{
	float* const qg = qcvm->globals;
	qc::dn_and_wait_go_up (game::self ());
	QCPP_DONEG ();
}
void dn_and_wait_crush ()
{
	float* const qg = qcvm->globals;
	qc::dn_and_wait_crush ();
	QCPP_DONEG ();
}
void dn_and_wait_use ()
{
	float* const qg = qcvm->globals;
	qc::dn_and_wait_use (game::self ());
	QCPP_DONEG ();
}
void toggle_hit_top ()
{
	float* const qg = qcvm->globals;
	qc::toggle_hit_top (game::self ());
	QCPP_DONEG ();
}
void toggle_hit_bottom ()
{
	float* const qg = qcvm->globals;
	qc::toggle_hit_bottom (game::self ());
	QCPP_DONEG ();
}
void toggle_go_down ()
{
	float* const qg = qcvm->globals;
	qc::toggle_go_down (game::self ());
	QCPP_DONEG ();
}
void toggle_go_up ()
{
	float* const qg = qcvm->globals;
	qc::toggle_go_up (game::self ());
	QCPP_DONEG ();
}
void toggle_crush ()
{
	float* const qg = qcvm->globals;
	qc::toggle_crush ();
	QCPP_DONEG ();
}
void toggle_use ()
{
	float* const qg = qcvm->globals;
	qc::toggle_use (game::self ());
	QCPP_DONEG ();
}
void elvtr_stop ()
{
	float* const qg = qcvm->globals;
	qc::elvtr_stop (game::self ());
	QCPP_DONEG ();
}
void elvtr_go ()
{
	float* const qg = qcvm->globals;
	qc::elvtr_go (game::self ());
	QCPP_DONEG ();
}
void elvtr_crush ()
{
	float* const qg = qcvm->globals;
	qc::elvtr_crush (game::self ());
	QCPP_DONEG ();
}
void elvtr_use ()
{
	float* const qg = qcvm->globals;
	qc::elvtr_use (game::self ());
	QCPP_DONEG ();
}
void plat2_spawn_inside_trigger ()
{
	float* const qg = qcvm->globals;
	qc::plat2_spawn_inside_trigger (game::self ());
	QCPP_DONEG ();
}
void plat2_hit_top ()
{
	float* const qg = qcvm->globals;
	qc::plat2_hit_top (game::self ());
	QCPP_DONEG ();
}
void plat2_hit_bottom ()
{
	float* const qg = qcvm->globals;
	qc::plat2_hit_bottom (game::self ());
	QCPP_DONEG ();
}
void plat2_go_down ()
{
	float* const qg = qcvm->globals;
	qc::plat2_go_down (game::self ());
	QCPP_DONEG ();
}
void plat2_go_up ()
{
	float* const qg = qcvm->globals;
	qc::plat2_go_up (game::self ());
	QCPP_DONEG ();
}
void plat2_use ()
{
	float* const qg = qcvm->globals;
	qc::plat2_use (game::self ());
	QCPP_DONEG ();
}
void plat2_center_touch ()
{
	float* const qg = qcvm->globals;
	qc::plat2_center_touch ();
	QCPP_DONEG ();
}
void plat2_crush ()
{
	float* const qg = qcvm->globals;
	qc::plat2_crush ();
	QCPP_DONEG ();
}
void func_new_plat ()
{
	float* const qg = qcvm->globals;
	qc::func_new_plat (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
