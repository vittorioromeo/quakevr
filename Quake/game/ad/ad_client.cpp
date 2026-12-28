// ad_client.cpp -- the game code of QuakeC's ad/ad_client.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad_client.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_misc.h"
#include "decls/ad_player.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_client.h"
#include "game_fields.h"
#include "game_ent.h"
#include "../vr_radiuslist.h"

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int ad_air_finished = 3049;
constexpr int origin = 10;
constexpr int targetname = 91;
constexpr int velocity_z = 18;
constexpr int angles_z = 21;
constexpr int ad_jumptimer = 3534;
constexpr int pos2_z = 535;
constexpr int pos1_z = 532;
constexpr int ad_pain_finished = 3035;
constexpr int frags = 49;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_SetNewParms = 10409;
constexpr int ad_DecodeWorldParms = 10411;
constexpr int ad_SyncModInventory = 10412;
constexpr int ad_DecodeLevelParms = 10413;
constexpr int ad_GotoNextMap = 10414;
constexpr int ad_NextLevel = 10415;
constexpr int ad_CheckRules = 10416;
constexpr int ad_SetupSpawnCoopLocations = 10417;
constexpr int ad_SelectSpawnPoint = 10418;
constexpr int ad_PutClientInServer = 10419;
constexpr int ad_Client_LadderSounds = 10420;
constexpr int ad_PlayerPreThink = 10421;
constexpr int ad_PlayerPostThink = 10422;
constexpr int ad_PlayerJump = 10423;
constexpr int ad_WaterMove = 10424;
constexpr int ad_CheckWaterJump = 10425;
constexpr int ad_ClientRespawn = 10426;
constexpr int ad_ClientDeath = 10427;
constexpr int ad_ClientObituary = 10431;
constexpr int ad_SUB_Null = 9730;
constexpr int ad_player_stand1 = 10647;
constexpr int ad_player_pain = 10721;
constexpr int ad_player_death = 10787;
constexpr int ad_trigger_changelevel_finish = 10865;
} // namespace fnum
using game::Ent;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_client.qc:53
void ad_SetNewParms ()
{
	QCPP_FN (ad_SetNewParms);
	bi::dprint (QS ("\333\303\314\311\305\316\324\335 SetNewParms\n"));
	qc::ad_update_configflag (qk::ad_SVR_SPAWN_BIT1, 0.0f);
	qc::ad_update_configflag (qk::ad_SVR_SPAWN_BIT2, 0.0f);
	qc::ad_update_configflag (qk::ad_SVR_SPAWN_BIT3, 0.0f);
	G->ad_fog_active = 0.0f;
	G->ad_skyfog_active = 0.0f;
	// parm1 = ad_IT_SHOTGUN | ad_IT_AXE; // Default ID weapon start
	G->parm1 = 4097.0f;
	if (qc::ad_Client_QueryEvilmode () != 0.0f)
	{
		G->parm2 = qk::ad_HEAL_EVILMAX;
		// Starting Health (def=100)
	}
	else
	{
		G->parm2 = qk::ad_HEAL_PLAYMAX;
		// Armourtype and value
	}
	G->parm3 = 0.0f;
	G->parm9 = 0.0f;
	// Ammo qty (shell/nail/rocket/cells)
	G->parm4 = 25.0f;
	G->parm5 = 0.0f;
	G->parm6 = 0.0f;
	G->parm7 = 0.0f;
	// Current selected weapon (shotgun)
	G->parm8 = qk::IT_SHOTGUN;
	// AD MOD items
	G->parm10 = 0.0f;
	if (qc::ad_query_configflag (qk::ad_SVR_UPDAXE) != 0.0f)
	{
		G->parm1 = (float)((int)G->parm1 | (int)qk::IT_AXE);
		G->parm10 = (float)((int)G->parm10 | (int)qk::ad_IT_UPGRADE_AXE);
		G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)qk::ad_IT_UPGRADE_GHOOK);
		G->parm8 = qk::IT_AXE;
	}
	if (qc::ad_query_configflag (qk::ad_SVR_UPDGHOOK) != 0.0f)
	{
		G->parm1 = (float)((int)G->parm1 | (int)qk::IT_AXE);
		G->parm10 = (float)((int)G->parm10 | (int)qk::ad_IT_UPGRADE_GHOOK);
		G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)qk::ad_IT_UPGRADE_AXE);
		G->parm8 = qk::IT_AXE;
	}
	if (qc::ad_query_configflag (qk::ad_SVR_UPDSSG) != 0.0f)
	{
		G->parm1 = (float)((int)G->parm1 | (int)qk::IT_SUPER_SHOTGUN);
		G->parm10 = (float)((int)G->parm10 | (int)qk::ad_IT_UPGRADE_SSG);
		G->parm8 = qk::IT_SUPER_SHOTGUN;
	}
	if (qc::ad_query_configflag (qk::ad_SVR_UPDLG) != 0.0f)
	{
		G->parm1 = (float)((int)G->parm1 | (int)qk::IT_LIGHTNING);
		G->parm10 = (float)((int)G->parm10 | (int)qk::ad_IT_UPGRADE_LG);
		G->parm8 = qk::IT_LIGHTNING;
	}
	if (qc::ad_Client_QueryEvilmode () != 0.0f)
	{
		G->parm1 = (float)((int)G->parm1 | (int)qk::IT_AXE);
		G->parm10 = (float)((int)G->parm10 | (int)qk::ad_IT_UPGRADE_AXE);
		G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)qk::ad_IT_UPGRADE_GHOOK);
		G->parm8 = qk::IT_AXE;
	}
	else if (E (G->world)->ad_no_axestart == 1.0f)
	{
		G->parm8 = 0.0f;
		G->parm1 = 0.0f;
	}
	if (G->ad_mapvar_cvar != 0.0f)
	{
		bi::dprint (QS ("\333\303\314\311\305\316\324\335 LIVE Map Variables Detected\n"));
		return;
	}
	bi::dprint (QS ("\333\303\314\311\305\316\324\335 RESETTING Map Variables\n"));
	G->parm16 = 0.0f;
	G->parm15 = 0.0f;
	G->parm14 = 0.0f;
	G->parm13 = 0.0f;
	G->parm12 = 0.0f;
	G->parm11 = 0.0f;
	qc::ad_mapvar_reset ();
}

