// client.cpp -- the game code of QuakeC's client.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/dwell.h"
#include "decls/frikbot.h"
#include "decls/hip.h"
#include "decls/honey.h"
#include "decls/items.h"
#include "decls/player.h"
#include "decls/rogue.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_carry.h"
#include "decls/vr_grapple.h"
#include "decls/vr_melee.h"
#include "decls/vr_mg.h"
#include "decls/vr_mg3.h"
#include "decls/vr_mg3_shub.h"
#include "decls/vr_reload.h"
#include "decls/vr_run.h"
#include "decls/vr_smallgibs.h"
#include "decls/vr_stealth.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/client.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
constexpr int VR_OBIT_WEAPONS_ = 11806;
constexpr int VR_OBIT_MONSTERS_ = 11740;
constexpr int VR_OBIT_TRAPS_ = 11788;
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int targetname = 91;
constexpr int nextthink = 46;
constexpr int frags = 49;
constexpr int flags = 76;
constexpr int air_finished = 493;
constexpr int super_damage_finished = 479;
constexpr int radsuit_finished = 480;
constexpr int lavasuit_finished = 705;
constexpr int invisible_finished = 478;
constexpr int invincible_finished = 477;
constexpr int invincible_time = 481;
constexpr int wetsuit_finished = 2739;
constexpr int empathy_finished = 2741;
constexpr int mainhand_melee_attack_finished = 621;
constexpr int offhand_melee_attack_finished = 624;
constexpr int velocity = 16;
constexpr int velocity_z = 18;
constexpr int pain_finished = 476;
constexpr int dmgtime = 2093;
constexpr int velocity_y = 17;
constexpr int invisible_time = 483;
constexpr int super_time = 485;
constexpr int rad_time = 487;
constexpr int lavasuit_time = 706;
constexpr int wetsuit_time = 2740;
constexpr int empathy_time = 2742;
constexpr int in_melee = 622;
constexpr int melee_hit_sound_played = 623;
constexpr int offhand_in_melee = 625;
constexpr int offhand_melee_hit_sound_played = 626;
} // namespace fld
namespace qb
{
constexpr int sprintf = 65;
constexpr int error = 9;
constexpr int find = 17;
constexpr int objerror = 10;
constexpr int changelevel = 48;
constexpr int strlen = 60;
constexpr int localcmd = 39;
constexpr int setorigin = 3;
constexpr int bprint = 21;
constexpr int cvar_set = 49;
constexpr int remove = 14;
constexpr int findradius = 20;
constexpr int makevectors = 2;
constexpr int tracebox = 208;
constexpr int traceline = 15;
constexpr int pointcontents = 36;
constexpr int spawn = 13;
constexpr int vtos = 24;
constexpr int dprint = 22;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int nextent = 41;
constexpr int liquidentry = 308;
constexpr int watersplash = 309;
constexpr int waterclimb = 310;
constexpr int ftos = 23;
constexpr int hitmodel_segment = 210;
constexpr int lagcompbegin = 211;
constexpr int lagcompend = 212;
constexpr int isragdoll = 149;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int info_intermission = 2307;
constexpr int SetChangeParms = 2308;
constexpr int OnSpawnServerBeforeLoad = 2309;
constexpr int OnSpawnServerAfterLoad = 2310;
constexpr int OnLoadGame = 2311;
constexpr int SetNewParms = 2312;
constexpr int DecodeLevelParms = 2313;
constexpr int FindIntermission = 2314;
constexpr int GotoNextMap = 2315;
constexpr int ExitIntermission = 2316;
constexpr int IntermissionThink = 2317;
constexpr int execute_changelevel = 2318;
constexpr int changelevel_touch = 2319;
constexpr int trigger_changelevel = 2320;
constexpr int respawn = 2321;
constexpr int ClientKill = 2322;
constexpr int VR_DMPlaceBlocked = 2323;
constexpr int VR_DMSpotBlocked = 2324;
constexpr int VR_DMSpotBeside = 2325;
constexpr int VR_BesideSpotTake = 2326;
constexpr int VR_DMBesideSpot = 2327;
constexpr int VR_DMSpotClear = 2328;
constexpr int VR_CoopSpotNext = 2329;
constexpr int VR_CoopSpotRound = 2330;
constexpr int VR_CoopSpawnPoint = 2331;
constexpr int SelectSpawnPoint = 2332;
constexpr int PutClientInServer = 2333;
constexpr int SpawnAllAmmoBoxWeapons = 2334;
constexpr int info_player_start = 2335;
constexpr int info_player_start2 = 2336;
constexpr int testplayerstart = 2337;
constexpr int info_player_deathmatch = 2338;
constexpr int info_player_coop = 2339;
constexpr int NextLevel = 2340;
constexpr int CheckRules = 2341;
constexpr int PlayerDeathThink = 2342;
constexpr int PlayerJump = 2343;
constexpr int VR_PlayerWaterSplash = 2344;
constexpr int WaterMove = 2345;
constexpr int WaterJumpTry = 2346;
constexpr int VR_WaterClimb_FreeHands = 2347;
constexpr int VR_WaterClimb_Climbed = 2348;
constexpr int VR_WaterJumpByHand = 2349;
constexpr int CheckWaterJump = 2350;
constexpr int doWetsuit = 2351;
constexpr int PlayerPreThink = 2352;
constexpr int VR_Powerup_Warn = 2353;
constexpr int VR_Powerup_Expire = 2354;
constexpr int VR_Powerup_Glow = 2355;
constexpr int CheckPowerups = 2356;
constexpr int PlayerPostThink = 2357;
constexpr int ClientConnect = 2358;
constexpr int ClientDisconnect = 2359;
constexpr int ClientObituary = 2360;
constexpr int DoMainHandMeleeImpl = 2361;
constexpr int DoMainHandMelee = 2362;
constexpr int DoOffHandMeleeImpl = 2363;
constexpr int DoOffHandMelee = 2364;
constexpr int DoXHandMeleeImpl = 2365;
constexpr int DoXHandMelee = 2366;
constexpr int VR_Melee_Deal = 2367;
constexpr int VR_Melee_DealAll = 2368;
constexpr int PlayerVRMeleeImpl = 2369;
constexpr int VR_Headbutt_Reaches = 2370;
constexpr int VR_Headbutt_Target = 2371;
constexpr int VR_Headbutt_TargetNow = 2372;
constexpr int VR_Headbutt_Hit = 2373;
constexpr int PlayerVRMeleeHeadbutt = 2374;
constexpr int PlayerVRMelee = 2375;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// client.qc:2704
void ArrayGet_VR_OBIT_WEAPONS (float __indexg)
{
	QCPP_ENTERF(24841, 2);
	// {
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 31.0f)
		{
			if (__indexg < 16.0f)
			{
				if (__indexg < 8.0f)
				{
					if (__indexg < 4.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG(g::VR_OBIT_WEAPONS_); return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 1); return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 2); return;
						}
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 3); return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 4); return;
					}
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 5); return;
					}
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 6); return;
					}
				}
				if (__indexg < 12.0f)
				{
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 7); return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 8); return;
					}
					if (__indexg < 10.0f)
					{
						QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 9); return;
					}
					if (__indexg < 11.0f)
					{
						QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 10); return;
					}
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 11); return;
				}
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 12); return;
				}
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 13); return;
				}
				if (__indexg < 15.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 14); return;
				}
			}
			if (__indexg < 23.0f)
			{
				if (__indexg < 19.0f)
				{
					if (__indexg < 16.0f)
					{
						QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 15); return;
					}
					if (__indexg < 17.0f)
					{
						QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 16); return;
					}
					if (__indexg < 18.0f)
					{
						QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 17); return;
					}
				}
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 18); return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 19); return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 20); return;
				}
				if (__indexg < 22.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 21); return;
				}
			}
			if (__indexg < 27.0f)
			{
				if (__indexg < 23.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 22); return;
				}
				if (__indexg < 24.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 23); return;
				}
				if (__indexg < 25.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 24); return;
				}
				if (__indexg < 26.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 25); return;
				}
			}
			if (__indexg < 27.0f)
			{
				QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 26); return;
			}
			if (__indexg < 28.0f)
			{
				QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 27); return;
			}
			if (__indexg < 29.0f)
			{
				QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 28); return;
			}
			if (__indexg < 30.0f)
			{
				QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 29); return;
			}
		}
		if (__indexg < 46.0f)
		{
			if (__indexg < 38.0f)
			{
				if (__indexg < 34.0f)
				{
					if (__indexg < 31.0f)
					{
						QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 30); return;
					}
					if (__indexg < 32.0f)
					{
						QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 31); return;
					}
					if (__indexg < 33.0f)
					{
						QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 32); return;
					}
				}
				if (__indexg < 34.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 33); return;
				}
				if (__indexg < 35.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 34); return;
				}
				if (__indexg < 36.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 35); return;
				}
				if (__indexg < 37.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 36); return;
				}
			}
			if (__indexg < 42.0f)
			{
				if (__indexg < 38.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 37); return;
				}
				if (__indexg < 39.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 38); return;
				}
				if (__indexg < 40.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 39); return;
				}
				if (__indexg < 41.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 40); return;
				}
			}
			if (__indexg < 42.0f)
			{
				QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 41); return;
			}
			if (__indexg < 43.0f)
			{
				QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 42); return;
			}
			if (__indexg < 44.0f)
			{
				QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 43); return;
			}
			if (__indexg < 45.0f)
			{
				QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 44); return;
			}
		}
		if (__indexg < 53.0f)
		{
			if (__indexg < 49.0f)
			{
				if (__indexg < 46.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 45); return;
				}
				if (__indexg < 47.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 46); return;
				}
				if (__indexg < 48.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 47); return;
				}
			}
			if (__indexg < 49.0f)
			{
				QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 48); return;
			}
			if (__indexg < 50.0f)
			{
				QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 49); return;
			}
			if (__indexg < 51.0f)
			{
				QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 50); return;
			}
			if (__indexg < 52.0f)
			{
				QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 51); return;
			}
		}
		if (__indexg < 57.0f)
		{
			if (__indexg < 53.0f)
			{
				QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 52); return;
			}
			if (__indexg < 54.0f)
			{
				QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 53); return;
			}
			if (__indexg < 55.0f)
			{
				QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 54); return;
			}
			if (__indexg < 56.0f)
			{
				QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 55); return;
			}
		}
		if (__indexg < 57.0f)
		{
			QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 56); return;
		}
		if (__indexg < 58.0f)
		{
			QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 57); return;
		}
		if (__indexg < 59.0f)
		{
			QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 58); return;
		}
		if (__indexg < 60.0f)
		{
			QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 59); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 60.0f));
	QCPP_RETURNG(g::VR_OBIT_WEAPONS_ + 59); return;
}

// client.qc:2646
void ArrayGet_VR_OBIT_MONSTERS (float __indexg)
{
	QCPP_ENTERF(24842, 2);
	// {
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 25.0f)
		{
			if (__indexg < 13.0f)
			{
				if (__indexg < 7.0f)
				{
					if (__indexg < 4.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG(g::VR_OBIT_MONSTERS_); return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 1); return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 2); return;
						}
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 3); return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 4); return;
					}
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 5); return;
					}
				}
				if (__indexg < 10.0f)
				{
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 6); return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 7); return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 8); return;
					}
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 9); return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 10); return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 11); return;
				}
			}
			if (__indexg < 19.0f)
			{
				if (__indexg < 16.0f)
				{
					if (__indexg < 13.0f)
					{
						QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 12); return;
					}
					if (__indexg < 14.0f)
					{
						QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 13); return;
					}
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 14); return;
					}
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 15); return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 16); return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 17); return;
				}
			}
			if (__indexg < 22.0f)
			{
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 18); return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 19); return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 20); return;
				}
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 21); return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 22); return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 23); return;
			}
		}
		if (__indexg < 37.0f)
		{
			if (__indexg < 31.0f)
			{
				if (__indexg < 28.0f)
				{
					if (__indexg < 25.0f)
					{
						QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 24); return;
					}
					if (__indexg < 26.0f)
					{
						QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 25); return;
					}
					if (__indexg < 27.0f)
					{
						QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 26); return;
					}
				}
				if (__indexg < 28.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 27); return;
				}
				if (__indexg < 29.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 28); return;
				}
				if (__indexg < 30.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 29); return;
				}
			}
			if (__indexg < 34.0f)
			{
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 30); return;
				}
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 31); return;
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 32); return;
				}
			}
			if (__indexg < 34.0f)
			{
				QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 33); return;
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 34); return;
			}
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 35); return;
			}
		}
		if (__indexg < 43.0f)
		{
			if (__indexg < 40.0f)
			{
				if (__indexg < 37.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 36); return;
				}
				if (__indexg < 38.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 37); return;
				}
				if (__indexg < 39.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 38); return;
				}
			}
			if (__indexg < 40.0f)
			{
				QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 39); return;
			}
			if (__indexg < 41.0f)
			{
				QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 40); return;
			}
			if (__indexg < 42.0f)
			{
				QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 41); return;
			}
		}
		if (__indexg < 46.0f)
		{
			if (__indexg < 43.0f)
			{
				QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 42); return;
			}
			if (__indexg < 44.0f)
			{
				QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 43); return;
			}
			if (__indexg < 45.0f)
			{
				QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 44); return;
			}
		}
		if (__indexg < 46.0f)
		{
			QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 45); return;
		}
		if (__indexg < 47.0f)
		{
			QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 46); return;
		}
		if (__indexg < 48.0f)
		{
			QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 47); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 48.0f));
	QCPP_RETURNG(g::VR_OBIT_MONSTERS_ + 47); return;
}

// client.qc:2679
void ArrayGet_VR_OBIT_TRAPS (float __indexg)
{
	QCPP_ENTERF(24843, 2);
	// {
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 10.0f)
		{
			if (__indexg < 5.0f)
			{
				if (__indexg < 1.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_TRAPS_); return;
				}
				if (__indexg < 2.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_TRAPS_ + 1); return;
				}
				if (__indexg < 3.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_TRAPS_ + 2); return;
				}
				if (__indexg < 4.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_TRAPS_ + 3); return;
				}
			}
			if (__indexg < 7.0f)
			{
				if (__indexg < 5.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_TRAPS_ + 4); return;
				}
				if (__indexg < 6.0f)
				{
					QCPP_RETURNG(g::VR_OBIT_TRAPS_ + 5); return;
				}
			}
			if (__indexg < 7.0f)
			{
				QCPP_RETURNG(g::VR_OBIT_TRAPS_ + 6); return;
			}
			if (__indexg < 8.0f)
			{
				QCPP_RETURNG(g::VR_OBIT_TRAPS_ + 7); return;
			}
			if (__indexg < 9.0f)
			{
				QCPP_RETURNG(g::VR_OBIT_TRAPS_ + 8); return;
			}
		}
		if (__indexg < 14.0f)
		{
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG(g::VR_OBIT_TRAPS_ + 9); return;
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG(g::VR_OBIT_TRAPS_ + 10); return;
			}
			if (__indexg < 12.0f)
			{
				QCPP_RETURNG(g::VR_OBIT_TRAPS_ + 11); return;
			}
			if (__indexg < 13.0f)
			{
				QCPP_RETURNG(g::VR_OBIT_TRAPS_ + 12); return;
			}
		}
		if (__indexg < 16.0f)
		{
			if (__indexg < 14.0f)
			{
				QCPP_RETURNG(g::VR_OBIT_TRAPS_ + 13); return;
			}
			if (__indexg < 15.0f)
			{
				QCPP_RETURNG(g::VR_OBIT_TRAPS_ + 14); return;
			}
		}
		if (__indexg < 16.0f)
		{
			QCPP_RETURNG(g::VR_OBIT_TRAPS_ + 15); return;
		}
		if (__indexg < 17.0f)
		{
			QCPP_RETURNG(g::VR_OBIT_TRAPS_ + 16); return;
		}
		if (__indexg < 18.0f)
		{
			QCPP_RETURNG(g::VR_OBIT_TRAPS_ + 17); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 18.0f));
	QCPP_RETURNG(g::VR_OBIT_TRAPS_ + 17); return;
}


/*QUAKED info_intermission (1 0.5 0.5) (-16 -16 -16) (16 16 16)
This is the camera point for the intermission.
Use mangle instead of angle, so you can set pitch or roll as well as yaw.  'pitch roll yaw'
*/
// client.qc:18
void info_intermission ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_intermission, 1);
	// MG3_RuneRemoved(); // Dawn of the Machine: a view only with so many runes (vr_mg3_defs.qc)
	QCPP_CALL(179139, 0, qct::MG3_RuneRemoved);
	// };
}

// client.qc:32
void SetChangeParms ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SetChangeParms, 1);
	float carryHealthCap, t0;
	// VR_FlatDual_LevelEnd(); // (flat-screen play's dual reload under way: the holstered gun back in its hand first)
	qc::VR_FlatDual_LevelEnd();
	// if(AD_SetChangeParms()) return; // AD support: AD's level state (parm57..72), an exit's inventory reset (vr_ad_bridge.qc)
	t0 = qc::AD_SetChangeParms() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// VR_Embed_LevelEnd(self); // (a blade held in a body: back in the hand, vr_embedhold.qc)
	qc::VR_Embed_LevelEnd(G->self.ofs ());
	// MG3_EncodeParms(); // (Dawn of the Machine's upgrades: kept even by the SetNewParms below, vr_mg3_defs.qc)
	qc::MG3_EncodeParms();
	// VR_MagHolster_EncodeParms(); // (parm73: the bound weapons home first, so the holsters' parms below have them)
	qc::VR_MagHolster_EncodeParms();
	// if(self.health <= 0)
	if (E(G->self)->health <= 0.0f)
	{
		// SetNewParms();
		qc::SetNewParms();
		// parm22 = self.steam; // Save the current team of the player
		G->parm22 = E(G->self)->steam;
		// return;
		return;
	}
	// if(MG1_Hub()) { SetNewParms(); return; }
	t0 = qc::MG1_Hub() != 0.0f;
	if (QI(t0))
	{
		qc::SetNewParms();
		return;
	}
	// VR_HandGrenade_LevelEnd(); // an unarmed hand grenade in a hand: its rocket goes on with you (vr_grenade.qc)
	qc::VR_HandGrenade_LevelEnd();
	// VR_Reload_LevelEnd(); // a round in a hand back into the reserve (vr_reload.qc)
	qc::VR_Reload_LevelEnd();
	// VR_ItemUtil_EntDelItem(self, IID_KEY1);
	qc::VR_ItemUtil_EntDelItem(G->self.ofs (), G->AID_LAVA_NAILS_);
	// VR_ItemUtil_EntDelItem(self, IID_KEY2);
	qc::VR_ItemUtil_EntDelItem(G->self.ofs (), G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// VR_ItemUtil_EntDelItem(self, IID_INVISIBILITY);
	qc::VR_ItemUtil_EntDelItem(G->self.ofs (), G->AID_PLASMA_);
	// VR_ItemUtil_EntDelItem(self, IID_INVULNERABILITY);
	qc::VR_ItemUtil_EntDelItem(G->self.ofs (), G->FL_CLIENT_);
	// VR_ItemUtil_EntDelItem(self, IID_SUIT);
	qc::VR_ItemUtil_EntDelItem(G->self.ofs (), G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// VR_ItemUtil_EntDelItem(self, IID_QUAD);
	qc::VR_ItemUtil_EntDelItem(G->self.ofs (), G->MOVETYPE_BOUNCE_);
	// VR_ItemUtil_EntDelItem(self, IID_WETSUIT);
	qc::VR_ItemUtil_EntDelItem(G->self.ofs (), G->IID_WETSUIT_);
	// VR_ItemUtil_EntDelItem(self, IID_EMPATHY_SHIELDS);
	qc::VR_ItemUtil_EntDelItem(G->self.ofs (), G->IID_EMPATHY_SHIELDS_);
	// VR_ItemUtil_EntDelItem(self, IID_ANTIGRAV);
	qc::VR_ItemUtil_EntDelItem(G->self.ofs (), G->IID_ANTIGRAV_);
	// VR_ItemUtil_EntDelItem(self, IID_SHIELD);
	qc::VR_ItemUtil_EntDelItem(G->self.ofs (), G->IID_SHIELD_);
	// VR_ItemUtil_EntDelItem(self, IID_SUPERHEALTH);
	qc::VR_ItemUtil_EntDelItem(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.gravity = 1.0;
	game::self ().set (&qfields::gravity, 1.0f);
	// float carryHealthCap = VR_MaxHealth(self);
	carryHealthCap = qc::VR_MaxHealth(G->self.ofs ());
	// if(self.health > carryHealthCap)
	if (E(G->self)->health > carryHealthCap)
	{
		// self.health = carryHealthCap;
		game::self ().set (&qfields::health, carryHealthCap);
	}
	// if(self.health < carryHealthCap * 0.5)
	if (E(G->self)->health < (carryHealthCap * 0.5f))
	{
		// self.health = carryHealthCap * 0.5;
		game::self ().set (&qfields::health, carryHealthCap * 0.5f);
	}
	// teamplay = cvar_hget(cvarh_teamplay);
	G->teamplay = qbi::cvar_hget(G->cvarh_teamplay);
	// if(teamplay >= TEAM_CTF)
	if (G->teamplay >= G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// SetNewParms();
		qc::SetNewParms();
		// parm22 = self.steam;
		G->parm22 = E(G->self)->steam;
		// return;
		return;
	}
	// parm1 = self.items;
	G->parm1 = E(G->self)->items;
	// parm2 = self.health;
	G->parm2 = E(G->self)->health;
	// parm3 = self.armorvalue;
	G->parm3 = E(G->self)->armorvalue;
	// if(self.ammo_shells < 25)
	if (E(G->self)->ammo_shells < 25.0f)
	{
		// parm4 = 25;
		G->parm4 = 25.0f;
		// else
		// parm4 = self.ammo_shells;
	}
	else
	{
		G->parm4 = E(G->self)->ammo_shells;
		// parm5 = self.ammo_nails;
	}
	G->parm5 = E(G->self)->ammo_nails;
	// parm6 = self.ammo_rockets;
	G->parm6 = E(G->self)->ammo_rockets;
	// parm7 = self.ammo_cells;
	G->parm7 = E(G->self)->ammo_cells;
	// parm8 = self.weapon;
	G->parm8 = E(G->self)->weapon;
	// parm9 = self.armortype * 100;
	G->parm9 = E(G->self)->armortype * 100.0f;
	// parm10 = self.weapon2;
	G->parm10 = E(G->self)->weapon2;
	// parm11 = self.holsterweapon0;
	G->parm11 = E(G->self)->holsterweapon0;
	// parm12 = self.holsterweapon1;
	G->parm12 = E(G->self)->holsterweapon1;
	// parm13 = self.holsterweapon2;
	G->parm13 = E(G->self)->holsterweapon2;
	// parm14 = self.holsterweapon3;
	G->parm14 = E(G->self)->holsterweapon3;
	// parm15 = self.holsterweapon4;
	G->parm15 = E(G->self)->holsterweapon4;
	// parm16 = self.holsterweapon5;
	G->parm16 = E(G->self)->holsterweapon5;
	// parm17 = self.hipnotic_items;
	G->parm17 = E(G->self)->hipnotic_items;
	// parm18 = self.rogue_items;
	G->parm18 = E(G->self)->rogue_items;
	// parm19 = self.ammo_lava_nails;
	G->parm19 = E(G->self)->ammo_lava_nails;
	// parm20 = self.ammo_multi_rockets;
	G->parm20 = E(G->self)->ammo_multi_rockets;
	// parm21 = self.ammo_plasma;
	G->parm21 = E(G->self)->ammo_plasma;
	// parm22 = self.steam; // Save team setting
	G->parm22 = E(G->self)->steam;
	// parm23 = self.weaponflags;
	G->parm23 = E(G->self)->weaponflags;
	// parm24 = self.weaponflags2;
	G->parm24 = E(G->self)->weaponflags2;
	// parm25 = self.holsterweaponflags0;
	G->parm25 = E(G->self)->holsterweaponflags0;
	// parm26 = self.holsterweaponflags1;
	G->parm26 = E(G->self)->holsterweaponflags1;
	// parm27 = self.holsterweaponflags2;
	G->parm27 = E(G->self)->holsterweaponflags2;
	// parm28 = self.holsterweaponflags3;
	G->parm28 = E(G->self)->holsterweaponflags3;
	// parm29 = self.holsterweaponflags4;
	G->parm29 = E(G->self)->holsterweaponflags4;
	// parm30 = self.holsterweaponflags5;
	G->parm30 = E(G->self)->holsterweaponflags5;
	// parm31 = self.weaponinst.wi_clip;
	G->parm31 = E(E(G->self)->weaponinst)->wi_clip;
	// parm32 = self.weaponinst2.wi_clip;
	G->parm32 = E(E(G->self)->weaponinst2)->wi_clip;
	// parm33 = self.holsterweaponinst0.wi_clip;
	G->parm33 = E(E(G->self)->holsterweaponinst0)->wi_clip;
	// parm34 = self.holsterweaponinst1.wi_clip;
	G->parm34 = E(E(G->self)->holsterweaponinst1)->wi_clip;
	// parm35 = self.holsterweaponinst2.wi_clip;
	G->parm35 = E(E(G->self)->holsterweaponinst2)->wi_clip;
	// parm36 = self.holsterweaponinst3.wi_clip;
	G->parm36 = E(E(G->self)->holsterweaponinst3)->wi_clip;
	// parm37 = self.holsterweaponinst4.wi_clip;
	G->parm37 = E(E(G->self)->holsterweaponinst4)->wi_clip;
	// parm38 = self.holsterweaponinst5.wi_clip;
	G->parm38 = E(E(G->self)->holsterweaponinst5)->wi_clip;
	// parm41 = self.weaponinst.wi_uid;
	G->parm41 = E(E(G->self)->weaponinst)->wi_uid;
	// parm42 = self.weaponinst2.wi_uid;
	G->parm42 = E(E(G->self)->weaponinst2)->wi_uid;
	// parm43 = self.holsterweaponinst0.wi_uid;
	G->parm43 = E(E(G->self)->holsterweaponinst0)->wi_uid;
	// parm44 = self.holsterweaponinst1.wi_uid;
	G->parm44 = E(E(G->self)->holsterweaponinst1)->wi_uid;
	// parm45 = self.holsterweaponinst2.wi_uid;
	G->parm45 = E(E(G->self)->holsterweaponinst2)->wi_uid;
	// parm46 = self.holsterweaponinst3.wi_uid;
	G->parm46 = E(E(G->self)->holsterweaponinst3)->wi_uid;
	// parm47 = self.holsterweaponinst4.wi_uid;
	G->parm47 = E(E(G->self)->holsterweaponinst4)->wi_uid;
	// parm48 = self.holsterweaponinst5.wi_uid;
	G->parm48 = E(E(G->self)->holsterweaponinst5)->wi_uid;
	// parm49 = qvr_weaponinst_next;
	G->parm49 = G->qvr_weaponinst_next;
	// parm64 = AD_PackWeaponUpgrades(self); // AD support: the carried weapons' upgrades (vr_ad_bridge.qc)
	G->parm64 = qc::AD_PackWeaponUpgrades(G->self.ofs ());
	// parm76 = DW_PackWeaponVariants(self); // Dwell support: the carried weapons' variants (dwell/dw_items.qc)
	G->parm76 = qc::DW_PackWeaponVariants(G->self.ofs ());
	// parm77 = VR_Attach_Pack(self); // the carried weapons' attachments (vr_attach.qc)
	G->parm77 = qc::VR_Attach_Pack(G->self.ofs ());
	// WeaponInst_PackHot(self); // (the blades still glowing: parm65..72)
	qc::WeaponInst_PackHot(G->self.ofs ());
	// parm50 = self.vr_flashlight_state; // (bits 0..18: the engine's lamp; bit 19: a chainsaw's cord pulled)
	G->parm50 = E(G->self)->vr_flashlight_state;
	// if(self.vr_saw_cord_pulled) parm50 = parm50 + VR_PARM50_SAW_CORD_PULLED;
	if (E(G->self)->vr_saw_cord_pulled != 0.0f)
	{
		G->parm50 = G->parm50 + G->QVR_VRBITS0_OFFHAND_SECONDARY_;
	}
	// parm74 = self.vr_bullettime_spent; // (bullet time's meter, kept from level to level: vr_bullettime.cpp)
	G->parm74 = E(G->self)->vr_bullettime_spent;
	// parm75 = self.vr_pp_mask; // (the armour plates shown: which ones, kept from level to level: vr_playerplates.qc)
	G->parm75 = E(G->self)->vr_pp_mask;
	// };
}

// client.qc:182
void OnSpawnServerBeforeLoad ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::OnSpawnServerBeforeLoad, 1);
	// VR_CVars_InitAllHandles();
	QCPP_CALL(179309, 0, qct::VR_CVars_InitAllHandles);
	// }
}

// client.qc:190
void OnSpawnServerAfterLoad ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::OnSpawnServerAfterLoad, 1);
	// VR_CVars_InitAllHandles();
	QCPP_CALL(179311, 0, qct::VR_CVars_InitAllHandles);
	// }
}

// client.qc:200
void OnLoadGame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::OnLoadGame, 1);
	int p;
	// VR_CVars_InitAllHandles();
	qc::VR_CVars_InitAllHandles();
	// vr_ammobox_rolled_map = TRUE; // (the map's boxes rolled before the save; an older save's flag was not kept)
	G->vr_ammobox_rolled_map = G->TRUE_;
	// VR_Skewer_ListRebuild(); // (the skewered gibs' list: an older save had none)
	qc::VR_Skewer_ListRebuild();
	// VR_AM_AfterLoad(); // the armed monsters' row cache: the map's spawn filled it for another kind than the save's
	qc::VR_AM_AfterLoad();
	// SUB_DoLater(VR_Crackles_AfterLoad, 0.1); // the torches' and fires' crackles started again (sounds are not saved)
	qc::SUB_DoLater(G->VR_Crackles_AfterLoad.num (), 0.100000001f);
	// VR_Tips_Reapply(); // (TRIGGERED tips used before the save: shown again)
	qc::VR_Tips_Reapply();
	// AD_LoadedGame(); // AD support: the loaded game's Evil skill choice, an older save's upgrades (vr_ad_player.qc)
	qc::AD_LoadedGame();
	// VR_ADGun_LegacyWorld(); // AD support: an older save's eliminator's plasma guns the centurion's (vr_ad_enemyguns.qc)
	qc::VR_ADGun_LegacyWorld();
	// WeaponInst_RepairAll(); // weapon references that are no records made records again (embedbay: vr_weaponinst.qc)
	qc::WeaponInst_RepairAll();
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// while(p)
	for (;;)
	{
		frame.loop (1);
		if (!p) break;
		// p.vr_weapon_load_until = time + max(0, cvar_hget(cvarh_vr_weapon_load_grace));
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_weapon_load_grace);
		F(OFS_RETURN) = qbi::max_(0.0f, F(OFS_RETURN));
		Ent (p).set (&qfields::vr_weapon_load_until, G->time + F(OFS_RETURN));
		// p.vr_weapon_load_main = VRGetEntWeaponInst(p, cVR_MainHand);
		I(OFS_RETURN) = qc::VRGetEntWeaponInst(p, G->TRUE_);
		Ent (p).set (&qfields::vr_weapon_load_main, Ent (I(OFS_RETURN)));
		// p.vr_weapon_load_off = VRGetEntWeaponInst(p, cVR_OffHand);
		I(OFS_RETURN) = qc::VRGetEntWeaponInst(p, G->cVR_OffHand);
		Ent (p).set (&qfields::vr_weapon_load_off, Ent (I(OFS_RETURN)));
		// VR_ADGun_EnsureCarried(p);
		qc::VR_ADGun_EnsureCarried(p);
		// VR_ADMelee_EnsureCarried(p);
		qc::VR_ADMelee_EnsureCarried(p);
		// WeaponInst_OwnedSync(p, FALSE); // the variants his weapons are his (an older save's: owned from them)
		qc::WeaponInst_OwnedSync(p, G->cVR_OffHand);
		// p = VR_NextPlayer(p);
		p = QBUILTINI(qb::find, p, fld::classname, QSTR(53483, "player"));
	}
	// }
	// }
}

