// rogue_newplats.cpp -- the game code of QuakeC's rogue_newplats.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
constexpr int objerror = 10;
constexpr int spawn = 13;
constexpr int setsize = 5;
constexpr int precache_sound = 18;
constexpr int setorigin = 3;
constexpr int setmodel = 4;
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// rogue_newplats.qc:21
void dn_and_wait_hit_top ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dn_and_wait_hit_top, 6);
	const Ent self = game::self ();
	// sound(self, CHAN_VOICE, self.noise1, 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise1.bits ()), 1.0f, G->TRUE_);
	// self.state = STATE_TOP;
	self.set (&qfields::state, 0.0f);
	// };
}

// rogue_newplats.qc:27
void dn_and_wait_hit_bottom ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dn_and_wait_hit_bottom, 6);
	const Ent self = game::self ();
	int t0;
	// sound(self, CHAN_VOICE, self.noise1, 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise1.bits ()), 1.0f, G->TRUE_);
	// self.state = STATE_BOTTOM;
	self.set (&qfields::state, G->TRUE_);
	// self.think = dn_and_wait_go_up;
	self.set (&qfields::think, G->dn_and_wait_go_up);
	// self.nextthink = self.ltime + self.health;
	t0 = QI(self->ltime + self->health);
	self.set (&qfields::nextthink, QF(t0));
	// };
}

// rogue_newplats.qc:35
void dn_and_wait_go_down ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dn_and_wait_go_down, 6);
	const Ent self = game::self ();
	// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise.bits ()), 1.0f, G->TRUE_);
	// self.state = STATE_DOWN;
	self.set (&qfields::state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// SUB_CalcMove (self.pos2, self.speed, dn_and_wait_hit_bottom);
	qc::SUB_CalcMove(self->pos2, self->speed, G->dn_and_wait_hit_bottom.num ());
	// };
}

// rogue_newplats.qc:42
void dn_and_wait_go_up ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dn_and_wait_go_up, 6);
	const Ent self = game::self ();
	// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise.bits ()), 1.0f, G->TRUE_);
	// self.state = STATE_UP;
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
	// SUB_CalcMove (self.pos1, self.speed, dn_and_wait_hit_top);
	qc::SUB_CalcMove(self->pos1, self->speed, G->dn_and_wait_hit_top.num ());
	// };
}

// rogue_newplats.qc:49
void dn_and_wait_crush ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dn_and_wait_crush, 2);
	// VR_Shaft_Blocked(other); // QVR: a monster in the way walks out of the shaft (vr_ai_props.qc); the bounce is Rogue's
	qc::VR_Shaft_Blocked(G->other.ofs ());
	// T_Damage(other, self, self, 1);
	qc::T_Damage(G->other.ofs (), G->self.ofs (), G->self.ofs (), 1.0f);
	// if(self.state == STATE_UP)
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		// dn_and_wait_go_down ();
		qc::dn_and_wait_go_down();
		// };
		return;
	}
	// else if(self.state == STATE_DOWN)
	if (E(G->self)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// dn_and_wait_go_up ();
		qc::dn_and_wait_go_up();
		// };
		return;
	}
	// objerror ("plat_new_crush: bad self.state\n");
	QBUILTIN(qb::objerror, QSTR(62444, "plat_new_crush: bad self.state\n"));
	// };
}

// rogue_newplats.qc:62
void dn_and_wait_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dn_and_wait_use, 3);
	const Ent self = game::self ();
	// if(self.state != STATE_TOP)
	if (self->state != G->cVR_OffHand)
	{
		// return;
		return;
	}
	// dn_and_wait_go_down ();
	qc::dn_and_wait_go_down();
	// };
}

// rogue_newplats.qc:78
void toggle_hit_top ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::toggle_hit_top, 6);
	const Ent self = game::self ();
	// sound(self, CHAN_VOICE, self.noise1, 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise1.bits ()), 1.0f, G->TRUE_);
	// self.state = STATE_TOP;
	self.set (&qfields::state, 0.0f);
	// };
}