// ad/ad_client.qc:170
void ad_DecodeWorldParms (Ent self)
{
	QCPP_FN (ad_DecodeWorldParms);
	float ad_parm_items = G->parm1;
	bi::dprint (QS ("\333\303\314\311\305\316\324\335 Decode Worldspawn Inv Parms\n"));
	if (E (G->world)->ad_no_axestart != 0.0f)
	{
		bi::dprint (QS ("\333\303\314\311\305\316\324\335 No Axe start detected\n"));
	}
	if (E (G->world)->ad_give_weapons != 0.0f)
	{
		bi::dprint (QS ("\333\303\314\311\305\316\324\335 Weapon Give ( "));
		if ((float)((int)E (G->world)->ad_give_weapons & (int)qk::IT_SHOTGUN) != 0.0f)
		{
			bi::dprint (QS ("SG "));
		}
		if ((float)((int)E (G->world)->ad_give_weapons & (int)qk::IT_SUPER_SHOTGUN) != 0.0f)
		{
			bi::dprint (QS ("SSG "));
		}
		if ((float)((int)E (G->world)->ad_give_weapons & (int)qk::IT_NAILGUN) != 0.0f)
		{
			bi::dprint (QS ("NG "));
		}
		if ((float)((int)E (G->world)->ad_give_weapons & (int)qk::IT_SUPER_NAILGUN) != 0.0f)
		{
			bi::dprint (QS ("SNG "));
		}
		if ((float)((int)E (G->world)->ad_give_weapons & (int)qk::IT_GRENADE_LAUNCHER) != 0.0f)
		{
			bi::dprint (QS ("GL "));
		}
		if ((float)((int)E (G->world)->ad_give_weapons & (int)qk::IT_ROCKET_LAUNCHER) != 0.0f)
		{
			bi::dprint (QS ("RL "));
		}
		if ((float)((int)E (G->world)->ad_give_weapons & (int)qk::IT_LIGHTNING) != 0.0f)
		{
			bi::dprint (QS ("LG "));
		}
		bi::dprint (QS (")\n"));
	}
	if (E (G->world)->ad_take_weapons != 0.0f)
	{
		bi::dprint (QS ("\333\303\314\311\305\316\324\335 Weapon Take ( "));
		if ((float)((int)E (G->world)->ad_take_weapons & (int)qk::IT_SHOTGUN) != 0.0f)
		{
			bi::dprint (QS ("SG "));
		}
		if ((float)((int)E (G->world)->ad_take_weapons & (int)qk::IT_SUPER_SHOTGUN) != 0.0f)
		{
			bi::dprint (QS ("SSG "));
		}
		if ((float)((int)E (G->world)->ad_take_weapons & (int)qk::IT_NAILGUN) != 0.0f)
		{
			bi::dprint (QS ("NG "));
		}
		if ((float)((int)E (G->world)->ad_take_weapons & (int)qk::IT_SUPER_NAILGUN) != 0.0f)
		{
			bi::dprint (QS ("SNG "));
		}
		if ((float)((int)E (G->world)->ad_take_weapons & (int)qk::IT_GRENADE_LAUNCHER) != 0.0f)
		{
			bi::dprint (QS ("GL "));
		}
		if ((float)((int)E (G->world)->ad_take_weapons & (int)qk::IT_ROCKET_LAUNCHER) != 0.0f)
		{
			bi::dprint (QS ("RL "));
		}
		if ((float)((int)E (G->world)->ad_take_weapons & (int)qk::IT_LIGHTNING) != 0.0f)
		{
			bi::dprint (QS ("LG "));
		}
		bi::dprint (QS (")\n"));
	}
	if ((E (G->world)->ad_no_axestart == 1.0f) && (qc::ad_Client_QueryEvilmode () == 0.0f))
	{
		ad_parm_items = ad_parm_items - (float)((int)ad_parm_items & (int)qk::ad_NO_WEAPONS);
		G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)qk::ad_IT_UPGRADE_AXE);
		G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)qk::ad_IT_UPGRADE_SSG);
		G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)qk::ad_IT_UPGRADE_LG);
		G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)qk::ad_IT_UPGRADE_GHOOK);
	}
	else
	{
		if (E (G->world)->ad_give_weapons != 0.0f)
		{
			ad_parm_items = (float)((int)ad_parm_items |
			                        (int)(float)((int)E (G->world)->ad_give_weapons & (int)qk::ad_ALL_WEAPONS));
		}
		if (E (G->world)->ad_take_weapons > 0.0f)
		{
			if ((float)((int)E (G->world)->ad_take_weapons & (int)qk::IT_SHOTGUN) &&
			    (float)((int)ad_parm_items & (int)qk::IT_SHOTGUN))
			{
				ad_parm_items = ad_parm_items - qk::IT_SHOTGUN;
			}
			if ((float)((int)E (G->world)->ad_take_weapons & (int)qk::IT_SUPER_SHOTGUN) &&
			    (float)((int)ad_parm_items & (int)qk::IT_SUPER_SHOTGUN))
			{
				ad_parm_items = ad_parm_items - qk::IT_SUPER_SHOTGUN;
				G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)qk::ad_IT_UPGRADE_SSG);
			}
			if ((float)((int)E (G->world)->ad_take_weapons & (int)qk::IT_NAILGUN) &&
			    (float)((int)ad_parm_items & (int)qk::IT_NAILGUN))
			{
				ad_parm_items = ad_parm_items - qk::IT_NAILGUN;
			}
			if ((float)((int)E (G->world)->ad_take_weapons & (int)qk::IT_SUPER_NAILGUN) &&
			    (float)((int)ad_parm_items & (int)qk::IT_SUPER_NAILGUN))
			{
				ad_parm_items = ad_parm_items - qk::IT_SUPER_NAILGUN;
			}
			if ((float)((int)E (G->world)->ad_take_weapons & (int)qk::IT_GRENADE_LAUNCHER) &&
			    (float)((int)ad_parm_items & (int)qk::IT_GRENADE_LAUNCHER))
			{
				ad_parm_items = ad_parm_items - qk::IT_GRENADE_LAUNCHER;
			}
			if ((float)((int)E (G->world)->ad_take_weapons & (int)qk::IT_ROCKET_LAUNCHER) &&
			    (float)((int)ad_parm_items & (int)qk::IT_ROCKET_LAUNCHER))
			{
				ad_parm_items = ad_parm_items - qk::IT_ROCKET_LAUNCHER;
			}
			if (((float)((int)E (G->world)->ad_take_weapons & (int)qk::IT_LIGHTNING)) &&
			    ((float)((int)ad_parm_items & (int)qk::IT_LIGHTNING)))
			{
				ad_parm_items = ad_parm_items - qk::IT_LIGHTNING;
				G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)qk::ad_IT_UPGRADE_LG);
			}
		}
	}
	G->parm1 = ad_parm_items;
	if (qc::ad_Client_QueryEvilmode () == 0.0f)
	{
		if (E (G->world)->ad_reset_health > 0.0f && E (G->world)->ad_reset_health <= qk::ad_HEAL_PLAYMAX)
		{
			bi::dprint (QS ("\333\303\314\311\305\316\324\335 Reset Health ("));
			bi::dprint (bi::ftos (G->parm2));
			bi::dprint (QS (") To ("));
			G->parm2 = E (G->world)->ad_reset_health;
			bi::dprint (bi::ftos (G->parm2));
			bi::dprint (QS (")\n"));
		}
		else
		{
			if (E (G->world)->max_health > 0.0f && G->parm2 < E (G->world)->max_health)
			{
				bi::dprint (QS ("\333\303\314\311\305\316\324\335 Min Health ("));
				bi::dprint (bi::ftos (G->parm2));
				bi::dprint (QS (") To ("));
				if (G->parm2 < E (G->world)->max_health)
				{
					G->parm2 = E (G->world)->max_health;
				}
				bi::dprint (bi::ftos (G->parm2));
				bi::dprint (QS (")\n"));
			}
		}
		if (G->parm2 > self->max_health && self->max_health > 0.0f)
		{
			bi::dprint (QS ("\333\303\314\311\305\316\324\335 Max Health ("));
			bi::dprint (bi::ftos (G->parm2));
			bi::dprint (QS (") To ("));
			G->parm2 = self->max_health;
			bi::dprint (bi::ftos (G->parm2));
			bi::dprint (QS (")\n"));
		}
	}
	if (E (G->world)->ammo_shells || (E (G->world)->currentammo && (G->parm4 > 0.0f)))
	{
		bi::dprint (QS ("\333\303\314\311\305\316\324\335 Ammo Shells ("));
		bi::dprint (bi::ftos (G->parm4));
		bi::dprint (QS (") To ("));
		if (E (G->world)->currentammo != 0.0f)
		{
			G->parm4 = E (G->world)->ammo_shells;
		}
		else if (G->parm4 < E (G->world)->ammo_shells)
		{
			G->parm4 = E (G->world)->ammo_shells;
		}
		if (G->parm4 > qk::ad_AMMO_MAXSHELLS)
		{
			G->parm4 = qk::ad_AMMO_MAXSHELLS;
		}
		else if (G->parm4 < 0.0f)
		{
			G->parm4 = 0.0f;
		}
		bi::dprint (bi::ftos (G->parm4));
		bi::dprint (QS (")\n"));
	}
	if (E (G->world)->ammo_nails || (E (G->world)->currentammo && (G->parm5 > 0.0f)))
	{
		bi::dprint (QS ("\333\303\314\311\305\316\324\335 Ammo Spikes ("));
		bi::dprint (bi::ftos (G->parm5));
		bi::dprint (QS (") To ("));
		if (E (G->world)->currentammo != 0.0f)
		{
			G->parm5 = E (G->world)->ammo_nails;
		}
		else if (G->parm5 < E (G->world)->ammo_nails)
		{
			G->parm5 = E (G->world)->ammo_nails;
		}
		if (G->parm5 > qk::ad_AMMO_MAXNAILS)
		{
			G->parm5 = qk::ad_AMMO_MAXNAILS;
		}
		else if (G->parm5 < 0.0f)
		{
			G->parm5 = 0.0f;
		}
		bi::dprint (bi::ftos (G->parm5));
		bi::dprint (QS (")\n"));
	}
	if (E (G->world)->ammo_rockets || (E (G->world)->currentammo && (G->parm6 > 0.0f)))
	{
		bi::dprint (QS ("\333\303\314\311\305\316\324\335 Ammo Rockets ("));
		bi::dprint (bi::ftos (G->parm6));
		bi::dprint (QS (") To ("));
		if (E (G->world)->currentammo != 0.0f)
		{
			G->parm6 = E (G->world)->ammo_rockets;
		}
		else if (G->parm6 < E (G->world)->ammo_rockets)
		{
			G->parm6 = E (G->world)->ammo_rockets;
		}
		if (G->parm6 > qk::ad_AMMO_MAXROCKETS)
		{
			G->parm6 = qk::ad_AMMO_MAXROCKETS;
		}
		else if (G->parm6 < 0.0f)
		{
			G->parm6 = 0.0f;
		}
		bi::dprint (bi::ftos (G->parm6));
		bi::dprint (QS (")\n"));
	}
	if (E (G->world)->ammo_cells || (E (G->world)->currentammo && (G->parm7 > 0.0f)))
	{
		bi::dprint (QS ("\333\303\314\311\305\316\324\335 Ammo Cells ("));
		bi::dprint (bi::ftos (G->parm7));
		bi::dprint (QS (") To ("));
		if (E (G->world)->currentammo != 0.0f)
		{
			G->parm7 = E (G->world)->ammo_cells;
		}
		else if (G->parm7 < E (G->world)->ammo_cells)
		{
			G->parm7 = E (G->world)->ammo_cells;
		}
		if (G->parm7 > qk::ad_AMMO_MAXROCKETS)
		{
			G->parm7 = qk::ad_AMMO_MAXROCKETS;
		}
		else if (G->parm7 < 0.0f)
		{
			G->parm7 = 0.0f;
		}
		bi::dprint (bi::ftos (G->parm7));
		bi::dprint (QS (")\n"));
	}
	if (E (G->world)->armortype > 0.0f)
	{
		// parm1 = parm1 - (parm1 & (ad_IT_ARMOR1 | ad_IT_ARMOR2 | ad_IT_ARMOR3));
		G->parm1 = G->parm1 - (float)((int)G->parm1 & (int)57344.0f);
		if (E (G->world)->armorvalue > 0.0f)
		{
			G->parm3 = E (G->world)->armorvalue;
		}
		if (E (G->world)->armortype == 1.0f)
		{
			G->parm1 = (float)((int)G->parm1 | (int)qk::IT_ARMOR1);
			// parm9 = ad_ARMOR_GRN_TYPE * 100;
			G->parm9 = 30.0000019f;
			if ((!E (G->world)->armorvalue) || (G->parm3 > qk::ad_ARMOR_GRN_VALUE))
			{
				G->parm3 = qk::ad_ARMOR_GRN_VALUE;
			}
			bi::dprint (QS ("\333\303\314\311\305\316\324\335 Green Armor ("));
			bi::dprint (bi::ftos (G->parm3));
			bi::dprint (QS (")\n"));
			return;
		}
		if (E (G->world)->armortype == 2.0f)
		{
			G->parm1 = (float)((int)G->parm1 | (int)qk::IT_ARMOR2);
			// parm9 = ad_ARMOR_YEL_TYPE * 100;
			G->parm9 = 60.0000038f;
			if ((!E (G->world)->armorvalue) || (G->parm3 > qk::ad_ARMOR_YEL_VALUE))
			{
				G->parm3 = qk::ad_ARMOR_YEL_VALUE;
			}
			bi::dprint (QS ("\333\303\314\311\305\316\324\335 Yellow Armor ("));
			bi::dprint (bi::ftos (G->parm3));
			bi::dprint (QS (")\n"));
			return;
		}
		if (E (G->world)->armortype == 3.0f)
		{
			G->parm1 = (float)((int)G->parm1 | (int)qk::IT_ARMOR3);
			// parm9 = ad_ARMOR_RED_TYPE * 100;
			G->parm9 = 80.0f;
			if ((!E (G->world)->armorvalue) || (G->parm3 > qk::ad_ARMOR_RED_VALUE))
			{
				G->parm3 = qk::ad_ARMOR_RED_VALUE;
			}
			bi::dprint (QS ("\333\303\314\311\305\316\324\335 Red Armor ("));
			bi::dprint (bi::ftos (G->parm3));
			bi::dprint (QS (")\n"));
			return;
		}
		G->parm3 = 0.0f;
	}
}

