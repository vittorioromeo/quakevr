// vr_armedgrunt_altammo.cpp -- altammo (his words 2026-12-04: "I think it would also be cool if enemies could spawn with
// alternative ammo types (lava nails, multi rockets, plasma cells) and use them. There would be a configurable small chance
// of that happening that increases with chosen difficulty skill (or arena wave for the arena mode)."), hand-written C++.
//
// An armed humanoid whose weapon takes an alternative ammo (the player's own second ammo: QVR_WPNFLAG_USE_SECONDARY_AMMO;
// a nailgun, the super nailgun or the nail pistol: lava nails; the rocket launcher: multi rockets; the grenade launcher:
// multi grenades; the lightning gun: plasma; where the game has them, VR_Pack_WeaponFlags) spawns loaded with it by a
// chance: vr_agrunt_altammo_chance x the skill (0 Easy, 1 Normal, 2 Hard, 3 Nightmare), or in the arena
// vr_agrunt_altammo_wave x the wave, at most vr_agrunt_altammo_max. The roll is the replacements' own seeded sequence
// (VR_AGR_SeedOf: the map, where it stands, its kind; the arena's wave too) with the game's random left as it was: the
// same with the seed, in SP and MP. The toolgun's Alt Ammo (qvr::agaltammo::toolgunForce) loads it or not, no roll.
// Loaded, its weapon record carries the flag as the player's does: its shot is that ammo's (VR_AG_ShootProp), its reloads
// and its dropped gun keep it (VR_AG_DropHeld: CreateThrownWeapon's flags), and a gun it picks up keeps what it was
// loaded with. An AD upgrade (the Plasma Gun) or a Dwell variant fires its own shot: none.
#include "game_rt.h"
#include "game_bi.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr.h"
#include "gview/vr_armedgrunt_altammo.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"
#include "cvar.h"
#include "../vr/cvars/vr_cvars_agrunt.hpp"
#include "../vr/vr_agaltammo.hpp"

#include <math.h>

int qvr::agaltammo::toolgunForce = -1;

namespace
{
using game::Ent;

constexpr int kSecondary = 1; // QVR_WPNFLAG_USE_SECONDARY_AMMO
constexpr float kSeedKind = 950.0f; // its roll's own sequence (the bayonet's is 900 + its kind)

// The vr_agrunt_test tests written before altammo (each but its own, 277) spawn their guns plain: the chance set aside
// while one runs, -1 not set aside.
float chanceKeptForTests = -1.0f;

// Its sequence's roll: the replacements' seeded sequence (vr_armedrepl.cpp), theirs kept as it was.
float SeededRoll (Ent g)
{
	QCPP_VM ();
	const float k1 = G->vr_agr_s1, k2 = G->vr_agr_s2, k3 = G->vr_agr_s3;
	const float wave = G->vr_ar_hold_roll != 0.0f ? G->ar_wave : 0.0f;
	glm::vec3 seed = qc::VR_AGR_SeedOf (g, kSeedKind + E (g)->vr_ag_kind + 16.0f * wave);
	// (where it stands with its signs too: VR_AGR_SeedOf's is the same at mirrored spots; never its entity number, which
	// differs from run to run)
	const glm::vec3 o = E (g)->origin;
	seed.y = fmodf (seed.y + fabsf (rintf (o.x * 3.0f + o.y * 5.0f + o.z * 11.0f)), 30011.0f);
	qc::VR_AGR_SeedSet (seed);
	const float r = qc::VR_AGR_Rand ();
	G->vr_agr_s1 = k1;
	G->vr_agr_s2 = k2;
	G->vr_agr_s3 = k3;
	return r;
}
} // namespace