// client.qc:230
void SetNewParms ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SetNewParms, 1);
	float ternary, t0;
	bool t1;
	// if(VR_GameUtil_EnableHoneyExtensions())
	t0 = qc::VR_GameUtil_EnableHoneyExtensions() != 0.0f;
	if (QI(t0))
	{
		// SUB_DoLater(Honey_UpdateSecrets, 0.2);
		qc::SUB_DoLater(G->Honey_UpdateSecrets.num (), 0.200000003f);
	}
	// if(VR_GameUtil_InTutorialMap())
	t0 = qc::VR_GameUtil_InTutorialMap() != 0.0f;
	if (QI(t0))
	{
		// parm1 = 0;
		G->parm1 = 0.0f;
		// else
		// parm1 = IT_SHOTGUN | IT_AXE;
	}
	else
	{
		G->parm1 = 4097.0f;
		// parm2 = VR_BaseHealth();
	}
	G->parm2 = qc::VR_BaseHealth();
	// parm3 = 0;
	G->parm3 = 0.0f;
	// parm4 = mapname == "vrtutorial" ? 0 : 25; // (the tutorial: no shells until its range)
	if (QCPP_SEQ(G->mapname, QSTR(54064, "vrtutorial")))
	{
		ternary = 0.0f;
	}
	else
	{
		ternary = 25.0f;
	}
	G->parm4 = ternary;
	// parm5 = 0;
	G->parm5 = 0.0f;
	// parm6 = 0;
	G->parm6 = 0.0f;
	// parm7 = 0;
	G->parm7 = 0.0f;
	// parm8 = WID_FIST;
	G->parm8 = 0.0f;
	// parm9 = 0;
	G->parm9 = 0.0f;
	// parm10 = WID_FIST;
	G->parm10 = 0.0f;
	// parm11 = WID_FIST;
	G->parm11 = 0.0f;
	// parm12 = WID_FIST;
	G->parm12 = 0.0f;
	// if(VR_GameUtil_InTutorialMap())
	t0 = qc::VR_GameUtil_InTutorialMap() != 0.0f;
	if (QI(t0))
	{
		// parm13 = WID_FIST;
		G->parm13 = 0.0f;
		// parm14 = WID_FIST;
		G->parm14 = 0.0f;
		// else
		// parm13 = WID_AXE;
	}
	else
	{
		G->parm13 = 2.0f;
		// parm14 = WID_SHOTGUN;
		G->parm14 = 4.0f;
		// parm15 = WID_FIST;
	}
	G->parm15 = 0.0f;
	// parm16 = WID_FIST;
	G->parm16 = 0.0f;
	// parm17 = 0;
	G->parm17 = 0.0f;
	// if(deathmatch && teamplay >= TEAM_CTF) // (the grapple is Quake VR's own)
	if (G->deathmatch && (G->teamplay >= G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))
	{
		// parm18 = ROGUE_IT_GRAPPLE;
		G->parm18 = G->QVR_VRBITS0_OFFHAND_RELOADING_;
		// else
		// parm18 = 0;
	}
	else
	{
		G->parm18 = 0.0f;
		// parm19 = 0;
	}
	G->parm19 = 0.0f;
	// parm20 = 0;
	G->parm20 = 0.0f;
	// parm21 = 0;
	G->parm21 = 0.0f;
	// parm22 = -1; // CTF: reset current team selection
	G->parm22 = -1.0f;
	// parm23 = 0;
	G->parm23 = 0.0f;
	// parm24 = 0;
	G->parm24 = 0.0f;
	// parm25 = 0;
	G->parm25 = 0.0f;
	// parm26 = 0;
	G->parm26 = 0.0f;
	// parm27 = 0;
	G->parm27 = 0.0f;
	// parm28 = 0;
	G->parm28 = 0.0f;
	// parm29 = 0;
	G->parm29 = 0.0f;
	// parm30 = 0;
	G->parm30 = 0.0f;
	// parm31 = 0;
	G->parm31 = 0.0f;
	// parm32 = 0;
	G->parm32 = 0.0f;
	// parm33 = 0;
	G->parm33 = 0.0f;
	// parm34 = 0;
	G->parm34 = 0.0f;
	// parm35 = 0;
	G->parm35 = 0.0f;
	// parm36 = 0;
	G->parm36 = 0.0f;
	// parm37 = 0;
	G->parm37 = 0.0f;
	// parm38 = 0;
	G->parm38 = 0.0f;
	// if(VR_Reload_ManualFor(parm14) && !VR_FlatReload_NewGameCycles())
	t0 = qc::VR_Reload_ManualFor(G->parm14);
	t1 = t0 != 0.0f;
	if (t1)
	{
		t1 = !qc::VR_FlatReload_NewGameCycles();
	}
	if (t0 && t1)
	{
		// parm36 = min(WeaponIdToBaseClipSize(parm14), parm4);
		F(OFS_PARM0) = qc::WeaponIdToBaseClipSize(G->parm14);
		F(OFS_PARM1) = G->parm4;
		QCPP_BUILTIN(179442, 2, 57); // min
		G->parm36 = F(OFS_RETURN);
		// parm4 = parm4 - parm36;
		G->parm4 = G->parm4 - G->parm36;
	}
	// parm41 = 0; // (new weapons: new ids)
	G->parm41 = 0.0f;
	// parm42 = 0;
	G->parm42 = 0.0f;
	// parm43 = 0;
	G->parm43 = 0.0f;
	// parm44 = 0;
	G->parm44 = 0.0f;
	// parm45 = 0;
	G->parm45 = 0.0f;
	// parm46 = 0;
	G->parm46 = 0.0f;
	// parm47 = 0;
	G->parm47 = 0.0f;
	// parm48 = 0;
	G->parm48 = 0.0f;
	// parm49 = qvr_weaponinst_next;
	G->parm49 = G->qvr_weaponinst_next;
	// parm64 = 0; // (AD support: no upgrades)
	G->parm64 = 0.0f;
	// parm77 = 0; // (no attachments)
	G->parm77 = 0.0f;
	// parm65 = 0; parm66 = 0; parm67 = 0; parm68 = 0; parm69 = 0; parm70 = 0; parm71 = 0; parm72 = 0; // (cold)
	G->parm65 = 0.0f;
	G->parm66 = 0.0f;
	G->parm67 = 0.0f;
	G->parm68 = 0.0f;
	G->parm69 = 0.0f;
	G->parm70 = 0.0f;
	G->parm71 = 0.0f;
	G->parm72 = 0.0f;
	// parm50 = 0;
	G->parm50 = 0.0f;
	// parm73 = 0; // (no magnetic holster bindings)
	G->parm73 = 0.0f;
	// parm74 = 0; // (bullet time's meter full)
	G->parm74 = 0.0f;
	// parm75 = 0; // (no armour plates)
	G->parm75 = 0.0f;
	// parm76 = 0; // (Dwell support: no variants)
	G->parm76 = 0.0f;
	// VR_Run_NewParms(); // the run's mutators: Starting Weapon, Melee Only's axe (vr_run.qc)
	qc::VR_Run_NewParms();
	// };
}

// client.qc:351
void DecodeLevelParms ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DecodeLevelParms, 1);
	float ternary, handOnly, t0, t1;
	// if(MGH_Active() && !self.MGH_reviving) SetNewParms();
	t0 = qc::MGH_Active();
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = !E(G->self)->MGH_reviving;
	}
	if (t0 && t1)
	{
		qc::SetNewParms();
	}
	// if(MG1_Hub()) SetNewParms();
	t0 = qc::MG1_Hub() != 0.0f;
	if (QI(t0))
	{
		qc::SetNewParms();
	}
	// if(VR_GameUtil_InTutorialMap())
	t0 = qc::VR_GameUtil_InTutorialMap() != 0.0f;
	if (QI(t0))
	{
		// SetNewParms();
		qc::SetNewParms();
	}
	// if(!deathmatch && !AD_Rules()) // AD support: AD's hub keeps the inventory (AD_DecodeLevelParms)
	if (!G->deathmatch && !qc::AD_Rules())
	{
		// if(world.model == "maps/start.bsp")
		if (QCPP_SEQ(E(G->world)->model, QSTR(53881, "maps/start.bsp")))
		{
			// SetNewParms();        // take away all stuff on starting new episode
			qc::SetNewParms();
		}
		// if(world.model == "maps/start.bsp" && !AD_Rules()) // (AD support, as above)
	}
	if (QCPP_SEQ(E(G->world)->model, QSTR(53881, "maps/start.bsp")) && !qc::AD_Rules())
	{
		// SetNewParms();      // take away all stuff on starting new episode
		qc::SetNewParms();
	}
	// if(world.model == "maps/hip1m1.bsp")
	if (QCPP_SEQ(E(G->world)->model, QSTR(56498, "maps/hip1m1.bsp")))
	{
		// SetNewParms();      // take away all stuff on starting new episode
		qc::SetNewParms();
	}
	// if(world.model == "maps/hip2m1.bsp")
	if (QCPP_SEQ(E(G->world)->model, QSTR(56499, "maps/hip2m1.bsp")))
	{
		// SetNewParms();      // take away all stuff on starting new episode
		qc::SetNewParms();
	}
	// if(world.model == "maps/hip3m1.bsp")
	if (QCPP_SEQ(E(G->world)->model, QSTR(56500, "maps/hip3m1.bsp")))
	{
		// SetNewParms();      // take away all stuff on starting new episode
		qc::SetNewParms();
	}
	// if(world.model == "maps/r2m1.bsp" && !deathmatch)
	if (QCPP_SEQ(E(G->world)->model, QSTR(56501, "maps/r2m1.bsp")) && (!G->deathmatch))
	{
		// SetNewParms(); // PGM - 01/29 change to have level 8 reset all your stuff.
		qc::SetNewParms();
	}
	// parm17 = VR_Pack_KeepBit(parm17, HIP_IT_WETSUIT, IID_WETSUIT);
	G->parm17 = qc::VR_Pack_KeepBit(G->parm17, G->VR_ATT_DAGGER_, G->IID_WETSUIT_);
	// parm17 = VR_Pack_KeepBit(parm17, HIP_IT_EMPATHY_SHIELDS, IID_EMPATHY_SHIELDS);
	G->parm17 = qc::VR_Pack_KeepBit(G->parm17, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, G->IID_EMPATHY_SHIELDS_);
	// parm17 = VR_Pack_KeepBit(parm17, HIP_IT_HORN_OF_CONJURING, IID_HORN_OF_CONJURING);
	G->parm17 = qc::VR_Pack_KeepBit(G->parm17, G->FL_CLIENT_, G->IID_HORN_OF_CONJURING_);
	// parm18 = VR_Pack_KeepBit(parm18, ROGUE_IT_LAVA_NAILGUN, IID_LAVA_NAILGUN);
	G->parm18 = qc::VR_Pack_KeepBit(G->parm18, G->VR_ATT_DAGGER_, G->IID_LAVA_NAILGUN_);
	// parm18 = VR_Pack_KeepBit(parm18, ROGUE_IT_LAVA_SUPER_NAILGUN, IID_LAVA_SUPER_NAILGUN);
	G->parm18 = qc::VR_Pack_KeepBit(G->parm18, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, G->IID_LAVA_SUPER_NAILGUN_);
	// parm18 = VR_Pack_KeepBit(parm18, ROGUE_IT_LAVA_NAILS, IID_LAVA_NAILS);
	G->parm18 = qc::VR_Pack_KeepBit(G->parm18, G->VR_HANDGUARD_MAIN_, G->IID_LAVA_NAILS_);
	// parm18 = VR_Pack_KeepBit(parm18, ROGUE_IT_MULTI_ROCKET, IID_MULTI_ROCKET);
	G->parm18 = qc::VR_Pack_KeepBit(G->parm18, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_, G->IID_MULTI_ROCKET_);
	// parm18 = VR_Pack_KeepBit(parm18, ROGUE_IT_PLASMA_GUN, IID_PLASMA_GUN);
	G->parm18 = qc::VR_Pack_KeepBit(G->parm18, G->FL_MONSTER_, G->IID_PLASMA_GUN_);
	// parm18 = VR_Pack_KeepBit(parm18, ROGUE_IT_PLASMA_AMMO, IID_PLASMA_AMMO);
	G->parm18 = qc::VR_Pack_KeepBit(G->parm18, G->QVR_VRBITS0_MAINHAND_RELOADING_, G->IID_PLASMA_AMMO_);
	// parm18 = VR_Pack_KeepBit(parm18, ROGUE_IT_SHIELD, IID_SHIELD);
	G->parm18 = qc::VR_Pack_KeepBit(G->parm18, G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_, G->IID_SHIELD_);
	// parm18 = VR_Pack_KeepBit(parm18, ROGUE_IT_ANTIGRAV, IID_ANTIGRAV);
	G->parm18 = qc::VR_Pack_KeepBit(G->parm18, G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_, G->IID_ANTIGRAV_);
	// parm18 = VR_Pack_KeepBit(parm18, ROGUE_IT_EARTHQUAKE, IID_EARTHQUAKE);
	G->parm18 = qc::VR_Pack_KeepBit(G->parm18, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_, G->IID_EARTHQUAKE_);
	// parm18 = VR_Pack_KeepBit(parm18, ROGUE_IT_V_SPHERE, IID_V_SPHERE);
	G->parm18 = qc::VR_Pack_KeepBit(G->parm18, G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_, G->IID_V_SPHERE_);
	// if(!VR_Pack_AmmoAvailable(AID_LAVA_NAILS)) { parm19 = 0; }
	t0 = qc::VR_Pack_AmmoAvailable(G->AID_LAVA_NAILS_);
	if (!QI(t0))
	{
		G->parm19 = 0.0f;
	}
	// if(!VR_Pack_AmmoAvailable(AID_PLASMA)) { parm21 = 0; }
	t0 = qc::VR_Pack_AmmoAvailable(G->AID_PLASMA_);
	if (!QI(t0))
	{
		G->parm21 = 0.0f;
	}
	// if(!VR_Pack_WeaponAvailable(parm8)) { parm8 = WID_FIST; }
	t0 = qc::VR_Pack_WeaponAvailable(G->parm8);
	if (!QI(t0))
	{
		G->parm8 = 0.0f;
	}
	// parm23 = VR_Pack_WeaponFlags(parm8, parm23);
	G->parm23 = qc::VR_Pack_WeaponFlags(G->parm8, G->parm23);
	// if(!VR_Pack_WeaponAvailable(parm10)) { parm10 = WID_FIST; }
	t0 = qc::VR_Pack_WeaponAvailable(G->parm10);
	if (!QI(t0))
	{
		G->parm10 = 0.0f;
	}
	// parm24 = VR_Pack_WeaponFlags(parm10, parm24);
	G->parm24 = qc::VR_Pack_WeaponFlags(G->parm10, G->parm24);
	// if(!VR_Pack_WeaponAvailable(parm11)) { parm11 = WID_FIST; }
	t0 = qc::VR_Pack_WeaponAvailable(G->parm11);
	if (!QI(t0))
	{
		G->parm11 = 0.0f;
	}
	// parm25 = VR_Pack_WeaponFlags(parm11, parm25);
	G->parm25 = qc::VR_Pack_WeaponFlags(G->parm11, G->parm25);
	// if(!VR_Pack_WeaponAvailable(parm12)) { parm12 = WID_FIST; }
	t0 = qc::VR_Pack_WeaponAvailable(G->parm12);
	if (!QI(t0))
	{
		G->parm12 = 0.0f;
	}
	// parm26 = VR_Pack_WeaponFlags(parm12, parm26);
	G->parm26 = qc::VR_Pack_WeaponFlags(G->parm12, G->parm26);
	// if(!VR_Pack_WeaponAvailable(parm13)) { parm13 = WID_FIST; }
	t0 = qc::VR_Pack_WeaponAvailable(G->parm13);
	if (!QI(t0))
	{
		G->parm13 = 0.0f;
	}
	// parm27 = VR_Pack_WeaponFlags(parm13, parm27);
	G->parm27 = qc::VR_Pack_WeaponFlags(G->parm13, G->parm27);
	// if(!VR_Pack_WeaponAvailable(parm14)) { parm14 = WID_FIST; }
	t0 = qc::VR_Pack_WeaponAvailable(G->parm14);
	if (!QI(t0))
	{
		G->parm14 = 0.0f;
	}
	// parm28 = VR_Pack_WeaponFlags(parm14, parm28);
	G->parm28 = qc::VR_Pack_WeaponFlags(G->parm14, G->parm28);
	// if(!VR_Pack_WeaponAvailable(parm15)) { parm15 = WID_FIST; }
	t0 = qc::VR_Pack_WeaponAvailable(G->parm15);
	if (!QI(t0))
	{
		G->parm15 = 0.0f;
	}
	// parm29 = VR_Pack_WeaponFlags(parm15, parm29);
	G->parm29 = qc::VR_Pack_WeaponFlags(G->parm15, G->parm29);
	// if(!VR_Pack_WeaponAvailable(parm16)) { parm16 = WID_FIST; }
	t0 = qc::VR_Pack_WeaponAvailable(G->parm16);
	if (!QI(t0))
	{
		G->parm16 = 0.0f;
	}
	// parm30 = VR_Pack_WeaponFlags(parm16, parm30);
	G->parm30 = qc::VR_Pack_WeaponFlags(G->parm16, G->parm30);
	// MG3_BloodyNightmareLevel();
	qc::MG3_BloodyNightmareLevel();
	// MG3_BloodyNightmareStrip();
	qc::MG3_BloodyNightmareStrip();
	// VR_Trailer_StripParms(); // QVR: the trailer scene starts empty-handed (vr_trailer.qc)
	qc::VR_Trailer_StripParms();
	// AD_DecodeLevelParms(); // AD support: AD's worldspawn inventory keys and map variables in an AD map (vr_ad_bridge.qc)
	qc::AD_DecodeLevelParms();
	// self.items = parm1;
	game::self ().set (&qfields::items, G->parm1);
	// self.health = parm2;
	game::self ().set (&qfields::health, G->parm2);
	// self.armorvalue = parm3;
	game::self ().set (&qfields::armorvalue, G->parm3);
	// self.ammo_shells = parm4;
	game::self ().set (&qfields::ammo_shells, G->parm4);
	// self.ammo_nails = parm5;
	game::self ().set (&qfields::ammo_nails, G->parm5);
	// self.ammo_rockets = parm6;
	game::self ().set (&qfields::ammo_rockets, G->parm6);
	// self.ammo_cells = parm7;
	game::self ().set (&qfields::ammo_cells, G->parm7);
	// self.weapon = parm8;
	game::self ().set (&qfields::weapon, G->parm8);
	// self.armortype = parm9 * 0.01;
	game::self ().set (&qfields::armortype, G->parm9 * 0.00999999978f);
	// self.weapon2 = parm10;
	game::self ().set (&qfields::weapon2, G->parm10);
	// self.holsterweapon0 = parm11;
	game::self ().set (&qfields::holsterweapon0, G->parm11);
	// self.holsterweapon1 = parm12;
	game::self ().set (&qfields::holsterweapon1, G->parm12);
	// self.holsterweapon2 = parm13;
	game::self ().set (&qfields::holsterweapon2, G->parm13);
	// self.holsterweapon3 = parm14;
	game::self ().set (&qfields::holsterweapon3, G->parm14);
	// self.holsterweapon4 = parm15;
	game::self ().set (&qfields::holsterweapon4, G->parm15);
	// self.holsterweapon5 = parm16;
	game::self ().set (&qfields::holsterweapon5, G->parm16);
	// self.holsterweaponmodel0 = WeaponIdToModel(self.holsterweapon0, parm25);
	I(OFS_RETURN) = qc::WeaponIdToModel(E(G->self)->holsterweapon0, G->parm25);
	game::self ().set (&qfields::holsterweaponmodel0, game::Str (I(OFS_RETURN)));
	// self.holsterweaponmodel1 = WeaponIdToModel(self.holsterweapon1, parm26);
	I(OFS_RETURN) = qc::WeaponIdToModel(E(G->self)->holsterweapon1, G->parm26);
	game::self ().set (&qfields::holsterweaponmodel1, game::Str (I(OFS_RETURN)));
	// self.holsterweaponmodel2 = WeaponIdToModel(self.holsterweapon2, parm27);
	I(OFS_RETURN) = qc::WeaponIdToModel(E(G->self)->holsterweapon2, G->parm27);
	game::self ().set (&qfields::holsterweaponmodel2, game::Str (I(OFS_RETURN)));
	// self.holsterweaponmodel3 = WeaponIdToModel(self.holsterweapon3, parm28);
	I(OFS_RETURN) = qc::WeaponIdToModel(E(G->self)->holsterweapon3, G->parm28);
	game::self ().set (&qfields::holsterweaponmodel3, game::Str (I(OFS_RETURN)));
	// self.holsterweaponmodel4 = WeaponIdToModel(self.holsterweapon4, parm29);
	I(OFS_RETURN) = qc::WeaponIdToModel(E(G->self)->holsterweapon4, G->parm29);
	game::self ().set (&qfields::holsterweaponmodel4, game::Str (I(OFS_RETURN)));
	// self.holsterweaponmodel5 = WeaponIdToModel(self.holsterweapon5, parm30);
	I(OFS_RETURN) = qc::WeaponIdToModel(E(G->self)->holsterweapon5, G->parm30);
	game::self ().set (&qfields::holsterweaponmodel5, game::Str (I(OFS_RETURN)));
	// qvr_weaponinst_next = max(qvr_weaponinst_next, parm49);
	G->qvr_weaponinst_next = qbi::max_(G->qvr_weaponinst_next, G->parm49);
	// self.vr_saw_cord_pulled = parm50 >= VR_PARM50_SAW_CORD_PULLED;
	game::self ().set (&qfields::vr_saw_cord_pulled, G->parm50 >= G->QVR_VRBITS0_OFFHAND_SECONDARY_);
	// self.vr_flashlight_state = parm50 - (self.vr_saw_cord_pulled ? VR_PARM50_SAW_CORD_PULLED : 0);
	if (E(G->self)->vr_saw_cord_pulled != 0.0f)
	{
		ternary = G->QVR_VRBITS0_OFFHAND_SECONDARY_;
	}
	else
	{
		ternary = 0.0f;
	}
	game::self ().set (&qfields::vr_flashlight_state, G->parm50 - ternary);
	// self.vr_bullettime_spent = parm74;
	game::self ().set (&qfields::vr_bullettime_spent, G->parm74);
	// self.vr_pp_mask = parm75;
	game::self ().set (&qfields::vr_pp_mask, G->parm75);
	// MG3_DecodeParms(); // (parm51..56: Dawn of the Machine's upgrades and bloody weapons, vr_mg3_defs.qc)
	qc::MG3_DecodeParms();
	// self.max_health = VR_MaxHealth(self); // (with them: upstream sets it here)
	F(OFS_RETURN) = qc::VR_MaxHealth(G->self.ofs ());
	game::self ().set (&qfields::max_health, F(OFS_RETURN));
	// if(MG3_Campaign() && self.health > self.max_health) { self.health = self.max_health; }
	t0 = qc::MG3_Campaign();
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->self)->health > E(G->self)->max_health;
	}
	if (t0 && t1)
	{
		game::self ().set (&qfields::health, E(G->self)->max_health);
	}
	// self.weaponinst = WeaponInst_Carried(self.weapon, parm31, parm41);
	I(OFS_RETURN) = qc::WeaponInst_Carried(E(G->self)->weapon, G->parm31, G->parm41);
	game::self ().set (&qfields::weaponinst, Ent (I(OFS_RETURN)));
	// self.weaponinst2 = WeaponInst_Carried(self.weapon2, parm32, parm42);
	I(OFS_RETURN) = qc::WeaponInst_Carried(E(G->self)->weapon2, G->parm32, G->parm42);
	game::self ().set (&qfields::weaponinst2, Ent (I(OFS_RETURN)));
	// self.holsterweaponinst0 = WeaponInst_Carried(self.holsterweapon0, parm33, parm43);
	I(OFS_RETURN) = qc::WeaponInst_Carried(E(G->self)->holsterweapon0, G->parm33, G->parm43);
	game::self ().set (&qfields::holsterweaponinst0, Ent (I(OFS_RETURN)));
	// self.holsterweaponinst1 = WeaponInst_Carried(self.holsterweapon1, parm34, parm44);
	I(OFS_RETURN) = qc::WeaponInst_Carried(E(G->self)->holsterweapon1, G->parm34, G->parm44);
	game::self ().set (&qfields::holsterweaponinst1, Ent (I(OFS_RETURN)));
	// self.holsterweaponinst2 = WeaponInst_Carried(self.holsterweapon2, parm35, parm45);
	I(OFS_RETURN) = qc::WeaponInst_Carried(E(G->self)->holsterweapon2, G->parm35, G->parm45);
	game::self ().set (&qfields::holsterweaponinst2, Ent (I(OFS_RETURN)));
	// self.holsterweaponinst3 = WeaponInst_Carried(self.holsterweapon3, parm36, parm46);
	I(OFS_RETURN) = qc::WeaponInst_Carried(E(G->self)->holsterweapon3, G->parm36, G->parm46);
	game::self ().set (&qfields::holsterweaponinst3, Ent (I(OFS_RETURN)));
	// self.holsterweaponinst4 = WeaponInst_Carried(self.holsterweapon4, parm37, parm47);
	I(OFS_RETURN) = qc::WeaponInst_Carried(E(G->self)->holsterweapon4, G->parm37, G->parm47);
	game::self ().set (&qfields::holsterweaponinst4, Ent (I(OFS_RETURN)));
	// self.holsterweaponinst5 = WeaponInst_Carried(self.holsterweapon5, parm38, parm48);
	I(OFS_RETURN) = qc::WeaponInst_Carried(E(G->self)->holsterweapon5, G->parm38, G->parm48);
	game::self ().set (&qfields::holsterweaponinst5, Ent (I(OFS_RETURN)));
	// AD_UnpackWeaponUpgrades(self, parm64); // AD support: their upgrades (vr_ad_bridge.qc)
	qc::AD_UnpackWeaponUpgrades(G->self.ofs (), G->parm64);
	// DW_UnpackWeaponVariants(self, parm76); // Dwell support: their variants (dwell/dw_items.qc)
	qc::DW_UnpackWeaponVariants(G->self.ofs (), G->parm76);
	// VR_Attach_Unpack(self, parm77); // their attachments (vr_attach.qc)
	qc::VR_Attach_Unpack(G->self.ofs (), G->parm77);
	// WeaponInst_UnpackHot(self);
	qc::WeaponInst_UnpackHot(G->self.ofs ());
	// VR_MagHolster_DecodeParms(); // (parm73: the bindings, to the carried weapons' records)
	qc::VR_MagHolster_DecodeParms();
	// VR_ADGun_EnsureCarried(self); // AD support: AD soldiers' guns carried here precached (vr_ad_enemyguns.qc)
	qc::VR_ADGun_EnsureCarried(G->self.ofs ());
	// self.hipnotic_items = parm17;
	game::self ().set (&qfields::hipnotic_items, G->parm17);
	// self.rogue_items = parm18;
	game::self ().set (&qfields::rogue_items, G->parm18);
	// self.ammo_lava_nails = parm19;
	game::self ().set (&qfields::ammo_lava_nails, G->parm19);
	// self.ammo_multi_rockets = parm20;
	game::self ().set (&qfields::ammo_multi_rockets, G->parm20);
	// self.ammo_plasma = parm21;
	game::self ().set (&qfields::ammo_plasma, G->parm21);
	// if(TeamColorIsLegal(parm22)) {
	t0 = qc::TeamColorIsLegal(G->parm22) != 0.0f;
	if (QI(t0))
	{
		// self.steam = parm22;
		game::self ().set (&qfields::steam, G->parm22);
		// TeamSetSkin();
		qc::TeamSetSkin();
	}
	// float handOnly = QVR_WPNFLAG_FOREGRIP_CARRIED | QVR_WPNFLAG_SAW_STATE;
	handOnly = 14.0f;
	// self.weaponflags = VR_Grapple_StripTagOf(self.weapon, parm23 - (parm23 & handOnly));
	F(OFS_RETURN) = qc::VR_Grapple_StripTagOf(E(G->self)->weapon, G->parm23 - (float)((int)G->parm23 & (int)handOnly));
	game::self ().set (&qfields::weaponflags, F(OFS_RETURN));
	// self.weaponflags2 = VR_Grapple_StripTagOf(self.weapon2, parm24 - (parm24 & handOnly));
	F(OFS_RETURN) = qc::VR_Grapple_StripTagOf(E(G->self)->weapon2, G->parm24 - (float)((int)G->parm24 & (int)handOnly));
	game::self ().set (&qfields::weaponflags2, F(OFS_RETURN));
	// self.holsterweaponflags0 = VR_Grapple_StripTagOf(self.holsterweapon0, parm25);
	F(OFS_RETURN) = qc::VR_Grapple_StripTagOf(E(G->self)->holsterweapon0, G->parm25);
	game::self ().set (&qfields::holsterweaponflags0, F(OFS_RETURN));
	// self.holsterweaponflags1 = VR_Grapple_StripTagOf(self.holsterweapon1, parm26);
	F(OFS_RETURN) = qc::VR_Grapple_StripTagOf(E(G->self)->holsterweapon1, G->parm26);
	game::self ().set (&qfields::holsterweaponflags1, F(OFS_RETURN));
	// self.holsterweaponflags2 = VR_Grapple_StripTagOf(self.holsterweapon2, parm27);
	F(OFS_RETURN) = qc::VR_Grapple_StripTagOf(E(G->self)->holsterweapon2, G->parm27);
	game::self ().set (&qfields::holsterweaponflags2, F(OFS_RETURN));
	// self.holsterweaponflags3 = VR_Grapple_StripTagOf(self.holsterweapon3, parm28);
	F(OFS_RETURN) = qc::VR_Grapple_StripTagOf(E(G->self)->holsterweapon3, G->parm28);
	game::self ().set (&qfields::holsterweaponflags3, F(OFS_RETURN));
	// self.holsterweaponflags4 = VR_Grapple_StripTagOf(self.holsterweapon4, parm29);
	F(OFS_RETURN) = qc::VR_Grapple_StripTagOf(E(G->self)->holsterweapon4, G->parm29);
	game::self ().set (&qfields::holsterweaponflags4, F(OFS_RETURN));
	// self.holsterweaponflags5 = VR_Grapple_StripTagOf(self.holsterweapon5, parm30);
	F(OFS_RETURN) = qc::VR_Grapple_StripTagOf(E(G->self)->holsterweapon5, G->parm30);
	game::self ().set (&qfields::holsterweaponflags5, F(OFS_RETURN));
	// VR_ADMelee_EnsureCarried(self); // AD support: AD melee weapons carried here precached (vr_ad_melee.qc)
	qc::VR_ADMelee_EnsureCarried(G->self.ofs ());
	// };
}

// client.qc:516
int FindIntermission ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::FindIntermission, 4);
	float cyc;
	int spot;
	// spot = find(world, classname, "info_intermission");
	spot = QBUILTINI(qb::find, G->world, fld::classname, QSTR(56502, "info_intermission"));
	// if(spot)
	if (spot)
	{
		// cyc = random() * 4;
		cyc = qbi::random() * 4.0f;
		// while(cyc > 1)
		for (;;)
		{
			frame.loop (2);
			if (!(cyc > 1.0f)) break;
			// spot = find(spot, classname, "info_intermission");
			spot = QBUILTINI(qb::find, spot, fld::classname, QSTR(56502, "info_intermission"));
			// if(!spot)
			if (!spot)
			{
				// spot = find(spot, classname, "info_intermission");
				spot = QBUILTINI(qb::find, spot, fld::classname, QSTR(56502, "info_intermission"));
			}
			// cyc = cyc - 1;
			cyc = cyc - 1.0f;
		}
		// }
		// return spot;
		return spot;
	}
	// spot = find(world, classname, "info_player_start");
	spot = QBUILTINI(qb::find, G->world, fld::classname, QSTR(56503, "info_player_start"));
	// if(spot)
	if (spot)
	{
		// return spot;
		return spot;
	}
	// spot = find(world, classname, "testplayerstart");
	spot = QBUILTINI(qb::find, G->world, fld::classname, QSTR(56504, "testplayerstart"));
	// if(spot)
	if (spot)
	{
		// return spot;
		return spot;
	}
	// objerror ("FindIntermission: no spot");
	QBUILTIN(qb::objerror, QSTR(56505, "FindIntermission: no spot"));
	// return world;
	return G->world.ofs ();
}

// client.qc:553
void GotoNextMap ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::GotoNextMap, 2);
	float t0;
	int ternary;
	// if(cvar_hget(cvarh_samelevel))    // if samelevel is set, stay on same level
	t0 = qbi::cvar_hget(G->cvarh_samelevel) != 0.0f;
	if (QI(t0))
	{
		// changelevel(mapname);
		QBUILTIN(qb::changelevel, G->mapname);
		// };
		return;
	}
	// changelevel(MGH_Active() ? MGH_NextArena() : nextmap);
	t0 = qc::MGH_Active() != 0.0f;
	if (QI(t0))
	{
		t0 = QF(qc::MGH_NextArena());
		ternary = QI(t0);
	}
	else
	{
		ternary = G->nextmap.id ();
	}
	QBUILTIN(qb::changelevel, ternary);
	// };
}

