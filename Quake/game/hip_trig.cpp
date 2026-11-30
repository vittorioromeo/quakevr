// hip_trig.cpp -- the game code of QuakeC's hip_trig.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/hip.h"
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
constexpr int attack_finished = 475;
constexpr int touch = 42;
constexpr int use = 43;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int message = 99;
constexpr int noise3 = 104;
constexpr int noise4 = 514;
constexpr int vr_itemId = 119;
constexpr int model = 29;
constexpr int cnt = 519;
constexpr int gravity = 2784;
constexpr int velocity = 16;
constexpr int velocity_y = 17;
constexpr int count = 527;
constexpr int movedir = 96;
} // namespace fld
namespace qb
{
constexpr int precache_sound = 18;
constexpr int dprint = 22;
constexpr int remove = 14;
constexpr int localcmd = 39;
} // namespace qb
} // namespace

namespace qc
{

// hip_trig.qc:11
void keytrigger_use ()
{
	QCPP_ENTERF(7102, 3);
	int t0;
	// if(activator.classname != "player")
	if (QI(QCPP_SNE(E(G->activator)->classname, QSTR(53483, "player"))))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.attack_finished > time)
	if (E(G->self)->attack_finished > G->time)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.attack_finished = time + 2;
	QSETF(G->self, fld::attack_finished, 378187, G->time + 2.0f);
	// if(!VR_ItemUtil_EntHasItem(activator, self.vr_itemId))
	t0 = QI(qc::VR_ItemUtil_EntHasItem(G->activator, E(G->self)->vr_itemId));
	if (!t0)
	{
		// if(self.message != "")
		if (QI(QCPP_SNE(E(G->self)->message, QSTR(53425, ""))))
		{
			// centerprint(activator, self.message);
			qc::centerprint(G->activator, QI(QF(E(G->self)->message)));
			// else
			// if(self.owner.vr_itemId == IID_KEY1)
		}
		else if (E(E(G->self)->owner)->vr_itemId == G->AID_LAVA_NAILS_)
		{
			// if(world.worldtype == 2)
			switch (qcpp_case(E(G->world)->worldtype))
			{
			case 2:
				// centerprint(activator, "You need the silver keycard");
				qc::centerprint(G->activator, QSTR(56691, "You need the silver keycard"));
				// else if(world.worldtype == 1)
				break;
			case 1:
				// centerprint(activator, "You need the silver runekey");
				qc::centerprint(G->activator, QSTR(56692, "You need the silver runekey"));
				// else if(world.worldtype == 0)
				break;
			case 0:
				// centerprint(activator, "You need the silver key");
				qc::centerprint(G->activator, QSTR(56693, "You need the silver key"));
				break;
			}
			// else
			// if(world.worldtype == 2)
		}
		else if (E(G->world)->worldtype == 2.0f)
		{
			// centerprint(activator, "You need the gold keycard");
			qc::centerprint(G->activator, QSTR(56694, "You need the gold keycard"));
			// else if(world.worldtype == 1)
		}
		else if (E(G->world)->worldtype == 1.0f)
		{
			// centerprint(activator, "You need the gold runekey");
			qc::centerprint(G->activator, QSTR(56695, "You need the gold runekey"));
			// else if(world.worldtype == 0)
		}
		else if (E(G->world)->worldtype == 0.0f)
		{
			// centerprint(activator, "You need the gold key");
			qc::centerprint(G->activator, QSTR(56696, "You need the gold key"));
		}
		// sound(self, CHAN_VOICE, self.noise3, 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise3)), 1.0f, G->TRUE_);
		// return;
		QCPP_LEAVE(); return;
	}
	// VR_ItemUtil_EntDelItem(activator, self.vr_itemId);
	qc::VR_ItemUtil_EntDelItem(G->activator, E(G->self)->vr_itemId);
	// self.touch = SUB_Null;
	QSETI(G->self, fld::touch, 378256, G->SUB_Null);
	// self.use = SUB_Null;
	QSETI(G->self, fld::use, 378258, G->SUB_Null);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 378261, G->time + 0.100000001f);
	// self.think = SUB_Remove;
	QSETI(G->self, fld::think, 378263, G->SUB_Remove);
	// self.message = "";
	QSETI(G->self, fld::message, 378265, QSTR(53425, ""));
	// sound(self, CHAN_VOICE, self.noise4, 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise4)), 1.0f, G->TRUE_);
	// SUB_UseTargets();
	qc::SUB_UseTargets();
	// };
	QCPP_LEAVE(); return;
}

