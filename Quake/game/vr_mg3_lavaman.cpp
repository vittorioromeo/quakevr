// vr_mg3_lavaman.cpp -- the game code of QuakeC's vr_mg3_lavaman.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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

namespace
{
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG3_LavaMan_Available = 8796;
constexpr int lavaman_force_death = 8797;
constexpr int MG3_LavaManDamage = 8798;
constexpr int MG3_LavaMan_Spawn = 8799;
constexpr int monster_lava_man_mg3 = 8800;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm boss1_death_wav {61930}; // "boss1/death.wav"
constexpr game::StrImm boss1_out1_wav {61922}; // "boss1/out1.wav"
constexpr game::StrImm boss1_pain_wav {61941}; // "boss1/pain.wav"
constexpr game::StrImm boss1_sight1_wav {61923}; // "boss1/sight1.wav"
constexpr game::StrImm boss1_throw_wav {61934}; // "boss1/throw.wav"
constexpr game::StrImm dawn_of_the_machine {56928}; // "Dawn of the Machine"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm hiplaser {55221}; // "hiplaser"
constexpr game::StrImm misc_power_wav {55499}; // "misc/power.wav"
constexpr game::StrImm monster_boss {53517}; // "monster_boss"
constexpr game::StrImm monster_lava_man {53859}; // "monster_lava_man"
constexpr game::StrImm owned_mg3_progs_lavaman_mdl {56463}; // "owned/mg3/progs/lavaman.mdl"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_lavaball_mdl {56721}; // "progs/lavaball.mdl"
constexpr game::StrImm weapons_rocket1i_wav {56741}; // "weapons/rocket1i.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_mg3_lavaman.qc:28
float MG3_LavaMan_Available ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_LavaMan_Available);
	float t0;
	// return fileexists("owned/mg3/progs/lavaman.mdl") && fileexists("progs/lavaball.mdl");
	t0 = bi::fileexists (qstr::owned_mg3_progs_lavaman_mdl);
	if (t0 != 0.0f)
	{
		bi::fileexists (qstr::progs_lavaball_mdl);
	}
	return t0 && F (OFS_RETURN);
}

// vr_mg3_lavaman.qc:34
void lavaman_force_death ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_force_death);
	const Ent self = game::self ();
	// if(self.health <= 0)
	if (self->health <= 0.0f)
	{
		// return;
		return;
	}
	// self.takedamage = DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// self.health = 0;
	self.set (&qfields::health, 0.0f);
	// killed_monsters = killed_monsters + 1;
	G->killed_monsters = G->killed_monsters + 1.0f;
	// WriteByte(MSG_ALL, SVC_KILLEDMONSTER);
	qc::WriteByte (to::everyone (), G->SVC_KILLEDMONSTER_);
	// SUB_UseTargets();
	qc::SUB_UseTargets ();
	// self.use = SUB_Null;
	self.set (&qfields::use, G->SUB_Null);
	// lavaman_death1();
	game::playFrame (G->lavaman_death1, self);
	// };
}

// vr_mg3_lavaman.qc:49
float MG3_LavaManDamage (Ent, Ent inflictor, Ent attacker, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_LavaManDamage);
	float t5 = F (86383); // (read before written on a path: the VM's slot)
	int t0;
	// if(attacker.classname == "monster_boss")
	if (QCPP_SEQ (E (attacker)->classname, qstr::monster_boss))
	{
		// return 0;
		return 0.0f;
	}
	// if(inflictor.classname == "hiplaser")
	if (QCPP_SEQ (E (inflictor)->classname, qstr::hiplaser))
	{
		// return damage;
		return damage;
	}
	// if(attacker.classname == "player" && hit_kind == QVR_HITKIND_SHOT && hit_hand >= 0 &&
	t0 = QI (QCPP_SEQ (E (attacker)->classname, qstr::player) && (G->hit_kind == G->AID_LAVA_NAILS_));
	t0 = QI (QF (t0) && (G->hit_hand >= 0.0f));
	if (t0)
	{
		// VRGetEntWeapon(attacker, hit_hand) == WID_LIGHTNING)
		t5 = ((E (attacker)->weapon * (G->hit_hand != G->cVR_OffHand)) +
		      (E (attacker)->weapon2 * (G->hit_hand == G->cVR_OffHand))) == 11.0f;
	}
	if (QF (t0) && t5)
	{
		// return damage;
		return damage;
	}
	// return damage * 0.8;
	return damage * 0.800000012f;
}

