// vr_mg_horde.cpp -- the game code of QuakeC's vr_mg_horde.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_mg.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/items.h"
#include "decls/vr.h"
#include "decls/vr_arena.h"
#include "decls/vr_carry.h"
#include "decls/vr_run.h"
#include "decls/weapons.h"
#include "gview/vr_mg_horde.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
constexpr int MGH_SQUADS_ = 10743;
constexpr int MGH_WAVES_ = 10924;
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int MGH_category = 1989;
constexpr int nextthink = 46;
constexpr int wave = 2001;
constexpr int targetname = 91;
constexpr int alpha = 662;
constexpr int MGH_expiring = 1996;
} // namespace fld
namespace qb
{
constexpr int sprintf = 65;
constexpr int error = 9;
constexpr int find = 17;
constexpr int dprint = 22;
constexpr int ftos = 23;
constexpr int remove = 14;
constexpr int setorigin = 3;
constexpr int setsize = 5;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int vtos = 24;
constexpr int nextent = 41;
constexpr int localcmd = 39;
constexpr int findflags = 304;
constexpr int findradius = 20;
constexpr int fileexists = 301;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MGH_HordeGetPlayersAlive = 1837;
constexpr int MGH_HordeGetMonstersAlive = 1838;
constexpr int MGH_HordeFindTarget = 1839;
constexpr int MGH_monster_start_use = 1840;
constexpr int info_monster_start = 1841;
constexpr int info_monster_start_ranged = 1842;
constexpr int info_monster_start_flying = 1843;
constexpr int info_monster_start_boss = 1844;
constexpr int info_horde_ammo = 1845;
constexpr int info_horde_item = 1846;
constexpr int info_horde_key = 1847;
constexpr int MGH_PrecacheMonsters = 1848;
constexpr int MGH_SpawnMonster = 1850;
constexpr int MGH_MonsterStart = 1851;
constexpr int MGH_horde_ammo_touch = 1852;
constexpr int MGH_horde_health_touch = 1853;
constexpr int MGH_horde_armor_touch = 1854;
constexpr int MGH_horde_print_keys = 1855;
constexpr int MGH_horde_set_keys = 1856;
constexpr int MGH_horde_key_set_all = 1857;
constexpr int MGH_horde_key_give_all = 1858;
constexpr int MGH_horde_key_remove_all = 1859;
constexpr int MGH_horde_key_give = 1860;
constexpr int MGH_horde_key_spend = 1861;
constexpr int MGH_horde_key_touch = 1862;
constexpr int MGH_SpawnAmmo = 1863;
constexpr int MGH_SpawnItem = 1864;
constexpr int MGH_SpawnKey = 1865;
constexpr int MGH_SpawnGoldKey = 1866;
constexpr int MGH_SpawnSilverKey = 1867;
constexpr int MGH_GetKey = 1868;
constexpr int MGH_SpawnSquad2 = 1869;
constexpr int MGH_WaveRow = 1870;
constexpr int MGH_HordeFindSpawnpoint = 1871;
constexpr int MGH_SpawnWave2 = 1872;
constexpr int MGH_SpawnWavePrep = 1873;
constexpr int MGH_Countdown4 = 1874;
constexpr int MGH_Countdown3 = 1875;
constexpr int MGH_Countdown2 = 1876;
constexpr int MGH_Countdown = 1877;
constexpr int MGH_RespawnAllPlayers = 1878;
constexpr int MGH_Wavecheck = 1879;
constexpr int MGH_SetHorde = 1880;
constexpr int horde_manager = 1881;
constexpr int MGH_PowerupFade = 1882;
constexpr int MGH_horde_powerup_think = 1883;
constexpr int MGH_horde_spawn_powerup = 1884;
constexpr int MGH_remote_wavecheck = 1885;
constexpr int MGH_CheckBlockedSpawn = 1886;
constexpr int MGH_Active = 1887;
constexpr int MGH_CenterprintAll = 1888;
constexpr int MGH_SilentFog = 1889;
constexpr int MGH_PlacePickup = 1890;
constexpr int MGH_Revive = 1891;
constexpr int MGH_DeathThink = 1892;
constexpr int MGH_ResetHunger = 1893;
constexpr int MGH_RuneHunger = 1894;
constexpr int MGH_Kill = 1895;
constexpr int MGH_PowerupFrame = 1896;
constexpr int MGH_SelectSpawn = 1897;
constexpr int MGH_powerup_touch = 1898;
constexpr int MGH_MarkMonster = 1899;
constexpr int MGH_NextArena = 1900;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_mg_horde.qc:1063
void ArrayGet_MGH_SQUADS (float __indexg)
{
	QCPP_ENTERF(24838, 2);
	// {
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 91.0f)
		{
			if (__indexg < 46.0f)
			{
				if (__indexg < 23.0f)
				{
					if (__indexg < 12.0f)
					{
						if (__indexg < 6.0f)
						{
							if (__indexg < 3.0f)
							{
								if (__indexg < 1.0f)
								{
									QCPP_RETURNG(g::MGH_SQUADS_); return;
								}
								if (__indexg < 2.0f)
								{
									QCPP_RETURNG(g::MGH_SQUADS_ + 1); return;
								}
							}
							if (__indexg < 3.0f)
							{
								QCPP_RETURNG(g::MGH_SQUADS_ + 2); return;
							}
							if (__indexg < 4.0f)
							{
								QCPP_RETURNG(g::MGH_SQUADS_ + 3); return;
							}
							if (__indexg < 5.0f)
							{
								QCPP_RETURNG(g::MGH_SQUADS_ + 4); return;
							}
						}
						if (__indexg < 9.0f)
						{
							if (__indexg < 6.0f)
							{
								QCPP_RETURNG(g::MGH_SQUADS_ + 5); return;
							}
							if (__indexg < 7.0f)
							{
								QCPP_RETURNG(g::MGH_SQUADS_ + 6); return;
							}
							if (__indexg < 8.0f)
							{
								QCPP_RETURNG(g::MGH_SQUADS_ + 7); return;
							}
						}
						if (__indexg < 9.0f)
						{
							QCPP_RETURNG(g::MGH_SQUADS_ + 8); return;
						}
						if (__indexg < 10.0f)
						{
							QCPP_RETURNG(g::MGH_SQUADS_ + 9); return;
						}
						if (__indexg < 11.0f)
						{
							QCPP_RETURNG(g::MGH_SQUADS_ + 10); return;
						}
					}
					if (__indexg < 17.0f)
					{
						if (__indexg < 14.0f)
						{
							if (__indexg < 12.0f)
							{
								QCPP_RETURNG(g::MGH_SQUADS_ + 11); return;
							}
							if (__indexg < 13.0f)
							{
								QCPP_RETURNG(g::MGH_SQUADS_ + 12); return;
							}
						}
						if (__indexg < 14.0f)
						{
							QCPP_RETURNG(g::MGH_SQUADS_ + 13); return;
						}
						if (__indexg < 15.0f)
						{
							QCPP_RETURNG(g::MGH_SQUADS_ + 14); return;
						}
						if (__indexg < 16.0f)
						{
							QCPP_RETURNG(g::MGH_SQUADS_ + 15); return;
						}
					}
					if (__indexg < 20.0f)
					{
						if (__indexg < 17.0f)
						{
							QCPP_RETURNG(g::MGH_SQUADS_ + 16); return;
						}
						if (__indexg < 18.0f)
						{
							QCPP_RETURNG(g::MGH_SQUADS_ + 17); return;
						}
						if (__indexg < 19.0f)
						{
							QCPP_RETURNG(g::MGH_SQUADS_ + 18); return;
						}
					}
					if (__indexg < 20.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 19); return;
					}
					if (__indexg < 21.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 20); return;
					}
					if (__indexg < 22.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 21); return;
					}
				}
				if (__indexg < 34.0f)
				{
					if (__indexg < 28.0f)
					{
						if (__indexg < 25.0f)
						{
							if (__indexg < 23.0f)
							{
								QCPP_RETURNG(g::MGH_SQUADS_ + 22); return;
							}
							if (__indexg < 24.0f)
							{
								QCPP_RETURNG(g::MGH_SQUADS_ + 23); return;
							}
						}
						if (__indexg < 25.0f)
						{
							QCPP_RETURNG(g::MGH_SQUADS_ + 24); return;
						}
						if (__indexg < 26.0f)
						{
							QCPP_RETURNG(g::MGH_SQUADS_ + 25); return;
						}
						if (__indexg < 27.0f)
						{
							QCPP_RETURNG(g::MGH_SQUADS_ + 26); return;
						}
					}
					if (__indexg < 31.0f)
					{
						if (__indexg < 28.0f)
						{
							QCPP_RETURNG(g::MGH_SQUADS_ + 27); return;
						}
						if (__indexg < 29.0f)
						{
							QCPP_RETURNG(g::MGH_SQUADS_ + 28); return;
						}
						if (__indexg < 30.0f)
						{
							QCPP_RETURNG(g::MGH_SQUADS_ + 29); return;
						}
					}
					if (__indexg < 31.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 30); return;
					}
					if (__indexg < 32.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 31); return;
					}
					if (__indexg < 33.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 32); return;
					}
				}
				if (__indexg < 40.0f)
				{
					if (__indexg < 37.0f)
					{
						if (__indexg < 34.0f)
						{
							QCPP_RETURNG(g::MGH_SQUADS_ + 33); return;
						}
						if (__indexg < 35.0f)
						{
							QCPP_RETURNG(g::MGH_SQUADS_ + 34); return;
						}
						if (__indexg < 36.0f)
						{
							QCPP_RETURNG(g::MGH_SQUADS_ + 35); return;
						}
					}
					if (__indexg < 37.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 36); return;
					}
					if (__indexg < 38.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 37); return;
					}
					if (__indexg < 39.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 38); return;
					}
				}
				if (__indexg < 43.0f)
				{
					if (__indexg < 40.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 39); return;
					}
					if (__indexg < 41.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 40); return;
					}
					if (__indexg < 42.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 41); return;
					}
				}
				if (__indexg < 43.0f)
				{
					QCPP_RETURNG(g::MGH_SQUADS_ + 42); return;
				}
				if (__indexg < 44.0f)
				{
					QCPP_RETURNG(g::MGH_SQUADS_ + 43); return;
				}
				if (__indexg < 45.0f)
				{
					QCPP_RETURNG(g::MGH_SQUADS_ + 44); return;
				}
			}
			if (__indexg < 68.0f)
			{
				if (__indexg < 57.0f)
				{
					if (__indexg < 51.0f)
					{
						if (__indexg < 48.0f)
						{
							if (__indexg < 46.0f)
							{
								QCPP_RETURNG(g::MGH_SQUADS_ + 45); return;
							}
							if (__indexg < 47.0f)
							{
								QCPP_RETURNG(g::MGH_SQUADS_ + 46); return;
							}
						}
						if (__indexg < 48.0f)
						{
							QCPP_RETURNG(g::MGH_SQUADS_ + 47); return;
						}
						if (__indexg < 49.0f)
						{
							QCPP_RETURNG(g::MGH_SQUADS_ + 48); return;
						}
						if (__indexg < 50.0f)
						{
							QCPP_RETURNG(g::MGH_SQUADS_ + 49); return;
						}
					}
					if (__indexg < 54.0f)
					{
						if (__indexg < 51.0f)
						{
							QCPP_RETURNG(g::MGH_SQUADS_ + 50); return;
						}
						if (__indexg < 52.0f)
						{
							QCPP_RETURNG(g::MGH_SQUADS_ + 51); return;
						}
						if (__indexg < 53.0f)
						{
							QCPP_RETURNG(g::MGH_SQUADS_ + 52); return;
						}
					}
					if (__indexg < 54.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 53); return;
					}
					if (__indexg < 55.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 54); return;
					}
					if (__indexg < 56.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 55); return;
					}
				}
				if (__indexg < 62.0f)
				{
					if (__indexg < 59.0f)
					{
						if (__indexg < 57.0f)
						{
							QCPP_RETURNG(g::MGH_SQUADS_ + 56); return;
						}
						if (__indexg < 58.0f)
						{
							QCPP_RETURNG(g::MGH_SQUADS_ + 57); return;
						}
					}
					if (__indexg < 59.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 58); return;
					}
					if (__indexg < 60.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 59); return;
					}
					if (__indexg < 61.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 60); return;
					}
				}
				if (__indexg < 65.0f)
				{
					if (__indexg < 62.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 61); return;
					}
					if (__indexg < 63.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 62); return;
					}
					if (__indexg < 64.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 63); return;
					}
				}
				if (__indexg < 65.0f)
				{
					QCPP_RETURNG(g::MGH_SQUADS_ + 64); return;
				}
				if (__indexg < 66.0f)
				{
					QCPP_RETURNG(g::MGH_SQUADS_ + 65); return;
				}
				if (__indexg < 67.0f)
				{
					QCPP_RETURNG(g::MGH_SQUADS_ + 66); return;
				}
			}
			if (__indexg < 79.0f)
			{
				if (__indexg < 73.0f)
				{
					if (__indexg < 70.0f)
					{
						if (__indexg < 68.0f)
						{
							QCPP_RETURNG(g::MGH_SQUADS_ + 67); return;
						}
						if (__indexg < 69.0f)
						{
							QCPP_RETURNG(g::MGH_SQUADS_ + 68); return;
						}
					}
					if (__indexg < 70.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 69); return;
					}
					if (__indexg < 71.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 70); return;
					}
					if (__indexg < 72.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 71); return;
					}
				}
				if (__indexg < 76.0f)
				{
					if (__indexg < 73.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 72); return;
					}
					if (__indexg < 74.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 73); return;
					}
					if (__indexg < 75.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 74); return;
					}
				}
				if (__indexg < 76.0f)
				{
					QCPP_RETURNG(g::MGH_SQUADS_ + 75); return;
				}
				if (__indexg < 77.0f)
				{
					QCPP_RETURNG(g::MGH_SQUADS_ + 76); return;
				}
				if (__indexg < 78.0f)
				{
					QCPP_RETURNG(g::MGH_SQUADS_ + 77); return;
				}
			}
			if (__indexg < 85.0f)
			{
				if (__indexg < 82.0f)
				{
					if (__indexg < 79.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 78); return;
					}
					if (__indexg < 80.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 79); return;
					}
					if (__indexg < 81.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 80); return;
					}
				}
				if (__indexg < 82.0f)
				{
					QCPP_RETURNG(g::MGH_SQUADS_ + 81); return;
				}
				if (__indexg < 83.0f)
				{
					QCPP_RETURNG(g::MGH_SQUADS_ + 82); return;
				}
				if (__indexg < 84.0f)
				{
					QCPP_RETURNG(g::MGH_SQUADS_ + 83); return;
				}
			}
			if (__indexg < 88.0f)
			{
				if (__indexg < 85.0f)
				{
					QCPP_RETURNG(g::MGH_SQUADS_ + 84); return;
				}
				if (__indexg < 86.0f)
				{
					QCPP_RETURNG(g::MGH_SQUADS_ + 85); return;
				}
				if (__indexg < 87.0f)
				{
					QCPP_RETURNG(g::MGH_SQUADS_ + 86); return;
				}
			}
			if (__indexg < 88.0f)
			{
				QCPP_RETURNG(g::MGH_SQUADS_ + 87); return;
			}
			if (__indexg < 89.0f)
			{
				QCPP_RETURNG(g::MGH_SQUADS_ + 88); return;
			}
			if (__indexg < 90.0f)
			{
				QCPP_RETURNG(g::MGH_SQUADS_ + 89); return;
			}
		}
		if (__indexg < 136.0f)
		{
			if (__indexg < 113.0f)
			{
				if (__indexg < 102.0f)
				{
					if (__indexg < 96.0f)
					{
						if (__indexg < 93.0f)
						{
							if (__indexg < 91.0f)
							{
								QCPP_RETURNG(g::MGH_SQUADS_ + 90); return;
							}
							if (__indexg < 92.0f)
							{
								QCPP_RETURNG(g::MGH_SQUADS_ + 91); return;
							}
						}
						if (__indexg < 93.0f)
						{
							QCPP_RETURNG(g::MGH_SQUADS_ + 92); return;
						}
						if (__indexg < 94.0f)
						{
							QCPP_RETURNG(g::MGH_SQUADS_ + 93); return;
						}
						if (__indexg < 95.0f)
						{
							QCPP_RETURNG(g::MGH_SQUADS_ + 94); return;
						}
					}
					if (__indexg < 99.0f)
					{
						if (__indexg < 96.0f)
						{
							QCPP_RETURNG(g::MGH_SQUADS_ + 95); return;
						}
						if (__indexg < 97.0f)
						{
							QCPP_RETURNG(g::MGH_SQUADS_ + 96); return;
						}
						if (__indexg < 98.0f)
						{
							QCPP_RETURNG(g::MGH_SQUADS_ + 97); return;
						}
					}
					if (__indexg < 99.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 98); return;
					}
					if (__indexg < 100.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 99); return;
					}
					if (__indexg < 101.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 100); return;
					}
				}
				if (__indexg < 107.0f)
				{
					if (__indexg < 104.0f)
					{
						if (__indexg < 102.0f)
						{
							QCPP_RETURNG(g::MGH_SQUADS_ + 101); return;
						}
						if (__indexg < 103.0f)
						{
							QCPP_RETURNG(g::MGH_SQUADS_ + 102); return;
						}
					}
					if (__indexg < 104.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 103); return;
					}
					if (__indexg < 105.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 104); return;
					}
					if (__indexg < 106.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 105); return;
					}
				}
				if (__indexg < 110.0f)
				{
					if (__indexg < 107.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 106); return;
					}
					if (__indexg < 108.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 107); return;
					}
					if (__indexg < 109.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 108); return;
					}
				}
				if (__indexg < 110.0f)
				{
					QCPP_RETURNG(g::MGH_SQUADS_ + 109); return;
				}
				if (__indexg < 111.0f)
				{
					QCPP_RETURNG(g::MGH_SQUADS_ + 110); return;
				}
				if (__indexg < 112.0f)
				{
					QCPP_RETURNG(g::MGH_SQUADS_ + 111); return;
				}
			}
			if (__indexg < 124.0f)
			{
				if (__indexg < 118.0f)
				{
					if (__indexg < 115.0f)
					{
						if (__indexg < 113.0f)
						{
							QCPP_RETURNG(g::MGH_SQUADS_ + 112); return;
						}
						if (__indexg < 114.0f)
						{
							QCPP_RETURNG(g::MGH_SQUADS_ + 113); return;
						}
					}
					if (__indexg < 115.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 114); return;
					}
					if (__indexg < 116.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 115); return;
					}
					if (__indexg < 117.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 116); return;
					}
				}
				if (__indexg < 121.0f)
				{
					if (__indexg < 118.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 117); return;
					}
					if (__indexg < 119.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 118); return;
					}
					if (__indexg < 120.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 119); return;
					}
				}
				if (__indexg < 121.0f)
				{
					QCPP_RETURNG(g::MGH_SQUADS_ + 120); return;
				}
				if (__indexg < 122.0f)
				{
					QCPP_RETURNG(g::MGH_SQUADS_ + 121); return;
				}
				if (__indexg < 123.0f)
				{
					QCPP_RETURNG(g::MGH_SQUADS_ + 122); return;
				}
			}
			if (__indexg < 130.0f)
			{
				if (__indexg < 127.0f)
				{
					if (__indexg < 124.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 123); return;
					}
					if (__indexg < 125.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 124); return;
					}
					if (__indexg < 126.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 125); return;
					}
				}
				if (__indexg < 127.0f)
				{
					QCPP_RETURNG(g::MGH_SQUADS_ + 126); return;
				}
				if (__indexg < 128.0f)
				{
					QCPP_RETURNG(g::MGH_SQUADS_ + 127); return;
				}
				if (__indexg < 129.0f)
				{
					QCPP_RETURNG(g::MGH_SQUADS_ + 128); return;
				}
			}
			if (__indexg < 133.0f)
			{
				if (__indexg < 130.0f)
				{
					QCPP_RETURNG(g::MGH_SQUADS_ + 129); return;
				}
				if (__indexg < 131.0f)
				{
					QCPP_RETURNG(g::MGH_SQUADS_ + 130); return;
				}
				if (__indexg < 132.0f)
				{
					QCPP_RETURNG(g::MGH_SQUADS_ + 131); return;
				}
			}
			if (__indexg < 133.0f)
			{
				QCPP_RETURNG(g::MGH_SQUADS_ + 132); return;
			}
			if (__indexg < 134.0f)
			{
				QCPP_RETURNG(g::MGH_SQUADS_ + 133); return;
			}
			if (__indexg < 135.0f)
			{
				QCPP_RETURNG(g::MGH_SQUADS_ + 134); return;
			}
		}
		if (__indexg < 158.0f)
		{
			if (__indexg < 147.0f)
			{
				if (__indexg < 141.0f)
				{
					if (__indexg < 138.0f)
					{
						if (__indexg < 136.0f)
						{
							QCPP_RETURNG(g::MGH_SQUADS_ + 135); return;
						}
						if (__indexg < 137.0f)
						{
							QCPP_RETURNG(g::MGH_SQUADS_ + 136); return;
						}
					}
					if (__indexg < 138.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 137); return;
					}
					if (__indexg < 139.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 138); return;
					}
					if (__indexg < 140.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 139); return;
					}
				}
				if (__indexg < 144.0f)
				{
					if (__indexg < 141.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 140); return;
					}
					if (__indexg < 142.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 141); return;
					}
					if (__indexg < 143.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 142); return;
					}
				}
				if (__indexg < 144.0f)
				{
					QCPP_RETURNG(g::MGH_SQUADS_ + 143); return;
				}
				if (__indexg < 145.0f)
				{
					QCPP_RETURNG(g::MGH_SQUADS_ + 144); return;
				}
				if (__indexg < 146.0f)
				{
					QCPP_RETURNG(g::MGH_SQUADS_ + 145); return;
				}
			}
			if (__indexg < 152.0f)
			{
				if (__indexg < 149.0f)
				{
					if (__indexg < 147.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 146); return;
					}
					if (__indexg < 148.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 147); return;
					}
				}
				if (__indexg < 149.0f)
				{
					QCPP_RETURNG(g::MGH_SQUADS_ + 148); return;
				}
				if (__indexg < 150.0f)
				{
					QCPP_RETURNG(g::MGH_SQUADS_ + 149); return;
				}
				if (__indexg < 151.0f)
				{
					QCPP_RETURNG(g::MGH_SQUADS_ + 150); return;
				}
			}
			if (__indexg < 155.0f)
			{
				if (__indexg < 152.0f)
				{
					QCPP_RETURNG(g::MGH_SQUADS_ + 151); return;
				}
				if (__indexg < 153.0f)
				{
					QCPP_RETURNG(g::MGH_SQUADS_ + 152); return;
				}
				if (__indexg < 154.0f)
				{
					QCPP_RETURNG(g::MGH_SQUADS_ + 153); return;
				}
			}
			if (__indexg < 155.0f)
			{
				QCPP_RETURNG(g::MGH_SQUADS_ + 154); return;
			}
			if (__indexg < 156.0f)
			{
				QCPP_RETURNG(g::MGH_SQUADS_ + 155); return;
			}
			if (__indexg < 157.0f)
			{
				QCPP_RETURNG(g::MGH_SQUADS_ + 156); return;
			}
		}
		if (__indexg < 169.0f)
		{
			if (__indexg < 163.0f)
			{
				if (__indexg < 160.0f)
				{
					if (__indexg < 158.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 157); return;
					}
					if (__indexg < 159.0f)
					{
						QCPP_RETURNG(g::MGH_SQUADS_ + 158); return;
					}
				}
				if (__indexg < 160.0f)
				{
					QCPP_RETURNG(g::MGH_SQUADS_ + 159); return;
				}
				if (__indexg < 161.0f)
				{
					QCPP_RETURNG(g::MGH_SQUADS_ + 160); return;
				}
				if (__indexg < 162.0f)
				{
					QCPP_RETURNG(g::MGH_SQUADS_ + 161); return;
				}
			}
			if (__indexg < 166.0f)
			{
				if (__indexg < 163.0f)
				{
					QCPP_RETURNG(g::MGH_SQUADS_ + 162); return;
				}
				if (__indexg < 164.0f)
				{
					QCPP_RETURNG(g::MGH_SQUADS_ + 163); return;
				}
				if (__indexg < 165.0f)
				{
					QCPP_RETURNG(g::MGH_SQUADS_ + 164); return;
				}
			}
			if (__indexg < 166.0f)
			{
				QCPP_RETURNG(g::MGH_SQUADS_ + 165); return;
			}
			if (__indexg < 167.0f)
			{
				QCPP_RETURNG(g::MGH_SQUADS_ + 166); return;
			}
			if (__indexg < 168.0f)
			{
				QCPP_RETURNG(g::MGH_SQUADS_ + 167); return;
			}
		}
		if (__indexg < 175.0f)
		{
			if (__indexg < 172.0f)
			{
				if (__indexg < 169.0f)
				{
					QCPP_RETURNG(g::MGH_SQUADS_ + 168); return;
				}
				if (__indexg < 170.0f)
				{
					QCPP_RETURNG(g::MGH_SQUADS_ + 169); return;
				}
				if (__indexg < 171.0f)
				{
					QCPP_RETURNG(g::MGH_SQUADS_ + 170); return;
				}
			}
			if (__indexg < 172.0f)
			{
				QCPP_RETURNG(g::MGH_SQUADS_ + 171); return;
			}
			if (__indexg < 173.0f)
			{
				QCPP_RETURNG(g::MGH_SQUADS_ + 172); return;
			}
			if (__indexg < 174.0f)
			{
				QCPP_RETURNG(g::MGH_SQUADS_ + 173); return;
			}
		}
		if (__indexg < 178.0f)
		{
			if (__indexg < 175.0f)
			{
				QCPP_RETURNG(g::MGH_SQUADS_ + 174); return;
			}
			if (__indexg < 176.0f)
			{
				QCPP_RETURNG(g::MGH_SQUADS_ + 175); return;
			}
			if (__indexg < 177.0f)
			{
				QCPP_RETURNG(g::MGH_SQUADS_ + 176); return;
			}
		}
		if (__indexg < 178.0f)
		{
			QCPP_RETURNG(g::MGH_SQUADS_ + 177); return;
		}
		if (__indexg < 179.0f)
		{
			QCPP_RETURNG(g::MGH_SQUADS_ + 178); return;
		}
		if (__indexg < 180.0f)
		{
			QCPP_RETURNG(g::MGH_SQUADS_ + 179); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 180.0f));
	QCPP_RETURNG(g::MGH_SQUADS_ + 179); return;
}

