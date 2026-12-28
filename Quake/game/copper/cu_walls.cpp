// cu_walls.cpp -- the game code of QuakeC's copper/cu_walls.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_walls.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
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
constexpr int cu_SUB_Null = 21828;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm inhibiting_episodegate {76018}; // "inhibiting episodegate "
constexpr game::StrImm misc_talk_wav {54050}; // "misc/talk.wav"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm player {53483}; // "player"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_walls.qc:28
void cu_bmodel_appear (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_bmodel_appear);
	if (!QI ((float)((int)self->spawnflags & (int)1.0f)))
	{
		self.set (&qfields::solid, qk::SOLID_BSP);
		self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	}
	bi::setorigin (self, self->origin);
	bi::setmodel (self, self->model);
	qc::cu_bmodel_lightstyle (self, 1.0f);
	self.set (&qfields::state, qk::STATE_BOTTOM);
}

// copper/cu_walls.qc:81
void cu_bmodel_vanish (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_bmodel_vanish);
	if (self->solid == qk::SOLID_NOT)
	{
		qc::cu_bmodel_vanish_do (self);
		return;
	}
	self.set (&qfields::cu_buddy, bi::spawn ());
	self->cu_buddy.set (&qfields::owner, self);
	self->cu_buddy.set (&qfields::solid, qk::SOLID_BSP);
	self->cu_buddy.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	bi::setorigin (self->cu_buddy, self->origin);
	bi::setmodel (self->cu_buddy, self->model);
	// this hack notably doesn't work in software
	self->cu_buddy.set (&qfields::alpha, -1.0f);
	self->cu_buddy.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 2.0f));
	self->cu_buddy.set (&qfields::think, game::Fn (fnum::cu_wall_tdrop_think));
	self->cu_buddy.set (&qfields::nextthink, self->ltime + 0.100000001f);
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::nextthink, G->time + 0.200000003f);
	self.set (&qfields::think, game::Fn (fnum::cu_bmodel_vanish_think));
}

// copper/cu_walls.qc:119
void cu_wall_tdrop_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wall_tdrop_think);
	const Ent self = game::self ();
	self->owner.set (&qfields::cu_buddy, G->world);
	qc::cu_SUB_CallAsSelf (game::Fn (fnum::cu_bmodel_vanish_do), self->owner);
	bi::remove (G->self);
}

// copper/cu_walls.qc:126
void cu_bmodel_vanish_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_bmodel_vanish_think);
	if (self->cu_buddy)
	{
		bi::remove (self->cu_buddy);
	}
	qc::cu_bmodel_vanish_do (self);
}

// copper/cu_walls.qc:133
void cu_bmodel_vanish_do (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_bmodel_vanish_do);
	self.set (&qfields::state, qk::STATE_TOP);
	self.set (&qfields::modelindex, 0.0f);
	qc::cu_bmodel_lightstyle (self, 0.0f);
}

// copper/cu_walls.qc:146
void cu_func_wall_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_wall_use);
	if (self->wait == -1.0f)
	{
		qc::cu_func_wall_flip (self);
		self.set (&qfields::use, game::Fn (fnum::cu_SUB_Null));
		return;
	}
	if (self->wait > 0.0f)
	{
		if (self->nextthink <= self->ltime)
		{
			qc::cu_func_wall_flip (self);
		}
		self.set (&qfields::think, game::Fn (fnum::cu_func_wall_flip));
		self.set (&qfields::nextthink, self->ltime + self->wait);
		return;
	}
	qc::cu_func_wall_flip (self);
}

// copper/cu_walls.qc:167
void cu_func_wall_flip (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_wall_flip);
	if (self->noise.id ())
	{
		qc::sound (self, qk::CHAN_BODY, self->noise, 1.0f, qk::ATTN_NORM);
	}
	if ((float)((int)self->spawnflags & (int)qk::cu_SPAWN_WALL_TOGGLEVIS) != 0.0f)
	{
		if (self->state == qk::STATE_TOP)
		{
			qc::cu_bmodel_appear (self);
			return;
		}
		qc::cu_bmodel_vanish (self);
		return;
	}
	self.set (&qfields::frame, 1.0f - self->frame);
}

