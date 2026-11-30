// vr_walltorch.cpp -- the game code of QuakeC's vr_walltorch.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_walltorch.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
constexpr int vr_fire_spot = 9381;
constexpr int vr_fire_spot_large = 10149;
} // namespace g
namespace fld
{
constexpr int wt_hits = 1953;
constexpr int angles_x = 19;
constexpr int angles_z = 21;
constexpr int nextthink = 46;
constexpr int classname = 28;
constexpr int vr_flameprop = 1959;
} // namespace fld
namespace qb
{
constexpr int error = 9;
constexpr int sprintf = 65;
constexpr int modelpoint = 147;
constexpr int modelbounds = 201;
constexpr int setsize = 5;
constexpr int setmodel = 4;
constexpr int setorigin = 3;
constexpr int dprint = 22;
constexpr int particle2 = 67;
constexpr int makevectors = 2;
constexpr int findradius = 20;
constexpr int propvalue = 118;
constexpr int pointcontents = 36;
constexpr int find = 17;
constexpr int findflags = 304;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_WallTorch_IsTorch = 1657;
constexpr int VR_WallTorch_OnWall = 1658;
constexpr int VR_WallTorch_SetShootable = 1659;
constexpr int VR_WallTorch_Head = 1660;
constexpr int VR_WallTorch_Show = 1661;
constexpr int VR_WallTorch_Crackle = 1662;
constexpr int VR_WallTorch_Box = 1663;
constexpr int VR_WallTorch_Take = 1664;
constexpr int VR_WallTorch_HitDir = 1665;
constexpr int VR_WallTorch_MountOff = 1666;
constexpr int VR_WallTorch_KnockOff = 1667;
constexpr int VR_WallTorch_Shot = 1668;
constexpr int VR_WallTorch_GripFresh = 1669;
constexpr int VR_WallTorch_CanGrip = 1670;
constexpr int VR_WallTorch_Grip = 1671;
constexpr int VR_WallTorch_Handtouch = 1672;
constexpr int VR_WallTorch_StickDist = 1673;
constexpr int VR_WallTorch_NearHand = 1674;
constexpr int VR_WallTorch_GrabCandidate = 1675;
constexpr int VR_WallTorch_HandFrame = 1676;
constexpr int VR_WallTorch_ForceGrabbable = 1677;
constexpr int VR_WallTorch_StartDying = 1678;
constexpr int VR_WallTorch_GoOut = 1679;
constexpr int VR_WallTorch_Relight = 1680;
constexpr int VR_FireSpot = 1681;
constexpr int VR_AD_FireSpot = 1682;
constexpr int VR_FlameProp_Hot = 1683;
constexpr int VR_WallTorch_FireAt = 1684;
constexpr int VR_WallTorch_Think = 1685;
constexpr int VR_WallTorch_Used = 1686;
constexpr int VR_WallTorch_Touch = 1687;
constexpr int VR_FlameProp_Centre = 1688;
constexpr int VR_FlameProp_Think = 1689;
constexpr int VR_FlameProp_Touch = 1690;
constexpr int VR_WallTorch_LiveCrackle = 1691;
constexpr int VR_FlameProp_Setup = 1692;
constexpr int VR_WallTorch_Melee = 1693;
constexpr int VR_WallTorch_Setup = 1694;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_walltorch.qc:478
void ArraySet_vr_fire_spot (float indexs___, glm::vec3 value___)
{
	QCPP_ENTERF(24830, 2);
	// vector vr_fire_spot[256];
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
										G->vr_fire_spot[0] = value___;
										QCPP_LEAVE(); return;
									}
									if (indexs___ < 2.0f)
									{
										G->vr_fire_spot[1] = value___;
										QCPP_LEAVE(); return;
									}
									if (indexs___ < 3.0f)
									{
										G->vr_fire_spot[2] = value___;
										QCPP_LEAVE(); return;
									}
									if (indexs___ < 4.0f)
									{
										G->vr_fire_spot[3] = value___;
										QCPP_LEAVE(); return;
									}
								}
								if (indexs___ < 5.0f)
								{
									G->vr_fire_spot[4] = value___;
									QCPP_LEAVE(); return;
								}
								if (indexs___ < 6.0f)
								{
									G->vr_fire_spot[5] = value___;
									QCPP_LEAVE(); return;
								}
								if (indexs___ < 7.0f)
								{
									G->vr_fire_spot[6] = value___;
									QCPP_LEAVE(); return;
								}
								if (indexs___ < 8.0f)
								{
									G->vr_fire_spot[7] = value___;
									QCPP_LEAVE(); return;
								}
							}
							if (indexs___ < 13.0f)
							{
								if (indexs___ < 9.0f)
								{
									G->vr_fire_spot[8] = value___;
									QCPP_LEAVE(); return;
								}
								if (indexs___ < 10.0f)
								{
									G->vr_fire_spot[9] = value___;
									QCPP_LEAVE(); return;
								}
								if (indexs___ < 11.0f)
								{
									G->vr_fire_spot[10] = value___;
									QCPP_LEAVE(); return;
								}
								if (indexs___ < 12.0f)
								{
									G->vr_fire_spot[11] = value___;
									QCPP_LEAVE(); return;
								}
							}
							if (indexs___ < 13.0f)
							{
								G->vr_fire_spot[12] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 14.0f)
							{
								G->vr_fire_spot[13] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 15.0f)
							{
								G->vr_fire_spot[14] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 16.0f)
							{
								G->vr_fire_spot[15] = value___;
								QCPP_LEAVE(); return;
							}
						}
						if (indexs___ < 25.0f)
						{
							if (indexs___ < 21.0f)
							{
								if (indexs___ < 17.0f)
								{
									G->vr_fire_spot[16] = value___;
									QCPP_LEAVE(); return;
								}
								if (indexs___ < 18.0f)
								{
									G->vr_fire_spot[17] = value___;
									QCPP_LEAVE(); return;
								}
								if (indexs___ < 19.0f)
								{
									G->vr_fire_spot[18] = value___;
									QCPP_LEAVE(); return;
								}
								if (indexs___ < 20.0f)
								{
									G->vr_fire_spot[19] = value___;
									QCPP_LEAVE(); return;
								}
							}
							if (indexs___ < 21.0f)
							{
								G->vr_fire_spot[20] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 22.0f)
							{
								G->vr_fire_spot[21] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 23.0f)
							{
								G->vr_fire_spot[22] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 24.0f)
							{
								G->vr_fire_spot[23] = value___;
								QCPP_LEAVE(); return;
							}
						}
						if (indexs___ < 29.0f)
						{
							if (indexs___ < 25.0f)
							{
								G->vr_fire_spot[24] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 26.0f)
							{
								G->vr_fire_spot[25] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 27.0f)
							{
								G->vr_fire_spot[26] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 28.0f)
							{
								G->vr_fire_spot[27] = value___;
								QCPP_LEAVE(); return;
							}
						}
						if (indexs___ < 29.0f)
						{
							G->vr_fire_spot[28] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 30.0f)
						{
							G->vr_fire_spot[29] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 31.0f)
						{
							G->vr_fire_spot[30] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 32.0f)
						{
							G->vr_fire_spot[31] = value___;
							QCPP_LEAVE(); return;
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
									G->vr_fire_spot[32] = value___;
									QCPP_LEAVE(); return;
								}
								if (indexs___ < 34.0f)
								{
									G->vr_fire_spot[33] = value___;
									QCPP_LEAVE(); return;
								}
								if (indexs___ < 35.0f)
								{
									G->vr_fire_spot[34] = value___;
									QCPP_LEAVE(); return;
								}
								if (indexs___ < 36.0f)
								{
									G->vr_fire_spot[35] = value___;
									QCPP_LEAVE(); return;
								}
							}
							if (indexs___ < 37.0f)
							{
								G->vr_fire_spot[36] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 38.0f)
							{
								G->vr_fire_spot[37] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 39.0f)
							{
								G->vr_fire_spot[38] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 40.0f)
							{
								G->vr_fire_spot[39] = value___;
								QCPP_LEAVE(); return;
							}
						}
						if (indexs___ < 45.0f)
						{
							if (indexs___ < 41.0f)
							{
								G->vr_fire_spot[40] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 42.0f)
							{
								G->vr_fire_spot[41] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 43.0f)
							{
								G->vr_fire_spot[42] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 44.0f)
							{
								G->vr_fire_spot[43] = value___;
								QCPP_LEAVE(); return;
							}
						}
						if (indexs___ < 45.0f)
						{
							G->vr_fire_spot[44] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 46.0f)
						{
							G->vr_fire_spot[45] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 47.0f)
						{
							G->vr_fire_spot[46] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 48.0f)
						{
							G->vr_fire_spot[47] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 57.0f)
					{
						if (indexs___ < 53.0f)
						{
							if (indexs___ < 49.0f)
							{
								G->vr_fire_spot[48] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 50.0f)
							{
								G->vr_fire_spot[49] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 51.0f)
							{
								G->vr_fire_spot[50] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 52.0f)
							{
								G->vr_fire_spot[51] = value___;
								QCPP_LEAVE(); return;
							}
						}
						if (indexs___ < 53.0f)
						{
							G->vr_fire_spot[52] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 54.0f)
						{
							G->vr_fire_spot[53] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 55.0f)
						{
							G->vr_fire_spot[54] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 56.0f)
						{
							G->vr_fire_spot[55] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 61.0f)
					{
						if (indexs___ < 57.0f)
						{
							G->vr_fire_spot[56] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 58.0f)
						{
							G->vr_fire_spot[57] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 59.0f)
						{
							G->vr_fire_spot[58] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 60.0f)
						{
							G->vr_fire_spot[59] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 61.0f)
					{
						G->vr_fire_spot[60] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 62.0f)
					{
						G->vr_fire_spot[61] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 63.0f)
					{
						G->vr_fire_spot[62] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 64.0f)
					{
						G->vr_fire_spot[63] = value___;
						QCPP_LEAVE(); return;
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
									G->vr_fire_spot[64] = value___;
									QCPP_LEAVE(); return;
								}
								if (indexs___ < 66.0f)
								{
									G->vr_fire_spot[65] = value___;
									QCPP_LEAVE(); return;
								}
								if (indexs___ < 67.0f)
								{
									G->vr_fire_spot[66] = value___;
									QCPP_LEAVE(); return;
								}
								if (indexs___ < 68.0f)
								{
									G->vr_fire_spot[67] = value___;
									QCPP_LEAVE(); return;
								}
							}
							if (indexs___ < 69.0f)
							{
								G->vr_fire_spot[68] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 70.0f)
							{
								G->vr_fire_spot[69] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 71.0f)
							{
								G->vr_fire_spot[70] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 72.0f)
							{
								G->vr_fire_spot[71] = value___;
								QCPP_LEAVE(); return;
							}
						}
						if (indexs___ < 77.0f)
						{
							if (indexs___ < 73.0f)
							{
								G->vr_fire_spot[72] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 74.0f)
							{
								G->vr_fire_spot[73] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 75.0f)
							{
								G->vr_fire_spot[74] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 76.0f)
							{
								G->vr_fire_spot[75] = value___;
								QCPP_LEAVE(); return;
							}
						}
						if (indexs___ < 77.0f)
						{
							G->vr_fire_spot[76] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 78.0f)
						{
							G->vr_fire_spot[77] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 79.0f)
						{
							G->vr_fire_spot[78] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 80.0f)
						{
							G->vr_fire_spot[79] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 89.0f)
					{
						if (indexs___ < 85.0f)
						{
							if (indexs___ < 81.0f)
							{
								G->vr_fire_spot[80] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 82.0f)
							{
								G->vr_fire_spot[81] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 83.0f)
							{
								G->vr_fire_spot[82] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 84.0f)
							{
								G->vr_fire_spot[83] = value___;
								QCPP_LEAVE(); return;
							}
						}
						if (indexs___ < 85.0f)
						{
							G->vr_fire_spot[84] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 86.0f)
						{
							G->vr_fire_spot[85] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 87.0f)
						{
							G->vr_fire_spot[86] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 88.0f)
						{
							G->vr_fire_spot[87] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 93.0f)
					{
						if (indexs___ < 89.0f)
						{
							G->vr_fire_spot[88] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 90.0f)
						{
							G->vr_fire_spot[89] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 91.0f)
						{
							G->vr_fire_spot[90] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 92.0f)
						{
							G->vr_fire_spot[91] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 93.0f)
					{
						G->vr_fire_spot[92] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 94.0f)
					{
						G->vr_fire_spot[93] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 95.0f)
					{
						G->vr_fire_spot[94] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 96.0f)
					{
						G->vr_fire_spot[95] = value___;
						QCPP_LEAVE(); return;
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
								G->vr_fire_spot[96] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 98.0f)
							{
								G->vr_fire_spot[97] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 99.0f)
							{
								G->vr_fire_spot[98] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 100.0f)
							{
								G->vr_fire_spot[99] = value___;
								QCPP_LEAVE(); return;
							}
						}
						if (indexs___ < 101.0f)
						{
							G->vr_fire_spot[100] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 102.0f)
						{
							G->vr_fire_spot[101] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 103.0f)
						{
							G->vr_fire_spot[102] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 104.0f)
						{
							G->vr_fire_spot[103] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 109.0f)
					{
						if (indexs___ < 105.0f)
						{
							G->vr_fire_spot[104] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 106.0f)
						{
							G->vr_fire_spot[105] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 107.0f)
						{
							G->vr_fire_spot[106] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 108.0f)
						{
							G->vr_fire_spot[107] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 109.0f)
					{
						G->vr_fire_spot[108] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 110.0f)
					{
						G->vr_fire_spot[109] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 111.0f)
					{
						G->vr_fire_spot[110] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 112.0f)
					{
						G->vr_fire_spot[111] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 121.0f)
				{
					if (indexs___ < 117.0f)
					{
						if (indexs___ < 113.0f)
						{
							G->vr_fire_spot[112] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 114.0f)
						{
							G->vr_fire_spot[113] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 115.0f)
						{
							G->vr_fire_spot[114] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 116.0f)
						{
							G->vr_fire_spot[115] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 117.0f)
					{
						G->vr_fire_spot[116] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 118.0f)
					{
						G->vr_fire_spot[117] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 119.0f)
					{
						G->vr_fire_spot[118] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 120.0f)
					{
						G->vr_fire_spot[119] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 125.0f)
				{
					if (indexs___ < 121.0f)
					{
						G->vr_fire_spot[120] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 122.0f)
					{
						G->vr_fire_spot[121] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 123.0f)
					{
						G->vr_fire_spot[122] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 124.0f)
					{
						G->vr_fire_spot[123] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 125.0f)
				{
					G->vr_fire_spot[124] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 126.0f)
				{
					G->vr_fire_spot[125] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 127.0f)
				{
					G->vr_fire_spot[126] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 128.0f)
				{
					G->vr_fire_spot[127] = value___;
					QCPP_LEAVE(); return;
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
									G->vr_fire_spot[128] = value___;
									QCPP_LEAVE(); return;
								}
								if (indexs___ < 130.0f)
								{
									G->vr_fire_spot[129] = value___;
									QCPP_LEAVE(); return;
								}
								if (indexs___ < 131.0f)
								{
									G->vr_fire_spot[130] = value___;
									QCPP_LEAVE(); return;
								}
								if (indexs___ < 132.0f)
								{
									G->vr_fire_spot[131] = value___;
									QCPP_LEAVE(); return;
								}
							}
							if (indexs___ < 133.0f)
							{
								G->vr_fire_spot[132] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 134.0f)
							{
								G->vr_fire_spot[133] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 135.0f)
							{
								G->vr_fire_spot[134] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 136.0f)
							{
								G->vr_fire_spot[135] = value___;
								QCPP_LEAVE(); return;
							}
						}
						if (indexs___ < 141.0f)
						{
							if (indexs___ < 137.0f)
							{
								G->vr_fire_spot[136] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 138.0f)
							{
								G->vr_fire_spot[137] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 139.0f)
							{
								G->vr_fire_spot[138] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 140.0f)
							{
								G->vr_fire_spot[139] = value___;
								QCPP_LEAVE(); return;
							}
						}
						if (indexs___ < 141.0f)
						{
							G->vr_fire_spot[140] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 142.0f)
						{
							G->vr_fire_spot[141] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 143.0f)
						{
							G->vr_fire_spot[142] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 144.0f)
						{
							G->vr_fire_spot[143] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 153.0f)
					{
						if (indexs___ < 149.0f)
						{
							if (indexs___ < 145.0f)
							{
								G->vr_fire_spot[144] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 146.0f)
							{
								G->vr_fire_spot[145] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 147.0f)
							{
								G->vr_fire_spot[146] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 148.0f)
							{
								G->vr_fire_spot[147] = value___;
								QCPP_LEAVE(); return;
							}
						}
						if (indexs___ < 149.0f)
						{
							G->vr_fire_spot[148] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 150.0f)
						{
							G->vr_fire_spot[149] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 151.0f)
						{
							G->vr_fire_spot[150] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 152.0f)
						{
							G->vr_fire_spot[151] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 157.0f)
					{
						if (indexs___ < 153.0f)
						{
							G->vr_fire_spot[152] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 154.0f)
						{
							G->vr_fire_spot[153] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 155.0f)
						{
							G->vr_fire_spot[154] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 156.0f)
						{
							G->vr_fire_spot[155] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 157.0f)
					{
						G->vr_fire_spot[156] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 158.0f)
					{
						G->vr_fire_spot[157] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 159.0f)
					{
						G->vr_fire_spot[158] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 160.0f)
					{
						G->vr_fire_spot[159] = value___;
						QCPP_LEAVE(); return;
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
								G->vr_fire_spot[160] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 162.0f)
							{
								G->vr_fire_spot[161] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 163.0f)
							{
								G->vr_fire_spot[162] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 164.0f)
							{
								G->vr_fire_spot[163] = value___;
								QCPP_LEAVE(); return;
							}
						}
						if (indexs___ < 165.0f)
						{
							G->vr_fire_spot[164] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 166.0f)
						{
							G->vr_fire_spot[165] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 167.0f)
						{
							G->vr_fire_spot[166] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 168.0f)
						{
							G->vr_fire_spot[167] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 173.0f)
					{
						if (indexs___ < 169.0f)
						{
							G->vr_fire_spot[168] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 170.0f)
						{
							G->vr_fire_spot[169] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 171.0f)
						{
							G->vr_fire_spot[170] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 172.0f)
						{
							G->vr_fire_spot[171] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 173.0f)
					{
						G->vr_fire_spot[172] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 174.0f)
					{
						G->vr_fire_spot[173] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 175.0f)
					{
						G->vr_fire_spot[174] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 176.0f)
					{
						G->vr_fire_spot[175] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 185.0f)
				{
					if (indexs___ < 181.0f)
					{
						if (indexs___ < 177.0f)
						{
							G->vr_fire_spot[176] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 178.0f)
						{
							G->vr_fire_spot[177] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 179.0f)
						{
							G->vr_fire_spot[178] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 180.0f)
						{
							G->vr_fire_spot[179] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 181.0f)
					{
						G->vr_fire_spot[180] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 182.0f)
					{
						G->vr_fire_spot[181] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 183.0f)
					{
						G->vr_fire_spot[182] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 184.0f)
					{
						G->vr_fire_spot[183] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 189.0f)
				{
					if (indexs___ < 185.0f)
					{
						G->vr_fire_spot[184] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 186.0f)
					{
						G->vr_fire_spot[185] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 187.0f)
					{
						G->vr_fire_spot[186] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 188.0f)
					{
						G->vr_fire_spot[187] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 189.0f)
				{
					G->vr_fire_spot[188] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 190.0f)
				{
					G->vr_fire_spot[189] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 191.0f)
				{
					G->vr_fire_spot[190] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 192.0f)
				{
					G->vr_fire_spot[191] = value___;
					QCPP_LEAVE(); return;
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
								G->vr_fire_spot[192] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 194.0f)
							{
								G->vr_fire_spot[193] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 195.0f)
							{
								G->vr_fire_spot[194] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 196.0f)
							{
								G->vr_fire_spot[195] = value___;
								QCPP_LEAVE(); return;
							}
						}
						if (indexs___ < 197.0f)
						{
							G->vr_fire_spot[196] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 198.0f)
						{
							G->vr_fire_spot[197] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 199.0f)
						{
							G->vr_fire_spot[198] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 200.0f)
						{
							G->vr_fire_spot[199] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 205.0f)
					{
						if (indexs___ < 201.0f)
						{
							G->vr_fire_spot[200] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 202.0f)
						{
							G->vr_fire_spot[201] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 203.0f)
						{
							G->vr_fire_spot[202] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 204.0f)
						{
							G->vr_fire_spot[203] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 205.0f)
					{
						G->vr_fire_spot[204] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 206.0f)
					{
						G->vr_fire_spot[205] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 207.0f)
					{
						G->vr_fire_spot[206] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 208.0f)
					{
						G->vr_fire_spot[207] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 217.0f)
				{
					if (indexs___ < 213.0f)
					{
						if (indexs___ < 209.0f)
						{
							G->vr_fire_spot[208] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 210.0f)
						{
							G->vr_fire_spot[209] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 211.0f)
						{
							G->vr_fire_spot[210] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 212.0f)
						{
							G->vr_fire_spot[211] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 213.0f)
					{
						G->vr_fire_spot[212] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 214.0f)
					{
						G->vr_fire_spot[213] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 215.0f)
					{
						G->vr_fire_spot[214] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 216.0f)
					{
						G->vr_fire_spot[215] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 221.0f)
				{
					if (indexs___ < 217.0f)
					{
						G->vr_fire_spot[216] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 218.0f)
					{
						G->vr_fire_spot[217] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 219.0f)
					{
						G->vr_fire_spot[218] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 220.0f)
					{
						G->vr_fire_spot[219] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 221.0f)
				{
					G->vr_fire_spot[220] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 222.0f)
				{
					G->vr_fire_spot[221] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 223.0f)
				{
					G->vr_fire_spot[222] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 224.0f)
				{
					G->vr_fire_spot[223] = value___;
					QCPP_LEAVE(); return;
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
							G->vr_fire_spot[224] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 226.0f)
						{
							G->vr_fire_spot[225] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 227.0f)
						{
							G->vr_fire_spot[226] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 228.0f)
						{
							G->vr_fire_spot[227] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 229.0f)
					{
						G->vr_fire_spot[228] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 230.0f)
					{
						G->vr_fire_spot[229] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 231.0f)
					{
						G->vr_fire_spot[230] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 232.0f)
					{
						G->vr_fire_spot[231] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 237.0f)
				{
					if (indexs___ < 233.0f)
					{
						G->vr_fire_spot[232] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 234.0f)
					{
						G->vr_fire_spot[233] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 235.0f)
					{
						G->vr_fire_spot[234] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 236.0f)
					{
						G->vr_fire_spot[235] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 237.0f)
				{
					G->vr_fire_spot[236] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 238.0f)
				{
					G->vr_fire_spot[237] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 239.0f)
				{
					G->vr_fire_spot[238] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 240.0f)
				{
					G->vr_fire_spot[239] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 249.0f)
			{
				if (indexs___ < 245.0f)
				{
					if (indexs___ < 241.0f)
					{
						G->vr_fire_spot[240] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 242.0f)
					{
						G->vr_fire_spot[241] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 243.0f)
					{
						G->vr_fire_spot[242] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 244.0f)
					{
						G->vr_fire_spot[243] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 245.0f)
				{
					G->vr_fire_spot[244] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 246.0f)
				{
					G->vr_fire_spot[245] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 247.0f)
				{
					G->vr_fire_spot[246] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 248.0f)
				{
					G->vr_fire_spot[247] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 253.0f)
			{
				if (indexs___ < 249.0f)
				{
					G->vr_fire_spot[248] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 250.0f)
				{
					G->vr_fire_spot[249] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 251.0f)
				{
					G->vr_fire_spot[250] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 252.0f)
				{
					G->vr_fire_spot[251] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 253.0f)
			{
				G->vr_fire_spot[252] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 254.0f)
			{
				G->vr_fire_spot[253] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 255.0f)
			{
				G->vr_fire_spot[254] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 256.0f)
			{
				G->vr_fire_spot[255] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_walltorch.qc:479
void ArraySet_vr_fire_spot_large (float indexs___, float value___)
{
	QCPP_ENTERF(24831, 2);
	// float vr_fire_spot_large[256]; // 0 small flame2, 1 large flame2 (a brazier's), 2 a static wall torch, 3 a candle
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
										G->vr_fire_spot_large[0] = value___;
										QCPP_LEAVE(); return;
									}
									if (indexs___ < 2.0f)
									{
										G->vr_fire_spot_large[1] = value___;
										QCPP_LEAVE(); return;
									}
									if (indexs___ < 3.0f)
									{
										G->vr_fire_spot_large[2] = value___;
										QCPP_LEAVE(); return;
									}
									if (indexs___ < 4.0f)
									{
										G->vr_fire_spot_large[3] = value___;
										QCPP_LEAVE(); return;
									}
								}
								if (indexs___ < 5.0f)
								{
									G->vr_fire_spot_large[4] = value___;
									QCPP_LEAVE(); return;
								}
								if (indexs___ < 6.0f)
								{
									G->vr_fire_spot_large[5] = value___;
									QCPP_LEAVE(); return;
								}
								if (indexs___ < 7.0f)
								{
									G->vr_fire_spot_large[6] = value___;
									QCPP_LEAVE(); return;
								}
								if (indexs___ < 8.0f)
								{
									G->vr_fire_spot_large[7] = value___;
									QCPP_LEAVE(); return;
								}
							}
							if (indexs___ < 13.0f)
							{
								if (indexs___ < 9.0f)
								{
									G->vr_fire_spot_large[8] = value___;
									QCPP_LEAVE(); return;
								}
								if (indexs___ < 10.0f)
								{
									G->vr_fire_spot_large[9] = value___;
									QCPP_LEAVE(); return;
								}
								if (indexs___ < 11.0f)
								{
									G->vr_fire_spot_large[10] = value___;
									QCPP_LEAVE(); return;
								}
								if (indexs___ < 12.0f)
								{
									G->vr_fire_spot_large[11] = value___;
									QCPP_LEAVE(); return;
								}
							}
							if (indexs___ < 13.0f)
							{
								G->vr_fire_spot_large[12] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 14.0f)
							{
								G->vr_fire_spot_large[13] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 15.0f)
							{
								G->vr_fire_spot_large[14] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 16.0f)
							{
								G->vr_fire_spot_large[15] = value___;
								QCPP_LEAVE(); return;
							}
						}
						if (indexs___ < 25.0f)
						{
							if (indexs___ < 21.0f)
							{
								if (indexs___ < 17.0f)
								{
									G->vr_fire_spot_large[16] = value___;
									QCPP_LEAVE(); return;
								}
								if (indexs___ < 18.0f)
								{
									G->vr_fire_spot_large[17] = value___;
									QCPP_LEAVE(); return;
								}
								if (indexs___ < 19.0f)
								{
									G->vr_fire_spot_large[18] = value___;
									QCPP_LEAVE(); return;
								}
								if (indexs___ < 20.0f)
								{
									G->vr_fire_spot_large[19] = value___;
									QCPP_LEAVE(); return;
								}
							}
							if (indexs___ < 21.0f)
							{
								G->vr_fire_spot_large[20] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 22.0f)
							{
								G->vr_fire_spot_large[21] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 23.0f)
							{
								G->vr_fire_spot_large[22] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 24.0f)
							{
								G->vr_fire_spot_large[23] = value___;
								QCPP_LEAVE(); return;
							}
						}
						if (indexs___ < 29.0f)
						{
							if (indexs___ < 25.0f)
							{
								G->vr_fire_spot_large[24] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 26.0f)
							{
								G->vr_fire_spot_large[25] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 27.0f)
							{
								G->vr_fire_spot_large[26] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 28.0f)
							{
								G->vr_fire_spot_large[27] = value___;
								QCPP_LEAVE(); return;
							}
						}
						if (indexs___ < 29.0f)
						{
							G->vr_fire_spot_large[28] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 30.0f)
						{
							G->vr_fire_spot_large[29] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 31.0f)
						{
							G->vr_fire_spot_large[30] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 32.0f)
						{
							G->vr_fire_spot_large[31] = value___;
							QCPP_LEAVE(); return;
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
									G->vr_fire_spot_large[32] = value___;
									QCPP_LEAVE(); return;
								}
								if (indexs___ < 34.0f)
								{
									G->vr_fire_spot_large[33] = value___;
									QCPP_LEAVE(); return;
								}
								if (indexs___ < 35.0f)
								{
									G->vr_fire_spot_large[34] = value___;
									QCPP_LEAVE(); return;
								}
								if (indexs___ < 36.0f)
								{
									G->vr_fire_spot_large[35] = value___;
									QCPP_LEAVE(); return;
								}
							}
							if (indexs___ < 37.0f)
							{
								G->vr_fire_spot_large[36] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 38.0f)
							{
								G->vr_fire_spot_large[37] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 39.0f)
							{
								G->vr_fire_spot_large[38] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 40.0f)
							{
								G->vr_fire_spot_large[39] = value___;
								QCPP_LEAVE(); return;
							}
						}
						if (indexs___ < 45.0f)
						{
							if (indexs___ < 41.0f)
							{
								G->vr_fire_spot_large[40] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 42.0f)
							{
								G->vr_fire_spot_large[41] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 43.0f)
							{
								G->vr_fire_spot_large[42] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 44.0f)
							{
								G->vr_fire_spot_large[43] = value___;
								QCPP_LEAVE(); return;
							}
						}
						if (indexs___ < 45.0f)
						{
							G->vr_fire_spot_large[44] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 46.0f)
						{
							G->vr_fire_spot_large[45] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 47.0f)
						{
							G->vr_fire_spot_large[46] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 48.0f)
						{
							G->vr_fire_spot_large[47] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 57.0f)
					{
						if (indexs___ < 53.0f)
						{
							if (indexs___ < 49.0f)
							{
								G->vr_fire_spot_large[48] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 50.0f)
							{
								G->vr_fire_spot_large[49] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 51.0f)
							{
								G->vr_fire_spot_large[50] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 52.0f)
							{
								G->vr_fire_spot_large[51] = value___;
								QCPP_LEAVE(); return;
							}
						}
						if (indexs___ < 53.0f)
						{
							G->vr_fire_spot_large[52] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 54.0f)
						{
							G->vr_fire_spot_large[53] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 55.0f)
						{
							G->vr_fire_spot_large[54] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 56.0f)
						{
							G->vr_fire_spot_large[55] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 61.0f)
					{
						if (indexs___ < 57.0f)
						{
							G->vr_fire_spot_large[56] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 58.0f)
						{
							G->vr_fire_spot_large[57] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 59.0f)
						{
							G->vr_fire_spot_large[58] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 60.0f)
						{
							G->vr_fire_spot_large[59] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 61.0f)
					{
						G->vr_fire_spot_large[60] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 62.0f)
					{
						G->vr_fire_spot_large[61] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 63.0f)
					{
						G->vr_fire_spot_large[62] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 64.0f)
					{
						G->vr_fire_spot_large[63] = value___;
						QCPP_LEAVE(); return;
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
									G->vr_fire_spot_large[64] = value___;
									QCPP_LEAVE(); return;
								}
								if (indexs___ < 66.0f)
								{
									G->vr_fire_spot_large[65] = value___;
									QCPP_LEAVE(); return;
								}
								if (indexs___ < 67.0f)
								{
									G->vr_fire_spot_large[66] = value___;
									QCPP_LEAVE(); return;
								}
								if (indexs___ < 68.0f)
								{
									G->vr_fire_spot_large[67] = value___;
									QCPP_LEAVE(); return;
								}
							}
							if (indexs___ < 69.0f)
							{
								G->vr_fire_spot_large[68] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 70.0f)
							{
								G->vr_fire_spot_large[69] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 71.0f)
							{
								G->vr_fire_spot_large[70] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 72.0f)
							{
								G->vr_fire_spot_large[71] = value___;
								QCPP_LEAVE(); return;
							}
						}
						if (indexs___ < 77.0f)
						{
							if (indexs___ < 73.0f)
							{
								G->vr_fire_spot_large[72] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 74.0f)
							{
								G->vr_fire_spot_large[73] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 75.0f)
							{
								G->vr_fire_spot_large[74] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 76.0f)
							{
								G->vr_fire_spot_large[75] = value___;
								QCPP_LEAVE(); return;
							}
						}
						if (indexs___ < 77.0f)
						{
							G->vr_fire_spot_large[76] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 78.0f)
						{
							G->vr_fire_spot_large[77] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 79.0f)
						{
							G->vr_fire_spot_large[78] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 80.0f)
						{
							G->vr_fire_spot_large[79] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 89.0f)
					{
						if (indexs___ < 85.0f)
						{
							if (indexs___ < 81.0f)
							{
								G->vr_fire_spot_large[80] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 82.0f)
							{
								G->vr_fire_spot_large[81] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 83.0f)
							{
								G->vr_fire_spot_large[82] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 84.0f)
							{
								G->vr_fire_spot_large[83] = value___;
								QCPP_LEAVE(); return;
							}
						}
						if (indexs___ < 85.0f)
						{
							G->vr_fire_spot_large[84] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 86.0f)
						{
							G->vr_fire_spot_large[85] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 87.0f)
						{
							G->vr_fire_spot_large[86] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 88.0f)
						{
							G->vr_fire_spot_large[87] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 93.0f)
					{
						if (indexs___ < 89.0f)
						{
							G->vr_fire_spot_large[88] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 90.0f)
						{
							G->vr_fire_spot_large[89] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 91.0f)
						{
							G->vr_fire_spot_large[90] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 92.0f)
						{
							G->vr_fire_spot_large[91] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 93.0f)
					{
						G->vr_fire_spot_large[92] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 94.0f)
					{
						G->vr_fire_spot_large[93] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 95.0f)
					{
						G->vr_fire_spot_large[94] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 96.0f)
					{
						G->vr_fire_spot_large[95] = value___;
						QCPP_LEAVE(); return;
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
								G->vr_fire_spot_large[96] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 98.0f)
							{
								G->vr_fire_spot_large[97] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 99.0f)
							{
								G->vr_fire_spot_large[98] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 100.0f)
							{
								G->vr_fire_spot_large[99] = value___;
								QCPP_LEAVE(); return;
							}
						}
						if (indexs___ < 101.0f)
						{
							G->vr_fire_spot_large[100] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 102.0f)
						{
							G->vr_fire_spot_large[101] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 103.0f)
						{
							G->vr_fire_spot_large[102] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 104.0f)
						{
							G->vr_fire_spot_large[103] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 109.0f)
					{
						if (indexs___ < 105.0f)
						{
							G->vr_fire_spot_large[104] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 106.0f)
						{
							G->vr_fire_spot_large[105] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 107.0f)
						{
							G->vr_fire_spot_large[106] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 108.0f)
						{
							G->vr_fire_spot_large[107] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 109.0f)
					{
						G->vr_fire_spot_large[108] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 110.0f)
					{
						G->vr_fire_spot_large[109] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 111.0f)
					{
						G->vr_fire_spot_large[110] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 112.0f)
					{
						G->vr_fire_spot_large[111] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 121.0f)
				{
					if (indexs___ < 117.0f)
					{
						if (indexs___ < 113.0f)
						{
							G->vr_fire_spot_large[112] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 114.0f)
						{
							G->vr_fire_spot_large[113] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 115.0f)
						{
							G->vr_fire_spot_large[114] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 116.0f)
						{
							G->vr_fire_spot_large[115] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 117.0f)
					{
						G->vr_fire_spot_large[116] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 118.0f)
					{
						G->vr_fire_spot_large[117] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 119.0f)
					{
						G->vr_fire_spot_large[118] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 120.0f)
					{
						G->vr_fire_spot_large[119] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 125.0f)
				{
					if (indexs___ < 121.0f)
					{
						G->vr_fire_spot_large[120] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 122.0f)
					{
						G->vr_fire_spot_large[121] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 123.0f)
					{
						G->vr_fire_spot_large[122] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 124.0f)
					{
						G->vr_fire_spot_large[123] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 125.0f)
				{
					G->vr_fire_spot_large[124] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 126.0f)
				{
					G->vr_fire_spot_large[125] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 127.0f)
				{
					G->vr_fire_spot_large[126] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 128.0f)
				{
					G->vr_fire_spot_large[127] = value___;
					QCPP_LEAVE(); return;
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
									G->vr_fire_spot_large[128] = value___;
									QCPP_LEAVE(); return;
								}
								if (indexs___ < 130.0f)
								{
									G->vr_fire_spot_large[129] = value___;
									QCPP_LEAVE(); return;
								}
								if (indexs___ < 131.0f)
								{
									G->vr_fire_spot_large[130] = value___;
									QCPP_LEAVE(); return;
								}
								if (indexs___ < 132.0f)
								{
									G->vr_fire_spot_large[131] = value___;
									QCPP_LEAVE(); return;
								}
							}
							if (indexs___ < 133.0f)
							{
								G->vr_fire_spot_large[132] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 134.0f)
							{
								G->vr_fire_spot_large[133] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 135.0f)
							{
								G->vr_fire_spot_large[134] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 136.0f)
							{
								G->vr_fire_spot_large[135] = value___;
								QCPP_LEAVE(); return;
							}
						}
						if (indexs___ < 141.0f)
						{
							if (indexs___ < 137.0f)
							{
								G->vr_fire_spot_large[136] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 138.0f)
							{
								G->vr_fire_spot_large[137] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 139.0f)
							{
								G->vr_fire_spot_large[138] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 140.0f)
							{
								G->vr_fire_spot_large[139] = value___;
								QCPP_LEAVE(); return;
							}
						}
						if (indexs___ < 141.0f)
						{
							G->vr_fire_spot_large[140] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 142.0f)
						{
							G->vr_fire_spot_large[141] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 143.0f)
						{
							G->vr_fire_spot_large[142] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 144.0f)
						{
							G->vr_fire_spot_large[143] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 153.0f)
					{
						if (indexs___ < 149.0f)
						{
							if (indexs___ < 145.0f)
							{
								G->vr_fire_spot_large[144] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 146.0f)
							{
								G->vr_fire_spot_large[145] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 147.0f)
							{
								G->vr_fire_spot_large[146] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 148.0f)
							{
								G->vr_fire_spot_large[147] = value___;
								QCPP_LEAVE(); return;
							}
						}
						if (indexs___ < 149.0f)
						{
							G->vr_fire_spot_large[148] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 150.0f)
						{
							G->vr_fire_spot_large[149] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 151.0f)
						{
							G->vr_fire_spot_large[150] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 152.0f)
						{
							G->vr_fire_spot_large[151] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 157.0f)
					{
						if (indexs___ < 153.0f)
						{
							G->vr_fire_spot_large[152] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 154.0f)
						{
							G->vr_fire_spot_large[153] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 155.0f)
						{
							G->vr_fire_spot_large[154] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 156.0f)
						{
							G->vr_fire_spot_large[155] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 157.0f)
					{
						G->vr_fire_spot_large[156] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 158.0f)
					{
						G->vr_fire_spot_large[157] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 159.0f)
					{
						G->vr_fire_spot_large[158] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 160.0f)
					{
						G->vr_fire_spot_large[159] = value___;
						QCPP_LEAVE(); return;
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
								G->vr_fire_spot_large[160] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 162.0f)
							{
								G->vr_fire_spot_large[161] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 163.0f)
							{
								G->vr_fire_spot_large[162] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 164.0f)
							{
								G->vr_fire_spot_large[163] = value___;
								QCPP_LEAVE(); return;
							}
						}
						if (indexs___ < 165.0f)
						{
							G->vr_fire_spot_large[164] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 166.0f)
						{
							G->vr_fire_spot_large[165] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 167.0f)
						{
							G->vr_fire_spot_large[166] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 168.0f)
						{
							G->vr_fire_spot_large[167] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 173.0f)
					{
						if (indexs___ < 169.0f)
						{
							G->vr_fire_spot_large[168] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 170.0f)
						{
							G->vr_fire_spot_large[169] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 171.0f)
						{
							G->vr_fire_spot_large[170] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 172.0f)
						{
							G->vr_fire_spot_large[171] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 173.0f)
					{
						G->vr_fire_spot_large[172] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 174.0f)
					{
						G->vr_fire_spot_large[173] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 175.0f)
					{
						G->vr_fire_spot_large[174] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 176.0f)
					{
						G->vr_fire_spot_large[175] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 185.0f)
				{
					if (indexs___ < 181.0f)
					{
						if (indexs___ < 177.0f)
						{
							G->vr_fire_spot_large[176] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 178.0f)
						{
							G->vr_fire_spot_large[177] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 179.0f)
						{
							G->vr_fire_spot_large[178] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 180.0f)
						{
							G->vr_fire_spot_large[179] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 181.0f)
					{
						G->vr_fire_spot_large[180] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 182.0f)
					{
						G->vr_fire_spot_large[181] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 183.0f)
					{
						G->vr_fire_spot_large[182] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 184.0f)
					{
						G->vr_fire_spot_large[183] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 189.0f)
				{
					if (indexs___ < 185.0f)
					{
						G->vr_fire_spot_large[184] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 186.0f)
					{
						G->vr_fire_spot_large[185] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 187.0f)
					{
						G->vr_fire_spot_large[186] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 188.0f)
					{
						G->vr_fire_spot_large[187] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 189.0f)
				{
					G->vr_fire_spot_large[188] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 190.0f)
				{
					G->vr_fire_spot_large[189] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 191.0f)
				{
					G->vr_fire_spot_large[190] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 192.0f)
				{
					G->vr_fire_spot_large[191] = value___;
					QCPP_LEAVE(); return;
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
								G->vr_fire_spot_large[192] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 194.0f)
							{
								G->vr_fire_spot_large[193] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 195.0f)
							{
								G->vr_fire_spot_large[194] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 196.0f)
							{
								G->vr_fire_spot_large[195] = value___;
								QCPP_LEAVE(); return;
							}
						}
						if (indexs___ < 197.0f)
						{
							G->vr_fire_spot_large[196] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 198.0f)
						{
							G->vr_fire_spot_large[197] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 199.0f)
						{
							G->vr_fire_spot_large[198] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 200.0f)
						{
							G->vr_fire_spot_large[199] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 205.0f)
					{
						if (indexs___ < 201.0f)
						{
							G->vr_fire_spot_large[200] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 202.0f)
						{
							G->vr_fire_spot_large[201] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 203.0f)
						{
							G->vr_fire_spot_large[202] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 204.0f)
						{
							G->vr_fire_spot_large[203] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 205.0f)
					{
						G->vr_fire_spot_large[204] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 206.0f)
					{
						G->vr_fire_spot_large[205] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 207.0f)
					{
						G->vr_fire_spot_large[206] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 208.0f)
					{
						G->vr_fire_spot_large[207] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 217.0f)
				{
					if (indexs___ < 213.0f)
					{
						if (indexs___ < 209.0f)
						{
							G->vr_fire_spot_large[208] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 210.0f)
						{
							G->vr_fire_spot_large[209] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 211.0f)
						{
							G->vr_fire_spot_large[210] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 212.0f)
						{
							G->vr_fire_spot_large[211] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 213.0f)
					{
						G->vr_fire_spot_large[212] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 214.0f)
					{
						G->vr_fire_spot_large[213] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 215.0f)
					{
						G->vr_fire_spot_large[214] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 216.0f)
					{
						G->vr_fire_spot_large[215] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 221.0f)
				{
					if (indexs___ < 217.0f)
					{
						G->vr_fire_spot_large[216] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 218.0f)
					{
						G->vr_fire_spot_large[217] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 219.0f)
					{
						G->vr_fire_spot_large[218] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 220.0f)
					{
						G->vr_fire_spot_large[219] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 221.0f)
				{
					G->vr_fire_spot_large[220] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 222.0f)
				{
					G->vr_fire_spot_large[221] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 223.0f)
				{
					G->vr_fire_spot_large[222] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 224.0f)
				{
					G->vr_fire_spot_large[223] = value___;
					QCPP_LEAVE(); return;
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
							G->vr_fire_spot_large[224] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 226.0f)
						{
							G->vr_fire_spot_large[225] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 227.0f)
						{
							G->vr_fire_spot_large[226] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 228.0f)
						{
							G->vr_fire_spot_large[227] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 229.0f)
					{
						G->vr_fire_spot_large[228] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 230.0f)
					{
						G->vr_fire_spot_large[229] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 231.0f)
					{
						G->vr_fire_spot_large[230] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 232.0f)
					{
						G->vr_fire_spot_large[231] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 237.0f)
				{
					if (indexs___ < 233.0f)
					{
						G->vr_fire_spot_large[232] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 234.0f)
					{
						G->vr_fire_spot_large[233] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 235.0f)
					{
						G->vr_fire_spot_large[234] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 236.0f)
					{
						G->vr_fire_spot_large[235] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 237.0f)
				{
					G->vr_fire_spot_large[236] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 238.0f)
				{
					G->vr_fire_spot_large[237] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 239.0f)
				{
					G->vr_fire_spot_large[238] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 240.0f)
				{
					G->vr_fire_spot_large[239] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 249.0f)
			{
				if (indexs___ < 245.0f)
				{
					if (indexs___ < 241.0f)
					{
						G->vr_fire_spot_large[240] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 242.0f)
					{
						G->vr_fire_spot_large[241] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 243.0f)
					{
						G->vr_fire_spot_large[242] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 244.0f)
					{
						G->vr_fire_spot_large[243] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 245.0f)
				{
					G->vr_fire_spot_large[244] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 246.0f)
				{
					G->vr_fire_spot_large[245] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 247.0f)
				{
					G->vr_fire_spot_large[246] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 248.0f)
				{
					G->vr_fire_spot_large[247] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 253.0f)
			{
				if (indexs___ < 249.0f)
				{
					G->vr_fire_spot_large[248] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 250.0f)
				{
					G->vr_fire_spot_large[249] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 251.0f)
				{
					G->vr_fire_spot_large[250] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 252.0f)
				{
					G->vr_fire_spot_large[251] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 253.0f)
			{
				G->vr_fire_spot_large[252] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 254.0f)
			{
				G->vr_fire_spot_large[253] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 255.0f)
			{
				G->vr_fire_spot_large[254] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 256.0f)
			{
				G->vr_fire_spot_large[255] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_walltorch.qc:478
void ArrayGet_vr_fire_spot (float __indexg)
{
	QCPP_ENTERF(24832, 2);
	// vector vr_fire_spot[256];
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
									QCPP_RETURNG(g::vr_fire_spot); return;
								}
								if (__indexg < 2.0f)
								{
									QCPP_RETURNG(g::vr_fire_spot + 3); return;
								}
								if (__indexg < 3.0f)
								{
									QCPP_RETURNG(g::vr_fire_spot + 6); return;
								}
								if (__indexg < 4.0f)
								{
									QCPP_RETURNG(g::vr_fire_spot + 9); return;
								}
							}
							if (__indexg < 5.0f)
							{
								QCPP_RETURNG(g::vr_fire_spot + 12); return;
							}
							if (__indexg < 6.0f)
							{
								QCPP_RETURNG(g::vr_fire_spot + 15); return;
							}
							if (__indexg < 7.0f)
							{
								QCPP_RETURNG(g::vr_fire_spot + 18); return;
							}
							if (__indexg < 8.0f)
							{
								QCPP_RETURNG(g::vr_fire_spot + 21); return;
							}
						}
						if (__indexg < 13.0f)
						{
							if (__indexg < 9.0f)
							{
								QCPP_RETURNG(g::vr_fire_spot + 24); return;
							}
							if (__indexg < 10.0f)
							{
								QCPP_RETURNG(g::vr_fire_spot + 27); return;
							}
							if (__indexg < 11.0f)
							{
								QCPP_RETURNG(g::vr_fire_spot + 30); return;
							}
							if (__indexg < 12.0f)
							{
								QCPP_RETURNG(g::vr_fire_spot + 33); return;
							}
						}
						if (__indexg < 13.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 36); return;
						}
						if (__indexg < 14.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 39); return;
						}
						if (__indexg < 15.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 42); return;
						}
						if (__indexg < 16.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 45); return;
						}
					}
					if (__indexg < 25.0f)
					{
						if (__indexg < 21.0f)
						{
							if (__indexg < 17.0f)
							{
								QCPP_RETURNG(g::vr_fire_spot + 48); return;
							}
							if (__indexg < 18.0f)
							{
								QCPP_RETURNG(g::vr_fire_spot + 51); return;
							}
							if (__indexg < 19.0f)
							{
								QCPP_RETURNG(g::vr_fire_spot + 54); return;
							}
							if (__indexg < 20.0f)
							{
								QCPP_RETURNG(g::vr_fire_spot + 57); return;
							}
						}
						if (__indexg < 21.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 60); return;
						}
						if (__indexg < 22.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 63); return;
						}
						if (__indexg < 23.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 66); return;
						}
						if (__indexg < 24.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 69); return;
						}
					}
					if (__indexg < 29.0f)
					{
						if (__indexg < 25.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 72); return;
						}
						if (__indexg < 26.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 75); return;
						}
						if (__indexg < 27.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 78); return;
						}
						if (__indexg < 28.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 81); return;
						}
					}
					if (__indexg < 29.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 84); return;
					}
					if (__indexg < 30.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 87); return;
					}
					if (__indexg < 31.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 90); return;
					}
					if (__indexg < 32.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 93); return;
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
								QCPP_RETURNG(g::vr_fire_spot + 96); return;
							}
							if (__indexg < 34.0f)
							{
								QCPP_RETURNG(g::vr_fire_spot + 99); return;
							}
							if (__indexg < 35.0f)
							{
								QCPP_RETURNG(g::vr_fire_spot + 102); return;
							}
							if (__indexg < 36.0f)
							{
								QCPP_RETURNG(g::vr_fire_spot + 105); return;
							}
						}
						if (__indexg < 37.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 108); return;
						}
						if (__indexg < 38.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 111); return;
						}
						if (__indexg < 39.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 114); return;
						}
						if (__indexg < 40.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 117); return;
						}
					}
					if (__indexg < 45.0f)
					{
						if (__indexg < 41.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 120); return;
						}
						if (__indexg < 42.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 123); return;
						}
						if (__indexg < 43.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 126); return;
						}
						if (__indexg < 44.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 129); return;
						}
					}
					if (__indexg < 45.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 132); return;
					}
					if (__indexg < 46.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 135); return;
					}
					if (__indexg < 47.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 138); return;
					}
					if (__indexg < 48.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 141); return;
					}
				}
				if (__indexg < 57.0f)
				{
					if (__indexg < 53.0f)
					{
						if (__indexg < 49.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 144); return;
						}
						if (__indexg < 50.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 147); return;
						}
						if (__indexg < 51.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 150); return;
						}
						if (__indexg < 52.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 153); return;
						}
					}
					if (__indexg < 53.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 156); return;
					}
					if (__indexg < 54.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 159); return;
					}
					if (__indexg < 55.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 162); return;
					}
					if (__indexg < 56.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 165); return;
					}
				}
				if (__indexg < 61.0f)
				{
					if (__indexg < 57.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 168); return;
					}
					if (__indexg < 58.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 171); return;
					}
					if (__indexg < 59.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 174); return;
					}
					if (__indexg < 60.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 177); return;
					}
				}
				if (__indexg < 61.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 180); return;
				}
				if (__indexg < 62.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 183); return;
				}
				if (__indexg < 63.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 186); return;
				}
				if (__indexg < 64.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 189); return;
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
								QCPP_RETURNG(g::vr_fire_spot + 192); return;
							}
							if (__indexg < 66.0f)
							{
								QCPP_RETURNG(g::vr_fire_spot + 195); return;
							}
							if (__indexg < 67.0f)
							{
								QCPP_RETURNG(g::vr_fire_spot + 198); return;
							}
							if (__indexg < 68.0f)
							{
								QCPP_RETURNG(g::vr_fire_spot + 201); return;
							}
						}
						if (__indexg < 69.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 204); return;
						}
						if (__indexg < 70.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 207); return;
						}
						if (__indexg < 71.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 210); return;
						}
						if (__indexg < 72.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 213); return;
						}
					}
					if (__indexg < 77.0f)
					{
						if (__indexg < 73.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 216); return;
						}
						if (__indexg < 74.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 219); return;
						}
						if (__indexg < 75.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 222); return;
						}
						if (__indexg < 76.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 225); return;
						}
					}
					if (__indexg < 77.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 228); return;
					}
					if (__indexg < 78.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 231); return;
					}
					if (__indexg < 79.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 234); return;
					}
					if (__indexg < 80.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 237); return;
					}
				}
				if (__indexg < 89.0f)
				{
					if (__indexg < 85.0f)
					{
						if (__indexg < 81.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 240); return;
						}
						if (__indexg < 82.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 243); return;
						}
						if (__indexg < 83.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 246); return;
						}
						if (__indexg < 84.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 249); return;
						}
					}
					if (__indexg < 85.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 252); return;
					}
					if (__indexg < 86.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 255); return;
					}
					if (__indexg < 87.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 258); return;
					}
					if (__indexg < 88.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 261); return;
					}
				}
				if (__indexg < 93.0f)
				{
					if (__indexg < 89.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 264); return;
					}
					if (__indexg < 90.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 267); return;
					}
					if (__indexg < 91.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 270); return;
					}
					if (__indexg < 92.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 273); return;
					}
				}
				if (__indexg < 93.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 276); return;
				}
				if (__indexg < 94.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 279); return;
				}
				if (__indexg < 95.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 282); return;
				}
				if (__indexg < 96.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 285); return;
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
							QCPP_RETURNG(g::vr_fire_spot + 288); return;
						}
						if (__indexg < 98.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 291); return;
						}
						if (__indexg < 99.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 294); return;
						}
						if (__indexg < 100.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 297); return;
						}
					}
					if (__indexg < 101.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 300); return;
					}
					if (__indexg < 102.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 303); return;
					}
					if (__indexg < 103.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 306); return;
					}
					if (__indexg < 104.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 309); return;
					}
				}
				if (__indexg < 109.0f)
				{
					if (__indexg < 105.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 312); return;
					}
					if (__indexg < 106.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 315); return;
					}
					if (__indexg < 107.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 318); return;
					}
					if (__indexg < 108.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 321); return;
					}
				}
				if (__indexg < 109.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 324); return;
				}
				if (__indexg < 110.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 327); return;
				}
				if (__indexg < 111.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 330); return;
				}
				if (__indexg < 112.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 333); return;
				}
			}
			if (__indexg < 121.0f)
			{
				if (__indexg < 117.0f)
				{
					if (__indexg < 113.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 336); return;
					}
					if (__indexg < 114.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 339); return;
					}
					if (__indexg < 115.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 342); return;
					}
					if (__indexg < 116.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 345); return;
					}
				}
				if (__indexg < 117.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 348); return;
				}
				if (__indexg < 118.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 351); return;
				}
				if (__indexg < 119.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 354); return;
				}
				if (__indexg < 120.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 357); return;
				}
			}
			if (__indexg < 125.0f)
			{
				if (__indexg < 121.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 360); return;
				}
				if (__indexg < 122.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 363); return;
				}
				if (__indexg < 123.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 366); return;
				}
				if (__indexg < 124.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 369); return;
				}
			}
			if (__indexg < 125.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot + 372); return;
			}
			if (__indexg < 126.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot + 375); return;
			}
			if (__indexg < 127.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot + 378); return;
			}
			if (__indexg < 128.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot + 381); return;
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
								QCPP_RETURNG(g::vr_fire_spot + 384); return;
							}
							if (__indexg < 130.0f)
							{
								QCPP_RETURNG(g::vr_fire_spot + 387); return;
							}
							if (__indexg < 131.0f)
							{
								QCPP_RETURNG(g::vr_fire_spot + 390); return;
							}
							if (__indexg < 132.0f)
							{
								QCPP_RETURNG(g::vr_fire_spot + 393); return;
							}
						}
						if (__indexg < 133.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 396); return;
						}
						if (__indexg < 134.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 399); return;
						}
						if (__indexg < 135.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 402); return;
						}
						if (__indexg < 136.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 405); return;
						}
					}
					if (__indexg < 141.0f)
					{
						if (__indexg < 137.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 408); return;
						}
						if (__indexg < 138.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 411); return;
						}
						if (__indexg < 139.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 414); return;
						}
						if (__indexg < 140.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 417); return;
						}
					}
					if (__indexg < 141.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 420); return;
					}
					if (__indexg < 142.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 423); return;
					}
					if (__indexg < 143.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 426); return;
					}
					if (__indexg < 144.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 429); return;
					}
				}
				if (__indexg < 153.0f)
				{
					if (__indexg < 149.0f)
					{
						if (__indexg < 145.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 432); return;
						}
						if (__indexg < 146.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 435); return;
						}
						if (__indexg < 147.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 438); return;
						}
						if (__indexg < 148.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 441); return;
						}
					}
					if (__indexg < 149.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 444); return;
					}
					if (__indexg < 150.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 447); return;
					}
					if (__indexg < 151.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 450); return;
					}
					if (__indexg < 152.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 453); return;
					}
				}
				if (__indexg < 157.0f)
				{
					if (__indexg < 153.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 456); return;
					}
					if (__indexg < 154.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 459); return;
					}
					if (__indexg < 155.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 462); return;
					}
					if (__indexg < 156.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 465); return;
					}
				}
				if (__indexg < 157.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 468); return;
				}
				if (__indexg < 158.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 471); return;
				}
				if (__indexg < 159.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 474); return;
				}
				if (__indexg < 160.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 477); return;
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
							QCPP_RETURNG(g::vr_fire_spot + 480); return;
						}
						if (__indexg < 162.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 483); return;
						}
						if (__indexg < 163.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 486); return;
						}
						if (__indexg < 164.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 489); return;
						}
					}
					if (__indexg < 165.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 492); return;
					}
					if (__indexg < 166.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 495); return;
					}
					if (__indexg < 167.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 498); return;
					}
					if (__indexg < 168.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 501); return;
					}
				}
				if (__indexg < 173.0f)
				{
					if (__indexg < 169.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 504); return;
					}
					if (__indexg < 170.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 507); return;
					}
					if (__indexg < 171.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 510); return;
					}
					if (__indexg < 172.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 513); return;
					}
				}
				if (__indexg < 173.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 516); return;
				}
				if (__indexg < 174.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 519); return;
				}
				if (__indexg < 175.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 522); return;
				}
				if (__indexg < 176.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 525); return;
				}
			}
			if (__indexg < 185.0f)
			{
				if (__indexg < 181.0f)
				{
					if (__indexg < 177.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 528); return;
					}
					if (__indexg < 178.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 531); return;
					}
					if (__indexg < 179.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 534); return;
					}
					if (__indexg < 180.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 537); return;
					}
				}
				if (__indexg < 181.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 540); return;
				}
				if (__indexg < 182.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 543); return;
				}
				if (__indexg < 183.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 546); return;
				}
				if (__indexg < 184.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 549); return;
				}
			}
			if (__indexg < 189.0f)
			{
				if (__indexg < 185.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 552); return;
				}
				if (__indexg < 186.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 555); return;
				}
				if (__indexg < 187.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 558); return;
				}
				if (__indexg < 188.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 561); return;
				}
			}
			if (__indexg < 189.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot + 564); return;
			}
			if (__indexg < 190.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot + 567); return;
			}
			if (__indexg < 191.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot + 570); return;
			}
			if (__indexg < 192.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot + 573); return;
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
							QCPP_RETURNG(g::vr_fire_spot + 576); return;
						}
						if (__indexg < 194.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 579); return;
						}
						if (__indexg < 195.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 582); return;
						}
						if (__indexg < 196.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot + 585); return;
						}
					}
					if (__indexg < 197.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 588); return;
					}
					if (__indexg < 198.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 591); return;
					}
					if (__indexg < 199.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 594); return;
					}
					if (__indexg < 200.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 597); return;
					}
				}
				if (__indexg < 205.0f)
				{
					if (__indexg < 201.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 600); return;
					}
					if (__indexg < 202.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 603); return;
					}
					if (__indexg < 203.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 606); return;
					}
					if (__indexg < 204.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 609); return;
					}
				}
				if (__indexg < 205.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 612); return;
				}
				if (__indexg < 206.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 615); return;
				}
				if (__indexg < 207.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 618); return;
				}
				if (__indexg < 208.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 621); return;
				}
			}
			if (__indexg < 217.0f)
			{
				if (__indexg < 213.0f)
				{
					if (__indexg < 209.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 624); return;
					}
					if (__indexg < 210.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 627); return;
					}
					if (__indexg < 211.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 630); return;
					}
					if (__indexg < 212.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 633); return;
					}
				}
				if (__indexg < 213.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 636); return;
				}
				if (__indexg < 214.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 639); return;
				}
				if (__indexg < 215.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 642); return;
				}
				if (__indexg < 216.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 645); return;
				}
			}
			if (__indexg < 221.0f)
			{
				if (__indexg < 217.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 648); return;
				}
				if (__indexg < 218.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 651); return;
				}
				if (__indexg < 219.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 654); return;
				}
				if (__indexg < 220.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 657); return;
				}
			}
			if (__indexg < 221.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot + 660); return;
			}
			if (__indexg < 222.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot + 663); return;
			}
			if (__indexg < 223.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot + 666); return;
			}
			if (__indexg < 224.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot + 669); return;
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
						QCPP_RETURNG(g::vr_fire_spot + 672); return;
					}
					if (__indexg < 226.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 675); return;
					}
					if (__indexg < 227.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 678); return;
					}
					if (__indexg < 228.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot + 681); return;
					}
				}
				if (__indexg < 229.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 684); return;
				}
				if (__indexg < 230.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 687); return;
				}
				if (__indexg < 231.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 690); return;
				}
				if (__indexg < 232.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 693); return;
				}
			}
			if (__indexg < 237.0f)
			{
				if (__indexg < 233.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 696); return;
				}
				if (__indexg < 234.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 699); return;
				}
				if (__indexg < 235.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 702); return;
				}
				if (__indexg < 236.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 705); return;
				}
			}
			if (__indexg < 237.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot + 708); return;
			}
			if (__indexg < 238.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot + 711); return;
			}
			if (__indexg < 239.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot + 714); return;
			}
			if (__indexg < 240.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot + 717); return;
			}
		}
		if (__indexg < 249.0f)
		{
			if (__indexg < 245.0f)
			{
				if (__indexg < 241.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 720); return;
				}
				if (__indexg < 242.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 723); return;
				}
				if (__indexg < 243.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 726); return;
				}
				if (__indexg < 244.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot + 729); return;
				}
			}
			if (__indexg < 245.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot + 732); return;
			}
			if (__indexg < 246.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot + 735); return;
			}
			if (__indexg < 247.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot + 738); return;
			}
			if (__indexg < 248.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot + 741); return;
			}
		}
		if (__indexg < 253.0f)
		{
			if (__indexg < 249.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot + 744); return;
			}
			if (__indexg < 250.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot + 747); return;
			}
			if (__indexg < 251.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot + 750); return;
			}
			if (__indexg < 252.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot + 753); return;
			}
		}
		if (__indexg < 253.0f)
		{
			QCPP_RETURNG(g::vr_fire_spot + 756); return;
		}
		if (__indexg < 254.0f)
		{
			QCPP_RETURNG(g::vr_fire_spot + 759); return;
		}
		if (__indexg < 255.0f)
		{
			QCPP_RETURNG(g::vr_fire_spot + 762); return;
		}
		if (__indexg < 256.0f)
		{
			QCPP_RETURNG(g::vr_fire_spot + 765); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 256.0f));
	QCPP_RETURNG(g::vr_fire_spot + 765); return;
}