// client.qc:566
void ExitIntermission ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ExitIntermission, 1);
	float t2 = F(80718); // (read before written on a path: the VM's slot)
	float ternary_77500, ternary_77501, t0, t1;
	int ternary, ternary_77502;
	// if(MGH_Active()) { GotoNextMap(); return; }
	t0 = qc::MGH_Active() != 0.0f;
	if (QI(t0))
	{
		qc::GotoNextMap();
		return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// GotoNextMap();
		qc::GotoNextMap();
		// return;
		return;
	}
	// intermission_exittime = time + 1;
	G->intermission_exittime = G->time + 1.0f;
	// intermission_running = intermission_running + 1;
	G->intermission_running = G->intermission_running + 1.0f;
	// if(intermission_running == 2)
	if (G->intermission_running == 2.0f)
	{
		// if(MG_WorldCampaign() && (strlen(MG_intermissiontext) > 0 || strlen(world.endtext) > 0)) {
		t0 = qc::MG_WorldCampaign();
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = QBUILTINF(qb::strlen, G->MG_intermissiontext) > 0.0f;
			if (!QI(t1))
			{
				t2 = QBUILTINF(qb::strlen, E(G->world)->endtext.bits ()) > 0.0f;
			}
			t1 = t1 || t2;
		}
		if (t0 && t1)
		{
			// WriteByte(MSG_ALL, SVC_CDTRACK); WriteByte(MSG_ALL, 2); WriteByte(MSG_ALL, 3);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->FL_MONSTER_);
			qc::WriteByte(G->VR_ATT_DAGGER_, 2.0f);
			qc::WriteByte(G->VR_ATT_DAGGER_, 3.0f);
			// WriteByte(MSG_ALL, SVC_FINALE);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
			// WriteString(MSG_ALL, strlen(MG_intermissiontext) > 0 ? MG_intermissiontext : world.endtext);
			t0 = QBUILTINF(qb::strlen, G->MG_intermissiontext) > 0.0f;
			if (QI(t0))
			{
				ternary = G->MG_intermissiontext.id ();
			}
			else
			{
				ternary = E(G->world)->endtext.id ();
			}
			qc::WriteString(G->VR_ATT_DAGGER_, ternary);
			// MG_intermissiontext = "";
			G->MG_intermissiontext = game::Str (QSTR(53425, ""));
			// return;
			return;
		}
		// if(MG_WorldCampaign() && nextmap == "start" && !coop) { localcmd("disconnect\nmenu_credits\n"); return; }
		t0 = qc::MG_WorldCampaign();
		t0 = t0 && QCPP_SEQ(G->nextmap, QSTR(54065, "start"));
		if (t0 && (!G->coop))
		{
			QBUILTIN(qb::localcmd, QSTR(56506, "disconnect\nmenu_credits\n"));
			return;
		}
		// if(world.model == "maps/e1m7.bsp")
		if (QCPP_SEQ(E(G->world)->model, QSTR(56507, "maps/e1m7.bsp")))
		{
			// WriteByte(MSG_ALL, SVC_CDTRACK);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->FL_MONSTER_);
			// WriteByte(MSG_ALL, 2);
			qc::WriteByte(G->VR_ATT_DAGGER_, 2.0f);
			// WriteByte(MSG_ALL, 3);
			qc::WriteByte(G->VR_ATT_DAGGER_, 3.0f);
			// if(!cvar_hget(cvarh_registered))
			t0 = qbi::cvar_hget(G->cvarh_registered);
			if (!QI(t0))
			{
				// WriteByte(MSG_ALL, SVC_FINALE);
				qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
				// WriteString(MSG_ALL, "As the corpse of the monstrous entity\nChthon sinks back into the lava whence\nit rose, you grip the Rune of Earth\nMagic tightly. Now tha
				qc::WriteString(G->VR_ATT_DAGGER_, QSTR(56508, "As the corpse of the monstrous entity\nChthon sinks back into..."));
				// return;
				return;
			}
			// WriteByte(MSG_ALL, SVC_FINALE);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
			// WriteString(MSG_ALL, "As the corpse of the monstrous entity\nChthon sinks back into the lava whence\nit rose, you grip the Rune of Earth\nMagic tightly. Now tha
			qc::WriteString(G->VR_ATT_DAGGER_, QSTR(56509, "As the corpse of the monstrous entity\nChthon sinks back into..."));
			// return;
			return;
		}
		// else if(world.model == "maps/e2m6.bsp")
		if (QCPP_SEQ(E(G->world)->model, QSTR(56510, "maps/e2m6.bsp")))
		{
			// WriteByte(MSG_ALL, SVC_CDTRACK);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->FL_MONSTER_);
			// WriteByte(MSG_ALL, 2);
			qc::WriteByte(G->VR_ATT_DAGGER_, 2.0f);
			// WriteByte(MSG_ALL, 3);
			qc::WriteByte(G->VR_ATT_DAGGER_, 3.0f);
			// WriteByte(MSG_ALL, SVC_FINALE);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
			// WriteString(MSG_ALL, "The Rune of Black Magic throbs evilly in\nyour hand and whispers dark thoughts\ninto your brain. You learn the inmost\nlore of the Hell-Mo
			qc::WriteString(G->VR_ATT_DAGGER_, QSTR(56511, "The Rune of Black Magic throbs evilly in\nyour hand and whisp..."));
			// return;
			return;
		}
		// else if(world.model == "maps/e3m6.bsp")
		if (QCPP_SEQ(E(G->world)->model, QSTR(56512, "maps/e3m6.bsp")))
		{
			// WriteByte(MSG_ALL, SVC_CDTRACK);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->FL_MONSTER_);
			// WriteByte(MSG_ALL, 2);
			qc::WriteByte(G->VR_ATT_DAGGER_, 2.0f);
			// WriteByte(MSG_ALL, 3);
			qc::WriteByte(G->VR_ATT_DAGGER_, 3.0f);
			// WriteByte(MSG_ALL, SVC_FINALE);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
			// WriteString(MSG_ALL, "The charred viscera of diabolic horrors\nbubble viscously as you seize the Rune\nof Hell Magic. Its heat scorches your\nhand, and its terr
			qc::WriteString(G->VR_ATT_DAGGER_, QSTR(56513, "The charred viscera of diabolic horrors\nbubble viscously as ..."));
			// return;
			return;
		}
		// else if(world.model == "maps/e4m7.bsp")
		if (QCPP_SEQ(E(G->world)->model, QSTR(56514, "maps/e4m7.bsp")))
		{
			// WriteByte(MSG_ALL, SVC_CDTRACK);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->FL_MONSTER_);
			// WriteByte(MSG_ALL, 2);
			qc::WriteByte(G->VR_ATT_DAGGER_, 2.0f);
			// WriteByte(MSG_ALL, 3);
			qc::WriteByte(G->VR_ATT_DAGGER_, 3.0f);
			// WriteByte(MSG_ALL, SVC_FINALE);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
			// WriteString(MSG_ALL, "Despite the awful might of the Elder\nWorld, you have achieved the Rune of\nElder Magic, capstone of all types of\narcane wisdom. Beyond g
			qc::WriteString(G->VR_ATT_DAGGER_, QSTR(56515, "Despite the awful might of the Elder\nWorld, you have achieve..."));
			// return;
			return;
		}
		// if(world.model == "maps/hip1m4.bsp")
		if (QCPP_SEQ(E(G->world)->model, QSTR(56516, "maps/hip1m4.bsp")))
		{
			// WriteByte(MSG_ALL, SVC_CDTRACK);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->FL_MONSTER_);
			// WriteByte(MSG_ALL, 6);
			qc::WriteByte(G->VR_ATT_DAGGER_, 6.0f);
			// WriteByte(MSG_ALL, 3);
			qc::WriteByte(G->VR_ATT_DAGGER_, 3.0f);
			// WriteByte(MSG_ALL, SVC_FINALE);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
			// WriteString(MSG_ALL, "Deep within the bowels of the\nResearch Facility, you discover the\npassage that the followers of Quake\nhave used to enter our world.\nTh
			qc::WriteString(G->VR_ATT_DAGGER_, QSTR(56517, "Deep within the bowels of the\nResearch Facility, you discove..."));
			// return;
			return;
		}
		// else if(world.model == "maps/hip2m5.bsp")
		if (QCPP_SEQ(E(G->world)->model, QSTR(56518, "maps/hip2m5.bsp")))
		{
			// WriteByte(MSG_ALL, SVC_CDTRACK);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->FL_MONSTER_);
			// WriteByte(MSG_ALL, 6);
			qc::WriteByte(G->VR_ATT_DAGGER_, 6.0f);
			// WriteByte(MSG_ALL, 3);
			qc::WriteByte(G->VR_ATT_DAGGER_, 3.0f);
			// WriteByte(MSG_ALL, SVC_FINALE);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
			// WriteString(MSG_ALL, "After destroying the power generator,\nyou pass beyond the gate of Mortum's\nKeep.  A wave of nausea suddenly flows\nover you and you find
			qc::WriteString(G->VR_ATT_DAGGER_, QSTR(56519, "After destroying the power generator,\nyou pass beyond the ga..."));
			// return;
			return;
		}
		// else if(world.model == "maps/hipend.bsp")
		if (QCPP_SEQ(E(G->world)->model, QSTR(56520, "maps/hipend.bsp")))
		{
			// WriteByte(MSG_ALL, SVC_CDTRACK);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->FL_MONSTER_);
			// WriteByte(MSG_ALL, 2);
			qc::WriteByte(G->VR_ATT_DAGGER_, 2.0f);
			// WriteByte(MSG_ALL, 3);
			qc::WriteByte(G->VR_ATT_DAGGER_, 3.0f);
			// WriteByte(MSG_ALL, SVC_FINALE);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
			// WriteString(MSG_ALL, "After the last echoes of Armagon's\ndeath yell fade away, you breathe a\nheavy sigh of relief.  With the loss\nof his magic, Armagon's for
			qc::WriteString(G->VR_ATT_DAGGER_, QSTR(56521, "After the last echoes of Armagon's\ndeath yell fade away, you..."));
			// return;
			return;
		}
		// else if(world.model == "maps/r1m7.bsp")
		if (QCPP_SEQ(E(G->world)->model, QSTR(56522, "maps/r1m7.bsp")))
		{
			// WriteByte(MSG_ALL, SVC_FINALE);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
			// WriteString(MSG_ALL, "Victory! The Overlord's mangled\nremains are the evidence.  His evil\nWrath army?  Cast out to wander\naimlessly throughout time.\n\nAs th
			qc::WriteString(G->VR_ATT_DAGGER_, QSTR(56523, "Victory! The Overlord's mangled\nremains are the evidence.  H..."));
			// return;
			return;
		}
		// GotoNextMap();
		qc::GotoNextMap();
	}
	// if(intermission_running == 3)
	if (G->intermission_running == 3.0f)
	{
		// if(MG_WorldCampaign() && nextmap == "start" && !coop) { localcmd("disconnect\nmenu_credits\n"); return; }
		t0 = qc::MG_WorldCampaign();
		t0 = t0 && QCPP_SEQ(G->nextmap, QSTR(54065, "start"));
		t1 = !G->coop;
		if (t0 && t1)
		{
			QBUILTIN(qb::localcmd, QSTR(56506, "disconnect\nmenu_credits\n"));
			return;
		}
		// if(!cvar_hget(cvarh_registered))
		t0 = qbi::cvar_hget(G->cvarh_registered);
		if (!QI(t0))
		{
			// WriteByte(MSG_ALL, SVC_SELLSCREEN);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_MULTI_ROCKET_);
			// return;
			return;
		}
		// if(!MG3_Campaign() && (serverflags & (MG1_Campaign() ? 31 : 15)) == (MG1_Campaign() ? 31 : 15))
		t0 = !qc::MG3_Campaign();
		if (QI(t0))
		{
			t1 = qc::MG1_Campaign() != 0.0f;
			if (QI(t1))
			{
				ternary_77500 = 31.0f;
			}
			else
			{
				ternary_77500 = 15.0f;
			}
			t1 = (float)((int)G->serverflags & (int)ternary_77500);
			t2 = qc::MG1_Campaign() != 0.0f;
			if (QI(t2))
			{
				ternary_77501 = 31.0f;
			}
			else
			{
				ternary_77501 = 15.0f;
			}
			t1 = t1 == ternary_77501;
		}
		if (t0 && t1)
		{
			// WriteByte(MSG_ALL, SVC_FINALE);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
			// WriteString(MSG_ALL, MG1_Campaign() ? "$qc_mg1_endtext_all_runes" : "Now, you have all four Runes. You sense\ntremendous invisible forces moving to\nunseal anci
			t0 = qc::MG1_Campaign() != 0.0f;
			if (QI(t0))
			{
				ternary_77502 = QSTR(56524, "$qc_mg1_endtext_all_runes");
			}
			else
			{
				ternary_77502 = QSTR(56525, "Now, you have all four Runes. You sense\ntremendous invisible...");
			}
			qc::WriteString(G->VR_ATT_DAGGER_, ternary_77502);
			// return;
			return;
		}
		// if(world.model == "maps/hip1m4.bsp")
		if (QCPP_SEQ(E(G->world)->model, QSTR(56516, "maps/hip1m4.bsp")))
		{
			// WriteByte(MSG_ALL, SVC_FINALE);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
			// WriteString(MSG_ALL, "If you can find the source of the\nportal's power, you can shut it\ndown--possibly forever!  With only a\nmoment's consideration for your 
			qc::WriteString(G->VR_ATT_DAGGER_, QSTR(56526, "If you can find the source of the\nportal's power, you can sh..."));
			// return;
			return;
		}
		// else if(world.model == "maps/hip2m5.bsp")
		if (QCPP_SEQ(E(G->world)->model, QSTR(56518, "maps/hip2m5.bsp")))
		{
			// WriteByte(MSG_ALL, SVC_FINALE);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
			// WriteString(MSG_ALL, "After what seems like an eternity,\nyou feel the presence of a diabolical\nintelligence.  You are held helpless\nfor a moment as your mind
			qc::WriteString(G->VR_ATT_DAGGER_, QSTR(56527, "After what seems like an eternity,\nyou feel the presence of ..."));
			// return;
			return;
		}
		// else if(world.model == "maps/hipend.bsp")
		if (QCPP_SEQ(E(G->world)->model, QSTR(56520, "maps/hipend.bsp")))
		{
			// WriteByte(MSG_ALL, SVC_FINALE);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
			// WriteString(MSG_ALL, "Congratulations!  You are victorious!\nThe minions of Quake have once again\nfallen before your mighty hand.\nIs this the last you will se
			qc::WriteString(G->VR_ATT_DAGGER_, QSTR(56528, "Congratulations!  You are victorious!\nThe minions of Quake h..."));
			// intermission_exittime = time + 10000000;  // never allow exit
			G->intermission_exittime = G->time + 10000000.0f;
			// return;
			return;
		}
		// GotoNextMap();
	}
	qc::GotoNextMap();
	// };
}

// client.qc:730
void IntermissionThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::IntermissionThink, 2);
	const Ent self = game::self ();
	float t1 = F(80717); // (read before written on a path: the VM's slot)
	float t0;
	// if(time < intermission_exittime)
	if (G->time < G->intermission_exittime)
	{
		// return;
		return;
	}
	// if(!self.button0 && !self.button1 && !self.button2)
	t0 = !self->button0;
	if (QI(t0))
	{
		t1 = !self->button1;
	}
	if ((t0 && t1) && !self->button2)
	{
		// return;
		return;
	}
	// ExitIntermission();
	qc::ExitIntermission();
	// };
}

// client.qc:743
void execute_changelevel ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::execute_changelevel, 5);
	float t0;
	int fogsettings, pos, t1;
	glm::vec3 v0;
	// foundHoneyFogSettings = FALSE;
	G->foundHoneyFogSettings = G->cVR_OffHand;
	// entity fogsettings = NULLENT;
	fogsettings = G->world.ofs ();
	// intermission_running = 1;
	G->intermission_running = 1.0f;
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// intermission_exittime = time + 5;
		G->intermission_exittime = G->time + 5.0f;
		// else
		// intermission_exittime = time + 2;
	}
	else
	{
		G->intermission_exittime = G->time + 2.0f;
		// WriteByte(MSG_ALL, SVC_CDTRACK);
	}
	qc::WriteByte(G->VR_ATT_DAGGER_, G->FL_MONSTER_);
	// WriteByte(MSG_ALL, 3);
	qc::WriteByte(G->VR_ATT_DAGGER_, 3.0f);
	// WriteByte(MSG_ALL, 3);
	qc::WriteByte(G->VR_ATT_DAGGER_, 3.0f);
	// entity pos = FindIntermission();
	pos = qc::FindIntermission();
	// if(pos.target != "") {
	if (QI(QCPP_SNE(E(pos)->target, QSTR(53425, ""))))
	{
		// fogsettings = find(world, targetname, pos.target);
		fogsettings = QBUILTINI(qb::find, G->world, fld::targetname, E(pos)->target.bits ());
		// if(fogsettings.classname == "trigger_fogcontroller") {
		if (QCPP_SEQ(E(fogsettings)->classname, QSTR(56530, "trigger_fogcontroller")))
		{
			// foundHoneyFogSettings = TRUE;
			G->foundHoneyFogSettings = G->TRUE_;
			// fogsettings = fogsettings.owner;
			fogsettings = E(fogsettings)->owner.ofs ();
		}
		// other = VR_Player();
	}
	G->other = Ent (QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player")));
	// while(other != world)
	for (;;)
	{
		frame.loop (2);
		if (!(G->other != G->world)) break;
		// other.view_ofs = '0 0 0';
		Ent (G->other).set (&qfields::view_ofs, glm::vec3(0.0f, 0.0f, 0.0f));
		// other.angles = other.v_angle = pos.mangle;
		v0 = E(pos)->mangle;
		Ent (G->other).set (&qfields::v_angle, v0);
		Ent (G->other).set (&qfields::angles, v0);
		// other.fixangle = TRUE;        // turn this way immediately
		Ent (G->other).set (&qfields::fixangle, G->TRUE_);
		// other.nextthink = time + 0.5;
		t1 = QCPP_ADDRESS(G->other, fld::nextthink, 180330);
		QCPP_STOREP(t1, QI(G->time + 0.5f));
		// other.takedamage = DAMAGE_NO;
		Ent (G->other).set (&qfields::takedamage, 0.0f);
		// other.solid = SOLID_NOT;
		Ent (G->other).set (&qfields::solid, 0.0f);
		// other.movetype = MOVETYPE_NONE;
		Ent (G->other).set (&qfields::movetype, 0.0f);
		// other.modelindex = 0;
		Ent (G->other).set (&qfields::modelindex, 0.0f);
		// setorigin(other, pos.origin);
		QBUILTIN(qb::setorigin, G->other, E(pos)->origin);
		// if(MG_WorldCampaign()) VR_Fog_PushFrom(other, pos, 0);
		t0 = qc::MG_WorldCampaign() != 0.0f;
		if (QI(t0))
		{
			qc::VR_Fog_PushFrom(G->other.ofs (), pos, 0.0f);
		}
		// if(fogsettings != NULLENT && fogsettings.classname == "trigger_fogcontroller") {
		t0 = fogsettings != G->world.ofs ();
		if (QI(t0))
		{
			t1 = QI(QCPP_SEQ(E(fogsettings)->classname, QSTR(56530, "trigger_fogcontroller")));
		}
		if (t0 && QF(t1))
		{
			// fog_setOverrideConditional(other, fogsettings.view_ofs, fogsettings.ideal_yaw, 1);
			qc::fog_setOverrideConditional(G->other.ofs (), E(fogsettings)->view_ofs, E(fogsettings)->ideal_yaw, 1.0f);
		}
		// other = VR_NextPlayer(other);
		G->other = Ent (QBUILTINI(qb::find, G->other, fld::classname, QSTR(53483, "player")));
	}
	// }
	// WriteByte(MSG_ALL, SVC_INTERMISSION);
	qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_LAVA_NAILGUN_);
	// };
}

// client.qc:799
void changelevel_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::changelevel_touch, 3);
	float t1 = F(77501); // (read before written on a path: the VM's slot)
	float t2 = F(80718); // (read before written on a path: the VM's slot)
	float noexit;
	int t0;
	// if(other.classname != "player")
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player"))))
	{
		// return;
		return;
	}
	// if(!AD_ChangelevelTouch()) return; // AD support: AD's exits off until triggered, its on-exit rules (vr_ad_bridge.qc)
	t0 = QI(qc::AD_ChangelevelTouch());
	if (!t0)
	{
		return;
	}
	// if(VR_Run_HubAsks(self)) return; // the hub's teleporter: the Run Setup screen first (vr_run.qc)
	t0 = QI(qc::VR_Run_HubAsks(G->self.ofs ()) != 0.0f);
	if (t0)
	{
		return;
	}
	// noexit = cvar_hget(cvarh_noexit);
	noexit = qbi::cvar_hget(G->cvarh_noexit);
	// if((noexit == 1) || ((noexit == 2) && (mapname != "start")))
	t0 = QI(noexit == 1.0f);
	if (!t0)
	{
		t2 = QCPP_SNE(G->mapname, QSTR(54065, "start"));
		t1 = (noexit == 2.0f) && t2;
	}
	if (QF(t0) || t1)
	{
		// T_Damage(other, self, self, 50000);
		qc::T_Damage(G->other.ofs (), G->self.ofs (), G->self.ofs (), 50000.0f);
		// return;
		return;
	}
	// if(coop || deathmatch)
	if (G->coop || G->deathmatch)
	{
		// bprint(other.netname);
		QBUILTIN(qb::bprint, E(G->other)->netname.bits ());
		// bprint(" exited the level\n");
		QBUILTIN(qb::bprint, QSTR(56531, " exited the level\n"));
	}
	// nextmap = self.map;
	G->nextmap = E(G->self)->map;
	// if(mapname == "vrcalibration" && nextmap == "vrstart" && !deathmatch && !coop && !cvar_hget(cvarh_vr_tutorial_started))
	t0 = QI(QCPP_SEQ(G->mapname, QSTR(56532, "vrcalibration")) && QCPP_SEQ(G->nextmap, QSTR(56533, "vrstart")));
	t0 = QI(QF(t0) && (!G->deathmatch));
	t1 = !G->coop;
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		t1 = !qbi::cvar_hget(G->cvarh_vr_tutorial_started);
	}
	if (QF(t0) && t1)
	{
		// nextmap = "vrtutorial";
		G->nextmap = game::Str (QSTR(54064, "vrtutorial"));
		// cvar_set("skill", "0");
		QBUILTIN(qb::cvar_set, QSTR(51107, "skill"), QSTR(53525, "0"));
	}
	// if(MG3_Campaign() && mapname == "hub" && nextmap == "secret2"
	t0 = QI(qc::MG3_Campaign());
	t0 = QI(QF(t0) && QCPP_SEQ(G->mapname, QSTR(56534, "hub")));
	t0 = QI(QF(t0) && QCPP_SEQ(G->nextmap, QSTR(55746, "secret2")));
	// && (serverflags & MG3_SF_BN_NEWGAME) && (serverflags & MG3_SF_BN_ACTIVE))
	t0 = QI(QF(t0) && (float)((int)G->serverflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_));
	if (QF(t0) && (float)((int)G->serverflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_))
	{
		// nextmap = "boss2";
		G->nextmap = game::Str (QSTR(55734, "boss2"));
	}
	// if(MG_WorldCampaign()) MG_intermissiontext = self.endtext;
	t0 = QI(qc::MG_WorldCampaign() != 0.0f);
	if (t0)
	{
		G->MG_intermissiontext = E(G->self)->endtext;
	}
	// if(MG1_Campaign() && world.model == "maps/mgend.bsp")
	t0 = QI(qc::MG1_Campaign());
	t1 = QF(t0) != 0.0f;
	if (QI(t1))
	{
		t1 = QCPP_SEQ(E(G->world)->model, QSTR(56535, "maps/mgend.bsp"));
	}
	if (QF(t0) && t1)
	{
		// serverflags = 0;
		G->serverflags = 0.0f;
	}
	// SUB_UseTargets();
	qc::SUB_UseTargets();
	// if((self.spawnflags & 1) && (deathmatch == 0) && (!MG_WorldCampaign() || strlen(self.endtext) == 0))
	t0 = QI((float)((int)E(G->self)->spawnflags & (int)1.0f));
	t1 = G->deathmatch == 0.0f;
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		t1 = !qc::MG_WorldCampaign() || QBUILTINF(qb::strlen, E(G->self)->endtext.bits ()) == 0.0f;
	}
	if (QF(t0) && t1)
	{
		// GotoNextMap();
		qc::GotoNextMap();
		// return;
		return;
	}
	// self.touch = SUB_Null;
	game::self ().set (&qfields::touch, G->SUB_Null);
	// self.think = execute_changelevel;
	game::self ().set (&qfields::think, G->execute_changelevel);
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

/*QUAKED trigger_changelevel (0.5 0.5 0.5) ? NO_INTERMISSION
When the player touches this, he gets sent to the map listed in the "map" variable.  Unless the NO_INTERMISSION flag is set, the view will go to the info_intermission spot and display stats.
*/
// client.qc:862
void trigger_changelevel ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_changelevel, 1);
	const Ent self = game::self ();
	// AD_ChangelevelSpawn(); // AD support: AD's exit keys in an AD map (vr_ad_bridge.qc)
	qc::AD_ChangelevelSpawn();
	// if(!self.map)
	if (QCPP_SNOT(self->map))
	{
		// objerror ("changelevel trigger doesn't have map");
		QBUILTIN(qb::objerror, QSTR(56536, "changelevel trigger doesn't have map"));
	}
	// InitTrigger();
	qc::InitTrigger();
	// self.touch = changelevel_touch;
	self.set (&qfields::touch, G->changelevel_touch);
	// };
}

// client.qc:891
void respawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::respawn, 1);
	float t0;
	// if(VR_Checkpoint_Respawn())
	t0 = qc::VR_Checkpoint_Respawn() != 0.0f;
	if (QI(t0))
	{
		// return;
		return;
	}
	// if(VR_Run_Respawn())
	t0 = qc::VR_Run_Respawn() != 0.0f;
	if (QI(t0))
	{
		// return;
		return;
	}
	// if(coop)
	if (G->coop != 0.0f)
	{
		// if(!self.enemy && !VR_DeathDoll_Has(self)) // HONEY; VR: his ragdoll body is there already
		if (QCPP_ENOT(E(G->self)->enemy) && !qc::VR_DeathDoll_Has(G->self.ofs ()))
		{
			// CopyToBodyQue(self);
			qc::CopyToBodyQue(G->self.ofs ());
		}
		// setspawnparms(self);
		qc::setspawnparms(G->self.ofs ());
		// PutClientInServer();
		qc::PutClientInServer();
		// };
		return;
	}
	// else if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// if(!self.enemy && !VR_DeathDoll_Has(self)) // HONEY; VR: his ragdoll body is there already
		if (QCPP_ENOT(E(G->self)->enemy) && !qc::VR_DeathDoll_Has(G->self.ofs ()))
		{
			// CopyToBodyQue(self);
			qc::CopyToBodyQue(G->self.ofs ());
		}
		// SetNewParms();
		qc::SetNewParms();
		// PutClientInServer();
		qc::PutClientInServer();
		// TeamSetSkin();
		qc::TeamSetSkin();
		// };
		return;
	}
	// if(vr_restart_queued)
	if (G->vr_restart_queued != 0.0f)
	{
		// return;
		return;
	}
	// vr_restart_queued = TRUE;
	G->vr_restart_queued = G->TRUE_;
	// localcmd ("restart\n");
	QBUILTIN(qb::localcmd, QSTR(56537, "restart\n"));
	// };
}

// client.qc:954
void ClientKill ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ClientKill, 1);
	float t0;
	int vSphere;
	// if(MGH_Active()) { self.health=0; PlayerDie(); return; }
	t0 = qc::MGH_Active() != 0.0f;
	if (QI(t0))
	{
		game::self ().set (&qfields::health, 0.0f);
		qc::PlayerDie();
		return;
	}
	// if((intermission_running)&&((coop)||(deathmatch)))  // not allowed during intermission
	t0 = G->intermission_running != 0.0f;
	if (QI(t0))
	{
		t0 = G->coop || G->deathmatch;
	}
	if (G->intermission_running && t0)
	{
		// return;
		return;
	}
	// VR_FlatDual_Die(); // QVR: a flat-screen dual reload under way dropped (set_suicide_frame never calls PlayerDie)
	qc::VR_FlatDual_Die();
	// if(self.suicide_count > 3)
	if (E(G->self)->suicide_count > 3.0f)
	{
		// sprint(self, "You have suicided too much already.\n");
		qc::sprint(G->self.ofs (), QSTR(56538, "You have suicided too much already.\n"));
		// return;
		return;
	}
	// TeamDropFlagOfPlayer(self);
	qc::TeamDropFlagOfPlayer(G->self.ofs ());
	// self.suicide_count = self.suicide_count + 1;
	game::self ().set (&qfields::suicide_count, E(G->self)->suicide_count + 1.0f);
	// if(tag_token_owner == self)
	if (G->tag_token_owner == G->self)
	{
		// self.health = 0;
		game::self ().set (&qfields::health, 0.0f);
		// self.solid = SOLID_NOT;
		game::self ().set (&qfields::solid, 0.0f);
		// tag_token_drop();
		qc::tag_token_drop();
	}
	// if(VR_ItemUtil_EntHasItem(self, IID_V_SPHERE))
	t0 = qc::VR_ItemUtil_EntHasItem(G->self.ofs (), G->IID_V_SPHERE_) != 0.0f;
	if (QI(t0))
	{
		// vSphere = find(world, classname, "Vengeance");
		vSphere = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53700, "Vengeance"));
		// while(vSphere)
		for (;;)
		{
			frame.loop (1);
			if (!vSphere) break;
			// if(vSphere.owner == self)
			if (E(vSphere)->owner == G->self)
			{
				// remove(vSphere);
				QBUILTIN(qb::remove, vSphere);
			}
			// vSphere = find(vSphere, classname, "Vengeance");
			vSphere = QBUILTINI(qb::find, vSphere, fld::classname, QSTR(53700, "Vengeance"));
		}
		// }
	}
	// bprint(self.netname);
	QBUILTIN(qb::bprint, E(G->self)->netname.bits ());
	// bprint(" suicides\n");
	QBUILTIN(qb::bprint, QSTR(56539, " suicides\n"));
	// set_suicide_frame();
	qc::set_suicide_frame();
	// self.modelindex = modelindex_player;
	game::self ().set (&qfields::modelindex, G->modelindex_player);
	// self.frags = self.frags - 2;    // extra penalty
	game::self ().set (&qfields::frags, E(G->self)->frags - 2.0f);
	// respawn();
	qc::respawn();
	// };
}

// client.qc:1016
float VR_DMPlaceBlocked (glm::vec3 org)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMPlaceBlocked, 3);
	float t1;
	int thing, t0;
	// entity thing = findradius(org, 64);
	thing = QBUILTINI(qb::findradius, org, 64.0f);
	// while(thing)
	for (;;)
	{
		frame.loop (1);
		if (!thing) break;
		// if(thing.classname == "player" && thing != self && thing.health > 0 && thing.deadflag == DEAD_NO)
		t1 = thing != G->self.ofs ();
		t0 = QI(QCPP_SEQ(E(thing)->classname, QSTR(53483, "player")) && t1);
		if (t0)
		{
			t1 = E(thing)->health > 0.0f;
		}
		t0 = QI(QF(t0) && t1);
		if (t0)
		{
			t1 = E(thing)->deadflag == G->cVR_OffHand;
		}
		if (QF(t0) && t1)
		{
			// return TRUE;
			return G->TRUE_;
		}
		// thing = thing.chain;
		thing = E(thing)->chain.ofs ();
	}
	// }
	// return FALSE;
	return 0.0f;
}

// client.qc:1028
float VR_DMSpotBlocked (int spot)
{
	const FnFrame frame (fnum::VR_DMSpotBlocked, 2);
	// return VR_DMPlaceBlocked(spot.origin);
	return qc::VR_DMPlaceBlocked(E(spot)->origin);
}

// client.qc:1044
float VR_DMSpotBeside (int spot)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMSpotBeside, 1);
	float t2 = F(80717); // (read before written on a path: the VM's slot)
	float r, a, t0;
	glm::vec3 p;
	// for(float r = 48; r <= 144; r = r + 48)
	r = 48.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(r <= 144.0f)) break;
		// for(float a = 0; a < 360; a = a + 45)
		a = 0.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(a < 360.0f)) break;
			// makevectors('0 1 0' * (spot.angles_y + a));
			QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * (E(spot)->angles.y + a));
			// vector p = spot.origin + v_forward * r;
			p = E(spot)->origin + (G->v_forward * r);
			// tracebox(spot.origin, VEC_HULL_MIN, VEC_HULL_MAX, p, TRUE, self); // (the level: a player on the start is no wall)
			QBUILTIN(qb::tracebox, E(spot)->origin, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_, p, G->TRUE_, G->self);
			// if(trace_fraction < 1 || trace_startsolid || trace_allsolid)
			if (((G->trace_fraction < 1.0f) || G->trace_startsolid) || G->trace_allsolid)
			{
				// continue;
				// tracebox(p, VEC_HULL_MIN, VEC_HULL_MAX, p, FALSE, self); // (and nothing solid there)
			}
			else
			{
				QBUILTIN(qb::tracebox, p, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_, p, G->cVR_OffHand, G->self);
				// if(trace_startsolid || trace_allsolid)
				if (G->trace_startsolid || G->trace_allsolid)
				{
					// continue;
					// traceline(p, p - '0 0 64', TRUE, self);
				}
				else
				{
					QBUILTIN(qb::traceline, p, p - glm::vec3(0.0f, 0.0f, 64.0f), G->TRUE_, G->self);
					// if(trace_fraction == 1 || p_z - trace_endpos_z > 24 + 40)
					t0 = G->trace_fraction == 1.0f;
					if (!QI(t0))
					{
						t2 = (p.z - G->trace_endpos.z) > 64.0f;
					}
					if (t0 || t2)
					{
						// continue;
						// if(pointcontents(p + '0 0 22') != CONTENT_EMPTY || pointcontents(p) != CONTENT_EMPTY ||
					}
					else
					{
						QBUILTIN(qb::pointcontents, p + glm::vec3(0.0f, 0.0f, 22.0f));
						t0 = F(OFS_RETURN) != G->MGH_HORDE_SQUAD_CAT_ERROR_;
						if (!QI(t0))
						{
							QBUILTIN(qb::pointcontents, p);
							t2 = F(OFS_RETURN) != G->MGH_HORDE_SQUAD_CAT_ERROR_;
						}
						t0 = t0 || t2;
						if (!QI(t0))
						{
							// pointcontents(p - '0 0 23') != CONTENT_EMPTY)
							QBUILTIN(qb::pointcontents, p - glm::vec3(0.0f, 0.0f, 23.0f));
							t2 = F(OFS_RETURN) != G->MGH_HORDE_SQUAD_CAT_ERROR_;
						}
						if (t0 || t2)
						{
							// continue;
							// if(VR_DMPlaceBlocked(p))
						}
						else
						{
							t0 = qc::VR_DMPlaceBlocked(p) != 0.0f;
							if (QI(t0))
							{
								// continue;
								// vr_dm_beside_at = p;
							}
							else
							{
								G->vr_dm_beside_at = p;
								// return TRUE;
								return G->TRUE_;
								// }
							}
						}
					}
				}
			}
			a = a + 45.0f;
		}
		// }
		r = r + 48.0f;
	}
	// return FALSE;
	return 0.0f;
}

