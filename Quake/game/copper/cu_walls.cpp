// cu_walls.cpp -- the game code of QuakeC's copper/cu_walls.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_walls.h"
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
constexpr int setorigin = 3;
constexpr int setmodel = 4;
constexpr int spawn = 13;
constexpr int remove = 14;
constexpr int makestatic = 47;
constexpr int ftos = 23;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_bmodel_appear = 22646;
constexpr int cu_bmodel_vanish = 22647;
constexpr int cu_wall_tdrop_think = 22648;
constexpr int cu_bmodel_vanish_think = 22649;
constexpr int cu_bmodel_vanish_do = 22650;
constexpr int cu_func_wall_use = 22651;
constexpr int cu_func_wall_flip = 22652;
constexpr int cu_wall_touch = 22653;
constexpr int cu_func_wall = 22654;
constexpr int cu_func_wall_point = 22655;
constexpr int cu_func_static = 22656;
constexpr int cu_func_static_point = 22657;
constexpr int cu_func_illusionary = 22658;
constexpr int cu_gate_use = 22659;
constexpr int cu_func_episodegate = 22660;
constexpr int cu_func_bossgate = 22661;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// copper/cu_walls.qc:28
void cu_bmodel_appear ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_bmodel_appear, 3);
	const Ent self = game::self ();
	// if (!(self.spawnflags & 1))
	if (!QI((float)((int)self->spawnflags & (int)1.0f)))
	{
		// self.solid = cu_SOLID_BSP;
		self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.movetype = cu_MOVETYPE_PUSH;
		self.set (&qfields::movetype, G->AID_PLASMA_);
	}
	// setorigin (self, self.origin);
	QBUILTIN(qb::setorigin, G->self, self->origin);
	// setmodel (self, self.model);
	QBUILTIN(qb::setmodel, G->self, self->model.bits ());
	// cu_bmodel_lightstyle(self, 1);
	qc::cu_bmodel_lightstyle(G->self.ofs (), 1.0f);
	// self.state = cu_STATE_BOTTOM;
	self.set (&qfields::state, G->TRUE_);
	// }
}

// copper/cu_walls.qc:81
void cu_bmodel_vanish ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_bmodel_vanish, 3);
	const Ent self = game::self ();
	// if (self.solid == cu_SOLID_NOT)
	if (self->solid == G->cVR_OffHand)
	{
		// cu_bmodel_vanish_do();
		qc::cu_bmodel_vanish_do();
		// return;
		return;
	}
	// self.cu_buddy = spawn();
	QBUILTIN(qb::spawn);
	self.set (&qfields::cu_buddy, Ent (I(OFS_RETURN)));
	// self.cu_buddy.owner = self;
	Ent (self->cu_buddy).set (&qfields::owner, G->self);
	// self.cu_buddy.solid = cu_SOLID_BSP;
	Ent (self->cu_buddy).set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.cu_buddy.movetype = cu_MOVETYPE_PUSH;
	Ent (self->cu_buddy).set (&qfields::movetype, G->AID_PLASMA_);
	// setorigin (self.cu_buddy, self.origin);
	QBUILTIN(qb::setorigin, self->cu_buddy.bits (), self->origin);
	// setmodel (self.cu_buddy, self.model);
	QBUILTIN(qb::setmodel, self->cu_buddy.bits (), self->model.bits ());
	// self.cu_buddy.alpha = -1; // this hack notably doesn't work in software
	Ent (self->cu_buddy).set (&qfields::alpha, -1.0f);
	// self.cu_buddy.velocity = '0 0 2';
	Ent (self->cu_buddy).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 2.0f));
	// self.cu_buddy.think = cu_wall_tdrop_think;
	Ent (self->cu_buddy).set (&qfields::think, G->cu_wall_tdrop_think);
	// self.cu_buddy.nextthink = self.ltime + 0.1;
	Ent (self->cu_buddy).set (&qfields::nextthink, self->ltime + 0.100000001f);
	// self.solid = cu_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = cu_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.nextthink = time + 0.2;
	self.set (&qfields::nextthink, G->time + 0.200000003f);
	// self.think = cu_bmodel_vanish_think;
	self.set (&qfields::think, G->cu_bmodel_vanish_think);
	// }
}