// vr_walltorch.qc:479
void ArrayGet_vr_fire_spot_large (float __indexg)
{
	QCPP_ENTERF(24833, 2);
	// float vr_fire_spot_large[256]; // 0 small flame2, 1 large flame2 (a brazier's), 2 a static wall torch, 3 a candle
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
									QCPP_RETURNG(g::vr_fire_spot_large); return;
								}
								if (__indexg < 2.0f)
								{
									QCPP_RETURNG(g::vr_fire_spot_large + 1); return;
								}
								if (__indexg < 3.0f)
								{
									QCPP_RETURNG(g::vr_fire_spot_large + 2); return;
								}
								if (__indexg < 4.0f)
								{
									QCPP_RETURNG(g::vr_fire_spot_large + 3); return;
								}
							}
							if (__indexg < 5.0f)
							{
								QCPP_RETURNG(g::vr_fire_spot_large + 4); return;
							}
							if (__indexg < 6.0f)
							{
								QCPP_RETURNG(g::vr_fire_spot_large + 5); return;
							}
							if (__indexg < 7.0f)
							{
								QCPP_RETURNG(g::vr_fire_spot_large + 6); return;
							}
							if (__indexg < 8.0f)
							{
								QCPP_RETURNG(g::vr_fire_spot_large + 7); return;
							}
						}
						if (__indexg < 13.0f)
						{
							if (__indexg < 9.0f)
							{
								QCPP_RETURNG(g::vr_fire_spot_large + 8); return;
							}
							if (__indexg < 10.0f)
							{
								QCPP_RETURNG(g::vr_fire_spot_large + 9); return;
							}
							if (__indexg < 11.0f)
							{
								QCPP_RETURNG(g::vr_fire_spot_large + 10); return;
							}
							if (__indexg < 12.0f)
							{
								QCPP_RETURNG(g::vr_fire_spot_large + 11); return;
							}
						}
						if (__indexg < 13.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 12); return;
						}
						if (__indexg < 14.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 13); return;
						}
						if (__indexg < 15.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 14); return;
						}
						if (__indexg < 16.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 15); return;
						}
					}
					if (__indexg < 25.0f)
					{
						if (__indexg < 21.0f)
						{
							if (__indexg < 17.0f)
							{
								QCPP_RETURNG(g::vr_fire_spot_large + 16); return;
							}
							if (__indexg < 18.0f)
							{
								QCPP_RETURNG(g::vr_fire_spot_large + 17); return;
							}
							if (__indexg < 19.0f)
							{
								QCPP_RETURNG(g::vr_fire_spot_large + 18); return;
							}
							if (__indexg < 20.0f)
							{
								QCPP_RETURNG(g::vr_fire_spot_large + 19); return;
							}
						}
						if (__indexg < 21.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 20); return;
						}
						if (__indexg < 22.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 21); return;
						}
						if (__indexg < 23.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 22); return;
						}
						if (__indexg < 24.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 23); return;
						}
					}
					if (__indexg < 29.0f)
					{
						if (__indexg < 25.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 24); return;
						}
						if (__indexg < 26.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 25); return;
						}
						if (__indexg < 27.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 26); return;
						}
						if (__indexg < 28.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 27); return;
						}
					}
					if (__indexg < 29.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 28); return;
					}
					if (__indexg < 30.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 29); return;
					}
					if (__indexg < 31.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 30); return;
					}
					if (__indexg < 32.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 31); return;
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
								QCPP_RETURNG(g::vr_fire_spot_large + 32); return;
							}
							if (__indexg < 34.0f)
							{
								QCPP_RETURNG(g::vr_fire_spot_large + 33); return;
							}
							if (__indexg < 35.0f)
							{
								QCPP_RETURNG(g::vr_fire_spot_large + 34); return;
							}
							if (__indexg < 36.0f)
							{
								QCPP_RETURNG(g::vr_fire_spot_large + 35); return;
							}
						}
						if (__indexg < 37.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 36); return;
						}
						if (__indexg < 38.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 37); return;
						}
						if (__indexg < 39.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 38); return;
						}
						if (__indexg < 40.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 39); return;
						}
					}
					if (__indexg < 45.0f)
					{
						if (__indexg < 41.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 40); return;
						}
						if (__indexg < 42.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 41); return;
						}
						if (__indexg < 43.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 42); return;
						}
						if (__indexg < 44.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 43); return;
						}
					}
					if (__indexg < 45.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 44); return;
					}
					if (__indexg < 46.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 45); return;
					}
					if (__indexg < 47.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 46); return;
					}
					if (__indexg < 48.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 47); return;
					}
				}
				if (__indexg < 57.0f)
				{
					if (__indexg < 53.0f)
					{
						if (__indexg < 49.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 48); return;
						}
						if (__indexg < 50.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 49); return;
						}
						if (__indexg < 51.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 50); return;
						}
						if (__indexg < 52.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 51); return;
						}
					}
					if (__indexg < 53.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 52); return;
					}
					if (__indexg < 54.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 53); return;
					}
					if (__indexg < 55.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 54); return;
					}
					if (__indexg < 56.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 55); return;
					}
				}
				if (__indexg < 61.0f)
				{
					if (__indexg < 57.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 56); return;
					}
					if (__indexg < 58.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 57); return;
					}
					if (__indexg < 59.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 58); return;
					}
					if (__indexg < 60.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 59); return;
					}
				}
				if (__indexg < 61.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 60); return;
				}
				if (__indexg < 62.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 61); return;
				}
				if (__indexg < 63.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 62); return;
				}
				if (__indexg < 64.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 63); return;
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
								QCPP_RETURNG(g::vr_fire_spot_large + 64); return;
							}
							if (__indexg < 66.0f)
							{
								QCPP_RETURNG(g::vr_fire_spot_large + 65); return;
							}
							if (__indexg < 67.0f)
							{
								QCPP_RETURNG(g::vr_fire_spot_large + 66); return;
							}
							if (__indexg < 68.0f)
							{
								QCPP_RETURNG(g::vr_fire_spot_large + 67); return;
							}
						}
						if (__indexg < 69.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 68); return;
						}
						if (__indexg < 70.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 69); return;
						}
						if (__indexg < 71.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 70); return;
						}
						if (__indexg < 72.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 71); return;
						}
					}
					if (__indexg < 77.0f)
					{
						if (__indexg < 73.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 72); return;
						}
						if (__indexg < 74.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 73); return;
						}
						if (__indexg < 75.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 74); return;
						}
						if (__indexg < 76.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 75); return;
						}
					}
					if (__indexg < 77.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 76); return;
					}
					if (__indexg < 78.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 77); return;
					}
					if (__indexg < 79.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 78); return;
					}
					if (__indexg < 80.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 79); return;
					}
				}
				if (__indexg < 89.0f)
				{
					if (__indexg < 85.0f)
					{
						if (__indexg < 81.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 80); return;
						}
						if (__indexg < 82.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 81); return;
						}
						if (__indexg < 83.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 82); return;
						}
						if (__indexg < 84.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 83); return;
						}
					}
					if (__indexg < 85.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 84); return;
					}
					if (__indexg < 86.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 85); return;
					}
					if (__indexg < 87.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 86); return;
					}
					if (__indexg < 88.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 87); return;
					}
				}
				if (__indexg < 93.0f)
				{
					if (__indexg < 89.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 88); return;
					}
					if (__indexg < 90.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 89); return;
					}
					if (__indexg < 91.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 90); return;
					}
					if (__indexg < 92.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 91); return;
					}
				}
				if (__indexg < 93.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 92); return;
				}
				if (__indexg < 94.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 93); return;
				}
				if (__indexg < 95.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 94); return;
				}
				if (__indexg < 96.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 95); return;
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
							QCPP_RETURNG(g::vr_fire_spot_large + 96); return;
						}
						if (__indexg < 98.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 97); return;
						}
						if (__indexg < 99.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 98); return;
						}
						if (__indexg < 100.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 99); return;
						}
					}
					if (__indexg < 101.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 100); return;
					}
					if (__indexg < 102.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 101); return;
					}
					if (__indexg < 103.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 102); return;
					}
					if (__indexg < 104.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 103); return;
					}
				}
				if (__indexg < 109.0f)
				{
					if (__indexg < 105.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 104); return;
					}
					if (__indexg < 106.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 105); return;
					}
					if (__indexg < 107.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 106); return;
					}
					if (__indexg < 108.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 107); return;
					}
				}
				if (__indexg < 109.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 108); return;
				}
				if (__indexg < 110.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 109); return;
				}
				if (__indexg < 111.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 110); return;
				}
				if (__indexg < 112.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 111); return;
				}
			}
			if (__indexg < 121.0f)
			{
				if (__indexg < 117.0f)
				{
					if (__indexg < 113.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 112); return;
					}
					if (__indexg < 114.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 113); return;
					}
					if (__indexg < 115.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 114); return;
					}
					if (__indexg < 116.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 115); return;
					}
				}
				if (__indexg < 117.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 116); return;
				}
				if (__indexg < 118.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 117); return;
				}
				if (__indexg < 119.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 118); return;
				}
				if (__indexg < 120.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 119); return;
				}
			}
			if (__indexg < 125.0f)
			{
				if (__indexg < 121.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 120); return;
				}
				if (__indexg < 122.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 121); return;
				}
				if (__indexg < 123.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 122); return;
				}
				if (__indexg < 124.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 123); return;
				}
			}
			if (__indexg < 125.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot_large + 124); return;
			}
			if (__indexg < 126.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot_large + 125); return;
			}
			if (__indexg < 127.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot_large + 126); return;
			}
			if (__indexg < 128.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot_large + 127); return;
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
								QCPP_RETURNG(g::vr_fire_spot_large + 128); return;
							}
							if (__indexg < 130.0f)
							{
								QCPP_RETURNG(g::vr_fire_spot_large + 129); return;
							}
							if (__indexg < 131.0f)
							{
								QCPP_RETURNG(g::vr_fire_spot_large + 130); return;
							}
							if (__indexg < 132.0f)
							{
								QCPP_RETURNG(g::vr_fire_spot_large + 131); return;
							}
						}
						if (__indexg < 133.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 132); return;
						}
						if (__indexg < 134.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 133); return;
						}
						if (__indexg < 135.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 134); return;
						}
						if (__indexg < 136.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 135); return;
						}
					}
					if (__indexg < 141.0f)
					{
						if (__indexg < 137.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 136); return;
						}
						if (__indexg < 138.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 137); return;
						}
						if (__indexg < 139.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 138); return;
						}
						if (__indexg < 140.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 139); return;
						}
					}
					if (__indexg < 141.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 140); return;
					}
					if (__indexg < 142.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 141); return;
					}
					if (__indexg < 143.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 142); return;
					}
					if (__indexg < 144.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 143); return;
					}
				}
				if (__indexg < 153.0f)
				{
					if (__indexg < 149.0f)
					{
						if (__indexg < 145.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 144); return;
						}
						if (__indexg < 146.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 145); return;
						}
						if (__indexg < 147.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 146); return;
						}
						if (__indexg < 148.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 147); return;
						}
					}
					if (__indexg < 149.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 148); return;
					}
					if (__indexg < 150.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 149); return;
					}
					if (__indexg < 151.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 150); return;
					}
					if (__indexg < 152.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 151); return;
					}
				}
				if (__indexg < 157.0f)
				{
					if (__indexg < 153.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 152); return;
					}
					if (__indexg < 154.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 153); return;
					}
					if (__indexg < 155.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 154); return;
					}
					if (__indexg < 156.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 155); return;
					}
				}
				if (__indexg < 157.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 156); return;
				}
				if (__indexg < 158.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 157); return;
				}
				if (__indexg < 159.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 158); return;
				}
				if (__indexg < 160.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 159); return;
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
							QCPP_RETURNG(g::vr_fire_spot_large + 160); return;
						}
						if (__indexg < 162.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 161); return;
						}
						if (__indexg < 163.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 162); return;
						}
						if (__indexg < 164.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 163); return;
						}
					}
					if (__indexg < 165.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 164); return;
					}
					if (__indexg < 166.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 165); return;
					}
					if (__indexg < 167.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 166); return;
					}
					if (__indexg < 168.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 167); return;
					}
				}
				if (__indexg < 173.0f)
				{
					if (__indexg < 169.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 168); return;
					}
					if (__indexg < 170.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 169); return;
					}
					if (__indexg < 171.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 170); return;
					}
					if (__indexg < 172.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 171); return;
					}
				}
				if (__indexg < 173.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 172); return;
				}
				if (__indexg < 174.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 173); return;
				}
				if (__indexg < 175.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 174); return;
				}
				if (__indexg < 176.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 175); return;
				}
			}
			if (__indexg < 185.0f)
			{
				if (__indexg < 181.0f)
				{
					if (__indexg < 177.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 176); return;
					}
					if (__indexg < 178.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 177); return;
					}
					if (__indexg < 179.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 178); return;
					}
					if (__indexg < 180.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 179); return;
					}
				}
				if (__indexg < 181.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 180); return;
				}
				if (__indexg < 182.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 181); return;
				}
				if (__indexg < 183.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 182); return;
				}
				if (__indexg < 184.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 183); return;
				}
			}
			if (__indexg < 189.0f)
			{
				if (__indexg < 185.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 184); return;
				}
				if (__indexg < 186.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 185); return;
				}
				if (__indexg < 187.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 186); return;
				}
				if (__indexg < 188.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 187); return;
				}
			}
			if (__indexg < 189.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot_large + 188); return;
			}
			if (__indexg < 190.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot_large + 189); return;
			}
			if (__indexg < 191.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot_large + 190); return;
			}
			if (__indexg < 192.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot_large + 191); return;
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
							QCPP_RETURNG(g::vr_fire_spot_large + 192); return;
						}
						if (__indexg < 194.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 193); return;
						}
						if (__indexg < 195.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 194); return;
						}
						if (__indexg < 196.0f)
						{
							QCPP_RETURNG(g::vr_fire_spot_large + 195); return;
						}
					}
					if (__indexg < 197.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 196); return;
					}
					if (__indexg < 198.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 197); return;
					}
					if (__indexg < 199.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 198); return;
					}
					if (__indexg < 200.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 199); return;
					}
				}
				if (__indexg < 205.0f)
				{
					if (__indexg < 201.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 200); return;
					}
					if (__indexg < 202.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 201); return;
					}
					if (__indexg < 203.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 202); return;
					}
					if (__indexg < 204.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 203); return;
					}
				}
				if (__indexg < 205.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 204); return;
				}
				if (__indexg < 206.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 205); return;
				}
				if (__indexg < 207.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 206); return;
				}
				if (__indexg < 208.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 207); return;
				}
			}
			if (__indexg < 217.0f)
			{
				if (__indexg < 213.0f)
				{
					if (__indexg < 209.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 208); return;
					}
					if (__indexg < 210.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 209); return;
					}
					if (__indexg < 211.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 210); return;
					}
					if (__indexg < 212.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 211); return;
					}
				}
				if (__indexg < 213.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 212); return;
				}
				if (__indexg < 214.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 213); return;
				}
				if (__indexg < 215.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 214); return;
				}
				if (__indexg < 216.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 215); return;
				}
			}
			if (__indexg < 221.0f)
			{
				if (__indexg < 217.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 216); return;
				}
				if (__indexg < 218.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 217); return;
				}
				if (__indexg < 219.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 218); return;
				}
				if (__indexg < 220.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 219); return;
				}
			}
			if (__indexg < 221.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot_large + 220); return;
			}
			if (__indexg < 222.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot_large + 221); return;
			}
			if (__indexg < 223.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot_large + 222); return;
			}
			if (__indexg < 224.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot_large + 223); return;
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
						QCPP_RETURNG(g::vr_fire_spot_large + 224); return;
					}
					if (__indexg < 226.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 225); return;
					}
					if (__indexg < 227.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 226); return;
					}
					if (__indexg < 228.0f)
					{
						QCPP_RETURNG(g::vr_fire_spot_large + 227); return;
					}
				}
				if (__indexg < 229.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 228); return;
				}
				if (__indexg < 230.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 229); return;
				}
				if (__indexg < 231.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 230); return;
				}
				if (__indexg < 232.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 231); return;
				}
			}
			if (__indexg < 237.0f)
			{
				if (__indexg < 233.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 232); return;
				}
				if (__indexg < 234.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 233); return;
				}
				if (__indexg < 235.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 234); return;
				}
				if (__indexg < 236.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 235); return;
				}
			}
			if (__indexg < 237.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot_large + 236); return;
			}
			if (__indexg < 238.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot_large + 237); return;
			}
			if (__indexg < 239.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot_large + 238); return;
			}
			if (__indexg < 240.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot_large + 239); return;
			}
		}
		if (__indexg < 249.0f)
		{
			if (__indexg < 245.0f)
			{
				if (__indexg < 241.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 240); return;
				}
				if (__indexg < 242.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 241); return;
				}
				if (__indexg < 243.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 242); return;
				}
				if (__indexg < 244.0f)
				{
					QCPP_RETURNG(g::vr_fire_spot_large + 243); return;
				}
			}
			if (__indexg < 245.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot_large + 244); return;
			}
			if (__indexg < 246.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot_large + 245); return;
			}
			if (__indexg < 247.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot_large + 246); return;
			}
			if (__indexg < 248.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot_large + 247); return;
			}
		}
		if (__indexg < 253.0f)
		{
			if (__indexg < 249.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot_large + 248); return;
			}
			if (__indexg < 250.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot_large + 249); return;
			}
			if (__indexg < 251.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot_large + 250); return;
			}
			if (__indexg < 252.0f)
			{
				QCPP_RETURNG(g::vr_fire_spot_large + 251); return;
			}
		}
		if (__indexg < 253.0f)
		{
			QCPP_RETURNG(g::vr_fire_spot_large + 252); return;
		}
		if (__indexg < 254.0f)
		{
			QCPP_RETURNG(g::vr_fire_spot_large + 253); return;
		}
		if (__indexg < 255.0f)
		{
			QCPP_RETURNG(g::vr_fire_spot_large + 254); return;
		}
		if (__indexg < 256.0f)
		{
			QCPP_RETURNG(g::vr_fire_spot_large + 255); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 256.0f));
	QCPP_RETURNG(g::vr_fire_spot_large + 255); return;
}


