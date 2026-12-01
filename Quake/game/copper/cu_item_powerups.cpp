// cu_item_powerups.cpp -- the game code of QuakeC's copper/cu_item_powerups.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_item_powerups.h"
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
} // namespace qb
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
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm an_unholy_ward_surrounds_you_nl {75745}; // "An unholy ward surrounds you ...\n"
constexpr game::StrImm bf_nl {53897}; // "bf\n"
constexpr game::StrImm biosuit {54009}; // "Biosuit"
constexpr game::StrImm it_s_stuffy_in_this_thing {75744}; // "It's stuffy in this thing ...\n"
constexpr game::StrImm item_artifact_envirosuit {53999}; // "item_artifact_envirosuit"
constexpr game::StrImm item_artifact_invisibility {53998}; // "item_artifact_invisibility"
constexpr game::StrImm item_artifact_invulnerability {53997}; // "item_artifact_invulnerability"
constexpr game::StrImm item_artifact_super_damage {54001}; // "item_artifact_super_damage"
constexpr game::StrImm items_damage2_wav {54017}; // "items/damage2.wav"
constexpr game::StrImm items_damage3_wav {53834}; // "items/damage3.wav"
constexpr game::StrImm items_damage_wav {54016}; // "items/damage.wav"
constexpr game::StrImm items_inv1_wav {54011}; // "items/inv1.wav"
constexpr game::StrImm items_inv2_wav {54012}; // "items/inv2.wav"
constexpr game::StrImm items_inv3_wav {54013}; // "items/inv3.wav"
constexpr game::StrImm items_protect2_wav {54004}; // "items/protect2.wav"
constexpr game::StrImm items_protect3_wav {53769}; // "items/protect3.wav"
constexpr game::StrImm items_protect_wav {54003}; // "items/protect.wav"
constexpr game::StrImm items_suit2_wav {54008}; // "items/suit2.wav"
constexpr game::StrImm items_suit_wav {54007}; // "items/suit.wav"
constexpr game::StrImm others_eyes_deceive_them_but_yours {75746}; // "Others' eyes deceive them, but yours give you away ...\n"
constexpr game::StrImm pentagram_of_protection {54005}; // "Pentagram of Protection"
constexpr game::StrImm progs_invis_mdl {75749}; // "progs/invis.mdl"
constexpr game::StrImm progs_invul_mdl {75748}; // "progs/invul.mdl"
constexpr game::StrImm progs_quaddama_mdl {54015}; // "progs/quaddama.mdl"
constexpr game::StrImm progs_suit_mdl {54006}; // "progs/suit.mdl"
constexpr game::StrImm quad_damage {54018}; // "Quad Damage"
constexpr game::StrImm ring_of_shadows {54014}; // "Ring of Shadows"
constexpr game::StrImm you_begin_to_channel_unstoppable_power {75747}; // "You begin to channel unstoppable power ...\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_item_powerups.qc:19
void cu_powerup_envirosuit (Ent cu_h, float cu_t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_powerup_envirosuit);
	// sprint (cu_h, "It's stuffy in this thing ...\n");
	qc::sprint (cu_h, qstr::it_s_stuffy_in_this_thing);
	// cu_h.items |= cu_IT_SUIT;
	cu_h.set (&qfields::items, (float)((int)E (cu_h)->items | (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_));
	// cu_h.cu_rad_time = 1;
	cu_h.set (&qfields::cu_rad_time, 1.0f);
	// cu_h.cu_radsuit_finished = time + cu_t;
	cu_h.set (&qfields::cu_radsuit_finished, G->time + cu_t);
	// }
}

// copper/cu_item_powerups.qc:32
void cu_powerup_invulnerability (Ent cu_h, float cu_t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_powerup_invulnerability);
	// sprint (cu_h, "An unholy ward surrounds you ...\n");
	qc::sprint (cu_h, qstr::an_unholy_ward_surrounds_you_nl);
	// cu_h.items |= cu_IT_INVULNERABILITY;
	cu_h.set (&qfields::items, (float)((int)E (cu_h)->items | (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_));
	// cu_h.cu_invincible_time = 1;
	cu_h.set (&qfields::cu_invincible_time, 1.0f);
	// cu_h.cu_invincible_finished = time + cu_t;
	cu_h.set (&qfields::cu_invincible_finished, G->time + cu_t);
	// }
}

