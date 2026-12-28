// hip_part.cpp -- the game code of QuakeC's hip_part.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/hip.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "gview/hip_part.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int dest1 = 505;
constexpr int dest1_z = 507;
constexpr int dest1_y = 506;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int particlefield_XZ = 7038;
constexpr int particlefield_YZ = 7039;
constexpr int particlefield_XY = 7040;
constexpr int particlefield_touch = 7041;
constexpr int func_particlefield = 7042;
constexpr int blocker_touch = 7043;
constexpr int blocker_use = 7044;
constexpr int func_togglewall = 7045;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm misc_null_wav {54326}; // "misc/null.wav"
constexpr game::StrImm particlefield {62250}; // "particlefield"
constexpr game::StrImm togglewall {62257}; // "togglewall"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// hip_part.qc:12
void particlefield_XZ (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::particlefield_XZ);
	glm::vec3 pos = glm::vec3 (0.0f, 0.0f, 0.0f);
	float t0 = (float)((int)self->spawnflags & (int)qk::USE_COUNT);
	float t9 = t0 != 0.0f;
	if (QI (t9))
	{
		float t90 = qc::counter_GetCount (G->other);
		t9 = t90 != self->cnt;
	}
	if (t0 && t9)
	{
		return;
	}
	self.set (&qfields::ltime, G->time + 0.25f);
	if (QI (QCPP_SNE (self->noise, I (616))))
	{
		qc::sound (self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	}
	if (!QI (bi::checkclient ().bits ()))
	{
		return;
	}
	glm::vec3 start = self->dest1 + self->origin;
	glm::vec3 end = self->dest2 + self->origin;
	pos.y = start.y;
	pos.z = start.z;
	while (frame.turn () && (pos.z <= end.z))
	{
		pos.x = start.x;
		while (frame.turn () && (pos.x <= end.x))
		{
			bi::particle (pos, glm::vec3 (0.0f, 0.0f, 0.0f), self->color, self->count);
			pos.x = pos.x + 16.0f;
		}
		pos.z = pos.z + 16.0f;
	}
}

// hip_part.qc:52
void particlefield_YZ (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::particlefield_YZ);
	glm::vec3 pos = glm::vec3 (0.0f, 0.0f, 0.0f);
	float t0 = (float)((int)self->spawnflags & (int)qk::USE_COUNT);
	float t9 = t0 != 0.0f;
	if (QI (t9))
	{
		float t90 = qc::counter_GetCount (G->other);
		t9 = t90 != self->cnt;
	}
	if (t0 && t9)
	{
		return;
	}
	self.set (&qfields::ltime, G->time + 0.25f);
	if (QI (QCPP_SNE (self->noise, I (616))))
	{
		qc::sound (self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	}
	if (!QI (bi::checkclient ().bits ()))
	{
		return;
	}
	glm::vec3 start = self->dest1 + self->origin;
	glm::vec3 end = self->dest2 + self->origin;
	pos.x = start.x;
	pos.z = start.z;
	while (frame.turn () && (pos.z < end.z))
	{
		pos.y = start.y;
		while (frame.turn () && (pos.y < end.y))
		{
			bi::particle (pos, glm::vec3 (0.0f, 0.0f, 0.0f), self->color, self->count);
			pos.y = pos.y + 16.0f;
		}
		pos.z = pos.z + 16.0f;
	}
}

// hip_part.qc:96
void particlefield_XY (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::particlefield_XY);
	glm::vec3 pos = glm::vec3 (0.0f, 0.0f, 0.0f);
	float t0 = (float)((int)self->spawnflags & (int)qk::USE_COUNT);
	float t9 = t0 != 0.0f;
	if (QI (t9))
	{
		float t90 = qc::counter_GetCount (G->other);
		t9 = t90 != self->cnt;
	}
	if (t0 && t9)
	{
		return;
	}
	self.set (&qfields::ltime, G->time + 0.25f);
	if (QI (QCPP_SNE (self->noise, I (616))))
	{
		qc::sound (self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	}
	if (!QI (bi::checkclient ().bits ()))
	{
		return;
	}
	glm::vec3 start = self->dest1 + self->origin;
	glm::vec3 end = self->dest2 + self->origin;
	pos.x = start.x;
	pos.z = start.z;
	while (frame.turn () && (pos.x < end.x))
	{
		pos.y = start.y;
		while (frame.turn () && (pos.y < end.y))
		{
			bi::particle (pos, glm::vec3 (0.0f, 0.0f, 0.0f), self->color, self->count);
			pos.y = pos.y + 16.0f;
		}
		pos.x = pos.x + 16.0f;
	}
}

// hip_part.qc:137
void particlefield_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::particlefield_touch);
	if (!QI (E (G->self)->dmg))
	{
		return;
	}
	if (G->time > E (G->self)->ltime)
	{
		return;
	}
	if (G->time < E (G->self)->attack_finished)
	{
		return;
	}
	game::self ().set (&qfields::attack_finished, G->time + 0.5f);
	qc::T_Damage (G->other, G->self, G->self, E (G->self)->dmg);
}