// vr_walltorch.qc:47
float VR_WallTorch_IsTorch (int t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_IsTorch, 3);
	// return t.classname == "light_torch_small_walltorch";
	return QCPP_SEQ(E(t)->classname, QSTR(55270, "light_torch_small_walltorch"));
}

// vr_walltorch.qc:52
float VR_WallTorch_OnWall (int t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_OnWall, 3);
	float t1 = F(80490); // (read before written on a path: the VM's slot)
	int t0;
	// return t.classname == "light_torch_small_walltorch" && t.wt_state == 0;
	t0 = QI(QCPP_SEQ(E(t)->classname, QSTR(55270, "light_torch_small_walltorch")));
	if (t0)
	{
		t1 = E(t)->wt_state == 0.0f;
	}
	return QF(t0) && t1;
}

// vr_walltorch.qc:70
void VR_WallTorch_SetShootable (int t, float xOn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_SetShootable, 1);
	// if(!xOn)
	if (!QI(xOn))
	{
		// t.takedamage = DAMAGE_NO;
		Ent (t).set (&qfields::takedamage, 0.0f);
		// t.health = 0;
		Ent (t).set (&qfields::health, 0.0f);
		// t.vr_shot_radius = 0;
		Ent (t).set (&qfields::vr_shot_radius, 0.0f);
		// return;
		return;
	}
	// t.takedamage = DAMAGE_YES; // (not DAMAGE_AIM: no monster aims its shots at a torch)
	Ent (t).set (&qfields::takedamage, G->TRUE_);
	// t.health = -1;             // (dead meat: it is never dealt any)
	Ent (t).set (&qfields::health, -1.0f);
	// t.vr_shot_radius = VR_WALLTORCH_SHOT_RADIUS;
	Ent (t).set (&qfields::vr_shot_radius, G->IID_EMPATHY_SHIELDS_);
	// };
}

