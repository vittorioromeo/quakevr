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
namespace fld
{
constexpr int velocity = 16;
constexpr int velocity_y = 17;
} // namespace fld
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
constexpr int SUB_Null = 879;
constexpr int SUB_Remove = 881;
constexpr int oncount_use = 6501;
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
	if (QI (QCPP_SNE (E (G->activator)->classname, qstr::player)))
	{
		return;
	}
	if (self->attack_finished > G->time)
	{
		return;
	}
	self.set (&qfields::attack_finished, G->time + 2.0f);
	if (!QI (qc::VR_ItemUtil_EntHasItem (G->activator, self->vr_itemId)))
	{
		if (QI (QCPP_SNE (self->message, qstr::empty)))
		{
			qc::centerprint (G->activator, self->message);
		}
		else if (E (self->owner)->vr_itemId == qk::IID_KEY1)
		{
			switch (qcpp_case (E (G->world)->worldtype))
			{
				case 2:
					qc::centerprint (G->activator, qstr::you_need_the_silver_keycard);
					break;
				case 1:
					qc::centerprint (G->activator, qstr::you_need_the_silver_runekey);
					break;
				case 0:
					qc::centerprint (G->activator, qstr::you_need_the_silver_key);
					break;
			}
		}
		else
		{
			switch (qcpp_case (E (G->world)->worldtype))
			{
				case 2:
					qc::centerprint (G->activator, qstr::you_need_the_gold_keycard);
					break;
				case 1:
					qc::centerprint (G->activator, qstr::you_need_the_gold_runekey);
					break;
				case 0:
					qc::centerprint (G->activator, qstr::you_need_the_gold_key);
					break;
			}
		}
		qc::sound (G->self, qk::CHAN_VOICE, self->noise3, 1.0f, qk::ATTN_NORM);
		return;
	}
	qc::VR_ItemUtil_EntDelItem (G->activator, self->vr_itemId);
	self.set (&qfields::touch, game::Fn (fnum::SUB_Null));
	self.set (&qfields::use, game::Fn (fnum::SUB_Null));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	self.set (&qfields::think, game::Fn (fnum::SUB_Remove));
	self.set (&qfields::message, qstr::empty);
	qc::sound (G->self, qk::CHAN_VOICE, self->noise4, 1.0f, qk::ATTN_NORM);
	qc::SUB_UseTargets ();
}

// hip_trig.qc:80
void keytrigger_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::keytrigger_touch);
	G->activator = G->other;
	qc::keytrigger_use ();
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
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/doors/basetry.wav", "sound/doors/baseuse.wav", "sound/doors/medtry.wav", "sound/doors/meduse.wav") && VR_Has4("sound/doo
	float t0 = qc::VR_Has4 (qstr::sound_doors_basetry_wav,
	                        qstr::sound_doors_baseuse_wav,
	                        qstr::sound_doors_medtry_wav,
	                        qstr::sound_doors_meduse_wav);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Has4 (qstr::sound_doors_runetry_wav, qstr::sound_doors_runeuse_wav, qstr::empty, qstr::empty);
	}
	if (!QI (qc::VR_Pack_RequireSpawn (self, float (t0 && F (OFS_RETURN)), qstr::hipnotic)))
	{
		return;
	}
	switch (qcpp_case (E (G->world)->worldtype))
	{
		case 0:
			bi::precache_sound (qstr::doors_medtry_wav);
			bi::precache_sound (qstr::doors_meduse_wav);
			self.set (&qfields::noise3, qstr::doors_medtry_wav);
			self.set (&qfields::noise4, qstr::doors_meduse_wav);
			break;
		case 1:
			bi::precache_sound (qstr::doors_runetry_wav);
			bi::precache_sound (qstr::doors_runeuse_wav);
			self.set (&qfields::noise3, qstr::doors_runetry_wav);
			self.set (&qfields::noise4, qstr::doors_runeuse_wav);
			break;
		case 2:
			bi::precache_sound (qstr::doors_basetry_wav);
			bi::precache_sound (qstr::doors_baseuse_wav);
			self.set (&qfields::noise3, qstr::doors_basetry_wav);
			self.set (&qfields::noise4, qstr::doors_baseuse_wav);
			break;
		default:
			bi::dprint (qstr::no_worldtype_set_nl);
			break;
	}
	if ((float)((int)self->spawnflags & (int)qk::USE_GOLD_KEY) != 0.0f)
	{
		self.set (&qfields::vr_itemId, qk::IID_KEY2);
	}
	else
	{
		self.set (&qfields::vr_itemId, qk::IID_KEY1);
	}
	self.set (&qfields::use, game::Fn (fnum::keytrigger_use));
	self.set (&qfields::touch, game::Fn (fnum::keytrigger_touch));
	qc::InitTrigger (self);
}