// copper/cu_item_powerups.qc:45
void cu_powerup_invisibility (Ent cu_h, float cu_t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_powerup_invisibility);
	// sprint (cu_h, "Others' eyes deceive them, but yours give you away ...\n");
	qc::sprint (cu_h, qstr::others_eyes_deceive_them_but_yours);
	// cu_h.items |= cu_IT_INVISIBILITY;
	cu_h.set (&qfields::items, (float)((int)E (cu_h)->items | (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_));
	// cu_h.cu_invisible_time = 1;
	cu_h.set (&qfields::cu_invisible_time, 1.0f);
	// cu_h.cu_invisible_finished = time + cu_t;
	cu_h.set (&qfields::cu_invisible_finished, G->time + cu_t);
	// cu_h.cu_invisible_sound = time + 1.5;
	cu_h.set (&qfields::cu_invisible_sound, G->time + 1.5f);
	// }
}

// copper/cu_item_powerups.qc:60
void cu_powerup_super_damage (Ent cu_h, float cu_t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_powerup_super_damage);
	// sprint (cu_h, "You begin to channel unstoppable power ...\n");
	qc::sprint (cu_h, qstr::you_begin_to_channel_unstoppable_power);
	// cu_h.items |= cu_IT_QUAD;
	cu_h.set (&qfields::items, (float)((int)E (cu_h)->items | (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_));
	// cu_h.cu_super_damage_finished = time + cu_t;
	cu_h.set (&qfields::cu_super_damage_finished, G->time + cu_t);
	// cu_h.cu_super_time = 1;
	cu_h.set (&qfields::cu_super_time, 1.0f);
	// }
}

// copper/cu_item_powerups.qc:73
void cu_powerup_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_powerup_touch);
	const Ent self = game::self ();
	float t0;
	// if ( !cu_CheckValidTouch() ) return;
	t0 = qc::cu_CheckValidTouch ();
	if (!QI (t0))
	{
		return;
	}
	// sound (other, cu_CHAN_POWERUP, self.noise, 1, cu_ATTN_NORM);
	qc::sound (G->other, G->AID_LAVA_NAILS_, self->noise, 1.0f, G->TRUE_);
	// stuffcmd (other, "bf\n");
	qc::stuffcmd (G->other, qstr::bf_nl);
	// other.items = other.items | self.items;
	t0 = (float)((int)E (G->other)->items | (int)self->items);
	G->other.set (&qfields::items, t0);
	// if (self.classname == "item_artifact_envirosuit")
	if (QCPP_SEQ (self->classname, qstr::item_artifact_envirosuit))
	{
		// cu_powerup_envirosuit(other, 30);
		qc::cu_powerup_envirosuit (G->other, 30.0f);
	}
	// if (self.classname == "item_artifact_invulnerability")
	if (QCPP_SEQ (self->classname, qstr::item_artifact_invulnerability))
	{
		// cu_powerup_invulnerability(other, 30);
		qc::cu_powerup_invulnerability (G->other, 30.0f);
	}
	// if (self.classname == "item_artifact_invisibility")
	if (QCPP_SEQ (self->classname, qstr::item_artifact_invisibility))
	{
		// cu_powerup_invisibility(other, 30);
		qc::cu_powerup_invisibility (G->other, 30.0f);
	}
	// if (self.classname == "item_artifact_super_damage")
	if (QCPP_SEQ (self->classname, qstr::item_artifact_super_damage))
	{
		// cu_powerup_super_damage(other, 30);
		qc::cu_powerup_super_damage (G->other, 30.0f);
	}
	// cu_ItemTouched();
	qc::cu_ItemTouched ();
	// }
}