// rogue_newplats.qc:84
void toggle_hit_bottom ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::toggle_hit_bottom, 6);
	const Ent self = game::self ();
	// sound(self, CHAN_VOICE, self.noise1, 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise1.bits ()), 1.0f, G->TRUE_);
	// self.state = STATE_BOTTOM;
	self.set (&qfields::state, G->TRUE_);
	// };
}

// rogue_newplats.qc:90
void toggle_go_down ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::toggle_go_down, 6);
	const Ent self = game::self ();
	// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise.bits ()), 1.0f, G->TRUE_);
	// self.state = STATE_DOWN;
	self.set (&qfields::state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// SUB_CalcMove (self.pos2, self.speed, toggle_hit_bottom);
	qc::SUB_CalcMove(self->pos2, self->speed, G->toggle_hit_bottom.num ());
	// };
}

// rogue_newplats.qc:97
void toggle_go_up ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::toggle_go_up, 6);
	const Ent self = game::self ();
	// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise.bits ()), 1.0f, G->TRUE_);
	// self.state = STATE_UP;
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
	// SUB_CalcMove (self.pos1, self.speed, toggle_hit_top);
	qc::SUB_CalcMove(self->pos1, self->speed, G->toggle_hit_top.num ());
	// };
}

// rogue_newplats.qc:104
void toggle_crush ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::toggle_crush, 2);
	// VR_Shaft_Blocked(other); // QVR: a monster in the way walks out of the shaft (vr_ai_props.qc); the bounce is Rogue's
	qc::VR_Shaft_Blocked(G->other.ofs ());
	// T_Damage(other, self, self, 1);
	qc::T_Damage(G->other.ofs (), G->self.ofs (), G->self.ofs (), 1.0f);
	// if(self.state == STATE_UP)
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		// toggle_go_down ();
		qc::toggle_go_down();
		// };
		return;
	}
	// else if(self.state == STATE_DOWN)
	if (E(G->self)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// toggle_go_up ();
		qc::toggle_go_up();
		// };
		return;
	}
	// objerror ("plat_new_crush: bad self.state\n");
	QBUILTIN(qb::objerror, QSTR(62444, "plat_new_crush: bad self.state\n"));
	// };
}

// rogue_newplats.qc:117
void toggle_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::toggle_use, 3);
	const Ent self = game::self ();
	// if(self.state == STATE_TOP)
	if (self->state == G->cVR_OffHand)
	{
		// toggle_go_down ();
		qc::toggle_go_down();
		// };
		return;
	}
	// else if(self.state == STATE_BOTTOM)
	if (self->state == G->TRUE_)
	{
		// toggle_go_up ();
		qc::toggle_go_up();
	}
	// };
}

// rogue_newplats.qc:131
void elvtr_stop ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::elvtr_stop, 9);
	const Ent self = game::self ();
	// self.elevatorOnFloor = self.elevatorToFloor;
	self.set (&qfields::elevatorOnFloor, self->elevatorToFloor);
	// sound(self, CHAN_VOICE, self.noise1, 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise1.bits ()), 1.0f, G->TRUE_);
	// self.state = STATE_BOTTOM;
	self.set (&qfields::state, G->TRUE_);
	// self.elevatorLastUse = time;
	self.set (&qfields::elevatorLastUse, G->time);
	// };
}

// rogue_newplats.qc:139
void elvtr_go ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::elvtr_go, 16);
	const Ent self = game::self ();
	int t0;
	// self.elevatorDestination = self.pos2;
	self.set (&qfields::elevatorDestination, self->pos2);
	// self.elevatorDestination_z = self.pos2_z +
	// (self.height * self.elevatorToFloor);
	t0 = QI(self->pos2.z + (self->height * self->elevatorToFloor));
	QSETF(G->self, fld::elevatorDestination_z, 387777, QF(t0));
	// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise.bits ()), 1.0f, G->TRUE_);
	// self.state = STATE_UP;
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
	// SUB_CalcMove (self.elevatorDestination, self.speed, elvtr_stop);
	qc::SUB_CalcMove(self->elevatorDestination, self->speed, G->elvtr_stop.num ());
	// self.elevatorLastUse = time;
	self.set (&qfields::elevatorLastUse, G->time);
	// };
}

