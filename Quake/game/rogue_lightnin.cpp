// rogue_lightnin.cpp -- the game code of QuakeC's rogue_lightnin.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/rogue.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/weapons.h"
#include "gview/rogue_lightnin.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int targetname = 91;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ltrail_chain = 7541;
constexpr int ltrail_fire = 7542;
constexpr int ltrail_start_fire = 7543;
constexpr int ltrail_start = 7544;
constexpr int ltrail_relay = 7545;
constexpr int ltrail_end = 7546;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm ltrail_end {62407}; // "ltrail_end"
constexpr game::StrImm ltrail_relay {56612}; // "ltrail_relay"
constexpr game::StrImm ltrail_start {56611}; // "ltrail_start"
constexpr game::StrImm rogue {62305}; // "Rogue"
constexpr game::StrImm sound_weapons_lhit_wav {62130}; // "sound/weapons/lhit.wav"
constexpr game::StrImm weapons_lhit_wav {57012}; // "weapons/lhit.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// rogue_lightnin.qc:11
void ltrail_chain ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ltrail_chain);
	const Ent self = game::self ();
	// SUB_UseTargets();
	qc::SUB_UseTargets ();
	// self.think = SUB_Null;
	self.set (&qfields::think, G->SUB_Null);
	// };
}

// rogue_lightnin.qc:18
void ltrail_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ltrail_fire);
	int myTarget;
	// if(self.classname != "ltrail_end")
	if (QI (QCPP_SNE (E (G->self)->classname, qstr::ltrail_end)))
	{
		// sound(self, CHAN_VOICE, "weapons/lhit.wav", 1, ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::weapons_lhit_wav, 1.0f, G->TRUE_);
		// myTarget = find(world, targetname, self.target);
		myTarget = bi::find (G->world, fld::targetname, E (G->self)->target).ofs ();
		// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
		// WriteByte(MSG_BROADCAST, TE_LIGHTNING2);
		qc::WriteByte (to::everyoneLossy (), G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// WriteEntity (MSG_BROADCAST, self);
		qc::WriteEntity (to::everyoneLossy (), G->self);
		// WriteByte(MSG_BROADCAST, 0); /* disambiguator ./
		qc::WriteByte (to::everyoneLossy (), 0.0f);
		// WriteVec3(MSG_BROADCAST, self.origin);
		qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
		// WriteVec3(MSG_BROADCAST, myTarget.origin);
		qc::WriteVec3 (to::everyoneLossy (), E (myTarget)->origin);
		// LightningDamage(self.origin, myTarget.origin, self, self.currentammo);
		qc::LightningDamage (E (G->self)->origin, E (myTarget)->origin, G->self, E (G->self)->currentammo);
	}
	// if(self.items < time)
	if (E (G->self)->items < G->time)
	{
		// self.think = ltrail_chain;
		game::self ().set (&qfields::think, G->ltrail_chain);
		// self.nextthink = time + self.frags;
		game::self ().set (&qfields::nextthink, G->time + E (G->self)->frags);
		// };
		return;
	}
	// self.think = ltrail_fire;
	game::self ().set (&qfields::think, G->ltrail_fire);
	// self.nextthink = time + 0.05;
	game::self ().set (&qfields::nextthink, G->time + 0.0500000007f);
	// };
}