// vr_mg_horde.qc:1161
void ArrayGet_MGH_WAVES (float __indexg)
{
	QCPP_ENTERF(24839, 2);
	// {
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 41.0f)
		{
			if (__indexg < 21.0f)
			{
				if (__indexg < 11.0f)
				{
					if (__indexg < 6.0f)
					{
						if (__indexg < 3.0f)
						{
							if (__indexg < 1.0f)
							{
								QCPP_RETURNG(g::MGH_WAVES_); return;
							}
							if (__indexg < 2.0f)
							{
								QCPP_RETURNG(g::MGH_WAVES_ + 1); return;
							}
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG(g::MGH_WAVES_ + 2); return;
						}
						if (__indexg < 4.0f)
						{
							QCPP_RETURNG(g::MGH_WAVES_ + 3); return;
						}
						if (__indexg < 5.0f)
						{
							QCPP_RETURNG(g::MGH_WAVES_ + 4); return;
						}
					}
					if (__indexg < 8.0f)
					{
						if (__indexg < 6.0f)
						{
							QCPP_RETURNG(g::MGH_WAVES_ + 5); return;
						}
						if (__indexg < 7.0f)
						{
							QCPP_RETURNG(g::MGH_WAVES_ + 6); return;
						}
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG(g::MGH_WAVES_ + 7); return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG(g::MGH_WAVES_ + 8); return;
					}
					if (__indexg < 10.0f)
					{
						QCPP_RETURNG(g::MGH_WAVES_ + 9); return;
					}
				}
				if (__indexg < 16.0f)
				{
					if (__indexg < 13.0f)
					{
						if (__indexg < 11.0f)
						{
							QCPP_RETURNG(g::MGH_WAVES_ + 10); return;
						}
						if (__indexg < 12.0f)
						{
							QCPP_RETURNG(g::MGH_WAVES_ + 11); return;
						}
					}
					if (__indexg < 13.0f)
					{
						QCPP_RETURNG(g::MGH_WAVES_ + 12); return;
					}
					if (__indexg < 14.0f)
					{
						QCPP_RETURNG(g::MGH_WAVES_ + 13); return;
					}
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG(g::MGH_WAVES_ + 14); return;
					}
				}
				if (__indexg < 18.0f)
				{
					if (__indexg < 16.0f)
					{
						QCPP_RETURNG(g::MGH_WAVES_ + 15); return;
					}
					if (__indexg < 17.0f)
					{
						QCPP_RETURNG(g::MGH_WAVES_ + 16); return;
					}
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG(g::MGH_WAVES_ + 17); return;
				}
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG(g::MGH_WAVES_ + 18); return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG(g::MGH_WAVES_ + 19); return;
				}
			}
			if (__indexg < 31.0f)
			{
				if (__indexg < 26.0f)
				{
					if (__indexg < 23.0f)
					{
						if (__indexg < 21.0f)
						{
							QCPP_RETURNG(g::MGH_WAVES_ + 20); return;
						}
						if (__indexg < 22.0f)
						{
							QCPP_RETURNG(g::MGH_WAVES_ + 21); return;
						}
					}
					if (__indexg < 23.0f)
					{
						QCPP_RETURNG(g::MGH_WAVES_ + 22); return;
					}
					if (__indexg < 24.0f)
					{
						QCPP_RETURNG(g::MGH_WAVES_ + 23); return;
					}
					if (__indexg < 25.0f)
					{
						QCPP_RETURNG(g::MGH_WAVES_ + 24); return;
					}
				}
				if (__indexg < 28.0f)
				{
					if (__indexg < 26.0f)
					{
						QCPP_RETURNG(g::MGH_WAVES_ + 25); return;
					}
					if (__indexg < 27.0f)
					{
						QCPP_RETURNG(g::MGH_WAVES_ + 26); return;
					}
				}
				if (__indexg < 28.0f)
				{
					QCPP_RETURNG(g::MGH_WAVES_ + 27); return;
				}
				if (__indexg < 29.0f)
				{
					QCPP_RETURNG(g::MGH_WAVES_ + 28); return;
				}
				if (__indexg < 30.0f)
				{
					QCPP_RETURNG(g::MGH_WAVES_ + 29); return;
				}
			}
			if (__indexg < 36.0f)
			{
				if (__indexg < 33.0f)
				{
					if (__indexg < 31.0f)
					{
						QCPP_RETURNG(g::MGH_WAVES_ + 30); return;
					}
					if (__indexg < 32.0f)
					{
						QCPP_RETURNG(g::MGH_WAVES_ + 31); return;
					}
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG(g::MGH_WAVES_ + 32); return;
				}
				if (__indexg < 34.0f)
				{
					QCPP_RETURNG(g::MGH_WAVES_ + 33); return;
				}
				if (__indexg < 35.0f)
				{
					QCPP_RETURNG(g::MGH_WAVES_ + 34); return;
				}
			}
			if (__indexg < 38.0f)
			{
				if (__indexg < 36.0f)
				{
					QCPP_RETURNG(g::MGH_WAVES_ + 35); return;
				}
				if (__indexg < 37.0f)
				{
					QCPP_RETURNG(g::MGH_WAVES_ + 36); return;
				}
			}
			if (__indexg < 38.0f)
			{
				QCPP_RETURNG(g::MGH_WAVES_ + 37); return;
			}
			if (__indexg < 39.0f)
			{
				QCPP_RETURNG(g::MGH_WAVES_ + 38); return;
			}
			if (__indexg < 40.0f)
			{
				QCPP_RETURNG(g::MGH_WAVES_ + 39); return;
			}
		}
		if (__indexg < 61.0f)
		{
			if (__indexg < 51.0f)
			{
				if (__indexg < 46.0f)
				{
					if (__indexg < 43.0f)
					{
						if (__indexg < 41.0f)
						{
							QCPP_RETURNG(g::MGH_WAVES_ + 40); return;
						}
						if (__indexg < 42.0f)
						{
							QCPP_RETURNG(g::MGH_WAVES_ + 41); return;
						}
					}
					if (__indexg < 43.0f)
					{
						QCPP_RETURNG(g::MGH_WAVES_ + 42); return;
					}
					if (__indexg < 44.0f)
					{
						QCPP_RETURNG(g::MGH_WAVES_ + 43); return;
					}
					if (__indexg < 45.0f)
					{
						QCPP_RETURNG(g::MGH_WAVES_ + 44); return;
					}
				}
				if (__indexg < 48.0f)
				{
					if (__indexg < 46.0f)
					{
						QCPP_RETURNG(g::MGH_WAVES_ + 45); return;
					}
					if (__indexg < 47.0f)
					{
						QCPP_RETURNG(g::MGH_WAVES_ + 46); return;
					}
				}
				if (__indexg < 48.0f)
				{
					QCPP_RETURNG(g::MGH_WAVES_ + 47); return;
				}
				if (__indexg < 49.0f)
				{
					QCPP_RETURNG(g::MGH_WAVES_ + 48); return;
				}
				if (__indexg < 50.0f)
				{
					QCPP_RETURNG(g::MGH_WAVES_ + 49); return;
				}
			}
			if (__indexg < 56.0f)
			{
				if (__indexg < 53.0f)
				{
					if (__indexg < 51.0f)
					{
						QCPP_RETURNG(g::MGH_WAVES_ + 50); return;
					}
					if (__indexg < 52.0f)
					{
						QCPP_RETURNG(g::MGH_WAVES_ + 51); return;
					}
				}
				if (__indexg < 53.0f)
				{
					QCPP_RETURNG(g::MGH_WAVES_ + 52); return;
				}
				if (__indexg < 54.0f)
				{
					QCPP_RETURNG(g::MGH_WAVES_ + 53); return;
				}
				if (__indexg < 55.0f)
				{
					QCPP_RETURNG(g::MGH_WAVES_ + 54); return;
				}
			}
			if (__indexg < 58.0f)
			{
				if (__indexg < 56.0f)
				{
					QCPP_RETURNG(g::MGH_WAVES_ + 55); return;
				}
				if (__indexg < 57.0f)
				{
					QCPP_RETURNG(g::MGH_WAVES_ + 56); return;
				}
			}
			if (__indexg < 58.0f)
			{
				QCPP_RETURNG(g::MGH_WAVES_ + 57); return;
			}
			if (__indexg < 59.0f)
			{
				QCPP_RETURNG(g::MGH_WAVES_ + 58); return;
			}
			if (__indexg < 60.0f)
			{
				QCPP_RETURNG(g::MGH_WAVES_ + 59); return;
			}
		}
		if (__indexg < 71.0f)
		{
			if (__indexg < 66.0f)
			{
				if (__indexg < 63.0f)
				{
					if (__indexg < 61.0f)
					{
						QCPP_RETURNG(g::MGH_WAVES_ + 60); return;
					}
					if (__indexg < 62.0f)
					{
						QCPP_RETURNG(g::MGH_WAVES_ + 61); return;
					}
				}
				if (__indexg < 63.0f)
				{
					QCPP_RETURNG(g::MGH_WAVES_ + 62); return;
				}
				if (__indexg < 64.0f)
				{
					QCPP_RETURNG(g::MGH_WAVES_ + 63); return;
				}
				if (__indexg < 65.0f)
				{
					QCPP_RETURNG(g::MGH_WAVES_ + 64); return;
				}
			}
			if (__indexg < 68.0f)
			{
				if (__indexg < 66.0f)
				{
					QCPP_RETURNG(g::MGH_WAVES_ + 65); return;
				}
				if (__indexg < 67.0f)
				{
					QCPP_RETURNG(g::MGH_WAVES_ + 66); return;
				}
			}
			if (__indexg < 68.0f)
			{
				QCPP_RETURNG(g::MGH_WAVES_ + 67); return;
			}
			if (__indexg < 69.0f)
			{
				QCPP_RETURNG(g::MGH_WAVES_ + 68); return;
			}
			if (__indexg < 70.0f)
			{
				QCPP_RETURNG(g::MGH_WAVES_ + 69); return;
			}
		}
		if (__indexg < 76.0f)
		{
			if (__indexg < 73.0f)
			{
				if (__indexg < 71.0f)
				{
					QCPP_RETURNG(g::MGH_WAVES_ + 70); return;
				}
				if (__indexg < 72.0f)
				{
					QCPP_RETURNG(g::MGH_WAVES_ + 71); return;
				}
			}
			if (__indexg < 73.0f)
			{
				QCPP_RETURNG(g::MGH_WAVES_ + 72); return;
			}
			if (__indexg < 74.0f)
			{
				QCPP_RETURNG(g::MGH_WAVES_ + 73); return;
			}
			if (__indexg < 75.0f)
			{
				QCPP_RETURNG(g::MGH_WAVES_ + 74); return;
			}
		}
		if (__indexg < 78.0f)
		{
			if (__indexg < 76.0f)
			{
				QCPP_RETURNG(g::MGH_WAVES_ + 75); return;
			}
			if (__indexg < 77.0f)
			{
				QCPP_RETURNG(g::MGH_WAVES_ + 76); return;
			}
		}
		if (__indexg < 78.0f)
		{
			QCPP_RETURNG(g::MGH_WAVES_ + 77); return;
		}
		if (__indexg < 79.0f)
		{
			QCPP_RETURNG(g::MGH_WAVES_ + 78); return;
		}
		if (__indexg < 80.0f)
		{
			QCPP_RETURNG(g::MGH_WAVES_ + 79); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 80.0f));
	QCPP_RETURNG(g::MGH_WAVES_ + 79); return;
}


// vr_mg_horde.qc:67
float MGH_HordeGetPlayersAlive ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_HordeGetPlayersAlive, 5);
	float playercount;
	int e;
	// local float playercount = 0;
	playercount = 0.0f;
	// e = VR_Player();
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if (e.health > 0)
		if (E(e)->health > 0.0f)
		{
			// if (e.flags & FL_CLIENT)
			if ((float)((int)E(e)->flags & (int)G->FL_CLIENT_) != 0.0f)
			{
				// playercount++;
				playercount = playercount + 1.0f;
				// else
				// dprint("Player is no longer a client!\n");
			}
			else
			{
				QBUILTIN(qb::dprint, QSTR(55540, "Player is no longer a client!\n"));
				// e = VR_NextPlayer(e);
			}
		}
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(53483, "player"));
	}
	// }
	// dprint("there are ");
	QBUILTIN(qb::dprint, QSTR(55541, "there are "));
	// dprint(ftos(playercount));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, playercount));
	// dprint(" players alive.\n");
	QBUILTIN(qb::dprint, QSTR(55542, " players alive.\n"));
	// return playercount;
	return playercount;
}

// vr_mg_horde.qc:100
float MGH_HordeGetMonstersAlive ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_HordeGetMonstersAlive, 5);
	float monstercount, t0;
	int t1 = I(80529); // (read before written on a path: the VM's slot)
	int e;
	// local float monstercount = 0;
	monstercount = 0.0f;
	// e = find(world, MGH_category, "monster");
	e = QBUILTINI(qb::find, G->world, fld::MGH_category, QSTR(55539, "monster"));
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if ((e.health > 0) && (e.classname != "monster_zombie"))
		t0 = E(e)->health > 0.0f;
		if (QI(t0))
		{
			t1 = QI(QCPP_SNE(E(e)->classname, QSTR(53635, "monster_zombie")));
		}
		if (t0 && QF(t1))
		{
			// monstercount++;
			monstercount = monstercount + 1.0f;
		}
		// e = find(e, MGH_category, "monster");
		e = QBUILTINI(qb::find, e, fld::MGH_category, QSTR(55539, "monster"));
	}
	// }
	// dprint("verification count. There are ");
	QBUILTIN(qb::dprint, QSTR(55543, "verification count. There are "));
	// dprint(ftos(monstercount));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, monstercount));
	// dprint(" monsters alive.\n");
	QBUILTIN(qb::dprint, QSTR(55544, " monsters alive.\n"));
	// return monstercount;
	return monstercount;
}

// vr_mg_horde.qc:128
int MGH_HordeFindTarget ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_HordeFindTarget, 1);
	float playercount, rcount;
	int e;
	// local float playercount = MGH_HordeGetPlayersAlive();
	playercount = qc::MGH_HordeGetPlayersAlive();
	// if (playercount == 0)
	if (playercount == 0.0f)
	{
		// return world;
		return G->world.ofs ();
	}
	// rcount = random() * playercount;
	rcount = qbi::random() * playercount;
	// playercount = 0; // reset for new count
	playercount = 0.0f;
	// e = VR_Player();
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if (e.health > 0)
		if (E(e)->health > 0.0f)
		{
			// playercount++;
			playercount = playercount + 1.0f;
		}
		// if ((rcount <= playercount) && !(e.flags & FL_NOTARGET))
		if (rcount <= playercount && !(float)((int)E(e)->flags & (int)G->VR_HANDGUARD_MAIN_))
		{
			// return e;
			return e;
		}
		// e = VR_NextPlayer(e);
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(53483, "player"));
	}
	// }
	// return world;
	return G->world.ofs ();
}

// vr_mg_horde.qc:159
void MGH_monster_start_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_monster_start_use, 4);
	const Ent self = game::self ();
	// if (self.spawnflags & MGH_START_OFF)
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - MGH_START_OFF;
		self.set (&qfields::spawnflags, self->spawnflags - G->TRUE_);
		// };
		return;
	}
	// self.spawnflags = self.spawnflags + MGH_START_OFF;
	self.set (&qfields::spawnflags, self->spawnflags + G->TRUE_);
	// };
}

/*QUAKED info_monster_start (1 0 0) (-80 -80 0) (80 80 128) START_OFF SKIP_BLOCK_CHECK
if targeted, it will toggle between on or off, like lights
*/
// vr_mg_horde.qc:167
void info_monster_start ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_monster_start, 1);
	const Ent self = game::self ();
	float t0;
	// if(!MG1_Campaign()) { remove(self); return; }
	t0 = qc::MG1_Campaign();
	if (!QI(t0))
	{
		QBUILTIN(qb::remove, G->self);
		return;
	}
	// self.wait = FALSE; // used for checking if this is a valid spawn
	self.set (&qfields::wait, 0.0f);
	// self.use = MGH_monster_start_use;
	self.set (&qfields::use, G->MGH_monster_start_use);
	// setorigin (self, self.origin);
	QBUILTIN(qb::setorigin, G->self, self->origin);
	// setsize(self, '-80 -80 0', '80 80 128');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-80.0f, -80.0f, 0.0f), glm::vec3(80.0f, 80.0f, 128.0f));
	// };
}

// vr_mg_horde.qc:176
void info_monster_start_ranged ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_monster_start_ranged, 1);
	const Ent self = game::self ();
	float t0;
	// if(!MG1_Campaign()) { remove(self); return; }
	t0 = qc::MG1_Campaign();
	if (!QI(t0))
	{
		QBUILTIN(qb::remove, G->self);
		return;
	}
	// self.wait = FALSE; // used for checking if this is a valid spawn
	self.set (&qfields::wait, 0.0f);
	// self.use = MGH_monster_start_use;
	self.set (&qfields::use, G->MGH_monster_start_use);
	// setorigin (self, self.origin);
	QBUILTIN(qb::setorigin, G->self, self->origin);
	// setsize(self, '-44 -44 0', '44 44 128');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-44.0f, -44.0f, 0.0f), glm::vec3(44.0f, 44.0f, 128.0f));
	// };
}

// vr_mg_horde.qc:185
void info_monster_start_flying ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_monster_start_flying, 1);
	const Ent self = game::self ();
	float t0;
	// if(!MG1_Campaign()) { remove(self); return; }
	t0 = qc::MG1_Campaign();
	if (!QI(t0))
	{
		QBUILTIN(qb::remove, G->self);
		return;
	}
	// self.wait = FALSE; // used for checking if this is a valid spawn
	self.set (&qfields::wait, 0.0f);
	// self.use = MGH_monster_start_use;
	self.set (&qfields::use, G->MGH_monster_start_use);
	// setorigin (self, self.origin);
	QBUILTIN(qb::setorigin, G->self, self->origin);
	// setsize(self, '-80 -80 0', '80 80 128');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-80.0f, -80.0f, 0.0f), glm::vec3(80.0f, 80.0f, 128.0f));
	// };
}

// vr_mg_horde.qc:194
void info_monster_start_boss ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_monster_start_boss, 1);
	const Ent self = game::self ();
	float t0;
	// if(!MG1_Campaign()) { remove(self); return; }
	t0 = qc::MG1_Campaign();
	if (!QI(t0))
	{
		QBUILTIN(qb::remove, G->self);
		return;
	}
	// self.wait = FALSE; // used for checking if this is a valid spawn
	self.set (&qfields::wait, 0.0f);
	// self.use = MGH_monster_start_use;
	self.set (&qfields::use, G->MGH_monster_start_use);
	// setorigin (self, self.origin);
	QBUILTIN(qb::setorigin, G->self, self->origin);
	// setsize(self, '-44 -44 0', '44 44 128');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-44.0f, -44.0f, 0.0f), glm::vec3(44.0f, 44.0f, 128.0f));
	// };
}

// vr_mg_horde.qc:204
void info_horde_ammo ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_horde_ammo, 1);
	const Ent self = game::self ();
	float t0, t1;
	// if(!MG1_Campaign()) { remove(self); return; }
	t0 = qc::MG1_Campaign();
	if (!QI(t0))
	{
		QBUILTIN(qb::remove, G->self);
		return;
	}
	// self.think = MGH_SpawnAmmo;
	self.set (&qfields::think, G->MGH_SpawnAmmo);
	// self.nextthink = time + MGH_HORDE_START_DELAY + random() * 3;
	t0 = G->time + G->MOVETYPE_BOUNCE_;
	t1 = qbi::random() * 3.0f;
	t0 = t0 + t1;
	self.set (&qfields::nextthink, t0);
	// };
}

// vr_mg_horde.qc:213
void info_horde_item ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_horde_item, 1);
	const Ent self = game::self ();
	float t0;
	// if(!MG1_Campaign()) { remove(self); return; }
	t0 = qc::MG1_Campaign();
	if (!QI(t0))
	{
		QBUILTIN(qb::remove, G->self);
		return;
	}
	// self.wait = FALSE;
	self.set (&qfields::wait, 0.0f);
	// };
}

// vr_mg_horde.qc:225
void info_horde_key ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_horde_key, 1);
	const Ent self = game::self ();
	float t0;
	// if(!MG1_Campaign()) { remove(self); return; }
	t0 = qc::MG1_Campaign();
	if (!QI(t0))
	{
		QBUILTIN(qb::remove, G->self);
		return;
	}
	// self.wait = FALSE;
	self.set (&qfields::wait, 0.0f);
	// };
}