// copper/cu_walls.qc:119
void cu_wall_tdrop_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wall_tdrop_think, 6);
	const Ent self = game::self ();
	// self.owner.cu_buddy = world;
	Ent (self->owner).set (&qfields::cu_buddy, G->world);
	// cu_SUB_CallAsSelf(cu_bmodel_vanish_do, self.owner);
	qc::cu_SUB_CallAsSelf(G->cu_bmodel_vanish_do.num (), QI(self->owner.bits ()));
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// }
}

// copper/cu_walls.qc:126
void cu_bmodel_vanish_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_bmodel_vanish_think, 2);
	const Ent self = game::self ();
	// if (self.cu_buddy)
	if (self->cu_buddy)
	{
		// remove(self.cu_buddy);
		QBUILTIN(qb::remove, self->cu_buddy.bits ());
	}
	// cu_bmodel_vanish_do();
	qc::cu_bmodel_vanish_do();
	// }
}

// copper/cu_walls.qc:133
void cu_bmodel_vanish_do ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_bmodel_vanish_do, 7);
	const Ent self = game::self ();
	// self.state = cu_STATE_TOP;
	self.set (&qfields::state, 0.0f);
	// self.modelindex = 0;
	self.set (&qfields::modelindex, 0.0f);
	// cu_bmodel_lightstyle(self, 0);
	qc::cu_bmodel_lightstyle(G->self.ofs (), 0.0f);
	// }
}

// copper/cu_walls.qc:146
void cu_func_wall_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_wall_use, 3);
	const Ent self = game::self ();
	float t0;
	// if (self.wait == -1)
	if (self->wait == -1.0f)
	{
		// cu_func_wall_flip();
		qc::cu_func_wall_flip();
		// self.use = cu_SUB_Null;
		self.set (&qfields::use, G->cu_SUB_Null);
		// return;
		return;
	}
	// if (self.wait > 0)
	if (self->wait > 0.0f)
	{
		// if (self.nextthink <= self.ltime)
		if (self->nextthink <= self->ltime)
		{
			// cu_func_wall_flip();
			qc::cu_func_wall_flip();
		}
		// self.think = cu_func_wall_flip;
		self.set (&qfields::think, G->cu_func_wall_flip);
		// self.nextthink = self.ltime + self.wait;
		t0 = self->ltime + self->wait;
		self.set (&qfields::nextthink, t0);
		// return;
		return;
	}
	// cu_func_wall_flip();
	qc::cu_func_wall_flip();
	// }
}

// copper/cu_walls.qc:167
void cu_func_wall_flip ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_wall_flip, 2);
	const Ent self = game::self ();
	// if (self.noise) sound(self, cu_CHAN_BODY, self.noise, 1.0, cu_ATTN_NORM);
	if (self->noise.id ())
	{
		qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QI(self->noise.bits ()), 1.0f, G->TRUE_);
	}
	// if (self.spawnflags & cu_SPAWN_WALL_TOGGLEVIS)
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (self.state == cu_STATE_TOP)
		if (self->state == G->cVR_OffHand)
		{
			// cu_bmodel_appear();
			qc::cu_bmodel_appear();
			// return;
			return;
		}
		// cu_bmodel_vanish();
		qc::cu_bmodel_vanish();
		// return;
		return;
	}
	// self.frame = 1 - self.frame;
	self.set (&qfields::frame, 1.0f - self->frame);
	// }
}