// vr_walltorch.qc:89
glm::vec3 VR_WallTorch_Head (int t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_Head, 3);
	glm::vec3 v0;
	// if(t.wt_state == 0)
	if (E(t)->wt_state == 0.0f)
	{
		// return t.origin + '0 0 2';
		return E(t)->origin + glm::vec3(0.0f, 0.0f, 2.0f);
	}
	// return t.origin + modelpoint(t, t.angles, WT_HEAD);
	v0 = E(t)->origin;
	v0 = v0 + QBUILTINV(qb::modelpoint, t, E(t)->angles, G->WT_HEAD_);
	return v0;
}

// vr_walltorch.qc:99
void VR_WallTorch_Show (int t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_Show, 3);
	// if(t.wt_state == 0)
	if (E(t)->wt_state == 0.0f)
	{
		// t.frame = WT_WALL_FRAME;
		Ent (t).set (&qfields::frame, G->QVR_PARTICLE_PRESET_CONTACTSPARKS_);
		// t.skin = 0;
		Ent (t).set (&qfields::skin, 0.0f);
		// };
		return;
	}
	// else if(t.wt_fire > 0)
	if (E(t)->wt_fire > 0.0f)
	{
		// t.frame = max(1, min(WT_LEVELS, ceil(t.wt_fire * WT_LEVELS)));
		F(OFS_RETURN) = qbi::ceil(E(t)->wt_fire * G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
		F(OFS_RETURN) = qbi::min_(G->QVR_VRBITS0_MAINHAND_PREVGRABBING_, F(OFS_RETURN));
		F(OFS_RETURN) = qbi::max_(1.0f, F(OFS_RETURN));
		Ent (t).set (&qfields::frame, F(OFS_RETURN));
		// t.skin = 0;
		Ent (t).set (&qfields::skin, 0.0f);
		// };
		return;
	}
	// t.frame = 0;
	Ent (t).set (&qfields::frame, 0.0f);
	// t.skin = 1;
	Ent (t).set (&qfields::skin, 1.0f);
	// };
}