// vr_mg_horde.qc:231
void MGH_PrecacheMonsters ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_PrecacheMonsters, 2);
	// precache_model ("progs/knight.mdl");
	QBUILTIN(qb::precache_model, QSTR(55473, "progs/knight.mdl"));
	// precache_model ("progs/h_knight.mdl");
	QBUILTIN(qb::precache_model, QSTR(53711, "progs/h_knight.mdl"));
	// precache_sound ("knight/kdeath.wav");
	QBUILTIN(qb::precache_sound, QSTR(55557, "knight/kdeath.wav"));
	// precache_sound ("knight/khurt.wav");
	QBUILTIN(qb::precache_sound, QSTR(55558, "knight/khurt.wav"));
	// precache_sound ("knight/ksight.wav");
	QBUILTIN(qb::precache_sound, QSTR(53629, "knight/ksight.wav"));
	// precache_sound ("knight/sword1.wav");
	QBUILTIN(qb::precache_sound, QSTR(54513, "knight/sword1.wav"));
	// precache_sound ("knight/sword2.wav");
	QBUILTIN(qb::precache_sound, QSTR(54237, "knight/sword2.wav"));
	// precache_sound ("knight/idle.wav");
	QBUILTIN(qb::precache_sound, QSTR(55559, "knight/idle.wav"));
	// precache_model ("progs/hknight.mdl");
	QBUILTIN(qb::precache_model, QSTR(55472, "progs/hknight.mdl"));
	// precache_model ("progs/k_spike.mdl");
	QBUILTIN(qb::precache_model, QSTR(55560, "progs/k_spike.mdl"));
	// precache_model ("progs/h_hellkn.mdl");
	QBUILTIN(qb::precache_model, QSTR(53710, "progs/h_hellkn.mdl"));
	// precache_sound ("hknight/attack1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55561, "hknight/attack1.wav"));
	// precache_sound ("hknight/death1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55562, "hknight/death1.wav"));
	// precache_sound ("hknight/pain1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55563, "hknight/pain1.wav"));
	// precache_sound ("hknight/sight1.wav");
	QBUILTIN(qb::precache_sound, QSTR(53639, "hknight/sight1.wav"));
	// precache_sound ("hknight/hit.wav");  // used by C code, so don't sound2
	QBUILTIN(qb::precache_sound, QSTR(55564, "hknight/hit.wav"));
	// precache_sound ("hknight/slash1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55565, "hknight/slash1.wav"));
	// precache_sound ("hknight/idle.wav");
	QBUILTIN(qb::precache_sound, QSTR(55566, "hknight/idle.wav"));
	// precache_sound ("hknight/grunt.wav");
	QBUILTIN(qb::precache_sound, QSTR(55567, "hknight/grunt.wav"));
	// precache_sound ("knight/sword1.wav");
	QBUILTIN(qb::precache_sound, QSTR(54513, "knight/sword1.wav"));
	// precache_sound ("knight/sword2.wav");
	QBUILTIN(qb::precache_sound, QSTR(54237, "knight/sword2.wav"));
	// precache_model ("progs/h_dog.mdl");
	QBUILTIN(qb::precache_model, QSTR(53707, "progs/h_dog.mdl"));
	// precache_model ("progs/dog.mdl");
	QBUILTIN(qb::precache_model, QSTR(55469, "progs/dog.mdl"));
	// precache_sound ("dog/dattack1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55568, "dog/dattack1.wav"));
	// precache_sound ("dog/ddeath.wav");
	QBUILTIN(qb::precache_sound, QSTR(55569, "dog/ddeath.wav"));
	// precache_sound ("dog/dpain1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55570, "dog/dpain1.wav"));
	// precache_sound ("dog/dsight.wav");
	QBUILTIN(qb::precache_sound, QSTR(53637, "dog/dsight.wav"));
	// precache_sound ("dog/idle.wav");
	QBUILTIN(qb::precache_sound, QSTR(55571, "dog/idle.wav"));
	// precache_model ("progs/demon.mdl");
	QBUILTIN(qb::precache_model, QSTR(55468, "progs/demon.mdl"));
	// precache_model ("progs/h_demon.mdl");
	QBUILTIN(qb::precache_model, QSTR(53708, "progs/h_demon.mdl"));
	// precache_sound ("demon/ddeath.wav");
	QBUILTIN(qb::precache_sound, QSTR(55572, "demon/ddeath.wav"));
	// precache_sound ("demon/dhit2.wav");
	QBUILTIN(qb::precache_sound, QSTR(55573, "demon/dhit2.wav"));
	// precache_sound ("demon/djump.wav");
	QBUILTIN(qb::precache_sound, QSTR(55574, "demon/djump.wav"));
	// precache_sound ("demon/dpain1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55575, "demon/dpain1.wav"));
	// precache_sound ("demon/idle1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55576, "demon/idle1.wav"));
	// precache_sound ("demon/sight2.wav");
	QBUILTIN(qb::precache_sound, QSTR(53632, "demon/sight2.wav"));
	// precache_model ("progs/ogre.mdl");
	QBUILTIN(qb::precache_model, QSTR(55360, "progs/ogre.mdl"));
	// precache_model ("progs/h_ogre.mdl");
	QBUILTIN(qb::precache_model, QSTR(53709, "progs/h_ogre.mdl"));
	// precache_model ("progs/grenade.mdl");
	QBUILTIN(qb::precache_model, QSTR(54214, "progs/grenade.mdl"));
	// precache_sound ("ogre/ogdrag.wav");
	QBUILTIN(qb::precache_sound, QSTR(53625, "ogre/ogdrag.wav"));
	// precache_sound ("ogre/ogdth.wav");
	QBUILTIN(qb::precache_sound, QSTR(55577, "ogre/ogdth.wav"));
	// precache_sound ("ogre/ogidle.wav");
	QBUILTIN(qb::precache_sound, QSTR(55578, "ogre/ogidle.wav"));
	// precache_sound ("ogre/ogidle2.wav");
	QBUILTIN(qb::precache_sound, QSTR(55579, "ogre/ogidle2.wav"));
	// precache_sound ("ogre/ogpain1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55580, "ogre/ogpain1.wav"));
	// precache_sound ("ogre/ogsawatk.wav");
	QBUILTIN(qb::precache_sound, QSTR(55581, "ogre/ogsawatk.wav"));
	// precache_sound ("ogre/ogwake.wav");
	QBUILTIN(qb::precache_sound, QSTR(53628, "ogre/ogwake.wav"));
	// precache_model ("progs/soldier.mdl");
	QBUILTIN(qb::precache_model, QSTR(55480, "progs/soldier.mdl"));
	// precache_model ("progs/h_guard.mdl");
	QBUILTIN(qb::precache_model, QSTR(53705, "progs/h_guard.mdl"));
	// precache_model ("progs/gib1.mdl");
	QBUILTIN(qb::precache_model, QSTR(53702, "progs/gib1.mdl"));
	// precache_model ("progs/gib2.mdl");
	QBUILTIN(qb::precache_model, QSTR(53703, "progs/gib2.mdl"));
	// precache_model ("progs/gib3.mdl");
	QBUILTIN(qb::precache_model, QSTR(53704, "progs/gib3.mdl"));
	// precache_sound ("soldier/death1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55582, "soldier/death1.wav"));
	// precache_sound ("soldier/idle.wav");
	QBUILTIN(qb::precache_sound, QSTR(55583, "soldier/idle.wav"));
	// precache_sound ("soldier/pain1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55584, "soldier/pain1.wav"));
	// precache_sound ("soldier/pain2.wav");
	QBUILTIN(qb::precache_sound, QSTR(55585, "soldier/pain2.wav"));
	// precache_sound ("soldier/sattck1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55586, "soldier/sattck1.wav"));
	// precache_sound ("soldier/sight1.wav");
	QBUILTIN(qb::precache_sound, QSTR(53652, "soldier/sight1.wav"));
	// precache_sound ("player/udeath.wav");  // gib death
	QBUILTIN(qb::precache_sound, QSTR(53745, "player/udeath.wav"));
	// precache_model ("progs/enforcer.mdl");
	QBUILTIN(qb::precache_model, QSTR(55470, "progs/enforcer.mdl"));
	// precache_model ("progs/h_mega.mdl");
	QBUILTIN(qb::precache_model, QSTR(53706, "progs/h_mega.mdl"));
	// precache_model ("progs/laser.mdl");
	QBUILTIN(qb::precache_model, QSTR(55587, "progs/laser.mdl"));
	// precache_sound ("enforcer/death1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55588, "enforcer/death1.wav"));
	// precache_sound ("enforcer/enfire.wav");
	QBUILTIN(qb::precache_sound, QSTR(55589, "enforcer/enfire.wav"));
	// precache_sound ("enforcer/enfstop.wav");
	QBUILTIN(qb::precache_sound, QSTR(55590, "enforcer/enfstop.wav"));
	// precache_sound ("enforcer/idle1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55591, "enforcer/idle1.wav"));
	// precache_sound ("enforcer/pain1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55592, "enforcer/pain1.wav"));
	// precache_sound ("enforcer/pain2.wav");
	QBUILTIN(qb::precache_sound, QSTR(55593, "enforcer/pain2.wav"));
	// precache_sound ("enforcer/sight1.wav");
	QBUILTIN(qb::precache_sound, QSTR(53647, "enforcer/sight1.wav"));
	// precache_sound ("enforcer/sight2.wav");
	QBUILTIN(qb::precache_sound, QSTR(53648, "enforcer/sight2.wav"));
	// precache_sound ("enforcer/sight3.wav");
	QBUILTIN(qb::precache_sound, QSTR(53649, "enforcer/sight3.wav"));
	// precache_sound ("enforcer/sight4.wav");
	QBUILTIN(qb::precache_sound, QSTR(53650, "enforcer/sight4.wav"));
	// precache_model ("progs/shambler.mdl");
	QBUILTIN(qb::precache_model, QSTR(55478, "progs/shambler.mdl"));
	// precache_model ("progs/s_light.mdl");
	QBUILTIN(qb::precache_model, QSTR(55594, "progs/s_light.mdl"));
	// precache_model ("progs/h_shams.mdl");
	QBUILTIN(qb::precache_model, QSTR(53716, "progs/h_shams.mdl"));
	// precache_model ("progs/bolt.mdl");
	QBUILTIN(qb::precache_model, QSTR(55595, "progs/bolt.mdl"));
	// precache_sound ("shambler/sattck1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55596, "shambler/sattck1.wav"));
	// precache_sound ("shambler/sboom.wav");
	QBUILTIN(qb::precache_sound, QSTR(55597, "shambler/sboom.wav"));
	// precache_sound ("shambler/sdeath.wav");
	QBUILTIN(qb::precache_sound, QSTR(55598, "shambler/sdeath.wav"));
	// precache_sound ("shambler/shurt2.wav");
	QBUILTIN(qb::precache_sound, QSTR(55599, "shambler/shurt2.wav"));
	// precache_sound ("shambler/sidle.wav");
	QBUILTIN(qb::precache_sound, QSTR(55600, "shambler/sidle.wav"));
	// precache_sound ("shambler/ssight.wav");
	QBUILTIN(qb::precache_sound, QSTR(53631, "shambler/ssight.wav"));
	// precache_sound ("shambler/melee1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55601, "shambler/melee1.wav"));
	// precache_sound ("shambler/melee2.wav");
	QBUILTIN(qb::precache_sound, QSTR(55602, "shambler/melee2.wav"));
	// precache_sound ("shambler/smack.wav");
	QBUILTIN(qb::precache_sound, QSTR(55603, "shambler/smack.wav"));
	// precache_model ("progs/shalrath.mdl");
	QBUILTIN(qb::precache_model, QSTR(55477, "progs/shalrath.mdl"));
	// precache_model ("progs/h_shal.mdl");
	QBUILTIN(qb::precache_model, QSTR(53715, "progs/h_shal.mdl"));
	// precache_model ("progs/v_spike.mdl");
	QBUILTIN(qb::precache_model, QSTR(55604, "progs/v_spike.mdl"));
	// precache_sound ("shalrath/attack.wav");
	QBUILTIN(qb::precache_sound, QSTR(55605, "shalrath/attack.wav"));
	// precache_sound ("shalrath/attack2.wav");
	QBUILTIN(qb::precache_sound, QSTR(55606, "shalrath/attack2.wav"));
	// precache_sound ("shalrath/death.wav");
	QBUILTIN(qb::precache_sound, QSTR(55607, "shalrath/death.wav"));
	// precache_sound ("shalrath/idle.wav");
	QBUILTIN(qb::precache_sound, QSTR(55608, "shalrath/idle.wav"));
	// precache_sound ("shalrath/pain.wav");
	QBUILTIN(qb::precache_sound, QSTR(55609, "shalrath/pain.wav"));
	// precache_sound ("shalrath/sight.wav");
	QBUILTIN(qb::precache_sound, QSTR(53654, "shalrath/sight.wav"));
	// precache_model ("progs/wizard.mdl");
	QBUILTIN(qb::precache_model, QSTR(55481, "progs/wizard.mdl"));
	// precache_model ("progs/h_wizard.mdl");
	QBUILTIN(qb::precache_model, QSTR(53717, "progs/h_wizard.mdl"));
	// precache_model ("progs/w_spike.mdl");
	QBUILTIN(qb::precache_model, QSTR(53531, "progs/w_spike.mdl"));
	// precache_sound ("wizard/hit.wav");  // used by c code
	QBUILTIN(qb::precache_sound, QSTR(55610, "wizard/hit.wav"));
	// precache_sound ("wizard/wattack.wav");
	QBUILTIN(qb::precache_sound, QSTR(53532, "wizard/wattack.wav"));
	// precache_sound ("wizard/wdeath.wav");
	QBUILTIN(qb::precache_sound, QSTR(55611, "wizard/wdeath.wav"));
	// precache_sound ("wizard/widle1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55612, "wizard/widle1.wav"));
	// precache_sound ("wizard/widle2.wav");
	QBUILTIN(qb::precache_sound, QSTR(55613, "wizard/widle2.wav"));
	// precache_sound ("wizard/wpain.wav");
	QBUILTIN(qb::precache_sound, QSTR(55614, "wizard/wpain.wav"));
	// precache_sound ("wizard/wsight.wav");
	QBUILTIN(qb::precache_sound, QSTR(53634, "wizard/wsight.wav"));
	// precache_model ("progs/zombie.mdl");
	QBUILTIN(qb::precache_model, QSTR(55615, "progs/zombie.mdl"));
	// precache_model ("progs/h_zombie.mdl");
	QBUILTIN(qb::precache_model, QSTR(53720, "progs/h_zombie.mdl"));
	// precache_model ("progs/zom_gib.mdl");
	QBUILTIN(qb::precache_model, QSTR(55616, "progs/zom_gib.mdl"));
	// precache_sound ("zombie/z_idle.wav");
	QBUILTIN(qb::precache_sound, QSTR(53636, "zombie/z_idle.wav"));
	// precache_sound ("zombie/z_idle1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55617, "zombie/z_idle1.wav"));
	// precache_sound ("zombie/z_shot1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55618, "zombie/z_shot1.wav"));
	// precache_sound ("zombie/z_gib.wav");
	QBUILTIN(qb::precache_sound, QSTR(55619, "zombie/z_gib.wav"));
	// precache_sound ("zombie/z_pain.wav");
	QBUILTIN(qb::precache_sound, QSTR(55620, "zombie/z_pain.wav"));
	// precache_sound ("zombie/z_pain1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55621, "zombie/z_pain1.wav"));
	// precache_sound ("zombie/z_fall.wav");
	QBUILTIN(qb::precache_sound, QSTR(55622, "zombie/z_fall.wav"));
	// precache_sound ("zombie/z_miss.wav");
	QBUILTIN(qb::precache_sound, QSTR(55197, "zombie/z_miss.wav"));
	// precache_sound ("zombie/z_hit.wav");
	QBUILTIN(qb::precache_sound, QSTR(55623, "zombie/z_hit.wav"));
	// precache_sound ("zombie/idle_w2.wav");
	QBUILTIN(qb::precache_sound, QSTR(55624, "zombie/idle_w2.wav"));
	// precache_model ("maps/b_shell1.bsp");
	QBUILTIN(qb::precache_model, QSTR(53950, "maps/b_shell1.bsp"));
	// precache_model ("maps/b_shell0.bsp");
	QBUILTIN(qb::precache_model, QSTR(53949, "maps/b_shell0.bsp"));
	// precache_model ("maps/b_nail1.bsp");
	QBUILTIN(qb::precache_model, QSTR(53955, "maps/b_nail1.bsp"));
	// precache_model ("maps/b_nail0.bsp");
	QBUILTIN(qb::precache_model, QSTR(53954, "maps/b_nail0.bsp"));
	// precache_model ("maps/b_rock1.bsp");
	QBUILTIN(qb::precache_model, QSTR(53959, "maps/b_rock1.bsp"));
	// precache_model ("maps/b_rock0.bsp");
	QBUILTIN(qb::precache_model, QSTR(53958, "maps/b_rock0.bsp"));
	// precache_model ("maps/b_batt1.bsp");
	QBUILTIN(qb::precache_model, QSTR(53962, "maps/b_batt1.bsp"));
	// precache_model ("maps/b_batt0.bsp");
	QBUILTIN(qb::precache_model, QSTR(53963, "maps/b_batt0.bsp"));
	// precache_model("maps/b_bh10.bsp"); // rotten health
	QBUILTIN(qb::precache_model, QSTR(53883, "maps/b_bh10.bsp"));
	// precache_sound("items/r_item1.wav");
	QBUILTIN(qb::precache_sound, QSTR(53884, "items/r_item1.wav"));
	// precache_model("maps/b_bh25.bsp"); // regular health
	QBUILTIN(qb::precache_model, QSTR(53893, "maps/b_bh25.bsp"));
	// precache_sound("items/health1.wav");
	QBUILTIN(qb::precache_sound, QSTR(53894, "items/health1.wav"));
	// precache_model ("progs/armor.mdl"); // regular armor
	QBUILTIN(qb::precache_model, QSTR(53922, "progs/armor.mdl"));
	// precache_model ("progs/quaddama.mdl");
	QBUILTIN(qb::precache_model, QSTR(54015, "progs/quaddama.mdl"));
	// precache_sound ("items/damage.wav");
	QBUILTIN(qb::precache_sound, QSTR(54016, "items/damage.wav"));
	// precache_sound ("items/damage2.wav");
	QBUILTIN(qb::precache_sound, QSTR(54017, "items/damage2.wav"));
	// precache_sound ("items/damage3.wav");
	QBUILTIN(qb::precache_sound, QSTR(53834, "items/damage3.wav"));
	// precache_model ("progs/invulner.mdl");
	QBUILTIN(qb::precache_model, QSTR(54002, "progs/invulner.mdl"));
	// precache_sound ("items/protect.wav");
	QBUILTIN(qb::precache_sound, QSTR(54003, "items/protect.wav"));
	// precache_sound ("items/protect2.wav");
	QBUILTIN(qb::precache_sound, QSTR(54004, "items/protect2.wav"));
	// precache_sound ("items/protect3.wav");
	QBUILTIN(qb::precache_sound, QSTR(53769, "items/protect3.wav"));
	// precache_sound("horde/nyom.wav");
	QBUILTIN(qb::precache_sound, QSTR(55625, "horde/nyom.wav"));
	// if (world.worldtype == 0 || world.worldtype == 3)
	if (E(G->world)->worldtype == 0.0f || E(G->world)->worldtype == 3.0f)
	{
		// precache_sound ("misc/medkey.wav");
		QBUILTIN(qb::precache_sound, QSTR(53967, "misc/medkey.wav"));
		// precache_model("progs/w_g_key.mdl"); // gold key
		QBUILTIN(qb::precache_model, QSTR(53982, "progs/w_g_key.mdl"));
		// precache_model("progs/w_s_key.mdl"); // silver key
		QBUILTIN(qb::precache_model, QSTR(53970, "progs/w_s_key.mdl"));
	}
	// if (world.worldtype == 1)
	if (E(G->world)->worldtype == 1.0f)
	{
		// precache_sound ("misc/runekey.wav");
		QBUILTIN(qb::precache_sound, QSTR(53968, "misc/runekey.wav"));
		// precache_model ("progs/m_g_key.mdl");
		QBUILTIN(qb::precache_model, QSTR(53984, "progs/m_g_key.mdl"));
		// precache_model ("progs/m_s_key.mdl");
		QBUILTIN(qb::precache_model, QSTR(53972, "progs/m_s_key.mdl"));
	}
	// if (world.worldtype == 2)
	if (E(G->world)->worldtype == 2.0f)
	{
		// precache_sound ("misc/basekey.wav");
		QBUILTIN(qb::precache_sound, QSTR(53969, "misc/basekey.wav"));
		// precache_model ("progs/b_g_key.mdl");
		QBUILTIN(qb::precache_model, QSTR(53986, "progs/b_g_key.mdl"));
		// precache_model ("progs/b_s_key.mdl");
		QBUILTIN(qb::precache_model, QSTR(53974, "progs/b_s_key.mdl"));
	}
	// };
}

// vr_mg_horde.qc:448
int MGH_SpawnMonster (int class_, glm::vec3 org, glm::vec3 v0)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_SpawnMonster, 2);
	float k;
	int manager, monster, kindSpawn;
	// entity manager = self, monster = spawn(); self = monster;
	manager = G->self.ofs ();
	monster = QBUILTINI(qb::spawn);
	G->self = Ent (monster);
	// monster.angles = temp_angles; setorigin(monster, org + '0 0 32');
	Ent (monster).set (&qfields::angles, v0);
	QBUILTIN(qb::setorigin, monster, org + glm::vec3(0.0f, 0.0f, 32.0f));
	// float k = VR_WaveKind_ByName(class); // (the wave kinds' table, vr_arena.qc: id's monsters' spawns)
	k = qc::VR_WaveKind_ByName(class_);
	// if(k < 0) { remove(monster); self = manager; return world; }
	if (k < 0.0f)
	{
		QBUILTIN(qb::remove, monster);
		G->self = Ent (manager);
		return G->world.ofs ();
	}
	// monster.classname = VR_WAVE_KINDS[k].classname;
	qc::ArrayGet_VR_WAVE_KINDS((k * 4.0f) + 1.0f);
	Ent (monster).set (&qfields::classname, game::Str (I(OFS_RETURN)));
	// void() kindSpawn = VR_WAVE_KINDS[k].spawn;
	kindSpawn = (qc::ArrayGet_VR_WAVE_KINDS((k * 4.0f) + 2.0f), I(OFS_RETURN));
	// kindSpawn();
	QCALLD(kindSpawn);
	// monster.MGH_category = MGH_CATEGORY_MONSTER;
	Ent (monster).set (&qfields::MGH_category, game::Str (G->MGH_CATEGORY_MONSTER_));
	// monster.MGH_start = monster.think;
	Ent (monster).set (&qfields::MGH_start, E(monster)->think);
	// monster.think = MGH_MonsterStart; monster.nextthink = time + 0.1;
	Ent (monster).set (&qfields::think, G->MGH_MonsterStart);
	Ent (monster).set (&qfields::nextthink, G->time + 0.100000001f);
	// monster.owner = manager;
	Ent (monster).set (&qfields::owner, Ent (manager));
	// if(class == "zombie") total_monsters--;
	if (QCPP_SEQ(class_, QSTR(55627, "zombie")))
	{
		G->total_monsters = G->total_monsters + -1.0f;
	}
	// self = manager; return monster;
	G->self = Ent (manager);
	return monster;
}

// vr_mg_horde.qc:463
void MGH_MonsterStart ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_MonsterStart, 2);
	// self.MGH_start();
	QCALLD(E(G->self)->MGH_start);
	// self.enemy = MGH_HordeFindTarget();
	I(OFS_RETURN) = qc::MGH_HordeFindTarget();
	game::self ().set (&qfields::enemy, Ent (I(OFS_RETURN)));
	// if(self.enemy) { self.think = FoundTarget; self.nextthink = time + 0.1; }
	if (E(G->self)->enemy)
	{
		game::self ().set (&qfields::think, G->FoundTarget);
		game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// };
}