namespace qc
{

AltAmmoStats altAmmoStats;

float VR_AG_AltAmmoTakes (float wid, Ent inst)
{
	QCPP_VM ();
	const int w = (int)wid;
	if (w != 6 && w != 7 && w != 29 && w != 8 && w != 10 && w != 11) // (the nailguns, the nail pistol, GL, RL, LG)
	{
		return 0.0f;
	}
	if (inst && (E (inst)->wi_adup != 0.0f || E (inst)->wi_dwvar != 0.0f))
	{
		return 0.0f; // (AD's Plasma Gun, Dwell's variants: their own shot)
	}
	if (((int)qc::VR_Pack_WeaponFlags (wid, (float)kSecondary) & kSecondary) == 0)
	{
		return 0.0f; // (not in this game: no mission pack's lava nails, multi rockets or plasma)
	}
	const float alt = qc::WeaponIdToAmmoId (wid, (float)kSecondary);
	return alt != 0.0f && alt != qc::WeaponIdToAmmoId (wid, 0.0f) ? 1.0f : 0.0f;
}

float VR_AG_AltAmmoChance (float skill, float arena, float wave)
{
	const float most = qbi::min_ (1.0f, qbi::max_ (0.0f, qvr::vr_agrunt_altammo_max.value));
	float c = 0.0f;
	if (arena != 0.0f)
	{
		c = qvr::vr_agrunt_altammo_wave.value * qbi::max_ (1.0f, wave);
	}
	else
	{
		c = qvr::vr_agrunt_altammo_chance.value * qbi::min_ (3.0f, qbi::max_ (0.0f, (float)(int)skill));
	}
	return qbi::min_ (most, qbi::max_ (0.0f, c));
}

void VR_AG_AltAmmoRoll (Ent g, float want, float* flags, Ent inst, float want2, float* flags2)
{
	QCPP_VM ();
	const bool first = want > 0.0f && ((int)*flags & kSecondary) == 0 && VR_AG_AltAmmoTakes (want, inst) != 0.0f;
	bool second = false;
	if (want2 > 0.0f && ((int)*flags2 & kSecondary) == 0 && qc::VR_AG_Decode (want2) != 0.0f && G->vr_ag_dec_up == 0.0f)
	{
		second = VR_AG_AltAmmoTakes (G->vr_ag_dec_wid, G->world) != 0.0f;
	}
	if (!first && !second)
	{
		return;
	}
	const int force = qvr::agaltammo::toolgunForce;
	float chance = 1.0f, r = 0.0f;
	if (force >= 0)
	{
		if (force == 0)
		{
			return;
		}
	}
	else
	{
		chance = VR_AG_AltAmmoChance (G->skill, G->vr_ar_hold_roll, G->ar_wave);
		if (chance <= 0.0f)
		{
			return;
		}
		altAmmoStats.rolled++;
		r = SeededRoll (g);
		if (r >= chance)
		{
			Con_DPrintf ("altammo: entity %d (weapon %g) rolled %.3f, not under %.3f: plain\n",
			             NUM_FOR_EDICT (g.ed ()),
			             want,
			             r,
			             chance);
			return;
		}
	}
	if (first)
	{
		*flags = (float)((int)*flags | kSecondary);
	}
	if (second)
	{
		*flags2 = (float)((int)*flags2 | kSecondary);
	}
	altAmmoStats.loaded++;
	Con_DPrintf ("altammo: entity %d (kind %g) spawns with its alternative ammo (weapon %g%s%s, %s %.3f < %.3f)\n",
	             NUM_FOR_EDICT (g.ed ()),
	             E (g)->vr_ag_kind,
	             want,
	             second ? ", its left hand's too" : "",
	             first ? "" : " plain",
	             force >= 0                   ? "the toolgun's"
	             : G->vr_ar_hold_roll != 0.0f ? "the wave's"
	                                          : "the skill's",
	             r,
	             chance);
}

void VR_AG_AltAmmoTestsBegin (float t)
{
	if (t == 277.0f || chanceKeptForTests >= 0.0f)
	{
		return;
	}
	chanceKeptForTests = qvr::vr_agrunt_altammo_chance.value;
	Cvar_SetValueQuick (&qvr::vr_agrunt_altammo_chance, 0.0f);
}

void VR_AG_AltAmmoTestsEnd ()
{
	if (chanceKeptForTests < 0.0f)
	{
		return;
	}
	Cvar_SetValueQuick (&qvr::vr_agrunt_altammo_chance, chanceKeptForTests);
	chanceKeptForTests = -1.0f;
}

} // namespace qc