// vr_walltorch.qc:119
void VR_WallTorch_Crackle (int t, float xOn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_Crackle, 3);
	// if(xOn == t.wt_crackle)
	if (xOn == E(t)->wt_crackle)
	{
		// return;
		return;
	}
	// t.wt_crackle = xOn;
	Ent (t).set (&qfields::wt_crackle, xOn);
	// if(xOn)
	if (xOn != 0.0f)
	{
		// sound(t, CHAN_BODY, "ambience/fire1.wav", 0.5, ATTN_STATIC);
		qc::sound(t, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(55271, "ambience/fire1.wav"), 0.5f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// };
		return;
	}
	// sound(t, CHAN_BODY, "misc/null.wav", 0.5, ATTN_STATIC);
	qc::sound(t, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(54326, "misc/null.wav"), 0.5f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
}

// vr_walltorch.qc:141
void VR_WallTorch_Box (int t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_Box, 3);
	float i, ternary, ternary_77520, ternary_77521;
	glm::vec3 lo, hi, mn, mx, c, p;
	// vector lo = modelbounds(t, 0);
	lo = QBUILTINV(qb::modelbounds, t, 0.0f);
	// vector hi = modelbounds(t, 1);
	hi = QBUILTINV(qb::modelbounds, t, 1.0f);
	// vector mn = '0 0 0';
	mn = glm::vec3(0.0f, 0.0f, 0.0f);
	// vector mx = '0 0 0';
	mx = glm::vec3(0.0f, 0.0f, 0.0f);
	// for(i = 0; i < 8; ++i)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < 8.0f)) break;
		// c_x = (i & 1) ? hi_x : lo_x;
		if ((float)((int)i & (int)1.0f) != 0.0f)
		{
			ternary = hi.x;
		}
		else
		{
			ternary = lo.x;
		}
		c.x = ternary;
		// c_y = (i & 2) ? hi_y : lo_y;
		if ((float)((int)i & (int)2.0f) != 0.0f)
		{
			ternary_77520 = hi.y;
		}
		else
		{
			ternary_77520 = lo.y;
		}
		c.y = ternary_77520;
		// c_z = (i & 4) ? hi_z : lo_z;
		if ((float)((int)i & (int)4.0f) != 0.0f)
		{
			ternary_77521 = hi.z;
		}
		else
		{
			ternary_77521 = lo.z;
		}
		c.z = ternary_77521;
		// p = modelpoint(t, t.angles, c);
		p = QBUILTINV(qb::modelpoint, t, E(t)->angles, c);
		// if(i == 0)
		if (i == 0.0f)
		{
			// mn = p;
			mn = p;
			// mx = p;
			mx = p;
			// else
			// mn_x = min(mn_x, p_x);
		}
		else
		{
			mn.x = qbi::min_(mn.x, p.x);
			// mn_y = min(mn_y, p_y);
			mn.y = qbi::min_(mn.y, p.y);
			// mn_z = min(mn_z, p_z);
			mn.z = qbi::min_(mn.z, p.z);
			// mx_x = max(mx_x, p_x);
			mx.x = qbi::max_(mx.x, p.x);
			// mx_y = max(mx_y, p_y);
			mx.y = qbi::max_(mx.y, p.y);
			// mx_z = max(mx_z, p_z);
			mx.z = qbi::max_(mx.z, p.z);
			// }
		}
		i = i + 1.0f;
	}
	// setsize(t, mn, mx);
	QBUILTIN(qb::setsize, t, mn, mx);
	// };
}

// vr_walltorch.qc:175
void VR_WallTorch_Take (int t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_Take, 15);
	// t.wt_state = 1;
	Ent (t).set (&qfields::wt_state, 1.0f);
	// t.vr_mount = 0; // (off its wall, however: a hand, a hit, an impact)
	Ent (t).set (&qfields::vr_mount, 0.0f);
	// t.wt_hits = 0;
	Ent (t).set (&qfields::wt_hits, 0.0f);
	// t.wt_dying = 0;
	Ent (t).set (&qfields::wt_dying, 0.0f);
	// t.wt_fire = 1;
	Ent (t).set (&qfields::wt_fire, 1.0f);
	// t.wt_last = time;
	Ent (t).set (&qfields::wt_last, G->time);
	// setmodel(t, "progs/vrtorch.mdl");
	QBUILTIN(qb::setmodel, t, QSTR(55272, "progs/vrtorch.mdl"));
	// t.angles_x = 90; // upright as it hung (its +x up: an alias model's pitch is inverted)
	QSETF(t, fld::angles_x, 145795, 90.0f);
	// t.angles_z = 0;
	QSETF(t, fld::angles_z, 145797, 0.0f);
	// VR_WallTorch_Box(t);
	qc::VR_WallTorch_Box(t);
	// t.solid = SOLID_NOT_BUT_TOUCHABLE;
	Ent (t).set (&qfields::solid, G->AID_LAVA_NAILS_);
	// t.movetype = MOVETYPE_TOSS;
	Ent (t).set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// t.velocity = '0 0 0';
	Ent (t).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// t.touch = VR_WallTorch_Touch;
	Ent (t).set (&qfields::touch, G->VR_WallTorch_Touch);
	// t.handtouch = SUB_Null; // nothing to take (VR_Carry_Setup keeps it as carry_use)
	Ent (t).set (&qfields::handtouch, G->SUB_Null);
	// t.flags = t.flags | FL_FORCEGRABBABLE;
	Ent (t).set (&qfields::flags, (float)((int)E(t)->flags | (int)G->FL_FORCEGRABBABLE_));
	// t.throwhit = QVR_THROWHIT_HIT;
	Ent (t).set (&qfields::throwhit, G->TRUE_);
	// t.owner = world;
	Ent (t).set (&qfields::owner, G->world);
	// SetThrownWeaponDealDamage(t, FALSE);
	qc::SetThrownWeaponDealDamage(t, G->cVR_OffHand);
	// SetThrownWeaponDisappearOnHit(t, FALSE);
	qc::SetThrownWeaponDisappearOnHit(t, G->cVR_OffHand);
	// VR_Carry_Setup(t);
	qc::VR_Carry_Setup(t);
	// VR_WallTorch_SetShootable(t, FALSE); // (a taken torch is a prop: shots and missiles go past it as before)
	qc::VR_WallTorch_SetShootable(t, G->cVR_OffHand);
	// t.think = VR_WallTorch_Think;
	Ent (t).set (&qfields::think, G->VR_WallTorch_Think);
	// t.nextthink = time + 0.1;
	Ent (t).set (&qfields::nextthink, G->time + 0.100000001f);
	// VR_WallTorch_Show(t);
	qc::VR_WallTorch_Show(t);
	// sound(t, CHAN_AUTO, "vr/torch_pull.wav", 0.9, ATTN_NORM);
	qc::sound(t, G->cVR_OffHand, QSTR(55273, "vr/torch_pull.wav"), 0.899999976f, G->TRUE_);
	// VR_WallTorch_Crackle(t, TRUE);
	qc::VR_WallTorch_Crackle(t, G->TRUE_);
	// setorigin(t, t.origin);
	QBUILTIN(qb::setorigin, t, E(t)->origin);
	// };
}

// vr_walltorch.qc:219
glm::vec3 VR_WallTorch_HitDir (int t, int by)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_HitDir, 2);
	glm::vec3 vel, ternary, from, ternary_77510;
	// vector vel = by == world ? '0 0 0' : by.velocity;
	if (by == G->world.ofs ())
	{
		ternary = glm::vec3(0.0f, 0.0f, 0.0f);
	}
	else
	{
		ternary = E(by)->velocity;
	}
	vel = ternary;
	// if(vlen(vel) > VR_WALLTORCH_HIT_SPEED)
	if (qbi::vlen(vel) > G->FL_MONSTER_)
	{
		// return vel;
		return vel;
	}
	// vector from = (by.flags & FL_CLIENT) ? (by.origin + by.view_ofs) : 0.5 * (by.absmin + by.absmax);
	if ((float)((int)E(by)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		ternary_77510 = E(by)->origin + E(by)->view_ofs;
	}
	else
	{
		ternary_77510 = 0.5f * (E(by)->absmin + E(by)->absmax);
	}
	from = ternary_77510;
	// return t.origin - from;
	return E(t)->origin - from;
}

// vr_walltorch.qc:233
void VR_WallTorch_MountOff (int xBy, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_MountOff, 2);
	glm::vec3 ternary;
	bool t0;
	// VR_WallTorch_KnockOff(self, xBy, VR_Grenade_Is(xBy) ? xDir : VR_WallTorch_HitDir(self, xBy));
	t0 = qc::VR_Grenade_Is(xBy) != 0.0f;
	if (t0)
	{
		ternary = xDir;
	}
	else
	{
		ternary = qc::VR_WallTorch_HitDir(G->self.ofs (), xBy);
	}
	qc::VR_WallTorch_KnockOff(G->self.ofs (), xBy, ternary);
	// };
}

// vr_walltorch.qc:238
void VR_WallTorch_KnockOff (int t, int by, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_KnockOff, 2);
	float bySpeed, ternary_77516;
	int ternary, ternary_77514;
	glm::vec3 head, flat, away, ternary_77517, v0, v1;
	// vector head = VR_WallTorch_Head(t); // (on its wall: the foot of its flame)
	head = qc::VR_WallTorch_Head(t);
	// vector flat = dir;
	flat = dir;
	// flat_z = 0; // (it is on a wall: what sends it off is the way across the room; the up below is its coming out)
	flat.z = 0.0f;
	// vector away = normalize(flat);
	away = qbi::normalize(flat);
	// if(away == '0 0 0')
	if (qveq(away, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// away = '0 0 1'; // (nothing to aim at: it comes off straight up)
		away = glm::vec3(0.0f, 0.0f, 1.0f);
	}
	// by == world ? "a hit" : (by.classname != "" ? by.classname : by.model), away));
	if (by == G->world.ofs ())
	{
		ternary = QSTR(54632, "a hit");
	}
	else
	{
		if (QI(QCPP_SNE(E(by)->classname, QSTR(53425, ""))))
		{
			ternary_77514 = E(by)->classname.id ();
		}
		else
		{
			ternary_77514 = E(by)->model.id ();
		}
		ternary = ternary_77514;
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(55274, "walltorch: knocked off its wall by %s along %v\n"), ternary, away));
	// VR_WallTorch_Take(t); // (still lit: wt_fire 1; its wall light goes with its frame: vr_emissive.cpp walltorch::onWall)
	qc::VR_WallTorch_Take(t);
	// float bySpeed = by == world ? 0 : vlen(by.velocity);
	if (by == G->world.ofs ())
	{
		ternary_77516 = 0.0f;
	}
	else
	{
		ternary_77516 = qbi::vlen(E(by)->velocity);
	}
	bySpeed = ternary_77516;
	// t.velocity = away * VR_WALLTORCH_KNOCK_SPEED + '0 0 1' * VR_WALLTORCH_KNOCK_UP +
	v0 = (away * G->VR_WALLTORCH_KNOCK_SPEED_) + glm::vec3(0.0f, 0.0f, 70.0f);
	// (bySpeed > 0 ? normalize(by.velocity) * min(VR_WALLTORCH_CARRY_SPEED, bySpeed * 0.5) : '0 0 0');
	if (bySpeed > 0.0f)
	{
		QSETV(OFS_RETURN, qbi::normalize(E(by)->velocity));
		v1 = QV(OFS_RETURN);
		ternary_77517 = v1 * qbi::min_(G->MAX_CHARMER_DISTANCE_, bySpeed * 0.5f);
	}
	else
	{
		ternary_77517 = glm::vec3(0.0f, 0.0f, 0.0f);
	}
	Ent (t).set (&qfields::velocity, v0 + ternary_77517);
	// t.avelocity = '0 0 0';
	Ent (t).set (&qfields::avelocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// t.vr_spin = normalize(away + '0 0 1' * 0.5 + '1 1 0' * crandom()) * VR_WALLTORCH_KNOCK_SPIN;
	v0 = away + glm::vec3(0.0f, 0.0f, 0.5f);
	v1 = glm::vec3(1.0f, 1.0f, 0.0f) * qc::crandom();
	QSETV(OFS_RETURN, qbi::normalize(v0 + v1));
	Ent (t).set (&qfields::vr_spin, QV(OFS_RETURN) * G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// setorigin(t, t.origin);
	QBUILTIN(qb::setorigin, t, E(t)->origin);
	// sound(t, CHAN_AUTO, "vr/torch_hit.wav", 1.0, ATTN_NORM);
	qc::sound(t, G->cVR_OffHand, QSTR(55278, "vr/torch_hit.wav"), 1.0f, G->TRUE_);
	// particle2(head, away * 90, QVR_PARTICLE_PRESET_LAVASPIKE, 12); // embers off the hit
	QBUILTIN(qb::particle2, head, away * 90.0f, G->MOVETYPE_BOUNCE_, 12.0f);
	// particle2(head, away * 60, QVR_PARTICLE_PRESET_SPARKS, 6);
	QBUILTIN(qb::particle2, head, away * 60.0f, G->AID_LAVA_NAILS_, 6.0f);
	// };
}

// vr_walltorch.qc:270
float VR_WallTorch_Shot (int targ, int inflictor, int attacker, float damage, float xMelee)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_Shot, 2);
	float t0;
	int by;
	bool t1;
	// if(!cvar_hget(cvarh_vr_walltorch_shot) || damage <= 0)
	t0 = !qbi::cvar_hget(G->cvarh_vr_walltorch_shot);
	t1 = damage <= 0.0f;
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(xMelee && (attacker.flags & FL_CLIENT) && (hit_hand == cVR_MainHand || hit_hand == cVR_OffHand) &&
	t0 = xMelee != 0.0f;
	if (QI(t0))
	{
		t0 = (float)((int)E(attacker)->flags & (int)G->FL_CLIENT_);
	}
	t0 = (xMelee && t0) && ((G->hit_hand == G->TRUE_) || (G->hit_hand == G->cVR_OffHand));
	if (QI(t0))
	{
		// VR_WallTorch_CanGrip(targ, attacker, hit_hand))
		F(OFS_RETURN) = qc::VR_WallTorch_CanGrip(targ, attacker, G->hit_hand);
	}
	if (t0 && F(OFS_RETURN))
	{
		// VR_WallTorch_Grip(targ, attacker, hit_hand, "a blow with the grip closed");
		qc::VR_WallTorch_Grip(targ, attacker, G->hit_hand, QSTR(55279, "a blow with the grip closed"));
		// return TRUE;
		return G->TRUE_;
	}
	// entity by = inflictor;
	by = inflictor;
	// if(by == world || by == attacker)
	if ((by == G->world.ofs ()) || (by == attacker))
	{
		// by = attacker; // (a hitscan shot's damage comes from the player himself)
		by = attacker;
	}
	// VR_WallTorch_KnockOff(targ, by, VR_WallTorch_HitDir(targ, by));
	QSETV(OFS_RETURN, qc::VR_WallTorch_HitDir(targ, by));
	qc::VR_WallTorch_KnockOff(targ, by, QV(OFS_RETURN));
	// return TRUE;
	return G->TRUE_;
}