// vr_mg_horde.qc:470
void MGH_horde_ammo_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_horde_ammo_touch, 3);
	float t2 = F(77502); // (read before written on a path: the VM's slot)
	float t3 = F(77503); // (read before written on a path: the VM's slot)
	int t0, t, t1;
	// if (other.classname != "player")
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player"))))
	{
		// return;
		return;
	}
	// if (other.health <= 0)
	if (E(G->other)->health <= 0.0f)
	{
		// return;
		return;
	}
	// if (VR_Run_RefusesEnt(self)) return; // QVR: Melee Only, no rounds (vr_run_meleeonly.qc)
	t1 = QI(qc::VR_Run_RefusesEnt(G->self.ofs ()) != 0.0f);
	if (t1)
	{
		return;
	}
	// if (((self.weapon == 1) && (other.ammo_shells >= VR_MaxAmmo(other, AID_SHELLS))) || // shotgun
	t1 = QI(E(G->self)->weapon == 1.0f);
	if (t1)
	{
		t2 = E(G->other)->ammo_shells;
		t2 = t2 >= qc::VR_MaxAmmo(G->other.ofs (), G->TRUE_);
	}
	t1 = QI(QF(t1) && t2);
	if (!t1)
	{
		// ((self.weapon == 2) && (other.ammo_nails >= VR_MaxAmmo(other, AID_NAILS))) || // nailgun
		t2 = E(G->self)->weapon == 2.0f;
		if (QI(t2))
		{
			t3 = E(G->other)->ammo_nails;
			t3 = t3 >= qc::VR_MaxAmmo(G->other.ofs (), G->VR_ATT_DAGGER_);
		}
		t2 = t2 && t3;
	}
	t1 = QI(QF(t1) || t2);
	if (!t1)
	{
		// ((self.weapon == 3) && (other.ammo_rockets >= VR_MaxAmmo(other, AID_ROCKETS))) || // rockets
		t2 = E(G->self)->weapon == 3.0f;
		if (QI(t2))
		{
			t3 = E(G->other)->ammo_rockets;
			t3 = t3 >= qc::VR_MaxAmmo(G->other.ofs (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		}
		t2 = t2 && t3;
	}
	t1 = QI(QF(t1) || t2);
	if (!t1)
	{
		// ((self.weapon == 4) && (other.ammo_cells >= VR_MaxAmmo(other, AID_CELLS)))) // cells
		t2 = E(G->self)->weapon == 4.0f;
		if (QI(t2))
		{
			t3 = E(G->other)->ammo_cells;
			t3 = t3 >= qc::VR_MaxAmmo(G->other.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		}
		t2 = t2 && t3;
	}
	if (QF(t1) || t2)
	{
		// return;
		return;
	}
	// sprint(other, "You got ");
	qc::sprint(G->other.ofs (), QSTR(53995, "You got "));
	// sprint(other, self.netname);
	qc::sprint(G->other.ofs (), QI(E(G->self)->netname.bits ()));
	// sprint(other, "\n");
	qc::sprint(G->other.ofs (), QSTR(53510, "\n"));
	// sound (other, CHAN_ITEM, "weapons/lock4.wav", 1, ATTN_NORM);
	qc::sound(G->other.ofs (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QSTR(53947, "weapons/lock4.wav"), 1.0f, G->TRUE_);
	// stuffcmd (other, "bf\n");
	qc::stuffcmd(G->other.ofs (), QSTR(53897, "bf\n"));
	// temp_player = VR_Player();
	t0 = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// while(temp_player)
	for (;;)
	{
		frame.loop (1);
		if (!t0) break;
		// if (temp_player.health > 0) // only give ammo to living players
		if (E(t0)->health > 0.0f)
		{
			// if (self.weapon == 1) // shotgun
			switch (qcpp_case(E(G->self)->weapon))
			{
			case 1:
				// temp_player.ammo_shells += self.aflag;
				t1 = QI(E(t0)->ammo_shells + E(G->self)->aflag);
				Ent (t0).set (&qfields::ammo_shells, QF(t1));
				// else if (self.weapon == 2) // spikes
				break;
			case 2:
				// temp_player.ammo_nails += self.aflag;
				t1 = QI(E(t0)->ammo_nails + E(G->self)->aflag);
				Ent (t0).set (&qfields::ammo_nails, QF(t1));
				// else if (self.weapon == 3) // rockets
				break;
			case 3:
				// temp_player.ammo_rockets += self.aflag;
				t1 = QI(E(t0)->ammo_rockets + E(G->self)->aflag);
				Ent (t0).set (&qfields::ammo_rockets, QF(t1));
				// else if (self.weapon == 4) // cells
				break;
			case 4:
				// temp_player.ammo_cells += self.aflag;
				t1 = QI(E(t0)->ammo_cells + E(G->self)->aflag);
				Ent (t0).set (&qfields::ammo_cells, QF(t1));
				break;
			}
			// t = other;
			t = G->other.ofs ();
			// other = temp_player;
			G->other = Ent (t0);
			// bound_other_ammo();
			qc::bound_other_ammo();
			// other = t;
			G->other = Ent (t);
			// t = self;
			t = G->self.ofs ();
			// self = temp_player;
			G->self = Ent (t0);
			// W_SetCurrentAmmo();
			qc::W_SetCurrentAmmo();
			// self = t;
			G->self = Ent (t);
		}
		// temp_player = VR_NextPlayer(temp_player);
		t0 = QBUILTINI(qb::find, t0, fld::classname, QSTR(53483, "player"));
	}
	// }
	// self.model = string_null;
	game::self ().set (&qfields::model, G->string_null);
	// self.solid = SOLID_NOT;
	game::self ().set (&qfields::solid, 0.0f);
	// self.MGH_pickup_spawn.think = MGH_SpawnAmmo;
	Ent (E(G->self)->MGH_pickup_spawn).set (&qfields::think, G->MGH_SpawnAmmo);
	// self.MGH_pickup_spawn.nextthink = time + MGH_HORDE_AMMO_RESPAWN_DELAY;
	Ent (E(G->self)->MGH_pickup_spawn).set (&qfields::nextthink, G->time + G->VR_MELEE_JUMP_);
	// VR_Carry_Forget(self); remove(self);
	qc::VR_Carry_Forget(G->self.ofs ());
	QBUILTIN(qb::remove, G->self);
	// };
}

// vr_mg_horde.qc:537
void MGH_horde_health_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_horde_health_touch, 3);
	const Ent self = game::self ();
	int t0;
	// if (other.classname != "player")
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player"))))
	{
		// return;
		return;
	}
	// if (!T_Heal(other, self.healamount, 0))
	t0 = QI(qc::T_Heal(G->other.ofs (), self->healamount, 0.0f));
	if (!t0)
	{
		// return;
		return;
	}
	// sprint(other, sprintf("You got %g health\n", self.healamount));
	QBUILTIN(qb::sprintf, QSTR(55628, "You got %g health\n"), self->healamount);
	qc::sprint(G->other.ofs (), QI(F(OFS_RETURN)));
	// sound(other, CHAN_ITEM, self.noise, 1, ATTN_NORM);
	qc::sound(G->other.ofs (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(self->noise.bits ()), 1.0f, G->TRUE_);
	// stuffcmd (other, "bf\n");
	qc::stuffcmd(G->other.ofs (), QSTR(53897, "bf\n"));
	// self.model = string_null;
	self.set (&qfields::model, G->string_null);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.MGH_pickup_spawn.wait = FALSE;
	Ent (self->MGH_pickup_spawn).set (&qfields::wait, 0.0f);
	// VR_Carry_Forget(self); remove(self);
	qc::VR_Carry_Forget(G->self.ofs ());
	QBUILTIN(qb::remove, G->self);
	// };
}

// vr_mg_horde.qc:557
void MGH_horde_armor_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_horde_armor_touch, 6);
	const Ent self = game::self ();
	float type, value, bit, ternary, ternary_77503, t0;
	// local float type = 0, value = 0, bit = 0;
	type = 0.0f;
	value = 0.0f;
	bit = 0.0f;
	// if (other.health <= 0)
	if (E(G->other)->health <= 0.0f)
	{
		// return;
		return;
	}
	// if (other.classname != "player")
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player"))))
	{
		// return;
		return;
	}
	// if (self.classname == "item_armor1")
	if (QCPP_SEQ(self->classname, QSTR(51088, "item_armor1")))
	{
		// type = 0.3;
		type = 0.300000012f;
		// value = 100;
		value = 100.0f;
		// bit = IT_ARMOR1;
		bit = G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_;
	}
	// if (self.classname == "item_armor2")
	if (QCPP_SEQ(self->classname, QSTR(51089, "item_armor2")))
	{
		// type = 0.6;
		type = 0.600000024f;
		// value = 150;
		value = 150.0f;
		// bit = IT_ARMOR2;
		bit = G->QVR_VRBITS0_HANDSTRACKED_;
	}
	// if (self.classname == "item_armorInv")
	if (QCPP_SEQ(self->classname, QSTR(51090, "item_armorInv")))
	{
		// type = 0.8;
		type = 0.800000012f;
		// value = 200;
		value = 200.0f;
		// bit = IT_ARMOR3;
		bit = G->FL_FORCEGRABBABLE_;
	}
	// if (other.armortype*other.armorvalue >= type*value)
	t0 = E(G->other)->armortype * E(G->other)->armorvalue;
	if (t0 >= (type * value))
	{
		// return;
		return;
	}
	// other.armortype = type;
	Ent (G->other).set (&qfields::armortype, type);
	// other.armorvalue = value;
	Ent (G->other).set (&qfields::armorvalue, value);
	// VR_ItemUtil_EntDelItem(other, IID_ARMOR1); VR_ItemUtil_EntDelItem(other, IID_ARMOR2); VR_ItemUtil_EntDelItem(other, IID_ARMOR3); VR_ItemUtil_EntAddItem(other, b
	qc::VR_ItemUtil_EntDelItem(G->other.ofs (), G->TRUE_);
	qc::VR_ItemUtil_EntDelItem(G->other.ofs (), G->VR_ATT_DAGGER_);
	qc::VR_ItemUtil_EntDelItem(G->other.ofs (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	if (bit == G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_)
	{
		ternary = G->TRUE_;
	}
	else
	{
		if (bit == G->QVR_VRBITS0_HANDSTRACKED_)
		{
			ternary_77503 = G->VR_ATT_DAGGER_;
		}
		else
		{
			ternary_77503 = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		}
		ternary = ternary_77503;
	}
	qc::VR_ItemUtil_EntAddItem(G->other.ofs (), ternary);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.model = string_null;
	self.set (&qfields::model, G->string_null);
	// sprint(other, "You got armor\n");
	qc::sprint(G->other.ofs (), QSTR(53899, "You got armor\n"));
	// sound(other, CHAN_ITEM, "items/armor1.wav", 1, ATTN_NORM);
	qc::sound(G->other.ofs (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QSTR(53900, "items/armor1.wav"), 1.0f, G->TRUE_);
	// stuffcmd (other, "bf\n");
	qc::stuffcmd(G->other.ofs (), QSTR(53897, "bf\n"));
	// self.MGH_pickup_spawn.wait = FALSE;
	Ent (self->MGH_pickup_spawn).set (&qfields::wait, 0.0f);
	// VR_Carry_Forget(self); remove(self);
	qc::VR_Carry_Forget(G->self.ofs ());
	QBUILTIN(qb::remove, G->self);
	// };
}

// vr_mg_horde.qc:601
void MGH_horde_print_keys ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_horde_print_keys, 2);
	// dprint(ftos(MGH_keys_silver));
	F(OFS_PARM0) = G->MGH_keys_silver;
	QCPP_BUILTIN(152743, 1, 23); // ftos
	F(OFS_PARM0) = F(OFS_RETURN);
	QCPP_BUILTIN(152745, 1, 22); // dprint
	// dprint(" silver keys : ");
	I(OFS_PARM0) = QSTR(55629, " silver keys : ");
	QCPP_BUILTIN(152747, 1, 22); // dprint
	// dprint(ftos(MGH_keys_gold));
	F(OFS_PARM0) = G->MGH_keys_gold;
	QCPP_BUILTIN(152749, 1, 23); // ftos
	F(OFS_PARM0) = F(OFS_RETURN);
	QCPP_BUILTIN(152751, 1, 22); // dprint
	// dprint(" gold keys\n");
	I(OFS_PARM0) = QSTR(55630, " gold keys\n");
	QCPP_BUILTIN(152753, 1, 22); // dprint
	// };
}

// vr_mg_horde.qc:609
void MGH_horde_set_keys (int p0)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_horde_set_keys, 3);
	float t0 = QF(p0);
	// VR_ItemUtil_EntDelItem(temp_player, IID_KEY1); VR_ItemUtil_EntDelItem(temp_player, IID_KEY2);
	qc::VR_ItemUtil_EntDelItem(QI(t0), G->AID_LAVA_NAILS_);
	qc::VR_ItemUtil_EntDelItem(QI(t0), G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// if (MGH_keys_silver > 0)
	if (G->MGH_keys_silver > 0.0f)
	{
		// VR_ItemUtil_EntAddItem(temp_player, IID_KEY1);
		qc::VR_ItemUtil_EntAddItem(QI(t0), G->AID_LAVA_NAILS_);
	}
	// if (MGH_keys_gold > 0)
	if (G->MGH_keys_gold > 0.0f)
	{
		// VR_ItemUtil_EntAddItem(temp_player, IID_KEY2);
		qc::VR_ItemUtil_EntAddItem(QI(t0), G->QVR_HS_RIGHT_HIP_HOLSTER_);
	}
	// };
}

// vr_mg_horde.qc:623
void MGH_horde_key_set_all (float key_item, float xGive)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_horde_key_set_all, 4);
	float ternary, ternary_77503;
	int t0;
	// temp_player = VR_Player();
	t0 = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// while (temp_player)
	for (;;)
	{
		frame.loop (1);
		if (!t0) break;
		// if (xGive)
		if (xGive != 0.0f)
		{
			// VR_ItemUtil_EntAddItem(temp_player, key_item == IT_KEY1 ? IID_KEY1 : IID_KEY2);
			if (key_item == G->SPAWNFLAG_SF_AI_BBOX_CHECK_)
			{
				ternary = G->AID_LAVA_NAILS_;
			}
			else
			{
				ternary = G->QVR_HS_RIGHT_HIP_HOLSTER_;
			}
			qc::VR_ItemUtil_EntAddItem(t0, ternary);
			// else
			// VR_ItemUtil_EntDelItem(temp_player, key_item == IT_KEY1 ? IID_KEY1 : IID_KEY2);
		}
		else
		{
			if (key_item == G->SPAWNFLAG_SF_AI_BBOX_CHECK_)
			{
				ternary_77503 = G->AID_LAVA_NAILS_;
			}
			else
			{
				ternary_77503 = G->QVR_HS_RIGHT_HIP_HOLSTER_;
			}
			qc::VR_ItemUtil_EntDelItem(t0, ternary_77503);
			// temp_player = VR_NextPlayer(temp_player);
		}
		t0 = QBUILTINI(qb::find, t0, fld::classname, QSTR(53483, "player"));
	}
	// }
	// MGH_horde_print_keys();
	qc::MGH_horde_print_keys();
	// };
}

// vr_mg_horde.qc:639
void MGH_horde_key_give_all (float key_item)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_horde_key_give_all, 3);
	// void(float key_item) MGH_horde_key_give_all = { MGH_horde_key_set_all(key_item, TRUE); };
	qc::MGH_horde_key_set_all(key_item, G->TRUE_);
}

// vr_mg_horde.qc:640
void MGH_horde_key_remove_all (float key_item)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_horde_key_remove_all, 3);
	// void(float key_item) MGH_horde_key_remove_all = { MGH_horde_key_set_all(key_item, FALSE); };
	qc::MGH_horde_key_set_all(key_item, G->cVR_OffHand);
}

// vr_mg_horde.qc:643
void MGH_horde_key_give (float key_item)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_horde_key_give, 3);
	// if (key_item & IT_KEY1)
	if ((float)((int)key_item & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_) != 0.0f)
	{
		// MGH_keys_silver++;
		G->MGH_keys_silver = G->MGH_keys_silver + 1.0f;
		// if (MGH_keys_silver == 1)
		if (G->MGH_keys_silver == 1.0f)
		{
			// MGH_horde_key_give_all(IT_KEY1);
			qc::MGH_horde_key_give_all(G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
		}
		// else if (key_item & IT_KEY2)
	}
	else if ((float)((int)key_item & (int)G->QVR_VRBITS0_MAINHAND_BUSY_) != 0.0f)
	{
		// MGH_keys_gold++;
		G->MGH_keys_gold = G->MGH_keys_gold + 1.0f;
		// if (MGH_keys_gold == 1)
		if (G->MGH_keys_gold == 1.0f)
		{
			// MGH_horde_key_give_all(IT_KEY2);
			qc::MGH_horde_key_give_all(G->QVR_VRBITS0_MAINHAND_BUSY_);
		}
		// MGH_horde_print_keys();
	}
	qc::MGH_horde_print_keys();
	// }
}

// vr_mg_horde.qc:660
void MGH_horde_key_spend (float key_item)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_horde_key_spend, 3);
	// if (key_item & IT_KEY1)
	if ((float)((int)key_item & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_) != 0.0f)
	{
		// if(MGH_keys_silver <= 0) return; MGH_keys_silver--;
		if (G->MGH_keys_silver <= 0.0f)
		{
			return;
		}
		G->MGH_keys_silver = G->MGH_keys_silver + -1.0f;
		// if (MGH_keys_silver == 0)
		if (G->MGH_keys_silver == 0.0f)
		{
			// MGH_horde_key_remove_all(IT_KEY1);
			qc::MGH_horde_key_remove_all(G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
		}
		// else if (key_item & IT_KEY2)
	}
	else if ((float)((int)key_item & (int)G->QVR_VRBITS0_MAINHAND_BUSY_) != 0.0f)
	{
		// if(MGH_keys_gold <= 0) return; MGH_keys_gold--;
		if (G->MGH_keys_gold <= 0.0f)
		{
			return;
		}
		G->MGH_keys_gold = G->MGH_keys_gold + -1.0f;
		// if (MGH_keys_gold == 0)
		if (G->MGH_keys_gold == 0.0f)
		{
			// MGH_horde_key_remove_all(IT_KEY2);
			qc::MGH_horde_key_remove_all(G->QVR_VRBITS0_MAINHAND_BUSY_);
		}
		// MGH_horde_print_keys();
	}
	qc::MGH_horde_print_keys();
	// }
}

// vr_mg_horde.qc:677
void MGH_horde_key_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_horde_key_touch, 3);
	const Ent self = game::self ();
	// if (other.classname != "player")
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player"))))
	{
		// return;
		return;
	}
	// if (other.health <= 0)
	if (E(G->other)->health <= 0.0f)
	{
		// return;
		return;
	}
	// sprint(other, "You got ");
	qc::sprint(G->other.ofs (), QSTR(53995, "You got "));
	// sprint(other, self.netname);
	qc::sprint(G->other.ofs (), QI(self->netname.bits ()));
	// sprint(other, "\n");
	qc::sprint(G->other.ofs (), QSTR(53510, "\n"));
	// sound (other, CHAN_ITEM, self.noise, 1, ATTN_NORM);
	qc::sound(G->other.ofs (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(self->noise.bits ()), 1.0f, G->TRUE_);
	// stuffcmd (other, "bf\n");
	qc::stuffcmd(G->other.ofs (), QSTR(53897, "bf\n"));
	// MGH_horde_key_give(self.items);
	qc::MGH_horde_key_give(self->items);
	// if (MGH_key_spawned)
	if (G->MGH_key_spawned != 0.0f)
	{
		// dprint("key triggers next wave\n");
		QBUILTIN(qb::dprint, QSTR(55631, "key triggers next wave\n"));
		// MGH_horde_ent.wait = TRUE;
		Ent (G->MGH_horde_ent).set (&qfields::wait, G->TRUE_);
		// MGH_horde_ent.think = MGH_Countdown;
		Ent (G->MGH_horde_ent).set (&qfields::think, G->MGH_Countdown);
		// MGH_horde_ent.nextthink = time;
		Ent (G->MGH_horde_ent).set (&qfields::nextthink, G->time);
		// else
		// dprint("key shouldn't trigger next wave!\n");
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(55632, "key shouldn't trigger next wave!\n"));
		// VR_Carry_Forget(self); remove(self);
	}
	qc::VR_Carry_Forget(G->self.ofs ());
	QBUILTIN(qb::remove, G->self);
	// }
}

// vr_mg_horde.qc:716
void MGH_SpawnAmmo ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_SpawnAmmo, 2);
	const Ent self = game::self ();
	float r, is_big, t0;
	int item;
	glm::vec3 pos;
	// pos = self.origin;
	pos = self->origin;
	// item = spawn();
	item = QBUILTINI(qb::spawn);
	// is_big = (random() * 4) <= 1;
	t0 = qbi::random() * 4.0f;
	is_big = t0 <= 1.0f;
	// if (is_big)
	if (is_big != 0.0f)
	{
		// pos = pos - '16 16 0';
		pos = pos - glm::vec3(16.0f, 16.0f, 0.0f);
		// else
		// pos = pos - '12 12 0';
	}
	else
	{
		pos = pos - glm::vec3(12.0f, 12.0f, 0.0f);
		// r = random() * 20;
	}
	r = qbi::random() * 20.0f;
	// if (r <= 7) // shells
	if (r <= 7.0f)
	{
		// item.classname = "item_shells";
		Ent (item).set (&qfields::classname, game::Str (QSTR(51081, "item_shells")));
		// if (is_big)
		if (is_big != 0.0f)
		{
			// setmodel (item, "maps/b_shell1.bsp");
			QBUILTIN(qb::setmodel, item, QSTR(53950, "maps/b_shell1.bsp"));
			// item.aflag = 40;
			Ent (item).set (&qfields::aflag, 40.0f);
			// else
			// setmodel (item, "maps/b_shell0.bsp");
		}
		else
		{
			QBUILTIN(qb::setmodel, item, QSTR(53949, "maps/b_shell0.bsp"));
			// item.aflag = 20;
			Ent (item).set (&qfields::aflag, 20.0f);
			// item.weapon = 1;
		}
		Ent (item).set (&qfields::weapon, 1.0f);
		// item.netname = "$qc_shells";
		Ent (item).set (&qfields::netname, game::Str (QSTR(55636, "$qc_shells")));
		// else if (r <= 14) // spikes
	}
	else if (r <= 14.0f)
	{
		// item.classname = "item_spikes";
		Ent (item).set (&qfields::classname, game::Str (QSTR(51082, "item_spikes")));
		// if (is_big)
		if (is_big != 0.0f)
		{
			// setmodel (item, "maps/b_nail1.bsp");
			QBUILTIN(qb::setmodel, item, QSTR(53955, "maps/b_nail1.bsp"));
			// item.aflag = 50;
			Ent (item).set (&qfields::aflag, 50.0f);
			// else
			// setmodel (item, "maps/b_nail0.bsp");
		}
		else
		{
			QBUILTIN(qb::setmodel, item, QSTR(53954, "maps/b_nail0.bsp"));
			// item.aflag = 25;
			Ent (item).set (&qfields::aflag, 25.0f);
			// item.weapon = 2;
		}
		Ent (item).set (&qfields::weapon, 2.0f);
		// item.netname = "$qc_nails";
		Ent (item).set (&qfields::netname, game::Str (QSTR(55637, "$qc_nails")));
		// else if (r <= 17) // rockets
	}
	else if (r <= 17.0f)
	{
		// item.classname = "item_rockets";
		Ent (item).set (&qfields::classname, game::Str (QSTR(51083, "item_rockets")));
		// if (is_big)
		if (is_big != 0.0f)
		{
			// setmodel (item, "maps/b_rock1.bsp");
			QBUILTIN(qb::setmodel, item, QSTR(53959, "maps/b_rock1.bsp"));
			// item.aflag = 10;
			Ent (item).set (&qfields::aflag, 10.0f);
			// else
			// setmodel (item, "maps/b_rock0.bsp");
		}
		else
		{
			QBUILTIN(qb::setmodel, item, QSTR(53958, "maps/b_rock0.bsp"));
			// item.aflag = 5;
			Ent (item).set (&qfields::aflag, 5.0f);
			// item.weapon = 3;
		}
		Ent (item).set (&qfields::weapon, 3.0f);
		// item.netname = "$qc_rockets";
		Ent (item).set (&qfields::netname, game::Str (QSTR(55638, "$qc_rockets")));
		// else // cells
		// item.classname = "item_cells";
	}
	else
	{
		Ent (item).set (&qfields::classname, game::Str (QSTR(51087, "item_cells")));
		// if (is_big)
		if (is_big != 0.0f)
		{
			// setmodel (item, "maps/b_batt1.bsp");
			QBUILTIN(qb::setmodel, item, QSTR(53962, "maps/b_batt1.bsp"));
			// item.aflag = 12;
			Ent (item).set (&qfields::aflag, 12.0f);
			// else
			// setmodel (item, "maps/b_batt0.bsp");
		}
		else
		{
			QBUILTIN(qb::setmodel, item, QSTR(53963, "maps/b_batt0.bsp"));
			// item.aflag = 6;
			Ent (item).set (&qfields::aflag, 6.0f);
			// item.weapon = 4;
		}
		Ent (item).set (&qfields::weapon, 4.0f);
		// item.netname = "$qc_cells";
		Ent (item).set (&qfields::netname, game::Str (QSTR(55639, "$qc_cells")));
		// setorigin (item, pos + '0 0 1');
	}
	QBUILTIN(qb::setorigin, item, pos + glm::vec3(0.0f, 0.0f, 1.0f));
	// setsize (item, '0 0 0', '32 32 56');
	QBUILTIN(qb::setsize, item, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(32.0f, 32.0f, 56.0f));
	// item.MGH_pickup_spawn = self;
	Ent (item).set (&qfields::MGH_pickup_spawn, G->self);
	// self.wait = TRUE;
	self.set (&qfields::wait, G->TRUE_);
	// item.movetype = MOVETYPE_TOSS;
	Ent (item).set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// item.solid = SOLID_TRIGGER;
	Ent (item).set (&qfields::solid, G->TRUE_);
	// item.flags = FL_ITEM;
	Ent (item).set (&qfields::flags, G->QVR_VRBITS0_MAINHAND_RELOADING_);
	// item.touch = MGH_horde_ammo_touch; MGH_PlacePickup(item, 1);
	Ent (item).set (&qfields::touch, G->MGH_horde_ammo_touch);
	qc::MGH_PlacePickup(item, 1.0f);
	// MGH_SilentFog(pos + '0 0 8'); // added aug30
	qc::MGH_SilentFog(pos + glm::vec3(0.0f, 0.0f, 8.0f));
	// }
}