// rogue_lightnin.qc:47
void ltrail_start_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ltrail_start_fire);
	// if(self.spawnflags & LT_TOGGLE)
	if ((float)((int)E (G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// if(other.classname != "ltrail_end")
		if (QI (QCPP_SNE (E (G->other)->classname, qstr::ltrail_end)))
		{
			// if(self.spawnflags & LT_ACTIVE)
			if ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
			{
				// self.spawnflags = self.spawnflags - LT_ACTIVE;
				game::self ().set (&qfields::spawnflags, E (G->self)->spawnflags - G->VR_ATT_DAGGER_);
				// return;
				return;
			}
			// self.spawnflags = self.spawnflags + LT_ACTIVE;
			game::self ().set (&qfields::spawnflags, E (G->self)->spawnflags + G->VR_ATT_DAGGER_);
			// else if(!(self.spawnflags & LT_ACTIVE))
		}
		else if (!QI ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_)))
		{
			// return;
			return;
		}
		// if(self.classname ==  "ltrail_start")
	}
	if (QCPP_SEQ (E (G->self)->classname, qstr::ltrail_start))
	{
		// self.items = time + self.weapon;
		game::self ().set (&qfields::items, G->time + E (G->self)->weapon);
		// ltrail_fire();
		qc::ltrail_fire ();
		// self.ltrailLastUsed = time;
		game::self ().set (&qfields::ltrailLastUsed, G->time);
		// };
		return;
	}
	// else if(self.classname == "ltrail_relay")
	if (QCPP_SEQ (E (G->self)->classname, qstr::ltrail_relay))
	{
		// self.items = time + self.weapon;
		game::self ().set (&qfields::items, G->time + E (G->self)->weapon);
		// ltrail_fire();
		qc::ltrail_fire ();
		// };
		return;
	}
	// self.think = ltrail_chain;
	game::self ().set (&qfields::think, G->ltrail_chain);
	// self.nextthink = time + self.frags;
	game::self ().set (&qfields::nextthink, G->time + E (G->self)->frags);
	// };
}

/*QUAKED ltrail_start (0 1 0) (-8 -8 -8) (8 8 8) LT_TOGGLE
Starting point of a lightning trail.
Set currentammo to amount of damage you want the lightning to do.
Default is 25.

Set frags to amount of time before next item is triggered.
Default is 0.3 seconds.

Set weapon to amount of time to be firing the lightning.
Default is 0.3 seconds.

Set the LT_TOGGLE checkbox if you want the lightning shooter to continuously fire until triggered again.
*/
// rogue_lightnin.qc:105
void ltrail_start (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ltrail_start);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/weapons/lhit.wav", "", "", ""), "Rogue")) { return; }
	t0 = qc::VR_Pack_RequireSpawn (self,
	                               qc::VR_Has4 (qstr::sound_weapons_lhit_wav, qstr::empty, qstr::empty, qstr::empty),
	                               qstr::rogue);
	if (!QI (t0))
	{
		return;
	}
	// self.ltrailLastUsed = time;
	self.set (&qfields::ltrailLastUsed, G->time);
	// precache_sound("weapons/lhit.wav");
	bi::precache_sound (qstr::weapons_lhit_wav);
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.solid = SOLID_BBOX;
	self.set (&qfields::solid, G->VR_ATT_DAGGER_);
	// self.use = ltrail_start_fire;
	self.set (&qfields::use, G->ltrail_start_fire);
	// if(self.currentammo == 0)
	if (self->currentammo == 0.0f)
	{
		// self.currentammo = 25;
		self.set (&qfields::currentammo, 25.0f);
	}
	// if(self.weapon == 0)
	if (self->weapon == 0.0f)
	{
		// self.weapon = 0.3;
		self.set (&qfields::weapon, 0.300000012f);
	}
	// if(self.frags == 0)
	if (self->frags == 0.0f)
	{
		// self.frags = 0.3;
		self.set (&qfields::frags, 0.300000012f);
	}
	// if(self.spawnflags & LT_ACTIVE)
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.items = time + 99999999;
		self.set (&qfields::items, G->time + 100000000.0f);
		// self.think = ltrail_fire;
		self.set (&qfields::think, G->ltrail_fire);
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// };
}

