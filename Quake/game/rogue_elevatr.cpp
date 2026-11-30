// rogue_elevatr.cpp -- the game code of QuakeC's rogue_elevatr.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/rogue.h"
#include "decls/base.h"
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
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int frame = 30;
constexpr int takedamage = 59;
constexpr int enemy = 75;
constexpr int health = 48;
constexpr int noise = 101;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int blocked = 45;
constexpr int use = 43;
constexpr int max_health = 79;
constexpr int th_die = 468;
constexpr int touch = 42;
constexpr int speed = 470;
constexpr int wait = 511;
constexpr int lip = 528;
constexpr int pos1 = 530;
constexpr int pos2 = 533;
} // namespace fld
namespace qb
{
constexpr int precache_sound = 18;
constexpr int setmodel = 4;
} // namespace qb
} // namespace

namespace qc
{

// rogue_elevatr.qc:8
void elvtr_button_wait ()
{
	QCPP_ENTERF(7311, 5);
	float t0;
	// ELV_BUTN_DIR = 0;
	G->ELV_BUTN_DIR_ = 0.0f;
	// if(self.spawnflags & ELVTR_DOWN)
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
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
	QSETF(G->self, fld::state, 381558, 0.0f);
	// self.nextthink = self.ltime + self.wait;
	t0 = E(G->self)->ltime + E(G->self)->wait;
	QSETF(G->self, fld::nextthink, 381563, t0);
	// self.think = elvtr_button_return;
	QSETI(G->self, fld::think, 381565, G->elvtr_button_return);
	// activator = self.enemy;
	G->activator = E(G->self)->enemy;
	// SUB_UseTargets();
	qc::SUB_UseTargets();
	// self.frame = 1;            // use alternate textures
	QSETF(G->self, fld::frame, 381569, 1.0f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_elevatr.qc:24
void elvtr_button_done ()
{
	QCPP_ENTERF(7312, 3);
	// self.state = STATE_BOTTOM;
	QSETF(G->self, fld::state, 381572, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// rogue_elevatr.qc:29
void elvtr_button_return ()
{
	QCPP_ENTERF(7313, 6);
	// self.state = STATE_DOWN;
	QSETF(G->self, fld::state, 381575, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// SUB_CalcMove (self.pos1, self.speed, elvtr_button_done);
	qc::SUB_CalcMove(E(G->self)->pos1, E(G->self)->speed, G->elvtr_button_done);
	// self.frame = 0;            // use normal textures
	QSETF(G->self, fld::frame, 381581, 0.0f);
	// if(self.health)
	if (E(G->self)->health != 0.0f)
	{
		// self.takedamage = DAMAGE_YES;    // can be shot again
		QSETF(G->self, fld::takedamage, 381586, G->TRUE_);
	}
	// };
	QCPP_LEAVE(); return;
}

// rogue_elevatr.qc:39
void elvtr_button_blocked ()
{
	QCPP_ENTERF(7314, 1);
	// };
	QCPP_LEAVE(); return;
}

// rogue_elevatr.qc:44
void elvtr_button_fire ()
{
	QCPP_ENTERF(7315, 3);
	// if(self.state == STATE_UP || self.state == STATE_TOP)
	if (E(G->self)->state == G->VR_ATT_DAGGER_ || E(G->self)->state == G->cVR_OffHand)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	// self.state = STATE_UP;
	QSETF(G->self, fld::state, 381604, G->VR_ATT_DAGGER_);
	// SUB_CalcMove (self.pos2, self.speed, elvtr_button_wait);
	qc::SUB_CalcMove(E(G->self)->pos2, E(G->self)->speed, G->elvtr_button_wait);
	// };
	QCPP_LEAVE(); return;
}

// rogue_elevatr.qc:56
void elvtr_button_use ()
{
	QCPP_ENTERF(7316, 3);
	// self.enemy = activator;
	QSETI(G->self, fld::enemy, 381611, G->activator);
	// elvtr_button_fire ();
	qc::elvtr_button_fire();
	// };
	QCPP_LEAVE(); return;
}

// rogue_elevatr.qc:62
void elvtr_button_touch ()
{
	QCPP_ENTERF(7317, 3);
	// if(other.classname != "player")
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player"))))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.enemy = other;
	QSETI(G->self, fld::enemy, 381619, G->other);
	// elvtr_button_fire ();
	qc::elvtr_button_fire();
	// };
	QCPP_LEAVE(); return;
}

// rogue_elevatr.qc:70
void elvtr_button_killed ()
{
	QCPP_ENTERF(7318, 8);
	// self.enemy = damage_attacker;
	QSETI(G->self, fld::enemy, 381623, G->damage_attacker);
	// self.health = self.max_health;
	QSETF(G->self, fld::health, 381626, E(G->self)->max_health);
	// self.takedamage = DAMAGE_NO;    // wil be reset upon return
	QSETF(G->self, fld::takedamage, 381628, 0.0f);
	// elvtr_button_fire ();
	qc::elvtr_button_fire();
	// };
	QCPP_LEAVE(); return;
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
void func_elvtr_button ()
{
	QCPP_ENTERF(7319, 5);
	float t0;
	glm::vec3 v0, v1;
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/buttons/airbut1.wav", "sound/buttons/switch02.wav", "sound/buttons/switch04.wav", "sound/buttons/switch21.wav"), "Rogue"
	t0 = qc::VR_Pack_RequireSpawn(qc::VR_Has4(QSTR(62374, "sound/buttons/airbut1.wav"), QSTR(62375, "sound/buttons/switch02.wav"), QSTR(62376, "sound/buttons/switch04.wav"), QSTR(62377, "sound/buttons/switch21.wav")), QSTR(62305, "Rogue"));
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(self.sounds == 0)
	if (E(G->self)->sounds == 0.0f)
	{
		// precache_sound("buttons/airbut1.wav");
		QBUILTIN(qb::precache_sound, QSTR(56434, "buttons/airbut1.wav"));
		// self.noise = "buttons/airbut1.wav";
		QSETI(G->self, fld::noise, 381648, QSTR(56434, "buttons/airbut1.wav"));
	}
	// if(self.sounds == 1)
	if (E(G->self)->sounds == 1.0f)
	{
		// precache_sound("buttons/switch21.wav");
		QBUILTIN(qb::precache_sound, QSTR(56435, "buttons/switch21.wav"));
		// self.noise = "buttons/switch21.wav";
		QSETI(G->self, fld::noise, 381655, QSTR(56435, "buttons/switch21.wav"));
	}
	// if(self.sounds == 2)
	if (E(G->self)->sounds == 2.0f)
	{
		// precache_sound("buttons/switch02.wav");
		QBUILTIN(qb::precache_sound, QSTR(56436, "buttons/switch02.wav"));
		// self.noise = "buttons/switch02.wav";
		QSETI(G->self, fld::noise, 381662, QSTR(56436, "buttons/switch02.wav"));
	}
	// if(self.sounds == 3)
	if (E(G->self)->sounds == 3.0f)
	{
		// precache_sound("buttons/switch04.wav");
		QBUILTIN(qb::precache_sound, QSTR(56437, "buttons/switch04.wav"));
		// self.noise = "buttons/switch04.wav";
		QSETI(G->self, fld::noise, 381669, QSTR(56437, "buttons/switch04.wav"));
	}
	// SetMovedir ();
	qc::SetMovedir();
	// self.movetype = MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 381672, G->AID_PLASMA_);
	// self.solid = SOLID_BSP;
	QSETF(G->self, fld::solid, 381674, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// self.blocked = elvtr_button_blocked;
	QSETI(G->self, fld::blocked, 381679, G->elvtr_button_blocked);
	// self.use = elvtr_button_use;
	QSETI(G->self, fld::use, 381681, G->elvtr_button_use);
	// if(self.health)
	if (E(G->self)->health != 0.0f)
	{
		// self.max_health = self.health;
		QSETF(G->self, fld::max_health, 381687, E(G->self)->health);
		// self.th_die = elvtr_button_killed;
		QSETI(G->self, fld::th_die, 381689, G->elvtr_button_killed);
		// self.takedamage = DAMAGE_YES;
		QSETF(G->self, fld::takedamage, 381691, G->TRUE_);
		// else
		// self.touch = elvtr_button_touch;
	}
	else
	{
		QSETI(G->self, fld::touch, 381694, G->elvtr_button_touch);
		// if(!self.speed)
	}
	if (!QI(E(G->self)->speed))
	{
		// self.speed = 40;
		QSETF(G->self, fld::speed, 381698, 40.0f);
	}
	// if(!self.wait)
	if (!QI(E(G->self)->wait))
	{
		// self.wait = 1;
		QSETF(G->self, fld::wait, 381702, 1.0f);
	}
	// if(!self.lip)
	if (!QI(E(G->self)->lip))
	{
		// self.lip = 4;
		QSETF(G->self, fld::lip, 381706, 4.0f);
	}
	// self.state = STATE_BOTTOM;
	QSETF(G->self, fld::state, 381708, G->TRUE_);
	// self.pos1 = self.origin;
	QSETV3(G->self, fld::pos1, 381711, E(G->self)->origin);
	// self.pos2 = self.pos1 + self.movedir*(fabs(self.movedir*self.size) - self.lip);
	v0 = E(G->self)->pos1;
	v1 = E(G->self)->movedir;
	v0 = v0 + (v1 * (qbi::fabs(qdot(E(G->self)->movedir, E(G->self)->size)) - E(G->self)->lip));
	QSETV3(G->self, fld::pos2, 381723, v0);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void elvtr_button_wait ()
{
	float *const qg = qcvm->globals;
	qc::elvtr_button_wait ();
	QCPP_DONEG();
}
void elvtr_button_done ()
{
	float *const qg = qcvm->globals;
	qc::elvtr_button_done ();
	QCPP_DONEG();
}
void elvtr_button_return ()
{
	float *const qg = qcvm->globals;
	qc::elvtr_button_return ();
	QCPP_DONEG();
}
void elvtr_button_blocked ()
{
	float *const qg = qcvm->globals;
	qc::elvtr_button_blocked ();
	QCPP_DONEG();
}
void elvtr_button_fire ()
{
	float *const qg = qcvm->globals;
	qc::elvtr_button_fire ();
	QCPP_DONEG();
}
void elvtr_button_use ()
{
	float *const qg = qcvm->globals;
	qc::elvtr_button_use ();
	QCPP_DONEG();
}
void elvtr_button_touch ()
{
	float *const qg = qcvm->globals;
	qc::elvtr_button_touch ();
	QCPP_DONEG();
}
void elvtr_button_killed ()
{
	float *const qg = qcvm->globals;
	qc::elvtr_button_killed ();
	QCPP_DONEG();
}
void func_elvtr_button ()
{
	float *const qg = qcvm->globals;
	qc::func_elvtr_button ();
	QCPP_DONEG();
}
} // namespace qct