// rogue_newplats.qc:150
void elvtr_crush ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::elvtr_crush, 2);
	const Ent self = game::self ();
	// VR_Shaft_Blocked(other); // QVR: a monster in the way walks out of the shaft (vr_ai_props.qc); the bounce is Rogue's
	qc::VR_Shaft_Blocked(G->other.ofs ());
	// self.elevatorToFloor = self.elevatorOnFloor;
	self.set (&qfields::elevatorToFloor, self->elevatorOnFloor);
	// elvtr_go ();
	qc::elvtr_go();
	// };
}

// rogue_newplats.qc:163
void elvtr_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::elvtr_use, 4);
	const Ent self = game::self ();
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
	btnPos = (E(G->other)->absmin.z + E(G->other)->absmax.z) * 0.5f;
	// if(elvPos > btnPos)
	if (elvPos > btnPos)
	{
		// tempDist = (elvPos - btnPos) / self.height;
		// tempDist = ceil (tempDist);
		t0 = qbi::ceil((elvPos - btnPos) / self->height);
		// self.elevatorToFloor = self.elevatorOnFloor - tempDist;
		self.set (&qfields::elevatorToFloor, self->elevatorOnFloor - t0);
		// elvtr_go ();
		qc::elvtr_go();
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
		t0 = qbi::floor(t0 / self->height);
		// self.elevatorToFloor = self.elevatorOnFloor + tempDist;
		self.set (&qfields::elevatorToFloor, self->elevatorOnFloor + t0);
		// elvtr_go ();
		qc::elvtr_go();
		// return;
		return;
	}
	// if(ELV_BUTN_DIR == -1)
	if (G->ELV_BUTN_DIR_ == -1.0f)
	{
		// if(self.elevatorOnFloor > 0)
		if (!(self->elevatorOnFloor > 0.0f)) goto s387871;
		// self.elevatorToFloor = self.elevatorOnFloor - 1;
		self.set (&qfields::elevatorToFloor, self->elevatorOnFloor - 1.0f);
		// elvtr_go ();
		qc::elvtr_go();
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
			qc::elvtr_go();
		}
		// };
	}
s387871:
}

// rogue_newplats.qc:226
void plat2_spawn_inside_trigger ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::plat2_spawn_inside_trigger, 1);
	const Ent self = game::self ();
	int trigger;
	glm::vec3 tmin, tmax;
	// trigger = spawn();
	trigger = QBUILTINI(qb::spawn);
	// trigger.touch = plat2_center_touch;
	Ent (trigger).set (&qfields::touch, G->plat2_center_touch);
	// trigger.movetype = MOVETYPE_NONE;
	Ent (trigger).set (&qfields::movetype, 0.0f);
	// trigger.solid = SOLID_TRIGGER;
	Ent (trigger).set (&qfields::solid, G->TRUE_);
	// trigger.enemy = self;
	Ent (trigger).set (&qfields::enemy, G->self);
	// tmin = self.mins + '25 25 0';
	tmin = self->mins + glm::vec3(25.0f, 25.0f, 0.0f);
	// tmax = self.maxs - '25 25 -8';
	tmax = self->maxs - glm::vec3(25.0f, 25.0f, -8.0f);
	// tmin_z = tmax_z - (self.pos1_z - self.pos2_z + 8);
	tmin.z = tmax.z - ((self->pos1.z - self->pos2.z) + 8.0f);
	// if(self.spawnflags & PLAT_LOW_TRIGGER)
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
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
	QBUILTIN(qb::setsize, trigger, tmin, tmax);
	// };
}

// rogue_newplats.qc:261
void plat2_hit_top ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::plat2_hit_top, 6);
	const Ent self = game::self ();
	int t0;
	// sound(self, CHAN_VOICE, self.noise1, 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise1.bits ()), 1.0f, G->TRUE_);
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
	if (!QI((float)((int)self->spawnflags & (int)G->FL_CLIENT_)))
	{
		// self.think = plat2_go_down;
		self.set (&qfields::think, G->plat2_go_down);
		// self.nextthink = self.ltime + self.delay;
		t0 = QI(self->ltime + self->delay);
		self.set (&qfields::nextthink, QF(t0));
		// self.plat2Called = 0;
		self.set (&qfields::plat2Called, 0.0f);
	}
	// };
}

