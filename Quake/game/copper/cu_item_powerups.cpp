// cu_item_powerups.cpp -- the game code of QuakeC's copper/cu_item_powerups.qc, as C++ (converted at the source switch, 2026-11-29:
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
constexpr int items = 58;
constexpr int cu_rad_time = 4304;
constexpr int cu_radsuit_finished = 4305;
constexpr int cu_invincible_time = 4295;
constexpr int cu_invincible_finished = 4297;
constexpr int cu_invisible_time = 4298;
constexpr int cu_invisible_finished = 4300;
constexpr int cu_invisible_sound = 4299;
constexpr int cu_super_damage_finished = 4303;
constexpr int cu_super_time = 4301;
constexpr int touch = 42;
constexpr int noise = 101;
constexpr int netname = 74;
constexpr int wait = 511;
} // namespace fld
namespace qb
{
constexpr int setmodel = 4;
constexpr int setsize = 5;
} // namespace qb
} // namespace

namespace qc
{

// copper/cu_item_powerups.qc:19
void cu_powerup_envirosuit (int cu_h, float cu_t)
{
	QCPP_ENTERF(22012, 3);
	// sprint (cu_h, "It's stuffy in this thing ...\n");
	qc::sprint(cu_h, QSTR(75744, "It's stuffy in this thing ...\n"));
	// cu_h.items |= cu_IT_SUIT;
	QSETF(cu_h, fld::items, 790310, (float)((int)E(cu_h)->items | (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_));
	// cu_h.cu_rad_time = 1;
	QSETF(cu_h, fld::cu_rad_time, 790312, 1.0f);
	// cu_h.cu_radsuit_finished = time + cu_t;
	QSETF(cu_h, fld::cu_radsuit_finished, 790315, G->time + cu_t);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_item_powerups.qc:32
void cu_powerup_invulnerability (int cu_h, float cu_t)
{
	QCPP_ENTERF(22013, 3);
	// sprint (cu_h, "An unholy ward surrounds you ...\n");
	qc::sprint(cu_h, QSTR(75745, "An unholy ward surrounds you ...\n"));
	// cu_h.items |= cu_IT_INVULNERABILITY;
	QSETF(cu_h, fld::items, 790323, (float)((int)E(cu_h)->items | (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_));
	// cu_h.cu_invincible_time = 1;
	QSETF(cu_h, fld::cu_invincible_time, 790325, 1.0f);
	// cu_h.cu_invincible_finished = time + cu_t;
	QSETF(cu_h, fld::cu_invincible_finished, 790328, G->time + cu_t);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_item_powerups.qc:45
void cu_powerup_invisibility (int cu_h, float cu_t)
{
	QCPP_ENTERF(22014, 3);
	// sprint (cu_h, "Others' eyes deceive them, but yours give you away ...\n");
	qc::sprint(cu_h, QSTR(75746, "Others' eyes deceive them, but yours give you away ...\n"));
	// cu_h.items |= cu_IT_INVISIBILITY;
	QSETF(cu_h, fld::items, 790336, (float)((int)E(cu_h)->items | (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_));
	// cu_h.cu_invisible_time = 1;
	QSETF(cu_h, fld::cu_invisible_time, 790338, 1.0f);
	// cu_h.cu_invisible_finished = time + cu_t;
	QSETF(cu_h, fld::cu_invisible_finished, 790341, G->time + cu_t);
	// cu_h.cu_invisible_sound = time + 1.5;
	QSETF(cu_h, fld::cu_invisible_sound, 790344, G->time + 1.5f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_item_powerups.qc:60
void cu_powerup_super_damage (int cu_h, float cu_t)
{
	QCPP_ENTERF(22015, 3);
	// sprint (cu_h, "You begin to channel unstoppable power ...\n");
	qc::sprint(cu_h, QSTR(75747, "You begin to channel unstoppable power ...\n"));
	// cu_h.items |= cu_IT_QUAD;
	QSETF(cu_h, fld::items, 790352, (float)((int)E(cu_h)->items | (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_));
	// cu_h.cu_super_damage_finished = time + cu_t;
	QSETF(cu_h, fld::cu_super_damage_finished, 790355, G->time + cu_t);
	// cu_h.cu_super_time = 1;
	QSETF(cu_h, fld::cu_super_time, 790357, 1.0f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_item_powerups.qc:73
void cu_powerup_touch ()
{
	QCPP_ENTERF(22016, 1);
	float t0;
	// if ( !cu_CheckValidTouch() ) return;
	t0 = qc::cu_CheckValidTouch();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// sound (other, cu_CHAN_POWERUP, self.noise, 1, cu_ATTN_NORM);
	qc::sound(G->other, G->AID_LAVA_NAILS_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	// stuffcmd (other, "bf\n");
	qc::stuffcmd(G->other, QSTR(53897, "bf\n"));
	// other.items = other.items | self.items;
	t0 = (float)((int)E(G->other)->items | (int)E(G->self)->items);
	QSETF(G->other, fld::items, 790376, t0);
	// if (self.classname == "item_artifact_envirosuit")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53999, "item_artifact_envirosuit")))
	{
		// cu_powerup_envirosuit(other, 30);
		qc::cu_powerup_envirosuit(G->other, 30.0f);
	}
	// if (self.classname == "item_artifact_invulnerability")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53997, "item_artifact_invulnerability")))
	{
		// cu_powerup_invulnerability(other, 30);
		qc::cu_powerup_invulnerability(G->other, 30.0f);
	}
	// if (self.classname == "item_artifact_invisibility")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53998, "item_artifact_invisibility")))
	{
		// cu_powerup_invisibility(other, 30);
		qc::cu_powerup_invisibility(G->other, 30.0f);
	}
	// if (self.classname == "item_artifact_super_damage")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(54001, "item_artifact_super_damage")))
	{
		// cu_powerup_super_damage(other, 30);
		qc::cu_powerup_super_damage(G->other, 30.0f);
	}
	// cu_ItemTouched();
	qc::cu_ItemTouched();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_item_powerups.qc:104
void cu_precache_invulnerability ()
{
	QCPP_ENTERF(22017, 2);
	// cu_precache_model_safe ("progs/invul.mdl");
	I(OFS_PARM0) = QSTR(75748, "progs/invul.mdl");
	QCPP_CALL(790405, 1, qct::cu_precache_model_safe);
	// cu_precache_sound_safe ("items/protect.wav");
	I(OFS_PARM0) = QSTR(54003, "items/protect.wav");
	QCPP_CALL(790407, 1, qct::cu_precache_sound_safe);
	// cu_precache_sound_safe ("items/protect2.wav");
	I(OFS_PARM0) = QSTR(54004, "items/protect2.wav");
	QCPP_CALL(790409, 1, qct::cu_precache_sound_safe);
	// cu_precache_sound_safe ("items/protect3.wav");
	I(OFS_PARM0) = QSTR(53769, "items/protect3.wav");
	QCPP_CALL(790411, 1, qct::cu_precache_sound_safe);
	// }
	QCPP_LEAVE(); return;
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
void cu_item_artifact_invulnerability ()
{
	QCPP_ENTERF(22018, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.touch = cu_powerup_touch;
	QSETI(G->self, fld::touch, 790417, G->cu_powerup_touch);
	// cu_precache_invulnerability();
	qc::cu_precache_invulnerability();
	// self.noise = "items/protect.wav";
	QSETI(G->self, fld::noise, 790420, QSTR(54003, "items/protect.wav"));
	// setmodel (self, "progs/invul.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(75748, "progs/invul.mdl"));
	// self.netname = "Pentagram of Protection";
	QSETI(G->self, fld::netname, 790425, QSTR(54005, "Pentagram of Protection"));
	// self.items = cu_IT_INVULNERABILITY;
	QSETF(G->self, fld::items, 790427, G->QVR_VRBITS0_MAINHAND_SECONDARY_);
	// setsize (self, '-16 -16 -24', '16 16 32');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 32.0f));
	// if (deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// self.wait = 300;
		QSETF(G->self, fld::wait, 790435, 300.0f);
	}
	// cu_StartItem ();
	qc::cu_StartItem();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_item_powerups.qc:148
void cu_precache_envirosuit ()
{
	QCPP_ENTERF(22019, 2);
	// cu_precache_model_safe ("progs/suit.mdl");
	I(OFS_PARM0) = QSTR(54006, "progs/suit.mdl");
	QCPP_CALL(790440, 1, qct::cu_precache_model_safe);
	// cu_precache_sound_safe ("items/suit.wav");
	I(OFS_PARM0) = QSTR(54007, "items/suit.wav");
	QCPP_CALL(790442, 1, qct::cu_precache_sound_safe);
	// cu_precache_sound_safe ("items/suit2.wav");
	I(OFS_PARM0) = QSTR(54008, "items/suit2.wav");
	QCPP_CALL(790444, 1, qct::cu_precache_sound_safe);
	// }
	QCPP_LEAVE(); return;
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
void cu_item_artifact_envirosuit ()
{
	QCPP_ENTERF(22020, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.touch = cu_powerup_touch;
	QSETI(G->self, fld::touch, 790450, G->cu_powerup_touch);
	// cu_precache_envirosuit();
	qc::cu_precache_envirosuit();
	// self.noise = "items/suit.wav";
	QSETI(G->self, fld::noise, 790453, QSTR(54007, "items/suit.wav"));
	// setmodel (self, "progs/suit.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(54006, "progs/suit.mdl"));
	// self.netname = "Biosuit";
	QSETI(G->self, fld::netname, 790458, QSTR(54009, "Biosuit"));
	// self.items = cu_IT_SUIT;
	QSETF(G->self, fld::items, 790460, G->QVR_VRBITS0_OFFHAND_PRIMARY_);
	// setsize (self, '-16 -16 -8', '16 16 48');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -8.0f), glm::vec3(16.0f, 16.0f, 48.0f));
	// if (deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// self.wait = 60;
		QSETF(G->self, fld::wait, 790468, 60.0f);
	}
	// cu_StartItem ();
	qc::cu_StartItem();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_item_powerups.qc:191
void cu_precache_invisibility ()
{
	QCPP_ENTERF(22021, 2);
	// cu_precache_model_safe ("progs/invis.mdl");
	I(OFS_PARM0) = QSTR(75749, "progs/invis.mdl");
	QCPP_CALL(790473, 1, qct::cu_precache_model_safe);
	// cu_precache_sound_safe ("items/inv1.wav");
	I(OFS_PARM0) = QSTR(54011, "items/inv1.wav");
	QCPP_CALL(790475, 1, qct::cu_precache_sound_safe);
	// cu_precache_sound_safe ("items/inv2.wav");
	I(OFS_PARM0) = QSTR(54012, "items/inv2.wav");
	QCPP_CALL(790477, 1, qct::cu_precache_sound_safe);
	// cu_precache_sound_safe ("items/inv3.wav");
	I(OFS_PARM0) = QSTR(54013, "items/inv3.wav");
	QCPP_CALL(790479, 1, qct::cu_precache_sound_safe);
	// }
	QCPP_LEAVE(); return;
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
void cu_item_artifact_invisibility ()
{
	QCPP_ENTERF(22022, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.touch = cu_powerup_touch;
	QSETI(G->self, fld::touch, 790485, G->cu_powerup_touch);
	// cu_precache_invisibility();
	qc::cu_precache_invisibility();
	// self.noise = "items/inv1.wav";
	QSETI(G->self, fld::noise, 790488, QSTR(54011, "items/inv1.wav"));
	// setmodel (self, "progs/invis.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(75749, "progs/invis.mdl"));
	// self.netname = "Ring of Shadows";
	QSETI(G->self, fld::netname, 790493, QSTR(54014, "Ring of Shadows"));
	// self.items = cu_IT_INVISIBILITY;
	QSETF(G->self, fld::items, 790495, G->QVR_VRBITS0_OFFHAND_SECONDARY_);
	// setsize (self, '-16 -16 -24', '16 16 32');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 32.0f));
	// if (deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// self.wait = 300;
		QSETF(G->self, fld::wait, 790503, 300.0f);
	}
	// cu_StartItem ();
	qc::cu_StartItem();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_item_powerups.qc:237
void cu_precache_super_damage ()
{
	QCPP_ENTERF(22023, 2);
	// cu_precache_model_safe ("progs/quaddama.mdl");
	I(OFS_PARM0) = QSTR(54015, "progs/quaddama.mdl");
	QCPP_CALL(790508, 1, qct::cu_precache_model_safe);
	// cu_precache_sound_safe ("items/damage.wav");
	I(OFS_PARM0) = QSTR(54016, "items/damage.wav");
	QCPP_CALL(790510, 1, qct::cu_precache_sound_safe);
	// cu_precache_sound_safe ("items/damage2.wav");
	I(OFS_PARM0) = QSTR(54017, "items/damage2.wav");
	QCPP_CALL(790512, 1, qct::cu_precache_sound_safe);
	// cu_precache_sound_safe ("items/damage3.wav");
	I(OFS_PARM0) = QSTR(53834, "items/damage3.wav");
	QCPP_CALL(790514, 1, qct::cu_precache_sound_safe);
	// }
	QCPP_LEAVE(); return;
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
void cu_item_artifact_super_damage ()
{
	QCPP_ENTERF(22024, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.touch = cu_powerup_touch;
	QSETI(G->self, fld::touch, 790520, G->cu_powerup_touch);
	// cu_precache_super_damage();
	qc::cu_precache_super_damage();
	// setmodel (self, "progs/quaddama.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(54015, "progs/quaddama.mdl"));
	// self.netname = "Quad Damage";
	QSETI(G->self, fld::netname, 790526, QSTR(54018, "Quad Damage"));
	// self.noise = "items/damage.wav";
	QSETI(G->self, fld::noise, 790528, QSTR(54016, "items/damage.wav"));
	// self.items = cu_IT_QUAD;
	QSETF(G->self, fld::items, 790530, G->QVR_VRBITS0_MAINHAND_PRIMARY_);
	// setsize (self, '-16 -16 -24', '16 16 32');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 32.0f));
	// if (deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// self.wait = 60;
		QSETF(G->self, fld::wait, 790538, 60.0f);
	}
	// cu_StartItem ();
	qc::cu_StartItem();
	// }
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_powerup_envirosuit ()
{
	float *const qg = qcvm->globals;
	qc::cu_powerup_envirosuit (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void cu_powerup_invulnerability ()
{
	float *const qg = qcvm->globals;
	qc::cu_powerup_invulnerability (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void cu_powerup_invisibility ()
{
	float *const qg = qcvm->globals;
	qc::cu_powerup_invisibility (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void cu_powerup_super_damage ()
{
	float *const qg = qcvm->globals;
	qc::cu_powerup_super_damage (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void cu_powerup_touch ()
{
	float *const qg = qcvm->globals;
	qc::cu_powerup_touch ();
	QCPP_DONEG();
}
void cu_precache_invulnerability ()
{
	float *const qg = qcvm->globals;
	qc::cu_precache_invulnerability ();
	QCPP_DONEG();
}
void cu_item_artifact_invulnerability ()
{
	float *const qg = qcvm->globals;
	qc::cu_item_artifact_invulnerability ();
	QCPP_DONEG();
}
void cu_precache_envirosuit ()
{
	float *const qg = qcvm->globals;
	qc::cu_precache_envirosuit ();
	QCPP_DONEG();
}
void cu_item_artifact_envirosuit ()
{
	float *const qg = qcvm->globals;
	qc::cu_item_artifact_envirosuit ();
	QCPP_DONEG();
}
void cu_precache_invisibility ()
{
	float *const qg = qcvm->globals;
	qc::cu_precache_invisibility ();
	QCPP_DONEG();
}
void cu_item_artifact_invisibility ()
{
	float *const qg = qcvm->globals;
	qc::cu_item_artifact_invisibility ();
	QCPP_DONEG();
}
void cu_precache_super_damage ()
{
	float *const qg = qcvm->globals;
	qc::cu_precache_super_damage ();
	QCPP_DONEG();
}
void cu_item_artifact_super_damage ()
{
	float *const qg = qcvm->globals;
	qc::cu_item_artifact_super_damage ();
	QCPP_DONEG();
}
} // namespace qct