/*QUAKED ltrail_relay (0 1 0) (-8 -8 -8) (8 8 8)
Relay point of a lightning trail.
Set currentammo to amount of damage you want the lightning to do.
Default is 25.

Set frags to amount of time before next item is triggered.
Default is 0.3 seconds.

Set weapon to amount of time to be firing the lightning.
Default is 0.3 seconds.
*/
// rogue_lightnin.qc:144
void ltrail_relay (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ltrail_relay);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/weapons/lhit.wav", "", "", ""), "Rogue")) { return; }
	t0 = qc::VR_Pack_RequireSpawn (self,
	                               qc::VR_Has4 (qstr::sound_weapons_lhit_wav, qstr::empty, qstr::empty, qstr::empty),
	                               qstr::rogue);
	if (!QI (t0))
	{
		return;
	}
	// precache_sound("weapons/lhit.wav");
	bi::precache_sound (qstr::weapons_lhit_wav);
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.solid = SOLID_BBOX;
	self.set (&qfields::solid, G->VR_ATT_DAGGER_);
	// self.use = ltrail_start_fire;
	self.set (&qfields::use, G->ltrail_start_fire);
	// if(self.currentammo == 0)
	if (self->currentammo == 0.0f)
	{
		// self.currentammo = 25;
		self.set (&qfields::currentammo, 25.0f);
	}
	// if(self.weapon == 0)
	if (self->weapon == 0.0f)
	{
		// self.weapon = 0.3;
		self.set (&qfields::weapon, 0.300000012f);
	}
	// if(self.frags == 0)
	if (self->frags == 0.0f)
	{
		// self.frags = 0.3;
		self.set (&qfields::frags, 0.300000012f);
	}
	// };
}

/*QUAKED ltrail_end (0 1 0) (-8 -8 -8) (8 8 8)
Ending point of a lightning trail.
Does not fire any lightning.

Set frags to amount of time before next item is triggered.
Default is 0.3 seconds.
*/
// rogue_lightnin.qc:170
void ltrail_end (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ltrail_end);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/weapons/lhit.wav", "", "", ""), "Rogue")) { return; }
	t0 = qc::VR_Pack_RequireSpawn (self,
	                               qc::VR_Has4 (qstr::sound_weapons_lhit_wav, qstr::empty, qstr::empty, qstr::empty),
	                               qstr::rogue);
	if (!QI (t0))
	{
		return;
	}
	// precache_sound("weapons/lhit.wav");
	bi::precache_sound (qstr::weapons_lhit_wav);
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.solid = SOLID_BBOX;
	self.set (&qfields::solid, G->VR_ATT_DAGGER_);
	// self.use = ltrail_start_fire;
	self.set (&qfields::use, G->ltrail_start_fire);
	// if(self.currentammo == 0)
	if (self->currentammo == 0.0f)
	{
		// self.currentammo = 25;
		self.set (&qfields::currentammo, 25.0f);
	}
	// if(self.weapon == 0)
	if (self->weapon == 0.0f)
	{
		// self.weapon = 0.3;
		self.set (&qfields::weapon, 0.300000012f);
	}
	// if(self.frags == 0)
	if (self->frags == 0.0f)
	{
		// self.frags = 0.3;
		self.set (&qfields::frags, 0.300000012f);
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ltrail_chain ()
{
	float* const qg = qcvm->globals;
	qc::ltrail_chain ();
	QCPP_DONEG ();
}
void ltrail_fire ()
{
	float* const qg = qcvm->globals;
	qc::ltrail_fire ();
	QCPP_DONEG ();
}
void ltrail_start_fire ()
{
	float* const qg = qcvm->globals;
	qc::ltrail_start_fire ();
	QCPP_DONEG ();
}
void ltrail_start ()
{
	float* const qg = qcvm->globals;
	qc::ltrail_start (game::self ());
	QCPP_DONEG ();
}
void ltrail_relay ()
{
	float* const qg = qcvm->globals;
	qc::ltrail_relay (game::self ());
	QCPP_DONEG ();
}
void ltrail_end ()
{
	float* const qg = qcvm->globals;
	qc::ltrail_end (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