// vr_walltorch.qc:295
float VR_WallTorch_GripFresh (int xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_GripFresh, 3);
	float ternary, t0, t5;
	glm::vec3 vel, ternary_77505;
	bool t8;
	// if(VR_Carry_GripPressed(xPlayer, xHand))
	t0 = qc::VR_Carry_GripPressed(xPlayer, xHand) != 0.0f;
	if (QI(t0))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// if(!VR_HandGrabUtil_IsHandGrabbing(xPlayer, xHand) ||
	t5 = (!(!(float)((int)E(xPlayer)->vrbits0 & (int)G->FL_CLIENT_))) * (xHand != G->cVR_OffHand);
	t8 = !(float)((int)E(xPlayer)->vrbits0 & (int)G->VR_ATT_DAGGER_);
	t0 = !(t5 + ((!t8) * (xHand == G->cVR_OffHand)));
	if (!QI(t0))
	{
		// time - VR_HandGrabUtil_Impl_GetLastGrabTime(xPlayer, xHand) > cvar_hget(cvarh_vr_walltorch_grab_time) ||
		t5 = G->time - ((E(xPlayer)->mainhand_lastgrabtime * (xHand != G->cVR_OffHand)) + (E(xPlayer)->offhand_lastgrabtime * (xHand == G->cVR_OffHand)));
		t5 = t5 > qbi::cvar_hget(G->cvarh_vr_walltorch_grab_time);
	}
	t0 = t0 || t5;
	if (!QI(t0))
	{
		// VRHasBit(xPlayer.vrbits0, xHand == cVR_MainHand ? QVR_VRBITS0_MAINHAND_CLIMBING : QVR_VRBITS0_OFFHAND_CLIMBING))
		if (xHand == G->TRUE_)
		{
			ternary = G->SPAWNFLAG_SF_SILENT_WAKEUP_;
		}
		else
		{
			ternary = G->FL_FORCEGRABBABLE_;
		}
		t8 = !(!(float)((int)E(xPlayer)->vrbits0 & (int)ternary));
	}
	if (t0 || t8)
	{
		// return FALSE; // (not a hand holding a ledge)
		return 0.0f;
	}
	// vector vel = xHand == cVR_OffHand ? xPlayer.offhandvel : xPlayer.handvel; // (m/s: the controller's, in the play space)
	if (xHand == G->cVR_OffHand)
	{
		ternary_77505 = E(xPlayer)->offhandvel;
	}
	else
	{
		ternary_77505 = E(xPlayer)->handvel;
	}
	vel = ternary_77505;
	// return vlen(vel) < VR_WALLTORCH_PUNCH_SPEED;
	F(OFS_RETURN) = qbi::vlen(vel);
	return F(OFS_RETURN) < G->VR_MELEE_WRIST_POMMEL_;
}

// vr_walltorch.qc:312
float VR_WallTorch_CanGrip (int t, int xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_CanGrip, 3);
	float t0;
	// return t.wt_state == 0 && // (Item Pickup Mode Vanilla too: not a pickup)
	t0 = E(t)->wt_state == 0.0f;
	if (QI(t0))
	{
		// VR_WallTorch_GripFresh(xPlayer, xHand) && VR_Hand_Free(xPlayer, xHand, 0);
		F(OFS_RETURN) = qc::VR_WallTorch_GripFresh(xPlayer, xHand);
	}
	t0 = t0 && F(OFS_RETURN);
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VR_Hand_Free(xPlayer, xHand, 0.0f);
	}
	return t0 && F(OFS_RETURN);
}

// vr_walltorch.qc:320
void VR_WallTorch_Grip (int t, int xPlayer, float xHand, int xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_Grip, 2);
	// VR_WallTorch_Take(t);
	qc::VR_WallTorch_Take(t);
	// vr_carry_quiet = TRUE;
	G->vr_carry_quiet = G->TRUE_;
	// VR_Carry_Start(xPlayer, xHand, t);
	qc::VR_Carry_Start(xPlayer, xHand, t);
	// vr_carry_quiet = FALSE;
	G->vr_carry_quiet = G->cVR_OffHand;
	// dprint(sprintf("walltorch: taken immediately (%s)\n", xHow));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(55280, "walltorch: taken immediately (%s)\n"), xHow));
	// };
}

// vr_walltorch.qc:331
void VR_WallTorch_Handtouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_Handtouch, 3);
	float hand;
	int t0;
	// if(other.classname != "player" || VRIsTouchingHandFake(other))
	t0 = QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player")));
	if (!t0)
	{
		F(OFS_RETURN) = qc::VRIsTouchingHandFake(G->other.ofs ());
	}
	if (QF(t0) || F(OFS_RETURN))
	{
		// return;
		return;
	}
	// float hand = VRGetTouchingHand(other);
	hand = qc::VRGetTouchingHand(G->other.ofs ());
	// if(VR_WallTorch_CanGrip(self, other, hand))
	t0 = QI(qc::VR_WallTorch_CanGrip(G->self.ofs (), G->other.ofs (), hand) != 0.0f);
	if (t0)
	{
		// VR_WallTorch_Grip(self, other, hand, "touched");
		qc::VR_WallTorch_Grip(G->self.ofs (), G->other.ofs (), hand, QSTR(54656, "touched"));
	}
	// };
}

// vr_walltorch.qc:351
float VR_WallTorch_StickDist (int t, glm::vec3 xAt)
{
	const FnFrame frame (fnum::VR_WallTorch_StickDist, 7);
	float t0;
	glm::vec3 p;
	// vector p = t.origin;
	p = E(t)->origin;
	// p_z = min(t.origin_z + 3, max(t.origin_z - 14, xAt_z));
	t0 = E(t)->origin.z + 3.0f;
	p.z = qbi::min_(t0, qbi::max_(E(t)->origin.z - 14.0f, xAt.z));
	// return vlen(xAt - p);
	return qbi::vlen(xAt - p);
}

// vr_walltorch.qc:358
int VR_WallTorch_NearHand (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_NearHand, 2);
	const Ent self = game::self ();
	float t3 = F(80498); // (read before written on a path: the VM's slot)
	float reach, bestD, d, t0, t2;
	int best, t;
	glm::vec3 hand, oldForward, oldRight, oldUp, fist;
	// float reach = max(0, cvar_hget(cvarh_vr_walltorch_reach)) * VRMetersToUnits() / 100;
	t0 = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_walltorch_reach));
	t0 = t0 * qc::VRMetersToUnits();
	reach = t0 / 100.0f;
	// if(reach <= 0)
	if (reach <= 0.0f)
	{
		// return world;
		return G->world.ofs ();
	}
	// vector hand = VRGetHandPos(xHand);
	hand = (self->handpos * float(xHand != G->cVR_OffHand)) + (self->offhandpos * float(xHand == G->cVR_OffHand));
	// vector oldForward = v_forward, oldRight = v_right, oldUp = v_up; // (the caller's, kept)
	oldForward = G->v_forward;
	oldRight = G->v_right;
	oldUp = G->v_up;
	// makevectors(VRGetHandRot(xHand));
	QBUILTIN(qb::makevectors, (self->handrot * float(xHand != G->cVR_OffHand)) + (self->offhandrot * float(xHand == G->cVR_OffHand)));
	// vector fist = hand + v_forward * (VR_WALLTORCH_FIST_MIDDLE * VRMetersToUnits());
	F(OFS_RETURN) = qc::VRMetersToUnits();
	fist = hand + (G->v_forward * (G->VR_WALLTORCH_FIST_MIDDLE_ * F(OFS_RETURN)));
	// v_forward = oldForward;
	G->v_forward = oldForward;
	// v_right = oldRight;
	G->v_right = oldRight;
	// v_up = oldUp;
	G->v_up = oldUp;
	// entity best = world;
	best = G->world.ofs ();
	// float bestD = reach;
	bestD = reach;
	// entity t = findradius(hand, reach + 20);
	t = QBUILTINI(qb::findradius, hand, reach + 20.0f);
	// while(t != world)
	for (;;)
	{
		frame.loop (2);
		if (!(t != G->world.ofs ())) break;
		// if(t.classname == "light_torch_small_walltorch" && t.wt_state == 0)
		t2 = QCPP_SEQ(E(t)->classname, QSTR(55270, "light_torch_small_walltorch"));
		if (QI(t2))
		{
			t3 = E(t)->wt_state == 0.0f;
		}
		if (t2 && t3)
		{
			// float d = min(VR_WallTorch_StickDist(t, hand), VR_WallTorch_StickDist(t, fist));
			F(OFS_RETURN) = qc::VR_WallTorch_StickDist(t, hand);
			t2 = F(OFS_RETURN);
			F(OFS_RETURN) = qc::VR_WallTorch_StickDist(t, fist);
			d = qbi::min_(t2, F(OFS_RETURN));
			// if(d <= bestD)
			if (d <= bestD)
			{
				// bestD = d;
				bestD = d;
				// best = t;
				best = t;
			}
			// t = t.chain;
		}
		t = E(t)->chain.ofs ();
	}
	// }
	// vr_wt_near_dist = bestD * 100 / VRMetersToUnits();
	t2 = bestD * 100.0f;
	G->vr_wt_near_dist = t2 / qc::VRMetersToUnits();
	// return best;
	return best;
}

// vr_walltorch.qc:394
float VR_WallTorch_GrabCandidate (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_GrabCandidate, 3);
	const Ent self = game::self ();
	float t1 = F(80498); // (read before written on a path: the VM's slot)
	float t0;
	int t;
	// if(self.health <= 0 || !VR_WallTorch_GripFresh(self, xHand) ||
	t0 = self->health <= 0.0f;
	if (!QI(t0))
	{
		t1 = !qc::VR_WallTorch_GripFresh(G->self.ofs (), xHand);
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		// !VR_Hand_Free(self, xHand, 0))
		t1 = !qc::VR_Hand_Free(G->self.ofs (), xHand, 0.0f);
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// entity t = VR_WallTorch_NearHand(xHand);
	t = qc::VR_WallTorch_NearHand(xHand);
	// if(t == world || !VR_WallTorch_CanGrip(t, self, xHand))
	if (t == G->world.ofs () || !qc::VR_WallTorch_CanGrip(t, G->self.ofs (), xHand))
	{
		// return FALSE;
		return 0.0f;
	}
	// vr_grab_ent = t;
	G->vr_grab_ent = Ent (t);
	// vr_grab_dist = vr_wt_near_dist * VRMetersToUnits() / 100;
	F(OFS_RETURN) = qc::VRMetersToUnits();
	G->vr_grab_dist = (G->vr_wt_near_dist * F(OFS_RETURN)) / 100.0f;
	// return TRUE;
	return G->TRUE_;
}

// vr_walltorch.qc:413
void VR_WallTorch_HandFrame (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_HandFrame, 3);
	const Ent self = game::self ();
	float t0, t4;
	glm::vec3 ternary;
	// if(VR_Grab_Answers(xHand, VR_GRAB_TORCH))
	t0 = qc::VR_Grab_Answers(xHand, G->IID_HORN_OF_CONJURING_) != 0.0f;
	if (QI(t0))
	{
		// VR_WallTorch_Grip(vr_grab_ent, self, xHand, sprintf("near, %.1f cm; %.2f s after the press, the hand at %.1f m/s", vr_wt_near_dist, time - VR_HandGrabUtil_Impl_
		t4 = G->time - ((self->mainhand_lastgrabtime * (xHand != G->cVR_OffHand)) + (self->offhand_lastgrabtime * (xHand == G->cVR_OffHand)));
		if (xHand == G->cVR_OffHand)
		{
			ternary = self->offhandvel;
		}
		else
		{
			ternary = self->handvel;
		}
		F(OFS_RETURN) = qbi::vlen(ternary);
		QBUILTIN(qb::sprintf, QSTR(55281, "near, %.1f cm; %.2f s after the press, the hand at %.1f m/s"), G->vr_wt_near_dist, t4, F(OFS_RETURN));
		qc::VR_WallTorch_Grip(G->vr_grab_ent.ofs (), G->self.ofs (), xHand, QI(F(OFS_RETURN)));
	}
	// };
}

// vr_walltorch.qc:422
float VR_WallTorch_ForceGrabbable (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_ForceGrabbable, 2);
	float t1 = F(77501); // (read before written on a path: the VM's slot)
	float t0;
	bool t2;
	// if(!cvar_hget(cvarh_vr_walltorch_forcegrab) || !propvalue(e, "forcegrab"))
	t0 = !qbi::cvar_hget(G->cvarh_vr_walltorch_forcegrab);
	if (!QI(t0))
	{
		t1 = !QBUILTINF(qb::propvalue, e, QSTR(54164, "forcegrab"));
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(e.wt_state == 0)
	if (E(e)->wt_state == 0.0f)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// return e.solid != SOLID_NOT && e.carry_player == world &&
	t0 = E(e)->solid != G->cVR_OffHand;
	if (QI(t0))
	{
		t1 = E(e)->carry_player == G->world;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// ((e.flags & FL_ONGROUND) || vlen(e.velocity) < 300);
		t1 = (float)((int)E(e)->flags & (int)G->FL_ONGROUND_);
		t2 = t1 != 0.0f;
		if (!t2)
		{
			t2 = qbi::vlen(E(e)->velocity) < 300.0f;
		}
		t1 = t1 || t2;
	}
	return t0 && t1;
}

// vr_walltorch.qc:439
void VR_WallTorch_StartDying (int t, float xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_StartDying, 3);
	float t0;
	int ternary;
	// if(t.wt_fire <= 0 || t.wt_dying >= xWhy)
	if (E(t)->wt_fire <= 0.0f || E(t)->wt_dying >= xWhy)
	{
		// return;
		return;
	}
	// t.wt_dying = xWhy;
	Ent (t).set (&qfields::wt_dying, xWhy);
	// dprint(sprintf("walltorch: dying (%s) at %.2f s, fire %.2f, gone in %.1f s\n", xWhy == 2 ? "its blows spent" : "let go of", time,
	if (xWhy == 2.0f)
	{
		ternary = QSTR(55283, "its blows spent");
	}
	else
	{
		ternary = QSTR(55284, "let go of");
		// t.wt_fire, t.wt_fire * cvar_hget(cvarh_vr_walltorch_die_time)));
	}
	t0 = E(t)->wt_fire;
	t0 = t0 * qbi::cvar_hget(G->cvarh_vr_walltorch_die_time);
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(55282, "walltorch: dying (%s) at %.2f s, fire %.2f, gone in %.1f s\n"), ternary, G->time, E(t)->wt_fire, t0));
	// };
}

// vr_walltorch.qc:450
void VR_WallTorch_GoOut (int t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_GoOut, 9);
	// t.wt_fire = 0;
	Ent (t).set (&qfields::wt_fire, 0.0f);
	// t.wt_dying = 0;
	Ent (t).set (&qfields::wt_dying, 0.0f);
	// t.wt_out_time = time;
	Ent (t).set (&qfields::wt_out_time, G->time);
	// VR_WallTorch_Crackle(t, FALSE);
	qc::VR_WallTorch_Crackle(t, G->cVR_OffHand);
	// sound(t, CHAN_AUTO, "vr/torch_out.wav", 0.8, ATTN_NORM);
	qc::sound(t, G->cVR_OffHand, QSTR(55285, "vr/torch_out.wav"), 0.800000012f, G->TRUE_);
	// particle2(VR_WallTorch_Head(t), '0 0 20', QVR_PARTICLE_PRESET_SMOKE, 4);
	QSETV(OFS_PARM0, qc::VR_WallTorch_Head(t));
	QSETV(OFS_PARM1, glm::vec3(0.0f, 0.0f, 20.0f));
	F(OFS_PARM2) = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	F(OFS_PARM3) = 4.0f;
	QCPP_BUILTIN(146365, 4, 67); // particle2
	// VR_WallTorch_Show(t);
	qc::VR_WallTorch_Show(t);
	// dprint(sprintf("walltorch: out at %.2f s\n", time));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(55289, "walltorch: out at %.2f s\n"), G->time));
	// };
}

// vr_walltorch.qc:462
void VR_WallTorch_Relight (int t, int xFrom)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_Relight, 3);
	// t.wt_fire = max(t.wt_fire, 1 / WT_LEVELS);
	F(OFS_RETURN) = qbi::max_(E(t)->wt_fire, 0.0625f);
	Ent (t).set (&qfields::wt_fire, F(OFS_RETURN));
	// t.wt_hits = 0;
	Ent (t).set (&qfields::wt_hits, 0.0f);
	// t.wt_dying = 0;
	Ent (t).set (&qfields::wt_dying, 0.0f);
	// t.wt_last = time;
	Ent (t).set (&qfields::wt_last, G->time);
	// sound(t, CHAN_AUTO, "vr/torch_light.wav", 0.8, ATTN_NORM);
	qc::sound(t, G->cVR_OffHand, QSTR(55291, "vr/torch_light.wav"), 0.800000012f, G->TRUE_);
	// VR_WallTorch_Crackle(t, TRUE);
	qc::VR_WallTorch_Crackle(t, G->TRUE_);
	// VR_WallTorch_Show(t);
	qc::VR_WallTorch_Show(t);
	// dprint(sprintf("walltorch: lit again from %s\n", xFrom));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(55292, "walltorch: lit again from %s\n"), xFrom));
	// };
}

// vr_walltorch.qc:483
void VR_FireSpot (float xLarge)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FireSpot, 2);
	const Ent self = game::self ();
	// if(vr_fire_spots >= VR_FIRE_SPOTS_MAX)
	if (G->vr_fire_spots >= G->QVR_VRBITS0_MAINHAND_RELOADING_)
	{
		// return;
		return;
	}
	// vr_fire_spot[vr_fire_spots] = self.origin;
	qc::ArraySet_vr_fire_spot((G->vr_fire_spots * 3.0f) / 3.0f, self->origin);
	// vr_fire_spot_large[vr_fire_spots] = xLarge;
	qc::ArraySet_vr_fire_spot_large(G->vr_fire_spots, xLarge);
	// vr_fire_spots = vr_fire_spots + 1;
	G->vr_fire_spots = G->vr_fire_spots + 1.0f;
	// };
}

// vr_walltorch.qc:496
void VR_AD_FireSpot (float xLarge)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_FireSpot, 4);
	const Ent self = game::self ();
	float t0;
	int t1 = I(80502); // (read before written on a path: the VM's slot)
	// if(!(self.spawnflags & 1) && self.targetname == "")
	t0 = !(float)((int)self->spawnflags & (int)1.0f);
	if (QI(t0))
	{
		t1 = QI(QCPP_SEQ(self->targetname, QSTR(53425, "")));
	}
	if (t0 && QF(t1))
	{
		// VR_FireSpot(xLarge);
		qc::VR_FireSpot(xLarge);
	}
	// };
}

