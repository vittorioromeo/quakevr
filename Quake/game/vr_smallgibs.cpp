// vr_smallgibs.cpp -- the game code of QuakeC's vr_smallgibs.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_smallgibs.h"
#include "decls/combat.h"
#include "vr_gibblast.h"
#include "decls/player.h"
#include "decls/vr_carry.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_smallgibs.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_dmgflags.h"
#include "../vr/cvars/vr_cvars_smallgibs.hpp"

namespace
{
namespace g
{
constexpr int vr_sgib_ringid = 8975;
constexpr int vr_sgib_ring = 8719;
constexpr int vr_sgib_st_n = 8689;
constexpr int vr_sgib_st_v = 8709;
constexpr int vr_sgib_st_h = 8699;
constexpr int VR_SGIB_INFLICTORS_ = 9271;
constexpr int VR_SGIB_INFLICTOR_KINDS_ = 9284;
constexpr int VR_SGIB_NAMES_ = 9298;
constexpr int VR_SGIB_CDMG_ = 9307;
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
constexpr int VR_SmallGib_Precache = 1609;
constexpr int VR_Gib_SquishSound = 1610;
constexpr int VR_Gib_Squish = 1611;
constexpr int VR_SmallGib_RockSize = 1612;
constexpr int VR_SmallGib_SlotLive = 1613;
constexpr int VR_SmallGib_Count = 1614;
constexpr int VR_SmallGib_TrimOld = 1615;
constexpr int VR_SmallGib_Compact = 1616;
constexpr int VR_SmallGib_Remove = 1617;
constexpr int VR_SmallGib_MakeRoom = 1618;
constexpr int VR_SmallGib_Touch = 1619;
constexpr int VR_SmallGib_Rigid = 1620;
constexpr int VR_SmallGib_SpawnAs = 1621;
constexpr int VR_SmallGib_Spawn = 1622;
constexpr int VR_SmallGib_Tag = 1623;
constexpr int VR_SmallGib_Think = 1624;
constexpr int VR_SmallGib_Bleeds = 1625;
constexpr int VR_SmallGib_Mult = 1626;
constexpr int VR_SmallGib_Times = 1627;
constexpr int VR_SmallGib_CarryMults = 1628;
constexpr int VR_SmallGib_Kind = 1629;
constexpr int VR_SmallGib_KindName = 1630;
constexpr int VR_SmallGib_KindMult = 1631;
constexpr int VR_Corpse_DamageKind = 1632;
constexpr int VR_Corpse_DamageKindName = 1633;
constexpr int VR_Corpse_DamageKindMult = 1634;
constexpr int VR_SmallGib_Situation = 1635;
constexpr int VR_SmallGib_SitName = 1636;
constexpr int VR_SmallGib_SitMult = 1637;
constexpr int VR_SmallGib_Chance = 1638;
constexpr int VR_SmallGib_Where = 1639;
constexpr int VR_SmallGib_Fling = 1640;
constexpr int VR_SmallGib_Tear = 1641;
constexpr int VR_SmallGib_Roll = 1642;
constexpr int VR_SmallGib_Hit = 1643;
constexpr int VR_SmallGib_BlastBegin = 1644;
constexpr int VR_SmallGib_Pellet = 1645;
constexpr int VR_SmallGib_BlastEnd = 1646;
constexpr int VR_SmallGib_Gibbed = 1647;
constexpr int VR_SmallGib_Burst = 1648;
constexpr int VR_SmallGib_BurstOf = 1649;
constexpr int VR_SmallGib_Brains = 1650;
constexpr int VR_SmallGib_Stomp = 1651;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_head_gib_burst {55261}; // "a head gib burst"
constexpr game::StrImm a_head_pop {55260}; // "a head pop"
constexpr game::StrImm bash {54549}; // "bash"
constexpr game::StrImm blades {55228}; // "blades"
constexpr game::StrImm blunt {55229}; // "blunt"
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm bounds_check_failed_nl {76599}; // "bounds check failed\n"
constexpr game::StrImm brain_chunks {55257}; // "brain chunks"
constexpr game::StrImm burst {54220}; // "burst"
constexpr game::StrImm buzzsaw {53699}; // "buzzsaw"
constexpr game::StrImm chainsaw {55232}; // "chainsaw"
constexpr game::StrImm corpse_gibbing {55243}; // "corpse gibbing"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm explosions {55231}; // "explosions"
constexpr game::StrImm fire {55238}; // "fire"
constexpr game::StrImm fists {55237}; // "fists"
constexpr game::StrImm gibbing {55242}; // "gibbing"
constexpr game::StrImm guns {55240}; // "guns"
constexpr game::StrImm lightning {55236}; // "lightning"
constexpr game::StrImm melee {55239}; // "melee"
constexpr game::StrImm monster_mummy {53721}; // "monster_mummy"
constexpr game::StrImm nails {54057}; // "nails"
constexpr game::StrImm other {55226}; // "other"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm progs_gib3_mdl {53704}; // "progs/gib3.mdl"
constexpr game::StrImm progs_gib_brain1_mdl {55193}; // "progs/gib_brain1.mdl"
constexpr game::StrImm progs_gib_brain2_mdl {55194}; // "progs/gib_brain2.mdl"
constexpr game::StrImm progs_gib_brain3_mdl {55195}; // "progs/gib_brain3.mdl"
constexpr game::StrImm progs_vr_rock1_mdl {53712}; // "progs/vr_rock1.mdl"
constexpr game::StrImm progs_vr_rock2_mdl {53713}; // "progs/vr_rock2.mdl"
constexpr game::StrImm progs_vr_rock3_mdl {53714}; // "progs/vr_rock3.mdl"
constexpr game::StrImm progs_vr_rock4_mdl {55056}; // "progs/vr_rock4.mdl"
constexpr game::StrImm progs_vr_rock5_mdl {55057}; // "progs/vr_rock5.mdl"
constexpr game::StrImm progs_vr_tooth_mdl {55196}; // "progs/vr_tooth.mdl"
constexpr game::StrImm props {55230}; // "props"
constexpr game::StrImm quad {55249}; // ", quad"
constexpr game::StrImm sgibtrace_g_3f_s_quake_touch {55204}; // "sgibtrace: #%g %.3f s: Quake touch with %s, %.0f u/s\n"
constexpr game::StrImm sgibtrace_g_made_at_v_situation {55207}; // "sgibtrace: #%g made at %v (situation %g), %.0f u/s (%v), ..."
constexpr game::StrImm shots {55227}; // "shots"
constexpr game::StrImm small_gibs {55258}; // "small gibs"
constexpr game::StrImm smallgib_a_gib_burst_d_nl {55255}; // "smallgib: a gib burst: %d\n"
constexpr game::StrImm smallgib_a_rock_s_size_1f {55198}; // "smallgib: a rock's size %.1f units\n"
constexpr game::StrImm smallgib_brains_d_s_nl {55259}; // "smallgib: brains: %d (%s)\n"
constexpr game::StrImm smallgib_d_faded_away_nl {55214}; // "smallgib: #%d faded away\n"
constexpr game::StrImm smallgib_d_popped_underfoot_landed_at {55263}; // "smallgib: %d popped underfoot (landed at %.0f u/s)\n"
constexpr game::StrImm smallgib_d_removed_the_most_is {55203}; // "smallgib: #%d removed (the most is %d)\n"
constexpr game::StrImm smallgib_s_gibbed_d_s_nl {55251}; // "smallgib: %s gibbed: %d (%s)\n"
constexpr game::StrImm smallgib_s_hit_for_1f_s {55248}; // "smallgib: %s hit for %.1f (%s%s, %s): chance %.2f, %d\n"
constexpr game::StrImm smallgib_s_s_s_x_2f {55256}; // "smallgib: %s's %s x%.2f: %d\n"
constexpr game::StrImm smallgib_s_s_small_gibs_x {55250}; // "smallgib: %s's small gibs x%.2f\n"
constexpr game::StrImm thrown {55241}; // "thrown"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm vr_burn {55234}; // "vr_burn"
constexpr game::StrImm vr_smallgib {55205}; // "vr_smallgib"
constexpr game::StrImm vr_squish1_wav {55185}; // "vr/squish1.wav"
constexpr game::StrImm vr_squish2_wav {55186}; // "vr/squish2.wav"
constexpr game::StrImm vr_squish3_wav {55187}; // "vr/squish3.wav"
constexpr game::StrImm vr_squish4_wav {55188}; // "vr/squish4.wav"
constexpr game::StrImm vr_squish_s1_wav {55189}; // "vr/squish_s1.wav"
constexpr game::StrImm vr_squish_s2_wav {55190}; // "vr/squish_s2.wav"
constexpr game::StrImm vr_squish_s3_wav {55191}; // "vr/squish_s3.wav"
constexpr game::StrImm vr_squish_s4_wav {55192}; // "vr/squish_s4.wav"
constexpr game::StrImm zombie_z_miss_wav {55197}; // "zombie/z_miss.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_smallgibs.qc:81
void ArrayGet_vr_sgib_ringid (float __indexg)
{
	QCPP_ENTERF (24816);
	// float vr_sgib_ringid[256];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 129.0f)
		{
			if (__indexg < 65.0f)
			{
				if (__indexg < 33.0f)
				{
					if (__indexg < 17.0f)
					{
						if (__indexg < 9.0f)
						{
							if (__indexg < 5.0f)
							{
								if (__indexg < 1.0f)
								{
									QCPP_RETURNG (g::vr_sgib_ringid);
									return;
								}
								if (__indexg < 2.0f)
								{
									QCPP_RETURNG (g::vr_sgib_ringid + 1);
									return;
								}
								if (__indexg < 3.0f)
								{
									QCPP_RETURNG (g::vr_sgib_ringid + 2);
									return;
								}
								if (__indexg < 4.0f)
								{
									QCPP_RETURNG (g::vr_sgib_ringid + 3);
									return;
								}
							}
							if (__indexg < 5.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ringid + 4);
								return;
							}
							if (__indexg < 6.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ringid + 5);
								return;
							}
							if (__indexg < 7.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ringid + 6);
								return;
							}
							if (__indexg < 8.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ringid + 7);
								return;
							}
						}
						if (__indexg < 13.0f)
						{
							if (__indexg < 9.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ringid + 8);
								return;
							}
							if (__indexg < 10.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ringid + 9);
								return;
							}
							if (__indexg < 11.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ringid + 10);
								return;
							}
							if (__indexg < 12.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ringid + 11);
								return;
							}
						}
						if (__indexg < 13.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 12);
							return;
						}
						if (__indexg < 14.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 13);
							return;
						}
						if (__indexg < 15.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 14);
							return;
						}
						if (__indexg < 16.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 15);
							return;
						}
					}
					if (__indexg < 25.0f)
					{
						if (__indexg < 21.0f)
						{
							if (__indexg < 17.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ringid + 16);
								return;
							}
							if (__indexg < 18.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ringid + 17);
								return;
							}
							if (__indexg < 19.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ringid + 18);
								return;
							}
							if (__indexg < 20.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ringid + 19);
								return;
							}
						}
						if (__indexg < 21.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 20);
							return;
						}
						if (__indexg < 22.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 21);
							return;
						}
						if (__indexg < 23.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 22);
							return;
						}
						if (__indexg < 24.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 23);
							return;
						}
					}
					if (__indexg < 29.0f)
					{
						if (__indexg < 25.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 24);
							return;
						}
						if (__indexg < 26.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 25);
							return;
						}
						if (__indexg < 27.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 26);
							return;
						}
						if (__indexg < 28.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 27);
							return;
						}
					}
					if (__indexg < 29.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 28);
						return;
					}
					if (__indexg < 30.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 29);
						return;
					}
					if (__indexg < 31.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 30);
						return;
					}
					if (__indexg < 32.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 31);
						return;
					}
				}
				if (__indexg < 49.0f)
				{
					if (__indexg < 41.0f)
					{
						if (__indexg < 37.0f)
						{
							if (__indexg < 33.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ringid + 32);
								return;
							}
							if (__indexg < 34.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ringid + 33);
								return;
							}
							if (__indexg < 35.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ringid + 34);
								return;
							}
							if (__indexg < 36.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ringid + 35);
								return;
							}
						}
						if (__indexg < 37.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 36);
							return;
						}
						if (__indexg < 38.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 37);
							return;
						}
						if (__indexg < 39.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 38);
							return;
						}
						if (__indexg < 40.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 39);
							return;
						}
					}
					if (__indexg < 45.0f)
					{
						if (__indexg < 41.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 40);
							return;
						}
						if (__indexg < 42.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 41);
							return;
						}
						if (__indexg < 43.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 42);
							return;
						}
						if (__indexg < 44.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 43);
							return;
						}
					}
					if (__indexg < 45.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 44);
						return;
					}
					if (__indexg < 46.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 45);
						return;
					}
					if (__indexg < 47.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 46);
						return;
					}
					if (__indexg < 48.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 47);
						return;
					}
				}
				if (__indexg < 57.0f)
				{
					if (__indexg < 53.0f)
					{
						if (__indexg < 49.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 48);
							return;
						}
						if (__indexg < 50.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 49);
							return;
						}
						if (__indexg < 51.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 50);
							return;
						}
						if (__indexg < 52.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 51);
							return;
						}
					}
					if (__indexg < 53.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 52);
						return;
					}
					if (__indexg < 54.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 53);
						return;
					}
					if (__indexg < 55.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 54);
						return;
					}
					if (__indexg < 56.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 55);
						return;
					}
				}
				if (__indexg < 61.0f)
				{
					if (__indexg < 57.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 56);
						return;
					}
					if (__indexg < 58.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 57);
						return;
					}
					if (__indexg < 59.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 58);
						return;
					}
					if (__indexg < 60.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 59);
						return;
					}
				}
				if (__indexg < 61.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 60);
					return;
				}
				if (__indexg < 62.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 61);
					return;
				}
				if (__indexg < 63.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 62);
					return;
				}
				if (__indexg < 64.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 63);
					return;
				}
			}
			if (__indexg < 97.0f)
			{
				if (__indexg < 81.0f)
				{
					if (__indexg < 73.0f)
					{
						if (__indexg < 69.0f)
						{
							if (__indexg < 65.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ringid + 64);
								return;
							}
							if (__indexg < 66.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ringid + 65);
								return;
							}
							if (__indexg < 67.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ringid + 66);
								return;
							}
							if (__indexg < 68.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ringid + 67);
								return;
							}
						}
						if (__indexg < 69.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 68);
							return;
						}
						if (__indexg < 70.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 69);
							return;
						}
						if (__indexg < 71.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 70);
							return;
						}
						if (__indexg < 72.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 71);
							return;
						}
					}
					if (__indexg < 77.0f)
					{
						if (__indexg < 73.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 72);
							return;
						}
						if (__indexg < 74.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 73);
							return;
						}
						if (__indexg < 75.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 74);
							return;
						}
						if (__indexg < 76.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 75);
							return;
						}
					}
					if (__indexg < 77.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 76);
						return;
					}
					if (__indexg < 78.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 77);
						return;
					}
					if (__indexg < 79.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 78);
						return;
					}
					if (__indexg < 80.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 79);
						return;
					}
				}
				if (__indexg < 89.0f)
				{
					if (__indexg < 85.0f)
					{
						if (__indexg < 81.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 80);
							return;
						}
						if (__indexg < 82.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 81);
							return;
						}
						if (__indexg < 83.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 82);
							return;
						}
						if (__indexg < 84.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 83);
							return;
						}
					}
					if (__indexg < 85.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 84);
						return;
					}
					if (__indexg < 86.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 85);
						return;
					}
					if (__indexg < 87.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 86);
						return;
					}
					if (__indexg < 88.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 87);
						return;
					}
				}
				if (__indexg < 93.0f)
				{
					if (__indexg < 89.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 88);
						return;
					}
					if (__indexg < 90.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 89);
						return;
					}
					if (__indexg < 91.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 90);
						return;
					}
					if (__indexg < 92.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 91);
						return;
					}
				}
				if (__indexg < 93.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 92);
					return;
				}
				if (__indexg < 94.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 93);
					return;
				}
				if (__indexg < 95.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 94);
					return;
				}
				if (__indexg < 96.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 95);
					return;
				}
			}
			if (__indexg < 113.0f)
			{
				if (__indexg < 105.0f)
				{
					if (__indexg < 101.0f)
					{
						if (__indexg < 97.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 96);
							return;
						}
						if (__indexg < 98.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 97);
							return;
						}
						if (__indexg < 99.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 98);
							return;
						}
						if (__indexg < 100.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 99);
							return;
						}
					}
					if (__indexg < 101.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 100);
						return;
					}
					if (__indexg < 102.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 101);
						return;
					}
					if (__indexg < 103.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 102);
						return;
					}
					if (__indexg < 104.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 103);
						return;
					}
				}
				if (__indexg < 109.0f)
				{
					if (__indexg < 105.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 104);
						return;
					}
					if (__indexg < 106.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 105);
						return;
					}
					if (__indexg < 107.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 106);
						return;
					}
					if (__indexg < 108.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 107);
						return;
					}
				}
				if (__indexg < 109.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 108);
					return;
				}
				if (__indexg < 110.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 109);
					return;
				}
				if (__indexg < 111.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 110);
					return;
				}
				if (__indexg < 112.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 111);
					return;
				}
			}
			if (__indexg < 121.0f)
			{
				if (__indexg < 117.0f)
				{
					if (__indexg < 113.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 112);
						return;
					}
					if (__indexg < 114.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 113);
						return;
					}
					if (__indexg < 115.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 114);
						return;
					}
					if (__indexg < 116.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 115);
						return;
					}
				}
				if (__indexg < 117.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 116);
					return;
				}
				if (__indexg < 118.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 117);
					return;
				}
				if (__indexg < 119.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 118);
					return;
				}
				if (__indexg < 120.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 119);
					return;
				}
			}
			if (__indexg < 125.0f)
			{
				if (__indexg < 121.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 120);
					return;
				}
				if (__indexg < 122.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 121);
					return;
				}
				if (__indexg < 123.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 122);
					return;
				}
				if (__indexg < 124.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 123);
					return;
				}
			}
			if (__indexg < 125.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ringid + 124);
				return;
			}
			if (__indexg < 126.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ringid + 125);
				return;
			}
			if (__indexg < 127.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ringid + 126);
				return;
			}
			if (__indexg < 128.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ringid + 127);
				return;
			}
		}
		if (__indexg < 193.0f)
		{
			if (__indexg < 161.0f)
			{
				if (__indexg < 145.0f)
				{
					if (__indexg < 137.0f)
					{
						if (__indexg < 133.0f)
						{
							if (__indexg < 129.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ringid + 128);
								return;
							}
							if (__indexg < 130.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ringid + 129);
								return;
							}
							if (__indexg < 131.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ringid + 130);
								return;
							}
							if (__indexg < 132.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ringid + 131);
								return;
							}
						}
						if (__indexg < 133.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 132);
							return;
						}
						if (__indexg < 134.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 133);
							return;
						}
						if (__indexg < 135.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 134);
							return;
						}
						if (__indexg < 136.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 135);
							return;
						}
					}
					if (__indexg < 141.0f)
					{
						if (__indexg < 137.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 136);
							return;
						}
						if (__indexg < 138.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 137);
							return;
						}
						if (__indexg < 139.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 138);
							return;
						}
						if (__indexg < 140.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 139);
							return;
						}
					}
					if (__indexg < 141.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 140);
						return;
					}
					if (__indexg < 142.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 141);
						return;
					}
					if (__indexg < 143.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 142);
						return;
					}
					if (__indexg < 144.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 143);
						return;
					}
				}
				if (__indexg < 153.0f)
				{
					if (__indexg < 149.0f)
					{
						if (__indexg < 145.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 144);
							return;
						}
						if (__indexg < 146.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 145);
							return;
						}
						if (__indexg < 147.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 146);
							return;
						}
						if (__indexg < 148.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 147);
							return;
						}
					}
					if (__indexg < 149.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 148);
						return;
					}
					if (__indexg < 150.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 149);
						return;
					}
					if (__indexg < 151.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 150);
						return;
					}
					if (__indexg < 152.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 151);
						return;
					}
				}
				if (__indexg < 157.0f)
				{
					if (__indexg < 153.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 152);
						return;
					}
					if (__indexg < 154.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 153);
						return;
					}
					if (__indexg < 155.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 154);
						return;
					}
					if (__indexg < 156.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 155);
						return;
					}
				}
				if (__indexg < 157.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 156);
					return;
				}
				if (__indexg < 158.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 157);
					return;
				}
				if (__indexg < 159.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 158);
					return;
				}
				if (__indexg < 160.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 159);
					return;
				}
			}
			if (__indexg < 177.0f)
			{
				if (__indexg < 169.0f)
				{
					if (__indexg < 165.0f)
					{
						if (__indexg < 161.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 160);
							return;
						}
						if (__indexg < 162.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 161);
							return;
						}
						if (__indexg < 163.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 162);
							return;
						}
						if (__indexg < 164.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 163);
							return;
						}
					}
					if (__indexg < 165.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 164);
						return;
					}
					if (__indexg < 166.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 165);
						return;
					}
					if (__indexg < 167.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 166);
						return;
					}
					if (__indexg < 168.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 167);
						return;
					}
				}
				if (__indexg < 173.0f)
				{
					if (__indexg < 169.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 168);
						return;
					}
					if (__indexg < 170.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 169);
						return;
					}
					if (__indexg < 171.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 170);
						return;
					}
					if (__indexg < 172.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 171);
						return;
					}
				}
				if (__indexg < 173.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 172);
					return;
				}
				if (__indexg < 174.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 173);
					return;
				}
				if (__indexg < 175.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 174);
					return;
				}
				if (__indexg < 176.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 175);
					return;
				}
			}
			if (__indexg < 185.0f)
			{
				if (__indexg < 181.0f)
				{
					if (__indexg < 177.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 176);
						return;
					}
					if (__indexg < 178.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 177);
						return;
					}
					if (__indexg < 179.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 178);
						return;
					}
					if (__indexg < 180.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 179);
						return;
					}
				}
				if (__indexg < 181.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 180);
					return;
				}
				if (__indexg < 182.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 181);
					return;
				}
				if (__indexg < 183.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 182);
					return;
				}
				if (__indexg < 184.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 183);
					return;
				}
			}
			if (__indexg < 189.0f)
			{
				if (__indexg < 185.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 184);
					return;
				}
				if (__indexg < 186.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 185);
					return;
				}
				if (__indexg < 187.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 186);
					return;
				}
				if (__indexg < 188.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 187);
					return;
				}
			}
			if (__indexg < 189.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ringid + 188);
				return;
			}
			if (__indexg < 190.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ringid + 189);
				return;
			}
			if (__indexg < 191.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ringid + 190);
				return;
			}
			if (__indexg < 192.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ringid + 191);
				return;
			}
		}
		if (__indexg < 225.0f)
		{
			if (__indexg < 209.0f)
			{
				if (__indexg < 201.0f)
				{
					if (__indexg < 197.0f)
					{
						if (__indexg < 193.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 192);
							return;
						}
						if (__indexg < 194.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 193);
							return;
						}
						if (__indexg < 195.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 194);
							return;
						}
						if (__indexg < 196.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ringid + 195);
							return;
						}
					}
					if (__indexg < 197.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 196);
						return;
					}
					if (__indexg < 198.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 197);
						return;
					}
					if (__indexg < 199.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 198);
						return;
					}
					if (__indexg < 200.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 199);
						return;
					}
				}
				if (__indexg < 205.0f)
				{
					if (__indexg < 201.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 200);
						return;
					}
					if (__indexg < 202.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 201);
						return;
					}
					if (__indexg < 203.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 202);
						return;
					}
					if (__indexg < 204.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 203);
						return;
					}
				}
				if (__indexg < 205.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 204);
					return;
				}
				if (__indexg < 206.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 205);
					return;
				}
				if (__indexg < 207.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 206);
					return;
				}
				if (__indexg < 208.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 207);
					return;
				}
			}
			if (__indexg < 217.0f)
			{
				if (__indexg < 213.0f)
				{
					if (__indexg < 209.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 208);
						return;
					}
					if (__indexg < 210.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 209);
						return;
					}
					if (__indexg < 211.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 210);
						return;
					}
					if (__indexg < 212.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 211);
						return;
					}
				}
				if (__indexg < 213.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 212);
					return;
				}
				if (__indexg < 214.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 213);
					return;
				}
				if (__indexg < 215.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 214);
					return;
				}
				if (__indexg < 216.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 215);
					return;
				}
			}
			if (__indexg < 221.0f)
			{
				if (__indexg < 217.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 216);
					return;
				}
				if (__indexg < 218.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 217);
					return;
				}
				if (__indexg < 219.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 218);
					return;
				}
				if (__indexg < 220.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 219);
					return;
				}
			}
			if (__indexg < 221.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ringid + 220);
				return;
			}
			if (__indexg < 222.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ringid + 221);
				return;
			}
			if (__indexg < 223.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ringid + 222);
				return;
			}
			if (__indexg < 224.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ringid + 223);
				return;
			}
		}
		if (__indexg < 241.0f)
		{
			if (__indexg < 233.0f)
			{
				if (__indexg < 229.0f)
				{
					if (__indexg < 225.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 224);
						return;
					}
					if (__indexg < 226.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 225);
						return;
					}
					if (__indexg < 227.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 226);
						return;
					}
					if (__indexg < 228.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ringid + 227);
						return;
					}
				}
				if (__indexg < 229.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 228);
					return;
				}
				if (__indexg < 230.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 229);
					return;
				}
				if (__indexg < 231.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 230);
					return;
				}
				if (__indexg < 232.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 231);
					return;
				}
			}
			if (__indexg < 237.0f)
			{
				if (__indexg < 233.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 232);
					return;
				}
				if (__indexg < 234.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 233);
					return;
				}
				if (__indexg < 235.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 234);
					return;
				}
				if (__indexg < 236.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 235);
					return;
				}
			}
			if (__indexg < 237.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ringid + 236);
				return;
			}
			if (__indexg < 238.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ringid + 237);
				return;
			}
			if (__indexg < 239.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ringid + 238);
				return;
			}
			if (__indexg < 240.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ringid + 239);
				return;
			}
		}
		if (__indexg < 249.0f)
		{
			if (__indexg < 245.0f)
			{
				if (__indexg < 241.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 240);
					return;
				}
				if (__indexg < 242.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 241);
					return;
				}
				if (__indexg < 243.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 242);
					return;
				}
				if (__indexg < 244.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ringid + 243);
					return;
				}
			}
			if (__indexg < 245.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ringid + 244);
				return;
			}
			if (__indexg < 246.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ringid + 245);
				return;
			}
			if (__indexg < 247.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ringid + 246);
				return;
			}
			if (__indexg < 248.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ringid + 247);
				return;
			}
		}
		if (__indexg < 253.0f)
		{
			if (__indexg < 249.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ringid + 248);
				return;
			}
			if (__indexg < 250.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ringid + 249);
				return;
			}
			if (__indexg < 251.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ringid + 250);
				return;
			}
			if (__indexg < 252.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ringid + 251);
				return;
			}
		}
		if (__indexg < 253.0f)
		{
			QCPP_RETURNG (g::vr_sgib_ringid + 252);
			return;
		}
		if (__indexg < 254.0f)
		{
			QCPP_RETURNG (g::vr_sgib_ringid + 253);
			return;
		}
		if (__indexg < 255.0f)
		{
			QCPP_RETURNG (g::vr_sgib_ringid + 254);
			return;
		}
		if (__indexg < 256.0f)
		{
			QCPP_RETURNG (g::vr_sgib_ringid + 255);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 256.0f));
	QCPP_RETURNG (g::vr_sgib_ringid + 255);
	return;
}