// client.qc:1074
int VR_BesideSpotTake (int spot)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BesideSpotTake, 2);
	float t0;
	int t1 = I(80717); // (read before written on a path: the VM's slot)
	// if(!vr_dm_beside || vr_dm_beside.classname != "vr_dm_beside")
	t0 = QCPP_ENOT(G->vr_dm_beside);
	if (!QI(t0))
	{
		t1 = QI(QCPP_SNE(E(G->vr_dm_beside)->classname, QSTR(56543, "vr_dm_beside")));
	}
	if (t0 || QF(t1))
	{
		// vr_dm_beside = spawn();
		G->vr_dm_beside = Ent (QBUILTINI(qb::spawn));
		// vr_dm_beside.classname = "vr_dm_beside";
		Ent (G->vr_dm_beside).set (&qfields::classname, game::Str (QSTR(56543, "vr_dm_beside")));
	}
	// vr_dm_beside.origin = vr_dm_beside_at;
	Ent (G->vr_dm_beside).set (&qfields::origin, G->vr_dm_beside_at);
	// vr_dm_beside.angles = spot.angles;
	Ent (G->vr_dm_beside).set (&qfields::angles, E(spot)->angles);
	// return vr_dm_beside;
	return G->vr_dm_beside.ofs ();
}

// client.qc:1088
int VR_DMBesideSpot (int from)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMBesideSpot, 3);
	float k;
	int spot, t0;
	// if(from.classname != "info_player_deathmatch")
	if (QI(QCPP_SNE(E(from)->classname, QSTR(56544, "info_player_deathmatch"))))
	{
		// from = world;
		from = G->world.ofs ();
	}
	// entity spot = from;
	spot = from;
	// for(float k = 0; k < 64; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(k < 64.0f)) break;
		// spot = find(spot, classname, "info_player_deathmatch");
		spot = QBUILTINI(qb::find, spot, fld::classname, QSTR(56544, "info_player_deathmatch"));
		// if(!spot)
		if (!spot)
		{
			// spot = find(world, classname, "info_player_deathmatch");
			spot = QBUILTINI(qb::find, G->world, fld::classname, QSTR(56544, "info_player_deathmatch"));
			// if(!spot)
			if (!spot)
			{
				// return world;
				return G->world.ofs ();
			}
			// if(VR_DMSpotBeside(spot))
		}
		t0 = QI(qc::VR_DMSpotBeside(spot) != 0.0f);
		if (t0)
		{
			// dprint(sprintf("dm spawn: every start taken; beside one at %s (%.0f units from it)\n", vtos(vr_dm_beside_at),
			QBUILTIN(qb::vtos, G->vr_dm_beside_at);
			// vlen(vr_dm_beside_at - spot.origin)));
			t0 = QI(F(OFS_RETURN));
			F(OFS_RETURN) = qbi::vlen(G->vr_dm_beside_at - E(spot)->origin);
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(56545, "dm spawn: every start taken; beside one at %s (%.0f units fr..."), t0, F(OFS_RETURN)));
			// return VR_BesideSpotTake(spot);
			return qc::VR_BesideSpotTake(spot);
		}
		// if(spot == from)
		if (spot == from)
		{
			// return world;
			return G->world.ofs ();
		}
		// if(!from)
		if (!from)
		{
			// from = spot; // (from the first: once round)
			from = spot;
		}
		// }
		k = k + 1.0f;
	}
	// return world;
	return G->world.ofs ();
}

// client.qc:1118
float VR_DMSpotClear ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMSpotClear, 2);
	float t0;
	int spot;
	// if(teamplay >= TEAM_CTF)
	if (G->teamplay >= G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// entity spot = find(world, classname, "info_player_deathmatch");
	spot = QBUILTINI(qb::find, G->world, fld::classname, QSTR(56544, "info_player_deathmatch"));
	// if(!spot)
	if (!spot)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// while(spot)
	for (;;)
	{
		frame.loop (1);
		if (!spot) break;
		// if(!VR_DMSpotBlocked(spot))
		t0 = qc::VR_DMSpotBlocked(spot);
		if (!QI(t0))
		{
			// return TRUE;
			return G->TRUE_;
		}
		// spot = find(spot, classname, "info_player_deathmatch");
		spot = QBUILTINI(qb::find, spot, fld::classname, QSTR(56544, "info_player_deathmatch"));
	}
	// }
	// return VR_DMBesideSpot(lastspawn) != world;
	I(OFS_RETURN) = qc::VR_DMBesideSpot(G->lastspawn.ofs ());
	return I(OFS_RETURN) != G->world.ofs ();
}

// client.qc:1136
int VR_CoopSpotNext (int from)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CoopSpotNext, 4);
	int s;
	// entity s = find(from, classname, "info_player_coop");
	s = QBUILTINI(qb::find, from, fld::classname, QSTR(55342, "info_player_coop"));
	// if(!s)
	if (!s)
	{
		// s = find(world, classname, "info_player_start");
		s = QBUILTINI(qb::find, G->world, fld::classname, QSTR(56503, "info_player_start"));
	}
	// return s;
	return s;
}

// client.qc:1144
int VR_CoopSpotRound (int from)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CoopSpotRound, 4);
	int t1 = I(80717); // (read before written on a path: the VM's slot)
	int s, t0;
	// entity s = world;
	s = G->world.ofs ();
	// if(from.classname == "info_player_coop")
	if (QCPP_SEQ(E(from)->classname, QSTR(55342, "info_player_coop")))
	{
		// s = find(from, classname, "info_player_coop");
		s = QBUILTINI(qb::find, from, fld::classname, QSTR(55342, "info_player_coop"));
		// else if(from.classname != "info_player_start")
	}
	else if (QI(QCPP_SNE(E(from)->classname, QSTR(56503, "info_player_start"))))
	{
		// s = find(world, classname, "info_player_coop");
		s = QBUILTINI(qb::find, G->world, fld::classname, QSTR(55342, "info_player_coop"));
	}
	// if(!s && from.classname == "info_player_coop")
	t0 = QI(QCPP_ENOT(s));
	if (t0)
	{
		t1 = QI(QCPP_SEQ(E(from)->classname, QSTR(55342, "info_player_coop")));
	}
	if (QF(t0) && QF(t1))
	{
		// s = find(world, classname, "info_player_start");
		s = QBUILTINI(qb::find, G->world, fld::classname, QSTR(56503, "info_player_start"));
	}
	// if(!s)
	if (!s)
	{
		// s = find(world, classname, "info_player_coop");
		s = QBUILTINI(qb::find, G->world, fld::classname, QSTR(55342, "info_player_coop"));
	}
	// if(!s)
	if (!s)
	{
		// s = find(world, classname, "info_player_start");
		s = QBUILTINI(qb::find, G->world, fld::classname, QSTR(56503, "info_player_start"));
	}
	// return s;
	return s;
}

// client.qc:1165
int VR_CoopSpawnPoint ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CoopSpawnPoint, 2);
	float k, j, t0;
	int first, s;
	// entity first = VR_CoopSpotNext(lastspawn);
	first = qc::VR_CoopSpotNext(G->lastspawn.ofs ());
	// if(!first)
	if (!first)
	{
		// return world;
		return G->world.ofs ();
	}
	// entity s = first;
	s = first;
	// for(float k = 0; k < 64; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(k < 64.0f)) break;
		// if(!VR_DMSpotBlocked(s))
		t0 = qc::VR_DMSpotBlocked(s);
		if (!QI(t0))
		{
			// lastspawn = s;
			G->lastspawn = Ent (s);
			// return s;
			return s;
		}
		// s = VR_CoopSpotRound(s);
		s = qc::VR_CoopSpotRound(s);
		// if(!s || s == first)
		if (QCPP_ENOT(s) || (s == first))
		{
			// break;
			break;
		}
		// }
		k = k + 1.0f;
	}
	// lastspawn = first;
	G->lastspawn = Ent (first);
	// s = first;
	s = first;
	// for(float j = 0; j < 64; j++)
	j = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(j < 64.0f)) break;
		// if(VR_DMSpotBeside(s))
		t0 = qc::VR_DMSpotBeside(s) != 0.0f;
		if (QI(t0))
		{
			// dprint(sprintf("coop spawn: every start taken; beside one at %s\n", vtos(vr_dm_beside_at)));
			QBUILTIN(qb::vtos, G->vr_dm_beside_at);
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(56546, "coop spawn: every start taken; beside one at %s\n"), F(OFS_RETURN)));
			// return VR_BesideSpotTake(s);
			return qc::VR_BesideSpotTake(s);
		}
		// s = VR_CoopSpotRound(s);
		s = qc::VR_CoopSpotRound(s);
		// if(!s || s == first)
		if (QCPP_ENOT(s) || (s == first))
		{
			// return first;
			return first;
		}
		// }
		j = j + 1.0f;
	}
	// return first;
	return first;
}

// client.qc:1198
int SelectSpawnPoint ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SelectSpawnPoint, 1);
	const Ent self = game::self ();
	float pcount, t, wraps, t0;
	int spot, startspot, first, c, beside, besideAll;
	// if(MGH_Active()) { spot=MGH_SelectSpawn(); if(spot) return spot; }
	t0 = qc::MGH_Active() != 0.0f;
	if (QI(t0))
	{
		spot = qc::MGH_SelectSpawn();
		if (spot)
		{
			return spot;
		}
		// spot = AD_SelectSpawnPoint(); if(spot) return spot; // AD support: AD's spawn points in an AD map (vr_ad_bridge.qc)
	}
	spot = qc::AD_SelectSpawnPoint();
	if (spot)
	{
		return spot;
	}
	// spot = find(world, classname, "testplayerstart");
	spot = QBUILTINI(qb::find, G->world, fld::classname, QSTR(56504, "testplayerstart"));
	// if(spot)
	if (spot)
	{
		// return spot;
		return spot;
	}
	// if(!coop && !deathmatch)
	if ((!G->coop) && (!G->deathmatch))
	{
		// spot = VR_Checkpoint_Latest();
		spot = qc::VR_Checkpoint_Latest();
		// if(spot)
		if (spot)
		{
			// return spot;
			return spot;
		}
		// if(coop)
	}
	if (G->coop != 0.0f)
	{
		// if(MG_WorldCampaign()) {
		t0 = qc::MG_WorldCampaign() != 0.0f;
		if (QI(t0))
		{
			// entity first = find(lastspawn, classname, "info_player_coop");
			first = QBUILTINI(qb::find, G->lastspawn, fld::classname, QSTR(55342, "info_player_coop"));
			// if(!first) first = find(world, classname, "info_player_coop");
			if (!first)
			{
				first = QBUILTINI(qb::find, G->world, fld::classname, QSTR(55342, "info_player_coop"));
			}
			// entity c = first;
			c = first;
			// if(c) do {
			if (c)
			{
				// if(c.state == 73) { lastspawn = c; return c; }
s180948:
				frame.loop (3);
				if (E(c)->state == 73.0f)
				{
					G->lastspawn = Ent (c);
					return c;
				}
				// c = find(c, classname, "info_player_coop");
				c = QBUILTINI(qb::find, c, fld::classname, QSTR(55342, "info_player_coop"));
				// if(!c) c = find(world, classname, "info_player_coop");
				if (!c)
				{
					c = QBUILTINI(qb::find, G->world, fld::classname, QSTR(55342, "info_player_coop"));
				}
				// } while(c && c != first);
				if (QF(c) && (c != first)) goto s180948;
			}
			// return find(world, classname, "info_player_start");
			return QBUILTINI(qb::find, G->world, fld::classname, QSTR(56503, "info_player_start"));
		}
		// spot = VR_CoopSpawnPoint();
		spot = qc::VR_CoopSpawnPoint();
		// if(spot != world)
		if (spot != G->world.ofs ())
		{
			// return spot;
			return spot;
		}
		// lastspawn = world;
		G->lastspawn = G->world;
		// else if(deathmatch)
	}
	else if (G->deathmatch != 0.0f)
	{
		// startspot = spot = lastspawn;
		spot = G->lastspawn.ofs ();
		startspot = G->lastspawn.ofs ();
		// t = 0;
		t = 0.0f;
		// if(!self.ctf_killed && teamplay >= TEAM_CTF)
		if ((!self->ctf_killed) && (G->teamplay >= G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))
		{
			// if(self.steam == TEAM1)
			if (self->steam == G->AID_LAVA_NAILS_)
			{
				// startspot = spot = team1_lastspawn;
				spot = G->team1_lastspawn.ofs ();
				startspot = G->team1_lastspawn.ofs ();
				// t = TEAM1;
				t = G->AID_LAVA_NAILS_;
				// else if(self.steam == TEAM2)
			}
			else if (self->steam == G->VR_GRAB_GRENADE_POUCH_)
			{
				// startspot = spot = team2_lastspawn;
				spot = G->team2_lastspawn.ofs ();
				startspot = G->team2_lastspawn.ofs ();
				// t = TEAM2;
				t = G->VR_GRAB_GRENADE_POUCH_;
			}
			// float wraps = 0;
		}
		wraps = 0.0f;
		// if(t == TEAM1)
		for (;;)
		{
			frame.loop (2);
			if (t == G->AID_LAVA_NAILS_)
			{
				// spot = find(spot, classname, "info_player_team1");
				spot = QBUILTINI(qb::find, spot, fld::classname, QSTR(56547, "info_player_team1"));
				// else if(t == TEAM2)
			}
			else if (t == G->VR_GRAB_GRENADE_POUCH_)
			{
				// spot = find(spot, classname, "info_player_team2");
				spot = QBUILTINI(qb::find, spot, fld::classname, QSTR(56548, "info_player_team2"));
				// else
				// spot = find(spot, classname, "info_player_deathmatch");
			}
			else
			{
				spot = QBUILTINI(qb::find, spot, fld::classname, QSTR(56544, "info_player_deathmatch"));
				// if(spot != world)
			}
			if (spot != G->world.ofs ())
			{
				// if(spot == startspot)
				if (spot == startspot)
				{
					// if(t == 0)
					if (t == 0.0f)
					{
						// entity beside = VR_DMBesideSpot(lastspawn);
						beside = qc::VR_DMBesideSpot(G->lastspawn.ofs ());
						// if(beside)
						if (beside)
						{
							// return beside;
							return beside;
						}
						// return startspot;
					}
					return startspot;
				}
				// pcount = VR_DMSpotBlocked(spot); // VR (B13): a living player near it (stock: any player within 32)
				pcount = qc::VR_DMSpotBlocked(spot);
				// if(pcount == 0)
				if (!(pcount == 0.0f)) continue;
				// if(t == TEAM1)
				if (t == G->AID_LAVA_NAILS_)
				{
					// team1_lastspawn = spot;
					G->team1_lastspawn = Ent (spot);
					// return spot;
					return spot;
				}
				// else if(t == TEAM2)
				if (t == G->VR_GRAB_GRENADE_POUCH_)
				{
					// team2_lastspawn = spot;
					G->team2_lastspawn = Ent (spot);
					// return spot;
					return spot;
				}
				// lastspawn = spot;
				G->lastspawn = Ent (spot);
				// return spot;
				return spot;
			}
			// if(t == 0)
			if (t == 0.0f)
			{
				// wraps = wraps + 1;
				wraps = wraps + 1.0f;
			}
			// if(wraps >= 2)
			if (wraps >= 2.0f)
			{
				// spot = find(world, classname, "info_player_deathmatch");
				spot = QBUILTINI(qb::find, G->world, fld::classname, QSTR(56544, "info_player_deathmatch"));
				// if(!spot)
				if (!spot)
				{
					// dprint("SelectSpawnPoint: deathmatch, no info_player_deathmatch: coop's starts\n");
					QBUILTIN(qb::dprint, QSTR(56549, "SelectSpawnPoint: deathmatch, no info_player_deathmatch: coo..."));
					// spot = VR_CoopSpawnPoint();
					spot = qc::VR_CoopSpawnPoint();
					// if(spot)
					if (!spot) break;
					// return spot;
					return spot;
				}
				// entity besideAll = VR_DMBesideSpot(spot); // every start taken: a place beside one, else the first
				besideAll = qc::VR_DMBesideSpot(spot);
				// if(besideAll)
				if (besideAll)
				{
					// return besideAll;
					return besideAll;
				}
				// lastspawn = spot;
				G->lastspawn = Ent (spot);
				// return spot;
				return spot;
			}
			// t = 0;
			t = 0.0f;
		}
		// }
	}
	// if(MG1_Campaign()) {
	t0 = qc::MG1_Campaign() != 0.0f;
	if (QI(t0))
	{
		// spot = MG1_ReturnSpawn();
		spot = qc::MG1_ReturnSpawn();
		// if(spot) return spot;
		if (spot)
		{
			return spot;
		}
		// if(serverflags && !MG3_Campaign()) // (Dawn of the Machine has no rune start spots: its serverflags mean other things)
	}
	t0 = G->serverflags != 0.0f;
	if (QI(t0))
	{
		t0 = !qc::MG3_Campaign();
	}
	if (G->serverflags && t0)
	{
		// spot = find(world, classname, "info_player_start2");
		spot = QBUILTINI(qb::find, G->world, fld::classname, QSTR(56550, "info_player_start2"));
		// if(spot)
		if (spot)
		{
			// return spot;
			return spot;
		}
		// spot = find(world, classname, "info_player_start");
	}
	spot = QBUILTINI(qb::find, G->world, fld::classname, QSTR(56503, "info_player_start"));
	// if(!spot)
	if (!spot)
	{
		// dprint("WARNING: PutClientInServer: no info_player_start on level");
		QBUILTIN(qb::dprint, QSTR(56551, "WARNING: PutClientInServer: no info_player_start on level"));
		// spot = spawn();
		spot = QBUILTINI(qb::spawn);
		// setorigin(spot, '0 0 0');
		QBUILTIN(qb::setorigin, spot, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	// return spot;
	return spot;
}

// client.qc:1382
void PutClientInServer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::PutClientInServer, 2);
	int spot, t0;
	glm::vec3 v0;
	// VR_Head_StopFlies(self); // QVR: flies round a gibbed player's head don't follow it back to life
	qc::VR_Head_StopFlies(G->self.ofs ());
	// self.vr_deathdoll_body = world; // QVR: alive again, his ragdoll body only a body (vr_deathdoll.qc); the others see him
	game::self ().set (&qfields::vr_deathdoll_body, G->world);
	// self.vr_spawn_wait = 0; // QVR: (B13) no deathmatch respawn waiting
	game::self ().set (&qfields::vr_spawn_wait, 0.0f);
	// VR_FlatDual_Clear(); // QVR: a dual reload cut short by death dropped (vr_flatdualreload.qc)
	qc::VR_FlatDual_Clear();
	// self.classname = "player";
	game::self ().set (&qfields::classname, game::Str (QSTR(53483, "player")));
	// self.health = 100;
	game::self ().set (&qfields::health, 100.0f);
	// self.takedamage = DAMAGE_AIM;
	game::self ().set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.solid = SOLID_SLIDEBOX;
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_WALK;
	game::self ().set (&qfields::movetype, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.show_hostile = 0;
	game::self ().set (&qfields::show_hostile, 0.0f);
	// self.max_health = VR_MaxHealth(self); // (again in DecodeLevelParms, once the level's upgrades are known)
	F(OFS_RETURN) = qc::VR_MaxHealth(G->self.ofs ());
	game::self ().set (&qfields::max_health, F(OFS_RETURN));
	// self.flags = FL_CLIENT;
	game::self ().set (&qfields::flags, G->FL_CLIENT_);
	// self.air_finished = time + VR_AirSupply();
	F(OFS_RETURN) = qc::VR_AirSupply();
	game::self ().set (&qfields::air_finished, G->time + F(OFS_RETURN));
	// self.dmg = 2;           // initial water damage
	game::self ().set (&qfields::dmg, 2.0f);
	// self.super_damage_finished = 0;
	game::self ().set (&qfields::super_damage_finished, 0.0f);
	// self.radsuit_finished = 0;
	game::self ().set (&qfields::radsuit_finished, 0.0f);
	// self.lavasuit_finished = 0;
	game::self ().set (&qfields::lavasuit_finished, 0.0f);
	// self.invisible_finished = 0;
	game::self ().set (&qfields::invisible_finished, 0.0f);
	// self.invincible_finished = 0;
	game::self ().set (&qfields::invincible_finished, 0.0f);
	// self.effects = 0;
	game::self ().set (&qfields::effects, 0.0f);
	// self.invincible_time = 0;
	game::self ().set (&qfields::invincible_time, 0.0f);
	// self.wetsuit_finished = 0;
	game::self ().set (&qfields::wetsuit_finished, 0.0f);
	// self.empathy_finished = 0;
	game::self ().set (&qfields::empathy_finished, 0.0f);
	// self.hipnotic_items = 0;
	game::self ().set (&qfields::hipnotic_items, 0.0f);
	// self.gravity = 1.0;
	game::self ().set (&qfields::gravity, 1.0f);
	// self.shield_finished = 0;
	game::self ().set (&qfields::shield_finished, 0.0f);
	// self.antigrav_finished = 0;
	game::self ().set (&qfields::antigrav_finished, 0.0f);
	// self.ctf_lastreturnedflag = -10;
	game::self ().set (&qfields::ctf_lastreturnedflag, -10.0f);
	// self.ctf_lastfraggedcarrier = -10;
	game::self ().set (&qfields::ctf_lastfraggedcarrier, -10.0f);
	// self.ctf_flagsince = -10;
	game::self ().set (&qfields::ctf_flagsince, -10.0f);
	// self.ctf_lasthurtcarrier = -10;
	game::self ().set (&qfields::ctf_lasthurtcarrier, -10.0f);
	// self.enemy = world;
	game::self ().set (&qfields::enemy, G->world);
	// if(time < 2){
	if (G->time < 2.0f)
	{
		// SUB_DoLater(info_stuffcmd_do, 0.1);
		qc::SUB_DoLater(G->info_stuffcmd_do.num (), 0.100000001f);
	}
	// VR_ItemUtil_EntClearItems(self);
	qc::VR_ItemUtil_EntClearItems(G->self.ofs ());
	// DecodeLevelParms();
	qc::DecodeLevelParms();
	// spot = SelectSpawnPoint ();
	spot = qc::SelectSpawnPoint();
	// W_SetCurrentAmmo();
	qc::W_SetCurrentAmmo();
	// self.attack_finished = time;
	game::self ().set (&qfields::attack_finished, G->time);
	// self.offhand_attack_finished = time;
	game::self ().set (&qfields::offhand_attack_finished, G->time);
	// self.mainhand_melee_attack_finished = time;
	game::self ().set (&qfields::mainhand_melee_attack_finished, G->time);
	// self.offhand_melee_attack_finished = time;
	game::self ().set (&qfields::offhand_melee_attack_finished, G->time);
	// self.th_pain = player_pain;
	game::self ().set (&qfields::th_pain, G->player_pain);
	// self.th_die = PlayerDie;
	game::self ().set (&qfields::th_die, G->PlayerDie);
	// self.deadflag = DEAD_NO;
	game::self ().set (&qfields::deadflag, 0.0f);
	// self.pausetime = 0;
	game::self ().set (&qfields::pausetime, 0.0f);
	// if(MG_WorldCampaign())
	t0 = QI(qc::MG_WorldCampaign() != 0.0f);
	if (t0)
	{
		// self.fog_active_fog_trigger = world;
		game::self ().set (&qfields::fog_active_fog_trigger, G->world);
		// if(!VR_Fog_PushFrom(self, spot, 0)) VR_Fog_PushFrom(self, world, 0);
		t0 = QI(qc::VR_Fog_PushFrom(G->self.ofs (), spot, 0.0f));
		if (!t0)
		{
			qc::VR_Fog_PushFrom(G->self.ofs (), G->world.ofs (), 0.0f);
		}
		// self.origin = self.oldorigin = spot.origin + '0 0 1';    // 1998-07-21 Respawning where player died fix by Robert Field
	}
	v0 = E(spot)->origin + glm::vec3(0.0f, 0.0f, 1.0f);
	game::self ().set (&qfields::oldorigin, v0);
	game::self ().set (&qfields::origin, v0);
	// self.angles = spot.angles;
	game::self ().set (&qfields::angles, E(spot)->angles);
	// self.fixangle = TRUE;        // turn this way immediately
	game::self ().set (&qfields::fixangle, G->TRUE_);
	// self.touch = player_touch;
	game::self ().set (&qfields::touch, G->player_touch);
	// setmodel(self, "progs/eyes.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(56552, "progs/eyes.mdl"));
	// modelindex_eyes = self.modelindex;
	G->modelindex_eyes = E(G->self)->modelindex;
	// setmodel(self, "progs/player.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(55482, "progs/player.mdl"));
	// modelindex_player = self.modelindex;
	G->modelindex_player = E(G->self)->modelindex;
	// setsize(self, '-16 -16 -24', '16 16 26');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 26.0f));
	// self.view_ofs = '0 0 22';
	game::self ().set (&qfields::view_ofs, glm::vec3(0.0f, 0.0f, 22.0f));
	// self.velocity = '0 0 0';    // 1998-07-21 Player moves after respawn fix by Xian
	game::self ().set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// player_stand1(cVR_MainHand);
	qc::player_stand1(G->TRUE_);
	// player_stand1(cVR_OffHand);
	qc::player_stand1(G->cVR_OffHand);
	// if(deathmatch || coop)
	if (G->deathmatch || G->coop)
	{
		// makevectors(self.angles);
		QBUILTIN(qb::makevectors, E(G->self)->angles);
		// spawn_tfog(self.origin + v_forward*20);
		qc::spawn_tfog(E(G->self)->origin + (G->v_forward * 20.0f));
	}
	// self.handpos = self.origin;
	game::self ().set (&qfields::handpos, E(G->self)->origin);
	// self.offhandpos = self.origin;
	game::self ().set (&qfields::offhandpos, E(G->self)->origin);
	// self.muzzlepos = self.origin;
	game::self ().set (&qfields::muzzlepos, E(G->self)->origin);
	// self.offmuzzlepos = self.origin;
	game::self ().set (&qfields::offmuzzlepos, E(G->self)->origin);
	// self.loadportpos = self.origin;
	game::self ().set (&qfields::loadportpos, E(G->self)->origin);
	// self.offloadportpos = self.origin;
	game::self ().set (&qfields::offloadportpos, E(G->self)->origin);
	// self.magboxx = self.magboxy = self.magboxz = '0 0 0'; // (no magazine, until a move says)
	game::self ().set (&qfields::magboxz, glm::vec3(0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::magboxy, glm::vec3(0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::magboxx, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.offmagboxx = self.offmagboxy = self.offmagboxz = '0 0 0';
	game::self ().set (&qfields::offmagboxz, glm::vec3(0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::offmagboxy, glm::vec3(0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::offmagboxx, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.ammopouchx = self.ammopouchy = self.ammopouchz = '0 0 0'; // (no ammo pouch, until a move says)
	game::self ().set (&qfields::ammopouchz, glm::vec3(0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::ammopouchy, glm::vec3(0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::ammopouchx, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.handvel = '0 0 0';
	game::self ().set (&qfields::handvel, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.offhandvel = '0 0 0';
	game::self ().set (&qfields::offhandvel, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.handthrowvel = '0 0 0';
	game::self ().set (&qfields::handthrowvel, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.offhandthrowvel = '0 0 0';
	game::self ().set (&qfields::offhandthrowvel, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.handavel = '0 0 0';
	game::self ().set (&qfields::handavel, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.offhandavel = '0 0 0';
	game::self ().set (&qfields::offhandavel, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.headvel = '0 0 0';
	game::self ().set (&qfields::headvel, glm::vec3(0.0f, 0.0f, 0.0f));
	// VRSetTeleporting(self, FALSE);
	qc::VRSetTeleporting(G->self.ofs (), G->cVR_OffHand);
	// VRSetOffHandGrabbingBit(self, FALSE);
	qc::VRSetOffHandGrabbingBit(G->self.ofs (), G->cVR_OffHand);
	// VRSetOffHandPrevGrabbingBit(self, FALSE);
	qc::VRSetOffHandPrevGrabbingBit(G->self.ofs (), G->cVR_OffHand);
	// VRSetMainHandGrabbingBit(self, FALSE);
	qc::VRSetMainHandGrabbingBit(G->self.ofs (), G->cVR_OffHand);
	// VRSetMainHandPrevGrabbingBit(self, FALSE);
	qc::VRSetMainHandPrevGrabbingBit(G->self.ofs (), G->cVR_OffHand);
	// VRSet2HAiming(self, FALSE);
	qc::VRSet2HAiming(G->self.ofs (), G->cVR_OffHand);
	// VRSetOffHandReloadFlickingBit(self, FALSE);
	qc::VRSetOffHandReloadFlickingBit(G->self.ofs (), G->cVR_OffHand);
	// VRSetOffHandPrevReloadFlickingBit(self, FALSE);
	qc::VRSetOffHandPrevReloadFlickingBit(G->self.ofs (), G->cVR_OffHand);
	// VRSetMainHandReloadFlickingBit(self, FALSE);
	qc::VRSetMainHandReloadFlickingBit(G->self.ofs (), G->cVR_OffHand);
	// VRSetMainHandPrevReloadFlickingBit(self, FALSE);
	qc::VRSetMainHandPrevReloadFlickingBit(G->self.ofs (), G->cVR_OffHand);
	// VR_Forcegrab_Reset(self);
	qc::VR_Forcegrab_Reset(G->self.ofs ());
	// spawn_tdeath(self.origin, self);
	qc::spawn_tdeath(E(G->self)->origin, G->self.ofs ());
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// self.vr_readytime = time;
		game::self ().set (&qfields::vr_readytime, G->time);
		// else
		// self.vr_readytime = time + 0.5;
	}
	else
	{
		game::self ().set (&qfields::vr_readytime, G->time + 0.5f);
		// if(MGH_Active()) { MGH_horde_set_keys(self); MGH_ResetHunger(self); }
	}
	t0 = QI(qc::MGH_Active() != 0.0f);
	if (t0)
	{
		qc::MGH_horde_set_keys(G->self.ofs ());
		qc::MGH_ResetHunger(G->self.ofs ());
	}
	// AD_PlayerSpawned(); // AD support: what AD's code reads of a player, in an AD map (vr_ad_bridge.qc)
	qc::AD_PlayerSpawned();
	// AD_UpgradesToWeapons(self); // AD support: an older game's upgrades (the player's) onto his weapons (vr_ad_bridge.qc)
	qc::AD_UpgradesToWeapons(G->self.ofs ());
	// VR_Toolgun_SpawnInHolster(); // vr_debug_spawn_toolgun (vr_toolgun.qc)
	qc::VR_Toolgun_SpawnInHolster();
	// SpawnAllAmmoBoxWeapons(self);
	qc::SpawnAllAmmoBoxWeapons(G->self.ofs ());
	// CU_PlayerSpawnedAt(spot); // Copper's rules: its spawn point's targets (vr_copper_bridge.qc)
	qc::CU_PlayerSpawnedAt(spot);
	// };
}

// client.qc:1544
void SpawnAllAmmoBoxWeapons (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SpawnAllAmmoBoxWeapons, 2);
	float t0, t1;
	int e;
	// if(vr_ammobox_rolled_map)
	if (G->vr_ammobox_rolled_map != 0.0f)
	{
		// return;
		return;
	}
	// vr_ammobox_rolled_map = TRUE;
	G->vr_ammobox_rolled_map = G->TRUE_;
	// if(deathmatch || VR_GameUtil_InTutorialMap())
	if (!(G->deathmatch != 0.0f))
	{
		F(OFS_RETURN) = qc::VR_GameUtil_InTutorialMap();
	}
	if (G->deathmatch || F(OFS_RETURN))
	{
		// return;
		return;
	}
	// for(entity e = nextent(world); e != world; e = nextent(e))
	e = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		frame.loop (2);
		if (!(e != G->world.ofs ())) break;
		// if(IsAmmoBox(e) && !e.vr_ammobox_rolls && e.think != PlaceItem)
		t0 = qc::IsAmmoBox(e);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = !E(e)->vr_ammobox_rolls;
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = E(e)->think != G->PlaceItem;
		}
		if (t0 && t1)
		{
			// VR_AmmoBox_Roll(e, p);
			qc::VR_AmmoBox_Roll(e, p);
		}
		// }
		e = QBUILTINI(qb::nextent, e);
	}
	// }
}

/*QUAKED info_player_start (1 0 0) (-16 -16 -24) (16 16 24)
The normal starting point for a level.
*/
// client.qc:1576
void info_player_start ()
{
	const FnFrame frame (fnum::info_player_start, 1);
	// };
}

/*QUAKED info_player_start2 (1 0 0) (-16 -16 -24) (16 16 24)
Only used on start map for the return point from an episode.
*/
// client.qc:1584
void info_player_start2 ()
{
	const FnFrame frame (fnum::info_player_start2, 1);
	// };
}

// client.qc:1592
void testplayerstart ()
{
	const FnFrame frame (fnum::testplayerstart, 1);
	// };
}

/*QUAKED info_player_deathmatch (1 0 1) (-16 -16 -24) (16 16 24)
potential spawning position for deathmatch games
*/
// client.qc:1599
void info_player_deathmatch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_player_deathmatch, 1);
	// SpawnRunes();
	QCPP_CALL(181412, 0, qct::SpawnRunes);
	// };
}

/*QUAKED info_player_coop (1 0 1) (-16 -16 -24) (16 16 24)
potential spawning position for coop games
*/
// client.qc:1607
void info_player_coop ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_player_coop, 1);
	const Ent self = game::self ();
	float t0;
	// if(MG_WorldCampaign()) {
	t0 = qc::MG_WorldCampaign() != 0.0f;
	if (QI(t0))
	{
		// if(!coop) { remove(self); return; }
		if (!QI(G->coop))
		{
			QBUILTIN(qb::remove, G->self);
			return;
		}
		// if(!self.targetname || (self.spawnflags & 1)) self.state = 73;
		if (QCPP_SNOT(self->targetname) || (float)((int)self->spawnflags & (int)1.0f))
		{
			self.set (&qfields::state, 73.0f);
		}
		// };
	}
}

// client.qc:1626
void NextLevel ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::NextLevel, 2);
	float t1 = F(80717); // (read before written on a path: the VM's slot)
	float t0;
	int o;
	// if(mapname == "start" && !MG3_Campaign()) // (id1's episode cycle by rune bits; MG3's start has its own exit)
	t0 = QCPP_SEQ(G->mapname, QSTR(54065, "start"));
	if (QI(t0))
	{
		t1 = !qc::MG3_Campaign();
	}
	if (t0 && t1)
	{
		// if(!cvar_hget(cvarh_registered))
		t0 = qbi::cvar_hget(G->cvarh_registered);
		if (!QI(t0))
		{
			// mapname = "e1m1";
			G->mapname = game::Str (QSTR(56156, "e1m1"));
			// else if(!(serverflags & 1))
		}
		else if (!QI((float)((int)G->serverflags & (int)1.0f)))
		{
			// mapname = "e1m1";
			G->mapname = game::Str (QSTR(56156, "e1m1"));
			// serverflags = serverflags | 1;
			G->serverflags = (float)((int)G->serverflags | (int)1.0f);
			// else if(!(serverflags & 2))
		}
		else if (!QI((float)((int)G->serverflags & (int)2.0f)))
		{
			// mapname = "e2m1";
			G->mapname = game::Str (QSTR(56556, "e2m1"));
			// serverflags = serverflags | 2;
			G->serverflags = (float)((int)G->serverflags | (int)2.0f);
			// else if(!(serverflags & 4))
		}
		else if (!QI((float)((int)G->serverflags & (int)4.0f)))
		{
			// mapname = "e3m1";
			G->mapname = game::Str (QSTR(56557, "e3m1"));
			// serverflags = serverflags | 4;
			G->serverflags = (float)((int)G->serverflags | (int)4.0f);
			// else if(!(serverflags & 8))
		}
		else if (!QI((float)((int)G->serverflags & (int)8.0f)))
		{
			// mapname = "e4m1";
			G->mapname = game::Str (QSTR(56558, "e4m1"));
			// serverflags = serverflags - 7;
			G->serverflags = G->serverflags - 7.0f;
		}
		// o = spawn();
		o = QBUILTINI(qb::spawn);
		// o.map = mapname;
		Ent (o).set (&qfields::map, G->mapname);
		// else
		// o = find(world, classname, "trigger_changelevel");
	}
	else
	{
		o = QBUILTINI(qb::find, G->world, fld::classname, QSTR(55380, "trigger_changelevel"));
		// if(!o)
		if (!o)
		{
			// mapname = "start";
			G->mapname = game::Str (QSTR(54065, "start"));
			// o = spawn();
			o = QBUILTINI(qb::spawn);
			// o.map = mapname;
			Ent (o).set (&qfields::map, G->mapname);
		}
		// nextmap = o.map;
	}
	G->nextmap = E(o)->map;
	// gameover = TRUE;
	G->gameover = G->TRUE_;
	// if(o.nextthink < time)
	if (E(o)->nextthink < G->time)
	{
		// o.think = execute_changelevel;
		Ent (o).set (&qfields::think, G->execute_changelevel);
		// o.nextthink = time + 0.1;
		Ent (o).set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// };
}

// client.qc:1691
void CheckRules ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::CheckRules, 2);
	const Ent self = game::self ();
	float timelimit, fraglimit, t1;
	// if(gameover)    // someone else quit the game already
	if (G->gameover != 0.0f)
	{
		// return;
		return;
	}
	// timelimit = cvar_hget(cvarh_timelimit) * 60;
	timelimit = qbi::cvar_hget(G->cvarh_timelimit) * 60.0f;
	// fraglimit = cvar_hget(cvarh_fraglimit);
	fraglimit = qbi::cvar_hget(G->cvarh_fraglimit);
	// if(deathmatch && timelimit && time >= timelimit)    // 1998-07-27 Timelimit/Fraglimit fix by Maddes
	t1 = G->time >= timelimit;
	if ((G->deathmatch && timelimit) && t1)
	{
		// NextLevel();
		qc::NextLevel();
		// return;
		return;
	}
	// if(deathmatch && fraglimit && self.frags >= fraglimit)    // 1998-07-27 Timelimit/Fraglimit fix by Maddes
	if ((G->deathmatch && fraglimit) && self->frags >= fraglimit)
	{
		// NextLevel();
		qc::NextLevel();
		// return;
		return;
	}
	// TeamCheckUpdate();
	qc::TeamCheckUpdate();
	// };
}

// client.qc:1722
void PlayerDeathThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::PlayerDeathThink, 4);
	float t1 = F(80717); // (read before written on a path: the VM's slot)
	float forward, t0;
	glm::vec3 v0;
	// if((self.flags & FL_ONGROUND))
	if ((float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
	{
		// forward = vlen(self.velocity);
		forward = qbi::vlen(E(G->self)->velocity);
		// forward = forward - 20;
		forward = forward - 20.0f;
		// if(forward <= 0)
		if (forward <= 0.0f)
		{
			// self.velocity = '0 0 0';
			game::self ().set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
			// else
			// self.velocity = forward * normalize(self.velocity);
		}
		else
		{
			v0 = forward * qbi::normalize(E(G->self)->velocity);
			game::self ().set (&qfields::velocity, v0);
			// if(vr_death_menu_respawn)
		}
	}
	if (G->vr_death_menu_respawn != 0.0f)
	{
		// vr_death_menu_respawn = FALSE;
		G->vr_death_menu_respawn = G->cVR_OffHand;
		// self.button0 = 0;
		game::self ().set (&qfields::button0, 0.0f);
		// self.button1 = 0;
		game::self ().set (&qfields::button1, 0.0f);
		// self.button2 = 0;
		game::self ().set (&qfields::button2, 0.0f);
		// if(MGH_Active()) { MGH_DeathThink(); return; }
		t0 = qc::MGH_Active() != 0.0f;
		if (QI(t0))
		{
			qc::MGH_DeathThink();
			return;
		}
		// respawn();
		qc::respawn();
		// return;
		return;
	}
	// if(self.deadflag == DEAD_DEAD)
	if (E(G->self)->deadflag == G->VR_ATT_DAGGER_)
	{
		// if(self.button2 || self.button1 || self.button0)
		t0 = E(G->self)->button2;
		t0 = t0 || E(G->self)->button1;
		if (t0 || E(G->self)->button0)
		{
			// return;
			return;
		}
		// self.deadflag = DEAD_RESPAWNABLE;
		game::self ().set (&qfields::deadflag, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if(!self.button2 && !self.button1 && !self.button0 && !self.vr_spawn_wait)
	t0 = !E(G->self)->button2;
	if (QI(t0))
	{
		t1 = !E(G->self)->button1;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = !E(G->self)->button0;
	}
	if ((t0 && t1) && !E(G->self)->vr_spawn_wait)
	{
		// return;
		return;
	}
	// self.button0 = 0;
	game::self ().set (&qfields::button0, 0.0f);
	// self.button1 = 0;
	game::self ().set (&qfields::button1, 0.0f);
	// self.button2 = 0;
	game::self ().set (&qfields::button2, 0.0f);
	// if(vr_death_menu_hold)
	if (G->vr_death_menu_hold != 0.0f)
	{
		// vr_death_menu_asked = TRUE;
		G->vr_death_menu_asked = G->TRUE_;
		// self.deadflag = DEAD_DEAD;
		game::self ().set (&qfields::deadflag, G->VR_ATT_DAGGER_);
		// return;
		return;
	}
	// if(MGH_Active()) { MGH_DeathThink(); return; }
	t0 = qc::MGH_Active() != 0.0f;
	if (QI(t0))
	{
		qc::MGH_DeathThink();
		return;
	}
	// if(deathmatch && !VR_DMSpotClear())
	t0 = G->deathmatch != 0.0f;
	if (QI(t0))
	{
		t0 = !qc::VR_DMSpotClear();
	}
	if (G->deathmatch && t0)
	{
		// if(!self.vr_spawn_wait)
		if (!QI(E(G->self)->vr_spawn_wait))
		{
			// self.vr_spawn_wait = time + VR_DM_SPAWN_WAIT;
			game::self ().set (&qfields::vr_spawn_wait, G->time + G->VR_ATT_DAGGER_);
		}
		// if(time < self.vr_spawn_wait)
		if (G->time < E(G->self)->vr_spawn_wait)
		{
			// return;
			return;
		}
		// self.vr_spawn_wait = 0;
	}
	game::self ().set (&qfields::vr_spawn_wait, 0.0f);
	// respawn();
	qc::respawn();
	// };
}

// client.qc:1788
void PlayerJump ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::PlayerJump, 4);
	const Ent self = game::self ();
	float t0;
	// if(self.flags & FL_WATERJUMP)
	if ((float)((int)self->flags & (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_) != 0.0f)
	{
		// return;
		return;
	}
	// if(self.waterlevel >= 2)
	if (self->waterlevel >= 2.0f)
	{
		// if(self.vr_movejump)
		if (self->vr_movejump != 0.0f)
		{
			// else if(self.watertype == CONTENT_WATER)
		}
		else if (self->watertype == G->CONTENT_WATER_)
		{
			// self.velocity_z = 100;
			QSETF(G->self, fld::velocity_z, 181631, 100.0f);
			// else if(self.watertype == CONTENT_SLIME)
		}
		else if (self->watertype == G->CONTENT_SLIME_)
		{
			// self.velocity_z = 80;
			QSETF(G->self, fld::velocity_z, 181637, 80.0f);
			// else
			// self.velocity_z = 50;
		}
		else
		{
			QSETF(G->self, fld::velocity_z, 181640, 50.0f);
			// if(self.swim_flag < time)
		}
		if (self->swim_flag < G->time)
		{
			// self.swim_flag = time + 1;
			self.set (&qfields::swim_flag, G->time + 1.0f);
			// if(random() < 0.5)
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				// sound(self, CHAN_BODY, "misc/water1.wav", 1, ATTN_NORM);
				qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(56559, "misc/water1.wav"), 1.0f, G->TRUE_);
				// return;
				return;
			}
			// sound(self, CHAN_BODY, "misc/water2.wav", 1, ATTN_NORM);
			qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(56560, "misc/water2.wav"), 1.0f, G->TRUE_);
		}
		// return;
		return;
	}
	// if(self.vr_prone) return; // lying down (the engine's vr_prone: his box is low, he crawls): no jumping, boots or not
	if (self->vr_prone != 0.0f)
	{
		return;
	}
	// if(AD_JumpBoots()) return; // AD support: AD's Jump Boots' jumps, in the air too (vr_ad_items.qc)
	t0 = qc::AD_JumpBoots() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if(!(self.flags & FL_ONGROUND))
	if (!QI((float)((int)self->flags & (int)G->FL_ONGROUND_)))
	{
		// return;
		return;
	}
	// if(!(self.flags & FL_JUMPRELEASED))
	if (!QI((float)((int)self->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)))
	{
		// return;        // don't pogo stick
		return;
	}
	// self.flags = self.flags - (self.flags & FL_JUMPRELEASED);
	t0 = self->flags - (float)((int)self->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	self.set (&qfields::flags, t0);
	// self.flags = self.flags - FL_ONGROUND;    // don't stairwalk
	self.set (&qfields::flags, self->flags - G->FL_ONGROUND_);
	// self.button2 = 0;
	self.set (&qfields::button2, 0.0f);
	// sound(self, CHAN_BODY, "player/plyrjmp8.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(56561, "player/plyrjmp8.wav"), 1.0f, G->TRUE_);
	// self.velocity_z = self.velocity_z + 270;
	QSETF(G->self, fld::velocity_z, 181701, self->velocity.z + 270.0f);
	// };
}

// client.qc:1850
void VR_PlayerWaterSplash ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PlayerWaterSplash, 13);
	const Ent self = game::self ();
	float hard, t0, t2;
	glm::vec3 top, at, flat;
	// top = self.origin + '0 0 1' * (self.maxs_z + 48);
	top = self->origin + (glm::vec3(0.0f, 0.0f, 1.0f) * (self->maxs.z + 48.0f));
	// at = liquidentry(top, self.origin + '0 0 1' * (self.mins_z - 8));
	at = QBUILTINV(qb::liquidentry, top, self->origin + (glm::vec3(0.0f, 0.0f, 1.0f) * (self->mins.z - 8.0f)));
	// if(at == top)
	if (qveq(at, top))
	{
		// return;
		return;
	}
	// flat = self.velocity;
	flat = self->velocity;
	// flat_z = 0;
	flat.z = 0.0f;
	// hard = self.velocity_z * -0.045 + vlen(flat) * 0.015;
	t0 = self->velocity.z * -0.0450000018f;
	t2 = qbi::vlen(flat) * 0.0149999997f;
	hard = t0 + t2;
	// if(hard < 5)
	if (hard < 5.0f)
	{
		// hard = 5;
		hard = 5.0f;
	}
	// if(hard > 50)
	if (hard > 50.0f)
	{
		// hard = 50;
		hard = 50.0f;
	}
	// watersplash(at, normalize(self.velocity), hard, QVR_SPLASH_SILENT);
	QSETV(OFS_RETURN, qbi::normalize(self->velocity));
	QBUILTIN(qb::watersplash, at, QV(OFS_RETURN), hard, G->cVR_OffHand);
	// };
}

// client.qc:1870
void WaterMove ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::WaterMove, 3);
	float t1 = F(80717); // (read before written on a path: the VM's slot)
	float t0;
	glm::vec3 v0;
	// if(self.movetype == MOVETYPE_NOCLIP)
	if (E(G->self)->movetype == G->FL_CLIENT_)
	{
		// return;
		return;
	}
	// if(self.health < 0)
	if (E(G->self)->health < 0.0f)
	{
		// return;
		return;
	}
	// if(VR_Liquid_IsWet(self.watertype))
	t0 = qc::VR_Liquid_IsWet(E(G->self)->watertype) != 0.0f;
	if (QI(t0))
	{
		// VR_Status_Soak(self, self.waterlevel); // VR: wet (the status component, vr_status.qc)
		qc::VR_Status_Soak(G->self.ofs (), E(G->self)->waterlevel);
	}
	// if(self.waterlevel != 3)
	if (E(G->self)->waterlevel != 3.0f)
	{
		// if(self.air_finished < time)
		if (E(G->self)->air_finished < G->time)
		{
			// sound(self, CHAN_VOICE, "player/gasp2.wav", 1, ATTN_NORM);
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(54522, "player/gasp2.wav"), 1.0f, G->TRUE_);
			// else if(self.air_finished < time + VR_AirSupply() * 0.75) // (a quarter of the breath used: id's 3 of 12 s)
		}
		else
		{
			t0 = E(G->self)->air_finished;
			t1 = qc::VR_AirSupply() * 0.75f;
			if (t0 < (G->time + t1))
			{
				// sound(self, CHAN_VOICE, "player/gasp1.wav", 1, ATTN_NORM);
				qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(54521, "player/gasp1.wav"), 1.0f, G->TRUE_);
			}
			// self.air_finished = time + VR_AirSupply();
		}
		F(OFS_RETURN) = qc::VR_AirSupply();
		t1 = QF(QCPP_ADDRESS(G->self, fld::air_finished, 181785));
		QCPP_STOREP(QI(t1), QI(G->time + F(OFS_RETURN)));
		// self.dmg = 2;
		game::self ().set (&qfields::dmg, 2.0f);
		// else if(self.air_finished < time)
	}
	else if (E(G->self)->air_finished < G->time)
	{
		// if(self.pain_finished < time)
		if (E(G->self)->pain_finished < G->time)
		{
			// self.dmg = self.dmg + 2;
			game::self ().set (&qfields::dmg, E(G->self)->dmg + 2.0f);
			// if(self.dmg > 15)
			if (E(G->self)->dmg > 15.0f)
			{
				// self.dmg = 10;
				game::self ().set (&qfields::dmg, 10.0f);
			}
			// T_Damage(self, world, world, self.dmg);
			qc::T_Damage(G->self.ofs (), G->world.ofs (), G->world.ofs (), E(G->self)->dmg);
			// self.pain_finished = time + 1;
			t1 = QF(QCPP_ADDRESS(G->self, fld::pain_finished, 181811));
			QCPP_STOREP(QI(t1), QI(G->time + 1.0f));
		}
		// if(!self.waterlevel)
	}
	if (!QI(E(G->self)->waterlevel))
	{
		// if(self.flags & FL_INWATER)
		if ((float)((int)E(G->self)->flags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
		{
			// sound(self, CHAN_BODY, "misc/outwater.wav", 1, ATTN_NORM);
			qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(56564, "misc/outwater.wav"), 1.0f, G->TRUE_);
			// self.flags = self.flags - FL_INWATER;
			game::self ().set (&qfields::flags, E(G->self)->flags - G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
		}
		// return;
		return;
	}
	// if(self.watertype == CONTENT_LAVA)
	if (E(G->self)->watertype == G->CONTENT_LAVA_)
	{
		// if(self.dmgtime < time && self.lavasuit_finished <= time && // (the lava suit: none, MG3)
		t0 = E(G->self)->dmgtime < G->time;
		if (QI(t0))
		{
			t1 = E(G->self)->lavasuit_finished <= G->time;
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			// !AD_LavaShield(self)) // AD support: nor with AD's Lava Shield (vr_ad_items.qc)
			t1 = !qc::AD_LavaShield(G->self.ofs ());
		}
		if (t0 && t1)
		{
			// if(self.radsuit_finished > time)
			if (E(G->self)->radsuit_finished > G->time)
			{
				// self.dmgtime = time + 1;
				t1 = QF(QCPP_ADDRESS(G->self, fld::dmgtime, 181849));
				QCPP_STOREP(QI(t1), QI(G->time + 1.0f));
				// else
				// self.dmgtime = time + VR_Liquid_BurnEvery(CONTENT_LAVA); // VR: the liquids' one table (vr_liquids.qc)
			}
			else
			{
				F(OFS_RETURN) = qc::VR_Liquid_BurnEvery(G->CONTENT_LAVA_);
				t1 = QF(QCPP_ADDRESS(G->self, fld::dmgtime, 181855));
				QCPP_STOREP(QI(t1), QI(G->time + F(OFS_RETURN)));
				// T_Damage(self, world, world, VR_Liquid_BurnDamage(CONTENT_LAVA, self.waterlevel));
			}
			F(OFS_RETURN) = qc::VR_Liquid_BurnDamage(G->CONTENT_LAVA_, E(G->self)->waterlevel);
			qc::T_Damage(G->self.ofs (), G->world.ofs (), G->world.ofs (), F(OFS_RETURN));
		}
		// else if(self.watertype == CONTENT_SLIME)
	}
	else if (E(G->self)->watertype == G->CONTENT_SLIME_)
	{
		// if(self.dmgtime < time && self.radsuit_finished < time && self.lavasuit_finished < time) // (the lava suit too)
		t0 = E(G->self)->dmgtime < G->time;
		if (QI(t0))
		{
			t1 = E(G->self)->radsuit_finished < G->time;
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = E(G->self)->lavasuit_finished < G->time;
		}
		if (t0 && t1)
		{
			// self.dmgtime = time + VR_Liquid_BurnEvery(CONTENT_SLIME);
			F(OFS_RETURN) = qc::VR_Liquid_BurnEvery(G->CONTENT_SLIME_);
			t1 = QF(QCPP_ADDRESS(G->self, fld::dmgtime, 181883));
			QCPP_STOREP(QI(t1), QI(G->time + F(OFS_RETURN)));
			// T_Damage(self, world, world, VR_Liquid_BurnDamage(CONTENT_SLIME, self.waterlevel));
			F(OFS_RETURN) = qc::VR_Liquid_BurnDamage(G->CONTENT_SLIME_, E(G->self)->waterlevel);
			qc::T_Damage(G->self.ofs (), G->world.ofs (), G->world.ofs (), F(OFS_RETURN));
		}
		// if(!(self.flags & FL_INWATER))
	}
	if (!QI((float)((int)E(G->self)->flags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)))
	{
		// if(self.watertype == CONTENT_LAVA)
		if (E(G->self)->watertype == G->CONTENT_LAVA_)
		{
			// sound(self, CHAN_BODY, "player/inlava.wav", 1, ATTN_NORM);
			qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(56565, "player/inlava.wav"), 1.0f, G->TRUE_);
		}
		// if(self.watertype == CONTENT_WATER)
		if (E(G->self)->watertype == G->CONTENT_WATER_)
		{
			// sound(self, CHAN_BODY, "player/inh2o.wav", 1, ATTN_NORM);
			qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(56566, "player/inh2o.wav"), 1.0f, G->TRUE_);
		}
		// if(self.watertype == CONTENT_SLIME)
		if (E(G->self)->watertype == G->CONTENT_SLIME_)
		{
			// sound(self, CHAN_BODY, "player/slimbrn2.wav", 1, ATTN_NORM);
			qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(56567, "player/slimbrn2.wav"), 1.0f, G->TRUE_);
		}
		// VR_PlayerWaterSplash();
		qc::VR_PlayerWaterSplash();
		// self.flags = self.flags | FL_INWATER;
		t1 = QF(QCPP_ADDRESS(G->self, fld::flags, 181926));
		QCPP_STOREP(QI(t1), QI((float)((int)E(G->self)->flags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)));
		// self.dmgtime = 0;
		game::self ().set (&qfields::dmgtime, 0.0f);
	}
	// if(!(self.flags & FL_WATERJUMP) && !self.vr_moveswim) // (a remote client's moves drag in each: MP_PLAN B8e)
	t0 = !(float)((int)E(G->self)->flags & (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_);
	if (QI(t0))
	{
		t1 = !E(G->self)->vr_moveswim;
	}
	if (t0 && t1)
	{
		// self.velocity = self.velocity - 0.8*self.waterlevel*frametime*self.velocity;
		v0 = E(G->self)->velocity - (((0.800000012f * E(G->self)->waterlevel) * G->frametime) * E(G->self)->velocity);
		game::self ().set (&qfields::velocity, v0);
	}
	// };
}

