// honey_monsters.cpp -- the game code of QuakeC's honey_monsters.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/honey.h"
#include "decls/base.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_mg.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int think = 44;
constexpr int nextthink = 46;
} // namespace fld
namespace qb
{
constexpr int find = 17;
} // namespace qb
} // namespace

namespace qc
{

// honey_monsters.qc:2
void teleport_glitter ()
{
	QCPP_ENTERF(8402, 3);
	// spawn_tdeath(self.origin, self);
	qc::spawn_tdeath(E(G->self)->origin, G->self);
	// if(self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN_TFOG)
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_) != 0.0f)
	{
		// spawn_tfog(self.origin);
		qc::spawn_tfog(E(G->self)->origin);
	}
	// };
	QCPP_LEAVE(); return;
}

// honey_monsters.qc:11
void monster_add_to_counter ()
{
	QCPP_ENTERF(8403, 1);
	float t0, t1;
	// if(MG_WorldCampaign() && self.classname == "monster_zombie" && (self.spawnflags & 1)) return;
	t0 = qc::MG_WorldCampaign();
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = QCPP_SEQ(E(G->self)->classname, QSTR(53635, "monster_zombie"));
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = (float)((int)E(G->self)->spawnflags & (int)1.0f);
	}
	if (t0 && t1)
	{
		QCPP_LEAVE(); return;
	}
	// if(!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE)){
	t0 = !qc::VR_OtherFlags();
	if (QI(t0))
	{
		t1 = (float)((int)E(G->self)->spawnflags & (int)G->FL_FORCEGRABBABLE_);
	}
	if (t0 && t1)
	{
		// if(self.cnt != -1){
		if (E(G->self)->cnt != -1.0f)
		{
			// total_monsters = total_monsters + self.cnt + 1;
			G->total_monsters = (G->total_monsters + E(G->self)->cnt) + 1.0f;
			// }else{
			goto s398570;
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// total_monsters = total_monsters + 1;
	G->total_monsters = G->total_monsters + 1.0f;
	// }
s398570:
	QCPP_LEAVE(); return;
}

// honey_monsters.qc:33
void monster_SPAWNFLAG_REMOVE_CORPSE ()
{
	QCPP_ENTERF(8404, 2);
	// VR_Head_StopFlies(self); // QVR: a head's flies would loop on where it lay
	I(OFS_PARM0) = G->self;
	QCPP_CALL(398572, 1, qct::VR_Head_StopFlies);
	// SUB_Remove();
	QCPP_CALL(398573, 0, qct::SUB_Remove);
	// }
	QCPP_LEAVE(); return;
}

// honey_monsters.qc:52
void monster_check_remove_corpse ()
{
	QCPP_ENTERF(8405, 1);
	float t0, t1;
	int player;
	// if(VR_OtherFlags() || !(self.spawnflags & SPAWNFLAG_REMOVE_CORPSE)) { return; }
	t0 = qc::VR_OtherFlags();
	t1 = t0 != 0.0f;
	if (!QI(t1))
	{
		t1 = !(float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	}
	if (t0 || t1)
	{
		QCPP_LEAVE(); return;
	}
	// player = VR_Player();
	player = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// while (player)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!player) break;
		// if(canSee(player, self)) {
		t0 = qc::canSee(player, G->self) != 0.0f;
		if (QI(t0))
		{
			// self.think = monster_check_remove_corpse;
			QSETI(G->self, fld::think, 398596, G->monster_check_remove_corpse);
			// self.nextthink = time + 5;
			QSETF(G->self, fld::nextthink, 398599, G->time + 5.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// player = VR_NextPlayer(player);
		player = QBUILTINI(qb::find, player, fld::classname, QSTR(53483, "player"));
	}
	// }
	// monster_SPAWNFLAG_REMOVE_CORPSE();
	qc::monster_SPAWNFLAG_REMOVE_CORPSE();
	// }
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void teleport_glitter ()
{
	float *const qg = qcvm->globals;
	qc::teleport_glitter ();
	QCPP_DONEG();
}
void monster_add_to_counter ()
{
	float *const qg = qcvm->globals;
	qc::monster_add_to_counter ();
	QCPP_DONEG();
}
void monster_SPAWNFLAG_REMOVE_CORPSE ()
{
	float *const qg = qcvm->globals;
	qc::monster_SPAWNFLAG_REMOVE_CORPSE ();
	QCPP_DONEG();
}
void monster_check_remove_corpse ()
{
	float *const qg = qcvm->globals;
	qc::monster_check_remove_corpse ();
	QCPP_DONEG();
}
} // namespace qct