// ad/ad_client.qc:346
void ad_SyncModInventory ()
{
	QCPP_FN (ad_SyncModInventory);
	if (qc::ad_Client_QueryEvilmode () == 0.0f)
	{
		if (E (G->world)->ad_upgrade_axe < 0.0f)
		{
			bi::dprint (QS ("\333\315\317\304\311\316\326\335 Worldspawn removing Axe Upgrade\n"));
			G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)qk::ad_IT_UPGRADE_AXE);
			qc::ad_update_configflag (qk::ad_SVR_UPDAXE, 0.0f);
		}
		else if (E (G->world)->ad_upgrade_axe > 0.0f)
		{
			bi::dprint (QS ("\333\315\317\304\311\316\326\335 Worldspawn adding Axe Upgrade\n"));
			G->parm10 = (float)((int)G->parm10 | (int)qk::ad_IT_UPGRADE_AXE);
			G->parm1 = (float)((int)G->parm1 | (int)qk::IT_AXE);
			qc::ad_update_configflag (qk::ad_SVR_UPDAXE, 1.0f);
			if ((float)((int)G->parm10 & (int)qk::ad_IT_UPGRADE_GHOOK) != 0.0f)
			{
				bi::dprint (QS ("\333\315\317\304\311\316\326\335 Removing Grapple Hook!\n"));
				G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)qk::ad_IT_UPGRADE_GHOOK);
				qc::ad_update_configflag (qk::ad_SVR_UPDGHOOK, 0.0f);
			}
		}
		else if ((float)((int)G->parm10 & (int)qk::ad_IT_UPGRADE_AXE) != 0.0f)
		{
			bi::dprint (QS ("\333\315\317\304\311\316\326\335 Inventory adding Axe Upgrade\n"));
			qc::ad_update_configflag (qk::ad_SVR_UPDAXE, 1.0f);
		}
	}
	if (qc::ad_Client_QueryEvilmode () == 0.0f)
	{
		if (E (G->world)->ad_upgrade_ghook < 0.0f)
		{
			bi::dprint (QS ("\333\315\317\304\311\316\326\335 Worldspawn removing Grapple Hook\n"));
			G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)qk::ad_IT_UPGRADE_GHOOK);
			qc::ad_update_configflag (qk::ad_SVR_UPDGHOOK, 0.0f);
		}
		else if (E (G->world)->ad_upgrade_ghook > 0.0f)
		{
			bi::dprint (QS ("\333\315\317\304\311\316\326\335 Worldspawn adding Grapple Hook\n"));
			G->parm10 = (float)((int)G->parm10 | (int)qk::ad_IT_UPGRADE_GHOOK);
			G->parm1 = (float)((int)G->parm1 | (int)qk::IT_AXE);
			qc::ad_update_configflag (qk::ad_SVR_UPDGHOOK, 1.0f);
			if ((float)((int)G->parm10 & (int)qk::ad_IT_UPGRADE_AXE) != 0.0f)
			{
				bi::dprint (QS ("\333\315\317\304\311\316\326\335 Removing Shadow Axe!\n"));
				G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)qk::ad_IT_UPGRADE_AXE);
				qc::ad_update_configflag (qk::ad_SVR_UPDAXE, 0.0f);
			}
		}
		else if ((float)((int)G->parm10 & (int)qk::ad_IT_UPGRADE_GHOOK) != 0.0f)
		{
			bi::dprint (QS ("\333\315\317\304\311\316\326\335 Inventory adding Grapple Hook\n"));
			qc::ad_update_configflag (qk::ad_SVR_UPDGHOOK, 1.0f);
		}
	}
	if (E (G->world)->ad_upgrade_ssg < 0.0f)
	{
		bi::dprint (QS ("\333\315\317\304\311\316\326\335 Worldspawn removing SSG Upgrade\n"));
		G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)qk::ad_IT_UPGRADE_SSG);
		qc::ad_update_configflag (qk::ad_SVR_UPDSSG, 0.0f);
	}
	else if (E (G->world)->ad_upgrade_ssg > 0.0f)
	{
		bi::dprint (QS ("\333\315\317\304\311\316\326\335 Worldspawn adding SSG Upgrade\n"));
		G->parm10 = (float)((int)G->parm10 | (int)qk::ad_IT_UPGRADE_SSG);
		G->parm1 = (float)((int)G->parm1 | (int)qk::IT_SUPER_SHOTGUN);
		qc::ad_update_configflag (qk::ad_SVR_UPDSSG, 1.0f);
	}
	else if ((float)((int)G->parm10 & (int)qk::ad_IT_UPGRADE_SSG) != 0.0f)
	{
		bi::dprint (QS ("\333\315\317\304\311\316\326\335 Inventory adding SSG Upgrade\n"));
		qc::ad_update_configflag (qk::ad_SVR_UPDSSG, 1.0f);
	}
	if (E (G->world)->ad_no_sgprojectile > 0.0f)
	{
		qc::ad_update_configflag (qk::ad_SVR_SHOTGPROJ, 1.0f);
	}
	if (E (G->world)->ad_no_sgcasing > 0.0f)
	{
		qc::ad_update_configflag (qk::ad_SVR_SHOTGCASE, 1.0f);
	}
	if (E (G->world)->ad_upgrade_lg < 0.0f)
	{
		bi::dprint (QS ("\333\315\317\304\311\316\326\335 Worldspawn removing LG Upgrade\n"));
		G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)qk::ad_IT_UPGRADE_LG);
		qc::ad_update_configflag (qk::ad_SVR_UPDLG, 0.0f);
		return;
	}
	if (E (G->world)->ad_upgrade_lg > 0.0f)
	{
		bi::dprint (QS ("\333\315\317\304\311\316\326\335 Worldspawn adding LG Upgrade\n"));
		G->parm10 = (float)((int)G->parm10 | (int)qk::ad_IT_UPGRADE_LG);
		G->parm1 = (float)((int)G->parm1 | (int)qk::IT_LIGHTNING);
		qc::ad_update_configflag (qk::ad_SVR_UPDLG, 1.0f);
		return;
	}
	if ((float)((int)G->parm10 & (int)qk::ad_IT_UPGRADE_LG) != 0.0f)
	{
		bi::dprint (QS ("\333\315\317\304\311\316\326\335 Inventory adding LG Upgrade\n"));
		qc::ad_update_configflag (qk::ad_SVR_UPDLG, 1.0f);
	}
}

// ad/ad_client.qc:466
void ad_DecodeLevelParms ()
{
	QCPP_FN (ad_DecodeLevelParms);
	const Ent self = game::self ();
	bi::dprint (QS ("\333\303\314\311\305\316\324\335 Decode (Level) Parms\n"));
	G->ad_mapvar_cvar = 1.0f;
	if ((float)((int)G->serverflags & (int)qk::ad_SVR_RUNE_ALL) != 0.0f)
	{
		if (QCPP_SEQ (E (G->world)->model, QS ("maps/start.bsp")))
		{
			qc::ad_SetNewParms ();
		}
	}
	qc::ad_Client_SyncPrevEvilmode ();
	// Decode worldspawn client inv updates
	qc::ad_DecodeWorldParms (self);
	// update/sync serverflags to worldspawn
	qc::ad_sync_serverflags ();
	// update/sync mod inventory items
	qc::ad_SyncModInventory ();
	self.set (&qfields::items, G->parm1);
	self.set (&qfields::health, G->parm2);
	qc::ad_Client_CheckMaxHP (G->self, 0.0f);
	self.set (&qfields::ammo_shells, G->parm4);
	self.set (&qfields::ammo_nails, G->parm5);
	self.set (&qfields::ammo_rockets, G->parm6);
	self.set (&qfields::ammo_cells, G->parm7);
	if ((float)((int)self->items & (int)qk::ad_NO_WEAPONS) != 0.0f)
	{
		self.set (&qfields::weapon, 0.0f);
	}
	else
	{
		self.set (&qfields::weapon, G->parm8);
	}
	self.set (&qfields::armortype, G->parm9 * 0.00999999978f);
	self.set (&qfields::armorvalue, G->parm3);
	self.set (&qfields::ad_moditems, G->parm10);
	qc::ad_Client_CheckEvilInv (G->self);
	bi::dprint (QS ("\333\303\314\311\305\316\324\335 Reading Map Variables\n"));
	G->ad_mapvar[0] = G->parm11;
	G->ad_mapvar[1] = G->parm12;
	G->ad_mapvar[2] = G->parm13;
	G->ad_mapvar[3] = G->parm14;
	G->ad_mapvar[4] = G->parm15;
	G->ad_mapvar[5] = G->parm16;
	if (qc::ad_CheckZeroVector (E (G->world)->ad_mapvar_update) == 0.0f)
	{
		qc::ad_mapvar_range (E (G->world)->ad_mapvar_update);
	}
}

// ad/ad_client.qc:520
void ad_GotoNextMap ()
{
	QCPP_FN (ad_GotoNextMap);
	if (bi::cvar (QS ("samelevel")) != 0.0f)
	{
		bi::changelevel (G->mapname);
		return;
	}
	bi::changelevel (G->ad_nextmap);
}

// ad/ad_client.qc:533
void ad_NextLevel ()
{
	QCPP_FN (ad_NextLevel);
	int ad_o;
	if (QCPP_SEQ (G->mapname, QS ("start")))
	{
		if (!QI (bi::cvar (QS ("registered"))))
		{
			G->mapname = QS ("e1m1");
		}
		else
		{
			if (qc::ad_query_configflag (qk::ad_SVR_RUNE_KEY1) == 0.0f)
			{
				G->mapname = QS ("e1m1");
				qc::ad_update_configflag (qk::ad_SVR_RUNE_KEY1, 1.0f);
			}
			else
			{
				if (qc::ad_query_configflag (qk::ad_SVR_RUNE_KEY2) == 0.0f)
				{
					G->mapname = QS ("e2m1");
					qc::ad_update_configflag (qk::ad_SVR_RUNE_KEY1, 1.0f);
				}
				else
				{
					if (qc::ad_query_configflag (qk::ad_SVR_RUNE_KEY3) == 0.0f)
					{
						G->mapname = QS ("e3m1");
						qc::ad_update_configflag (qk::ad_SVR_RUNE_KEY1, 1.0f);
					}
					else
					{
						if (qc::ad_query_configflag (qk::ad_SVR_RUNE_KEY4) == 0.0f)
						{
							G->mapname = QS ("e4m1");
							qc::ad_update_configflag (qk::ad_SVR_RUNE_KEY1, 0.0f);
							qc::ad_update_configflag (qk::ad_SVR_RUNE_KEY2, 0.0f);
							qc::ad_update_configflag (qk::ad_SVR_RUNE_KEY3, 0.0f);
						}
					}
				}
			}
		}
		ad_o = bi::spawn ().ofs ();
		Ent (ad_o).set (&qfields::map, G->mapname);
	}
	else
	{
		ad_o = bi::find (G->world, fld::classname, QS ("trigger_changelevel")).ofs ();
		if (!ad_o)
		{
			G->mapname = QS ("start");
			ad_o = bi::spawn ().ofs ();
			Ent (ad_o).set (&qfields::map, G->mapname);
		}
	}
	G->ad_nextmap = E (ad_o)->map;
	G->ad_gameover = 1.0f;
	if (E (ad_o)->nextthink < G->time)
	{
		Ent (ad_o).set (&qfields::think, game::Fn (fnum::ad_trigger_changelevel_finish));
		Ent (ad_o).set (&qfields::nextthink, G->time + 0.100000001f);
	}
}

// ad/ad_client.qc:587
void ad_CheckRules (Ent self)
{
	QCPP_FN (ad_CheckRules);
	// Playing SP?
	if (G->deathmatch == 0.0f)
	{
		return;
	}
	// someone else quit the game already
	if (G->ad_gameover != 0.0f)
	{
		return;
	}
	float ad_timelimit = bi::cvar (QS ("timelimit")) * 60.0f;
	float ad_fraglimit = bi::cvar (QS ("fraglimit"));
	if (ad_timelimit && (G->time >= ad_timelimit))
	{
		qc::ad_NextLevel ();
		return;
	}
	if (ad_fraglimit && (self->frags >= ad_fraglimit))
	{
		qc::ad_NextLevel ();
	}
}

// ad/ad_client.qc:602
void ad_SetupSpawnCoopLocations ()
{
	QCPP_FN (ad_SetupSpawnCoopLocations);
	int ad_cooploc = bi::find (G->world, fld::classname, QS ("info_player_coop")).ofs ();
	int ad_prevloc = G->world.ofs ();
	if (ad_cooploc)
	{
		while (frame.turn () && ad_cooploc)
		{
			if (!ad_prevloc)
			{
				G->ad_coop_ent = Ent (ad_cooploc);
				G->ad_coop_ent.set (&qfields::count, 0.0f);
			}
			else
			{
				Ent (ad_prevloc).set (&qfields::owner, Ent (ad_cooploc));
			}
			ad_prevloc = ad_cooploc;
			G->ad_coop_ent.set (&qfields::count, E (G->ad_coop_ent)->count + 1.0f);
			ad_cooploc = bi::find (Ent (ad_cooploc), fld::classname, QS ("info_player_coop")).ofs ();
		}
		Ent (ad_prevloc).set (&qfields::owner, G->ad_coop_ent);
		game::dprint (QS ("\333\303\317\317\320\335 Spawn locations found ("), E (G->ad_coop_ent)->count, QS (")\n"));
		return;
	}
	bi::dprint (QS ("\333\303\317\317\320\335 Spawn locations Missing!\n"));
	G->ad_coop_ent = Ent (bi::find (G->world, fld::classname, QS ("info_player_start")).ofs ());
	if (!G->ad_coop_ent)
	{
		G->ad_coop_ent = G->ad_client_ent;
	}
	G->ad_coop_ent.set (&qfields::owner, G->ad_coop_ent);
}