// vr_mg_horde.qc:820
void MGH_SpawnItem ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_SpawnItem, 1);
	const Ent self = game::self ();
	float r, ternary;
	int item;
	glm::vec3 pos;
	// item = spawn();
	item = QBUILTINI(qb::spawn);
	// pos = self.origin; // set to origin, then offset as needed
	pos = self->origin;
	// r = random() * 6;
	r = qbi::random() * 6.0f;
	// if (r < 3) // rotten health
	if (r < 3.0f)
	{
		// item.classname = "item_health";
		Ent (item).set (&qfields::classname, game::Str (QSTR(54263, "item_health")));
		// item.touch = MGH_horde_health_touch;
		Ent (item).set (&qfields::touch, G->MGH_horde_health_touch);
		// setmodel (item, "maps/b_bh10.bsp");
		QBUILTIN(qb::setmodel, item, QSTR(53883, "maps/b_bh10.bsp"));
		// item.noise = "items/r_item1.wav";
		Ent (item).set (&qfields::noise, game::Str (QSTR(53884, "items/r_item1.wav")));
		// item.healamount = 15;
		Ent (item).set (&qfields::healamount, 15.0f);
		// item.healtype = 0;
		Ent (item).set (&qfields::healtype, 0.0f);
		// setsize (item, '0 0 0', '32 32 56');
		QBUILTIN(qb::setsize, item, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(32.0f, 32.0f, 56.0f));
	}
	// if (r < 5) // regular health
	if (r < 5.0f)
	{
		// item.classname = "item_health";
		Ent (item).set (&qfields::classname, game::Str (QSTR(54263, "item_health")));
		// item.touch = MGH_horde_health_touch;
		Ent (item).set (&qfields::touch, G->MGH_horde_health_touch);
		// setmodel (item, "maps/b_bh25.bsp");
		QBUILTIN(qb::setmodel, item, QSTR(53893, "maps/b_bh25.bsp"));
		// item.noise = "items/health1.wav";
		Ent (item).set (&qfields::noise, game::Str (QSTR(53894, "items/health1.wav")));
		// item.healamount = 25;
		Ent (item).set (&qfields::healamount, 25.0f);
		// item.healtype = 1;
		Ent (item).set (&qfields::healtype, 1.0f);
		// setsize (item, '0 0 0', '32 32 56');
		QBUILTIN(qb::setsize, item, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(32.0f, 32.0f, 56.0f));
		// pos = pos - '16 16 0';
		pos = pos - glm::vec3(16.0f, 16.0f, 0.0f);
		// else // armor
		// item.classname = "item_armor1";
	}
	else
	{
		Ent (item).set (&qfields::classname, game::Str (QSTR(51088, "item_armor1")));
		// item.touch = MGH_horde_armor_touch;
		Ent (item).set (&qfields::touch, G->MGH_horde_armor_touch);
		// item.armortype = 0.3;
		Ent (item).set (&qfields::armortype, 0.300000012f);
		// item.armorvalue = 100;
		Ent (item).set (&qfields::armorvalue, 100.0f);
		// setmodel (item, "progs/armor.mdl");
		QBUILTIN(qb::setmodel, item, QSTR(53922, "progs/armor.mdl"));
		// item.skin = 0;
		Ent (item).set (&qfields::skin, 0.0f);
		// setsize (item, '-16 -16 0', '16 16 56');
		QBUILTIN(qb::setsize, item, glm::vec3(-16.0f, -16.0f, 0.0f), glm::vec3(16.0f, 16.0f, 56.0f));
		// setorigin (item, pos + '0 0 1');
	}
	QBUILTIN(qb::setorigin, item, pos + glm::vec3(0.0f, 0.0f, 1.0f));
	// item.MGH_pickup_spawn = self;
	Ent (item).set (&qfields::MGH_pickup_spawn, G->self);
	// self.wait = TRUE;
	self.set (&qfields::wait, G->TRUE_);
	// item.movetype = MOVETYPE_TOSS;
	Ent (item).set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// item.solid = SOLID_TRIGGER;
	Ent (item).set (&qfields::solid, G->TRUE_);
	// item.flags = FL_ITEM;
	Ent (item).set (&qfields::flags, G->QVR_VRBITS0_MAINHAND_RELOADING_);
	// MGH_SilentFog(pos + '0 0 8'); MGH_PlacePickup(item, item.classname == "item_health" ? 2 : 3);
	qc::MGH_SilentFog(pos + glm::vec3(0.0f, 0.0f, 8.0f));
	if (QCPP_SEQ(E(item)->classname, QSTR(54263, "item_health")))
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = 3.0f;
	}
	qc::MGH_PlacePickup(item, ternary);
	// };
}

// vr_mg_horde.qc:878
void MGH_SpawnKey (float is_gold)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_SpawnKey, 1);
	const Ent self = game::self ();
	float ternary;
	int item;
	// item = spawn();
	item = QBUILTINI(qb::spawn);
	// if (is_gold)
	if (is_gold != 0.0f)
	{
		// item.items = IT_KEY2;
		Ent (item).set (&qfields::items, G->QVR_VRBITS0_MAINHAND_BUSY_);
		// if (world.worldtype == 1)
		if (E(G->world)->worldtype == 1.0f)
		{
			// item.netname = "$qc_gold_runekey";
			Ent (item).set (&qfields::netname, game::Str (QSTR(55640, "$qc_gold_runekey")));
			// item.noise = "misc/runekey.wav";
			Ent (item).set (&qfields::noise, game::Str (QSTR(53968, "misc/runekey.wav")));
			// setmodel (item, "progs/m_g_key.mdl");
			QBUILTIN(qb::setmodel, item, QSTR(53984, "progs/m_g_key.mdl"));
			// MGH_CenterprintAll("$qc_horde_gold_runekey_appears");
			qc::MGH_CenterprintAll(QSTR(55641, "$qc_horde_gold_runekey_appears"));
			// else if (world.worldtype == 2)
		}
		else if (E(G->world)->worldtype == 2.0f)
		{
			// item.netname = "$qc_gold_keycard";
			Ent (item).set (&qfields::netname, game::Str (QSTR(55642, "$qc_gold_keycard")));
			// item.noise = "misc/basekey.wav";
			Ent (item).set (&qfields::noise, game::Str (QSTR(53969, "misc/basekey.wav")));
			// setmodel (item, "progs/b_g_key.mdl");
			QBUILTIN(qb::setmodel, item, QSTR(53986, "progs/b_g_key.mdl"));
			// MGH_CenterprintAll("$qc_horde_gold_keycard_appears");
			qc::MGH_CenterprintAll(QSTR(55643, "$qc_horde_gold_keycard_appears"));
			// else // assume medieval
			// item.netname = "$qc_gold_key";
		}
		else
		{
			Ent (item).set (&qfields::netname, game::Str (QSTR(55644, "$qc_gold_key")));
			// item.noise = "misc/medkey.wav";
			Ent (item).set (&qfields::noise, game::Str (QSTR(53967, "misc/medkey.wav")));
			// setmodel (item, "progs/w_g_key.mdl");
			QBUILTIN(qb::setmodel, item, QSTR(53982, "progs/w_g_key.mdl"));
			// MGH_CenterprintAll("$qc_horde_gold_key_appears");
			qc::MGH_CenterprintAll(QSTR(55645, "$qc_horde_gold_key_appears"));
			// else
			// item.items = IT_KEY1;
		}
	}
	else
	{
		Ent (item).set (&qfields::items, G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
		// if (world.worldtype == 1)
		if (E(G->world)->worldtype == 1.0f)
		{
			// item.netname = "$qc_silver_runekey";
			Ent (item).set (&qfields::netname, game::Str (QSTR(55646, "$qc_silver_runekey")));
			// item.noise = "misc/runekey.wav";
			Ent (item).set (&qfields::noise, game::Str (QSTR(53968, "misc/runekey.wav")));
			// setmodel (item, "progs/m_s_key.mdl");
			QBUILTIN(qb::setmodel, item, QSTR(53972, "progs/m_s_key.mdl"));
			// MGH_CenterprintAll("$qc_horde_silver_runekey_appears");
			qc::MGH_CenterprintAll(QSTR(55647, "$qc_horde_silver_runekey_appears"));
			// else if (world.worldtype == 2)
		}
		else if (E(G->world)->worldtype == 2.0f)
		{
			// item.netname = "$qc_silver_keycard";
			Ent (item).set (&qfields::netname, game::Str (QSTR(55648, "$qc_silver_keycard")));
			// item.noise = "misc/basekey.wav";
			Ent (item).set (&qfields::noise, game::Str (QSTR(53969, "misc/basekey.wav")));
			// setmodel (item, "progs/b_s_key.mdl");
			QBUILTIN(qb::setmodel, item, QSTR(53974, "progs/b_s_key.mdl"));
			// MGH_CenterprintAll("$qc_horde_silver_keycard_appears");
			qc::MGH_CenterprintAll(QSTR(55649, "$qc_horde_silver_keycard_appears"));
			// else // assume medieval
			// item.netname = "$qc_silver_key";
		}
		else
		{
			Ent (item).set (&qfields::netname, game::Str (QSTR(55650, "$qc_silver_key")));
			// item.noise = "misc/medkey.wav";
			Ent (item).set (&qfields::noise, game::Str (QSTR(53967, "misc/medkey.wav")));
			// setmodel (item, "progs/w_s_key.mdl");
			QBUILTIN(qb::setmodel, item, QSTR(53970, "progs/w_s_key.mdl"));
			// MGH_CenterprintAll("$qc_horde_silver_key_appears");
			qc::MGH_CenterprintAll(QSTR(55651, "$qc_horde_silver_key_appears"));
			// setsize (item, '-16 -16 -25', '16 16 32');
		}
	}
	QBUILTIN(qb::setsize, item, glm::vec3(-16.0f, -16.0f, -25.0f), glm::vec3(16.0f, 16.0f, 32.0f));
	// item.touch = MGH_horde_key_touch; item.vr_itemId=is_gold ? IID_KEY2 : IID_KEY1;
	Ent (item).set (&qfields::touch, G->MGH_horde_key_touch);
	if (is_gold != 0.0f)
	{
		ternary = G->QVR_HS_RIGHT_HIP_HOLSTER_;
	}
	else
	{
		ternary = G->AID_LAVA_NAILS_;
	}
	Ent (item).set (&qfields::vr_itemId, ternary);
	// item.target = "horde_manager"; // when used, retrigger the horde manager
	Ent (item).set (&qfields::target, game::Str (QSTR(55655, "horde_manager")));
	// item.flags = FL_ITEM;  // make extra wide
	Ent (item).set (&qfields::flags, G->QVR_VRBITS0_MAINHAND_RELOADING_);
	// item.solid = SOLID_TRIGGER;
	Ent (item).set (&qfields::solid, G->TRUE_);
	// item.movetype = MOVETYPE_TOSS;
	Ent (item).set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// setorigin (item, self.origin + '0 0 32');
	QBUILTIN(qb::setorigin, item, self->origin + glm::vec3(0.0f, 0.0f, 32.0f));
	// item.velocity = '0 0 255';
	Ent (item).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 255.0f));
	// if (world.worldtype != 1)
	if (E(G->world)->worldtype != 1.0f)
	{
		// item.effects = EF_BRIGHTLIGHT;
		Ent (item).set (&qfields::effects, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// spawn_tfog(item.origin);
	qc::spawn_tfog(E(item)->origin);
	// MGH_key_spawned = 1; MGH_PlacePickup(item, 4);
	G->MGH_key_spawned = 1.0f;
	qc::MGH_PlacePickup(item, 4.0f);
	// };
}

// vr_mg_horde.qc:960
void MGH_SpawnGoldKey ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_SpawnGoldKey, 2);
	// MGH_SpawnKey(TRUE);
	F(OFS_PARM0) = G->TRUE_;
	QCPP_CALL(153235, 1, qct::MGH_SpawnKey);
	// };
}

// vr_mg_horde.qc:965
void MGH_SpawnSilverKey ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_SpawnSilverKey, 2);
	// MGH_SpawnKey(FALSE);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(153238, 1, qct::MGH_SpawnKey);
	// };
}

// vr_mg_horde.qc:976
void MGH_GetKey ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_GetKey, 4);
	const Ent self = game::self ();
	int t, l;
	// t = find(world, classname, "info_horde_key");
	t = QBUILTINI(qb::find, G->world, fld::classname, QSTR(55659, "info_horde_key"));
	// l = t; // save ref for later
	l = t;
	// if (t == world)
	if (t == G->world.ofs ())
	{
		// dprint("ERROR: No info_horde_key!\n");
		QBUILTIN(qb::dprint, QSTR(55660, "ERROR: No info_horde_key!\n"));
		// self.think = MGH_Countdown;
		self.set (&qfields::think, G->MGH_Countdown);
		// self.nextthink = time + 4;
		self.set (&qfields::nextthink, G->time + 4.0f);
		// return;
		return;
	}
	// while(t != world)
	for (;;)
	{
		frame.loop (2);
		if (!(t != G->world.ofs ())) break;
		// if (self.wave <= 3) // looking for MGH_KEY_FIRST
		if (self->wave <= 3.0f)
		{
			// if (t.spawnflags & MGH_KEY_FIRST)
			if (!((float)((int)E(t)->spawnflags & (int)G->TRUE_) != 0.0f)) goto s153306;
			// t.think = MGH_SpawnSilverKey;
			Ent (t).set (&qfields::think, G->MGH_SpawnSilverKey);
			// t.nextthink = time;
			Ent (t).set (&qfields::nextthink, G->time);
			// return;
			return;
		}
		// else if (self.wave <= 6) // looking for MGH_KEY_SECOND
		if (self->wave <= 6.0f)
		{
			// if (t.spawnflags & MGH_KEY_SECOND)
			if (!((float)((int)E(t)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)) goto s153306;
			// t.think = MGH_SpawnSilverKey;
			Ent (t).set (&qfields::think, G->MGH_SpawnSilverKey);
			// t.nextthink = time;
			Ent (t).set (&qfields::nextthink, G->time);
			// return;
			return;
		}
		// else if (self.wave <= 9) // looking for MGH_KEY_THIRD
		if (self->wave <= 9.0f)
		{
			// if (t.spawnflags & MGH_KEY_THIRD)
			if (!((float)((int)E(t)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)) goto s153306;
			// t.think = MGH_SpawnGoldKey;
			Ent (t).set (&qfields::think, G->MGH_SpawnGoldKey);
			// t.nextthink = time;
			Ent (t).set (&qfields::nextthink, G->time);
			// return;
			return;
		}
		// if (t.spawnflags & MGH_KEY_FOURTH_PLUS)
		if ((float)((int)E(t)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// t.think = MGH_SpawnSilverKey;
			Ent (t).set (&qfields::think, G->MGH_SpawnSilverKey);
			// t.nextthink = time;
			Ent (t).set (&qfields::nextthink, G->time);
			// return;
			return;
		}
		// t = find(t, classname, "info_horde_key");
s153306:
		t = QBUILTINI(qb::find, t, fld::classname, QSTR(55659, "info_horde_key"));
	}
	// }
	// dprint("didn't find key with matching spawnflag. Return last: ");
	QBUILTIN(qb::dprint, QSTR(55661, "didn't find key with matching spawnflag. Return last: "));
	// dprint(l.classname);
	QBUILTIN(qb::dprint, E(l)->classname.bits ());
	// if (self.wave == 9)
	if (self->wave == 9.0f)
	{
		// l.think = MGH_SpawnGoldKey;
		Ent (l).set (&qfields::think, G->MGH_SpawnGoldKey);
		// else
		// l.think = MGH_SpawnSilverKey;
	}
	else
	{
		Ent (l).set (&qfields::think, G->MGH_SpawnSilverKey);
		// l.nextthink = time;
	}
	Ent (l).set (&qfields::nextthink, G->time);
	// };
}

// vr_mg_horde.qc:1098
void MGH_SpawnSquad2 (int name, glm::vec3 org, glm::vec3 v0)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_SpawnSquad2, 2);
	float t1 = F(77513); // (read before written on a path: the VM's slot)
	float found, i, skills, t0;
	glm::vec3 v1;
	// if (name == "double demon")
	if (QCPP_SEQ(name, QSTR(55684, "double demon")))
	{
		// if (skill >= 3 && random() > 0.8)
		t0 = G->skill >= 3.0f;
		if (QI(t0))
		{
			t1 = qbi::random() > 0.800000012f;
		}
		if (t0 && t1)
		{
			// MGH_SpawnMonster("shambler", org + '40 40 0', temp_angles);
			qc::MGH_SpawnMonster(QSTR(55683, "shambler"), org + glm::vec3(40.0f, 40.0f, 0.0f), v0);
			// MGH_SpawnMonster("shambler", org + '-40 -40 0', temp_angles);
			qc::MGH_SpawnMonster(QSTR(55683, "shambler"), org + glm::vec3(-40.0f, -40.0f, 0.0f), v0);
			// else if (skill >= 1)
		}
		else if (G->skill >= 1.0f)
		{
			// MGH_SpawnMonster("demon", org + '40 40 0', temp_angles);
			qc::MGH_SpawnMonster(QSTR(55685, "demon"), org + glm::vec3(40.0f, 40.0f, 0.0f), v0);
			// MGH_SpawnMonster("demon", org + '-40 -40 0', temp_angles);
			qc::MGH_SpawnMonster(QSTR(55685, "demon"), org + glm::vec3(-40.0f, -40.0f, 0.0f), v0);
			// else
			// MGH_SpawnMonster("demon", org, temp_angles);
		}
		else
		{
			qc::MGH_SpawnMonster(QSTR(55685, "demon"), org, v0);
			// else
			// float found = FALSE;
		}
	}
	else
	{
		found = 0.0f;
		// for (float i = 0; i < MGH_SQUADS_N; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(i < 30.0f)) break;
			// if (MGH_SQUADS[i].squad == name)
			t0 = QCPP_SEQ((qc::ArrayGet_MGH_SQUADS(i * 6.0f), I(OFS_RETURN)), name);
			if (QI(t0))
			{
				// found = TRUE;
				found = G->TRUE_;
				// float skills = MGH_SQUADS[i].skills;
				skills = (qc::ArrayGet_MGH_SQUADS((i * 6.0f) + 1.0f), F(OFS_RETURN));
				// if (!skills || (skills > 0) == (skill > 0))
				t0 = !skills;
				if (!QI(t0))
				{
					t1 = (skills > 0.0f) == (G->skill > 0.0f);
				}
				if (t0 || t1)
				{
					// MGH_SpawnMonster(MGH_SQUADS[i].monster, org + MGH_SQUADS[i].at, temp_angles);
					qc::ArrayGet_MGH_SQUADS((i * 6.0f) + 2.0f);
					t0 = (i * 6.0f) + 3.0f;
					t1 = F(OFS_RETURN);
					v1.x = (qc::ArrayGet_MGH_SQUADS(t0), F(OFS_RETURN));
					v1.y = (qc::ArrayGet_MGH_SQUADS(t0 + 1.0f), F(OFS_RETURN));
					v1.z = (qc::ArrayGet_MGH_SQUADS(t0 + 2.0f), F(OFS_RETURN));
					qc::MGH_SpawnMonster(QI(t1), org + v1, v0);
				}
				// }
			}
			i = i + 1.0f;
		}
		// if (!found)
		if (!QI(found))
		{
			// dprint("ERROR: unrecognized squad name!\n");
			QBUILTIN(qb::dprint, QSTR(55687, "ERROR: unrecognized squad name!\n"));
		}
		// spawn_tfog(org);
	}
	qc::spawn_tfog(org);
	// };
}

// vr_mg_horde.qc:1183
float MGH_WaveRow (float xArmy, float xCat, float xRoll)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_WaveRow, 3);
	float t1 = F(80529); // (read before written on a path: the VM's slot)
	float i, first, last, r, t0;
	// float i, first = -1, last = -1;
	first = -1.0f;
	last = -1.0f;
	// for (i = 0; i < MGH_WAVES_N; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < 16.0f)) break;
		// if (MGH_WAVES[i].army == xArmy && MGH_WAVES[i].cat == xCat)
		t0 = (qc::ArrayGet_MGH_WAVES(i * 5.0f), F(OFS_RETURN)) == xArmy;
		if (QI(t0))
		{
			t1 = (qc::ArrayGet_MGH_WAVES((i * 5.0f) + 1.0f), F(OFS_RETURN)) == xCat;
		}
		if (t0 && t1)
		{
			// if (first < 0)
			if (first < 0.0f)
			{
				// first = i;
				first = i;
			}
			// last = i;
			last = i;
		}
		// }
		i = i + 1.0f;
	}
	// float r = xRoll * MGH_WAVES[last].below;
	r = xRoll * (qc::ArrayGet_MGH_WAVES((last * 5.0f) + 2.0f), F(OFS_RETURN));
	// for (i = first; i < last; i++)
	i = first;
	for (;;)
	{
		frame.loop (2);
		if (!(i < last)) break;
		// if (r < MGH_WAVES[i].below)
		t0 = r < (qc::ArrayGet_MGH_WAVES((i * 5.0f) + 2.0f), F(OFS_RETURN));
		if (QI(t0))
		{
			// return i;
			return i;
		}
		// }
		i = i + 1.0f;
	}
	// return last;
	return last;
}