// client.qc:1957
float WaterJumpTry (glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WaterJumpTry, 9);
	const Ent self = game::self ();
	float t1;
	glm::vec3 start, end;
	// start = self.origin;
	start = self->origin;
	// start_z = start_z + 8;
	start.z = start.z + 8.0f;
	// end = start + xDir*24;
	end = start + (xDir * 24.0f);
	// traceline(start, end, TRUE, self);
	QBUILTIN(qb::traceline, start, end, G->TRUE_, G->self);
	// if(trace_fraction < 1)
	if (G->trace_fraction < 1.0f)
	{
		// start_z = start_z + self.maxs_z - 8;
		start.z = (start.z + self->maxs.z) - 8.0f;
		// end = start + xDir*24;
		end = start + (xDir * 24.0f);
		// self.movedir = trace_plane_normal * -50;
		self.set (&qfields::movedir, G->trace_plane_normal * -50.0f);
		// traceline(start, end, TRUE, self);
		QBUILTIN(qb::traceline, start, end, G->TRUE_, G->self);
		// if(trace_fraction == 1)
		if (G->trace_fraction == 1.0f)
		{
			// self.flags = self.flags | FL_WATERJUMP;
			self.set (&qfields::flags, (float)((int)self->flags | (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_));
			// self.velocity_z = 225;
			QSETF(G->self, fld::velocity_z, 181978, 225.0f);
			// self.flags = self.flags - (self.flags & FL_JUMPRELEASED);
			t1 = self->flags - (float)((int)self->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
			self.set (&qfields::flags, t1);
			// self.teleport_time = time + 2;    // safety net
			self.set (&qfields::teleport_time, G->time + 2.0f);
			// dprint(sprintf("waterjump: out of the water at %v\n", self.origin));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(56569, "waterjump: out of the water at %v\n"), self->origin));
			// return TRUE;
			return G->TRUE_;
		}
		// return FALSE;
	}
	return 0.0f;
}

// client.qc:1990
float VR_WaterClimb_FreeHands ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WaterClimb_FreeHands, 4);
	float ternary, ternary_77500, t0;
	// return (VR_Hand_Free(self, cVR_OffHand, VR_HANDFREE_BUSY | VR_HANDFREE_LOCKED) ? 1 : 0) |
	t0 = qc::VR_Hand_Free(G->self.ofs (), G->cVR_OffHand, 5.0f) != 0.0f;
	if (QI(t0))
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = 0.0f;
		// (VR_Hand_Free(self, cVR_MainHand, VR_HANDFREE_BUSY | VR_HANDFREE_LOCKED) ? 2 : 0);
	}
	t0 = qc::VR_Hand_Free(G->self.ofs (), G->TRUE_, 5.0f) != 0.0f;
	if (QI(t0))
	{
		ternary_77500 = 2.0f;
	}
	else
	{
		ternary_77500 = 0.0f;
	}
	return (float)((int)ternary | (int)ternary_77500);
}

// client.qc:1997
void VR_WaterClimb_Climbed (float xHand, float xTop, float xRise)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WaterClimb_Climbed, 5);
	// dprint(sprintf("waterjump: climbed out by hand %g, the top %.1f above the feet, rising at %.0f\n", xHand, xTop, xRise));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(56570, "waterjump: climbed out by hand %g, the top %.1f above the fe..."), xHand, xTop, xRise));
	// VRItemPickupHaptic(self);
	qc::VRItemPickupHaptic(G->self.ofs ());
	// };
}

// client.qc:2006
float VR_WaterJumpByHand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WaterJumpByHand, 3);
	const Ent self = game::self ();
	float t0;
	bool t1;
	// return self.ishuman && !VR_FlatPlay(self) && !cvar_hget(cvarh_vr_water_jump) && cvar_hget(cvarh_vr_climb);
	t0 = self->ishuman;
	t1 = t0 != 0.0f;
	if (t1)
	{
		t1 = !qc::VR_FlatPlay(G->self.ofs ());
	}
	t0 = (t0 && t1) && !qbi::cvar_hget(G->cvarh_vr_water_jump);
	if (QI(t0))
	{
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_climb);
	}
	return t0 && F(OFS_RETURN);
}

// client.qc:2011
void CheckWaterJump ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::CheckWaterJump, 2);
	const Ent self = game::self ();
	float grips, ternary, ternary_77501, t0, t3, t8;
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// v_forward_z = 0;
	G->v_forward.z = 0.0f;
	// if(VR_WaterJumpByHand())
	t0 = qc::VR_WaterJumpByHand() != 0.0f;
	if (QI(t0))
	{
		// if(!self.vr_movewaterclimb) // (a remote client's moves try it, each: MP_PLAN B8j part 3)
		if (!QI(self->vr_movewaterclimb))
		{
			// float grips = (VR_HandGrabUtil_IsHandGrabbing(self, cVR_OffHand) ? 1 : 0) |
			t8 = !(!(float)((int)self->vrbits0 & (int)G->VR_ATT_DAGGER_));
			if ((((!(!(float)((int)self->vrbits0 & (int)G->FL_CLIENT_))) * 0.0f) + t8) != 0.0f)
			{
				ternary = 1.0f;
			}
			else
			{
				ternary = 0.0f;
				// (VR_HandGrabUtil_IsHandGrabbing(self, cVR_MainHand) ? 2 : 0);
			}
			t3 = !(!(float)((int)self->vrbits0 & (int)G->FL_CLIENT_));
			if ((t3 + ((!(!(float)((int)self->vrbits0 & (int)G->VR_ATT_DAGGER_))) * 0.0f)) != 0.0f)
			{
				ternary_77501 = 2.0f;
			}
			else
			{
				ternary_77501 = 0.0f;
			}
			grips = (float)((int)ternary | (int)ternary_77501);
			// waterclimb(grips & VR_WaterClimb_FreeHands());
			QBUILTIN(qb::waterclimb, (float)((int)grips & (int)qc::VR_WaterClimb_FreeHands()));
		}
		// return;
		return;
	}
	// if(self.vr_movewaterjump)
	if (self->vr_movewaterjump != 0.0f)
	{
		// return; // (a remote client's moves try it, each: MP_PLAN B8f)
		return;
	}
	// WaterJumpTry(v_forward);
	qc::WaterJumpTry(G->v_forward);
	// };
}

// client.qc:2042
void doWetsuit ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::doWetsuit, 3);
	const Ent self = game::self ();
	float t0;
	// if(self.wetsuit_finished > time)
	if (self->wetsuit_finished > G->time)
	{
		// if(self.waterlevel==2)
		if (self->waterlevel == 2.0f)
		{
			// self.velocity = self.velocity * 1.25;
			self.set (&qfields::velocity, self->velocity * 1.25f);
		}
		// if(self.waterlevel==3)
		if (self->waterlevel == 3.0f)
		{
			// self.velocity = self.velocity * 1.5;
			self.set (&qfields::velocity, self->velocity * 1.5f);
		}
		// if(self.waterlevel >= 2)
		if (self->waterlevel >= 2.0f)
		{
			// if(self.swim_flag < time)
			if (self->swim_flag < G->time)
			{
				// self.swim_flag = time + 7;
				self.set (&qfields::swim_flag, G->time + 7.0f);
				// sound(self, CHAN_BODY, "misc/wetsuit.wav", 1, ATTN_NORM);
				qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(56571, "misc/wetsuit.wav"), 1.0f, G->TRUE_);
				// }
				return;
			}
			// if(fabs(self.swim_flag - time - 6)<0.04)
			t0 = qbi::fabs((self->swim_flag - G->time) - 6.0f) < 0.0399999991f;
			if (QI(t0))
			{
				// DeathBubbles(1);
				qc::DeathBubbles(1.0f);
				// }
				return;
			}
			// else if(fabs(self.swim_flag - time - 5.5)<0.04)
			t0 = qbi::fabs((self->swim_flag - G->time) - 5.5f) < 0.0399999991f;
			if (QI(t0))
			{
				// DeathBubbles(1);
				qc::DeathBubbles(1.0f);
				// }
				return;
			}
			// else if(fabs(self.swim_flag - time - 5)<0.04)
			t0 = qbi::fabs((self->swim_flag - G->time) - 5.0f) < 0.0399999991f;
			if (QI(t0))
			{
				// DeathBubbles(1);
				qc::DeathBubbles(1.0f);
			}
			// }
		}
	}
}

