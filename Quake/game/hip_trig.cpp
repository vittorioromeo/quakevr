// hip_trig.cpp -- the game code of QuakeC's hip_trig.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
constexpr int precache_sound = 18;
constexpr int dprint = 22;
constexpr int remove = 14;
constexpr int localcmd = 39;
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// hip_trig.qc:11
void keytrigger_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::keytrigger_use, 3);
	const Ent self = game::self ();
	int t0;
	// if(activator.classname != "player")
	if (QI(QCPP_SNE(E(G->activator)->classname, QSTR(53483, "player"))))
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
	t0 = QI(qc::VR_ItemUtil_EntHasItem(G->activator.ofs (), self->vr_itemId));
	if (!t0)
	{
		// if(self.message != "")
		if (QI(QCPP_SNE(self->message, QSTR(53425, ""))))
		{
			// centerprint(activator, self.message);
			qc::centerprint(G->activator.ofs (), QI(self->message.bits ()));
			// else
			// if(self.owner.vr_itemId == IID_KEY1)
		}
		else if (E(self->owner)->vr_itemId == G->AID_LAVA_NAILS_)
		{
			// if(world.worldtype == 2)
			switch (qcpp_case(E(G->world)->worldtype))
			{
			case 2:
				// centerprint(activator, "You need the silver keycard");
				qc::centerprint(G->activator.ofs (), QSTR(56691, "You need the silver keycard"));
				// else if(world.worldtype == 1)
				break;
			case 1:
				// centerprint(activator, "You need the silver runekey");
				qc::centerprint(G->activator.ofs (), QSTR(56692, "You need the silver runekey"));
				// else if(world.worldtype == 0)
				break;
			case 0:
				// centerprint(activator, "You need the silver key");
				qc::centerprint(G->activator.ofs (), QSTR(56693, "You need the silver key"));
				break;
			}
			// else
			// if(world.worldtype == 2)
		}
		else if (E(G->world)->worldtype == 2.0f)
		{
			// centerprint(activator, "You need the gold keycard");
			qc::centerprint(G->activator.ofs (), QSTR(56694, "You need the gold keycard"));
			// else if(world.worldtype == 1)
		}
		else if (E(G->world)->worldtype == 1.0f)
		{
			// centerprint(activator, "You need the gold runekey");
			qc::centerprint(G->activator.ofs (), QSTR(56695, "You need the gold runekey"));
			// else if(world.worldtype == 0)
		}
		else if (E(G->world)->worldtype == 0.0f)
		{
			// centerprint(activator, "You need the gold key");
			qc::centerprint(G->activator.ofs (), QSTR(56696, "You need the gold key"));
		}
		// sound(self, CHAN_VOICE, self.noise3, 1, ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise3.bits ()), 1.0f, G->TRUE_);
		// return;
		return;
	}
	// VR_ItemUtil_EntDelItem(activator, self.vr_itemId);
	qc::VR_ItemUtil_EntDelItem(G->activator.ofs (), self->vr_itemId);
	// self.touch = SUB_Null;
	self.set (&qfields::touch, G->SUB_Null);
	// self.use = SUB_Null;
	self.set (&qfields::use, G->SUB_Null);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = SUB_Remove;
	self.set (&qfields::think, G->SUB_Remove);
	// self.message = "";
	self.set (&qfields::message, game::Str (QSTR(53425, "")));
	// sound(self, CHAN_VOICE, self.noise4, 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise4.bits ()), 1.0f, G->TRUE_);
	// SUB_UseTargets();
	qc::SUB_UseTargets();
	// };
}

// hip_trig.qc:80
void keytrigger_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::keytrigger_touch, 2);
	// activator = other;
	G->activator = G->other;
	// keytrigger_use();
	QCPP_CALL(378276, 0, qct::keytrigger_use);
	// };
}