// rogue_newplats.qc:282
void plat2_hit_bottom ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::plat2_hit_bottom, 6);
	const Ent self = game::self ();
	int t0;
	// sound(self, CHAN_VOICE, self.noise1, 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise1.bits ()), 1.0f, G->TRUE_);
	// self.state = STATE_BOTTOM;
	self.set (&qfields::state, G->TRUE_);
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
	if ((float)((int)self->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// self.think = plat2_go_up;
		self.set (&qfields::think, G->plat2_go_up);
		// self.nextthink = self.ltime + self.delay;
		t0 = QI(self->ltime + self->delay);
		self.set (&qfields::nextthink, QF(t0));
		// self.plat2Called = 0;
		self.set (&qfields::plat2Called, 0.0f);
	}
	// };
}

// rogue_newplats.qc:303
void plat2_go_down ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::plat2_go_down, 6);
	const Ent self = game::self ();
	// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise.bits ()), 1.0f, G->TRUE_);
	// self.state = STATE_DOWN;
	self.set (&qfields::state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// SUB_CalcMove (self.pos2, self.speed, plat2_hit_bottom);
	qc::SUB_CalcMove(self->pos2, self->speed, G->plat2_hit_bottom.num ());
	// };
}

// rogue_newplats.qc:310
void plat2_go_up ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::plat2_go_up, 6);
	const Ent self = game::self ();
	// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise.bits ()), 1.0f, G->TRUE_);
	// self.state = STATE_UP;
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
	// SUB_CalcMove (self.pos1, self.speed, plat2_hit_top);
	qc::SUB_CalcMove(self->pos1, self->speed, G->plat2_hit_top.num ());
	// };
}

