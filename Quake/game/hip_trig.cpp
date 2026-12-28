// hip_trig.cpp -- the game code of QuakeC's hip_trig.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/hip.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/hip_trig.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int velocity = 16;
constexpr int velocity_y = 17;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int keytrigger_use = 7102;
constexpr int keytrigger_touch = 7103;
constexpr int trigger_usekey = 7104;
constexpr int remove_touch = 7105;
constexpr int trigger_remove = 7106;
constexpr int trigger_gravity_touch = 7107;
constexpr int trigger_setgravity = 7108;
constexpr int trigger_command_use = 7109;
constexpr int trigger_command = 7110;
constexpr int trigger_decoy_touch = 7111;
constexpr int trigger_decoy_use = 7112;
constexpr int trigger_waterfall_touch = 7113;
constexpr int trigger_waterfall = 7114;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm doors_basetry_wav {55510}; // "doors/basetry.wav"
constexpr game::StrImm doors_baseuse_wav {55511}; // "doors/baseuse.wav"
constexpr game::StrImm doors_medtry_wav {55514}; // "doors/medtry.wav"
constexpr game::StrImm doors_meduse_wav {55515}; // "doors/meduse.wav"
constexpr game::StrImm doors_runetry_wav {55512}; // "doors/runetry.wav"
constexpr game::StrImm doors_runeuse_wav {55513}; // "doors/runeuse.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm hipnotic {62108}; // "Hipnotic"
constexpr game::StrImm monster_decoy {53626}; // "monster_decoy"
constexpr game::StrImm no_worldtype_set_nl {56701}; // "no worldtype set!\n"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm sound_doors_basetry_wav {62290}; // "sound/doors/basetry.wav"
constexpr game::StrImm sound_doors_baseuse_wav {62291}; // "sound/doors/baseuse.wav"
constexpr game::StrImm sound_doors_medtry_wav {62292}; // "sound/doors/medtry.wav"
constexpr game::StrImm sound_doors_meduse_wav {62293}; // "sound/doors/meduse.wav"
constexpr game::StrImm sound_doors_runetry_wav {62294}; // "sound/doors/runetry.wav"
constexpr game::StrImm sound_doors_runeuse_wav {62295}; // "sound/doors/runeuse.wav"
constexpr game::StrImm you_need_the_gold_key {56696}; // "You need the gold key"
constexpr game::StrImm you_need_the_gold_keycard {56694}; // "You need the gold keycard"
constexpr game::StrImm you_need_the_gold_runekey {56695}; // "You need the gold runekey"
constexpr game::StrImm you_need_the_silver_key {56693}; // "You need the silver key"
constexpr game::StrImm you_need_the_silver_keycard {56691}; // "You need the silver keycard"
constexpr game::StrImm you_need_the_silver_runekey {56692}; // "You need the silver runekey"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// hip_trig.qc:11
void keytrigger_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::keytrigger_use);
	const Ent self = game::self ();
	int t0;
	// if(activator.classname != "player")
	if (QI (QCPP_SNE (E (G->activator)->classname, qstr::player)))
	{
		// return;
		return;
	}
	// if(self.attack_finished > time)
	if (self->attack_finished > G->time)
	{
		// return;
		return;
	}
	// self.attack_finished = time + 2;
	self.set (&qfields::attack_finished, G->time + 2.0f);
	// if(!VR_ItemUtil_EntHasItem(activator, self.vr_itemId))
	t0 = QI (qc::VR_ItemUtil_EntHasItem (G->activator, self->vr_itemId));
	if (!t0)
	{
		// if(self.message != "")
		if (QI (QCPP_SNE (self->message, qstr::empty)))
		{
			// centerprint(activator, self.message);
			qc::centerprint (G->activator, self->message);
			// else
			// if(self.owner.vr_itemId == IID_KEY1)
		}
		else if (E (self->owner)->vr_itemId == qk::IID_KEY1)
		{
			// if(world.worldtype == 2)
			switch (qcpp_case (E (G->world)->worldtype))
			{
				case 2:
                // centerprint(activator, "You need the silver keycard");
					qc::centerprint (G->activator, qstr::you_need_the_silver_keycard);
                // else if(world.worldtype == 1)
					break;
				case 1:
                // centerprint(activator, "You need the silver runekey");
					qc::centerprint (G->activator, qstr::you_need_the_silver_runekey);
                // else if(world.worldtype == 0)
					break;
				case 0:
                // centerprint(activator, "You need the silver key");
					qc::centerprint (G->activator, qstr::you_need_the_silver_key);
					break;
			}
			// else
			// if(world.worldtype == 2)
		}
		else
		{
			switch (qcpp_case (E (G->world)->worldtype))
			{
				case 2:
                // centerprint(activator, "You need the gold keycard");
					qc::centerprint (G->activator, qstr::you_need_the_gold_keycard);
                // else if(world.worldtype == 1)
					break;
				case 1:
                // centerprint(activator, "You need the gold runekey");
					qc::centerprint (G->activator, qstr::you_need_the_gold_runekey);
                // else if(world.worldtype == 0)
					break;
				case 0:
                // centerprint(activator, "You need the gold key");
					qc::centerprint (G->activator, qstr::you_need_the_gold_key);
					break;
			}
		}
		// sound(self, CHAN_VOICE, self.noise3, 1, ATTN_NORM);
		qc::sound (G->self, qk::CHAN_VOICE, self->noise3, 1.0f, qk::ATTN_NORM);
		// return;
		return;
	}
	// VR_ItemUtil_EntDelItem(activator, self.vr_itemId);
	qc::VR_ItemUtil_EntDelItem (G->activator, self->vr_itemId);
	// self.touch = SUB_Null;
	self.set (&qfields::touch, G->SUB_Null);
	// self.use = SUB_Null;
	self.set (&qfields::use, G->SUB_Null);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = SUB_Remove;
	self.set (&qfields::think, G->SUB_Remove);
	// self.message = "";
	self.set (&qfields::message, qstr::empty);
	// sound(self, CHAN_VOICE, self.noise4, 1, ATTN_NORM);
	qc::sound (G->self, qk::CHAN_VOICE, self->noise4, 1.0f, qk::ATTN_NORM);
	// SUB_UseTargets();
	qc::SUB_UseTargets ();
	// };
}