/*QUAKED trigger_usekey (0 .5 0) ? USE_GOLD_KEY
Variable sized single use trigger that requires a key to trigger targets.  Must be targeted at one or more entities.

"message" is printed when the trigger is touched without having the right key.
*/
// hip_trig.qc:92
void trigger_usekey ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_usekey, 5);
	const Ent self = game::self ();
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/doors/basetry.wav", "sound/doors/baseuse.wav", "sound/doors/medtry.wav", "sound/doors/meduse.wav") && VR_Has4("sound/doo
	t0 = qc::VR_Has4(QSTR(62290, "sound/doors/basetry.wav"), QSTR(62291, "sound/doors/baseuse.wav"), QSTR(62292, "sound/doors/medtry.wav"), QSTR(62293, "sound/doors/meduse.wav"));
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qc::VR_Has4(QSTR(62294, "sound/doors/runetry.wav"), QSTR(62295, "sound/doors/runeuse.wav"), QSTR(53425, ""), QSTR(53425, ""));
	}
	t0 = qc::VR_Pack_RequireSpawn(float(t0 && F(OFS_RETURN)), QSTR(62108, "Hipnotic"));
	if (!QI(t0))
	{
		return;
	}
	// if(world.worldtype == 0)
	switch (qcpp_case(E(G->world)->worldtype))
	{
	case 0:
		// precache_sound("doors/medtry.wav");
		QBUILTIN(qb::precache_sound, QSTR(55514, "doors/medtry.wav"));
		// precache_sound("doors/meduse.wav");
		QBUILTIN(qb::precache_sound, QSTR(55515, "doors/meduse.wav"));
		// self.noise3 = "doors/medtry.wav";
		self.set (&qfields::noise3, game::Str (QSTR(55514, "doors/medtry.wav")));
		// self.noise4 = "doors/meduse.wav";
		self.set (&qfields::noise4, game::Str (QSTR(55515, "doors/meduse.wav")));
		// else if(world.worldtype == 1)
		break;
	case 1:
		// precache_sound("doors/runetry.wav");
		QBUILTIN(qb::precache_sound, QSTR(55512, "doors/runetry.wav"));
		// precache_sound("doors/runeuse.wav");
		QBUILTIN(qb::precache_sound, QSTR(55513, "doors/runeuse.wav"));
		// self.noise3 = "doors/runetry.wav";
		self.set (&qfields::noise3, game::Str (QSTR(55512, "doors/runetry.wav")));
		// self.noise4 = "doors/runeuse.wav";
		self.set (&qfields::noise4, game::Str (QSTR(55513, "doors/runeuse.wav")));
		// else if(world.worldtype == 2)
		break;
	case 2:
		// precache_sound("doors/basetry.wav");
		QBUILTIN(qb::precache_sound, QSTR(55510, "doors/basetry.wav"));
		// precache_sound("doors/baseuse.wav");
		QBUILTIN(qb::precache_sound, QSTR(55511, "doors/baseuse.wav"));
		// self.noise3 = "doors/basetry.wav";
		self.set (&qfields::noise3, game::Str (QSTR(55510, "doors/basetry.wav")));
		// self.noise4 = "doors/baseuse.wav";
		self.set (&qfields::noise4, game::Str (QSTR(55511, "doors/baseuse.wav")));
		// else
		// dprint("no worldtype set!\n");
		break;
	default:
		QBUILTIN(qb::dprint, QSTR(56701, "no worldtype set!\n"));
		// if(self.spawnflags & USE_GOLD_KEY)
		break;
	}
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.vr_itemId = IID_KEY2;
		self.set (&qfields::vr_itemId, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// else
		// self.vr_itemId = IID_KEY1;
	}
	else
	{
		self.set (&qfields::vr_itemId, G->AID_LAVA_NAILS_);
		// self.use = keytrigger_use;
	}
	self.set (&qfields::use, G->keytrigger_use);
	// self.touch = keytrigger_touch;
	self.set (&qfields::touch, G->keytrigger_touch);
	// InitTrigger();
	qc::InitTrigger();
	// };
}

// hip_trig.qc:137
void remove_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::remove_touch, 5);
	const Ent self = game::self ();
	// if(other.flags & self.cnt)
	if ((float)((int)E(G->other)->flags & (int)self->cnt) != 0.0f)
	{
		// return;
		return;
	}
	// other.touch = SUB_Null;
	Ent (G->other).set (&qfields::touch, G->SUB_Null);
	// other.model = "";
	Ent (G->other).set (&qfields::model, game::Str (QSTR(53425, "")));
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
}

/*QUAKED trigger_remove(.5 .5 .5) ? ignoremonsters ignoreplayers
Variable sized trigger that removes the thing
that touches it.  Does not affect monsters or
players.
*/
// hip_trig.qc:153
void trigger_remove ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_remove, 6);
	const Ent self = game::self ();
	// self.cnt = FL_CLIENT|FL_MONSTER;
	self.set (&qfields::cnt, 40.0f);
	// if(self.spawnflags & 1)
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		// self.cnt = self.cnt - FL_MONSTER;
		self.set (&qfields::cnt, self->cnt - G->FL_MONSTER_);
	}
	// if(self.spawnflags & 2)
	if ((float)((int)self->spawnflags & (int)2.0f) != 0.0f)
	{
		// self.cnt = self.cnt - FL_CLIENT;
		self.set (&qfields::cnt, self->cnt - G->FL_CLIENT_);
	}
	// InitTrigger();
	qc::InitTrigger();
	// self.touch = remove_touch;
	self.set (&qfields::touch, G->remove_touch);
	// };
}