// rogue_newplats.qc:317
void plat2_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::plat2_use, 3);
	const Ent self = game::self ();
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
	const FnFrame frame (fnum::plat2_center_touch, 3);
	float otherState;
	glm::vec3 platPosition;
	// if(other.classname != "player")
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player"))))
	{
		// return;
		return;
	}
	// if(other.health <= 0)
	if (E(G->other)->health <= 0.0f)
	{
		// return;
		return;
	}
	// self = self.enemy;
	G->self = E(G->self)->enemy;
	// if((self.plat2LastMove + 2) > time)
	if ((E(G->self)->plat2LastMove + 2.0f) > G->time)
	{
		// return;
		return;
	}
	// if(self.state > 4)        // disabled.
	if (E(G->self)->state > 4.0f)
	{
		// return;
		return;
	}
	// if(self.plat2GoTo > STATE_BOTTOM)
	if (E(G->self)->plat2GoTo > G->TRUE_)
	{
		// if(self.plat2GoTime < time)
		if (E(G->self)->plat2GoTime < G->time)
		{
			// if(self.plat2GoTo == STATE_UP)
			if (E(G->self)->plat2GoTo == G->VR_ATT_DAGGER_)
			{
				// plat2_go_up();
				qc::plat2_go_up();
				// else
				// plat2_go_down();
			}
			else
			{
				qc::plat2_go_down();
				// self.plat2GoTo = 0;
			}
			game::self ().set (&qfields::plat2GoTo, 0.0f);
		}
		// return;
		return;
	}
	// if(self.state > STATE_BOTTOM)        // STATE_UP or STATE_DOWN
	if (E(G->self)->state > G->TRUE_)
	{
		// return;
		return;
	}
	// platPosition = (self.absmax + self.absmin) * 0.5;
	platPosition = (E(G->self)->absmax + E(G->self)->absmin) * 0.5f;
	// if(self.state == STATE_TOP)
	if (E(G->self)->state == G->cVR_OffHand)
	{
		// otherState = STATE_TOP;
		otherState = G->cVR_OffHand;
		// if(platPosition_z > other.origin_z)
		if (platPosition.z > E(G->other)->origin.z)
		{
			// otherState = STATE_BOTTOM;
			otherState = G->TRUE_;
		}
		// else
		// otherState = STATE_BOTTOM;
	}
	else
	{
		otherState = G->TRUE_;
		// if((other.origin_z - platPosition_z) > self.height)
		if ((E(G->other)->origin.z - platPosition.z) > E(G->self)->height)
		{
			// otherState = STATE_TOP;
			otherState = G->cVR_OffHand;
		}
		// if(self.state == otherState)
	}
	if (E(G->self)->state == otherState)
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
	if (E(G->self)->state == G->TRUE_)
	{
		// self.plat2GoTo = STATE_UP;
		game::self ().set (&qfields::plat2GoTo, G->VR_ATT_DAGGER_);
		// };
		return;
	}
	// else if(self.state == STATE_TOP)
	if (E(G->self)->state == G->cVR_OffHand)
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
	const FnFrame frame (fnum::plat2_crush, 2);
	// VR_Shaft_Blocked(other); // QVR: a monster in the way walks out of the shaft (vr_ai_props.qc); the bounce is Rogue's
	qc::VR_Shaft_Blocked(G->other.ofs ());
	// T_Damage(other, self, self, 1);
	qc::T_Damage(G->other.ofs (), G->self.ofs (), G->self.ofs (), 1.0f);
	// if(self.state == STATE_UP)
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		// plat2_go_down ();
		qc::plat2_go_down();
		// };
		return;
	}
	// else if(self.state == STATE_DOWN)
	if (E(G->self)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// plat2_go_up ();
		qc::plat2_go_up();
		// };
		return;
	}
	// objerror ("plat2_crush: bad self.state\n");
	QBUILTIN(qb::objerror, QSTR(62445, "plat2_crush: bad self.state\n"));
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
void func_new_plat ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_new_plat, 5);
	const Ent self = game::self ();
	float negativeHeight, t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/plats/medplat1.wav", "sound/plats/medplat2.wav", "sound/plats/plat1.wav", "sound/plats/plat2.wav"), "Rogue")) { return; 
	t0 = qc::VR_Pack_RequireSpawn(qc::VR_Has4(QSTR(62446, "sound/plats/medplat1.wav"), QSTR(62447, "sound/plats/medplat2.wav"), QSTR(62448, "sound/plats/plat1.wav"), QSTR(62449, "sound/plats/plat2.wav")), QSTR(62305, "Rogue"));
	if (!QI(t0))
	{
		return;
	}
	// negativeHeight = 0;
	negativeHeight = 0.0f;
	// if(!self.t_length)
	if (!QI(self->t_length))
	{
		// self.t_length = 80;
		self.set (&qfields::t_length, 80.0f);
	}
	// if(!self.t_width)
	if (!QI(self->t_width))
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
		QBUILTIN(qb::precache_sound, QSTR(56761, "plats/plat1.wav"));
		// precache_sound("plats/plat2.wav");
		QBUILTIN(qb::precache_sound, QSTR(56762, "plats/plat2.wav"));
		// self.noise = "plats/plat1.wav";
		self.set (&qfields::noise, game::Str (QSTR(56761, "plats/plat1.wav")));
		// self.noise1 = "plats/plat2.wav";
		self.set (&qfields::noise1, game::Str (QSTR(56762, "plats/plat2.wav")));
	}
	// if(self.sounds == 2)
	if (self->sounds == 2.0f)
	{
		// precache_sound("plats/medplat1.wav");
		QBUILTIN(qb::precache_sound, QSTR(56763, "plats/medplat1.wav"));
		// precache_sound("plats/medplat2.wav");
		QBUILTIN(qb::precache_sound, QSTR(56764, "plats/medplat2.wav"));
		// self.noise = "plats/medplat1.wav";
		self.set (&qfields::noise, game::Str (QSTR(56763, "plats/medplat1.wav")));
		// self.noise1 = "plats/medplat2.wav";
		self.set (&qfields::noise1, game::Str (QSTR(56764, "plats/medplat2.wav")));
	}
	// self.mangle = self.angles;
	self.set (&qfields::mangle, self->angles);
	// self.angles = '0 0 0';
	self.set (&qfields::angles, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.classname = "plat";
	self.set (&qfields::classname, game::Str (QSTR(56292, "plat")));
	// self.solid = SOLID_BSP;
	self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_PUSH;
	self.set (&qfields::movetype, G->AID_PLASMA_);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, self->origin);
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, self->model.bits ());
	// setsize(self, self.mins , self.maxs);
	QBUILTIN(qb::setsize, G->self, self->mins, self->maxs);
	// if(!self.speed)
	if (!QI(self->speed))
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
		QSETF(G->self, fld::pos2_z, 388223, t0);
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
		QSETF(G->self, fld::pos2_z, 388234, t0);
		// if(self.spawnflags & DN_N_WAIT)
	}
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.use = dn_and_wait_use;
		self.set (&qfields::use, G->dn_and_wait_use);
		// self.blocked = dn_and_wait_crush;
		self.set (&qfields::blocked, G->dn_and_wait_crush);
		// if(negativeHeight == 1)
		if (negativeHeight == 1.0f)
		{
			// self.state = STATE_BOTTOM;
			self.set (&qfields::state, G->TRUE_);
			// setorigin(self, self.pos2);
			QBUILTIN(qb::setorigin, G->self, self->pos2);
			// else
			// self.state = STATE_TOP;
		}
		else
		{
			self.set (&qfields::state, 0.0f);
			// if(!self.health)
		}
		if (QI(self->health)) goto s388376;
		// self.health = 5;
		self.set (&qfields::health, 5.0f);
		// };
		return;
	}
	// else if(self.spawnflags & PLT_TOGGLE)
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.use = toggle_use;
		self.set (&qfields::use, G->toggle_use);
		// self.blocked = toggle_crush;
		self.set (&qfields::blocked, G->toggle_crush);
		// if(negativeHeight == 1)
		if (negativeHeight == 1.0f)
		{
			// setorigin(self, self.pos2);
			QBUILTIN(qb::setorigin, G->self, self->pos2);
			// self.state = STATE_BOTTOM;
			self.set (&qfields::state, G->TRUE_);
			// else
			goto s388376;
		}
		// self.state = STATE_TOP;
		self.set (&qfields::state, 0.0f);
		// };
		return;
	}
	// else if(self.spawnflags & ELEVATOR)
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.elevatorOnFloor = 0;
		self.set (&qfields::elevatorOnFloor, 0.0f);
		// self.elevatorToFloor = 0;
		self.set (&qfields::elevatorToFloor, 0.0f);
		// self.elevatorLastUse = 0;
		self.set (&qfields::elevatorLastUse, 0.0f);
		// if(self.spawnflags & START_AT_TOP)
		if ((float)((int)self->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// self.pos1 = self.origin;
			self.set (&qfields::pos1, self->origin);
			// self.pos2 = self.origin;
			self.set (&qfields::pos2, self->origin);
			// self.pos2_z = self.origin_z - (self.height * (self.cnt - 1));
			t0 = self->origin.z - (self->height * (self->cnt - 1.0f));
			QSETF(G->self, fld::pos2_z, 388304, t0);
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
			QSETF(G->self, fld::pos1_z, 388323, t0);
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
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// plat2_spawn_inside_trigger ();    // the "start moving" trigger
		qc::plat2_spawn_inside_trigger();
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
		if (!QI(self->delay))
		{
			// self.delay = 3;
			self.set (&qfields::delay, 3.0f);
		}
		// if(negativeHeight == 1)
		if (negativeHeight == 1.0f)
		{
			// self.state = STATE_BOTTOM;
			self.set (&qfields::state, G->TRUE_);
			// self.spawnflags = PLAT2;
			self.set (&qfields::spawnflags, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
			// setorigin(self, self.pos2);
			QBUILTIN(qb::setorigin, G->self, self->pos2);
			// else
			// self.spawnflags = self.spawnflags | START_AT_TOP;
		}
		else
		{
			self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->FL_CLIENT_));
			// self.state = STATE_TOP;
			self.set (&qfields::state, 0.0f);
			// if(self.targetname != NULLSTR)
		}
		if (QI(QCPP_SNE(self->targetname, I(616))))
		{
			// self.use = plat2_use;
			self.set (&qfields::use, G->plat2_use);
			// self.state = self.state + 10;
			self.set (&qfields::state, self->state + 10.0f);
		}
		// };
	}