// copper/cu_walls.qc:187
void cu_wall_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wall_touch, 3);
	const Ent self = game::self ();
	// if (other.classname != "player") return;
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player"))))
	{
		return;
	}
	// if (time < self.cu_attack_finished) return;
	if (G->time < self->cu_attack_finished)
	{
		return;
	}
	// if (self.message != cu_string_null)
	if (QI(QCPP_SNE(self->message, G->cu_string_null)))
	{
		// cu_centerprintlocal(other, self.message);
		qc::cu_centerprintlocal(G->other.ofs (), QI(self->message.bits ()));
		// if (self.noise2 != cu_string_null)
		if (QI(QCPP_SNE(self->noise2, G->cu_string_null)))
		{
			// sound (other, cu_CHAN_VOICE, self.noise2, 1, cu_ATTN_NORM);
			qc::sound(G->other.ofs (), G->VR_ATT_DAGGER_, QI(self->noise2.bits ()), 1.0f, G->TRUE_);
			// else
			// sound (other, cu_CHAN_VOICE, "misc/talk.wav", 1, cu_ATTN_NORM);
		}
		else
		{
			qc::sound(G->other.ofs (), G->VR_ATT_DAGGER_, QSTR(54050, "misc/talk.wav"), 1.0f, G->TRUE_);
			// self.cu_attack_finished = time + 2;
		}
	}
	self.set (&qfields::cu_attack_finished, G->time + 2.0f);
	// }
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_wall, 1);
	const Ent self = game::self ();
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// if (self.noise) cu_precache_sound_safe(self.noise);
	if (self->noise.id ())
	{
		qc::cu_precache_sound_safe(QI(self->noise.bits ()));
	}
	// if (self.noise2) cu_precache_sound_safe(self.noise2);
	if (self->noise2.id ())
	{
		qc::cu_precache_sound_safe(QI(self->noise2.bits ()));
	}
	// cu_precache_model_safe(self.model);
	qc::cu_precache_model_safe(QI(self->model.bits ()));
	// self.angles = self.mangle;
	self.set (&qfields::angles, self->mangle);
	// self.use = cu_func_wall_use;
	self.set (&qfields::use, G->cu_func_wall_use);
	// if (self.style < 0)
	if (self->style < 0.0f)
	{
		// self.style *= -1;
		self.set (&qfields::style, self->style * -1.0f);
		// self.cu_customflags |= cu_CFL_INVLIGHT;
		self.set (&qfields::cu_customflags, (float)((int)self->cu_customflags | (int)G->TRUE_));
	}
	// self.movetype = cu_MOVETYPE_PUSH; // so it doesn't get pushed by anything
	self.set (&qfields::movetype, G->AID_PLASMA_);
	// if (self.spawnflags & cu_SPAWN_WALL_NONSOLID)
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.solid = cu_SOLID_NOT;
		self.set (&qfields::solid, 0.0f);
		// else
		// self.solid = cu_SOLID_BSP;
	}
	else
	{
		self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// setmodel (self, self.model);
	}
	QBUILTIN(qb::setmodel, G->self, self->model.bits ());
	// if (!self.touch) self.touch = cu_wall_touch;
	if (!self->touch)
	{
		self.set (&qfields::touch, G->cu_wall_touch);
	}
	// if (self.spawnflags & cu_SPAWN_WALL_STARTINVIS)
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.spawnflags |= cu_SPAWN_WALL_TOGGLEVIS; // starting invis implies toggle
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->VR_ATT_DAGGER_));
		// cu_bmodel_vanish();
		qc::cu_bmodel_vanish();
		// }
		return;
	}
	// cu_bmodel_lightstyle(self, 1);
	qc::cu_bmodel_lightstyle(G->self.ofs (), 1.0f);
	// self.state = cu_STATE_BOTTOM;
	self.set (&qfields::state, G->TRUE_);
	// }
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_wall_point, 4);
	const Ent self = game::self ();
	float t0;
	glm::vec3 v0;
	bool t1;
	// if (self.angles && self.mangle == cu_VEC_ORIGIN)
	v0 = self->angles;
	t0 = qdot(v0, v0);
	t1 = t0 != 0.0f;
	if (t1)
	{
		t1 = qveq(self->mangle, G->VEC_ORIGIN_);
	}
	if (t0 && t1)
	{
		// self.mangle = self.angles;
		self.set (&qfields::mangle, self->angles);
	}
	// cu_func_wall();
	qc::cu_func_wall();
	// }
}

/*cu:QUAKED func_static (0 .5 .8) ?
Like a func_wall but calls makestatic.  Static entities are always nonsolid.
*/
// copper/cu_walls.qc:316
void cu_func_static ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_static, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// cu_func_wall();
	qc::cu_func_wall();
	// makestatic(self);
	QBUILTIN(qb::makestatic, G->self);
	// }
}