// vr_walltorch.qc:506
float VR_FlameProp_Hot (int f, glm::vec3 p)
{
	const FnFrame frame (fnum::VR_FlameProp_Hot, 4);
	float t0;
	glm::vec3 o;
	// vector o = f.origin;
	o = E(f)->origin;
	// if(f.vr_flameprop == 3)
	if (E(f)->vr_flameprop == 3.0f)
	{
		// return VR_PointSegmentDistance(p, o + '0 0 6', o + '0 0 13') < 3;
		t0 = qc::VR_PointSegmentDistance(p, o + glm::vec3(0.0f, 0.0f, 6.0f), o + glm::vec3(0.0f, 0.0f, 13.0f)) < 3.0f;
		return t0;
	}
	// if(f.vr_flameprop == 2)
	if (E(f)->vr_flameprop == 2.0f)
	{
		// return VR_PointSegmentDistance(p, o + '0 0 -6', o + '0 0 32') < 12;
		t0 = qc::VR_PointSegmentDistance(p, o + glm::vec3(0.0f, 0.0f, -6.0f), o + glm::vec3(0.0f, 0.0f, 32.0f)) < 12.0f;
		return t0;
	}
	// return VR_PointSegmentDistance(p, o + '0 0 -6', o + '0 0 12') < 9;
	t0 = qc::VR_PointSegmentDistance(p, o + glm::vec3(0.0f, 0.0f, -6.0f), o + glm::vec3(0.0f, 0.0f, 12.0f)) < 9.0f;
	return t0;
}

// vr_walltorch.qc:522
int VR_WallTorch_FireAt (int t, glm::vec3 xHead)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_FireAt, 2);
	float t1 = F(80502); // (read before written on a path: the VM's slot)
	float i, t0;
	int f, ternary, e;
	glm::vec3 o, h;
	// if(pointcontents(xHead) == CONTENT_LAVA)
	QBUILTIN(qb::pointcontents, xHead);
	if (F(OFS_RETURN) == G->CONTENT_LAVA_)
	{
		// return "lava";
		return QSTR(55304, "lava");
	}
	// for(i = 0; i < vr_fire_spots; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < G->vr_fire_spots)) break;
		// vector o = vr_fire_spot[i];
		o = (qc::ArrayGet_vr_fire_spot((i * 3.0f) / 3.0f), QV(OFS_RETURN));
		// if(vr_fire_spot_large[i] == 3)
		t0 = (qc::ArrayGet_vr_fire_spot_large(i), F(OFS_RETURN)) == 3.0f;
		if (QI(t0))
		{
			// continue; // a candle: nails only
			// if(vr_fire_spot_large[i] == 2)
		}
		else
		{
			t0 = (qc::ArrayGet_vr_fire_spot_large(i), F(OFS_RETURN)) == 2.0f;
			if (QI(t0))
			{
				// if(VR_PointSegmentDistance(xHead, o + '0 0 1', o + '0 0 16') < 6)
				t0 = qc::VR_PointSegmentDistance(xHead, o + glm::vec3(0.0f, 0.0f, 1.0f), o + glm::vec3(0.0f, 0.0f, 16.0f)) < 6.0f;
				if (!QI(t0)) goto s146511;
				// return "a burning torch";
				return QSTR(55307, "a burning torch");
			}
			// else if(vr_fire_spot_large[i] == 1)
			t0 = (qc::ArrayGet_vr_fire_spot_large(i), F(OFS_RETURN)) == 1.0f;
			if (QI(t0))
			{
				// if(VR_PointSegmentDistance(xHead, o + '0 0 -6', o + '0 0 32') < 12)
				t0 = qc::VR_PointSegmentDistance(xHead, o + glm::vec3(0.0f, 0.0f, -6.0f), o + glm::vec3(0.0f, 0.0f, 32.0f)) < 12.0f;
				if (!QI(t0)) goto s146511;
				// return "a large flame";
				return QSTR(55308, "a large flame");
			}
			// else if(VR_PointSegmentDistance(xHead, o + '0 0 -6', o + '0 0 12') < 9)
			t0 = qc::VR_PointSegmentDistance(xHead, o + glm::vec3(0.0f, 0.0f, -6.0f), o + glm::vec3(0.0f, 0.0f, 12.0f)) < 9.0f;
			if (QI(t0))
			{
				// return "a flame";
				return QSTR(55309, "a flame");
			}
			// }
		}
s146511:
		i = i + 1.0f;
	}
	// for(f = find(world, classname, "fireball"); f; f = find(f, classname, "fireball"))
	f = QBUILTINI(qb::find, G->world, fld::classname, QSTR(55310, "fireball"));
	for (;;)
	{
		frame.loop (1);
		if (!f) break;
		// if(f.model != "" && vlen(f.origin - xHead) < 16) // (misc_fireball's spawner, in the lava, has no model)
		t0 = QCPP_SNE(E(f)->model, QSTR(53425, ""));
		if (QI(t0))
		{
			t1 = qbi::vlen(E(f)->origin - xHead) < 16.0f;
		}
		if (t0 && t1)
		{
			// return "a lava ball";
			return QSTR(55311, "a lava ball");
		}
		// }
		f = QBUILTINI(qb::find, f, fld::classname, QSTR(55310, "fireball"));
	}
	// for(f = findflags(world, vr_flameprop, 3); f; f = findflags(f, vr_flameprop, 3))
	f = QBUILTINI(qb::findflags, G->world, fld::vr_flameprop, 3.0f);
	for (;;)
	{
		frame.loop (1);
		if (!f) break;
		// if(f != t && VR_FlameProp_Hot(f, xHead))
		t0 = f != t;
		if (QI(t0))
		{
			F(OFS_RETURN) = qc::VR_FlameProp_Hot(f, xHead);
		}
		if (t0 && F(OFS_RETURN))
		{
			// return f.vr_flameprop == 2 ? "a large flame" : "a flame";
			if (E(f)->vr_flameprop == 2.0f)
			{
				ternary = QSTR(55308, "a large flame");
				return ternary;
			}
			ternary = QSTR(55309, "a flame");
			return ternary;
		}
		// }
		f = QBUILTINI(qb::findflags, f, fld::vr_flameprop, 3.0f);
	}
	// for(e = find(world, classname, "light_torch_small_walltorch"); e; e = find(e, classname, "light_torch_small_walltorch"))
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(55270, "light_torch_small_walltorch"));
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e == t || vlen(e.origin - xHead) > 64) // (a torch's head is well within it of its origin)
		t0 = e == t;
		if (!QI(t0))
		{
			t1 = qbi::vlen(E(e)->origin - xHead) > 64.0f;
		}
		if (t0 || t1)
		{
			// continue;
			// if(e.wt_state == 0)
		}
		else
		{
			if (E(e)->wt_state == 0.0f)
			{
				// if(VR_PointSegmentDistance(xHead, e.origin + '0 0 2', e.origin + '0 0 20') < 6)
				t0 = qc::VR_PointSegmentDistance(xHead, E(e)->origin + glm::vec3(0.0f, 0.0f, 2.0f), E(e)->origin + glm::vec3(0.0f, 0.0f, 20.0f)) < 6.0f;
				if (!QI(t0)) goto s146608;
				// return "a torch on its wall";
				return QSTR(55312, "a torch on its wall");
			}
			// else if(e.wt_fire >= 0.25)
			if (E(e)->wt_fire >= 0.25f)
			{
				// vector h = VR_WallTorch_Head(e);
				h = qc::VR_WallTorch_Head(e);
				// if(VR_PointSegmentDistance(xHead, h, h + '0 0 1' * (16 * e.wt_fire)) < 5)
				t0 = qc::VR_PointSegmentDistance(xHead, h, h + (glm::vec3(0.0f, 0.0f, 1.0f) * (16.0f * E(e)->wt_fire))) < 5.0f;
				if (QI(t0))
				{
					// return "a burning torch";
					return QSTR(55307, "a burning torch");
				}
				// }
			}
		}
s146608:
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(55270, "light_torch_small_walltorch"));
	}
	// return "";
	return QSTR(53425, "");
}

// vr_walltorch.qc:603
void VR_WallTorch_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_Think, 7);
	float t2 = F(80521); // (read before written on a path: the VM's slot)
	float dt, held, c, t0;
	int t, ternary, from, t1;
	glm::vec3 head;
	// self.nextthink = time + 0.1;
	t1 = QCPP_ADDRESS(G->self, fld::nextthink, 146616);
	QCPP_STOREP(t1, QI(G->time + 0.100000001f));
	// entity t = self;
	t = G->self.ofs ();
	// if(t.wt_state != 1)
	if (E(t)->wt_state != 1.0f)
	{
		// return;
		return;
	}
	// float dt = min(0.5, max(0, time - t.wt_last));
	dt = qbi::min_(0.5f, qbi::max_(0.0f, G->time - E(t)->wt_last));
	// t.wt_last = time;
	Ent (t).set (&qfields::wt_last, G->time);
	// vector head = VR_WallTorch_Head(t);
	head = qc::VR_WallTorch_Head(t);
	// float held = t.carry_player != world || t.fg_state == 1;
	t0 = E(t)->carry_player != G->world;
	if (!QI(t0))
	{
		t1 = QI(E(t)->fg_state == 1.0f);
	}
	held = t0 || QF(t1);
	// if(!held)
	if (!QI(held))
	{
		// held = pointcontents(head) == CONTENT_LAVA; // (lying in lava, it burns as if held)
		QBUILTIN(qb::pointcontents, head);
		held = F(OFS_RETURN) == G->CONTENT_LAVA_;
	}
	// if(t.carry_player == world && t.fg_state != 1)
	t0 = E(t)->carry_player == G->world;
	if (QI(t0))
	{
		t1 = QI(E(t)->fg_state != 1.0f);
	}
	if (t0 && QF(t1))
	{
		// VR_WallTorch_Box(t); // (where it lies, as it lies)
		qc::VR_WallTorch_Box(t);
	}
	// if(t.wt_fire > 0)
	if (E(t)->wt_fire > 0.0f)
	{
		// float c = pointcontents(head);
		c = QBUILTINF(qb::pointcontents, head);
		// if(c == CONTENT_WATER || c == CONTENT_SLIME)
		if ((c == G->CONTENT_WATER_) || (c == G->CONTENT_SLIME_))
		{
			// dprint("walltorch: into the water\n");
			QBUILTIN(qb::dprint, QSTR(55313, "walltorch: into the water\n"));
			// VR_WallTorch_GoOut(t);
			qc::VR_WallTorch_GoOut(t);
			// particle2(head, '0 0 30', QVR_PARTICLE_PRESET_BIGSMOKE, 6);
			QBUILTIN(qb::particle2, head, glm::vec3(0.0f, 0.0f, 30.0f), G->IID_WETSUIT_, 6.0f);
			// return;
			return;
		}
		// if(t.wt_dying == 1 && held)
		if ((E(t)->wt_dying == 1.0f) && held)
		{
			// t.wt_dying = 0;
			Ent (t).set (&qfields::wt_dying, 0.0f);
			// dprint(sprintf("walltorch: taken again at fire %.2f: it burns up again\n", t.wt_fire));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(55317, "walltorch: taken again at fire %.2f: it burns up again\n"), E(t)->wt_fire));
			// else if(!t.wt_dying && !held)
		}
		else if ((!E(t)->wt_dying) && (!held))
		{
			// VR_WallTorch_StartDying(t, 1);
			qc::VR_WallTorch_StartDying(t, 1.0f);
		}
		// if(t.wt_dying)
		if (E(t)->wt_dying != 0.0f)
		{
			// t.wt_fire = t.wt_fire - dt / max(0.1, cvar_hget(cvarh_vr_walltorch_die_time));
			t0 = E(t)->wt_fire;
			t1 = QI(dt / qbi::max_(0.100000001f, qbi::cvar_hget(G->cvarh_vr_walltorch_die_time)));
			t0 = t0 - QF(t1);
			Ent (t).set (&qfields::wt_fire, t0);
			// if(t.wt_fire <= 0)
			if (!(E(t)->wt_fire <= 0.0f)) goto s146740;
			// VR_WallTorch_GoOut(t);
			qc::VR_WallTorch_GoOut(t);
			// return;
			return;
		}
		// else if(t.wt_fire < 1)
		if (E(t)->wt_fire < 1.0f)
		{
			// t.wt_fire = min(1, t.wt_fire + dt / WT_REGROW);
			F(OFS_RETURN) = qbi::min_(1.0f, E(t)->wt_fire + dt);
			Ent (t).set (&qfields::wt_fire, F(OFS_RETURN));
		}
		// else if(time - t.wt_out_time < 3 && random() < 0.25)
	}
	else
	{
		t0 = (G->time - E(t)->wt_out_time) < 3.0f;
		if (QI(t0))
		{
			t1 = QI(qbi::random() < 0.25f);
		}
		if (t0 && QF(t1))
		{
			// particle2(head, '0 0 12', QVR_PARTICLE_PRESET_SMOKE, 1); // out: a wisp of smoke a while
			QBUILTIN(qb::particle2, head, glm::vec3(0.0f, 0.0f, 12.0f), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 1.0f);
		}
		// if(t.wt_fire > 0)
	}
s146740:
	if (E(t)->wt_fire > 0.0f)
	{
		// VR_Burn_TorchTouch(t, head, t.carry_player != world ? t.carry_player : VR_Throw_Thrower(t));
		if (E(t)->carry_player != G->world)
		{
			ternary = E(t)->carry_player.ofs ();
		}
		else
		{
			ternary = qc::VR_Throw_Thrower(t);
		}
		qc::VR_Burn_TorchTouch(t, head, ternary);
	}
	// VR_Burn_OnYou(t, dt);
	qc::VR_Burn_OnYou(t, dt);
	// if(cvar_hget(cvarh_vr_walltorch_relight) && (t.wt_fire <= 0 || t.wt_dying == 2))
	t0 = qbi::cvar_hget(G->cvarh_vr_walltorch_relight);
	t1 = QI(t0 != 0.0f);
	if (t1)
	{
		t1 = QI(E(t)->wt_fire <= 0.0f);
		if (!t1)
		{
			t2 = E(t)->wt_dying == 2.0f;
		}
		t1 = QI(QF(t1) || t2);
	}
	if (t0 && QF(t1))
	{
		// string from = VR_WallTorch_FireAt(t, head);
		from = qc::VR_WallTorch_FireAt(t, head);
		// if(from != "")
		if (QI(QCPP_SNE(from, QSTR(53425, ""))))
		{
			// VR_WallTorch_Relight(t, from);
			qc::VR_WallTorch_Relight(t, from);
		}
		// VR_WallTorch_Show(t);
	}
	qc::VR_WallTorch_Show(t);
	// };
}

// vr_walltorch.qc:683
void VR_WallTorch_Used (int t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_Used, 3);
	float most, t0;
	int t1;
	// if(t.wt_fire <= 0)
	if (E(t)->wt_fire <= 0.0f)
	{
		// return;
		return;
	}
	// t.wt_hits = t.wt_hits + 1;
	t1 = QCPP_ADDRESS(t, fld::wt_hits, 146789);
	QCPP_STOREP(t1, QI(E(t)->wt_hits + 1.0f));
	// float most = cvar_hget(cvarh_vr_walltorch_hits);
	most = qbi::cvar_hget(G->cvarh_vr_walltorch_hits);
	// dprint(sprintf("walltorch: blow %g of %g\n", t.wt_hits, most));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(55318, "walltorch: blow %g of %g\n"), E(t)->wt_hits, most));
	// if(most > 0 && t.wt_hits >= most)
	t0 = most > 0.0f;
	if (QI(t0))
	{
		t1 = QI(E(t)->wt_hits >= most);
	}
	if (t0 && QF(t1))
	{
		// VR_WallTorch_StartDying(t, 2);
		qc::VR_WallTorch_StartDying(t, 2.0f);
	}
	// };
}

// vr_walltorch.qc:703
void VR_WallTorch_Touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_Touch, 3);
	float t0;
	int t1 = I(80502); // (read before written on a path: the VM's slot)
	// if(self.wt_state == 0)
	if (E(G->self)->wt_state == 0.0f)
	{
		// if(!cvar_hget(cvarh_vr_walltorch_shot))
		t0 = qbi::cvar_hget(G->cvarh_vr_walltorch_shot);
		if (!QI(t0))
		{
			// return;
			return;
		}
		// if(other == world || other.classname == "player" || (other.flags & FL_MONSTER))
		t0 = G->other == G->world;
		if (!QI(t0))
		{
			t1 = QI(QCPP_SEQ(E(G->other)->classname, QSTR(53483, "player")));
		}
		t0 = t0 || QF(t1);
		if (!QI(t0))
		{
			t1 = QI((float)((int)E(G->other)->flags & (int)G->FL_MONSTER_));
		}
		if (t0 || QF(t1))
		{
			// return;
			return;
		}
		// if(VR_Grenade_Is(other))
		t0 = qc::VR_Grenade_Is(G->other.ofs ()) != 0.0f;
		if (QI(t0))
		{
			// VR_Mount_Detach(self, other, normalize(other.velocity));
			QSETV(OFS_RETURN, qbi::normalize(E(G->other)->velocity));
			qc::VR_Mount_Detach(G->self.ofs (), G->other.ofs (), QV(OFS_RETURN));
			// return; // a grenade contacts the touchable torch without detonating
			return;
		}
		// VR_Mount_Touch(self, other);
		qc::VR_Mount_Touch(G->self.ofs (), G->other.ofs ());
		// return;
		return;
	}
	// if(self.throwhit == QVR_THROWHIT_NEVER_HIT && other.takedamage && other != self.owner)
	t1 = QI(E(G->other)->takedamage);
	t0 = (E(G->self)->throwhit == G->cVR_OffHand) && QF(t1);
	if (QI(t0))
	{
		t1 = QI(G->other != E(G->self)->owner);
	}
	if (t0 && QF(t1))
	{
		// VR_Burn_FromThing(other, self, VR_Throw_Thrower(self), self.origin, self.velocity); // (yours, past the grace too)
		I(OFS_RETURN) = qc::VR_Throw_Thrower(G->self.ofs ());
		qc::VR_Burn_FromThing(G->other.ofs (), G->self.ofs (), QI(F(OFS_RETURN)), E(G->self)->origin, E(G->self)->velocity);
	}
	// forcegrabbable_touch();
	qc::forcegrabbable_touch();
	// };
}

// vr_walltorch.qc:750
glm::vec3 VR_FlameProp_Centre (int f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlameProp_Centre, 4);
	glm::vec3 c, v0;
	// vector c = '0 0 4';
	c = glm::vec3(0.0f, 0.0f, 4.0f);
	// if(f.vr_flameprop == 3)
	if (E(f)->vr_flameprop == 3.0f)
	{
		// c = '0 0 10';
		c = glm::vec3(0.0f, 0.0f, 10.0f);
		// else if(f.vr_flameprop == 2)
	}
	else if (E(f)->vr_flameprop == 2.0f)
	{
		// c = '0 0 14';
		c = glm::vec3(0.0f, 0.0f, 14.0f);
	}
	// return f.origin + modelpoint(f, f.angles, c);
	v0 = E(f)->origin;
	v0 = v0 + QBUILTINV(qb::modelpoint, f, E(f)->angles, c);
	return v0;
}

// vr_walltorch.qc:766
void VR_FlameProp_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlameProp_Think, 6);
	const Ent self = game::self ();
	int by, ternary;
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// if(self.wt_crackle == -1)
	if (self->wt_crackle == -1.0f)
	{
		// VR_WallTorch_Crackle(self, TRUE);
		qc::VR_WallTorch_Crackle(G->self.ofs (), G->TRUE_);
	}
	// if(pointcontents(VR_FlameProp_Centre(self)) == CONTENT_WATER)
	QBUILTIN(qb::pointcontents, qc::VR_FlameProp_Centre(G->self.ofs ()));
	if (F(OFS_RETURN) == G->CONTENT_WATER_)
	{
		// return; // (under water it burns nothing; out again, it does)
		return;
	}
	// entity by = self.carry_player != world ? self.carry_player : VR_Throw_Thrower(self);
	if (self->carry_player != G->world)
	{
		ternary = self->carry_player.ofs ();
	}
	else
	{
		ternary = qc::VR_Throw_Thrower(G->self.ofs ());
	}
	by = ternary;
	// if(by != world)
	if (by != G->world.ofs ())
	{
		// VR_Burn_TorchTouch(self, VR_FlameProp_Centre(self), by);
		QSETV(OFS_RETURN, qc::VR_FlameProp_Centre(G->self.ofs ()));
		qc::VR_Burn_TorchTouch(G->self.ofs (), QV(OFS_RETURN), by);
	}
	// };
}

