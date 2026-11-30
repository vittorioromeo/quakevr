// rogue_newplats.cpp -- the game code of QuakeC's rogue_newplats.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/rogue.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int state = 529;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int elevatorOnFloor = 2796;
constexpr int elevatorLastUse = 2795;
constexpr int elevatorDestination = 2798;
constexpr int elevatorDestination_z = 2800;
constexpr int elevatorToFloor = 2797;
constexpr int touch = 42;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int enemy = 75;
constexpr int plat2LastMove = 2802;
constexpr int plat2Called = 2801;
constexpr int use = 43;
constexpr int plat2GoTo = 2804;
constexpr int plat2GoTime = 2803;
constexpr int t_length = 500;
constexpr int t_width = 501;
constexpr int sounds = 100;
constexpr int noise = 101;
constexpr int noise1 = 102;
constexpr int mangle = 497;
constexpr int angles = 19;
constexpr int classname = 28;
constexpr int speed = 470;
constexpr int pos1 = 530;
constexpr int pos2 = 533;
constexpr int height = 536;
constexpr int pos2_z = 535;
constexpr int blocked = 45;
constexpr int health = 48;
constexpr int pos1_z = 532;
constexpr int delay = 512;
constexpr int spawnflags = 89;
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
} // namespace

namespace qc
{

// rogue_newplats.qc:21
void dn_and_wait_hit_top ()
{
	QCPP_ENTERF(7940, 6);
	// sound(self, CHAN_VOICE, self.noise1, 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), 1.0f, G->TRUE_);
	// self.state = STATE_TOP;
	QSETF(G->self, fld::state, 387610, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_newplats.qc:27
void dn_and_wait_hit_bottom ()
{
	QCPP_ENTERF(7941, 6);
	int t0;
	// sound(self, CHAN_VOICE, self.noise1, 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), 1.0f, G->TRUE_);
	// self.state = STATE_BOTTOM;
	QSETF(G->self, fld::state, 387619, G->TRUE_);
	// self.think = dn_and_wait_go_up;
	QSETI(G->self, fld::think, 387621, G->dn_and_wait_go_up);
	// self.nextthink = self.ltime + self.health;
	t0 = QI(E(G->self)->ltime + E(G->self)->health);
	QSETF(G->self, fld::nextthink, 387626, QF(t0));
	// };
	QCPP_LEAVE(); return;
}

// rogue_newplats.qc:35
void dn_and_wait_go_down ()
{
	QCPP_ENTERF(7942, 6);
	// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	// self.state = STATE_DOWN;
	QSETF(G->self, fld::state, 387635, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// SUB_CalcMove (self.pos2, self.speed, dn_and_wait_hit_bottom);
	qc::SUB_CalcMove(E(G->self)->pos2, E(G->self)->speed, G->dn_and_wait_hit_bottom);
	// };
	QCPP_LEAVE(); return;
}

// rogue_newplats.qc:42
void dn_and_wait_go_up ()
{
	QCPP_ENTERF(7943, 6);
	// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	// self.state = STATE_UP;
	QSETF(G->self, fld::state, 387648, G->VR_ATT_DAGGER_);
	// SUB_CalcMove (self.pos1, self.speed, dn_and_wait_hit_top);
	qc::SUB_CalcMove(E(G->self)->pos1, E(G->self)->speed, G->dn_and_wait_hit_top);
	// };
	QCPP_LEAVE(); return;
}

// rogue_newplats.qc:49
void dn_and_wait_crush ()
{
	QCPP_ENTERF(7944, 2);
	// VR_Shaft_Blocked(other); // QVR: a monster in the way walks out of the shaft (vr_ai_props.qc); the bounce is Rogue's
	qc::VR_Shaft_Blocked(G->other);
	// T_Damage(other, self, self, 1);
	qc::T_Damage(G->other, G->self, G->self, 1.0f);
	// if(self.state == STATE_UP)
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		// dn_and_wait_go_down ();
		qc::dn_and_wait_go_down();
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.state == STATE_DOWN)
	if (E(G->self)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// dn_and_wait_go_up ();
		qc::dn_and_wait_go_up();
		// };
		QCPP_LEAVE(); return;
	}
	// objerror ("plat_new_crush: bad self.state\n");
	QBUILTIN(qb::objerror, QSTR(62444, "plat_new_crush: bad self.state\n"));
	// };
	QCPP_LEAVE(); return;
}

// rogue_newplats.qc:62
void dn_and_wait_use ()
{
	QCPP_ENTERF(7945, 3);
	// if(self.state != STATE_TOP)
	if (E(G->self)->state != G->cVR_OffHand)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// dn_and_wait_go_down ();
	qc::dn_and_wait_go_down();
	// };
	QCPP_LEAVE(); return;
}

// rogue_newplats.qc:78
void toggle_hit_top ()
{
	QCPP_ENTERF(7946, 6);
	// sound(self, CHAN_VOICE, self.noise1, 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), 1.0f, G->TRUE_);
	// self.state = STATE_TOP;
	QSETF(G->self, fld::state, 387687, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_newplats.qc:84
void toggle_hit_bottom ()
{
	QCPP_ENTERF(7947, 6);
	// sound(self, CHAN_VOICE, self.noise1, 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), 1.0f, G->TRUE_);
	// self.state = STATE_BOTTOM;
	QSETF(G->self, fld::state, 387696, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// rogue_newplats.qc:90
void toggle_go_down ()
{
	QCPP_ENTERF(7948, 6);
	// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	// self.state = STATE_DOWN;
	QSETF(G->self, fld::state, 387705, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// SUB_CalcMove (self.pos2, self.speed, toggle_hit_bottom);
	qc::SUB_CalcMove(E(G->self)->pos2, E(G->self)->speed, G->toggle_hit_bottom);
	// };
	QCPP_LEAVE(); return;
}

// rogue_newplats.qc:97
void toggle_go_up ()
{
	QCPP_ENTERF(7949, 6);
	// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	// self.state = STATE_UP;
	QSETF(G->self, fld::state, 387718, G->VR_ATT_DAGGER_);
	// SUB_CalcMove (self.pos1, self.speed, toggle_hit_top);
	qc::SUB_CalcMove(E(G->self)->pos1, E(G->self)->speed, G->toggle_hit_top);
	// };
	QCPP_LEAVE(); return;
}

// rogue_newplats.qc:104
void toggle_crush ()
{
	QCPP_ENTERF(7950, 2);
	// VR_Shaft_Blocked(other); // QVR: a monster in the way walks out of the shaft (vr_ai_props.qc); the bounce is Rogue's
	qc::VR_Shaft_Blocked(G->other);
	// T_Damage(other, self, self, 1);
	qc::T_Damage(G->other, G->self, G->self, 1.0f);
	// if(self.state == STATE_UP)
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		// toggle_go_down ();
		qc::toggle_go_down();
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.state == STATE_DOWN)
	if (E(G->self)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// toggle_go_up ();
		qc::toggle_go_up();
		// };
		QCPP_LEAVE(); return;
	}
	// objerror ("plat_new_crush: bad self.state\n");
	QBUILTIN(qb::objerror, QSTR(62444, "plat_new_crush: bad self.state\n"));
	// };
	QCPP_LEAVE(); return;
}

// rogue_newplats.qc:117
void toggle_use ()
{
	QCPP_ENTERF(7951, 3);
	// if(self.state == STATE_TOP)
	if (E(G->self)->state == G->cVR_OffHand)
	{
		// toggle_go_down ();
		qc::toggle_go_down();
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.state == STATE_BOTTOM)
	if (E(G->self)->state == G->TRUE_)
	{
		// toggle_go_up ();
		qc::toggle_go_up();
	}
	// };
	QCPP_LEAVE(); return;
}

// rogue_newplats.qc:131
void elvtr_stop ()
{
	QCPP_ENTERF(7952, 9);
	// self.elevatorOnFloor = self.elevatorToFloor;
	QSETF(G->self, fld::elevatorOnFloor, 387756, E(G->self)->elevatorToFloor);
	// sound(self, CHAN_VOICE, self.noise1, 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), 1.0f, G->TRUE_);
	// self.state = STATE_BOTTOM;
	QSETF(G->self, fld::state, 387764, G->TRUE_);
	// self.elevatorLastUse = time;
	QSETF(G->self, fld::elevatorLastUse, 387766, G->time);
	// };
	QCPP_LEAVE(); return;
}

// rogue_newplats.qc:139
void elvtr_go ()
{
	QCPP_ENTERF(7953, 16);
	int t0;
	// self.elevatorDestination = self.pos2;
	QSETV3(G->self, fld::elevatorDestination, 387770, E(G->self)->pos2);
	// self.elevatorDestination_z = self.pos2_z +
	// (self.height * self.elevatorToFloor);
	t0 = QI(E(G->self)->pos2.z + (E(G->self)->height * E(G->self)->elevatorToFloor));
	QSETF(G->self, fld::elevatorDestination_z, 387777, QF(t0));
	// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	// self.state = STATE_UP;
	QSETF(G->self, fld::state, 387785, G->VR_ATT_DAGGER_);
	// SUB_CalcMove (self.elevatorDestination, self.speed, elvtr_stop);
	qc::SUB_CalcMove(E(G->self)->elevatorDestination, E(G->self)->speed, G->elvtr_stop);
	// self.elevatorLastUse = time;
	QSETF(G->self, fld::elevatorLastUse, 387791, G->time);
	// };
	QCPP_LEAVE(); return;
}

// rogue_newplats.qc:150
void elvtr_crush ()
{
	QCPP_ENTERF(7954, 2);
	// VR_Shaft_Blocked(other); // QVR: a monster in the way walks out of the shaft (vr_ai_props.qc); the bounce is Rogue's
	qc::VR_Shaft_Blocked(G->other);
	// self.elevatorToFloor = self.elevatorOnFloor;
	QSETF(G->self, fld::elevatorToFloor, 387797, E(G->self)->elevatorOnFloor);
	// elvtr_go ();
	qc::elvtr_go();
	// };
	QCPP_LEAVE(); return;
}

// rogue_newplats.qc:163
void elvtr_use ()
{
	QCPP_ENTERF(7955, 4);
	float t0, elvPos, btnPos;
	// if((self.elevatorLastUse + 2) > time)
	if ((E(G->self)->elevatorLastUse + 2.0f) > G->time)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.elevatorLastUse = time;
	QSETF(G->self, fld::elevatorLastUse, 387806, G->time);
	// if(ELV_BUTN_DIR == 0)
	if (G->ELV_BUTN_DIR_ == 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// elvPos = (self.absmin_z + self.absmax_z) * 0.5;
	elvPos = (E(G->self)->absmin.z + E(G->self)->absmax.z) * 0.5f;
	// btnPos = (other.absmin_z + other.absmax_z) * 0.5;
	btnPos = (E(G->other)->absmin.z + E(G->other)->absmax.z) * 0.5f;
	// if(elvPos > btnPos)
	if (elvPos > btnPos)
	{
		// tempDist = (elvPos - btnPos) / self.height;
		// tempDist = ceil (tempDist);
		t0 = qbi::ceil((elvPos - btnPos) / E(G->self)->height);
		// self.elevatorToFloor = self.elevatorOnFloor - tempDist;
		QSETF(G->self, fld::elevatorToFloor, 387829, E(G->self)->elevatorOnFloor - t0);
		// elvtr_go ();
		qc::elvtr_go();
		// return;
		QCPP_LEAVE(); return;
	}
	// tempDist = btnPos - elvPos;
	t0 = btnPos - elvPos;
	// if(tempDist > self.height)
	if (t0 > E(G->self)->height)
	{
		// tempDist = tempDist / self.height;
		// tempDist = floor (tempDist);
		t0 = qbi::floor(t0 / E(G->self)->height);
		// self.elevatorToFloor = self.elevatorOnFloor + tempDist;
		QSETF(G->self, fld::elevatorToFloor, 387844, E(G->self)->elevatorOnFloor + t0);
		// elvtr_go ();
		qc::elvtr_go();
		// return;
		QCPP_LEAVE(); return;
	}
	// if(ELV_BUTN_DIR == -1)
	if (G->ELV_BUTN_DIR_ == -1.0f)
	{
		// if(self.elevatorOnFloor > 0)
		if (!(E(G->self)->elevatorOnFloor > 0.0f)) goto s387871;
		// self.elevatorToFloor = self.elevatorOnFloor - 1;
		QSETF(G->self, fld::elevatorToFloor, 387855, E(G->self)->elevatorOnFloor - 1.0f);
		// elvtr_go ();
		qc::elvtr_go();
		// };
		QCPP_LEAVE(); return;
	}
	// else if(ELV_BUTN_DIR == 1)
	if (G->ELV_BUTN_DIR_ == 1.0f)
	{
		// if(self.elevatorOnFloor < (self.cnt - 1))
		if (E(G->self)->elevatorOnFloor < (E(G->self)->cnt - 1.0f))
		{
			// self.elevatorToFloor = self.elevatorOnFloor + 1;
			QSETF(G->self, fld::elevatorToFloor, 387868, E(G->self)->elevatorOnFloor + 1.0f);
			// elvtr_go ();
			qc::elvtr_go();
		}
		// };
	}
s387871:
	QCPP_LEAVE(); return;
}

// rogue_newplats.qc:226
void plat2_spawn_inside_trigger ()
{
	QCPP_ENTERF(7956, 1);
	int trigger;
	glm::vec3 tmin, tmax;
	// trigger = spawn();
	trigger = QBUILTINI(qb::spawn);
	// trigger.touch = plat2_center_touch;
	QSETI(trigger, fld::touch, 387874, G->plat2_center_touch);
	// trigger.movetype = MOVETYPE_NONE;
	QSETF(trigger, fld::movetype, 387876, 0.0f);
	// trigger.solid = SOLID_TRIGGER;
	QSETF(trigger, fld::solid, 387878, G->TRUE_);
	// trigger.enemy = self;
	QSETI(trigger, fld::enemy, 387880, G->self);
	// tmin = self.mins + '25 25 0';
	tmin = E(G->self)->mins + glm::vec3(25.0f, 25.0f, 0.0f);
	// tmax = self.maxs - '25 25 -8';
	tmax = E(G->self)->maxs - glm::vec3(25.0f, 25.0f, -8.0f);
	// tmin_z = tmax_z - (self.pos1_z - self.pos2_z + 8);
	tmin.z = tmax.z - ((E(G->self)->pos1.z - E(G->self)->pos2.z) + 8.0f);
	// if(self.spawnflags & PLAT_LOW_TRIGGER)
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// tmax_z = tmin_z + 8;
		tmax.z = tmin.z + 8.0f;
	}
	// if(self.size_x <= 50)
	if (E(G->self)->size.x <= 50.0f)
	{
		// tmin_x = (self.mins_x + self.maxs_x) / 2;
		tmin.x = (E(G->self)->mins.x + E(G->self)->maxs.x) / 2.0f;
		// tmax_x = tmin_x + 1;
		tmax.x = tmin.x + 1.0f;
	}
	// if(self.size_y <= 50)
	if (E(G->self)->size.y <= 50.0f)
	{
		// tmin_y = (self.mins_y + self.maxs_y) / 2;
		tmin.y = (E(G->self)->mins.y + E(G->self)->maxs.y) / 2.0f;
		// tmax_y = tmin_y + 1;
		tmax.y = tmin.y + 1.0f;
	}
	// setsize(trigger, tmin, tmax);
	QBUILTIN(qb::setsize, trigger, tmin, tmax);
	// };
	QCPP_LEAVE(); return;
}

// rogue_newplats.qc:261
void plat2_hit_top ()
{
	QCPP_ENTERF(7957, 6);
	int t0;
	// sound(self, CHAN_VOICE, self.noise1, 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), 1.0f, G->TRUE_);
	// self.state = STATE_TOP;
	QSETF(G->self, fld::state, 387923, 0.0f);
	// self.plat2LastMove = time;
	QSETF(G->self, fld::plat2LastMove, 387925, G->time);
	// if(self.plat2Called == 1)
	if (E(G->self)->plat2Called == 1.0f)
	{
		// self.think = plat2_go_down;
		QSETI(G->self, fld::think, 387930, G->plat2_go_down);
		// self.nextthink = self.ltime + 1.5;
		QSETF(G->self, fld::nextthink, 387934, E(G->self)->ltime + 1.5f);
		// self.plat2Called = 0;
		QSETF(G->self, fld::plat2Called, 387936, 0.0f);
		// self.plat2LastMove = 0; // allow immediate move
		QSETF(G->self, fld::plat2LastMove, 387938, 0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(!(self.spawnflags & START_AT_TOP))
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_)))
	{
		// self.think = plat2_go_down;
		QSETI(G->self, fld::think, 387944, G->plat2_go_down);
		// self.nextthink = self.ltime + self.delay;
		t0 = QI(E(G->self)->ltime + E(G->self)->delay);
		QSETF(G->self, fld::nextthink, 387949, QF(t0));
		// self.plat2Called = 0;
		QSETF(G->self, fld::plat2Called, 387951, 0.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// rogue_newplats.qc:282
void plat2_hit_bottom ()
{
	QCPP_ENTERF(7958, 6);
	int t0;
	// sound(self, CHAN_VOICE, self.noise1, 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), 1.0f, G->TRUE_);
	// self.state = STATE_BOTTOM;
	QSETF(G->self, fld::state, 387960, G->TRUE_);
	// self.plat2LastMove = time;
	QSETF(G->self, fld::plat2LastMove, 387962, G->time);
	// if(self.plat2Called == 1)
	if (E(G->self)->plat2Called == 1.0f)
	{
		// self.think = plat2_go_up;
		QSETI(G->self, fld::think, 387967, G->plat2_go_up);
		// self.nextthink = self.ltime + 1.5;
		QSETF(G->self, fld::nextthink, 387971, E(G->self)->ltime + 1.5f);
		// self.plat2Called = 0;
		QSETF(G->self, fld::plat2Called, 387973, 0.0f);
		// self.plat2LastMove = 0; // allow immediate move
		QSETF(G->self, fld::plat2LastMove, 387975, 0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.spawnflags & START_AT_TOP)
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// self.think = plat2_go_up;
		QSETI(G->self, fld::think, 387982, G->plat2_go_up);
		// self.nextthink = self.ltime + self.delay;
		t0 = QI(E(G->self)->ltime + E(G->self)->delay);
		QSETF(G->self, fld::nextthink, 387987, QF(t0));
		// self.plat2Called = 0;
		QSETF(G->self, fld::plat2Called, 387989, 0.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// rogue_newplats.qc:303
void plat2_go_down ()
{
	QCPP_ENTERF(7959, 6);
	// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	// self.state = STATE_DOWN;
	QSETF(G->self, fld::state, 387998, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// SUB_CalcMove (self.pos2, self.speed, plat2_hit_bottom);
	qc::SUB_CalcMove(E(G->self)->pos2, E(G->self)->speed, G->plat2_hit_bottom);
	// };
	QCPP_LEAVE(); return;
}

// rogue_newplats.qc:310
void plat2_go_up ()
{
	QCPP_ENTERF(7960, 6);
	// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	// self.state = STATE_UP;
	QSETF(G->self, fld::state, 388011, G->VR_ATT_DAGGER_);
	// SUB_CalcMove (self.pos1, self.speed, plat2_hit_top);
	qc::SUB_CalcMove(E(G->self)->pos1, E(G->self)->speed, G->plat2_hit_top);
	// };
	QCPP_LEAVE(); return;
}

// rogue_newplats.qc:317
void plat2_use ()
{
	QCPP_ENTERF(7961, 3);
	// if(self.state > 4)
	if (E(G->self)->state > 4.0f)
	{
		// self.state = self.state - 10;
		QSETF(G->self, fld::state, 388023, E(G->self)->state - 10.0f);
	}
	// self.use = SUB_Null;
	QSETI(G->self, fld::use, 388025, G->SUB_Null);
	// };
	QCPP_LEAVE(); return;
}

// rogue_newplats.qc:325
void plat2_center_touch ()
{
	QCPP_ENTERF(7962, 3);
	float otherState;
	glm::vec3 platPosition;
	// if(other.classname != "player")
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player"))))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(other.health <= 0)
	if (E(G->other)->health <= 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self = self.enemy;
	G->self = E(G->self)->enemy;
	// if((self.plat2LastMove + 2) > time)
	if ((E(G->self)->plat2LastMove + 2.0f) > G->time)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.state > 4)        // disabled.
	if (E(G->self)->state > 4.0f)
	{
		// return;
		QCPP_LEAVE(); return;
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
			QSETF(G->self, fld::plat2GoTo, 388058, 0.0f);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.state > STATE_BOTTOM)        // STATE_UP or STATE_DOWN
	if (E(G->self)->state > G->TRUE_)
	{
		// return;
		QCPP_LEAVE(); return;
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
		QSETF(G->self, fld::plat2Called, 388088, 0.0f);
		// self.plat2GoTime = time + 0.5;
		QSETF(G->self, fld::plat2GoTime, 388091, G->time + 0.5f);
		// else
		// self.plat2GoTime = time + 0.1;
	}
	else
	{
		QSETF(G->self, fld::plat2GoTime, 388095, G->time + 0.100000001f);
		// self.plat2Called = 1;
		QSETF(G->self, fld::plat2Called, 388097, 1.0f);
		// if(self.state == STATE_BOTTOM)
	}
	if (E(G->self)->state == G->TRUE_)
	{
		// self.plat2GoTo = STATE_UP;
		QSETF(G->self, fld::plat2GoTo, 388102, G->VR_ATT_DAGGER_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.state == STATE_TOP)
	if (E(G->self)->state == G->cVR_OffHand)
	{
		// self.plat2GoTo = STATE_DOWN;
		QSETF(G->self, fld::plat2GoTo, 388108, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	// };
	QCPP_LEAVE(); return;
}

// rogue_newplats.qc:395
void plat2_crush ()
{
	QCPP_ENTERF(7963, 2);
	// VR_Shaft_Blocked(other); // QVR: a monster in the way walks out of the shaft (vr_ai_props.qc); the bounce is Rogue's
	qc::VR_Shaft_Blocked(G->other);
	// T_Damage(other, self, self, 1);
	qc::T_Damage(G->other, G->self, G->self, 1.0f);
	// if(self.state == STATE_UP)
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		// plat2_go_down ();
		qc::plat2_go_down();
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.state == STATE_DOWN)
	if (E(G->self)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// plat2_go_up ();
		qc::plat2_go_up();
		// };
		QCPP_LEAVE(); return;
	}
	// objerror ("plat2_crush: bad self.state\n");
	QBUILTIN(qb::objerror, QSTR(62445, "plat2_crush: bad self.state\n"));
	// };
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(7964, 5);
	float negativeHeight, t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/plats/medplat1.wav", "sound/plats/medplat2.wav", "sound/plats/plat1.wav", "sound/plats/plat2.wav"), "Rogue")) { return; 
	t0 = qc::VR_Pack_RequireSpawn(qc::VR_Has4(QSTR(62446, "sound/plats/medplat1.wav"), QSTR(62447, "sound/plats/medplat2.wav"), QSTR(62448, "sound/plats/plat1.wav"), QSTR(62449, "sound/plats/plat2.wav")), QSTR(62305, "Rogue"));
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// negativeHeight = 0;
	negativeHeight = 0.0f;
	// if(!self.t_length)
	if (!QI(E(G->self)->t_length))
	{
		// self.t_length = 80;
		QSETF(G->self, fld::t_length, 388145, 80.0f);
	}
	// if(!self.t_width)
	if (!QI(E(G->self)->t_width))
	{
		// self.t_width = 10;
		QSETF(G->self, fld::t_width, 388149, 10.0f);
	}
	// if(self.sounds == 0)
	if (E(G->self)->sounds == 0.0f)
	{
		// self.sounds = 2;
		QSETF(G->self, fld::sounds, 388154, 2.0f);
	}
	// if(self.sounds == 1)
	if (E(G->self)->sounds == 1.0f)
	{
		// precache_sound("plats/plat1.wav");
		QBUILTIN(qb::precache_sound, QSTR(56761, "plats/plat1.wav"));
		// precache_sound("plats/plat2.wav");
		QBUILTIN(qb::precache_sound, QSTR(56762, "plats/plat2.wav"));
		// self.noise = "plats/plat1.wav";
		QSETI(G->self, fld::noise, 388163, QSTR(56761, "plats/plat1.wav"));
		// self.noise1 = "plats/plat2.wav";
		QSETI(G->self, fld::noise1, 388165, QSTR(56762, "plats/plat2.wav"));
	}
	// if(self.sounds == 2)
	if (E(G->self)->sounds == 2.0f)
	{
		// precache_sound("plats/medplat1.wav");
		QBUILTIN(qb::precache_sound, QSTR(56763, "plats/medplat1.wav"));
		// precache_sound("plats/medplat2.wav");
		QBUILTIN(qb::precache_sound, QSTR(56764, "plats/medplat2.wav"));
		// self.noise = "plats/medplat1.wav";
		QSETI(G->self, fld::noise, 388174, QSTR(56763, "plats/medplat1.wav"));
		// self.noise1 = "plats/medplat2.wav";
		QSETI(G->self, fld::noise1, 388176, QSTR(56764, "plats/medplat2.wav"));
	}
	// self.mangle = self.angles;
	QSETV3(G->self, fld::mangle, 388179, E(G->self)->angles);
	// self.angles = '0 0 0';
	QSETV3(G->self, fld::angles, 388181, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.classname = "plat";
	QSETI(G->self, fld::classname, 388183, QSTR(56292, "plat"));
	// self.solid = SOLID_BSP;
	QSETF(G->self, fld::solid, 388185, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 388187, G->AID_PLASMA_);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// setsize(self, self.mins , self.maxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->mins, E(G->self)->maxs);
	// if(!self.speed)
	if (!QI(E(G->self)->speed))
	{
		// self.speed = 150;
		QSETF(G->self, fld::speed, 388201, 150.0f);
	}
	// self.pos1 = self.origin;
	QSETV3(G->self, fld::pos1, 388204, E(G->self)->origin);
	// self.pos2 = self.origin;
	QSETV3(G->self, fld::pos2, 388207, E(G->self)->origin);
	// if(self.height < 0)
	if (E(G->self)->height < 0.0f)
	{
		// negativeHeight = 1;
		negativeHeight = 1.0f;
		// self.height = 0 - self.height;
		QSETF(G->self, fld::height, 388215, 0.0f - E(G->self)->height);
	}
	// if(self.height)
	if (E(G->self)->height != 0.0f)
	{
		// self.pos2_z = self.origin_z - self.height;
		t0 = E(G->self)->origin.z - E(G->self)->height;
		QSETF(G->self, fld::pos2_z, 388223, t0);
		// else
		// negativeHeight = 1;
	}
	else
	{
		negativeHeight = 1.0f;
		// self.height = self.size_z - 8;
		QSETF(G->self, fld::height, 388229, E(G->self)->size.z - 8.0f);
		// self.pos2_z = self.origin_z - self.height;
		t0 = E(G->self)->origin.z - E(G->self)->height;
		QSETF(G->self, fld::pos2_z, 388234, t0);
		// if(self.spawnflags & DN_N_WAIT)
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.use = dn_and_wait_use;
		QSETI(G->self, fld::use, 388240, G->dn_and_wait_use);
		// self.blocked = dn_and_wait_crush;
		QSETI(G->self, fld::blocked, 388242, G->dn_and_wait_crush);
		// if(negativeHeight == 1)
		if (negativeHeight == 1.0f)
		{
			// self.state = STATE_BOTTOM;
			QSETF(G->self, fld::state, 388246, G->TRUE_);
			// setorigin(self, self.pos2);
			QBUILTIN(qb::setorigin, G->self, E(G->self)->pos2);
			// else
			// self.state = STATE_TOP;
		}
		else
		{
			QSETF(G->self, fld::state, 388252, 0.0f);
			// if(!self.health)
		}
		if (QI(E(G->self)->health)) goto s388376;
		// self.health = 5;
		QSETF(G->self, fld::health, 388256, 5.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.spawnflags & PLT_TOGGLE)
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.use = toggle_use;
		QSETI(G->self, fld::use, 388263, G->toggle_use);
		// self.blocked = toggle_crush;
		QSETI(G->self, fld::blocked, 388265, G->toggle_crush);
		// if(negativeHeight == 1)
		if (negativeHeight == 1.0f)
		{
			// setorigin(self, self.pos2);
			QBUILTIN(qb::setorigin, G->self, E(G->self)->pos2);
			// self.state = STATE_BOTTOM;
			QSETF(G->self, fld::state, 388272, G->TRUE_);
			// else
			goto s388376;
		}
		// self.state = STATE_TOP;
		QSETF(G->self, fld::state, 388275, 0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.spawnflags & ELEVATOR)
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.elevatorOnFloor = 0;
		QSETF(G->self, fld::elevatorOnFloor, 388282, 0.0f);
		// self.elevatorToFloor = 0;
		QSETF(G->self, fld::elevatorToFloor, 388284, 0.0f);
		// self.elevatorLastUse = 0;
		QSETF(G->self, fld::elevatorLastUse, 388286, 0.0f);
		// if(self.spawnflags & START_AT_TOP)
		if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// self.pos1 = self.origin;
			QSETV3(G->self, fld::pos1, 388293, E(G->self)->origin);
			// self.pos2 = self.origin;
			QSETV3(G->self, fld::pos2, 388296, E(G->self)->origin);
			// self.pos2_z = self.origin_z - (self.height * (self.cnt - 1));
			t0 = E(G->self)->origin.z - (E(G->self)->height * (E(G->self)->cnt - 1.0f));
			QSETF(G->self, fld::pos2_z, 388304, t0);
			// self.elevatorOnFloor = self.cnt - 1;
			QSETF(G->self, fld::elevatorOnFloor, 388308, E(G->self)->cnt - 1.0f);
			// else
			// self.pos1 = self.origin;
		}
		else
		{
			QSETV3(G->self, fld::pos1, 388312, E(G->self)->origin);
			// self.pos2 = self.origin;
			QSETV3(G->self, fld::pos2, 388315, E(G->self)->origin);
			// self.pos1_z = self.origin_z + (self.height * (self.cnt - 1));
			t0 = E(G->self)->origin.z + (E(G->self)->height * (E(G->self)->cnt - 1.0f));
			QSETF(G->self, fld::pos1_z, 388323, t0);
			// self.elevatorOnFloor = 0;
			QSETF(G->self, fld::elevatorOnFloor, 388325, 0.0f);
			// self.use = elvtr_use;
		}
		QSETI(G->self, fld::use, 388327, G->elvtr_use);
		// self.blocked = elvtr_crush;
		QSETI(G->self, fld::blocked, 388329, G->elvtr_crush);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.spawnflags & PLAT2)
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// plat2_spawn_inside_trigger ();    // the "start moving" trigger
		qc::plat2_spawn_inside_trigger();
		// self.plat2Called = 0;
		QSETF(G->self, fld::plat2Called, 388337, 0.0f);
		// self.plat2LastMove = 0;
		QSETF(G->self, fld::plat2LastMove, 388339, 0.0f);
		// self.plat2GoTo = 0;
		QSETF(G->self, fld::plat2GoTo, 388341, 0.0f);
		// self.plat2GoTime = 0;
		QSETF(G->self, fld::plat2GoTime, 388343, 0.0f);
		// self.blocked = plat2_crush;
		QSETI(G->self, fld::blocked, 388345, G->plat2_crush);
		// if(!self.delay)
		if (!QI(E(G->self)->delay))
		{
			// self.delay = 3;
			QSETF(G->self, fld::delay, 388349, 3.0f);
		}
		// if(negativeHeight == 1)
		if (negativeHeight == 1.0f)
		{
			// self.state = STATE_BOTTOM;
			QSETF(G->self, fld::state, 388353, G->TRUE_);
			// self.spawnflags = PLAT2;
			QSETF(G->self, fld::spawnflags, 388355, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
			// setorigin(self, self.pos2);
			QBUILTIN(qb::setorigin, G->self, E(G->self)->pos2);
			// else
			// self.spawnflags = self.spawnflags | START_AT_TOP;
		}
		else
		{
			QSETF(G->self, fld::spawnflags, 388363, (float)((int)E(G->self)->spawnflags | (int)G->FL_CLIENT_));
			// self.state = STATE_TOP;
			QSETF(G->self, fld::state, 388365, 0.0f);
			// if(self.targetname != NULLSTR)
		}
		if (QI(QCPP_SNE(E(G->self)->targetname, I(616))))
		{
			// self.use = plat2_use;
			QSETI(G->self, fld::use, 388370, G->plat2_use);
			// self.state = self.state + 10;
			QSETF(G->self, fld::state, 388374, E(G->self)->state + 10.0f);
		}
		// };
	}
s388376:
	QCPP_LEAVE(); return;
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