// vr_mg_horde.qc:1204
int MGH_HordeFindSpawnpoint (float squad_type)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_HordeFindSpawnpoint, 4);
	float t3 = F(80529); // (read before written on a path: the VM's slot)
	float spawnpoint, t0, loopcount, randomspawn, t1, t2;
	int t, squad_class;
	// spawnpoint = 0;
	spawnpoint = 0.0f;
	// loopcount = 0;
	loopcount = 0.0f;
	// if (squad_type == MGH_HORDE_SQUAD_TYPE_BOSS)
	if (squad_type == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// squad_class = "info_monster_start_boss";
		squad_class = QSTR(55689, "info_monster_start_boss");
		// else if (squad_type == MGH_HORDE_SQUAD_TYPE_FLYING)
	}
	else if (squad_type == G->VR_ATT_DAGGER_)
	{
		// squad_class = "info_monster_start_flying";
		squad_class = QSTR(55690, "info_monster_start_flying");
		// else if (squad_type == MGH_HORDE_SQUAD_TYPE_RANGED)
	}
	else if (squad_type == G->TRUE_)
	{
		// squad_class = "info_monster_start_ranged";
		squad_class = QSTR(55691, "info_monster_start_ranged");
		// else
		// squad_class = "info_monster_start";
	}
	else
	{
		squad_class = QSTR(55692, "info_monster_start");
		// temp_spawncount = 0;
	}
	t0 = 0.0f;
	// temp_spawncount_valid = 0;
	t1 = 0.0f;
	// t = find(world, classname, squad_class);
	t = QBUILTINI(qb::find, G->world, fld::classname, squad_class);
	// while (t)
	for (;;)
	{
		frame.loop (1);
		if (!t) break;
		// temp_spawncount++;
		t0 = t0 + 1.0f;
		// if ((time > t.wait) && (!(t.spawnflags & MGH_START_OFF)) &&
		t2 = G->time > E(t)->wait;
		if (QI(t2))
		{
			t3 = !(float)((int)E(t)->spawnflags & (int)G->TRUE_);
		}
		t2 = t2 && t3;
		if (QI(t2))
		{
			// (!MGH_CheckBlockedSpawn(t)))
			t3 = !qc::MGH_CheckBlockedSpawn(t);
		}
		if (t2 && t3)
		{
			// temp_spawncount_valid++;
			t1 = t1 + 1.0f;
		}
		// t = find(t, classname, squad_class);
		t = QBUILTINI(qb::find, t, fld::classname, squad_class);
	}
	// }
	// if (temp_spawncount_valid <= 0)
	if (t1 <= 0.0f)
	{
		// if (squad_type == MGH_HORDE_SQUAD_TYPE_NORMAL)
		if (squad_type == G->cVR_OffHand)
		{
			// dprint("HordeFindSpawnPoint: FOUND 0 Valid spawns\n");
			QBUILTIN(qb::dprint, QSTR(55693, "HordeFindSpawnPoint: FOUND 0 Valid spawns\n"));
			// return world; // already on fallback option, oops
			return G->world.ofs ();
		}
		// squad_type = MGH_HORDE_SQUAD_TYPE_NORMAL;
		squad_type = G->cVR_OffHand;
		// squad_class = "info_monster_start";
		squad_class = QSTR(55692, "info_monster_start");
		// t = world;
		t = G->world.ofs ();
		// loopcount = 1;
		loopcount = 1.0f;
	}
	// if (loopcount)
	if (loopcount != 0.0f)
	{
		// temp_spawncount = 0;
		t0 = 0.0f;
		// temp_spawncount_valid = 0;
		t1 = 0.0f;
		// t = find(world, classname, squad_class);
		t = QBUILTINI(qb::find, G->world, fld::classname, squad_class);
		// while (t)
		for (;;)
		{
			frame.loop (1);
			if (!t) break;
			// temp_spawncount++;
			t0 = t0 + 1.0f;
			// if ((time > t.wait) && (!(t.spawnflags & MGH_START_OFF)) &&
			t2 = G->time > E(t)->wait;
			if (QI(t2))
			{
				t3 = !(float)((int)E(t)->spawnflags & (int)G->TRUE_);
			}
			t2 = t2 && t3;
			if (QI(t2))
			{
				// (!MGH_CheckBlockedSpawn(t)))
				t3 = !qc::MGH_CheckBlockedSpawn(t);
			}
			if (t2 && t3)
			{
				// temp_spawncount_valid++;
				t1 = t1 + 1.0f;
			}
			// t = find(t, classname, squad_class);
			t = QBUILTINI(qb::find, t, fld::classname, squad_class);
		}
		// }
	}
	// if (temp_spawncount_valid <= 0)
	if (t1 <= 0.0f)
	{
		// dprint("HordeFindSpawnPoint: FOUND 0 Valid spawns after recheck\n");
		QBUILTIN(qb::dprint, QSTR(55694, "HordeFindSpawnPoint: FOUND 0 Valid spawns after recheck\n"));
		// return world; // already on fallback option, oops
		return G->world.ofs ();
	}
	// loopcount = 0;
	loopcount = 0.0f;
	// randomspawn = temp_spawncount * random();
	randomspawn = t0 * qbi::random();
	// dprint("randomspawn: ");dprint(ftos(randomspawn));
	QBUILTIN(qb::dprint, QSTR(55695, "randomspawn: "));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, randomspawn));
	// dprint(" | whole count: ");dprint(ftos(temp_spawncount));
	QBUILTIN(qb::dprint, QSTR(55696, " | whole count: "));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, t0));
	// dprint(" | valid count: ");dprint(ftos(temp_spawncount_valid));dprint("\n");
	QBUILTIN(qb::dprint, QSTR(55697, " | valid count: "));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, t1));
	QBUILTIN(qb::dprint, QSTR(53510, "\n"));
	// t = find (world, classname, squad_class);
	t = QBUILTINI(qb::find, G->world, fld::classname, squad_class);
	// while(t)
	for (;;)
	{
		frame.loop (1);
		if (!t) break;
		// spawnpoint++;
		spawnpoint = spawnpoint + 1.0f;
		// if (spawnpoint >= randomspawn)
		if (spawnpoint >= randomspawn)
		{
			// if (!(t.spawnflags & MGH_START_OFF) && (time > t.wait) && (!(MGH_CheckBlockedSpawn(t))))
			t2 = !(float)((int)E(t)->spawnflags & (int)G->TRUE_);
			if (QI(t2))
			{
				t3 = G->time > E(t)->wait;
			}
			t2 = t2 && t3;
			if (QI(t2))
			{
				t3 = !qc::MGH_CheckBlockedSpawn(t);
			}
			if (t2 && t3)
			{
				// dprint("picked spawnpoint: ");dprint(ftos(spawnpoint));dprint("\n");
				QBUILTIN(qb::dprint, QSTR(55698, "picked spawnpoint: "));
				QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, spawnpoint));
				QBUILTIN(qb::dprint, QSTR(53510, "\n"));
				// return t;
				return t;
			}
			// t = find(t, classname, squad_class);
		}
		t = QBUILTINI(qb::find, t, fld::classname, squad_class);
		// if (!t)
		if (t) continue;
		// if (loopcount)
		if (loopcount != 0.0f)
		{
			// dprint("something has gone horribly wrong!\n");
			QBUILTIN(qb::dprint, QSTR(55699, "something has gone horribly wrong!\n"));
			// else
			continue;
		}
		// loopcount = 1;
		loopcount = 1.0f;
		// t = find(t, classname, squad_class);
		t = QBUILTINI(qb::find, t, fld::classname, squad_class);
		// spawnpoint = 0;
		spawnpoint = 0.0f;
		// randomspawn = 0; // allow any valid spawn
		randomspawn = 0.0f;
	}
	// }
	// return world;
	return G->world.ofs ();
}

// vr_mg_horde.qc:1323
void MGH_SpawnWave2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_SpawnWave2, 6);
	float squad_type, squad_cat, row, ternary, t0, t1;
	int t, oself, squad_name;
	// local float squad_type = 0;
	squad_type = 0.0f;
	// local string squad_name = ""; // specific squad name
	squad_name = QSTR(53425, "");
	// local float squad_cat = 0; //
	squad_cat = 0.0f;
	// if (self.fodder > 0)
	if (E(G->self)->fodder > 0.0f)
	{
		// squad_cat = MGH_HORDE_SQUAD_CAT_FODDER;
		squad_cat = G->cVR_OffHand;
		// else if (self.elites > 0)
	}
	else if (E(G->self)->elites > 0.0f)
	{
		// squad_cat = MGH_HORDE_SQUAD_CAT_ELITE;
		squad_cat = G->TRUE_;
		// else if (self.bosses > 0)
	}
	else if (E(G->self)->bosses > 0.0f)
	{
		// squad_cat = MGH_HORDE_SQUAD_CAT_BOSS;
		squad_cat = G->VR_ATT_DAGGER_;
	}
	// if (self.army && squad_cat == MGH_HORDE_SQUAD_CAT_BOSS)
	t0 = E(G->self)->army;
	t1 = squad_cat == G->VR_ATT_DAGGER_;
	if (t0 && t1)
	{
		// dprint("ERROR: should not spawn boss squad in army wave\n");
		QBUILTIN(qb::dprint, QSTR(55700, "ERROR: should not spawn boss squad in army wave\n"));
		// self.bosses = 0;
		game::self ().set (&qfields::bosses, 0.0f);
		// squad_cat = MGH_HORDE_SQUAD_CAT_ERROR;
		squad_cat = G->MGH_HORDE_SQUAD_CAT_ERROR_;
		// else if (self.fodder > 0 || self.elites > 0 || self.bosses > 0)
	}
	else
	{
		t0 = E(G->self)->fodder > 0.0f;
		if (!QI(t0))
		{
			t1 = E(G->self)->elites > 0.0f;
		}
		t0 = t0 || t1;
		if (!QI(t0))
		{
			t1 = E(G->self)->bosses > 0.0f;
		}
		if (t0 || t1)
		{
			// float row = MGH_WaveRow(self.army ? TRUE : FALSE, squad_cat, random());
			if (E(G->self)->army != 0.0f)
			{
				ternary = G->TRUE_;
			}
			else
			{
				ternary = G->cVR_OffHand;
			}
			F(OFS_RETURN) = qbi::random();
			row = qc::MGH_WaveRow(ternary, squad_cat, F(OFS_RETURN));
			// squad_name = MGH_WAVES[row].squad;
			squad_name = (qc::ArrayGet_MGH_WAVES((row * 5.0f) + 3.0f), I(OFS_RETURN));
			// squad_type = MGH_WAVES[row].type;
			squad_type = (qc::ArrayGet_MGH_WAVES((row * 5.0f) + 4.0f), F(OFS_RETURN));
		}
		// t = MGH_HordeFindSpawnpoint(squad_type);
	}
	t = qc::MGH_HordeFindSpawnpoint(squad_type);
	// dprint("spawnpoint found was: ");dprint(t.classname);dprint("\n");
	QBUILTIN(qb::dprint, QSTR(55701, "spawnpoint found was: "));
	QBUILTIN(qb::dprint, E(t)->classname.bits ());
	QBUILTIN(qb::dprint, QSTR(53510, "\n"));
	// if (t && (squad_cat != MGH_HORDE_SQUAD_CAT_ERROR))
	if (QF(t) && (squad_cat != G->MGH_HORDE_SQUAD_CAT_ERROR_))
	{
		// t.wait = time + MGH_SPAWN_RESET_TIME; // block spawnpoint from reuse for a duration
		Ent (t).set (&qfields::wait, G->time + G->AID_LAVA_NAILS_);
		// oself = self;
		oself = G->self.ofs ();
		// self = t;
		G->self = Ent (t);
		// SUB_UseTargets();
		qc::SUB_UseTargets();
		// self = oself;
		G->self = Ent (oself);
		// if (!t.angles)
		if (qvnot(E(t)->angles))
		{
			// t.angles = '0 0 0';
			Ent (t).set (&qfields::angles, glm::vec3(0.0f, 0.0f, 0.0f));
		}
		// MGH_SpawnSquad2(squad_name, t.origin, t.angles);
		qc::MGH_SpawnSquad2(squad_name, E(t)->origin, E(t)->angles);
		// WriteByte(MSG_ALL, SVC_UPDATESTAT);
		qc::WriteByte(G->VR_ATT_DAGGER_, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// WriteByte(MSG_ALL, 12); // 12 = STAT_TOTALMONSTERS
		qc::WriteByte(G->VR_ATT_DAGGER_, 12.0f);
		// WriteLong(MSG_ALL, total_monsters);
		qc::WriteLong(G->VR_ATT_DAGGER_, G->total_monsters);
		// if (squad_cat == MGH_HORDE_SQUAD_CAT_FODDER)
		if (squad_cat == G->cVR_OffHand)
		{
			// self.fodder--;
			game::self ().set (&qfields::fodder, E(G->self)->fodder + -1.0f);
			// else if (squad_cat == MGH_HORDE_SQUAD_CAT_ELITE)
		}
		else if (squad_cat == G->TRUE_)
		{
			// self.elites--;
			game::self ().set (&qfields::elites, E(G->self)->elites + -1.0f);
			// else if (squad_cat == MGH_HORDE_SQUAD_CAT_BOSS)
		}
		else if (squad_cat == G->VR_ATT_DAGGER_)
		{
			// self.bosses--;
			game::self ().set (&qfields::bosses, E(G->self)->bosses + -1.0f);
		}
		// if ((self.fodder + self.elites + self.bosses) <= 0) // max spawns hit
		t0 = E(G->self)->fodder + E(G->self)->elites;
		if ((t0 + E(G->self)->bosses) <= 0.0f)
		{
			// dprint("wave spawn completed!\n");
			QBUILTIN(qb::dprint, QSTR(55702, "wave spawn completed!\n"));
			// self.wait = FALSE;
			game::self ().set (&qfields::wait, 0.0f);
			// self.think = MGH_Wavecheck;
			game::self ().set (&qfields::think, G->MGH_Wavecheck);
			// self.nextthink = time + 30;
			game::self ().set (&qfields::nextthink, G->time + 30.0f);
			// else
			goto s153764;
		}
		// self.think = MGH_SpawnWave2;
		game::self ().set (&qfields::think, G->MGH_SpawnWave2);
		// self.nextthink = time + 1 + random() + 1;
		t0 = G->time + 1.0f;
		t0 = t0 + qbi::random();
		game::self ().set (&qfields::nextthink, t0 + 1.0f);
		// };
		return;
	}
	// dprint("no valid spawns, wait a moment\n");
	QBUILTIN(qb::dprint, QSTR(55703, "no valid spawns, wait a moment\n"));
	// self.think = MGH_SpawnWave2;
	game::self ().set (&qfields::think, G->MGH_SpawnWave2);
	// self.nextthink = time + 1;
	game::self ().set (&qfields::nextthink, G->time + 1.0f);
	// };
s153764:
}

// vr_mg_horde.qc:1407
float MGH_SpawnWavePrep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_SpawnWavePrep, 2);
	float playercount, playerscalar, t0, t1;
	int p, stemp, t2;
	// MGH_key_spawned = FALSE;
	G->MGH_key_spawned = G->cVR_OffHand;
	// if (MGH_HordeGetPlayersAlive() < 1)
	t1 = qc::MGH_HordeGetPlayersAlive() < 1.0f;
	if (QI(t1))
	{
		// dprint("WARNING: Last player died at round end, don't start new round!\n");
		QBUILTIN(qb::dprint, QSTR(55704, "WARNING: Last player died at round end, don't start new roun..."));
		// return 0;
		return 0.0f;
	}
	// p = find (world, classname, "info_horde_item");
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(55705, "info_horde_item"));
	// while (p)
	for (;;)
	{
		frame.loop (1);
		if (!p) break;
		// if (!p.wait)
		if (!QI(E(p)->wait))
		{
			// p.think = MGH_SpawnItem;
			Ent (p).set (&qfields::think, G->MGH_SpawnItem);
			// p.nextthink = time + random() * 2;
			t1 = qbi::random() * 2.0f;
			Ent (p).set (&qfields::nextthink, G->time + t1);
		}
		// p = find (p, classname, "info_horde_item");
		p = QBUILTINI(qb::find, p, fld::classname, QSTR(55705, "info_horde_item"));
	}
	// }
	// self.wave++;
	t2 = QCPP_ADDRESS(G->self, fld::wave, 153795);
	QCPP_STOREP(t2, QI(E(G->self)->wave + 1.0f));
	// dprint("wave ");
	QBUILTIN(qb::dprint, QSTR(55706, "wave "));
	// dprint(ftos(self.wave));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->self)->wave));
	// dprint("\n");
	QBUILTIN(qb::dprint, QSTR(53510, "\n"));
	// if (skill >= 3)
	if (G->skill >= 3.0f)
	{
		// temp_wave = self.wave + 6;
		t0 = E(G->self)->wave + 6.0f;
		// else if (skill >= 2)
	}
	else if (G->skill >= 2.0f)
	{
		// temp_wave = self.wave + 3;
		t0 = E(G->self)->wave + 3.0f;
		// else
		// temp_wave = self.wave;
	}
	else
	{
		t0 = E(G->self)->wave;
		// if ((temp_wave + 2) % 3 == 0)
	}
	t1 = qc::mod(t0 + 2.0f, 3.0f) == 0.0f;
	if (QI(t1))
	{
		// self.army = TRUE;
		game::self ().set (&qfields::army, G->TRUE_);
		// else
		// self.army = FALSE;
	}
	else
	{
		game::self ().set (&qfields::army, 0.0f);
		// playercount = MGH_HordeGetPlayersAlive();
	}
	playercount = qc::MGH_HordeGetPlayersAlive();
	// if (playercount >= 4)
	if (playercount >= 4.0f)
	{
		// playerscalar = 2;
		playerscalar = 2.0f;
		// else if (playercount >= 3)
	}
	else if (playercount >= 3.0f)
	{
		// playerscalar = 1.5;
		playerscalar = 1.5f;
		// else if (playercount >= 2)
	}
	else if (playercount >= 2.0f)
	{
		// playerscalar = 1.25;
		playerscalar = 1.25f;
		// else
		// playerscalar = 1;
	}
	else
	{
		playerscalar = 1.0f;
		// if (temp_wave % 3 == 0)
	}
	t1 = qc::mod(t0, 3.0f) == 0.0f;
	if (QI(t1))
	{
		// self.bosses = floor((temp_wave+1)/4);
		F(OFS_RETURN) = qbi::floor((t0 + 1.0f) / 4.0f);
		game::self ().set (&qfields::bosses, F(OFS_RETURN));
		// else if ((skill > 1) && (!self.army) && (temp_wave > 9))
	}
	else
	{
		t1 = G->skill > 1.0f;
		if (QI(t1))
		{
			t2 = QI(!E(G->self)->army);
		}
		t1 = t1 && QF(t2);
		if (t1 && (t0 > 9.0f))
		{
			// self.bosses = floor((temp_wave+1)/8);
			F(OFS_RETURN) = qbi::floor((t0 + 1.0f) / 8.0f);
			game::self ().set (&qfields::bosses, F(OFS_RETURN));
		}
		// self.elites = ceil((temp_wave - 1)/3) - floor(self.bosses/2);
	}
	F(OFS_RETURN) = qbi::ceil((t0 - 1.0f) / 3.0f);
	F(OFS_PARM0) = E(G->self)->bosses / 2.0f;
	t1 = F(OFS_RETURN);
	QCPP_BUILTIN(153871, 1, 33); // floor
	game::self ().set (&qfields::elites, t1 - F(OFS_RETURN));
	// self.elites = floor(self.elites * playerscalar);
	F(OFS_RETURN) = qbi::floor(E(G->self)->elites * playerscalar);
	game::self ().set (&qfields::elites, F(OFS_RETURN));
	// self.fodder = (temp_wave + 2) - (self.bosses * 2 + self.elites);
	t1 = (t0 + 2.0f) - ((E(G->self)->bosses * 2.0f) + E(G->self)->elites);
	game::self ().set (&qfields::fodder, t1);
	// self.fodder = floor(self.fodder * playerscalar);
	F(OFS_RETURN) = qbi::floor(E(G->self)->fodder * playerscalar);
	game::self ().set (&qfields::fodder, F(OFS_RETURN));
	// p = find (world, targetname, self.target);
	p = QBUILTINI(qb::find, G->world, fld::targetname, E(G->self)->target.bits ());
	// while(p)
	for (;;)
	{
		frame.loop (1);
		if (!p) break;
		// stemp = self;
		stemp = G->self.ofs ();
		// self = p;
		G->self = Ent (p);
		// if (self.use != SUB_Null)
		if (E(G->self)->use != G->SUB_Null)
		{
			// if (self.use)
			if (E(G->self)->use)
			{
				// self.use ();
				QCALLD(E(G->self)->use);
			}
			// self = stemp;
		}
		G->self = Ent (stemp);
		// p = find (p, targetname, self.target);
		p = QBUILTINI(qb::find, p, fld::targetname, E(G->self)->target.bits ());
	}
	// }
	// self.wait = TRUE;
	game::self ().set (&qfields::wait, G->TRUE_);
	// return 1;
	return 1.0f;
}

// vr_mg_horde.qc:1505
void MGH_Countdown4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_Countdown4, 3);
	const Ent self = game::self ();
	bool t0;
	// if (self.wave % 3 == 0)
	t0 = qc::mod(self->wave, 3.0f) == 0.0f;
	if (t0)
	{
		// MGH_CenterprintAll("$qc_horde_boss_wave");
		qc::MGH_CenterprintAll(QSTR(55707, "$qc_horde_boss_wave"));
		// else
		// MGH_CenterprintAll("$qc_horde_fight");
	}
	else
	{
		qc::MGH_CenterprintAll(QSTR(55708, "$qc_horde_fight"));
		// MGH_SpawnWave2();
	}
	qc::MGH_SpawnWave2();
	// sound(self, CHAN_VOICE, "misc/talk.wav", 1, ATTN_NONE);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(54050, "misc/talk.wav"), 1.0f, G->cVR_OffHand);
	// };
}

// vr_mg_horde.qc:1514
void MGH_Countdown3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_Countdown3, 2);
	const Ent self = game::self ();
	// MGH_CenterprintAll("1");
	qc::MGH_CenterprintAll(QSTR(54853, "1"));
	// self.think = MGH_Countdown4;
	self.set (&qfields::think, G->MGH_Countdown4);
	// self.nextthink = time + 1;
	self.set (&qfields::nextthink, G->time + 1.0f);
	// sound(self, CHAN_VOICE, "misc/talk.wav", 1, ATTN_NONE);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(54050, "misc/talk.wav"), 1.0f, G->cVR_OffHand);
	// };
}

// vr_mg_horde.qc:1521
void MGH_Countdown2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_Countdown2, 2);
	const Ent self = game::self ();
	// MGH_CenterprintAll("2");
	qc::MGH_CenterprintAll(QSTR(54925, "2"));
	// self.think = MGH_Countdown3;
	self.set (&qfields::think, G->MGH_Countdown3);
	// self.nextthink = time + 1;
	self.set (&qfields::nextthink, G->time + 1.0f);
	// sound(self, CHAN_VOICE, "misc/talk.wav", 1, ATTN_NONE);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(54050, "misc/talk.wav"), 1.0f, G->cVR_OffHand);
	// };
}