// hip_trig.qc:80
void keytrigger_touch ()
{
	QCPP_ENTERF(7103, 2);
	// activator = other;
	G->activator = G->other;
	// keytrigger_use();
	QCPP_CALL(378276, 0, qct::keytrigger_use);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED trigger_usekey (0 .5 0) ? USE_GOLD_KEY
Variable sized single use trigger that requires a key to trigger targets.  Must be targeted at one or more entities.

"message" is printed when the trigger is touched without having the right key.
*/
// hip_trig.qc:92
void trigger_usekey ()
{
	QCPP_ENTERF(7104, 5);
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
		QCPP_LEAVE(); return;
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
		QSETI(G->self, fld::noise3, 378304, QSTR(55514, "doors/medtry.wav"));
		// self.noise4 = "doors/meduse.wav";
		QSETI(G->self, fld::noise4, 378306, QSTR(55515, "doors/meduse.wav"));
		// else if(world.worldtype == 1)
		break;
	case 1:
		// precache_sound("doors/runetry.wav");
		QBUILTIN(qb::precache_sound, QSTR(55512, "doors/runetry.wav"));
		// precache_sound("doors/runeuse.wav");
		QBUILTIN(qb::precache_sound, QSTR(55513, "doors/runeuse.wav"));
		// self.noise3 = "doors/runetry.wav";
		QSETI(G->self, fld::noise3, 378316, QSTR(55512, "doors/runetry.wav"));
		// self.noise4 = "doors/runeuse.wav";
		QSETI(G->self, fld::noise4, 378318, QSTR(55513, "doors/runeuse.wav"));
		// else if(world.worldtype == 2)
		break;
	case 2:
		// precache_sound("doors/basetry.wav");
		QBUILTIN(qb::precache_sound, QSTR(55510, "doors/basetry.wav"));
		// precache_sound("doors/baseuse.wav");
		QBUILTIN(qb::precache_sound, QSTR(55511, "doors/baseuse.wav"));
		// self.noise3 = "doors/basetry.wav";
		QSETI(G->self, fld::noise3, 378328, QSTR(55510, "doors/basetry.wav"));
		// self.noise4 = "doors/baseuse.wav";
		QSETI(G->self, fld::noise4, 378330, QSTR(55511, "doors/baseuse.wav"));
		// else
		// dprint("no worldtype set!\n");
		break;
	default:
		QBUILTIN(qb::dprint, QSTR(56701, "no worldtype set!\n"));
		// if(self.spawnflags & USE_GOLD_KEY)
		break;
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.vr_itemId = IID_KEY2;
		QSETF(G->self, fld::vr_itemId, 378339, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// else
		// self.vr_itemId = IID_KEY1;
	}
	else
	{
		QSETF(G->self, fld::vr_itemId, 378342, G->AID_LAVA_NAILS_);
		// self.use = keytrigger_use;
	}
	QSETI(G->self, fld::use, 378344, G->keytrigger_use);
	// self.touch = keytrigger_touch;
	QSETI(G->self, fld::touch, 378346, G->keytrigger_touch);
	// InitTrigger();
	qc::InitTrigger();
	// };
	QCPP_LEAVE(); return;
}

// hip_trig.qc:137
void remove_touch ()
{
	QCPP_ENTERF(7105, 5);
	// if(other.flags & self.cnt)
	if ((float)((int)E(G->other)->flags & (int)E(G->self)->cnt) != 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// other.touch = SUB_Null;
	QSETI(G->other, fld::touch, 378356, G->SUB_Null);
	// other.model = "";
	QSETI(G->other, fld::model, 378358, QSTR(53425, ""));
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED trigger_remove(.5 .5 .5) ? ignoremonsters ignoreplayers
Variable sized trigger that removes the thing
that touches it.  Does not affect monsters or
players.
*/
// hip_trig.qc:153
void trigger_remove ()
{
	QCPP_ENTERF(7106, 6);
	// self.cnt = FL_CLIENT|FL_MONSTER;
	QSETF(G->self, fld::cnt, 378363, 40.0f);
	// if(self.spawnflags & 1)
	if ((float)((int)E(G->self)->spawnflags & (int)1.0f) != 0.0f)
	{
		// self.cnt = self.cnt - FL_MONSTER;
		QSETF(G->self, fld::cnt, 378371, E(G->self)->cnt - G->FL_MONSTER_);
	}
	// if(self.spawnflags & 2)
	if ((float)((int)E(G->self)->spawnflags & (int)2.0f) != 0.0f)
	{
		// self.cnt = self.cnt - FL_CLIENT;
		QSETF(G->self, fld::cnt, 378379, E(G->self)->cnt - G->FL_CLIENT_);
	}
	// InitTrigger();
	qc::InitTrigger();
	// self.touch = remove_touch;
	QSETI(G->self, fld::touch, 378382, G->remove_touch);
	// };
	QCPP_LEAVE(); return;
}

// hip_trig.qc:172
void trigger_gravity_touch ()
{
	QCPP_ENTERF(7107, 3);
	// if(other.classname != "player")
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player"))))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.gravity == -1)
	if (E(G->self)->gravity == -1.0f)
	{
		// other.gravity = 1.0;
		QSETF(G->other, fld::gravity, 378392, 1.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// other.gravity = self.gravity;
	QSETF(G->other, fld::gravity, 378396, E(G->self)->gravity);
	// };
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(7108, 1);
	// InitTrigger();
	qc::InitTrigger();
	// self.touch = trigger_gravity_touch;
	QSETI(G->self, fld::touch, 378400, G->trigger_gravity_touch);
	// if(!self.gravity)
	if (!QI(E(G->self)->gravity))
	{
		// self.gravity = -1;
		QSETF(G->self, fld::gravity, 378404, -1.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// self.gravity = ((self.gravity - 1) / 100);
	QSETF(G->self, fld::gravity, 378410, (E(G->self)->gravity - 1.0f) / 100.0f);
	// };
	QCPP_LEAVE(); return;
}

// hip_trig.qc:209
void trigger_command_use ()
{
	QCPP_ENTERF(7109, 3);
	// if(self.message != NULLSTR)
	if (QI(QCPP_SNE(E(G->self)->message, I(616))))
	{
		// localcmd(self.message);
		QBUILTIN(qb::localcmd, QF(E(G->self)->message));
	}
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED trigger_command (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
 When triggered, stuffs a command into the console to allow map
 designers to set server variables.

 "message" is the command to send to the console.
*/
// hip_trig.qc:222
void trigger_command ()
{
	QCPP_ENTERF(7110, 5);
	// self.use = oncount_use;
	QSETI(G->self, fld::use, 378419, G->oncount_use);
	// self.think = SUB_Null;
	QSETI(G->self, fld::think, 378421, G->SUB_Null);
	// };
	QCPP_LEAVE(); return;
}

// hip_trig.qc:229
void trigger_decoy_touch ()
{
	QCPP_ENTERF(7111, 3);
	// if(other.classname != "monster_decoy")
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53626, "monster_decoy"))))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.touch = SUB_Null;
	QSETI(G->self, fld::touch, 378428, G->SUB_Null);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 378431, G->time + 0.100000001f);
	// self.think = SUB_Remove;
	QSETI(G->self, fld::think, 378433, G->SUB_Remove);
	// SUB_UseTargets();
	qc::SUB_UseTargets();
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED trigger_decoy_use (.5 .5 .5) ?
 only the decoy player can trigger this
 once triggers, all targets are used
*/
// hip_trig.qc:244
void trigger_decoy_use ()
{
	QCPP_ENTERF(7112, 2);
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// InitTrigger();
	qc::InitTrigger();
	// self.touch = trigger_decoy_touch;
	QSETI(G->self, fld::touch, 378443, G->trigger_decoy_touch);
	// };
	QCPP_LEAVE(); return;
}

// hip_trig.qc:256
void trigger_waterfall_touch ()
{
	QCPP_ENTERF(7113, 3);
	float t0, t1, t2;
	// if(!(other.flags & FL_CLIENT))
	if (!QI((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_)))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// other.velocity = other.velocity + self.movedir;
	QSETV3(G->other, fld::velocity, 378453, E(G->other)->velocity + E(G->self)->movedir);
	// other.velocity_x = other.velocity_x + self.count * (random() - 0.5);
	t0 = E(G->other)->velocity.x;
	t1 = E(G->self)->count;
	t2 = qbi::random() - 0.5f;
	t0 = t0 + (t1 * t2);
	QSETF(G->other, fld::velocity, 378461, t0);
	// other.velocity_y = other.velocity_y + self.count * (random() - 0.5);
	t0 = E(G->other)->velocity.y;
	t1 = E(G->self)->count;
	t2 = qbi::random() - 0.5f;
	t0 = t0 + (t1 * t2);
	QSETF(G->other, fld::velocity_y, 378469, t0);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED trigger_waterfall (.2 .5 .2) ?
 Pushes the player in the direction specified by angles.

 "speed" is the strength of the push (default 50).
 "count" amount of random xy movement to add to velocity (default 100).
*/
// hip_trig.qc:276
void trigger_waterfall ()
{
	QCPP_ENTERF(7114, 1);
	glm::vec3 v0;
	// InitTrigger();
	qc::InitTrigger();
	// self.touch = trigger_waterfall_touch;
	QSETI(G->self, fld::touch, 378473, G->trigger_waterfall_touch);
	// if(self.count == 0)
	if (E(G->self)->count == 0.0f)
	{
		// self.count = 100;
		QSETF(G->self, fld::count, 378478, 100.0f);
	}
	// if(self.speed == 0)
	if (E(G->self)->speed == 0.0f)
	{
		// self.movedir = self.movedir * 50;
		QSETV3(G->self, fld::movedir, 378485, E(G->self)->movedir * 50.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// self.movedir = self.movedir * self.speed;
	v0 = E(G->self)->movedir * E(G->self)->speed;
	QSETV3(G->self, fld::movedir, 378491, v0);
	// };
	QCPP_LEAVE(); return;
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