// client.qc:2083
void PlayerPreThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::PlayerPreThink, 1);
	float t1 = F(80717); // (read before written on a path: the VM's slot)
	float t0;
	// if(BotPreFrame())
	t0 = qc::BotPreFrame() != 0.0f;
	if (QI(t0))
	{
		// return;
		return;
	}
	// VR_Hand_Derive(self); // QVR: the engine's busy kinds into the hand slot, before anything reads it (vr_carry.qc)
	qc::VR_Hand_Derive(G->self.ofs ());
	// fog_updateAll();
	qc::fog_updateAll();
	// AD_PlayerPreThink(); // AD support: AD's ladders in an AD map (vr_ad_bridge.qc)
	qc::AD_PlayerPreThink();
	// if(intermission_running)
	if (G->intermission_running != 0.0f)
	{
		// earthquake_prethink();
		qc::earthquake_prethink();
		// IntermissionThink();    // otherwise a button could be missed between
		qc::IntermissionThink();
		// return;                    // the think tics
		return;
	}
	// if(self.view_ofs == '0 0 0')
	if (qveq(E(G->self)->view_ofs, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// return;        // intermission or finale
		return;
	}
	// if(earthquake_active)
	if (G->earthquake_active != 0.0f)
	{
		// if(self.flags & FL_ONGROUND)
		if ((float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// self.velocity_x = self.velocity_x +
			t0 = E(G->self)->velocity.x;
			// (random() * earthquake_intensity * 2) -
			F(OFS_RETURN) = qbi::random();
			// earthquake_intensity;
			t0 = (t0 + ((F(OFS_RETURN) * G->earthquake_intensity) * 2.0f)) - G->earthquake_intensity;
			QSETF(G->self, fld::velocity, 182184, t0);
			// self.velocity_y = self.velocity_y +
			t0 = E(G->self)->velocity.y;
			// (random() * earthquake_intensity * 2) -
			F(OFS_RETURN) = qbi::random();
			// earthquake_intensity;
			t0 = (t0 + ((F(OFS_RETURN) * G->earthquake_intensity) * 2.0f)) - G->earthquake_intensity;
			QSETF(G->self, fld::velocity_y, 182192, t0);
			// self.velocity_z = self.velocity_z +
			t0 = E(G->self)->velocity.z;
			// (random() * earthquake_intensity * 2) -
			F(OFS_RETURN) = qbi::random();
			// earthquake_intensity;
			t0 = (t0 + ((F(OFS_RETURN) * G->earthquake_intensity) * 2.0f)) - G->earthquake_intensity;
			t1 = QF(QCPP_ADDRESS(G->self, fld::velocity_z, 182200));
			QCPP_STOREP(QI(t1), QI(t0));
		}
		// if((self.origin_z < -1300) && (world.model == "maps/hipdm1.bsp") &&
	}
	t0 = E(G->self)->origin.z < -1300.0f;
	if (QI(t0))
	{
		t1 = QCPP_SEQ(E(G->world)->model, QSTR(56574, "maps/hipdm1.bsp"));
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// (self.health > 0))
		t1 = E(G->self)->health > 0.0f;
	}
	if (t0 && t1)
	{
		// self.deathtype = "falling";
		game::self ().set (&qfields::deathtype, game::Str (QSTR(56575, "falling")));
		// if(self.invincible_finished >= time)
		if (E(G->self)->invincible_finished >= G->time)
		{
			// self.invincible_finished = 0;
			game::self ().set (&qfields::invincible_finished, 0.0f);
			// VR_ItemUtil_EntDelItem(self, IID_INVULNERABILITY);
			qc::VR_ItemUtil_EntDelItem(G->self.ofs (), G->FL_CLIENT_);
			// self.invincible_time = 0;
			game::self ().set (&qfields::invincible_time, 0.0f);
			// self.invincible_finished = 0;
			game::self ().set (&qfields::invincible_finished, 0.0f);
			// self.effects = self.effects - (self.effects & EF_DIMLIGHT);
			t0 = E(G->self)->effects - (float)((int)E(G->self)->effects & (int)G->FL_CLIENT_);
			game::self ().set (&qfields::effects, t0);
		}
		// T_Damage(self, self, world, self.health + 1000);
		qc::T_Damage(G->self.ofs (), G->self.ofs (), G->world.ofs (), E(G->self)->health + 1000.0f);
	}
	// earthquake_prethink();
	qc::earthquake_prethink();
	// makevectors(self.v_angle);        // is this still used
	QBUILTIN(qb::makevectors, E(G->self)->v_angle);
	// TeamCheckLock();
	qc::TeamCheckLock();
	// CheckMOTD();
	qc::CheckMOTD();
	// CheckRules();
	qc::CheckRules();
	// WaterMove();
	qc::WaterMove();
	// self.vr_movewaterjump = (self.vr_moveswim && !VR_WaterJumpByHand());
	t0 = E(G->self)->vr_moveswim;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = !qc::VR_WaterJumpByHand();
	}
	t0 = t0 && t1;
	game::self ().set (&qfields::vr_movewaterjump, t0);
	// self.vr_movewaterclimb = 0;
	game::self ().set (&qfields::vr_movewaterclimb, 0.0f);
	// if(self.vr_moveswim && VR_WaterJumpByHand() && (self.vr_movetakes & 1))
	t0 = E(G->self)->vr_moveswim;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		F(OFS_RETURN) = qc::VR_WaterJumpByHand();
	}
	t0 = t0 && F(OFS_RETURN);
	if (QI(t0))
	{
		t1 = (float)((int)E(G->self)->vr_movetakes & (int)1.0f);
	}
	if (t0 && t1)
	{
		// self.vr_movewaterclimb = 1 + 2 * VR_WaterClimb_FreeHands();
		t0 = 2.0f * qc::VR_WaterClimb_FreeHands();
		game::self ().set (&qfields::vr_movewaterclimb, 1.0f + t0);
	}
	// doWetsuit();
	qc::doWetsuit();
	// if(self.waterlevel == 2)
	if (E(G->self)->waterlevel == 2.0f)
	{
		// CheckWaterJump();
		qc::CheckWaterJump();
	}
	// if(self.deadflag >= DEAD_DEAD)
	if (E(G->self)->deadflag >= G->VR_ATT_DAGGER_)
	{
		// PlayerDeathThink();
		qc::PlayerDeathThink();
		// return;
		return;
	}
	// if(self.deadflag == DEAD_DYING)
	if (E(G->self)->deadflag == G->TRUE_)
	{
		// return;    // dying, so do nothing
		return;
	}
	// if(self.vr_movejump && (self.ad_moditems & ad_IT_ARTJUMPBOOTS))
	t0 = E(G->self)->vr_movejump;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = (float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_);
	}
	if (t0 && t1)
	{
		// self.vr_movejump = FALSE; // (AD's boots jump in the air too: QuakeC's, once a frame)
		game::self ().set (&qfields::vr_movejump, 0.0f);
	}
	// if(self.vr_movejump)
	if (E(G->self)->vr_movejump != 0.0f)
	{
		// if(self.button2 && self.waterlevel >= 2)
		t0 = E(G->self)->button2;
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = E(G->self)->waterlevel >= 2.0f;
		}
		if (t0 && t1)
		{
			// PlayerJump();
			qc::PlayerJump();
		}
		// else if(self.button2)
	}
	else if (E(G->self)->button2 != 0.0f)
	{
		// PlayerJump();
		qc::PlayerJump();
		// else
		// self.flags = self.flags | FL_JUMPRELEASED;
	}
	else
	{
		game::self ().set (&qfields::flags, (float)((int)E(G->self)->flags | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_));
		// if(time < self.pausetime)
	}
	if (G->time < E(G->self)->pausetime)
	{
		// self.velocity = '0 0 0';
		game::self ().set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	// if(self.rogue_items & ROGUE_IT_ANTIGRAV) // (VR_ItemUtil_EntHasItem, directly: every frame)
	if ((float)((int)E(G->self)->rogue_items & (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_) != 0.0f)
	{
		// if(time > self.AGping)
		if (G->time > E(G->self)->AGping)
		{
			// sound(self, CHAN_AUTO, "belt/use.wav", 0.4, ATTN_NORM);
			qc::sound(G->self.ofs (), G->cVR_OffHand, QSTR(56576, "belt/use.wav"), 0.400000006f, G->TRUE_);
			// self.AGping = time + 3;
			game::self ().set (&qfields::AGping, G->time + 3.0f);
			// if(self.AGping >= (self.antigrav_finished - 3))
			if (E(G->self)->AGping >= (E(G->self)->antigrav_finished - 3.0f))
			{
				// self.AGping = self.antigrav_finished + 3;
				game::self ().set (&qfields::AGping, E(G->self)->antigrav_finished + 3.0f);
			}
			// RuneApplyElder(self); // regeneration rune
		}
	}
	qc::RuneApplyElder(G->self.ofs ());
	// VR_Grapple_PlayerFrame();
	qc::VR_Grapple_PlayerFrame();
	// VR_NailPistol_PlayerFrame(); // its trigger re-armed, its slide, its smoke (vr_nailpistol.qc)
	qc::VR_NailPistol_PlayerFrame();
	// VR_FlareGun_PlayerFrame(); // its trigger re-armed, its muzzles' smoke (vr_flaregun.qc)
	qc::VR_FlareGun_PlayerFrame();
	// VR_Revolver_PlayerFrame(); // its hammer, cylinder and chambers, its loading by hand (vr_revolver.qc)
	qc::VR_Revolver_PlayerFrame();
	// VR_EnemyShove_PlayerFrame();
	qc::VR_EnemyShove_PlayerFrame();
	// };
}

// client.qc:2250
void VR_Powerup_Warn (int xFinished, int xTime, int xMsg, int xSound)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Powerup_Warn, 4);
	// if(self.xFinished < time + 3)
	if (QCPP_LOADF(G->self, xFinished) < (G->time + 3.0f))
	{
		// if(self.xTime == 1)
		if (QCPP_LOADF(G->self, xTime) == 1.0f)
		{
			// sprint(self, xMsg);
			qc::sprint(G->self.ofs (), xMsg);
			// stuffcmd(self, "bf\n");
			qc::stuffcmd(G->self.ofs (), QSTR(53897, "bf\n"));
			// sound(self, CHAN_AUTO, xSound, 1, ATTN_NORM);
			qc::sound(G->self.ofs (), G->cVR_OffHand, xSound, 1.0f, G->TRUE_);
			// self.xTime = time + 1;
			QSETF(G->self, xTime, 182374, G->time + 1.0f);
		}
		// if(self.xTime < time)
		if (QCPP_LOADF(G->self, xTime) < G->time)
		{
			// self.xTime = time + 1;
			QSETF(G->self, xTime, 182380, G->time + 1.0f);
			// stuffcmd(self, "bf\n");
			qc::stuffcmd(G->self.ofs (), QSTR(53897, "bf\n"));
		}
		// };
	}
}

// client.qc:2271
void VR_Powerup_Expire (int xFinished, int xTime, float xItem)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Powerup_Expire, 3);
	// if(self.xFinished < time)
	if (QCPP_LOADF(G->self, xFinished) < G->time)
	{
		// VR_ItemUtil_EntDelItem(self, xItem);
		qc::VR_ItemUtil_EntDelItem(G->self.ofs (), xItem);
		// self.xFinished = 0;
		QSETF(G->self, xFinished, 182392, 0.0f);
		// self.xTime = 0;
		QSETF(G->self, xTime, 182394, 0.0f);
	}
	// };
}

// client.qc:2282
void VR_Powerup_Glow (int xFinished)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Powerup_Glow, 3);
	const Ent self = game::self ();
	float t0;
	// if(self.xFinished > time)
	if (QCPP_LOADF(G->self, xFinished) > G->time)
	{
		// self.effects = self.effects | EF_DIMLIGHT;
		self.set (&qfields::effects, (float)((int)self->effects | (int)G->FL_CLIENT_));
		// };
		return;
	}
	// self.effects = self.effects - (self.effects & EF_DIMLIGHT);
	t0 = self->effects - (float)((int)self->effects & (int)G->FL_CLIENT_);
	self.set (&qfields::effects, t0);
	// };
}

// client.qc:2290
void CheckPowerups ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::CheckPowerups, 3);
	const Ent self = game::self ();
	float t0;
	// if(self.health <= 0)
	if (self->health <= 0.0f)
	{
		// return;
		return;
	}
	// DW_PowerupFrame(); // Dwell's Haste, Berserk, Wetsuit (dw_items.qc)
	qc::DW_PowerupFrame();
	// if(self.invisible_finished)
	if (self->invisible_finished != 0.0f)
	{
		// if(self.invisible_sound < time)
		if (self->invisible_sound < G->time)
		{
			// sound(self, CHAN_AUTO, "items/inv3.wav", 0.5, ATTN_IDLE);
			qc::sound(G->self.ofs (), G->cVR_OffHand, QSTR(54013, "items/inv3.wav"), 0.5f, G->VR_ATT_DAGGER_);
			// self.invisible_sound = time + ((random() * 3) + 1);
			t0 = qbi::random() * 3.0f;
			self.set (&qfields::invisible_sound, G->time + (t0 + 1.0f));
		}
		// VR_Powerup_Warn(invisible_finished, invisible_time, "Ring of Shadows magic is fading\n", "items/inv2.wav");
		qc::VR_Powerup_Warn(fld::invisible_finished, fld::invisible_time, QSTR(56577, "Ring of Shadows magic is fading\n"), QSTR(54012, "items/inv2.wav"));
		// VR_Powerup_Expire(invisible_finished, invisible_time, IID_INVISIBILITY);
		qc::VR_Powerup_Expire(fld::invisible_finished, fld::invisible_time, G->AID_PLASMA_);
		// self.frame = 0;
		self.set (&qfields::frame, 0.0f);
		// self.modelindex = modelindex_eyes;
		self.set (&qfields::modelindex, G->modelindex_eyes);
		// else
		// self.modelindex = modelindex_player;    // don't use eyes
	}
	else
	{
		self.set (&qfields::modelindex, G->modelindex_player);
		// if(self.invincible_finished)
	}
	if (self->invincible_finished != 0.0f)
	{
		// VR_Powerup_Warn(invincible_finished, invincible_time, "Protection is almost burned out\n", "items/protect2.wav");
		qc::VR_Powerup_Warn(fld::invincible_finished, fld::invincible_time, QSTR(56578, "Protection is almost burned out\n"), QSTR(54004, "items/protect2.wav"));
		// VR_Powerup_Expire(invincible_finished, invincible_time, IID_INVULNERABILITY);
		qc::VR_Powerup_Expire(fld::invincible_finished, fld::invincible_time, G->FL_CLIENT_);
		// VR_Powerup_Glow(invincible_finished);
		qc::VR_Powerup_Glow(fld::invincible_finished);
	}
	// if(self.super_damage_finished)
	if (self->super_damage_finished != 0.0f)
	{
		// VR_Powerup_Warn(super_damage_finished, super_time, "Quad Damage is wearing off\n", "items/damage2.wav");
		qc::VR_Powerup_Warn(fld::super_damage_finished, fld::super_time, QSTR(56579, "Quad Damage is wearing off\n"), QSTR(54017, "items/damage2.wav"));
		// VR_Powerup_Expire(super_damage_finished, super_time, IID_QUAD);
		qc::VR_Powerup_Expire(fld::super_damage_finished, fld::super_time, G->MOVETYPE_BOUNCE_);
		// VR_Powerup_Glow(super_damage_finished);
		qc::VR_Powerup_Glow(fld::super_damage_finished);
	}
	// if(self.radsuit_finished)
	if (self->radsuit_finished != 0.0f)
	{
		// self.air_finished = time + VR_AirSupply();        // don't drown
		F(OFS_RETURN) = qc::VR_AirSupply();
		self.set (&qfields::air_finished, G->time + F(OFS_RETURN));
		// VR_Powerup_Warn(radsuit_finished, rad_time, "Air supply in Biosuit expiring\n", "items/suit2.wav");
		qc::VR_Powerup_Warn(fld::radsuit_finished, fld::rad_time, QSTR(56580, "Air supply in Biosuit expiring\n"), QSTR(54008, "items/suit2.wav"));
		// VR_Powerup_Expire(radsuit_finished, rad_time, IID_SUIT);
		qc::VR_Powerup_Expire(fld::radsuit_finished, fld::rad_time, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	}
	// if(self.lavasuit_finished)
	if (self->lavasuit_finished != 0.0f)
	{
		// self.air_finished = time + VR_AirSupply();        // don't drown
		F(OFS_RETURN) = qc::VR_AirSupply();
		self.set (&qfields::air_finished, G->time + F(OFS_RETURN));
		// VR_Powerup_Warn(lavasuit_finished, lavasuit_time, "$mg3_qc_lavasuit_wearing_out", "items/suit2.wav");
		qc::VR_Powerup_Warn(fld::lavasuit_finished, fld::lavasuit_time, QSTR(56581, "$mg3_qc_lavasuit_wearing_out"), QSTR(54008, "items/suit2.wav"));
		// if(self.lavasuit_finished < time)
		if (self->lavasuit_finished < G->time)
		{
			// if(self.radsuit_finished < time) VR_ItemUtil_EntDelItem(self, IID_SUIT);
			if (self->radsuit_finished < G->time)
			{
				qc::VR_ItemUtil_EntDelItem(G->self.ofs (), G->QVR_HS_RIGHT_UPPER_HOLSTER_);
			}
			// self.lavasuit_time = 0;
			self.set (&qfields::lavasuit_time, 0.0f);
			// self.lavasuit_finished = 0;
			self.set (&qfields::lavasuit_finished, 0.0f);
		}
		// if(self.wetsuit_finished)
	}
	if (self->wetsuit_finished != 0.0f)
	{
		// self.air_finished = time + VR_AirSupply();        // don't drown
		F(OFS_RETURN) = qc::VR_AirSupply();
		self.set (&qfields::air_finished, G->time + F(OFS_RETURN));
		// VR_Powerup_Warn(wetsuit_finished, wetsuit_time, "Air supply in Wetsuit is running out\n", "items/suit2.wav");
		qc::VR_Powerup_Warn(fld::wetsuit_finished, fld::wetsuit_time, QSTR(56582, "Air supply in Wetsuit is running out\n"), QSTR(54008, "items/suit2.wav"));
		// VR_Powerup_Expire(wetsuit_finished, wetsuit_time, IID_WETSUIT);
		qc::VR_Powerup_Expire(fld::wetsuit_finished, fld::wetsuit_time, G->IID_WETSUIT_);
	}
	// if(self.empathy_finished)
	if (self->empathy_finished != 0.0f)
	{
		// VR_Powerup_Warn(empathy_finished, empathy_time, "Empathy Shields are running out\n", "items/suit2.wav");
		qc::VR_Powerup_Warn(fld::empathy_finished, fld::empathy_time, QSTR(56583, "Empathy Shields are running out\n"), QSTR(54008, "items/suit2.wav"));
		// VR_Powerup_Expire(empathy_finished, empathy_time, IID_EMPATHY_SHIELDS);
		qc::VR_Powerup_Expire(fld::empathy_finished, fld::empathy_time, G->IID_EMPATHY_SHIELDS_);
		// VR_Powerup_Glow(empathy_finished);
		qc::VR_Powerup_Glow(fld::empathy_finished);
	}
	// if(self.shield_finished)
	if (self->shield_finished != 0.0f)
	{
		// if(self.shield_finished < time + 3)
		if (self->shield_finished < (G->time + 3.0f))
		{
			// if(self.shield_time == 1)
			if (self->shield_time == 1.0f)
			{
				// sprint(self, "Shield failing...\n");
				qc::sprint(G->self.ofs (), QSTR(56584, "Shield failing...\n"));
				// sound(self, CHAN_AUTO, "shield/fadeout.wav", 1, ATTN_NORM);
				qc::sound(G->self.ofs (), G->cVR_OffHand, QSTR(56585, "shield/fadeout.wav"), 1.0f, G->TRUE_);
				// self.shield_time = 0;
				self.set (&qfields::shield_time, 0.0f);
			}
			// if(self.shield_time < time)
			if (self->shield_time < G->time)
			{
				// self.shield_time = time + 1;
				self.set (&qfields::shield_time, G->time + 1.0f);
				// stuffcmd (self, "bf\n");
				qc::stuffcmd(G->self.ofs (), QSTR(53897, "bf\n"));
			}
			// if(self.shield_finished < time)
		}
		if (self->shield_finished < G->time)
		{
			// sprint(self, "Shield Lost.\n");
			qc::sprint(G->self.ofs (), QSTR(56586, "Shield Lost.\n"));
			// self.shield_finished = 0;
			self.set (&qfields::shield_finished, 0.0f);
			// VR_ItemUtil_EntDelItem(self, IID_SHIELD);
			qc::VR_ItemUtil_EntDelItem(G->self.ofs (), G->IID_SHIELD_);
		}
		// if(self.antigrav_finished)
	}
	if (self->antigrav_finished != 0.0f)
	{
		// if(self.antigrav_finished < time + 3)
		if (self->antigrav_finished < (G->time + 3.0f))
		{
			// if(self.antigrav_time == 1)
			if (self->antigrav_time == 1.0f)
			{
				// sprint(self, "Antigrav failing...\n");
				qc::sprint(G->self.ofs (), QSTR(56587, "Antigrav failing...\n"));
				// self.antigrav_time = 0;
				self.set (&qfields::antigrav_time, 0.0f);
				// sound(self, CHAN_AUTO, "belt/fadeout.wav", 1, ATTN_NORM);
				qc::sound(G->self.ofs (), G->cVR_OffHand, QSTR(56588, "belt/fadeout.wav"), 1.0f, G->TRUE_);
			}
			// if(self.antigrav_time < time)
			if (self->antigrav_time < G->time)
			{
				// self.antigrav_time = time + 1;
				self.set (&qfields::antigrav_time, G->time + 1.0f);
				// stuffcmd (self, "bf\n");
				qc::stuffcmd(G->self.ofs (), QSTR(53897, "bf\n"));
			}
			// if(self.antigrav_finished < time)
		}
		if (self->antigrav_finished < G->time)
		{
			// sprint(self, "Antigrav Lost.\n");
			qc::sprint(G->self.ofs (), QSTR(56589, "Antigrav Lost.\n"));
			// self.antigrav_finished = 0;
			self.set (&qfields::antigrav_finished, 0.0f);
			// VR_ItemUtil_EntDelItem(self, IID_ANTIGRAV);
			qc::VR_ItemUtil_EntDelItem(G->self.ofs (), G->IID_ANTIGRAV_);
			// self.gravity = 1.0;
			self.set (&qfields::gravity, 1.0f);
		}
		// };
	}
}

// client.qc:2438
void PlayerPostThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::PlayerPostThink, 2);
	float crushCushion, crushGate, onFloor, ternary, t0, t1, t2;
	// VR_PP_Frame(self); // QVR: the armour's plates follow what is left of it (vr_playerplates.qc; bots too)
	qc::VR_PP_Frame(G->self.ofs ());
	// VR_PD_Frame(self); // QVR: shots and projectiles on your weapons: knocked out? (vr_playerdisarm.qc)
	qc::VR_PD_Frame(G->self.ofs ());
	// VR_PDG_Frame(self); // QVR: another player's weapon grabbed and pulled out of his hand (vr_playerdisarm_grab.qc)
	qc::VR_PDG_Frame(G->self.ofs ());
	// if(BotPostFrame())
	t0 = qc::BotPostFrame() != 0.0f;
	if (QI(t0))
	{
		// return;
		return;
	}
	// MG3_LorePostThink(); // QVR: a trigger_lore's text, gone a while after leaving it (vr_mg3_triggers.qc)
	qc::MG3_LorePostThink();
	// if(self.view_ofs == '0 0 0')
	if (qveq(E(G->self)->view_ofs, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// earthquake_postthink();
		qc::earthquake_postthink();
		// VR_Chainsaw_Silence(); // QVR: its engine's loop stops
		qc::VR_Chainsaw_Silence();
		// return;     // intermission or finale
		return;
	}
	// if(self.wetsuit_finished > time)
	if (E(G->self)->wetsuit_finished > G->time)
	{
		// if(self.waterlevel==2)
		if (E(G->self)->waterlevel == 2.0f)
		{
			// self.velocity = self.velocity * 0.8;
			game::self ().set (&qfields::velocity, E(G->self)->velocity * 0.800000012f);
		}
		// if(self.waterlevel==3)
		if (E(G->self)->waterlevel == 3.0f)
		{
			// self.velocity = self.velocity * 0.66;
			game::self ().set (&qfields::velocity, E(G->self)->velocity * 0.660000026f);
		}
		// earthquake_postthink();
	}
	qc::earthquake_postthink();
	// if(self.deadflag)
	if (E(G->self)->deadflag != 0.0f)
	{
		// VR_Carry_Dead(); // QVR: what the hands carried drops
		qc::VR_Carry_Dead();
		// VR_Chainsaw_Silence(); // QVR: its engine's loop stops
		qc::VR_Chainsaw_Silence();
		// return;
		return;
	}
	// VR_Cheat_AmmoFrame(); // QVR: Debug > Cheats and Recording's Infinite Ammo (vr_cheat_ammo; vr_cheats.qc)
	qc::VR_Cheat_AmmoFrame();
	// if(cutscene_running)
	if (G->cutscene_running != 0.0f)
	{
		// xpackEnding();
		qc::xpackEnding();
	}
	// VR_HandGrabUtil_UpdateState(self);
	qc::VR_HandGrabUtil_UpdateState(G->self.ofs ());
	// VR_Hand_Frame(self); // QVR: the hand slot's check (vr_carry.qc)
	qc::VR_Hand_Frame(G->self.ofs ());
	// PlayerVRMelee();
	qc::PlayerVRMelee();
	// W_WeaponFrameImpl(cVR_MainHand);
	qc::W_WeaponFrameImpl(G->TRUE_);
	// W_WeaponFrameImpl(cVR_OffHand);
	qc::W_WeaponFrameImpl(G->cVR_OffHand);
	// W_Frame();
	qc::W_Frame();
	// VR_Chainsaw_Frame(cVR_MainHand); // QVR: the chainsaws' engines, chains and cords (vr_chainsaw.qc)
	qc::VR_Chainsaw_Frame(G->TRUE_);
	// VR_Chainsaw_Frame(cVR_OffHand);
	qc::VR_Chainsaw_Frame(G->cVR_OffHand);
	// VR_PropFire_With(cVR_MainHand, VR_EnemyGuns_Frame); // QVR: the grunts' burst rifles' bursts (vr_enemyguns.qc), on a gun
	qc::VR_PropFire_With(G->TRUE_, G->VR_EnemyGuns_Frame.num ());
	// VR_PropFire_With(cVR_OffHand, VR_EnemyGuns_Frame);  // stuck in a body that the hand drives too (vr_propfire.qc)
	qc::VR_PropFire_With(G->cVR_OffHand, G->VR_EnemyGuns_Frame.num ());
	// VR_ShotImpacts(); // QVR: projectiles fired from inside what they hit meet it (weapons.qc)
	qc::VR_ShotImpacts();
	// float crushCushion = FALSE;
	crushCushion = 0.0f;
	// float crushGate = max(100, min(cvar_hget(cvarh_vr_ragimpact_crush_speed), cvar_hget(cvarh_vr_ragimpact_stomp_speed)));
	t0 = qbi::cvar_hget(G->cvarh_vr_ragimpact_crush_speed);
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_ragimpact_stomp_speed);
	crushGate = qbi::max_(100.0f, qbi::min_(t0, F(OFS_RETURN)));
	// if((self.jump_flag <= -crushGate) && (self.health > 0) &&
	t1 = 0.0f - crushGate;
	t0 = E(G->self)->jump_flag <= t1;
	if (QI(t0))
	{
		t1 = E(G->self)->health > 0.0f;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// ((self.flags & FL_ONGROUND) || (self.velocity_z > (self.jump_flag * 0.5))))
		t1 = (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
		t2 = t1 != 0.0f;
		if (!QI(t2))
		{
			t2 = E(G->self)->velocity.z > (E(G->self)->jump_flag * 0.5f);
		}
		t1 = t1 || t2;
	}
	if (t0 && t1)
	{
		// float onFloor = (self.flags & FL_ONGROUND) ? TRUE : FALSE;
		if ((float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			ternary = G->TRUE_;
		}
		else
		{
			ternary = G->cVR_OffHand;
		}
		onFloor = ternary;
		// if(VR_RagImpact_Crush(self, -self.jump_flag, onFloor))
		t0 = qc::VR_RagImpact_Crush(G->self.ofs (), 0.0f - E(G->self)->jump_flag, onFloor) != 0.0f;
		if (QI(t0))
		{
			// crushCushion = cvar_hget(cvarh_vr_ragimpact_crush_cushion) != 0;
			crushCushion = qbi::cvar_hget(G->cvarh_vr_ragimpact_crush_cushion) != 0.0f;
		}
		// if(self.jump_flag < 0 && (self.flags & FL_ONGROUND) && self.health > 0)
	}
	t0 = E(G->self)->jump_flag < 0.0f;
	if (QI(t0))
	{
		t1 = (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = E(G->self)->health > 0.0f;
	}
	if (t0 && t1)
	{
		// VR_SmallGib_Stomp(self, -self.jump_flag);
		qc::VR_SmallGib_Stomp(G->self.ofs (), 0.0f - E(G->self)->jump_flag);
	}
	// if(AD_PlayerLanded()) {} // AD support: AD's fall rules in an AD map (vr_ad_bridge.qc)
	t0 = qc::AD_PlayerLanded() != 0.0f;
	if (QI(t0))
	{
		// else if((self.jump_flag < -300) && (self.flags & FL_ONGROUND) && (self.health > 0))
	}
	else
	{
		t0 = E(G->self)->jump_flag < -300.0f;
		if (QI(t0))
		{
			t1 = (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = E(G->self)->health > 0.0f;
		}
		if (t0 && t1)
		{
			// if(self.watertype == CONTENT_WATER)
			if (E(G->self)->watertype == G->CONTENT_WATER_)
			{
				// sound(self, CHAN_BODY, "player/h2ojump.wav", 1, ATTN_NORM);
				qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(56590, "player/h2ojump.wav"), 1.0f, G->TRUE_);
				// else if(self.jump_flag < -650 && !crushCushion)
			}
			else
			{
				t1 = !crushCushion;
				if ((E(G->self)->jump_flag < -650.0f) && t1)
				{
					// T_Damage(self, world, world, 5);
					qc::T_Damage(G->self.ofs (), G->world.ofs (), G->world.ofs (), 5.0f);
					// sound(self, CHAN_VOICE, "player/land2.wav", 1, ATTN_NORM);
					qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(56591, "player/land2.wav"), 1.0f, G->TRUE_);
					// self.deathtype = "falling";
					game::self ().set (&qfields::deathtype, game::Str (QSTR(56575, "falling")));
					// else
					// sound(self, CHAN_VOICE, "player/land.wav", 1, ATTN_NORM);
				}
				else
				{
					qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(53912, "player/land.wav"), 1.0f, G->TRUE_);
					// if(self.watertype != CONTENT_WATER && time - self.stl_climb_time > 0.5) // QVR: a hard landing's thud is heard (vr_stealth.qc)
				}
			}
			if (E(G->self)->watertype != G->CONTENT_WATER_ && (G->time - E(G->self)->stl_climb_time) > 0.5f)
			{
				// VR_Stealth_Noise(self.origin, min(500, -self.jump_flag * 0.6), self, STL_N_STEP);
				F(OFS_RETURN) = qbi::min_(500.0f, (0.0f - E(G->self)->jump_flag) * 0.600000024f);
				qc::VR_Stealth_Noise(E(G->self)->origin, F(OFS_RETURN), G->self.ofs (), G->TRUE_);
			}
			// self.jump_flag = 0;
			game::self ().set (&qfields::jump_flag, 0.0f);
		}
		// if((self.flags & FL_ONGROUND) && self.jump_flag < 0) // QVR: a soft landing counted once (the crush's gate, above)
	}
	t0 = (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->self)->jump_flag < 0.0f;
	}
	if (t0 && t1)
	{
		// self.jump_flag = 0;
		game::self ().set (&qfields::jump_flag, 0.0f);
	}
	// if(!(self.flags & FL_ONGROUND))
	if (!QI((float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_)))
	{
		// self.jump_flag = self.velocity_z;
		game::self ().set (&qfields::jump_flag, E(G->self)->velocity.z);
	}
	// CheckPowerups();
	qc::CheckPowerups();
	// WeaponInst_OwnedSync(self, TRUE); // his weapons as the variants he owns (every path does it: one missed, counted)
	qc::WeaponInst_OwnedSync(G->self.ofs (), G->TRUE_);
	// VR_Attach_Frame(self); // an attachment brought to a gun snaps on; one pulled off (vr_attach.qc)
	qc::VR_Attach_Frame(G->self.ofs ());
	// AD_PlayerPostThink(); // AD support: AD's first frame, spawn targets and debuffs in an AD map (vr_ad_bridge.qc)
	qc::AD_PlayerPostThink();
	// VR_RN_PlayerFrame(); // the ruleset's one megahealth rot a player (Copper's: vr_rules_numbers.qc)
	qc::VR_RN_PlayerFrame();
	// VR_Grapple_GunFrames(); // QVR: a grappling gun whose hook is out drawn empty (vr_grapple.qc)
	qc::VR_Grapple_GunFrames();
	// VR_Stealth_PlayerFrame(); // QVR: his running heard, his touch felt, how lit he is (vr_stealth.qc)
	qc::VR_Stealth_PlayerFrame();
	// };
}

// client.qc:2567
void ClientConnect ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ClientConnect, 1);
	// ClientInRankings();
	qc::ClientInRankings();
	// bprint(self.netname);
	QBUILTIN(qb::bprint, E(G->self)->netname.bits ());
	// bprint(" entered the game\n");
	QBUILTIN(qb::bprint, QSTR(56592, " entered the game\n"));
	// self.suicide_count = 0;
	game::self ().set (&qfields::suicide_count, 0.0f);
	// self.ctf_killed = 0;
	game::self ().set (&qfields::ctf_killed, 0.0f);
	// SetMOTD();
	qc::SetMOTD();
	// if(parm14 < 0 && teamplay > 0)
	if ((G->parm14 < 0.0f) && (G->teamplay > 0.0f))
	{
		// if(cvar_hget(cvarh_gamecfg) & GAMECFG_USE_COLOR)
		if ((float)((int)qbi::cvar_hget(G->cvarh_gamecfg) & (int)G->FL_CLIENT_) != 0.0f)
		{
			// self.steam = self.team; // accept joining players color if legal
			game::self ().set (&qfields::steam, E(G->self)->team);
			// else
			// self.steam = -50; // always reassign
		}
		else
		{
			game::self ().set (&qfields::steam, -50.0f);
			// TeamCheckLock();
		}
		qc::TeamCheckLock();
	}
	// if(intermission_running)
	if (G->intermission_running != 0.0f)
	{
		// ExitIntermission();
		qc::ExitIntermission();
	}
	// };
}

// client.qc:2611
void ClientDisconnect ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ClientDisconnect, 1);
	const Ent self = game::self ();
	float t0;
	// ClientDisconnected();
	qc::ClientDisconnected();
	// if(gameover)
	if (G->gameover != 0.0f)
	{
		// return;
		return;
	}
	// if(MGH_Active()) self.health = 0;
	t0 = qc::MGH_Active() != 0.0f;
	if (QI(t0))
	{
		self.set (&qfields::health, 0.0f);
	}
	// VR_Carry_Dead();
	qc::VR_Carry_Dead();
	// bprint(self.netname);
	QBUILTIN(qb::bprint, self->netname.bits ());
	// bprint(" left the game with ");
	QBUILTIN(qb::bprint, QSTR(56593, " left the game with "));
	// bprint(ftos(self.frags));
	QBUILTIN(qb::bprint, QBUILTINF(qb::ftos, self->frags));
	// bprint(" frags\n");
	QBUILTIN(qb::bprint, QSTR(56594, " frags\n"));
	// sound(self, CHAN_BODY, "player/tornoff2.wav", 1, ATTN_NONE);
	qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(55763, "player/tornoff2.wav"), 1.0f, G->cVR_OffHand);
	// set_suicide_frame();
	qc::set_suicide_frame();
	// };
}