// vr_walltorch.qc:786
void VR_FlameProp_Touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlameProp_Touch, 5);
	float t1;
	// if(self.throwhit == QVR_THROWHIT_NEVER_HIT && other.takedamage && other != self.owner)
	t1 = E(G->other)->takedamage;
	if (((E(G->self)->throwhit == G->cVR_OffHand) && t1) && G->other != E(G->self)->owner)
	{
		// VR_Burn_Ignite(other, VR_Throw_Thrower(self), self.origin, self.velocity, VR_BURN_BLOW);
		I(OFS_RETURN) = qc::VR_Throw_Thrower(G->self.ofs ());
		qc::VR_Burn_Ignite(G->other.ofs (), QI(F(OFS_RETURN)), E(G->self)->origin, E(G->self)->velocity, G->cVR_OffHand);
	}
	// forcegrabbable_touch();
	qc::forcegrabbable_touch();
	// };
}

// vr_walltorch.qc:796
void VR_WallTorch_LiveCrackle ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_LiveCrackle, 3);
	const Ent self = game::self ();
	// VR_WallTorch_Crackle(self, TRUE);
	qc::VR_WallTorch_Crackle(G->self.ofs (), G->TRUE_);
	// self.think = SUB_Null;
	self.set (&qfields::think, G->SUB_Null);
	// };
}

// vr_walltorch.qc:805
void VR_FlameProp_Setup (float xKind, float xCrackle)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlameProp_Setup, 8);
	const Ent self = game::self ();
	float ternary;
	// self.vr_flameprop = xKind;
	self.set (&qfields::vr_flameprop, xKind);
	// self.angles_x = 0;
	QSETF(G->self, fld::angles_x, 146941, 0.0f);
	// self.angles_z = 0;
	QSETF(G->self, fld::angles_z, 146943, 0.0f);
	// VR_WallTorch_Box(self); // (its Quake box round its model: the hand and a force grab find it by its drawn shape)
	qc::VR_WallTorch_Box(G->self.ofs ());
	// self.solid = SOLID_NOT_BUT_TOUCHABLE;
	self.set (&qfields::solid, G->AID_LAVA_NAILS_);
	// self.movetype = MOVETYPE_NONE; // (hangs where placed: VR_Carry_Loose makes it a falling prop once let go of)
	self.set (&qfields::movetype, 0.0f);
	// self.velocity = '0 0 0';
	self.set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.flags = self.flags | FL_FORCEGRABBABLE | FL_EASYHANDTOUCH;
	self.set (&qfields::flags, (float)((int)(float)((int)self->flags | (int)G->FL_FORCEGRABBABLE_) | (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_));
	// self.touch = VR_FlameProp_Touch;
	self.set (&qfields::touch, G->VR_FlameProp_Touch);
	// self.handtouch = SUB_Null; // nothing to take (VR_Carry_Setup keeps it as carry_use)
	self.set (&qfields::handtouch, G->SUB_Null);
	// self.throwhit = QVR_THROWHIT_HIT;
	self.set (&qfields::throwhit, G->TRUE_);
	// self.owner = world;
	self.set (&qfields::owner, G->world);
	// SetThrownWeaponDealDamage(self, FALSE);
	qc::SetThrownWeaponDealDamage(G->self.ofs (), G->cVR_OffHand);
	// SetThrownWeaponDisappearOnHit(self, FALSE);
	qc::SetThrownWeaponDisappearOnHit(G->self.ofs (), G->cVR_OffHand);
	// VR_Carry_Setup(self);
	qc::VR_Carry_Setup(G->self.ofs ());
	// if(xKind)
	if (xKind != 0.0f)
	{
		// self.think = VR_FlameProp_Think;
		self.set (&qfields::think, G->VR_FlameProp_Think);
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, self->origin);
	// self.wt_crackle = xCrackle ? -1 : 0; // (VR_FlameProp_Think plays it)
	if (xCrackle != 0.0f)
	{
		ternary = -1.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	self.set (&qfields::wt_crackle, ternary);
	// dprint(sprintf("flameprop: %s (%g) at %v\n", self.classname, xKind, self.origin));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(55322, "flameprop: %s (%g) at %v\n"), self->classname.bits (), xKind, self->origin));
	// };
}

// vr_walltorch.qc:838
float VR_WallTorch_Melee (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_Melee, 3);
	float t1 = F(77509); // (read before written on a path: the VM's slot)
	float xdmg, lit, first, t0, t6, t7;
	int t, victim;
	glm::vec3 org;
	// entity t = VR_Carry_Held(self, xHand);
	t = qc::VR_Carry_Held(G->self.ofs (), xHand);
	// if(t == world || !VR_WallTorch_IsTorch(t) || t.wt_state != 1)
	t0 = t == G->world.ofs ();
	if (!QI(t0))
	{
		t1 = !qc::VR_WallTorch_IsTorch(t);
	}
	if ((t0 || t1) || E(t)->wt_state != 1.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// float xdmg = VRMeleeDmg(xHand, cvar_hget(cvarh_vr_walltorch_damage));
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_walltorch_damage);
	xdmg = qc::VRMeleeDmg(xHand, F(OFS_RETURN));
	// if(!VRDoMeleeAttackTracelineFor(xHand, 16, 8))
	t0 = qc::VRDoMeleeAttackTracelineFor(xHand, 16.0f, 8.0f);
	if (!QI(t0))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// vector org = trace_endpos - v_forward * 4;
	org = G->trace_endpos - (G->v_forward * 4.0f);
	// float lit = VR_Burn_IsSource(t);
	lit = qc::VR_Burn_IsSource(t);
	// VR_Melee_WallMark(xHand, xdmg, TRUE); // a club's dent on a wall (none on what bleeds; vr_decal_melee)
	qc::VR_Melee_WallMark(xHand, xdmg, G->TRUE_);
	// float first = VRGetMeleeHitSoundPlayed(xHand) == FALSE;
	first = ((E(G->self)->melee_hit_sound_played * (xHand != G->cVR_OffHand)) + (E(G->self)->offhand_melee_hit_sound_played * (xHand == G->cVR_OffHand))) == G->cVR_OffHand;
	// if(first)
	if (first != 0.0f)
	{
		// VRMeleeHapticByHand(xHand);
		qc::VRMeleeHapticByHand(xHand);
		// vr_melee_blunt = TRUE; // a wooden knock (VR_Melee_HitSound's); on an explosive box a metal one
		G->vr_melee_blunt = G->TRUE_;
		// VR_SoundVaried(self, VRGetGunChannel(xHand), VR_Melee_HitSoundOn(trace_ent, "fisthit.wav", FALSE), 1.0, ATTN_NORM);
		t6 = (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand));
		I(OFS_RETURN) = qc::VR_Melee_HitSoundOn(G->trace_ent.ofs (), QSTR(53746, "fisthit.wav"), G->cVR_OffHand);
		qc::VR_SoundVaried(G->self.ofs (), t6, QI(F(OFS_RETURN)), 1.0f, G->TRUE_);
		// vr_melee_blunt = FALSE;
		G->vr_melee_blunt = G->cVR_OffHand;
		// if(lit)
		if (lit != 0.0f)
		{
			// sound(t, CHAN_AUTO, "vr/torch_hit.wav", 0.9, ATTN_NORM);
			qc::sound(t, G->cVR_OffHand, QSTR(55278, "vr/torch_hit.wav"), 0.899999976f, G->TRUE_);
		}
		// VRSetMeleeHitSoundPlayed(xHand, TRUE);
		qc::VRSetMeleeHitSoundPlayed(xHand, G->TRUE_);
		// VR_WallTorch_Used(t);
		qc::VR_WallTorch_Used(t);
	}
	// if(trace_ent.takedamage)
	if (E(G->trace_ent)->takedamage != 0.0f)
	{
		// trace_ent.axhitme = 1;
		Ent (G->trace_ent).set (&qfields::axhitme, 1.0f);
		// if(lit && VR_CratePiece_Is(trace_ent))
		if (lit != 0.0f)
		{
			F(OFS_RETURN) = qc::VR_CratePiece_Is(G->trace_ent.ofs ());
		}
		if (lit && F(OFS_RETURN))
		{
			// VR_Burn_Ignite(trace_ent, self, org, v_forward, VR_BURN_BLOW); // (first: a piece set on fire isn't burst by the blow)
			qc::VR_Burn_Ignite(G->trace_ent.ofs (), G->self.ofs (), org, G->v_forward, G->cVR_OffHand);
		}
		// entity victim = trace_ent; // (T_Damage may trace: an explosive box blowing up)
		victim = G->trace_ent.ofs ();
		// if(T_Damage_VRMelee(trace_ent, self, self, xdmg))
		t7 = qc::T_Damage_VRMelee(G->trace_ent.ofs (), G->self.ofs (), G->self.ofs (), xdmg) != 0.0f;
		if (QI(t7))
		{
			// VR_HitBloodSplash(victim, org, xdmg);
			qc::VR_HitBloodSplash(victim, org, xdmg);
		}
		// if(lit)
		if (lit != 0.0f)
		{
			// VR_Burn_Ignite(victim, self, org, v_forward, VR_BURN_BLOW);
			qc::VR_Burn_Ignite(victim, G->self.ofs (), org, G->v_forward, G->cVR_OffHand);
			// particle2(org, v_forward * -40, QVR_PARTICLE_PRESET_LAVASPIKE, 8);
			QBUILTIN(qb::particle2, org, G->v_forward * -40.0f, G->MOVETYPE_BOUNCE_, 8.0f);
		}
		// return TRUE;
		return G->TRUE_;
	}
	// if(lit)
	if (lit != 0.0f)
	{
		// particle2(org, trace_plane_normal * 60, QVR_PARTICLE_PRESET_LAVASPIKE, 10);
		QBUILTIN(qb::particle2, org, G->trace_plane_normal * 60.0f, G->MOVETYPE_BOUNCE_, 10.0f);
		// particle2(org, trace_plane_normal * 40, QVR_PARTICLE_PRESET_SPARKS, 6);
		QBUILTIN(qb::particle2, org, G->trace_plane_normal * 40.0f, G->AID_LAVA_NAILS_, 6.0f);
		// return TRUE;
		return G->TRUE_;
	}
	// BroadcastGunshotEffect(org);
	qc::BroadcastGunshotEffect(org);
	// return TRUE;
	return G->TRUE_;
}

// vr_walltorch.qc:902
void VR_WallTorch_Setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_Setup, 2);
	const Ent self = game::self ();
	int t0;
	// precache_model("progs/vrtorch.mdl");
	QBUILTIN(qb::precache_model, QSTR(55272, "progs/vrtorch.mdl"));
	// precache_model("progs/flame2.mdl");
	QBUILTIN(qb::precache_model, QSTR(55323, "progs/flame2.mdl"));
	// setmodel(self, "progs/vrtorch.mdl"); // our stick with id's skin, the engine drawing id's flame on it (vr_walltorch.cpp)
	QBUILTIN(qb::setmodel, G->self, QSTR(55272, "progs/vrtorch.mdl"));
	// self.angles_x = 90; // upright (its +x up: an alias model's pitch is inverted)
	QSETF(G->self, fld::angles_x, 147147, 90.0f);
	// precache_sound("vr/torch_pull.wav");
	QBUILTIN(qb::precache_sound, QSTR(55273, "vr/torch_pull.wav"));
	// precache_sound("vr/torch_out.wav");
	QBUILTIN(qb::precache_sound, QSTR(55285, "vr/torch_out.wav"));
	// precache_sound("vr/torch_light.wav");
	QBUILTIN(qb::precache_sound, QSTR(55291, "vr/torch_light.wav"));
	// precache_sound("vr/torch_hit.wav");
	QBUILTIN(qb::precache_sound, QSTR(55278, "vr/torch_hit.wav"));
	// precache_sound("vr/nail_sizzle1.wav"); // a nail through its flame (vr_burning.qc)
	QBUILTIN(qb::precache_sound, QSTR(55324, "vr/nail_sizzle1.wav"));
	// precache_sound("vr/nail_sizzle2.wav");
	QBUILTIN(qb::precache_sound, QSTR(55325, "vr/nail_sizzle2.wav"));
	// precache_sound("ambience/fire1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55271, "ambience/fire1.wav"));
	// precache_sound("misc/null.wav");
	QBUILTIN(qb::precache_sound, QSTR(54326, "misc/null.wav"));
	// self.wt_state = 0;
	self.set (&qfields::wt_state, 0.0f);
	// VR_Mount_Attach(self, VR_WallTorch_MountOff); // (on its wall: vr_mount.qc's detach rule knocks it off)
	qc::VR_Mount_Attach(G->self.ofs (), G->VR_WallTorch_MountOff.num ());
	// self.wt_home = self.origin;
	self.set (&qfields::wt_home, self->origin);
	// self.wt_fire = 1;
	self.set (&qfields::wt_fire, 1.0f);
	// self.solid = SOLID_NOT_BUT_TOUCHABLE;
	self.set (&qfields::solid, G->AID_LAVA_NAILS_);
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.flags = self.flags | FL_FORCEGRABBABLE; // (the hand takes it by its drawn shape: vr_physics.cpp handOn)
	self.set (&qfields::flags, (float)((int)self->flags | (int)G->FL_FORCEGRABBABLE_));
	// self.handtouch = VR_WallTorch_Handtouch;
	self.set (&qfields::handtouch, G->VR_WallTorch_Handtouch);
	// self.touch = VR_WallTorch_Touch; // (what is thrown into it: the wt_state 0 branch)
	self.set (&qfields::touch, G->VR_WallTorch_Touch);
	// setsize(self, '-3 -3 -14', '3 3 3'); // its stick and cup (not its flame)
	QBUILTIN(qb::setsize, G->self, glm::vec3(-3.0f, -3.0f, -14.0f), glm::vec3(3.0f, 3.0f, 3.0f));
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, self->origin);
	// VR_WallTorch_SetShootable(self, cvar_hget(cvarh_vr_walltorch_shot) != 0);
	t0 = QI(qbi::cvar_hget(G->cvarh_vr_walltorch_shot) != 0.0f);
	qc::VR_WallTorch_SetShootable(G->self.ofs (), QF(t0));
	// VR_WallTorch_Show(self);
	qc::VR_WallTorch_Show(G->self.ofs ());
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArraySet_vr_fire_spot ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_vr_fire_spot (F(OFS_PARM0), QV(OFS_PARM1));
	QCPP_DONEG();
}
void ArraySet_vr_fire_spot_large ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_vr_fire_spot_large (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArrayGet_vr_fire_spot ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_vr_fire_spot (F(OFS_PARM0));
}
void ArrayGet_vr_fire_spot_large ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_vr_fire_spot_large (F(OFS_PARM0));
}
void VR_WallTorch_IsTorch ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_WallTorch_IsTorch (I(OFS_PARM0));
}
void VR_WallTorch_OnWall ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_WallTorch_OnWall (I(OFS_PARM0));
}
void VR_WallTorch_SetShootable ()
{
	float *const qg = qcvm->globals;
	qc::VR_WallTorch_SetShootable (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_WallTorch_Head ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_WallTorch_Head (I(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VR_WallTorch_Show ()
{
	float *const qg = qcvm->globals;
	qc::VR_WallTorch_Show (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_WallTorch_Crackle ()
{
	float *const qg = qcvm->globals;
	qc::VR_WallTorch_Crackle (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_WallTorch_Box ()
{
	float *const qg = qcvm->globals;
	qc::VR_WallTorch_Box (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_WallTorch_Take ()
{
	float *const qg = qcvm->globals;
	qc::VR_WallTorch_Take (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_WallTorch_HitDir ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_WallTorch_HitDir (I(OFS_PARM0), I(OFS_PARM1));
	QSETV(OFS_RETURN, r);
}
void VR_WallTorch_MountOff ()
{
	float *const qg = qcvm->globals;
	qc::VR_WallTorch_MountOff (I(OFS_PARM0), QV(OFS_PARM1));
	QCPP_DONEG();
}
void VR_WallTorch_KnockOff ()
{
	float *const qg = qcvm->globals;
	qc::VR_WallTorch_KnockOff (I(OFS_PARM0), I(OFS_PARM1), QV(OFS_PARM2));
	QCPP_DONEG();
}
void VR_WallTorch_Shot ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_WallTorch_Shot (I(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
}
void VR_WallTorch_GripFresh ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_WallTorch_GripFresh (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_WallTorch_CanGrip ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_WallTorch_CanGrip (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
}
void VR_WallTorch_Grip ()
{
	float *const qg = qcvm->globals;
	qc::VR_WallTorch_Grip (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2), I(OFS_PARM3));
	QCPP_DONEG();
}
void VR_WallTorch_Handtouch ()
{
	float *const qg = qcvm->globals;
	qc::VR_WallTorch_Handtouch ();
	QCPP_DONEG();
}
void VR_WallTorch_StickDist ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_WallTorch_StickDist (I(OFS_PARM0), QV(OFS_PARM1));
}
void VR_WallTorch_NearHand ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_WallTorch_NearHand (F(OFS_PARM0));
}
void VR_WallTorch_GrabCandidate ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_WallTorch_GrabCandidate (F(OFS_PARM0));
}
void VR_WallTorch_HandFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_WallTorch_HandFrame (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_WallTorch_ForceGrabbable ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_WallTorch_ForceGrabbable (I(OFS_PARM0));
}
void VR_WallTorch_StartDying ()
{
	float *const qg = qcvm->globals;
	qc::VR_WallTorch_StartDying (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_WallTorch_GoOut ()
{
	float *const qg = qcvm->globals;
	qc::VR_WallTorch_GoOut (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_WallTorch_Relight ()
{
	float *const qg = qcvm->globals;
	qc::VR_WallTorch_Relight (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_FireSpot ()
{
	float *const qg = qcvm->globals;
	qc::VR_FireSpot (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AD_FireSpot ()
{
	float *const qg = qcvm->globals;
	qc::VR_AD_FireSpot (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_FlameProp_Hot ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlameProp_Hot (I(OFS_PARM0), QV(OFS_PARM1));
}
void VR_WallTorch_FireAt ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_WallTorch_FireAt (I(OFS_PARM0), QV(OFS_PARM1));
}
void VR_WallTorch_Think ()
{
	float *const qg = qcvm->globals;
	qc::VR_WallTorch_Think ();
	QCPP_DONEG();
}
void VR_WallTorch_Used ()
{
	float *const qg = qcvm->globals;
	qc::VR_WallTorch_Used (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_WallTorch_Touch ()
{
	float *const qg = qcvm->globals;
	qc::VR_WallTorch_Touch ();
	QCPP_DONEG();
}
void VR_FlameProp_Centre ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_FlameProp_Centre (I(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VR_FlameProp_Think ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlameProp_Think ();
	QCPP_DONEG();
}
void VR_FlameProp_Touch ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlameProp_Touch ();
	QCPP_DONEG();
}
void VR_WallTorch_LiveCrackle ()
{
	float *const qg = qcvm->globals;
	qc::VR_WallTorch_LiveCrackle ();
	QCPP_DONEG();
}
void VR_FlameProp_Setup ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlameProp_Setup (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_WallTorch_Melee ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_WallTorch_Melee (F(OFS_PARM0));
}
void VR_WallTorch_Setup ()
{
	float *const qg = qcvm->globals;
	qc::VR_WallTorch_Setup ();
	QCPP_DONEG();
}
} // namespace qct