// ad/ad_client.qc:645
Ent ad_SelectSpawnPoint ()
{
	QCPP_FN (ad_SelectSpawnPoint);
	float ad_pcount, ad_start2, ad_runeactive, t0, t1;
	int ad_spot, ad_thing;
	if (!G->ad_lastspawn)
	{
		G->ad_lastspawn = Ent (bi::find (G->world, fld::classname, QS ("info_player_start")).ofs ());
	}
	t0 = (G->ad_developer > 0.0f) && (G->coop == 0.0f);
	if (t0 && (G->deathmatch == 0.0f))
	{
		ad_spot = bi::find (G->world, fld::classname, QS ("info_player_startdev")).ofs ();
		if (ad_spot)
		{
			bi::dprint (QS ("\333\303\314\311\305\316\324\337\323\320\301\327\316\335 Developer only start!\n"));
			return Ent (ad_spot);
		}
	}
	if (G->coop > 0.0f)
	{
		if (!G->ad_coop_ent)
		{
			return G->ad_lastspawn;
		}
		if (E (G->ad_coop_ent)->ad_classtype == qk::ad_CT_SPAWNSP)
		{
			return G->ad_lastspawn;
		}
		if (E (G->ad_lastspawn)->ad_classtype == qk::ad_CT_SPAWNSP)
		{
			G->ad_lastspawn = G->ad_coop_ent;
		}
		G->ad_lastspawn = E (G->ad_lastspawn)->owner;
		if ((float)((int)E (G->ad_lastspawn)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
		{
			ad_pcount = E (G->ad_coop_ent)->count;
			for (;;)
			{
				frame.loop ();
				if (!(ad_pcount > 0.0f))
					break;
				G->ad_lastspawn = E (G->ad_lastspawn)->owner;
				if (E (G->ad_lastspawn)->ad_estate == qk::ad_ESTATE_ON)
				{
					ad_pcount = -1.0f;
					continue;
				}
				ad_pcount = ad_pcount - 1.0f;
			}
		}
		if ((float)((int)E (G->ad_lastspawn)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
		{
			G->ad_lastspawn = Ent (bi::find (G->world, fld::classname, QS ("info_player_start")).ofs ());
		}
		return G->ad_lastspawn;
	}
	if (G->deathmatch > 0.0f)
	{
		ad_spot = G->ad_lastspawn.ofs ();
	s489470:
		frame.loop ();
		ad_spot = bi::find (Ent (ad_spot), fld::classname, QS ("info_player_deathmatch")).ofs ();
		if (ad_spot == G->world.ofs ())
		{
			ad_spot = bi::find (G->world, fld::classname, QS ("info_player_start")).ofs ();
		}
		if (!(ad_spot != G->world.ofs ()))
			goto s489470;
		if (ad_spot == G->ad_lastspawn.ofs ())
		{
			return G->ad_lastspawn;
		}
		ad_pcount = 0.0f;
		RadiusList inRange (E (ad_spot)->origin, 32.0f);
		ad_thing = inRange.next ();
		for (;;)
		{
			frame.loop ();
			if (!ad_thing)
				break;
			if ((float)((int)E (ad_thing)->flags & (int)qk::FL_CLIENT) != 0.0f)
			{
				ad_pcount = ad_pcount + 1.0f;
			}
			ad_thing = inRange.next ();
		}
		if (!(ad_pcount == 0.0f))
			goto s489470;
		G->ad_lastspawn = Ent (ad_spot);
		return Ent (ad_spot);
	}
	t0 = qc::ad_query_configflag (qk::ad_SVR_SPAWN_BIT1) > 0.0f;
	if (QI (t0))
	{
		ad_start2 = 1.0f;
	}
	else
	{
		ad_start2 = 0.0f;
	}
	t0 = qc::ad_query_configflag (qk::ad_SVR_SPAWN_BIT2) > 0.0f;
	if (QI (t0))
	{
		ad_start2 = ad_start2 + 2.0f;
	}
	t0 = qc::ad_query_configflag (qk::ad_SVR_SPAWN_BIT3) > 0.0f;
	if (QI (t0))
	{
		ad_start2 = ad_start2 + 4.0f;
	}
	if (ad_start2 > 0.0f)
	{
		bi::dprint (QS ("\333\303\314\311\305\316\324\335 Unique Info_Player_Start2 Active\n"));
	}
	ad_runeactive = qc::ad_query_configflag (qk::ad_SVR_RUNE_ALL);
	t1 = ad_start2 > 0.0f;
	if ((ad_runeactive > 0.0f) || t1)
	{
		ad_spot = bi::find (G->world, fld::classname, QS ("info_player_start2")).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!ad_spot)
				break;
			t0 = ad_runeactive > 0.0f;
			if (QI (t0))
			{
				t1 = E (ad_spot)->ad_startspawn2 == 0.0f;
			}
			if (t0 && t1)
			{
				return Ent (ad_spot);
			}
			if (E (ad_spot)->ad_startspawn2 == ad_start2)
			{
				return Ent (ad_spot);
			}
			ad_spot = bi::find (Ent (ad_spot), fld::classname, QS ("info_player_start2")).ofs ();
		}
	}
	ad_spot = bi::find (G->world, fld::classname, QS ("info_player_start")).ofs ();
	if (!ad_spot)
	{
		bi::dprint (QS ("\333\303\314\311\305\316\324\337\323\320\301\327\316\335 missing info_player_start!\n"));
	}
	return Ent (ad_spot);
}

// ad/ad_client.qc:748
void ad_PutClientInServer ()
{
	QCPP_FN (ad_PutClientInServer);
	const Ent self = game::self ();
	bi::dprint (QS ("\333\303\314\311\305\316\324\335 PutClientInServer\n"));
	G->ad_client_ent = G->self;
	self.set (&qfields::classname, QS ("player"));
	self.set (&qfields::ad_classtype, qk::ad_CT_PLAYER);
	self.set (&qfields::ad_classgroup, qk::ad_CG_PLAYERS);
	self.set (&qfields::flags, qk::FL_CLIENT);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	self.set (&qfields::ad_estate_off, game::Fn (fnum::ad_SUB_Null));
	G->ad_cinematic_running = 0.0f;
	G->ad_intermission_running = 0.0f;
	if (qc::ad_Client_QueryEvilmode () != 0.0f)
	{
		qc::ad_Client_SetupEvilmode ();
	}
	else
	{
		qc::ad_Client_ResetEvilmode (-1.0f);
	}
	qc::ad_SetupSpawnCoopLocations ();
	qc::ad_SetupIntermissionCamera ();
	int ad_spot = qc::ad_SelectSpawnPoint ().ofs ();
	if (E (ad_spot)->target.id ())
	{
		self.set (&qfields::ad_target2, E (ad_spot)->target);
	}
	else
	{
		self.set (&qfields::ad_target2, QS (""));
	}
	if (E (ad_spot)->ad_cameratarget.id ())
	{
		self.set (&qfields::ad_cameratarget, E (ad_spot)->ad_cameratarget);
	}
	self.set (&qfields::ad_headmdl, game::Str (G->ad_MODEL_PLAYER_HEAD));
	self.set (&qfields::takedamage, qk::DAMAGE_AIM);
	self.set (&qfields::solid, qk::SOLID_SLIDEBOX);
	self.set (&qfields::movetype, qk::MOVETYPE_WALK);
	self.set (&qfields::ad_classmove, qk::ad_MON_MOVEWALK);
	self.set (&qfields::ad_show_hostile, 0.0f);
	self.set (&qfields::ad_gibhealth, -40.0f);
	self.set (&qfields::ad_gibbed, 0.0f);
	self.set (&qfields::ad_air_finished, G->time + qk::ad_WATER_AIR);
	self.set (&qfields::dmg, qk::ad_WATER_DAMAGE);
	self.set (&qfields::effects, 0.0f);
	self.set (&qfields::ad_steplast, 1.0f);
	self.set (&qfields::jump_flag, 0.0f);
	// Reset gravity effects
	self.set (&qfields::ad_oldgravity, 0.0f);
	// Standard feet sounds
	self.set (&qfields::ad_steptype, qk::ad_FS_TYPEMEDIUM);
	// No centerprint active
	self.set (&qfields::ad_suppressCenterPrint, 0.0f);
	if (E (G->world)->ad_ckeyhint == 1.0f)
	{
		self.set (&qfields::ad_ckeyhint, 1.0f);
	}
	// Remove powerup effects (not vania)
	qc::ad_ResetPowerSystem (G->self, 0.0f, 0.0f);
	// Reset/initialize debuff system
	qc::ad_ResetDebuffSystem (G->self);
	self.set (&qfields::enemy, G->world);
	qc::ad_DecodeLevelParms ();
	if (qc::ad_Client_QueryEvilmode () != 0.0f)
	{
		self.set (&qfields::weapon, qk::IT_AXE);
		// Pick best weapon from inventory
	}
	else
	{
		self.set (&qfields::weapon, qc::ad_W_BestWeapon (G->self));
		// Update hud icons and v_model
	}
	qc::ad_W_SetCurrentAmmo (G->self);
	self.set (&qfields::ad_attack_finished, G->time);
	self.set (&qfields::ad_th_pain, game::Fn (fnum::ad_player_pain));
	self.set (&qfields::ad_th_die, game::Fn (fnum::ad_player_death));
	// The player is alive!
	self.set (&qfields::deadflag, qk::DEAD_NO);
	// make sure player has 0 velocity when spawning
	self.set (&qfields::ad_pausetime, 0.0f);
	// Make screen total is correct
	qc::ad_update_hud_totals (qk::ad_HUD_MONSTERS);
	// Update monsters and secrets
	qc::ad_update_hud_totals (qk::ad_HUD_SECRETS);
	self.set (&qfields::ad_randomcells, 0.0f);
	self.set (&qfields::ad_randomshells, 0.0f);
	self.set (&qfields::origin, E (ad_spot)->origin + glm::vec3 (0.0f, 0.0f, 1.0f));
	if (!qvnot (E (ad_spot)->mangle))
	{
		self.set (&qfields::angles, E (ad_spot)->mangle);
	}
	else
	{
		self.set (&qfields::angles, E (ad_spot)->angles);
	}
	self.set (&qfields::v_angle, self->angles);
	// turn this way immediately
	self.set (&qfields::fixangle, 1.0f);
	bi::setmodel (G->self, Str (G->ad_MODEL_PLAYER_EYES));
	G->ad_modelindex_eyes = self->modelindex;
	bi::setmodel (G->self, Str (G->ad_MODEL_PLAYER));
	G->ad_modelindex_player = self->modelindex;
	// -16 -16 -24, 16 16 32
	self.set (&qfields::ad_bbmins, qk::ad_VEC_HULLSHORT_MIN);
	self.set (&qfields::ad_bbmaxs, qk::ad_VEC_HULLSHORT_MAX);
	bi::setsize (G->self, self->ad_bbmins, self->ad_bbmaxs);
	self.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 22.0f));
	game::playFrame (game::Fn (fnum::ad_player_stand1), self);
	if (QCPP_SNE (self->ad_cameratarget, QS ("")) && (G->coop == 0.0f))
	{
		self.set (&qfields::enemy, bi::find (G->world, fld::targetname, self->ad_cameratarget));
		if (!(E (self->enemy)->ad_classtype == qk::ad_CT_MISCCAM))
		{
			return;
		}
		// Camera
		G->ad_cam_focus = self->enemy;
		// Player
		G->ad_cam_client = G->self;
		// Special start
		G->ad_cam_startup = 1.0f;
		// Lets begin!
		G->ad_cam_active = qk::ad_CINECAM_SETUP;
		return;
	}
	if (G->deathmatch || G->coop)
	{
		bi::makevectors (self->angles);
		qc::ad_spawn_tfog (self->origin + (G->v_forward * 20.0f));
	}
	qc::ad_spawn_tdeath (self->origin, G->self);
}