// hip_trig.qc:80
void keytrigger_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::keytrigger_touch);
	// activator = other;
	G->activator = G->other;
	// keytrigger_use();
	qc::keytrigger_use ();
	// };
}

/*QUAKED trigger_usekey (0 .5 0) ? USE_GOLD_KEY
Variable sized single use trigger that requires a key to trigger targets.  Must be targeted at one or more entities.

"message" is printed when the trigger is touched without having the right key.
*/
// hip_trig.qc:92
void trigger_usekey (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_usekey);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/doors/basetry.wav", "sound/doors/baseuse.wav", "sound/doors/medtry.wav", "sound/doors/meduse.wav") && VR_Has4("sound/doo
	t0 = qc::VR_Has4 (qstr::sound_doors_basetry_wav,
	                  qstr::sound_doors_baseuse_wav,
	                  qstr::sound_doors_medtry_wav,
	                  qstr::sound_doors_meduse_wav);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Has4 (qstr::sound_doors_runetry_wav, qstr::sound_doors_runeuse_wav, qstr::empty, qstr::empty);
	}
	t0 = qc::VR_Pack_RequireSpawn (self, float (t0 && F (OFS_RETURN)), qstr::hipnotic);
	if (!QI (t0))
	{
		return;
	}
	// if(world.worldtype == 0)
	switch (qcpp_case (E (G->world)->worldtype))
	{
		case 0:
			// precache_sound("doors/medtry.wav");
			bi::precache_sound (qstr::doors_medtry_wav);
			// precache_sound("doors/meduse.wav");
			bi::precache_sound (qstr::doors_meduse_wav);
			// self.noise3 = "doors/medtry.wav";
			self.set (&qfields::noise3, qstr::doors_medtry_wav);
			// self.noise4 = "doors/meduse.wav";
			self.set (&qfields::noise4, qstr::doors_meduse_wav);
			// else if(world.worldtype == 1)
			break;
		case 1:
			// precache_sound("doors/runetry.wav");
			bi::precache_sound (qstr::doors_runetry_wav);
			// precache_sound("doors/runeuse.wav");
			bi::precache_sound (qstr::doors_runeuse_wav);
			// self.noise3 = "doors/runetry.wav";
			self.set (&qfields::noise3, qstr::doors_runetry_wav);
			// self.noise4 = "doors/runeuse.wav";
			self.set (&qfields::noise4, qstr::doors_runeuse_wav);
			// else if(world.worldtype == 2)
			break;
		case 2:
			// precache_sound("doors/basetry.wav");
			bi::precache_sound (qstr::doors_basetry_wav);
			// precache_sound("doors/baseuse.wav");
			bi::precache_sound (qstr::doors_baseuse_wav);
			// self.noise3 = "doors/basetry.wav";
			self.set (&qfields::noise3, qstr::doors_basetry_wav);
			// self.noise4 = "doors/baseuse.wav";
			self.set (&qfields::noise4, qstr::doors_baseuse_wav);
			// else
			// dprint("no worldtype set!\n");
			break;
		default:
			bi::dprint (qstr::no_worldtype_set_nl);
			// if(self.spawnflags & USE_GOLD_KEY)
			break;
	}
	if ((float)((int)self->spawnflags & (int)qk::USE_GOLD_KEY) != 0.0f)
	{
		// self.vr_itemId = IID_KEY2;
		self.set (&qfields::vr_itemId, qk::IID_KEY2);
		// else
		// self.vr_itemId = IID_KEY1;
	}
	else
	{
		self.set (&qfields::vr_itemId, qk::IID_KEY1);
		// self.use = keytrigger_use;
	}
	self.set (&qfields::use, G->keytrigger_use);
	// self.touch = keytrigger_touch;
	self.set (&qfields::touch, G->keytrigger_touch);
	// InitTrigger();
	qc::InitTrigger (self);
	// };
}