/*QUAKED func_particlefield (0 .5 .8) ? USE_COUNT
Creates a brief particle flash roughly the size of the defining
brush each time it is triggered.

USE_COUNT when the activator is a func_counter, the field will only
   activate when count is equal to "cnt".  Same as using a func_oncount
   to trigger.

"cnt" is the count to activate on when USE_COUNT is set.
"color" is the color of the particles.  Default is 192 (yellow).
"count" is the density of the particles.  Default is 2.
"noise" is the sound to play when triggered.  Do not use a looping sound here.
"dmg" is the amount of damage to cause when touched.
*/
// hip_part.qc:166
void func_particlefield (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_particlefield);
	if (!QI (self->color))
	{
		self.set (&qfields::color, 192.0f);
	}
	if (self->count == 0.0f)
	{
		self.set (&qfields::count, 2.0f);
	}
	self.set (&qfields::classname, qstr::particlefield);
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	bi::setmodel (self, self->model);
	self.set (&qfields::model, G->string_null);
	self.set (&qfields::origin, (self->mins + self->maxs) * 0.5f);
	bi::setorigin (self, self->origin);
	self.set (&qfields::dest, (self->maxs - self->mins) - glm::vec3 (16.0f, 16.0f, 16.0f));
	self.set (&qfields::dest1, (self->mins + glm::vec3 (8.0f, 8.0f, 8.0f)) - self->origin);
	self.set (&qfields::dest2, (self->maxs + glm::vec3 (7.9000001f, 7.9000001f, 7.9000001f)) - self->origin);
	bi::setsize (self, self->mins, self->maxs);
	self.set (&qfields::touch, game::Fn (fnum::particlefield_touch));
	if (self->dest.x > self->dest.z)
	{
		if (self->dest.y > self->dest.z)
		{
			self.set (&qfields::use, game::Fn (fnum::particlefield_XY));
			QSETF (self, fld::dest1_z, 375060, (self->dest1.z + self->dest2.z) / 2.0f);
		}
		else
		{
			self.set (&qfields::use, game::Fn (fnum::particlefield_XZ));
			QSETF (self, fld::dest1_y, 375069, (self->dest1.y + self->dest2.y) / 2.0f);
		}
	}
	else if (self->dest.y > self->dest.x)
	{
		self.set (&qfields::use, game::Fn (fnum::particlefield_YZ));
		QSETF (self, fld::dest1, 375082, (self->dest1.x + self->dest2.x) / 2.0f);
	}
	else
	{
		self.set (&qfields::use, game::Fn (fnum::particlefield_XZ));
		QSETF (self, fld::dest1_y, 375091, (self->dest1.y + self->dest2.y) / 2.0f);
	}
	if (QI (QCPP_SNE (self->noise, I (616))))
	{
		bi::precache_sound (self->noise);
	}
	self.set (&qfields::ltime, G->time);
}

// hip_part.qc:238
void blocker_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::blocker_touch);
	if (!QI (E (G->self)->dmg))
	{
		return;
	}
	if (G->time < E (G->self)->attack_finished)
	{
		return;
	}
	game::self ().set (&qfields::attack_finished, G->time + 0.5f);
	qc::T_Damage (G->other, G->self, G->self, E (G->self)->dmg);
}

// hip_part.qc:249
void blocker_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::blocker_use);
	if (!QI (self->state))
	{
		self.set (&qfields::state, 1.0f);
		bi::setorigin (self, self->origin - glm::vec3 (8000.0f, 8000.0f, 8000.0f));
		qc::sound (self, qk::CHAN_VOICE, self->noise1, 1.0f, qk::ATTN_NORM);
		return;
	}
	self.set (&qfields::state, 0.0f);
	bi::setorigin (self, self->origin + glm::vec3 (8000.0f, 8000.0f, 8000.0f));
	qc::sound (self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
}

/*QUAKED func_togglewall (0 .5 .8) ? START_OFF
Creates a invisible wall that can be toggled on and off.

START_OFF wall doesn't block until triggered.

"noise" is the sound to play when wall is turned off.
"noise1" is the sound to play when wall is blocking.
"dmg" is the amount of damage to cause when touched.
*/
// hip_part.qc:275
void func_togglewall (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_togglewall);
	self.set (&qfields::classname, qstr::togglewall);
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	self.set (&qfields::mdl, self->model);
	bi::setmodel (self, self->model);
	bi::setsize (self, self->mins, self->maxs);
	bi::setorigin (self, self->origin);
	self.set (&qfields::touch, game::Fn (fnum::blocker_touch));
	self.set (&qfields::use, game::Fn (fnum::blocker_use));
	// QVR: monsters keep off a hurting one (the engine's SV_movestep; defs.qc)
	self.set (&qfields::vr_monster_avoid, self->dmg > 0.0f);
	if (QCPP_SNOT (self->noise))
	{
		self.set (&qfields::noise, qstr::misc_null_wav);
	}
	if (QCPP_SNOT (self->noise1))
	{
		self.set (&qfields::noise1, qstr::misc_null_wav);
	}
	bi::precache_sound (self->noise);
	bi::precache_sound (self->noise1);
	self.set (&qfields::solid, qk::SOLID_BSP);
	self.set (&qfields::model, G->string_null);
	if ((float)((int)self->spawnflags & (int)qk::START_OFF) != 0.0f)
	{
		self.set (&qfields::state, 0.0f);
		bi::setorigin (self, self->origin + glm::vec3 (8000.0f, 8000.0f, 8000.0f));
		return;
	}
	self.set (&qfields::state, 1.0f);
	qc::sound (self, qk::CHAN_VOICE, self->noise1, 1.0f, qk::ATTN_NORM);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
