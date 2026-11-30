// cu_walls.cpp -- the game code of QuakeC's copper/cu_walls.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int state = 529;
constexpr int cu_buddy = 4340;
constexpr int owner = 95;
constexpr int alpha = 662;
constexpr int velocity = 16;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int modelindex = 0;
constexpr int use = 43;
constexpr int frame = 30;
constexpr int cu_attack_finished = 4290;
constexpr int angles = 19;
constexpr int style = 461;
constexpr int cu_customflags = 4335;
constexpr int touch = 42;
constexpr int spawnflags = 89;
constexpr int mangle = 497;
constexpr int cu_switchshadstyle = 4280;
} // namespace fld
namespace qb
{
constexpr int setorigin = 3;
constexpr int setmodel = 4;
constexpr int spawn = 13;
constexpr int remove = 14;
constexpr int makestatic = 47;
constexpr int ftos = 23;
} // namespace qb
} // namespace

namespace qc
{

// copper/cu_walls.qc:28
void cu_bmodel_appear ()
{
	QCPP_ENTERF(22646, 3);
	// if (!(self.spawnflags & 1))
	if (!QI((float)((int)E(G->self)->spawnflags & (int)1.0f)))
	{
		// self.solid = cu_SOLID_BSP;
		QSETF(G->self, fld::solid, 810629, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.movetype = cu_MOVETYPE_PUSH;
		QSETF(G->self, fld::movetype, 810631, G->AID_PLASMA_);
	}
	// setorigin (self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// setmodel (self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// cu_bmodel_lightstyle(self, 1);
	qc::cu_bmodel_lightstyle(G->self, 1.0f);
	// self.state = cu_STATE_BOTTOM;
	QSETF(G->self, fld::state, 810642, G->TRUE_);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_walls.qc:81
void cu_bmodel_vanish ()
{
	QCPP_ENTERF(22647, 3);
	// if (self.solid == cu_SOLID_NOT)
	if (E(G->self)->solid == G->cVR_OffHand)
	{
		// cu_bmodel_vanish_do();
		qc::cu_bmodel_vanish_do();
		// return;
		QCPP_LEAVE(); return;
	}
	// self.cu_buddy = spawn();
	QBUILTIN(qb::spawn);
	QSETI(G->self, fld::cu_buddy, 810651, I(OFS_RETURN));
	// self.cu_buddy.owner = self;
	QSETI(E(G->self)->cu_buddy, fld::owner, 810654, G->self);
	// self.cu_buddy.solid = cu_SOLID_BSP;
	QSETF(E(G->self)->cu_buddy, fld::solid, 810657, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.cu_buddy.movetype = cu_MOVETYPE_PUSH;
	QSETF(E(G->self)->cu_buddy, fld::movetype, 810660, G->AID_PLASMA_);
	// setorigin (self.cu_buddy, self.origin);
	QBUILTIN(qb::setorigin, QF(E(G->self)->cu_buddy), E(G->self)->origin);
	// setmodel (self.cu_buddy, self.model);
	QBUILTIN(qb::setmodel, QF(E(G->self)->cu_buddy), QF(E(G->self)->model));
	// self.cu_buddy.alpha = -1; // this hack notably doesn't work in software
	QSETF(E(G->self)->cu_buddy, fld::alpha, 810669, -1.0f);
	// self.cu_buddy.velocity = '0 0 2';
	QSETV3(E(G->self)->cu_buddy, fld::velocity, 810672, glm::vec3(0.0f, 0.0f, 2.0f));
	// self.cu_buddy.think = cu_wall_tdrop_think;
	QSETI(E(G->self)->cu_buddy, fld::think, 810675, G->cu_wall_tdrop_think);
	// self.cu_buddy.nextthink = self.ltime + 0.1;
	QSETF(E(G->self)->cu_buddy, fld::nextthink, 810680, E(G->self)->ltime + 0.100000001f);
	// self.solid = cu_SOLID_NOT;
	QSETF(G->self, fld::solid, 810682, 0.0f);
	// self.movetype = cu_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 810684, 0.0f);
	// self.nextthink = time + 0.2;
	QSETF(G->self, fld::nextthink, 810687, G->time + 0.200000003f);
	// self.think = cu_bmodel_vanish_think;
	QSETI(G->self, fld::think, 810689, G->cu_bmodel_vanish_think);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_walls.qc:119
void cu_wall_tdrop_think ()
{
	QCPP_ENTERF(22648, 6);
	// self.owner.cu_buddy = world;
	QSETI(E(G->self)->owner, fld::cu_buddy, 810693, G->world);
	// cu_SUB_CallAsSelf(cu_bmodel_vanish_do, self.owner);
	qc::cu_SUB_CallAsSelf(G->cu_bmodel_vanish_do, QI(QF(E(G->self)->owner)));
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_walls.qc:126
void cu_bmodel_vanish_think ()
{
	QCPP_ENTERF(22649, 2);
	// if (self.cu_buddy)
	if (E(G->self)->cu_buddy)
	{
		// remove(self.cu_buddy);
		QBUILTIN(qb::remove, QF(E(G->self)->cu_buddy));
	}
	// cu_bmodel_vanish_do();
	qc::cu_bmodel_vanish_do();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_walls.qc:133
void cu_bmodel_vanish_do ()
{
	QCPP_ENTERF(22650, 7);
	// self.state = cu_STATE_TOP;
	QSETF(G->self, fld::state, 810707, 0.0f);
	// self.modelindex = 0;
	QSETF(G->self, fld::modelindex, 810709, 0.0f);
	// cu_bmodel_lightstyle(self, 0);
	qc::cu_bmodel_lightstyle(G->self, 0.0f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_walls.qc:146
void cu_func_wall_use ()
{
	QCPP_ENTERF(22651, 3);
	float t0;
	// if (self.wait == -1)
	if (E(G->self)->wait == -1.0f)
	{
		// cu_func_wall_flip();
		qc::cu_func_wall_flip();
		// self.use = cu_SUB_Null;
		QSETI(G->self, fld::use, 810719, G->cu_SUB_Null);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.wait > 0)
	if (E(G->self)->wait > 0.0f)
	{
		// if (self.nextthink <= self.ltime)
		if (E(G->self)->nextthink <= E(G->self)->ltime)
		{
			// cu_func_wall_flip();
			qc::cu_func_wall_flip();
		}
		// self.think = cu_func_wall_flip;
		QSETI(G->self, fld::think, 810730, G->cu_func_wall_flip);
		// self.nextthink = self.ltime + self.wait;
		t0 = E(G->self)->ltime + E(G->self)->wait;
		QSETF(G->self, fld::nextthink, 810735, t0);
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_func_wall_flip();
	qc::cu_func_wall_flip();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_walls.qc:167
void cu_func_wall_flip ()
{
	QCPP_ENTERF(22652, 2);
	// if (self.noise) sound(self, cu_CHAN_BODY, self.noise, 1.0, cu_ATTN_NORM);
	if (E(G->self)->noise)
	{
		qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	}
	// if (self.spawnflags & cu_SPAWN_WALL_TOGGLEVIS)
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (self.state == cu_STATE_TOP)
		if (E(G->self)->state == G->cVR_OffHand)
		{
			// cu_bmodel_appear();
			qc::cu_bmodel_appear();
			// return;
			QCPP_LEAVE(); return;
		}
		// cu_bmodel_vanish();
		qc::cu_bmodel_vanish();
		// return;
		QCPP_LEAVE(); return;
	}
	// self.frame = 1 - self.frame;
	QSETF(G->self, fld::frame, 810761, 1.0f - E(G->self)->frame);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_walls.qc:187
void cu_wall_touch ()
{
	QCPP_ENTERF(22653, 3);
	// if (other.classname != "player") return;
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player"))))
	{
		QCPP_LEAVE(); return;
	}
	// if (time < self.cu_attack_finished) return;
	if (G->time < E(G->self)->cu_attack_finished)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.message != cu_string_null)
	if (QI(QCPP_SNE(E(G->self)->message, G->cu_string_null)))
	{
		// cu_centerprintlocal(other, self.message);
		qc::cu_centerprintlocal(G->other, QI(QF(E(G->self)->message)));
		// if (self.noise2 != cu_string_null)
		if (QI(QCPP_SNE(E(G->self)->noise2, G->cu_string_null)))
		{
			// sound (other, cu_CHAN_VOICE, self.noise2, 1, cu_ATTN_NORM);
			qc::sound(G->other, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise2)), 1.0f, G->TRUE_);
			// else
			// sound (other, cu_CHAN_VOICE, "misc/talk.wav", 1, cu_ATTN_NORM);
		}
		else
		{
			qc::sound(G->other, G->VR_ATT_DAGGER_, QSTR(54050, "misc/talk.wav"), 1.0f, G->TRUE_);
			// self.cu_attack_finished = time + 2;
		}
	}
	QSETF(G->self, fld::cu_attack_finished, 810795, G->time + 2.0f);
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED func_wall (0 .5 .8) ? NONSOLID TOGGLE_VIS START_INVIS
This is just a solid wall if not inhibited.  Changes its texture(s) to alternate ones (e.g. basebtn), if targeted.
NOT STATIC.  Use a func_static for inconsequential bmodels.

Flags:
NONSOLID	act as a func_illusionary, but still respond to trigger events
TOGGLE_VIS	change visibility and solidity instead of texture when triggered. starts solid and visible unless START_INVIS is checked.
 
Keys:
"targetname" entity name
"mangle" orientation of the model, values are 'pitch yaw roll', positive pitch is down. not recommended on bmodels.
"noise" sound to play when triggered.
"wait" will always flip its state back again if set - absorbs repeat triggerings like doors while waiting
*/
// copper/cu_walls.qc:241
void cu_func_wall ()
{
	QCPP_ENTERF(22654, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.noise) cu_precache_sound_safe(self.noise);
	if (E(G->self)->noise)
	{
		qc::cu_precache_sound_safe(QI(QF(E(G->self)->noise)));
	}
	// if (self.noise2) cu_precache_sound_safe(self.noise2);
	if (E(G->self)->noise2)
	{
		qc::cu_precache_sound_safe(QI(QF(E(G->self)->noise2)));
	}
	// cu_precache_model_safe(self.model);
	qc::cu_precache_model_safe(QI(QF(E(G->self)->model)));
	// self.angles = self.mangle;
	QSETV3(G->self, fld::angles, 810813, E(G->self)->mangle);
	// self.use = cu_func_wall_use;
	QSETI(G->self, fld::use, 810815, G->cu_func_wall_use);
	// if (self.style < 0)
	if (E(G->self)->style < 0.0f)
	{
		// self.style *= -1;
		QSETF(G->self, fld::style, 810822, E(G->self)->style * -1.0f);
		// self.cu_customflags |= cu_CFL_INVLIGHT;
		QSETF(G->self, fld::cu_customflags, 810826, (float)((int)E(G->self)->cu_customflags | (int)G->TRUE_));
	}
	// self.movetype = cu_MOVETYPE_PUSH; // so it doesn't get pushed by anything
	QSETF(G->self, fld::movetype, 810828, G->AID_PLASMA_);
	// if (self.spawnflags & cu_SPAWN_WALL_NONSOLID)
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.solid = cu_SOLID_NOT;
		QSETF(G->self, fld::solid, 810834, 0.0f);
		// else
		// self.solid = cu_SOLID_BSP;
	}
	else
	{
		QSETF(G->self, fld::solid, 810837, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// setmodel (self, self.model);
	}
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// if (!self.touch) self.touch = cu_wall_touch;
	if (!E(G->self)->touch)
	{
		QSETI(G->self, fld::touch, 810844, G->cu_wall_touch);
	}
	// if (self.spawnflags & cu_SPAWN_WALL_STARTINVIS)
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.spawnflags |= cu_SPAWN_WALL_TOGGLEVIS; // starting invis implies toggle
		QSETF(G->self, fld::spawnflags, 810852, (float)((int)E(G->self)->spawnflags | (int)G->VR_ATT_DAGGER_));
		// cu_bmodel_vanish();
		qc::cu_bmodel_vanish();
		// }
		QCPP_LEAVE(); return;
	}
	// cu_bmodel_lightstyle(self, 1);
	qc::cu_bmodel_lightstyle(G->self, 1.0f);
	// self.state = cu_STATE_BOTTOM;
	QSETF(G->self, fld::state, 810859, G->TRUE_);
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED func_wall_point (0 .5 .8) (-8 -8 -8) (8 8 8) NONSOLID TOGGLE_VIS START_INVIS 
This is just a solid wall if not inhibited.  Changes its texture(s) to alternate ones (e.g. basebtn), if triggered.

Keys:
"model" filename of model to stand in for this entity. can be a bsp or an mdl. mdls will not be solid.
"mangle" orientation of the model, values are 'pitch yaw roll', positive pitch is down
"noise" sound to play when triggered.
"targetname"	entity name
*/
// copper/cu_walls.qc:301
void cu_func_wall_point ()
{
	QCPP_ENTERF(22655, 4);
	float t0;
	glm::vec3 v0;
	bool t1;
	// if (self.angles && self.mangle == cu_VEC_ORIGIN)
	v0 = E(G->self)->angles;
	t0 = qdot(v0, v0);
	t1 = t0 != 0.0f;
	if (t1)
	{
		t1 = qveq(E(G->self)->mangle, G->VEC_ORIGIN_);
	}
	if (t0 && t1)
	{
		// self.mangle = self.angles;
		QSETV3(G->self, fld::mangle, 810871, E(G->self)->angles);
	}
	// cu_func_wall();
	qc::cu_func_wall();
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED func_static (0 .5 .8) ?
Like a func_wall but calls makestatic.  Static entities are always nonsolid.
*/
// copper/cu_walls.qc:316
void cu_func_static ()
{
	QCPP_ENTERF(22656, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// cu_func_wall();
	qc::cu_func_wall();
	// makestatic(self);
	QBUILTIN(qb::makestatic, G->self);
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED func_static_point (0 .5 .8) (-8 -8 -8) (8 8 8)
Like a func_wall but calls makestatic.  Static entities are always nonsolid.

"model"		filename of model to stand in for this entity. can be bsp or mdl.
*/
// copper/cu_walls.qc:333
void cu_func_static_point ()
{
	QCPP_ENTERF(22657, 1);
	// void() cu_func_static_point = { cu_func_wall_point(); makestatic(self); }
	QCPP_CALL(810883, 0, qct::cu_func_wall_point);
	I(OFS_PARM0) = G->self;
	QCPP_BUILTIN(810885, 1, 47); // makestatic
	QCPP_LEAVE(); return;
}

/*cu:QUAKED func_illusionary (0 .5 .8) ?
A simple entity that looks solid but lets you walk through it. Functionally identical to a func_static.
*/
// copper/cu_walls.qc:345
void cu_func_illusionary ()
{
	QCPP_ENTERF(22658, 1);
	// cu_func_static();
	QCPP_CALL(810887, 0, qct::cu_func_static);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_walls.qc:353
void cu_gate_use ()
{
	QCPP_ENTERF(22659, 2);
	// cu_activator = self;
	G->cu_activator = G->self;
	// cu_SUB_UseTargetsSilent();
	QCPP_CALL(810890, 0, qct::cu_SUB_UseTargetsSilent);
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED func_episodegate (0 .5 .8) ? E1 E2 E3 E4 REVERSE NEED_ALL
This bmodel will appear if the episode has already been completed (if player has the matching rune), so players can't reenter it.
If it does spawn, it fires its targets immediately.

Spawnflags
REVERSE		Will spawn & fire targets only if the episode has NOT been completed (if player does not have the matching rune)
NEED_ALL	Must match all sigils/serverflags (default is to match any)
*/
// copper/cu_walls.qc:386
void cu_func_episodegate ()
{
	QCPP_ENTERF(22660, 1);
	float cu_runes, cu_inhibit, t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// float cu_runes = (self.spawnflags & 15) | self.cu_svflags;
	cu_runes = (float)((int)(float)((int)E(G->self)->spawnflags & (int)15.0f) | (int)E(G->self)->cu_jump_flag);
	// float cu_inhibit = cu_FALSE;
	cu_inhibit = 0.0f;
	// if (self.spawnflags & 32)
	if ((float)((int)E(G->self)->spawnflags & (int)32.0f) != 0.0f)
	{
		// cu_inhibit = !((serverflags & cu_runes) == cu_runes);
		cu_inhibit = !((float)((int)G->serverflags & (int)cu_runes) == cu_runes);
		// else
		// cu_inhibit = ((serverflags & cu_runes) == 0);
	}
	else
	{
		cu_inhibit = (float)((int)G->serverflags & (int)cu_runes) == 0.0f;
		// if (self.spawnflags & 16)
	}
	if ((float)((int)E(G->self)->spawnflags & (int)16.0f) != 0.0f)
	{
		// cu_inhibit = cu_TRUE - cu_inhibit;
		cu_inhibit = G->TRUE_ - cu_inhibit;
	}
	// if (cu_inhibit)
	if (cu_inhibit != 0.0f)
	{
		// cu_dprint3("inhibiting episodegate ", ftos(cu_runes), "\n");
		QBUILTIN(qb::ftos, cu_runes);
		qc::cu_dprint3(QSTR(76018, "inhibiting episodegate "), QI(F(OFS_RETURN)), QSTR(53510, "\n"));
		// cu_bmodel_lightstyle(self,0);
		qc::cu_bmodel_lightstyle(G->self, 0.0f);
		// return;   // can still enter episode
		QCPP_LEAVE(); return;
	}
	// cu_bmodel_lightstyle(self,1);
	qc::cu_bmodel_lightstyle(G->self, 1.0f);
	// self.style = 0;
	QSETF(G->self, fld::style, 810931, 0.0f);
	// self.cu_switchshadstyle = 0;
	QSETF(G->self, fld::cu_switchshadstyle, 810933, 0.0f);
	// self.spawnflags = 0;
	QSETF(G->self, fld::spawnflags, 810935, 0.0f);
	// cu_func_wall();
	qc::cu_func_wall();
	// self.think = cu_gate_use;
	QSETI(G->self, fld::think, 810938, G->cu_gate_use);
	// self.nextthink = time + 0.2;
	QSETF(G->self, fld::nextthink, 810941, G->time + 0.200000003f);
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED func_bossgate (0 .5 .8) ?
This bmodel does not spawn unless players have all of the episode sigils.
If it does spawn, it fires its targets immediately.
*/
// copper/cu_walls.qc:428
void cu_func_bossgate ()
{
	QCPP_ENTERF(22661, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if ( (serverflags & cu_SVFL_ALLEPISODES) == cu_SVFL_ALLEPISODES)
	if ((float)((int)G->serverflags & (int)G->VR_GRAB_AMMO_POUCH_) == G->VR_GRAB_AMMO_POUCH_)
	{
		// cu_bmodel_lightstyle(self,0);
		qc::cu_bmodel_lightstyle(G->self, 0.0f);
		// return;  // all episodes completed
		QCPP_LEAVE(); return;
	}
	// cu_bmodel_lightstyle(self,1);
	qc::cu_bmodel_lightstyle(G->self, 1.0f);
	// self.style = 0;
	QSETF(G->self, fld::style, 810958, 0.0f);
	// self.cu_switchshadstyle = 0;
	QSETF(G->self, fld::cu_switchshadstyle, 810960, 0.0f);
	// self.spawnflags = 0;
	QSETF(G->self, fld::spawnflags, 810962, 0.0f);
	// cu_func_wall();
	qc::cu_func_wall();
	// self.think = cu_gate_use;
	QSETI(G->self, fld::think, 810965, G->cu_gate_use);
	// self.nextthink = time + 0.2;
	QSETF(G->self, fld::nextthink, 810968, G->time + 0.200000003f);
	// }
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_bmodel_appear ()
{
	float *const qg = qcvm->globals;
	qc::cu_bmodel_appear ();
	QCPP_DONEG();
}
void cu_bmodel_vanish ()
{
	float *const qg = qcvm->globals;
	qc::cu_bmodel_vanish ();
	QCPP_DONEG();
}
void cu_wall_tdrop_think ()
{
	float *const qg = qcvm->globals;
	qc::cu_wall_tdrop_think ();
	QCPP_DONEG();
}
void cu_bmodel_vanish_think ()
{
	float *const qg = qcvm->globals;
	qc::cu_bmodel_vanish_think ();
	QCPP_DONEG();
}
void cu_bmodel_vanish_do ()
{
	float *const qg = qcvm->globals;
	qc::cu_bmodel_vanish_do ();
	QCPP_DONEG();
}
void cu_func_wall_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_func_wall_use ();
	QCPP_DONEG();
}
void cu_func_wall_flip ()
{
	float *const qg = qcvm->globals;
	qc::cu_func_wall_flip ();
	QCPP_DONEG();
}
void cu_wall_touch ()
{
	float *const qg = qcvm->globals;
	qc::cu_wall_touch ();
	QCPP_DONEG();
}
void cu_func_wall ()
{
	float *const qg = qcvm->globals;
	qc::cu_func_wall ();
	QCPP_DONEG();
}
void cu_func_wall_point ()
{
	float *const qg = qcvm->globals;
	qc::cu_func_wall_point ();
	QCPP_DONEG();
}
void cu_func_static ()
{
	float *const qg = qcvm->globals;
	qc::cu_func_static ();
	QCPP_DONEG();
}
void cu_func_static_point ()
{
	float *const qg = qcvm->globals;
	qc::cu_func_static_point ();
	QCPP_DONEG();
}
void cu_func_illusionary ()
{
	float *const qg = qcvm->globals;
	qc::cu_func_illusionary ();
	QCPP_DONEG();
}
void cu_gate_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_gate_use ();
	QCPP_DONEG();
}
void cu_func_episodegate ()
{
	float *const qg = qcvm->globals;
	qc::cu_func_episodegate ();
	QCPP_DONEG();
}
void cu_func_bossgate ()
{
	float *const qg = qcvm->globals;
	qc::cu_func_bossgate ();
	QCPP_DONEG();
}
} // namespace qct

// The entities documented here whose spawn functions are elsewhere (TrenchBroom: fgdgen.py).
/*cu:QUAKED func_group (0.3 0.6 0.8) ?
groups brushes into a group that may or may not be easier to work with
*/
/*cu:QUAKED func_detail (0.3 0.6 0.8) ?
Apparently this behaves like a detail brush. Doesn't seal against leaks.
*/
/*cu:QUAKED func_detail_wall (0.3 0.6 0.8) ?
Apparently this behaves like a detail brush. Doesn't seal against leaks. Doesn't cut geometry it touches.
*/
/*cu:QUAKED func_detail_illusionary (0.3 0.6 0.8) ?
Apparently this behaves like a detail brush. Doesn't seal against leaks. Doesn't cut geometry it touches. Non-solid.
*/
