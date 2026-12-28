// cu_item_powerups.cpp -- the game code of QuakeC's copper/cu_item_powerups.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_item_powerups.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_powerup_envirosuit = 22012;
constexpr int cu_powerup_invulnerability = 22013;
constexpr int cu_powerup_invisibility = 22014;
constexpr int cu_powerup_super_damage = 22015;
constexpr int cu_powerup_touch = 22016;
constexpr int cu_precache_invulnerability = 22017;
constexpr int cu_item_artifact_invulnerability = 22018;
constexpr int cu_precache_envirosuit = 22019;
constexpr int cu_item_artifact_envirosuit = 22020;
constexpr int cu_precache_invisibility = 22021;
constexpr int cu_item_artifact_invisibility = 22022;
constexpr int cu_precache_super_damage = 22023;
constexpr int cu_item_artifact_super_damage = 22024;
} // namespace fnum
using game::Ent;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_item_powerups.qc:19
void cu_powerup_envirosuit (Ent cu_h, float cu_t)
{
	QCPP_FN (cu_powerup_envirosuit);
	qc::sprint (cu_h, QS ("It's stuffy in this thing ...\n"));
	cu_h.set (&qfields::items, (float)((int)E (cu_h)->items | (int)qk::IT_SUIT));
	cu_h.set (&qfields::cu_rad_time, 1.0f);
	cu_h.set (&qfields::cu_radsuit_finished, G->time + cu_t);
}

// copper/cu_item_powerups.qc:32
void cu_powerup_invulnerability (Ent cu_h, float cu_t)
{
	QCPP_FN (cu_powerup_invulnerability);
	qc::sprint (cu_h, QS ("An unholy ward surrounds you ...\n"));
	cu_h.set (&qfields::items, (float)((int)E (cu_h)->items | (int)qk::IT_INVULNERABILITY));
	cu_h.set (&qfields::cu_invincible_time, 1.0f);
	cu_h.set (&qfields::cu_invincible_finished, G->time + cu_t);
}

// copper/cu_item_powerups.qc:45
void cu_powerup_invisibility (Ent cu_h, float cu_t)
{
	QCPP_FN (cu_powerup_invisibility);
	qc::sprint (cu_h, QS ("Others' eyes deceive them, but yours give you away ...\n"));
	cu_h.set (&qfields::items, (float)((int)E (cu_h)->items | (int)qk::IT_INVISIBILITY));
	cu_h.set (&qfields::cu_invisible_time, 1.0f);
	cu_h.set (&qfields::cu_invisible_finished, G->time + cu_t);
	cu_h.set (&qfields::cu_invisible_sound, G->time + 1.5f);
}

// copper/cu_item_powerups.qc:60
void cu_powerup_super_damage (Ent cu_h, float cu_t)
{
	QCPP_FN (cu_powerup_super_damage);
	qc::sprint (cu_h, QS ("You begin to channel unstoppable power ...\n"));
	cu_h.set (&qfields::items, (float)((int)E (cu_h)->items | (int)qk::IT_QUAD));
	cu_h.set (&qfields::cu_super_damage_finished, G->time + cu_t);
	cu_h.set (&qfields::cu_super_time, 1.0f);
}

// copper/cu_item_powerups.qc:73
void cu_powerup_touch ()
{
	QCPP_FN (cu_powerup_touch);
	const Ent self = game::self ();
	if (!QI (qc::cu_CheckValidTouch ()))
	{
		return;
	}
	qc::sound (G->other, qk::cu_CHAN_POWERUP, self->noise, 1.0f, qk::ATTN_NORM);
	qc::stuffcmd (G->other, QS ("bf\n"));
	G->other.set (&qfields::items, (float)((int)E (G->other)->items | (int)self->items));
	if (QCPP_SEQ (self->classname, QS ("item_artifact_envirosuit")))
	{
		qc::cu_powerup_envirosuit (G->other, 30.0f);
	}
	if (QCPP_SEQ (self->classname, QS ("item_artifact_invulnerability")))
	{
		qc::cu_powerup_invulnerability (G->other, 30.0f);
	}
	if (QCPP_SEQ (self->classname, QS ("item_artifact_invisibility")))
	{
		qc::cu_powerup_invisibility (G->other, 30.0f);
	}
	if (QCPP_SEQ (self->classname, QS ("item_artifact_super_damage")))
	{
		qc::cu_powerup_super_damage (G->other, 30.0f);
	}
	qc::cu_ItemTouched ();
}

// copper/cu_item_powerups.qc:104
void cu_precache_invulnerability (Ent self)
{
	QCPP_FN (cu_precache_invulnerability);
	qc::cu_precache_model_safe (self, QS ("progs/invul.mdl"));
	qc::cu_precache_sound_safe (QS ("items/protect.wav"));
	qc::cu_precache_sound_safe (QS ("items/protect2.wav"));
	qc::cu_precache_sound_safe (QS ("items/protect3.wav"));
}

/*cu:QUAKED item_artifact_invulnerability (0 .5 .5) (-16 -16 -24) (16 16 32) ? ? SUSPENDED
Pentagram of Protection. Player is invulnerable for 30 seconds (both health and armor).

Keys:
"target/2/3/4/k" - entity to trigger when picked up
"targetname" - will not spawn until triggered
"wait" - will respawn after 'wait' seconds. fires targets every time.
"count" - limit number of times to respawn
*/
// copper/cu_item_powerups.qc:124
void cu_item_artifact_invulnerability (Ent self)
{
	QCPP_FN (cu_item_artifact_invulnerability);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	self.set (&qfields::touch, game::Fn (fnum::cu_powerup_touch));
	qc::cu_precache_invulnerability (self);
	self.set (&qfields::noise, QS ("items/protect.wav"));
	bi::setmodel (self, QS ("progs/invul.mdl"));
	self.set (&qfields::netname, QS ("Pentagram of Protection"));
	self.set (&qfields::items, qk::IT_INVULNERABILITY);
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
	if (G->deathmatch != 0.0f)
	{
		self.set (&qfields::wait, 300.0f);
	}
	qc::cu_StartItem (self);
}

