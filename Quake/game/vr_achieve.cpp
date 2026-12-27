// vr_achieve.cpp -- the rerelease's Steam achievements, awarded as id's own game code does (vr_achieve.h).
#include "game_rt.h"
#include "common.h"
#include "strl_fn.h"
#include "vr/vr_api_content.h"
#include "vr/vr_shared_world.hpp"
#include "decls/vr.h"
#include "gview/vr_achieve.h"
#include "game_fields.h"
#include "game_ent.h"
#include "game_consts.h"
#include "vr_to.h"
#include "vr_achieve.h"

#include "Zancle/Base/Strcmp.hpp"

using game::Ent;
using game::Str;

namespace achieve
{

namespace
{
qvr::seat::SharedWorld<Told*, qvr::seat::Replication::Authoritative> sink {"achievements test"};

constexpr float svcAchievement = 52.0f; // protocol.h's svc_achievement
constexpr float nightmareSkill = 3.0f;
constexpr float widAxe = 2.0f;

// vr_campaign_registry.cpp's indices: id's six come first
enum Campaign
{
	Id1,
	Hipnotic,
	Rogue,
	Dopa,
	Mg1,
	Mg3,
	CampaignCount
};

[[nodiscard]] bool same (const char* a, const char* b)
{
	return !q_strcasecmp (a, b);
}

[[nodiscard]] bool isPlayer (Ent e)
{
	return !ZA_STRCMP (e->classname.c_str (), "player");
}

[[nodiscard]] bool isMonster (Ent e)
{
	return ((int)e->flags & (int)qk::FL_MONSTER) != 0;
}

// The level played, if it is id's own in one of id's campaigns.
[[nodiscard]] bool idsLevel (Level& level)
{
	QCPP_VM ();
	level = Level {VR_ActiveCampaign (), sv.name, G->nextmap.c_str (), G->skill, G->deathmatch == 0.0f};
	if (level.campaign < 0 || level.campaign >= CampaignCount || VR_IsVrMap (sv.name))
	{
		return false;
	}
	char bsp[MAX_QPATH];
	q_snprintf (bsp, sizeof (bsp), "maps/%s.bsp", sv.name);
	if (!COM_FileExists (bsp, nullptr) || !file_from_pak)
	{
		return false;
	}
	const char* pak = COM_SkipPath (com_filesource);
	char folder[MAX_QPATH];
	VR_GameFolderName (com_filesource, folder, sizeof (folder));
	return (same (pak, "pak0.pak") || same (pak, "pak1.pak")) &&
	       (same (folder, VR_CampaignFolder (level.campaign)) || same (folder, VR_CampaignFolder (Id1)));
}

[[nodiscard]] bool idsLevel ()
{
	Level level;
	return idsLevel (level);
}

void tell (to::Whom whom, Ent who, const char* name)
{
	if (Told* const told = sink.get ())
	{
		if (told->count < 16)
		{
			told->name[told->count] = name;
			told->to[told->count++] = who;
		}
		return;
	}
	qc::WriteByte (whom, svcAchievement);
	qc::WriteString (whom, Str::engine (name));
}

void award (Ent player, const char* name)
{
	tell (to::one (player), player, name);
}

void awardAll (const char* name)
{
	tell (to::everyone (), Ent (), name);
}

// A level completed (in the story), or left by its secret exit (`next`: in any game).
struct Exit
{
	int campaign;
	const char* map;
	const char* next; // null: any
	const char* name;
	const char* nightmare; // null: none of its own
};
constexpr Exit exits[] = {
    {Id1, "e1m7", nullptr, "ACH_COMPLETE_E1M7", nullptr},
    {Id1, "e2m6", nullptr, "ACH_COMPLETE_E2M6", nullptr},
    {Id1, "e3m6", nullptr, "ACH_COMPLETE_E3M6", nullptr},
    {Id1, "e4m7", nullptr, "ACH_COMPLETE_E4M7", nullptr},
    {Id1, "e1m4", "e1m8", "ACH_FIND_E1M8", nullptr},
    {Id1, "e2m3", "e2m7", "ACH_FIND_E2M7", nullptr},
    {Id1, "e3m4", "e3m7", "ACH_FIND_E3M7", nullptr},
    {Id1, "e4m5", "e4m8", "ACH_FIND_E4M8", nullptr},
    {Hipnotic, "hip1m4", nullptr, "ACH_COMPLETE_HIP1M4", nullptr},
    {Hipnotic, "hip2m5", nullptr, "ACH_COMPLETE_HIP2M5", nullptr},
    {Hipnotic, "hip1m2", "hip1m5", "ACH_FIND_HIP1M5", nullptr},
    {Hipnotic, "hip2m1", "hip2m6", "ACH_FIND_HIP2M6", nullptr},
    {Hipnotic, "hip3m3", "hipdm1", "ACH_FIND_HIPDM1", nullptr},
    {Rogue, "r1m7", nullptr, "ACH_COMPLETE_R1M7", nullptr},
    {Mg1, "e5end", nullptr, "ACH_COMPLETE_E5END", "ACH_COMPLETE_E5END_NIGHTMARE"},
    {Mg1, "mgend", nullptr, "ACH_COMPLETE_MGEND", "ACH_COMPLETE_MGEND_NIGHTMARE"},
    {Mg1, "e5m6", "e5sm2", "ACH_FIND_E5M8", nullptr},
    {Mg1, "mge1m1", "mge1m3", "ACH_FIND_MGE1M3", nullptr},
};
} // namespace

Told*& testSink ()
{
	return sink.get ();
}

void spawned (Ent player)
{
	player.set (&qfields::vr_ach_fired, 0.0f);
	player.set (&qfields::vr_ach_hurt, 0.0f);
}

void shot (Ent shooter, float wid)
{
	switch ((int)wid)
	{
		case 0:  // fist
		case 2:  // axe
		case 3:  // Mjolnir
		case 13: // sword
		case 14: // chainsaw
		case 17: // crowbar
		case 18: // super axe
		case 19: // toolgun
			return;
		default:
			break;
	}
	if (isPlayer (shooter))
	{
		shooter.set (&qfields::vr_ach_fired, 1.0f);
	}
}

void hurt (Ent targ, float take)
{
	if (take != 0.0f && isPlayer (targ))
	{
		targ.set (&qfields::vr_ach_hurt, 1.0f);
	}
}

void secret (Ent player)
{
	if (idsLevel ())
	{
		award (player, "ACH_FIND_SECRET");
	}
}

// (the rerelease's maps name their texts, the original's say them)
void message (Ent player, Str text)
{
	const char* t = text.c_str ();
	const bool dopefish = !ZA_STRCMP (t, "$map_dopefish") || !ZA_STRCMP (t, "The Dopefish Lives!");
	const bool supposed = !ZA_STRCMP (t, "$map_not_supposed_be_here") || !ZA_STRCMP (t, "You're not supposed to be here!");
	Level level;
	if (!(dopefish || supposed) || !isPlayer (player) || !idsLevel (level))
	{
		return;
	}
	if (dopefish && level.campaign == Id1 && same (level.map, "e2m3"))
	{
		award (player, "ACH_FIND_DOPEFISH");
	}
	if (supposed && level.campaign == Hipnotic && same (level.map, "hip3m1"))
	{
		award (player, "ACH_FIND_SUPPOSED_BE_HERE");
	}
}

void monsterKilled (Ent targ, Ent attacker)
{
	// (a corpse struck again comes here too; id's never does)
	if (isMonster (targ) && targ->vr_corpse == 0.0f && targ->deadflag == 0.0f && attacker != targ &&
	    isMonster (attacker) && idsLevel ())
	{
		awardAll ("ACH_FRIENDLY_FIRE");
	}
}

void bolt (Ent shambler)
{
	shambler.set (&qfields::vr_ach_bolts, shambler->vr_ach_bolts + 1.0f);
}

// id's sham_pain: a blow it survived that took at least the health it has left. (Their frags count its bolts.)
void shamblerHit (Ent targ, Ent inflictor, Ent attacker, float take, bool melee)
{
	const char* what = targ->classname.c_str ();
	if (take < targ->health || !isPlayer (attacker) ||
	    (ZA_STRCMP (what, "monster_shambler") && ZA_STRCMP (what, "monster_super_shambler")) || !idsLevel ())
	{
		return;
	}
	// (either hand's axe, by its own blow: the damage's credit is the axe's for every blade)
	const bool axe = (melee || inflictor == attacker) && attacker->damage_weapon == qc::WeaponIdToDamageCredit (widAxe) &&
	                 (attacker->weapon == widAxe || attacker->weapon2 == widAxe);
	if (axe)
	{
		award (attacker, "ACH_CLOSE_SHAVE");
	}
	if (targ->vr_ach_bolts == 0.0f)
	{
		award (attacker, "ACH_SHAMBLER_DANCE");
	}
}

void discharge (Ent attacker)
{
	if (attacker->invincible_finished != 0.0f && idsLevel ())
	{
		award (attacker, "ACH_SURVIVE_DISCHARGE");
	}
}

void levelEndOf (const Level& level)
{
	if (level.campaign == Id1 && level.skill == nightmareSkill)
	{
		const bool pacifist = same (level.map, "e1m1");
		const bool painless = same (level.map, "e4m6");
		for (int i = 1; (pacifist || painless) && i <= svs.maxclients; i++)
		{
			const Ent player (EDICT_TO_PROG (EDICT_NUM (i)));
			if (EDICT_NUM (i)->free || !isPlayer (player))
			{
				continue;
			}
			if (pacifist && player->vr_ach_fired == 0.0f)
			{
				award (player, "ACH_PACIFIST");
			}
			if (painless && player->vr_ach_hurt == 0.0f)
			{
				award (player, "ACH_PAINLESS_MAZE");
			}
		}
	}
	for (const Exit& e : exits)
	{
		const bool campaign = e.campaign == level.campaign || (e.campaign == Mg1 && level.campaign == Mg3);
		if (!campaign || !same (level.map, e.map) || (e.next ? !same (level.next, e.next) : !level.story))
		{
			continue;
		}
		awardAll (e.name);
		if (e.nightmare && level.skill == nightmareSkill)
		{
			awardAll (e.nightmare);
		}
	}
	if (level.campaign == Mg3 && level.story && same (level.map, "boss") &&
	    (same (level.next, "start") || same (level.next, "map1")))
	{
		awardAll ("ACH_COMPLETE_MG3");
		if (level.skill == nightmareSkill)
		{
			awardAll ("ACH_COMPLETE_MG3_NIGHTMARE");
		}
	}
}

void levelEnd ()
{
	Level level;
	if (idsLevel (level))
	{
		levelEndOf (level);
	}
}

void finale (const char* map, const char* name, const char* nightmare)
{
	Level level;
	if (idsLevel (level) && level.story && same (level.map, map))
	{
		awardAll (name);
		if (level.skill == nightmareSkill)
		{
			awardAll (nightmare);
		}
	}
}

void bloodyNightmare ()
{
	Level level;
	if (idsLevel (level) && level.campaign == Mg3)
	{
		awardAll ("ACH_FIND_MG3_SECRET");
	}
}
} // namespace achieve