// hip_trig.qc:137
void remove_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::remove_touch);
	if ((float)((int)E (G->other)->flags & (int)self->cnt) != 0.0f)
	{
		return;
	}
	G->other.set (&qfields::touch, game::Fn (fnum::SUB_Null));
	G->other.set (&qfields::model, qstr::empty);
	bi::remove (self);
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
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		self.set (&qfields::cnt, self->cnt - qk::FL_MONSTER);
	}
	if ((float)((int)self->spawnflags & (int)2.0f) != 0.0f)
	{
		self.set (&qfields::cnt, self->cnt - qk::FL_CLIENT);
	}
	qc::InitTrigger (self);
	self.set (&qfields::touch, game::Fn (fnum::remove_touch));
}

// hip_trig.qc:172
void trigger_gravity_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_gravity_touch);
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		return;
	}
	if (self->gravity == -1.0f)
	{
		G->other.set (&qfields::gravity, 1.0f);
		return;
	}
	G->other.set (&qfields::gravity, self->gravity);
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
	qc::InitTrigger (self);
	self.set (&qfields::touch, game::Fn (fnum::trigger_gravity_touch));
	if (!QI (self->gravity))
	{
		self.set (&qfields::gravity, -1.0f);
		return;
	}
	self.set (&qfields::gravity, (self->gravity - 1.0f) / 100.0f);
}

// hip_trig.qc:209
void trigger_command_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_command_use);
	if (QI (QCPP_SNE (self->message, I (616))))
	{
		bi::localcmd (self->message);
	}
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
	self.set (&qfields::use, game::Fn (fnum::oncount_use));
	self.set (&qfields::think, game::Fn (fnum::SUB_Null));
}

// hip_trig.qc:229
void trigger_decoy_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_decoy_touch);
	const Ent self = game::self ();
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::monster_decoy)))
	{
		return;
	}
	self.set (&qfields::touch, game::Fn (fnum::SUB_Null));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	self.set (&qfields::think, game::Fn (fnum::SUB_Remove));
	qc::SUB_UseTargets ();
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
	if (G->deathmatch != 0.0f)
	{
		bi::remove (self);
		return;
	}
	qc::InitTrigger (self);
	self.set (&qfields::touch, game::Fn (fnum::trigger_decoy_touch));
}

// hip_trig.qc:256
void trigger_waterfall_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_waterfall_touch);
	if (!QI ((float)((int)E (G->other)->flags & (int)qk::FL_CLIENT)))
	{
		return;
	}
	G->other.set (&qfields::velocity, E (G->other)->velocity + self->movedir);
	QSETF (G->other, fld::velocity, 378461, E (G->other)->velocity.x + (self->count * (qbi::random () - 0.5f)));
	QSETF (G->other, fld::velocity_y, 378469, E (G->other)->velocity.y + (self->count * (qbi::random () - 0.5f)));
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
	qc::InitTrigger (self);
	self.set (&qfields::touch, game::Fn (fnum::trigger_waterfall_touch));
	if (self->count == 0.0f)
	{
		self.set (&qfields::count, 100.0f);
	}
	if (self->speed == 0.0f)
	{
		self.set (&qfields::movedir, self->movedir * 50.0f);
		return;
	}
	glm::vec3 v0 = self->movedir * self->speed;
	self.set (&qfields::movedir, v0);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