// hip_trig.qc:172
void trigger_gravity_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_gravity_touch, 3);
	const Ent self = game::self ();
	// if(other.classname != "player")
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player"))))
	{
		// return;
		return;
	}
	// if(self.gravity == -1)
	if (self->gravity == -1.0f)
	{
		// other.gravity = 1.0;
		Ent (G->other).set (&qfields::gravity, 1.0f);
		// };
		return;
	}
	// other.gravity = self.gravity;
	Ent (G->other).set (&qfields::gravity, self->gravity);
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
void trigger_setgravity ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_setgravity, 1);
	const Ent self = game::self ();
	// InitTrigger();
	qc::InitTrigger();
	// self.touch = trigger_gravity_touch;
	self.set (&qfields::touch, G->trigger_gravity_touch);
	// if(!self.gravity)
	if (!QI(self->gravity))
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
void trigger_command_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_command_use, 3);
	const Ent self = game::self ();
	// if(self.message != NULLSTR)
	if (QI(QCPP_SNE(self->message, I(616))))
	{
		// localcmd(self.message);
		QBUILTIN(qb::localcmd, self->message.bits ());
	}
	// };
}

/*QUAKED trigger_command (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
 When triggered, stuffs a command into the console to allow map
 designers to set server variables.

 "message" is the command to send to the console.
*/
// hip_trig.qc:222
void trigger_command ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_command, 5);
	const Ent self = game::self ();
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
	const FnFrame frame (fnum::trigger_decoy_touch, 3);
	const Ent self = game::self ();
	// if(other.classname != "monster_decoy")
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53626, "monster_decoy"))))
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
	qc::SUB_UseTargets();
	// };
}

/*QUAKED trigger_decoy_use (.5 .5 .5) ?
 only the decoy player can trigger this
 once triggers, all targets are used
*/
// hip_trig.qc:244
void trigger_decoy_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_decoy_use, 2);
	const Ent self = game::self ();
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// InitTrigger();
	qc::InitTrigger();
	// self.touch = trigger_decoy_touch;
	self.set (&qfields::touch, G->trigger_decoy_touch);
	// };
}

// hip_trig.qc:256
void trigger_waterfall_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_waterfall_touch, 3);
	const Ent self = game::self ();
	float t0, t1, t2;
	// if(!(other.flags & FL_CLIENT))
	if (!QI((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_)))
	{
		// return;
		return;
	}
	// other.velocity = other.velocity + self.movedir;
	Ent (G->other).set (&qfields::velocity, E(G->other)->velocity + self->movedir);
	// other.velocity_x = other.velocity_x + self.count * (random() - 0.5);
	t0 = E(G->other)->velocity.x;
	t1 = self->count;
	t2 = qbi::random() - 0.5f;
	t0 = t0 + (t1 * t2);
	QSETF(G->other, fld::velocity, 378461, t0);
	// other.velocity_y = other.velocity_y + self.count * (random() - 0.5);
	t0 = E(G->other)->velocity.y;
	t1 = self->count;
	t2 = qbi::random() - 0.5f;
	t0 = t0 + (t1 * t2);
	QSETF(G->other, fld::velocity_y, 378469, t0);
	// };
}

/*QUAKED trigger_waterfall (.2 .5 .2) ?
 Pushes the player in the direction specified by angles.

 "speed" is the strength of the push (default 50).
 "count" amount of random xy movement to add to velocity (default 100).
*/
// hip_trig.qc:276
void trigger_waterfall ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_waterfall, 1);
	const Ent self = game::self ();
	glm::vec3 v0;
	// InitTrigger();
	qc::InitTrigger();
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
	float *const qg = qcvm->globals;
	qc::keytrigger_use ();
	QCPP_DONEG();
}
void keytrigger_touch ()
{
	float *const qg = qcvm->globals;
	qc::keytrigger_touch ();
	QCPP_DONEG();
}
void trigger_usekey ()
{
	float *const qg = qcvm->globals;
	qc::trigger_usekey ();
	QCPP_DONEG();
}
void remove_touch ()
{
	float *const qg = qcvm->globals;
	qc::remove_touch ();
	QCPP_DONEG();
}
void trigger_remove ()
{
	float *const qg = qcvm->globals;
	qc::trigger_remove ();
	QCPP_DONEG();
}
void trigger_gravity_touch ()
{
	float *const qg = qcvm->globals;
	qc::trigger_gravity_touch ();
	QCPP_DONEG();
}
void trigger_setgravity ()
{
	float *const qg = qcvm->globals;
	qc::trigger_setgravity ();
	QCPP_DONEG();
}
void trigger_command_use ()
{
	float *const qg = qcvm->globals;
	qc::trigger_command_use ();
	QCPP_DONEG();
}
void trigger_command ()
{
	float *const qg = qcvm->globals;
	qc::trigger_command ();
	QCPP_DONEG();
}
void trigger_decoy_touch ()
{
	float *const qg = qcvm->globals;
	qc::trigger_decoy_touch ();
	QCPP_DONEG();
}
void trigger_decoy_use ()
{
	float *const qg = qcvm->globals;
	qc::trigger_decoy_use ();
	QCPP_DONEG();
}
void trigger_waterfall_touch ()
{
	float *const qg = qcvm->globals;
	qc::trigger_waterfall_touch ();
	QCPP_DONEG();
}
void trigger_waterfall ()
{
	float *const qg = qcvm->globals;
	qc::trigger_waterfall ();
	QCPP_DONEG();
}
} // namespace qct