// client.qc:2720
void ClientObituary (int targ, int attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ClientObituary, 3);
	float rnum, sec, i, m, t, t1, t2;
	int t3 = I(80717); // (read before written on a path: the VM's slot)
	int deathstring, deathstring2, ow_a2, ow_b2, ternary, ternary_77512, ternary_77513, wname, ternary_77515, ternary_77517, ternary_77518, ternary_77519, t0;
	glm::vec3 v0, v1;
	// string deathstring = "";
	deathstring = QSTR(53425, "");
	// string deathstring2 = "";
	deathstring2 = QSTR(53425, "");
	// rnum = random();
	rnum = qbi::random();
	// if(targ.classname == "player")
	if (QCPP_SEQ(E(targ)->classname, QSTR(53483, "player")))
	{
		// TeamResetCarrier(targ);
		qc::TeamResetCarrier(targ);
		// if(attacker.classname == "teledeath")
		if (QCPP_SEQ(E(attacker)->classname, QSTR(56628, "teledeath")))
		{
			// bprint(targ.netname);
			QBUILTIN(qb::bprint, E(targ)->netname.bits ());
			// bprint(" was telefragged by ");
			QBUILTIN(qb::bprint, QSTR(56629, " was telefragged by "));
			// bprint(attacker.owner.netname);
			QBUILTIN(qb::bprint, E(E(attacker)->owner)->netname.bits ());
			// bprint("\n");
			QBUILTIN(qb::bprint, QSTR(53510, "\n"));
			// attacker.owner.frags = attacker.owner.frags + 1;
			Ent (E(attacker)->owner).set (&qfields::frags, E(E(attacker)->owner)->frags + 1.0f);
			// return;
			return;
		}
		// if(attacker.classname == "teledeath2")
		if (QCPP_SEQ(E(attacker)->classname, QSTR(56630, "teledeath2")))
		{
			// bprint("Satan's power deflects ");
			QBUILTIN(qb::bprint, QSTR(56631, "Satan's power deflects "));
			// bprint(targ.netname);
			QBUILTIN(qb::bprint, E(targ)->netname.bits ());
			// bprint("'s telefrag\n");
			QBUILTIN(qb::bprint, QSTR(56632, "'s telefrag\n"));
			// targ.frags = targ.frags - 1;
			Ent (targ).set (&qfields::frags, E(targ)->frags - 1.0f);
			// return;
			return;
		}
		// if(attacker.classname == "player")
		if (QCPP_SEQ(E(attacker)->classname, QSTR(53483, "player")))
		{
			// if(targ == attacker)
			if (targ == attacker)
			{
				// attacker.frags = attacker.frags - 1;
				t3 = QCPP_ADDRESS(attacker, fld::frags, 182973);
				QCPP_STOREP(t3, QI(E(attacker)->frags - 1.0f));
				// bprint(targ.netname);
				QBUILTIN(qb::bprint, E(targ)->netname.bits ());
				// if(targ.weapon == WID_LIGHTNING && targ.waterlevel > 1)
				t0 = QI(E(targ)->weapon == 11.0f);
				if (t0)
				{
					t3 = QI(E(targ)->waterlevel > 1.0f);
				}
				if (QF(t0) && QF(t3))
				{
					// bprint(" discharges into the water.\n");
					QBUILTIN(qb::bprint, QSTR(56633, " discharges into the water.\n"));
					// return;
					return;
				}
				// if(targ.weapon == WID_GRENADE_LAUNCHER)
				if (E(targ)->weapon == 8.0f)
				{
					// bprint(" tries to put the pin back in\n");
					QBUILTIN(qb::bprint, QSTR(56634, " tries to put the pin back in\n"));
					// return;
					return;
				}
				// else if(teamplay && (targ.team != targ.steam))
				t0 = QI(G->teamplay != 0.0f);
				if (t0)
				{
					t0 = QI(E(targ)->team != E(targ)->steam);
				}
				if (G->teamplay && QF(t0))
				{
					// if(cvar_hget(cvarh_gamecfg) & GAMECFG_ALLOW_CHG)
					if ((float)((int)qbi::cvar_hget(G->cvarh_gamecfg) & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
					{
						// bprint(" changed teams\n");
						QBUILTIN(qb::bprint, QSTR(56635, " changed teams\n"));
						// else
						goto s183018;
					}
					// bprint(" tried to change teams\n");
					QBUILTIN(qb::bprint, QSTR(56636, " tried to change teams\n"));
					// return;
					return;
				}
				// else if(rnum > 0.4)
				if (rnum > 0.400000006f)
				{
					// bprint(" becomes bored with life\n");
					QBUILTIN(qb::bprint, QSTR(56637, " becomes bored with life\n"));
					// return;
					return;
				}
				// bprint(" checks if his weapon is loaded\n");
				QBUILTIN(qb::bprint, QSTR(56638, " checks if his weapon is loaded\n"));
				// return;
s183018:
				return;
			}
			// else if((teamplay == 2) && (targ.team > 0)&&(targ.team == attacker.team))
			t0 = QI(G->teamplay == 2.0f);
			if (t0)
			{
				t3 = QI(E(targ)->team > 0.0f);
			}
			t0 = QI(QF(t0) && QF(t3));
			if (t0)
			{
				t3 = QI(E(targ)->team == E(attacker)->team);
			}
			if (QF(t0) && QF(t3))
			{
				// if(rnum < 0.25)
				if (rnum < 0.25f)
				{
					// deathstring = " mows down a teammate\n";
					deathstring = QSTR(56639, " mows down a teammate\n");
					// else if(rnum < 0.50)
				}
				else if (rnum < 0.5f)
				{
					// deathstring = " checks his glasses\n";
					deathstring = QSTR(56640, " checks his glasses\n");
					// else if(rnum < 0.75)
				}
				else if (rnum < 0.75f)
				{
					// deathstring = " gets a frag for the other team\n";
					deathstring = QSTR(56641, " gets a frag for the other team\n");
					// else
					// deathstring = " loses another friend\n";
				}
				else
				{
					deathstring = QSTR(56642, " loses another friend\n");
					// bprint(attacker.netname);
				}
				QBUILTIN(qb::bprint, E(attacker)->netname.bits ());
				// bprint(deathstring);
				QBUILTIN(qb::bprint, deathstring);
				// attacker.frags = attacker.frags - 1;
				Ent (attacker).set (&qfields::frags, E(attacker)->frags - 1.0f);
				// return;
				return;
			}
			// if(teamplay == TEAM_DMATCH_TAG)
			if (G->teamplay == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
			{
				// dmatch_score (targ, attacker);
				qc::dmatch_score(targ, attacker);
				// else
				// attacker.frags = attacker.frags + 1;
			}
			else
			{
				Ent (attacker).set (&qfields::frags, E(attacker)->frags + 1.0f);
				// TeamAssists(targ, attacker);
				qc::TeamAssists(targ, attacker);
				// if(empathyused == 1)
			}
			if (G->empathyused == 1.0f)
			{
				// bprint(targ.netname);
				QBUILTIN(qb::bprint, E(targ)->netname.bits ());
				// if(random()<0.5)
				t0 = QI(qbi::random() < 0.5f);
				if (t0)
				{
					// bprint(" shares ");
					QBUILTIN(qb::bprint, QSTR(56643, " shares "));
					// else
					// bprint(" feels ");
				}
				else
				{
					QBUILTIN(qb::bprint, QSTR(56644, " feels "));
					// bprint(attacker.netname);
				}
				QBUILTIN(qb::bprint, E(attacker)->netname.bits ());
				// bprint("'s pain\n");
				QBUILTIN(qb::bprint, QSTR(56645, "'s pain\n"));
				// return;
				return;
			}
			// if(targ.dmg_inflictor.classname == "proximity_grenade")
			if (QCPP_SEQ(E(E(targ)->dmg_inflictor)->classname, QSTR(54665, "proximity_grenade")))
			{
				// bprint(targ.netname);
				QBUILTIN(qb::bprint, E(targ)->netname.bits ());
				// if(random()<0.5)
				t0 = QI(qbi::random() < 0.5f);
				if (t0)
				{
					// bprint(" got too friendly with ");
					QBUILTIN(qb::bprint, QSTR(56646, " got too friendly with "));
					// else
					// bprint(" did the rhumba with ");
				}
				else
				{
					QBUILTIN(qb::bprint, QSTR(56647, " did the rhumba with "));
					// bprint(attacker.netname);
				}
				QBUILTIN(qb::bprint, E(attacker)->netname.bits ());
				// bprint("'s bomb\n");
				QBUILTIN(qb::bprint, QSTR(56648, "'s bomb\n"));
				// return;
				return;
			}
			// rnum = attacker.weapon;
			rnum = E(attacker)->weapon;
			// float sec = attacker.weaponflags & QVR_WPNFLAG_USE_SECONDARY_AMMO;
			sec = (float)((int)E(attacker)->weaponflags & (int)G->TRUE_);
			// for(float i = 0; i < VR_OBIT_WEAPONS_N; i++)
			i = 0.0f;
			for (;;)
			{
				frame.loop (2);
				if (!(i < 12.0f)) break;
				// vr_obit_weapon ow = VR_OBIT_WEAPONS[i];
				t0 = QI(i * 5.0f);
				v1.x = (qc::ArrayGet_VR_OBIT_WEAPONS(QF(t0)), F(OFS_RETURN));
				v1.y = (qc::ArrayGet_VR_OBIT_WEAPONS(QF(t0) + 1.0f), F(OFS_RETURN));
				v1.z = (qc::ArrayGet_VR_OBIT_WEAPONS(QF(t0) + 2.0f), F(OFS_RETURN));
				t1 = (qc::ArrayGet_VR_OBIT_WEAPONS(QF(t0) + 3.0f), F(OFS_RETURN));
				t2 = (qc::ArrayGet_VR_OBIT_WEAPONS(QF(t0) + 4.0f), F(OFS_RETURN));
				v0 = v1;
				ow_a2 = QI(t1);
				ow_b2 = QI(t2);
				// if(ow.wid == rnum)
				if (v0.x == rnum)
				{
					// deathstring = (sec && ow.a2 != "") ? ow.a2 : ow.a;
					if (sec && QCPP_SNE(ow_a2, QSTR(53425, "")))
					{
						ternary = ow_a2;
					}
					else
					{
						ternary = QI(v0.y);
					}
					deathstring = ternary;
					// deathstring2 = (sec && ow.a2 != "") ? ow.b2 : ow.b;
					if (sec && QCPP_SNE(ow_a2, QSTR(53425, "")))
					{
						ternary_77512 = ow_b2;
					}
					else
					{
						ternary_77512 = QI(v0.z);
					}
					deathstring2 = ternary_77512;
					// break;
					break;
				}
				// }
				i = i + 1.0f;
			}
			// if((rnum == WID_GRENADE_LAUNCHER || rnum == WID_ROCKET_LAUNCHER) && targ.health < -40)
			t3 = QI(rnum == 10.0f);
			t0 = QI((rnum == 8.0f) || QF(t3));
			if (t0)
			{
				t3 = QI(E(targ)->health < -40.0f);
			}
			if (QF(t0) && QF(t3))
			{
				// deathstring = " was gibbed by ";
				deathstring = QSTR(56650, " was gibbed by ");
				// deathstring2 = rnum == WID_GRENADE_LAUNCHER ? "'s grenade\n" : "'s rocket\n";
				if (rnum == 8.0f)
				{
					ternary_77513 = QSTR(56651, "'s grenade\n");
				}
				else
				{
					ternary_77513 = QSTR(56625, "'s rocket\n");
				}
				deathstring2 = ternary_77513;
				// else if(rnum == WID_LIGHTNING && !sec && attacker.waterlevel > 1)
			}
			else
			{
				t3 = QI(!sec);
				t0 = QI((rnum == 11.0f) && QF(t3));
				if (t0)
				{
					t3 = QI(E(attacker)->waterlevel > 1.0f);
				}
				if (QF(t0) && QF(t3))
				{
					// deathstring2 = "'s discharge\n";
					deathstring2 = QSTR(56652, "'s discharge\n");
					// else if(rnum == WID_LASER_CANNON && random() >= 0.5) //MED
				}
				else
				{
					t0 = QI(rnum == 12.0f);
					if (t0)
					{
						t3 = QI(qbi::random() >= 0.5f);
					}
					if (QF(t0) && QF(t3))
					{
						// deathstring = " was radiated by ";
						deathstring = QSTR(56653, " was radiated by ");
					}
					// if(deathstring == "") // QVR: a weapon not in VR_OBIT_WEAPONS
				}
			}
			if (QCPP_SEQ(deathstring, QSTR(53425, "")))
			{
				// bprint(targ.netname);
				QBUILTIN(qb::bprint, E(targ)->netname.bits ());
				// bprint(" was killed by ");
				QBUILTIN(qb::bprint, QSTR(56654, " was killed by "));
				// bprint(attacker.netname);
				QBUILTIN(qb::bprint, E(attacker)->netname.bits ());
				// float modelindex_eyes, modelindex_player;
				// string wname = VR_WROW_OK(rnum) ? WeaponNameOf(rnum, attacker.weaponflags) : "";
				if ((rnum >= 0.0f) && (rnum <= 31.0f))
				{
					t0 = QI(QF(qc::WeaponNameOf(rnum, E(attacker)->weaponflags)));
					ternary_77515 = t0;
				}
				else
				{
					ternary_77515 = QSTR(53425, "");
				}
				wname = ternary_77515;
				// if(wname != "")
				if (QI(QCPP_SNE(wname, QSTR(53425, ""))))
				{
					// bprint("'s ");
					QBUILTIN(qb::bprint, QSTR(56655, "'s "));
					// bprint(wname);
					QBUILTIN(qb::bprint, wname);
				}
				// bprint("\n");
				QBUILTIN(qb::bprint, QSTR(53510, "\n"));
				// return;
				return;
			}
			// bprint(targ.netname);
			QBUILTIN(qb::bprint, E(targ)->netname.bits ());
			// bprint(deathstring);
			QBUILTIN(qb::bprint, deathstring);
			// bprint(attacker.netname);
			QBUILTIN(qb::bprint, E(attacker)->netname.bits ());
			// bprint(deathstring2);
			QBUILTIN(qb::bprint, deathstring2);
			// return;
			return;
		}
		// targ.frags = targ.frags - 1;        // killed self
		Ent (targ).set (&qfields::frags, E(targ)->frags - 1.0f);
		// rnum = targ.watertype;
		rnum = E(targ)->watertype;
		// bprint(targ.netname);
		QBUILTIN(qb::bprint, E(targ)->netname.bits ());
		// if(attacker.deathtype != NULLSTR)
		if (QI(QCPP_SNE(E(attacker)->deathtype, I(616))))
		{
			// bprint(" ");
			QBUILTIN(qb::bprint, QSTR(53739, " "));
			// bprint(attacker.deathtype);
			QBUILTIN(qb::bprint, E(attacker)->deathtype.bits ());
			// bprint("\n");
			QBUILTIN(qb::bprint, QSTR(53510, "\n"));
			// return;
			return;
		}
		// if(attacker.flags & FL_MONSTER)
		if ((float)((int)E(attacker)->flags & (int)G->FL_MONSTER_) != 0.0f)
		{
			// for(float m = 0; m < VR_OBIT_MONSTERS_N; m += 2)
			m = 0.0f;
			for (;;)
			{
				frame.loop (2);
				if (!(m < 48.0f)) break;
				// if(attacker.classname == VR_OBIT_MONSTERS[m])
				t0 = E(attacker)->classname.id ();
				t0 = QI(QCPP_SEQ(t0, (qc::ArrayGet_VR_OBIT_MONSTERS(m), I(OFS_RETURN))));
				if (t0)
				{
					// bprint(VR_OBIT_MONSTERS[m + 1]);
					QBUILTIN(qb::bprint, (qc::ArrayGet_VR_OBIT_MONSTERS(m + 1.0f), F(OFS_RETURN)));
				}
				// }
				m = m + 2.0f;
			}
			// if(attacker.classname == "monster_dog")
			if (QCPP_SEQ(E(attacker)->classname, QSTR(53519, "monster_dog")))
			{
				// bprint(attacker.vr_mg3_mon ? " was blown up by a demo dog\n" : " was mauled by a Rottweiler\n"); // (QVR: MG3's demo dog)
				if (E(attacker)->vr_mg3_mon != 0.0f)
				{
					ternary_77517 = QSTR(56657, " was blown up by a demo dog\n");
				}
				else
				{
					ternary_77517 = QSTR(56658, " was mauled by a Rottweiler\n");
				}
				QBUILTIN(qb::bprint, ternary_77517);
			}
			// if(attacker.classname == "monster_ogre")
			if (QCPP_SEQ(E(attacker)->classname, QSTR(53624, "monster_ogre")))
			{
				// bprint(attacker.vr_mg3_mon ? " rode a rocket to hell\n" : " was destroyed by an Ogre\n"); // (QVR: MG3's rocket ogre)
				if (E(attacker)->vr_mg3_mon != 0.0f)
				{
					ternary_77518 = QSTR(56659, " rode a rocket to hell\n");
				}
				else
				{
					ternary_77518 = QSTR(56660, " was destroyed by an Ogre\n");
				}
				QBUILTIN(qb::bprint, ternary_77518);
			}
			// if(attacker.classname == "monster_oldone" || MG3_Shub_Is(attacker) || MG3_Shub_IsChild(attacker)) // (QVR: MG3's and her eyes)
			t0 = QI(QCPP_SEQ(E(attacker)->classname, QSTR(53858, "monster_oldone")));
			if (!t0)
			{
				F(OFS_RETURN) = qc::MG3_Shub_Is(attacker);
			}
			t0 = QI(QF(t0) || F(OFS_RETURN));
			if (!t0)
			{
				F(OFS_RETURN) = qc::MG3_Shub_IsChild(attacker);
			}
			if (QF(t0) || F(OFS_RETURN))
			{
				// bprint(" became one with Shub-Niggurath\n");
				QBUILTIN(qb::bprint, QSTR(56661, " became one with Shub-Niggurath\n"));
			}
			// if(attacker.classname == "monster_shalrath")
			if (QCPP_SEQ(E(attacker)->classname, QSTR(53653, "monster_shalrath")))
			{
				// bprint(attacker.vr_eshove_striking ? " was swatted by a Vore\n" : " was exploded by a Vore\n"); // (QVR: its shove)
				if (E(attacker)->vr_eshove_striking != 0.0f)
				{
					ternary_77519 = QSTR(56662, " was swatted by a Vore\n");
				}
				else
				{
					ternary_77519 = QSTR(56663, " was exploded by a Vore\n");
				}
				QBUILTIN(qb::bprint, ternary_77519);
			}
			// if(attacker.classname == "monster_tarbaby")
			if (QCPP_SEQ(E(attacker)->classname, QSTR(53521, "monster_tarbaby")))
			{
				// if(attacker.mg3_slimekin)
				if (E(attacker)->mg3_slimekin != 0.0f)
				{
					// bprint(" was slimed\n"); // (Dawn of the Machine's slime: $mg3_qc_obit_slime)
					QBUILTIN(qb::bprint, QSTR(56664, " was slimed\n"));
					// else
					// bprint(" was slimed by a Spawn\n");
				}
				else
				{
					QBUILTIN(qb::bprint, QSTR(56665, " was slimed by a Spawn\n"));
					// if(attacker.classname == "monster_lava_man") // ROGUE
				}
			}
			if (QCPP_SEQ(E(attacker)->classname, QSTR(53859, "monster_lava_man")))
			{
				// if(attacker.mg3_lavaman)
				if (E(attacker)->mg3_lavaman != 0.0f)
				{
					// bprint(" was burned to a crisp\n"); // (Dawn of the Machine's: $mg3_qc_obit_lavaman)
					QBUILTIN(qb::bprint, QSTR(56666, " was burned to a crisp\n"));
					// return;
					return;
				}
				// bprint(" fries in Hephaestus' fury\n");
				QBUILTIN(qb::bprint, QSTR(56667, " fries in Hephaestus' fury\n"));
			}
			// return;
			return;
		}
		// if(attacker.classname == "explo_box")
		if (QCPP_SEQ(E(attacker)->classname, QSTR(55113, "explo_box")))
		{
			// bprint(" blew up\n");
			QBUILTIN(qb::bprint, QSTR(56668, " blew up\n"));
			// return;
			return;
		}
		// if(attacker.solid == SOLID_BSP && attacker != world)
		if ((E(attacker)->solid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) && (attacker != G->world.ofs ()))
		{
			// bprint(" was squished\n");
			QBUILTIN(qb::bprint, QSTR(56669, " was squished\n"));
			// return;
			return;
		}
		// if(targ.deathtype == "falling")
		if (QCPP_SEQ(E(targ)->deathtype, QSTR(56575, "falling")))
		{
			// targ.deathtype = "";
			Ent (targ).set (&qfields::deathtype, game::Str (QSTR(53425, "")));
			// bprint(" fell to his death\n");
			QBUILTIN(qb::bprint, QSTR(56670, " fell to his death\n"));
			// return;
			return;
		}
		// for(float t = 0; t < VR_OBIT_TRAPS_N; t += 2)
		t = 0.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(t < 18.0f)) break;
			// if(attacker.classname == VR_OBIT_TRAPS[t])
			t0 = E(attacker)->classname.id ();
			t0 = QI(QCPP_SEQ(t0, (qc::ArrayGet_VR_OBIT_TRAPS(t), I(OFS_RETURN))));
			if (t0)
			{
				// bprint(VR_OBIT_TRAPS[t + 1]);
				QBUILTIN(qb::bprint, (qc::ArrayGet_VR_OBIT_TRAPS(t + 1.0f), F(OFS_RETURN)));
				// return;
				return;
			}
			// }
			t = t + 2.0f;
		}
		// if(attacker.classname == "trigger_deathpit") // HONEY
		if (QCPP_SEQ(E(attacker)->classname, QSTR(56672, "trigger_deathpit")))
		{
			// if(attacker.message != NULLSTR) {
			if (QI(QCPP_SNE(E(attacker)->message, I(616))))
			{
				// bprint(attacker.message);
				QBUILTIN(qb::bprint, E(attacker)->message.bits ());
				// } else {
				// bprint(" fell into a deep and dark crevasse");
			}
			else
			{
				QBUILTIN(qb::bprint, QSTR(56673, " fell into a deep and dark crevasse"));
				// bprint("\n");
			}
			QBUILTIN(qb::bprint, QSTR(53510, "\n"));
			// return;
			return;
		}
		// if(attacker.classname == "Vengeance")
		if (QCPP_SEQ(E(attacker)->classname, QSTR(53700, "Vengeance")))
		{
			// targ.frags = targ.frags + 1;
			Ent (targ).set (&qfields::frags, E(targ)->frags + 1.0f);
			// bprint(" was purged by the Vengeance Sphere\n");
			QBUILTIN(qb::bprint, QSTR(56674, " was purged by the Vengeance Sphere\n"));
			// return;
			return;
		}
		// if(attacker.classname == "power_shield")
		if (QCPP_SEQ(E(attacker)->classname, QSTR(56675, "power_shield")))
		{
			// targ.frags = targ.frags + 1;
			Ent (targ).set (&qfields::frags, E(targ)->frags + 1.0f);
			// attacker.owner.frags = attacker.owner.frags + 1;
			Ent (E(attacker)->owner).set (&qfields::frags, E(E(attacker)->owner)->frags + 1.0f);
			// TeamAssists(targ, attacker.owner);            //PGM
			qc::TeamAssists(targ, QI(E(attacker)->owner.bits ()));
			// deathstring = " was smashed by ";
			deathstring = QSTR(56676, " was smashed by ");
			// deathstring2 = "\n";
			deathstring2 = QSTR(53510, "\n");
			// bprint(deathstring);
			QBUILTIN(qb::bprint, deathstring);
			// bprint(attacker.owner.netname);
			QBUILTIN(qb::bprint, E(E(attacker)->owner)->netname.bits ());
			// bprint(deathstring2);
			QBUILTIN(qb::bprint, deathstring2);
			// return;
			return;
		}
		// rnum = targ.watertype;
		rnum = E(targ)->watertype;
		// if(rnum == -3)
		if (rnum == -3.0f)
		{
			// if(random() < 0.5)
			t0 = QI(qbi::random() < 0.5f);
			if (t0)
			{
				// bprint(" sleeps with the fishes\n");
				QBUILTIN(qb::bprint, QSTR(56677, " sleeps with the fishes\n"));
				// return;
				return;
			}
			// bprint(" sucks it down\n");
			QBUILTIN(qb::bprint, QSTR(56678, " sucks it down\n"));
			// return;
			return;
		}
		// else if(rnum == -4)
		if (rnum == -4.0f)
		{
			// if(random() < 0.5)
			t0 = QI(qbi::random() < 0.5f);
			if (t0)
			{
				// bprint(" gulped a load of slime\n");
				QBUILTIN(qb::bprint, QSTR(56679, " gulped a load of slime\n"));
				// return;
				return;
			}
			// bprint(" can't exist on slime alone\n");
			QBUILTIN(qb::bprint, QSTR(56680, " can't exist on slime alone\n"));
			// return;
			return;
		}
		// else if(rnum == -5)
		if (rnum == -5.0f)
		{
			// if(targ.health < -15)
			if (E(targ)->health < -15.0f)
			{
				// bprint(" burst into flames\n");
				QBUILTIN(qb::bprint, QSTR(56682, " burst into flames\n"));
				// return;
				return;
			}
			// if(random() < 0.5)
			t0 = QI(qbi::random() < 0.5f);
			if (t0)
			{
				// bprint(" turned into hot slag\n");
				QBUILTIN(qb::bprint, QSTR(56683, " turned into hot slag\n"));
				// return;
				return;
			}
			// bprint(" visits the Volcano God\n");
			QBUILTIN(qb::bprint, QSTR(56684, " visits the Volcano God\n"));
			// return;
			return;
		}
		// if(targ.deathtype == "falling")
		if (QCPP_SEQ(E(targ)->deathtype, QSTR(56575, "falling")))
		{
			// targ.deathtype = "";
			Ent (targ).set (&qfields::deathtype, game::Str (QSTR(53425, "")));
			// bprint(" fell to his death\n");
			QBUILTIN(qb::bprint, QSTR(56670, " fell to his death\n"));
			// return;
			return;
		}
		// bprint(" died\n");
		QBUILTIN(qb::bprint, QSTR(56685, " died\n"));
	}
	// };
}

// client.qc:3051
void DoMainHandMeleeImpl (int xSound, int xWpnFn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DoMainHandMeleeImpl, 2);
	float t1 = F(80717); // (read before written on a path: the VM's slot)
	float t0;
	// if(xSound != "" && time >= self.mainhand_melee_attack_finished)
	t0 = QCPP_SNE(xSound, QSTR(53425, ""));
	if (QI(t0))
	{
		t1 = G->time >= E(G->self)->mainhand_melee_attack_finished;
	}
	if (t0 && t1)
	{
		// sound(self, CHAN_WEAPON, xSound, 1, ATTN_NORM);
		qc::sound(G->self.ofs (), G->TRUE_, xSound, 1.0f, G->TRUE_);
	}
	// xWpnFn(cVR_MainHand);
	QCALLD(xWpnFn, G->TRUE_);
	// }
}

// client.qc:3061
float DoMainHandMelee (float xWpnId, int xSound, int xWpnFn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DoMainHandMelee, 3);
	// if(self.weapon == xWpnId)
	if (E(G->self)->weapon == xWpnId)
	{
		// DoMainHandMeleeImpl(xSound, xWpnFn);
		qc::DoMainHandMeleeImpl(xSound, xWpnFn);
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// client.qc:3072
void DoOffHandMeleeImpl (int xSound, int xWpnFn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DoOffHandMeleeImpl, 2);
	float t1 = F(80717); // (read before written on a path: the VM's slot)
	float t0;
	// if(xSound != "" && time >= self.offhand_melee_attack_finished)
	t0 = QCPP_SNE(xSound, QSTR(53425, ""));
	if (QI(t0))
	{
		t1 = G->time >= E(G->self)->offhand_melee_attack_finished;
	}
	if (t0 && t1)
	{
		// sound(self, CHAN_WEAPON2, xSound, 1, ATTN_NORM);
		qc::sound(G->self.ofs (), G->AID_LAVA_NAILS_, xSound, 1.0f, G->TRUE_);
	}
	// xWpnFn(cVR_OffHand);
	QCALLD(xWpnFn, G->cVR_OffHand);
	// }
}

// client.qc:3082
float DoOffHandMelee (float xWpnId, int xSound, int xWpnFn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DoOffHandMelee, 3);
	// if(self.weapon2 == xWpnId)
	if (E(G->self)->weapon2 == xWpnId)
	{
		// DoOffHandMeleeImpl(xSound, xWpnFn);
		qc::DoOffHandMeleeImpl(xSound, xWpnFn);
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// client.qc:3093
void DoXHandMeleeImpl (float xHand, int xSound, int xWpnFn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DoXHandMeleeImpl, 2);
	// if(xHand == cVR_MainHand) { DoMainHandMeleeImpl(xSound, xWpnFn); return; }
	if (xHand == G->TRUE_)
	{
		qc::DoMainHandMeleeImpl(xSound, xWpnFn);
		return;
	}
	// if(xHand == cVR_OffHand)  { DoOffHandMeleeImpl(xSound, xWpnFn); return; }
	if (xHand == G->cVR_OffHand)
	{
		qc::DoOffHandMeleeImpl(xSound, xWpnFn);
		return;
	}
	// bprint("'DoXHandMeleeImpl': Invalid hand '");
	QBUILTIN(qb::bprint, QSTR(56686, "'DoXHandMeleeImpl': Invalid hand '"));
	// bprint(ftos(xHand));
	QBUILTIN(qb::bprint, QBUILTINF(qb::ftos, xHand));
	// bprint("'");
	QBUILTIN(qb::bprint, QSTR(56687, "'"));
	// }
}

// client.qc:3103
float DoXHandMelee (float xHand, float xWpnId, int xSound, int xWpnFn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DoXHandMelee, 2);
	// if(xHand == cVR_MainHand) { return DoMainHandMelee(xWpnId, xSound, xWpnFn); }
	if (xHand == G->TRUE_)
	{
		return qc::DoMainHandMelee(xWpnId, xSound, xWpnFn);
	}
	// if(xHand == cVR_OffHand)  { return DoOffHandMelee(xWpnId, xSound, xWpnFn); }
	if (xHand == G->cVR_OffHand)
	{
		return qc::DoOffHandMelee(xWpnId, xSound, xWpnFn);
	}
	// bprint("'DoXHandMelee': Invalid hand '");
	QBUILTIN(qb::bprint, QSTR(56688, "'DoXHandMelee': Invalid hand '"));
	// bprint(ftos(xHand));
	QBUILTIN(qb::bprint, QBUILTINF(qb::ftos, xHand));
	// bprint("'");
	QBUILTIN(qb::bprint, QSTR(56687, "'"));
	// return FALSE;
	return 0.0f;
}