// copper/cu_walls.qc:187
void cu_wall_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wall_touch);
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		return;
	}
	if (G->time < self->cu_attack_finished)
	{
		return;
	}
	if (QI (QCPP_SNE (self->message, G->cu_string_null)))
	{
		qc::cu_centerprintlocal (G->other, self->message);
		if (QI (QCPP_SNE (self->noise2, G->cu_string_null)))
		{
			qc::sound (G->other, qk::CHAN_VOICE, self->noise2, 1.0f, qk::ATTN_NORM);
		}
		else
		{
			qc::sound (G->other, qk::CHAN_VOICE, qstr::misc_talk_wav, 1.0f, qk::ATTN_NORM);
		}
	}
	self.set (&qfields::cu_attack_finished, G->time + 2.0f);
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
void cu_func_wall (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_wall);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	if (self->noise.id ())
	{
		qc::cu_precache_sound_safe (self->noise);
	}
	if (self->noise2.id ())
	{
		qc::cu_precache_sound_safe (self->noise2);
	}
	qc::cu_precache_model_safe (self, self->model);
	self.set (&qfields::angles, self->mangle);
	self.set (&qfields::use, game::Fn (fnum::cu_func_wall_use));
	if (self->style < 0.0f)
	{
		self.set (&qfields::style, self->style * -1.0f);
		self.set (&qfields::cu_customflags, (float)((int)self->cu_customflags | (int)qk::cu_CFL_INVLIGHT));
	}
	// so it doesn't get pushed by anything
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	if ((float)((int)self->spawnflags & (int)qk::cu_SPAWN_WALL_NONSOLID) != 0.0f)
	{
		self.set (&qfields::solid, qk::SOLID_NOT);
	}
	else
	{
		self.set (&qfields::solid, qk::SOLID_BSP);
	}
	bi::setmodel (self, self->model);
	if (!self->touch)
	{
		self.set (&qfields::touch, game::Fn (fnum::cu_wall_touch));
	}
	if ((float)((int)self->spawnflags & (int)qk::cu_SPAWN_WALL_STARTINVIS) != 0.0f)
	{
		// starting invis implies toggle
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::cu_SPAWN_WALL_TOGGLEVIS));
		qc::cu_bmodel_vanish (self);
		return;
	}
	qc::cu_bmodel_lightstyle (self, 1.0f);
	self.set (&qfields::state, qk::STATE_BOTTOM);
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
void cu_func_wall_point (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_wall_point);
	glm::vec3 v0 = self->angles;
	if (qdot (v0, v0) && qveq (self->mangle, qk::VEC_ORIGIN))
	{
		self.set (&qfields::mangle, self->angles);
	}
	qc::cu_func_wall (self);
}

/*cu:QUAKED func_static (0 .5 .8) ?
Like a func_wall but calls makestatic.  Static entities are always nonsolid.
*/
// copper/cu_walls.qc:316
void cu_func_static (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_static);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	qc::cu_func_wall (self);
	bi::makestatic (self);
}

/*cu:QUAKED func_static_point (0 .5 .8) (-8 -8 -8) (8 8 8)
Like a func_wall but calls makestatic.  Static entities are always nonsolid.

"model"		filename of model to stand in for this entity. can be bsp or mdl.
*/
// copper/cu_walls.qc:333
void cu_func_static_point (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_static_point);
	qc::cu_func_wall_point (self);
	bi::makestatic (self);
}

/*cu:QUAKED func_illusionary (0 .5 .8) ?
A simple entity that looks solid but lets you walk through it. Functionally identical to a func_static.
*/
// copper/cu_walls.qc:345
void cu_func_illusionary (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_illusionary);
	qc::cu_func_static (self);
}

// copper/cu_walls.qc:353
void cu_gate_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_gate_use);
	G->cu_activator = G->self;
	qc::cu_SUB_UseTargetsSilent ();
}

/*cu:QUAKED func_episodegate (0 .5 .8) ? E1 E2 E3 E4 REVERSE NEED_ALL
This bmodel will appear if the episode has already been completed (if player has the matching rune), so players can't reenter it.
If it does spawn, it fires its targets immediately.

Spawnflags
REVERSE		Will spawn & fire targets only if the episode has NOT been completed (if player does not have the matching rune)
NEED_ALL	Must match all sigils/serverflags (default is to match any)
*/
// copper/cu_walls.qc:386
void cu_func_episodegate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_episodegate);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	float cu_runes = (float)((int)(float)((int)self->spawnflags & (int)15.0f) | (int)self->cu_jump_flag);
	float cu_inhibit = 0.0f;
	if ((float)((int)self->spawnflags & (int)32.0f) != 0.0f)
	{
		cu_inhibit = !((float)((int)G->serverflags & (int)cu_runes) == cu_runes);
	}
	else
	{
		cu_inhibit = (float)((int)G->serverflags & (int)cu_runes) == 0.0f;
	}
	if ((float)((int)self->spawnflags & (int)16.0f) != 0.0f)
	{
		cu_inhibit = 1.0f - cu_inhibit;
	}
	if (cu_inhibit != 0.0f)
	{
		qc::cu_dprint3 (qstr::inhibiting_episodegate, game::Str (QI (bi::ftos (cu_runes).bits ())), qstr::nl);
		qc::cu_bmodel_lightstyle (self, 0.0f);
		// can still enter episode
		return;
	}
	qc::cu_bmodel_lightstyle (self, 1.0f);
	self.set (&qfields::style, 0.0f);
	self.set (&qfields::cu_switchshadstyle, 0.0f);
	self.set (&qfields::spawnflags, 0.0f);
	qc::cu_func_wall (self);
	self.set (&qfields::think, game::Fn (fnum::cu_gate_use));
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

/*cu:QUAKED func_bossgate (0 .5 .8) ?
This bmodel does not spawn unless players have all of the episode sigils.
If it does spawn, it fires its targets immediately.
*/
// copper/cu_walls.qc:428
void cu_func_bossgate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_bossgate);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	if ((float)((int)G->serverflags & (int)qk::cu_SVFL_ALLEPISODES) == qk::cu_SVFL_ALLEPISODES)
	{
		qc::cu_bmodel_lightstyle (self, 0.0f);
		// all episodes completed
		return;
	}
	qc::cu_bmodel_lightstyle (self, 1.0f);
	self.set (&qfields::style, 0.0f);
	self.set (&qfields::cu_switchshadstyle, 0.0f);
	self.set (&qfields::spawnflags, 0.0f);
	qc::cu_func_wall (self);
	self.set (&qfields::think, game::Fn (fnum::cu_gate_use));
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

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
