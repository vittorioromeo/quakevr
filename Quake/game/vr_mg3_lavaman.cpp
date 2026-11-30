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
constexpr int fileexists = 301;
constexpr int remove = 14;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_mg3_lavaman.qc:28
float MG3_LavaMan_Available ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_LavaMan_Available, 2);
	float t0;
	// return fileexists("owned/mg3/progs/lavaman.mdl") && fileexists("progs/lavaball.mdl");
	t0 = QBUILTINF(qb::fileexists, QSTR(56463, "owned/mg3/progs/lavaman.mdl"));
	if (t0 != 0.0f)
	{
		QBUILTIN(qb::fileexists, QSTR(56721, "progs/lavaball.mdl"));
	}
	return t0 && F(OFS_RETURN);
}

// vr_mg3_lavaman.qc:34
void lavaman_force_death ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_force_death, 3);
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
	qc::WriteByte(G->VR_ATT_DAGGER_, G->SVC_KILLEDMONSTER_);
	// SUB_UseTargets();
	qc::SUB_UseTargets();
	// self.use = SUB_Null;
	self.set (&qfields::use, G->SUB_Null);
	// lavaman_death1();
	qc::lavaman_death1();
	// };
}

// vr_mg3_lavaman.qc:49
float MG3_LavaManDamage (int, int inflictor, int attacker, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_LavaManDamage, 3);
	float t5 = F(86383); // (read before written on a path: the VM's slot)
	int t0;
	// if(attacker.classname == "monster_boss")
	if (QCPP_SEQ(E(attacker)->classname, QSTR(53517, "monster_boss")))
	{
		// return 0;
		return 0.0f;
	}
	// if(inflictor.classname == "hiplaser")
	if (QCPP_SEQ(E(inflictor)->classname, QSTR(55221, "hiplaser")))
	{
		// return damage;
		return damage;
	}
	// if(attacker.classname == "player" && hit_kind == QVR_HITKIND_SHOT && hit_hand >= 0 &&
	t0 = QI(QCPP_SEQ(E(attacker)->classname, QSTR(53483, "player")) && (G->hit_kind == G->AID_LAVA_NAILS_));
	t0 = QI(QF(t0) && (G->hit_hand >= 0.0f));
	if (t0)
	{
		// VRGetEntWeapon(attacker, hit_hand) == WID_LIGHTNING)
		t5 = ((E(attacker)->weapon * (G->hit_hand != G->cVR_OffHand)) + (E(attacker)->weapon2 * (G->hit_hand == G->cVR_OffHand))) == 11.0f;
	}
	if (QF(t0) && t5)
	{
		// return damage;
		return damage;
	}
	// return damage * 0.8;
	return damage * 0.800000012f;
}

// vr_mg3_lavaman.qc:62
void MG3_LavaMan_Spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_LavaMan_Spawn, 1);
	const Ent self = game::self ();
	float t0;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// if(!VR_Pack_RequireSpawn(MG3_LavaMan_Available(), "Dawn of the Machine")) return;
	t0 = qc::VR_Pack_RequireSpawn(qc::MG3_LavaMan_Available(), QSTR(56928, "Dawn of the Machine"));
	if (!QI(t0))
	{
		return;
	}
	// precache_model("owned/mg3/progs/lavaman.mdl");
	QBUILTIN(qb::precache_model, QSTR(56463, "owned/mg3/progs/lavaman.mdl"));
	// precache_model("progs/lavaball.mdl");
	QBUILTIN(qb::precache_model, QSTR(56721, "progs/lavaball.mdl"));
	// precache_sound("weapons/rocket1i.wav");
	QBUILTIN(qb::precache_sound, QSTR(56741, "weapons/rocket1i.wav"));
	// precache_sound("boss1/out1.wav");
	QBUILTIN(qb::precache_sound, QSTR(61922, "boss1/out1.wav"));
	// precache_sound("boss1/sight1.wav");
	QBUILTIN(qb::precache_sound, QSTR(61923, "boss1/sight1.wav"));
	// precache_sound("misc/power.wav");
	QBUILTIN(qb::precache_sound, QSTR(55499, "misc/power.wav"));
	// precache_sound("boss1/throw.wav");
	QBUILTIN(qb::precache_sound, QSTR(61934, "boss1/throw.wav"));
	// precache_sound("boss1/pain.wav");
	QBUILTIN(qb::precache_sound, QSTR(61941, "boss1/pain.wav"));
	// precache_sound("boss1/death.wav");
	QBUILTIN(qb::precache_sound, QSTR(61930, "boss1/death.wav"));
	// self.classname = "monster_lava_man";
	self.set (&qfields::classname, game::Str (QSTR(53859, "monster_lava_man")));
	// self.mg3_lavaman = TRUE;
	self.set (&qfields::mg3_lavaman, G->TRUE_);
	// monster_add_to_counter();
	qc::monster_add_to_counter();
	// if(self.targetname != "")
	if (QI(QCPP_SNE(self->targetname, QSTR(53425, ""))))
	{
		// self.use = lavaman_awake;
		self.set (&qfields::use, G->lavaman_awake);
		// return;
		return;
	}
	// lavaman_awake();
	qc::lavaman_awake();
	// };
}

/*QUAKED monster_lava_man_mg3 (1 0 0) (-32 -32 -24) (32 32 64) Ambush
Dawn of the Machine's lava man (needs the owned Dawn of the Machine data, else nothing spawns; in Dawn of the Machine's maps every monster_lava_man is this one): it stays at the lava's surface, rises when its trigger fires (with a targetname; else at once), throws lava balls standing, takes 0.8 of anything but the lightning gun and the laser cannon, and dies when used again.
*/
// vr_mg3_lavaman.qc:98
void monster_lava_man_mg3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_lava_man_mg3, 3);
	const Ent self = game::self ();
	// self.mg3_lavaman = TRUE;
	self.set (&qfields::mg3_lavaman, G->TRUE_);
	// MG3_LavaMan_Spawn();
	qc::MG3_LavaMan_Spawn();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG3_LavaMan_Available ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG3_LavaMan_Available ();
}
void lavaman_force_death ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_force_death ();
	QCPP_DONEG();
}
void MG3_LavaManDamage ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG3_LavaManDamage (I(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2), F(OFS_PARM3));
}
void MG3_LavaMan_Spawn ()
{
	float *const qg = qcvm->globals;
	qc::MG3_LavaMan_Spawn ();
	QCPP_DONEG();
}
void monster_lava_man_mg3 ()
{
	float *const qg = qcvm->globals;
	qc::monster_lava_man_mg3 ();
	QCPP_DONEG();
}
} // namespace qct