// hip_trig.qc:137
void remove_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::remove_touch);
	// if(other.flags & self.cnt)
	if ((float)((int)E (G->other)->flags & (int)self->cnt) != 0.0f)
	{
		// return;
		return;
	}
	// other.touch = SUB_Null;
	G->other.set (&qfields::touch, G->SUB_Null);
	// other.model = "";
	G->other.set (&qfields::model, qstr::empty);
	// remove(self);
	bi::remove (self);
	// };
}

/*QUAKED trigger_remove(.5 .5 .5) ? ignoremonsters ignoreplayers
Variable sized trigger that removes the thing
that touches it.  Does not affect monsters or
players.
*/
// hip_trig.qc:153
void trigger_remove (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_remove);
	// self.cnt = FL_CLIENT|FL_MONSTER;
	self.set (&qfields::cnt, 40.0f);
	// if(self.spawnflags & 1)
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		// self.cnt = self.cnt - FL_MONSTER;
		self.set (&qfields::cnt, self->cnt - qk::FL_MONSTER);
	}
	// if(self.spawnflags & 2)
	if ((float)((int)self->spawnflags & (int)2.0f) != 0.0f)
	{
		// self.cnt = self.cnt - FL_CLIENT;
		self.set (&qfields::cnt, self->cnt - qk::FL_CLIENT);
	}
	// InitTrigger();
	qc::InitTrigger (self);
	// self.touch = remove_touch;
	self.set (&qfields::touch, G->remove_touch);
	// };
}

// hip_trig.qc:172
void trigger_gravity_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_gravity_touch);
	// if(other.classname != "player")
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		// return;
		return;
	}
	// if(self.gravity == -1)
	if (self->gravity == -1.0f)
	{
		// other.gravity = 1.0;
		G->other.set (&qfields::gravity, 1.0f);
		// };
		return;
	}
	// other.gravity = self.gravity;
	G->other.set (&qfields::gravity, self->gravity);
	// };
}

/*QUAKED trigger_setgravity (.5 .5 .5) ?
set the gravity of a player
"gravity" what to set the players gravity to
 - 0 (default) normal gravity
 - 1 no gravity
 - 2 almost no gravity
 - ...
 - 101 normal gravity
 - 102 slightly higher gravity
 - ...
 - 1000 very high gravity
*/
// hip_trig.qc:194
void trigger_setgravity (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_setgravity);
	// InitTrigger();
	qc::InitTrigger (self);
	// self.touch = trigger_gravity_touch;
	self.set (&qfields::touch, G->trigger_gravity_touch);
	// if(!self.gravity)
	if (!QI (self->gravity))
	{
		// self.gravity = -1;
		self.set (&qfields::gravity, -1.0f);
		// };
		return;
	}
	// self.gravity = ((self.gravity - 1) / 100);
	self.set (&qfields::gravity, (self->gravity - 1.0f) / 100.0f);
	// };
}

// hip_trig.qc:209
void trigger_command_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_command_use);
	// if(self.message != NULLSTR)
	if (QI (QCPP_SNE (self->message, I (616))))
	{
		// localcmd(self.message);
		bi::localcmd (self->message);
	}
	// };
}

/*QUAKED trigger_command (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
 When triggered, stuffs a command into the console to allow map
 designers to set server variables.

 "message" is the command to send to the console.
*/
// hip_trig.qc:222
void trigger_command (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_command);
	// self.use = oncount_use;
	self.set (&qfields::use, G->oncount_use);
	// self.think = SUB_Null;
	self.set (&qfields::think, G->SUB_Null);
	// };
}

// hip_trig.qc:229
void trigger_decoy_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_decoy_touch);
	const Ent self = game::self ();
	// if(other.classname != "monster_decoy")
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::monster_decoy)))
	{
		// return;
		return;
	}
	// self.touch = SUB_Null;
	self.set (&qfields::touch, G->SUB_Null);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = SUB_Remove;
	self.set (&qfields::think, G->SUB_Remove);
	// SUB_UseTargets();
	qc::SUB_UseTargets ();
	// };
}

