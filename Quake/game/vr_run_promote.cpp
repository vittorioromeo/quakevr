// vr_run_promote.cpp -- Promote Humanoids (vr_run_promote; runpreset2, his words 2026-12-11: "grunts could become
// enforcers, knights or death knights, enforcers could become knights or death knights, and knights could become death
// knights, while still maintaining the guns they originally spawned with"; docs/vr-port/MUTATORS.md).
//
// A map's humanoid, as it spawns (the engine's ED_LoadFromFile through VR_Run_MonsterSpawning, after Randomized
// Enemies' swap: a swapped-in grunt may be promoted too), climbs the ladder grunt -> enforcer -> knight -> death knight
// one rung a roll while the rolls come up (vr_promote_<setting>_<skill>: Rare, Common, Extreme by the skill; a grunt
// may climb twice or three times). The rolls: the monster's place, the map and its content seed (the run's seed):
// the same map the same all through a run, on every machine. An armed humanoid keeps the gun it would have spawned with:
// the promoted one rolls its weapon as its old kind (vr_run_promo: VR_RunPromote_RollKind, read by the armed
// replacements' VR_AGR_Replace, VR_AKN_Replace and VR_AGR_Resolve), so Randomized Enemy Guns, Ranged Knights and the
// ownership rules work on it as on the grunt it was. A rung whose armed replacements are off (a knight with
// vr_agknight 0) is not climbed to by an armed one (it would drop its gun). Enemy Count's copies take their monster's
// kind and its vr_run_promo (VR_Run_MonsterCopy).
#include "game_rt.h"
#include "decls/vr_run.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "gview/vr_run_promote.h"
#include "game_fields.h"
#include "game_ent.h"
#include "../vr/cvars/vr_cvars_agrunt.hpp"
#include "../vr/cvars/vr_cvars_misc_a.hpp"
#include "../vr/cvars/vr_cvars_run.hpp"
#include "../vr/tunables/vr_tunables_misc_p.hpp"

namespace
{
namespace promote
{
// The ladder: a rung is its armed kind (VR_AM_GRUNT 0, VR_AM_ENFORCER 1, VR_AM_KNIGHT 2, VR_AM_DKNIGHT 3).
constexpr const char* rungClass[] = {"monster_army", "monster_enforcer", "monster_knight", "monster_hell_knight"};
constexpr int rungs = 4;
constexpr float rollSalt = 53.0f; // (VR_RunEnemyRandom_Seed's salt: the swap's is 31)
constexpr int triggerSpawn = 16384 | 32768; // SPAWNFLAG_TRIGGER_SPAWN | SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE

[[nodiscard]] int rungOf (game::Str className)
{
	for (int r = 0; r < rungs; r++)
	{
		if (!ZA_STRCMP (className.c_str (), rungClass[r]))
		{
			return r;
		}
	}
	return -1;
}

// A step's chance: the run's setting (1 Rare, 2 Common, 3 Extreme) by the skill.
[[nodiscard]] float chance (int setting, float skill)
{
	const int s = static_cast<int> (qbi::rint (skill));
	const int sk = s < 0 ? 0 : s > 3 ? 3 : s;
	switch (setting * 4 + sk)
	{
		case 4:
			return qvr::vr_promote_rare_easy.value;
		case 5:
			return qvr::vr_promote_rare_normal.value;
		case 6:
			return qvr::vr_promote_rare_hard.value;
		case 7:
			return qvr::vr_promote_rare_nightmare.value;
		case 8:
			return qvr::vr_promote_common_easy.value;
		case 9:
			return qvr::vr_promote_common_normal.value;
		case 10:
			return qvr::vr_promote_common_hard.value;
		case 11:
			return qvr::vr_promote_common_nightmare.value;
		case 12:
			return qvr::vr_promote_extreme_easy.value;
		case 13:
			return qvr::vr_promote_extreme_normal.value;
		case 14:
			return qvr::vr_promote_extreme_hard.value;
		case 15:
			return qvr::vr_promote_extreme_nightmare.value;
		default:
			return 0.0f;
	}
}

// `e` would spawn as rung r's armed humanoid (VR_AGR_Replace's and VR_AKN_Replace's own rules: the kind's switch, the
// campaign's scope, not AD's own variant, not a trigger's copy or a statue).
[[nodiscard]] bool armedAs (game::Ent e, int r)
{
	const float on = r <= 1 ? qvr::vr_agrunt_repl.value : r == 2 ? qvr::vr_agknight.value : qvr::vr_agdknight.value;
	if (on == 0.0f || qc::VR_AGR_InScope () == 0.0f || qc::VR_AGR_ADVariant (e) != 0.0f)
	{
		return false;
	}
	const int held = triggerSpawn | (r >= 2 ? 2 : 0);
	return qc::VR_OtherFlags () != 0.0f || (static_cast<int> (e->spawnflags) & held) == 0;
}
} // namespace promote
} // namespace

namespace qc
{

void VR_RunPromote_Roll (game::Ent self)
{
	QCPP_VM ();
	self.set (&qfields::vr_run_promo, 0.0f);
	const int pick = static_cast<int> (qvr::vr_run_promote.value);
	const int setting = pick < 0 ? 0 : pick > 3 ? 3 : pick;
	const int from = setting > 0 ? promote::rungOf (self->classname) : -1;
	if (from < 0 || from >= promote::rungs - 1)
	{
		return;
	}
	const int spawnflags = static_cast<int> (self->spawnflags);
	if (qc::AD_Rules () != 0.0f && (spawnflags & 6))
	{
		return; // (AD placed it for its kind's own, as Randomized Enemies leaves it)
	}
	// A knight's spawnflag 2 is a statue (VR_AKN_Replace): never climbed to.
	const int top = (spawnflags & 2) && qc::VR_OtherFlags () == 0.0f ? 1 : promote::rungs - 1;
	const float c = promote::chance (setting, G->skill);
	qc::VR_RunEnemyRandom_Seed (self, promote::rollSalt);
	int to = from;
	while (to < top && qc::VR_RunEnemyRandom_Roll () < c)
	{
		to++;
	}
	const bool armed = promote::armedAs (self, from);
	while (to > from && armed && !promote::armedAs (self, to))
	{
		to--; // (an armed one never becomes a kind that drops its gun)
	}
	if (to <= from)
	{
		return;
	}
	qc::VR_RunEnemyRandom_Become (self, game::Str::engine (promote::rungClass[to]), self->spawnflags);
	self.set (&qfields::vr_run_promo, static_cast<float> (armed ? from + 1 : -(from + 1)));
}

float VR_RunPromote_RollKind (game::Ent e, float kind)
{
	const float promo = e->vr_run_promo;
	return promo > 0.0f ? promo - 1.0f : kind;
}

} // namespace qc