// vr_mg3_lavaman.qc:62
void MG3_LavaMan_Spawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_LavaMan_Spawn);
	float t0;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// if(!VR_Pack_RequireSpawn(MG3_LavaMan_Available(), "Dawn of the Machine")) return;
	t0 = qc::VR_Pack_RequireSpawn (self, qc::MG3_LavaMan_Available (), qstr::dawn_of_the_machine);
	if (!QI (t0))
	{
		return;
	}
	// precache_model("owned/mg3/progs/lavaman.mdl");
	bi::precache_model (qstr::owned_mg3_progs_lavaman_mdl);
	// precache_model("progs/lavaball.mdl");
	bi::precache_model (qstr::progs_lavaball_mdl);
	// precache_sound("weapons/rocket1i.wav");
	bi::precache_sound (qstr::weapons_rocket1i_wav);
	// precache_sound("boss1/out1.wav");
	bi::precache_sound (qstr::boss1_out1_wav);
	// precache_sound("boss1/sight1.wav");
	bi::precache_sound (qstr::boss1_sight1_wav);
	// precache_sound("misc/power.wav");
	bi::precache_sound (qstr::misc_power_wav);
	// precache_sound("boss1/throw.wav");
	bi::precache_sound (qstr::boss1_throw_wav);
	// precache_sound("boss1/pain.wav");
	bi::precache_sound (qstr::boss1_pain_wav);
	// precache_sound("boss1/death.wav");
	bi::precache_sound (qstr::boss1_death_wav);
	// self.classname = "monster_lava_man";
	self.set (&qfields::classname, qstr::monster_lava_man);
	// self.mg3_lavaman = TRUE;
	self.set (&qfields::mg3_lavaman, G->TRUE_);
	// monster_add_to_counter();
	qc::monster_add_to_counter (self);
	// if(self.targetname != "")
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		// self.use = lavaman_awake;
		self.set (&qfields::use, G->lavaman_awake);
		// return;
		return;
	}
	// lavaman_awake();
	qc::lavaman_awake (self);
	// };
}

/*QUAKED monster_lava_man_mg3 (1 0 0) (-32 -32 -24) (32 32 64) Ambush
Dawn of the Machine's lava man (needs the owned Dawn of the Machine data, else nothing spawns; in Dawn of the Machine's maps every monster_lava_man is this one): it stays at the lava's surface, rises when its trigger fires (with a targetname; else at once), throws lava balls standing, takes 0.8 of anything but the lightning gun and the laser cannon, and dies when used again.
*/
// vr_mg3_lavaman.qc:98
void monster_lava_man_mg3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_lava_man_mg3);
	// self.mg3_lavaman = TRUE;
	self.set (&qfields::mg3_lavaman, G->TRUE_);
	// MG3_LavaMan_Spawn();
	qc::MG3_LavaMan_Spawn (self);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG3_LavaMan_Available ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_LavaMan_Available ();
}
void lavaman_force_death ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_force_death ();
	QCPP_DONEG ();
}
void MG3_LavaManDamage ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_LavaManDamage (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3));
}
void MG3_LavaMan_Spawn ()
{
	float* const qg = qcvm->globals;
	qc::MG3_LavaMan_Spawn (game::self ());
	QCPP_DONEG ();
}
void monster_lava_man_mg3 ()
{
	float* const qg = qcvm->globals;
	qc::monster_lava_man_mg3 (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