/*QUAKED trigger_decoy_use (.5 .5 .5) ?
 only the decoy player can trigger this
 once triggers, all targets are used
*/
// hip_trig.qc:244
void trigger_decoy_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_decoy_use);
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// InitTrigger();
	qc::InitTrigger (self);
	// self.touch = trigger_decoy_touch;
	self.set (&qfields::touch, G->trigger_decoy_touch);
	// };
}

// hip_trig.qc:256
void trigger_waterfall_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_waterfall_touch);
	float t0, t1, t2;
	// if(!(other.flags & FL_CLIENT))
	if (!QI ((float)((int)E (G->other)->flags & (int)qk::FL_CLIENT)))
	{
		// return;
		return;
	}
	// other.velocity = other.velocity + self.movedir;
	G->other.set (&qfields::velocity, E (G->other)->velocity + self->movedir);
	// other.velocity_x = other.velocity_x + self.count * (random() - 0.5);
	t0 = E (G->other)->velocity.x;
	t1 = self->count;
	t2 = qbi::random () - 0.5f;
	t0 = t0 + (t1 * t2);
	QSETF (G->other, fld::velocity, 378461, t0);
	// other.velocity_y = other.velocity_y + self.count * (random() - 0.5);
	t0 = E (G->other)->velocity.y;
	t1 = self->count;
	t2 = qbi::random () - 0.5f;
	t0 = t0 + (t1 * t2);
	QSETF (G->other, fld::velocity_y, 378469, t0);
	// };
}

/*QUAKED trigger_waterfall (.2 .5 .2) ?
 Pushes the player in the direction specified by angles.

 "speed" is the strength of the push (default 50).
 "count" amount of random xy movement to add to velocity (default 100).
*/
// hip_trig.qc:276
void trigger_waterfall (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_waterfall);
	glm::vec3 v0;
	// InitTrigger();
	qc::InitTrigger (self);
	// self.touch = trigger_waterfall_touch;
	self.set (&qfields::touch, G->trigger_waterfall_touch);
	// if(self.count == 0)
	if (self->count == 0.0f)
	{
		// self.count = 100;
		self.set (&qfields::count, 100.0f);
	}
	// if(self.speed == 0)
	if (self->speed == 0.0f)
	{
		// self.movedir = self.movedir * 50;
		self.set (&qfields::movedir, self->movedir * 50.0f);
		// };
		return;
	}
	// self.movedir = self.movedir * self.speed;
	v0 = self->movedir * self->speed;
	self.set (&qfields::movedir, v0);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void keytrigger_use ()
{
	float* const qg = qcvm->globals;
	qc::keytrigger_use ();
	QCPP_DONEG ();
}
void keytrigger_touch ()
{
	float* const qg = qcvm->globals;
	qc::keytrigger_touch ();
	QCPP_DONEG ();
}
void trigger_usekey ()
{
	float* const qg = qcvm->globals;
	qc::trigger_usekey (game::self ());
	QCPP_DONEG ();
}
void remove_touch ()
{
	float* const qg = qcvm->globals;
	qc::remove_touch (game::self ());
	QCPP_DONEG ();
}
void trigger_remove ()
{
	float* const qg = qcvm->globals;
	qc::trigger_remove (game::self ());
	QCPP_DONEG ();
}
void trigger_gravity_touch ()
{
	float* const qg = qcvm->globals;
	qc::trigger_gravity_touch (game::self ());
	QCPP_DONEG ();
}
void trigger_setgravity ()
{
	float* const qg = qcvm->globals;
	qc::trigger_setgravity (game::self ());
	QCPP_DONEG ();
}
void trigger_command_use ()
{
	float* const qg = qcvm->globals;
	qc::trigger_command_use (game::self ());
	QCPP_DONEG ();
}
void trigger_command ()
{
	float* const qg = qcvm->globals;
	qc::trigger_command (game::self ());
	QCPP_DONEG ();
}
void trigger_decoy_touch ()
{
	float* const qg = qcvm->globals;
	qc::trigger_decoy_touch ();
	QCPP_DONEG ();
}
void trigger_decoy_use ()
{
	float* const qg = qcvm->globals;
	qc::trigger_decoy_use (game::self ());
	QCPP_DONEG ();
}
void trigger_waterfall_touch ()
{
	float* const qg = qcvm->globals;
	qc::trigger_waterfall_touch (game::self ());
	QCPP_DONEG ();
}
void trigger_waterfall ()
{
	float* const qg = qcvm->globals;
	qc::trigger_waterfall (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