// ad/ad_client.qc:877
void ad_Client_LadderSounds (Ent ad_targ)
{
	QCPP_FN (ad_Client_LadderSounds);
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	if (qc::ad_query_configflag (qk::ad_SVR_FOOTSTEP) == 1.0f)
	{
		return;
	}
	if (E (E (ad_targ)->ad_entladder)->sounds == 4.0f)
	{
		return;
	}
	float ad_rndsound = qbi::random ();
	float t0 = ad_rndsound < 0.25f;
	if (QI (t0))
	{
		t1 = E (E (ad_targ)->ad_entladder)->noise1.id ();
	}
	if (t0 && QF (t1))
	{
		qc::sound (ad_targ, qk::CHAN_BODY, Str (QI (E (E (ad_targ)->ad_entladder)->noise1.bits ())), 1.0f, qk::ATTN_NORM);
		return;
	}
	t0 = ad_rndsound < 0.5f;
	if (QI (t0))
	{
		t1 = E (E (ad_targ)->ad_entladder)->noise2.id ();
	}
	if (t0 && QF (t1))
	{
		qc::sound (ad_targ, qk::CHAN_BODY, Str (QI (E (E (ad_targ)->ad_entladder)->noise2.bits ())), 1.0f, qk::ATTN_NORM);
		return;
	}
	t0 = ad_rndsound < 0.75f;
	if (QI (t0))
	{
		t1 = E (E (ad_targ)->ad_entladder)->noise3.id ();
	}
	if (t0 && QF (t1))
	{
		qc::sound (ad_targ, qk::CHAN_BODY, Str (QI (E (E (ad_targ)->ad_entladder)->noise3.bits ())), 1.0f, qk::ATTN_NORM);
		return;
	}
	if (E (E (ad_targ)->ad_entladder)->noise4.id ())
	{
		qc::sound (ad_targ, qk::CHAN_BODY, Str (QI (E (E (ad_targ)->ad_entladder)->noise4.bits ())), 1.0f, qk::ATTN_NORM);
	}
}