// copper/cu_item_powerups.qc:104
void cu_precache_invulnerability (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_precache_invulnerability);
	// cu_precache_model_safe ("progs/invul.mdl");
	qc::cu_precache_model_safe (self, qstr::progs_invul_mdl);
	// cu_precache_sound_safe ("items/protect.wav");
	qc::cu_precache_sound_safe (qstr::items_protect_wav);
	// cu_precache_sound_safe ("items/protect2.wav");
	qc::cu_precache_sound_safe (qstr::items_protect2_wav);
	// cu_precache_sound_safe ("items/protect3.wav");
	qc::cu_precache_sound_safe (qstr::items_protect3_wav);
	// }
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_item_artifact_invulnerability);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// self.touch = cu_powerup_touch;
	self.set (&qfields::touch, G->cu_powerup_touch);
	// cu_precache_invulnerability();
	qc::cu_precache_invulnerability (self);
	// self.noise = "items/protect.wav";
	self.set (&qfields::noise, qstr::items_protect_wav);
	// setmodel (self, "progs/invul.mdl");
	bi::setmodel (self, qstr::progs_invul_mdl);
	// self.netname = "Pentagram of Protection";
	self.set (&qfields::netname, qstr::pentagram_of_protection);
	// self.items = cu_IT_INVULNERABILITY;
	self.set (&qfields::items, G->QVR_VRBITS0_MAINHAND_SECONDARY_);
	// setsize (self, '-16 -16 -24', '16 16 32');
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
	// if (deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// self.wait = 300;
		self.set (&qfields::wait, 300.0f);
	}
	// cu_StartItem ();
	qc::cu_StartItem (self);
	// }
}

// copper/cu_item_powerups.qc:148
void cu_precache_envirosuit (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_precache_envirosuit);
	// cu_precache_model_safe ("progs/suit.mdl");
	qc::cu_precache_model_safe (self, qstr::progs_suit_mdl);
	// cu_precache_sound_safe ("items/suit.wav");
	qc::cu_precache_sound_safe (qstr::items_suit_wav);
	// cu_precache_sound_safe ("items/suit2.wav");
	qc::cu_precache_sound_safe (qstr::items_suit2_wav);
	// }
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_item_artifact_envirosuit);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// self.touch = cu_powerup_touch;
	self.set (&qfields::touch, G->cu_powerup_touch);
	// cu_precache_envirosuit();
	qc::cu_precache_envirosuit (self);
	// self.noise = "items/suit.wav";
	self.set (&qfields::noise, qstr::items_suit_wav);
	// setmodel (self, "progs/suit.mdl");
	bi::setmodel (self, qstr::progs_suit_mdl);
	// self.netname = "Biosuit";
	self.set (&qfields::netname, qstr::biosuit);
	// self.items = cu_IT_SUIT;
	self.set (&qfields::items, G->QVR_VRBITS0_OFFHAND_PRIMARY_);
	// setsize (self, '-16 -16 -8', '16 16 48');
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -8.0f), glm::vec3 (16.0f, 16.0f, 48.0f));
	// if (deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// self.wait = 60;
		self.set (&qfields::wait, 60.0f);
	}
	// cu_StartItem ();
	qc::cu_StartItem (self);
	// }
}

// copper/cu_item_powerups.qc:191
void cu_precache_invisibility (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_precache_invisibility);
	// cu_precache_model_safe ("progs/invis.mdl");
	qc::cu_precache_model_safe (self, qstr::progs_invis_mdl);
	// cu_precache_sound_safe ("items/inv1.wav");
	qc::cu_precache_sound_safe (qstr::items_inv1_wav);
	// cu_precache_sound_safe ("items/inv2.wav");
	qc::cu_precache_sound_safe (qstr::items_inv2_wav);
	// cu_precache_sound_safe ("items/inv3.wav");
	qc::cu_precache_sound_safe (qstr::items_inv3_wav);
	// }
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_item_artifact_invisibility);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// self.touch = cu_powerup_touch;
	self.set (&qfields::touch, G->cu_powerup_touch);
	// cu_precache_invisibility();
	qc::cu_precache_invisibility (self);
	// self.noise = "items/inv1.wav";
	self.set (&qfields::noise, qstr::items_inv1_wav);
	// setmodel (self, "progs/invis.mdl");
	bi::setmodel (self, qstr::progs_invis_mdl);
	// self.netname = "Ring of Shadows";
	self.set (&qfields::netname, qstr::ring_of_shadows);
	// self.items = cu_IT_INVISIBILITY;
	self.set (&qfields::items, G->QVR_VRBITS0_OFFHAND_SECONDARY_);
	// setsize (self, '-16 -16 -24', '16 16 32');
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
	// if (deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// self.wait = 300;
		self.set (&qfields::wait, 300.0f);
	}
	// cu_StartItem ();
	qc::cu_StartItem (self);
	// }
}

