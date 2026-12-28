// rogue_lightnin.cpp -- the game code of QuakeC's rogue_lightnin.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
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
namespace fld
{
constexpr int targetname = 91;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ltrail_chain = 7541;
constexpr int ltrail_fire = 7542;
constexpr int ltrail_start_fire = 7543;
constexpr int ltrail_start = 7544;
constexpr int ltrail_relay = 7545;
constexpr int ltrail_end = 7546;
constexpr int SUB_Null = 879;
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
	qc::SUB_UseTargets ();
	self.set (&qfields::think, game::Fn (fnum::SUB_Null));
}

// rogue_lightnin.qc:18
void ltrail_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ltrail_fire);
	if (QI (QCPP_SNE (E (G->self)->classname, qstr::ltrail_end)))
	{
		qc::sound (G->self, qk::CHAN_VOICE, qstr::weapons_lhit_wav, 1.0f, qk::ATTN_NORM);
		int myTarget = bi::find (G->world, fld::targetname, E (G->self)->target).ofs ();
		qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), TE_LIGHTNING2);
		qc::WriteEntity (to::everyoneLossy (), G->self);
		// WriteByte(MSG_BROADCAST, 0); /* disambiguator ./
		qc::WriteByte (to::everyoneLossy (), 0.0f);
		qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
		qc::WriteVec3 (to::everyoneLossy (), E (myTarget)->origin);
		qc::LightningDamage (E (G->self)->origin, E (myTarget)->origin, G->self, E (G->self)->currentammo);
	}
	if (E (G->self)->items < G->time)
	{
		game::self ().set (&qfields::think, game::Fn (fnum::ltrail_chain));
		game::self ().set (&qfields::nextthink, G->time + E (G->self)->frags);
		return;
	}
	game::self ().set (&qfields::think, game::Fn (fnum::ltrail_fire));
	game::self ().set (&qfields::nextthink, G->time + 0.0500000007f);
}

// rogue_lightnin.qc:47
void ltrail_start_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ltrail_start_fire);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::LT_TOGGLE) != 0.0f)
	{
		if (QI (QCPP_SNE (E (G->other)->classname, qstr::ltrail_end)))
		{
			if ((float)((int)E (G->self)->spawnflags & (int)qk::LT_ACTIVE) != 0.0f)
			{
				game::self ().set (&qfields::spawnflags, E (G->self)->spawnflags - qk::LT_ACTIVE);
				return;
			}
			game::self ().set (&qfields::spawnflags, E (G->self)->spawnflags + qk::LT_ACTIVE);
		}
		else if (!QI ((float)((int)E (G->self)->spawnflags & (int)qk::LT_ACTIVE)))
		{
			return;
		}
	}
	if (QCPP_SEQ (E (G->self)->classname, qstr::ltrail_start))
	{
		game::self ().set (&qfields::items, G->time + E (G->self)->weapon);
		qc::ltrail_fire ();
		game::self ().set (&qfields::ltrailLastUsed, G->time);
		return;
	}
	if (QCPP_SEQ (E (G->self)->classname, qstr::ltrail_relay))
	{
		game::self ().set (&qfields::items, G->time + E (G->self)->weapon);
		qc::ltrail_fire ();
		return;
	}
	game::self ().set (&qfields::think, game::Fn (fnum::ltrail_chain));
	game::self ().set (&qfields::nextthink, G->time + E (G->self)->frags);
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
	if (!QI (qc::VR_Pack_RequireSpawn (self,
	                                   qc::VR_Has4 (qstr::sound_weapons_lhit_wav, qstr::empty, qstr::empty, qstr::empty),
	                                   qstr::rogue)))
	{
		return;
	}
	self.set (&qfields::ltrailLastUsed, G->time);
	bi::precache_sound (qstr::weapons_lhit_wav);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::solid, qk::SOLID_BBOX);
	self.set (&qfields::use, game::Fn (fnum::ltrail_start_fire));
	if (self->currentammo == 0.0f)
	{
		self.set (&qfields::currentammo, 25.0f);
	}
	if (self->weapon == 0.0f)
	{
		self.set (&qfields::weapon, 0.300000012f);
	}
	if (self->frags == 0.0f)
	{
		self.set (&qfields::frags, 0.300000012f);
	}
	if ((float)((int)self->spawnflags & (int)qk::LT_ACTIVE) != 0.0f)
	{
		self.set (&qfields::items, G->time + 100000000.0f);
		self.set (&qfields::think, game::Fn (fnum::ltrail_fire));
		self.set (&qfields::nextthink, G->time + 0.100000001f);
	}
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
	if (!QI (qc::VR_Pack_RequireSpawn (self,
	                                   qc::VR_Has4 (qstr::sound_weapons_lhit_wav, qstr::empty, qstr::empty, qstr::empty),
	                                   qstr::rogue)))
	{
		return;
	}
	bi::precache_sound (qstr::weapons_lhit_wav);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::solid, qk::SOLID_BBOX);
	self.set (&qfields::use, game::Fn (fnum::ltrail_start_fire));
	if (self->currentammo == 0.0f)
	{
		self.set (&qfields::currentammo, 25.0f);
	}
	if (self->weapon == 0.0f)
	{
		self.set (&qfields::weapon, 0.300000012f);
	}
	if (self->frags == 0.0f)
	{
		self.set (&qfields::frags, 0.300000012f);
	}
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
	if (!QI (qc::VR_Pack_RequireSpawn (self,
	                                   qc::VR_Has4 (qstr::sound_weapons_lhit_wav, qstr::empty, qstr::empty, qstr::empty),
	                                   qstr::rogue)))
	{
		return;
	}
	bi::precache_sound (qstr::weapons_lhit_wav);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::solid, qk::SOLID_BBOX);
	self.set (&qfields::use, game::Fn (fnum::ltrail_start_fire));
	if (self->currentammo == 0.0f)
	{
		self.set (&qfields::currentammo, 25.0f);
	}
	if (self->weapon == 0.0f)
	{
		self.set (&qfields::weapon, 0.300000012f);
	}
	if (self->frags == 0.0f)
	{
		self.set (&qfields::frags, 0.300000012f);
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