// client.qc:3123
void VR_Melee_Deal (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_Deal, 2);
	float t9 = F(77512); // (read before written on a path: the VM's slot)
	float t17 = F(77520); // (read before written on a path: the VM's slot)
	float spent, blunt, t0, t4, t5;
	int b;
	// entity b = VR_Blow(xHand);
	b = qc::VR_Blow(xHand);
	// if(VR_Skewer_GoesBy(xHand, b))
	t0 = qc::VR_Skewer_GoesBy(xHand, b) != 0.0f;
	if (QI(t0))
	{
		// return;
		return;
	}
	// VR_Skewer_SwingHit(xHand, b); // (a gib on the blade where it met it)
	qc::VR_Skewer_SwingHit(xHand, b);
	// VR_Embed_Blow(xHand, b, b.mh_c_ent, b.mh_c_pos, b.mh_c_dir, b.mh_speed, b.mh_kind); // (it may stay in: vr_embedhold.qc)
	qc::VR_Embed_Blow(xHand, b, QI(E(b)->mh_c_ent.bits ()), E(b)->mh_c_pos, E(b)->mh_c_dir, E(b)->mh_speed, E(b)->mh_kind);
	// float spent = VRGetMeleeHitSoundPlayed(xHand);    if(spent && b.mh_c_ent != b.mh_hit_ent)
	t5 = E(G->self)->offhand_melee_hit_sound_played * (xHand == G->cVR_OffHand);
	spent = (E(G->self)->melee_hit_sound_played * (xHand != G->cVR_OffHand)) + t5;
	t4 = spent != 0.0f;
	if (QI(t4))
	{
		t5 = E(b)->mh_hit_ent.bits ();
		t4 = E(b)->mh_c_ent.ofs () != QI(t5);
	}
	if (spent && t4)
	{
		// VRSetMeleeHitSoundPlayed(xHand, FALSE);
		qc::VRSetMeleeHitSoundPlayed(xHand, G->cVR_OffHand);
	}
	// if(b.mh_c_ent.vr_gib)
	if (E(E(b)->mh_c_ent)->vr_gib != 0.0f)
	{
		// if(!VR_Skewer_Blow(xHand, b, b.mh_c_ent, b.mh_c_pos, b.mh_c_dir, b.mh_speed, b.mh_kind) &&
		t4 = !qc::VR_Skewer_Blow(xHand, b, QI(E(b)->mh_c_ent.bits ()), E(b)->mh_c_pos, E(b)->mh_c_dir, E(b)->mh_speed, E(b)->mh_kind);
		if (QI(t4))
		{
			// (VR_Blow_Strikable(b.mh_c_ent) || VR_SmallGib_BlowBursts(b.mh_c_ent)))
			t5 = qc::VR_Blow_Strikable(QI(E(b)->mh_c_ent.bits ()));
			if (!(t5 != 0.0f))
			{
				F(OFS_RETURN) = qc::VR_SmallGib_BlowBursts(QI(E(b)->mh_c_ent.bits ()));
			}
			t5 = t5 || F(OFS_RETURN);
		}
		if (t4 && t5)
		{
			// VR_Gib_Blow(xHand, b.mh_c_ent, b.mh_speed, b.mh_c_pos, b.mh_c_dir);
			qc::VR_Gib_Blow(xHand, QI(E(b)->mh_c_ent.bits ()), E(b)->mh_speed, E(b)->mh_c_pos, E(b)->mh_c_dir);
		}
		// else if(VR_Melee_CorpseTarget(b.mh_c_ent))
	}
	else
	{
		t4 = qc::VR_Melee_CorpseTarget(QI(E(b)->mh_c_ent.bits ())) != 0.0f;
		if (QI(t4))
		{
			// float blunt = (b.mh_kind == VR_MKIND_POMMEL) || ((VRGetEntWeapon(self, xHand) == WID_SWORD) &&
			t4 = E(b)->mh_kind == G->VR_ATT_DAGGER_;
			if (!QI(t4))
			{
				t9 = ((E(G->self)->weapon * (xHand != G->cVR_OffHand)) + (E(G->self)->weapon2 * (xHand == G->cVR_OffHand))) == 13.0f;
				if (QI(t9))
				{
					// VR_ADMelee_Blunt(VR_ADMelee_Kind(VRGetEntWeaponFlags(self, xHand))));
					F(OFS_RETURN) = qc::VR_ADMelee_Blunt(qc::VR_ADMelee_Kind((E(G->self)->weaponflags * (xHand != G->cVR_OffHand)) + (E(G->self)->weaponflags2 * (xHand == G->cVR_OffHand))));
				}
				t9 = t9 && F(OFS_RETURN);
			}
			blunt = t4 || t9;
			// VR_Corpse_Struck(xHand, b.mh_c_ent, b.mh_c_pos, b.mh_c_dir, b.mh_speed, blunt);
			qc::VR_Corpse_Struck(xHand, QI(E(b)->mh_c_ent.bits ()), E(b)->mh_c_pos, E(b)->mh_c_dir, E(b)->mh_speed, blunt);
			// VRSetMeleeHitSoundPlayed(xHand, TRUE);
			qc::VRSetMeleeHitSoundPlayed(xHand, G->TRUE_);
			// else
			// VR_Hit_Begin(QVR_HITKIND_MELEE, xHand, '0 0 0', '0 0 0');
		}
		else
		{
			qc::VR_Hit_Begin(G->TRUE_, xHand, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
			// vr_melee_blunt = ((b.mh_kind == VR_MKIND_POMMEL) || // its own sound (VR_Melee_HitSound)
			t4 = E(b)->mh_kind == G->VR_ATT_DAGGER_;
			if (!QI(t4))
			{
				// ((VRGetEntWeapon(self, xHand) == WID_SWORD) && // AD support: a hammer, a mace (vr_ad_guns_defs.qc)
				t17 = ((E(G->self)->weapon * (xHand != G->cVR_OffHand)) + (E(G->self)->weapon2 * (xHand == G->cVR_OffHand))) == 13.0f;
				if (QI(t17))
				{
					// VR_ADMelee_Blunt(VR_ADMelee_Kind(VRGetEntWeaponFlags(self, xHand)))));
					F(OFS_RETURN) = qc::VR_ADMelee_Blunt(qc::VR_ADMelee_Kind((E(G->self)->weaponflags * (xHand != G->cVR_OffHand)) + (E(G->self)->weaponflags2 * (xHand == G->cVR_OffHand))));
				}
				t17 = t17 && F(OFS_RETURN);
			}
			G->vr_melee_blunt = t4 || t17;
			// vr_melee_slap = b.mh_kind == VR_MKIND_SLAP; // a slap's sound, no blood or gore (W_FistMelee, vr_smallgibs.qc)
			G->vr_melee_slap = E(b)->mh_kind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
			// vr_sgib_at = b.mh_c_pos; // where small gibs are torn out (vr_smallgibs.qc)
			G->vr_sgib_at = E(b)->mh_c_pos;
			// vr_melee_blowhand = xHand + 1; // a prop it breaks by the impact rule (T_Damage_VRMelee, VR_Prop_BlowDamage)
			G->vr_melee_blowhand = xHand + 1.0f;
			// if(VR_PoleHeld(xHand))
			t4 = qc::VR_PoleHeld(xHand) != 0.0f;
			if (QI(t4))
			{
				// DoXHandMeleeImpl(xHand, "", VR_PoleMelee);
				qc::DoXHandMeleeImpl(xHand, QSTR(53425, ""), G->VR_PoleMelee.num ());
				// else if(!DoXHandMelee(xHand, WID_FIST, "", W_FistMelee))
			}
			else
			{
				t4 = qc::DoXHandMelee(xHand, 0.0f, QSTR(53425, ""), G->W_FistMelee.num ());
				if (!QI(t4))
				{
					// if(!DoXHandMelee(xHand, WID_AXE, "", W_FireAxe))
					t4 = qc::DoXHandMelee(xHand, 2.0f, QSTR(53425, ""), G->W_FireAxe.num ());
					if (!QI(t4))
					{
						// if(!DoXHandMelee(xHand, WID_MJOLNIR, "", HIP_FireMjolnir))
						t4 = qc::DoXHandMelee(xHand, 3.0f, QSTR(53425, ""), G->HIP_FireMjolnir.num ());
						if (!QI(t4))
						{
							// if(!DoXHandMelee(xHand, WID_SWORD, "", W_SwordMelee))
							t4 = qc::DoXHandMelee(xHand, 13.0f, QSTR(53425, ""), G->W_SwordMelee.num ());
							if (!QI(t4))
							{
								// if(!DoXHandMelee(xHand, WID_CHAINSAW, "", W_ChainsawMelee))
								t4 = qc::DoXHandMelee(xHand, 14.0f, QSTR(53425, ""), G->W_ChainsawMelee.num ());
								if (!QI(t4))
								{
									// if(!DoXHandMelee(xHand, WID_CROWBAR, "", W_CrowbarMelee))
									t4 = qc::DoXHandMelee(xHand, 17.0f, QSTR(53425, ""), G->W_CrowbarMelee.num ());
									if (!QI(t4))
									{
										// if(!DoXHandMelee(xHand, WID_SUPERAXE, "", W_SuperAxeMelee)) // vr_mg3_weapons.qc
										t4 = qc::DoXHandMelee(xHand, 18.0f, QSTR(53425, ""), G->W_SuperAxeMelee.num ());
										if (!QI(t4))
										{
											// DoXHandMeleeImpl(xHand, "", W_GunMelee);
											qc::DoXHandMeleeImpl(xHand, QSTR(53425, ""), G->W_GunMelee.num ());
										}
										// vr_melee_blowhand = 0;
									}
								}
							}
						}
					}
				}
			}
			G->vr_melee_blowhand = 0.0f;
			// vr_melee_blunt = FALSE;
			G->vr_melee_blunt = G->cVR_OffHand;
			// vr_melee_slap = FALSE;
			G->vr_melee_slap = G->cVR_OffHand;
			// vr_sgib_at = '0 0 0';
			G->vr_sgib_at = glm::vec3(0.0f, 0.0f, 0.0f);
			// VR_Hit_End();
			qc::VR_Hit_End();
			// if(VRGetMeleeHitSoundPlayed(xHand))
		}
	}
	if (((E(G->self)->melee_hit_sound_played * (xHand != G->cVR_OffHand)) + (E(G->self)->offhand_melee_hit_sound_played * (xHand == G->cVR_OffHand))) != 0.0f)
	{
		// VR_Melee_Landed(xHand);
		qc::VR_Melee_Landed(xHand);
	}
	// };
}

// client.qc:3197
void VR_Melee_DealAll (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_DealAll, 2);
	float more;
	bool t0;
	// VR_Melee_Deal(xHand);
	qc::VR_Melee_Deal(xHand);
	// for(more = 0; (more < VR_MELEE_MULTI_LIST + 1) && VR_Melee_StrikeMore(xHand); ++more)
	more = 0.0f;
	for (;;)
	{
		frame.loop (2);
		t0 = more < 9.0f;
		if (t0)
		{
			F(OFS_RETURN) = qc::VR_Melee_StrikeMore(xHand);
		}
		if (!(t0 && F(OFS_RETURN))) break;
		// VR_Melee_Deal(xHand);
		qc::VR_Melee_Deal(xHand);
		// }
		more = more + 1.0f;
	}
	// };
}

// client.qc:3208
void PlayerVRMeleeImpl (float xHand, float xInMelee, int xOutMeleeAttackFinished, int xOutInMelee, int)
{
	QCPP_VM ();
	const FnFrame frame (fnum::PlayerVRMeleeImpl, 2);
	float t0;
	bool t1;
	// if(VR_HandLinesKept(self) && (time >= xInMelee || VR_Melee_Multi(VR_Blow(xHand))) && VR_Melee_Strike(xHand))
	t0 = qc::VR_HandLinesKept(G->self.ofs ());
	t1 = t0 != 0.0f;
	if (t1)
	{
		t1 = G->time >= xInMelee || qc::VR_Melee_Multi(QI(QF(qc::VR_Blow(xHand))));
	}
	if ((t0 && t1) && qc::VR_Melee_Strike(xHand))
	{
		// VR_Melee_DealAll(xHand);
		qc::VR_Melee_DealAll(xHand);
		// VR_Embed_BlowsDone(xHand);
		qc::VR_Embed_BlowsDone(xHand);
		// *xOutMeleeAttackFinished = time + 0.1;
		QCPP_STOREP(xOutMeleeAttackFinished, QI(G->time + 0.100000001f));
		// *xOutInMelee = time + 0.02;
		QCPP_STOREP(xOutInMelee, QI(G->time + 0.0199999996f));
	}
	// VR_Embed_WaitFrame(xHand);
	qc::VR_Embed_WaitFrame(xHand);
	// VR_Grenade_CatchCheck(xHand, VR_Blow(xHand)); // an empty hand not striking catches a grenade in flight (vr_grenade.qc)
	I(OFS_RETURN) = qc::VR_Blow(xHand);
	qc::VR_Grenade_CatchCheck(xHand, QI(F(OFS_RETURN)));
	// VR_Deflect(xHand, VR_Blow(xHand)); // batting swings (less than a blow) bat enemy projectiles back
	I(OFS_RETURN) = qc::VR_Blow(xHand);
	qc::VR_Deflect(xHand, QI(F(OFS_RETURN)));
	// }
}

// client.qc:3237
float VR_Headbutt_Reaches (int e, glm::vec3 xHead, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Headbutt_Reaches, 8);
	float t0;
	// return hitmodel_segment(e, xHead, xHead + xDir * 22, 6, HITCLASS_MELEE) >= 0;
	t0 = QBUILTINF(qb::hitmodel_segment, e, xHead, xHead + (xDir * 22.0f), 6.0f, G->VR_ATT_DAGGER_) >= 0.0f;
	return t0;
}

// client.qc:3245
int VR_Headbutt_Target (glm::vec3 xHead, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Headbutt_Target, 2);
	float lc;
	int e;
	// float lc = lagcompbegin(self);
	lc = QBUILTINF(qb::lagcompbegin, G->self);
	// entity e = VR_Headbutt_TargetNow(xHead, xDir);
	e = qc::VR_Headbutt_TargetNow(xHead, xDir);
	// if(lc)
	if (lc != 0.0f)
	{
		// lagcompend();
		QBUILTIN(qb::lagcompend);
	}
	// return e;
	return e;
}

// client.qc:3256
int VR_Headbutt_TargetNow (glm::vec3 xHead, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Headbutt_TargetNow, 6);
	float t2 = F(80750); // (read before written on a path: the VM's slot)
	float bestDist, d, t1;
	int best, e;
	glm::vec3 nearest, to;
	bool t0;
	// entity best = world;
	best = G->world.ofs ();
	// float bestDist = 99999;
	bestDist = 99999.0f;
	// entity e = findradius(xHead + xDir * 14, 30);
	e = QBUILTINI(qb::findradius, xHead + (xDir * 14.0f), 30.0f);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e != self && e.takedamage && e.health > 0 && e.solid != SOLID_NOT &&
		t1 = E(e)->takedamage;
		t0 = (e != G->self.ofs ()) && t1;
		if (t0)
		{
			t1 = E(e)->health > 0.0f;
		}
		t0 = t0 && t1;
		if (t0)
		{
			t1 = E(e)->solid != G->cVR_OffHand;
		}
		t0 = t0 && t1;
		if (t0)
		{
			// (!isragdoll(e) || VR_Headbutt_Reaches(e, xHead, xDir)))
			t1 = !QBUILTINF(qb::isragdoll, e) || qc::VR_Headbutt_Reaches(e, xHead, xDir);
		}
		if (t0 && t1)
		{
			// vector nearest = e.origin + (e.mins + e.maxs) * 0.5;
			nearest = E(e)->origin + ((E(e)->mins + E(e)->maxs) * 0.5f);
			// vector to = nearest - xHead;
			to = nearest - xHead;
			// float d = vlen(to);
			d = qbi::vlen(to);
			// if(d < bestDist && (d < 16 || normalize(to) * xDir > 0.3))
			t0 = d < bestDist;
			if (t0)
			{
				t1 = d < 16.0f;
				if (!QI(t1))
				{
					t2 = qdot(qbi::normalize(to), xDir);
					t2 = t2 > 0.300000012f;
				}
				t1 = t1 || t2;
			}
			if (t0 && t1)
			{
				// best = e;
				best = e;
				// bestDist = d;
				bestDist = d;
			}
			// e = e.chain;
		}
		e = E(e)->chain.ofs ();
	}
	// }
	// return best;
	return best;
}

// client.qc:3282
void VR_Headbutt_Hit (float xThreshold)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Headbutt_Hit, 2);
	float dmg, t0, t1;
	int victim, ternary;
	glm::vec3 dir, head, at;
	// vector dir = normalize(self.headbutt_max_vec);
	dir = qbi::normalize(E(G->self)->headbutt_max_vec);
	// float dmg = min(3, vlen(self.headbutt_max_vec) / xThreshold) * cvar_hget(cvarh_vr_headbutt_damage);
	t0 = qbi::vlen(E(G->self)->headbutt_max_vec) / xThreshold;
	t0 = qbi::min_(3.0f, t0);
	dmg = t0 * qbi::cvar_hget(G->cvarh_vr_headbutt_damage);
	// vector head = VRGetHeadPos(self);
	head = qc::VRGetHeadPos(G->self.ofs ());
	// entity victim = VR_Headbutt_Target(head, dir);
	victim = qc::VR_Headbutt_Target(head, dir);
	// if(victim == world)
	if (victim == G->world.ofs ())
	{
		// traceline(head, head + dir * 22, FALSE, self);
		QBUILTIN(qb::traceline, head, head + (dir * 22.0f), G->cVR_OffHand, G->self);
		// if(trace_fraction == 1.0)
		if (G->trace_fraction == 1.0f)
		{
			// return;
			return;
		}
		// victim = trace_ent;
		victim = G->trace_ent.ofs ();
		// at = trace_endpos;
		at = G->trace_endpos;
		// if(isragdoll(victim) && !VR_Headbutt_Reaches(victim, head, dir))
		t0 = QBUILTINF(qb::isragdoll, victim);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = !qc::VR_Headbutt_Reaches(victim, head, dir);
		}
		if (!(t0 && t1)) goto s183950;
		// return; // (its box, not its body)
		return;
	}
	// at = head + dir * 12;
	at = head + (dir * 12.0f);
	// self.in_headbutt = FALSE;
s183950:
	game::self ().set (&qfields::in_headbutt, 0.0f);
	// self.headbutt_start_time = time + 0.4;
	game::self ().set (&qfields::headbutt_start_time, G->time + 0.400000006f);
	// VR_Melee_Event(sprintf("headbutt %s, %.2f m/s", victim.takedamage ? victim.classname : "a wall", vlen(self.headbutt_max_vec)));
	if (E(victim)->takedamage != 0.0f)
	{
		ternary = E(victim)->classname.id ();
	}
	else
	{
		ternary = QSTR(54592, "a wall");
	}
	F(OFS_RETURN) = qbi::vlen(E(G->self)->headbutt_max_vec);
	qc::VR_Melee_Event(QI(QBUILTINF(qb::sprintf, QSTR(56689, "headbutt %s, %.2f m/s"), ternary, F(OFS_RETURN))));
	// VR_SoundVaried(self, CHAN_OTHER, "fisthit.wav", 1.0, ATTN_NORM);
	qc::VR_SoundVaried(G->self.ofs (), G->QVR_HS_RIGHT_HIP_HOLSTER_, QSTR(53746, "fisthit.wav"), 1.0f, G->TRUE_);
	// VR_Blunt_HitLayer(self, CHAN_AUTO, victim);
	qc::VR_Blunt_HitLayer(G->self.ofs (), G->cVR_OffHand, victim);
	// VRGunHaptic(cVR_OffHand, 0.15, 100, 1.0);
	qc::VRGunHaptic(G->cVR_OffHand, 0.150000006f, 100.0f, 1.0f);
	// VRGunHaptic(cVR_MainHand, 0.15, 100, 1.0);
	qc::VRGunHaptic(G->TRUE_, 0.150000006f, 100.0f, 1.0f);
	// if(victim.takedamage)
	if (E(victim)->takedamage != 0.0f)
	{
		// victim.axhitme = 1;
		Ent (victim).set (&qfields::axhitme, 1.0f);
		// VR_HitBloodSplash(victim, at, dmg);
		qc::VR_HitBloodSplash(victim, at, dmg);
		// VR_Hit_Begin(QVR_HITKIND_HEADBUTT, -1, at, dir);
		qc::VR_Hit_Begin(G->VR_ATT_DAGGER_, -1.0f, at, dir);
		// T_Damage_VRMelee(victim, self, self, dmg);
		qc::T_Damage_VRMelee(victim, G->self.ofs (), G->self.ofs (), dmg);
		// VR_Hit_End();
		qc::VR_Hit_End();
		// };
		return;
	}
	// BroadcastGunshotEffect(at); // a wall: dust, and it hurts a little
	qc::BroadcastGunshotEffect(at);
	// PainSound();
	qc::PainSound();
	// };
}

// client.qc:3331
void PlayerVRMeleeHeadbutt ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::PlayerVRMeleeHeadbutt, 2);
	float t1 = F(80749); // (read before written on a path: the VM's slot)
	float threshold, speed, t0;
	int close;
	glm::vec3 head, v0;
	// if(!cvar_hget(cvarh_vr_headbutt) || !self.ishuman || self.health <= 0 || VR_FlatPlay(self))
	t0 = !qbi::cvar_hget(G->cvarh_vr_headbutt);
	if (!QI(t0))
	{
		t1 = !E(G->self)->ishuman;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = E(G->self)->health <= 0.0f;
	}
	if ((t0 || t1) || qc::VR_FlatPlay(G->self.ofs ()))
	{
		// self.in_headbutt = FALSE;
		game::self ().set (&qfields::in_headbutt, 0.0f);
		// return;
		return;
	}
	// float threshold = max(0.3, cvar_hget(cvarh_vr_headbutt_speed));
	threshold = qbi::max_(0.300000012f, qbi::cvar_hget(G->cvarh_vr_headbutt_speed));
	// float speed = vlen(self.headvel);
	speed = qbi::vlen(E(G->self)->headvel);
	// if(speed >= threshold && time >= self.headbutt_start_time &&
	t0 = speed >= threshold;
	if (QI(t0))
	{
		t1 = G->time >= E(G->self)->headbutt_start_time;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// (self.headvel * VRForwardOf(self.v_angle)) / speed > 0.2)
		v0 = E(G->self)->headvel;
		t1 = qdot(v0, qc::VRForwardOf(E(G->self)->v_angle));
		t1 = (t1 / speed) > 0.200000003f;
	}
	if (t0 && t1)
	{
		// if(!self.in_headbutt)
		if (!QI(E(G->self)->in_headbutt))
		{
			// self.in_headbutt = TRUE;
			game::self ().set (&qfields::in_headbutt, G->TRUE_);
			// self.headbutt_max_vec = self.headvel;
			game::self ().set (&qfields::headbutt_max_vec, E(G->self)->headvel);
			// VR_SoundVaried(self, CHAN_OTHER, "knight/sword1.wav", 1.0, ATTN_NORM); // (the swing's swish, hit or miss)
			qc::VR_SoundVaried(G->self.ofs (), G->QVR_HS_RIGHT_HIP_HOLSTER_, QSTR(54513, "knight/sword1.wav"), 1.0f, G->TRUE_);
			// else if(vlen(self.headbutt_max_vec) < speed)
		}
		else
		{
			t0 = qbi::vlen(E(G->self)->headbutt_max_vec) < speed;
			if (QI(t0))
			{
				// self.headbutt_max_vec = self.headvel;
				game::self ().set (&qfields::headbutt_max_vec, E(G->self)->headvel);
			}
			// vector head = VRGetHeadPos(self);
		}
		head = qc::VRGetHeadPos(G->self.ofs ());
		// entity close = VR_Headbutt_Target(head, normalize(self.headvel));
		QSETV(OFS_RETURN, qbi::normalize(E(G->self)->headvel));
		close = qc::VR_Headbutt_Target(head, QV(OFS_RETURN));
		// if(close != world && vlen(close.origin + (close.mins + close.maxs) * 0.5 - head) < 20)
		if (close != G->world.ofs () && qbi::vlen((E(close)->origin + ((E(close)->mins + E(close)->maxs) * 0.5f)) - head) < 20.0f)
		{
			// VR_Headbutt_Hit(threshold);
			qc::VR_Headbutt_Hit(threshold);
		}
		// return;
		return;
	}
	// if(!self.in_headbutt || speed >= threshold * 0.7)
	if (!E(G->self)->in_headbutt || speed >= (threshold * 0.699999988f))
	{
		// return;
		return;
	}
	// self.in_headbutt = FALSE;
	game::self ().set (&qfields::in_headbutt, 0.0f);
	// self.headbutt_start_time = time + 0.4;
	game::self ().set (&qfields::headbutt_start_time, G->time + 0.400000006f);
	// VR_Headbutt_Hit(threshold);
	qc::VR_Headbutt_Hit(threshold);
	// }
}

// client.qc:3382
void PlayerVRMelee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::PlayerVRMelee, 1);
	int t0, t1, t2;
	// PlayerVRMeleeHeadbutt();
	qc::PlayerVRMeleeHeadbutt();
	// VR_Heartbeat();
	qc::VR_Heartbeat();
	// VR_Melee_Frame(); // both hands' new poses (vr_melee.qc)
	qc::VR_Melee_Frame();
	// VR_HotBlade_Frame(); // the blades in a flame heat, in water cool (vr_hotblade.qc)
	qc::VR_HotBlade_Frame();
	// VR_Clash_Frame(); // your two weapons meeting fast: sparks and a sound by their materials (vr_ownclash.qc)
	qc::VR_Clash_Frame();
	// VR_Buttons_WeaponFrame(); // a held weapon touching a wall button presses it, all of it (buttons.qc)
	qc::VR_Buttons_WeaponFrame();
	// VR_Gib_HeldFrame(); // a gib held in one hand struck by the other (vr_carry.qc)
	qc::VR_Gib_HeldFrame();
	// VR_Bash();
	qc::VR_Bash();
	// VR_KdTrig_Tackle(); // running into a monster in a guard or a shove (the ragdoll triggers' Tackles)
	qc::VR_KdTrig_Tackle();
	// &self.mainhand_melee_attack_finished,
	t0 = QCPP_ADDRESS(G->self, fld::mainhand_melee_attack_finished, 184121);
	// &self.in_melee,
	t1 = QCPP_ADDRESS(G->self, fld::in_melee, 184122);
	// &self.melee_hit_sound_played
	t2 = QCPP_ADDRESS(G->self, fld::melee_hit_sound_played, 184123);
	// );
	qc::PlayerVRMeleeImpl(G->TRUE_, E(G->self)->in_melee, t0, t1, t2);
	// &self.offhand_melee_attack_finished,
	t0 = QCPP_ADDRESS(G->self, fld::offhand_melee_attack_finished, 184130);
	// &self.offhand_in_melee,
	t1 = QCPP_ADDRESS(G->self, fld::offhand_in_melee, 184131);
	// &self.offhand_melee_hit_sound_played
	t2 = QCPP_ADDRESS(G->self, fld::offhand_melee_hit_sound_played, 184132);
	// );
	qc::PlayerVRMeleeImpl(G->cVR_OffHand, E(G->self)->offhand_in_melee, t0, t1, t2);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_VR_OBIT_WEAPONS ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_VR_OBIT_WEAPONS (F(OFS_PARM0));
}
void ArrayGet_VR_OBIT_MONSTERS ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_VR_OBIT_MONSTERS (F(OFS_PARM0));
}
void ArrayGet_VR_OBIT_TRAPS ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_VR_OBIT_TRAPS (F(OFS_PARM0));
}
void info_intermission ()
{
	float *const qg = qcvm->globals;
	qc::info_intermission ();
	QCPP_DONEG();
}
void SetChangeParms ()
{
	float *const qg = qcvm->globals;
	qc::SetChangeParms ();
	QCPP_DONEG();
}
void OnSpawnServerBeforeLoad ()
{
	float *const qg = qcvm->globals;
	qc::OnSpawnServerBeforeLoad ();
	QCPP_DONEG();
}
void OnSpawnServerAfterLoad ()
{
	float *const qg = qcvm->globals;
	qc::OnSpawnServerAfterLoad ();
	QCPP_DONEG();
}
void OnLoadGame ()
{
	float *const qg = qcvm->globals;
	qc::OnLoadGame ();
	QCPP_DONEG();
}
void SetNewParms ()
{
	float *const qg = qcvm->globals;
	qc::SetNewParms ();
	QCPP_DONEG();
}
void DecodeLevelParms ()
{
	float *const qg = qcvm->globals;
	qc::DecodeLevelParms ();
	QCPP_DONEG();
}
void FindIntermission ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::FindIntermission ();
}
void GotoNextMap ()
{
	float *const qg = qcvm->globals;
	qc::GotoNextMap ();
	QCPP_DONEG();
}
void ExitIntermission ()
{
	float *const qg = qcvm->globals;
	qc::ExitIntermission ();
	QCPP_DONEG();
}
void IntermissionThink ()
{
	float *const qg = qcvm->globals;
	qc::IntermissionThink ();
	QCPP_DONEG();
}
void execute_changelevel ()
{
	float *const qg = qcvm->globals;
	qc::execute_changelevel ();
	QCPP_DONEG();
}
void changelevel_touch ()
{
	float *const qg = qcvm->globals;
	qc::changelevel_touch ();
	QCPP_DONEG();
}
void trigger_changelevel ()
{
	float *const qg = qcvm->globals;
	qc::trigger_changelevel ();
	QCPP_DONEG();
}
void respawn ()
{
	float *const qg = qcvm->globals;
	qc::respawn ();
	QCPP_DONEG();
}
void ClientKill ()
{
	float *const qg = qcvm->globals;
	qc::ClientKill ();
	QCPP_DONEG();
}
void VR_DMPlaceBlocked ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_DMPlaceBlocked (QV(OFS_PARM0));
}
void VR_DMSpotBlocked ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_DMSpotBlocked (I(OFS_PARM0));
}
void VR_DMSpotBeside ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_DMSpotBeside (I(OFS_PARM0));
}
void VR_BesideSpotTake ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_BesideSpotTake (I(OFS_PARM0));
}
void VR_DMBesideSpot ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_DMBesideSpot (I(OFS_PARM0));
}
void VR_DMSpotClear ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_DMSpotClear ();
}
void VR_CoopSpotNext ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_CoopSpotNext (I(OFS_PARM0));
}
void VR_CoopSpotRound ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_CoopSpotRound (I(OFS_PARM0));
}
void VR_CoopSpawnPoint ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_CoopSpawnPoint ();
}
void SelectSpawnPoint ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::SelectSpawnPoint ();
}
void PutClientInServer ()
{
	float *const qg = qcvm->globals;
	qc::PutClientInServer ();
	QCPP_DONEG();
}
void SpawnAllAmmoBoxWeapons ()
{
	float *const qg = qcvm->globals;
	qc::SpawnAllAmmoBoxWeapons (I(OFS_PARM0));
	QCPP_DONEG();
}
void info_player_start ()
{
	float *const qg = qcvm->globals;
	qc::info_player_start ();
	QCPP_DONEG();
}
void info_player_start2 ()
{
	float *const qg = qcvm->globals;
	qc::info_player_start2 ();
	QCPP_DONEG();
}
void testplayerstart ()
{
	float *const qg = qcvm->globals;
	qc::testplayerstart ();
	QCPP_DONEG();
}
void info_player_deathmatch ()
{
	float *const qg = qcvm->globals;
	qc::info_player_deathmatch ();
	QCPP_DONEG();
}
void info_player_coop ()
{
	float *const qg = qcvm->globals;
	qc::info_player_coop ();
	QCPP_DONEG();
}
void NextLevel ()
{
	float *const qg = qcvm->globals;
	qc::NextLevel ();
	QCPP_DONEG();
}
void CheckRules ()
{
	float *const qg = qcvm->globals;
	qc::CheckRules ();
	QCPP_DONEG();
}
void PlayerDeathThink ()
{
	float *const qg = qcvm->globals;
	qc::PlayerDeathThink ();
	QCPP_DONEG();
}
void PlayerJump ()
{
	float *const qg = qcvm->globals;
	qc::PlayerJump ();
	QCPP_DONEG();
}
void VR_PlayerWaterSplash ()
{
	float *const qg = qcvm->globals;
	qc::VR_PlayerWaterSplash ();
	QCPP_DONEG();
}
void WaterMove ()
{
	float *const qg = qcvm->globals;
	qc::WaterMove ();
	QCPP_DONEG();
}
void WaterJumpTry ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::WaterJumpTry (QV(OFS_PARM0));
}
void VR_WaterClimb_FreeHands ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_WaterClimb_FreeHands ();
}
void VR_WaterClimb_Climbed ()
{
	float *const qg = qcvm->globals;
	qc::VR_WaterClimb_Climbed (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_WaterJumpByHand ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_WaterJumpByHand ();
}
void CheckWaterJump ()
{
	float *const qg = qcvm->globals;
	qc::CheckWaterJump ();
	QCPP_DONEG();
}
void doWetsuit ()
{
	float *const qg = qcvm->globals;
	qc::doWetsuit ();
	QCPP_DONEG();
}
void PlayerPreThink ()
{
	float *const qg = qcvm->globals;
	qc::PlayerPreThink ();
	QCPP_DONEG();
}
void VR_Powerup_Warn ()
{
	float *const qg = qcvm->globals;
	qc::VR_Powerup_Warn (I(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2), I(OFS_PARM3));
	QCPP_DONEG();
}
void VR_Powerup_Expire ()
{
	float *const qg = qcvm->globals;
	qc::VR_Powerup_Expire (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_Powerup_Glow ()
{
	float *const qg = qcvm->globals;
	qc::VR_Powerup_Glow (I(OFS_PARM0));
	QCPP_DONEG();
}
void CheckPowerups ()
{
	float *const qg = qcvm->globals;
	qc::CheckPowerups ();
	QCPP_DONEG();
}
void PlayerPostThink ()
{
	float *const qg = qcvm->globals;
	qc::PlayerPostThink ();
	QCPP_DONEG();
}
void ClientConnect ()
{
	float *const qg = qcvm->globals;
	qc::ClientConnect ();
	QCPP_DONEG();
}
void ClientDisconnect ()
{
	float *const qg = qcvm->globals;
	qc::ClientDisconnect ();
	QCPP_DONEG();
}
void ClientObituary ()
{
	float *const qg = qcvm->globals;
	qc::ClientObituary (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void DoMainHandMeleeImpl ()
{
	float *const qg = qcvm->globals;
	qc::DoMainHandMeleeImpl (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void DoMainHandMelee ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::DoMainHandMelee (F(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2));
}
void DoOffHandMeleeImpl ()
{
	float *const qg = qcvm->globals;
	qc::DoOffHandMeleeImpl (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void DoOffHandMelee ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::DoOffHandMelee (F(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2));
}
void DoXHandMeleeImpl ()
{
	float *const qg = qcvm->globals;
	qc::DoXHandMeleeImpl (F(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void DoXHandMelee ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::DoXHandMelee (F(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2), I(OFS_PARM3));
}
void VR_Melee_Deal ()
{
	float *const qg = qcvm->globals;
	qc::VR_Melee_Deal (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Melee_DealAll ()
{
	float *const qg = qcvm->globals;
	qc::VR_Melee_DealAll (F(OFS_PARM0));
	QCPP_DONEG();
}
void PlayerVRMeleeImpl ()
{
	float *const qg = qcvm->globals;
	qc::PlayerVRMeleeImpl (F(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2), I(OFS_PARM3), I(OFS_PARM4));
	QCPP_DONEG();
}
void VR_Headbutt_Reaches ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Headbutt_Reaches (I(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2));
}
void VR_Headbutt_Target ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Headbutt_Target (QV(OFS_PARM0), QV(OFS_PARM1));
}
void VR_Headbutt_TargetNow ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Headbutt_TargetNow (QV(OFS_PARM0), QV(OFS_PARM1));
}
void VR_Headbutt_Hit ()
{
	float *const qg = qcvm->globals;
	qc::VR_Headbutt_Hit (F(OFS_PARM0));
	QCPP_DONEG();
}
void PlayerVRMeleeHeadbutt ()
{
	float *const qg = qcvm->globals;
	qc::PlayerVRMeleeHeadbutt ();
	QCPP_DONEG();
}
void PlayerVRMelee ()
{
	float *const qg = qcvm->globals;
	qc::PlayerVRMelee ();
	QCPP_DONEG();
}
} // namespace qct