// copper/cu_item_powerups.qc:148
void cu_precache_envirosuit (Ent self)
{
	QCPP_FN (cu_precache_envirosuit);
	qc::cu_precache_model_safe (self, QS ("progs/suit.mdl"));
	qc::cu_precache_sound_safe (QS ("items/suit.wav"));
	qc::cu_precache_sound_safe (QS ("items/suit2.wav"));
}

/*cu:QUAKED item_artifact_envirosuit (0 .5 .5) (-16 -16 -8) (16 16 48) ? ? SUSPENDED
Envirosuit. Player takes no damage from water or slime for 30 seconds. Lava damage is reduced by one height step, enabling wading in foot-deep lava.

Keys:
"target/2/3/4/k" - entity to trigger when picked up
"targetname" - will not spawn until triggered
"wait" - will respawn after 'wait' seconds. fires targets every time.
"count" - limit number of times to respawn
*/
// copper/cu_item_powerups.qc:167
void cu_item_artifact_envirosuit (Ent self)
{
	QCPP_FN (cu_item_artifact_envirosuit);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	self.set (&qfields::touch, game::Fn (fnum::cu_powerup_touch));
	qc::cu_precache_envirosuit (self);
	self.set (&qfields::noise, QS ("items/suit.wav"));
	bi::setmodel (self, QS ("progs/suit.mdl"));
	self.set (&qfields::netname, QS ("Biosuit"));
	self.set (&qfields::items, qk::IT_SUIT);
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -8.0f), glm::vec3 (16.0f, 16.0f, 48.0f));
	if (G->deathmatch != 0.0f)
	{
		self.set (&qfields::wait, 60.0f);
	}
	qc::cu_StartItem (self);
}

// copper/cu_item_powerups.qc:191
void cu_precache_invisibility (Ent self)
{
	QCPP_FN (cu_precache_invisibility);
	qc::cu_precache_model_safe (self, QS ("progs/invis.mdl"));
	qc::cu_precache_sound_safe (QS ("items/inv1.wav"));
	qc::cu_precache_sound_safe (QS ("items/inv2.wav"));
	qc::cu_precache_sound_safe (QS ("items/inv3.wav"));
}

/*cu:QUAKED item_artifact_invisibility (0 .5 .5) (-16 -16 -24) (16 16 32) ? ? SUSPENDED
Ring of Shadows. Player is invisible for 30 seconds. Monsters will not awaken on sight, but they will on hearing sound (like gunfire). Awakened monsters will try to attack an invisible player and do an inaccurate job, possibly starting infights. 
monster_dog can still smell an invisible player, but monster_tarbaby can't find the player at all.

Keys:
"target/2/3/4/k" - entity to trigger when picked up
"targetname" - will not spawn until triggered
"wait" - will respawn after 'wait' seconds. fires targets every time.
"count" - limit number of times to respawn
*/
// copper/cu_item_powerups.qc:214
void cu_item_artifact_invisibility (Ent self)
{
	QCPP_FN (cu_item_artifact_invisibility);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	self.set (&qfields::touch, game::Fn (fnum::cu_powerup_touch));
	qc::cu_precache_invisibility (self);
	self.set (&qfields::noise, QS ("items/inv1.wav"));
	bi::setmodel (self, QS ("progs/invis.mdl"));
	self.set (&qfields::netname, QS ("Ring of Shadows"));
	self.set (&qfields::items, qk::IT_INVISIBILITY);
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
	if (G->deathmatch != 0.0f)
	{
		self.set (&qfields::wait, 300.0f);
	}
	qc::cu_StartItem (self);
}

// copper/cu_item_powerups.qc:237
void cu_precache_super_damage (Ent self)
{
	QCPP_FN (cu_precache_super_damage);
	qc::cu_precache_model_safe (self, QS ("progs/quaddama.mdl"));
	qc::cu_precache_sound_safe (QS ("items/damage.wav"));
	qc::cu_precache_sound_safe (QS ("items/damage2.wav"));
	qc::cu_precache_sound_safe (QS ("items/damage3.wav"));
}

/*cu:QUAKED item_artifact_super_damage (0 .5 .5) (-16 -16 -24) (16 16 32) ? ? SUSPENDED
Quad Damage. Player's attacks do 4x damage and they stop paying attention to anything else.

Keys:
"target/2/3/4/k" - entity to trigger when picked up
"targetname" - will not spawn until triggered
"wait" - will respawn after 'wait' seconds. fires targets every time.
"count" - limit number of times to respawn
*/
// copper/cu_item_powerups.qc:258
void cu_item_artifact_super_damage (Ent self)
{
	QCPP_FN (cu_item_artifact_super_damage);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	self.set (&qfields::touch, game::Fn (fnum::cu_powerup_touch));
	qc::cu_precache_super_damage (self);
	bi::setmodel (self, QS ("progs/quaddama.mdl"));
	self.set (&qfields::netname, QS ("Quad Damage"));
	self.set (&qfields::noise, QS ("items/damage.wav"));
	self.set (&qfields::items, qk::IT_QUAD);
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
	if (G->deathmatch != 0.0f)
	{
		self.set (&qfields::wait, 60.0f);
	}
	qc::cu_StartItem (self);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