/*cu:QUAKED func_static_point (0 .5 .8) (-8 -8 -8) (8 8 8)
Like a func_wall but calls makestatic.  Static entities are always nonsolid.

"model"		filename of model to stand in for this entity. can be bsp or mdl.
*/
// copper/cu_walls.qc:333
void cu_func_static_point ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_static_point, 1);
	// void() cu_func_static_point = { cu_func_wall_point(); makestatic(self); }
	QCPP_CALL(810883, 0, qct::cu_func_wall_point);
	I(OFS_PARM0) = G->self.ofs ();
	QCPP_BUILTIN(810885, 1, 47); // makestatic
}

/*cu:QUAKED func_illusionary (0 .5 .8) ?
A simple entity that looks solid but lets you walk through it. Functionally identical to a func_static.
*/
// copper/cu_walls.qc:345
void cu_func_illusionary ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_illusionary, 1);
	// cu_func_static();
	QCPP_CALL(810887, 0, qct::cu_func_static);
	// }
}

// copper/cu_walls.qc:353
void cu_gate_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_gate_use, 2);
	// cu_activator = self;
	G->cu_activator = G->self;
	// cu_SUB_UseTargetsSilent();
	QCPP_CALL(810890, 0, qct::cu_SUB_UseTargetsSilent);
	// }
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_episodegate, 1);
	const Ent self = game::self ();
	float cu_runes, cu_inhibit, t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// float cu_runes = (self.spawnflags & 15) | self.cu_svflags;
	cu_runes = (float)((int)(float)((int)self->spawnflags & (int)15.0f) | (int)self->cu_jump_flag);
	// float cu_inhibit = cu_FALSE;
	cu_inhibit = 0.0f;
	// if (self.spawnflags & 32)
	if ((float)((int)self->spawnflags & (int)32.0f) != 0.0f)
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
	if ((float)((int)self->spawnflags & (int)16.0f) != 0.0f)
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
		qc::cu_bmodel_lightstyle(G->self.ofs (), 0.0f);
		// return;   // can still enter episode
		return;
	}
	// cu_bmodel_lightstyle(self,1);
	qc::cu_bmodel_lightstyle(G->self.ofs (), 1.0f);
	// self.style = 0;
	self.set (&qfields::style, 0.0f);
	// self.cu_switchshadstyle = 0;
	self.set (&qfields::cu_switchshadstyle, 0.0f);
	// self.spawnflags = 0;
	self.set (&qfields::spawnflags, 0.0f);
	// cu_func_wall();
	qc::cu_func_wall();
	// self.think = cu_gate_use;
	self.set (&qfields::think, G->cu_gate_use);
	// self.nextthink = time + 0.2;
	self.set (&qfields::nextthink, G->time + 0.200000003f);
	// }
}

/*cu:QUAKED func_bossgate (0 .5 .8) ?
This bmodel does not spawn unless players have all of the episode sigils.
If it does spawn, it fires its targets immediately.
*/
// copper/cu_walls.qc:428
void cu_func_bossgate ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_bossgate, 1);
	const Ent self = game::self ();
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// if ( (serverflags & cu_SVFL_ALLEPISODES) == cu_SVFL_ALLEPISODES)
	if ((float)((int)G->serverflags & (int)G->VR_GRAB_AMMO_POUCH_) == G->VR_GRAB_AMMO_POUCH_)
	{
		// cu_bmodel_lightstyle(self,0);
		qc::cu_bmodel_lightstyle(G->self.ofs (), 0.0f);
		// return;  // all episodes completed
		return;
	}
	// cu_bmodel_lightstyle(self,1);
	qc::cu_bmodel_lightstyle(G->self.ofs (), 1.0f);
	// self.style = 0;
	self.set (&qfields::style, 0.0f);
	// self.cu_switchshadstyle = 0;
	self.set (&qfields::cu_switchshadstyle, 0.0f);
	// self.spawnflags = 0;
	self.set (&qfields::spawnflags, 0.0f);
	// cu_func_wall();
	qc::cu_func_wall();
	// self.think = cu_gate_use;
	self.set (&qfields::think, G->cu_gate_use);
	// self.nextthink = time + 0.2;
	self.set (&qfields::nextthink, G->time + 0.200000003f);
	// }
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