// vr_mg_horde.qc:1528
void MGH_Countdown ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_Countdown, 1);
	const Ent self = game::self ();
	float t0;
	// if (!MGH_SpawnWavePrep())
	t0 = qc::MGH_SpawnWavePrep();
	if (!QI(t0))
	{
		// return;
		return;
	}
	// MGH_CenterprintAll("3");
	qc::MGH_CenterprintAll(QSTR(54890, "3"));
	// self.think = MGH_Countdown2;
	self.set (&qfields::think, G->MGH_Countdown2);
	// self.nextthink = time + 1;
	self.set (&qfields::nextthink, G->time + 1.0f);
	// sound(self, CHAN_VOICE, "misc/talk.wav", 1, ATTN_NONE);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(54050, "misc/talk.wav"), 1.0f, G->cVR_OffHand);
	// };
}

// vr_mg_horde.qc:1540
void MGH_RespawnAllPlayers ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_RespawnAllPlayers, 4);
	int p, oself;
	// p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// while (p)
	for (;;)
	{
		frame.loop (1);
		if (!p) break;
		// if (p.deadflag > 0)
		if (E(p)->deadflag > 0.0f)
		{
			// oself = self;
			oself = G->self.ofs ();
			// self = p;
			G->self = Ent (p);
			// MGH_Revive();
			qc::MGH_Revive();
			// self = oself;
			G->self = Ent (oself);
		}
		// p = VR_NextPlayer(p);
		p = QBUILTINI(qb::find, p, fld::classname, QSTR(53483, "player"));
	}
	// }
	// };
}

// vr_mg_horde.qc:1563
void MGH_Wavecheck ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_Wavecheck, 3);
	const Ent self = game::self ();
	float t0;
	int t, t1;
	// if (self.wait) // still in the process of spawning monsters, don't wavecheck
	if (self->wait != 0.0f)
	{
		// return;
		return;
	}
	// self.think = MGH_Wavecheck;
	self.set (&qfields::think, G->MGH_Wavecheck);
	// self.nextthink = time + 10;
	t1 = QCPP_ADDRESS(G->self, fld::nextthink, 154009);
	QCPP_STOREP(t1, QI(G->time + 10.0f));
	// dprint("\n===============\n");
	QBUILTIN(qb::dprint, QSTR(55709, "\n===============\n"));
	// dprint("checking kills: ");
	QBUILTIN(qb::dprint, QSTR(55710, "checking kills: "));
	// dprint(ftos(killed_monsters));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->killed_monsters));
	// dprint(" of ");
	QBUILTIN(qb::dprint, QSTR(55711, " of "));
	// dprint(ftos(total_monsters));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->total_monsters));
	// dprint("\n");
	QBUILTIN(qb::dprint, QSTR(53510, "\n"));
	// if (killed_monsters + 3 >= total_monsters)
	if ((G->killed_monsters + 3.0f) >= G->total_monsters)
	{
		// t = find(world, MGH_category, MGH_CATEGORY_MONSTER);
		t = QBUILTINI(qb::find, G->world, fld::MGH_category, G->MGH_CATEGORY_MONSTER_);
		// while(t)
		for (;;)
		{
			frame.loop (1);
			if (!t) break;
			// if (t.health > 0)
			if (E(t)->health > 0.0f)
			{
				// dprint("Position of monster: ");
				QBUILTIN(qb::dprint, QSTR(55712, "Position of monster: "));
				// dprint(t.classname);
				QBUILTIN(qb::dprint, E(t)->classname.bits ());
				// dprint(" : ");
				QBUILTIN(qb::dprint, QSTR(55713, " : "));
				// dprint(vtos(t.origin));
				QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, E(t)->origin));
				// dprint("\n");
				QBUILTIN(qb::dprint, QSTR(53510, "\n"));
				// else
				// t.MGH_category = string_null;
			}
			else
			{
				Ent (t).set (&qfields::MGH_category, G->string_null);
				// t = find(t, MGH_category, MGH_CATEGORY_MONSTER);
			}
			t = QBUILTINI(qb::find, t, fld::MGH_category, G->MGH_CATEGORY_MONSTER_);
		}
		// }
	}
	// if ((self.wave % 3 == 0) || (self.wave < 3)) // Be exact?
	t0 = qc::mod(self->wave, 3.0f) == 0.0f;
	if (!QI(t0))
	{
		t1 = QI(self->wave < 3.0f);
	}
	if (t0 || QF(t1))
	{
		// dprint("check monsters killed as boss wave\n");
		QBUILTIN(qb::dprint, QSTR(55714, "check monsters killed as boss wave\n"));
		// if (MGH_HordeGetMonstersAlive() > 0) // testing the new way
		t0 = qc::MGH_HordeGetMonstersAlive() > 0.0f;
		if (!QI(t0)) goto s154082;
		// return;
		return;
	}
	// dprint("check monsters killed as any other wave\n");
	QBUILTIN(qb::dprint, QSTR(55715, "check monsters killed as any other wave\n"));
	// if (MGH_HordeGetMonstersAlive() > 5)
	t0 = qc::MGH_HordeGetMonstersAlive() > 5.0f;
	if (QI(t0))
	{
		// return;
		return;
	}
	// dprint("wavecheck looks good! Respawning players\n");
s154082:
	QBUILTIN(qb::dprint, QSTR(55716, "wavecheck looks good! Respawning players\n"));
	// self.wait = 1; // Revival telefrags cannot re-enter this completed wave.
	self.set (&qfields::wait, 1.0f);
	// MGH_RespawnAllPlayers();
	qc::MGH_RespawnAllPlayers();
	// self.think = MGH_Countdown;
	self.set (&qfields::think, G->MGH_Countdown);
	// if (self.wave % 3 == 0) // it was a boss wave
	t0 = qc::mod(self->wave, 3.0f) == 0.0f;
	if (QI(t0))
	{
		// if(!MGH_key_spawned) // key was already spawned, don't spawn another yet!
		if (!QI(G->MGH_key_spawned))
		{
			// MGH_GetKey();
			qc::MGH_GetKey();
		}
		// self.nextthink = time + 20; // in case the players are slow to find the key
		self.set (&qfields::nextthink, G->time + 20.0f);
		// else
		// self.nextthink = time;
	}
	else
	{
		self.set (&qfields::nextthink, G->time);
		// dprint("wavecheck now completed.\n");
	}
	QBUILTIN(qb::dprint, QSTR(55717, "wavecheck now completed.\n"));
	// };
}

// vr_mg_horde.qc:1638
void MGH_SetHorde ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_SetHorde, 2);
	const Ent self = game::self ();
	float t0, t1;
	int m;
	// dprint("TEST: It is September 23, 2021!\n"); // yoder sanity test
	QBUILTIN(qb::dprint, QSTR(55718, "TEST: It is September 23, 2021!\n"));
	// entity m = nextent(world); while(m) { if((m.flags & FL_MONSTER) && m.health > 0 && !m.MG_deferred) m.MGH_category=MGH_CATEGORY_MONSTER; m=nextent(m); }
	m = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		frame.loop (1);
		if (!m) break;
		t0 = (float)((int)E(m)->flags & (int)G->FL_MONSTER_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = E(m)->health > 0.0f;
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = !E(m)->MG_deferred;
		}
		if (t0 && t1)
		{
			Ent (m).set (&qfields::MGH_category, game::Str (G->MGH_CATEGORY_MONSTER_));
		}
		m = QBUILTINI(qb::nextent, m);
	}
	// self.think = MGH_Countdown;
	self.set (&qfields::think, G->MGH_Countdown);
	// self.nextthink = time + 1;
	self.set (&qfields::nextthink, G->time + 1.0f);
	// }
}

/*QUAKED horde_manager (1 0 0) (-8 -8 -8) (8 8 8)
Machine Horde manager with source waves, rewards, and spawn selection.
*/
// vr_mg_horde.qc:1650
void horde_manager ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::horde_manager, 1);
	const Ent self = game::self ();
	float t0;
	// if(!MG1_Campaign() || deathmatch) { remove(self); return; }
	t0 = !qc::MG1_Campaign();
	if (t0 || G->deathmatch)
	{
		QBUILTIN(qb::remove, G->self);
		return;
	}
	// MGH_PrecacheMonsters();
	qc::MGH_PrecacheMonsters();
	// MGH_horde_ent = self; MGH_initial_serverflags = serverflags; // set global reference to the horde manager
	G->MGH_horde_ent = G->self;
	G->MGH_initial_serverflags = G->serverflags;
	// if (!self.target)
	if (QCPP_SNOT(self->target))
	{
		// self.target = "horde_event"; // default name
		self.set (&qfields::target, game::Str (QSTR(55719, "horde_event")));
	}
	// self.targetname = "horde_manager";
	self.set (&qfields::targetname, game::Str (QSTR(55655, "horde_manager")));
	// self.think = MGH_SetHorde;
	self.set (&qfields::think, G->MGH_SetHorde);
	// self.nextthink = time + MGH_HORDE_START_DELAY;
	self.set (&qfields::nextthink, G->time + G->MOVETYPE_BOUNCE_);
	// self.use = MGH_Wavecheck;
	self.set (&qfields::use, G->MGH_Wavecheck);
	// self.wait = 1; // waiting before next wave?
	self.set (&qfields::wait, 1.0f);
	// self.delay = 9; // max number of  squads to spawn in a wave
	self.set (&qfields::delay, 9.0f);
	// self.wave = 0;
	self.set (&qfields::wave, 0.0f);
	// };
}

// vr_mg_horde.qc:1675
void MGH_PowerupFade ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_PowerupFade, 3);
	const Ent self = game::self ();
	float t0;
	// if (self.alpha > 0)
	if (self->alpha > 0.0f)
	{
		// self.alpha = self.alpha - 0.25 * frametime;
		t0 = self->alpha - (0.25f * G->frametime);
		self.set (&qfields::alpha, t0);
		// self.nextthink = time; // think next frame
		self.set (&qfields::nextthink, G->time);
		// }
		return;
	}
	// VR_Carry_Forget(self); remove(self);
	qc::VR_Carry_Forget(G->self.ofs ());
	QBUILTIN(qb::remove, G->self);
	// }
}

// vr_mg_horde.qc:1688
void MGH_horde_powerup_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_horde_powerup_think, 3);
	const Ent self = game::self ();
	// if (self.velocity_z < 0)
	if (self->velocity.z < 0.0f)
	{
		// dprint("WARNING: Powerup fell out of world. Remove\n");
		QBUILTIN(qb::dprint, QSTR(55720, "WARNING: Powerup fell out of world. Remove\n"));
		// VR_Carry_Forget(self); remove(self);
		qc::VR_Carry_Forget(G->self.ofs ());
		QBUILTIN(qb::remove, G->self);
		// };
		return;
	}
	// self.alpha = 1;
	self.set (&qfields::alpha, 1.0f);
	// self.think = MGH_PowerupFade;
	self.set (&qfields::think, G->MGH_PowerupFade);
	// self.nextthink = time;
	self.set (&qfields::nextthink, G->time);
	// };
}

// vr_mg_horde.qc:1703
void MGH_horde_spawn_powerup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_horde_spawn_powerup, 1);
	float t0;
	int powerup, caller;
	// if (!MGH_powerup_chance)
	if (!QI(G->MGH_powerup_chance))
	{
		// MGH_powerup_chance = MGH_DEFAULT_POWERUP_CHANCE;
		G->MGH_powerup_chance = G->MGH_DEFAULT_POWERUP_CHANCE_;
	}
	// if (random() < MGH_powerup_chance) // "if(1)" to guarantee powerup drop
	F(OFS_RETURN) = qbi::random();
	if (F(OFS_RETURN) < G->MGH_powerup_chance)
	{
		// dprint("powerup chance was: ");
		QBUILTIN(qb::dprint, QSTR(55721, "powerup chance was: "));
		// dprint(ftos(MGH_powerup_chance));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->MGH_powerup_chance));
		// dprint("\n");
		QBUILTIN(qb::dprint, QSTR(53510, "\n"));
		// MGH_powerup_chance = MGH_DEFAULT_POWERUP_CHANCE;
		G->MGH_powerup_chance = G->MGH_DEFAULT_POWERUP_CHANCE_;
		// local entity powerup = spawn();
		powerup = QBUILTINI(qb::spawn);
		// setorigin (powerup, self.origin + '0 0 0');
		QBUILTIN(qb::setorigin, powerup, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 0.0f));
		// powerup.flags = FL_ITEM;
		Ent (powerup).set (&qfields::flags, G->QVR_VRBITS0_MAINHAND_RELOADING_);
		// powerup.solid = SOLID_TRIGGER;
		Ent (powerup).set (&qfields::solid, G->TRUE_);
		// powerup.movetype = MOVETYPE_BOUNCE;
		Ent (powerup).set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
		// powerup.velocity = '0 0 300';
		Ent (powerup).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 300.0f));
		// powerup.touch = MGH_powerup_touch; powerup.handtouch=MGH_powerup_touch; powerup.carry_use=MGH_powerup_touch; powerup.MGH_powerup_expire=time+14; powerup.MGH_exp
		Ent (powerup).set (&qfields::touch, G->MGH_powerup_touch);
		Ent (powerup).set (&qfields::handtouch, G->MGH_powerup_touch);
		Ent (powerup).set (&qfields::carry_use, G->MGH_powerup_touch);
		Ent (powerup).set (&qfields::MGH_powerup_expire, G->time + 14.0f);
		Ent (powerup).set (&qfields::MGH_expiring, G->TRUE_);
		// powerup.think = SUB_Null;
		Ent (powerup).set (&qfields::think, G->SUB_Null);
		// powerup.nextthink = 0;
		Ent (powerup).set (&qfields::nextthink, 0.0f);
		// if (random() < 0.25) // spawn pentagram (invulnerability)
		t0 = qbi::random() < 0.25f;
		if (QI(t0))
		{
			// powerup.noise = "items/protect.wav";
			Ent (powerup).set (&qfields::noise, game::Str (QSTR(54003, "items/protect.wav")));
			// setmodel(powerup, "progs/invulner.mdl");
			QBUILTIN(qb::setmodel, powerup, QSTR(54002, "progs/invulner.mdl"));
			// powerup.netname = "$qc_pentagram_of_protection";
			Ent (powerup).set (&qfields::netname, game::Str (QSTR(55722, "$qc_pentagram_of_protection")));
			// powerup.items = IT_INVULNERABILITY; powerup.vr_itemId = IID_INVULNERABILITY;
			Ent (powerup).set (&qfields::items, G->QVR_VRBITS0_MAINHAND_SECONDARY_);
			Ent (powerup).set (&qfields::vr_itemId, G->FL_CLIENT_);
			// powerup.classname = "item_artifact_invulnerability";
			Ent (powerup).set (&qfields::classname, game::Str (QSTR(53997, "item_artifact_invulnerability")));
			// else // spawn quad damage
			// powerup.noise = "items/damage.wav";
		}
		else
		{
			Ent (powerup).set (&qfields::noise, game::Str (QSTR(54016, "items/damage.wav")));
			// setmodel(powerup, "progs/quaddama.mdl");
			QBUILTIN(qb::setmodel, powerup, QSTR(54015, "progs/quaddama.mdl"));
			// powerup.netname = "$qc_quad_damage";
			Ent (powerup).set (&qfields::netname, game::Str (QSTR(55723, "$qc_quad_damage")));
			// powerup.items = IT_QUAD; powerup.vr_itemId = IID_QUAD;
			Ent (powerup).set (&qfields::items, G->QVR_VRBITS0_MAINHAND_PRIMARY_);
			Ent (powerup).set (&qfields::vr_itemId, G->MOVETYPE_BOUNCE_);
			// powerup.classname = "item_artifact_super_damage";
			Ent (powerup).set (&qfields::classname, game::Str (QSTR(54001, "item_artifact_super_damage")));
			// setsize (powerup, '-12 -12 -12', '12 12 12'); entity caller=self; self=powerup; VR_PickupObj_Mark(QVR_PICKUPOBJ_HOLSTER); self=caller;
		}
		QBUILTIN(qb::setsize, powerup, glm::vec3(-12.0f, -12.0f, -12.0f), glm::vec3(12.0f, 12.0f, 12.0f));
		caller = G->self.ofs ();
		G->self = Ent (powerup);
		qc::VR_PickupObj_Mark(G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		G->self = Ent (caller);
		// };
		return;
	}
	// MGH_powerup_chance = MGH_powerup_chance + MGH_POWERUP_CHANCE_GAIN;
	G->MGH_powerup_chance = G->MGH_powerup_chance + G->MGH_DEFAULT_POWERUP_CHANCE_;
	// };
}

// vr_mg_horde.qc:1757
void MGH_remote_wavecheck ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_remote_wavecheck, 3);
	int stemp;
	// if(!MGH_horde_ent || (intermission_running))
	if (QCPP_ENOT(G->MGH_horde_ent) || G->intermission_running)
	{
		// dprint("no wavecheck.");
		QBUILTIN(qb::dprint, QSTR(55724, "no wavecheck."));
		// if (!MGH_horde_ent)
		if (!G->MGH_horde_ent)
		{
			// dprint(" no horde ent found.");
			QBUILTIN(qb::dprint, QSTR(55725, " no horde ent found."));
		}
		// if (intermission_running)
		if (G->intermission_running != 0.0f)
		{
			// dprint(" intermission running.");
			QBUILTIN(qb::dprint, QSTR(55726, " intermission running."));
		}
		// dprint("\n\n");
		QBUILTIN(qb::dprint, QSTR(55727, "\n\n"));
		// return;
		return;
	}
	// dprint("remote wavecheck from: ");
	QBUILTIN(qb::dprint, QSTR(55728, "remote wavecheck from: "));
	// dprint(self.classname);
	QBUILTIN(qb::dprint, E(G->self)->classname.bits ());
	// dprint("\n");
	QBUILTIN(qb::dprint, QSTR(53510, "\n"));
	// local entity stemp = self; // the entity that is triggering the remote wavecheck
	stemp = G->self.ofs ();
	// self = MGH_horde_ent;
	G->self = G->MGH_horde_ent;
	// self.use();
	QCALLD(E(G->self)->use);
	// self = stemp; // set self back to whatever it was
	G->self = Ent (stemp);
	// };
}

// vr_mg_horde.qc:1784
float MGH_CheckBlockedSpawn (int spawnpoint)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_CheckBlockedSpawn, 5);
	float t13 = F(80529); // (read before written on a path: the VM's slot)
	float blocked, t12;
	int p;
	glm::vec3 p_mins, p_maxs, s_mins, s_maxs;
	// local float blocked = FALSE;
	blocked = 0.0f;
	// if (spawnpoint.spawnflags & MGH_SKIP_BLOCK_CHECK)
	if ((float)((int)E(spawnpoint)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// while(p && !blocked)
	for (;;)
	{
		frame.loop (3);
		if (!(QF(p) && (!blocked))) break;
		// if ((p.health > 0) && (p.deadflag <= 0))
		t12 = E(p)->health > 0.0f;
		if (QI(t12))
		{
			t13 = E(p)->deadflag <= 0.0f;
		}
		if (t12 && t13)
		{
			// p_mins = p.origin + p.mins;
			p_mins = E(p)->origin + E(p)->mins;
			// p_maxs = p.origin + p.maxs;
			p_maxs = E(p)->origin + E(p)->maxs;
			// s_mins = spawnpoint.origin + spawnpoint.mins;
			s_mins = E(spawnpoint)->origin + E(spawnpoint)->mins;
			// s_maxs = spawnpoint.origin + spawnpoint.maxs;
			s_maxs = E(spawnpoint)->origin + E(spawnpoint)->maxs;
			// if (((p_maxs_x > s_mins_x) && (p_mins_x < s_maxs_x)) &&
			t13 = p_mins.x < s_maxs.x;
			t12 = (p_maxs.x > s_mins.x) && t13;
			if (QI(t12))
			{
				// ((p_maxs_y > s_mins_y) && (p_mins_y < s_maxs_y)) &&
				t13 = (p_maxs.y > s_mins.y) && (p_mins.y < s_maxs.y);
			}
			t12 = t12 && t13;
			if (QI(t12))
			{
				// ((p_maxs_z > s_mins_z) && (p_mins_z < s_maxs_z)))
				t13 = (p_maxs.z > s_mins.z) && (p_mins.z < s_maxs.z);
			}
			if (t12 && t13)
			{
				// dprint("player blocking spawn\n");
				QBUILTIN(qb::dprint, QSTR(55729, "player blocking spawn\n"));
				// blocked = TRUE;
				blocked = G->TRUE_;
			}
			// p = VR_NextPlayer(p);
		}
		p = QBUILTINI(qb::find, p, fld::classname, QSTR(53483, "player"));
	}
	// }
	// return blocked;
	return blocked;
}

// vr_mg_horde.qc:1814
float MGH_Active ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_Active, 1);
	float t0;
	// float() MGH_Active = { return MG1_Campaign() && MGH_horde_ent != world; };
	t0 = qc::MG1_Campaign();
	return t0 && (G->MGH_horde_ent != G->world);
}

// vr_mg_horde.qc:1815
void MGH_CenterprintAll (int text)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_CenterprintAll, 4);
	int p;
	// entity p = VR_Player(); while(p) { centerprint(p,text); p=VR_NextPlayer(p); }
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	for (;;)
	{
		frame.loop (1);
		if (!p) break;
		qc::centerprint(p, text);
		p = QBUILTINI(qb::find, p, fld::classname, QSTR(53483, "player"));
	}
	// };
}

// vr_mg_horde.qc:1818
void MGH_SilentFog (glm::vec3 org)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_SilentFog, 3);
	// WriteByte(MSG_BROADCAST,SVC_TEMPENTITY); WriteByte(MSG_BROADCAST,TE_TELEPORT);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	qc::WriteByte(G->cVR_OffHand, G->IID_WETSUIT_);
	// WriteCoord(MSG_BROADCAST,org_x); WriteCoord(MSG_BROADCAST,org_y); WriteCoord(MSG_BROADCAST,org_z);
	qc::WriteCoord(G->cVR_OffHand, org.x);
	qc::WriteCoord(G->cVR_OffHand, org.y);
	qc::WriteCoord(G->cVR_OffHand, org.z);
	// };
}

// vr_mg_horde.qc:1822
void MGH_PlacePickup (int item, float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_PlacePickup, 9);
	float ternary, ternary_77503;
	int caller, t0;
	// entity caller=self; self=item;
	caller = G->self.ofs ();
	G->self = Ent (item);
	// item.handtouch=item.touch;
	Ent (item).set (&qfields::handtouch, E(item)->touch);
	// if(kind == 1 || kind == 2) {
	if ((kind == 1.0f) || (kind == 2.0f))
	{
		// if(kind == 1 ? cvar_hget(cvarh_vr_forcegrabbable_ammo_boxes) : cvar_hget(cvarh_vr_forcegrabbable_health_boxes)) MakeItemGrabbable();
		if (kind == 1.0f)
		{
			t0 = QI(qbi::cvar_hget(G->cvarh_vr_forcegrabbable_ammo_boxes));
			ternary = QF(t0);
		}
		else
		{
			ternary = qbi::cvar_hget(G->cvarh_vr_forcegrabbable_health_boxes);
		}
		if (ternary != 0.0f)
		{
			qc::MakeItemGrabbable();
			// else VRScalePickup();
		}
		else
		{
			qc::VRScalePickup();
			// } else {
			// item.carry_use = item.handtouch;
		}
	}
	else
	{
		Ent (item).set (&qfields::carry_use, E(item)->handtouch);
		// VR_PickupObj_Mark(kind == 3 ? QVR_PICKUPOBJ_ARMOUR : QVR_PICKUPOBJ_HOLSTER);
		if (kind == 3.0f)
		{
			ternary_77503 = G->TRUE_;
		}
		else
		{
			ternary_77503 = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		}
		qc::VR_PickupObj_Mark(ternary_77503);
		// self=caller;
	}
	G->self = Ent (caller);
	// };
}