// copper/cu_item_powerups.qc:237
void cu_precache_super_damage (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_precache_super_damage);
	// cu_precache_model_safe ("progs/quaddama.mdl");
	qc::cu_precache_model_safe (self, qstr::progs_quaddama_mdl);
	// cu_precache_sound_safe ("items/damage.wav");
	qc::cu_precache_sound_safe (qstr::items_damage_wav);
	// cu_precache_sound_safe ("items/damage2.wav");
	qc::cu_precache_sound_safe (qstr::items_damage2_wav);
	// cu_precache_sound_safe ("items/damage3.wav");
	qc::cu_precache_sound_safe (qstr::items_damage3_wav);
	// }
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_item_artifact_super_damage);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// self.touch = cu_powerup_touch;
	self.set (&qfields::touch, G->cu_powerup_touch);
	// cu_precache_super_damage();
	qc::cu_precache_super_damage (self);
	// setmodel (self, "progs/quaddama.mdl");
	bi::setmodel (self, qstr::progs_quaddama_mdl);
	// self.netname = "Quad Damage";
	self.set (&qfields::netname, qstr::quad_damage);
	// self.noise = "items/damage.wav";
	self.set (&qfields::noise, qstr::items_damage_wav);
	// self.items = cu_IT_QUAD;
	self.set (&qfields::items, G->QVR_VRBITS0_MAINHAND_PRIMARY_);
	// setsize (self, '-16 -16 -24', '16 16 32');
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
	// if (deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// self.wait = 60;
		self.set (&qfields::wait, 60.0f);
	}
	// cu_StartItem ();
	qc::cu_StartItem (self);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_powerup_envirosuit ()
{
	float* const qg = qcvm->globals;
	qc::cu_powerup_envirosuit (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void cu_powerup_invulnerability ()
{
	float* const qg = qcvm->globals;
	qc::cu_powerup_invulnerability (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void cu_powerup_invisibility ()
{
	float* const qg = qcvm->globals;
	qc::cu_powerup_invisibility (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void cu_powerup_super_damage ()
{
	float* const qg = qcvm->globals;
	qc::cu_powerup_super_damage (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void cu_powerup_touch ()
{
	float* const qg = qcvm->globals;
	qc::cu_powerup_touch ();
	QCPP_DONEG ();
}
void cu_precache_invulnerability ()
{
	float* const qg = qcvm->globals;
	qc::cu_precache_invulnerability (game::self ());
	QCPP_DONEG ();
}
void cu_item_artifact_invulnerability ()
{
	float* const qg = qcvm->globals;
	qc::cu_item_artifact_invulnerability (game::self ());
	QCPP_DONEG ();
}
void cu_precache_envirosuit ()
{
	float* const qg = qcvm->globals;
	qc::cu_precache_envirosuit (game::self ());
	QCPP_DONEG ();
}
void cu_item_artifact_envirosuit ()
{
	float* const qg = qcvm->globals;
	qc::cu_item_artifact_envirosuit (game::self ());
	QCPP_DONEG ();
}
void cu_precache_invisibility ()
{
	float* const qg = qcvm->globals;
	qc::cu_precache_invisibility (game::self ());
	QCPP_DONEG ();
}
void cu_item_artifact_invisibility ()
{
	float* const qg = qcvm->globals;
	qc::cu_item_artifact_invisibility (game::self ());
	QCPP_DONEG ();
}
void cu_precache_super_damage ()
{
	float* const qg = qcvm->globals;
	qc::cu_precache_super_damage (game::self ());
	QCPP_DONEG ();
}
void cu_item_artifact_super_damage ()
{
	float* const qg = qcvm->globals;
	qc::cu_item_artifact_super_damage (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