// vr_smallgibs.qc:80
void ArrayGet_vr_sgib_ring (float __indexg)
{
	QCPP_ENTERF (24817);
	// entity vr_sgib_ring[256]; // the small gibs, in the order they were made (a slot free: its id no longer matches)
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 129.0f)
		{
			if (__indexg < 65.0f)
			{
				if (__indexg < 33.0f)
				{
					if (__indexg < 17.0f)
					{
						if (__indexg < 9.0f)
						{
							if (__indexg < 5.0f)
							{
								if (__indexg < 1.0f)
								{
									QCPP_RETURNG (g::vr_sgib_ring);
									return;
								}
								if (__indexg < 2.0f)
								{
									QCPP_RETURNG (g::vr_sgib_ring + 1);
									return;
								}
								if (__indexg < 3.0f)
								{
									QCPP_RETURNG (g::vr_sgib_ring + 2);
									return;
								}
								if (__indexg < 4.0f)
								{
									QCPP_RETURNG (g::vr_sgib_ring + 3);
									return;
								}
							}
							if (__indexg < 5.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ring + 4);
								return;
							}
							if (__indexg < 6.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ring + 5);
								return;
							}
							if (__indexg < 7.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ring + 6);
								return;
							}
							if (__indexg < 8.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ring + 7);
								return;
							}
						}
						if (__indexg < 13.0f)
						{
							if (__indexg < 9.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ring + 8);
								return;
							}
							if (__indexg < 10.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ring + 9);
								return;
							}
							if (__indexg < 11.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ring + 10);
								return;
							}
							if (__indexg < 12.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ring + 11);
								return;
							}
						}
						if (__indexg < 13.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 12);
							return;
						}
						if (__indexg < 14.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 13);
							return;
						}
						if (__indexg < 15.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 14);
							return;
						}
						if (__indexg < 16.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 15);
							return;
						}
					}
					if (__indexg < 25.0f)
					{
						if (__indexg < 21.0f)
						{
							if (__indexg < 17.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ring + 16);
								return;
							}
							if (__indexg < 18.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ring + 17);
								return;
							}
							if (__indexg < 19.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ring + 18);
								return;
							}
							if (__indexg < 20.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ring + 19);
								return;
							}
						}
						if (__indexg < 21.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 20);
							return;
						}
						if (__indexg < 22.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 21);
							return;
						}
						if (__indexg < 23.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 22);
							return;
						}
						if (__indexg < 24.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 23);
							return;
						}
					}
					if (__indexg < 29.0f)
					{
						if (__indexg < 25.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 24);
							return;
						}
						if (__indexg < 26.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 25);
							return;
						}
						if (__indexg < 27.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 26);
							return;
						}
						if (__indexg < 28.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 27);
							return;
						}
					}
					if (__indexg < 29.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 28);
						return;
					}
					if (__indexg < 30.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 29);
						return;
					}
					if (__indexg < 31.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 30);
						return;
					}
					if (__indexg < 32.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 31);
						return;
					}
				}
				if (__indexg < 49.0f)
				{
					if (__indexg < 41.0f)
					{
						if (__indexg < 37.0f)
						{
							if (__indexg < 33.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ring + 32);
								return;
							}
							if (__indexg < 34.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ring + 33);
								return;
							}
							if (__indexg < 35.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ring + 34);
								return;
							}
							if (__indexg < 36.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ring + 35);
								return;
							}
						}
						if (__indexg < 37.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 36);
							return;
						}
						if (__indexg < 38.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 37);
							return;
						}
						if (__indexg < 39.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 38);
							return;
						}
						if (__indexg < 40.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 39);
							return;
						}
					}
					if (__indexg < 45.0f)
					{
						if (__indexg < 41.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 40);
							return;
						}
						if (__indexg < 42.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 41);
							return;
						}
						if (__indexg < 43.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 42);
							return;
						}
						if (__indexg < 44.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 43);
							return;
						}
					}
					if (__indexg < 45.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 44);
						return;
					}
					if (__indexg < 46.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 45);
						return;
					}
					if (__indexg < 47.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 46);
						return;
					}
					if (__indexg < 48.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 47);
						return;
					}
				}
				if (__indexg < 57.0f)
				{
					if (__indexg < 53.0f)
					{
						if (__indexg < 49.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 48);
							return;
						}
						if (__indexg < 50.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 49);
							return;
						}
						if (__indexg < 51.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 50);
							return;
						}
						if (__indexg < 52.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 51);
							return;
						}
					}
					if (__indexg < 53.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 52);
						return;
					}
					if (__indexg < 54.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 53);
						return;
					}
					if (__indexg < 55.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 54);
						return;
					}
					if (__indexg < 56.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 55);
						return;
					}
				}
				if (__indexg < 61.0f)
				{
					if (__indexg < 57.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 56);
						return;
					}
					if (__indexg < 58.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 57);
						return;
					}
					if (__indexg < 59.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 58);
						return;
					}
					if (__indexg < 60.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 59);
						return;
					}
				}
				if (__indexg < 61.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 60);
					return;
				}
				if (__indexg < 62.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 61);
					return;
				}
				if (__indexg < 63.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 62);
					return;
				}
				if (__indexg < 64.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 63);
					return;
				}
			}
			if (__indexg < 97.0f)
			{
				if (__indexg < 81.0f)
				{
					if (__indexg < 73.0f)
					{
						if (__indexg < 69.0f)
						{
							if (__indexg < 65.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ring + 64);
								return;
							}
							if (__indexg < 66.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ring + 65);
								return;
							}
							if (__indexg < 67.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ring + 66);
								return;
							}
							if (__indexg < 68.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ring + 67);
								return;
							}
						}
						if (__indexg < 69.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 68);
							return;
						}
						if (__indexg < 70.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 69);
							return;
						}
						if (__indexg < 71.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 70);
							return;
						}
						if (__indexg < 72.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 71);
							return;
						}
					}
					if (__indexg < 77.0f)
					{
						if (__indexg < 73.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 72);
							return;
						}
						if (__indexg < 74.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 73);
							return;
						}
						if (__indexg < 75.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 74);
							return;
						}
						if (__indexg < 76.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 75);
							return;
						}
					}
					if (__indexg < 77.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 76);
						return;
					}
					if (__indexg < 78.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 77);
						return;
					}
					if (__indexg < 79.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 78);
						return;
					}
					if (__indexg < 80.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 79);
						return;
					}
				}
				if (__indexg < 89.0f)
				{
					if (__indexg < 85.0f)
					{
						if (__indexg < 81.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 80);
							return;
						}
						if (__indexg < 82.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 81);
							return;
						}
						if (__indexg < 83.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 82);
							return;
						}
						if (__indexg < 84.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 83);
							return;
						}
					}
					if (__indexg < 85.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 84);
						return;
					}
					if (__indexg < 86.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 85);
						return;
					}
					if (__indexg < 87.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 86);
						return;
					}
					if (__indexg < 88.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 87);
						return;
					}
				}
				if (__indexg < 93.0f)
				{
					if (__indexg < 89.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 88);
						return;
					}
					if (__indexg < 90.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 89);
						return;
					}
					if (__indexg < 91.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 90);
						return;
					}
					if (__indexg < 92.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 91);
						return;
					}
				}
				if (__indexg < 93.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 92);
					return;
				}
				if (__indexg < 94.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 93);
					return;
				}
				if (__indexg < 95.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 94);
					return;
				}
				if (__indexg < 96.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 95);
					return;
				}
			}
			if (__indexg < 113.0f)
			{
				if (__indexg < 105.0f)
				{
					if (__indexg < 101.0f)
					{
						if (__indexg < 97.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 96);
							return;
						}
						if (__indexg < 98.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 97);
							return;
						}
						if (__indexg < 99.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 98);
							return;
						}
						if (__indexg < 100.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 99);
							return;
						}
					}
					if (__indexg < 101.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 100);
						return;
					}
					if (__indexg < 102.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 101);
						return;
					}
					if (__indexg < 103.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 102);
						return;
					}
					if (__indexg < 104.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 103);
						return;
					}
				}
				if (__indexg < 109.0f)
				{
					if (__indexg < 105.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 104);
						return;
					}
					if (__indexg < 106.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 105);
						return;
					}
					if (__indexg < 107.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 106);
						return;
					}
					if (__indexg < 108.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 107);
						return;
					}
				}
				if (__indexg < 109.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 108);
					return;
				}
				if (__indexg < 110.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 109);
					return;
				}
				if (__indexg < 111.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 110);
					return;
				}
				if (__indexg < 112.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 111);
					return;
				}
			}
			if (__indexg < 121.0f)
			{
				if (__indexg < 117.0f)
				{
					if (__indexg < 113.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 112);
						return;
					}
					if (__indexg < 114.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 113);
						return;
					}
					if (__indexg < 115.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 114);
						return;
					}
					if (__indexg < 116.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 115);
						return;
					}
				}
				if (__indexg < 117.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 116);
					return;
				}
				if (__indexg < 118.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 117);
					return;
				}
				if (__indexg < 119.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 118);
					return;
				}
				if (__indexg < 120.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 119);
					return;
				}
			}
			if (__indexg < 125.0f)
			{
				if (__indexg < 121.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 120);
					return;
				}
				if (__indexg < 122.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 121);
					return;
				}
				if (__indexg < 123.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 122);
					return;
				}
				if (__indexg < 124.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 123);
					return;
				}
			}
			if (__indexg < 125.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ring + 124);
				return;
			}
			if (__indexg < 126.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ring + 125);
				return;
			}
			if (__indexg < 127.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ring + 126);
				return;
			}
			if (__indexg < 128.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ring + 127);
				return;
			}
		}
		if (__indexg < 193.0f)
		{
			if (__indexg < 161.0f)
			{
				if (__indexg < 145.0f)
				{
					if (__indexg < 137.0f)
					{
						if (__indexg < 133.0f)
						{
							if (__indexg < 129.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ring + 128);
								return;
							}
							if (__indexg < 130.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ring + 129);
								return;
							}
							if (__indexg < 131.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ring + 130);
								return;
							}
							if (__indexg < 132.0f)
							{
								QCPP_RETURNG (g::vr_sgib_ring + 131);
								return;
							}
						}
						if (__indexg < 133.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 132);
							return;
						}
						if (__indexg < 134.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 133);
							return;
						}
						if (__indexg < 135.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 134);
							return;
						}
						if (__indexg < 136.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 135);
							return;
						}
					}
					if (__indexg < 141.0f)
					{
						if (__indexg < 137.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 136);
							return;
						}
						if (__indexg < 138.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 137);
							return;
						}
						if (__indexg < 139.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 138);
							return;
						}
						if (__indexg < 140.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 139);
							return;
						}
					}
					if (__indexg < 141.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 140);
						return;
					}
					if (__indexg < 142.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 141);
						return;
					}
					if (__indexg < 143.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 142);
						return;
					}
					if (__indexg < 144.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 143);
						return;
					}
				}
				if (__indexg < 153.0f)
				{
					if (__indexg < 149.0f)
					{
						if (__indexg < 145.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 144);
							return;
						}
						if (__indexg < 146.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 145);
							return;
						}
						if (__indexg < 147.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 146);
							return;
						}
						if (__indexg < 148.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 147);
							return;
						}
					}
					if (__indexg < 149.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 148);
						return;
					}
					if (__indexg < 150.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 149);
						return;
					}
					if (__indexg < 151.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 150);
						return;
					}
					if (__indexg < 152.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 151);
						return;
					}
				}
				if (__indexg < 157.0f)
				{
					if (__indexg < 153.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 152);
						return;
					}
					if (__indexg < 154.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 153);
						return;
					}
					if (__indexg < 155.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 154);
						return;
					}
					if (__indexg < 156.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 155);
						return;
					}
				}
				if (__indexg < 157.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 156);
					return;
				}
				if (__indexg < 158.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 157);
					return;
				}
				if (__indexg < 159.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 158);
					return;
				}
				if (__indexg < 160.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 159);
					return;
				}
			}
			if (__indexg < 177.0f)
			{
				if (__indexg < 169.0f)
				{
					if (__indexg < 165.0f)
					{
						if (__indexg < 161.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 160);
							return;
						}
						if (__indexg < 162.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 161);
							return;
						}
						if (__indexg < 163.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 162);
							return;
						}
						if (__indexg < 164.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 163);
							return;
						}
					}
					if (__indexg < 165.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 164);
						return;
					}
					if (__indexg < 166.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 165);
						return;
					}
					if (__indexg < 167.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 166);
						return;
					}
					if (__indexg < 168.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 167);
						return;
					}
				}
				if (__indexg < 173.0f)
				{
					if (__indexg < 169.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 168);
						return;
					}
					if (__indexg < 170.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 169);
						return;
					}
					if (__indexg < 171.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 170);
						return;
					}
					if (__indexg < 172.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 171);
						return;
					}
				}
				if (__indexg < 173.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 172);
					return;
				}
				if (__indexg < 174.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 173);
					return;
				}
				if (__indexg < 175.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 174);
					return;
				}
				if (__indexg < 176.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 175);
					return;
				}
			}
			if (__indexg < 185.0f)
			{
				if (__indexg < 181.0f)
				{
					if (__indexg < 177.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 176);
						return;
					}
					if (__indexg < 178.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 177);
						return;
					}
					if (__indexg < 179.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 178);
						return;
					}
					if (__indexg < 180.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 179);
						return;
					}
				}
				if (__indexg < 181.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 180);
					return;
				}
				if (__indexg < 182.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 181);
					return;
				}
				if (__indexg < 183.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 182);
					return;
				}
				if (__indexg < 184.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 183);
					return;
				}
			}
			if (__indexg < 189.0f)
			{
				if (__indexg < 185.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 184);
					return;
				}
				if (__indexg < 186.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 185);
					return;
				}
				if (__indexg < 187.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 186);
					return;
				}
				if (__indexg < 188.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 187);
					return;
				}
			}
			if (__indexg < 189.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ring + 188);
				return;
			}
			if (__indexg < 190.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ring + 189);
				return;
			}
			if (__indexg < 191.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ring + 190);
				return;
			}
			if (__indexg < 192.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ring + 191);
				return;
			}
		}
		if (__indexg < 225.0f)
		{
			if (__indexg < 209.0f)
			{
				if (__indexg < 201.0f)
				{
					if (__indexg < 197.0f)
					{
						if (__indexg < 193.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 192);
							return;
						}
						if (__indexg < 194.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 193);
							return;
						}
						if (__indexg < 195.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 194);
							return;
						}
						if (__indexg < 196.0f)
						{
							QCPP_RETURNG (g::vr_sgib_ring + 195);
							return;
						}
					}
					if (__indexg < 197.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 196);
						return;
					}
					if (__indexg < 198.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 197);
						return;
					}
					if (__indexg < 199.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 198);
						return;
					}
					if (__indexg < 200.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 199);
						return;
					}
				}
				if (__indexg < 205.0f)
				{
					if (__indexg < 201.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 200);
						return;
					}
					if (__indexg < 202.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 201);
						return;
					}
					if (__indexg < 203.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 202);
						return;
					}
					if (__indexg < 204.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 203);
						return;
					}
				}
				if (__indexg < 205.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 204);
					return;
				}
				if (__indexg < 206.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 205);
					return;
				}
				if (__indexg < 207.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 206);
					return;
				}
				if (__indexg < 208.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 207);
					return;
				}
			}
			if (__indexg < 217.0f)
			{
				if (__indexg < 213.0f)
				{
					if (__indexg < 209.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 208);
						return;
					}
					if (__indexg < 210.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 209);
						return;
					}
					if (__indexg < 211.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 210);
						return;
					}
					if (__indexg < 212.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 211);
						return;
					}
				}
				if (__indexg < 213.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 212);
					return;
				}
				if (__indexg < 214.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 213);
					return;
				}
				if (__indexg < 215.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 214);
					return;
				}
				if (__indexg < 216.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 215);
					return;
				}
			}
			if (__indexg < 221.0f)
			{
				if (__indexg < 217.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 216);
					return;
				}
				if (__indexg < 218.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 217);
					return;
				}
				if (__indexg < 219.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 218);
					return;
				}
				if (__indexg < 220.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 219);
					return;
				}
			}
			if (__indexg < 221.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ring + 220);
				return;
			}
			if (__indexg < 222.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ring + 221);
				return;
			}
			if (__indexg < 223.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ring + 222);
				return;
			}
			if (__indexg < 224.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ring + 223);
				return;
			}
		}
		if (__indexg < 241.0f)
		{
			if (__indexg < 233.0f)
			{
				if (__indexg < 229.0f)
				{
					if (__indexg < 225.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 224);
						return;
					}
					if (__indexg < 226.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 225);
						return;
					}
					if (__indexg < 227.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 226);
						return;
					}
					if (__indexg < 228.0f)
					{
						QCPP_RETURNG (g::vr_sgib_ring + 227);
						return;
					}
				}
				if (__indexg < 229.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 228);
					return;
				}
				if (__indexg < 230.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 229);
					return;
				}
				if (__indexg < 231.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 230);
					return;
				}
				if (__indexg < 232.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 231);
					return;
				}
			}
			if (__indexg < 237.0f)
			{
				if (__indexg < 233.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 232);
					return;
				}
				if (__indexg < 234.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 233);
					return;
				}
				if (__indexg < 235.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 234);
					return;
				}
				if (__indexg < 236.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 235);
					return;
				}
			}
			if (__indexg < 237.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ring + 236);
				return;
			}
			if (__indexg < 238.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ring + 237);
				return;
			}
			if (__indexg < 239.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ring + 238);
				return;
			}
			if (__indexg < 240.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ring + 239);
				return;
			}
		}
		if (__indexg < 249.0f)
		{
			if (__indexg < 245.0f)
			{
				if (__indexg < 241.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 240);
					return;
				}
				if (__indexg < 242.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 241);
					return;
				}
				if (__indexg < 243.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 242);
					return;
				}
				if (__indexg < 244.0f)
				{
					QCPP_RETURNG (g::vr_sgib_ring + 243);
					return;
				}
			}
			if (__indexg < 245.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ring + 244);
				return;
			}
			if (__indexg < 246.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ring + 245);
				return;
			}
			if (__indexg < 247.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ring + 246);
				return;
			}
			if (__indexg < 248.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ring + 247);
				return;
			}
		}
		if (__indexg < 253.0f)
		{
			if (__indexg < 249.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ring + 248);
				return;
			}
			if (__indexg < 250.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ring + 249);
				return;
			}
			if (__indexg < 251.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ring + 250);
				return;
			}
			if (__indexg < 252.0f)
			{
				QCPP_RETURNG (g::vr_sgib_ring + 251);
				return;
			}
		}
		if (__indexg < 253.0f)
		{
			QCPP_RETURNG (g::vr_sgib_ring + 252);
			return;
		}
		if (__indexg < 254.0f)
		{
			QCPP_RETURNG (g::vr_sgib_ring + 253);
			return;
		}
		if (__indexg < 255.0f)
		{
			QCPP_RETURNG (g::vr_sgib_ring + 254);
			return;
		}
		if (__indexg < 256.0f)
		{
			QCPP_RETURNG (g::vr_sgib_ring + 255);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 256.0f));
	QCPP_RETURNG (g::vr_sgib_ring + 255);
	return;
}