// vr_mg_horde.qc:1834
void MGH_Revive ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_Revive, 12);
	int mainrecord, offrecord, record0, record1, record2, record3, record4, record5;
	// entity mainrecord=self.weaponinst, offrecord=self.weaponinst2;
	mainrecord = E(G->self)->weaponinst.ofs ();
	offrecord = E(G->self)->weaponinst2.ofs ();
	// entity record0=self.holsterweaponinst0;
	record0 = E(G->self)->holsterweaponinst0.ofs ();
	// entity record1=self.holsterweaponinst1;
	record1 = E(G->self)->holsterweaponinst1.ofs ();
	// entity record2=self.holsterweaponinst2;
	record2 = E(G->self)->holsterweaponinst2.ofs ();
	// entity record3=self.holsterweaponinst3;
	record3 = E(G->self)->holsterweaponinst3.ofs ();
	// entity record4=self.holsterweaponinst4;
	record4 = E(G->self)->holsterweaponinst4.ofs ();
	// entity record5=self.holsterweaponinst5;
	record5 = E(G->self)->holsterweaponinst5.ofs ();
	// self.health=self.max_health; SetChangeParms(); self.MGH_reviving=TRUE; PutClientInServer(); self.MGH_reviving=FALSE;
	game::self ().set (&qfields::health, E(G->self)->max_health);
	qc::SetChangeParms();
	game::self ().set (&qfields::MGH_reviving, G->TRUE_);
	qc::PutClientInServer();
	game::self ().set (&qfields::MGH_reviving, 0.0f);
	// self.weaponinst=mainrecord; self.weaponinst2=offrecord;
	game::self ().set (&qfields::weaponinst, Ent (mainrecord));
	game::self ().set (&qfields::weaponinst2, Ent (offrecord));
	// self.holsterweaponinst0=record0;
	game::self ().set (&qfields::holsterweaponinst0, Ent (record0));
	// self.holsterweaponinst1=record1;
	game::self ().set (&qfields::holsterweaponinst1, Ent (record1));
	// self.holsterweaponinst2=record2;
	game::self ().set (&qfields::holsterweaponinst2, Ent (record2));
	// self.holsterweaponinst3=record3;
	game::self ().set (&qfields::holsterweaponinst3, Ent (record3));
	// self.holsterweaponinst4=record4;
	game::self ().set (&qfields::holsterweaponinst4, Ent (record4));
	// self.holsterweaponinst5=record5;
	game::self ().set (&qfields::holsterweaponinst5, Ent (record5));
	// self.health=self.max_health; MGH_horde_set_keys(self); MGH_ResetHunger(self);
	game::self ().set (&qfields::health, E(G->self)->max_health);
	qc::MGH_horde_set_keys(G->self.ofs ());
	qc::MGH_ResetHunger(G->self.ofs ());
	// };
}

// vr_mg_horde.qc:1854
void MGH_DeathThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_DeathThink, 2);
	bool t0;
	// if(coop && MGH_HordeGetPlayersAlive() > 0) return;
	t0 = G->coop != 0.0f;
	if (t0)
	{
		t0 = qc::MGH_HordeGetPlayersAlive() > 0.0f;
	}
	if (G->coop && t0)
	{
		return;
	}
	// if(MGH_restart_queued) return;
	if (G->MGH_restart_queued != 0.0f)
	{
		return;
	}
	// MGH_restart_queued = TRUE;
	G->MGH_restart_queued = G->TRUE_;
	// serverflags = MGH_initial_serverflags;
	G->serverflags = G->MGH_initial_serverflags;
	// localcmd("restart fresh\n");
	QBUILTIN(qb::localcmd, QSTR(55730, "restart fresh\n"));
	// };
}

// vr_mg_horde.qc:1866
void MGH_ResetHunger (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_ResetHunger, 1);
	float t0;
	// void(entity p) MGH_ResetHunger = { if(MGH_Active() && (serverflags & 2)) p.MGH_hunger_time=time+10; };
	t0 = qc::MGH_Active();
	if (t0 && (float)((int)G->serverflags & (int)2.0f))
	{
		Ent (p).set (&qfields::MGH_hunger_time, G->time + 10.0f);
	}
}

// vr_mg_horde.qc:1867
void MGH_RuneHunger ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_RuneHunger, 1);
	const Ent self = game::self ();
	int p;
	// if(!MGH_Active() || !(self.spawnflags & 2)) return;
	if (!qc::MGH_Active() || !(float)((int)self->spawnflags & (int)2.0f))
	{
		return;
	}
	// entity p=VR_Player(); while(p) { p.MGH_hunger_time=time+10; p=VR_NextPlayer(p); }
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	for (;;)
	{
		frame.loop (1);
		if (!p) break;
		Ent (p).set (&qfields::MGH_hunger_time, G->time + 10.0f);
		p = QBUILTINI(qb::find, p, fld::classname, QSTR(53483, "player"));
	}
	// };
}

// vr_mg_horde.qc:1871
void MGH_Kill (int attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_Kill, 1);
	const Ent self = game::self ();
	float t0, t1;
	// if(!MGH_Active()) return;
	t0 = qc::MGH_Active();
	if (!QI(t0))
	{
		return;
	}
	// if(self.classname == "player") {
	if (QCPP_SEQ(self->classname, QSTR(53483, "player")))
	{
		// self.MGH_killspree=0;
		self.set (&qfields::MGH_killspree, 0.0f);
		// if(attacker.classname == "player" && attacker!=self) { attacker.MGH_killspree=0; attacker.MGH_killtime=0; attacker.frags-=2; }
		if (QCPP_SEQ(E(attacker)->classname, QSTR(53483, "player")) && (attacker != G->self.ofs ()))
		{
			Ent (attacker).set (&qfields::MGH_killspree, 0.0f);
			Ent (attacker).set (&qfields::MGH_killtime, 0.0f);
			Ent (attacker).set (&qfields::frags, E(attacker)->frags - 2.0f);
		}
		// return;
		return;
	}
	// if(!(self.flags & FL_MONSTER)) return;
	if (!QI((float)((int)self->flags & (int)G->FL_MONSTER_)))
	{
		return;
	}
	// if(attacker.classname == "player") {
	if (QCPP_SEQ(E(attacker)->classname, QSTR(53483, "player")))
	{
		// attacker.frags++;
		Ent (attacker).set (&qfields::frags, E(attacker)->frags + 1.0f);
		// if(time > attacker.MGH_killtime) attacker.MGH_killspree=0;
		if (G->time > E(attacker)->MGH_killtime)
		{
			Ent (attacker).set (&qfields::MGH_killspree, 0.0f);
		}
		// attacker.MGH_killspree++; attacker.MGH_killtime=time+2;
		Ent (attacker).set (&qfields::MGH_killspree, E(attacker)->MGH_killspree + 1.0f);
		Ent (attacker).set (&qfields::MGH_killtime, G->time + 2.0f);
		// if(attacker.MGH_killspree >= 2) sprint(attacker,sprintf("Horde kill streak: %g\n",attacker.MGH_killspree));
		if (E(attacker)->MGH_killspree >= 2.0f)
		{
			QBUILTIN(qb::sprintf, QSTR(55731, "Horde kill streak: %g\n"), E(attacker)->MGH_killspree);
			qc::sprint(attacker, QI(F(OFS_RETURN)));
		}
		// self.MGH_corpse_expire=time+11+random()*5; self.MGH_expiring=TRUE;
	}
	t0 = G->time + 11.0f;
	t1 = qbi::random() * 5.0f;
	t0 = t0 + t1;
	self.set (&qfields::MGH_corpse_expire, t0);
	self.set (&qfields::MGH_expiring, G->TRUE_);
	// MGH_horde_spawn_powerup();
	qc::MGH_horde_spawn_powerup();
	// MGH_remote_wavecheck();
	qc::MGH_remote_wavecheck();
	// };
}

// vr_mg_horde.qc:1890
void MGH_PowerupFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_PowerupFrame, 1);
	float t1 = F(80529); // (read before written on a path: the VM's slot)
	float t0;
	int e, next;
	// if(!MGH_Active()) return;
	t0 = qc::MGH_Active();
	if (!QI(t0))
	{
		return;
	}
	// entity e=findflags(world,MGH_expiring,1); while(e) {
	e = QBUILTINI(qb::findflags, G->world, fld::MGH_expiring, 1.0f);
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// entity next=findflags(e,MGH_expiring,1);
		next = QBUILTINI(qb::findflags, e, fld::MGH_expiring, 1.0f);
		// if(e.MGH_corpse_expire > 0 && e.health <= 0) {
		t0 = E(e)->MGH_corpse_expire > 0.0f;
		if (QI(t0))
		{
			t1 = E(e)->health <= 0.0f;
		}
		if (t0 && t1)
		{
			// if(time >= e.MGH_corpse_expire) { VR_Carry_Forget(e); VR_Head_StopFlies(e); remove(e); e=next; continue; }
			if (G->time >= E(e)->MGH_corpse_expire)
			{
				qc::VR_Carry_Forget(e);
				qc::VR_Head_StopFlies(e);
				QBUILTIN(qb::remove, e);
				e = next;
				continue;
			}
			// else if(time > e.MGH_corpse_expire-1) e.alpha=e.MGH_corpse_expire-time;
			if (G->time > (E(e)->MGH_corpse_expire + -1.0f))
			{
				t1 = QF(QCPP_ADDRESS(e, fld::alpha, 154640));
				QCPP_STOREP(QI(t1), QI(E(e)->MGH_corpse_expire - G->time));
			}
			// if(e.MGH_powerup_expire > 0) {
		}
		if (E(e)->MGH_powerup_expire > 0.0f)
		{
			// if(time >= e.MGH_powerup_expire) { VR_Carry_Forget(e); remove(e); }
			if (G->time >= E(e)->MGH_powerup_expire)
			{
				qc::VR_Carry_Forget(e);
				QBUILTIN(qb::remove, e);
				// else if(time > e.MGH_powerup_expire-4) e.alpha=(e.MGH_powerup_expire-time)*0.25;
			}
			else if (G->time > (E(e)->MGH_powerup_expire + -4.0f))
			{
				t1 = QF(QCPP_ADDRESS(e, fld::alpha, 154660));
				QCPP_STOREP(QI(t1), QI((E(e)->MGH_powerup_expire - G->time) * 0.25f));
			}
			// e=next;
		}
		e = next;
	}
	// }
	// };
}

// vr_mg_horde.qc:1906
int MGH_SelectSpawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_SelectSpawn, 1);
	float t1 = F(80529); // (read before written on a path: the VM's slot)
	float blocked, t0;
	int spot, thing;
	// if(!MGH_Active()) return world;
	t0 = qc::MGH_Active();
	if (!QI(t0))
	{
		return G->world.ofs ();
	}
	// entity spot=find(world,classname,"info_player_coop");
	spot = QBUILTINI(qb::find, G->world, fld::classname, QSTR(55342, "info_player_coop"));
	// while(spot) {
	for (;;)
	{
		frame.loop (1);
		if (!spot) break;
		// entity thing=findradius(spot.origin,64); float blocked=FALSE;
		thing = QBUILTINI(qb::findradius, E(spot)->origin, 64.0f);
		blocked = 0.0f;
		// while(thing) { if(thing.classname=="player" && thing.health>0 && thing!=self) blocked=TRUE; thing=thing.chain; }
		for (;;)
		{
			frame.loop (1);
			if (!thing) break;
			t0 = QCPP_SEQ(E(thing)->classname, QSTR(53483, "player")) && E(thing)->health > 0.0f;
			t1 = thing != G->self.ofs ();
			if (t0 && t1)
			{
				blocked = G->TRUE_;
			}
			thing = E(thing)->chain.ofs ();
		}
		// if(!blocked) return spot;
		if (!QI(blocked))
		{
			return spot;
		}
		// spot=find(spot,classname,"info_player_coop");
		spot = QBUILTINI(qb::find, spot, fld::classname, QSTR(55342, "info_player_coop"));
	}
	// }
	// return world;
	return G->world.ofs ();
}

// vr_mg_horde.qc:1918
void MGH_powerup_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_powerup_touch, 3);
	float t1 = F(80529); // (read before written on a path: the VM's slot)
	int t0;
	// if(other.classname != "player" || other.health <= 0 || self.model == string_null) return;
	t0 = QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player")));
	if (!t0)
	{
		t1 = E(G->other)->health <= 0.0f;
	}
	t0 = QI(QF(t0) || t1);
	if (!t0)
	{
		t1 = QCPP_SEQ(E(G->self)->model, G->string_null);
	}
	if (QF(t0) || t1)
	{
		return;
	}
	// powerup_touch(); VR_Carry_Forget(self); remove(self);
	qc::powerup_touch();
	qc::VR_Carry_Forget(G->self.ofs ());
	QBUILTIN(qb::remove, G->self);
	// };
}

// vr_mg_horde.qc:1923
void MGH_MarkMonster ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_MarkMonster, 4);
	const Ent self = game::self ();
	float t0, t1;
	// void() MGH_MarkMonster = { if((self.flags & FL_MONSTER) && self.health > 0) self.MGH_category=MGH_CATEGORY_MONSTER; };
	t0 = (float)((int)self->flags & (int)G->FL_MONSTER_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = self->health > 0.0f;
	}
	if (t0 && t1)
	{
		self.set (&qfields::MGH_category, game::Str (G->MGH_CATEGORY_MONSTER_));
	}
}

// vr_mg_horde.qc:1925
int MGH_NextArena ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_NextArena, 2);
	float current, i, tries;
	int name;
	bool t0;
	// float current=0, i=1;
	current = 0.0f;
	i = 1.0f;
	// while(i<=7) { if(mapname==sprintf("horde%g",i)) current=i; i++; }
	for (;;)
	{
		frame.loop (2);
		if (!(i <= 7.0f)) break;
		QBUILTIN(qb::sprintf, QSTR(55732, "horde%g"), i);
		if (QCPP_SEQ(G->mapname, I(OFS_RETURN)))
		{
			current = i;
		}
		i = i + 1.0f;
	}
	// i=current+1; float tries=0;
	i = current + 1.0f;
	tries = 0.0f;
	// while(tries<7) { if(i>7) i=1; string name=sprintf("horde%g",i); if(fileexists(sprintf("maps/%s.bsp",name))) return name; i++; tries++; }
	for (;;)
	{
		frame.loop (2);
		if (!(tries < 7.0f)) break;
		if (i > 7.0f)
		{
			i = 1.0f;
		}
		name = QBUILTINI(qb::sprintf, QSTR(55732, "horde%g"), i);
		t0 = QBUILTINF(qb::fileexists, QBUILTINF(qb::sprintf, QSTR(55733, "maps/%s.bsp"), name)) != 0.0f;
		if (t0)
		{
			return name;
		}
		i = i + 1.0f;
		tries = tries + 1.0f;
	}
	// return mapname;
	return G->mapname.id ();
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_MGH_SQUADS ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_MGH_SQUADS (F(OFS_PARM0));
}
void ArrayGet_MGH_WAVES ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_MGH_WAVES (F(OFS_PARM0));
}
void MGH_HordeGetPlayersAlive ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MGH_HordeGetPlayersAlive ();
}
void MGH_HordeGetMonstersAlive ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MGH_HordeGetMonstersAlive ();
}
void MGH_HordeFindTarget ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::MGH_HordeFindTarget ();
}
void MGH_monster_start_use ()
{
	float *const qg = qcvm->globals;
	qc::MGH_monster_start_use ();
	QCPP_DONEG();
}
void info_monster_start ()
{
	float *const qg = qcvm->globals;
	qc::info_monster_start ();
	QCPP_DONEG();
}
void info_monster_start_ranged ()
{
	float *const qg = qcvm->globals;
	qc::info_monster_start_ranged ();
	QCPP_DONEG();
}
void info_monster_start_flying ()
{
	float *const qg = qcvm->globals;
	qc::info_monster_start_flying ();
	QCPP_DONEG();
}
void info_monster_start_boss ()
{
	float *const qg = qcvm->globals;
	qc::info_monster_start_boss ();
	QCPP_DONEG();
}
void info_horde_ammo ()
{
	float *const qg = qcvm->globals;
	qc::info_horde_ammo ();
	QCPP_DONEG();
}
void info_horde_item ()
{
	float *const qg = qcvm->globals;
	qc::info_horde_item ();
	QCPP_DONEG();
}
void info_horde_key ()
{
	float *const qg = qcvm->globals;
	qc::info_horde_key ();
	QCPP_DONEG();
}
void MGH_PrecacheMonsters ()
{
	float *const qg = qcvm->globals;
	qc::MGH_PrecacheMonsters ();
	QCPP_DONEG();
}
void MGH_SpawnMonster ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::MGH_SpawnMonster (I(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2));
}
void MGH_MonsterStart ()
{
	float *const qg = qcvm->globals;
	qc::MGH_MonsterStart ();
	QCPP_DONEG();
}
void MGH_horde_ammo_touch ()
{
	float *const qg = qcvm->globals;
	qc::MGH_horde_ammo_touch ();
	QCPP_DONEG();
}
void MGH_horde_health_touch ()
{
	float *const qg = qcvm->globals;
	qc::MGH_horde_health_touch ();
	QCPP_DONEG();
}
void MGH_horde_armor_touch ()
{
	float *const qg = qcvm->globals;
	qc::MGH_horde_armor_touch ();
	QCPP_DONEG();
}
void MGH_horde_print_keys ()
{
	float *const qg = qcvm->globals;
	qc::MGH_horde_print_keys ();
	QCPP_DONEG();
}
void MGH_horde_set_keys ()
{
	float *const qg = qcvm->globals;
	qc::MGH_horde_set_keys (I(OFS_PARM0));
	QCPP_DONEG();
}
void MGH_horde_key_set_all ()
{
	float *const qg = qcvm->globals;
	qc::MGH_horde_key_set_all (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void MGH_horde_key_give_all ()
{
	float *const qg = qcvm->globals;
	qc::MGH_horde_key_give_all (F(OFS_PARM0));
	QCPP_DONEG();
}
void MGH_horde_key_remove_all ()
{
	float *const qg = qcvm->globals;
	qc::MGH_horde_key_remove_all (F(OFS_PARM0));
	QCPP_DONEG();
}
void MGH_horde_key_give ()
{
	float *const qg = qcvm->globals;
	qc::MGH_horde_key_give (F(OFS_PARM0));
	QCPP_DONEG();
}
void MGH_horde_key_spend ()
{
	float *const qg = qcvm->globals;
	qc::MGH_horde_key_spend (F(OFS_PARM0));
	QCPP_DONEG();
}
void MGH_horde_key_touch ()
{
	float *const qg = qcvm->globals;
	qc::MGH_horde_key_touch ();
	QCPP_DONEG();
}
void MGH_SpawnAmmo ()
{
	float *const qg = qcvm->globals;
	qc::MGH_SpawnAmmo ();
	QCPP_DONEG();
}
void MGH_SpawnItem ()
{
	float *const qg = qcvm->globals;
	qc::MGH_SpawnItem ();
	QCPP_DONEG();
}
void MGH_SpawnKey ()
{
	float *const qg = qcvm->globals;
	qc::MGH_SpawnKey (F(OFS_PARM0));
	QCPP_DONEG();
}
void MGH_SpawnGoldKey ()
{
	float *const qg = qcvm->globals;
	qc::MGH_SpawnGoldKey ();
	QCPP_DONEG();
}
void MGH_SpawnSilverKey ()
{
	float *const qg = qcvm->globals;
	qc::MGH_SpawnSilverKey ();
	QCPP_DONEG();
}
void MGH_GetKey ()
{
	float *const qg = qcvm->globals;
	qc::MGH_GetKey ();
	QCPP_DONEG();
}
void MGH_SpawnSquad2 ()
{
	float *const qg = qcvm->globals;
	qc::MGH_SpawnSquad2 (I(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2));
	QCPP_DONEG();
}
void MGH_WaveRow ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MGH_WaveRow (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void MGH_HordeFindSpawnpoint ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::MGH_HordeFindSpawnpoint (F(OFS_PARM0));
}
void MGH_SpawnWave2 ()
{
	float *const qg = qcvm->globals;
	qc::MGH_SpawnWave2 ();
	QCPP_DONEG();
}
void MGH_SpawnWavePrep ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MGH_SpawnWavePrep ();
}
void MGH_Countdown4 ()
{
	float *const qg = qcvm->globals;
	qc::MGH_Countdown4 ();
	QCPP_DONEG();
}
void MGH_Countdown3 ()
{
	float *const qg = qcvm->globals;
	qc::MGH_Countdown3 ();
	QCPP_DONEG();
}
void MGH_Countdown2 ()
{
	float *const qg = qcvm->globals;
	qc::MGH_Countdown2 ();
	QCPP_DONEG();
}
void MGH_Countdown ()
{
	float *const qg = qcvm->globals;
	qc::MGH_Countdown ();
	QCPP_DONEG();
}
void MGH_RespawnAllPlayers ()
{
	float *const qg = qcvm->globals;
	qc::MGH_RespawnAllPlayers ();
	QCPP_DONEG();
}
void MGH_Wavecheck ()
{
	float *const qg = qcvm->globals;
	qc::MGH_Wavecheck ();
	QCPP_DONEG();
}
void MGH_SetHorde ()
{
	float *const qg = qcvm->globals;
	qc::MGH_SetHorde ();
	QCPP_DONEG();
}
void horde_manager ()
{
	float *const qg = qcvm->globals;
	qc::horde_manager ();
	QCPP_DONEG();
}
void MGH_PowerupFade ()
{
	float *const qg = qcvm->globals;
	qc::MGH_PowerupFade ();
	QCPP_DONEG();
}
void MGH_horde_powerup_think ()
{
	float *const qg = qcvm->globals;
	qc::MGH_horde_powerup_think ();
	QCPP_DONEG();
}
void MGH_horde_spawn_powerup ()
{
	float *const qg = qcvm->globals;
	qc::MGH_horde_spawn_powerup ();
	QCPP_DONEG();
}
void MGH_remote_wavecheck ()
{
	float *const qg = qcvm->globals;
	qc::MGH_remote_wavecheck ();
	QCPP_DONEG();
}
void MGH_CheckBlockedSpawn ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MGH_CheckBlockedSpawn (I(OFS_PARM0));
}
void MGH_Active ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MGH_Active ();
}
void MGH_CenterprintAll ()
{
	float *const qg = qcvm->globals;
	qc::MGH_CenterprintAll (I(OFS_PARM0));
	QCPP_DONEG();
}
void MGH_SilentFog ()
{
	float *const qg = qcvm->globals;
	qc::MGH_SilentFog (QV(OFS_PARM0));
	QCPP_DONEG();
}
void MGH_PlacePickup ()
{
	float *const qg = qcvm->globals;
	qc::MGH_PlacePickup (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void MGH_Revive ()
{
	float *const qg = qcvm->globals;
	qc::MGH_Revive ();
	QCPP_DONEG();
}
void MGH_DeathThink ()
{
	float *const qg = qcvm->globals;
	qc::MGH_DeathThink ();
	QCPP_DONEG();
}
void MGH_ResetHunger ()
{
	float *const qg = qcvm->globals;
	qc::MGH_ResetHunger (I(OFS_PARM0));
	QCPP_DONEG();
}
void MGH_RuneHunger ()
{
	float *const qg = qcvm->globals;
	qc::MGH_RuneHunger ();
	QCPP_DONEG();
}
void MGH_Kill ()
{
	float *const qg = qcvm->globals;
	qc::MGH_Kill (I(OFS_PARM0));
	QCPP_DONEG();
}
void MGH_PowerupFrame ()
{
	float *const qg = qcvm->globals;
	qc::MGH_PowerupFrame ();
	QCPP_DONEG();
}
void MGH_SelectSpawn ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::MGH_SelectSpawn ();
}
void MGH_powerup_touch ()
{
	float *const qg = qcvm->globals;
	qc::MGH_powerup_touch ();
	QCPP_DONEG();
}
void MGH_MarkMonster ()
{
	float *const qg = qcvm->globals;
	qc::MGH_MarkMonster ();
	QCPP_DONEG();
}
void MGH_NextArena ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::MGH_NextArena ();
}
} // namespace qct