s388376:
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void dn_and_wait_hit_top ()
{
	float *const qg = qcvm->globals;
	qc::dn_and_wait_hit_top ();
	QCPP_DONEG();
}
void dn_and_wait_hit_bottom ()
{
	float *const qg = qcvm->globals;
	qc::dn_and_wait_hit_bottom ();
	QCPP_DONEG();
}
void dn_and_wait_go_down ()
{
	float *const qg = qcvm->globals;
	qc::dn_and_wait_go_down ();
	QCPP_DONEG();
}
void dn_and_wait_go_up ()
{
	float *const qg = qcvm->globals;
	qc::dn_and_wait_go_up ();
	QCPP_DONEG();
}
void dn_and_wait_crush ()
{
	float *const qg = qcvm->globals;
	qc::dn_and_wait_crush ();
	QCPP_DONEG();
}
void dn_and_wait_use ()
{
	float *const qg = qcvm->globals;
	qc::dn_and_wait_use ();
	QCPP_DONEG();
}
void toggle_hit_top ()
{
	float *const qg = qcvm->globals;
	qc::toggle_hit_top ();
	QCPP_DONEG();
}
void toggle_hit_bottom ()
{
	float *const qg = qcvm->globals;
	qc::toggle_hit_bottom ();
	QCPP_DONEG();
}
void toggle_go_down ()
{
	float *const qg = qcvm->globals;
	qc::toggle_go_down ();
	QCPP_DONEG();
}
void toggle_go_up ()
{
	float *const qg = qcvm->globals;
	qc::toggle_go_up ();
	QCPP_DONEG();
}
void toggle_crush ()
{
	float *const qg = qcvm->globals;
	qc::toggle_crush ();
	QCPP_DONEG();
}
void toggle_use ()
{
	float *const qg = qcvm->globals;
	qc::toggle_use ();
	QCPP_DONEG();
}
void elvtr_stop ()
{
	float *const qg = qcvm->globals;
	qc::elvtr_stop ();
	QCPP_DONEG();
}
void elvtr_go ()
{
	float *const qg = qcvm->globals;
	qc::elvtr_go ();
	QCPP_DONEG();
}
void elvtr_crush ()
{
	float *const qg = qcvm->globals;
	qc::elvtr_crush ();
	QCPP_DONEG();
}
void elvtr_use ()
{
	float *const qg = qcvm->globals;
	qc::elvtr_use ();
	QCPP_DONEG();
}
void plat2_spawn_inside_trigger ()
{
	float *const qg = qcvm->globals;
	qc::plat2_spawn_inside_trigger ();
	QCPP_DONEG();
}
void plat2_hit_top ()
{
	float *const qg = qcvm->globals;
	qc::plat2_hit_top ();
	QCPP_DONEG();
}
void plat2_hit_bottom ()
{
	float *const qg = qcvm->globals;
	qc::plat2_hit_bottom ();
	QCPP_DONEG();
}
void plat2_go_down ()
{
	float *const qg = qcvm->globals;
	qc::plat2_go_down ();
	QCPP_DONEG();
}
void plat2_go_up ()
{
	float *const qg = qcvm->globals;
	qc::plat2_go_up ();
	QCPP_DONEG();
}
void plat2_use ()
{
	float *const qg = qcvm->globals;
	qc::plat2_use ();
	QCPP_DONEG();
}
void plat2_center_touch ()
{
	float *const qg = qcvm->globals;
	qc::plat2_center_touch ();
	QCPP_DONEG();
}
void plat2_crush ()
{
	float *const qg = qcvm->globals;
	qc::plat2_crush ();
	QCPP_DONEG();
}
void func_new_plat ()
{
	float *const qg = qcvm->globals;
	qc::func_new_plat ();
	QCPP_DONEG();
}
} // namespace qct
