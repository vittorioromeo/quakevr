// vr_arena_ogre.cpp -- the Survival Arena's ogres: armed ones (monster_vr_ogre, armed kind 6), whatever vr_agogre says
// (docs/vr-port/ARENA_DIRECTOR.md, "The ogres' weapons"). A wave plans an ogre a weapon of those its other foes may
// carry; here it gets its chainsaw or a drill beside it (in its right hand: vr_onesaw.hpp).
#include "game_rt.h"
#include "game_bi.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/vr_arena.h"
#include "decls/vr_armedgrunt.h"
#include "gview/vr_arena_ogre.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_armedkinds.h"
#include "../vr/tunables/vr_tunables_misc_a.hpp"

using game::Ent;

namespace
{
namespace arenaogre
{
constexpr float seedStream = 5000.0f; // its own rolls: the rest of the wave's stay as they were

[[nodiscard]] bool isSaw (float code)
{
	return code == armed::chainsaw || code == qc::VR_ARENA_DRILL;
}

[[nodiscard]] bool oneHanded (float code)
{
	return (static_cast<int> (qc::VR_AM_UiWeapon (armed::ogre, code)) & 2) != 0;
}
} // namespace arenaogre
} // namespace

namespace qc
{

// Whether an ogre may hold `gun` and `gun2` at once: its chainsaw or its drill and any one-handed weapon.
bool VR_ARENA_OgrePairs (float gun, float gun2)
{
	return arenaogre::isSaw (gun) != arenaogre::isSaw (gun2) && arenaogre::oneHanded (arenaogre::isSaw (gun) ? gun2 : gun);
}

// The classic waves' weapon trickle and armour: for the armed humanoids but the ogres, theirs as they were.
bool VR_ARENA_ClassicArms (float kind)
{
	return kind != VR_ARENA_KIND_OGRE && qc::VR_ARENA_ArmsHumanoid (kind) != 0.0f;
}

// The plan's ogres armed: each one's weapon (0: one of the wave's, as an enforcer's) with a chainsaw or a drill beside it,
// most of the time (vr_arena_ogre_saw). A preset's ogre with two weapons, or one with its own two, is left as it is.
void VR_ARENA_PlanOgres (float wave)
{
	QCPP_VM ();
	const float s1 = G->ar_s1, s2 = G->ar_s2, s3 = G->ar_s3;
	bool seeded = false;
	for (float i = 0.0f; i < G->ar_plan_n; i += 1.0f)
	{
		if ((qc::ArrayGet_ar_plan_kind (i), F (OFS_RETURN)) != VR_ARENA_KIND_OGRE)
		{
			continue;
		}
		if (!seeded)
		{
			qc::VR_ARENA_SeedWaves (wave + arenaogre::seedStream);
			seeded = true;
		}
		float gun = (qc::ArrayGet_ar_plan_gun (i), F (OFS_RETURN));
		const float gun2 = (qc::ArrayGet_ar_plan_gun2 (i), F (OFS_RETURN));
		if (gun2 > 0.0f)
		{
			continue;
		}
		const bool boss = (qc::ArrayGet_ar_plan_boss (i), F (OFS_RETURN)) > 0.0f;
		if (gun <= 0.0f)
		{
			gun = boss ? qc::VR_ARENA_PickBossGun (wave) : qc::VR_ARENA_PickGun (wave);
		}
		const bool saw = boss || qc::VR_ARENA_Rand () < qvr::vr_arena_ogre_saw.value;
		const float tool = qc::VR_ARENA_Rand () < qvr::vr_arena_ogre_drill.value &&
		                           qc::VR_AG_Decode (qc::VR_ARENA_DRILL) != 0.0f
		                       ? qc::VR_ARENA_DRILL
		                       : armed::chainsaw;
		if (saw && qc::VR_ARENA_OgrePairs (tool, gun))
		{
			qc::ArraySet_ar_plan_gun2 (i, gun);
			gun = tool;
		}
		qc::ArraySet_ar_plan_gun (i, gun);
	}
	G->ar_s1 = s1;
	G->ar_s2 = s2;
	G->ar_s3 = s3;
}

} // namespace qc