// vr_smallgibs.qc:81
void ArraySet_vr_sgib_ringid (float indexs___, float value___)
{
	QCPP_ENTERF (24818);
	// float vr_sgib_ringid[256];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 256.0f))
		{
			if (indexs___ < 129.0f)
			{
				if (indexs___ < 65.0f)
				{
					if (indexs___ < 33.0f)
					{
						if (indexs___ < 17.0f)
						{
							if (indexs___ < 9.0f)
							{
								if (indexs___ < 5.0f)
								{
									if (indexs___ < 1.0f)
									{
										G->vr_sgib_ringid[0] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 2.0f)
									{
										G->vr_sgib_ringid[1] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 3.0f)
									{
										G->vr_sgib_ringid[2] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 4.0f)
									{
										G->vr_sgib_ringid[3] = value___;
										QCPP_LEAVE ();
										return;
									}
								}
								if (indexs___ < 5.0f)
								{
									G->vr_sgib_ringid[4] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 6.0f)
								{
									G->vr_sgib_ringid[5] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 7.0f)
								{
									G->vr_sgib_ringid[6] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 8.0f)
								{
									G->vr_sgib_ringid[7] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 13.0f)
							{
								if (indexs___ < 9.0f)
								{
									G->vr_sgib_ringid[8] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 10.0f)
								{
									G->vr_sgib_ringid[9] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 11.0f)
								{
									G->vr_sgib_ringid[10] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 12.0f)
								{
									G->vr_sgib_ringid[11] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 13.0f)
							{
								G->vr_sgib_ringid[12] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 14.0f)
							{
								G->vr_sgib_ringid[13] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 15.0f)
							{
								G->vr_sgib_ringid[14] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 16.0f)
							{
								G->vr_sgib_ringid[15] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 25.0f)
						{
							if (indexs___ < 21.0f)
							{
								if (indexs___ < 17.0f)
								{
									G->vr_sgib_ringid[16] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 18.0f)
								{
									G->vr_sgib_ringid[17] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 19.0f)
								{
									G->vr_sgib_ringid[18] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 20.0f)
								{
									G->vr_sgib_ringid[19] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 21.0f)
							{
								G->vr_sgib_ringid[20] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 22.0f)
							{
								G->vr_sgib_ringid[21] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 23.0f)
							{
								G->vr_sgib_ringid[22] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 24.0f)
							{
								G->vr_sgib_ringid[23] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 29.0f)
						{
							if (indexs___ < 25.0f)
							{
								G->vr_sgib_ringid[24] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 26.0f)
							{
								G->vr_sgib_ringid[25] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 27.0f)
							{
								G->vr_sgib_ringid[26] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 28.0f)
							{
								G->vr_sgib_ringid[27] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 29.0f)
						{
							G->vr_sgib_ringid[28] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 30.0f)
						{
							G->vr_sgib_ringid[29] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 31.0f)
						{
							G->vr_sgib_ringid[30] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 32.0f)
						{
							G->vr_sgib_ringid[31] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 49.0f)
					{
						if (indexs___ < 41.0f)
						{
							if (indexs___ < 37.0f)
							{
								if (indexs___ < 33.0f)
								{
									G->vr_sgib_ringid[32] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 34.0f)
								{
									G->vr_sgib_ringid[33] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 35.0f)
								{
									G->vr_sgib_ringid[34] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 36.0f)
								{
									G->vr_sgib_ringid[35] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 37.0f)
							{
								G->vr_sgib_ringid[36] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 38.0f)
							{
								G->vr_sgib_ringid[37] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 39.0f)
							{
								G->vr_sgib_ringid[38] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 40.0f)
							{
								G->vr_sgib_ringid[39] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 45.0f)
						{
							if (indexs___ < 41.0f)
							{
								G->vr_sgib_ringid[40] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 42.0f)
							{
								G->vr_sgib_ringid[41] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 43.0f)
							{
								G->vr_sgib_ringid[42] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 44.0f)
							{
								G->vr_sgib_ringid[43] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 45.0f)
						{
							G->vr_sgib_ringid[44] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 46.0f)
						{
							G->vr_sgib_ringid[45] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 47.0f)
						{
							G->vr_sgib_ringid[46] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 48.0f)
						{
							G->vr_sgib_ringid[47] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 57.0f)
					{
						if (indexs___ < 53.0f)
						{
							if (indexs___ < 49.0f)
							{
								G->vr_sgib_ringid[48] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 50.0f)
							{
								G->vr_sgib_ringid[49] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 51.0f)
							{
								G->vr_sgib_ringid[50] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 52.0f)
							{
								G->vr_sgib_ringid[51] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 53.0f)
						{
							G->vr_sgib_ringid[52] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 54.0f)
						{
							G->vr_sgib_ringid[53] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 55.0f)
						{
							G->vr_sgib_ringid[54] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 56.0f)
						{
							G->vr_sgib_ringid[55] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 61.0f)
					{
						if (indexs___ < 57.0f)
						{
							G->vr_sgib_ringid[56] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 58.0f)
						{
							G->vr_sgib_ringid[57] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 59.0f)
						{
							G->vr_sgib_ringid[58] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 60.0f)
						{
							G->vr_sgib_ringid[59] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 61.0f)
					{
						G->vr_sgib_ringid[60] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 62.0f)
					{
						G->vr_sgib_ringid[61] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 63.0f)
					{
						G->vr_sgib_ringid[62] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 64.0f)
					{
						G->vr_sgib_ringid[63] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 97.0f)
				{
					if (indexs___ < 81.0f)
					{
						if (indexs___ < 73.0f)
						{
							if (indexs___ < 69.0f)
							{
								if (indexs___ < 65.0f)
								{
									G->vr_sgib_ringid[64] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 66.0f)
								{
									G->vr_sgib_ringid[65] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 67.0f)
								{
									G->vr_sgib_ringid[66] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 68.0f)
								{
									G->vr_sgib_ringid[67] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 69.0f)
							{
								G->vr_sgib_ringid[68] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 70.0f)
							{
								G->vr_sgib_ringid[69] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 71.0f)
							{
								G->vr_sgib_ringid[70] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 72.0f)
							{
								G->vr_sgib_ringid[71] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 77.0f)
						{
							if (indexs___ < 73.0f)
							{
								G->vr_sgib_ringid[72] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 74.0f)
							{
								G->vr_sgib_ringid[73] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 75.0f)
							{
								G->vr_sgib_ringid[74] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 76.0f)
							{
								G->vr_sgib_ringid[75] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 77.0f)
						{
							G->vr_sgib_ringid[76] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 78.0f)
						{
							G->vr_sgib_ringid[77] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 79.0f)
						{
							G->vr_sgib_ringid[78] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 80.0f)
						{
							G->vr_sgib_ringid[79] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 89.0f)
					{
						if (indexs___ < 85.0f)
						{
							if (indexs___ < 81.0f)
							{
								G->vr_sgib_ringid[80] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 82.0f)
							{
								G->vr_sgib_ringid[81] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 83.0f)
							{
								G->vr_sgib_ringid[82] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 84.0f)
							{
								G->vr_sgib_ringid[83] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 85.0f)
						{
							G->vr_sgib_ringid[84] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 86.0f)
						{
							G->vr_sgib_ringid[85] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 87.0f)
						{
							G->vr_sgib_ringid[86] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 88.0f)
						{
							G->vr_sgib_ringid[87] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 93.0f)
					{
						if (indexs___ < 89.0f)
						{
							G->vr_sgib_ringid[88] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 90.0f)
						{
							G->vr_sgib_ringid[89] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 91.0f)
						{
							G->vr_sgib_ringid[90] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 92.0f)
						{
							G->vr_sgib_ringid[91] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 93.0f)
					{
						G->vr_sgib_ringid[92] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 94.0f)
					{
						G->vr_sgib_ringid[93] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 95.0f)
					{
						G->vr_sgib_ringid[94] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 96.0f)
					{
						G->vr_sgib_ringid[95] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 113.0f)
				{
					if (indexs___ < 105.0f)
					{
						if (indexs___ < 101.0f)
						{
							if (indexs___ < 97.0f)
							{
								G->vr_sgib_ringid[96] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 98.0f)
							{
								G->vr_sgib_ringid[97] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 99.0f)
							{
								G->vr_sgib_ringid[98] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 100.0f)
							{
								G->vr_sgib_ringid[99] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 101.0f)
						{
							G->vr_sgib_ringid[100] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 102.0f)
						{
							G->vr_sgib_ringid[101] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 103.0f)
						{
							G->vr_sgib_ringid[102] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 104.0f)
						{
							G->vr_sgib_ringid[103] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 109.0f)
					{
						if (indexs___ < 105.0f)
						{
							G->vr_sgib_ringid[104] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 106.0f)
						{
							G->vr_sgib_ringid[105] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 107.0f)
						{
							G->vr_sgib_ringid[106] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 108.0f)
						{
							G->vr_sgib_ringid[107] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 109.0f)
					{
						G->vr_sgib_ringid[108] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 110.0f)
					{
						G->vr_sgib_ringid[109] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 111.0f)
					{
						G->vr_sgib_ringid[110] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 112.0f)
					{
						G->vr_sgib_ringid[111] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 121.0f)
				{
					if (indexs___ < 117.0f)
					{
						if (indexs___ < 113.0f)
						{
							G->vr_sgib_ringid[112] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 114.0f)
						{
							G->vr_sgib_ringid[113] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 115.0f)
						{
							G->vr_sgib_ringid[114] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 116.0f)
						{
							G->vr_sgib_ringid[115] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 117.0f)
					{
						G->vr_sgib_ringid[116] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 118.0f)
					{
						G->vr_sgib_ringid[117] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 119.0f)
					{
						G->vr_sgib_ringid[118] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 120.0f)
					{
						G->vr_sgib_ringid[119] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 125.0f)
				{
					if (indexs___ < 121.0f)
					{
						G->vr_sgib_ringid[120] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 122.0f)
					{
						G->vr_sgib_ringid[121] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 123.0f)
					{
						G->vr_sgib_ringid[122] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 124.0f)
					{
						G->vr_sgib_ringid[123] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 125.0f)
				{
					G->vr_sgib_ringid[124] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 126.0f)
				{
					G->vr_sgib_ringid[125] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 127.0f)
				{
					G->vr_sgib_ringid[126] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 128.0f)
				{
					G->vr_sgib_ringid[127] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 193.0f)
			{
				if (indexs___ < 161.0f)
				{
					if (indexs___ < 145.0f)
					{
						if (indexs___ < 137.0f)
						{
							if (indexs___ < 133.0f)
							{
								if (indexs___ < 129.0f)
								{
									G->vr_sgib_ringid[128] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 130.0f)
								{
									G->vr_sgib_ringid[129] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 131.0f)
								{
									G->vr_sgib_ringid[130] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 132.0f)
								{
									G->vr_sgib_ringid[131] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 133.0f)
							{
								G->vr_sgib_ringid[132] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 134.0f)
							{
								G->vr_sgib_ringid[133] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 135.0f)
							{
								G->vr_sgib_ringid[134] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 136.0f)
							{
								G->vr_sgib_ringid[135] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 141.0f)
						{
							if (indexs___ < 137.0f)
							{
								G->vr_sgib_ringid[136] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 138.0f)
							{
								G->vr_sgib_ringid[137] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 139.0f)
							{
								G->vr_sgib_ringid[138] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 140.0f)
							{
								G->vr_sgib_ringid[139] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 141.0f)
						{
							G->vr_sgib_ringid[140] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 142.0f)
						{
							G->vr_sgib_ringid[141] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 143.0f)
						{
							G->vr_sgib_ringid[142] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 144.0f)
						{
							G->vr_sgib_ringid[143] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 153.0f)
					{
						if (indexs___ < 149.0f)
						{
							if (indexs___ < 145.0f)
							{
								G->vr_sgib_ringid[144] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 146.0f)
							{
								G->vr_sgib_ringid[145] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 147.0f)
							{
								G->vr_sgib_ringid[146] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 148.0f)
							{
								G->vr_sgib_ringid[147] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 149.0f)
						{
							G->vr_sgib_ringid[148] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 150.0f)
						{
							G->vr_sgib_ringid[149] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 151.0f)
						{
							G->vr_sgib_ringid[150] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 152.0f)
						{
							G->vr_sgib_ringid[151] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 157.0f)
					{
						if (indexs___ < 153.0f)
						{
							G->vr_sgib_ringid[152] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 154.0f)
						{
							G->vr_sgib_ringid[153] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 155.0f)
						{
							G->vr_sgib_ringid[154] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 156.0f)
						{
							G->vr_sgib_ringid[155] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 157.0f)
					{
						G->vr_sgib_ringid[156] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 158.0f)
					{
						G->vr_sgib_ringid[157] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 159.0f)
					{
						G->vr_sgib_ringid[158] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 160.0f)
					{
						G->vr_sgib_ringid[159] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 177.0f)
				{
					if (indexs___ < 169.0f)
					{
						if (indexs___ < 165.0f)
						{
							if (indexs___ < 161.0f)
							{
								G->vr_sgib_ringid[160] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 162.0f)
							{
								G->vr_sgib_ringid[161] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 163.0f)
							{
								G->vr_sgib_ringid[162] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 164.0f)
							{
								G->vr_sgib_ringid[163] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 165.0f)
						{
							G->vr_sgib_ringid[164] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 166.0f)
						{
							G->vr_sgib_ringid[165] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 167.0f)
						{
							G->vr_sgib_ringid[166] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 168.0f)
						{
							G->vr_sgib_ringid[167] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 173.0f)
					{
						if (indexs___ < 169.0f)
						{
							G->vr_sgib_ringid[168] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 170.0f)
						{
							G->vr_sgib_ringid[169] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 171.0f)
						{
							G->vr_sgib_ringid[170] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 172.0f)
						{
							G->vr_sgib_ringid[171] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 173.0f)
					{
						G->vr_sgib_ringid[172] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 174.0f)
					{
						G->vr_sgib_ringid[173] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 175.0f)
					{
						G->vr_sgib_ringid[174] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 176.0f)
					{
						G->vr_sgib_ringid[175] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 185.0f)
				{
					if (indexs___ < 181.0f)
					{
						if (indexs___ < 177.0f)
						{
							G->vr_sgib_ringid[176] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 178.0f)
						{
							G->vr_sgib_ringid[177] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 179.0f)
						{
							G->vr_sgib_ringid[178] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 180.0f)
						{
							G->vr_sgib_ringid[179] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 181.0f)
					{
						G->vr_sgib_ringid[180] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 182.0f)
					{
						G->vr_sgib_ringid[181] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 183.0f)
					{
						G->vr_sgib_ringid[182] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 184.0f)
					{
						G->vr_sgib_ringid[183] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 189.0f)
				{
					if (indexs___ < 185.0f)
					{
						G->vr_sgib_ringid[184] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 186.0f)
					{
						G->vr_sgib_ringid[185] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 187.0f)
					{
						G->vr_sgib_ringid[186] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 188.0f)
					{
						G->vr_sgib_ringid[187] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 189.0f)
				{
					G->vr_sgib_ringid[188] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 190.0f)
				{
					G->vr_sgib_ringid[189] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 191.0f)
				{
					G->vr_sgib_ringid[190] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 192.0f)
				{
					G->vr_sgib_ringid[191] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 225.0f)
			{
				if (indexs___ < 209.0f)
				{
					if (indexs___ < 201.0f)
					{
						if (indexs___ < 197.0f)
						{
							if (indexs___ < 193.0f)
							{
								G->vr_sgib_ringid[192] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 194.0f)
							{
								G->vr_sgib_ringid[193] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 195.0f)
							{
								G->vr_sgib_ringid[194] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 196.0f)
							{
								G->vr_sgib_ringid[195] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 197.0f)
						{
							G->vr_sgib_ringid[196] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 198.0f)
						{
							G->vr_sgib_ringid[197] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 199.0f)
						{
							G->vr_sgib_ringid[198] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 200.0f)
						{
							G->vr_sgib_ringid[199] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 205.0f)
					{
						if (indexs___ < 201.0f)
						{
							G->vr_sgib_ringid[200] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 202.0f)
						{
							G->vr_sgib_ringid[201] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 203.0f)
						{
							G->vr_sgib_ringid[202] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 204.0f)
						{
							G->vr_sgib_ringid[203] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 205.0f)
					{
						G->vr_sgib_ringid[204] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 206.0f)
					{
						G->vr_sgib_ringid[205] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 207.0f)
					{
						G->vr_sgib_ringid[206] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 208.0f)
					{
						G->vr_sgib_ringid[207] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 217.0f)
				{
					if (indexs___ < 213.0f)
					{
						if (indexs___ < 209.0f)
						{
							G->vr_sgib_ringid[208] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 210.0f)
						{
							G->vr_sgib_ringid[209] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 211.0f)
						{
							G->vr_sgib_ringid[210] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 212.0f)
						{
							G->vr_sgib_ringid[211] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 213.0f)
					{
						G->vr_sgib_ringid[212] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 214.0f)
					{
						G->vr_sgib_ringid[213] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 215.0f)
					{
						G->vr_sgib_ringid[214] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 216.0f)
					{
						G->vr_sgib_ringid[215] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 221.0f)
				{
					if (indexs___ < 217.0f)
					{
						G->vr_sgib_ringid[216] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 218.0f)
					{
						G->vr_sgib_ringid[217] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 219.0f)
					{
						G->vr_sgib_ringid[218] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 220.0f)
					{
						G->vr_sgib_ringid[219] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 221.0f)
				{
					G->vr_sgib_ringid[220] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 222.0f)
				{
					G->vr_sgib_ringid[221] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 223.0f)
				{
					G->vr_sgib_ringid[222] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 224.0f)
				{
					G->vr_sgib_ringid[223] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 241.0f)
			{
				if (indexs___ < 233.0f)
				{
					if (indexs___ < 229.0f)
					{
						if (indexs___ < 225.0f)
						{
							G->vr_sgib_ringid[224] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 226.0f)
						{
							G->vr_sgib_ringid[225] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 227.0f)
						{
							G->vr_sgib_ringid[226] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 228.0f)
						{
							G->vr_sgib_ringid[227] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 229.0f)
					{
						G->vr_sgib_ringid[228] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 230.0f)
					{
						G->vr_sgib_ringid[229] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 231.0f)
					{
						G->vr_sgib_ringid[230] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 232.0f)
					{
						G->vr_sgib_ringid[231] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 237.0f)
				{
					if (indexs___ < 233.0f)
					{
						G->vr_sgib_ringid[232] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 234.0f)
					{
						G->vr_sgib_ringid[233] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 235.0f)
					{
						G->vr_sgib_ringid[234] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 236.0f)
					{
						G->vr_sgib_ringid[235] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 237.0f)
				{
					G->vr_sgib_ringid[236] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 238.0f)
				{
					G->vr_sgib_ringid[237] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 239.0f)
				{
					G->vr_sgib_ringid[238] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 240.0f)
				{
					G->vr_sgib_ringid[239] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 249.0f)
			{
				if (indexs___ < 245.0f)
				{
					if (indexs___ < 241.0f)
					{
						G->vr_sgib_ringid[240] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 242.0f)
					{
						G->vr_sgib_ringid[241] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 243.0f)
					{
						G->vr_sgib_ringid[242] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 244.0f)
					{
						G->vr_sgib_ringid[243] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 245.0f)
				{
					G->vr_sgib_ringid[244] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 246.0f)
				{
					G->vr_sgib_ringid[245] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 247.0f)
				{
					G->vr_sgib_ringid[246] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 248.0f)
				{
					G->vr_sgib_ringid[247] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 253.0f)
			{
				if (indexs___ < 249.0f)
				{
					G->vr_sgib_ringid[248] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 250.0f)
				{
					G->vr_sgib_ringid[249] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 251.0f)
				{
					G->vr_sgib_ringid[250] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 252.0f)
				{
					G->vr_sgib_ringid[251] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 253.0f)
			{
				G->vr_sgib_ringid[252] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 254.0f)
			{
				G->vr_sgib_ringid[253] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 255.0f)
			{
				G->vr_sgib_ringid[254] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 256.0f)
			{
				G->vr_sgib_ringid[255] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_smallgibs.qc:80
void ArraySet_vr_sgib_ring (float indexs___, int value___)
{
	QCPP_ENTERF (24819);
	// entity vr_sgib_ring[256]; // the small gibs, in the order they were made (a slot free: its id no longer matches)
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 256.0f))
		{
			if (indexs___ < 129.0f)
			{
				if (indexs___ < 65.0f)
				{
					if (indexs___ < 33.0f)
					{
						if (indexs___ < 17.0f)
						{
							if (indexs___ < 9.0f)
							{
								if (indexs___ < 5.0f)
								{
									if (indexs___ < 1.0f)
									{
										G->vr_sgib_ring[0] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 2.0f)
									{
										G->vr_sgib_ring[1] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 3.0f)
									{
										G->vr_sgib_ring[2] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 4.0f)
									{
										G->vr_sgib_ring[3] = value___;
										QCPP_LEAVE ();
										return;
									}
								}
								if (indexs___ < 5.0f)
								{
									G->vr_sgib_ring[4] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 6.0f)
								{
									G->vr_sgib_ring[5] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 7.0f)
								{
									G->vr_sgib_ring[6] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 8.0f)
								{
									G->vr_sgib_ring[7] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 13.0f)
							{
								if (indexs___ < 9.0f)
								{
									G->vr_sgib_ring[8] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 10.0f)
								{
									G->vr_sgib_ring[9] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 11.0f)
								{
									G->vr_sgib_ring[10] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 12.0f)
								{
									G->vr_sgib_ring[11] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 13.0f)
							{
								G->vr_sgib_ring[12] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 14.0f)
							{
								G->vr_sgib_ring[13] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 15.0f)
							{
								G->vr_sgib_ring[14] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 16.0f)
							{
								G->vr_sgib_ring[15] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 25.0f)
						{
							if (indexs___ < 21.0f)
							{
								if (indexs___ < 17.0f)
								{
									G->vr_sgib_ring[16] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 18.0f)
								{
									G->vr_sgib_ring[17] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 19.0f)
								{
									G->vr_sgib_ring[18] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 20.0f)
								{
									G->vr_sgib_ring[19] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 21.0f)
							{
								G->vr_sgib_ring[20] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 22.0f)
							{
								G->vr_sgib_ring[21] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 23.0f)
							{
								G->vr_sgib_ring[22] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 24.0f)
							{
								G->vr_sgib_ring[23] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 29.0f)
						{
							if (indexs___ < 25.0f)
							{
								G->vr_sgib_ring[24] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 26.0f)
							{
								G->vr_sgib_ring[25] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 27.0f)
							{
								G->vr_sgib_ring[26] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 28.0f)
							{
								G->vr_sgib_ring[27] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 29.0f)
						{
							G->vr_sgib_ring[28] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 30.0f)
						{
							G->vr_sgib_ring[29] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 31.0f)
						{
							G->vr_sgib_ring[30] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 32.0f)
						{
							G->vr_sgib_ring[31] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 49.0f)
					{
						if (indexs___ < 41.0f)
						{
							if (indexs___ < 37.0f)
							{
								if (indexs___ < 33.0f)
								{
									G->vr_sgib_ring[32] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 34.0f)
								{
									G->vr_sgib_ring[33] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 35.0f)
								{
									G->vr_sgib_ring[34] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 36.0f)
								{
									G->vr_sgib_ring[35] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 37.0f)
							{
								G->vr_sgib_ring[36] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 38.0f)
							{
								G->vr_sgib_ring[37] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 39.0f)
							{
								G->vr_sgib_ring[38] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 40.0f)
							{
								G->vr_sgib_ring[39] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 45.0f)
						{
							if (indexs___ < 41.0f)
							{
								G->vr_sgib_ring[40] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 42.0f)
							{
								G->vr_sgib_ring[41] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 43.0f)
							{
								G->vr_sgib_ring[42] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 44.0f)
							{
								G->vr_sgib_ring[43] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 45.0f)
						{
							G->vr_sgib_ring[44] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 46.0f)
						{
							G->vr_sgib_ring[45] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 47.0f)
						{
							G->vr_sgib_ring[46] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 48.0f)
						{
							G->vr_sgib_ring[47] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 57.0f)
					{
						if (indexs___ < 53.0f)
						{
							if (indexs___ < 49.0f)
							{
								G->vr_sgib_ring[48] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 50.0f)
							{
								G->vr_sgib_ring[49] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 51.0f)
							{
								G->vr_sgib_ring[50] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 52.0f)
							{
								G->vr_sgib_ring[51] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 53.0f)
						{
							G->vr_sgib_ring[52] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 54.0f)
						{
							G->vr_sgib_ring[53] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 55.0f)
						{
							G->vr_sgib_ring[54] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 56.0f)
						{
							G->vr_sgib_ring[55] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 61.0f)
					{
						if (indexs___ < 57.0f)
						{
							G->vr_sgib_ring[56] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 58.0f)
						{
							G->vr_sgib_ring[57] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 59.0f)
						{
							G->vr_sgib_ring[58] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 60.0f)
						{
							G->vr_sgib_ring[59] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 61.0f)
					{
						G->vr_sgib_ring[60] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 62.0f)
					{
						G->vr_sgib_ring[61] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 63.0f)
					{
						G->vr_sgib_ring[62] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 64.0f)
					{
						G->vr_sgib_ring[63] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 97.0f)
				{
					if (indexs___ < 81.0f)
					{
						if (indexs___ < 73.0f)
						{
							if (indexs___ < 69.0f)
							{
								if (indexs___ < 65.0f)
								{
									G->vr_sgib_ring[64] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 66.0f)
								{
									G->vr_sgib_ring[65] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 67.0f)
								{
									G->vr_sgib_ring[66] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 68.0f)
								{
									G->vr_sgib_ring[67] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 69.0f)
							{
								G->vr_sgib_ring[68] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 70.0f)
							{
								G->vr_sgib_ring[69] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 71.0f)
							{
								G->vr_sgib_ring[70] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 72.0f)
							{
								G->vr_sgib_ring[71] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 77.0f)
						{
							if (indexs___ < 73.0f)
							{
								G->vr_sgib_ring[72] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 74.0f)
							{
								G->vr_sgib_ring[73] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 75.0f)
							{
								G->vr_sgib_ring[74] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 76.0f)
							{
								G->vr_sgib_ring[75] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 77.0f)
						{
							G->vr_sgib_ring[76] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 78.0f)
						{
							G->vr_sgib_ring[77] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 79.0f)
						{
							G->vr_sgib_ring[78] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 80.0f)
						{
							G->vr_sgib_ring[79] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 89.0f)
					{
						if (indexs___ < 85.0f)
						{
							if (indexs___ < 81.0f)
							{
								G->vr_sgib_ring[80] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 82.0f)
							{
								G->vr_sgib_ring[81] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 83.0f)
							{
								G->vr_sgib_ring[82] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 84.0f)
							{
								G->vr_sgib_ring[83] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 85.0f)
						{
							G->vr_sgib_ring[84] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 86.0f)
						{
							G->vr_sgib_ring[85] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 87.0f)
						{
							G->vr_sgib_ring[86] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 88.0f)
						{
							G->vr_sgib_ring[87] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 93.0f)
					{
						if (indexs___ < 89.0f)
						{
							G->vr_sgib_ring[88] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 90.0f)
						{
							G->vr_sgib_ring[89] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 91.0f)
						{
							G->vr_sgib_ring[90] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 92.0f)
						{
							G->vr_sgib_ring[91] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 93.0f)
					{
						G->vr_sgib_ring[92] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 94.0f)
					{
						G->vr_sgib_ring[93] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 95.0f)
					{
						G->vr_sgib_ring[94] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 96.0f)
					{
						G->vr_sgib_ring[95] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 113.0f)
				{
					if (indexs___ < 105.0f)
					{
						if (indexs___ < 101.0f)
						{
							if (indexs___ < 97.0f)
							{
								G->vr_sgib_ring[96] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 98.0f)
							{
								G->vr_sgib_ring[97] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 99.0f)
							{
								G->vr_sgib_ring[98] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 100.0f)
							{
								G->vr_sgib_ring[99] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 101.0f)
						{
							G->vr_sgib_ring[100] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 102.0f)
						{
							G->vr_sgib_ring[101] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 103.0f)
						{
							G->vr_sgib_ring[102] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 104.0f)
						{
							G->vr_sgib_ring[103] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 109.0f)
					{
						if (indexs___ < 105.0f)
						{
							G->vr_sgib_ring[104] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 106.0f)
						{
							G->vr_sgib_ring[105] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 107.0f)
						{
							G->vr_sgib_ring[106] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 108.0f)
						{
							G->vr_sgib_ring[107] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 109.0f)
					{
						G->vr_sgib_ring[108] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 110.0f)
					{
						G->vr_sgib_ring[109] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 111.0f)
					{
						G->vr_sgib_ring[110] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 112.0f)
					{
						G->vr_sgib_ring[111] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 121.0f)
				{
					if (indexs___ < 117.0f)
					{
						if (indexs___ < 113.0f)
						{
							G->vr_sgib_ring[112] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 114.0f)
						{
							G->vr_sgib_ring[113] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 115.0f)
						{
							G->vr_sgib_ring[114] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 116.0f)
						{
							G->vr_sgib_ring[115] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 117.0f)
					{
						G->vr_sgib_ring[116] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 118.0f)
					{
						G->vr_sgib_ring[117] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 119.0f)
					{
						G->vr_sgib_ring[118] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 120.0f)
					{
						G->vr_sgib_ring[119] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 125.0f)
				{
					if (indexs___ < 121.0f)
					{
						G->vr_sgib_ring[120] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 122.0f)
					{
						G->vr_sgib_ring[121] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 123.0f)
					{
						G->vr_sgib_ring[122] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 124.0f)
					{
						G->vr_sgib_ring[123] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 125.0f)
				{
					G->vr_sgib_ring[124] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 126.0f)
				{
					G->vr_sgib_ring[125] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 127.0f)
				{
					G->vr_sgib_ring[126] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 128.0f)
				{
					G->vr_sgib_ring[127] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 193.0f)
			{
				if (indexs___ < 161.0f)
				{
					if (indexs___ < 145.0f)
					{
						if (indexs___ < 137.0f)
						{
							if (indexs___ < 133.0f)
							{
								if (indexs___ < 129.0f)
								{
									G->vr_sgib_ring[128] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 130.0f)
								{
									G->vr_sgib_ring[129] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 131.0f)
								{
									G->vr_sgib_ring[130] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 132.0f)
								{
									G->vr_sgib_ring[131] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 133.0f)
							{
								G->vr_sgib_ring[132] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 134.0f)
							{
								G->vr_sgib_ring[133] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 135.0f)
							{
								G->vr_sgib_ring[134] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 136.0f)
							{
								G->vr_sgib_ring[135] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 141.0f)
						{
							if (indexs___ < 137.0f)
							{
								G->vr_sgib_ring[136] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 138.0f)
							{
								G->vr_sgib_ring[137] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 139.0f)
							{
								G->vr_sgib_ring[138] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 140.0f)
							{
								G->vr_sgib_ring[139] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 141.0f)
						{
							G->vr_sgib_ring[140] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 142.0f)
						{
							G->vr_sgib_ring[141] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 143.0f)
						{
							G->vr_sgib_ring[142] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 144.0f)
						{
							G->vr_sgib_ring[143] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 153.0f)
					{
						if (indexs___ < 149.0f)
						{
							if (indexs___ < 145.0f)
							{
								G->vr_sgib_ring[144] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 146.0f)
							{
								G->vr_sgib_ring[145] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 147.0f)
							{
								G->vr_sgib_ring[146] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 148.0f)
							{
								G->vr_sgib_ring[147] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 149.0f)
						{
							G->vr_sgib_ring[148] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 150.0f)
						{
							G->vr_sgib_ring[149] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 151.0f)
						{
							G->vr_sgib_ring[150] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 152.0f)
						{
							G->vr_sgib_ring[151] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 157.0f)
					{
						if (indexs___ < 153.0f)
						{
							G->vr_sgib_ring[152] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 154.0f)
						{
							G->vr_sgib_ring[153] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 155.0f)
						{
							G->vr_sgib_ring[154] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 156.0f)
						{
							G->vr_sgib_ring[155] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 157.0f)
					{
						G->vr_sgib_ring[156] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 158.0f)
					{
						G->vr_sgib_ring[157] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 159.0f)
					{
						G->vr_sgib_ring[158] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 160.0f)
					{
						G->vr_sgib_ring[159] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 177.0f)
				{
					if (indexs___ < 169.0f)
					{
						if (indexs___ < 165.0f)
						{
							if (indexs___ < 161.0f)
							{
								G->vr_sgib_ring[160] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 162.0f)
							{
								G->vr_sgib_ring[161] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 163.0f)
							{
								G->vr_sgib_ring[162] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 164.0f)
							{
								G->vr_sgib_ring[163] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 165.0f)
						{
							G->vr_sgib_ring[164] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 166.0f)
						{
							G->vr_sgib_ring[165] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 167.0f)
						{
							G->vr_sgib_ring[166] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 168.0f)
						{
							G->vr_sgib_ring[167] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 173.0f)
					{
						if (indexs___ < 169.0f)
						{
							G->vr_sgib_ring[168] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 170.0f)
						{
							G->vr_sgib_ring[169] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 171.0f)
						{
							G->vr_sgib_ring[170] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 172.0f)
						{
							G->vr_sgib_ring[171] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 173.0f)
					{
						G->vr_sgib_ring[172] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 174.0f)
					{
						G->vr_sgib_ring[173] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 175.0f)
					{
						G->vr_sgib_ring[174] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 176.0f)
					{
						G->vr_sgib_ring[175] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 185.0f)
				{
					if (indexs___ < 181.0f)
					{
						if (indexs___ < 177.0f)
						{
							G->vr_sgib_ring[176] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 178.0f)
						{
							G->vr_sgib_ring[177] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 179.0f)
						{
							G->vr_sgib_ring[178] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 180.0f)
						{
							G->vr_sgib_ring[179] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 181.0f)
					{
						G->vr_sgib_ring[180] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 182.0f)
					{
						G->vr_sgib_ring[181] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 183.0f)
					{
						G->vr_sgib_ring[182] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 184.0f)
					{
						G->vr_sgib_ring[183] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 189.0f)
				{
					if (indexs___ < 185.0f)
					{
						G->vr_sgib_ring[184] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 186.0f)
					{
						G->vr_sgib_ring[185] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 187.0f)
					{
						G->vr_sgib_ring[186] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 188.0f)
					{
						G->vr_sgib_ring[187] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 189.0f)
				{
					G->vr_sgib_ring[188] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 190.0f)
				{
					G->vr_sgib_ring[189] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 191.0f)
				{
					G->vr_sgib_ring[190] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 192.0f)
				{
					G->vr_sgib_ring[191] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 225.0f)
			{
				if (indexs___ < 209.0f)
				{
					if (indexs___ < 201.0f)
					{
						if (indexs___ < 197.0f)
						{
							if (indexs___ < 193.0f)
							{
								G->vr_sgib_ring[192] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 194.0f)
							{
								G->vr_sgib_ring[193] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 195.0f)
							{
								G->vr_sgib_ring[194] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 196.0f)
							{
								G->vr_sgib_ring[195] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 197.0f)
						{
							G->vr_sgib_ring[196] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 198.0f)
						{
							G->vr_sgib_ring[197] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 199.0f)
						{
							G->vr_sgib_ring[198] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 200.0f)
						{
							G->vr_sgib_ring[199] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 205.0f)
					{
						if (indexs___ < 201.0f)
						{
							G->vr_sgib_ring[200] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 202.0f)
						{
							G->vr_sgib_ring[201] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 203.0f)
						{
							G->vr_sgib_ring[202] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 204.0f)
						{
							G->vr_sgib_ring[203] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 205.0f)
					{
						G->vr_sgib_ring[204] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 206.0f)
					{
						G->vr_sgib_ring[205] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 207.0f)
					{
						G->vr_sgib_ring[206] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 208.0f)
					{
						G->vr_sgib_ring[207] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 217.0f)
				{
					if (indexs___ < 213.0f)
					{
						if (indexs___ < 209.0f)
						{
							G->vr_sgib_ring[208] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 210.0f)
						{
							G->vr_sgib_ring[209] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 211.0f)
						{
							G->vr_sgib_ring[210] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 212.0f)
						{
							G->vr_sgib_ring[211] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 213.0f)
					{
						G->vr_sgib_ring[212] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 214.0f)
					{
						G->vr_sgib_ring[213] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 215.0f)
					{
						G->vr_sgib_ring[214] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 216.0f)
					{
						G->vr_sgib_ring[215] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 221.0f)
				{
					if (indexs___ < 217.0f)
					{
						G->vr_sgib_ring[216] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 218.0f)
					{
						G->vr_sgib_ring[217] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 219.0f)
					{
						G->vr_sgib_ring[218] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 220.0f)
					{
						G->vr_sgib_ring[219] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 221.0f)
				{
					G->vr_sgib_ring[220] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 222.0f)
				{
					G->vr_sgib_ring[221] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 223.0f)
				{
					G->vr_sgib_ring[222] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 224.0f)
				{
					G->vr_sgib_ring[223] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 241.0f)
			{
				if (indexs___ < 233.0f)
				{
					if (indexs___ < 229.0f)
					{
						if (indexs___ < 225.0f)
						{
							G->vr_sgib_ring[224] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 226.0f)
						{
							G->vr_sgib_ring[225] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 227.0f)
						{
							G->vr_sgib_ring[226] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 228.0f)
						{
							G->vr_sgib_ring[227] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 229.0f)
					{
						G->vr_sgib_ring[228] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 230.0f)
					{
						G->vr_sgib_ring[229] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 231.0f)
					{
						G->vr_sgib_ring[230] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 232.0f)
					{
						G->vr_sgib_ring[231] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 237.0f)
				{
					if (indexs___ < 233.0f)
					{
						G->vr_sgib_ring[232] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 234.0f)
					{
						G->vr_sgib_ring[233] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 235.0f)
					{
						G->vr_sgib_ring[234] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 236.0f)
					{
						G->vr_sgib_ring[235] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 237.0f)
				{
					G->vr_sgib_ring[236] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 238.0f)
				{
					G->vr_sgib_ring[237] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 239.0f)
				{
					G->vr_sgib_ring[238] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 240.0f)
				{
					G->vr_sgib_ring[239] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 249.0f)
			{
				if (indexs___ < 245.0f)
				{
					if (indexs___ < 241.0f)
					{
						G->vr_sgib_ring[240] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 242.0f)
					{
						G->vr_sgib_ring[241] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 243.0f)
					{
						G->vr_sgib_ring[242] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 244.0f)
					{
						G->vr_sgib_ring[243] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 245.0f)
				{
					G->vr_sgib_ring[244] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 246.0f)
				{
					G->vr_sgib_ring[245] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 247.0f)
				{
					G->vr_sgib_ring[246] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 248.0f)
				{
					G->vr_sgib_ring[247] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 253.0f)
			{
				if (indexs___ < 249.0f)
				{
					G->vr_sgib_ring[248] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 250.0f)
				{
					G->vr_sgib_ring[249] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 251.0f)
				{
					G->vr_sgib_ring[250] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 252.0f)
				{
					G->vr_sgib_ring[251] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 253.0f)
			{
				G->vr_sgib_ring[252] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 254.0f)
			{
				G->vr_sgib_ring[253] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 255.0f)
			{
				G->vr_sgib_ring[254] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 256.0f)
			{
				G->vr_sgib_ring[255] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_smallgibs.qc:76
void ArrayGet_vr_sgib_st_n (float __indexg)
{
	QCPP_ENTERF (24820);
	// float vr_sgib_st_n[10];            // launches by situation, their speeds out and up summed (the tests)
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 6.0f)
		{
			if (__indexg < 3.0f)
			{
				if (__indexg < 1.0f)
				{
					QCPP_RETURNG (g::vr_sgib_st_n);
					return;
				}
				if (__indexg < 2.0f)
				{
					QCPP_RETURNG (g::vr_sgib_st_n + 1);
					return;
				}
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::vr_sgib_st_n + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::vr_sgib_st_n + 3);
				return;
			}
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG (g::vr_sgib_st_n + 4);
				return;
			}
		}
		if (__indexg < 8.0f)
		{
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG (g::vr_sgib_st_n + 5);
				return;
			}
			if (__indexg < 7.0f)
			{
				QCPP_RETURNG (g::vr_sgib_st_n + 6);
				return;
			}
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::vr_sgib_st_n + 7);
			return;
		}
		if (__indexg < 9.0f)
		{
			QCPP_RETURNG (g::vr_sgib_st_n + 8);
			return;
		}
		if (__indexg < 10.0f)
		{
			QCPP_RETURNG (g::vr_sgib_st_n + 9);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 10.0f));
	QCPP_RETURNG (g::vr_sgib_st_n + 9);
	return;
}

// vr_smallgibs.qc:76
void ArraySet_vr_sgib_st_n (float indexs___, float value___)
{
	QCPP_ENTERF (24821);
	// float vr_sgib_st_n[10];            // launches by situation, their speeds out and up summed (the tests)
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 10.0f))
		{
			if (indexs___ < 6.0f)
			{
				if (indexs___ < 3.0f)
				{
					if (indexs___ < 1.0f)
					{
						G->vr_sgib_st_n[0] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 2.0f)
					{
						G->vr_sgib_st_n[1] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 3.0f)
				{
					G->vr_sgib_st_n[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->vr_sgib_st_n[3] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 5.0f)
				{
					G->vr_sgib_st_n[4] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 8.0f)
			{
				if (indexs___ < 6.0f)
				{
					G->vr_sgib_st_n[5] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 7.0f)
				{
					G->vr_sgib_st_n[6] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 8.0f)
			{
				G->vr_sgib_st_n[7] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 9.0f)
			{
				G->vr_sgib_st_n[8] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 10.0f)
			{
				G->vr_sgib_st_n[9] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_smallgibs.qc:78
void ArrayGet_vr_sgib_st_v (float __indexg)
{
	QCPP_ENTERF (24822);
	// float vr_sgib_st_v[10];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 6.0f)
		{
			if (__indexg < 3.0f)
			{
				if (__indexg < 1.0f)
				{
					QCPP_RETURNG (g::vr_sgib_st_v);
					return;
				}
				if (__indexg < 2.0f)
				{
					QCPP_RETURNG (g::vr_sgib_st_v + 1);
					return;
				}
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::vr_sgib_st_v + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::vr_sgib_st_v + 3);
				return;
			}
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG (g::vr_sgib_st_v + 4);
				return;
			}
		}
		if (__indexg < 8.0f)
		{
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG (g::vr_sgib_st_v + 5);
				return;
			}
			if (__indexg < 7.0f)
			{
				QCPP_RETURNG (g::vr_sgib_st_v + 6);
				return;
			}
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::vr_sgib_st_v + 7);
			return;
		}
		if (__indexg < 9.0f)
		{
			QCPP_RETURNG (g::vr_sgib_st_v + 8);
			return;
		}
		if (__indexg < 10.0f)
		{
			QCPP_RETURNG (g::vr_sgib_st_v + 9);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 10.0f));
	QCPP_RETURNG (g::vr_sgib_st_v + 9);
	return;
}

// vr_smallgibs.qc:78
void ArraySet_vr_sgib_st_v (float indexs___, float value___)
{
	QCPP_ENTERF (24823);
	// float vr_sgib_st_v[10];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 10.0f))
		{
			if (indexs___ < 6.0f)
			{
				if (indexs___ < 3.0f)
				{
					if (indexs___ < 1.0f)
					{
						G->vr_sgib_st_v[0] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 2.0f)
					{
						G->vr_sgib_st_v[1] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 3.0f)
				{
					G->vr_sgib_st_v[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->vr_sgib_st_v[3] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 5.0f)
				{
					G->vr_sgib_st_v[4] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 8.0f)
			{
				if (indexs___ < 6.0f)
				{
					G->vr_sgib_st_v[5] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 7.0f)
				{
					G->vr_sgib_st_v[6] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 8.0f)
			{
				G->vr_sgib_st_v[7] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 9.0f)
			{
				G->vr_sgib_st_v[8] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 10.0f)
			{
				G->vr_sgib_st_v[9] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_smallgibs.qc:77
void ArrayGet_vr_sgib_st_h (float __indexg)
{
	QCPP_ENTERF (24824);
	// float vr_sgib_st_h[10];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 6.0f)
		{
			if (__indexg < 3.0f)
			{
				if (__indexg < 1.0f)
				{
					QCPP_RETURNG (g::vr_sgib_st_h);
					return;
				}
				if (__indexg < 2.0f)
				{
					QCPP_RETURNG (g::vr_sgib_st_h + 1);
					return;
				}
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::vr_sgib_st_h + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::vr_sgib_st_h + 3);
				return;
			}
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG (g::vr_sgib_st_h + 4);
				return;
			}
		}
		if (__indexg < 8.0f)
		{
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG (g::vr_sgib_st_h + 5);
				return;
			}
			if (__indexg < 7.0f)
			{
				QCPP_RETURNG (g::vr_sgib_st_h + 6);
				return;
			}
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::vr_sgib_st_h + 7);
			return;
		}
		if (__indexg < 9.0f)
		{
			QCPP_RETURNG (g::vr_sgib_st_h + 8);
			return;
		}
		if (__indexg < 10.0f)
		{
			QCPP_RETURNG (g::vr_sgib_st_h + 9);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 10.0f));
	QCPP_RETURNG (g::vr_sgib_st_h + 9);
	return;
}

// vr_smallgibs.qc:77
void ArraySet_vr_sgib_st_h (float indexs___, float value___)
{
	QCPP_ENTERF (24825);
	// float vr_sgib_st_h[10];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 10.0f))
		{
			if (indexs___ < 6.0f)
			{
				if (indexs___ < 3.0f)
				{
					if (indexs___ < 1.0f)
					{
						G->vr_sgib_st_h[0] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 2.0f)
					{
						G->vr_sgib_st_h[1] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 3.0f)
				{
					G->vr_sgib_st_h[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->vr_sgib_st_h[3] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 5.0f)
				{
					G->vr_sgib_st_h[4] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 8.0f)
			{
				if (indexs___ < 6.0f)
				{
					G->vr_sgib_st_h[5] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 7.0f)
				{
					G->vr_sgib_st_h[6] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 8.0f)
			{
				G->vr_sgib_st_h[7] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 9.0f)
			{
				G->vr_sgib_st_h[8] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 10.0f)
			{
				G->vr_sgib_st_h[9] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_smallgibs.qc:604
void ArrayGet_VR_SGIB_INFLICTORS (float __indexg)
{
	QCPP_ENTERF (24826);
	// {
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 7.0f)
		{
			if (__indexg < 4.0f)
			{
				if (__indexg < 1.0f)
				{
					QCPP_RETURNG (g::VR_SGIB_INFLICTORS_);
					return;
				}
				if (__indexg < 2.0f)
				{
					QCPP_RETURNG (g::VR_SGIB_INFLICTORS_ + 1);
					return;
				}
				if (__indexg < 3.0f)
				{
					QCPP_RETURNG (g::VR_SGIB_INFLICTORS_ + 2);
					return;
				}
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::VR_SGIB_INFLICTORS_ + 3);
				return;
			}
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG (g::VR_SGIB_INFLICTORS_ + 4);
				return;
			}
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG (g::VR_SGIB_INFLICTORS_ + 5);
				return;
			}
		}
		if (__indexg < 10.0f)
		{
			if (__indexg < 7.0f)
			{
				QCPP_RETURNG (g::VR_SGIB_INFLICTORS_ + 6);
				return;
			}
			if (__indexg < 8.0f)
			{
				QCPP_RETURNG (g::VR_SGIB_INFLICTORS_ + 7);
				return;
			}
			if (__indexg < 9.0f)
			{
				QCPP_RETURNG (g::VR_SGIB_INFLICTORS_ + 8);
				return;
			}
		}
		if (__indexg < 10.0f)
		{
			QCPP_RETURNG (g::VR_SGIB_INFLICTORS_ + 9);
			return;
		}
		if (__indexg < 11.0f)
		{
			QCPP_RETURNG (g::VR_SGIB_INFLICTORS_ + 10);
			return;
		}
		if (__indexg < 12.0f)
		{
			QCPP_RETURNG (g::VR_SGIB_INFLICTORS_ + 11);
			return;
		}
		if (__indexg < 13.0f)
		{
			QCPP_RETURNG (g::VR_SGIB_INFLICTORS_ + 12);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 13.0f));
	QCPP_RETURNG (g::VR_SGIB_INFLICTORS_ + 12);
	return;
}

// vr_smallgibs.qc:609
void ArrayGet_VR_SGIB_INFLICTOR_KINDS (float __indexg)
{
	QCPP_ENTERF (24827);
	// {
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 7.0f)
		{
			if (__indexg < 4.0f)
			{
				if (__indexg < 1.0f)
				{
					QCPP_RETURNG (g::VR_SGIB_INFLICTOR_KINDS_);
					return;
				}
				if (__indexg < 2.0f)
				{
					QCPP_RETURNG (g::VR_SGIB_INFLICTOR_KINDS_ + 1);
					return;
				}
				if (__indexg < 3.0f)
				{
					QCPP_RETURNG (g::VR_SGIB_INFLICTOR_KINDS_ + 2);
					return;
				}
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::VR_SGIB_INFLICTOR_KINDS_ + 3);
				return;
			}
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG (g::VR_SGIB_INFLICTOR_KINDS_ + 4);
				return;
			}
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG (g::VR_SGIB_INFLICTOR_KINDS_ + 5);
				return;
			}
		}
		if (__indexg < 10.0f)
		{
			if (__indexg < 7.0f)
			{
				QCPP_RETURNG (g::VR_SGIB_INFLICTOR_KINDS_ + 6);
				return;
			}
			if (__indexg < 8.0f)
			{
				QCPP_RETURNG (g::VR_SGIB_INFLICTOR_KINDS_ + 7);
				return;
			}
			if (__indexg < 9.0f)
			{
				QCPP_RETURNG (g::VR_SGIB_INFLICTOR_KINDS_ + 8);
				return;
			}
		}
		if (__indexg < 10.0f)
		{
			QCPP_RETURNG (g::VR_SGIB_INFLICTOR_KINDS_ + 9);
			return;
		}
		if (__indexg < 11.0f)
		{
			QCPP_RETURNG (g::VR_SGIB_INFLICTOR_KINDS_ + 10);
			return;
		}
		if (__indexg < 12.0f)
		{
			QCPP_RETURNG (g::VR_SGIB_INFLICTOR_KINDS_ + 11);
			return;
		}
		if (__indexg < 13.0f)
		{
			QCPP_RETURNG (g::VR_SGIB_INFLICTOR_KINDS_ + 12);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 13.0f));
	QCPP_RETURNG (g::VR_SGIB_INFLICTOR_KINDS_ + 12);
	return;
}

// vr_smallgibs.qc:694
void ArrayGet_VR_SGIB_NAMES (float __indexg)
{
	QCPP_ENTERF (24828);
	// string VR_SGIB_NAMES[9] = { "other", "shots", "nails", "blades", "blunt", "props", "explosions", "other", "chainsaw" };
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::VR_SGIB_NAMES_);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::VR_SGIB_NAMES_ + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::VR_SGIB_NAMES_ + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::VR_SGIB_NAMES_ + 3);
				return;
			}
		}
		if (__indexg < 7.0f)
		{
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG (g::VR_SGIB_NAMES_ + 4);
				return;
			}
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG (g::VR_SGIB_NAMES_ + 5);
				return;
			}
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::VR_SGIB_NAMES_ + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::VR_SGIB_NAMES_ + 7);
			return;
		}
		if (__indexg < 9.0f)
		{
			QCPP_RETURNG (g::VR_SGIB_NAMES_ + 8);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 9.0f));
	QCPP_RETURNG (g::VR_SGIB_NAMES_ + 8);
	return;
}

// vr_smallgibs.qc:695
void ArrayGet_VR_SGIB_CDMG (float __indexg)
{
	QCPP_ENTERF (24829);
	// float VR_SGIB_CDMG[9] = { QVR_CDMG_OTHER, QVR_CDMG_SHOTS, QVR_CDMG_NAILS, QVR_CDMG_BLADES, QVR_CDMG_BLUNT, QVR_CDMG_PROPS,
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::VR_SGIB_CDMG_);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::VR_SGIB_CDMG_ + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::VR_SGIB_CDMG_ + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::VR_SGIB_CDMG_ + 3);
				return;
			}
		}
		if (__indexg < 7.0f)
		{
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG (g::VR_SGIB_CDMG_ + 4);
				return;
			}
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG (g::VR_SGIB_CDMG_ + 5);
				return;
			}
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::VR_SGIB_CDMG_ + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::VR_SGIB_CDMG_ + 7);
			return;
		}
		if (__indexg < 9.0f)
		{
			QCPP_RETURNG (g::VR_SGIB_CDMG_ + 8);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 9.0f));
	QCPP_RETURNG (g::VR_SGIB_CDMG_ + 8);
	return;
}


// vr_smallgibs.qc:104
void VR_SmallGib_Precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Precache);
	// precache_sound("vr/squish1.wav"); // a gib landing or sticking (make_sounds.py)
	bi::precache_sound (qstr::vr_squish1_wav);
	// precache_sound("vr/squish2.wav");
	bi::precache_sound (qstr::vr_squish2_wav);
	// precache_sound("vr/squish3.wav");
	bi::precache_sound (qstr::vr_squish3_wav);
	// precache_sound("vr/squish4.wav");
	bi::precache_sound (qstr::vr_squish4_wav);
	// precache_sound("vr/squish_s1.wav"); // a small gib's
	bi::precache_sound (qstr::vr_squish_s1_wav);
	// precache_sound("vr/squish_s2.wav");
	bi::precache_sound (qstr::vr_squish_s2_wav);
	// precache_sound("vr/squish_s3.wav");
	bi::precache_sound (qstr::vr_squish_s3_wav);
	// precache_sound("vr/squish_s4.wav");
	bi::precache_sound (qstr::vr_squish_s4_wav);
	// precache_model("progs/gib_brain1.mdl"); // brain chunks (make_brains.py)
	bi::precache_model (qstr::progs_gib_brain1_mdl);
	// precache_model("progs/gib_brain2.mdl");
	bi::precache_model (qstr::progs_gib_brain2_mdl);
	// precache_model("progs/gib_brain3.mdl");
	bi::precache_model (qstr::progs_gib_brain3_mdl);
	// precache_model("progs/vr_tooth.mdl"); // teeth (make_teeth.py, vr_teeth.qc)
	bi::precache_model (qstr::progs_vr_tooth_mdl);
	// };
}

// vr_smallgibs.qc:120
Str VR_Gib_SquishSound (float xSmall)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_SquishSound);
	float k;
	int ternary, ternary_77502, ternary_77503, ternary_77504, ternary_77505, ternary_77506;
	// float k = floor(random() * 4);
	k = qbi::floor (qbi::random () * 4.0f);
	// if(xSmall)
	if (xSmall != 0.0f)
	{
		// return k < 1 ? "vr/squish_s1.wav" : (k < 2 ? "vr/squish_s2.wav" : (k < 3 ? "vr/squish_s3.wav" : "vr/squish_s4.wav"));
		if (k < 1.0f)
		{
			ternary = qstr::vr_squish_s1_wav.id ();
			return Str (ternary);
		}
		if (k < 2.0f)
		{
			ternary_77502 = qstr::vr_squish_s2_wav.id ();
		}
		else
		{
			if (k < 3.0f)
			{
				ternary_77503 = qstr::vr_squish_s3_wav.id ();
			}
			else
			{
				ternary_77503 = qstr::vr_squish_s4_wav.id ();
			}
			ternary_77502 = ternary_77503;
		}
		ternary = ternary_77502;
		return Str (ternary);
	}
	// return k < 1 ? "vr/squish1.wav" : (k < 2 ? "vr/squish2.wav" : (k < 3 ? "vr/squish3.wav" : "vr/squish4.wav"));
	if (k < 1.0f)
	{
		ternary_77504 = qstr::vr_squish1_wav.id ();
		return Str (ternary_77504);
	}
	if (k < 2.0f)
	{
		ternary_77505 = qstr::vr_squish2_wav.id ();
	}
	else
	{
		if (k < 3.0f)
		{
			ternary_77506 = qstr::vr_squish3_wav.id ();
		}
		else
		{
			ternary_77506 = qstr::vr_squish4_wav.id ();
		}
		ternary_77505 = ternary_77506;
	}
	ternary_77504 = ternary_77505;
	return Str (ternary_77504);
}

// vr_smallgibs.qc:132
void VR_Gib_Squish (Ent g_, float xVolume)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_Squish);
	float t0;
	int ternary;
	// if(g.vr_sgib)
	if (E (g_)->vr_sgib != 0.0f)
	{
		// VR_SoundVaried(g, CHAN_AUTO, VR_Gib_SquishSound(TRUE), xVolume * 0.6, ATTN_NORM);
		I (OFS_RETURN) = qc::VR_Gib_SquishSound (G->TRUE_).id ();
		qc::VR_SoundVaried (g_, G->cVR_OffHand, Str (QI (F (OFS_RETURN))), xVolume * 0.600000024f, G->TRUE_);
		// return;
		return;
	}
	// VR_SoundVaried(g, CHAN_AUTO, random() < 0.25 ? "zombie/z_miss.wav" : VR_Gib_SquishSound(FALSE), xVolume, ATTN_NORM);
	t0 = qbi::random () < 0.25f;
	if (QI (t0))
	{
		ternary = qstr::zombie_z_miss_wav.id ();
	}
	else
	{
		ternary = qc::VR_Gib_SquishSound (G->cVR_OffHand).id ();
	}
	qc::VR_SoundVaried (g_, G->cVR_OffHand, Str (ternary), xVolume, G->TRUE_);
	// };
}

// vr_smallgibs.qc:143
float VR_SmallGib_RockSize ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_RockSize);
	float sum, k;
	int t, ternary, ternary_77503, ternary_77504, ternary_77505;
	glm::vec3 d, v0;
	// if(vr_sgib_rocksize <= 0)
	if (G->vr_sgib_rocksize <= 0.0f)
	{
		// entity t = spawn();
		t = bi::spawn ().ofs ();
		// float sum = 0;
		sum = 0.0f;
		// for(float k = 1; k <= 5; k++)
		k = 1.0f;
		for (;;)
		{
			frame.loop ();
			if (!(k <= 5.0f))
				break;
			// setmodel(t, k == 1 ? "progs/vr_rock1.mdl" : (k == 2 ? "progs/vr_rock2.mdl" : (k == 3 ? "progs/vr_rock3.mdl" :
			if (k == 1.0f)
			{
				ternary = qstr::progs_vr_rock1_mdl.id ();
			}
			else
			{
				if (k == 2.0f)
				{
					ternary_77503 = qstr::progs_vr_rock2_mdl.id ();
				}
				else
				{
					if (k == 3.0f)
					{
						ternary_77504 = qstr::progs_vr_rock3_mdl.id ();
						// (k == 4 ? "progs/vr_rock4.mdl" : "progs/vr_rock5.mdl"))));
					}
					else
					{
						if (k == 4.0f)
						{
							ternary_77505 = qstr::progs_vr_rock4_mdl.id ();
						}
						else
						{
							ternary_77505 = qstr::progs_vr_rock5_mdl.id ();
						}
						ternary_77504 = ternary_77505;
					}
					ternary_77503 = ternary_77504;
				}
				ternary = ternary_77503;
			}
			bi::setmodel (Ent (t), Str (ternary));
			// vector d = modelbounds(t, 1) - modelbounds(t, 0);
			v0 = bi::modelbounds (Ent (t), 1.0f);
			d = v0 - bi::modelbounds (Ent (t), 0.0f);
			// sum = sum + max(d_x, max(d_y, d_z));
			sum = sum + qbi::max_ (d.x, qbi::max_ (d.y, d.z));
			// }
			k = k + 1.0f;
		}
		// remove(t);
		bi::remove (Ent (t));
		// vr_sgib_rocksize = max(1, sum / 5);
		G->vr_sgib_rocksize = qbi::max_ (1.0f, sum / 5.0f);
		// dprint(sprintf("smallgib: a rock's size %.1f units\n", vr_sgib_rocksize));
		bi::dprint (bi::sprintf (qstr::smallgib_a_rock_s_size_1f, G->vr_sgib_rocksize));
	}
	// return vr_sgib_rocksize * max(0.1, cvar_hget(cvarh_vr_world_scale));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_world_scale);
	F (OFS_RETURN) = qbi::max_ (0.100000001f, F (OFS_RETURN));
	return G->vr_sgib_rocksize * F (OFS_RETURN);
}

// vr_smallgibs.qc:172
float VR_SmallGib_SlotLive (float xSlot)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_SlotLive);
	float t1 = F (80424); // (read before written on a path: the VM's slot)
	float id, t0;
	int e;
	// float id = vr_sgib_ringid[xSlot];
	id = (qc::ArrayGet_vr_sgib_ringid (xSlot), F (OFS_RETURN));
	// if(id <= 0)
	if (id <= 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// entity e = vr_sgib_ring[xSlot];
	e = (qc::ArrayGet_vr_sgib_ring (xSlot), I (OFS_RETURN));
	// return e != world && e.vr_sgib_id == id;
	t0 = e != G->world.ofs ();
	if (QI (t0))
	{
		t1 = E (e)->vr_sgib_id == id;
	}
	return t0 && t1;
}

// vr_smallgibs.qc:183
float VR_SmallGib_Count ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Count);
	float n, k, t0;
	// float n = 0;
	n = 0.0f;
	// for(float k = 0; k < vr_sgib_used; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < G->vr_sgib_used))
			break;
		// if(VR_SmallGib_SlotLive((vr_sgib_head + k) & 255))
		t0 = qc::VR_SmallGib_SlotLive ((float)((int)(G->vr_sgib_head + k) & (int)255.0f)) != 0.0f;
		if (QI (t0))
		{
			// n++;
			n = n + 1.0f;
		}
		// }
		k = k + 1.0f;
	}
	// return n;
	return n;
}

// vr_smallgibs.qc:197
void VR_SmallGib_TrimOld ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TrimOld);
	float t1 = F (80424); // (read before written on a path: the VM's slot)
	float t0;
	// while(vr_sgib_used > 0 && !VR_SmallGib_SlotLive(vr_sgib_head))
	for (;;)
	{
		frame.loop ();
		t0 = G->vr_sgib_used > 0.0f;
		if (QI (t0))
		{
			t1 = !qc::VR_SmallGib_SlotLive (G->vr_sgib_head);
		}
		if (!(t0 && t1))
			break;
		// vr_sgib_ringid[vr_sgib_head] = 0;
		qc::ArraySet_vr_sgib_ringid (G->vr_sgib_head, 0.0f);
		// vr_sgib_head = (vr_sgib_head + 1) & 255;
		G->vr_sgib_head = (float)((int)(G->vr_sgib_head + 1.0f) & (int)255.0f);
		// vr_sgib_used--;
		G->vr_sgib_used = G->vr_sgib_used + -1.0f;
	}
	// }
	// };
}

// vr_smallgibs.qc:208
void VR_SmallGib_Compact ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Compact);
	float n, k, s, d, t0;
	// float n = 0;
	n = 0.0f;
	// for(float k = 0; k < vr_sgib_used; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < G->vr_sgib_used))
			break;
		// float s = (vr_sgib_head + k) & 255;
		s = (float)((int)(G->vr_sgib_head + k) & (int)255.0f);
		// if(VR_SmallGib_SlotLive(s))
		t0 = qc::VR_SmallGib_SlotLive (s) != 0.0f;
		if (QI (t0))
		{
			// float d = (vr_sgib_head + n) & 255;
			d = (float)((int)(G->vr_sgib_head + n) & (int)255.0f);
			// if(d != s)
			if (d != s)
			{
				// vr_sgib_ring[d] = vr_sgib_ring[s];
				qc::ArrayGet_vr_sgib_ring (s);
				qc::ArraySet_vr_sgib_ring (d, QI (F (OFS_RETURN)));
				// vr_sgib_ringid[d] = vr_sgib_ringid[s];
				qc::ArrayGet_vr_sgib_ringid (s);
				qc::ArraySet_vr_sgib_ringid (d, F (OFS_RETURN));
				// vr_sgib_ringid[s] = 0;
				qc::ArraySet_vr_sgib_ringid (s, 0.0f);
			}
			// n++;
			n = n + 1.0f;
			// else
			// vr_sgib_ringid[s] = 0;
		}
		else
		{
			qc::ArraySet_vr_sgib_ringid (s, 0.0f);
			// }
		}
		k = k + 1.0f;
	}
	// vr_sgib_used = n;
	G->vr_sgib_used = n;
	// };
}

// vr_smallgibs.qc:234
void VR_SmallGib_Remove (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Remove);
	// VR_Carry_Forget(g);
	qc::VR_Carry_Forget (g_);
	// if(g.vr_sgib_id)
	if (E (g_)->vr_sgib_id != 0.0f)
	{
		// vr_sgib_live = max(0, vr_sgib_live - 1);
		G->vr_sgib_live = qbi::max_ (0.0f, G->vr_sgib_live - 1.0f);
	}
	// g.vr_sgib_id = 0;
	g_.set (&qfields::vr_sgib_id, 0.0f);
	// g.think2 = SUB_Null;
	g_.set (&qfields::think2, G->SUB_Null);
	// g.nextthink2 = 0;
	g_.set (&qfields::nextthink2, 0.0f);
	// remove(g);
	bi::remove (g_);
	// };
}

// vr_smallgibs.qc:249
float VR_SmallGib_MakeRoom ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_MakeRoom);
	float most, live, oldest, k, s, slot, t0, t1;
	// float most = min(256, max(1, cvar_hget(cvarh_vr_smallgibs_max)));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_smallgibs_max);
	most = qbi::min_ (256.0f, qbi::max_ (1.0f, F (OFS_RETURN)));
	// VR_SmallGib_TrimOld();
	qc::VR_SmallGib_TrimOld ();
	// float live = vr_sgib_live;
	live = G->vr_sgib_live;
	// if(live >= most && vr_sgib_counted != time)
	if ((live >= most) && (G->vr_sgib_counted != G->time))
	{
		// live = VR_SmallGib_Count(); // (the truth, once a frame: some went other ways)
		live = qc::VR_SmallGib_Count ();
		// vr_sgib_counted = time;
		G->vr_sgib_counted = G->time;
	}
	// while(live >= most)
	for (;;)
	{
		frame.loop ();
		if (!(live >= most))
			break;
		// float oldest = -1;
		oldest = -1.0f;
		// for(float k = 0; k < vr_sgib_used && oldest < 0; k++)
		k = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!((k < G->vr_sgib_used) && (oldest < 0.0f)))
				break;
			// float s = (vr_sgib_head + k) & 255;
			s = (float)((int)(G->vr_sgib_head + k) & (int)255.0f);
			// if(VR_SmallGib_SlotLive(s) && vr_sgib_ring[s].carry_player == world)
			t0 = qc::VR_SmallGib_SlotLive (s);
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = E ((qc::ArrayGet_vr_sgib_ring (s), I (OFS_RETURN)))->carry_player.bits ();
				t1 = QI (t1) == G->world.ofs ();
			}
			if (t0 && t1)
			{
				// oldest = s;
				oldest = s;
			}
			// }
			k = k + 1.0f;
		}
		// if(oldest < 0)
		if (oldest < 0.0f)
		{
			// vr_sgib_live = live;
			G->vr_sgib_live = live;
			// return -1;
			return -1.0f;
		}
		// if(cvar_hget(cvarh_developer)) dprint(sprintf("smallgib: #%d removed (the most is %d)\n", vr_sgib_ringid[oldest], most));
		t0 = qbi::cvar_hget (G->cvarh_developer) != 0.0f;
		if (QI (t0))
		{
			qc::ArrayGet_vr_sgib_ringid (oldest);
			bi::dprint (bi::sprintf (qstr::smallgib_d_removed_the_most_is, F (OFS_RETURN), most));
		}
		// VR_SmallGib_Remove(vr_sgib_ring[oldest]);
		qc::VR_SmallGib_Remove (Ent (QI ((qc::ArrayGet_vr_sgib_ring (oldest), F (OFS_RETURN)))));
		// vr_sgib_ringid[oldest] = 0;
		qc::ArraySet_vr_sgib_ringid (oldest, 0.0f);
		// live--;
		live = live + -1.0f;
		// VR_SmallGib_TrimOld();
		qc::VR_SmallGib_TrimOld ();
	}
	// }
	// vr_sgib_live = live;
	G->vr_sgib_live = live;
	// if(vr_sgib_used >= 256)
	if (G->vr_sgib_used >= 256.0f)
	{
		// VR_SmallGib_Compact();
		qc::VR_SmallGib_Compact ();
		// if(vr_sgib_used >= 256)
		if (G->vr_sgib_used >= 256.0f)
		{
			// return -1;
			return -1.0f;
		}
		// float slot = (vr_sgib_head + vr_sgib_used) & 255;
	}
	slot = (float)((int)(G->vr_sgib_head + G->vr_sgib_used) & (int)255.0f);
	// vr_sgib_used++;
	G->vr_sgib_used = G->vr_sgib_used + 1.0f;
	// vr_sgib_ringid[slot] = 0; // (taken: VR_SmallGib_Spawn fills it)
	qc::ArraySet_vr_sgib_ringid (slot, 0.0f);
	// return slot;
	return slot;
}

// vr_smallgibs.qc:306
void VR_SmallGib_Touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Touch);
	float wasRigid, speed, t0, t1;
	// if(other.vr_gib && self.throwhit != QVR_THROWHIT_NEVER_HIT)
	t0 = E (G->other)->vr_gib;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (G->self)->throwhit != G->cVR_OffHand;
	}
	if (t0 && t1)
	{
		// return; // another gib in its box (VR_Gib_Touch: a pile's n x n touches a frame)
		return;
	}
	// float wasRigid = self.vr_rigid;
	wasRigid = E (G->self)->vr_rigid;
	// float speed = vlen(self.velocity);
	speed = qbi::vlen (E (G->self)->velocity);
	// if(other != world && cvar_hget(cvarh_vr_smallgibs_trace))
	if (G->other != G->world && qbi::cvar_hget (G->cvarh_vr_smallgibs_trace))
	{
		// bprint(sprintf("sgibtrace: #%g %.3f s: Quake touch with %s, %.0f u/s\n", self.vr_sgib_id, time - self.vr_sgib,
		// other.classname, speed));
		bi::bprint (bi::sprintf (qstr::sgibtrace_g_3f_s_quake_touch,
		                         E (G->self)->vr_sgib_id,
		                         G->time - E (G->self)->vr_sgib,
		                         E (G->other)->classname.bits (),
		                         speed));
	}
	// if(!wasRigid && other.solid == SOLID_BSP && speed > 120 && speed <= 220)
	t0 = !wasRigid && E (G->other)->solid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	t0 = t0 && (speed > 120.0f);
	if (t0 && (speed <= 220.0f))
	{
		// VR_Gib_Squish(self, 0.8); // (VR_Gib_Touch squishes the faster ones)
		qc::VR_Gib_Squish (G->self, 0.800000012f);
	}
	// VR_Gib_Touch();
	qc::VR_Gib_Touch ();
	// if(!wasRigid && self.vr_rigid && self.vr_sgib_grace)
	t0 = (!wasRigid) && E (G->self)->vr_rigid;
	if (t0 && E (G->self)->vr_sgib_grace)
	{
		// self.vr_rigid = 0;
		game::self ().set (&qfields::vr_rigid, 0.0f);
		// self.vr_sgib_rigidlater = TRUE;
		game::self ().set (&qfields::vr_sgib_rigidlater, G->TRUE_);
	}
	// };
}

// vr_smallgibs.qc:333
void VR_SmallGib_Rigid (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Rigid);
	float t1;
	int t0;
	// g.vr_sgib_rigidlater = FALSE;
	g_.set (&qfields::vr_sgib_rigidlater, 0.0f);
	// if(g.vr_gib && !g.vr_rigid && g.carry_player == world && g.movetype == MOVETYPE_BOUNCE)
	t0 = QI (E (g_)->vr_gib);
	t1 = QF (t0) != 0.0f;
	if (QI (t1))
	{
		t1 = !E (g_)->vr_rigid;
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		t1 = E (g_)->carry_player == G->world;
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		t1 = E (g_)->movetype == G->MOVETYPE_BOUNCE_;
	}
	if (QF (t0) && t1)
	{
		// g.vr_rigid = 1; // (as VR_Gib_Touch would have made it)
		g_.set (&qfields::vr_rigid, 1.0f);
		// g.vr_spin = VRThrowSpinCapped(g.avelocity * 0.0087);
		g_.set (&qfields::vr_spin, qc::VRThrowSpinCapped (E (g_)->avelocity * 0.00870000012f));
		// g.avelocity = '0 0 0';
		g_.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// };
}

// vr_smallgibs.qc:346
Ent VR_SmallGib_SpawnAs (glm::vec3 org, glm::vec3 vel, Ent from, float xBrain)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_SpawnAs);
	float slot, smin, smax, s, k, ternary_77515, ternary_77526, ternary_77527, grace, ternary_77529, ternary_77531, t0;
	int g_, ternary, ternary_77514, ternary_77516, ternary_77530;
	glm::vec3 lo, hi, d, v0;
	// float slot = VR_SmallGib_MakeRoom();
	slot = qc::VR_SmallGib_MakeRoom ();
	// if(slot < 0)
	if (slot < 0.0f)
	{
		// return world;
		return G->world;
	}
	// entity g = spawn();
	g_ = bi::spawn ().ofs ();
	// g.classname = "vr_smallgib";
	Ent (g_).set (&qfields::classname, qstr::vr_smallgib);
	// float smin = max(0.05, cvar_hget(cvarh_vr_smallgibs_size_min));
	smin = qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_smallgibs_size_min));
	// float smax = max(smin, cvar_hget(cvarh_vr_smallgibs_size_max));
	smax = qbi::max_ (smin, qbi::cvar_hget (G->cvarh_vr_smallgibs_size_max));
	// float s = VR_SmallGib_RockSize() * (smin + random() * (smax - smin));
	t0 = qc::VR_SmallGib_RockSize ();
	s = t0 * (smin + (qbi::random () * (smax - smin)));
	// if(xBrain == 2)
	if (xBrain == 2.0f)
	{
		// setmodel(g, "progs/vr_tooth.mdl");
		bi::setmodel (Ent (g_), qstr::progs_vr_tooth_mdl);
		// g.vr_sgib_tooth = TRUE;
		Ent (g_).set (&qfields::vr_sgib_tooth, G->TRUE_);
		// s = max(0.2, cvar_hget(cvarh_vr_teeth_size)) * 0.01 * VRMetersToUnits();
		t0 = qbi::max_ (0.200000003f, qbi::cvar_hget (G->cvarh_vr_teeth_size)) * 0.00999999978f;
		s = t0 * qc::VRMetersToUnits ();
		// else if(xBrain)
	}
	else if (xBrain != 0.0f)
	{
		// float k = floor(random() * 3);
		k = qbi::floor (qbi::random () * 3.0f);
		// setmodel(g, k < 1 ? "progs/gib_brain1.mdl" : (k < 2 ? "progs/gib_brain2.mdl" : "progs/gib_brain3.mdl"));
		if (k < 1.0f)
		{
			ternary = qstr::progs_gib_brain1_mdl.id ();
		}
		else
		{
			if (k < 2.0f)
			{
				ternary_77514 = qstr::progs_gib_brain2_mdl.id ();
			}
			else
			{
				ternary_77514 = qstr::progs_gib_brain3_mdl.id ();
			}
			ternary = ternary_77514;
		}
		bi::setmodel (Ent (g_), Str (ternary));
		// g.skin = random() < 0.5 ? 0 : 1; // pinkish, greyish
		t0 = qbi::random () < 0.5f;
		if (QI (t0))
		{
			ternary_77515 = 0.0f;
		}
		else
		{
			ternary_77515 = 1.0f;
		}
		Ent (g_).set (&qfields::skin, ternary_77515);
		// g.vr_sgib_brain = TRUE;
		Ent (g_).set (&qfields::vr_sgib_brain, G->TRUE_);
		// s = s * max(0.05, cvar_hget(cvarh_vr_smallgibs_brains_size));
		s = s * qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_smallgibs_brains_size));
		// else
		// setmodel(g, random() < 0.5 ? "progs/gib1.mdl" : "progs/gib3.mdl"); // the smaller two
	}
	else
	{
		t0 = qbi::random () < 0.5f;
		if (QI (t0))
		{
			ternary_77516 = qstr::progs_gib1_mdl.id ();
		}
		else
		{
			ternary_77516 = qstr::progs_gib3_mdl.id ();
		}
		bi::setmodel (Ent (g_), Str (ternary_77516));
		// vector lo = modelbounds(g, 0);
	}
	lo = bi::modelbounds (Ent (g_), 0.0f);
	// vector hi = modelbounds(g, 1);
	hi = bi::modelbounds (Ent (g_), 1.0f);
	// vector d = hi - lo;
	d = hi - lo;
	// s = s / max(xBrain == 2 ? 0.1 : 1, max(d_x, max(d_y, d_z))); // (a tooth's model is a unit long)
	if (xBrain == 2.0f)
	{
		ternary_77526 = 0.100000001f;
	}
	else
	{
		ternary_77526 = 1.0f;
	}
	s = s / qbi::max_ (ternary_77526, qbi::max_ (d.x, qbi::max_ (d.y, d.z)));
	// g.model_scale = '1 1 1' * (s - 1);
	v0 = glm::vec3 (1.0f, 1.0f, 1.0f) * (s - 1.0f);
	Ent (g_).set (&qfields::model_scale, v0);
	// setorigin(g, org);
	bi::setorigin (Ent (g_), org);
	// g.velocity = vel;
	Ent (g_).set (&qfields::velocity, vel);
	// g.movetype = MOVETYPE_BOUNCE;
	Ent (g_).set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
	// g.solid = SOLID_NOT;
	Ent (g_).set (&qfields::solid, 0.0f);
	// g.angles = '1 0 0' * (random() * 360) + '0 1 0' * (random() * 360) + '0 0 1' * (random() * 360);
	t0 = qbi::random () * 360.0f;
	v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * t0;
	t0 = qbi::random () * 360.0f;
	v0 = v0 + (glm::vec3 (0.0f, 1.0f, 0.0f) * t0);
	t0 = qbi::random () * 360.0f;
	v0 = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * t0);
	Ent (g_).set (&qfields::angles, v0);
	// g.avelocity = '1 0 0' * (crandom() * 600) + '0 1 0' * (crandom() * 600) + '0 0 1' * (crandom() * 600);
	t0 = qc::crandom () * 600.0f;
	v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * t0;
	t0 = qc::crandom () * 600.0f;
	v0 = v0 + (glm::vec3 (0.0f, 1.0f, 0.0f) * t0);
	t0 = qc::crandom () * 600.0f;
	v0 = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * t0);
	Ent (g_).set (&qfields::avelocity, v0);
	// g.ltime = time;
	Ent (g_).set (&qfields::ltime, G->time);
	// g.flags = 0;
	Ent (g_).set (&qfields::flags, 0.0f);
	// g.vr_sgib = time;
	Ent (g_).set (&qfields::vr_sgib, G->time);
	// g.vr_prop_mass = max(0.05, cvar_hget(xBrain ? cvarh_vr_smallgibs_brains_mass : cvarh_vr_smallgibs_mass));
	if (xBrain != 0.0f)
	{
		ternary_77527 = G->cvarh_vr_smallgibs_brains_mass;
	}
	else
	{
		ternary_77527 = G->cvarh_vr_smallgibs_mass;
	}
	F (OFS_RETURN) = qbi::cvar_hget (ternary_77527);
	F (OFS_RETURN) = qbi::max_ (0.0500000007f, F (OFS_RETURN));
	Ent (g_).set (&qfields::vr_prop_mass, F (OFS_RETURN));
	// if(xBrain == 2)
	if (xBrain == 2.0f)
	{
		// g.vr_prop_mass = max(0.005, cvar_hget(cvarh_vr_teeth_mass));
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_teeth_mass);
		F (OFS_RETURN) = qbi::max_ (0.00499999989f, F (OFS_RETURN));
		Ent (g_).set (&qfields::vr_prop_mass, F (OFS_RETURN));
	}
	// VR_MakeGibGrabbable(g); // (vr_grab_gibs: else a bouncing thing that only fades)
	qc::VR_MakeGibGrabbable (Ent (g_));
	// setsize(g, lo * s, hi * s);
	bi::setsize (Ent (g_), lo * s, hi * s);
	// if(g.vr_gib && xBrain == 2)
	t0 = E (g_)->vr_gib;
	if (t0 && (xBrain == 2.0f))
	{
		// g.touch = VR_Tooth_Touch; // (no squish, no blood, never sticks to a wall)
		Ent (g_).set (&qfields::touch, G->VR_Tooth_Touch);
		// else if(g.vr_gib)
	}
	else if (E (g_)->vr_gib != 0.0f)
	{
		// g.touch = VR_SmallGib_Touch;
		Ent (g_).set (&qfields::touch, G->VR_SmallGib_Touch);
		// if(cvar_hget(cvarh_vr_smallgibs_destroy))
		t0 = qbi::cvar_hget (G->cvarh_vr_smallgibs_destroy) != 0.0f;
		if (QI (t0))
		{
			// VR_Gib_MakeDestroyable(g, 0.3);
			qc::VR_Gib_MakeDestroyable (Ent (g_), 0.300000012f);
		}
		// VR_Gore_WatchFling(g); // it may stick to a ceiling or a wall (vr_gore_stick)
		qc::VR_Gore_WatchFling (Ent (g_));
	}
	// float grace = max(0, cvar_hget(cvarh_vr_smallgibs_grace));
	grace = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_smallgibs_grace));
	// g.vr_sgib_grace = grace > 0 ? time + grace : 0;
	if (grace > 0.0f)
	{
		ternary_77529 = G->time + grace;
	}
	else
	{
		ternary_77529 = 0.0f;
	}
	Ent (g_).set (&qfields::vr_sgib_grace, ternary_77529);
	// g.owner = grace > 0 ? from : world;
	if (grace > 0.0f)
	{
		ternary_77530 = from.ofs ();
	}
	else
	{
		ternary_77530 = G->world.ofs ();
	}
	Ent (g_).set (&qfields::owner, Ent (ternary_77530));
	// if(!g.vr_sgib_grace)
	if (!QI (E (g_)->vr_sgib_grace))
	{
		// VR_SmallGib_Rigid(g);
		qc::VR_SmallGib_Rigid (Ent (g_));
	}
	// g.vr_sgib_born = time;
	Ent (g_).set (&qfields::vr_sgib_born, G->time);
	// g.think = VR_SmallGib_Think;
	Ent (g_).set (&qfields::think, G->VR_SmallGib_Think);
	// g.nextthink = time + max(0.01, min(grace, 0.5));
	F (OFS_RETURN) = qbi::min_ (grace, 0.5f);
	F (OFS_RETURN) = qbi::max_ (0.00999999978f, F (OFS_RETURN));
	Ent (g_).set (&qfields::nextthink, G->time + F (OFS_RETURN));
	// vr_sgib_serial++;
	G->vr_sgib_serial = G->vr_sgib_serial + 1.0f;
	// vr_sgib_made++;
	G->vr_sgib_made = G->vr_sgib_made + 1.0f;
	// vr_sgib_brains_made = vr_sgib_brains_made + (xBrain == 1 ? 1 : 0);
	if (xBrain == 1.0f)
	{
		ternary_77531 = 1.0f;
	}
	else
	{
		ternary_77531 = 0.0f;
	}
	G->vr_sgib_brains_made = G->vr_sgib_brains_made + ternary_77531;
	// vr_sgib_live++;
	G->vr_sgib_live = G->vr_sgib_live + 1.0f;
	// g.vr_sgib_id = vr_sgib_serial;
	Ent (g_).set (&qfields::vr_sgib_id, G->vr_sgib_serial);
	// vr_sgib_ring[slot] = g;
	qc::ArraySet_vr_sgib_ring (slot, g_);
	// vr_sgib_ringid[slot] = vr_sgib_serial;
	qc::ArraySet_vr_sgib_ringid (slot, G->vr_sgib_serial);
	// return g;
	return Ent (g_);
}

// vr_smallgibs.qc:433
Ent VR_SmallGib_Spawn (glm::vec3 org, glm::vec3 vel, Ent from)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Spawn);
	// return VR_SmallGib_SpawnAs(org, vel, from, FALSE);
	return qc::VR_SmallGib_SpawnAs (org, vel, from, G->cVR_OffHand);
}

// vr_smallgibs.qc:439
void VR_SmallGib_Tag (Ent g_, float xSit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Tag);
	float ternary, t0, t2;
	glm::vec3 v;
	// if(g == world)
	if (g_ == G->world)
	{
		// return;
		return;
	}
	// g.vr_sgib_sit = xSit;
	g_.set (&qfields::vr_sgib_sit, xSit);
	// g.vr_sgib_org = g.origin;
	g_.set (&qfields::vr_sgib_org, E (g_)->origin);
	// if(cvar_hget(cvarh_vr_smallgibs_trace))
	t0 = qbi::cvar_hget (G->cvarh_vr_smallgibs_trace) != 0.0f;
	if (QI (t0))
	{
		// g.origin, xSit, vlen(g.velocity), g.velocity, g.vr_sgib_grace ? g.vr_sgib_grace - time : 0, g.vr_rigid));
		t2 = qbi::vlen (E (g_)->velocity);
		if (E (g_)->vr_sgib_grace != 0.0f)
		{
			ternary = E (g_)->vr_sgib_grace - G->time;
		}
		else
		{
			ternary = 0.0f;
		}
		bi::bprint (bi::sprintf (qstr::sgibtrace_g_made_at_v_situation,
		                         E (g_)->vr_sgib_id,
		                         E (g_)->origin,
		                         xSit,
		                         t2,
		                         E (g_)->velocity,
		                         ternary,
		                         E (g_)->vr_rigid));
	}
	// vector v = g.velocity;
	v = E (g_)->velocity;
	// vr_sgib_st_n[xSit] = vr_sgib_st_n[xSit] + 1;
	t0 = (qc::ArrayGet_vr_sgib_st_n (xSit), F (OFS_RETURN)) + 1.0f;
	qc::ArraySet_vr_sgib_st_n (xSit, t0);
	// vr_sgib_st_v[xSit] = vr_sgib_st_v[xSit] + v_z;
	t0 = (qc::ArrayGet_vr_sgib_st_v (xSit), F (OFS_RETURN)) + v.z;
	qc::ArraySet_vr_sgib_st_v (xSit, t0);
	// v_z = 0;
	v.z = 0.0f;
	// vr_sgib_st_h[xSit] = vr_sgib_st_h[xSit] + vlen(v);
	qc::ArrayGet_vr_sgib_st_h (xSit);
	t0 = F (OFS_RETURN);
	t0 = t0 + qbi::vlen (v);
	qc::ArraySet_vr_sgib_st_h (xSit, t0);
	// };
}

// vr_smallgibs.qc:460
void VR_SmallGib_Think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Think);
	float life, t0, t1;
	// if(self.vr_sgib_grace && time >= self.vr_sgib_grace)
	t0 = self->vr_sgib_grace;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = G->time >= self->vr_sgib_grace;
	}
	if (t0 && t1)
	{
		// self.vr_sgib_grace = 0;
		self.set (&qfields::vr_sgib_grace, 0.0f);
		// if(self.owner != self.carry_player && self.owner != self.carry_letgo)
		t1 = self->carry_player.bits ();
		if (self->owner.ofs () != QI (t1) && self->owner != self->carry_letgo)
		{
			// self.owner = world;
			self.set (&qfields::owner, G->world);
		}
		// VR_SmallGib_Rigid(self);
		qc::VR_SmallGib_Rigid (self);
	}
	// if(self.carry_player != world)
	if (self->carry_player != G->world)
	{
		// self.vr_sgib_born = time;
		self.set (&qfields::vr_sgib_born, G->time);
		// self.vr_sgib_air = TRUE;
		self.set (&qfields::vr_sgib_air, G->TRUE_);
		// else if(self.vr_sgib_air)
	}
	else if (self->vr_sgib_air != 0.0f)
	{
		// if(self.flags & FL_ONGROUND)
		if ((float)((int)self->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// self.vr_sgib_air = FALSE;
			self.set (&qfields::vr_sgib_air, 0.0f);
			// else
			// self.vr_sgib_born = time;
		}
		else
		{
			self.set (&qfields::vr_sgib_born, G->time);
			// float life = cvar_hget(cvarh_vr_smallgibs_time);
		}
	}
	life = qbi::cvar_hget (G->cvarh_vr_smallgibs_time);
	// if(self.carry_player != world || life <= 0 || time < self.vr_sgib_born + life)
	t1 = life <= 0.0f;
	if (((self->carry_player != G->world) || t1) || G->time < (self->vr_sgib_born + life))
	{
		// self.alpha = 0;
		self.set (&qfields::alpha, 0.0f);
		// self.nextthink = time + 0.25;
		self.set (&qfields::nextthink, G->time + 0.25f);
		// return;
		return;
	}
	// if(!self.alpha)
	if (!QI (self->alpha))
	{
		// self.alpha = 1;
		self.set (&qfields::alpha, 1.0f);
	}
	// self.alpha = self.alpha - 0.05;
	self.set (&qfields::alpha, self->alpha - 0.0500000007f);
	// if(self.alpha <= 0.05)
	if (self->alpha <= 0.0500000007f)
	{
		// dprint(sprintf("smallgib: #%d faded away\n", self.vr_sgib_id));
		bi::dprint (bi::sprintf (qstr::smallgib_d_faded_away_nl, self->vr_sgib_id));
		// VR_SmallGib_Remove(self);
		qc::VR_SmallGib_Remove (self);
		// return;
		return;
	}
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// vr_smallgibs.qc:515
float VR_SmallGib_Bleeds (Ent targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Bleeds);
	float t1 = F (80424); // (read before written on a path: the VM's slot)
	float t0;
	// if(!VR_Hit_TargetBleeds(targ))
	t0 = qc::VR_Hit_TargetBleeds (targ);
	if (!QI (t0))
	{
		// return FALSE; // (the one target rule: a gib, no model, a statue, the clean dummy, not a monster nor a player)
		return 0.0f;
	}
	// return !(targ.flags & FL_CLIENT) || cvar_hget(cvarh_vr_smallgibs_player) != 0;
	t0 = !(float)((int)E (targ)->flags & (int)G->FL_CLIENT_);
	if (!QI (t0))
	{
		t1 = qbi::cvar_hget (G->cvarh_vr_smallgibs_player) != 0.0f;
	}
	return t0 || t1;
}

// (qcidiom2) The monsters' small-gib multipliers by th_die (the death function names the kind), a table instead of the
// 19-compare chain: the first row whose death function e has; its cvar handles, the brains' and the rest.
struct VR_SmallGibRow
{
	game::Fn QG_VIEW::* die;
	float QG_VIEW::*mult, QG_VIEW::*brains;
};
static constexpr VR_SmallGibRow vr_smallgib_rows[] = {
    // clang-format off
	{&QG_VIEW::army_die, &QG_VIEW::cvarh_vr_smallgibs_mult_grunt, &QG_VIEW::cvarh_vr_smallgibs_brains_mult_grunt},
	{&QG_VIEW::enf_die, &QG_VIEW::cvarh_vr_smallgibs_mult_enforcer, &QG_VIEW::cvarh_vr_smallgibs_brains_mult_enforcer},
	{&QG_VIEW::dog_die, &QG_VIEW::cvarh_vr_smallgibs_mult_dog, &QG_VIEW::cvarh_vr_smallgibs_brains_mult_dog},
	{&QG_VIEW::demon_die, &QG_VIEW::cvarh_vr_smallgibs_mult_fiend, &QG_VIEW::cvarh_vr_smallgibs_brains_mult_fiend},
	{&QG_VIEW::ogre_die, &QG_VIEW::cvarh_vr_smallgibs_mult_ogre, &QG_VIEW::cvarh_vr_smallgibs_brains_mult_ogre},
	{&QG_VIEW::knight_die, &QG_VIEW::cvarh_vr_smallgibs_mult_knight, &QG_VIEW::cvarh_vr_smallgibs_brains_mult_knight},
	{&QG_VIEW::hknight_die, &QG_VIEW::cvarh_vr_smallgibs_mult_hellknight, &QG_VIEW::cvarh_vr_smallgibs_brains_mult_hellknight},
	{&QG_VIEW::rknight_die, &QG_VIEW::cvarh_vr_smallgibs_mult_hellknight, &QG_VIEW::cvarh_vr_smallgibs_brains_mult_hellknight}, // (MG3's ranged knight)
	{&QG_VIEW::shalrath_die, &QG_VIEW::cvarh_vr_smallgibs_mult_vore, &QG_VIEW::cvarh_vr_smallgibs_brains_mult_vore},
	{&QG_VIEW::sham_die, &QG_VIEW::cvarh_vr_smallgibs_mult_shambler, &QG_VIEW::cvarh_vr_smallgibs_brains_mult_shambler},
	{&QG_VIEW::supsham_die, &QG_VIEW::cvarh_vr_smallgibs_mult_shambler, &QG_VIEW::cvarh_vr_smallgibs_brains_mult_shambler},
	{&QG_VIEW::wiz_die, &QG_VIEW::cvarh_vr_smallgibs_mult_scrag, &QG_VIEW::cvarh_vr_smallgibs_brains_mult_scrag},
	{&QG_VIEW::fish_die, &QG_VIEW::cvarh_vr_smallgibs_mult_fish, &QG_VIEW::cvarh_vr_smallgibs_brains_mult_fish},
	{&QG_VIEW::f_death1, &QG_VIEW::cvarh_vr_smallgibs_mult_fish, &QG_VIEW::cvarh_vr_smallgibs_brains_mult_fish},
	{&QG_VIEW::gremlin_die, &QG_VIEW::cvarh_vr_smallgibs_mult_gremlin, &QG_VIEW::cvarh_vr_smallgibs_brains_mult_gremlin},
	{&QG_VIEW::scourge_die, &QG_VIEW::cvarh_vr_smallgibs_mult_scourge, &QG_VIEW::cvarh_vr_smallgibs_brains_mult_scourge},
	{&QG_VIEW::eel_death, &QG_VIEW::cvarh_vr_smallgibs_mult_eel, &QG_VIEW::cvarh_vr_smallgibs_brains_mult_eel},
    // clang-format on
    // a zombie or a mummy beheaded (vr_decap.qc): as VR_Corpse_Parts reads them (the mummy's row by its classname, below)
    {&QG_VIEW::VR_Decap_ZombieDie, &QG_VIEW::cvarh_vr_smallgibs_mult_zombie, &QG_VIEW::cvarh_vr_smallgibs_brains_mult_zombie},
    {&QG_VIEW::zombie_die, &QG_VIEW::cvarh_vr_smallgibs_mult_zombie, &QG_VIEW::cvarh_vr_smallgibs_brains_mult_zombie},
    {&QG_VIEW::mummy_die, &QG_VIEW::cvarh_vr_smallgibs_mult_mummy, &QG_VIEW::cvarh_vr_smallgibs_brains_mult_mummy},
};
static constexpr VR_SmallGibRow vr_smallgib_mummy =
    {&QG_VIEW::mummy_die, &QG_VIEW::cvarh_vr_smallgibs_mult_mummy, &QG_VIEW::cvarh_vr_smallgibs_brains_mult_mummy};

// vr_smallgibs.qc:528
float VR_SmallGib_Mult (Ent e, float xBrains)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Mult);
	// if(e == world) return 1;
	if (e == G->world)
		return 1.0f;
	// if(e.vr_sgib_multset) return max(0, xBrains ? e.vr_sgib_brains_mult : e.vr_sgib_mult);
	if (E (e)->vr_sgib_multset != 0.0f)
		return qbi::max_ (0.0f, xBrains != 0.0f ? E (e)->vr_sgib_brains_mult : E (e)->vr_sgib_mult);
	const game::Fn die = E (e)->th_die;
	for (const VR_SmallGibRow& row : vr_smallgib_rows)
	{
		if (die != G->*row.die)
			continue;
		const bool mummy = row.die == &QG_VIEW::VR_Decap_ZombieDie && QCPP_SEQ (E (e)->classname, qstr::monster_mummy);
		const VR_SmallGibRow& pick = mummy ? vr_smallgib_mummy : row;
		// return max(0, cvar_hget(h));
		return qbi::max_ (0.0f, qbi::cvar_hget (G->*(xBrains != 0.0f ? pick.brains : pick.mult)));
	}
	// (no known kind) return 1;
	return 1.0f;
}

// vr_smallgibs.qc:576
float VR_SmallGib_Times (float n, float mult)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Times);
	// if(n <= 0 || mult <= 0)
	if ((n <= 0.0f) || (mult <= 0.0f))
	{
		// return 0;
		return 0.0f;
	}
	// if(mult != 1) n = max(1, floor(n * mult + 0.5));
	if (mult != 1.0f)
	{
		n = qbi::max_ (1.0f, qbi::floor ((n * mult) + 0.5f));
	}
	// (qcidiom1) then the platform's share, vr_smallgibs_count_mult (the Standalone preset's 0.6: his call, questspikes2):
	// n times it, its fraction a chance (0.6 of one: one 60% of the hits, none the rest), so the gibs made average 0.6x of
	// the usual (a hit's one or two rounded to at least one would leave them nearly all); 1: as before, no random drawn.
	const float platform = qvr::vr_smallgibs_count_mult.value;
	if (platform != 1.0f)
	{
		n = qbi::floor ((n * qbi::max_ (0.0f, platform)) + qbi::random ());
	}
	return n;
}

// vr_smallgibs.qc:592
void VR_SmallGib_CarryMults (Ent xFrom, Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_CarryMults);
	float t0;
	// if(xFrom == world || xFrom == g || g.vr_sgib_multset)
	t0 = (xFrom == G->world) || (xFrom == g_);
	if (t0 || E (g_)->vr_sgib_multset)
	{
		// return;
		return;
	}
	// g.vr_sgib_mult = VR_SmallGib_Mult(xFrom, FALSE);
	g_.set (&qfields::vr_sgib_mult, qc::VR_SmallGib_Mult (xFrom, G->cVR_OffHand));
	// g.vr_sgib_brains_mult = VR_SmallGib_Mult(xFrom, TRUE);
	g_.set (&qfields::vr_sgib_brains_mult, qc::VR_SmallGib_Mult (xFrom, G->TRUE_));
	// g.vr_sgib_multset = TRUE;
	g_.set (&qfields::vr_sgib_multset, G->TRUE_);
	// };
}

// vr_smallgibs.qc:618
float VR_SmallGib_Kind (Ent inflictor, Ent attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Kind);
	float t10 = F (80487); // (read before written on a path: the VM's slot)
	float k, ternary, w, i, ternary_77506, t0, t1, t4, t9;
	int c;
	// float k = hit_kind;
	k = G->hit_kind;
	// if(vr_sgib_flushing)
	if (G->vr_sgib_flushing != 0.0f)
	{
		// return QVR_SGIB_SHOTS; // a shotgun blast's (a player's or a grunt's)
		return G->TRUE_;
	}
	// if(k == QVR_HITKIND_SPLASH)
	if (k == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// return VR_Hit_Discharge(inflictor, attacker) ? QVR_SGIB_OTHER : QVR_SGIB_EXPLOSIONS; // (the discharge: lightning)
		t0 = qc::VR_Hit_Discharge (inflictor, attacker) != 0.0f;
		if (QI (t0))
		{
			ternary = G->AID_PLASMA_;
			return ternary;
		}
		ternary = G->QVR_HS_RIGHT_HIP_HOLSTER_;
		return ternary;
	}
	// if(k == QVR_HITKIND_BLEED)
	if (k == G->AID_PLASMA_)
	{
		// return QVR_SGIB_BLADES; // a stuck blade's bleeding (his call 2026-11-01)
		return G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	// if(k == QVR_HITKIND_MELEE && hit_hand >= 0 && (attacker.flags & FL_CLIENT))
	t1 = G->hit_hand >= 0.0f;
	t0 = (k == G->TRUE_) && t1;
	if (QI (t0))
	{
		t1 = (float)((int)E (attacker)->flags & (int)G->FL_CLIENT_);
	}
	if (t0 && t1)
	{
		// float w = VRGetEntWeapon(attacker, hit_hand);
		w = (E (attacker)->weapon * (G->hit_hand != G->cVR_OffHand)) +
		    (E (attacker)->weapon2 * (G->hit_hand == G->cVR_OffHand));
		// if(w == WID_CHAINSAW)
		if (w == 14.0f)
		{
			// return QVR_SGIB_SAW;
			return G->FL_CLIENT_;
		}
		// if(vr_melee_blunt)
		if (G->vr_melee_blunt != 0.0f)
		{
			// return QVR_SGIB_BLUNT; // a pommel, a hilt, a butt (client.qc: the blow's part)
			return G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		}
		// if(w == WID_AXE || w == WID_SWORD || w == WID_SUPERAXE)
		t4 = (w == 2.0f) || (w == 13.0f);
		t9 = w == 18.0f;
		if (t4 || t9)
		{
			// return QVR_SGIB_BLADES;
			return G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		}
		// if(w == WID_FIST && VR_Carry_Held(attacker, hit_hand) != world)
		t4 = w == 0.0f;
		if (QI (t4))
		{
			I (OFS_RETURN) = qc::VR_Carry_Held (attacker, G->hit_hand).ofs ();
			t9 = I (OFS_RETURN) != G->world.ofs ();
		}
		if (t4 && t9)
		{
			// return QVR_SGIB_PROPS; // a rock, a brick, a gib in the fist
			return G->AID_LAVA_NAILS_;
		}
		// return QVR_SGIB_BLUNT; // a punch, a gun or the crowbar swung, Mjolnir
		return G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	// if(k == QVR_HITKIND_MELEE || k == QVR_HITKIND_HEADBUTT || k == QVR_HITKIND_BASH || k == QVR_HITKIND_SHOVE)
	t4 = (k == G->TRUE_) || (k == G->VR_ATT_DAGGER_);
	t4 = t4 || (k == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	t9 = k == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	if (t4 || t9)
	{
		// return QVR_SGIB_BLUNT;
		return G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	// if(VR_Hit_Hitscan()) // (a projectile's hit: its inflictor's kind, below)
	t4 = qc::VR_Hit_Hitscan () != 0.0f;
	if (QI (t4))
	{
		// if(hit_weapon != "" ||
		t4 = QCPP_SNE (G->hit_weapon, qstr::empty);
		if (!QI (t4))
		{
			// (hit_hand >= 0 && (attacker.flags & FL_CLIENT) && VRGetEntWeapon(attacker, hit_hand) == WID_LIGHTNING))
			t9 = G->hit_hand >= 0.0f && (float)((int)E (attacker)->flags & (int)G->FL_CLIENT_);
			if (QI (t9))
			{
				t10 = ((E (attacker)->weapon * (G->hit_hand != G->cVR_OffHand)) +
				       (E (attacker)->weapon2 * (G->hit_hand == G->cVR_OffHand))) == 11.0f;
			}
			t9 = t9 && t10;
		}
		if (t4 || t9)
		{
			// return QVR_SGIB_OTHER; // lightning
			return G->AID_PLASMA_;
		}
		// return QVR_SGIB_SHOTS;
		return G->TRUE_;
	}
	// if(inflictor.classname == "buzzsaw")
	if (QCPP_SEQ (E (inflictor)->classname, qstr::buzzsaw))
	{
		// return QVR_SGIB_SAW; // Rogue's buzzsaw trap (its own inflictor and attacker): a saw (rogue_buzzsaw.qc)
		return G->FL_CLIENT_;
	}
	// if(inflictor == world || inflictor == attacker)
	t9 = inflictor == attacker;
	if ((inflictor == G->world) || t9)
	{
		// return QVR_SGIB_OTHER; // a monster's own blow, a kick, a stuck axe's bleeding
		return G->AID_PLASMA_;
	}
	// string c = inflictor.classname;
	c = E (inflictor)->classname.id ();
	// for(float i = 0; i < VR_SGIB_INFLICTORS_N; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 13.0f))
			break;
		// if(c == VR_SGIB_INFLICTORS[i]) { return VR_SGIB_INFLICTOR_KINDS[i]; }
		t4 = QCPP_SEQ (c, (qc::ArrayGet_VR_SGIB_INFLICTORS (i), I (OFS_RETURN)));
		if (QI (t4))
		{
			return (qc::ArrayGet_VR_SGIB_INFLICTOR_KINDS (i), F (OFS_RETURN));
		}
		// }
		i = i + 1.0f;
	}
	// if(c == "thrown_weapon")
	if (QCPP_SEQ (c, qstr::thrown_weapon))
	{
		// return (inflictor.weapon == WID_AXE || inflictor.weapon == WID_SWORD || inflictor.weapon == WID_CHAINSAW ||
		t4 = E (inflictor)->weapon == 2.0f;
		if (!QI (t4))
		{
			t9 = E (inflictor)->weapon == 13.0f;
		}
		t4 = t4 || t9;
		if (!QI (t4))
		{
			t9 = E (inflictor)->weapon == 14.0f;
		}
		t4 = t4 || t9;
		if (!QI (t4))
		{
			// inflictor.weapon == WID_SUPERAXE) ?
			t9 = E (inflictor)->weapon == 18.0f;
		}
		if (t4 || t9)
		{
			// QVR_SGIB_BLADES : QVR_SGIB_PROPS;
			ternary_77506 = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
			return ternary_77506;
		}
		ternary_77506 = G->AID_LAVA_NAILS_;
		return ternary_77506;
	}
	// if(inflictor.vr_gib || (inflictor.carry_use && !inflictor.vr_grenade) || inflictor.vr_deflect_time > 0)
	t4 = E (inflictor)->vr_gib;
	t9 = t4 != 0.0f;
	if (!QI (t9))
	{
		t9 = E (inflictor)->carry_use.bits ();
		if (QI (t9))
		{
			t10 = !E (inflictor)->vr_grenade;
		}
		t9 = t9 && t10;
	}
	if ((t4 || t9) || E (inflictor)->vr_deflect_time > 0.0f)
	{
		// return QVR_SGIB_PROPS; // thrown or flung things, a projectile batted back
		return G->AID_LAVA_NAILS_;
	}
	// return QVR_SGIB_OTHER;
	return G->AID_PLASMA_;
}

// vr_smallgibs.qc:699
Str VR_SmallGib_KindName (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_KindName);
	// if(xKind < QVR_SGIB_SHOTS || xKind > QVR_SGIB_SAW) { return "other"; }
	if ((xKind < G->TRUE_) || (xKind > G->FL_CLIENT_))
	{
		return qstr::other;
	}
	// return VR_SGIB_NAMES[xKind];
	return Str ((qc::ArrayGet_VR_SGIB_NAMES (xKind), I (OFS_RETURN)));
}

// vr_smallgibs.qc:705
float VR_SmallGib_KindMult (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_KindMult);
	float h;
	// float h = cvarh_vr_smallgibs_other;
	h = G->cvarh_vr_smallgibs_other;
	// if(xKind == QVR_SGIB_SHOTS) { h = cvarh_vr_smallgibs_shots; }
	if (xKind == G->TRUE_)
	{
		h = G->cvarh_vr_smallgibs_shots;
		// else if(xKind == QVR_SGIB_NAILS) { h = cvarh_vr_smallgibs_nails; }
	}
	else if (xKind == G->VR_ATT_DAGGER_)
	{
		h = G->cvarh_vr_smallgibs_nails;
		// else if(xKind == QVR_SGIB_BLADES) { h = cvarh_vr_smallgibs_blades; }
	}
	else if (xKind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		h = G->cvarh_vr_smallgibs_blades;
		// else if(xKind == QVR_SGIB_BLUNT) { h = cvarh_vr_smallgibs_blunt; }
	}
	else if (xKind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		h = G->cvarh_vr_smallgibs_blunt;
		// else if(xKind == QVR_SGIB_PROPS) { h = cvarh_vr_smallgibs_props; }
	}
	else if (xKind == G->AID_LAVA_NAILS_)
	{
		h = G->cvarh_vr_smallgibs_props;
		// else if(xKind == QVR_SGIB_EXPLOSIONS) { h = cvarh_vr_smallgibs_explosions; }
	}
	else if (xKind == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		h = G->cvarh_vr_smallgibs_explosions;
	}
	// return max(0, cvar_hget(h));
	return qbi::max_ (0.0f, qbi::cvar_hget (h));
}

// vr_smallgibs.qc:722
float VR_Corpse_DamageKind (Ent inflictor, Ent attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Corpse_DamageKind);
	float t5 = F (80490); // (read before written on a path: the VM's slot)
	float k, s, t0, t1;
	// float k = hit_kind;
	k = G->hit_kind;
	// if(k == QVR_HITKIND_HEADBUTT || k == QVR_HITKIND_BASH || k == QVR_HITKIND_SHOVE)
	t0 = (k == G->VR_ATT_DAGGER_) || (k == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	if (t0 || (k == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))
	{
		// return QVR_CDMG_BASH;
		return G->IID_WETSUIT_;
	}
	// if(k == QVR_HITKIND_BLEED)
	if (k == G->AID_PLASMA_)
	{
		// return QVR_CDMG_BLADES; // a thrown axe stuck in it
		return G->AID_PLASMA_;
	}
	// if(k == QVR_HITKIND_SPLASH && inflictor == attacker && (attacker.flags & FL_CLIENT))
	t1 = inflictor == attacker;
	t0 = (k == G->QVR_HS_RIGHT_HIP_HOLSTER_) && t1;
	if (QI (t0))
	{
		t1 = (float)((int)E (attacker)->flags & (int)G->FL_CLIENT_);
	}
	if (t0 && t1)
	{
		// return QVR_CDMG_LIGHTNING; // the lightning gun's discharge under water
		return G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	// if(inflictor.classname == "vr_burn") (sysdmg: a pure burn by its flags: a burn's ticks, AD's flame)
	{
		const int df = qc::VR_Hit_InflictorFlags (inflictor);
		t0 = (df & dmgf::fire) != 0 && (df & dmgf::noImpulse) != 0;
	}
	if (QI (t0))
	{
		// return QVR_CDMG_FIRE; // (vr_burning.qc)
		return G->MOVETYPE_BOUNCE_;
	}
	// float s = VR_SmallGib_Kind(inflictor, attacker);
	s = qc::VR_SmallGib_Kind (inflictor, attacker);
	// if(s != QVR_SGIB_BLUNT && s != QVR_SGIB_OTHER) { return VR_SGIB_CDMG[s]; }
	if ((s != G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) && (s != G->AID_PLASMA_))
	{
		return (qc::ArrayGet_VR_SGIB_CDMG (s), F (OFS_RETURN));
	}
	// if(s == QVR_SGIB_BLUNT)
	if (s == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// if(k == QVR_HITKIND_MELEE && hit_hand >= 0 && (attacker.flags & FL_CLIENT) && !vr_melee_blunt &&
		t1 = G->hit_hand >= 0.0f;
		t0 = ((k == G->TRUE_) && t1) && (float)((int)E (attacker)->flags & (int)G->FL_CLIENT_);
		t0 = t0 && (!G->vr_melee_blunt);
		if (QI (t0))
		{
			// VRGetEntWeapon(attacker, hit_hand) == WID_FIST && VR_Carry_Held(attacker, hit_hand) == world)
			t5 = ((E (attacker)->weapon * (G->hit_hand != G->cVR_OffHand)) +
			      (E (attacker)->weapon2 * (G->hit_hand == G->cVR_OffHand))) == 0.0f;
		}
		t0 = t0 && t5;
		if (QI (t0))
		{
			I (OFS_RETURN) = qc::VR_Carry_Held (attacker, G->hit_hand).ofs ();
			t5 = I (OFS_RETURN) == G->world.ofs ();
		}
		if (t0 && t5)
		{
			// return QVR_CDMG_FISTS;
			return G->QVR_HS_RIGHT_HIP_HOLSTER_;
		}
		// return QVR_CDMG_BLUNT;
		return G->AID_LAVA_NAILS_;
	}
	// if(VR_Hit_Hitscan())
	t0 = qc::VR_Hit_Hitscan () != 0.0f;
	if (QI (t0))
	{
		// return QVR_CDMG_LIGHTNING; // (VR_SmallGib_Kind: a hitscan's "other" is lightning: the gun's, Mjolnir's)
		return G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	// return QVR_CDMG_OTHER;
	return 0.0f;
}

// vr_smallgibs.qc:760
Str VR_Corpse_DamageKindName (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Corpse_DamageKindName);
	// if(xKind == QVR_CDMG_SHOTS) { return "shots"; }
	if (xKind == G->TRUE_)
	{
		return qstr::shots;
	}
	// if(xKind == QVR_CDMG_NAILS) { return "nails"; }
	if (xKind == G->VR_ATT_DAGGER_)
	{
		return qstr::nails;
	}
	// if(xKind == QVR_CDMG_EXPLOSIONS) { return "explosions"; }
	if (xKind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return qstr::explosions;
	}
	// if(xKind == QVR_CDMG_LIGHTNING) { return "lightning"; }
	if (xKind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return qstr::lightning;
	}
	// if(xKind == QVR_CDMG_BLUNT) { return "blunt"; }
	if (xKind == G->AID_LAVA_NAILS_)
	{
		return qstr::blunt;
	}
	// if(xKind == QVR_CDMG_FISTS) { return "fists"; }
	if (xKind == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		return qstr::fists;
	}
	// if(xKind == QVR_CDMG_BLADES) { return "blades"; }
	if (xKind == G->AID_PLASMA_)
	{
		return qstr::blades;
	}
	// if(xKind == QVR_CDMG_CHAINSAW) { return "chainsaw"; }
	if (xKind == G->FL_CLIENT_)
	{
		return qstr::chainsaw;
	}
	// if(xKind == QVR_CDMG_PROPS) { return "props"; }
	if (xKind == G->QVR_HS_RIGHT_UPPER_HOLSTER_)
	{
		return qstr::props;
	}
	// if(xKind == QVR_CDMG_FIRE) { return "fire"; }
	if (xKind == G->MOVETYPE_BOUNCE_)
	{
		return qstr::fire;
	}
	// if(xKind == QVR_CDMG_BASH) { return "bash"; }
	if (xKind == G->IID_WETSUIT_)
	{
		return qstr::bash;
	}
	// return "other";
	return qstr::other;
}

// vr_smallgibs.qc:777
float VR_Corpse_DamageKindMult (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Corpse_DamageKindMult);
	float h;
	// float h = cvarh_vr_corpse_dmg_other;
	h = G->cvarh_vr_corpse_dmg_other;
	// if(xKind == QVR_CDMG_SHOTS) { h = cvarh_vr_corpse_dmg_shots; }
	if (xKind == G->TRUE_)
	{
		h = G->cvarh_vr_corpse_dmg_shots;
		// else if(xKind == QVR_CDMG_NAILS) { h = cvarh_vr_corpse_dmg_nails; }
	}
	else if (xKind == G->VR_ATT_DAGGER_)
	{
		h = G->cvarh_vr_corpse_dmg_nails;
		// else if(xKind == QVR_CDMG_EXPLOSIONS) { h = cvarh_vr_corpse_dmg_explosions; }
	}
	else if (xKind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		h = G->cvarh_vr_corpse_dmg_explosions;
		// else if(xKind == QVR_CDMG_LIGHTNING) { h = cvarh_vr_corpse_dmg_lightning; }
	}
	else if (xKind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		h = G->cvarh_vr_corpse_dmg_lightning;
		// else if(xKind == QVR_CDMG_BLUNT) { h = cvarh_vr_corpse_dmg_blunt; }
	}
	else if (xKind == G->AID_LAVA_NAILS_)
	{
		h = G->cvarh_vr_corpse_dmg_blunt;
		// else if(xKind == QVR_CDMG_FISTS) { h = cvarh_vr_corpse_dmg_fists; }
	}
	else if (xKind == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		h = G->cvarh_vr_corpse_dmg_fists;
		// else if(xKind == QVR_CDMG_BLADES) { h = cvarh_vr_corpse_dmg_blades; }
	}
	else if (xKind == G->AID_PLASMA_)
	{
		h = G->cvarh_vr_corpse_dmg_blades;
		// else if(xKind == QVR_CDMG_CHAINSAW) { h = cvarh_vr_corpse_dmg_chainsaw; }
	}
	else if (xKind == G->FL_CLIENT_)
	{
		h = G->cvarh_vr_corpse_dmg_chainsaw;
		// else if(xKind == QVR_CDMG_PROPS) { h = cvarh_vr_corpse_dmg_props; }
	}
	else if (xKind == G->QVR_HS_RIGHT_UPPER_HOLSTER_)
	{
		h = G->cvarh_vr_corpse_dmg_props;
		// else if(xKind == QVR_CDMG_FIRE) { h = cvarh_vr_corpse_dmg_fire; }
	}
	else if (xKind == G->MOVETYPE_BOUNCE_)
	{
		h = G->cvarh_vr_corpse_dmg_fire;
		// else if(xKind == QVR_CDMG_BASH) { h = cvarh_vr_corpse_dmg_bash; }
	}
	else if (xKind == G->IID_WETSUIT_)
	{
		h = G->cvarh_vr_corpse_dmg_bash;
	}
	// return max(0, cvar_hget(h));
	return qbi::max_ (0.0f, qbi::cvar_hget (h));
}

// vr_smallgibs.qc:797
float VR_SmallGib_Situation (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Situation);
	float k;
	bool t0;
	// float k = hit_kind;
	k = G->hit_kind;
	// if(xKind == QVR_SGIB_SAW)
	if (xKind == G->FL_CLIENT_)
	{
		// return QVR_SGIB_SIT_SAW;
		return G->VR_ATT_DAGGER_;
	}
	// if(k == QVR_HITKIND_MELEE || k == QVR_HITKIND_HEADBUTT || k == QVR_HITKIND_BASH || k == QVR_HITKIND_SHOVE)
	t0 = (k == G->TRUE_) || (k == G->VR_ATT_DAGGER_);
	t0 = t0 || (k == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	if (t0 || (k == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))
	{
		// return QVR_SGIB_SIT_MELEE;
		return G->TRUE_;
	}
	// if(xKind == QVR_SGIB_SHOTS || xKind == QVR_SGIB_NAILS || k == QVR_HITKIND_SHOT)
	t0 = (xKind == G->TRUE_) || (xKind == G->VR_ATT_DAGGER_);
	if (t0 || (k == G->AID_LAVA_NAILS_))
	{
		// return QVR_SGIB_SIT_GUNS;
		return G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	// if(xKind == QVR_SGIB_EXPLOSIONS)
	if (xKind == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// return QVR_SGIB_SIT_EXPLOSIONS;
		return G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	// if(xKind == QVR_SGIB_BLADES || xKind == QVR_SGIB_PROPS)
	if ((xKind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_) || (xKind == G->AID_LAVA_NAILS_))
	{
		// return QVR_SGIB_SIT_THROWN;
		return G->AID_LAVA_NAILS_;
	}
	// return QVR_SGIB_SIT_OTHER;
	return G->QVR_HS_RIGHT_HIP_HOLSTER_;
}

// vr_smallgibs.qc:823
Str VR_SmallGib_SitName (float xSit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_SitName);
	// if(xSit == QVR_SGIB_SIT_MELEE) { return "melee"; }
	if (xSit == G->TRUE_)
	{
		return qstr::melee;
	}
	// if(xSit == QVR_SGIB_SIT_SAW) { return "chainsaw"; }
	if (xSit == G->VR_ATT_DAGGER_)
	{
		return qstr::chainsaw;
	}
	// if(xSit == QVR_SGIB_SIT_GUNS) { return "guns"; }
	if (xSit == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return qstr::guns;
	}
	// if(xSit == QVR_SGIB_SIT_EXPLOSIONS) { return "explosions"; }
	if (xSit == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return qstr::explosions;
	}
	// if(xSit == QVR_SGIB_SIT_THROWN) { return "thrown"; }
	if (xSit == G->AID_LAVA_NAILS_)
	{
		return qstr::thrown;
	}
	// if(xSit == QVR_SGIB_SIT_GIBBED) { return "gibbing"; }
	if (xSit == G->AID_PLASMA_)
	{
		return qstr::gibbing;
	}
	// if(xSit == QVR_SGIB_SIT_CORPSE) { return "corpse gibbing"; }
	if (xSit == G->FL_CLIENT_)
	{
		return qstr::corpse_gibbing;
	}
	// if(xSit == QVR_SGIB_SIT_BURST) { return "burst"; }
	if (xSit == G->QVR_HS_RIGHT_UPPER_HOLSTER_)
	{
		return qstr::burst;
	}
	// return "other";
	return qstr::other;
}

// vr_smallgibs.qc:837
float VR_SmallGib_SitMult (float xSit, float xUp)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_SitMult);
	float h, ternary, ternary_77503, ternary_77504, ternary_77505, ternary_77506, ternary_77507, ternary_77508,
	    ternary_77509, ternary_77510;
	// if(xSit == QVR_SGIB_SIT_MELEE) { h = xUp ? cvarh_vr_smallgibs_up_melee : cvarh_vr_smallgibs_speed_melee; }
	if (xSit == G->TRUE_)
	{
		if (xUp != 0.0f)
		{
			ternary = G->cvarh_vr_smallgibs_up_melee;
		}
		else
		{
			ternary = G->cvarh_vr_smallgibs_speed_melee;
		}
		h = ternary;
		// else if(xSit == QVR_SGIB_SIT_SAW) { h = xUp ? cvarh_vr_smallgibs_up_saw : cvarh_vr_smallgibs_speed_saw; }
	}
	else if (xSit == G->VR_ATT_DAGGER_)
	{
		if (xUp != 0.0f)
		{
			ternary_77503 = G->cvarh_vr_smallgibs_up_saw;
		}
		else
		{
			ternary_77503 = G->cvarh_vr_smallgibs_speed_saw;
		}
		h = ternary_77503;
		// else if(xSit == QVR_SGIB_SIT_GUNS) { h = xUp ? cvarh_vr_smallgibs_up_guns : cvarh_vr_smallgibs_speed_guns; }
	}
	else if (xSit == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		if (xUp != 0.0f)
		{
			ternary_77504 = G->cvarh_vr_smallgibs_up_guns;
		}
		else
		{
			ternary_77504 = G->cvarh_vr_smallgibs_speed_guns;
		}
		h = ternary_77504;
		// else if(xSit == QVR_SGIB_SIT_EXPLOSIONS) { h = xUp ? cvarh_vr_smallgibs_up_explosions : cvarh_vr_smallgibs_speed_explosions; }
	}
	else if (xSit == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		if (xUp != 0.0f)
		{
			ternary_77505 = G->cvarh_vr_smallgibs_up_explosions;
		}
		else
		{
			ternary_77505 = G->cvarh_vr_smallgibs_speed_explosions;
		}
		h = ternary_77505;
		// else if(xSit == QVR_SGIB_SIT_THROWN) { h = xUp ? cvarh_vr_smallgibs_up_thrown : cvarh_vr_smallgibs_speed_thrown; }
	}
	else if (xSit == G->AID_LAVA_NAILS_)
	{
		if (xUp != 0.0f)
		{
			ternary_77506 = G->cvarh_vr_smallgibs_up_thrown;
		}
		else
		{
			ternary_77506 = G->cvarh_vr_smallgibs_speed_thrown;
		}
		h = ternary_77506;
		// else if(xSit == QVR_SGIB_SIT_GIBBED) { h = xUp ? cvarh_vr_smallgibs_up_gibbing : cvarh_vr_smallgibs_speed_gibbing; }
	}
	else if (xSit == G->AID_PLASMA_)
	{
		if (xUp != 0.0f)
		{
			ternary_77507 = G->cvarh_vr_smallgibs_up_gibbing;
		}
		else
		{
			ternary_77507 = G->cvarh_vr_smallgibs_speed_gibbing;
		}
		h = ternary_77507;
		// else if(xSit == QVR_SGIB_SIT_CORPSE) { h = xUp ? cvarh_vr_smallgibs_up_corpse : cvarh_vr_smallgibs_speed_corpse; }
	}
	else if (xSit == G->FL_CLIENT_)
	{
		if (xUp != 0.0f)
		{
			ternary_77508 = G->cvarh_vr_smallgibs_up_corpse;
		}
		else
		{
			ternary_77508 = G->cvarh_vr_smallgibs_speed_corpse;
		}
		h = ternary_77508;
		// else if(xSit == QVR_SGIB_SIT_BURST) { h = xUp ? cvarh_vr_smallgibs_up_burst : cvarh_vr_smallgibs_speed_burst; }
	}
	else if (xSit == G->QVR_HS_RIGHT_UPPER_HOLSTER_)
	{
		if (xUp != 0.0f)
		{
			ternary_77509 = G->cvarh_vr_smallgibs_up_burst;
		}
		else
		{
			ternary_77509 = G->cvarh_vr_smallgibs_speed_burst;
		}
		h = ternary_77509;
		// else { h = xUp ? cvarh_vr_smallgibs_up_other : cvarh_vr_smallgibs_speed_other; }
	}
	else
	{
		if (xUp != 0.0f)
		{
			ternary_77510 = G->cvarh_vr_smallgibs_up_other;
		}
		else
		{
			ternary_77510 = G->cvarh_vr_smallgibs_speed_other;
		}
		h = ternary_77510;
		// return max(0, cvar_hget(h));
	}
	return qbi::max_ (0.0f, qbi::cvar_hget (h));
}

// vr_smallgibs.qc:852
float VR_SmallGib_Chance (float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Chance);
	float lo, hi, t0;
	// float lo = max(0, cvar_hget(cvarh_vr_smallgibs_min_damage));
	lo = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_smallgibs_min_damage));
	// float hi = max(lo + 1, cvar_hget(cvarh_vr_smallgibs_full_damage));
	t0 = lo + 1.0f;
	hi = qbi::max_ (t0, qbi::cvar_hget (G->cvarh_vr_smallgibs_full_damage));
	// if(xDamage < lo)
	if (xDamage < lo)
	{
		// return 0;
		return 0.0f;
	}
	// return pow(min(1, (xDamage - lo) / (hi - lo)), max(0.1, cvar_hget(cvarh_vr_smallgibs_curve)));
	t0 = qbi::min_ (1.0f, (xDamage - lo) / (hi - lo));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_smallgibs_curve);
	F (OFS_RETURN) = qbi::max_ (0.100000001f, F (OFS_RETURN));
	return bi::pow (t0, F (OFS_RETURN));
}

// vr_smallgibs.qc:865
glm::vec3 VR_SmallGib_Where (Ent targ, Ent inflictor, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Where);
	float t0;
	glm::vec3 lo, hi, p;
	// vector lo = targ.absmin - '16 16 16';
	lo = E (targ)->absmin - glm::vec3 (16.0f, 16.0f, 16.0f);
	// vector hi = targ.absmax + '16 16 16';
	hi = E (targ)->absmax + glm::vec3 (16.0f, 16.0f, 16.0f);
	// if(xAt != '0 0 0' && xAt_x >= lo_x && xAt_x <= hi_x && xAt_y >= lo_y && xAt_y <= hi_y && xAt_z >= lo_z && xAt_z <= hi_z)
	t0 = qvne (xAt, glm::vec3 (0.0f, 0.0f, 0.0f)) && (xAt.x >= lo.x);
	t0 = t0 && (xAt.x <= hi.x);
	t0 = t0 && (xAt.y >= lo.y);
	t0 = t0 && (xAt.y <= hi.y);
	t0 = t0 && (xAt.z >= lo.z);
	if (t0 && (xAt.z <= hi.z))
	{
		// return xAt;
		return xAt;
	}
	// vector p = (targ.absmin + targ.absmax) * 0.5;
	p = (E (targ)->absmin + E (targ)->absmax) * 0.5f;
	// if(inflictor != world && inflictor != targ)
	if ((inflictor != G->world) && (inflictor != targ))
	{
		// p = inflictor.origin;
		p = E (inflictor)->origin;
		// if(inflictor.absmax != inflictor.absmin)
		if (qvne (E (inflictor)->absmax, E (inflictor)->absmin))
		{
			// p = (inflictor.absmin + inflictor.absmax) * 0.5;
			p = (E (inflictor)->absmin + E (inflictor)->absmax) * 0.5f;
		}
		// p_x = min(targ.absmax_x, max(targ.absmin_x, p_x));
	}
	p.x = qbi::min_ (E (targ)->absmax.x, qbi::max_ (E (targ)->absmin.x, p.x));
	// p_y = min(targ.absmax_y, max(targ.absmin_y, p_y));
	p.y = qbi::min_ (E (targ)->absmax.y, qbi::max_ (E (targ)->absmin.y, p.y));
	// p_z = min(targ.absmax_z - 2, max(targ.absmin_z + 4, p_z));
	t0 = E (targ)->absmax.z - 2.0f;
	p.z = qbi::min_ (t0, qbi::max_ (E (targ)->absmin.z + 4.0f, p.z));
	// return p;
	return p;
}

// vr_smallgibs.qc:890
glm::vec3 VR_SmallGib_Fling (Ent targ, glm::vec3 xAt, glm::vec3 xBlow, float xSit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Fling);
	float m2u, t0, t2;
	glm::vec3 mid, out, v0, v1, v2;
	// vector mid = (targ.absmin + targ.absmax) * 0.5;
	mid = (E (targ)->absmin + E (targ)->absmax) * 0.5f;
	// vector out = xAt - mid;
	out = xAt - mid;
	// out_z = 0;
	out.z = 0.0f;
	// if(vlen(out) < 1)
	t0 = qbi::vlen (out) < 1.0f;
	if (QI (t0))
	{
		// out = -xBlow;
		out = glm::vec3 (0.0f, 0.0f, 0.0f) - xBlow;
		// out_z = 0;
		out.z = 0.0f;
	}
	// if(vlen(out) < 1)
	t0 = qbi::vlen (out) < 1.0f;
	if (QI (t0))
	{
		// out = '1 0 0' * crandom() + '0 1 0' * crandom();
		v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * qc::crandom ();
		v1 = glm::vec3 (0.0f, 1.0f, 0.0f) * qc::crandom ();
		out = v0 + v1;
	}
	// if((xSit == QVR_SGIB_SIT_MELEE || xSit == QVR_SGIB_SIT_SAW) && vlen(xBlow) > 0.001)
	t2 = xSit == G->VR_ATT_DAGGER_;
	if (((xSit == G->TRUE_) || t2) && qbi::vlen (xBlow) > 0.00100000005f)
	{
		// out = normalize(xBlow); // the actual swing, including upward and downward blows
		out = qbi::normalize (xBlow);
	}
	// out = normalize(out) + ('1 0 0' * crandom() + '0 1 0' * crandom()) * 0.2;
	v0 = qbi::normalize (out);
	v1 = glm::vec3 (1.0f, 0.0f, 0.0f) * qc::crandom ();
	v2 = glm::vec3 (0.0f, 1.0f, 0.0f) * qc::crandom ();
	out = v0 + ((v1 + v2) * 0.200000003f);
	// out = normalize(out);
	out = qbi::normalize (out);
	// float m2u = VRMetersToUnits();
	m2u = qc::VRMetersToUnits ();
	// return out * (max(0, cvar_hget(cvarh_vr_smallgibs_speed)) * VR_SmallGib_SitMult(xSit, FALSE) * m2u * (0.67 + random() * 0.67)) +
	t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_smallgibs_speed));
	t0 = t0 * qc::VR_SmallGib_SitMult (xSit, G->cVR_OffHand);
	t0 = t0 * m2u;
	t2 = qbi::random () * 0.670000017f;
	v0 = out * (t0 * (0.670000017f + t2));
	// '0 0 1' * (max(0, cvar_hget(cvarh_vr_smallgibs_up)) * VR_SmallGib_SitMult(xSit, TRUE) * m2u * (0.67 + random() * 0.67));
	t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_smallgibs_up));
	t0 = t0 * qc::VR_SmallGib_SitMult (xSit, G->TRUE_);
	t0 = t0 * m2u;
	t2 = qbi::random () * 0.670000017f;
	return v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * (t0 * (0.670000017f + t2)));
}

// vr_smallgibs.qc:916
void VR_SmallGib_Tear (Ent targ, glm::vec3 xAt, glm::vec3 xBlow, float n, float xSit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Tear);
	float i;
	glm::vec3 mid, at, v0, v1;
	// vector mid = (targ.absmin + targ.absmax) * 0.5;
	mid = (E (targ)->absmin + E (targ)->absmax) * 0.5f;
	// traceline(mid, xAt, TRUE, targ);
	bi::traceline (mid, xAt, G->TRUE_, targ);
	// vector at = trace_endpos;
	at = G->trace_endpos;
	// if(trace_fraction < 1)
	if (G->trace_fraction < 1.0f)
	{
		// at = at - normalize(xAt - mid) * 2;
		v0 = qbi::normalize (xAt - mid) * 2.0f;
		at = at - v0;
	}
	// for(float i = 0; i < n; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < n))
			break;
		// VR_SmallGib_Tag(VR_SmallGib_Spawn(at + '1 0 0' * crandom() + '0 1 0' * crandom() + '0 0 1' * crandom(),
		v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * qc::crandom ();
		v0 = at + v0;
		v1 = glm::vec3 (0.0f, 1.0f, 0.0f) * qc::crandom ();
		v0 = v0 + v1;
		v1 = glm::vec3 (0.0f, 0.0f, 1.0f) * qc::crandom ();
		v0 = v0 + v1;
		// VR_SmallGib_Fling(targ, at, xBlow, xSit), targ), xSit);
		QSETV (OFS_RETURN, qc::VR_SmallGib_Fling (targ, at, xBlow, xSit));
		qc::VR_SmallGib_Tag (Ent (QI (qc::VR_SmallGib_Spawn (v0, QV (OFS_RETURN), targ).bits ())), xSit);
		// }
		i = i + 1.0f;
	}
	// };
}

// vr_smallgibs.qc:933
void VR_SmallGib_Roll (Ent targ, Ent inflictor, Ent attacker, float xDamage, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Roll);
	float kind, quad, n, chance, sit, mult, t0, t1;
	int ternary;
	// vr_sgib_rolls++;
	G->vr_sgib_rolls = G->vr_sgib_rolls + 1.0f;
	// vr_sgib_rolldmg = vr_sgib_rolldmg + xDamage;
	G->vr_sgib_rolldmg = G->vr_sgib_rolldmg + xDamage;
	// float kind = VR_SmallGib_Kind(inflictor, attacker);
	kind = qc::VR_SmallGib_Kind (inflictor, attacker);
	// float quad = attacker.super_damage_finished > time;
	quad = E (attacker)->super_damage_finished > G->time;
	// float n = 0;
	n = 0.0f;
	// float chance = 1;
	chance = 1.0f;
	// if(kind == QVR_SGIB_SAW)
	if (kind == G->FL_CLIENT_)
	{
		// if(time < targ.vr_sgib_sawtime + max(0, cvar_hget(cvarh_vr_smallgibs_saw_interval)))
		t0 = E (targ)->vr_sgib_sawtime;
		t0 = t0 + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_smallgibs_saw_interval));
		if (G->time < t0)
		{
			// return;
			return;
		}
		// targ.vr_sgib_sawtime = time;
		targ.set (&qfields::vr_sgib_sawtime, G->time);
		// n = 1;
		n = 1.0f;
		// else
		// if(!quad)
	}
	else
	{
		if (!QI (quad))
		{
			// chance = VR_SmallGib_Chance(xDamage) * VR_SmallGib_KindMult(kind);
			t0 = qc::VR_SmallGib_Chance (xDamage);
			chance = t0 * qc::VR_SmallGib_KindMult (kind);
		}
		// if(random() < chance)
		t0 = qbi::random () < chance;
		if (QI (t0))
		{
			// n = floor(xDamage / max(1, cvar_hget(cvarh_vr_smallgibs_damage_per_gib)) + random());
			t0 = xDamage / qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_smallgibs_damage_per_gib));
			n = qbi::floor (t0 + qbi::random ());
			// n = min(max(1, cvar_hget(cvarh_vr_smallgibs_per_hit)), max(1, n));
			t0 = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_smallgibs_per_hit));
			n = qbi::min_ (t0, qbi::max_ (1.0f, n));
		}
		// float sit = VR_SmallGib_Situation(kind);
	}
	if (gibblast::direct (targ))
	{
		n = qbi::max_ (n, 2.0f + qbi::floor (qbi::random () * 2.0f)); // (a rocket or a grenade going off on it: always)
	}
	sit = qc::VR_SmallGib_Situation (kind);
	// float mult = VR_SmallGib_Mult(targ, FALSE); // its own vr_smallgibs_mult_<monster> (1: as every other monster)
	mult = qc::VR_SmallGib_Mult (targ, G->cVR_OffHand);
	// n = VR_SmallGib_Times(n, mult);
	n = qc::VR_SmallGib_Times (n, mult);
	// if(cvar_hget(cvarh_developer)) dprint(sprintf("smallgib: %s hit for %.1f (%s%s, %s): chance %.2f, %d\n", targ.classname, xDamage,
	t0 = qbi::cvar_hget (G->cvarh_developer) != 0.0f;
	if (QI (t0))
	{
		// VR_SmallGib_KindName(kind), quad ? ", quad" : "", VR_SmallGib_SitName(sit), chance, n));
		t1 = qc::VR_SmallGib_KindName (kind).bits ();
		if (quad != 0.0f)
		{
			ternary = qstr::quad.id ();
		}
		else
		{
			ternary = qstr::empty.id ();
		}
		I (OFS_RETURN) = qc::VR_SmallGib_SitName (sit).id ();
		bi::dprint (
		    bi::sprintf (qstr::smallgib_s_hit_for_1f_s, E (targ)->classname.bits (), xDamage, t1, ternary, F (OFS_RETURN), chance, n));
	}
	// if(mult != 1)
	if (mult != 1.0f)
	{
		// if(cvar_hget(cvarh_developer)) dprint(sprintf("smallgib: %s's small gibs x%.2f\n", targ.classname, mult));
		t0 = qbi::cvar_hget (G->cvarh_developer) != 0.0f;
		if (QI (t0))
		{
			bi::dprint (bi::sprintf (qstr::smallgib_s_s_small_gibs_x, E (targ)->classname.bits (), mult));
		}
		// if(n > 0)
	}
	if (n > 0.0f)
	{
		// VR_SmallGib_Tear(targ, VR_SmallGib_Where(targ, inflictor, xAt), hit_dir, n, sit);
		QSETV (OFS_RETURN, qc::VR_SmallGib_Where (targ, inflictor, xAt));
		qc::VR_SmallGib_Tear (targ, QV (OFS_RETURN), G->hit_dir, n, sit);
	}
	// };
}

// vr_smallgibs.qc:978
void VR_SmallGib_Hit (Ent targ, Ent inflictor, Ent attacker, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Hit);
	float t0, t1;
	glm::vec3 at;
	// if(!cvar_hget(cvarh_vr_smallgibs) || xDamage <= 0 || !VR_SmallGib_Bleeds(targ))
	t0 = !qbi::cvar_hget (G->cvarh_vr_smallgibs);
	t1 = xDamage <= 0.0f;
	if ((t0 || t1) || !qc::VR_SmallGib_Bleeds (targ))
	{
		// return;
		return;
	}
	// if(vr_sgib_blast && inflictor == vr_sgib_blastself)
	if (G->vr_sgib_blast && (inflictor == G->vr_sgib_blastself))
	{
		// if(targ.vr_sgib_bmark != vr_sgib_blastserial)
		if (E (targ)->vr_sgib_bmark != G->vr_sgib_blastserial)
		{
			// targ.vr_sgib_bmark = vr_sgib_blastserial;
			targ.set (&qfields::vr_sgib_bmark, G->vr_sgib_blastserial);
			// targ.vr_sgib_bdmg = 0;
			targ.set (&qfields::vr_sgib_bdmg, 0.0f);
			// targ.vr_sgib_bpos = '0 0 0';
			targ.set (&qfields::vr_sgib_bpos, glm::vec3 (0.0f, 0.0f, 0.0f));
			// targ.vr_sgib_bn = 0;
			targ.set (&qfields::vr_sgib_bn, 0.0f);
			// targ.vr_sgib_bnext = vr_sgib_blastlist;
			targ.set (&qfields::vr_sgib_bnext, G->vr_sgib_blastlist);
			// vr_sgib_blastlist = targ;
			G->vr_sgib_blastlist = targ;
		}
		// targ.vr_sgib_bdmg = targ.vr_sgib_bdmg + xDamage;
		targ.set (&qfields::vr_sgib_bdmg, E (targ)->vr_sgib_bdmg + xDamage);
		// vr_sgib_blastinf = inflictor;
		G->vr_sgib_blastinf = inflictor;
		// vr_sgib_blastby = attacker;
		G->vr_sgib_blastby = attacker;
		// return;
		return;
	}
	// if(!VR_Hit_Bleeds(inflictor, attacker))
	t0 = qc::VR_Hit_Bleeds (inflictor, attacker);
	if (!QI (t0))
	{
		// return; // a slap, a shove or a bash, a burn, the level's tear nothing out (vr_melee_slap, combat.qc VR_Hit_Bloodless)
		return;
	}
	// vector at = hit_pos;
	at = G->hit_pos;
	// if(hit_kind == QVR_HITKIND_MELEE && vr_sgib_at != '0 0 0')
	if ((G->hit_kind == G->TRUE_) && qvne (G->vr_sgib_at, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// at = vr_sgib_at;
		at = G->vr_sgib_at;
	}
	// VR_SmallGib_Roll(targ, inflictor, attacker, xDamage, at);
	qc::VR_SmallGib_Roll (targ, inflictor, attacker, xDamage, at);
	// };
}

// vr_smallgibs.qc:1014
void VR_SmallGib_BlastBegin (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_BlastBegin);
	// vr_sgib_blast = TRUE;
	G->vr_sgib_blast = G->TRUE_;
	// vr_sgib_blastself = self;
	G->vr_sgib_blastself = self;
	// vr_sgib_blastserial++;
	G->vr_sgib_blastserial = G->vr_sgib_blastserial + 1.0f;
	// vr_sgib_blastlist = world;
	G->vr_sgib_blastlist = G->world;
	// };
}

// vr_smallgibs.qc:1023
void VR_SmallGib_Pellet (Ent e, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Pellet);
	float t0;
	// if(!vr_sgib_blast || !e.takedamage || e == world)
	t0 = !G->vr_sgib_blast || !E (e)->takedamage;
	if (t0 || (e == G->world))
	{
		// return;
		return;
	}
	// if(e.vr_sgib_bmark != vr_sgib_blastserial)
	if (E (e)->vr_sgib_bmark != G->vr_sgib_blastserial)
	{
		// e.vr_sgib_bmark = vr_sgib_blastserial;
		e.set (&qfields::vr_sgib_bmark, G->vr_sgib_blastserial);
		// e.vr_sgib_bdmg = 0;
		e.set (&qfields::vr_sgib_bdmg, 0.0f);
		// e.vr_sgib_bpos = '0 0 0';
		e.set (&qfields::vr_sgib_bpos, glm::vec3 (0.0f, 0.0f, 0.0f));
		// e.vr_sgib_bn = 0;
		e.set (&qfields::vr_sgib_bn, 0.0f);
		// e.vr_sgib_bnext = vr_sgib_blastlist;
		e.set (&qfields::vr_sgib_bnext, G->vr_sgib_blastlist);
		// vr_sgib_blastlist = e;
		G->vr_sgib_blastlist = e;
	}
	// e.vr_sgib_bpos = e.vr_sgib_bpos + xAt;
	e.set (&qfields::vr_sgib_bpos, E (e)->vr_sgib_bpos + xAt);
	// e.vr_sgib_bn = e.vr_sgib_bn + 1;
	e.set (&qfields::vr_sgib_bn, E (e)->vr_sgib_bn + 1.0f);
	// };
}

// vr_smallgibs.qc:1042
void VR_SmallGib_BlastEnd ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_BlastEnd);
	int e, next;
	glm::vec3 at, ternary;
	// vr_sgib_blast = FALSE;
	G->vr_sgib_blast = G->cVR_OffHand;
	// vr_sgib_flushing = TRUE;
	G->vr_sgib_flushing = G->TRUE_;
	// entity e = vr_sgib_blastlist;
	e = G->vr_sgib_blastlist.ofs ();
	// vr_sgib_blastlist = world;
	G->vr_sgib_blastlist = G->world;
	// while(e != world)
	for (;;)
	{
		frame.loop ();
		if (!(e != G->world.ofs ()))
			break;
		// entity next = e.vr_sgib_bnext;
		next = E (e)->vr_sgib_bnext.ofs ();
		// e.vr_sgib_bnext = world;
		Ent (e).set (&qfields::vr_sgib_bnext, G->world);
		// if(e.vr_sgib_bdmg > 0 && VR_SmallGib_Bleeds(e))
		if (E (e)->vr_sgib_bdmg > 0.0f && qc::VR_SmallGib_Bleeds (Ent (e)))
		{
			// vector at = e.vr_sgib_bn > 0 ? e.vr_sgib_bpos * (1 / e.vr_sgib_bn) : '0 0 0';
			if (E (e)->vr_sgib_bn > 0.0f)
			{
				ternary = E (e)->vr_sgib_bpos * (1.0f / E (e)->vr_sgib_bn);
			}
			else
			{
				ternary = glm::vec3 (0.0f, 0.0f, 0.0f);
			}
			at = ternary;
			// VR_SmallGib_Roll(e, vr_sgib_blastinf, vr_sgib_blastby, e.vr_sgib_bdmg, at);
			qc::VR_SmallGib_Roll (Ent (e), G->vr_sgib_blastinf, G->vr_sgib_blastby, E (e)->vr_sgib_bdmg, at);
		}
		// e.vr_sgib_bdmg = 0;
		Ent (e).set (&qfields::vr_sgib_bdmg, 0.0f);
		// e = next;
		e = next;
	}
	// }
	// vr_sgib_flushing = FALSE;
	G->vr_sgib_flushing = G->cVR_OffHand;
	// };
}

// vr_smallgibs.qc:1068
void VR_SmallGib_Gibbed (Ent self, float dm)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Gibbed);
	float t1 = F (77535); // (read before written on a path: the VM's slot)
	float t9 = F (80491); // (read before written on a path: the VM's slot)
	float n, mult, sit, ternary, m2u, sm, um, speed, up, i, t0;
	glm::vec3 mid, lo, size, at, out, v, v0, v1, v2;
	// if(!cvar_hget(cvarh_vr_smallgibs) || ((self.flags & FL_CLIENT) && !cvar_hget(cvarh_vr_smallgibs_player)) ||
	t0 = !qbi::cvar_hget (G->cvarh_vr_smallgibs);
	if (!QI (t0))
	{
		t1 = (float)((int)self->flags & (int)G->FL_CLIENT_);
		t9 = t1 != 0.0f;
		if (QI (t9))
		{
			t9 = !qbi::cvar_hget (G->cvarh_vr_smallgibs_player);
		}
		t1 = t1 && t9;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// ((self.th_die == knight_die || self.th_die == hknight_die) && (self.spawnflags & 2)))
		t1 = self->th_die == G->knight_die;
		if (!QI (t1))
		{
			t9 = self->th_die == G->hknight_die;
		}
		t1 = t1 || t9;
		if (QI (t1))
		{
			t9 = (float)((int)self->spawnflags & (int)2.0f);
		}
		t1 = t1 && t9;
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// float n = floor(max(0, cvar_hget(cvarh_vr_smallgibs_gibbing)) + 0.5);
	n = qbi::floor (qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_smallgibs_gibbing)) + 0.5f);
	// float mult = VR_SmallGib_Mult(self, FALSE); // its own vr_smallgibs_mult_<monster>
	mult = qc::VR_SmallGib_Mult (self, G->cVR_OffHand);
	// n = VR_SmallGib_Times(n, mult);
	n = qc::VR_SmallGib_Times (n, mult);
	// float sit = vr_sgib_corpsegib ? QVR_SGIB_SIT_CORPSE : QVR_SGIB_SIT_GIBBED;
	if (G->vr_sgib_corpsegib != 0.0f)
	{
		ternary = G->FL_CLIENT_;
	}
	else
	{
		ternary = G->AID_PLASMA_;
	}
	sit = ternary;
	// if(cvar_hget(cvarh_developer)) dprint(sprintf("smallgib: %s gibbed: %d (%s)\n", self.classname, n, VR_SmallGib_SitName(sit)));
	t0 = qbi::cvar_hget (G->cvarh_developer) != 0.0f;
	if (QI (t0))
	{
		I (OFS_RETURN) = qc::VR_SmallGib_SitName (sit).id ();
		bi::dprint (bi::sprintf (qstr::smallgib_s_gibbed_d_s_nl, self->classname.bits (), n, F (OFS_RETURN)));
	}
	// float m2u = VRMetersToUnits();
	m2u = qc::VRMetersToUnits ();
	// float sm = VR_SmallGib_SitMult(sit, FALSE);
	sm = qc::VR_SmallGib_SitMult (sit, G->cVR_OffHand);
	// float um = VR_SmallGib_SitMult(sit, TRUE);
	um = qc::VR_SmallGib_SitMult (sit, G->TRUE_);
	// float speed = max(0, cvar_hget(cvarh_vr_smallgibs_speed)) * m2u;
	speed = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_smallgibs_speed)) * m2u;
	// float up = max(0, cvar_hget(cvarh_vr_smallgibs_up)) * m2u;
	up = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_smallgibs_up)) * m2u;
	if (gibblast::active ())
		up *= 0.4f; // (gibblast: away from the blast rather than up)
	// vector mid = (self.absmin + self.absmax) * 0.5;
	mid = (self->absmin + self->absmax) * 0.5f;
	// vector lo = self.absmin;
	lo = self->absmin;
	// vector size = self.absmax - self.absmin;
	size = self->absmax - self->absmin;
	// for(float i = 0; i < n; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < n))
			break;
		// vector at = lo + '1 0 0' * (size_x * (0.2 + random() * 0.6)) + '0 1 0' * (size_y * (0.2 + random() * 0.6)) +
		t0 = qbi::random () * 0.600000024f;
		v0 = lo + (glm::vec3 (1.0f, 0.0f, 0.0f) * (size.x * (0.200000003f + t0)));
		t0 = qbi::random () * 0.600000024f;
		v0 = v0 + (glm::vec3 (0.0f, 1.0f, 0.0f) * (size.y * (0.200000003f + t0)));
		// '0 0 1' * (size_z * (0.3 + random() * 0.6));
		t0 = qbi::random () * 0.600000024f;
		at = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * (size.z * (0.300000012f + t0)));
		// vector out = at - mid;
		out = at - mid;
		// out_z = 0;
		out.z = 0.0f;
		// out = normalize(out) + ('1 0 0' * crandom() + '0 1 0' * crandom()) * 0.6;
		v0 = qbi::normalize (out);
		v1 = glm::vec3 (1.0f, 0.0f, 0.0f) * qc::crandom ();
		v2 = glm::vec3 (0.0f, 1.0f, 0.0f) * qc::crandom ();
		out = v0 + ((v1 + v2) * 0.600000024f);
		// out_z = 0;
		out.z = 0.0f;
		// out = normalize(out + '0.01 0 0');
		out = qbi::normalize (out + glm::vec3 (0.00999999978f, 0.0f, 0.0f));
		// vector v = VR_Gore_Fling(VelocityForDamage(dm)) * 0.6 + out * speed * (0.67 + random() * 0.67) +
		v0 = qc::VR_Gore_Fling (qc::VelocityForDamage (self, dm)) * 0.600000024f;
		v1 = out * speed;
		t0 = qbi::random () * 0.670000017f;
		v0 = v0 + (v1 * (0.670000017f + t0));
		// '0 0 1' * up * (0.67 + random() * 0.67);
		v1 = glm::vec3 (0.0f, 0.0f, 1.0f) * up;
		t0 = qbi::random () * 0.670000017f;
		v = v0 + (v1 * (0.670000017f + t0));
		// v_x = v_x * sm;
		v.x = v.x * sm;
		// v_y = v_y * sm;
		v.y = v.y * sm;
		// v_z = v_z * um;
		v.z = v.z * um;
		// VR_SmallGib_Tag(VR_SmallGib_Spawn(at, v, self), sit);
		qc::VR_SmallGib_Tag (Ent (QI (qc::VR_SmallGib_Spawn (at, v, self).bits ())), sit);
		// }
		i = i + 1.0f;
	}
	// };
}

// vr_smallgibs.qc:1108
void VR_SmallGib_Burst (glm::vec3 org, glm::vec3 xDir, float xSize, Ent xFrom)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Burst);
	float n, t0;
	// if(!cvar_hget(cvarh_vr_smallgibs))
	t0 = qbi::cvar_hget (G->cvarh_vr_smallgibs);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// float n = floor(max(0, cvar_hget(cvarh_vr_smallgibs_burst)) * max(1, xSize) + 0.5);
	t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_smallgibs_burst));
	t0 = t0 * qbi::max_ (1.0f, xSize);
	n = qbi::floor (t0 + 0.5f);
	// dprint(sprintf("smallgib: a gib burst: %d\n", n));
	bi::dprint (bi::sprintf (qstr::smallgib_a_gib_burst_d_nl, n));
	// VR_SmallGib_BurstOf(org, xDir, n, FALSE, xFrom);
	qc::VR_SmallGib_BurstOf (org, xDir, n, G->cVR_OffHand, xFrom);
	// };
}

// vr_smallgibs.qc:1122
void VR_SmallGib_BurstOf (glm::vec3 org, glm::vec3 xDir, float n, float xBrain, Ent xFrom)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_BurstOf);
	float mult, m2u, speed, ternary_77512, up, ternary_77514, i, t0;
	int ternary;
	glm::vec3 along, ternary_77518, out, v0, v1;
	// float mult = VR_SmallGib_Mult(xFrom, xBrain);
	mult = qc::VR_SmallGib_Mult (xFrom, xBrain);
	// n = VR_SmallGib_Times(n, mult);
	n = qc::VR_SmallGib_Times (n, mult);
	// if(mult != 1)
	if (mult != 1.0f)
	{
		// dprint(sprintf("smallgib: %s's %s x%.2f: %d\n", xFrom.classname, xBrain ? "brain chunks" : "small gibs", mult, n));
		if (xBrain != 0.0f)
		{
			ternary = qstr::brain_chunks.id ();
		}
		else
		{
			ternary = qstr::small_gibs.id ();
		}
		bi::dprint (bi::sprintf (qstr::smallgib_s_s_s_x_2f, E (xFrom)->classname.bits (), ternary, mult, n));
	}
	// float m2u = VRMetersToUnits();
	m2u = qc::VRMetersToUnits ();
	// float speed = max(0, cvar_hget(xBrain ? cvarh_vr_smallgibs_brains_speed : cvarh_vr_smallgibs_speed)) *
	if (xBrain != 0.0f)
	{
		ternary_77512 = G->cvarh_vr_smallgibs_brains_speed;
	}
	else
	{
		ternary_77512 = G->cvarh_vr_smallgibs_speed;
	}
	F (OFS_RETURN) = qbi::cvar_hget (ternary_77512);
	F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
	// VR_SmallGib_SitMult(QVR_SGIB_SIT_BURST, FALSE) * m2u;
	t0 = F (OFS_RETURN);
	t0 = t0 * qc::VR_SmallGib_SitMult (G->QVR_HS_RIGHT_UPPER_HOLSTER_, G->cVR_OffHand);
	speed = t0 * m2u;
	// float up = max(0, cvar_hget(xBrain ? cvarh_vr_smallgibs_brains_up : cvarh_vr_smallgibs_up)) *
	if (xBrain != 0.0f)
	{
		ternary_77514 = G->cvarh_vr_smallgibs_brains_up;
	}
	else
	{
		ternary_77514 = G->cvarh_vr_smallgibs_up;
	}
	F (OFS_RETURN) = qbi::cvar_hget (ternary_77514);
	F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
	// VR_SmallGib_SitMult(QVR_SGIB_SIT_BURST, TRUE) * m2u;
	t0 = F (OFS_RETURN);
	t0 = t0 * qc::VR_SmallGib_SitMult (G->QVR_HS_RIGHT_UPPER_HOLSTER_, G->TRUE_);
	up = t0 * m2u;
	// vector along = xDir != '0 0 0' ? normalize(xDir) : '0 0 0';
	if (qvne (xDir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		v0 = qbi::normalize (xDir);
		ternary_77518 = v0;
	}
	else
	{
		ternary_77518 = glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	along = ternary_77518;
	// for(float i = 0; i < n; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < n))
			break;
		// vector out = '1 0 0' * crandom() + '0 1 0' * crandom();
		v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * qc::crandom ();
		v1 = glm::vec3 (0.0f, 1.0f, 0.0f) * qc::crandom ();
		out = v0 + v1;
		// out = normalize(out + '0.01 0 0') * speed * (0.67 + random() * 0.67) + along * speed * 0.5;
		v0 = qbi::normalize (out + glm::vec3 (0.00999999978f, 0.0f, 0.0f)) * speed;
		t0 = qbi::random () * 0.670000017f;
		out = (v0 * (0.670000017f + t0)) + ((along * speed) * 0.5f);
		// VR_SmallGib_Tag(VR_SmallGib_SpawnAs(org + '1 0 0' * crandom() * 2 + '0 1 0' * crandom() * 2 + '0 0 1' * random() * 2,
		v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * qc::crandom ();
		v0 = org + (v0 * 2.0f);
		v1 = glm::vec3 (0.0f, 1.0f, 0.0f) * qc::crandom ();
		v0 = v0 + (v1 * 2.0f);
		v1 = glm::vec3 (0.0f, 0.0f, 1.0f) * qbi::random ();
		v0 = v0 + (v1 * 2.0f);
		// out + '0 0 1' * up * (0.67 + random() * 0.67), world, xBrain), QVR_SGIB_SIT_BURST);
		v1 = glm::vec3 (0.0f, 0.0f, 1.0f) * up;
		t0 = qbi::random () * 0.670000017f;
		F (OFS_PARM0) = qc::VR_SmallGib_SpawnAs (v0, out + (v1 * (0.670000017f + t0)), G->world, xBrain).bits ();
		F (OFS_PARM1) = G->QVR_HS_RIGHT_UPPER_HOLSTER_;
		QCPP_CALL (145280, 2, qct::VR_SmallGib_Tag);
		// }
		i = i + 1.0f;
	}
	// };
}

// vr_smallgibs.qc:1148
void VR_SmallGib_Brains (glm::vec3 org, glm::vec3 xDir, float xPop, Ent xFrom)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Brains);
	float n, ternary;
	int ternary_77509;
	// if(!cvar_hget(cvarh_vr_smallgibs) || !cvar_hget(cvarh_vr_smallgibs_brains))
	if (!qbi::cvar_hget (G->cvarh_vr_smallgibs) || !qbi::cvar_hget (G->cvarh_vr_smallgibs_brains))
	{
		// return;
		return;
	}
	// float n = floor(max(0, cvar_hget(xPop ? cvarh_vr_smallgibs_brains_pop : cvarh_vr_smallgibs_brains_burst)) + 0.5);
	if (xPop != 0.0f)
	{
		ternary = G->cvarh_vr_smallgibs_brains_pop;
	}
	else
	{
		ternary = G->cvarh_vr_smallgibs_brains_burst;
	}
	n = qbi::floor (qbi::max_ (0.0f, qbi::cvar_hget (ternary)) + 0.5f);
	// dprint(sprintf("smallgib: brains: %d (%s)\n", n, xPop ? "a head pop" : "a head gib burst"));
	if (xPop != 0.0f)
	{
		ternary_77509 = qstr::a_head_pop.id ();
	}
	else
	{
		ternary_77509 = qstr::a_head_gib_burst.id ();
	}
	bi::dprint (bi::sprintf (qstr::smallgib_brains_d_s_nl, n, ternary_77509));
	// VR_SmallGib_BurstOf(org, xDir, n, TRUE, xFrom);
	qc::VR_SmallGib_BurstOf (org, xDir, n, G->TRUE_, xFrom);
	// };
}

// vr_smallgibs.qc:1170
void VR_SmallGib_Stomp (Ent p, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Stomp);
	float t5 = F (80490); // (read before written on a path: the VM's slot)
	float n, gx, gy, t0;
	int g_;
	glm::vec3 feet, away, v0;
	// if(!cvar_hget(cvarh_vr_smallgibs_stomp) || xSpeed < cvar_hget(cvarh_vr_smallgibs_stomp_speed))
	t0 = !qbi::cvar_hget (G->cvarh_vr_smallgibs_stomp);
	if (!QI (t0))
	{
		t5 = xSpeed < qbi::cvar_hget (G->cvarh_vr_smallgibs_stomp_speed);
	}
	if (t0 || t5)
	{
		// return;
		return;
	}
	// vector feet = p.origin + '0 0 1' * p.mins_z;
	feet = E (p)->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * E (p)->mins.z);
	// float n = 0;
	n = 0.0f;
	// for(entity g = findradius(feet, VR_SGIB_STOMP_REACH + 24); g; g = g.chain)
	g_ = bi::findradius (feet, 36.0f).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!g_)
			break;
		// if(!g.vr_sgib || !g.vr_sgib_id || g.vr_sgib_tooth || g.carry_player != world ||
		t0 = !E (g_)->vr_sgib || !E (g_)->vr_sgib_id;
		t5 = E (g_)->vr_sgib_tooth;
		t0 = t0 || t5;
		if (!QI (t0))
		{
			t5 = E (g_)->carry_player != G->world;
		}
		t0 = t0 || t5;
		if (!QI (t0))
		{
			// g.absmax_z < feet_z - VR_SGIB_STOMP_ABOVE || g.absmin_z > feet_z + VR_SGIB_STOMP_BELOW)
			t5 = E (g_)->absmax.z < (feet.z - G->QVR_HS_RIGHT_HIP_HOLSTER_);
		}
		t0 = t0 || t5;
		if (!QI (t0))
		{
			t5 = E (g_)->absmin.z > (feet.z + G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		}
		if (t0 || t5)
		{
			// continue;
			// float gx = max(0, max(g.absmin_x - feet_x, feet_x - g.absmax_x));
		}
		else
		{
			gx = qbi::max_ (0.0f, qbi::max_ (E (g_)->absmin.x - feet.x, feet.x - E (g_)->absmax.x));
			// float gy = max(0, max(g.absmin_y - feet_y, feet_y - g.absmax_y));
			gy = qbi::max_ (0.0f, qbi::max_ (E (g_)->absmin.y - feet.y, feet.y - E (g_)->absmax.y));
			// if(gx * gx + gy * gy > VR_SGIB_STOMP_REACH * VR_SGIB_STOMP_REACH)
			t5 = gy * gy;
			if (((gx * gx) + t5) > 144.0f)
			{
				// continue;
				// vector away = (g.absmin + g.absmax) * 0.5 - feet;
			}
			else
			{
				away = ((E (g_)->absmin + E (g_)->absmax) * 0.5f) - feet;
				// away_z = 0;
				away.z = 0.0f;
				// VR_Gib_Burst(g, normalize(away) + '0 0 0.5');
				v0 = qbi::normalize (away) + glm::vec3 (0.0f, 0.0f, 0.5f);
				qc::VR_Gib_Burst (Ent (g_), v0);
				// n = n + 1;
				n = n + 1.0f;
				// }
			}
		}
		g_ = E (g_)->chain.ofs ();
	}
	// if(n > 0)
	if (n > 0.0f)
	{
		// dprint(sprintf("smallgib: %d popped underfoot (landed at %.0f u/s)\n", n, xSpeed));
		bi::dprint (bi::sprintf (qstr::smallgib_d_popped_underfoot_landed_at, n, xSpeed));
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_vr_sgib_ringid ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_sgib_ringid (F (OFS_PARM0));
}
void ArrayGet_vr_sgib_ring ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_sgib_ring (F (OFS_PARM0));
}
void ArraySet_vr_sgib_ringid ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_sgib_ringid (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_sgib_ring ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_sgib_ring (F (OFS_PARM0), I (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_vr_sgib_st_n ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_sgib_st_n (F (OFS_PARM0));
}
void ArraySet_vr_sgib_st_n ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_sgib_st_n (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_vr_sgib_st_v ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_sgib_st_v (F (OFS_PARM0));
}
void ArraySet_vr_sgib_st_v ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_sgib_st_v (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_vr_sgib_st_h ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_sgib_st_h (F (OFS_PARM0));
}
void ArraySet_vr_sgib_st_h ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_sgib_st_h (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_VR_SGIB_INFLICTORS ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_VR_SGIB_INFLICTORS (F (OFS_PARM0));
}
void ArrayGet_VR_SGIB_INFLICTOR_KINDS ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_VR_SGIB_INFLICTOR_KINDS (F (OFS_PARM0));
}
void ArrayGet_VR_SGIB_NAMES ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_VR_SGIB_NAMES (F (OFS_PARM0));
}
void ArrayGet_VR_SGIB_CDMG ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_VR_SGIB_CDMG (F (OFS_PARM0));
}
void VR_SmallGib_Precache ()
{
	float* const qg = qcvm->globals;
	qc::VR_SmallGib_Precache ();
	QCPP_DONEG ();
}
void VR_Gib_SquishSound ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Gib_SquishSound (F (OFS_PARM0)).id ();
}
void VR_Gib_Squish ()
{
	float* const qg = qcvm->globals;
	qc::VR_Gib_Squish (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_SmallGib_RockSize ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_SmallGib_RockSize ();
}
void VR_SmallGib_SlotLive ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_SmallGib_SlotLive (F (OFS_PARM0));
}
void VR_SmallGib_Count ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_SmallGib_Count ();
}
void VR_SmallGib_TrimOld ()
{
	float* const qg = qcvm->globals;
	qc::VR_SmallGib_TrimOld ();
	QCPP_DONEG ();
}
void VR_SmallGib_Compact ()
{
	float* const qg = qcvm->globals;
	qc::VR_SmallGib_Compact ();
	QCPP_DONEG ();
}
void VR_SmallGib_Remove ()
{
	float* const qg = qcvm->globals;
	qc::VR_SmallGib_Remove (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_SmallGib_MakeRoom ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_SmallGib_MakeRoom ();
}
void VR_SmallGib_Touch ()
{
	float* const qg = qcvm->globals;
	qc::VR_SmallGib_Touch ();
	QCPP_DONEG ();
}
void VR_SmallGib_Rigid ()
{
	float* const qg = qcvm->globals;
	qc::VR_SmallGib_Rigid (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_SmallGib_SpawnAs ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_SmallGib_SpawnAs (QV (OFS_PARM0), QV (OFS_PARM1), Ent (I (OFS_PARM2)), F (OFS_PARM3)).ofs ();
}
void VR_SmallGib_Spawn ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_SmallGib_Spawn (QV (OFS_PARM0), QV (OFS_PARM1), Ent (I (OFS_PARM2))).ofs ();
}
void VR_SmallGib_Tag ()
{
	float* const qg = qcvm->globals;
	qc::VR_SmallGib_Tag (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_SmallGib_Think ()
{
	float* const qg = qcvm->globals;
	qc::VR_SmallGib_Think (game::self ());
	QCPP_DONEG ();
}
void VR_SmallGib_Bleeds ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_SmallGib_Bleeds (Ent (I (OFS_PARM0)));
}
void VR_SmallGib_Mult ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_SmallGib_Mult (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_SmallGib_Times ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_SmallGib_Times (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_SmallGib_CarryMults ()
{
	float* const qg = qcvm->globals;
	qc::VR_SmallGib_CarryMults (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_SmallGib_Kind ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_SmallGib_Kind (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_SmallGib_KindName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_SmallGib_KindName (F (OFS_PARM0)).id ();
}
void VR_SmallGib_KindMult ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_SmallGib_KindMult (F (OFS_PARM0));
}
void VR_Corpse_DamageKind ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Corpse_DamageKind (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_Corpse_DamageKindName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Corpse_DamageKindName (F (OFS_PARM0)).id ();
}
void VR_Corpse_DamageKindMult ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Corpse_DamageKindMult (F (OFS_PARM0));
}
void VR_SmallGib_Situation ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_SmallGib_Situation (F (OFS_PARM0));
}
void VR_SmallGib_SitName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_SmallGib_SitName (F (OFS_PARM0)).id ();
}
void VR_SmallGib_SitMult ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_SmallGib_SitMult (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_SmallGib_Chance ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_SmallGib_Chance (F (OFS_PARM0));
}
void VR_SmallGib_Where ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_SmallGib_Where (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), QV (OFS_PARM2));
	QSETV (OFS_RETURN, r);
}
void VR_SmallGib_Fling ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_SmallGib_Fling (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3));
	QSETV (OFS_RETURN, r);
}
void VR_SmallGib_Tear ()
{
	float* const qg = qcvm->globals;
	qc::VR_SmallGib_Tear (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4));
	QCPP_DONEG ();
}
void VR_SmallGib_Roll ()
{
	float* const qg = qcvm->globals;
	qc::VR_SmallGib_Roll (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3), QV (OFS_PARM4));
	QCPP_DONEG ();
}
void VR_SmallGib_Hit ()
{
	float* const qg = qcvm->globals;
	qc::VR_SmallGib_Hit (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_SmallGib_BlastBegin ()
{
	float* const qg = qcvm->globals;
	qc::VR_SmallGib_BlastBegin (game::self ());
	QCPP_DONEG ();
}
void VR_SmallGib_Pellet ()
{
	float* const qg = qcvm->globals;
	qc::VR_SmallGib_Pellet (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_SmallGib_BlastEnd ()
{
	float* const qg = qcvm->globals;
	qc::VR_SmallGib_BlastEnd ();
	QCPP_DONEG ();
}
void VR_SmallGib_Gibbed ()
{
	float* const qg = qcvm->globals;
	qc::VR_SmallGib_Gibbed (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_SmallGib_Burst ()
{
	float* const qg = qcvm->globals;
	qc::VR_SmallGib_Burst (QV (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2), Ent (I (OFS_PARM3)));
	QCPP_DONEG ();
}
void VR_SmallGib_BurstOf ()
{
	float* const qg = qcvm->globals;
	qc::VR_SmallGib_BurstOf (QV (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), Ent (I (OFS_PARM4)));
	QCPP_DONEG ();
}
void VR_SmallGib_Brains ()
{
	float* const qg = qcvm->globals;
	qc::VR_SmallGib_Brains (QV (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2), Ent (I (OFS_PARM3)));
	QCPP_DONEG ();
}
void VR_SmallGib_Stomp ()
{
	float* const qg = qcvm->globals;
	qc::VR_SmallGib_Stomp (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
} // namespace qct
