// vr_mg3_lavaman.cpp -- the game code of QuakeC's vr_mg3_lavaman.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_mg3.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/rogue_lavaman.h"
#include "decls/vr.h"
#include "gview/vr_mg3_lavaman.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"
#include "vr/vr_weapon_ids.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG3_LavaMan_Available = 8796;
constexpr int lavaman_force_death = 8797;
constexpr int MG3_LavaManDamage = 8798;
constexpr int MG3_LavaMan_Spawn = 8799;
constexpr int monster_lava_man_mg3 = 8800;
constexpr int SUB_Null = 879;
constexpr int lavaman_death1 = 7527;
constexpr int lavaman_awake = 7539;
} // namespace fnum
using game::Ent;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_mg3_lavaman.qc:28
float MG3_LavaMan_Available ()
{
	QCPP_FN (MG3_LavaMan_Available);
	float t0 = bi::fileexists (QS ("owned/mg3/progs/lavaman.mdl"));
	if (t0 != 0.0f)
	{
		bi::fileexists (QS ("progs/lavaball.mdl"));
	}
	return t0 && F (OFS_RETURN);
}

// vr_mg3_lavaman.qc:34
void lavaman_force_death ()
{
	QCPP_FN (lavaman_force_death);
	const Ent self = game::self ();
	if (self->health <= 0.0f)
	{
		return;
	}
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
	self.set (&qfields::health, 0.0f);
	G->killed_monsters = G->killed_monsters + 1.0f;
	qc::WriteByte (to::everyone (), qk::SVC_KILLEDMONSTER);
	qc::SUB_UseTargets ();
	self.set (&qfields::use, game::Fn (fnum::SUB_Null));
	game::playFrame (game::Fn (fnum::lavaman_death1), self);
}

// vr_mg3_lavaman.qc:49
float MG3_LavaManDamage (Ent, Ent inflictor, Ent attacker, float damage)
{
	QCPP_FN (MG3_LavaManDamage);
	if (QCPP_SEQ (E (attacker)->classname, QS ("monster_boss")))
	{
		return 0.0f;
	}
	if (QCPP_SEQ (E (inflictor)->classname, QS ("hiplaser")))
	{
		return damage;
	}
	if (QCPP_SEQ (E (attacker)->classname, QS ("player")) && (G->hit_kind == qk::QVR_HITKIND_SHOT) &&
	    (G->hit_hand >= 0.0f) &&
	    (((E (attacker)->weapon * (G->hit_hand != 0.0f)) + (E (attacker)->weapon2 * (G->hit_hand == 0.0f))) == WID_LIGHTNING))
	{
		return damage;
	}
	return damage * 0.800000012f;
}

// vr_mg3_lavaman.qc:62
void MG3_LavaMan_Spawn (Ent self)
{
	QCPP_FN (MG3_LavaMan_Spawn);
	if (qc::VR_SF_SpawnInhibited (self) != 0.0f)
	{
		return;
	}
	if (G->deathmatch != 0.0f)
	{
		bi::remove (self);
		return;
	}
	if (!QI (qc::VR_Pack_RequireSpawn (self, qc::MG3_LavaMan_Available (), QS ("Dawn of the Machine"))))
	{
		return;
	}
	bi::precache_model (QS ("owned/mg3/progs/lavaman.mdl"));
	bi::precache_model (QS ("progs/lavaball.mdl"));
	bi::precache_sound (QS ("weapons/rocket1i.wav"));
	bi::precache_sound (QS ("boss1/out1.wav"));
	bi::precache_sound (QS ("boss1/sight1.wav"));
	bi::precache_sound (QS ("misc/power.wav"));
	bi::precache_sound (QS ("boss1/throw.wav"));
	bi::precache_sound (QS ("boss1/pain.wav"));
	bi::precache_sound (QS ("boss1/death.wav"));
	self.set (&qfields::classname, QS ("monster_lava_man"));
	self.set (&qfields::mg3_lavaman, 1.0f);
	qc::monster_add_to_counter (self);
	if (QI (QCPP_SNE (self->targetname, QS (""))))
	{
		self.set (&qfields::use, game::Fn (fnum::lavaman_awake));
		return;
	}
	qc::lavaman_awake (self);
}

/*QUAKED monster_lava_man_mg3 (1 0 0) (-32 -32 -24) (32 32 64) Ambush
Dawn of the Machine's lava man (needs the owned Dawn of the Machine data, else nothing spawns; in Dawn of the Machine's maps every monster_lava_man is this one): it stays at the lava's surface, rises when its trigger fires (with a targetname; else at once), throws lava balls standing, takes 0.8 of anything but the lightning gun and the laser cannon, and dies when used again.
*/
// vr_mg3_lavaman.qc:98
void monster_lava_man_mg3 (Ent self)
{
	QCPP_FN (monster_lava_man_mg3);
	self.set (&qfields::mg3_lavaman, 1.0f);
	qc::MG3_LavaMan_Spawn (self);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
