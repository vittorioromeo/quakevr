// honey_monsters.cpp -- the game code of QuakeC's honey_monsters.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/honey.h"
#include "decls/base.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_mg.h"
#include "gview/honey_monsters.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int teleport_glitter = 8402;
constexpr int monster_add_to_counter = 8403;
constexpr int monster_SPAWNFLAG_REMOVE_CORPSE = 8404;
constexpr int monster_check_remove_corpse = 8405;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm monster_zombie {53635}; // "monster_zombie"
constexpr game::StrImm player {53483}; // "player"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// honey_monsters.qc:2
void teleport_glitter (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::teleport_glitter);
	// spawn_tdeath(self.origin, self);
	qc::spawn_tdeath (self->origin, self);
	// if(self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN_TFOG)
	if ((float)((int)self->spawnflags & (int)qk::SPAWNFLAG_TRIGGER_SPAWN_TFOG) != 0.0f)
	{
		// spawn_tfog(self.origin);
		qc::spawn_tfog (self->origin);
	}
	// };
}

// honey_monsters.qc:11
void monster_add_to_counter (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_add_to_counter);
	float t0, t1;
	// if(MG_WorldCampaign() && self.classname == "monster_zombie" && (self.spawnflags & 1)) return;
	t0 = qc::MG_WorldCampaign ();
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = QCPP_SEQ (self->classname, qstr::monster_zombie);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = (float)((int)self->spawnflags & (int)1.0f);
	}
	if (t0 && t1)
	{
		return;
	}
	// if(!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE)){
	t0 = !qc::VR_OtherFlags ();
	if (QI (t0))
	{
		t1 = (float)((int)self->spawnflags & (int)qk::SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE);
	}
	if (t0 && t1)
	{
		// if(self.cnt != -1){
		if (self->cnt != -1.0f)
		{
			// total_monsters = total_monsters + self.cnt + 1;
			G->total_monsters = (G->total_monsters + self->cnt) + 1.0f;
			// }else{
			return;
		}
		// return;
		return;
	}
	// total_monsters = total_monsters + 1;
	G->total_monsters = G->total_monsters + 1.0f;
	// }
}

// honey_monsters.qc:33
void monster_SPAWNFLAG_REMOVE_CORPSE (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_SPAWNFLAG_REMOVE_CORPSE);
	// VR_Head_StopFlies(self); // QVR: a head's flies would loop on where it lay
	qc::VR_Head_StopFlies (self);
	// SUB_Remove();
	qc::SUB_Remove (self);
	// }
}

// honey_monsters.qc:52
void monster_check_remove_corpse ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_check_remove_corpse);
	const Ent self = game::self ();
	float t0, t1;
	int player;
	// if(VR_OtherFlags() || !(self.spawnflags & SPAWNFLAG_REMOVE_CORPSE)) { return; }
	t0 = qc::VR_OtherFlags ();
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = !(float)((int)self->spawnflags & (int)qk::SPAWNFLAG_REMOVE_CORPSE);
	}
	if (t0 || t1)
	{
		return;
	}
	// player = VR_Player();
	player = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// while (player)
	for (;;)
	{
		frame.loop ();
		if (!player)
			break;
		// if(canSee(player, self)) {
		t0 = qc::canSee (Ent (player), G->self) != 0.0f;
		if (QI (t0))
		{
			// self.think = monster_check_remove_corpse;
			self.set (&qfields::think, G->monster_check_remove_corpse);
			// self.nextthink = time + 5;
			self.set (&qfields::nextthink, G->time + 5.0f);
			// return;
			return;
		}
		// player = VR_NextPlayer(player);
		player = bi::find (Ent (player), fld::classname, qstr::player).ofs ();
	}
	// }
	// monster_SPAWNFLAG_REMOVE_CORPSE();
	qc::monster_SPAWNFLAG_REMOVE_CORPSE (self);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void teleport_glitter ()
{
	float* const qg = qcvm->globals;
	qc::teleport_glitter (game::self ());
	QCPP_DONEG ();
}
void monster_add_to_counter ()
{
	float* const qg = qcvm->globals;
	qc::monster_add_to_counter (game::self ());
	QCPP_DONEG ();
}
void monster_SPAWNFLAG_REMOVE_CORPSE ()
{
	float* const qg = qcvm->globals;
	qc::monster_SPAWNFLAG_REMOVE_CORPSE (game::self ());
	QCPP_DONEG ();
}
void monster_check_remove_corpse ()
{
	float* const qg = qcvm->globals;
	qc::monster_check_remove_corpse ();
	QCPP_DONEG ();
}
} // namespace qct