// ad/ad_client.qc:897
void ad_PlayerPreThink ()
{
	QCPP_FN (ad_PlayerPreThink);
	if (G->ad_chaoscount <= 2.0f)
	{
		G->ad_chaoscount = G->ad_chaoscount + 1.0f;
		if (G->ad_framecount > qk::ad_RND_FRAMECOUNT)
		{
			qc::ad_Client_SyncPrevEvilmode ();
			if (qc::ad_rnd_CheckNoQuickLoad () != 0.0f)
			{
				game::dprint (QS ("\333\322\316\304\337\323\331\316\303\335 FC ("),
				              G->ad_framecount,
				              QS (") Skill 4 death detected!\n"));
				G->ad_chaoscount = 10.0f;
				G->ad_framecount = G->ad_framecount + qk::ad_RND_FRAMECOUNT;
			}
			else
			{
				game::dprint (QS ("\333\322\316\304\337\323\331\316\303\335 FC ("),
				              G->ad_framecount,
				              QS (") Save Game Found!\n"));
			}
		}
		if (G->ad_chaoscount == 2.0f)
		{
			if (qc::ad_rnd_CheckSaveGameReboot () != 0.0f)
			{
				bi::localcmd (QS ("restart\n"));
				G->ad_postthink = 1.0f;
				G->ad_prethink = 1.0f;
				return;
			}
		}
	}
	if (G->ad_prethink == 0.0f)
	{
		// prethink flag complete
		G->ad_prethink = 1.0f;
		// postthink flag reset
		G->ad_postthink = 0.0f;
		// Setup and sync serverflag
		qc::ad_sync_configflag ();
		game::self ().set (&qfields::ad_air_finished, G->time + qk::ad_WATER_AIR);
		G->ad_ext_active = bi::cvar (QS ("pr_checkextension"));
		if (!QI (G->ad_ext_active))
		{
			G->ad_engine = qk::ad_ENG_FITZ;
			G->ad_ext_dpsurf = 0.0f;
			G->ad_ext_dpfog = 0.0f;
			G->ad_ext_dppart = 0.0f;
			G->ad_ext_dpsnow = 0.0f;
			G->ad_ext_dprain = 0.0f;
		}
		if (G->ad_trig_cdtrack > 0.0f)
		{
			qc::ad_trigger_cdtrack_change (game::self ());
		}
		if (QI (QCPP_SNE (G->ad_trig_skybox, QS (""))))
		{
			qc::ad_trigger_skybox_change (G->self);
		}
		if (G->ad_map_gravity != qk::ad_DEF_GRAVITY)
		{
			bi::cvar_set (QS ("sv_gravity"), Str (QI (bi::ftos (G->ad_map_gravity).bits ())));
		}
	}
	if (G->ad_intermission_running > 0.0f)
	{
		qc::ad_impulse_notvalid (game::self ());
		qc::ad_CycleIntermissionCamera ();
		return;
	}
	if (G->ad_secloc_running > 0.0f)
	{
		qc::ad_impulse_notvalid (game::self ());
		qc::ad_CheckSecretCamera (game::self ());
		return;
	}
	if (E (G->self)->ad_entactive && E (G->self)->ad_entattachment.bits ())
	{
		bi::setorigin (E (G->self)->ad_entattachment, E (G->self)->origin);
	}
	if (G->ad_cinematic_running > 0.0f)
	{
		qc::ad_impulse_notvalid (game::self ());
		return;
	}
	if (G->ad_skill != G->ad_oskill)
	{
		if (qc::ad_Client_QueryEvilskill () != 0.0f)
		{
			qc::ad_Client_SetupEvilmode ();
			qc::ad_Client_DispEvilmsg (game::self ());
		}
		else
		{
			qc::ad_Client_ResetEvilmode (G->ad_oskill);
		}
		G->ad_oskill = G->ad_skill;
	}
	bi::makevectors (E (G->self)->v_angle);
	qc::ad_CheckRules (game::self ());
	qc::ad_WaterMove ();
	if (E (G->self)->waterlevel == 2.0f)
	{
		qc::ad_CheckWaterJump (game::self ());
	}
	if (E (G->self)->deadflag >= qk::DEAD_DEAD)
	{
		qc::ad_ClientDeath ();
		return;
	}
	if (E (G->self)->deadflag == qk::DEAD_DYING)
	{
		return;
	}
	float t0 = (float)((int)E (G->self)->ad_moditems & (int)qk::ad_IT_ARTJUMPBOOTS);
	int t1 = QI (t0 != 0.0f);
	if (t1)
	{
		t1 = QI ((float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND));
	}
	if (t0 && QF (t1))
	{
		game::self ().set (&qfields::ad_jumpboots_onground, 1.0f);
	}
	qc::ad_GrappleHook_Client (game::self ());
	if (E (G->self)->ad_onladder == qk::ad_LADDER_JUMP)
	{
		// self.ad_onladder = ad_LADDER_NONE;
		game::self ().set (&qfields::ad_onladder, 0.0f);
		if (G->ad_ext_fteskin && (G->ad_ext_fteskin != 0.0f) && (E (E (G->self)->ad_entladder)->skin == -16.0f))
		{
			if ((E (G->self)->ad_timeladder < G->time) && (E (G->self)->velocity.x != 0.0f) &&
			    (E (G->self)->velocity.y != 0.0f))
			{
				game::self ().set (&qfields::ad_timeladder, G->time + E (E (G->self)->ad_entladder)->waitmin);
				qc::ad_Client_LadderSounds (G->self);
			}
		}
		else if (E (G->self)->button2 != 0.0f)
		{
			game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			QSETF (G->self, fld::velocity_z, 489988, E (E (G->self)->ad_entladder)->speed);
			game::self ().set (&qfields::gravity, 1.00000001e-07f);
			if (E (G->self)->ad_timeladder < G->time)
			{
				game::self ().set (&qfields::ad_timeladder, G->time + E (E (G->self)->ad_entladder)->waitmin);
				qc::ad_Client_LadderSounds (G->self);
			}
		}
		else
		{
			game::self ().set (&qfields::flags, (float)((int)E (G->self)->flags | (int)qk::FL_JUMPRELEASED));
			game::self ().set (&qfields::velocity, 0.899999976f * E (G->self)->velocity);
			QSETF (G->self, fld::velocity_z, 490011, 0.0f);
		}
	}
	else if (E (G->self)->ad_onladder == qk::ad_LADDER_VEL)
	{
		if (E (G->self)->button2 != 0.0f)
		{
			game::self ().set (&qfields::ad_blockladder, G->time + 0.100000001f);
			game::self ().set (&qfields::flags, E (G->self)->flags - qk::FL_ONGROUND);
			qc::ad_PlayerJump (game::self ());
		}
		else
		{
			game::self ().set (&qfields::flags, (float)((int)E (G->self)->flags | (int)qk::FL_JUMPRELEASED));
			// self.ad_onladder = ad_LADDER_NONE;
		}
		game::self ().set (&qfields::ad_onladder, 0.0f);
	}
	else
	{
		if (E (G->self)->ad_oldgravity > 0.0f)
		{
			game::self ().set (&qfields::gravity, E (G->self)->ad_oldgravity);
		}
		else
		{
			game::self ().set (&qfields::gravity, 1.0f);
		}
		if (E (G->self)->button2 != 0.0f)
		{
			qc::ad_PlayerJump (game::self ());
		}
		else
		{
			game::self ().set (&qfields::flags, (float)((int)E (G->self)->flags | (int)qk::FL_JUMPRELEASED));
		}
	}
	if (G->time < E (G->self)->ad_pausetime)
	{
		game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
}

// ad/ad_client.qc:1109
void ad_PlayerPostThink ()
{
	QCPP_FN (ad_PlayerPostThink);
	if ((G->ad_prethink == 1.0f) && (G->ad_postthink == 0.0f))
	{
		if ((float)((int)E (G->self)->flags & (int)qk::FL_CLIENT) != 0.0f)
		{
			// postthink flag complete
			G->ad_postthink = 1.0f;
			// Map Variable are live
			G->ad_mapvar_cvar = 1.0f;
			if (qc::ad_rnd_CheckNoQuickLoad () && (G->ad_framecount > qk::ad_RND_FRAMECOUNT))
			{
				game::self ().set (&qfields::deathtype, QS ("loadingevil"));
				qc::ad_centerprint (G->self, QS ("Cannot resurrect EVIL mode!?!\n"));
				qc::ad_T_Damage (G->self, G->world, G->world, qk::ad_MEGADEATH, qk::ad_NOARMOR);
				return;
			}
			if (!QI (E (G->self)->ad_cshift_upd))
			{
				game::self ().set (&qfields::ad_cshift_time, -1.0f);
			}
			if (E (G->world)->ad_water_alpha != 0.0f)
			{
				G->ad_liquid_alpha = E (G->world)->ad_water_alpha;
				qc::stuffcmd (G->self, QS ("\nr_wateralpha "));
				qc::ad_lftos (G->self, G->ad_liquid_alpha, 1.0f, 3.0f, qk::ad_BUFFER_STUFFCMD);
				qc::stuffcmd (G->self, QS ("\n"));
				bi::dprint (QS ("\333\303\314\311\305\316\324\335 Water Alpha ("));
				qc::ad_lftos (G->self, G->ad_liquid_alpha, 1.0f, 3.0f, qk::ad_BUFFER_DPRINT);
				bi::dprint (QS (")\n"));
			}
			else
			{
				G->ad_liquid_alpha = bi::cvar (QS ("r_wateralpha"));
			}
			G->ad_autoaim_cvar = bi::cvar (QS ("sv_aim"));
			if (G->ad_fog_active != 0.0f)
			{
				qc::ad_change_fog (G->self);
			}
			else
			{
				qc::ad_setup_fog_controller (game::self ());
			}
			if (G->ad_skyfog_active != 0.0f)
			{
				qc::ad_change_skyfog (G->self);
			}
			else
			{
				qc::ad_setup_skyfog_controller (game::self ());
			}
			qc::ad_display_configflag (game::self ());
			qc::ad_display_version (game::self ());
			qc::ad_warning_chaosmode (game::self ());
		}
	}
	if (G->ad_intermission_running > 0.0f)
	{
		return;
	}
	if (G->ad_secloc_running > 0.0f)
	{
		return;
	}
	if (G->ad_cinematic_running > 0.0f)
	{
		if ((G->ad_cam_client == G->self) && G->ad_cam_locked)
		{
			if (G->ad_cam_movement != 0.0f)
			{
				if (E (G->ad_cam_track)->ad_attack_finished < G->time)
				{
					if (!QI (qc::ad_CheckZeroVector (E (E (G->ad_cam_track)->enemy)->origin)))
					{
						bi::setorigin (G->self, E (E (G->ad_cam_track)->enemy)->origin);
					}
					G->ad_cam_movement = 0.0f;
				}
				else if (G->ad_cam_bezier != 0.0f)
				{
					G->ad_cam_track.set (&qfields::delay,
					                     E (G->ad_cam_track)->wait - (E (G->ad_cam_track)->ad_attack_finished - G->time));
					QSETV (OFS_RETURN,
					       qc::ad_bezier_curve (E (G->ad_cam_track)->ad_pos4,
					                            E (G->ad_cam_track)->ad_pos5,
					                            E (G->ad_cam_track)->ad_pos6,
					                            E (G->ad_cam_track)->wait,
					                            E (G->ad_cam_track)->delay));
					QSETV3 (G->ad_cam_track, fld::origin, 490181, QV (OFS_RETURN));
					if (!QI (qc::ad_CheckZeroVector (E (G->ad_cam_track)->origin)))
					{
						bi::setorigin (G->self, E (G->ad_cam_track)->origin);
					}
				}
				else
				{
					if (!QI (qc::ad_CheckZeroVector (E (G->ad_cam_track)->origin)))
					{
						bi::setorigin (G->self, E (G->ad_cam_track)->origin);
					}
				}
			}
			if (E (G->ad_cam_focus)->ad_focalpoint > 0.0f)
			{
				game::self ().set (&qfields::ad_angletarget, E (G->ad_cam_focus)->ad_angletarget);
				qc::ad_TargetMovedir (game::self (), G->self, 1.0f);
				G->ad_cam_newangle = bi::vectoangles (E (G->self)->movedir);
				if (!QI (G->ad_cam_lastanglevalid))
				{
					G->ad_cam_lastanglevalid = 1.0f;
					G->ad_cam_lastangle = G->ad_cam_newangle;
				}
				G->ad_cam_newangle = qc::ad_vectormod (G->ad_cam_newangle);
				G->ad_cam_lastangle = qc::ad_vectormod (G->ad_cam_lastangle);
				if (qc::ad_camera_check_anglezero (G->ad_cam_newangle.x, G->ad_cam_lastangle.x) != 0.0f)
				{
					if (G->ad_cam_newangle.x > G->ad_cam_lastangle.x)
					{
						G->ad_cam_newangle.x = G->ad_cam_newangle.x - 360.0f;
					}
					else
					{
						G->ad_cam_lastangle.x = G->ad_cam_lastangle.x - 360.0f;
					}
				}
				if (qc::ad_camera_check_anglezero (G->ad_cam_newangle.y, G->ad_cam_lastangle.y) != 0.0f)
				{
					if (G->ad_cam_newangle.y > G->ad_cam_lastangle.y)
					{
						G->ad_cam_newangle.y = G->ad_cam_newangle.y - 360.0f;
					}
					else
					{
						G->ad_cam_lastangle.y = G->ad_cam_lastangle.y - 360.0f;
					}
				}
				if (qc::ad_camera_check_anglezero (G->ad_cam_newangle.z, G->ad_cam_lastangle.z) != 0.0f)
				{
					if (G->ad_cam_newangle.z > G->ad_cam_lastangle.z)
					{
						G->ad_cam_newangle.z = G->ad_cam_newangle.z - 360.0f;
					}
					else
					{
						G->ad_cam_lastangle.z = G->ad_cam_lastangle.z - 360.0f;
						// ad_cam_focus.ad_angleblend = ad_CINECAM_ANGLEBLEND;
					}
				}
				G->ad_cam_focus.set (&qfields::ad_angleblend, 0.0299999993f);
				G->ad_cam_angle = (G->ad_cam_newangle * E (G->ad_cam_focus)->ad_angleblend) +
				                  (G->ad_cam_lastangle * (1.0f - E (G->ad_cam_focus)->ad_angleblend));
				G->ad_cam_angle = qc::ad_vectormod (G->ad_cam_angle);
				G->ad_cam_lastangle = G->ad_cam_angle;
				G->ad_cam_angle.x = 0.0f - G->ad_cam_angle.x;
				game::self ().set (&qfields::v_angle, G->ad_cam_angle);
				game::self ().set (&qfields::angles, G->ad_cam_angle);
			}
			else
			{
				game::self ().set (&qfields::v_angle, G->ad_cam_angle);
				game::self ().set (&qfields::angles, G->ad_cam_angle);
				QSETF (G->self, fld::angles_z, 490271, 0.0f);
			}
			game::self ().set (&qfields::fixangle, 1.0f);
		}
		return;
	}
	if (E (G->self)->deadflag != 0.0f)
	{
		return;
	}
	if (QI (QCPP_SNE (E (G->self)->ad_target2, QS (""))))
	{
		qc::ad_trigger_strs (Str (QI (E (G->self)->ad_target2.bits ())), G->self);
		game::self ().set (&qfields::ad_target2, QS (""));
	}
	qc::ad_W_WeaponFrame ();
	if ((G->ad_map_fallspeeddebug == 1.0f) && (G->ad_developer == 1.0f) && (E (G->self)->jump_flag != 0.0f))
	{
		game::dprint (E (G->self)->jump_flag, QS (" "));
	}
	if (((E (G->self)->velocity.z == 0.0f) && !(float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND)) && G->ad_postthink)
	{
		if ((E (G->self)->ad_jumptimer < G->time) && (E (G->self)->movetype != qk::MOVETYPE_NOCLIP))
		{
			QSETF (G->self, fld::ad_jumptimer, 490320, G->time + 0.100000001f);
			RadiusList inRange (E (G->self)->origin, 96.0f);
			game::self ().set (&qfields::ad_jumptouch, Ent (inRange.next ()));
			while (frame.turn () && E (G->self)->ad_jumptouch)
			{
				if (E (E (G->self)->ad_jumptouch)->ad_classtype == qk::ad_CT_FUNCBREAKMDL)
				{
					if ((float)((int)E (E (G->self)->ad_jumptouch)->spawnflags & (int)qk::ad_BREAK_NOSHOOT) != 0.0f)
					{
						game::self ().set (&qfields::ad_jumptimer, G->time + 2.0f);
						game::dprint (QS ("[SLIDING] Unbreakable obj at "), E (E (G->self)->ad_jumptouch)->origin, QS ("\n"));
					}
					else
					{
						float t0 = E (E (G->self)->ad_jumptouch)->origin.z + E (E (G->self)->ad_jumptouch)->ad_bbmaxs.z;
						if ((t0 < (E (G->self)->origin.z - E (G->self)->view_ofs.z)) &&
						    (qbi::vlen (E (E (G->self)->ad_jumptouch)->origin - E (G->self)->origin) <= 64.0f))
						{
							Ent (E (G->self)->ad_jumptouch).set (&qfields::ad_jumpsquash, 1.0f);
							Ent (E (G->self)->ad_jumptouch).set (&qfields::ad_nodebuginfo, 1.0f);
							qc::ad_trigger_ent (Ent (QI (E (G->self)->ad_jumptouch.bits ())), G->self);
						}
					}
				}
				game::self ().set (&qfields::ad_jumptouch, Ent (inRange.next ()));
			}
		}
	}
	if (((E (G->self)->jump_flag < G->ad_map_fallspeedlow) && (float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND)) &&
	    E (G->self)->health > 0.0f)
	{
		if (E (G->self)->watertype == qk::CONTENT_WATER)
		{
			qc::sound (G->self, qk::CHAN_BODY, QS ("player/h2ojump.wav"), 1.0f, qk::ATTN_NORM);
			if (G->ad_map_falldmgwater > 0.0f)
			{
				qc::ad_T_Damage (G->self, G->world, G->world, G->ad_map_falldmgwater, qk::ad_DAMARMOR);
				qc::sound (G->self, qk::CHAN_VOICE, QS ("player/land.wav"), 1.0f, qk::ATTN_NORM);
				game::self ().set (&qfields::deathtype, QS ("falling"));
			}
		}
		else if (E (G->self)->jump_flag < G->ad_map_fallspeedhigh)
		{
			if (G->ad_map_falldmg > 0.0f)
			{
				qc::ad_T_Damage (G->self, G->world, G->world, G->ad_map_falldmg, qk::ad_DAMARMOR);
				qc::sound (G->self, qk::CHAN_VOICE, QS ("player/land2.wav"), 1.0f, qk::ATTN_NORM);
				game::self ().set (&qfields::deathtype, QS ("falling"));
			}
			else
			{
				qc::sound (G->self, qk::CHAN_VOICE, QS ("player/land.wav"), 1.0f, qk::ATTN_NORM);
			}
		}
		else
		{
			qc::sound (G->self, qk::CHAN_VOICE, QS ("player/land.wav"), 1.0f, qk::ATTN_NORM);
		}
		game::self ().set (&qfields::jump_flag, 0.0f);
	}
	if (E (G->self)->ad_touchedliquid < G->time && QCPP_SNE (E (G->self)->ad_touchedsound, QS ("")))
	{
		qc::sound (G->self, qk::CHAN_BODY, Str (QI (E (G->self)->ad_touchedsound.bits ())), 1.0f, qk::ATTN_NORM);
		game::self ().set (&qfields::ad_touchedsound, QS (""));
	}
	if (!QI ((float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND)))
	{
		game::self ().set (&qfields::jump_flag, E (G->self)->velocity.z);
	}
	else
	{
		game::self ().set (&qfields::jump_flag, 0.0f);
	}
	qc::ad_ClientPowerups (game::self ());
	qc::ad_ClientDeBuff ();
}

// ad/ad_client.qc:1393
void ad_PlayerJump (Ent self)
{
	QCPP_FN (ad_PlayerJump);
	if ((float)((int)self->flags & (int)qk::FL_WATERJUMP) != 0.0f)
	{
		return;
	}
	if (self->waterlevel >= 2.0f)
	{
		if (self->watertype == qk::CONTENT_WATER)
		{
			QSETF (self, fld::velocity_z, 490493, 100.0f);
		}
		else if (self->watertype == qk::CONTENT_SLIME)
		{
			QSETF (self, fld::velocity_z, 490499, 80.0f);
		}
		else
		{
			QSETF (self, fld::velocity_z, 490502, 50.0f);
		}
		if (self->ad_swim_flag < G->time)
		{
			self.set (&qfields::ad_swim_flag, G->time + 1.0f);
			if (qbi::random () < 0.5f)
			{
				qc::sound (self, qk::CHAN_BODY, QS ("misc/water1.wav"), 1.0f, qk::ATTN_NORM);
				return;
			}
			qc::sound (self, qk::CHAN_BODY, QS ("misc/water2.wav"), 1.0f, qk::ATTN_NORM);
		}
		return;
	}
	if ((float)((int)self->ad_moditems & (int)qk::ad_IT_ARTJUMPBOOTS) != 0.0f)
	{
		if ((float)((int)self->flags & (int)qk::FL_ONGROUND) != 0.0f)
		{
			if (!QI ((float)((int)self->flags & (int)qk::FL_JUMPRELEASED)))
			{
				return;
			}
			self.set (&qfields::flags, self->flags - (float)((int)self->flags & (int)qk::FL_JUMPRELEASED));
			self.set (&qfields::button2, 0.0f);
			self.set (&qfields::ad_jumpboots_sound, 0.0f);
			self.set (&qfields::flags, self->flags - (float)((int)self->flags & (int)qk::FL_ONGROUND));
			self.set (&qfields::ad_jumpboots_onground, 0.0f);
			self.set (&qfields::ad_jumpboots_airlvl, self->ad_jumpboots_airmax);
			qc::sound (self, qk::CHAN_BODY, Str (G->ad_SOUND_ARTJUMPBOOTS3A), 1.0f, qk::ATTN_NORM);
			QSETF (self, fld::velocity_z, 490568, self->velocity.z + G->ad_map_jumpheight);
		}
		else
		{
			if ((self->ad_jumpboots_airmax == -1.0f) || (self->ad_jumpboots_airlvl >= 1.0f) || self->ad_jumpboots_onground)
			{
				if (!QI ((float)((int)self->flags & (int)qk::FL_JUMPRELEASED)))
				{
					return;
				}
				self.set (&qfields::flags, self->flags - (float)((int)self->flags & (int)qk::FL_JUMPRELEASED));
				self.set (&qfields::button2, 0.0f);
				self.set (&qfields::ad_jumpboots_sound, G->time + 0.400000006f);
				if (self->ad_jumpboots_onground != 0.0f)
				{
					self.set (&qfields::ad_jumpboots_airlvl, self->ad_jumpboots_airmax);
				}
				self.set (&qfields::ad_jumpboots_onground, 0.0f);
				self.set (&qfields::ad_jumpboots_airlvl, self->ad_jumpboots_airlvl - 1.0f);
				qc::sound (self, qk::CHAN_BODY, Str (G->ad_SOUND_ARTJUMPBOOTS3B), 1.0f, qk::ATTN_NORM);
				QSETF (self, fld::velocity_z, 490614, self->ad_jumpboots_height);
			}
			else if (self->ad_jumpboots_sound < G->time)
			{
				self.set (&qfields::ad_jumpboots_sound, G->time + 0.200000003f);
				qc::sound (self, qk::CHAN_BODY, Str (G->ad_SOUND_ARTJUMPBOOTS3C), 1.0f, qk::ATTN_NORM);
			}
		}
		if (!(self->ad_jumpboots_forward > 0.0f))
		{
			return;
		}
		self.set (&qfields::pos1, self->origin);
		self.set (&qfields::pos2, self->velocity);
		QSETF (self, fld::pos2_z, 490638, 0.0f);
		QSETF (self, fld::pos1_z, 490640, 0.0f);
		self.set (&qfields::ad_pos3, self->pos1 + self->pos2);
		self.set (&qfields::t_length, qbi::vlen (self->ad_pos3 - self->pos1));
		if (!(self->t_length < self->ad_jumpboots_forward))
		{
			return;
		}
		bi::makevectors (self->v_angle);
		self.set (&qfields::finalangle, qbi::normalize (G->v_forward));
		self.set (&qfields::velocity, self->velocity + (self->finalangle * (self->ad_jumpboots_forward - self->t_length)));
		return;
	}
	if (self->ad_onladder == qk::ad_LADDER_VEL)
	{
		self.set (&qfields::flags, self->flags - (float)((int)self->flags & (int)qk::FL_JUMPRELEASED));
		// don't stairwalk
		self.set (&qfields::flags, self->flags - qk::FL_ONGROUND);
		self.set (&qfields::button2, 0.0f);
		qc::sound (self, qk::CHAN_BODY, Str (G->ad_SOUND_PLAYER_JUMP), 1.0f, qk::ATTN_NORM);
		bi::makevectors (self->v_angle);
		self.set (&qfields::velocity, G->v_forward * G->ad_map_jumpheight);
		return;
	}
	if (!QI ((float)((int)self->flags & (int)qk::FL_ONGROUND)))
	{
		return;
	}
	// don't pogo stick
	if (!QI ((float)((int)self->flags & (int)qk::FL_JUMPRELEASED)))
	{
		return;
	}
	self.set (&qfields::flags, self->flags - (float)((int)self->flags & (int)qk::FL_JUMPRELEASED));
	// don't stairwalk
	self.set (&qfields::flags, self->flags - qk::FL_ONGROUND);
	self.set (&qfields::button2, 0.0f);
	qc::sound (self, qk::CHAN_BODY, Str (G->ad_SOUND_PLAYER_JUMP), 1.0f, qk::ATTN_NORM);
	QSETF (self, fld::velocity_z, 490728, self->velocity.z + G->ad_map_jumpheight);
}

// ad/ad_client.qc:1534
void ad_WaterMove ()
{
	QCPP_FN (ad_WaterMove);
	if (E (G->self)->movetype == qk::MOVETYPE_NOCLIP)
	{
		if (E (G->self)->ad_air_finished < (G->time + 2.0f))
		{
			game::self ().set (&qfields::ad_air_finished, G->time + 2.0f);
		}
		return;
	}
	if (E (G->self)->health < 0.0f)
	{
		return;
	}
	if (E (G->self)->waterlevel != 3.0f)
	{
		if (E (G->self)->ad_air_finished < G->time)
		{
			qc::sound (G->self, qk::CHAN_VOICE, QS ("player/gasp2.wav"), 1.0f, qk::ATTN_NORM);
			// else if (self.ad_air_finished < time + (ad_WATER_AIR-3))
		}
		else if (E (G->self)->ad_air_finished < (G->time + 9.0f))
		{
			qc::sound (G->self, qk::CHAN_VOICE, QS ("player/gasp1.wav"), 1.0f, qk::ATTN_NORM);
		}
		QSETF (G->self, fld::ad_air_finished, 490770, G->time + qk::ad_WATER_AIR);
		game::self ().set (&qfields::dmg, G->ad_map_hazarddmg_x);
		// drown!
	}
	else if (E (G->self)->ad_air_finished < G->time)
	{
		if (E (G->self)->ad_pain_finished < G->time)
		{
			game::self ().set (&qfields::dmg, E (G->self)->dmg + G->ad_map_hazarddmg_x);
			if (E (G->self)->dmg > 15.0f)
			{
				game::self ().set (&qfields::dmg, 10.0f);
			}
			qc::ad_T_Damage (G->self, G->world, G->world, E (G->self)->dmg, qk::ad_DAMARMOR);
			QSETF (G->self, fld::ad_pain_finished, 490797, G->time + 1.0f);
		}
	}
	if (!QI (E (G->self)->waterlevel))
	{
		if ((float)((int)E (G->self)->flags & (int)qk::FL_INWATER) != 0.0f)
		{
			qc::sound (G->self, qk::CHAN_BODY, QS ("misc/outwater.wav"), 1.0f, qk::ATTN_NORM);
			game::self ().set (&qfields::flags, E (G->self)->flags - qk::FL_INWATER);
		}
		return;
	}
	if (E (G->self)->watertype == qk::CONTENT_LAVA)
	{
		if ((float)((int)E (G->self)->ad_moditems & (int)qk::ad_IT_ARTLAVASHIELD) != 0.0f)
		{
			qc::ad_PlayLavaShieldSound (G->self);
		}
		else if (E (G->self)->ad_dmgtime < G->time)
		{
			if (E (G->self)->ad_radsuit_finished > G->time)
			{
				game::self ().set (&qfields::ad_dmgtime, G->time + 1.0f);
			}
			else
			{
				game::self ().set (&qfields::ad_dmgtime, G->time + 0.200000003f);
			}
			qc::ad_T_Damage (G->self, G->world, G->world, G->ad_map_hazarddmg_z * E (G->self)->waterlevel, qk::ad_DAMARMOR);
		}
		// do damage
	}
	else if (E (G->self)->watertype == qk::CONTENT_SLIME)
	{
		if (E (G->self)->ad_dmgtime < G->time && E (G->self)->ad_radsuit_finished < G->time)
		{
			game::self ().set (&qfields::ad_dmgtime, G->time + 1.0f);
			qc::ad_T_Damage (G->self, G->world, G->world, G->ad_map_hazarddmg_y * E (G->self)->waterlevel, qk::ad_DAMARMOR);
		}
		// player enter water sound
	}
	if (!QI ((float)((int)E (G->self)->flags & (int)qk::FL_INWATER)))
	{
		if (E (G->self)->watertype == qk::CONTENT_LAVA)
		{
			qc::sound (G->self, qk::CHAN_BODY, QS ("player/inlava.wav"), 1.0f, qk::ATTN_NORM);
		}
		if (E (G->self)->watertype == qk::CONTENT_WATER)
		{
			qc::sound (G->self, qk::CHAN_BODY, QS ("player/inh2o.wav"), 1.0f, qk::ATTN_NORM);
		}
		if (E (G->self)->watertype == qk::CONTENT_SLIME)
		{
			qc::sound (G->self, qk::CHAN_BODY, QS ("player/slimbrn2.wav"), 1.0f, qk::ATTN_NORM);
		}
		game::self ().set (&qfields::flags, E (G->self)->flags + qk::FL_INWATER);
		game::self ().set (&qfields::ad_dmgtime, 0.0f);
	}
	if (!QI ((float)((int)E (G->self)->flags & (int)qk::FL_WATERJUMP)))
	{
		game::self ().set (&qfields::velocity,
		                   E (G->self)->velocity -
		                       (((0.800000012f * E (G->self)->waterlevel) * G->frametime) * E (G->self)->velocity));
	}
}

// ad/ad_client.qc:1610
void ad_CheckWaterJump (Ent self)
{
	QCPP_FN (ad_CheckWaterJump);
	bi::makevectors (self->angles);
	glm::vec3 ad_start = self->origin;
	ad_start.z = ad_start.z + 8.0f;
	G->v_forward.z = 0.0f;
	qbi::normalize (G->v_forward);
	glm::vec3 ad_end = ad_start + (G->v_forward * 24.0f);
	bi::traceline (ad_start, ad_end, 1.0f, self);
	// solid at waist
	if (G->trace_fraction < 1.0f)
	{
		ad_start.z = (ad_start.z + self->maxs.z) - 8.0f;
		ad_end = ad_start + (G->v_forward * 24.0f);
		self.set (&qfields::movedir, G->trace_plane_normal * -50.0f);
		bi::traceline (ad_start, ad_end, 1.0f, self);
		// open at eye level
		if (G->trace_fraction == 1.0f)
		{
			self.set (&qfields::flags, (float)((int)self->flags | (int)qk::FL_WATERJUMP));
			QSETF (self, fld::velocity_z, 490953, 225.0f);
			self.set (&qfields::flags, self->flags - (float)((int)self->flags & (int)qk::FL_JUMPRELEASED));
			// safety net
			self.set (&qfields::teleport_time, G->time + 2.0f);
			return;
		}
	}
}

// ad/ad_client.qc:1645
void ad_ClientRespawn ()
{
	QCPP_FN (ad_ClientRespawn);
	qc::ad_rnd_ResetRandomSeed (game::self (), qk::ad_RND_NORESETDEATH);
	if (G->coop != 0.0f)
	{
		// make a copy of the dead body for appearances sake
		qc::ad_CopyToBodyQue (G->self);
		// get the spawn parms as they were at level start
		qc::setspawnparms (G->self);
		// respawn
		qc::ad_PutClientInServer ();
		return;
	}
	if (G->deathmatch != 0.0f)
	{
		// make a copy of the dead body for appearances sake
		qc::ad_CopyToBodyQue (G->self);
		// set default spawn parms
		qc::ad_SetNewParms ();
		// respawn
		qc::ad_PutClientInServer ();
		return;
	}
	bi::localcmd (QS ("restart\n"));
}

// ad/ad_client.qc:1665
void ad_ClientDeath ()
{
	QCPP_FN (ad_ClientDeath);
	if ((float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND) != 0.0f)
	{
		float ad_forward = qbi::vlen (E (G->self)->velocity);
		ad_forward = ad_forward - 20.0f;
		if (ad_forward <= 0.0f)
		{
			game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		}
		else
		{
			glm::vec3 v0 = ad_forward * qbi::normalize (E (G->self)->velocity);
			game::self ().set (&qfields::velocity, v0);
		}
	}
	if (E (G->self)->deadflag == qk::DEAD_DEAD)
	{
		if (E (G->self)->button2 || E (G->self)->button1 || E (G->self)->button0)
		{
			return;
		}
		game::self ().set (&qfields::deadflag, qk::DEAD_RESPAWNABLE);
		return;
	}
	if ((!E (G->self)->button2 && !E (G->self)->button1) && !E (G->self)->button0)
	{
		return;
	}
	game::self ().set (&qfields::button2, 0.0f);
	game::self ().set (&qfields::button1, 0.0f);
	game::self ().set (&qfields::button0, 0.0f);
	qc::ad_ClientRespawn ();
}

// ad/ad_client.qc:1737
void ad_ClientObituary (Ent ad_targ, Ent ad_attacker)
{
	QCPP_FN (ad_ClientObituary);
	int ad_clientstring = I (77227); // (read before written on a path: the VM's slot)
	int ad_clientstring2 = I (77228); // (read before written on a path: the VM's slot)
	float ad_rnum = qbi::random ();
	if ((float)((int)E (ad_targ)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		if (QCPP_SEQ (E (ad_attacker)->classname, QS ("teledeath")))
		{
			bi::bprint (E (ad_targ)->netname);
			bi::bprint (QS (" was telefragged by "));
			bi::bprint (E (E (ad_attacker)->owner)->netname);
			bi::bprint (QS ("\n"));
			E (ad_attacker)->owner.set (&qfields::frags, E (E (ad_attacker)->owner)->frags + 1.0f);
			return;
		}
		if (QCPP_SEQ (E (ad_attacker)->classname, QS ("teledeath2")))
		{
			bi::bprint (QS ("Satan's power deflects "));
			bi::bprint (E (ad_targ)->netname);
			bi::bprint (QS ("'s telefrag\n"));
			ad_targ.set (&qfields::frags, E (ad_targ)->frags - 1.0f);
			return;
		}
		if ((float)((int)E (ad_attacker)->flags & (int)qk::FL_CLIENT) != 0.0f)
		{
			if (ad_targ == ad_attacker)
			{
				QSETF (ad_attacker, fld::frags, 491127, E (ad_attacker)->frags - 1.0f);
				bi::bprint (E (ad_targ)->netname);
				if ((E (ad_targ)->weapon == 64.0f) && (E (ad_targ)->waterlevel > 1.0f))
				{
					bi::bprint (QS (" discharges into the water.\n"));
					return;
				}
				if (E (ad_targ)->weapon == qk::IT_GRENADE_LAUNCHER)
				{
					bi::bprint (QS (" tries to put the pin back in\n"));
					return;
				}
				bi::bprint (QS (" becomes bored with life\n"));
				return;
			}
			if ((G->teamplay == 2.0f) && (E (ad_targ)->team > 0.0f) && (E (ad_targ)->team == E (ad_attacker)->team))
			{
				if (ad_rnum < 0.25f)
				{
					ad_clientstring = QS (" mows down a teammate\n").id ();
				}
				else if (ad_rnum < 0.5f)
				{
					ad_clientstring = QS (" checks his glasses\n").id ();
				}
				else if (ad_rnum < 0.75f)
				{
					ad_clientstring = QS (" gets a frag for the other team\n").id ();
				}
				else
				{
					ad_clientstring = QS (" loses another friend\n").id ();
				}
				bi::bprint (E (ad_attacker)->netname);
				bi::bprint (Str (ad_clientstring));
				ad_attacker.set (&qfields::frags, E (ad_attacker)->frags - 1.0f);
				return;
			}
			ad_attacker.set (&qfields::frags, E (ad_attacker)->frags + 1.0f);
			ad_rnum = E (ad_attacker)->weapon;
			if (ad_rnum == qk::IT_AXE)
			{
				ad_clientstring = QS (" was ax-murdered by ").id ();
				ad_clientstring2 = QS ("\n").id ();
			}
			if (ad_rnum == qk::IT_SHOTGUN)
			{
				ad_clientstring = QS (" chewed on ").id ();
				ad_clientstring2 = QS ("'s boomstick\n").id ();
			}
			if (ad_rnum == qk::IT_SUPER_SHOTGUN)
			{
				ad_clientstring = QS (" ate 2 loads of ").id ();
				ad_clientstring2 = QS ("'s buckshot\n").id ();
			}
			if (ad_rnum == qk::IT_NAILGUN)
			{
				ad_clientstring = QS (" was nailed by ").id ();
				ad_clientstring2 = QS ("\n").id ();
			}
			if (ad_rnum == qk::IT_SUPER_NAILGUN)
			{
				ad_clientstring = QS (" was punctured by ").id ();
				ad_clientstring2 = QS ("\n").id ();
			}
			if (ad_rnum == qk::IT_GRENADE_LAUNCHER)
			{
				ad_clientstring = QS (" eats ").id ();
				ad_clientstring2 = QS ("'s pineapple\n").id ();
				if (E (ad_targ)->health < -40.0f)
				{
					ad_clientstring = QS (" was gibbed by ").id ();
					ad_clientstring2 = QS ("'s grenade\n").id ();
				}
			}
			if (ad_rnum == qk::IT_ROCKET_LAUNCHER)
			{
				ad_clientstring = QS (" rides ").id ();
				ad_clientstring2 = QS ("'s rocket\n").id ();
				if (E (ad_targ)->health < -40.0f)
				{
					ad_clientstring = QS (" was gibbed by ").id ();
					ad_clientstring2 = QS ("'s rocket\n").id ();
				}
			}
			if (ad_rnum == qk::IT_LIGHTNING)
			{
				ad_clientstring = QS (" accepts ").id ();
				if (E (ad_attacker)->waterlevel > 1.0f)
				{
					ad_clientstring2 = QS ("'s discharge\n").id ();
				}
				else
				{
					ad_clientstring2 = QS ("'s shaft\n").id ();
				}
			}
			bi::bprint (E (ad_targ)->netname);
			bi::bprint (Str (ad_clientstring));
			bi::bprint (E (ad_attacker)->netname);
			bi::bprint (Str (ad_clientstring2));
			return;
		}
		QSETF (ad_targ, fld::frags, 491246, E (ad_targ)->frags - 1.0f);
		bi::bprint (E (ad_targ)->netname);
		if ((E (ad_attacker)->ad_bossflag > 0.0f) || (float)((int)E (ad_attacker)->flags & (int)qk::FL_MONSTER))
		{
			if (QI (QCPP_SNE (E (ad_attacker)->ad_deathstring, QS (""))))
			{
				bi::bprint (E (ad_attacker)->ad_deathstring);
				return;
			}
			bi::bprint (QS (" was killed by Quake!\n"));
			return;
		}
		if ((E (ad_attacker)->solid == qk::SOLID_BSP) && (ad_attacker != G->world))
		{
			bi::bprint (QS (" was squished\n"));
			return;
		}
		if (E (ad_attacker)->ad_classtype == qk::ad_CT_EXPLO_BOX)
		{
			bi::bprint (QS (" blew up\n"));
			return;
		}
		if (E (ad_attacker)->ad_classtype == qk::ad_CT_SPIKESHOOTER)
		{
			bi::bprint (QS (" did not stick around\n"));
			return;
		}
		if (E (ad_attacker)->ad_classtype == qk::ad_CT_GRENADESHOOTER)
		{
			bi::bprint (QS (" was pineappled\n"));
			return;
		}
		if (E (ad_attacker)->ad_classtype == qk::ad_CT_ROCKETSHOOTER)
		{
			bi::bprint (QS (" was blasted\n"));
			return;
		}
		if (E (ad_attacker)->ad_classtype == qk::ad_CT_LIGHTSHOOTER)
		{
			bi::bprint (QS (" was struck down\n"));
			return;
		}
		if (E (ad_attacker)->ad_classtype == qk::ad_CT_GASSHOOTER)
		{
			bi::bprint (QS (" was burnt to a crisp\n"));
			return;
		}
		if (E (ad_attacker)->ad_classtype == qk::ad_CT_PENDULUM)
		{
			bi::bprint (QS (" was cleaved in two\n"));
			return;
		}
		if (E (ad_attacker)->ad_classtype == qk::ad_CT_SAWBLADE)
		{
			bi::bprint (QS (" was sliced to pieces\n"));
			return;
		}
		if (E (ad_attacker)->ad_classtype == qk::ad_CT_FIREBALL)
		{
			bi::bprint (QS (" ate a lavaball\n"));
			return;
		}
		if (E (ad_attacker)->ad_classtype == qk::ad_CT_TRIGLEVEL)
		{
			bi::bprint (QS (" tried to leave\n"));
			return;
		}
		if (E (ad_targ)->watertype == -3.0f)
		{
			if (qbi::random () < 0.5f)
			{
				bi::bprint (QS (" sleeps with the fishes\n"));
				return;
			}
			bi::bprint (QS (" sucks it down\n"));
			return;
		}
		if (E (ad_targ)->watertype == -4.0f)
		{
			if (qbi::random () < 0.5f)
			{
				bi::bprint (QS (" gulped a load of slime\n"));
				return;
			}
			bi::bprint (QS (" can't exist on slime alone\n"));
			return;
		}
		if (E (ad_targ)->watertype == -5.0f)
		{
			if (E (ad_targ)->health < -15.0f)
			{
				bi::bprint (QS (" burst into flames\n"));
				return;
			}
			if (qbi::random () < 0.5f)
			{
				bi::bprint (QS (" turned into hot slag\n"));
				return;
			}
			bi::bprint (QS (" visits the Volcano God\n"));
			return;
		}
		if (E (ad_targ)->ad_burning != 0.0f)
		{
			bi::bprint (QS (" was burnt to a crisp\n"));
			return;
		}
		if (E (ad_targ)->ad_poisoned != 0.0f)
		{
			bi::bprint (QS (" was poisoned\n"));
			return;
		}
		if (E (ad_targ)->ad_bleeding != 0.0f)
		{
			bi::bprint (QS (" bled to death\n"));
			return;
		}
		if (QCPP_SEQ (E (ad_targ)->deathtype, QS ("loadingevil")))
		{
			ad_targ.set (&qfields::deathtype, G->ad_string_null);
			bi::bprint (QS (" is too EVIL to live again!\n"));
			return;
		}
		if (QCPP_SEQ (E (ad_targ)->deathtype, QS ("falling")))
		{
			ad_targ.set (&qfields::deathtype, G->ad_string_null);
			bi::bprint (QS (" fell to his death\n"));
			return;
		}
		if (E (ad_targ)->ad_touchedvoid != 0.0f)
		{
			ad_targ.set (&qfields::deathtype, G->ad_string_null);
			bi::bprint (QS (" touched the void\n"));
			return;
		}
		bi::bprint (QS (" is dead Jim!\n"));
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
