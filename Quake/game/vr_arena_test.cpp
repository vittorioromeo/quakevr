// vr_arena_test.cpp -- the game code of QuakeC's vr_arena_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_arena.h"
#include "decls/combat.h"
#include "decls/items.h"
#include "decls/vr.h"
#include "decls/vr_agarmor.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_carry.h"
#include "decls/vr_mg3.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_arena_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int VR_AT_CVARS_ = 45444;
constexpr int vr_at_keep = 45325;
constexpr int vr_at12_cnt = 45676;
constexpr int vr_at12_first = 45642;
constexpr int vr_at12_npool = 45744;
constexpr int vr_at12_ntr = 45710;
constexpr int vr_at15_pick = 45812;
constexpr int at32_plan = 45890;
constexpr int at32_seen = 45897;
constexpr int at36_sum_level = 45944;
constexpr int at36_sum_arrive = 45952;
constexpr int at36_sum_stall = 45960;
constexpr int at36_capped = 45968;
constexpr int at36_nolevel = 45976;
constexpr int at41_sum_level = 46006;
constexpr int at41_sum_arrive = 46021;
constexpr int at41_sum_stall = 46036;
constexpr int at41_capped = 46051;
constexpr int vr_at42_g = 46156;
constexpr int vr_at42_wid = 46168;
constexpr int vr_at42_at = 46159;
} // namespace g
namespace fld
{
constexpr int ar_slot = 4240;
constexpr int classname = 28;
constexpr int ar_drop = 4246;
constexpr int ar_expiring = 4249;
constexpr int vr_at_gunbad = 4266;
constexpr int flags = 76;
} // namespace fld
namespace qb
{
constexpr int sprintf = 65;
constexpr int error = 9;
constexpr int cvar = 38;
constexpr int ftos = 23;
constexpr int cvar_set = 49;
constexpr int findflags = 304;
constexpr int spawn = 13;
constexpr int remove = 14;
constexpr int dprint = 22;
constexpr int traceline = 15;
constexpr int nextent = 41;
constexpr int find = 17;
constexpr int physicsdamp = 191;
constexpr int makevectors = 2;
constexpr int localcmd = 39;
constexpr int setorigin = 3;
constexpr int substring = 62;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int vtos = 24;
constexpr int navplace = 272;
constexpr int tracebox = 208;
constexpr int pointcontents = 36;
constexpr int arenawavesfield = 87;
constexpr int stof = 61;
constexpr int isarenamap = 89;
constexpr int vectoyaw = 12;
constexpr int pow = 59;
constexpr int navobstacles = 333;
constexpr int worldtext_hgettext = 246;
constexpr int panelboard_read = 247;
constexpr int worldtext_hmake = 244;
constexpr int bprint = 21;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AT_Save = 21355;
constexpr int VR_AT_Restore = 21356;
constexpr int VR_AT_SetSkill = 21357;
constexpr int VR_AT_SetDefaults = 21358;
constexpr int VR_AT_Check = 21359;
constexpr int VR_AT_Classic = 21360;
constexpr int VR_AT_DirBack = 21361;
constexpr int VR_AT_End = 21362;
constexpr int VR_AT_CountKind = 21363;
constexpr int VR_AT_IsHumanoid = 21364;
constexpr int VR_AT_HumanoidMaxTier = 21365;
constexpr int VR_AT_HumanoidCount = 21366;
constexpr int VR_AT_BossCount = 21367;
constexpr int VR_AT_GunCount = 21368;
constexpr int VR_AT_OffSchedule = 21370;
constexpr int VR_AT_GunSum = 21371;
constexpr int VR_AT_Plans = 21372;
constexpr int VR_AT_InUse = 21373;
constexpr int VR_AT_HookCheck = 21374;
constexpr int VR_AT2_Begin = 21375;
constexpr int VR_AT_KillOne = 21376;
constexpr int VR_AT2_Frame = 21377;
constexpr int VR_AT3_Begin = 21378;
constexpr int VR_AT3_Frame = 21379;
constexpr int VR_AT_FloorUnder = 21380;
constexpr int VR_AT4_Begin = 21381;
constexpr int VR_AT4_Frame = 21382;
constexpr int VR_AT5_Factor = 21383;
constexpr int VR_AT5_FactorAt = 21384;
constexpr int VR_AT5_PlanSize = 21385;
constexpr int VR_AT5_PlanSizes = 21386;
constexpr int VR_AT5_Caps = 21387;
constexpr int VR_AT5_Gate = 21388;
constexpr int VR_AT5_Unarmed = 21389;
constexpr int VR_AT5_Early = 21390;
constexpr int VR_AT5_Bestiary = 21391;
constexpr int VR_AT5_ObeyGates = 21392;
constexpr int VR_AT5_PlanBosses = 21393;
constexpr int VR_AT5_BossPlan = 21394;
constexpr int VR_AT5_Bosses = 21395;
constexpr int VR_AT5_ArmourGap = 21396;
constexpr int VR_AT5_OfferDupes = 21397;
constexpr int VR_AT5_Supplies = 21398;
constexpr int VR_AT5_BossWave = 21399;
constexpr int VR_AT5_Frame = 21400;
constexpr int VR_AT5_Scaling = 21401;
constexpr int VR_AT5_Begin = 21402;
constexpr int VR_AT_LyingBodies = 21403;
constexpr int VR_AT_FoeGuns = 21404;
constexpr int VR_AT_Live = 21405;
constexpr int VR_AT6_Edicts = 21406;
constexpr int VR_AT6_CountClass = 21407;
constexpr int VR_AT6_Drops = 21408;
constexpr int VR_AT6_Bodies = 21409;
constexpr int VR_AT6_Stuck = 21410;
constexpr int VR_AT6_Passing = 21411;
constexpr int VR_AT_GunBad = 21412;
constexpr int VR_AT_GunScan = 21413;
constexpr int VR_AT6_KillOne = 21414;
constexpr int VR_AT6_Begin = 21415;
constexpr int VR_AT6_Finish = 21416;
constexpr int VR_AT6_Frame = 21417;
constexpr int VR_AT7_Body = 21418;
constexpr int VR_AT7_Drop = 21419;
constexpr int VR_AT7_Gun = 21420;
constexpr int VR_AT7_PutAway = 21421;
constexpr int VR_AT7_Guns = 21422;
constexpr int VR_AT7_Begin = 21423;
constexpr int VR_AT7_Frame = 21424;
constexpr int VR_AT8_Bodies = 21425;
constexpr int VR_AT8_Begin = 21426;
constexpr int VR_AT8_Frame = 21427;
constexpr int VR_AT9_Wave = 21428;
constexpr int VR_AT9_Next = 21429;
constexpr int VR_AT9_Begin = 21430;
constexpr int VR_AT9_Frame = 21431;
constexpr int VR_AT10_Plates = 21432;
constexpr int VR_AT10_Cell = 21433;
constexpr int VR_AT10_Gates = 21434;
constexpr int VR_AT10_Tables = 21435;
constexpr int VR_AT10_Begin = 21436;
constexpr int VR_AT10_Frame = 21437;
constexpr int VR_AT11_Wid = 21438;
constexpr int VR_AT11_Name = 21439;
constexpr int VR_AT11_Lying = 21440;
constexpr int VR_AT11_Clear = 21441;
constexpr int VR_AT11_Foe = 21442;
constexpr int VR_AT11_Eligible = 21443;
constexpr int VR_AT11_Drops = 21444;
constexpr int VR_AT11_Plans = 21445;
constexpr int VR_AT11_Begin = 21446;
constexpr int VR_AT11_Frame = 21447;
constexpr int VR_AT12_SkillBegin = 21448;
constexpr int VR_AT12_Count = 21449;
constexpr int VR_AT12_Seed = 21450;
constexpr int VR_AT12_Finish = 21451;
constexpr int VR_AT12_SkillAt = 21452;
constexpr int VR_AT12_Run = 21453;
constexpr int VR_AT12_Frame = 21454;
constexpr int VR_AT13_Wave = 21455;
constexpr int VR_AT13_Blocker = 21456;
constexpr int VR_AT13_Next = 21457;
constexpr int VR_AT13_Begin = 21458;
constexpr int VR_AT13_Frame = 21459;
constexpr int VR_AT14_Begin = 21460;
constexpr int VR_AT14_Frame = 21461;
constexpr int VR_AT15_Picks = 21462;
constexpr int VR_AT15_OnPlace = 21463;
constexpr int VR_AT15_Places = 21464;
constexpr int VR_AT15_Clear = 21465;
constexpr int VR_AT15_Begin = 21466;
constexpr int VR_AT15_Frame = 21467;
constexpr int VR_AT16_Marks = 21468;
constexpr int VR_AT16_Begin = 21469;
constexpr int VR_AT16_Frame = 21470;
constexpr int VR_AT17_Wall = 21471;
constexpr int VR_AT17_Run = 21472;
constexpr int VR_AT18_Check = 21473;
constexpr int VR_AT18_Frame = 21474;
constexpr int VR_AT19_Begin = 21475;
constexpr int VR_AT19_Frame = 21476;
constexpr int VR_AT30_Begin = 21477;
constexpr int VR_AT30_Frame = 21478;
constexpr int VR_AT31_Run = 21479;
constexpr int VR_AT32_ClassRow = 21480;
constexpr int VR_AT32_Begin = 21481;
constexpr int VR_AT32_Frame = 21482;
constexpr int VR_AT33_Run = 21483;
constexpr int VR_AT34_Run = 21484;
constexpr int VR_AT35_Block = 21485;
constexpr int VR_AT35_Spawn = 21486;
constexpr int VR_AT35_Next = 21487;
constexpr int VR_AT35_Begin = 21488;
constexpr int VR_AT35_Frame = 21489;
constexpr int VR_AT36_Kind = 21490;
constexpr int VR_AT36_Floor = 21491;
constexpr int VR_AT36_Where = 21492;
constexpr int VR_AT36_Begin = 21493;
constexpr int VR_AT36_Spawn = 21494;
constexpr int VR_AT36_Close = 21495;
constexpr int VR_AT36_Frame = 21496;
constexpr int VR_AT41_Kind = 21497;
constexpr int VR_AT41_Top = 21499;
constexpr int VR_AT41_Floor = 21500;
constexpr int VR_AT41_SkipKinds = 21501;
constexpr int VR_AT41_Begin = 21502;
constexpr int VR_AT41_Spawn = 21503;
constexpr int VR_AT41_Close = 21504;
constexpr int VR_AT41_Frame = 21505;
constexpr int VR_AT43_Crate = 21506;
constexpr int VR_AT43_Clear = 21507;
constexpr int VR_AT43_Pile = 21508;
constexpr int VR_AT43_Props = 21509;
constexpr int VR_AT43_Marks = 21510;
constexpr int VR_AT43_Spawn = 21511;
constexpr int VR_AT43_Close = 21512;
constexpr int VR_AT43_Begin = 21513;
constexpr int VR_AT43_Frame = 21514;
constexpr int VR_Infect_TestOne = 21515;
constexpr int VR_AT37_Hold = 21516;
constexpr int VR_AT37_Row = 21517;
constexpr int VR_AT38_Board = 21518;
constexpr int VR_AT38_Text = 21519;
constexpr int VR_AT38_Fight = 21520;
constexpr int VR_AT38_Read = 21521;
constexpr int VR_AT38_Wave = 21522;
constexpr int VR_AT38_Mid = 21523;
constexpr int VR_AT38_Time = 21524;
constexpr int VR_AT38_Score = 21525;
constexpr int VR_AT38_Bar = 21526;
constexpr int VR_AT38_Keep = 21527;
constexpr int VR_AT38_Begin = 21528;
constexpr int VR_AT37_Begin = 21530;
constexpr int VR_AT37_Finish = 21531;
constexpr int VR_AT37_Frame = 21532;
constexpr int VR_AT39_Read = 21533;
constexpr int VR_AT39_Hand = 21534;
constexpr int VR_AT39_Shown = 21535;
constexpr int VR_AT39_Begin = 21536;
constexpr int VR_AT39_Frame = 21537;
constexpr int VR_AT42_Begin = 21538;
constexpr int VR_AT42_Frame = 21539;
constexpr int VR_AT40_Next = 21540;
constexpr int VR_AT40_ClearDrops = 21541;
constexpr int VR_AT40_Begin = 21542;
constexpr int VR_AT40_Frame = 21543;
constexpr int VR_ARENA_Test_Frame = 21544;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_arena_test.qc:91
void ArrayGet_VR_AT_CVARS (float __indexg)
{
	QCPP_ENTERF(25159, 2);
	// {
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 37.0f)
		{
			if (__indexg < 19.0f)
			{
				if (__indexg < 10.0f)
				{
					if (__indexg < 5.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG(g::VR_AT_CVARS_); return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG(g::VR_AT_CVARS_ + 1); return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG(g::VR_AT_CVARS_ + 2); return;
						}
						if (__indexg < 4.0f)
						{
							QCPP_RETURNG(g::VR_AT_CVARS_ + 3); return;
						}
					}
					if (__indexg < 7.0f)
					{
						if (__indexg < 5.0f)
						{
							QCPP_RETURNG(g::VR_AT_CVARS_ + 4); return;
						}
						if (__indexg < 6.0f)
						{
							QCPP_RETURNG(g::VR_AT_CVARS_ + 5); return;
						}
					}
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG(g::VR_AT_CVARS_ + 6); return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG(g::VR_AT_CVARS_ + 7); return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG(g::VR_AT_CVARS_ + 8); return;
					}
				}
				if (__indexg < 14.0f)
				{
					if (__indexg < 10.0f)
					{
						QCPP_RETURNG(g::VR_AT_CVARS_ + 9); return;
					}
					if (__indexg < 11.0f)
					{
						QCPP_RETURNG(g::VR_AT_CVARS_ + 10); return;
					}
					if (__indexg < 12.0f)
					{
						QCPP_RETURNG(g::VR_AT_CVARS_ + 11); return;
					}
					if (__indexg < 13.0f)
					{
						QCPP_RETURNG(g::VR_AT_CVARS_ + 12); return;
					}
				}
				if (__indexg < 16.0f)
				{
					if (__indexg < 14.0f)
					{
						QCPP_RETURNG(g::VR_AT_CVARS_ + 13); return;
					}
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG(g::VR_AT_CVARS_ + 14); return;
					}
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG(g::VR_AT_CVARS_ + 15); return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG(g::VR_AT_CVARS_ + 16); return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG(g::VR_AT_CVARS_ + 17); return;
				}
			}
			if (__indexg < 28.0f)
			{
				if (__indexg < 23.0f)
				{
					if (__indexg < 19.0f)
					{
						QCPP_RETURNG(g::VR_AT_CVARS_ + 18); return;
					}
					if (__indexg < 20.0f)
					{
						QCPP_RETURNG(g::VR_AT_CVARS_ + 19); return;
					}
					if (__indexg < 21.0f)
					{
						QCPP_RETURNG(g::VR_AT_CVARS_ + 20); return;
					}
					if (__indexg < 22.0f)
					{
						QCPP_RETURNG(g::VR_AT_CVARS_ + 21); return;
					}
				}
				if (__indexg < 25.0f)
				{
					if (__indexg < 23.0f)
					{
						QCPP_RETURNG(g::VR_AT_CVARS_ + 22); return;
					}
					if (__indexg < 24.0f)
					{
						QCPP_RETURNG(g::VR_AT_CVARS_ + 23); return;
					}
				}
				if (__indexg < 25.0f)
				{
					QCPP_RETURNG(g::VR_AT_CVARS_ + 24); return;
				}
				if (__indexg < 26.0f)
				{
					QCPP_RETURNG(g::VR_AT_CVARS_ + 25); return;
				}
				if (__indexg < 27.0f)
				{
					QCPP_RETURNG(g::VR_AT_CVARS_ + 26); return;
				}
			}
			if (__indexg < 32.0f)
			{
				if (__indexg < 28.0f)
				{
					QCPP_RETURNG(g::VR_AT_CVARS_ + 27); return;
				}
				if (__indexg < 29.0f)
				{
					QCPP_RETURNG(g::VR_AT_CVARS_ + 28); return;
				}
				if (__indexg < 30.0f)
				{
					QCPP_RETURNG(g::VR_AT_CVARS_ + 29); return;
				}
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG(g::VR_AT_CVARS_ + 30); return;
				}
			}
			if (__indexg < 34.0f)
			{
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG(g::VR_AT_CVARS_ + 31); return;
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG(g::VR_AT_CVARS_ + 32); return;
				}
			}
			if (__indexg < 34.0f)
			{
				QCPP_RETURNG(g::VR_AT_CVARS_ + 33); return;
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG(g::VR_AT_CVARS_ + 34); return;
			}
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG(g::VR_AT_CVARS_ + 35); return;
			}
		}
		if (__indexg < 55.0f)
		{
			if (__indexg < 46.0f)
			{
				if (__indexg < 41.0f)
				{
					if (__indexg < 37.0f)
					{
						QCPP_RETURNG(g::VR_AT_CVARS_ + 36); return;
					}
					if (__indexg < 38.0f)
					{
						QCPP_RETURNG(g::VR_AT_CVARS_ + 37); return;
					}
					if (__indexg < 39.0f)
					{
						QCPP_RETURNG(g::VR_AT_CVARS_ + 38); return;
					}
					if (__indexg < 40.0f)
					{
						QCPP_RETURNG(g::VR_AT_CVARS_ + 39); return;
					}
				}
				if (__indexg < 43.0f)
				{
					if (__indexg < 41.0f)
					{
						QCPP_RETURNG(g::VR_AT_CVARS_ + 40); return;
					}
					if (__indexg < 42.0f)
					{
						QCPP_RETURNG(g::VR_AT_CVARS_ + 41); return;
					}
				}
				if (__indexg < 43.0f)
				{
					QCPP_RETURNG(g::VR_AT_CVARS_ + 42); return;
				}
				if (__indexg < 44.0f)
				{
					QCPP_RETURNG(g::VR_AT_CVARS_ + 43); return;
				}
				if (__indexg < 45.0f)
				{
					QCPP_RETURNG(g::VR_AT_CVARS_ + 44); return;
				}
			}
			if (__indexg < 50.0f)
			{
				if (__indexg < 46.0f)
				{
					QCPP_RETURNG(g::VR_AT_CVARS_ + 45); return;
				}
				if (__indexg < 47.0f)
				{
					QCPP_RETURNG(g::VR_AT_CVARS_ + 46); return;
				}
				if (__indexg < 48.0f)
				{
					QCPP_RETURNG(g::VR_AT_CVARS_ + 47); return;
				}
				if (__indexg < 49.0f)
				{
					QCPP_RETURNG(g::VR_AT_CVARS_ + 48); return;
				}
			}
			if (__indexg < 52.0f)
			{
				if (__indexg < 50.0f)
				{
					QCPP_RETURNG(g::VR_AT_CVARS_ + 49); return;
				}
				if (__indexg < 51.0f)
				{
					QCPP_RETURNG(g::VR_AT_CVARS_ + 50); return;
				}
			}
			if (__indexg < 52.0f)
			{
				QCPP_RETURNG(g::VR_AT_CVARS_ + 51); return;
			}
			if (__indexg < 53.0f)
			{
				QCPP_RETURNG(g::VR_AT_CVARS_ + 52); return;
			}
			if (__indexg < 54.0f)
			{
				QCPP_RETURNG(g::VR_AT_CVARS_ + 53); return;
			}
		}
		if (__indexg < 64.0f)
		{
			if (__indexg < 59.0f)
			{
				if (__indexg < 55.0f)
				{
					QCPP_RETURNG(g::VR_AT_CVARS_ + 54); return;
				}
				if (__indexg < 56.0f)
				{
					QCPP_RETURNG(g::VR_AT_CVARS_ + 55); return;
				}
				if (__indexg < 57.0f)
				{
					QCPP_RETURNG(g::VR_AT_CVARS_ + 56); return;
				}
				if (__indexg < 58.0f)
				{
					QCPP_RETURNG(g::VR_AT_CVARS_ + 57); return;
				}
			}
			if (__indexg < 61.0f)
			{
				if (__indexg < 59.0f)
				{
					QCPP_RETURNG(g::VR_AT_CVARS_ + 58); return;
				}
				if (__indexg < 60.0f)
				{
					QCPP_RETURNG(g::VR_AT_CVARS_ + 59); return;
				}
			}
			if (__indexg < 61.0f)
			{
				QCPP_RETURNG(g::VR_AT_CVARS_ + 60); return;
			}
			if (__indexg < 62.0f)
			{
				QCPP_RETURNG(g::VR_AT_CVARS_ + 61); return;
			}
			if (__indexg < 63.0f)
			{
				QCPP_RETURNG(g::VR_AT_CVARS_ + 62); return;
			}
		}
		if (__indexg < 68.0f)
		{
			if (__indexg < 64.0f)
			{
				QCPP_RETURNG(g::VR_AT_CVARS_ + 63); return;
			}
			if (__indexg < 65.0f)
			{
				QCPP_RETURNG(g::VR_AT_CVARS_ + 64); return;
			}
			if (__indexg < 66.0f)
			{
				QCPP_RETURNG(g::VR_AT_CVARS_ + 65); return;
			}
			if (__indexg < 67.0f)
			{
				QCPP_RETURNG(g::VR_AT_CVARS_ + 66); return;
			}
		}
		if (__indexg < 70.0f)
		{
			if (__indexg < 68.0f)
			{
				QCPP_RETURNG(g::VR_AT_CVARS_ + 67); return;
			}
			if (__indexg < 69.0f)
			{
				QCPP_RETURNG(g::VR_AT_CVARS_ + 68); return;
			}
		}
		if (__indexg < 70.0f)
		{
			QCPP_RETURNG(g::VR_AT_CVARS_ + 69); return;
		}
		if (__indexg < 71.0f)
		{
			QCPP_RETURNG(g::VR_AT_CVARS_ + 70); return;
		}
		if (__indexg < 72.0f)
		{
			QCPP_RETURNG(g::VR_AT_CVARS_ + 71); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 72.0f));
	QCPP_RETURNG(g::VR_AT_CVARS_ + 71); return;
}

// vr_arena_test.qc:74
void ArraySet_vr_at_keep (float indexs___, float value___)
{
	QCPP_ENTERF(25160, 2);
	// float vr_at_keep[35];    // the cvars the tests set, put back at the end
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 35.0f))
		{
			if (indexs___ < 18.0f)
			{
				if (indexs___ < 9.0f)
				{
					if (indexs___ < 5.0f)
					{
						if (indexs___ < 1.0f)
						{
							G->vr_at_keep[0] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 2.0f)
						{
							G->vr_at_keep[1] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 3.0f)
						{
							G->vr_at_keep[2] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 4.0f)
						{
							G->vr_at_keep[3] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 5.0f)
					{
						G->vr_at_keep[4] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 6.0f)
					{
						G->vr_at_keep[5] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 7.0f)
					{
						G->vr_at_keep[6] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 8.0f)
					{
						G->vr_at_keep[7] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 9.0f)
					{
						G->vr_at_keep[8] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 10.0f)
					{
						G->vr_at_keep[9] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 11.0f)
					{
						G->vr_at_keep[10] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 12.0f)
					{
						G->vr_at_keep[11] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 15.0f)
				{
					if (indexs___ < 13.0f)
					{
						G->vr_at_keep[12] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 14.0f)
					{
						G->vr_at_keep[13] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 15.0f)
				{
					G->vr_at_keep[14] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 16.0f)
				{
					G->vr_at_keep[15] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 17.0f)
				{
					G->vr_at_keep[16] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 27.0f)
			{
				if (indexs___ < 22.0f)
				{
					if (indexs___ < 18.0f)
					{
						G->vr_at_keep[17] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 19.0f)
					{
						G->vr_at_keep[18] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 20.0f)
					{
						G->vr_at_keep[19] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 21.0f)
					{
						G->vr_at_keep[20] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 24.0f)
				{
					if (indexs___ < 22.0f)
					{
						G->vr_at_keep[21] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 23.0f)
					{
						G->vr_at_keep[22] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 24.0f)
				{
					G->vr_at_keep[23] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 25.0f)
				{
					G->vr_at_keep[24] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 26.0f)
				{
					G->vr_at_keep[25] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 31.0f)
			{
				if (indexs___ < 27.0f)
				{
					G->vr_at_keep[26] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 28.0f)
				{
					G->vr_at_keep[27] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 29.0f)
				{
					G->vr_at_keep[28] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 30.0f)
				{
					G->vr_at_keep[29] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 33.0f)
			{
				if (indexs___ < 31.0f)
				{
					G->vr_at_keep[30] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 32.0f)
				{
					G->vr_at_keep[31] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 33.0f)
			{
				G->vr_at_keep[32] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 34.0f)
			{
				G->vr_at_keep[33] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 35.0f)
			{
				G->vr_at_keep[34] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_arena_test.qc:74
void ArrayGet_vr_at_keep (float __indexg)
{
	QCPP_ENTERF(25161, 2);
	// float vr_at_keep[35];    // the cvars the tests set, put back at the end
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 18.0f)
		{
			if (__indexg < 9.0f)
			{
				if (__indexg < 5.0f)
				{
					if (__indexg < 1.0f)
					{
						QCPP_RETURNG(g::vr_at_keep); return;
					}
					if (__indexg < 2.0f)
					{
						QCPP_RETURNG(g::vr_at_keep + 1); return;
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG(g::vr_at_keep + 2); return;
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG(g::vr_at_keep + 3); return;
					}
				}
				if (__indexg < 5.0f)
				{
					QCPP_RETURNG(g::vr_at_keep + 4); return;
				}
				if (__indexg < 6.0f)
				{
					QCPP_RETURNG(g::vr_at_keep + 5); return;
				}
				if (__indexg < 7.0f)
				{
					QCPP_RETURNG(g::vr_at_keep + 6); return;
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG(g::vr_at_keep + 7); return;
				}
			}
			if (__indexg < 13.0f)
			{
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG(g::vr_at_keep + 8); return;
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG(g::vr_at_keep + 9); return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG(g::vr_at_keep + 10); return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG(g::vr_at_keep + 11); return;
				}
			}
			if (__indexg < 15.0f)
			{
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG(g::vr_at_keep + 12); return;
				}
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG(g::vr_at_keep + 13); return;
				}
			}
			if (__indexg < 15.0f)
			{
				QCPP_RETURNG(g::vr_at_keep + 14); return;
			}
			if (__indexg < 16.0f)
			{
				QCPP_RETURNG(g::vr_at_keep + 15); return;
			}
			if (__indexg < 17.0f)
			{
				QCPP_RETURNG(g::vr_at_keep + 16); return;
			}
		}
		if (__indexg < 27.0f)
		{
			if (__indexg < 22.0f)
			{
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG(g::vr_at_keep + 17); return;
				}
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG(g::vr_at_keep + 18); return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG(g::vr_at_keep + 19); return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG(g::vr_at_keep + 20); return;
				}
			}
			if (__indexg < 24.0f)
			{
				if (__indexg < 22.0f)
				{
					QCPP_RETURNG(g::vr_at_keep + 21); return;
				}
				if (__indexg < 23.0f)
				{
					QCPP_RETURNG(g::vr_at_keep + 22); return;
				}
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG(g::vr_at_keep + 23); return;
			}
			if (__indexg < 25.0f)
			{
				QCPP_RETURNG(g::vr_at_keep + 24); return;
			}
			if (__indexg < 26.0f)
			{
				QCPP_RETURNG(g::vr_at_keep + 25); return;
			}
		}
		if (__indexg < 31.0f)
		{
			if (__indexg < 27.0f)
			{
				QCPP_RETURNG(g::vr_at_keep + 26); return;
			}
			if (__indexg < 28.0f)
			{
				QCPP_RETURNG(g::vr_at_keep + 27); return;
			}
			if (__indexg < 29.0f)
			{
				QCPP_RETURNG(g::vr_at_keep + 28); return;
			}
			if (__indexg < 30.0f)
			{
				QCPP_RETURNG(g::vr_at_keep + 29); return;
			}
		}
		if (__indexg < 33.0f)
		{
			if (__indexg < 31.0f)
			{
				QCPP_RETURNG(g::vr_at_keep + 30); return;
			}
			if (__indexg < 32.0f)
			{
				QCPP_RETURNG(g::vr_at_keep + 31); return;
			}
		}
		if (__indexg < 33.0f)
		{
			QCPP_RETURNG(g::vr_at_keep + 32); return;
		}
		if (__indexg < 34.0f)
		{
			QCPP_RETURNG(g::vr_at_keep + 33); return;
		}
		if (__indexg < 35.0f)
		{
			QCPP_RETURNG(g::vr_at_keep + 34); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 35.0f));
	QCPP_RETURNG(g::vr_at_keep + 34); return;
}

// vr_arena_test.qc:2612
void ArraySet_vr_at12_first (float indexs___, float value___)
{
	QCPP_ENTERF(25162, 2);
	// float vr_at12_first[AR_T12_ROWS]; // the first wave a row's gun was in a (non-boss) humanoid's hands, over the runs
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 34.0f))
		{
			if (indexs___ < 18.0f)
			{
				if (indexs___ < 9.0f)
				{
					if (indexs___ < 5.0f)
					{
						if (indexs___ < 1.0f)
						{
							G->vr_at12_first[0] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 2.0f)
						{
							G->vr_at12_first[1] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 3.0f)
						{
							G->vr_at12_first[2] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 4.0f)
						{
							G->vr_at12_first[3] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 5.0f)
					{
						G->vr_at12_first[4] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 6.0f)
					{
						G->vr_at12_first[5] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 7.0f)
					{
						G->vr_at12_first[6] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 8.0f)
					{
						G->vr_at12_first[7] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 9.0f)
					{
						G->vr_at12_first[8] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 10.0f)
					{
						G->vr_at12_first[9] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 11.0f)
					{
						G->vr_at12_first[10] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 12.0f)
					{
						G->vr_at12_first[11] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 15.0f)
				{
					if (indexs___ < 13.0f)
					{
						G->vr_at12_first[12] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 14.0f)
					{
						G->vr_at12_first[13] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 15.0f)
				{
					G->vr_at12_first[14] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 16.0f)
				{
					G->vr_at12_first[15] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 17.0f)
				{
					G->vr_at12_first[16] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 26.0f)
			{
				if (indexs___ < 22.0f)
				{
					if (indexs___ < 18.0f)
					{
						G->vr_at12_first[17] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 19.0f)
					{
						G->vr_at12_first[18] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 20.0f)
					{
						G->vr_at12_first[19] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 21.0f)
					{
						G->vr_at12_first[20] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 22.0f)
				{
					G->vr_at12_first[21] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 23.0f)
				{
					G->vr_at12_first[22] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 24.0f)
				{
					G->vr_at12_first[23] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 25.0f)
				{
					G->vr_at12_first[24] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 30.0f)
			{
				if (indexs___ < 26.0f)
				{
					G->vr_at12_first[25] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 27.0f)
				{
					G->vr_at12_first[26] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 28.0f)
				{
					G->vr_at12_first[27] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 29.0f)
				{
					G->vr_at12_first[28] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 32.0f)
			{
				if (indexs___ < 30.0f)
				{
					G->vr_at12_first[29] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 31.0f)
				{
					G->vr_at12_first[30] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 32.0f)
			{
				G->vr_at12_first[31] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 33.0f)
			{
				G->vr_at12_first[32] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 34.0f)
			{
				G->vr_at12_first[33] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_arena_test.qc:2614
void ArraySet_vr_at12_ntr (float indexs___, float value___)
{
	QCPP_ENTERF(25163, 2);
	// float vr_at12_ntr[AR_T12_ROWS];   // over the runs: a row's guns on its trickle waves (eligible .. pool - 1) ...
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 34.0f))
		{
			if (indexs___ < 18.0f)
			{
				if (indexs___ < 9.0f)
				{
					if (indexs___ < 5.0f)
					{
						if (indexs___ < 1.0f)
						{
							G->vr_at12_ntr[0] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 2.0f)
						{
							G->vr_at12_ntr[1] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 3.0f)
						{
							G->vr_at12_ntr[2] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 4.0f)
						{
							G->vr_at12_ntr[3] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 5.0f)
					{
						G->vr_at12_ntr[4] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 6.0f)
					{
						G->vr_at12_ntr[5] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 7.0f)
					{
						G->vr_at12_ntr[6] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 8.0f)
					{
						G->vr_at12_ntr[7] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 9.0f)
					{
						G->vr_at12_ntr[8] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 10.0f)
					{
						G->vr_at12_ntr[9] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 11.0f)
					{
						G->vr_at12_ntr[10] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 12.0f)
					{
						G->vr_at12_ntr[11] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 15.0f)
				{
					if (indexs___ < 13.0f)
					{
						G->vr_at12_ntr[12] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 14.0f)
					{
						G->vr_at12_ntr[13] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 15.0f)
				{
					G->vr_at12_ntr[14] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 16.0f)
				{
					G->vr_at12_ntr[15] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 17.0f)
				{
					G->vr_at12_ntr[16] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 26.0f)
			{
				if (indexs___ < 22.0f)
				{
					if (indexs___ < 18.0f)
					{
						G->vr_at12_ntr[17] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 19.0f)
					{
						G->vr_at12_ntr[18] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 20.0f)
					{
						G->vr_at12_ntr[19] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 21.0f)
					{
						G->vr_at12_ntr[20] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 22.0f)
				{
					G->vr_at12_ntr[21] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 23.0f)
				{
					G->vr_at12_ntr[22] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 24.0f)
				{
					G->vr_at12_ntr[23] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 25.0f)
				{
					G->vr_at12_ntr[24] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 30.0f)
			{
				if (indexs___ < 26.0f)
				{
					G->vr_at12_ntr[25] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 27.0f)
				{
					G->vr_at12_ntr[26] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 28.0f)
				{
					G->vr_at12_ntr[27] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 29.0f)
				{
					G->vr_at12_ntr[28] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 32.0f)
			{
				if (indexs___ < 30.0f)
				{
					G->vr_at12_ntr[29] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 31.0f)
				{
					G->vr_at12_ntr[30] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 32.0f)
			{
				G->vr_at12_ntr[31] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 33.0f)
			{
				G->vr_at12_ntr[32] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 34.0f)
			{
				G->vr_at12_ntr[33] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_arena_test.qc:2615
void ArraySet_vr_at12_npool (float indexs___, float value___)
{
	QCPP_ENTERF(25164, 2);
	// float vr_at12_npool[AR_T12_ROWS]; // ... and in the pool after (up to wave AR_T12_LAST)
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 34.0f))
		{
			if (indexs___ < 18.0f)
			{
				if (indexs___ < 9.0f)
				{
					if (indexs___ < 5.0f)
					{
						if (indexs___ < 1.0f)
						{
							G->vr_at12_npool[0] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 2.0f)
						{
							G->vr_at12_npool[1] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 3.0f)
						{
							G->vr_at12_npool[2] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 4.0f)
						{
							G->vr_at12_npool[3] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 5.0f)
					{
						G->vr_at12_npool[4] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 6.0f)
					{
						G->vr_at12_npool[5] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 7.0f)
					{
						G->vr_at12_npool[6] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 8.0f)
					{
						G->vr_at12_npool[7] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 9.0f)
					{
						G->vr_at12_npool[8] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 10.0f)
					{
						G->vr_at12_npool[9] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 11.0f)
					{
						G->vr_at12_npool[10] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 12.0f)
					{
						G->vr_at12_npool[11] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 15.0f)
				{
					if (indexs___ < 13.0f)
					{
						G->vr_at12_npool[12] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 14.0f)
					{
						G->vr_at12_npool[13] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 15.0f)
				{
					G->vr_at12_npool[14] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 16.0f)
				{
					G->vr_at12_npool[15] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 17.0f)
				{
					G->vr_at12_npool[16] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 26.0f)
			{
				if (indexs___ < 22.0f)
				{
					if (indexs___ < 18.0f)
					{
						G->vr_at12_npool[17] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 19.0f)
					{
						G->vr_at12_npool[18] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 20.0f)
					{
						G->vr_at12_npool[19] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 21.0f)
					{
						G->vr_at12_npool[20] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 22.0f)
				{
					G->vr_at12_npool[21] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 23.0f)
				{
					G->vr_at12_npool[22] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 24.0f)
				{
					G->vr_at12_npool[23] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 25.0f)
				{
					G->vr_at12_npool[24] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 30.0f)
			{
				if (indexs___ < 26.0f)
				{
					G->vr_at12_npool[25] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 27.0f)
				{
					G->vr_at12_npool[26] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 28.0f)
				{
					G->vr_at12_npool[27] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 29.0f)
				{
					G->vr_at12_npool[28] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 32.0f)
			{
				if (indexs___ < 30.0f)
				{
					G->vr_at12_npool[29] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 31.0f)
				{
					G->vr_at12_npool[30] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 32.0f)
			{
				G->vr_at12_npool[31] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 33.0f)
			{
				G->vr_at12_npool[32] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 34.0f)
			{
				G->vr_at12_npool[33] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_arena_test.qc:2613
void ArraySet_vr_at12_cnt (float indexs___, float value___)
{
	QCPP_ENTERF(25165, 2);
	// float vr_at12_cnt[AR_T12_ROWS];   // this plan's (non-boss) humanoids holding a row's gun (VR_AT12_Count)
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 34.0f))
		{
			if (indexs___ < 18.0f)
			{
				if (indexs___ < 9.0f)
				{
					if (indexs___ < 5.0f)
					{
						if (indexs___ < 1.0f)
						{
							G->vr_at12_cnt[0] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 2.0f)
						{
							G->vr_at12_cnt[1] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 3.0f)
						{
							G->vr_at12_cnt[2] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 4.0f)
						{
							G->vr_at12_cnt[3] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 5.0f)
					{
						G->vr_at12_cnt[4] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 6.0f)
					{
						G->vr_at12_cnt[5] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 7.0f)
					{
						G->vr_at12_cnt[6] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 8.0f)
					{
						G->vr_at12_cnt[7] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 9.0f)
					{
						G->vr_at12_cnt[8] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 10.0f)
					{
						G->vr_at12_cnt[9] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 11.0f)
					{
						G->vr_at12_cnt[10] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 12.0f)
					{
						G->vr_at12_cnt[11] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 15.0f)
				{
					if (indexs___ < 13.0f)
					{
						G->vr_at12_cnt[12] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 14.0f)
					{
						G->vr_at12_cnt[13] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 15.0f)
				{
					G->vr_at12_cnt[14] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 16.0f)
				{
					G->vr_at12_cnt[15] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 17.0f)
				{
					G->vr_at12_cnt[16] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 26.0f)
			{
				if (indexs___ < 22.0f)
				{
					if (indexs___ < 18.0f)
					{
						G->vr_at12_cnt[17] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 19.0f)
					{
						G->vr_at12_cnt[18] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 20.0f)
					{
						G->vr_at12_cnt[19] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 21.0f)
					{
						G->vr_at12_cnt[20] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 22.0f)
				{
					G->vr_at12_cnt[21] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 23.0f)
				{
					G->vr_at12_cnt[22] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 24.0f)
				{
					G->vr_at12_cnt[23] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 25.0f)
				{
					G->vr_at12_cnt[24] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 30.0f)
			{
				if (indexs___ < 26.0f)
				{
					G->vr_at12_cnt[25] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 27.0f)
				{
					G->vr_at12_cnt[26] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 28.0f)
				{
					G->vr_at12_cnt[27] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 29.0f)
				{
					G->vr_at12_cnt[28] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 32.0f)
			{
				if (indexs___ < 30.0f)
				{
					G->vr_at12_cnt[29] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 31.0f)
				{
					G->vr_at12_cnt[30] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 32.0f)
			{
				G->vr_at12_cnt[31] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 33.0f)
			{
				G->vr_at12_cnt[32] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 34.0f)
			{
				G->vr_at12_cnt[33] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_arena_test.qc:2613
void ArrayGet_vr_at12_cnt (float __indexg)
{
	QCPP_ENTERF(25166, 2);
	// float vr_at12_cnt[AR_T12_ROWS];   // this plan's (non-boss) humanoids holding a row's gun (VR_AT12_Count)
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 18.0f)
		{
			if (__indexg < 9.0f)
			{
				if (__indexg < 5.0f)
				{
					if (__indexg < 1.0f)
					{
						QCPP_RETURNG(g::vr_at12_cnt); return;
					}
					if (__indexg < 2.0f)
					{
						QCPP_RETURNG(g::vr_at12_cnt + 1); return;
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG(g::vr_at12_cnt + 2); return;
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG(g::vr_at12_cnt + 3); return;
					}
				}
				if (__indexg < 5.0f)
				{
					QCPP_RETURNG(g::vr_at12_cnt + 4); return;
				}
				if (__indexg < 6.0f)
				{
					QCPP_RETURNG(g::vr_at12_cnt + 5); return;
				}
				if (__indexg < 7.0f)
				{
					QCPP_RETURNG(g::vr_at12_cnt + 6); return;
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG(g::vr_at12_cnt + 7); return;
				}
			}
			if (__indexg < 13.0f)
			{
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG(g::vr_at12_cnt + 8); return;
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG(g::vr_at12_cnt + 9); return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG(g::vr_at12_cnt + 10); return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG(g::vr_at12_cnt + 11); return;
				}
			}
			if (__indexg < 15.0f)
			{
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG(g::vr_at12_cnt + 12); return;
				}
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG(g::vr_at12_cnt + 13); return;
				}
			}
			if (__indexg < 15.0f)
			{
				QCPP_RETURNG(g::vr_at12_cnt + 14); return;
			}
			if (__indexg < 16.0f)
			{
				QCPP_RETURNG(g::vr_at12_cnt + 15); return;
			}
			if (__indexg < 17.0f)
			{
				QCPP_RETURNG(g::vr_at12_cnt + 16); return;
			}
		}
		if (__indexg < 26.0f)
		{
			if (__indexg < 22.0f)
			{
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG(g::vr_at12_cnt + 17); return;
				}
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG(g::vr_at12_cnt + 18); return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG(g::vr_at12_cnt + 19); return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG(g::vr_at12_cnt + 20); return;
				}
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG(g::vr_at12_cnt + 21); return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG(g::vr_at12_cnt + 22); return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG(g::vr_at12_cnt + 23); return;
			}
			if (__indexg < 25.0f)
			{
				QCPP_RETURNG(g::vr_at12_cnt + 24); return;
			}
		}
		if (__indexg < 30.0f)
		{
			if (__indexg < 26.0f)
			{
				QCPP_RETURNG(g::vr_at12_cnt + 25); return;
			}
			if (__indexg < 27.0f)
			{
				QCPP_RETURNG(g::vr_at12_cnt + 26); return;
			}
			if (__indexg < 28.0f)
			{
				QCPP_RETURNG(g::vr_at12_cnt + 27); return;
			}
			if (__indexg < 29.0f)
			{
				QCPP_RETURNG(g::vr_at12_cnt + 28); return;
			}
		}
		if (__indexg < 32.0f)
		{
			if (__indexg < 30.0f)
			{
				QCPP_RETURNG(g::vr_at12_cnt + 29); return;
			}
			if (__indexg < 31.0f)
			{
				QCPP_RETURNG(g::vr_at12_cnt + 30); return;
			}
		}
		if (__indexg < 32.0f)
		{
			QCPP_RETURNG(g::vr_at12_cnt + 31); return;
		}
		if (__indexg < 33.0f)
		{
			QCPP_RETURNG(g::vr_at12_cnt + 32); return;
		}
		if (__indexg < 34.0f)
		{
			QCPP_RETURNG(g::vr_at12_cnt + 33); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 34.0f));
	QCPP_RETURNG(g::vr_at12_cnt + 33); return;
}

// vr_arena_test.qc:2612
void ArrayGet_vr_at12_first (float __indexg)
{
	QCPP_ENTERF(25167, 2);
	// float vr_at12_first[AR_T12_ROWS]; // the first wave a row's gun was in a (non-boss) humanoid's hands, over the runs
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 18.0f)
		{
			if (__indexg < 9.0f)
			{
				if (__indexg < 5.0f)
				{
					if (__indexg < 1.0f)
					{
						QCPP_RETURNG(g::vr_at12_first); return;
					}
					if (__indexg < 2.0f)
					{
						QCPP_RETURNG(g::vr_at12_first + 1); return;
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG(g::vr_at12_first + 2); return;
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG(g::vr_at12_first + 3); return;
					}
				}
				if (__indexg < 5.0f)
				{
					QCPP_RETURNG(g::vr_at12_first + 4); return;
				}
				if (__indexg < 6.0f)
				{
					QCPP_RETURNG(g::vr_at12_first + 5); return;
				}
				if (__indexg < 7.0f)
				{
					QCPP_RETURNG(g::vr_at12_first + 6); return;
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG(g::vr_at12_first + 7); return;
				}
			}
			if (__indexg < 13.0f)
			{
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG(g::vr_at12_first + 8); return;
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG(g::vr_at12_first + 9); return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG(g::vr_at12_first + 10); return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG(g::vr_at12_first + 11); return;
				}
			}
			if (__indexg < 15.0f)
			{
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG(g::vr_at12_first + 12); return;
				}
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG(g::vr_at12_first + 13); return;
				}
			}
			if (__indexg < 15.0f)
			{
				QCPP_RETURNG(g::vr_at12_first + 14); return;
			}
			if (__indexg < 16.0f)
			{
				QCPP_RETURNG(g::vr_at12_first + 15); return;
			}
			if (__indexg < 17.0f)
			{
				QCPP_RETURNG(g::vr_at12_first + 16); return;
			}
		}
		if (__indexg < 26.0f)
		{
			if (__indexg < 22.0f)
			{
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG(g::vr_at12_first + 17); return;
				}
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG(g::vr_at12_first + 18); return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG(g::vr_at12_first + 19); return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG(g::vr_at12_first + 20); return;
				}
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG(g::vr_at12_first + 21); return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG(g::vr_at12_first + 22); return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG(g::vr_at12_first + 23); return;
			}
			if (__indexg < 25.0f)
			{
				QCPP_RETURNG(g::vr_at12_first + 24); return;
			}
		}
		if (__indexg < 30.0f)
		{
			if (__indexg < 26.0f)
			{
				QCPP_RETURNG(g::vr_at12_first + 25); return;
			}
			if (__indexg < 27.0f)
			{
				QCPP_RETURNG(g::vr_at12_first + 26); return;
			}
			if (__indexg < 28.0f)
			{
				QCPP_RETURNG(g::vr_at12_first + 27); return;
			}
			if (__indexg < 29.0f)
			{
				QCPP_RETURNG(g::vr_at12_first + 28); return;
			}
		}
		if (__indexg < 32.0f)
		{
			if (__indexg < 30.0f)
			{
				QCPP_RETURNG(g::vr_at12_first + 29); return;
			}
			if (__indexg < 31.0f)
			{
				QCPP_RETURNG(g::vr_at12_first + 30); return;
			}
		}
		if (__indexg < 32.0f)
		{
			QCPP_RETURNG(g::vr_at12_first + 31); return;
		}
		if (__indexg < 33.0f)
		{
			QCPP_RETURNG(g::vr_at12_first + 32); return;
		}
		if (__indexg < 34.0f)
		{
			QCPP_RETURNG(g::vr_at12_first + 33); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 34.0f));
	QCPP_RETURNG(g::vr_at12_first + 33); return;
}

// vr_arena_test.qc:2615
void ArrayGet_vr_at12_npool (float __indexg)
{
	QCPP_ENTERF(25168, 2);
	// float vr_at12_npool[AR_T12_ROWS]; // ... and in the pool after (up to wave AR_T12_LAST)
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 18.0f)
		{
			if (__indexg < 9.0f)
			{
				if (__indexg < 5.0f)
				{
					if (__indexg < 1.0f)
					{
						QCPP_RETURNG(g::vr_at12_npool); return;
					}
					if (__indexg < 2.0f)
					{
						QCPP_RETURNG(g::vr_at12_npool + 1); return;
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG(g::vr_at12_npool + 2); return;
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG(g::vr_at12_npool + 3); return;
					}
				}
				if (__indexg < 5.0f)
				{
					QCPP_RETURNG(g::vr_at12_npool + 4); return;
				}
				if (__indexg < 6.0f)
				{
					QCPP_RETURNG(g::vr_at12_npool + 5); return;
				}
				if (__indexg < 7.0f)
				{
					QCPP_RETURNG(g::vr_at12_npool + 6); return;
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG(g::vr_at12_npool + 7); return;
				}
			}
			if (__indexg < 13.0f)
			{
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG(g::vr_at12_npool + 8); return;
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG(g::vr_at12_npool + 9); return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG(g::vr_at12_npool + 10); return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG(g::vr_at12_npool + 11); return;
				}
			}
			if (__indexg < 15.0f)
			{
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG(g::vr_at12_npool + 12); return;
				}
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG(g::vr_at12_npool + 13); return;
				}
			}
			if (__indexg < 15.0f)
			{
				QCPP_RETURNG(g::vr_at12_npool + 14); return;
			}
			if (__indexg < 16.0f)
			{
				QCPP_RETURNG(g::vr_at12_npool + 15); return;
			}
			if (__indexg < 17.0f)
			{
				QCPP_RETURNG(g::vr_at12_npool + 16); return;
			}
		}
		if (__indexg < 26.0f)
		{
			if (__indexg < 22.0f)
			{
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG(g::vr_at12_npool + 17); return;
				}
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG(g::vr_at12_npool + 18); return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG(g::vr_at12_npool + 19); return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG(g::vr_at12_npool + 20); return;
				}
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG(g::vr_at12_npool + 21); return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG(g::vr_at12_npool + 22); return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG(g::vr_at12_npool + 23); return;
			}
			if (__indexg < 25.0f)
			{
				QCPP_RETURNG(g::vr_at12_npool + 24); return;
			}
		}
		if (__indexg < 30.0f)
		{
			if (__indexg < 26.0f)
			{
				QCPP_RETURNG(g::vr_at12_npool + 25); return;
			}
			if (__indexg < 27.0f)
			{
				QCPP_RETURNG(g::vr_at12_npool + 26); return;
			}
			if (__indexg < 28.0f)
			{
				QCPP_RETURNG(g::vr_at12_npool + 27); return;
			}
			if (__indexg < 29.0f)
			{
				QCPP_RETURNG(g::vr_at12_npool + 28); return;
			}
		}
		if (__indexg < 32.0f)
		{
			if (__indexg < 30.0f)
			{
				QCPP_RETURNG(g::vr_at12_npool + 29); return;
			}
			if (__indexg < 31.0f)
			{
				QCPP_RETURNG(g::vr_at12_npool + 30); return;
			}
		}
		if (__indexg < 32.0f)
		{
			QCPP_RETURNG(g::vr_at12_npool + 31); return;
		}
		if (__indexg < 33.0f)
		{
			QCPP_RETURNG(g::vr_at12_npool + 32); return;
		}
		if (__indexg < 34.0f)
		{
			QCPP_RETURNG(g::vr_at12_npool + 33); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 34.0f));
	QCPP_RETURNG(g::vr_at12_npool + 33); return;
}

// vr_arena_test.qc:2614
void ArrayGet_vr_at12_ntr (float __indexg)
{
	QCPP_ENTERF(25169, 2);
	// float vr_at12_ntr[AR_T12_ROWS];   // over the runs: a row's guns on its trickle waves (eligible .. pool - 1) ...
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 18.0f)
		{
			if (__indexg < 9.0f)
			{
				if (__indexg < 5.0f)
				{
					if (__indexg < 1.0f)
					{
						QCPP_RETURNG(g::vr_at12_ntr); return;
					}
					if (__indexg < 2.0f)
					{
						QCPP_RETURNG(g::vr_at12_ntr + 1); return;
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG(g::vr_at12_ntr + 2); return;
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG(g::vr_at12_ntr + 3); return;
					}
				}
				if (__indexg < 5.0f)
				{
					QCPP_RETURNG(g::vr_at12_ntr + 4); return;
				}
				if (__indexg < 6.0f)
				{
					QCPP_RETURNG(g::vr_at12_ntr + 5); return;
				}
				if (__indexg < 7.0f)
				{
					QCPP_RETURNG(g::vr_at12_ntr + 6); return;
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG(g::vr_at12_ntr + 7); return;
				}
			}
			if (__indexg < 13.0f)
			{
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG(g::vr_at12_ntr + 8); return;
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG(g::vr_at12_ntr + 9); return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG(g::vr_at12_ntr + 10); return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG(g::vr_at12_ntr + 11); return;
				}
			}
			if (__indexg < 15.0f)
			{
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG(g::vr_at12_ntr + 12); return;
				}
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG(g::vr_at12_ntr + 13); return;
				}
			}
			if (__indexg < 15.0f)
			{
				QCPP_RETURNG(g::vr_at12_ntr + 14); return;
			}
			if (__indexg < 16.0f)
			{
				QCPP_RETURNG(g::vr_at12_ntr + 15); return;
			}
			if (__indexg < 17.0f)
			{
				QCPP_RETURNG(g::vr_at12_ntr + 16); return;
			}
		}
		if (__indexg < 26.0f)
		{
			if (__indexg < 22.0f)
			{
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG(g::vr_at12_ntr + 17); return;
				}
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG(g::vr_at12_ntr + 18); return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG(g::vr_at12_ntr + 19); return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG(g::vr_at12_ntr + 20); return;
				}
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG(g::vr_at12_ntr + 21); return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG(g::vr_at12_ntr + 22); return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG(g::vr_at12_ntr + 23); return;
			}
			if (__indexg < 25.0f)
			{
				QCPP_RETURNG(g::vr_at12_ntr + 24); return;
			}
		}
		if (__indexg < 30.0f)
		{
			if (__indexg < 26.0f)
			{
				QCPP_RETURNG(g::vr_at12_ntr + 25); return;
			}
			if (__indexg < 27.0f)
			{
				QCPP_RETURNG(g::vr_at12_ntr + 26); return;
			}
			if (__indexg < 28.0f)
			{
				QCPP_RETURNG(g::vr_at12_ntr + 27); return;
			}
			if (__indexg < 29.0f)
			{
				QCPP_RETURNG(g::vr_at12_ntr + 28); return;
			}
		}
		if (__indexg < 32.0f)
		{
			if (__indexg < 30.0f)
			{
				QCPP_RETURNG(g::vr_at12_ntr + 29); return;
			}
			if (__indexg < 31.0f)
			{
				QCPP_RETURNG(g::vr_at12_ntr + 30); return;
			}
		}
		if (__indexg < 32.0f)
		{
			QCPP_RETURNG(g::vr_at12_ntr + 31); return;
		}
		if (__indexg < 33.0f)
		{
			QCPP_RETURNG(g::vr_at12_ntr + 32); return;
		}
		if (__indexg < 34.0f)
		{
			QCPP_RETURNG(g::vr_at12_ntr + 33); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 34.0f));
	QCPP_RETURNG(g::vr_at12_ntr + 33); return;
}

// vr_arena_test.qc:2952
void ArraySet_vr_at15_pick (float indexs___, glm::vec3 value___)
{
	QCPP_ENTERF(25170, 2);
	// vector vr_at15_pick[18];         // three seeds' picks (AR_T15_PICKS each)
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 18.0f))
		{
			if (indexs___ < 10.0f)
			{
				if (indexs___ < 5.0f)
				{
					if (indexs___ < 1.0f)
					{
						G->vr_at15_pick[0] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 2.0f)
					{
						G->vr_at15_pick[1] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 3.0f)
					{
						G->vr_at15_pick[2] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 4.0f)
					{
						G->vr_at15_pick[3] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 7.0f)
				{
					if (indexs___ < 5.0f)
					{
						G->vr_at15_pick[4] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 6.0f)
					{
						G->vr_at15_pick[5] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 7.0f)
				{
					G->vr_at15_pick[6] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 8.0f)
				{
					G->vr_at15_pick[7] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 9.0f)
				{
					G->vr_at15_pick[8] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 14.0f)
			{
				if (indexs___ < 10.0f)
				{
					G->vr_at15_pick[9] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 11.0f)
				{
					G->vr_at15_pick[10] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 12.0f)
				{
					G->vr_at15_pick[11] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 13.0f)
				{
					G->vr_at15_pick[12] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 16.0f)
			{
				if (indexs___ < 14.0f)
				{
					G->vr_at15_pick[13] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 15.0f)
				{
					G->vr_at15_pick[14] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 16.0f)
			{
				G->vr_at15_pick[15] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 17.0f)
			{
				G->vr_at15_pick[16] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 18.0f)
			{
				G->vr_at15_pick[17] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_arena_test.qc:2952
void ArrayGet_vr_at15_pick (float __indexg)
{
	QCPP_ENTERF(25171, 2);
	// vector vr_at15_pick[18];         // three seeds' picks (AR_T15_PICKS each)
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 10.0f)
		{
			if (__indexg < 5.0f)
			{
				if (__indexg < 1.0f)
				{
					QCPP_RETURNG(g::vr_at15_pick); return;
				}
				if (__indexg < 2.0f)
				{
					QCPP_RETURNG(g::vr_at15_pick + 3); return;
				}
				if (__indexg < 3.0f)
				{
					QCPP_RETURNG(g::vr_at15_pick + 6); return;
				}
				if (__indexg < 4.0f)
				{
					QCPP_RETURNG(g::vr_at15_pick + 9); return;
				}
			}
			if (__indexg < 7.0f)
			{
				if (__indexg < 5.0f)
				{
					QCPP_RETURNG(g::vr_at15_pick + 12); return;
				}
				if (__indexg < 6.0f)
				{
					QCPP_RETURNG(g::vr_at15_pick + 15); return;
				}
			}
			if (__indexg < 7.0f)
			{
				QCPP_RETURNG(g::vr_at15_pick + 18); return;
			}
			if (__indexg < 8.0f)
			{
				QCPP_RETURNG(g::vr_at15_pick + 21); return;
			}
			if (__indexg < 9.0f)
			{
				QCPP_RETURNG(g::vr_at15_pick + 24); return;
			}
		}
		if (__indexg < 14.0f)
		{
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG(g::vr_at15_pick + 27); return;
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG(g::vr_at15_pick + 30); return;
			}
			if (__indexg < 12.0f)
			{
				QCPP_RETURNG(g::vr_at15_pick + 33); return;
			}
			if (__indexg < 13.0f)
			{
				QCPP_RETURNG(g::vr_at15_pick + 36); return;
			}
		}
		if (__indexg < 16.0f)
		{
			if (__indexg < 14.0f)
			{
				QCPP_RETURNG(g::vr_at15_pick + 39); return;
			}
			if (__indexg < 15.0f)
			{
				QCPP_RETURNG(g::vr_at15_pick + 42); return;
			}
		}
		if (__indexg < 16.0f)
		{
			QCPP_RETURNG(g::vr_at15_pick + 45); return;
		}
		if (__indexg < 17.0f)
		{
			QCPP_RETURNG(g::vr_at15_pick + 48); return;
		}
		if (__indexg < 18.0f)
		{
			QCPP_RETURNG(g::vr_at15_pick + 51); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 18.0f));
	QCPP_RETURNG(g::vr_at15_pick + 51); return;
}

// vr_arena_test.qc:3456
void ArraySet_at32_plan (float indexs___, float value___)
{
	QCPP_ENTERF(25172, 2);
	// float at32_plan[7];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 7.0f))
		{
			if (indexs___ < 4.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->at32_plan[0] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 2.0f)
				{
					G->at32_plan[1] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 3.0f)
				{
					G->at32_plan[2] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 4.0f)
			{
				G->at32_plan[3] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 5.0f)
			{
				G->at32_plan[4] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 6.0f)
			{
				G->at32_plan[5] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 7.0f)
			{
				G->at32_plan[6] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_arena_test.qc:3457
void ArraySet_at32_seen (float indexs___, float value___)
{
	QCPP_ENTERF(25173, 2);
	// float at32_seen[7];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 7.0f))
		{
			if (indexs___ < 4.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->at32_seen[0] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 2.0f)
				{
					G->at32_seen[1] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 3.0f)
				{
					G->at32_seen[2] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 4.0f)
			{
				G->at32_seen[3] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 5.0f)
			{
				G->at32_seen[4] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 6.0f)
			{
				G->at32_seen[5] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 7.0f)
			{
				G->at32_seen[6] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_arena_test.qc:3456
void ArrayGet_at32_plan (float __indexg)
{
	QCPP_ENTERF(25174, 2);
	// float at32_plan[7];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 4.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG(g::at32_plan); return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG(g::at32_plan + 1); return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG(g::at32_plan + 2); return;
			}
		}
		if (__indexg < 4.0f)
		{
			QCPP_RETURNG(g::at32_plan + 3); return;
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG(g::at32_plan + 4); return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG(g::at32_plan + 5); return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG(g::at32_plan + 6); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 7.0f));
	QCPP_RETURNG(g::at32_plan + 6); return;
}

// vr_arena_test.qc:3457
void ArrayGet_at32_seen (float __indexg)
{
	QCPP_ENTERF(25175, 2);
	// float at32_seen[7];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 4.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG(g::at32_seen); return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG(g::at32_seen + 1); return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG(g::at32_seen + 2); return;
			}
		}
		if (__indexg < 4.0f)
		{
			QCPP_RETURNG(g::at32_seen + 3); return;
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG(g::at32_seen + 4); return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG(g::at32_seen + 5); return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG(g::at32_seen + 6); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 7.0f));
	QCPP_RETURNG(g::at32_seen + 6); return;
}

// vr_arena_test.qc:3739
void ArraySet_at36_sum_level (float indexs___, float value___)
{
	QCPP_ENTERF(25176, 2);
	// float at36_sum_level[8];        // per kind and direction: kind * 2 + dir
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 8.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->at36_sum_level[0] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 2.0f)
				{
					G->at36_sum_level[1] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 3.0f)
				{
					G->at36_sum_level[2] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 4.0f)
				{
					G->at36_sum_level[3] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 5.0f)
			{
				G->at36_sum_level[4] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 6.0f)
			{
				G->at36_sum_level[5] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 7.0f)
			{
				G->at36_sum_level[6] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 8.0f)
			{
				G->at36_sum_level[7] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_arena_test.qc:3740
void ArraySet_at36_sum_arrive (float indexs___, float value___)
{
	QCPP_ENTERF(25177, 2);
	// float at36_sum_arrive[8];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 8.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->at36_sum_arrive[0] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 2.0f)
				{
					G->at36_sum_arrive[1] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 3.0f)
				{
					G->at36_sum_arrive[2] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 4.0f)
				{
					G->at36_sum_arrive[3] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 5.0f)
			{
				G->at36_sum_arrive[4] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 6.0f)
			{
				G->at36_sum_arrive[5] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 7.0f)
			{
				G->at36_sum_arrive[6] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 8.0f)
			{
				G->at36_sum_arrive[7] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_arena_test.qc:3741
void ArraySet_at36_sum_stall (float indexs___, float value___)
{
	QCPP_ENTERF(25178, 2);
	// float at36_sum_stall[8];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 8.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->at36_sum_stall[0] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 2.0f)
				{
					G->at36_sum_stall[1] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 3.0f)
				{
					G->at36_sum_stall[2] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 4.0f)
				{
					G->at36_sum_stall[3] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 5.0f)
			{
				G->at36_sum_stall[4] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 6.0f)
			{
				G->at36_sum_stall[5] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 7.0f)
			{
				G->at36_sum_stall[6] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 8.0f)
			{
				G->at36_sum_stall[7] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_arena_test.qc:3742
void ArraySet_at36_capped (float indexs___, float value___)
{
	QCPP_ENTERF(25179, 2);
	// float at36_capped[8];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 8.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->at36_capped[0] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 2.0f)
				{
					G->at36_capped[1] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 3.0f)
				{
					G->at36_capped[2] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 4.0f)
				{
					G->at36_capped[3] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 5.0f)
			{
				G->at36_capped[4] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 6.0f)
			{
				G->at36_capped[5] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 7.0f)
			{
				G->at36_capped[6] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 8.0f)
			{
				G->at36_capped[7] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_arena_test.qc:3743
void ArraySet_at36_nolevel (float indexs___, float value___)
{
	QCPP_ENTERF(25180, 2);
	// float at36_nolevel[8];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 8.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->at36_nolevel[0] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 2.0f)
				{
					G->at36_nolevel[1] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 3.0f)
				{
					G->at36_nolevel[2] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 4.0f)
				{
					G->at36_nolevel[3] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 5.0f)
			{
				G->at36_nolevel[4] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 6.0f)
			{
				G->at36_nolevel[5] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 7.0f)
			{
				G->at36_nolevel[6] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 8.0f)
			{
				G->at36_nolevel[7] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_arena_test.qc:3739
void ArrayGet_at36_sum_level (float __indexg)
{
	QCPP_ENTERF(25181, 2);
	// float at36_sum_level[8];        // per kind and direction: kind * 2 + dir
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG(g::at36_sum_level); return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG(g::at36_sum_level + 1); return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG(g::at36_sum_level + 2); return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG(g::at36_sum_level + 3); return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG(g::at36_sum_level + 4); return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG(g::at36_sum_level + 5); return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG(g::at36_sum_level + 6); return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG(g::at36_sum_level + 7); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 8.0f));
	QCPP_RETURNG(g::at36_sum_level + 7); return;
}

// vr_arena_test.qc:3740
void ArrayGet_at36_sum_arrive (float __indexg)
{
	QCPP_ENTERF(25182, 2);
	// float at36_sum_arrive[8];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG(g::at36_sum_arrive); return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG(g::at36_sum_arrive + 1); return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG(g::at36_sum_arrive + 2); return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG(g::at36_sum_arrive + 3); return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG(g::at36_sum_arrive + 4); return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG(g::at36_sum_arrive + 5); return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG(g::at36_sum_arrive + 6); return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG(g::at36_sum_arrive + 7); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 8.0f));
	QCPP_RETURNG(g::at36_sum_arrive + 7); return;
}

// vr_arena_test.qc:3741
void ArrayGet_at36_sum_stall (float __indexg)
{
	QCPP_ENTERF(25183, 2);
	// float at36_sum_stall[8];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG(g::at36_sum_stall); return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG(g::at36_sum_stall + 1); return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG(g::at36_sum_stall + 2); return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG(g::at36_sum_stall + 3); return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG(g::at36_sum_stall + 4); return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG(g::at36_sum_stall + 5); return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG(g::at36_sum_stall + 6); return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG(g::at36_sum_stall + 7); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 8.0f));
	QCPP_RETURNG(g::at36_sum_stall + 7); return;
}

// vr_arena_test.qc:3742
void ArrayGet_at36_capped (float __indexg)
{
	QCPP_ENTERF(25184, 2);
	// float at36_capped[8];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG(g::at36_capped); return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG(g::at36_capped + 1); return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG(g::at36_capped + 2); return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG(g::at36_capped + 3); return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG(g::at36_capped + 4); return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG(g::at36_capped + 5); return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG(g::at36_capped + 6); return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG(g::at36_capped + 7); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 8.0f));
	QCPP_RETURNG(g::at36_capped + 7); return;
}

// vr_arena_test.qc:3743
void ArrayGet_at36_nolevel (float __indexg)
{
	QCPP_ENTERF(25185, 2);
	// float at36_nolevel[8];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG(g::at36_nolevel); return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG(g::at36_nolevel + 1); return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG(g::at36_nolevel + 2); return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG(g::at36_nolevel + 3); return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG(g::at36_nolevel + 4); return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG(g::at36_nolevel + 5); return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG(g::at36_nolevel + 6); return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG(g::at36_nolevel + 7); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 8.0f));
	QCPP_RETURNG(g::at36_nolevel + 7); return;
}

// vr_arena_test.qc:3953
void ArraySet_at41_sum_level (float indexs___, float value___)
{
	QCPP_ENTERF(25186, 2);
	// float at41_sum_level[15];       // per kind and direction: kind * 3 + dir
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 15.0f))
		{
			if (indexs___ < 8.0f)
			{
				if (indexs___ < 4.0f)
				{
					if (indexs___ < 1.0f)
					{
						G->at41_sum_level[0] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 2.0f)
					{
						G->at41_sum_level[1] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 3.0f)
					{
						G->at41_sum_level[2] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 4.0f)
				{
					G->at41_sum_level[3] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 5.0f)
				{
					G->at41_sum_level[4] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 6.0f)
				{
					G->at41_sum_level[5] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 7.0f)
				{
					G->at41_sum_level[6] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 12.0f)
			{
				if (indexs___ < 8.0f)
				{
					G->at41_sum_level[7] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 9.0f)
				{
					G->at41_sum_level[8] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 10.0f)
				{
					G->at41_sum_level[9] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 11.0f)
				{
					G->at41_sum_level[10] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 12.0f)
			{
				G->at41_sum_level[11] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 13.0f)
			{
				G->at41_sum_level[12] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 14.0f)
			{
				G->at41_sum_level[13] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 15.0f)
			{
				G->at41_sum_level[14] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_arena_test.qc:3954
void ArraySet_at41_sum_arrive (float indexs___, float value___)
{
	QCPP_ENTERF(25187, 2);
	// float at41_sum_arrive[15];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 15.0f))
		{
			if (indexs___ < 8.0f)
			{
				if (indexs___ < 4.0f)
				{
					if (indexs___ < 1.0f)
					{
						G->at41_sum_arrive[0] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 2.0f)
					{
						G->at41_sum_arrive[1] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 3.0f)
					{
						G->at41_sum_arrive[2] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 4.0f)
				{
					G->at41_sum_arrive[3] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 5.0f)
				{
					G->at41_sum_arrive[4] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 6.0f)
				{
					G->at41_sum_arrive[5] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 7.0f)
				{
					G->at41_sum_arrive[6] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 12.0f)
			{
				if (indexs___ < 8.0f)
				{
					G->at41_sum_arrive[7] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 9.0f)
				{
					G->at41_sum_arrive[8] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 10.0f)
				{
					G->at41_sum_arrive[9] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 11.0f)
				{
					G->at41_sum_arrive[10] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 12.0f)
			{
				G->at41_sum_arrive[11] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 13.0f)
			{
				G->at41_sum_arrive[12] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 14.0f)
			{
				G->at41_sum_arrive[13] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 15.0f)
			{
				G->at41_sum_arrive[14] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_arena_test.qc:3955
void ArraySet_at41_sum_stall (float indexs___, float value___)
{
	QCPP_ENTERF(25188, 2);
	// float at41_sum_stall[15];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 15.0f))
		{
			if (indexs___ < 8.0f)
			{
				if (indexs___ < 4.0f)
				{
					if (indexs___ < 1.0f)
					{
						G->at41_sum_stall[0] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 2.0f)
					{
						G->at41_sum_stall[1] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 3.0f)
					{
						G->at41_sum_stall[2] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 4.0f)
				{
					G->at41_sum_stall[3] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 5.0f)
				{
					G->at41_sum_stall[4] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 6.0f)
				{
					G->at41_sum_stall[5] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 7.0f)
				{
					G->at41_sum_stall[6] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 12.0f)
			{
				if (indexs___ < 8.0f)
				{
					G->at41_sum_stall[7] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 9.0f)
				{
					G->at41_sum_stall[8] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 10.0f)
				{
					G->at41_sum_stall[9] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 11.0f)
				{
					G->at41_sum_stall[10] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 12.0f)
			{
				G->at41_sum_stall[11] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 13.0f)
			{
				G->at41_sum_stall[12] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 14.0f)
			{
				G->at41_sum_stall[13] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 15.0f)
			{
				G->at41_sum_stall[14] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_arena_test.qc:3956
void ArraySet_at41_capped (float indexs___, float value___)
{
	QCPP_ENTERF(25189, 2);
	// float at41_capped[15];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 15.0f))
		{
			if (indexs___ < 8.0f)
			{
				if (indexs___ < 4.0f)
				{
					if (indexs___ < 1.0f)
					{
						G->at41_capped[0] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 2.0f)
					{
						G->at41_capped[1] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 3.0f)
					{
						G->at41_capped[2] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 4.0f)
				{
					G->at41_capped[3] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 5.0f)
				{
					G->at41_capped[4] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 6.0f)
				{
					G->at41_capped[5] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 7.0f)
				{
					G->at41_capped[6] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 12.0f)
			{
				if (indexs___ < 8.0f)
				{
					G->at41_capped[7] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 9.0f)
				{
					G->at41_capped[8] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 10.0f)
				{
					G->at41_capped[9] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 11.0f)
				{
					G->at41_capped[10] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 12.0f)
			{
				G->at41_capped[11] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 13.0f)
			{
				G->at41_capped[12] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 14.0f)
			{
				G->at41_capped[13] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 15.0f)
			{
				G->at41_capped[14] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_arena_test.qc:3953
void ArrayGet_at41_sum_level (float __indexg)
{
	QCPP_ENTERF(25190, 2);
	// float at41_sum_level[15];       // per kind and direction: kind * 3 + dir
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 8.0f)
		{
			if (__indexg < 4.0f)
			{
				if (__indexg < 1.0f)
				{
					QCPP_RETURNG(g::at41_sum_level); return;
				}
				if (__indexg < 2.0f)
				{
					QCPP_RETURNG(g::at41_sum_level + 1); return;
				}
				if (__indexg < 3.0f)
				{
					QCPP_RETURNG(g::at41_sum_level + 2); return;
				}
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG(g::at41_sum_level + 3); return;
			}
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG(g::at41_sum_level + 4); return;
			}
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG(g::at41_sum_level + 5); return;
			}
			if (__indexg < 7.0f)
			{
				QCPP_RETURNG(g::at41_sum_level + 6); return;
			}
		}
		if (__indexg < 12.0f)
		{
			if (__indexg < 8.0f)
			{
				QCPP_RETURNG(g::at41_sum_level + 7); return;
			}
			if (__indexg < 9.0f)
			{
				QCPP_RETURNG(g::at41_sum_level + 8); return;
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG(g::at41_sum_level + 9); return;
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG(g::at41_sum_level + 10); return;
			}
		}
		if (__indexg < 12.0f)
		{
			QCPP_RETURNG(g::at41_sum_level + 11); return;
		}
		if (__indexg < 13.0f)
		{
			QCPP_RETURNG(g::at41_sum_level + 12); return;
		}
		if (__indexg < 14.0f)
		{
			QCPP_RETURNG(g::at41_sum_level + 13); return;
		}
		if (__indexg < 15.0f)
		{
			QCPP_RETURNG(g::at41_sum_level + 14); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 15.0f));
	QCPP_RETURNG(g::at41_sum_level + 14); return;
}

// vr_arena_test.qc:3954
void ArrayGet_at41_sum_arrive (float __indexg)
{
	QCPP_ENTERF(25191, 2);
	// float at41_sum_arrive[15];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 8.0f)
		{
			if (__indexg < 4.0f)
			{
				if (__indexg < 1.0f)
				{
					QCPP_RETURNG(g::at41_sum_arrive); return;
				}
				if (__indexg < 2.0f)
				{
					QCPP_RETURNG(g::at41_sum_arrive + 1); return;
				}
				if (__indexg < 3.0f)
				{
					QCPP_RETURNG(g::at41_sum_arrive + 2); return;
				}
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG(g::at41_sum_arrive + 3); return;
			}
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG(g::at41_sum_arrive + 4); return;
			}
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG(g::at41_sum_arrive + 5); return;
			}
			if (__indexg < 7.0f)
			{
				QCPP_RETURNG(g::at41_sum_arrive + 6); return;
			}
		}
		if (__indexg < 12.0f)
		{
			if (__indexg < 8.0f)
			{
				QCPP_RETURNG(g::at41_sum_arrive + 7); return;
			}
			if (__indexg < 9.0f)
			{
				QCPP_RETURNG(g::at41_sum_arrive + 8); return;
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG(g::at41_sum_arrive + 9); return;
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG(g::at41_sum_arrive + 10); return;
			}
		}
		if (__indexg < 12.0f)
		{
			QCPP_RETURNG(g::at41_sum_arrive + 11); return;
		}
		if (__indexg < 13.0f)
		{
			QCPP_RETURNG(g::at41_sum_arrive + 12); return;
		}
		if (__indexg < 14.0f)
		{
			QCPP_RETURNG(g::at41_sum_arrive + 13); return;
		}
		if (__indexg < 15.0f)
		{
			QCPP_RETURNG(g::at41_sum_arrive + 14); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 15.0f));
	QCPP_RETURNG(g::at41_sum_arrive + 14); return;
}

// vr_arena_test.qc:3955
void ArrayGet_at41_sum_stall (float __indexg)
{
	QCPP_ENTERF(25192, 2);
	// float at41_sum_stall[15];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 8.0f)
		{
			if (__indexg < 4.0f)
			{
				if (__indexg < 1.0f)
				{
					QCPP_RETURNG(g::at41_sum_stall); return;
				}
				if (__indexg < 2.0f)
				{
					QCPP_RETURNG(g::at41_sum_stall + 1); return;
				}
				if (__indexg < 3.0f)
				{
					QCPP_RETURNG(g::at41_sum_stall + 2); return;
				}
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG(g::at41_sum_stall + 3); return;
			}
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG(g::at41_sum_stall + 4); return;
			}
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG(g::at41_sum_stall + 5); return;
			}
			if (__indexg < 7.0f)
			{
				QCPP_RETURNG(g::at41_sum_stall + 6); return;
			}
		}
		if (__indexg < 12.0f)
		{
			if (__indexg < 8.0f)
			{
				QCPP_RETURNG(g::at41_sum_stall + 7); return;
			}
			if (__indexg < 9.0f)
			{
				QCPP_RETURNG(g::at41_sum_stall + 8); return;
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG(g::at41_sum_stall + 9); return;
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG(g::at41_sum_stall + 10); return;
			}
		}
		if (__indexg < 12.0f)
		{
			QCPP_RETURNG(g::at41_sum_stall + 11); return;
		}
		if (__indexg < 13.0f)
		{
			QCPP_RETURNG(g::at41_sum_stall + 12); return;
		}
		if (__indexg < 14.0f)
		{
			QCPP_RETURNG(g::at41_sum_stall + 13); return;
		}
		if (__indexg < 15.0f)
		{
			QCPP_RETURNG(g::at41_sum_stall + 14); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 15.0f));
	QCPP_RETURNG(g::at41_sum_stall + 14); return;
}

// vr_arena_test.qc:3956
void ArrayGet_at41_capped (float __indexg)
{
	QCPP_ENTERF(25193, 2);
	// float at41_capped[15];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 8.0f)
		{
			if (__indexg < 4.0f)
			{
				if (__indexg < 1.0f)
				{
					QCPP_RETURNG(g::at41_capped); return;
				}
				if (__indexg < 2.0f)
				{
					QCPP_RETURNG(g::at41_capped + 1); return;
				}
				if (__indexg < 3.0f)
				{
					QCPP_RETURNG(g::at41_capped + 2); return;
				}
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG(g::at41_capped + 3); return;
			}
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG(g::at41_capped + 4); return;
			}
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG(g::at41_capped + 5); return;
			}
			if (__indexg < 7.0f)
			{
				QCPP_RETURNG(g::at41_capped + 6); return;
			}
		}
		if (__indexg < 12.0f)
		{
			if (__indexg < 8.0f)
			{
				QCPP_RETURNG(g::at41_capped + 7); return;
			}
			if (__indexg < 9.0f)
			{
				QCPP_RETURNG(g::at41_capped + 8); return;
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG(g::at41_capped + 9); return;
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG(g::at41_capped + 10); return;
			}
		}
		if (__indexg < 12.0f)
		{
			QCPP_RETURNG(g::at41_capped + 11); return;
		}
		if (__indexg < 13.0f)
		{
			QCPP_RETURNG(g::at41_capped + 12); return;
		}
		if (__indexg < 14.0f)
		{
			QCPP_RETURNG(g::at41_capped + 13); return;
		}
		if (__indexg < 15.0f)
		{
			QCPP_RETURNG(g::at41_capped + 14); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 15.0f));
	QCPP_RETURNG(g::at41_capped + 14); return;
}

// vr_arena_test.qc:4917
void ArraySet_vr_at42_wid (float indexs___, float value___)
{
	QCPP_ENTERF(25194, 2);
	// float vr_at42_wid[3];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 3.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->vr_at42_wid[0] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 2.0f)
			{
				G->vr_at42_wid[1] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 3.0f)
			{
				G->vr_at42_wid[2] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_arena_test.qc:4915
void ArraySet_vr_at42_g (float indexs___, int value___)
{
	QCPP_ENTERF(25195, 2);
	// entity vr_at42_g[3];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 3.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->vr_at42_g[0] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 2.0f)
			{
				G->vr_at42_g[1] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 3.0f)
			{
				G->vr_at42_g[2] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_arena_test.qc:4915
void ArrayGet_vr_at42_g (float __indexg)
{
	QCPP_ENTERF(25196, 2);
	// entity vr_at42_g[3];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG(g::vr_at42_g); return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG(g::vr_at42_g + 1); return;
		}
		if (__indexg < 3.0f)
		{
			QCPP_RETURNG(g::vr_at42_g + 2); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 3.0f));
	QCPP_RETURNG(g::vr_at42_g + 2); return;
}

// vr_arena_test.qc:4917
void ArrayGet_vr_at42_wid (float __indexg)
{
	QCPP_ENTERF(25197, 2);
	// float vr_at42_wid[3];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG(g::vr_at42_wid); return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG(g::vr_at42_wid + 1); return;
		}
		if (__indexg < 3.0f)
		{
			QCPP_RETURNG(g::vr_at42_wid + 2); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 3.0f));
	QCPP_RETURNG(g::vr_at42_wid + 2); return;
}

// vr_arena_test.qc:4916
void ArraySet_vr_at42_at (float indexs___, glm::vec3 value___)
{
	QCPP_ENTERF(25198, 2);
	// vector vr_at42_at[3]; // where each fell
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 3.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->vr_at42_at[0] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 2.0f)
			{
				G->vr_at42_at[1] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 3.0f)
			{
				G->vr_at42_at[2] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_arena_test.qc:4916
void ArrayGet_vr_at42_at (float __indexg)
{
	QCPP_ENTERF(25199, 2);
	// vector vr_at42_at[3]; // where each fell
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG(g::vr_at42_at); return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG(g::vr_at42_at + 3); return;
		}
		if (__indexg < 3.0f)
		{
			QCPP_RETURNG(g::vr_at42_at + 6); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 3.0f));
	QCPP_RETURNG(g::vr_at42_at + 6); return;
}


// vr_arena_test.qc:132
void VR_AT_Save ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_Save, 1);
	float i;
	// for(i = 0; i < VR_AT_NCVARS; i++) { vr_at_keep[i] = cvar(VR_AT_CVARS[i].name); }
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < G->ad_RND_OFFSET)) break;
		QBUILTIN(qb::cvar, (qc::ArrayGet_VR_AT_CVARS(i * 2.0f), F(OFS_RETURN)));
		qc::ArraySet_vr_at_keep(i, F(OFS_RETURN));
		i = i + 1.0f;
	}
	// }
}

// vr_arena_test.qc:138
void VR_AT_Restore ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_Restore, 1);
	float i, t0;
	// for(i = 0; i < VR_AT_NCVARS; i++) { cvar_set(VR_AT_CVARS[i].name, ftos(vr_at_keep[i])); }
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < G->ad_RND_OFFSET)) break;
		qc::ArrayGet_VR_AT_CVARS(i * 2.0f);
		t0 = F(OFS_RETURN);
		QBUILTIN(qb::ftos, (qc::ArrayGet_vr_at_keep(i), F(OFS_RETURN)));
		QBUILTIN(qb::cvar_set, t0, F(OFS_RETURN));
		i = i + 1.0f;
	}
	// }
}

// vr_arena_test.qc:146
void VR_AT_SetSkill (float xSkill)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_SetSkill, 2);
	// cvar_set("skill", ftos(xSkill));
	QBUILTIN(qb::ftos, xSkill);
	QBUILTIN(qb::cvar_set, QSTR(51107, "skill"), F(OFS_RETURN));
	// skill = xSkill;
	G->skill = xSkill;
	// }
}

// vr_arena_test.qc:153
void VR_AT_SetDefaults ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_SetDefaults, 1);
	float i, t0;
	// for(i = 0; i < VR_AT_NCVARS; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < G->ad_RND_OFFSET)) break;
		// if(VR_AT_CVARS[i].value != "") { cvar_set(VR_AT_CVARS[i].name, VR_AT_CVARS[i].value); }
		t0 = QCPP_SNE((qc::ArrayGet_VR_AT_CVARS((i * 2.0f) + 1.0f), I(OFS_RETURN)), QSTR(53425, ""));
		if (QI(t0))
		{
			qc::ArrayGet_VR_AT_CVARS(i * 2.0f);
			F(OFS_PARM0) = (i * 2.0f) + 1.0f;
			t0 = F(OFS_RETURN);
			QCPP_CALL(751752, 1, qct::ArrayGet_VR_AT_CVARS);
			QBUILTIN(qb::cvar_set, t0, F(OFS_RETURN));
		}
		// }
		i = i + 1.0f;
	}
	// VR_AT_SetSkill(1); // (Normal, where the skill's factor is exactly 1: every family's own numbers mean the cvars)
	qc::VR_AT_SetSkill(1.0f);
	// }
}

// vr_arena_test.qc:162
void VR_AT_Check (float ok, int what)
{
	const FnFrame frame (fnum::VR_AT_Check, 3);
	// void(float ok, string what) VR_AT_Check = { VR_Test_Check(ok, what); }; // (`arena: FAIL <what>`)
	qc::VR_Test_Check(ok, what);
}

// vr_arena_test.qc:167
float VR_AT_Classic (float c)
{
	const FnFrame frame (fnum::VR_AT_Classic, 4);
	// float(float c) VR_AT_Classic = { return c != 6 && c != 42; }
	return (c != 6.0f) && (c != 42.0f);
}

// vr_arena_test.qc:168
void VR_AT_DirBack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_DirBack, 2);
	// void() VR_AT_DirBack = { ar_dir = vr_at_dir0; }
	G->ar_dir = G->vr_at_dir0;
}

// vr_arena_test.qc:171
void VR_AT_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_End, 3);
	// VR_Test_VerdictPart(sprintf("test %g over:", vr_at_case));
	I(OFS_PARM0) = QSTR(72487, "test %g over:");
	F(OFS_PARM1) = G->vr_at_case;
	QCPP_BUILTIN(751773, 2, 65); // sprintf
	F(OFS_PARM0) = F(OFS_RETURN);
	QCPP_CALL(751775, 1, qct::VR_Test_VerdictPart);
	// VR_AT_Restore();
	QCPP_CALL(751776, 0, qct::VR_AT_Restore);
	// VR_AT_DirBack();
	QCPP_CALL(751777, 0, qct::VR_AT_DirBack);
	// VR_AT_SetSkill(vr_at_skill0);
	F(OFS_PARM0) = G->vr_at_skill0;
	QCPP_CALL(751779, 1, qct::VR_AT_SetSkill);
	// cvar_set("vr_arena_test", "0");
	I(OFS_PARM0) = QSTR(51588, "vr_arena_test");
	I(OFS_PARM1) = QSTR(53525, "0");
	QCPP_BUILTIN(751782, 2, 49); // cvar_set
	// vr_at_case = 0;
	G->vr_at_case = 0.0f;
	// }
}

// vr_arena_test.qc:185
float VR_AT_CountKind (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_CountKind, 2);
	float n, i;
	bool t0;
	// float n = 0;
	n = 0.0f;
	// for(i = 0; i < ar_plan_n; i++) { if(ar_plan_kind[i] == xKind) { n = n + 1; } }
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < G->ar_plan_n)) break;
		t0 = (qc::ArrayGet_ar_plan_kind(i), F(OFS_RETURN)) == xKind;
		if (t0)
		{
			n = n + 1.0f;
		}
		i = i + 1.0f;
	}
	// return n;
	return n;
}

// vr_arena_test.qc:192
float VR_AT_IsHumanoid (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_IsHumanoid, 4);
	// float(float xKind) VR_AT_IsHumanoid = { return xKind == AR_SP_GRUNT || xKind == AR_SP_ENFORCER; }
	return (xKind == G->cVR_OffHand) || (xKind == G->TRUE_);
}

// vr_arena_test.qc:196
float VR_AT_HumanoidMaxTier ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_HumanoidMaxTier, 2);
	float m, i, t, t0;
	// float m = 0;
	m = 0.0f;
	// for(i = 0; i < ar_plan_n; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < G->ar_plan_n)) break;
		// if(!VR_AT_IsHumanoid(ar_plan_kind[i])) { continue; }
		t0 = qc::VR_AT_IsHumanoid((qc::ArrayGet_ar_plan_kind(i), F(OFS_RETURN)));
		if (!QI(t0))
		{
			// float t = VR_ARENA_WeaponTier(ar_plan_kind[i], ar_plan_gun[i]);
		}
		else
		{
			qc::ArrayGet_ar_plan_kind(i);
			t0 = F(OFS_RETURN);
			qc::ArrayGet_ar_plan_gun(i);
			t = qc::VR_ARENA_WeaponTier(t0, F(OFS_RETURN));
			// if(t > m) { m = t; }
			if (t > m)
			{
				m = t;
			}
			// }
		}
		i = i + 1.0f;
	}
	// return m;
	return m;
}

// vr_arena_test.qc:209
float VR_AT_HumanoidCount ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_HumanoidCount, 2);
	float n, i;
	// float n = 0;
	n = 0.0f;
	// for(i = 0; i < ar_plan_n; i++) { if(ar_plan_kind[i] == AR_SP_GRUNT) { n = n + 1; } }
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < G->ar_plan_n)) break;
		qc::ArrayGet_ar_plan_kind(i);
		if (F(OFS_RETURN) == G->cVR_OffHand)
		{
			n = n + 1.0f;
		}
		i = i + 1.0f;
	}
	// return n;
	return n;
}

// vr_arena_test.qc:217
float VR_AT_BossCount ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_BossCount, 2);
	float n, i;
	bool t0;
	// float n = 0;
	n = 0.0f;
	// for(i = 0; i < ar_plan_n; i++) { if(ar_plan_boss[i]) { n = n + 1; } }
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < G->ar_plan_n)) break;
		t0 = (qc::ArrayGet_ar_plan_boss(i), F(OFS_RETURN)) != 0.0f;
		if (t0)
		{
			n = n + 1.0f;
		}
		i = i + 1.0f;
	}
	// return n;
	return n;
}

// vr_arena_test.qc:226
float VR_AT_GunCount (float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_GunCount, 2);
	float n, j, t0;
	bool t1;
	// float n = 0;
	n = 0.0f;
	// for(j = 0; j < ar_plan_n; j++)
	j = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(j < G->ar_plan_n)) break;
		// if(VR_AT_IsHumanoid(ar_plan_kind[j]) && !ar_plan_boss[j] && ar_plan_gun[j] == xWid) { n = n + 1; }
		t0 = qc::VR_AT_IsHumanoid((qc::ArrayGet_ar_plan_kind(j), F(OFS_RETURN)));
		t1 = t0 != 0.0f;
		if (t1)
		{
			t1 = !(qc::ArrayGet_ar_plan_boss(j), F(OFS_RETURN));
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = (qc::ArrayGet_ar_plan_gun(j), F(OFS_RETURN)) == xWid;
		}
		if (t0 && t1)
		{
			n = n + 1.0f;
		}
		// }
		j = j + 1.0f;
	}
	// return n;
	return n;
}

// vr_arena_test.qc:251
float VR_AT_OffSchedule (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_OffSchedule, 2);
	float t1 = F(87717); // (read before written on a path: the VM's slot)
	float bad, j, i, ok;
	bool t0;
	// float bad = 0;
	bad = 0.0f;
	// for(j = 0; j < ar_plan_n; j++)
	j = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(j < G->ar_plan_n)) break;
		// if(!VR_AT_IsHumanoid(ar_plan_kind[j]) || ar_plan_boss[j] || ar_plan_gun[j] == AR_FIST) { continue; }
		t0 = !qc::VR_AT_IsHumanoid((qc::ArrayGet_ar_plan_kind(j), F(OFS_RETURN)));
		if (!t0)
		{
			qc::ArrayGet_ar_plan_boss(j);
		}
		t0 = t0 || F(OFS_RETURN);
		if (!t0)
		{
			qc::ArrayGet_ar_plan_gun(j);
			t1 = F(OFS_RETURN) == G->MGH_HORDE_SQUAD_CAT_ERROR_;
		}
		if (t0 || t1)
		{
			// if(xWave == 2 && ar_plan_gun[j] == WID_NAILPISTOL) { continue; }
		}
		else
		{
			t0 = xWave == 2.0f;
			if (t0)
			{
				t1 = (qc::ArrayGet_ar_plan_gun(j), F(OFS_RETURN)) == 29.0f;
			}
			if (t0 && t1)
			{
				// float ok = FALSE;
			}
			else
			{
				ok = 0.0f;
				// i = VR_ARENA_GunRow(ar_plan_gun[j]);
				i = qc::VR_ARENA_GunRow((qc::ArrayGet_ar_plan_gun(j), F(OFS_RETURN)));
				// if(i >= 0 && xWave >= VR_ARENA_GunEligible(i)) { ok = TRUE; }
				t0 = i >= 0.0f;
				if (t0)
				{
					t1 = xWave >= qc::VR_ARENA_GunEligible(i);
				}
				if (t0 && t1)
				{
					ok = G->TRUE_;
				}
				// if(!ok) { bad = bad + 1; }
				if (!QI(ok))
				{
					bad = bad + 1.0f;
				}
				// }
			}
		}
		j = j + 1.0f;
	}
	// return bad;
	return bad;
}

// vr_arena_test.qc:268
float VR_AT_GunSum ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_GunSum, 2);
	float s, i;
	// float s = 0;
	s = 0.0f;
	// for(i = 0; i < ar_plan_n; i++) { s = s + ar_plan_gun[i] * (i + 1); }
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < G->ar_plan_n)) break;
		qc::ArrayGet_ar_plan_gun(i);
		s = s + (F(OFS_RETURN) * (i + 1.0f));
		i = i + 1.0f;
	}
	// return s;
	return s;
}

// vr_arena_test.qc:276
void VR_AT_Plans ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_Plans, 2);
	float i, w, fists, nailp, boss, tier3, anyboss, n13, t0;
	int ternary;
	bool t1;
	// VR_ARENA_Plan(1);
	qc::VR_ARENA_Plan(1.0f);
	// VR_AT_Check(ar_plan_n >= 1 && ar_plan_n <= 2, "wave 1 size");
	t1 = G->ar_plan_n <= 2.0f;
	qc::VR_AT_Check(float(float(G->ar_plan_n >= 1.0f) && t1), QSTR(74197, "wave 1 size"));
	// VR_AT_Check(VR_AT_HumanoidCount() == ar_plan_n, "wave 1 is grunts only");
	F(OFS_RETURN) = qc::VR_AT_HumanoidCount();
	qc::VR_AT_Check(float(F(OFS_RETURN) == G->ar_plan_n), QSTR(74198, "wave 1 is grunts only"));
	// for(i = 0; i < ar_plan_n; i++) { VR_AT_Check(ar_plan_gun[i] == AR_FIST, "wave 1 unarmed"); }
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < G->ar_plan_n)) break;
		qc::ArrayGet_ar_plan_gun(i);
		qc::VR_AT_Check(float(F(OFS_RETURN) == G->MGH_HORDE_SQUAD_CAT_ERROR_), QSTR(74199, "wave 1 unarmed"));
		i = i + 1.0f;
	}
	// VR_AT_Check(VR_AT_BossCount() == 0, "wave 1 has no boss");
	qc::VR_AT_Check(float(qc::VR_AT_BossCount() == 0.0f), QSTR(74200, "wave 1 has no boss"));
	// VR_ARENA_Plan(2);
	qc::VR_ARENA_Plan(2.0f);
	// VR_AT_Check(ar_plan_n == 2, "wave 2 size");
	qc::VR_AT_Check(float(G->ar_plan_n == 2.0f), QSTR(74201, "wave 2 size"));
	// float fists = 0;
	fists = 0.0f;
	// float nailp = 0;
	nailp = 0.0f;
	// for(i = 0; i < ar_plan_n; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < G->ar_plan_n)) break;
		// if(ar_plan_gun[i] == AR_FIST) { fists = fists + 1; }
		qc::ArrayGet_ar_plan_gun(i);
		if (F(OFS_RETURN) == G->MGH_HORDE_SQUAD_CAT_ERROR_)
		{
			fists = fists + 1.0f;
		}
		// if(ar_plan_gun[i] == WID_NAILPISTOL) { nailp = nailp + 1; }
		t0 = (qc::ArrayGet_ar_plan_gun(i), F(OFS_RETURN)) == 29.0f;
		if (QI(t0))
		{
			nailp = nailp + 1.0f;
		}
		// }
		i = i + 1.0f;
	}
	// VR_AT_Check(fists == 1, "wave 2 keeps an unarmed grunt");
	qc::VR_AT_Check(float(fists == 1.0f), QSTR(74202, "wave 2 keeps an unarmed grunt"));
	// VR_AT_Check(nailp == 1, "wave 2 brings a nail pistol");
	qc::VR_AT_Check(float(nailp == 1.0f), QSTR(74203, "wave 2 brings a nail pistol"));
	// VR_AT_Check(VR_AT_HumanoidMaxTier() == 1, "wave 2 stays on the first rung");
	qc::VR_AT_Check(float(qc::VR_AT_HumanoidMaxTier() == 1.0f), QSTR(74204, "wave 2 stays on the first rung"));
	// VR_ARENA_Plan(3);
	qc::VR_ARENA_Plan(3.0f);
	// VR_AT_Check(VR_AT_HumanoidCount() >= 3 && VR_AT_HumanoidCount() <= 4, "wave 3 grunt count");
	t0 = qc::VR_AT_HumanoidCount() >= 3.0f;
	if (QI(t0))
	{
		t1 = qc::VR_AT_HumanoidCount() <= 4.0f;
	}
	qc::VR_AT_Check(float(t0 && t1), QSTR(74205, "wave 3 grunt count"));
	// VR_AT_Check(VR_AT_CountKind(AR_SP_ZOMBIE) == 1, "wave 3 brings a zombie");
	qc::VR_AT_Check(float(qc::VR_AT_CountKind(G->VR_ATT_DAGGER_) == 1.0f), QSTR(74206, "wave 3 brings a zombie"));
	// VR_AT_Check(VR_AT_GunCount(WID_SUPER_SHOTGUN) == 1 && VR_AT_HumanoidMaxTier() <= 2 && VR_AT_OffSchedule(3) == 0,
	t0 = qc::VR_AT_GunCount(5.0f) == 1.0f;
	if (QI(t0))
	{
		t1 = qc::VR_AT_HumanoidMaxTier() <= 2.0f;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = qc::VR_AT_OffSchedule(3.0f) == 0.0f;
	}
	// "wave 3 brings one super shotgun, the rest the bottom rungs");
	qc::VR_AT_Check(float(t0 && t1), QSTR(74207, "wave 3 brings one super shotgun, the rest the bottom rungs"));
	// VR_ARENA_Plan(4);
	qc::VR_ARENA_Plan(4.0f);
	// VR_AT_Check(VR_AT_CountKind(AR_SP_KNIGHT) == 1, "wave 4 brings a knight");
	qc::VR_AT_Check(float(qc::VR_AT_CountKind(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) == 1.0f), QSTR(74208, "wave 4 brings a knight"));
	// VR_AT_Check(VR_AT_HumanoidCount() == 4, "wave 4 grunt count");
	qc::VR_AT_Check(float(qc::VR_AT_HumanoidCount() == 4.0f), QSTR(74209, "wave 4 grunt count"));
	// VR_AT_Check(VR_AT_GunCount(WID_SUPER_SHOTGUN) == 1 && VR_AT_GunCount(WID_NAILGUN) == 0 && VR_AT_OffSchedule(4) == 0,
	t0 = qc::VR_AT_GunCount(5.0f) == 1.0f;
	if (QI(t0))
	{
		t1 = qc::VR_AT_GunCount(6.0f) == 0.0f;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = qc::VR_AT_OffSchedule(4.0f) == 0.0f;
	}
	// "wave 4 brings one super shotgun again, no nailgun yet");
	qc::VR_AT_Check(float(t0 && t1), QSTR(74210, "wave 4 brings one super shotgun again, no nailgun yet"));
	// VR_AT_Check(VR_AT_CountKind(AR_SP_OGRE) == 0 && VR_AT_CountKind(AR_SP_FIEND) == 0 &&
	t0 = qc::VR_AT_CountKind(G->AID_LAVA_NAILS_) == 0.0f;
	if (QI(t0))
	{
		t1 = qc::VR_AT_CountKind(G->QVR_HS_RIGHT_HIP_HOLSTER_) == 0.0f;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// VR_AT_CountKind(AR_SP_HKNIGHT) == 0 && VR_AT_CountKind(AR_SP_DOG) == 0, "wave 4 monster mix");
		t1 = qc::VR_AT_CountKind(G->AID_PLASMA_) == 0.0f;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = qc::VR_AT_CountKind(G->QVR_HS_LEFT_SHOULDER_HOLSTER_) == 0.0f;
	}
	qc::VR_AT_Check(float(t0 && t1), QSTR(74211, "wave 4 monster mix"));
	// VR_ARENA_Plan(5);
	qc::VR_ARENA_Plan(5.0f);
	// VR_AT_Check(VR_AT_BossCount() == 1, "wave 5 has one boss");
	qc::VR_AT_Check(float(qc::VR_AT_BossCount() == 1.0f), QSTR(74212, "wave 5 has one boss"));
	// VR_AT_Check(ar_plan_boss[0] && ar_plan_kind[0] == AR_SP_ENFORCER, "wave 5's boss is an enforcer");
	qc::VR_AT_Check(float(G->ar_plan_boss[0] && float(G->ar_plan_kind[0] == G->TRUE_)), QSTR(74213, "wave 5's boss is an enforcer"));
	// VR_AT_Check(ar_plan_tier[0] == 1, "wave 5's boss holds a first rung gun");
	qc::VR_AT_Check(float(G->ar_plan_tier[0] == 1.0f), QSTR(74214, "wave 5's boss holds a first rung gun"));
	// VR_AT_Check(VR_ARENA_KillScore(ar_plan_tier[0], TRUE) == 400, "a first rung boss is scored four of its rung");
	qc::VR_AT_Check(float(qc::VR_ARENA_KillScore(G->ar_plan_tier[0], G->TRUE_) == 400.0f), QSTR(74215, "a first rung boss is scored four of its rung"));
	// VR_AT_Check(VR_AT_GunCount(WID_SUPER_SHOTGUN) == 2 && VR_AT_GunCount(WID_NAILGUN) == 1 && VR_AT_HumanoidMaxTier() <= 2,
	t0 = qc::VR_AT_GunCount(5.0f) == 2.0f;
	if (QI(t0))
	{
		t1 = qc::VR_AT_GunCount(6.0f) == 1.0f;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = qc::VR_AT_HumanoidMaxTier() <= 2.0f;
	}
	// "wave 5: two super shotguns and the first nailgun, nothing past the second rung");
	qc::VR_AT_Check(float(t0 && t1), QSTR(74216, "wave 5: two super shotguns and the first nailgun, nothing pa..."));
	// VR_ARENA_Plan(10);
	qc::VR_ARENA_Plan(10.0f);
	// VR_AT_Check(VR_AT_BossCount() == 1 && ar_plan_kind[0] == AR_SP_OGRE, "wave 10's boss is an ogre");
	t0 = qc::VR_AT_BossCount() == 1.0f;
	t1 = G->ar_plan_kind[0] == G->AID_LAVA_NAILS_;
	qc::VR_AT_Check(float(t0 && t1), QSTR(74217, "wave 10's boss is an ogre"));
	// VR_AT_Check(VR_AT_GunCount(WID_GRENADE_LAUNCHER) == 1 && VR_AT_GunCount(WID_ROCKET_LAUNCHER) == 0,
	t0 = qc::VR_AT_GunCount(8.0f) == 1.0f;
	if (QI(t0))
	{
		t1 = qc::VR_AT_GunCount(10.0f) == 0.0f;
	}
	// "wave 10 brings the first grenade launcher, no rockets yet");
	qc::VR_AT_Check(float(t0 && t1), QSTR(74218, "wave 10 brings the first grenade launcher, no rockets yet"));
	// VR_ARENA_Plan(15);
	qc::VR_ARENA_Plan(15.0f);
	// VR_AT_Check(VR_AT_BossCount() == 1 && ar_plan_kind[0] == AR_SP_OGRE, "wave 15's boss is an ogre");
	t0 = qc::VR_AT_BossCount() == 1.0f;
	qc::VR_AT_Check(float(t0 && float(G->ar_plan_kind[0] == G->AID_LAVA_NAILS_)), QSTR(74219, "wave 15's boss is an ogre"));
	// VR_ARENA_Plan(20);
	qc::VR_ARENA_Plan(20.0f);
	// VR_AT_Check(VR_AT_BossCount() == 1 && ar_plan_kind[0] == AR_SP_HKNIGHT, "wave 20's boss is a death knight");
	t0 = qc::VR_AT_BossCount() == 1.0f;
	qc::VR_AT_Check(float(t0 && float(G->ar_plan_kind[0] == G->AID_PLASMA_)), QSTR(74220, "wave 20's boss is a death knight"));
	// VR_AT_Check(VR_AT_HumanoidMaxTier() <= 3, "wave 20 reaches the third rung");
	qc::VR_AT_Check(float(qc::VR_AT_HumanoidMaxTier() <= 3.0f), QSTR(74221, "wave 20 reaches the third rung"));
	// for(w = 1; w <= 24; w++)
	w = 1.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(w <= 24.0f)) break;
		// VR_ARENA_Plan(w);
		qc::VR_ARENA_Plan(w);
		// VR_AT_Check(ar_plan_n >= 1 && ar_plan_n <= AR_PLAN_MAX, "a wave is planned 1 to the cap");
		qc::VR_AT_Check(float(float(G->ar_plan_n >= 1.0f) && float(G->ar_plan_n <= 40.0f)), QSTR(74222, "a wave is planned 1 to the cap"));
		// VR_AT_Check(VR_AT_HumanoidCount() <= 7, "a wave's grunts are capped");
		qc::VR_AT_Check(float(qc::VR_AT_HumanoidCount() <= 7.0f), QSTR(74223, "a wave's grunts are capped"));
		// VR_AT_Check(VR_AT_CountKind(AR_SP_ENFORCER) <= 4, "a wave's enforcers are capped");
		qc::VR_AT_Check(float(qc::VR_AT_CountKind(G->TRUE_) <= 4.0f), QSTR(74224, "a wave's enforcers are capped"));
		// VR_AT_Check(VR_AT_OffSchedule(w) == 0, sprintf("wave %g: no gun before the schedule's wave for it", w));
		t0 = qc::VR_AT_OffSchedule(w) == 0.0f;
		QBUILTIN(qb::sprintf, QSTR(74225, "wave %g: no gun before the schedule's wave for it"), w);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// if(w < AR_GUN_FIRST) { VR_AT_Check(VR_AT_HumanoidMaxTier() <= 1, "nothing past the bottom rungs before wave 3"); }
		if (w < G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			qc::VR_AT_Check(float(qc::VR_AT_HumanoidMaxTier() <= 1.0f), QSTR(74226, "nothing past the bottom rungs before wave 3"));
		}
		// if(w < AR_W_ZOMBIE)  { VR_AT_Check(VR_AT_CountKind(AR_SP_ZOMBIE) == 0, "no zombie before wave 2"); }
		if (w < G->VR_ATT_DAGGER_)
		{
			qc::VR_AT_Check(float(qc::VR_AT_CountKind(G->VR_ATT_DAGGER_) == 0.0f), QSTR(74227, "no zombie before wave 2"));
		}
		// if(w < 4)            { VR_AT_Check(VR_AT_CountKind(AR_SP_KNIGHT) == 0, "no knight before wave 4"); }
		if (w < 4.0f)
		{
			qc::VR_AT_Check(float(qc::VR_AT_CountKind(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) == 0.0f), QSTR(74228, "no knight before wave 4"));
		}
		// if(w < AR_W_DOG)     { VR_AT_Check(VR_AT_CountKind(AR_SP_DOG) == 0, "no dog before wave 6"); }
		if (w < G->QVR_HS_RIGHT_HIP_HOLSTER_)
		{
			qc::VR_AT_Check(float(qc::VR_AT_CountKind(G->QVR_HS_LEFT_SHOULDER_HOLSTER_) == 0.0f), QSTR(74229, "no dog before wave 6"));
		}
		// if(w < AR_W_OGRE)    { VR_AT_Check(VR_AT_CountKind(AR_SP_OGRE) == 0, "no ogre before wave 8"); }
		if (w < G->FL_CLIENT_)
		{
			qc::VR_AT_Check(float(qc::VR_AT_CountKind(G->AID_LAVA_NAILS_) == 0.0f), QSTR(74230, "no ogre before wave 8"));
		}
		// if(w < AR_W_FIEND)   { VR_AT_Check(VR_AT_CountKind(AR_SP_FIEND) == 0, "no fiend before wave 12"); }
		if (w < G->IID_EMPATHY_SHIELDS_)
		{
			qc::VR_AT_Check(float(qc::VR_AT_CountKind(G->QVR_HS_RIGHT_HIP_HOLSTER_) == 0.0f), QSTR(74231, "no fiend before wave 12"));
		}
		// if(w < AR_W_HKNIGHT) { VR_AT_Check(VR_AT_CountKind(AR_SP_HKNIGHT) == 0, "no death knight before wave 16"); }
		if (w < G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)
		{
			qc::VR_AT_Check(float(qc::VR_AT_CountKind(G->AID_PLASMA_) == 0.0f), QSTR(74232, "no death knight before wave 16"));
		}
		// float boss = VR_ARENA_IsBossWave(w);
		boss = qc::VR_ARENA_IsBossWave(w);
		// VR_AT_Check(boss == (VR_ARENA_Mod(w, 5) == 0), "the boss cadence");
		t0 = qc::VR_ARENA_Mod(w, 5.0f) == 0.0f;
		qc::VR_AT_Check(float(boss == t0), QSTR(74233, "the boss cadence"));
		// VR_AT_Check(boss ? VR_AT_BossCount() == 1 : VR_AT_BossCount() == 0, "one boss on a boss wave");
		if (boss != 0.0f)
		{
			ternary = QI(qc::VR_AT_BossCount() == 1.0f);
		}
		else
		{
			ternary = QI(qc::VR_AT_BossCount() == 0.0f);
		}
		qc::VR_AT_Check(QF(ternary), QSTR(74234, "one boss on a boss wave"));
		// }
		w = w + 1.0f;
	}
	// float tier3 = 0;
	tier3 = 0.0f;
	// for(w = 19; w <= 24; w++)
	w = 19.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(w <= 24.0f)) break;
		// VR_ARENA_Plan(w);
		qc::VR_ARENA_Plan(w);
		// if(VR_AT_HumanoidMaxTier() == 3) { tier3 = 1; }
		t0 = qc::VR_AT_HumanoidMaxTier() == 3.0f;
		if (QI(t0))
		{
			tier3 = 1.0f;
		}
		// }
		w = w + 1.0f;
	}
	// VR_AT_Check(tier3 == 1, "the third rung comes once the waves reach it");
	qc::VR_AT_Check(float(tier3 == 1.0f), QSTR(74235, "the third rung comes once the waves reach it"));
	// VR_AT_Check(VR_ARENA_KillScore(1, 0) == 100, "a first rung kill is 100");
	qc::VR_AT_Check(float(qc::VR_ARENA_KillScore(1.0f, 0.0f) == 100.0f), QSTR(74236, "a first rung kill is 100"));
	// VR_AT_Check(VR_ARENA_KillScore(2, 0) == 200, "a second rung kill is 200");
	qc::VR_AT_Check(float(qc::VR_ARENA_KillScore(2.0f, 0.0f) == 200.0f), QSTR(74237, "a second rung kill is 200"));
	// VR_AT_Check(VR_ARENA_KillScore(3, 0) == 300, "a third rung kill is 300");
	qc::VR_AT_Check(float(qc::VR_ARENA_KillScore(3.0f, 0.0f) == 300.0f), QSTR(74238, "a third rung kill is 300"));
	// VR_AT_Check(VR_ARENA_KillScore(1, 1) == 400, "a boss kill is four of its tier");
	qc::VR_AT_Check(float(qc::VR_ARENA_KillScore(1.0f, 1.0f) == 400.0f), QSTR(74239, "a boss kill is four of its tier"));
	// VR_AT_Check(VR_ARENA_KillScore(3, 1) == 1200, "a third rung boss is 1200");
	qc::VR_AT_Check(float(qc::VR_ARENA_KillScore(3.0f, 1.0f) == 1200.0f), QSTR(74240, "a third rung boss is 1200"));
	// VR_AT_Check(VR_ARENA_KillScore(0, 0) == 100, "an unset tier counts as the first rung");
	qc::VR_AT_Check(float(qc::VR_ARENA_KillScore(0.0f, 0.0f) == 100.0f), QSTR(74241, "an unset tier counts as the first rung"));
	// VR_AT_Check(VR_ARENA_WaveBonus(3) == 750, "a wave clear is 250 times the wave");
	qc::VR_AT_Check(float(qc::VR_ARENA_WaveBonus(3.0f) == 750.0f), QSTR(74242, "a wave clear is 250 times the wave"));
	// VR_AT_Check(VR_ARENA_MedkitCount(1) == 2, "two medkits after a wave");
	qc::VR_AT_Check(float(qc::VR_ARENA_MedkitCount(1.0f) == 2.0f), QSTR(74243, "two medkits after a wave"));
	// VR_AT_Check(VR_ARENA_MedkitCount(9) == 2, "a wave clear's medkits do not thin out");
	qc::VR_AT_Check(float(qc::VR_ARENA_MedkitCount(9.0f) == 2.0f), QSTR(74244, "a wave clear's medkits do not thin out"));
	// VR_AT_Check(VR_ARENA_ArmourKind(4) == 1, "an armour after every 4 waves");
	qc::VR_AT_Check(float(qc::VR_ARENA_ArmourKind(4.0f) == 1.0f), QSTR(74245, "an armour after every 4 waves"));
	// VR_AT_Check(VR_ARENA_ArmourKind(5) == 0, "no armour between");
	qc::VR_AT_Check(float(qc::VR_ARENA_ArmourKind(5.0f) == 0.0f), QSTR(74246, "no armour between"));
	// VR_AT_Check(VR_ARENA_ArmourKind(12) == 2, "the heavier armour from wave 12");
	qc::VR_AT_Check(float(qc::VR_ARENA_ArmourKind(12.0f) == 2.0f), QSTR(74247, "the heavier armour from wave 12"));
	// VR_AT_Check(VR_ARENA_ArmourKind(16) == 1, "the light armour still comes");
	qc::VR_AT_Check(float(qc::VR_ARENA_ArmourKind(16.0f) == 1.0f), QSTR(74248, "the light armour still comes"));
	// VR_AT_Check(VR_ARENA_WeaponTier(AR_SP_GRUNT, AR_FIST) == 1, "fists are the first rung");
	qc::VR_AT_Check(float(qc::VR_ARENA_WeaponTier(G->cVR_OffHand, G->MGH_HORDE_SQUAD_CAT_ERROR_) == 1.0f), QSTR(74249, "fists are the first rung"));
	// VR_AT_Check(VR_ARENA_WeaponTier(AR_SP_GRUNT, WID_SHOTGUN) == 1, "a shotgun is the first rung");
	qc::VR_AT_Check(float(qc::VR_ARENA_WeaponTier(G->cVR_OffHand, 4.0f) == 1.0f), QSTR(74250, "a shotgun is the first rung"));
	// VR_AT_Check(VR_ARENA_WeaponTier(AR_SP_GRUNT, WID_NAILPISTOL) == 1, "a nail pistol is the first rung");
	qc::VR_AT_Check(float(qc::VR_ARENA_WeaponTier(G->cVR_OffHand, 29.0f) == 1.0f), QSTR(74251, "a nail pistol is the first rung"));
	// VR_AT_Check(VR_ARENA_WeaponTier(AR_SP_GRUNT, WID_AXE) == 1, "an axe is the first rung");
	qc::VR_AT_Check(float(qc::VR_ARENA_WeaponTier(G->cVR_OffHand, 2.0f) == 1.0f), QSTR(74252, "an axe is the first rung"));
	// VR_AT_Check(VR_ARENA_WeaponTier(AR_SP_GRUNT, WID_SUPER_SHOTGUN) == 2, "a super shotgun is the second rung");
	qc::VR_AT_Check(float(qc::VR_ARENA_WeaponTier(G->cVR_OffHand, 5.0f) == 2.0f), QSTR(74253, "a super shotgun is the second rung"));
	// VR_AT_Check(VR_ARENA_WeaponTier(AR_SP_GRUNT, WID_NAILGUN) == 2, "a nail gun is the second rung");
	qc::VR_AT_Check(float(qc::VR_ARENA_WeaponTier(G->cVR_OffHand, 6.0f) == 2.0f), QSTR(74254, "a nail gun is the second rung"));
	// VR_AT_Check(VR_ARENA_WeaponTier(AR_SP_GRUNT, WID_LIGHTNING) == 3, "lightning is the third rung");
	qc::VR_AT_Check(float(qc::VR_ARENA_WeaponTier(G->cVR_OffHand, 11.0f) == 3.0f), QSTR(74255, "lightning is the third rung"));
	// VR_AT_Check(VR_ARENA_WeaponTier(AR_SP_GRUNT, WID_ROCKET_LAUNCHER) == 3, "a rocket launcher is the third rung");
	qc::VR_AT_Check(float(qc::VR_ARENA_WeaponTier(G->cVR_OffHand, 10.0f) == 3.0f), QSTR(74256, "a rocket launcher is the third rung"));
	// VR_AT_Check(VR_ARENA_WeaponTier(AR_SP_OGRE, 0) == 2, "an ogre is worth the second rung");
	qc::VR_AT_Check(float(qc::VR_ARENA_WeaponTier(G->AID_LAVA_NAILS_, 0.0f) == 2.0f), QSTR(74257, "an ogre is worth the second rung"));
	// VR_AT_Check(VR_ARENA_WeaponTier(AR_SP_FIEND, 0) == 2, "a fiend is worth the second rung");
	qc::VR_AT_Check(float(qc::VR_ARENA_WeaponTier(G->QVR_HS_RIGHT_HIP_HOLSTER_, 0.0f) == 2.0f), QSTR(74258, "a fiend is worth the second rung"));
	// VR_AT_Check(VR_ARENA_WeaponTier(AR_SP_HKNIGHT, 0) == 3, "a death knight is worth the third rung");
	qc::VR_AT_Check(float(qc::VR_ARENA_WeaponTier(G->AID_PLASMA_, 0.0f) == 3.0f), QSTR(74259, "a death knight is worth the third rung"));
	// cvar_set("vr_arena_boss_every", "0");
	QBUILTIN(qb::cvar_set, QSTR(51561, "vr_arena_boss_every"), QSTR(53525, "0"));
	// float anyboss = 0;
	anyboss = 0.0f;
	// for(w = 1; w <= 20; w++) { VR_ARENA_Plan(w); if(VR_AT_BossCount()) { anyboss = 1; } }
	w = 1.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(w <= 20.0f)) break;
		qc::VR_ARENA_Plan(w);
		t0 = qc::VR_AT_BossCount() != 0.0f;
		if (QI(t0))
		{
			anyboss = 1.0f;
		}
		w = w + 1.0f;
	}
	// VR_AT_Check(anyboss == 0, "vr_arena_boss_every 0: no boss waves");
	qc::VR_AT_Check(float(anyboss == 0.0f), QSTR(74260, "vr_arena_boss_every 0: no boss waves"));
	// cvar_set("vr_arena_boss_every", "3");
	QBUILTIN(qb::cvar_set, QSTR(51561, "vr_arena_boss_every"), QSTR(54890, "3"));
	// VR_ARENA_Plan(3);
	qc::VR_ARENA_Plan(3.0f);
	// VR_AT_Check(VR_AT_BossCount() == 1, "vr_arena_boss_every 3: wave 3 has a boss");
	qc::VR_AT_Check(float(qc::VR_AT_BossCount() == 1.0f), QSTR(74261, "vr_arena_boss_every 3: wave 3 has a boss"));
	// VR_ARENA_Plan(4);
	qc::VR_ARENA_Plan(4.0f);
	// VR_AT_Check(VR_AT_BossCount() == 0, "vr_arena_boss_every 3: wave 4 has none");
	qc::VR_AT_Check(float(qc::VR_AT_BossCount() == 0.0f), QSTR(74262, "vr_arena_boss_every 3: wave 4 has none"));
	// cvar_set("vr_arena_boss_every", "5");
	QBUILTIN(qb::cvar_set, QSTR(51561, "vr_arena_boss_every"), QSTR(60847, "5"));
	// cvar_set("vr_arena_score_kill", "50");
	QBUILTIN(qb::cvar_set, QSTR(51583, "vr_arena_score_kill"), QSTR(63538, "50"));
	// VR_AT_Check(VR_ARENA_KillScore(2, 0) == 100, "vr_arena_score_kill 50: a second rung kill is 100");
	qc::VR_AT_Check(float(qc::VR_ARENA_KillScore(2.0f, 0.0f) == 100.0f), QSTR(74263, "vr_arena_score_kill 50: a second rung kill is 100"));
	// cvar_set("vr_arena_score_kill", "100");
	QBUILTIN(qb::cvar_set, QSTR(51583, "vr_arena_score_kill"), QSTR(61166, "100"));
	// cvar_set("vr_arena_medkits_after", "0");
	QBUILTIN(qb::cvar_set, QSTR(51576, "vr_arena_medkits_after"), QSTR(53525, "0"));
	// VR_AT_Check(VR_ARENA_MedkitCount(3) == 0, "vr_arena_medkits_after 0: no medkits");
	qc::VR_AT_Check(float(qc::VR_ARENA_MedkitCount(3.0f) == 0.0f), QSTR(74264, "vr_arena_medkits_after 0: no medkits"));
	// cvar_set("vr_arena_medkits_after", "2");
	QBUILTIN(qb::cvar_set, QSTR(51576, "vr_arena_medkits_after"), QSTR(54925, "2"));
	// cvar_set("vr_arena_armor_every", "0");
	QBUILTIN(qb::cvar_set, QSTR(51559, "vr_arena_armor_every"), QSTR(53525, "0"));
	// VR_AT_Check(VR_ARENA_ArmourKind(4) == 0, "vr_arena_armor_every 0: no armour");
	qc::VR_AT_Check(float(qc::VR_ARENA_ArmourKind(4.0f) == 0.0f), QSTR(74265, "vr_arena_armor_every 0: no armour"));
	// cvar_set("vr_arena_armor_every", "4");
	QBUILTIN(qb::cvar_set, QSTR(51559, "vr_arena_armor_every"), QSTR(54990, "4"));
	// cvar_set("vr_arena_seed", "7");
	QBUILTIN(qb::cvar_set, QSTR(51584, "vr_arena_seed"), QSTR(58852, "7"));
	// VR_ARENA_Plan(7);  vr_at_a[0] = VR_AT_GunSum(); vr_at_a[3] = ar_plan_n;
	qc::VR_ARENA_Plan(7.0f);
	G->vr_at_a[0] = qc::VR_AT_GunSum();
	G->vr_at_a[3] = G->ar_plan_n;
	// VR_ARENA_Plan(11); vr_at_a[1] = VR_AT_GunSum(); vr_at_a[4] = ar_plan_n;
	qc::VR_ARENA_Plan(11.0f);
	G->vr_at_a[1] = qc::VR_AT_GunSum();
	G->vr_at_a[4] = G->ar_plan_n;
	// VR_ARENA_Plan(19); vr_at_a[2] = VR_AT_GunSum(); vr_at_a[5] = ar_plan_n;
	qc::VR_ARENA_Plan(19.0f);
	G->vr_at_a[2] = qc::VR_AT_GunSum();
	G->vr_at_a[5] = G->ar_plan_n;
	// VR_ARENA_Plan(7);  vr_at_b[0] = VR_AT_GunSum(); vr_at_b[3] = ar_plan_n;
	qc::VR_ARENA_Plan(7.0f);
	G->vr_at_b[0] = qc::VR_AT_GunSum();
	G->vr_at_b[3] = G->ar_plan_n;
	// VR_ARENA_Plan(11); vr_at_b[1] = VR_AT_GunSum(); vr_at_b[4] = ar_plan_n;
	qc::VR_ARENA_Plan(11.0f);
	G->vr_at_b[1] = qc::VR_AT_GunSum();
	G->vr_at_b[4] = G->ar_plan_n;
	// VR_ARENA_Plan(19); vr_at_b[2] = VR_AT_GunSum(); vr_at_b[5] = ar_plan_n;
	qc::VR_ARENA_Plan(19.0f);
	G->vr_at_b[2] = qc::VR_AT_GunSum();
	G->vr_at_b[5] = G->ar_plan_n;
	// VR_AT_Check(vr_at_a[0] == vr_at_b[0] && vr_at_a[1] == vr_at_b[1] && vr_at_a[2] == vr_at_b[2] &&
	t0 = (G->vr_at_a[0] == G->vr_at_b[0]) && (G->vr_at_a[1] == G->vr_at_b[1]);
	t0 = t0 && (G->vr_at_a[2] == G->vr_at_b[2]);
	// vr_at_a[3] == vr_at_b[3] && vr_at_a[4] == vr_at_b[4] && vr_at_a[5] == vr_at_b[5],
	t0 = t0 && (G->vr_at_a[3] == G->vr_at_b[3]);
	t0 = t0 && (G->vr_at_a[4] == G->vr_at_b[4]);
	// "the same seed draws the same ladder twice");
	qc::VR_AT_Check(float(t0 && float(G->vr_at_a[5] == G->vr_at_b[5])), QSTR(74266, "the same seed draws the same ladder twice"));
	// cvar_set("vr_arena_seed", "2031");
	QBUILTIN(qb::cvar_set, QSTR(51584, "vr_arena_seed"), QSTR(74267, "2031"));
	// VR_ARENA_Plan(7);  vr_at_b[0] = VR_AT_GunSum();
	qc::VR_ARENA_Plan(7.0f);
	G->vr_at_b[0] = qc::VR_AT_GunSum();
	// VR_ARENA_Plan(11); vr_at_b[1] = VR_AT_GunSum();
	qc::VR_ARENA_Plan(11.0f);
	G->vr_at_b[1] = qc::VR_AT_GunSum();
	// VR_ARENA_Plan(19); vr_at_b[2] = VR_AT_GunSum();
	qc::VR_ARENA_Plan(19.0f);
	G->vr_at_b[2] = qc::VR_AT_GunSum();
	// VR_AT_Check(vr_at_b[0] != vr_at_a[0] || vr_at_b[1] != vr_at_a[1] || vr_at_b[2] != vr_at_a[2],
	t0 = (G->vr_at_b[0] != G->vr_at_a[0]) || (G->vr_at_b[1] != G->vr_at_a[1]);
	// "another seed draws another ladder");
	qc::VR_AT_Check(float(t0 || float(G->vr_at_b[2] != G->vr_at_a[2])), QSTR(74268, "another seed draws another ladder"));
	// cvar_set("vr_arena_seed", "7");
	QBUILTIN(qb::cvar_set, QSTR(51584, "vr_arena_seed"), QSTR(58852, "7"));
	// VR_ARENA_Plan(13);
	qc::VR_ARENA_Plan(13.0f);
	// vr_at_a[0] = VR_AT_GunSum(); float n13 = ar_plan_n;
	G->vr_at_a[0] = qc::VR_AT_GunSum();
	n13 = G->ar_plan_n;
	// VR_ARENA_Plan(13);
	qc::VR_ARENA_Plan(13.0f);
	// VR_AT_Check(vr_at_a[0] == VR_AT_GunSum() && n13 == ar_plan_n, "a wave re-planned is the same wave");
	F(OFS_RETURN) = qc::VR_AT_GunSum();
	qc::VR_AT_Check(float(float(G->vr_at_a[0] == F(OFS_RETURN)) && float(n13 == G->ar_plan_n)), QSTR(74269, "a wave re-planned is the same wave"));
	// }
}

// vr_arena_test.qc:454
float VR_AT_InUse (int xEnt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_InUse, 4);
	int e;
	// entity e = findflags(world, ar_slot, xEnt.ar_slot);
	e = QBUILTINI(qb::findflags, G->world, fld::ar_slot, E(xEnt)->ar_slot);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e == xEnt) { return TRUE; }
		if (e == xEnt)
		{
			return G->TRUE_;
		}
		// e = findflags(e, ar_slot, xEnt.ar_slot);
		e = QBUILTINI(qb::findflags, e, fld::ar_slot, E(xEnt)->ar_slot);
	}
	// }
	// return FALSE;
	return 0.0f;
}

// vr_arena_test.qc:465
void VR_AT_HookCheck ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_HookCheck, 6);
	float wave0, score0, kills0;
	int save, mgr0, dummy, body, foe, holder, held0, t0;
	// entity save = self;
	save = G->self.ofs ();
	// entity mgr0 = ar_mgr;
	mgr0 = G->ar_mgr.ofs ();
	// float wave0 = ar_wave;
	wave0 = G->ar_wave;
	// float score0 = ar_score;
	score0 = G->ar_score;
	// float kills0 = ar_kills;
	kills0 = G->ar_kills;
	// if(!ar_mgr) { ar_mgr = spawn(); } // (the hook's own gate: the arena runs)
	if (!G->ar_mgr)
	{
		G->ar_mgr = Ent (QBUILTINI(qb::spawn));
	}
	// ar_wave = 3;
	G->ar_wave = 3.0f;
	// ar_score = 0;
	G->ar_score = 0.0f;
	// ar_kills = 0;
	G->ar_kills = 0.0f;
	// dummy = spawn();
	dummy = QBUILTINI(qb::spawn);
	// self = dummy;
	G->self = Ent (dummy);
	// dummy.classname = "monster_army";
	Ent (dummy).set (&qfields::classname, game::Str (QSTR(53651, "monster_army")));
	// dummy.ar_slot = 3;
	Ent (dummy).set (&qfields::ar_slot, 3.0f);
	// dummy.ar_tier = 2;
	Ent (dummy).set (&qfields::ar_tier, 2.0f);
	// VR_ARENA_MonsterDie();
	qc::VR_ARENA_MonsterDie();
	// VR_AT_Check(ar_score == 200, "a second rung fall is scored 200");
	qc::VR_AT_Check(float(G->ar_score == 200.0f), QSTR(74270, "a second rung fall is scored 200"));
	// VR_AT_Check(ar_kills == 1, "a fall is counted once");
	qc::VR_AT_Check(float(G->ar_kills == 1.0f), QSTR(74271, "a fall is counted once"));
	// VR_AT_Check(dummy.ar_slot == -3, "the fall's monster stops being counted");
	qc::VR_AT_Check(float(E(dummy)->ar_slot == -3.0f), QSTR(74272, "the fall's monster stops being counted"));
	// VR_AT_Check(VR_ARENA_CountAlive() == 0, "a fallen monster is not alive");
	qc::VR_AT_Check(float(qc::VR_ARENA_CountAlive() == 0.0f), QSTR(74273, "a fallen monster is not alive"));
	// VR_ARENA_MonsterDie();
	qc::VR_ARENA_MonsterDie();
	// VR_AT_Check(ar_score == 200 && ar_kills == 1, "the same fall is not scored twice");
	qc::VR_AT_Check(float(float(G->ar_score == 200.0f) && float(G->ar_kills == 1.0f)), QSTR(74274, "the same fall is not scored twice"));
	// dummy.ar_slot = 3;
	Ent (dummy).set (&qfields::ar_slot, 3.0f);
	// dummy.ar_tier = 2 + AR_BOSS_MARK;
	Ent (dummy).set (&qfields::ar_tier, 10.0f);
	// VR_ARENA_MonsterDie();
	qc::VR_ARENA_MonsterDie();
	// VR_AT_Check(ar_score == 1000, "a boss fall is scored four of its tier");
	qc::VR_AT_Check(float(G->ar_score == 1000.0f), QSTR(74275, "a boss fall is scored four of its tier"));
	// entity body = spawn();
	body = QBUILTINI(qb::spawn);
	// body.classname = "monster_army";
	Ent (body).set (&qfields::classname, game::Str (QSTR(53651, "monster_army")));
	// body.ar_slot = -1;
	Ent (body).set (&qfields::ar_slot, -1.0f);
	// entity foe = spawn();
	foe = QBUILTINI(qb::spawn);
	// foe.classname = "monster_army";
	Ent (foe).set (&qfields::classname, game::Str (QSTR(53651, "monster_army")));
	// foe.ar_slot = 5;
	Ent (foe).set (&qfields::ar_slot, 5.0f);
	// foe.health = 30;
	Ent (foe).set (&qfields::health, 30.0f);
	// entity holder = VR_PlayerAlive();
	holder = qc::VR_PlayerAlive();
	// entity held0 = world;
	held0 = G->world.ofs ();
	// if(holder) { held0 = holder.mainhand_held; VR_Hand_Take(holder, cVR_MainHand, foe); foe.carry_player = holder; }
	if (holder)
	{
		held0 = E(holder)->mainhand_held.ofs ();
		qc::VR_Hand_Take(holder, G->TRUE_, foe);
		Ent (foe).set (&qfields::carry_player, Ent (holder));
	}
	// VR_ARENA_ClearField(5);
	qc::VR_ARENA_ClearField(5.0f);
	// VR_AT_Check(VR_AT_InUse(body), "a stalled wave's clear leaves an older wave's body");
	qc::VR_AT_Check(qc::VR_AT_InUse(body), QSTR(74276, "a stalled wave's clear leaves an older wave's body"));
	// VR_AT_Check(!VR_AT_InUse(foe), "a stalled wave's clear takes its foe still up");
	qc::VR_AT_Check(float(!qc::VR_AT_InUse(foe)), QSTR(74277, "a stalled wave's clear takes its foe still up"));
	// if(holder)
	if (holder)
	{
		// VR_AT_Check(holder.mainhand_held == world, "a stalled wave's foe in a hand is let go of first");
		qc::VR_AT_Check(float(E(holder)->mainhand_held == G->world), QSTR(74278, "a stalled wave's foe in a hand is let go of first"));
		// VR_Hand_Take(holder, cVR_MainHand, held0);
		qc::VR_Hand_Take(holder, G->TRUE_, held0);
	}
	// if(VR_AT_InUse(foe)) { remove(foe); }
	t0 = QI(qc::VR_AT_InUse(foe) != 0.0f);
	if (t0)
	{
		QBUILTIN(qb::remove, foe);
	}
	// if(VR_AT_InUse(body)) { remove(body); }
	t0 = QI(qc::VR_AT_InUse(body) != 0.0f);
	if (t0)
	{
		QBUILTIN(qb::remove, body);
	}
	// remove(dummy);
	QBUILTIN(qb::remove, dummy);
	// self = save;
	G->self = Ent (save);
	// if(!mgr0) { remove(ar_mgr); }
	if (!mgr0)
	{
		QBUILTIN(qb::remove, G->ar_mgr);
	}
	// ar_mgr = mgr0;
	G->ar_mgr = Ent (mgr0);
	// ar_wave = wave0;
	G->ar_wave = wave0;
	// ar_score = score0;
	G->ar_score = score0;
	// ar_kills = kills0;
	G->ar_kills = kills0;
	// }
}

// vr_arena_test.qc:534
void VR_AT2_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT2_Begin, 1);
	// if(!ar_mgr) { VR_AT_Check(FALSE, "test 2 needs the arena on (vr_arena 1)"); VR_AT_End(); return; }
	if (!G->ar_mgr)
	{
		F(OFS_PARM0) = G->cVR_OffHand;
		I(OFS_PARM1) = QSTR(74279, "test 2 needs the arena on (vr_arena 1)");
		QCPP_CALL(752708, 2, qct::VR_AT_Check);
		QCPP_CALL(752709, 0, qct::VR_AT_End);
		return;
	}
	// cvar_set("vr_arena_max_alive", "2"); // (the field's cap, small enough for the waves to have to respect it)
	I(OFS_PARM0) = QSTR(51575, "vr_arena_max_alive");
	I(OFS_PARM1) = QSTR(54925, "2");
	QCPP_BUILTIN(752713, 2, 49); // cvar_set
	// vr_at_until = time + 60;
	G->vr_at_until = G->time + 60.0f;
	// dprint("arena: test 2 waves\n");
	I(OFS_PARM0) = QSTR(74280, "arena: test 2 waves\n");
	QCPP_BUILTIN(752716, 1, 22); // dprint
	// }
}

// vr_arena_test.qc:545
float VR_AT_KillOne (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_KillOne, 1);
	int p, e, next;
	// entity p = VR_PlayerAlive();
	p = qc::VR_PlayerAlive();
	// if(p == world) { return 0; }
	if (p == G->world.ofs ())
	{
		return 0.0f;
	}
	// entity e = findflags(world, ar_slot, xWave);
	e = QBUILTINI(qb::findflags, G->world, fld::ar_slot, xWave);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// entity next = findflags(e, ar_slot, xWave);
		next = QBUILTINI(qb::findflags, e, fld::ar_slot, xWave);
		// if(e.health > 0 && e.takedamage)
		if ((E(e)->health > 0.0f) && E(e)->takedamage)
		{
			// T_Damage(e, p, p, e.health + 100);
			qc::T_Damage(e, p, p, E(e)->health + 100.0f);
			// return 1;
			return 1.0f;
		}
		// e = next;
		e = next;
	}
	// }
	// return 0;
	return 0.0f;
}

// vr_arena_test.qc:564
void VR_AT2_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT2_Frame, 1);
	float t1 = F(87717); // (read before written on a path: the VM's slot)
	float armed, fists, up, kits, got, t0;
	int e, p, d, it;
	// entity p = VR_PlayerAlive();
	p = qc::VR_PlayerAlive();
	// if(!p) { VR_AT_Check(FALSE, "test 2 needs a player in the map"); VR_AT_End(); return; }
	if (!p)
	{
		qc::VR_AT_Check(G->cVR_OffHand, QSTR(74281, "test 2 needs a player in the map"));
		qc::VR_AT_End();
		return;
	}
	// if(vr_at_step == 0) // (wave 1: its foes, all of them unarmed grunts)
	if (G->vr_at_step == 0.0f)
	{
		// if(ar_wave < 1 || ar_plan_live < ar_plan_n) { return; }
		if ((G->ar_wave < 1.0f) || (G->ar_plan_live < G->ar_plan_n))
		{
			return;
		}
		// float armed = 0;
		armed = 0.0f;
		// float fists = 0;
		fists = 0.0f;
		// float up = 0;
		up = 0.0f;
		// e = findflags(world, ar_slot, 1);
		e = QBUILTINI(qb::findflags, G->world, fld::ar_slot, 1.0f);
		// while(e)
		for (;;)
		{
			frame.loop (1);
			if (!e) break;
			// if(e.health > 0)
			if (E(e)->health > 0.0f)
			{
				// up = up + 1;
				up = up + 1.0f;
				// if(e.vr_ag) { armed = armed + 1; }
				if (E(e)->vr_ag != 0.0f)
				{
					armed = armed + 1.0f;
				}
				// if(e.vr_ag_code == AR_FIST) { fists = fists + 1; }
				if (E(e)->vr_ag_code == G->MGH_HORDE_SQUAD_CAT_ERROR_)
				{
					fists = fists + 1.0f;
				}
				// e = findflags(e, ar_slot, 1);
			}
			e = QBUILTINI(qb::findflags, e, fld::ar_slot, 1.0f);
		}
		// }
		// VR_AT_Check(ar_plan_n >= 1 && ar_plan_n <= 2, "wave 1 puts 1 to 2 foes in the field");
		qc::VR_AT_Check(float(float(G->ar_plan_n >= 1.0f) && float(G->ar_plan_n <= 2.0f)), QSTR(74282, "wave 1 puts 1 to 2 foes in the field"));
		// VR_AT_Check(up == ar_plan_n, "wave 1's plan is in the field");
		qc::VR_AT_Check(float(up == G->ar_plan_n), QSTR(74283, "wave 1's plan is in the field"));
		// VR_AT_Check(armed == up, "wave 1's foes are armed humanoids");
		qc::VR_AT_Check(float(armed == up), QSTR(74284, "wave 1's foes are armed humanoids"));
		// VR_AT_Check(fists == up, "wave 1's foes are at their fists");
		qc::VR_AT_Check(float(fists == up), QSTR(74285, "wave 1's foes are at their fists"));
		// VR_AT_Check(ar_alive_peak <= 2, "the field's cap is held");
		qc::VR_AT_Check(float(G->ar_alive_peak <= 2.0f), QSTR(74286, "the field's cap is held"));
		// vr_at_kills0 = ar_kills;
		G->vr_at_kills0 = G->ar_kills;
		// vr_at_score0 = ar_score;
		G->vr_at_score0 = G->ar_score;
		// vr_at_step = 1;
		G->vr_at_step = 1.0f;
		// vr_at_until = time + 60;
		G->vr_at_until = G->time + 60.0f;
		// return;
		return;
	}
	// if(vr_at_step == 1) // (one fall: the score's path through combat.qc)
	if (G->vr_at_step == 1.0f)
	{
		// if(!VR_AT_KillOne(1)) { return; }
		t0 = qc::VR_AT_KillOne(1.0f);
		if (!QI(t0))
		{
			return;
		}
		// vr_at_step = 2;
		G->vr_at_step = 2.0f;
		// vr_at_until = time + 60;
		G->vr_at_until = G->time + 60.0f;
		// return;
		return;
	}
	// if(vr_at_step == 2) // (that fall was scored the way the arena says)
	if (G->vr_at_step == 2.0f)
	{
		// entity d = findflags(world, ar_slot, 1);
		d = QBUILTINI(qb::findflags, G->world, fld::ar_slot, 1.0f);
		// while(d) // (what the blow left behind, so a miss here says where it went)
		for (;;)
		{
			frame.loop (1);
			if (!d) break;
			// d.health, d.ar_slot, d.ar_tier, d.takedamage, d.classname));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74287, "arena: t2 foe health %g slot %g tier %g takedamage %g class ..."), E(d)->health, E(d)->ar_slot, E(d)->ar_tier, E(d)->takedamage, E(d)->classname.bits ()));
			// d = findflags(d, ar_slot, 1);
			d = QBUILTINI(qb::findflags, d, fld::ar_slot, 1.0f);
		}
		// }
		// dprint(sprintf("arena: t2 kills %g score %g wave %g alive %g\n", ar_kills, ar_score, ar_wave, VR_ARENA_CountAlive()));
		F(OFS_RETURN) = qc::VR_ARENA_CountAlive();
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74288, "arena: t2 kills %g score %g wave %g alive %g\n"), G->ar_kills, G->ar_score, G->ar_wave, F(OFS_RETURN)));
		// VR_AT_Check(ar_kills - vr_at_kills0 == 1, "combat.qc's hook counted the fall");
		qc::VR_AT_Check(float((G->ar_kills - G->vr_at_kills0) == 1.0f), QSTR(74289, "combat.qc's hook counted the fall"));
		// VR_AT_Check(ar_score - vr_at_score0 == 100, "an unarmed fall is worth 100");
		qc::VR_AT_Check(float((G->ar_score - G->vr_at_score0) == 100.0f), QSTR(74290, "an unarmed fall is worth 100"));
		// vr_at_step = 3;
		G->vr_at_step = 3.0f;
		// return;
		return;
	}
	// if(vr_at_step == 3) // (the rest of the wave goes: its clear drops the medkits)
	if (G->vr_at_step == 3.0f)
	{
		// VR_AT_KillOne(1);
		qc::VR_AT_KillOne(1.0f);
		// if(ar_wave >= 2)
		if (G->ar_wave >= 2.0f)
		{
			// float kits = 0;
			kits = 0.0f;
			// entity it = findflags(world, ar_drop, 1);
			it = QBUILTINI(qb::findflags, G->world, fld::ar_drop, 1.0f);
			// while(it) { kits = kits + 1; it = findflags(it, ar_drop, 1); }
			for (;;)
			{
				frame.loop (1);
				if (!it) break;
				kits = kits + 1.0f;
				it = QBUILTINI(qb::findflags, it, fld::ar_drop, 1.0f);
			}
			// VR_AT_Check(ar_drop_health == VR_ARENA_MedkitCount(1), "the wave clear made its medkits");
			F(OFS_RETURN) = qc::VR_ARENA_MedkitCount(1.0f);
			qc::VR_AT_Check(float(G->ar_drop_health == F(OFS_RETURN)), QSTR(74291, "the wave clear made its medkits"));
			// VR_AT_Check(kits >= 1, "the medkits are in the map");
			qc::VR_AT_Check(float(kits >= 1.0f), QSTR(74292, "the medkits are in the map"));
			// VR_AT_Check(ar_score >= 100 + 250, "the wave clear's bonus was paid");
			qc::VR_AT_Check(float(G->ar_score >= 350.0f), QSTR(74293, "the wave clear's bonus was paid"));
			// vr_at_step = 4;
			G->vr_at_step = 4.0f;
			// vr_at_until = time + 60;
			G->vr_at_until = G->time + 60.0f;
		}
		// return;
		return;
	}
	// if(vr_at_step == 4) // (wave 2: the ladder's next rung, a nail pistol)
	if (G->vr_at_step == 4.0f)
	{
		// if(ar_plan_live < ar_plan_n) { return; }
		if (G->ar_plan_live < G->ar_plan_n)
		{
			return;
		}
		// float got = 0;
		got = 0.0f;
		// e = findflags(world, ar_slot, 2);
		e = QBUILTINI(qb::findflags, G->world, fld::ar_slot, 2.0f);
		// while(e)
		for (;;)
		{
			frame.loop (1);
			if (!e) break;
			// if(e.health > 0 && e.vr_ag_code == WID_NAILPISTOL) { got = 1; }
			t0 = E(e)->health > 0.0f;
			if (QI(t0))
			{
				t1 = E(e)->vr_ag_code == 29.0f;
			}
			if (t0 && t1)
			{
				got = 1.0f;
			}
			// e = findflags(e, ar_slot, 2);
			e = QBUILTINI(qb::findflags, e, fld::ar_slot, 2.0f);
		}
		// }
		// VR_AT_Check(ar_wave == 2, "the arena went on to wave 2");
		qc::VR_AT_Check(float(G->ar_wave == 2.0f), QSTR(74294, "the arena went on to wave 2"));
		// VR_AT_Check(got == 1, "wave 2 brings a nail pistol");
		qc::VR_AT_Check(float(got == 1.0f), QSTR(74203, "wave 2 brings a nail pistol"));
		// VR_AT_Check(ar_alive_peak <= 2, "the field's cap held across the waves");
		qc::VR_AT_Check(float(G->ar_alive_peak <= 2.0f), QSTR(74295, "the field's cap held across the waves"));
		// VR_AT_End();
		qc::VR_AT_End();
		// return;
		return;
	}
	// }
}

// vr_arena_test.qc:666
void VR_AT3_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT3_Begin, 1);
	// if(!ar_mgr) { VR_AT_Check(FALSE, "test 3 needs the arena on (vr_arena 1)"); VR_AT_End(); return; }
	if (!G->ar_mgr)
	{
		F(OFS_PARM0) = G->cVR_OffHand;
		I(OFS_PARM1) = QSTR(74296, "test 3 needs the arena on (vr_arena 1)");
		QCPP_CALL(752941, 2, qct::VR_AT_Check);
		QCPP_CALL(752942, 0, qct::VR_AT_End);
		return;
	}
	// VR_ARENA_FastForward(5);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(752945, 1, qct::VR_ARENA_FastForward);
	// vr_at_until = time + 40;
	G->vr_at_until = G->time + 40.0f;
	// dprint("arena: test 3 boss\n");
	I(OFS_PARM0) = QSTR(74297, "arena: test 3 boss\n");
	QCPP_BUILTIN(752948, 1, 22); // dprint
	// }
}

// vr_arena_test.qc:674
void VR_AT3_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT3_Frame, 2);
	float t1 = F(87717); // (read before written on a path: the VM's slot)
	float ib, t0;
	int boss, e;
	// if(vr_at_step == 0)
	if (G->vr_at_step == 0.0f)
	{
		// if(ar_wave < 5) { return; }
		if (G->ar_wave < 5.0f)
		{
			return;
		}
		// entity boss = world;
		boss = G->world.ofs ();
		// entity e = findflags(world, ar_slot, 5);
		e = QBUILTINI(qb::findflags, G->world, fld::ar_slot, 5.0f);
		// while(e)
		for (;;)
		{
			frame.loop (1);
			if (!e) break;
			// if(e.health > 0 && e.ar_tier >= AR_BOSS_MARK) { boss = e; }
			t0 = E(e)->health > 0.0f;
			if (QI(t0))
			{
				t1 = E(e)->ar_tier >= G->FL_CLIENT_;
			}
			if (t0 && t1)
			{
				boss = e;
			}
			// e = findflags(e, ar_slot, 5);
			e = QBUILTINI(qb::findflags, e, fld::ar_slot, 5.0f);
		}
		// }
		// if(!boss) { return; } // (it comes in halfway through its wave, after the opening burst and its warning)
		if (!boss)
		{
			return;
		}
		// VR_AT_Check(ar_wave == 5, "the arena jumped to its boss wave");
		qc::VR_AT_Check(float(G->ar_wave == 5.0f), QSTR(74298, "the arena jumped to its boss wave"));
		// float ib = 0;
		ib = 0.0f;
		// while(ib < ar_plan_n && !ar_plan_boss[ib]) { ib = ib + 1; }
		for (;;)
		{
			frame.loop (2);
			t0 = ib < G->ar_plan_n;
			if (QI(t0))
			{
				t1 = !(qc::ArrayGet_ar_plan_boss(ib), F(OFS_RETURN));
			}
			if (!(t0 && t1)) break;
			ib = ib + 1.0f;
		}
		// VR_AT_Check(ib < ar_plan_n && ar_plan_kind[ib] == AR_SP_ENFORCER, "wave 5's plan has its boss, an enforcer");
		t0 = ib < G->ar_plan_n;
		if (QI(t0))
		{
			qc::ArrayGet_ar_plan_kind(ib);
			t1 = F(OFS_RETURN) == G->TRUE_;
		}
		qc::VR_AT_Check(float(t0 && t1), QSTR(74299, "wave 5's plan has its boss, an enforcer"));
		// VR_AT_Check(ib >= min(VR_ARENA_Opt_Burst(), ar_plan_n - 1), "wave 5's boss comes in after the opening burst");
		F(OFS_RETURN) = qc::VR_ARENA_Opt_Burst();
		qc::VR_AT_Check(float(ib >= qbi::min_(F(OFS_RETURN), G->ar_plan_n - 1.0f)), QSTR(74300, "wave 5's boss comes in after the opening burst"));
		// VR_AT_Check(ar_plan_live > ib, "the boss came in after the foes planned ahead of it");
		qc::VR_AT_Check(float(G->ar_plan_live > ib), QSTR(74301, "the boss came in after the foes planned ahead of it"));
		// VR_AT_Check(VR_AT_BossCount() == 1, "a boss wave has one boss");
		qc::VR_AT_Check(float(qc::VR_AT_BossCount() == 1.0f), QSTR(74302, "a boss wave has one boss"));
		// VR_AT_Check(boss.vr_ag == 1, "the boss is an armed humanoid");
		qc::VR_AT_Check(float(E(boss)->vr_ag == 1.0f), QSTR(74303, "the boss is an armed humanoid"));
		// VR_AT_Check(boss.ar_tier == 1 + AR_BOSS_MARK, "the boss is worth a boss's tier");
		qc::VR_AT_Check(float(E(boss)->ar_tier == 9.0f), QSTR(74304, "the boss is worth a boss's tier"));
		// VR_AT_Check(boss.vr_ag_code > 0, "the boss holds a gun");
		qc::VR_AT_Check(float(E(boss)->vr_ag_code > 0.0f), QSTR(74305, "the boss holds a gun"));
		// VR_AT_Check(ar_alive_peak <= VR_ARENA_FieldCap(), "the boss wave respects the field's cap");
		F(OFS_RETURN) = qc::VR_ARENA_FieldCap();
		qc::VR_AT_Check(float(G->ar_alive_peak <= F(OFS_RETURN)), QSTR(74306, "the boss wave respects the field's cap"));
		// VR_AT_End();
		qc::VR_AT_End();
		// return;
		return;
	}
	// }
}

// vr_arena_test.qc:712
float VR_AT_FloorUnder (glm::vec3 p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_FloorUnder, 7);
	// traceline(p + '0 0 4', p + '0 0 -600', TRUE, world); // (TRUE: its own foes are not what is being looked for)
	QBUILTIN(qb::traceline, p + glm::vec3(0.0f, 0.0f, 4.0f), p + glm::vec3(0.0f, 0.0f, -600.0f), G->TRUE_, G->world);
	// if(trace_allsolid || trace_startsolid || trace_fraction >= 1) { return 9999; }
	if ((G->trace_allsolid || G->trace_startsolid) || (G->trace_fraction >= 1.0f))
	{
		return 9999.0f;
	}
	// return p_z - trace_endpos_z;
	return p.z - G->trace_endpos.z;
}

// vr_arena_test.qc:719
void VR_AT4_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT4_Begin, 1);
	// if(!ar_mgr) { VR_AT_Check(FALSE, "test 4 needs the arena on (vr_arena 1)"); VR_AT_End(); return; }
	if (!G->ar_mgr)
	{
		F(OFS_PARM0) = G->cVR_OffHand;
		I(OFS_PARM1) = QSTR(74307, "test 4 needs the arena on (vr_arena 1)");
		QCPP_CALL(753051, 2, qct::VR_AT_Check);
		QCPP_CALL(753052, 0, qct::VR_AT_End);
		return;
	}
	// vr_at_step = 0;
	G->vr_at_step = 0.0f;
	// vr_at_until = time + 60;
	G->vr_at_until = G->time + 60.0f;
	// dprint("arena: t4 places\n");
	I(OFS_PARM0) = QSTR(74308, "arena: t4 places\n");
	QCPP_BUILTIN(753057, 1, 22); // dprint
	// }
}

// vr_arena_test.qc:727
void VR_AT4_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT4_Frame, 2);
	float t10 = F(87717); // (read before written on a path: the VM's slot)
	float ground, high, fg, fh, nfoes, ntilted, t0;
	int dummy, f;
	glm::vec3 g_, h, next;
	// if(vr_at_step == 0)
	if (G->vr_at_step == 0.0f)
	{
		// if(ar_wave < 1) { return; }
		if (G->ar_wave < 1.0f)
		{
			return;
		}
		// float ground = VR_ARENA_SpotCount(1);
		ground = qc::VR_ARENA_SpotCount(1.0f);
		// float high = VR_ARENA_SpotCount(2);
		high = qc::VR_ARENA_SpotCount(2.0f);
		// dprint(sprintf("arena: t4 places: ground %g high %g\n", ground, high));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74309, "arena: t4 places: ground %g high %g\n"), ground, high));
		// vector g = VR_ARENA_SpawnPlace(0);
		g_ = qc::VR_ARENA_SpawnPlace(0.0f);
		// vector h = VR_ARENA_SpawnPlace(1);
		h = qc::VR_ARENA_SpawnPlace(1.0f);
		// float fg = VR_AT_FloorUnder(g);
		fg = qc::VR_AT_FloorUnder(g_);
		// float fh = VR_AT_FloorUnder(h);
		fh = qc::VR_AT_FloorUnder(h);
		// dprint(sprintf("arena: t4 ground place %g %g %g, %g down\n", g_x, g_y, g_z, fg));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74310, "arena: t4 ground place %g %g %g, %g down\n"), g_.x, g_.y, g_.z, fg));
		// dprint(sprintf("arena: t4 high place %g %g %g, %g down\n", h_x, h_y, h_z, fh));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74311, "arena: t4 high place %g %g %g, %g down\n"), h.x, h.y, h.z, fh));
		// VR_AT_Check(fg < 300, "a foe put on a ground place has ground under it");
		qc::VR_AT_Check(float(fg < 300.0f), QSTR(74312, "a foe put on a ground place has ground under it"));
		// VR_AT_Check(fh < 300, "a foe put on a high place has ground to drop onto");
		qc::VR_AT_Check(float(fh < 300.0f), QSTR(74313, "a foe put on a high place has ground to drop onto"));
		// VR_AT_Check(vlen(g - h) > 1, "the two kinds of place are not the same place");
		qc::VR_AT_Check(float(qbi::vlen(g_ - h) > 1.0f), QSTR(74314, "the two kinds of place are not the same place"));
		// if(high > 0)
		if (high > 0.0f)
		{
			// VR_AT_Check(ground > 0, "a map with high places has ground places too");
			qc::VR_AT_Check(float(ground > 0.0f), QSTR(74315, "a map with high places has ground places too"));
			// VR_AT_Check(h_z > g_z, "the high places are above the ground ones");
			qc::VR_AT_Check(float(h.z > g_.z), QSTR(74316, "the high places are above the ground ones"));
		}
		// entity dummy = spawn();
		dummy = QBUILTINI(qb::spawn);
		// dummy.classname = "arena_test_place";
		Ent (dummy).set (&qfields::classname, game::Str (QSTR(74317, "arena_test_place")));
		// dummy.origin = g;
		Ent (dummy).set (&qfields::origin, g_);
		// dummy.health = 1; // (a place only counts as held while something live is standing on it)
		Ent (dummy).set (&qfields::health, 1.0f);
		// dummy.ar_slot = ar_wave;
		Ent (dummy).set (&qfields::ar_slot, G->ar_wave);
		// vector next = VR_ARENA_SpawnPlace(0);
		next = qc::VR_ARENA_SpawnPlace(0.0f);
		// dprint(sprintf("arena: t4 past a taken place: %g %g %g\n", next_x, next_y, next_z));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74318, "arena: t4 past a taken place: %g %g %g\n"), next.x, next.y, next.z));
		// VR_AT_Check(vlen(next - g) > 1, "a place already holding a foe is passed over");
		qc::VR_AT_Check(float(qbi::vlen(next - g_) > 1.0f), QSTR(74319, "a place already holding a foe is passed over"));
		// VR_AT_Check(VR_AT_FloorUnder(next) < 600, "the place it fell back to has ground under it");
		qc::VR_AT_Check(float(qc::VR_AT_FloorUnder(next) < 600.0f), QSTR(74320, "the place it fell back to has ground under it"));
		// remove(dummy);
		QBUILTIN(qb::remove, dummy);
		// vr_at_step = 1;
		G->vr_at_step = 1.0f;
		// return;
		return;
	}
	// float nfoes = 0;
	nfoes = 0.0f;
	// float ntilted = 0;
	ntilted = 0.0f;
	// entity f = nextent(world);
	f = QBUILTINI(qb::nextent, G->world);
	// while(f)
	for (;;)
	{
		frame.loop (1);
		if (!f) break;
		// if(f.ar_slot > 0 && f.health > 0 && (f.flags & FL_MONSTER))
		t0 = E(f)->ar_slot > 0.0f;
		if (QI(t0))
		{
			t10 = E(f)->health > 0.0f;
		}
		t0 = t0 && t10;
		if (QI(t0))
		{
			t10 = (float)((int)E(f)->flags & (int)G->FL_MONSTER_);
		}
		if (t0 && t10)
		{
			// nfoes = nfoes + 1;
			nfoes = nfoes + 1.0f;
			// if(fabs(f.angles_x) > 0.01 || fabs(f.angles_z) > 0.01)
			t0 = qbi::fabs(E(f)->angles.x) > 0.00999999978f;
			if (!QI(t0))
			{
				t10 = qbi::fabs(E(f)->angles.z) > 0.00999999978f;
			}
			if (t0 || t10)
			{
				// ntilted = ntilted + 1;
				ntilted = ntilted + 1.0f;
				// dprint(sprintf("arena: t4 %s tilted: pitch %g roll %g\n", f.classname, f.angles_x, f.angles_z));
				QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74321, "arena: t4 %s tilted: pitch %g roll %g\n"), E(f)->classname.bits (), E(f)->angles.x, E(f)->angles.z));
			}
			// f = nextent(f);
		}
		f = QBUILTINI(qb::nextent, f);
	}
	// }
	// if(nfoes < min(2, ar_plan_n)) { return; }
	t0 = nfoes < qbi::min_(2.0f, G->ar_plan_n);
	if (QI(t0))
	{
		return;
	}
	// dprint(sprintf("arena: t4 foes in the field %g, tilted %g\n", nfoes, ntilted));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74322, "arena: t4 foes in the field %g, tilted %g\n"), nfoes, ntilted));
	// VR_AT_Check(ntilted == 0, "the wave's foes come in upright (no pitch, no roll)");
	qc::VR_AT_Check(float(ntilted == 0.0f), QSTR(74323, "the wave's foes come in upright (no pitch, no roll)"));
	// VR_AT_End();
	qc::VR_AT_End();
	// }
}

// vr_arena_test.qc:806
float VR_AT5_Factor ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_Factor, 4);
	// float() VR_AT5_Factor = { return VR_ARENA_Skill(VR_AT5_EASY, VR_AT5_HARD, VR_AT5_NIGHTMARE); }
	F(OFS_PARM0) = G->VR_BLADE_FROM_AXE_;
	F(OFS_PARM1) = G->VR_MELEE_ARM_;
	F(OFS_PARM2) = G->VR_MELEE_GUN_LAND_;
	QCPP_CALL(753216, 3, qct::VR_ARENA_Skill);
	return F(OFS_RETURN);
}

// vr_arena_test.qc:811
void VR_AT5_FactorAt (float xImpact, float xEasy, float xHard, float xNight, int xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_FactorAt, 2);
	float sk, t0;
	// cvar_set("vr_arena_skill_impact", ftos(xImpact));
	QBUILTIN(qb::ftos, xImpact);
	QBUILTIN(qb::cvar_set, QSTR(51586, "vr_arena_skill_impact"), F(OFS_RETURN));
	// VR_AT_SetSkill(0); VR_AT_Check(VR_AT5_Factor() == xEasy,  sprintf("%s at Easy", xWhat));
	qc::VR_AT_SetSkill(0.0f);
	t0 = qc::VR_AT5_Factor() == xEasy;
	QBUILTIN(qb::sprintf, QSTR(74324, "%s at Easy"), xWhat);
	qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	// VR_AT_SetSkill(1); VR_AT_Check(VR_AT5_Factor() == 1,      sprintf("%s at Normal", xWhat));
	qc::VR_AT_SetSkill(1.0f);
	t0 = qc::VR_AT5_Factor() == 1.0f;
	QBUILTIN(qb::sprintf, QSTR(74325, "%s at Normal"), xWhat);
	qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	// VR_AT_SetSkill(2); VR_AT_Check(VR_AT5_Factor() == xHard,  sprintf("%s at Hard", xWhat));
	qc::VR_AT_SetSkill(2.0f);
	t0 = qc::VR_AT5_Factor() == xHard;
	QBUILTIN(qb::sprintf, QSTR(74326, "%s at Hard"), xWhat);
	qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	// VR_AT_SetSkill(3); VR_AT_Check(VR_AT5_Factor() == xNight, sprintf("%s at Nightmare", xWhat));
	qc::VR_AT_SetSkill(3.0f);
	t0 = qc::VR_AT5_Factor() == xNight;
	QBUILTIN(qb::sprintf, QSTR(74327, "%s at Nightmare"), xWhat);
	qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	// for(sk = 0; sk <= 3; sk++)
	sk = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(sk <= 3.0f)) break;
		// VR_AT_SetSkill(sk);
		qc::VR_AT_SetSkill(sk);
		// dprint(sprintf("arena: t5 impact %g skill %g factor %g\n", cvar_hget(cvarh_vr_arena_skill_impact), sk, VR_AT5_Factor()));
		t0 = qbi::cvar_hget(G->cvarh_vr_arena_skill_impact);
		F(OFS_RETURN) = qc::VR_AT5_Factor();
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74328, "arena: t5 impact %g skill %g factor %g\n"), t0, sk, F(OFS_RETURN)));
		// }
		sk = sk + 1.0f;
	}
	// }
}

// vr_arena_test.qc:828
float VR_AT5_PlanSize (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_PlanSize, 2);
	// float(float xWave) VR_AT5_PlanSize = { VR_ARENA_Plan(xWave); return ar_plan_n; }
	qc::VR_ARENA_Plan(xWave);
	return G->ar_plan_n;
}

// vr_arena_test.qc:832
void VR_AT5_PlanSizes (float xWave, float xEasy, float xNormal, float xHard, float xNight, int xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_PlanSizes, 1);
	float sk, want, ternary, ternary_77508, ternary_77509, got, t0;
	// for(sk = 0; sk <= 3; sk++)
	sk = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(sk <= 3.0f)) break;
		// float want = sk == 0 ? xEasy : sk == 1 ? xNormal : sk == 2 ? xHard : xNight;
		if (sk == 0.0f)
		{
			ternary = xEasy;
		}
		else
		{
			if (sk == 1.0f)
			{
				ternary_77508 = xNormal;
			}
			else
			{
				if (sk == 2.0f)
				{
					ternary_77509 = xHard;
				}
				else
				{
					ternary_77509 = xNight;
				}
				ternary_77508 = ternary_77509;
			}
			ternary = ternary_77508;
		}
		want = ternary;
		// VR_AT_SetSkill(sk);
		qc::VR_AT_SetSkill(sk);
		// float got = VR_AT5_PlanSize(xWave);
		got = qc::VR_AT5_PlanSize(xWave);
		// VR_AT_Check(got == want, sprintf("%s at skill %g plans %g foes (want %g)", xWhat, sk, got, want));
		t0 = got == want;
		QBUILTIN(qb::sprintf, QSTR(74329, "%s at skill %g plans %g foes (want %g)"), xWhat, sk, got, want);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// dprint(sprintf("arena: t5 %s skill %g -> %g foes\n", xWhat, sk, got));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74330, "arena: t5 %s skill %g -> %g foes\n"), xWhat, sk, got));
		// }
		sk = sk + 1.0f;
	}
	// VR_AT_SetSkill(1);
	qc::VR_AT_SetSkill(1.0f);
	// }
}

// vr_arena_test.qc:848
void VR_AT5_Caps (float xKnob, float xEasy, float xNormal, float xHard, float xNight)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_Caps, 2);
	float sk, want, ternary, ternary_77507, ternary_77508, got, t0;
	// cvar_set("vr_arena_max_alive", ftos(xKnob));
	QBUILTIN(qb::ftos, xKnob);
	QBUILTIN(qb::cvar_set, QSTR(51575, "vr_arena_max_alive"), F(OFS_RETURN));
	// for(sk = 0; sk <= 3; sk++)
	sk = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(sk <= 3.0f)) break;
		// float want = sk == 0 ? xEasy : sk == 1 ? xNormal : sk == 2 ? xHard : xNight;
		if (sk == 0.0f)
		{
			ternary = xEasy;
		}
		else
		{
			if (sk == 1.0f)
			{
				ternary_77507 = xNormal;
			}
			else
			{
				if (sk == 2.0f)
				{
					ternary_77508 = xHard;
				}
				else
				{
					ternary_77508 = xNight;
				}
				ternary_77507 = ternary_77508;
			}
			ternary = ternary_77507;
		}
		want = ternary;
		// VR_AT_SetSkill(sk);
		qc::VR_AT_SetSkill(sk);
		// float got = VR_ARENA_FieldCap();
		got = qc::VR_ARENA_FieldCap();
		// VR_AT_Check(got == want && got >= 1 && got <= AR_FIELD_MAX,
		t0 = (got == want) && (got >= 1.0f);
		t0 = t0 && (got <= 16.0f);
		// sprintf("vr_arena_max_alive %g at skill %g is the field's cap %g (got %g)", xKnob, sk, want, got));
		QBUILTIN(qb::sprintf, QSTR(74331, "vr_arena_max_alive %g at skill %g is the field's cap %g (got..."), xKnob, sk, want, got);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// dprint(sprintf("arena: t5 cap of knob %g at skill %g -> %g up at once\n", xKnob, sk, got));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74332, "arena: t5 cap of knob %g at skill %g -> %g up at once\n"), xKnob, sk, got));
		// }
		sk = sk + 1.0f;
	}
	// cvar_set("vr_arena_max_alive", "8");
	QBUILTIN(qb::cvar_set, QSTR(51575, "vr_arena_max_alive"), QSTR(56223, "8"));
	// VR_AT_SetSkill(1);
	qc::VR_AT_SetSkill(1.0f);
	// }
}

// vr_arena_test.qc:868
void VR_AT5_Gate (float xGate, float xEasy, float xNormal, float xHard, float xNight, int xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_Gate, 1);
	float sk, want, ternary, ternary_77508, ternary_77509, got, t0;
	// for(sk = 0; sk <= 3; sk++)
	sk = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(sk <= 3.0f)) break;
		// float want = sk == 0 ? xEasy : sk == 1 ? xNormal : sk == 2 ? xHard : xNight;
		if (sk == 0.0f)
		{
			ternary = xEasy;
		}
		else
		{
			if (sk == 1.0f)
			{
				ternary_77508 = xNormal;
			}
			else
			{
				if (sk == 2.0f)
				{
					ternary_77509 = xHard;
				}
				else
				{
					ternary_77509 = xNight;
				}
				ternary_77508 = ternary_77509;
			}
			ternary = ternary_77508;
		}
		want = ternary;
		// VR_AT_SetSkill(sk);
		qc::VR_AT_SetSkill(sk);
		// float got = VR_ARENA_WaveAdj(xGate);
		got = qc::VR_ARENA_WaveAdj(xGate);
		// VR_AT_Check(got == want && got >= 2, sprintf("%s arrives at wave %g at skill %g (got %g)", xWhat, want, sk, got));
		t0 = (got == want) && (got >= 2.0f);
		QBUILTIN(qb::sprintf, QSTR(74333, "%s arrives at wave %g at skill %g (got %g)"), xWhat, want, sk, got);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// dprint(sprintf("arena: t5 %s at skill %g -> wave %g\n", xWhat, sk, got));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74334, "arena: t5 %s at skill %g -> wave %g\n"), xWhat, sk, got));
		// }
		sk = sk + 1.0f;
	}
	// VR_AT_SetSkill(1);
	qc::VR_AT_SetSkill(1.0f);
	// }
}

// vr_arena_test.qc:883
float VR_AT5_Unarmed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_Unarmed, 2);
	float n, i, t0;
	bool t1;
	// float n = 0;
	n = 0.0f;
	// for(i = 0; i < ar_plan_n; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < G->ar_plan_n)) break;
		// if(VR_AT_IsHumanoid(ar_plan_kind[i]) && ar_plan_gun[i] == AR_FIST) { n = n + 1; }
		t0 = qc::VR_AT_IsHumanoid((qc::ArrayGet_ar_plan_kind(i), F(OFS_RETURN)));
		t1 = t0 != 0.0f;
		if (t1)
		{
			qc::ArrayGet_ar_plan_gun(i);
			t1 = F(OFS_RETURN) == G->MGH_HORDE_SQUAD_CAT_ERROR_;
		}
		if (t0 && t1)
		{
			n = n + 1.0f;
		}
		// }
		i = i + 1.0f;
	}
	// return n;
	return n;
}

// vr_arena_test.qc:896
void VR_AT5_Early ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_Early, 2);
	float e, ew, n, nw, h, m, mw;
	bool t0, t1;
	// VR_AT_SetSkill(0); float e = VR_ARENA_EarlyUnarmed(); float ew = VR_ARENA_WaveAdj(4);
	qc::VR_AT_SetSkill(0.0f);
	e = qc::VR_ARENA_EarlyUnarmed();
	ew = qc::VR_ARENA_WaveAdj(4.0f);
	// VR_AT_SetSkill(1); float n = VR_ARENA_EarlyUnarmed(); float nw = VR_ARENA_WaveAdj(4);
	qc::VR_AT_SetSkill(1.0f);
	n = qc::VR_ARENA_EarlyUnarmed();
	nw = qc::VR_ARENA_WaveAdj(4.0f);
	// VR_AT_SetSkill(2); float h = VR_ARENA_EarlyUnarmed();
	qc::VR_AT_SetSkill(2.0f);
	h = qc::VR_ARENA_EarlyUnarmed();
	// VR_AT_SetSkill(3); float m = VR_ARENA_EarlyUnarmed(); float mw = VR_ARENA_WaveAdj(4);
	qc::VR_AT_SetSkill(3.0f);
	m = qc::VR_ARENA_EarlyUnarmed();
	mw = qc::VR_ARENA_WaveAdj(4.0f);
	// VR_AT_Check(e > n && n > h && h > m, "more of the first waves' humanoids come unarmed at Easy, fewer at Nightmare");
	t0 = (e > n) && (n > h);
	qc::VR_AT_Check(float(t0 && float(h > m)), QSTR(74335, "more of the first waves' humanoids come unarmed at Easy, few..."));
	// VR_AT_Check(m > 0 && e <= 0.5, "the unarmed share stays a share");
	qc::VR_AT_Check(float(float(m > 0.0f) && float(e <= 0.5f)), QSTR(74336, "the unarmed share stays a share"));
	// VR_AT_Check(ew == 7 && nw == 4 && mw == 2, "and its window reaches wave 7 at Easy, wave 4 at Normal, wave 2 at Nightmare");
	t0 = (ew == 7.0f) && (nw == 4.0f);
	t1 = mw == 2.0f;
	qc::VR_AT_Check(float(t0 && t1), QSTR(74337, "and its window reaches wave 7 at Easy, wave 4 at Normal, wav..."));
	// VR_ARENA_Plan(3); VR_AT_Check(VR_AT5_Unarmed() == 0, "no unarmed grunt at wave 3 at Nightmare");
	qc::VR_ARENA_Plan(3.0f);
	qc::VR_AT_Check(float(qc::VR_AT5_Unarmed() == 0.0f), QSTR(74338, "no unarmed grunt at wave 3 at Nightmare"));
	// VR_ARENA_Plan(4); VR_AT_Check(VR_AT5_Unarmed() == 0, "no unarmed grunt at wave 4 at Nightmare");
	qc::VR_ARENA_Plan(4.0f);
	qc::VR_AT_Check(float(qc::VR_AT5_Unarmed() == 0.0f), QSTR(74339, "no unarmed grunt at wave 4 at Nightmare"));
	// cvar_set("vr_arena_skill_impact", "0");
	QBUILTIN(qb::cvar_set, QSTR(51586, "vr_arena_skill_impact"), QSTR(53525, "0"));
	// VR_AT_SetSkill(3);
	qc::VR_AT_SetSkill(3.0f);
	// VR_AT_Check(VR_ARENA_EarlyUnarmed() == 0.20 && VR_ARENA_WaveAdj(4) == 4, "vr_arena_skill_impact 0 leaves the early waves as the knobs set them");
	t0 = qc::VR_ARENA_EarlyUnarmed() == 0.200000003f;
	if (t0)
	{
		t1 = qc::VR_ARENA_WaveAdj(4.0f) == 4.0f;
	}
	qc::VR_AT_Check(float(t0 && t1), QSTR(74340, "vr_arena_skill_impact 0 leaves the early waves as the knobs ..."));
	// cvar_set("vr_arena_skill_impact", "1");
	QBUILTIN(qb::cvar_set, QSTR(51586, "vr_arena_skill_impact"), QSTR(54853, "1"));
	// dprint(sprintf("arena: t5 unarmed share %g %g %g %g (Easy Normal Hard Nightmare), window wave %g / %g / %g\n", e, n, h, m, ew, nw, mw));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74341, "arena: t5 unarmed share %g %g %g %g (Easy Normal Hard Nightm..."), e, n, h, m, ew, nw, mw));
	// VR_AT_SetSkill(1);
	qc::VR_AT_SetSkill(1.0f);
	// }
}

// vr_arena_test.qc:922
void VR_AT5_Bestiary ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_Bestiary, 2);
	float t1 = F(87717); // (read before written on a path: the VM's slot)
	bool t0;
	// VR_AT_SetSkill(1);
	qc::VR_AT_SetSkill(1.0f);
	// VR_AT_Check(VR_ARENA_ClassicKind(5, 1) == AR_SP_ZOMBIE && VR_ARENA_ClassicKind(6, 1) == AR_SP_DOG, "a dog from wave 6 at Normal");
	F(OFS_RETURN) = qc::VR_ARENA_ClassicKind(5.0f, 1.0f);
	t0 = F(OFS_RETURN) == G->VR_ATT_DAGGER_;
	if (t0)
	{
		F(OFS_RETURN) = qc::VR_ARENA_ClassicKind(6.0f, 1.0f);
		t1 = F(OFS_RETURN) == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	qc::VR_AT_Check(float(t0 && t1), QSTR(74342, "a dog from wave 6 at Normal"));
	// VR_AT_Check(VR_ARENA_ClassicKind(3, 2) == AR_SP_ZOMBIE && VR_ARENA_ClassicKind(4, 2) == AR_SP_KNIGHT, "a knight from wave 4 at Normal");
	F(OFS_RETURN) = qc::VR_ARENA_ClassicKind(3.0f, 2.0f);
	t0 = F(OFS_RETURN) == G->VR_ATT_DAGGER_;
	if (t0)
	{
		F(OFS_RETURN) = qc::VR_ARENA_ClassicKind(4.0f, 2.0f);
		t1 = F(OFS_RETURN) == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	qc::VR_AT_Check(float(t0 && t1), QSTR(74343, "a knight from wave 4 at Normal"));
	// VR_AT_Check(VR_ARENA_ClassicKind(7, 2) == AR_SP_KNIGHT && VR_ARENA_ClassicKind(8, 2) == AR_SP_OGRE, "an ogre from wave 8 at Normal");
	F(OFS_RETURN) = qc::VR_ARENA_ClassicKind(7.0f, 2.0f);
	t0 = F(OFS_RETURN) == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	if (t0)
	{
		F(OFS_RETURN) = qc::VR_ARENA_ClassicKind(8.0f, 2.0f);
		t1 = F(OFS_RETURN) == G->AID_LAVA_NAILS_;
	}
	qc::VR_AT_Check(float(t0 && t1), QSTR(74344, "an ogre from wave 8 at Normal"));
	// VR_AT_Check(VR_ARENA_ClassicKind(11, 3) == AR_SP_KNIGHT && VR_ARENA_ClassicKind(12, 3) == AR_SP_FIEND, "a fiend from wave 12 at Normal");
	F(OFS_RETURN) = qc::VR_ARENA_ClassicKind(11.0f, 3.0f);
	t0 = F(OFS_RETURN) == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	if (t0)
	{
		F(OFS_RETURN) = qc::VR_ARENA_ClassicKind(12.0f, 3.0f);
		t1 = F(OFS_RETURN) == G->QVR_HS_RIGHT_HIP_HOLSTER_;
	}
	qc::VR_AT_Check(float(t0 && t1), QSTR(74345, "a fiend from wave 12 at Normal"));
	// VR_AT_Check(VR_ARENA_ClassicKind(15, 3) == AR_SP_FIEND && VR_ARENA_ClassicKind(16, 3) == AR_SP_HKNIGHT, "a death knight from wave 16 at Normal");
	F(OFS_RETURN) = qc::VR_ARENA_ClassicKind(15.0f, 3.0f);
	t0 = F(OFS_RETURN) == G->QVR_HS_RIGHT_HIP_HOLSTER_;
	if (t0)
	{
		F(OFS_RETURN) = qc::VR_ARENA_ClassicKind(16.0f, 3.0f);
		t1 = F(OFS_RETURN) == G->AID_PLASMA_;
	}
	qc::VR_AT_Check(float(t0 && t1), QSTR(74346, "a death knight from wave 16 at Normal"));
	// VR_AT_Check(VR_ARENA_BossKind(9) == AR_SP_ENFORCER && VR_ARENA_BossKind(10) == AR_SP_OGRE, "an ogre boss from wave 10 at Normal");
	F(OFS_RETURN) = qc::VR_ARENA_BossKind(9.0f);
	t0 = F(OFS_RETURN) == G->TRUE_;
	if (t0)
	{
		F(OFS_RETURN) = qc::VR_ARENA_BossKind(10.0f);
		t1 = F(OFS_RETURN) == G->AID_LAVA_NAILS_;
	}
	qc::VR_AT_Check(float(t0 && t1), QSTR(74347, "an ogre boss from wave 10 at Normal"));
	// VR_AT_Check(VR_ARENA_BossKind(15) == AR_SP_OGRE && VR_ARENA_BossKind(16) == AR_SP_HKNIGHT, "a death knight boss from wave 16 at Normal");
	F(OFS_RETURN) = qc::VR_ARENA_BossKind(15.0f);
	t0 = F(OFS_RETURN) == G->AID_LAVA_NAILS_;
	if (t0)
	{
		F(OFS_RETURN) = qc::VR_ARENA_BossKind(16.0f);
		t1 = F(OFS_RETURN) == G->AID_PLASMA_;
	}
	qc::VR_AT_Check(float(t0 && t1), QSTR(74348, "a death knight boss from wave 16 at Normal"));
	// VR_AT_SetSkill(3);
	qc::VR_AT_SetSkill(3.0f);
	// VR_AT_Check(VR_ARENA_ClassicKind(1, 1) == AR_SP_ZOMBIE && VR_ARENA_ClassicKind(2, 1) == AR_SP_DOG, "a dog from wave 2 at Nightmare");
	F(OFS_RETURN) = qc::VR_ARENA_ClassicKind(1.0f, 1.0f);
	t0 = F(OFS_RETURN) == G->VR_ATT_DAGGER_;
	if (t0)
	{
		F(OFS_RETURN) = qc::VR_ARENA_ClassicKind(2.0f, 1.0f);
		t1 = F(OFS_RETURN) == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	qc::VR_AT_Check(float(t0 && t1), QSTR(74349, "a dog from wave 2 at Nightmare"));
	// VR_AT_Check(VR_ARENA_ClassicKind(3, 2) == AR_SP_KNIGHT && VR_ARENA_ClassicKind(4, 2) == AR_SP_OGRE, "a knight from wave 2 and an ogre from wave 4 at Nightmare")
	F(OFS_RETURN) = qc::VR_ARENA_ClassicKind(3.0f, 2.0f);
	t0 = F(OFS_RETURN) == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	if (t0)
	{
		F(OFS_RETURN) = qc::VR_ARENA_ClassicKind(4.0f, 2.0f);
		t1 = F(OFS_RETURN) == G->AID_LAVA_NAILS_;
	}
	qc::VR_AT_Check(float(t0 && t1), QSTR(74350, "a knight from wave 2 and an ogre from wave 4 at Nightmare"));
	// VR_AT_Check(VR_ARENA_ClassicKind(7, 3) == AR_SP_KNIGHT && VR_ARENA_ClassicKind(8, 3) == AR_SP_FIEND, "a fiend from wave 8 at Nightmare");
	F(OFS_RETURN) = qc::VR_ARENA_ClassicKind(7.0f, 3.0f);
	t0 = F(OFS_RETURN) == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	if (t0)
	{
		F(OFS_RETURN) = qc::VR_ARENA_ClassicKind(8.0f, 3.0f);
		t1 = F(OFS_RETURN) == G->QVR_HS_RIGHT_HIP_HOLSTER_;
	}
	qc::VR_AT_Check(float(t0 && t1), QSTR(74351, "a fiend from wave 8 at Nightmare"));
	// VR_AT_Check(VR_ARENA_ClassicKind(11, 3) == AR_SP_FIEND && VR_ARENA_ClassicKind(12, 3) == AR_SP_HKNIGHT, "a death knight from wave 12 at Nightmare");
	F(OFS_RETURN) = qc::VR_ARENA_ClassicKind(11.0f, 3.0f);
	t0 = F(OFS_RETURN) == G->QVR_HS_RIGHT_HIP_HOLSTER_;
	if (t0)
	{
		F(OFS_RETURN) = qc::VR_ARENA_ClassicKind(12.0f, 3.0f);
		t1 = F(OFS_RETURN) == G->AID_PLASMA_;
	}
	qc::VR_AT_Check(float(t0 && t1), QSTR(74352, "a death knight from wave 12 at Nightmare"));
	// VR_AT_Check(VR_ARENA_BossKind(5) == AR_SP_ENFORCER && VR_ARENA_BossKind(6) == AR_SP_OGRE, "an ogre boss from wave 6 at Nightmare");
	F(OFS_RETURN) = qc::VR_ARENA_BossKind(5.0f);
	t0 = F(OFS_RETURN) == G->TRUE_;
	if (t0)
	{
		F(OFS_RETURN) = qc::VR_ARENA_BossKind(6.0f);
		t1 = F(OFS_RETURN) == G->AID_LAVA_NAILS_;
	}
	qc::VR_AT_Check(float(t0 && t1), QSTR(74353, "an ogre boss from wave 6 at Nightmare"));
	// VR_AT_Check(VR_ARENA_BossKind(11) == AR_SP_OGRE && VR_ARENA_BossKind(12) == AR_SP_HKNIGHT, "a death knight boss from wave 12 at Nightmare");
	F(OFS_RETURN) = qc::VR_ARENA_BossKind(11.0f);
	t0 = F(OFS_RETURN) == G->AID_LAVA_NAILS_;
	if (t0)
	{
		F(OFS_RETURN) = qc::VR_ARENA_BossKind(12.0f);
		t1 = F(OFS_RETURN) == G->AID_PLASMA_;
	}
	qc::VR_AT_Check(float(t0 && t1), QSTR(74354, "a death knight boss from wave 12 at Nightmare"));
	// VR_AT_SetSkill(0);
	qc::VR_AT_SetSkill(0.0f);
	// VR_AT_Check(VR_ARENA_ClassicKind(8, 1) == AR_SP_ZOMBIE && VR_ARENA_ClassicKind(9, 1) == AR_SP_DOG, "a dog not before wave 9 at Easy");
	F(OFS_RETURN) = qc::VR_ARENA_ClassicKind(8.0f, 1.0f);
	t0 = F(OFS_RETURN) == G->VR_ATT_DAGGER_;
	if (t0)
	{
		F(OFS_RETURN) = qc::VR_ARENA_ClassicKind(9.0f, 1.0f);
		t1 = F(OFS_RETURN) == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	qc::VR_AT_Check(float(t0 && t1), QSTR(74355, "a dog not before wave 9 at Easy"));
	// VR_AT_Check(VR_ARENA_ClassicKind(3, 2) == AR_SP_ZOMBIE && VR_ARENA_ClassicKind(7, 2) == AR_SP_KNIGHT, "a knight from wave 7 at Easy");
	F(OFS_RETURN) = qc::VR_ARENA_ClassicKind(3.0f, 2.0f);
	t0 = F(OFS_RETURN) == G->VR_ATT_DAGGER_;
	if (t0)
	{
		F(OFS_RETURN) = qc::VR_ARENA_ClassicKind(7.0f, 2.0f);
		t1 = F(OFS_RETURN) == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	qc::VR_AT_Check(float(t0 && t1), QSTR(74356, "a knight from wave 7 at Easy"));
	// VR_AT_Check(VR_ARENA_ClassicKind(10, 2) == AR_SP_KNIGHT && VR_ARENA_ClassicKind(11, 2) == AR_SP_OGRE, "an ogre not before wave 11 at Easy");
	F(OFS_RETURN) = qc::VR_ARENA_ClassicKind(10.0f, 2.0f);
	t0 = F(OFS_RETURN) == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	if (t0)
	{
		F(OFS_RETURN) = qc::VR_ARENA_ClassicKind(11.0f, 2.0f);
		t1 = F(OFS_RETURN) == G->AID_LAVA_NAILS_;
	}
	qc::VR_AT_Check(float(t0 && t1), QSTR(74357, "an ogre not before wave 11 at Easy"));
	// VR_AT_Check(VR_ARENA_ClassicKind(18, 3) == AR_SP_FIEND && VR_ARENA_ClassicKind(19, 3) == AR_SP_HKNIGHT, "a death knight not before wave 19 at Easy");
	F(OFS_RETURN) = qc::VR_ARENA_ClassicKind(18.0f, 3.0f);
	t0 = F(OFS_RETURN) == G->QVR_HS_RIGHT_HIP_HOLSTER_;
	if (t0)
	{
		F(OFS_RETURN) = qc::VR_ARENA_ClassicKind(19.0f, 3.0f);
		t1 = F(OFS_RETURN) == G->AID_PLASMA_;
	}
	qc::VR_AT_Check(float(t0 && t1), QSTR(74358, "a death knight not before wave 19 at Easy"));
	// VR_AT_Check(VR_ARENA_BossKind(12) == AR_SP_ENFORCER && VR_ARENA_BossKind(13) == AR_SP_OGRE, "an ogre boss not before wave 13 at Easy");
	F(OFS_RETURN) = qc::VR_ARENA_BossKind(12.0f);
	t0 = F(OFS_RETURN) == G->TRUE_;
	if (t0)
	{
		F(OFS_RETURN) = qc::VR_ARENA_BossKind(13.0f);
		t1 = F(OFS_RETURN) == G->AID_LAVA_NAILS_;
	}
	qc::VR_AT_Check(float(t0 && t1), QSTR(74359, "an ogre boss not before wave 13 at Easy"));
	// dprint("arena: t5 boss kinds: an ogre boss from wave 13 / 10 / 6 and a death knight boss from wave 19 / 16 / 12 (Easy Normal Nightmare)\n");
	QBUILTIN(qb::dprint, QSTR(74360, "arena: t5 boss kinds: an ogre boss from wave 13 / 10 / 6 and..."));
	// VR_AT_SetSkill(1);
	qc::VR_AT_SetSkill(1.0f);
	// }
}

// vr_arena_test.qc:954
void VR_AT5_ObeyGates (float xSkill)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_ObeyGates, 5);
	float t1 = F(87717); // (read before written on a path: the VM's slot)
	float w, seen2, seen3, first2, g2, g3, gd, go, gf, gh, t0;
	// float seen2 = 0;
	seen2 = 0.0f;
	// float seen3 = 0;
	seen3 = 0.0f;
	// float first2 = 0;
	first2 = 0.0f;
	// VR_AT_SetSkill(xSkill);
	qc::VR_AT_SetSkill(xSkill);
	// g2 = VR_ARENA_WaveAdj(AR_W_TIER2);
	g2 = qc::VR_ARENA_WaveAdj(G->MOVETYPE_BOUNCE_);
	// g3 = VR_ARENA_WaveAdj(AR_W_TIER3);
	g3 = qc::VR_ARENA_WaveAdj(G->QVR_PARTICLE_PRESET_BATTERYSMOKE_);
	// gd = VR_ARENA_WaveAdj(AR_W_DOG);
	gd = qc::VR_ARENA_WaveAdj(G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// go = VR_ARENA_WaveAdj(AR_W_OGRE);
	go = qc::VR_ARENA_WaveAdj(G->FL_CLIENT_);
	// gf = VR_ARENA_WaveAdj(AR_W_FIEND);
	gf = qc::VR_ARENA_WaveAdj(G->IID_EMPATHY_SHIELDS_);
	// gh = VR_ARENA_WaveAdj(AR_W_HKNIGHT);
	gh = qc::VR_ARENA_WaveAdj(G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	// for(w = 1; w <= 34; w++)
	w = 1.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(w <= 34.0f)) break;
		// VR_ARENA_Plan(w);
		qc::VR_ARENA_Plan(w);
		// VR_AT_Check(VR_AT_OffSchedule(w) == 0, sprintf("wave %g: no gun before the schedule's wave for it at skill %g", w, xSkill));
		t0 = qc::VR_AT_OffSchedule(w) == 0.0f;
		QBUILTIN(qb::sprintf, QSTR(74361, "wave %g: no gun before the schedule's wave for it at skill %..."), w, xSkill);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// g2 = VR_ARENA_GunEligible(3); // (the second rung's first gun, the super shotgun)
		g2 = qc::VR_ARENA_GunEligible(3.0f);
		// g3 = VR_ARENA_GunEligible(6); // (the third rung's first gun, the grenade launcher)
		g3 = qc::VR_ARENA_GunEligible(6.0f);
		// if(w < gd) { VR_AT_Check(VR_AT_CountKind(AR_SP_DOG) == 0, sprintf("no dog before wave %g at skill %g", gd, xSkill)); }
		if (w < gd)
		{
			t0 = qc::VR_AT_CountKind(G->QVR_HS_LEFT_SHOULDER_HOLSTER_) == 0.0f;
			QBUILTIN(qb::sprintf, QSTR(74362, "no dog before wave %g at skill %g"), gd, xSkill);
			qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		}
		// if(w < go) { VR_AT_Check(VR_AT_CountKind(AR_SP_OGRE) == 0, sprintf("no ogre before wave %g at skill %g", go, xSkill)); }
		if (w < go)
		{
			t0 = qc::VR_AT_CountKind(G->AID_LAVA_NAILS_) == 0.0f;
			QBUILTIN(qb::sprintf, QSTR(74363, "no ogre before wave %g at skill %g"), go, xSkill);
			qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		}
		// if(w < gf) { VR_AT_Check(VR_AT_CountKind(AR_SP_FIEND) == 0, sprintf("no fiend before wave %g at skill %g", gf, xSkill)); }
		if (w < gf)
		{
			t0 = qc::VR_AT_CountKind(G->QVR_HS_RIGHT_HIP_HOLSTER_) == 0.0f;
			QBUILTIN(qb::sprintf, QSTR(74364, "no fiend before wave %g at skill %g"), gf, xSkill);
			qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		}
		// if(w < gh) { VR_AT_Check(VR_AT_CountKind(AR_SP_HKNIGHT) == 0, sprintf("no death knight before wave %g at skill %g", gh, xSkill)); }
		if (w < gh)
		{
			t0 = qc::VR_AT_CountKind(G->AID_PLASMA_) == 0.0f;
			QBUILTIN(qb::sprintf, QSTR(74365, "no death knight before wave %g at skill %g"), gh, xSkill);
			qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		}
		// if(w >= g2 && VR_AT_HumanoidMaxTier() >= 2)
		t0 = w >= g2;
		if (QI(t0))
		{
			t1 = qc::VR_AT_HumanoidMaxTier() >= 2.0f;
		}
		if (t0 && t1)
		{
			// seen2 = 1;
			seen2 = 1.0f;
			// if(!first2) { first2 = w; }
			if (!QI(first2))
			{
				first2 = w;
			}
			// if(w >= g3 && VR_AT_HumanoidMaxTier() >= 3) { seen3 = 1; }
		}
		t0 = w >= g3;
		if (QI(t0))
		{
			t1 = qc::VR_AT_HumanoidMaxTier() >= 3.0f;
		}
		if (t0 && t1)
		{
			seen3 = 1.0f;
		}
		// }
		w = w + 1.0f;
	}
	// VR_AT_Check(seen2 && first2 >= g2 && first2 <= g2 + 6, sprintf("the second rung arrives at wave %g (its gate %g) at skill %g", first2, g2, xSkill));
	t0 = (seen2 && (first2 >= g2)) && first2 <= (g2 + 6.0f);
	QBUILTIN(qb::sprintf, QSTR(74366, "the second rung arrives at wave %g (its gate %g) at skill %g"), first2, g2, xSkill);
	qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	// VR_AT_Check(seen3, sprintf("the third rung arrives too at skill %g", xSkill));
	QBUILTIN(qb::sprintf, QSTR(74367, "the third rung arrives too at skill %g"), xSkill);
	qc::VR_AT_Check(seen3, QI(F(OFS_RETURN)));
	// dprint(sprintf("arena: t5 gates at skill %g: second rung %g, third rung %g, dog %g, ogre %g, fiend %g, death knight %g\n", xSkill, g2, g3, gd, go, gf, gh));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74368, "arena: t5 gates at skill %g: second rung %g, third rung %g, ..."), xSkill, g2, g3, gd, go, gf, gh));
	// VR_AT_SetSkill(1);
	qc::VR_AT_SetSkill(1.0f);
	// }
}

// vr_arena_test.qc:1000
float VR_AT5_PlanBosses (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_PlanBosses, 3);
	float n, i;
	bool t0;
	// float n = 0;
	n = 0.0f;
	// VR_ARENA_Plan(xWave);
	qc::VR_ARENA_Plan(xWave);
	// for(i = 0; i < ar_plan_n; i++) { if(ar_plan_boss[i]) { n = n + 1; } }
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < G->ar_plan_n)) break;
		t0 = (qc::ArrayGet_ar_plan_boss(i), F(OFS_RETURN)) != 0.0f;
		if (t0)
		{
			n = n + 1.0f;
		}
		i = i + 1.0f;
	}
	// return n;
	return n;
}

// vr_arena_test.qc:1010
void VR_AT5_BossPlan (float xWave, float xSkill, float xWant, int xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_BossPlan, 2);
	float got, sz, t0;
	// VR_AT_SetSkill(xSkill);
	qc::VR_AT_SetSkill(xSkill);
	// float got = VR_AT5_PlanBosses(xWave);
	got = qc::VR_AT5_PlanBosses(xWave);
	// float sz  = VR_AT5_PlanSize(xWave);
	sz = qc::VR_AT5_PlanSize(xWave);
	// VR_AT_Check(got == xWant, sprintf("%s: wave %g at skill %g plans %g bosses (want %g)", xWhat, xWave, xSkill, got, xWant));
	t0 = got == xWant;
	QBUILTIN(qb::sprintf, QSTR(74369, "%s: wave %g at skill %g plans %g bosses (want %g)"), xWhat, xWave, xSkill, got, xWant);
	qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	// VR_AT_Check(sz >= 1 && sz <= AR_PLAN_MAX, sprintf("%s: its plan of %g foes stays under the cap", xWhat, sz));
	t0 = (sz >= 1.0f) && (sz <= 40.0f);
	QBUILTIN(qb::sprintf, QSTR(74370, "%s: its plan of %g foes stays under the cap"), xWhat, sz);
	qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	// dprint(sprintf("arena: t5 %s: wave %g at skill %g -> %g foes, %g of them bosses\n", xWhat, xWave, xSkill, sz, got));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74371, "arena: t5 %s: wave %g at skill %g -> %g foes, %g of them bos..."), xWhat, xWave, xSkill, sz, got));
	// VR_AT_SetSkill(1);
	qc::VR_AT_SetSkill(1.0f);
	// }
}

// vr_arena_test.qc:1022
void VR_AT5_Bosses ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_Bosses, 1);
	float sk, wantEvery, wantTwice, ternary, ternary_77503, want1, want2, ternary_77506, ternary_77507, ternary_77508, ternary_77509, ternary_77510, ternary_77511, t0, t1;
	// for(sk = 0; sk <= 3; sk++)
	sk = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(sk <= 3.0f)) break;
		// VR_AT_SetSkill(sk);
		qc::VR_AT_SetSkill(sk);
		// wantEvery = sk < 1 ? 6 : 5;
		if (sk < 1.0f)
		{
			ternary = 6.0f;
		}
		else
		{
			ternary = 5.0f;
		}
		wantEvery = ternary;
		// wantTwice = sk >= 3 ? 1 : 0;
		if (sk >= 3.0f)
		{
			ternary_77503 = 1.0f;
		}
		else
		{
			ternary_77503 = 0.0f;
		}
		wantTwice = ternary_77503;
		// VR_AT_Check(VR_ARENA_BossEvery() == wantEvery, sprintf("a boss every %g waves at skill %g", wantEvery, sk));
		t0 = qc::VR_ARENA_BossEvery() == wantEvery;
		QBUILTIN(qb::sprintf, QSTR(74372, "a boss every %g waves at skill %g"), wantEvery, sk);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT_Check(VR_ARENA_BossTwice() == wantTwice, sprintf("%g big ones on a boss wave at skill %g", 1 + wantTwice, sk));
		t0 = qc::VR_ARENA_BossTwice() == wantTwice;
		QBUILTIN(qb::sprintf, QSTR(74373, "%g big ones on a boss wave at skill %g"), 1.0f + wantTwice, sk);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// dprint(sprintf("arena: t5 boss gap at skill %g -> every %g waves, %g big ones\n", sk, VR_ARENA_BossEvery(), 1 + VR_ARENA_BossTwice()));
		t0 = qc::VR_ARENA_BossEvery();
		t1 = 1.0f + qc::VR_ARENA_BossTwice();
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74374, "arena: t5 boss gap at skill %g -> every %g waves, %g big one..."), sk, t0, t1));
		// }
		sk = sk + 1.0f;
	}
	// VR_AT_SetSkill(0);
	qc::VR_AT_SetSkill(0.0f);
	// VR_AT_Check(!VR_ARENA_IsBossWave(5),  "no boss wave on wave 5 at Easy");
	qc::VR_AT_Check(float(!qc::VR_ARENA_IsBossWave(5.0f)), QSTR(74375, "no boss wave on wave 5 at Easy"));
	// VR_AT_Check(VR_ARENA_IsBossWave(6),   "the boss wave comes on wave 6 at Easy");
	qc::VR_AT_Check(qc::VR_ARENA_IsBossWave(6.0f), QSTR(74376, "the boss wave comes on wave 6 at Easy"));
	// VR_AT_Check(VR_ARENA_IsBossWave(12),  "and on wave 12 (a boss every 6 there)");
	qc::VR_AT_Check(qc::VR_ARENA_IsBossWave(12.0f), QSTR(74377, "and on wave 12 (a boss every 6 there)"));
	// VR_AT_SetSkill(1);
	qc::VR_AT_SetSkill(1.0f);
	// VR_AT_Check(VR_ARENA_IsBossWave(5) && !VR_ARENA_IsBossWave(6), "at Normal wave 5 as the knob says");
	t0 = qc::VR_ARENA_IsBossWave(5.0f);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = !qc::VR_ARENA_IsBossWave(6.0f);
	}
	qc::VR_AT_Check(float(t0 && t1), QSTR(74378, "at Normal wave 5 as the knob says"));
	// VR_AT_SetSkill(3);
	qc::VR_AT_SetSkill(3.0f);
	// VR_AT_Check(VR_ARENA_IsBossWave(5),   "and at Nightmare");
	qc::VR_AT_Check(qc::VR_ARENA_IsBossWave(5.0f), QSTR(74379, "and at Nightmare"));
	// cvar_set("vr_arena_skill_impact", "0");
	QBUILTIN(qb::cvar_set, QSTR(51586, "vr_arena_skill_impact"), QSTR(53525, "0"));
	// for(sk = 0; sk <= 3; sk++)
	sk = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(sk <= 3.0f)) break;
		// VR_AT_SetSkill(sk);
		qc::VR_AT_SetSkill(sk);
		// VR_AT_Check(VR_ARENA_BossEvery() == 5,  "at impact 0 the gap is vr_arena_boss_every at every skill");
		qc::VR_AT_Check(float(qc::VR_ARENA_BossEvery() == 5.0f), QSTR(74380, "at impact 0 the gap is vr_arena_boss_every at every skill"));
		// VR_AT_Check(!VR_ARENA_BossTwice(),      "at impact 0 a boss wave brings the one it always had");
		qc::VR_AT_Check(float(!qc::VR_ARENA_BossTwice()), QSTR(74381, "at impact 0 a boss wave brings the one it always had"));
		// }
		sk = sk + 1.0f;
	}
	// cvar_set("vr_arena_skill_impact", "1");
	QBUILTIN(qb::cvar_set, QSTR(51586, "vr_arena_skill_impact"), QSTR(54853, "1"));
	// cvar_set("vr_arena_boss_every", "0");
	QBUILTIN(qb::cvar_set, QSTR(51561, "vr_arena_boss_every"), QSTR(53525, "0"));
	// for(sk = 0; sk <= 3; sk++)
	sk = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(sk <= 3.0f)) break;
		// VR_AT_SetSkill(sk);
		qc::VR_AT_SetSkill(sk);
		// VR_AT_Check(VR_ARENA_BossEvery() == 0 && !VR_ARENA_IsBossWave(5) && !VR_ARENA_IsBossWave(6),
		t0 = qc::VR_ARENA_BossEvery() == 0.0f;
		if (QI(t0))
		{
			t1 = !qc::VR_ARENA_IsBossWave(5.0f);
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = !qc::VR_ARENA_IsBossWave(6.0f);
		}
		// "vr_arena_boss_every 0 means no boss waves at any skill");
		qc::VR_AT_Check(float(t0 && t1), QSTR(74382, "vr_arena_boss_every 0 means no boss waves at any skill"));
		// }
		sk = sk + 1.0f;
	}
	// cvar_set("vr_arena_boss_every", "5");
	QBUILTIN(qb::cvar_set, QSTR(51561, "vr_arena_boss_every"), QSTR(60847, "5"));
	// VR_AT_SetSkill(1);
	qc::VR_AT_SetSkill(1.0f);
	// VR_AT5_BossPlan(5,  0, 0, "Easy holds its boss wave back");
	qc::VR_AT5_BossPlan(5.0f, 0.0f, 0.0f, QSTR(74383, "Easy holds its boss wave back"));
	// VR_AT5_BossPlan(6,  0, 1, "Easy's boss wave, a wave later");
	qc::VR_AT5_BossPlan(6.0f, 0.0f, 1.0f, QSTR(74384, "Easy's boss wave, a wave later"));
	// VR_AT5_BossPlan(12, 0, 1, "Easy's next one");
	qc::VR_AT5_BossPlan(12.0f, 0.0f, 1.0f, QSTR(74385, "Easy's next one"));
	// VR_AT5_BossPlan(5,  1, 1, "Normal's boss wave");
	qc::VR_AT5_BossPlan(5.0f, 1.0f, 1.0f, QSTR(74386, "Normal's boss wave"));
	// VR_AT5_BossPlan(10, 1, 1, "and the next, still the one it had");
	qc::VR_AT5_BossPlan(10.0f, 1.0f, 1.0f, QSTR(74387, "and the next, still the one it had"));
	// VR_AT5_BossPlan(5,  2, 1, "Hard's");
	qc::VR_AT5_BossPlan(5.0f, 2.0f, 1.0f, QSTR(74388, "Hard's"));
	// VR_AT5_BossPlan(5,  3, 2, "Nightmare brings two at once");
	qc::VR_AT5_BossPlan(5.0f, 3.0f, 2.0f, QSTR(74389, "Nightmare brings two at once"));
	// VR_AT5_BossPlan(10, 3, 2, "two on every boss wave there");
	qc::VR_AT5_BossPlan(10.0f, 3.0f, 2.0f, QSTR(74390, "two on every boss wave there"));
	// VR_AT5_BossPlan(15, 3, 2, "two even where its boss is a death knight");
	qc::VR_AT5_BossPlan(15.0f, 3.0f, 2.0f, QSTR(74391, "two even where its boss is a death knight"));
	// VR_AT_SetSkill(3);
	qc::VR_AT_SetSkill(3.0f);
	// VR_ARENA_Plan(10);
	qc::VR_ARENA_Plan(10.0f);
	// VR_AT_Check(ar_plan_boss[0] == 1 && ar_plan_boss[1] == 2, "its second big one is the flagged half one");
	qc::VR_AT_Check(float(float(G->ar_plan_boss[0] == 1.0f) && float(G->ar_plan_boss[1] == 2.0f)), QSTR(74392, "its second big one is the flagged half one"));
	// VR_AT_Check(ar_plan_kind[0] == AR_SP_OGRE && ar_plan_kind[1] == AR_SP_OGRE, "the same ogre twice");
	qc::VR_AT_Check(float(float(G->ar_plan_kind[0] == G->AID_LAVA_NAILS_) && float(G->ar_plan_kind[1] == G->AID_LAVA_NAILS_)), QSTR(74393, "the same ogre twice"));
	// VR_ARENA_Plan(15);
	qc::VR_ARENA_Plan(15.0f);
	// VR_AT_Check(ar_plan_kind[0] == AR_SP_HKNIGHT && ar_plan_kind[1] == AR_SP_HKNIGHT, "the same death knight twice where its boss is one");
	t1 = G->ar_plan_kind[1] == G->AID_PLASMA_;
	qc::VR_AT_Check(float(float(G->ar_plan_kind[0] == G->AID_PLASMA_) && t1), QSTR(74394, "the same death knight twice where its boss is one"));
	// ar_plan_kind[0], ar_plan_boss[0], ar_plan_kind[1], ar_plan_boss[1]));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74395, "arena: t5 a Nightmare boss wave plans kind %g (boss %g) and ..."), G->ar_plan_kind[0], G->ar_plan_boss[0], G->ar_plan_kind[1], G->ar_plan_boss[1]));
	// VR_AT_SetSkill(1);
	qc::VR_AT_SetSkill(1.0f);
	// for(sk = 0; sk <= 3; sk++)
	sk = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(sk <= 3.0f)) break;
		// VR_AT_SetSkill(sk);
		qc::VR_AT_SetSkill(sk);
		// want1 = sk < 1 ? 76 : sk < 2 ? 101 : sk < 3 ? 126 : 151;
		if (sk < 1.0f)
		{
			ternary_77506 = 76.0f;
		}
		else
		{
			if (sk < 2.0f)
			{
				ternary_77507 = 101.0f;
			}
			else
			{
				if (sk < 3.0f)
				{
					ternary_77508 = 126.0f;
				}
				else
				{
					ternary_77508 = 151.0f;
				}
				ternary_77507 = ternary_77508;
			}
			ternary_77506 = ternary_77507;
		}
		want1 = ternary_77506;
		// want2 = sk < 1 ? 38 : sk < 2 ? 51 : sk < 3 ? 63 : 76;
		if (sk < 1.0f)
		{
			ternary_77509 = 38.0f;
		}
		else
		{
			if (sk < 2.0f)
			{
				ternary_77510 = 51.0f;
			}
			else
			{
				if (sk < 3.0f)
				{
					ternary_77511 = 63.0f;
				}
				else
				{
					ternary_77511 = 76.0f;
				}
				ternary_77510 = ternary_77511;
			}
			ternary_77509 = ternary_77510;
		}
		want2 = ternary_77509;
		// VR_AT_Check(VR_ARENA_BossHealth(80, 1) == want1, sprintf("a boss's bulk at skill %g is %g", sk, want1));
		t0 = qc::VR_ARENA_BossHealth(80.0f, 1.0f) == want1;
		QBUILTIN(qb::sprintf, QSTR(74396, "a boss's bulk at skill %g is %g"), sk, want1);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT_Check(VR_ARENA_BossHealth(80, 2) == want2, sprintf("and its second half that (%g) at skill %g", want2, sk));
		t0 = qc::VR_ARENA_BossHealth(80.0f, 2.0f) == want2;
		QBUILTIN(qb::sprintf, QSTR(74397, "and its second half that (%g) at skill %g"), want2, sk);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// dprint(sprintf("arena: t5 boss bulk at skill %g -> %g and %g\n", sk, VR_ARENA_BossHealth(80, 1), VR_ARENA_BossHealth(80, 2)));
		F(OFS_RETURN) = qc::VR_ARENA_BossHealth(80.0f, 1.0f);
		t0 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VR_ARENA_BossHealth(80.0f, 2.0f);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74398, "arena: t5 boss bulk at skill %g -> %g and %g\n"), sk, t0, F(OFS_RETURN)));
		// }
		sk = sk + 1.0f;
	}
	// cvar_set("vr_arena_skill_impact", "0");
	QBUILTIN(qb::cvar_set, QSTR(51586, "vr_arena_skill_impact"), QSTR(53525, "0"));
	// for(sk = 0; sk <= 3; sk++)
	sk = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(sk <= 3.0f)) break;
		// VR_AT_SetSkill(sk);
		qc::VR_AT_SetSkill(sk);
		// VR_AT_Check(VR_ARENA_BossHealth(80, 1) == 101 && VR_ARENA_BossHealth(80, 2) == 51,
		t0 = qc::VR_ARENA_BossHealth(80.0f, 1.0f) == 101.0f;
		if (QI(t0))
		{
			t1 = qc::VR_ARENA_BossHealth(80.0f, 2.0f) == 51.0f;
		}
		// "at impact 0 a boss is vr_arena_boss_health's own bulk at every skill");
		qc::VR_AT_Check(float(t0 && t1), QSTR(74399, "at impact 0 a boss is vr_arena_boss_health's own bulk at eve..."));
		// }
		sk = sk + 1.0f;
	}
	// cvar_set("vr_arena_skill_impact", "1");
	QBUILTIN(qb::cvar_set, QSTR(51586, "vr_arena_skill_impact"), QSTR(54853, "1"));
	// VR_AT_SetSkill(3);
	qc::VR_AT_SetSkill(3.0f);
	// cvar_set("vr_arena_boss_health", "2");
	QBUILTIN(qb::cvar_set, QSTR(51562, "vr_arena_boss_health"), QSTR(54925, "2"));
	// VR_AT_Check(VR_ARENA_BossHealth(80, 1) == 241, "vr_arena_boss_health 2 times Nightmare's 1.5");
	qc::VR_AT_Check(float(qc::VR_ARENA_BossHealth(80.0f, 1.0f) == 241.0f), QSTR(74400, "vr_arena_boss_health 2 times Nightmare's 1.5"));
	// VR_AT_Check(VR_ARENA_BossHealth(80, 2) == 121, "and its second one half that");
	qc::VR_AT_Check(float(qc::VR_ARENA_BossHealth(80.0f, 2.0f) == 121.0f), QSTR(74401, "and its second one half that"));
	// cvar_set("vr_arena_boss_health", "1.25");
	QBUILTIN(qb::cvar_set, QSTR(51562, "vr_arena_boss_health"), QSTR(74190, "1.25"));
	// cvar_set("vr_arena_skill_impact", "4");
	QBUILTIN(qb::cvar_set, QSTR(51586, "vr_arena_skill_impact"), QSTR(54990, "4"));
	// VR_AT_SetSkill(0);
	qc::VR_AT_SetSkill(0.0f);
	// VR_AT_Check(VR_ARENA_BossHealth(80, 1) == 1 && VR_ARENA_BossHealth(80, 2) == 1, "a boss is never left with no bulk");
	t0 = qc::VR_ARENA_BossHealth(80.0f, 1.0f) == 1.0f;
	if (QI(t0))
	{
		t1 = qc::VR_ARENA_BossHealth(80.0f, 2.0f) == 1.0f;
	}
	qc::VR_AT_Check(float(t0 && t1), QSTR(74402, "a boss is never left with no bulk"));
	// cvar_set("vr_arena_skill_impact", "1");
	QBUILTIN(qb::cvar_set, QSTR(51586, "vr_arena_skill_impact"), QSTR(54853, "1"));
	// VR_AT_SetSkill(1);
	qc::VR_AT_SetSkill(1.0f);
	// }
}

// vr_arena_test.qc:1129
float VR_AT5_ArmourGap ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_ArmourGap, 2);
	float first, w, t0;
	// float first = 0;
	first = 0.0f;
	// for(w = 1; w <= 24; w++)
	w = 1.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(w <= 24.0f)) break;
		// if(!VR_ARENA_ArmourKind(w)) { continue; }
		t0 = qc::VR_ARENA_ArmourKind(w);
		if (!QI(t0))
		{
			// if(!first) { first = w; continue; }
		}
		else if (!QI(first))
		{
			first = w;
			// return w - first;
		}
		else
		{
			return w - first;
			// }
		}
		w = w + 1.0f;
	}
	// return 0;
	return 0.0f;
}

// vr_arena_test.qc:1143
float VR_AT5_OfferDupes (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_OfferDupes, 3);
	float dup, i, j, t0;
	// float dup = 0;
	dup = 0.0f;
	// VR_ARK_Choose(xWave);
	qc::VR_ARK_Choose(xWave);
	// for(i = 0; i < ark_offer_n; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < G->ark_offer_n)) break;
		// for(j = i + 1; j < ark_offer_n; j++) { if(ark_offer_bit[i] == ark_offer_bit[j]) { dup = dup + 1; } }
		j = i + 1.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(j < G->ark_offer_n)) break;
			qc::ArrayGet_ark_offer_bit(i);
			t0 = F(OFS_RETURN);
			t0 = t0 == (qc::ArrayGet_ark_offer_bit(j), F(OFS_RETURN));
			if (QI(t0))
			{
				dup = dup + 1.0f;
			}
			j = j + 1.0f;
		}
		// }
		i = i + 1.0f;
	}
	// return dup;
	return dup;
}

// vr_arena_test.qc:1159
void VR_AT5_Supplies ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_Supplies, 1);
	float t1 = F(77520); // (read before written on a path: the VM's slot)
	float sk, want, ternary, ternary_77502, ternary_77503, ternary_77504, ternary_77505, ternary_77506, ternary_77507, ternary_77508, ternary_77509, ternary_77510, ternary_77511, ternary_77512, ternary_77513, ternary_77514, ternary_77515, ternary_77516, ternary_77517, ternary_77518, t0, t2, t3;
	// for(sk = 0; sk <= 3; sk++)
	sk = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(sk <= 3.0f)) break;
		// VR_AT_SetSkill(sk);
		qc::VR_AT_SetSkill(sk);
		// want = sk < 1 ? 3 : sk < 2 ? 2 : sk < 3 ? 2 : 1;
		if (sk < 1.0f)
		{
			ternary = 3.0f;
		}
		else
		{
			if (sk < 2.0f)
			{
				ternary_77502 = 2.0f;
			}
			else
			{
				if (sk < 3.0f)
				{
					ternary_77503 = 2.0f;
				}
				else
				{
					ternary_77503 = 1.0f;
				}
				ternary_77502 = ternary_77503;
			}
			ternary = ternary_77502;
		}
		want = ternary;
		// VR_AT_Check(VR_ARENA_MedkitCount(3) == want, sprintf("a wave clear drops %g medkits at skill %g", want, sk));
		t0 = qc::VR_ARENA_MedkitCount(3.0f) == want;
		QBUILTIN(qb::sprintf, QSTR(74403, "a wave clear drops %g medkits at skill %g"), want, sk);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT_Check(VR_ARENA_MedkitCount(9) == want, sprintf("its medkits do not thin out with the wave (skill %g)", sk));
		t0 = qc::VR_ARENA_MedkitCount(9.0f) == want;
		QBUILTIN(qb::sprintf, QSTR(74404, "its medkits do not thin out with the wave (skill %g)"), sk);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// want = sk < 1 ? 3 : sk < 2 ? 4 : sk < 3 ? 5 : 6;
		if (sk < 1.0f)
		{
			ternary_77504 = 3.0f;
		}
		else
		{
			if (sk < 2.0f)
			{
				ternary_77505 = 4.0f;
			}
			else
			{
				if (sk < 3.0f)
				{
					ternary_77506 = 5.0f;
				}
				else
				{
					ternary_77506 = 6.0f;
				}
				ternary_77505 = ternary_77506;
			}
			ternary_77504 = ternary_77505;
		}
		want = ternary_77504;
		// VR_AT_Check(VR_AT5_ArmourGap() == want, sprintf("an armour every %g waves at skill %g", want, sk));
		t0 = qc::VR_AT5_ArmourGap() == want;
		QBUILTIN(qb::sprintf, QSTR(74405, "an armour every %g waves at skill %g"), want, sk);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// want = sk < 1 ? 75 : sk < 2 ? 100 : sk < 3 ? 125 : 150;
		if (sk < 1.0f)
		{
			ternary_77507 = 75.0f;
		}
		else
		{
			if (sk < 2.0f)
			{
				ternary_77508 = 100.0f;
			}
			else
			{
				if (sk < 3.0f)
				{
					ternary_77509 = 125.0f;
				}
				else
				{
					ternary_77509 = 150.0f;
				}
				ternary_77508 = ternary_77509;
			}
			ternary_77507 = ternary_77508;
		}
		want = ternary_77507;
		// VR_AT_Check(VR_ARENA_KillScore(1, 0) == want, sprintf("a first rung kill is worth %g at skill %g", want, sk));
		t0 = qc::VR_ARENA_KillScore(1.0f, 0.0f) == want;
		QBUILTIN(qb::sprintf, QSTR(74406, "a first rung kill is worth %g at skill %g"), want, sk);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// want = sk < 1 ? 900 : sk < 2 ? 1200 : sk < 3 ? 1500 : 1800;
		if (sk < 1.0f)
		{
			ternary_77510 = 900.0f;
		}
		else
		{
			if (sk < 2.0f)
			{
				ternary_77511 = 1200.0f;
			}
			else
			{
				if (sk < 3.0f)
				{
					ternary_77512 = 1500.0f;
				}
				else
				{
					ternary_77512 = 1800.0f;
				}
				ternary_77511 = ternary_77512;
			}
			ternary_77510 = ternary_77511;
		}
		want = ternary_77510;
		// VR_AT_Check(VR_ARENA_KillScore(3, 1) == want, sprintf("a third rung boss is worth %g at skill %g", want, sk));
		t0 = qc::VR_ARENA_KillScore(3.0f, 1.0f) == want;
		QBUILTIN(qb::sprintf, QSTR(74407, "a third rung boss is worth %g at skill %g"), want, sk);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// want = sk < 1 ? 563 : sk < 2 ? 750 : sk < 3 ? 938 : 1125;
		if (sk < 1.0f)
		{
			ternary_77513 = 563.0f;
		}
		else
		{
			if (sk < 2.0f)
			{
				ternary_77514 = 750.0f;
			}
			else
			{
				if (sk < 3.0f)
				{
					ternary_77515 = 938.0f;
				}
				else
				{
					ternary_77515 = 1125.0f;
				}
				ternary_77514 = ternary_77515;
			}
			ternary_77513 = ternary_77514;
		}
		want = ternary_77513;
		// VR_AT_Check(VR_ARENA_WaveBonus(3) == want, sprintf("a wave clear's bonus is %g at skill %g", want, sk));
		t0 = qc::VR_ARENA_WaveBonus(3.0f) == want;
		QBUILTIN(qb::sprintf, QSTR(74411, "a wave clear's bonus is %g at skill %g"), want, sk);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// want = sk < 1 ? 2 : sk < 2 ? 3 : sk < 3 ? 4 : 5;
		if (sk < 1.0f)
		{
			ternary_77516 = 2.0f;
		}
		else
		{
			if (sk < 2.0f)
			{
				ternary_77517 = 3.0f;
			}
			else
			{
				if (sk < 3.0f)
				{
					ternary_77518 = 4.0f;
				}
				else
				{
					ternary_77518 = 5.0f;
				}
				ternary_77517 = ternary_77518;
			}
			ternary_77516 = ternary_77517;
		}
		want = ternary_77516;
		// VR_AT_Check(VR_ARK_Opt_Count() == want, sprintf("a boss clear offers %g cards at skill %g", want, sk));
		t0 = qc::VR_ARK_Opt_Count() == want;
		QBUILTIN(qb::sprintf, QSTR(74412, "a boss clear offers %g cards at skill %g"), want, sk);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// sk, VR_ARENA_MedkitCount(3), VR_AT5_ArmourGap(), VR_ARENA_KillScore(1, 0),
		t0 = qc::VR_ARENA_MedkitCount(3.0f);
		F(OFS_RETURN) = qc::VR_AT5_ArmourGap();
		t1 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VR_ARENA_KillScore(1.0f, 0.0f);
		// VR_ARENA_WaveBonus(3), VR_ARK_Opt_Count()));
		t2 = F(OFS_RETURN);
		t3 = qc::VR_ARENA_WaveBonus(3.0f);
		F(OFS_RETURN) = qc::VR_ARK_Opt_Count();
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74413, "arena: t5 at skill %g: %g medkits, an armour every %g waves,..."), sk, t0, t1, t2, t3, F(OFS_RETURN)));
		// }
		sk = sk + 1.0f;
	}
	// VR_AT_SetSkill(0);
	qc::VR_AT_SetSkill(0.0f);
	// VR_AT_Check(VR_ARENA_ArmourKind(3) == 1 && VR_ARENA_ArmourKind(4) == 0, "at Easy its armour comes on wave 3, not 4");
	t0 = qc::VR_ARENA_ArmourKind(3.0f) == 1.0f;
	if (QI(t0))
	{
		t1 = qc::VR_ARENA_ArmourKind(4.0f) == 0.0f;
	}
	qc::VR_AT_Check(float(t0 && t1), QSTR(74414, "at Easy its armour comes on wave 3, not 4"));
	// VR_AT_SetSkill(3);
	qc::VR_AT_SetSkill(3.0f);
	// VR_AT_Check(VR_ARENA_ArmourKind(4) == 0 && VR_ARENA_ArmourKind(6) == 1, "at Nightmare it waits until wave 6");
	t0 = qc::VR_ARENA_ArmourKind(4.0f) == 0.0f;
	if (QI(t0))
	{
		t1 = qc::VR_ARENA_ArmourKind(6.0f) == 1.0f;
	}
	qc::VR_AT_Check(float(t0 && t1), QSTR(74415, "at Nightmare it waits until wave 6"));
	// VR_AT_Check(VR_ARENA_ArmourKind(12) != 0 && VR_ARENA_ArmourKind(18) == 2, "and the heavier one still from wave 12 on");
	t0 = qc::VR_ARENA_ArmourKind(12.0f) != 0.0f;
	if (QI(t0))
	{
		t1 = qc::VR_ARENA_ArmourKind(18.0f) == 2.0f;
	}
	qc::VR_AT_Check(float(t0 && t1), QSTR(74416, "and the heavier one still from wave 12 on"));
	// VR_AT_SetSkill(1);
	qc::VR_AT_SetSkill(1.0f);
	// cvar_set("vr_arena_medkits_after", "4");
	QBUILTIN(qb::cvar_set, QSTR(51576, "vr_arena_medkits_after"), QSTR(54990, "4"));
	// VR_AT_SetSkill(0);
	qc::VR_AT_SetSkill(0.0f);
	// VR_AT_Check(VR_ARENA_MedkitCount(3) == AR_KIT_MAX, "an Easy clear never drops more than vr_arena_medkits_after's 4");
	F(OFS_RETURN) = qc::VR_ARENA_MedkitCount(3.0f);
	qc::VR_AT_Check(float(F(OFS_RETURN) == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_), QSTR(74417, "an Easy clear never drops more than vr_arena_medkits_after's..."));
	// VR_AT_SetSkill(3);
	qc::VR_AT_SetSkill(3.0f);
	// VR_AT_Check(VR_ARENA_MedkitCount(3) == 3, "a Nightmare clear thins even vr_arena_medkits_after 4 (to 3)");
	qc::VR_AT_Check(float(qc::VR_ARENA_MedkitCount(3.0f) == 3.0f), QSTR(74418, "a Nightmare clear thins even vr_arena_medkits_after 4 (to 3)"));
	// cvar_set("vr_arena_medkits_after", "1");
	QBUILTIN(qb::cvar_set, QSTR(51576, "vr_arena_medkits_after"), QSTR(54853, "1"));
	// for(sk = 0; sk <= 3; sk++)
	sk = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(sk <= 3.0f)) break;
		// VR_AT_SetSkill(sk);
		qc::VR_AT_SetSkill(sk);
		// VR_AT_Check(VR_ARENA_MedkitCount(3) >= 1, "a wave clear still gives at least one medkit");
		qc::VR_AT_Check(float(qc::VR_ARENA_MedkitCount(3.0f) >= 1.0f), QSTR(74419, "a wave clear still gives at least one medkit"));
		// }
		sk = sk + 1.0f;
	}
	// cvar_set("vr_arena_medkits_after", "0");
	QBUILTIN(qb::cvar_set, QSTR(51576, "vr_arena_medkits_after"), QSTR(53525, "0"));
	// for(sk = 0; sk <= 3; sk++)
	sk = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(sk <= 3.0f)) break;
		// VR_AT_SetSkill(sk);
		qc::VR_AT_SetSkill(sk);
		// VR_AT_Check(VR_ARENA_MedkitCount(3) == 0, "vr_arena_medkits_after 0: no medkits at any skill");
		qc::VR_AT_Check(float(qc::VR_ARENA_MedkitCount(3.0f) == 0.0f), QSTR(74420, "vr_arena_medkits_after 0: no medkits at any skill"));
		// }
		sk = sk + 1.0f;
	}
	// cvar_set("vr_arena_armor_every", "12");
	QBUILTIN(qb::cvar_set, QSTR(51559, "vr_arena_armor_every"), QSTR(74191, "12"));
	// VR_AT_SetSkill(3);
	qc::VR_AT_SetSkill(3.0f);
	// VR_AT_Check(VR_AT5_ArmourGap() == AR_ARMOR_MAX, "a Nightmare gap never stretches past vr_arena_armor_every's 12");
	F(OFS_RETURN) = qc::VR_AT5_ArmourGap();
	qc::VR_AT_Check(float(F(OFS_RETURN) == G->IID_EMPATHY_SHIELDS_), QSTR(74421, "a Nightmare gap never stretches past vr_arena_armor_every's ..."));
	// cvar_set("vr_arena_armor_every", "0");
	QBUILTIN(qb::cvar_set, QSTR(51559, "vr_arena_armor_every"), QSTR(53525, "0"));
	// for(sk = 0; sk <= 3; sk++)
	sk = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(sk <= 3.0f)) break;
		// VR_AT_SetSkill(sk);
		qc::VR_AT_SetSkill(sk);
		// VR_AT_Check(VR_AT5_ArmourGap() == 0, "vr_arena_armor_every 0: no armour at any skill");
		qc::VR_AT_Check(float(qc::VR_AT5_ArmourGap() == 0.0f), QSTR(74422, "vr_arena_armor_every 0: no armour at any skill"));
		// }
		sk = sk + 1.0f;
	}
	// cvar_set("vr_arena_score_kill", "50");
	QBUILTIN(qb::cvar_set, QSTR(51583, "vr_arena_score_kill"), QSTR(63538, "50"));
	// VR_AT_SetSkill(0);
	qc::VR_AT_SetSkill(0.0f);
	// VR_AT_Check(VR_ARENA_KillScore(1, 0) == 38, "vr_arena_score_kill 50 at Easy is 38");
	qc::VR_AT_Check(float(qc::VR_ARENA_KillScore(1.0f, 0.0f) == 38.0f), QSTR(74423, "vr_arena_score_kill 50 at Easy is 38"));
	// VR_AT_SetSkill(3);
	qc::VR_AT_SetSkill(3.0f);
	// VR_AT_Check(VR_ARENA_KillScore(1, 0) == 75, "and at Nightmare 75");
	qc::VR_AT_Check(float(qc::VR_ARENA_KillScore(1.0f, 0.0f) == 75.0f), QSTR(74424, "and at Nightmare 75"));
	// cvar_set("vr_arena_score_kill", "1");
	QBUILTIN(qb::cvar_set, QSTR(51583, "vr_arena_score_kill"), QSTR(54853, "1"));
	// VR_AT_SetSkill(0);
	qc::VR_AT_SetSkill(0.0f);
	// VR_AT_Check(VR_ARENA_KillScore(1, 0) >= 1, "a kill is never worth nothing");
	qc::VR_AT_Check(float(qc::VR_ARENA_KillScore(1.0f, 0.0f) >= 1.0f), QSTR(74425, "a kill is never worth nothing"));
	// cvar_set("vr_arena_score_kill", "100");
	QBUILTIN(qb::cvar_set, QSTR(51583, "vr_arena_score_kill"), QSTR(61166, "100"));
	// cvar_set("vr_arena_perk_count", "5");
	QBUILTIN(qb::cvar_set, QSTR(51578, "vr_arena_perk_count"), QSTR(60847, "5"));
	// VR_AT_SetSkill(3);
	qc::VR_AT_SetSkill(3.0f);
	// VR_AT_Check(VR_ARK_Opt_Count() == ARK_POOL_N, "a Nightmare boss clear never offers more than the pool's size");
	F(OFS_RETURN) = qc::VR_ARK_Opt_Count();
	qc::VR_AT_Check(float(F(OFS_RETURN) == G->FL_CLIENT_), QSTR(74426, "a Nightmare boss clear never offers more than the pool's siz..."));
	// VR_AT_Check(VR_AT5_OfferDupes(5) == 0, "and its offer is a different perk on each card");
	qc::VR_AT_Check(float(qc::VR_AT5_OfferDupes(5.0f) == 0.0f), QSTR(74427, "and its offer is a different perk on each card"));
	// VR_AT_SetSkill(0);
	qc::VR_AT_SetSkill(0.0f);
	// VR_AT_Check(VR_ARK_Opt_Count() == 4, "an Easy one offers four of them");
	qc::VR_AT_Check(float(qc::VR_ARK_Opt_Count() == 4.0f), QSTR(74428, "an Easy one offers four of them"));
	// VR_AT_Check(VR_AT5_OfferDupes(10) == 0, "and nothing is offered twice there either");
	qc::VR_AT_Check(float(qc::VR_AT5_OfferDupes(10.0f) == 0.0f), QSTR(74429, "and nothing is offered twice there either"));
	// cvar_set("vr_arena_perk_count", "3");
	QBUILTIN(qb::cvar_set, QSTR(51578, "vr_arena_perk_count"), QSTR(54890, "3"));
	// VR_AT_SetDefaults(); // (the knobs back to their defaults first: this block reads vr_arena_medkits_after 2 ...)
	qc::VR_AT_SetDefaults();
	// cvar_set("vr_arena_skill_impact", "0");
	QBUILTIN(qb::cvar_set, QSTR(51586, "vr_arena_skill_impact"), QSTR(53525, "0"));
	// for(sk = 0; sk <= 3; sk++)
	sk = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(sk <= 3.0f)) break;
		// VR_AT_SetSkill(sk);
		qc::VR_AT_SetSkill(sk);
		// VR_AT_Check(VR_ARENA_MedkitCount(3) == 2,    "at impact 0 a wave clear drops vr_arena_medkits_after's 2");
		qc::VR_AT_Check(float(qc::VR_ARENA_MedkitCount(3.0f) == 2.0f), QSTR(74430, "at impact 0 a wave clear drops vr_arena_medkits_after's 2"));
		// VR_AT_Check(VR_AT5_ArmourGap() == 4,         "at impact 0 an armour comes every vr_arena_armor_every's 4");
		qc::VR_AT_Check(float(qc::VR_AT5_ArmourGap() == 4.0f), QSTR(74431, "at impact 0 an armour comes every vr_arena_armor_every's 4"));
		// VR_AT_Check(VR_ARENA_KillScore(1, 0) == 100, "at impact 0 a kill is vr_arena_score_kill's 100");
		qc::VR_AT_Check(float(qc::VR_ARENA_KillScore(1.0f, 0.0f) == 100.0f), QSTR(74432, "at impact 0 a kill is vr_arena_score_kill's 100"));
		// VR_AT_Check(VR_ARENA_WaveBonus(3) == 750,    "at impact 0 a clear is 250 times the wave");
		qc::VR_AT_Check(float(qc::VR_ARENA_WaveBonus(3.0f) == 750.0f), QSTR(74433, "at impact 0 a clear is 250 times the wave"));
		// VR_AT_Check(VR_ARK_Opt_Count() == 3,         "at impact 0 a boss clear offers vr_arena_perk_count's 3");
		qc::VR_AT_Check(float(qc::VR_ARK_Opt_Count() == 3.0f), QSTR(74434, "at impact 0 a boss clear offers vr_arena_perk_count's 3"));
		// }
		sk = sk + 1.0f;
	}
	// VR_AT_SetDefaults(); // (the knobs back to their defaults, the skill back to Normal)
	qc::VR_AT_SetDefaults();
	// }
}

// vr_arena_test.qc:1259
void VR_AT5_BossWave ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_BossWave, 1);
	// if(!ar_mgr)
	if (!G->ar_mgr)
	{
		// VR_AT_Check(FALSE, "test 5's live boss wave needs the arena on (vr_arena 1)");
		F(OFS_PARM0) = G->cVR_OffHand;
		I(OFS_PARM1) = QSTR(74435, "test 5's live boss wave needs the arena on (vr_arena 1)");
		QCPP_CALL(754756, 2, qct::VR_AT_Check);
		// VR_AT_End();
		QCPP_CALL(754757, 0, qct::VR_AT_End);
		// return;
		return;
	}
	// VR_AT_SetSkill(3);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(754760, 1, qct::VR_AT_SetSkill);
	// VR_AT_Check(VR_ARENA_IsBossWave(5), "wave 5 is a boss wave at Nightmare");
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(754762, 1, qct::VR_ARENA_IsBossWave);
	F(OFS_PARM0) = F(OFS_RETURN);
	I(OFS_PARM1) = QSTR(74436, "wave 5 is a boss wave at Nightmare");
	QCPP_CALL(754765, 2, qct::VR_AT_Check);
	// VR_ARENA_FastForward(5);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(754767, 1, qct::VR_ARENA_FastForward);
	// vr_at_step = 1;
	G->vr_at_step = 1.0f;
	// vr_at_until = time + 90;
	G->vr_at_until = G->time + 90.0f;
	// dprint("arena: t5 boss wave (Nightmare)\n");
	I(OFS_PARM0) = QSTR(74437, "arena: t5 boss wave (Nightmare)\n");
	QCPP_BUILTIN(754771, 1, 22); // dprint
	// }
}

// vr_arena_test.qc:1275
// A boss's health with an elite's health factor taken out (VR_Attr_Gain's ceil(health * h) undone: h >= 1).
static float VR_AT5_PlanBulk (int b)
{
	QG_VIEW *const G = (QG_VIEW *)qcvm->globals;
	const float health = E(b)->health;
	if (!(int(E(b)->vr_attrs) & int(G->VR_ATT_DAGGER_))) // (VR_ATTR_ELITE)
		return health;
	const float h = qc::VR_Attr_StatOf(G->VR_ATT_DAGGER_, G->QVR_HS_RIGHT_UPPER_HOLSTER_); // (VR_ATTR_ST_HEALTH)
	return h > 1.0f ? qbi::floor(health / h + 0.001f) : health;
}

void VR_AT5_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_Frame, 5);
	float t1 = F(87717); // (read before written on a path: the VM's slot)
	float n, hi, lo, t0;
	int boss1, boss2, e;
	// entity boss1 = world;
	boss1 = G->world.ofs ();
	// entity boss2 = world;
	boss2 = G->world.ofs ();
	// float n = 0;
	n = 0.0f;
	// if(vr_at_step != 1) { return; }
	if (G->vr_at_step != 1.0f)
	{
		return;
	}
	// if(ar_wave < 5) { return; } // (its jump has not landed yet)
	if (G->ar_wave < 5.0f)
	{
		return;
	}
	// e = findflags(world, ar_slot, 5);
	e = QBUILTINI(qb::findflags, G->world, fld::ar_slot, 5.0f);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.health > 0 && e.ar_tier >= AR_BOSS_MARK)
		t0 = E(e)->health > 0.0f;
		if (QI(t0))
		{
			t1 = E(e)->ar_tier >= G->FL_CLIENT_;
		}
		if (t0 && t1)
		{
			// n = n + 1;
			n = n + 1.0f;
			// if(boss1 == world) { boss1 = e; }
			if (boss1 == G->world.ofs ())
			{
				boss1 = e;
				// else if(boss2 == world) { boss2 = e; }
			}
			else if (boss2 == G->world.ofs ())
			{
				boss2 = e;
			}
			// e = findflags(e, ar_slot, 5);
		}
		e = QBUILTINI(qb::findflags, e, fld::ar_slot, 5.0f);
	}
	// }
	// if(n < 2) { return; } // (its second big one comes a beat after the first)
	if (n < 2.0f)
	{
		return;
	}
	// VR_AT_Check(n == 2, sprintf("a Nightmare boss wave has its two big ones in the field (%g)", n));
	t0 = n == 2.0f;
	QBUILTIN(qb::sprintf, QSTR(74438, "a Nightmare boss wave has its two big ones in the field (%g)"), n);
	qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	// VR_AT_Check(boss1.vr_ag == 1 && boss2.vr_ag == 1, "both of them armed humanoids");
	t0 = E(boss1)->vr_ag == 1.0f;
	if (QI(t0))
	{
		t1 = E(boss2)->vr_ag == 1.0f;
	}
	qc::VR_AT_Check(float(t0 && t1), QSTR(74439, "both of them armed humanoids"));
	// VR_AT_Check(boss1.ar_tier == 1 + AR_BOSS_MARK && boss2.ar_tier == 1 + AR_BOSS_MARK, "both worth a boss's tier");
	t0 = E(boss1)->ar_tier == 9.0f;
	if (QI(t0))
	{
		t1 = E(boss2)->ar_tier == 9.0f;
	}
	qc::VR_AT_Check(float(t0 && t1), QSTR(74440, "both worth a boss's tier"));
	// VR_AT_Check(boss1.classname == boss2.classname, "the same kind of big one");
	qc::VR_AT_Check(float(QCPP_SEQ(E(boss1)->classname, E(boss2)->classname)), QSTR(74441, "the same kind of big one"));
	// (An elite's bulk is its plan's times the elite's health factor, ceil'd: taken out again here. The arena makes its
	// armed humanoids elites from vr_elite_arena_wave 4 by a hash of wave and index (ROUND26 "Enemy attributes; the
	// elite"): wave 5's second big one is one, 76 * 1.5 = 114; testfix1.)
	// hi = max(VR_AT5_PlanBulk(boss1), VR_AT5_PlanBulk(boss2));
	hi = qbi::max_(VR_AT5_PlanBulk(boss1), VR_AT5_PlanBulk(boss2));
	// lo = min(VR_AT5_PlanBulk(boss1), VR_AT5_PlanBulk(boss2));
	lo = qbi::min_(VR_AT5_PlanBulk(boss1), VR_AT5_PlanBulk(boss2));
	// VR_AT_Check(hi == 151 && lo == 76, sprintf("their bulk %g and %g (want 151 and 76)", hi, lo));
	t0 = (hi == 151.0f) && (lo == 76.0f);
	QBUILTIN(qb::sprintf, QSTR(74442, "their bulk %g and %g (want 151 and 76)"), hi, lo);
	qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	// ar_wave, hi, lo, boss1.ar_tier, boss2.ar_tier, boss1.classname));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74443, "arena: t5 live boss wave %g: bulk %g and %g, tiers %g and %g..."), G->ar_wave, hi, lo, E(boss1)->ar_tier, E(boss2)->ar_tier, E(boss1)->classname.bits ()));
	// vr_at_step = 0;
	G->vr_at_step = 0.0f;
	// VR_AT_End();
	qc::VR_AT_End();
	// }
}

// vr_arena_test.qc:1317
void VR_AT5_Scaling ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_Scaling, 2);
	float w, w1easy, w1norm, w1night, t0;
	bool t1;
	// VR_AT_SetSkill(0); float w1easy = VR_AT5_PlanSize(1);
	qc::VR_AT_SetSkill(0.0f);
	w1easy = qc::VR_AT5_PlanSize(1.0f);
	// VR_AT_SetSkill(1); float w1norm = VR_AT5_PlanSize(1);
	qc::VR_AT_SetSkill(1.0f);
	w1norm = qc::VR_AT5_PlanSize(1.0f);
	// VR_AT_SetSkill(3); float w1night = VR_AT5_PlanSize(1);
	qc::VR_AT_SetSkill(3.0f);
	w1night = qc::VR_AT5_PlanSize(1.0f);
	// VR_AT_Check(w1easy == 1, "wave 1 at Easy is a single unarmed grunt");
	qc::VR_AT_Check(float(w1easy == 1.0f), QSTR(74444, "wave 1 at Easy is a single unarmed grunt"));
	// VR_AT_Check(w1norm >= 1 && w1norm <= 2, "wave 1 at Normal is one or two grunts");
	t1 = w1norm <= 2.0f;
	qc::VR_AT_Check(float(float(w1norm >= 1.0f) && t1), QSTR(74445, "wave 1 at Normal is one or two grunts"));
	// VR_AT_Check(w1night >= w1norm, "wave 1 at Nightmare is not thinner than at Normal");
	qc::VR_AT_Check(float(w1night >= w1norm), QSTR(74446, "wave 1 at Nightmare is not thinner than at Normal"));
	// dprint(sprintf("arena: t5 wave 1 -> %g %g %g foes (Easy Normal Nightmare)\n", w1easy, w1norm, w1night));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74447, "arena: t5 wave 1 -> %g %g %g foes (Easy Normal Nightmare)\n"), w1easy, w1norm, w1night));
	// VR_AT5_PlanSizes(6, 5, 5, 5, 6, "wave 6");
	qc::VR_AT5_PlanSizes(6.0f, 5.0f, 5.0f, 5.0f, 6.0f, QSTR(74448, "wave 6"));
	// VR_AT5_PlanSizes(11, 5, 7, 8, 10, "wave 11");
	qc::VR_AT5_PlanSizes(11.0f, 5.0f, 7.0f, 8.0f, 10.0f, QSTR(74449, "wave 11"));
	// VR_AT5_PlanSizes(14, 5, 6, 7, 8, "wave 14");
	qc::VR_AT5_PlanSizes(14.0f, 5.0f, 6.0f, 7.0f, 8.0f, QSTR(74450, "wave 14"));
	// VR_AT5_PlanSizes(15, 5, 6, 7, 8, "wave 15 (a boss wave)");
	qc::VR_AT5_PlanSizes(15.0f, 5.0f, 6.0f, 7.0f, 8.0f, QSTR(74451, "wave 15 (a boss wave)"));
	// VR_AT5_Caps(8, 6, 8, 10, 12);
	qc::VR_AT5_Caps(8.0f, 6.0f, 8.0f, 10.0f, 12.0f);
	// VR_AT5_Caps(12, 9, 12, 15, 16); // (16 at Nightmare: AR_FIELD_MAX holds)
	qc::VR_AT5_Caps(12.0f, 9.0f, 12.0f, 15.0f, 16.0f);
	// for(w = 1; w <= 40; w++)
	w = 1.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(w <= 40.0f)) break;
		// VR_AT_SetSkill(3);
		qc::VR_AT_SetSkill(3.0f);
		// VR_ARENA_Plan(w);
		qc::VR_ARENA_Plan(w);
		// VR_AT_Check(ar_plan_n >= 1 && ar_plan_n <= AR_PLAN_MAX, sprintf("wave %g at Nightmare plans within the cap", w));
		t0 = (G->ar_plan_n >= 1.0f) && (G->ar_plan_n <= 40.0f);
		QBUILTIN(qb::sprintf, QSTR(74452, "wave %g at Nightmare plans within the cap"), w);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT_SetSkill(1);
		qc::VR_AT_SetSkill(1.0f);
		// VR_ARENA_Plan(w);
		qc::VR_ARENA_Plan(w);
		// VR_AT_Check(ar_plan_n >= 1 && ar_plan_n <= AR_PLAN_MAX, sprintf("wave %g at Normal plans within the cap", w));
		t1 = G->ar_plan_n <= 40.0f;
		t0 = (G->ar_plan_n >= 1.0f) && t1;
		QBUILTIN(qb::sprintf, QSTR(74453, "wave %g at Normal plans within the cap"), w);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// }
		w = w + 1.0f;
	}
	// cvar_set("vr_arena_max_alive", "0");
	QBUILTIN(qb::cvar_set, QSTR(51575, "vr_arena_max_alive"), QSTR(53525, "0"));
	// VR_AT_SetSkill(3);
	qc::VR_AT_SetSkill(3.0f);
	// VR_AT_Check(VR_ARENA_FieldCap() == 1, "vr_arena_max_alive 0 plays by its clamp (one foe up at once)");
	qc::VR_AT_Check(float(qc::VR_ARENA_FieldCap() == 1.0f), QSTR(74454, "vr_arena_max_alive 0 plays by its clamp (one foe up at once)"));
	// cvar_set("vr_arena_max_alive", "99");
	QBUILTIN(qb::cvar_set, QSTR(51575, "vr_arena_max_alive"), QSTR(74455, "99"));
	// VR_AT_Check(VR_ARENA_FieldCap() == AR_FIELD_MAX, "vr_arena_max_alive 99 plays by its clamp (AR_FIELD_MAX)");
	qc::VR_AT_Check(float(qc::VR_ARENA_FieldCap() == 16.0f), QSTR(74456, "vr_arena_max_alive 99 plays by its clamp (AR_FIELD_MAX)"));
	// cvar_set("vr_arena_max_alive", "8");
	QBUILTIN(qb::cvar_set, QSTR(51575, "vr_arena_max_alive"), QSTR(56223, "8"));
	// VR_AT_SetSkill(1);
	qc::VR_AT_SetSkill(1.0f);
	// cvar_set("vr_arena_skill_impact", "4");
	QBUILTIN(qb::cvar_set, QSTR(51586, "vr_arena_skill_impact"), QSTR(54990, "4"));
	// VR_AT_SetSkill(0);
	qc::VR_AT_SetSkill(0.0f);
	// VR_AT_Check(VR_ARENA_FieldCap() == 1, "a factor of 0 leaves the field's cap at one");
	qc::VR_AT_Check(float(qc::VR_ARENA_FieldCap() == 1.0f), QSTR(74457, "a factor of 0 leaves the field's cap at one"));
	// for(w = 1; w <= 20; w++)
	w = 1.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(w <= 20.0f)) break;
		// VR_ARENA_Plan(w);
		qc::VR_ARENA_Plan(w);
		// VR_AT_Check(ar_plan_n >= 1, sprintf("wave %g still plans a foe at a factor of 0", w));
		t0 = G->ar_plan_n >= 1.0f;
		QBUILTIN(qb::sprintf, QSTR(74458, "wave %g still plans a foe at a factor of 0"), w);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// }
		w = w + 1.0f;
	}
	// cvar_set("vr_arena_skill_impact", "1");
	QBUILTIN(qb::cvar_set, QSTR(51586, "vr_arena_skill_impact"), QSTR(54853, "1"));
	// VR_AT_SetSkill(1);
	qc::VR_AT_SetSkill(1.0f);
	// VR_AT_SetSkill(0); VR_AT_Check(VR_ARENA_SkillTime(6, 1) == 8 && VR_ARENA_SkillTime(VR_ARENA_Opt_Gap(), AR_TICK) == 2,
	qc::VR_AT_SetSkill(0.0f);
	t0 = qc::VR_ARENA_SkillTime(6.0f, 1.0f) == 8.0f;
	if (QI(t0))
	{
		F(OFS_PARM0) = qc::VR_ARENA_Opt_Gap();
		F(OFS_PARM1) = G->cVR_Forcegrab_AfterFoe;
		QCPP_CALL(755034, 2, qct::VR_ARENA_SkillTime);
		t1 = F(OFS_RETURN) == 2.0f;
	}
	// "at Easy the arena waits longer between waves and between its foes");
	qc::VR_AT_Check(float(t0 && t1), QSTR(74459, "at Easy the arena waits longer between waves and between its..."));
	// VR_AT_SetSkill(1); VR_AT_Check(VR_ARENA_SkillTime(6, 1) == 6 && VR_ARENA_SkillTime(VR_ARENA_Opt_Gap(), AR_TICK) == 1.5,
	qc::VR_AT_SetSkill(1.0f);
	t0 = qc::VR_ARENA_SkillTime(6.0f, 1.0f) == 6.0f;
	if (QI(t0))
	{
		F(OFS_PARM0) = qc::VR_ARENA_Opt_Gap();
		F(OFS_PARM1) = G->cVR_Forcegrab_AfterFoe;
		QCPP_CALL(755049, 2, qct::VR_ARENA_SkillTime);
		t1 = F(OFS_RETURN) == 1.5f;
	}
	// "at Normal the beats are the knobs themselves");
	qc::VR_AT_Check(float(t0 && t1), QSTR(74460, "at Normal the beats are the knobs themselves"));
	// VR_AT_SetSkill(2); VR_AT_Check(VR_ARENA_SkillTime(6, 1) == 4.8 && VR_ARENA_SkillTime(VR_ARENA_Opt_Gap(), AR_TICK) == 1.2,
	qc::VR_AT_SetSkill(2.0f);
	t0 = qc::VR_ARENA_SkillTime(6.0f, 1.0f) == 4.80000019f;
	if (QI(t0))
	{
		F(OFS_PARM0) = qc::VR_ARENA_Opt_Gap();
		F(OFS_PARM1) = G->cVR_Forcegrab_AfterFoe;
		QCPP_CALL(755064, 2, qct::VR_ARENA_SkillTime);
		t1 = F(OFS_RETURN) == 1.20000005f;
	}
	// "at Hard they are shorter");
	qc::VR_AT_Check(float(t0 && t1), QSTR(74462, "at Hard they are shorter"));
	// VR_AT_SetSkill(3); VR_AT_Check(VR_ARENA_SkillTime(6, 1) == 4 && VR_ARENA_SkillTime(VR_ARENA_Opt_Gap(), AR_TICK) == 1,
	qc::VR_AT_SetSkill(3.0f);
	t0 = qc::VR_ARENA_SkillTime(6.0f, 1.0f) == 4.0f;
	if (QI(t0))
	{
		F(OFS_PARM0) = qc::VR_ARENA_Opt_Gap();
		F(OFS_PARM1) = G->cVR_Forcegrab_AfterFoe;
		QCPP_CALL(755079, 2, qct::VR_ARENA_SkillTime);
		t1 = F(OFS_RETURN) == 1.0f;
	}
	// "at Nightmare shortest");
	qc::VR_AT_Check(float(t0 && t1), QSTR(74463, "at Nightmare shortest"));
	// VR_AT_Check(VR_ARENA_SkillTime(VR_ARENA_Opt_Gap(), AR_TICK) >= AR_TICK, "a wave's foes never come in faster than its beat");
	F(OFS_PARM0) = qc::VR_ARENA_Opt_Gap();
	F(OFS_PARM1) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL(755087, 2, qct::VR_ARENA_SkillTime);
	qc::VR_AT_Check(float(F(OFS_RETURN) >= G->cVR_Forcegrab_AfterFoe), QSTR(74464, "a wave's foes never come in faster than its beat"));
	// cvar_set("vr_arena_skill_impact", "4");
	QBUILTIN(qb::cvar_set, QSTR(51586, "vr_arena_skill_impact"), QSTR(54990, "4"));
	// VR_AT_SetSkill(0);
	qc::VR_AT_SetSkill(0.0f);
	// VR_AT_Check(VR_ARENA_SkillTime(6, 1) == 6, "a factor of 0 leaves the beats as the knobs set them");
	qc::VR_AT_Check(float(qc::VR_ARENA_SkillTime(6.0f, 1.0f) == 6.0f), QSTR(74465, "a factor of 0 leaves the beats as the knobs set them"));
	// cvar_set("vr_arena_skill_impact", "1");
	QBUILTIN(qb::cvar_set, QSTR(51586, "vr_arena_skill_impact"), QSTR(54853, "1"));
	// dprint("arena: t5 beats: wave delay 8 6 4.8 4 and spawn gap 2 1.5 1.2 1 (Easy Normal Hard Nightmare)\n");
	QBUILTIN(qb::dprint, QSTR(74466, "arena: t5 beats: wave delay 8 6 4.8 4 and spawn gap 2 1.5 1...."));
	// VR_AT_SetSkill(1);
	qc::VR_AT_SetSkill(1.0f);
	// }
}

// vr_arena_test.qc:1395
void VR_AT5_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_Begin, 3);
	float soft, hard, worst;
	bool t0;
	// cvar_set("vr_arena_skill_impact", "1");
	QBUILTIN(qb::cvar_set, QSTR(51586, "vr_arena_skill_impact"), QSTR(54853, "1"));
	// VR_AT5_FactorAt(1, VR_AT5_EASY, VR_AT5_HARD, VR_AT5_NIGHTMARE, "impact 1");   // the table's own steps
	qc::VR_AT5_FactorAt(1.0f, G->VR_BLADE_FROM_AXE_, G->VR_MELEE_ARM_, G->VR_MELEE_GUN_LAND_, QSTR(74467, "impact 1"));
	// VR_AT5_FactorAt(0, 1, 1, 1, "impact 0");                                      // the skill changes nothing
	qc::VR_AT5_FactorAt(0.0f, 1.0f, 1.0f, 1.0f, QSTR(74468, "impact 0"));
	// VR_AT5_FactorAt(2, 0.5, 1.5, 2, "impact 2");                                  // the deviation from 1 doubled
	qc::VR_AT5_FactorAt(2.0f, 0.5f, 1.5f, 2.0f, QSTR(74469, "impact 2"));
	// cvar_set("vr_arena_skill_impact", "10");
	QBUILTIN(qb::cvar_set, QSTR(51586, "vr_arena_skill_impact"), QSTR(58874, "10"));
	// VR_AT_SetSkill(1);
	qc::VR_AT_SetSkill(1.0f);
	// VR_AT_Check(VR_ARENA_Skill(0, 5, 9) == 1, "Normal is always as the knobs say");
	qc::VR_AT_Check(float(qc::VR_ARENA_Skill(0.0f, 5.0f, 9.0f) == 1.0f), QSTR(74470, "Normal is always as the knobs say"));
	// VR_AT_SetSkill(0);
	qc::VR_AT_SetSkill(0.0f);
	// VR_AT_Check(VR_ARENA_Skill(0, 2, 3) == 0, "the factor is never below 0");
	qc::VR_AT_Check(float(qc::VR_ARENA_Skill(0.0f, 2.0f, 3.0f) == 0.0f), QSTR(74471, "the factor is never below 0"));
	// cvar_set("vr_arena_skill_impact", "1");
	QBUILTIN(qb::cvar_set, QSTR(51586, "vr_arena_skill_impact"), QSTR(54853, "1"));
	// VR_AT_SetSkill(0); float soft = VR_AT5_Factor();
	qc::VR_AT_SetSkill(0.0f);
	soft = qc::VR_AT5_Factor();
	// VR_AT_SetSkill(2); float hard = VR_AT5_Factor();
	qc::VR_AT_SetSkill(2.0f);
	hard = qc::VR_AT5_Factor();
	// VR_AT_SetSkill(3); float worst = VR_AT5_Factor();
	qc::VR_AT_SetSkill(3.0f);
	worst = qc::VR_AT5_Factor();
	// VR_AT_Check(soft < 1 && hard > 1 && worst > hard, "Easy softer, Hard and Nightmare harder");
	t0 = (soft < 1.0f) && (hard > 1.0f);
	qc::VR_AT_Check(float(t0 && float(worst > hard)), QSTR(74472, "Easy softer, Hard and Nightmare harder"));
	// VR_AT5_Scaling();  // (what the factor does to a wave: its counts, the field's cap, the arena's beats)
	qc::VR_AT5_Scaling();
	// VR_AT5_Gate(AR_W_TIER2, 13, 10, 8, 6, "the ladder's second rung");
	qc::VR_AT5_Gate(G->MOVETYPE_BOUNCE_, 13.0f, 10.0f, 8.0f, 6.0f, QSTR(74473, "the ladder's second rung"));
	// VR_AT5_Gate(AR_W_TIER3, 21, 18, 16, 14, "the ladder's third rung");
	qc::VR_AT5_Gate(G->QVR_PARTICLE_PRESET_BATTERYSMOKE_, 21.0f, 18.0f, 16.0f, 14.0f, QSTR(74474, "the ladder's third rung"));
	// VR_AT5_Gate(AR_W_KNIGHT, 7, 4, 2, 2, "the knights");
	qc::VR_AT5_Gate(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 7.0f, 4.0f, 2.0f, 2.0f, QSTR(74475, "the knights"));
	// VR_AT5_Gate(AR_W_DOG, 9, 6, 4, 2, "the dogs");
	qc::VR_AT5_Gate(G->QVR_HS_RIGHT_HIP_HOLSTER_, 9.0f, 6.0f, 4.0f, 2.0f, QSTR(74476, "the dogs"));
	// VR_AT5_Gate(AR_W_OGRE, 11, 8, 6, 4, "the ogres");
	qc::VR_AT5_Gate(G->FL_CLIENT_, 11.0f, 8.0f, 6.0f, 4.0f, QSTR(74477, "the ogres"));
	// VR_AT5_Gate(AR_W_FIEND, 15, 12, 10, 8, "the fiends");
	qc::VR_AT5_Gate(G->IID_EMPATHY_SHIELDS_, 15.0f, 12.0f, 10.0f, 8.0f, QSTR(74478, "the fiends"));
	// VR_AT5_Gate(AR_W_HKNIGHT, 19, 16, 14, 12, "the death knights");
	qc::VR_AT5_Gate(G->QVR_VRBITS0_MAINHAND_PREVGRABBING_, 19.0f, 16.0f, 14.0f, 12.0f, QSTR(74479, "the death knights"));
	// VR_AT5_Gate(4, 7, 4, 2, 2, "the unarmed window of the early waves");
	qc::VR_AT5_Gate(4.0f, 7.0f, 4.0f, 2.0f, 2.0f, QSTR(74480, "the unarmed window of the early waves"));
	// cvar_set("vr_arena_skill_impact", "0");
	QBUILTIN(qb::cvar_set, QSTR(51586, "vr_arena_skill_impact"), QSTR(53525, "0"));
	// VR_AT5_Gate(AR_W_FIEND, 12, 12, 12, 12, "the fiends at impact 0");
	qc::VR_AT5_Gate(G->IID_EMPATHY_SHIELDS_, 12.0f, 12.0f, 12.0f, 12.0f, QSTR(74481, "the fiends at impact 0"));
	// cvar_set("vr_arena_skill_impact", "2");
	QBUILTIN(qb::cvar_set, QSTR(51586, "vr_arena_skill_impact"), QSTR(54925, "2"));
	// VR_AT5_Gate(AR_W_HKNIGHT, 22, 16, 12, 8, "the death knights at impact 2");
	qc::VR_AT5_Gate(G->QVR_VRBITS0_MAINHAND_PREVGRABBING_, 22.0f, 16.0f, 12.0f, 8.0f, QSTR(74482, "the death knights at impact 2"));
	// cvar_set("vr_arena_skill_impact", "4");
	QBUILTIN(qb::cvar_set, QSTR(51586, "vr_arena_skill_impact"), QSTR(54990, "4"));
	// VR_AT5_Gate(AR_W_HKNIGHT, 28, 16, 8, 2, "the death knights at impact 4 (wave 2 is the floor)");
	qc::VR_AT5_Gate(G->QVR_VRBITS0_MAINHAND_PREVGRABBING_, 28.0f, 16.0f, 8.0f, 2.0f, QSTR(74483, "the death knights at impact 4 (wave 2 is the floor)"));
	// cvar_set("vr_arena_skill_impact", "1");
	QBUILTIN(qb::cvar_set, QSTR(51586, "vr_arena_skill_impact"), QSTR(54853, "1"));
	// VR_AT5_Early();      // (the first waves' unarmed share and its window)
	qc::VR_AT5_Early();
	// VR_AT5_Bestiary();   // (which species, and which boss, from which wave)
	qc::VR_AT5_Bestiary();
	// VR_AT5_ObeyGates(1); // (the live plans obey the gates at Normal ...)
	qc::VR_AT5_ObeyGates(1.0f);
	// VR_AT5_ObeyGates(3); // (... and at Nightmare, where everything arrives early)
	qc::VR_AT5_ObeyGates(3.0f);
	// VR_AT5_Bosses();     // (a boss wave's gap, how many big ones it brings, and how big they are)
	qc::VR_AT5_Bosses();
	// VR_AT5_Supplies();   // (a wave clear's medkits and armour, a kill's and a clear's score, a boss clear's offers)
	qc::VR_AT5_Supplies();
	// VR_AT5_BossWave();
	qc::VR_AT5_BossWave();
	// }
}

// vr_arena_test.qc:1456
float VR_AT_LyingBodies ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_LyingBodies, 5);
	float n;
	int e;
	// float n = 0;
	n = 0.0f;
	// entity e = findflags(world, ar_expiring, 1);
	e = QBUILTINI(qb::findflags, G->world, fld::ar_expiring, 1.0f);
	// while(e) { n = n + VR_ARENA_BodyLies(e); e = findflags(e, ar_expiring, 1); }
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		n = n + qc::VR_ARENA_BodyLies(e);
		e = QBUILTINI(qb::findflags, e, fld::ar_expiring, 1.0f);
	}
	// return n;
	return n;
}

// vr_arena_test.qc:1465
float VR_AT_FoeGuns ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_FoeGuns, 5);
	float n;
	int e;
	// float n = 0;
	n = 0.0f;
	// entity e = find(world, classname, "thrown_weapon");
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
	// while(e) { n = n + VR_EnemyWeapons_CountedIn(e, TRUE); e = find(e, classname, "thrown_weapon"); }
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		n = n + qc::VR_EnemyWeapons_CountedIn(e, G->TRUE_);
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(53762, "thrown_weapon"));
	}
	// return n;
	return n;
}

// vr_arena_test.qc:1474
float VR_AT_Live (int xEnt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_Live, 2);
	int e;
	// if(xEnt == world) { return FALSE; }
	if (xEnt == G->world.ofs ())
	{
		return 0.0f;
	}
	// entity e = nextent(world);
	e = QBUILTINI(qb::nextent, G->world);
	// while(e) { if(e == xEnt) { return TRUE; } e = nextent(e); }
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		if (e == xEnt)
		{
			return G->TRUE_;
		}
		e = QBUILTINI(qb::nextent, e);
	}
	// return FALSE;
	return 0.0f;
}

// vr_arena_test.qc:1509
float VR_AT6_Edicts ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT6_Edicts, 3);
	float n;
	int e;
	// float n = 0;
	n = 0.0f;
	// entity e = nextent(world);
	e = QBUILTINI(qb::nextent, G->world);
	// while(e) { n = n + 1; e = nextent(e); }
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		n = n + 1.0f;
		e = QBUILTINI(qb::nextent, e);
	}
	// return n;
	return n;
}

// vr_arena_test.qc:1517
float VR_AT6_CountClass (int xClass)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT6_CountClass, 5);
	float n;
	int e;
	// float n = 0;
	n = 0.0f;
	// entity e = find(world, classname, xClass);
	e = QBUILTINI(qb::find, G->world, fld::classname, xClass);
	// while(e) { n = n + 1; e = find(e, classname, xClass); }
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		n = n + 1.0f;
		e = QBUILTINI(qb::find, e, fld::classname, xClass);
	}
	// return n;
	return n;
}

// vr_arena_test.qc:1525
float VR_AT6_Drops ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT6_Drops, 3);
	float n, t0;
	int t1 = I(87717); // (read before written on a path: the VM's slot)
	int e;
	// float n = 0;
	n = 0.0f;
	// entity e = nextent(world);
	e = QBUILTINI(qb::nextent, G->world);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.ar_drop > 0 && e.model != "") { n = n + 1; } // (a drop still lying there: not picked up)
		t0 = E(e)->ar_drop > 0.0f;
		if (QI(t0))
		{
			t1 = QI(QCPP_SNE(E(e)->model, QSTR(53425, "")));
		}
		if (t0 && QF(t1))
		{
			n = n + 1.0f;
		}
		// e = nextent(e);
		e = QBUILTINI(qb::nextent, e);
	}
	// }
	// return n;
	return n;
}

// vr_arena_test.qc:1537
float VR_AT6_Bodies ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT6_Bodies, 3);
	float n;
	int e;
	// float n = 0;
	n = 0.0f;
	// entity e = nextent(world);
	e = QBUILTINI(qb::nextent, G->world);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.ar_slot < 0) { n = n + 1; }
		if (E(e)->ar_slot < 0.0f)
		{
			n = n + 1.0f;
		}
		// e = nextent(e);
		e = QBUILTINI(qb::nextent, e);
	}
	// }
	// return n;
	return n;
}

// vr_arena_test.qc:1550
float VR_AT6_Stuck ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT6_Stuck, 5);
	float n;
	int e, t0;
	// float n = 0;
	n = 0.0f;
	// entity e = find(world, classname, "thrown_weapon");
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
	// while(e) { if(e.model != "" && VR_AxeStick_IsStuck(e)) { n = n + 1; } e = find(e, classname, "thrown_weapon"); }
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		t0 = QI(QCPP_SNE(E(e)->model, QSTR(53425, "")));
		if (t0)
		{
			F(OFS_RETURN) = qc::VR_AxeStick_IsStuck(e);
		}
		if (QF(t0) && F(OFS_RETURN))
		{
			n = n + 1.0f;
		}
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(53762, "thrown_weapon"));
	}
	// return n;
	return n;
}

// vr_arena_test.qc:1564
float VR_AT6_Passing (float xKept)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT6_Passing, 3);
	float n, t0, t2;
	int t1 = I(87717); // (read before written on a path: the VM's slot)
	int e;
	// float n = 0;
	n = 0.0f;
	// for(e = nextent(world); e; e = nextent(e))
	e = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(xKept)
		if (xKept != 0.0f)
		{
			// if(e.classname == "thrown_weapon" && e.model != "" && !e.vr_drop_fade &&
			t0 = QCPP_SEQ(E(e)->classname, QSTR(53762, "thrown_weapon"));
			if (QI(t0))
			{
				t1 = QI(QCPP_SNE(E(e)->model, QSTR(53425, "")));
			}
			t0 = t0 && QF(t1);
			if (QI(t0))
			{
				t1 = QI(!E(e)->vr_drop_fade);
			}
			t0 = t0 && QF(t1);
			if (QI(t0))
			{
				// (VR_AxeStick_IsStuck(e) || e.vr_monster_drop <= 0))
				t1 = QI(qc::VR_AxeStick_IsStuck(e));
				t2 = QF(t1) != 0.0f;
				if (!QI(t2))
				{
					t2 = E(e)->vr_monster_drop <= 0.0f;
				}
				t1 = QI(QF(t1) || t2);
			}
			if (t0 && QF(t1))
			{
				// n = n + 1 + (e.weaponinst != world);
				t1 = QI(E(e)->weaponinst != G->world);
				n = (n + 1.0f) + QF(t1);
			}
			// else if(((e.flags & FL_MONSTER) && e.health > 0) || e.classname == "vr_smallgib" || e.classname == "vr_limb" ||
		}
		else
		{
			t0 = (float)((int)E(e)->flags & (int)G->FL_MONSTER_);
			t1 = QI(t0 != 0.0f);
			if (t1)
			{
				t1 = QI(E(e)->health > 0.0f);
			}
			t0 = t0 && QF(t1);
			if (!QI(t0))
			{
				t1 = QI(QCPP_SEQ(E(e)->classname, QSTR(55205, "vr_smallgib")));
			}
			t0 = t0 || QF(t1);
			if (!QI(t0))
			{
				t1 = QI(QCPP_SEQ(E(e)->classname, QSTR(57281, "vr_limb")));
			}
			t0 = t0 || QF(t1);
			if (!QI(t0))
			{
				// e.classname == "vr_limb_fountain" || e.classname == "vr_ar_debris" || e.classname == "vr_blow" ||
				t1 = QI(QCPP_SEQ(E(e)->classname, QSTR(57848, "vr_limb_fountain")));
			}
			t0 = t0 || QF(t1);
			if (!QI(t0))
			{
				t1 = QI(QCPP_SEQ(E(e)->classname, QSTR(57979, "vr_ar_debris")));
			}
			t0 = t0 || QF(t1);
			if (!QI(t0))
			{
				t1 = QI(QCPP_SEQ(E(e)->classname, QSTR(54352, "vr_blow")));
			}
			t0 = t0 || QF(t1);
			if (!QI(t0))
			{
				// e.classname == "bullethole" || e.classname == "vr_wornpack")
				t1 = QI(QCPP_SEQ(E(e)->classname, QSTR(62105, "bullethole")));
			}
			t0 = t0 || QF(t1);
			if (!QI(t0))
			{
				t1 = QI(QCPP_SEQ(E(e)->classname, QSTR(58772, "vr_wornpack")));
			}
			if (t0 || QF(t1))
			{
				// n = n + 1;
				n = n + 1.0f;
			}
			// }
		}
		e = QBUILTINI(qb::nextent, e);
	}
	// return n;
	return n;
}

// vr_arena_test.qc:1597
void VR_AT_GunBad (int e, int xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_GunBad, 3);
	// if(e.vr_at_gunbad == 1) { return; }
	if (E(e)->vr_at_gunbad == 1.0f)
	{
		return;
	}
	// e.vr_at_gunbad = 1;
	Ent (e).set (&qfields::vr_at_gunbad, 1.0f);
	// vr_at6_gunbad = vr_at6_gunbad + 1;
	G->vr_at6_gunbad = G->vr_at6_gunbad + 1.0f;
	// if(vr_at6_gunbad <= 8)
	if (G->vr_at6_gunbad <= 8.0f)
	{
		// xWhy));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74484, "arena: t6 broken gun #%g: %s %s at %v: %s;"), G->vr_at6_gunbad, E(e)->classname.bits (), E(e)->netname.bits (), E(e)->origin, xWhy));
		// dprint(sprintf(" owner %s (health %g), alpha %g, fade %g, flags %g, solid %g, movetype %g;", e.owner.classname,
		// e.owner.health, e.alpha, e.vr_drop_fade, e.flags, e.solid, e.movetype));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74485, " owner %s (health %g), alpha %g, fade %g, flags %g, solid %g..."), E(E(e)->owner)->classname.bits (), E(E(e)->owner)->health, E(e)->alpha, E(e)->vr_drop_fade, E(e)->flags, E(e)->solid, E(e)->movetype));
		// dprint(sprintf(" nextthink in %g, born %g, now %g\n", e.nextthink - time, e.vr_drop_born, time));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74486, " nextthink in %g, born %g, now %g\n"), E(e)->nextthink - G->time, E(e)->vr_drop_born, G->time));
	}
	// };
}

// vr_arena_test.qc:1612
void VR_AT_GunScan ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_GunScan, 4);
	float t1 = F(87717); // (read before written on a path: the VM's slot)
	int t2 = I(87718); // (read before written on a path: the VM's slot)
	int t3 = I(87719); // (read before written on a path: the VM's slot)
	int e, g_, t0;
	// for(e = find(world, classname, "thrown_weapon"); e; e = find(e, classname, "thrown_weapon"))
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.model == "") { continue; }
		if (QCPP_SEQ(E(e)->model, QSTR(53425, "")))
		{
			// vr_at6_gunscans = vr_at6_gunscans + 1;
		}
		else
		{
			G->vr_at6_gunscans = G->vr_at6_gunscans + 1.0f;
			// if(e.vr_drop_fade)
			if (E(e)->vr_drop_fade != 0.0f)
			{
				// if(time > e.vr_drop_fade + VR_DROPCAP_FADE + 0.5) { VR_AT_GunBad(e, "its fade stalled"); }
				if (G->time > ((E(e)->vr_drop_fade + G->VR_RAGDOLL_LETGO_SPARE_) + 0.5f))
				{
					qc::VR_AT_GunBad(e, QSTR(74487, "its fade stalled"));
				}
				// continue;
				// if(e.carry_player == world && e.fg_state == 0 && (e.solid == SOLID_NOT || e.handtouch != wpnthrow_handtouch))
			}
			else
			{
				t0 = QI(E(e)->carry_player == G->world);
				if (t0)
				{
					t1 = E(e)->fg_state == 0.0f;
				}
				t0 = QI(QF(t0) && t1);
				if (t0)
				{
					t1 = E(e)->solid == G->cVR_OffHand;
					if (!QI(t1))
					{
						t2 = QI(E(e)->handtouch != G->wpnthrow_handtouch);
					}
					t1 = t1 || QF(t2);
				}
				if (QF(t0) && t1)
				{
					// VR_AT_GunBad(e, "not to be taken (no hand touch or force grab), not fading");
					qc::VR_AT_GunBad(e, QSTR(74488, "not to be taken (no hand touch or force grab), not fading"));
				}
				// if(e.vr_rigid && e.carry_player == world && !VR_AxeStick_IsStuck(e) && !physicsdamp(e, '0 0 0', 1, 1, 0, '0 0 0'))
				t0 = QI(E(e)->vr_rigid);
				t1 = QF(t0) != 0.0f;
				if (QI(t1))
				{
					t1 = E(e)->carry_player == G->world;
				}
				t0 = QI(QF(t0) && t1);
				if (t0)
				{
					t1 = !qc::VR_AxeStick_IsStuck(e);
				}
				t0 = QI(QF(t0) && t1);
				if (t0)
				{
					t1 = !QBUILTINF(qb::physicsdamp, e, glm::vec3(0.0f, 0.0f, 0.0f), 1.0f, 1.0f, 0.0f, glm::vec3(0.0f, 0.0f, 0.0f));
				}
				if (QF(t0) && t1)
				{
					// if(e.vr_at_gunbad == 0) { e.vr_at_gunbad = 2; }
					if (E(e)->vr_at_gunbad == 0.0f)
					{
						Ent (e).set (&qfields::vr_at_gunbad, 2.0f);
						// else if(e.vr_at_gunbad >= 2) { e.vr_at_gunbad = e.vr_at_gunbad + 1; }
					}
					else if (E(e)->vr_at_gunbad >= 2.0f)
					{
						t1 = QF(QCPP_ADDRESS(e, fld::vr_at_gunbad, 755594));
						QCPP_STOREP(QI(t1), QI(E(e)->vr_at_gunbad + 1.0f));
					}
					// if(e.vr_at_gunbad >= 4) { VR_AT_GunBad(e, "no rigid body"); }
					if (E(e)->vr_at_gunbad >= 4.0f)
					{
						qc::VR_AT_GunBad(e, QSTR(74489, "no rigid body"));
					}
					// else if(e.vr_at_gunbad >= 2)
				}
				else if (E(e)->vr_at_gunbad >= 2.0f)
				{
					// e.vr_at_gunbad = 0;
					Ent (e).set (&qfields::vr_at_gunbad, 0.0f);
				}
				// }
			}
		}
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(53762, "thrown_weapon"));
	}
	// for(e = find(world, classname, "vr_ag_weapon"); e; e = find(e, classname, "vr_ag_weapon"))
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(54163, "vr_ag_weapon"));
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// vr_at6_gunscans = vr_at6_gunscans + 1;
		G->vr_at6_gunscans = G->vr_at6_gunscans + 1.0f;
		// entity g = e.owner;
		g_ = E(e)->owner.ofs ();
		// if(e.model != "" && (g == world || (g.vr_ag_prop != e && g.vr_ag_prop2 != e)))
		t0 = QI(QCPP_SNE(E(e)->model, QSTR(53425, "")));
		if (t0)
		{
			t1 = g_ == G->world.ofs ();
			if (!QI(t1))
			{
				t2 = QI(E(g_)->vr_ag_prop.ofs () != e);
				if (t2)
				{
					t3 = QI(E(g_)->vr_ag_prop2.ofs () != e);
				}
				t2 = QI(QF(t2) && QF(t3));
			}
			t1 = t1 || QF(t2);
		}
		if (QF(t0) && t1)
		{
			// VR_AT_GunBad(e, "a foe's held weapon its holder no longer holds");
			qc::VR_AT_GunBad(e, QSTR(74490, "a foe's held weapon its holder no longer holds"));
		}
		// }
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(54163, "vr_ag_weapon"));
	}
	// };
}

// vr_arena_test.qc:1660
float VR_AT6_KillOne (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT6_KillOne, 1);
	float mode, ternary, t0, t1;
	int p, e, next;
	// entity p = VR_PlayerAlive();
	p = qc::VR_PlayerAlive();
	// if(p == world) { return 0; }
	if (p == G->world.ofs ())
	{
		return 0.0f;
	}
	// entity e = findflags(world, ar_slot, xWave);
	e = QBUILTINI(qb::findflags, G->world, fld::ar_slot, xWave);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// entity next = findflags(e, ar_slot, xWave);
		next = QBUILTINI(qb::findflags, e, fld::ar_slot, xWave);
		// if(e.health > 0 && e.takedamage && e.ar_slot == xWave && time >= e.vr_at6_spare)
		t1 = E(e)->takedamage;
		t0 = (E(e)->health > 0.0f) && t1;
		if (QI(t0))
		{
			t1 = E(e)->ar_slot == xWave;
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = G->time >= E(e)->vr_at6_spare;
		}
		if (t0 && t1)
		{
			// vr_at6_blows = vr_at6_blows + 1;
			G->vr_at6_blows = G->vr_at6_blows + 1.0f;
			// float mode = VR_ARENA_Mod(vr_at6_blows, 3);
			mode = qc::VR_ARENA_Mod(G->vr_at6_blows, 3.0f);
			// if(mode == 2 && e.vr_ag_prop && !e.vr_at6_spare)
			t1 = E(e)->vr_ag_prop.bits ();
			t0 = (mode == 2.0f) && t1;
			if (QI(t0))
			{
				t1 = !E(e)->vr_at6_spare;
			}
			if (t0 && t1)
			{
				// makevectors(e.angles);
				QBUILTIN(qb::makevectors, E(e)->angles);
				// VR_AG_Disarm(e, v_right * crandom() - v_forward, 150, "the soak's blow");
				F(OFS_RETURN) = qc::crandom();
				qc::VR_AG_Disarm(e, (G->v_right * F(OFS_RETURN)) - G->v_forward, 150.0f, QSTR(74491, "the soak's blow"));
				// e.vr_at6_spare = time + AR_T6_SPARE;
				Ent (e).set (&qfields::vr_at6_spare, G->time + G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
				// return 1;
				return 1.0f;
			}
			// T_Damage(e, p, p, e.health + (mode == 0 ? 100 : 1));
			t0 = E(e)->health;
			if (mode == 0.0f)
			{
				ternary = 100.0f;
			}
			else
			{
				ternary = 1.0f;
			}
			qc::T_Damage(e, p, p, t0 + ternary);
			// return 1;
			return 1.0f;
		}
		// e = next;
		e = next;
	}
	// }
	// return 0;
	return 0.0f;
}

// vr_arena_test.qc:1687
void VR_AT6_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT6_Begin, 5);
	// vr_at6_gunbad = 0;
	G->vr_at6_gunbad = 0.0f;
	// vr_at6_blows = 0;
	G->vr_at6_blows = 0.0f;
	// vr_at6_gunscans = 0;
	G->vr_at6_gunscans = 0.0f;
	// vr_at6_delay = cvar_hget(cvarh_vr_arena_wave_rest);
	F(OFS_PARM0) = G->cvarh_vr_arena_wave_rest;
	QCPP_BUILTIN(755722, 1, 241); // cvar_hget
	G->vr_at6_delay = F(OFS_RETURN);
	// cvar_set("vr_arena_wave_rest", "1");
	I(OFS_PARM0) = QSTR(51590, "vr_arena_wave_rest");
	I(OFS_PARM1) = QSTR(54853, "1");
	QCPP_BUILTIN(755726, 2, 49); // cvar_set
	// cvar_set("vr_arena_countdown", "0"); // (the soak: no countdown either; VR_AT_End puts it back)
	I(OFS_PARM0) = QSTR(51566, "vr_arena_countdown");
	I(OFS_PARM1) = QSTR(53525, "0");
	QCPP_BUILTIN(755729, 2, 49); // cvar_set
	// cvar_set("vr_arena_wave_size", "1.75"); // (the default's bigger waves: the soak is bounded with them)
	I(OFS_PARM0) = QSTR(51591, "vr_arena_wave_size");
	I(OFS_PARM1) = QSTR(74492, "1.75");
	QCPP_BUILTIN(755732, 2, 49); // cvar_set
	// vr_at6_wave = ar_wave;
	G->vr_at6_wave = G->ar_wave;
	// vr_at6_e0 = 0;
	G->vr_at6_e0 = 0.0f;
	// vr_at6_lo0 = 100000;
	G->vr_at6_lo0 = 100000.0f;
	// vr_at6_lo1 = 100000;
	G->vr_at6_lo1 = 100000.0f;
	// vr_at6_peak = 0;
	G->vr_at6_peak = 0.0f;
	// vr_at6_long = 0;
	G->vr_at6_long = 0.0f;
	// vr_at_until = time + 400;
	G->vr_at_until = G->time + 400.0f;
	// dprint(sprintf("arena: test 6 soak to wave %g\n", AR_T6_WAVES));
	I(OFS_PARM0) = QSTR(74493, "arena: test 6 soak to wave %g\n");
	F(OFS_PARM1) = G->FL_MONSTER_;
	QCPP_BUILTIN(755742, 2, 65); // sprintf
	F(OFS_PARM0) = F(OFS_RETURN);
	QCPP_BUILTIN(755744, 1, 22); // dprint
	// }
}

// vr_arena_test.qc:1706
void VR_AT6_Finish ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT6_Finish, 1);
	float e1, d1, waves, span, grow, on, t0, t1;
	int pl, w;
	// float e1 = VR_AT6_Edicts();
	e1 = qc::VR_AT6_Edicts();
	// float d1 = VR_AT6_Drops();
	d1 = qc::VR_AT6_Drops();
	// float waves = ar_wave - vr_at6_w0;
	waves = G->ar_wave - G->vr_at6_w0;
	// float span = (AR_T6_WAVES - AR_T6_FROM) - (AR_T6_SPAN - 1);
	span = 13.0f;
	// float grow = vr_at6_lo1 - vr_at6_lo0;
	grow = G->vr_at6_lo1 - G->vr_at6_lo0;
	// vr_at6_d0, d1));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74494, "arena: t6 waves %g edicts %g -> %g (peak %g) drops %g -> %g\n"), waves, G->vr_at6_e0, e1, G->vr_at6_peak, G->vr_at6_d0, d1));
	// dprint(sprintf("arena: t6 floor %g -> %g over %g waves\n", vr_at6_lo0, vr_at6_lo1, span));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74495, "arena: t6 floor %g -> %g over %g waves\n"), G->vr_at6_lo0, G->vr_at6_lo1, span));
	// dprint(sprintf("arena: t6 bodies %g guns %g (stuck %g) longest wave %g s\n", VR_AT6_Bodies(),
	F(OFS_RETURN) = qc::VR_AT6_Bodies();
	// VR_AT6_CountClass("thrown_weapon"), VR_AT6_Stuck(), vr_at6_long));
	t0 = F(OFS_RETURN);
	t1 = qc::VR_AT6_CountClass(QSTR(53762, "thrown_weapon"));
	F(OFS_RETURN) = qc::VR_AT6_Stuck();
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74496, "arena: t6 bodies %g guns %g (stuck %g) longest wave %g s\n"), t0, t1, F(OFS_RETURN), G->vr_at6_long));
	// VR_AT6_Passing(FALSE), VR_AT6_Passing(TRUE)));
	F(OFS_RETURN) = qc::VR_AT6_Passing(G->cVR_OffHand);
	t0 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_AT6_Passing(G->TRUE_);
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74497, "arena: t6 left out of the floor at the end: %g passing, %g t..."), t0, F(OFS_RETURN)));
	// VR_AT_Check(ar_wave >= AR_T6_WAVES, "the soak reached its last wave");
	qc::VR_AT_Check(float(G->ar_wave >= G->FL_MONSTER_), QSTR(74498, "the soak reached its last wave"));
	// VR_AT_Check(vr_at6_long < AR_STALL, "no wave stalled");
	qc::VR_AT_Check(float(G->vr_at6_long < G->VR_GRENSHOT_KNOCK_MIN_), QSTR(74499, "no wave stalled"));
	// VR_AT_Check(grow <= AR_T6_LEAK * span, "the map grows no faster than a wave clear's drops");
	qc::VR_AT_Check(float(grow <= span), QSTR(74500, "the map grows no faster than a wave clear's drops"));
	// VR_AT_Check(VR_AT_LyingBodies() <= cvar_hget(cvarh_vr_arena_corpse_max), "no more bodies lie than vr_arena_corpse_max");
	F(OFS_RETURN) = qc::VR_AT_LyingBodies();
	t0 = F(OFS_RETURN);
	qc::VR_AT_Check(float(t0 <= qbi::cvar_hget(G->cvarh_vr_arena_corpse_max)), QSTR(74501, "no more bodies lie than vr_arena_corpse_max"));
	// VR_AT_Check(VR_AT_FoeGuns() <= cvar_hget(cvarh_vr_arena_gun_max), "no more of the foes' guns lie than vr_arena_gun_max");
	F(OFS_RETURN) = qc::VR_AT_FoeGuns();
	t0 = F(OFS_RETURN);
	qc::VR_AT_Check(float(t0 <= qbi::cvar_hget(G->cvarh_vr_arena_gun_max)), QSTR(74502, "no more of the foes' guns lie than vr_arena_gun_max"));
	// VR_AT_Check(d1 <= AR_T6_DROPS * (cvar_hget(cvarh_vr_arena_item_waves) + 1), "a wave clear's drops go vr_arena_item_waves clears on");
	t0 = qbi::cvar_hget(G->cvarh_vr_arena_item_waves) + 1.0f;
	qc::VR_AT_Check(float(d1 <= (G->AID_LAVA_NAILS_ * t0)), QSTR(74503, "a wave clear's drops go vr_arena_item_waves clears on"));
	// vr_dropcap_mended));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74504, "arena: t6 gun scan: %g weapons scanned, %g broken, %g fades ..."), G->vr_at6_gunscans, G->vr_at6_gunbad, G->vr_dropcap_mended));
	// entity pl = VR_PlayerAlive();
	pl = qc::VR_PlayerAlive();
	// entity w = CreateThrownWeapon(pl, WID_SHOTGUN, 0, world, pl.origin + '64 0 16', '0 0 0', '0 0 0', '0 0 0', FALSE, FALSE, 0);
	F(54559) = G->cVR_OffHand;
	F(54562) = G->cVR_OffHand;
	F(54605) = 0.0f;
	w = QCALLI(qc::CreateThrownWeapon, pl, 4.0f, 0.0f, G->world, E(pl)->origin + glm::vec3(64.0f, 0.0f, 16.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// VR_EnemyWeapons_Fade(w);
	qc::VR_EnemyWeapons_Fade(w);
	// w.think = SUB_Null;
	Ent (w).set (&qfields::think, G->SUB_Null);
	// VR_EnemyWeapons_MendFades();
	qc::VR_EnemyWeapons_MendFades();
	// float on = w.think == VR_EnemyWeapons_FadeThink;
	on = E(w)->think == G->VR_EnemyWeapons_FadeThink;
	// w.think = SUB_Null;
	Ent (w).set (&qfields::think, G->SUB_Null);
	// w.vr_drop_fade = time - 5;
	Ent (w).set (&qfields::vr_drop_fade, G->time - 5.0f);
	// VR_EnemyWeapons_MendFades();
	qc::VR_EnemyWeapons_MendFades();
	// VR_AT_Check(on && !VR_AT_Live(w), "a stopped gun fade is taken up again, a long overdue one removed");
	t0 = on != 0.0f;
	if (QI(t0))
	{
		t0 = !qc::VR_AT_Live(w);
	}
	qc::VR_AT_Check(float(on && t0), QSTR(74508, "a stopped gun fade is taken up again, a long overdue one rem..."));
	// VR_AT_Check(vr_at6_gunscans > 0 && vr_at6_gunbad == 0, "no broken guns (no body, not to be taken, a stalled fade, an orphaned held one)");
	qc::VR_AT_Check(float(float(G->vr_at6_gunscans > 0.0f) && float(G->vr_at6_gunbad == 0.0f)), QSTR(74509, "no broken guns (no body, not to be taken, a stalled fade, an..."));
	// cvar_set("vr_arena_wave_rest", ftos(vr_at6_delay));
	QBUILTIN(qb::ftos, G->vr_at6_delay);
	QBUILTIN(qb::cvar_set, QSTR(51590, "vr_arena_wave_rest"), F(OFS_RETURN));
	// VR_AT_End();
	qc::VR_AT_End();
	// }
}

// vr_arena_test.qc:1747
void VR_AT6_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT6_Frame, 1);
	float t1 = F(77504); // (read before written on a path: the VM's slot)
	float n, passing, kept, net, t0, t2;
	// if(!ar_mgr) { VR_AT_Check(FALSE, "test 6 needs the arena (vrarena, or vr_arena 1)"); VR_AT6_Finish(); return; }
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check(G->cVR_OffHand, QSTR(74510, "test 6 needs the arena (vrarena, or vr_arena 1)"));
		qc::VR_AT6_Finish();
		return;
	}
	// if(ar_wave != vr_at6_wave) // (a new wave: count what the last one left)
	if (G->ar_wave != G->vr_at6_wave)
	{
		// vr_at6_wave = ar_wave;
		G->vr_at6_wave = G->ar_wave;
		// vr_at_until = time + 400;
		G->vr_at_until = G->time + 400.0f;
		// float n = VR_AT6_Edicts();
		n = qc::VR_AT6_Edicts();
		// if(n > vr_at6_peak) { vr_at6_peak = n; }
		if (n > G->vr_at6_peak)
		{
			G->vr_at6_peak = n;
		}
		// if(ar_wave == AR_T6_FROM) { vr_at6_e0 = n; vr_at6_d0 = VR_AT6_Drops(); vr_at6_w0 = ar_wave; }
		if (G->ar_wave == G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)
		{
			G->vr_at6_e0 = n;
			G->vr_at6_d0 = qc::VR_AT6_Drops();
			G->vr_at6_w0 = G->ar_wave;
		}
		// float passing = VR_AT6_Passing(FALSE);
		passing = qc::VR_AT6_Passing(G->cVR_OffHand);
		// float kept = VR_AT6_Passing(TRUE);
		kept = qc::VR_AT6_Passing(G->TRUE_);
		// float net = n - VR_AT6_Drops() - passing - kept;
		t0 = n - qc::VR_AT6_Drops();
		net = (t0 - passing) - kept;
		// if((ar_wave >= AR_T6_FROM && ar_wave < AR_T6_FROM + AR_T6_SPAN) || ar_wave > AR_T6_WAVES - AR_T6_SPAN)
		t0 = (G->ar_wave >= G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) && (G->ar_wave < 20.0f);
		if (t0 || (G->ar_wave > 28.0f))
		{
			// net, passing, kept));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74511, "arena: t6 wave %g: %g staying (left out: %g passing, %g the ..."), G->ar_wave, net, passing, kept));
		}
		// if(ar_wave >= AR_T6_FROM && ar_wave < AR_T6_FROM + AR_T6_SPAN && net < vr_at6_lo0) { vr_at6_lo0 = net; }
		t0 = (G->ar_wave >= G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) && (G->ar_wave < 20.0f);
		if (t0 && (net < G->vr_at6_lo0))
		{
			G->vr_at6_lo0 = net;
		}
		// if(ar_wave > AR_T6_WAVES - AR_T6_SPAN && net < vr_at6_lo1) { vr_at6_lo1 = net; }
		t1 = net < G->vr_at6_lo1;
		if ((G->ar_wave > 28.0f) && t1)
		{
			G->vr_at6_lo1 = net;
		}
		// if(VR_ARENA_Mod(ar_wave, 4) == 0)
		t0 = qc::VR_ARENA_Mod(G->ar_wave, 4.0f) == 0.0f;
		if (QI(t0))
		{
			// VR_AT6_Drops(), VR_AT6_Bodies(), VR_AT6_CountClass("thrown_weapon"), VR_AT6_Stuck(), ar_score));
			t0 = qc::VR_AT6_Drops();
			F(OFS_RETURN) = qc::VR_AT6_Bodies();
			t1 = F(OFS_RETURN);
			t2 = qc::VR_AT6_CountClass(QSTR(53762, "thrown_weapon"));
			F(OFS_RETURN) = qc::VR_AT6_Stuck();
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74512, "arena: t6 wave %g edicts %g drops %g bodies %g guns %g (stuc..."), G->ar_wave, n, t0, t1, t2, F(OFS_RETURN), G->ar_score));
			// localcmd("vr_physics_mem\n"); // (Box3D's memory as the soak goes: its contact manifolds' pools, MP_PLAN B21)
			QBUILTIN(qb::localcmd, QSTR(74513, "vr_physics_mem\n"));
		}
		// if(ar_wave >= AR_T6_WAVES) { VR_AT6_Finish(); return; }
		if (G->ar_wave >= G->FL_MONSTER_)
		{
			qc::VR_AT6_Finish();
			return;
		}
		// if(ar_wave >= 1 && time - ar_wave_at > vr_at6_long) { vr_at6_long = time - ar_wave_at; }
	}
	if (G->ar_wave >= 1.0f && (G->time - G->ar_wave_at) > G->vr_at6_long)
	{
		G->vr_at6_long = G->time - G->ar_wave_at;
	}
	// VR_AT_GunScan();
	qc::VR_AT_GunScan();
	// VR_AT6_KillOne(ar_wave);
	qc::VR_AT6_KillOne(G->ar_wave);
	// }
}

// vr_arena_test.qc:1796
int VR_AT7_Body ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT7_Body, 1);
	int b;
	// entity b = spawn();
	b = QBUILTINI(qb::spawn);
	// b.classname = "vr_at7_body";
	Ent (b).set (&qfields::classname, game::Str (QSTR(74514, "vr_at7_body")));
	// b.health = -10;
	Ent (b).set (&qfields::health, -10.0f);
	// b.ar_slot = -1;
	Ent (b).set (&qfields::ar_slot, -1.0f);
	// VR_ARENA_BodyDown(b);
	qc::VR_ARENA_BodyDown(b);
	// return b;
	return b;
}

// vr_arena_test.qc:1806
int VR_AT7_Drop (float xWave, int xModel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT7_Drop, 1);
	int d;
	// entity d = spawn();
	d = QBUILTINI(qb::spawn);
	// d.classname = "vr_at7_drop";
	Ent (d).set (&qfields::classname, game::Str (QSTR(74515, "vr_at7_drop")));
	// d.ar_drop = 1;
	Ent (d).set (&qfields::ar_drop, 1.0f);
	// d.ar_drop_wave = xWave;
	Ent (d).set (&qfields::ar_drop_wave, xWave);
	// d.model = xModel;
	Ent (d).set (&qfields::model, game::Str (xModel));
	// return d;
	return d;
}

// vr_arena_test.qc:1816
int VR_AT7_Gun (int xBy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT7_Gun, 2);
	int g_;
	// entity g = CreateThrownWeapon(xBy, WID_SHOTGUN, 0, WeaponInst_New(WeaponIdToBaseClipSize(WID_SHOTGUN)),
	I(OFS_RETURN) = qc::WeaponInst_New(qc::WeaponIdToBaseClipSize(4.0f));
	// xBy.origin + '0 0 24', '0 0 0', '0 0 0', '0 0 0', FALSE, FALSE, 0);
	F(54559) = G->cVR_OffHand;
	F(54562) = G->cVR_OffHand;
	F(54605) = 0.0f;
	g_ = QCALLI(qc::CreateThrownWeapon, xBy, 4.0f, 0.0f, F(OFS_RETURN), E(xBy)->origin + glm::vec3(0.0f, 0.0f, 24.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// return g;
	return g_;
}

// vr_arena_test.qc:1824
void VR_AT7_PutAway (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT7_PutAway, 2);
	// if(g != world && !g.vr_drop_fade) { VR_Carry_Forget(g); remove(g); }
	if (g_ != G->world.ofs () && !E(g_)->vr_drop_fade)
	{
		qc::VR_Carry_Forget(g_);
		QBUILTIN(qb::remove, g_);
	}
	// }
}

// vr_arena_test.qc:1830
void VR_AT7_Guns (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT7_Guns, 1);
	float g0, taken0, t1;
	int m, g1, g2, g3, gp, g4, g5, g6, t0;
	// float g0 = VR_AT_FoeGuns();
	g0 = qc::VR_AT_FoeGuns();
	// float taken0 = ar_mgr.ark_taken;
	taken0 = E(G->ar_mgr)->ark_taken;
	// ar_mgr.ark_taken = 0;
	Ent (G->ar_mgr).set (&qfields::ark_taken, 0.0f);
	// cvar_set("vr_arena_gun_max", ftos(g0 + 2));
	QBUILTIN(qb::ftos, g0 + 2.0f);
	QBUILTIN(qb::cvar_set, QSTR(51573, "vr_arena_gun_max"), F(OFS_RETURN));
	// entity m = spawn();
	m = QBUILTINI(qb::spawn);
	// m.classname = "vr_at7_foe";
	Ent (m).set (&qfields::classname, game::Str (QSTR(74516, "vr_at7_foe")));
	// m.flags = FL_MONSTER;
	Ent (m).set (&qfields::flags, G->FL_MONSTER_);
	// setorigin(m, p.origin);
	QBUILTIN(qb::setorigin, m, E(p)->origin);
	// entity g1 = VR_AT7_Gun(m);
	g1 = qc::VR_AT7_Gun(m);
	// entity g2 = VR_AT7_Gun(m);
	g2 = qc::VR_AT7_Gun(m);
	// VR_AT_Check(g1 != world && g2 != world, "guns: a foe's drop made");
	qc::VR_AT_Check(float(float(g1 != G->world.ofs ()) && float(g2 != G->world.ofs ())), QSTR(74517, "guns: a foe's drop made"));
	// if(g1 == world || g2 == world) { remove(m); ar_mgr.ark_taken = taken0; return; }
	if ((g1 == G->world.ofs ()) || (g2 == G->world.ofs ()))
	{
		QBUILTIN(qb::remove, m);
		Ent (G->ar_mgr).set (&qfields::ark_taken, taken0);
		return;
	}
	// VR_AT_Check(VR_EnemyWeapons_CountedIn(g1, TRUE), "guns: a foe's drop is counted");
	qc::VR_AT_Check(qc::VR_EnemyWeapons_CountedIn(g1, G->TRUE_), QSTR(74518, "guns: a foe's drop is counted"));
	// g1.fg_state = 1; // (pulled by a force grab: spared)
	Ent (g1).set (&qfields::fg_state, 1.0f);
	// entity g3 = VR_AT7_Gun(m);
	g3 = qc::VR_AT7_Gun(m);
	// VR_AT_Check(VR_AT_FoeGuns() == g0 + 2, "guns: past vr_arena_gun_max the oldest fades");
	F(OFS_RETURN) = qc::VR_AT_FoeGuns();
	qc::VR_AT_Check(float(F(OFS_RETURN) == (g0 + 2.0f)), QSTR(74519, "guns: past vr_arena_gun_max the oldest fades"));
	// VR_AT_Check(!g1.vr_drop_fade && g2.vr_drop_fade, "guns: one pulled is spared, the next oldest fades");
	t1 = E(g2)->vr_drop_fade;
	qc::VR_AT_Check(float(float(!E(g1)->vr_drop_fade) && t1), QSTR(74520, "guns: one pulled is spared, the next oldest fades"));
	// entity gp = VR_AT7_Gun(p);
	gp = qc::VR_AT7_Gun(p);
	// VR_AT_Check(!VR_EnemyWeapons_CountedIn(gp, TRUE), "guns: one the player dropped is never counted");
	qc::VR_AT_Check(float(!qc::VR_EnemyWeapons_CountedIn(gp, G->TRUE_)), QSTR(74521, "guns: one the player dropped is never counted"));
	// VR_AT_Check(VR_AT_FoeGuns() == g0 + 2 && !g3.vr_drop_fade, "guns: and takes nothing's place");
	F(OFS_RETURN) = qc::VR_AT_FoeGuns();
	t0 = QI(F(OFS_RETURN) == (g0 + 2.0f));
	if (t0)
	{
		t1 = !E(g3)->vr_drop_fade;
	}
	qc::VR_AT_Check(float(QF(t0) && t1), QSTR(74522, "guns: and takes nothing's place"));
	// ar_mgr.ark_taken = ARK_SPOIL;
	Ent (G->ar_mgr).set (&qfields::ark_taken, G->QVR_VRBITS0_OFFHAND_RELOADING_);
	// entity g4 = VR_AT7_Gun(m);
	g4 = qc::VR_AT7_Gun(m);
	// entity g5 = VR_AT7_Gun(m);
	g5 = qc::VR_AT7_Gun(m);
	// VR_AT_Check(VR_AT_FoeGuns() == g0 + 4 && !g3.vr_drop_fade, "guns: Spoils keeps twice vr_arena_gun_max");
	F(OFS_RETURN) = qc::VR_AT_FoeGuns();
	t0 = QI(F(OFS_RETURN) == (g0 + 4.0f));
	if (t0)
	{
		t1 = !E(g3)->vr_drop_fade;
	}
	qc::VR_AT_Check(float(QF(t0) && t1), QSTR(74523, "guns: Spoils keeps twice vr_arena_gun_max"));
	// ar_mgr.ark_taken = 0;
	Ent (G->ar_mgr).set (&qfields::ark_taken, 0.0f);
	// entity g6 = VR_AT7_Gun(m);
	g6 = qc::VR_AT7_Gun(m);
	// VR_AT_Check(VR_AT_FoeGuns() == g0 + 2 && !g1.vr_drop_fade, "guns: Spoils gone, the cap is vr_arena_gun_max again");
	F(OFS_RETURN) = qc::VR_AT_FoeGuns();
	t0 = QI(F(OFS_RETURN) == (g0 + 2.0f));
	if (t0)
	{
		t1 = !E(g1)->vr_drop_fade;
	}
	qc::VR_AT_Check(float(QF(t0) && t1), QSTR(74524, "guns: Spoils gone, the cap is vr_arena_gun_max again"));
	// g1.fg_state = 0;
	Ent (g1).set (&qfields::fg_state, 0.0f);
	// VR_AT7_PutAway(g1); VR_AT7_PutAway(g2); VR_AT7_PutAway(g3); VR_AT7_PutAway(g4); VR_AT7_PutAway(g5); VR_AT7_PutAway(g6);
	qc::VR_AT7_PutAway(g1);
	qc::VR_AT7_PutAway(g2);
	qc::VR_AT7_PutAway(g3);
	qc::VR_AT7_PutAway(g4);
	qc::VR_AT7_PutAway(g5);
	qc::VR_AT7_PutAway(g6);
	// VR_AT7_PutAway(gp);
	qc::VR_AT7_PutAway(gp);
	// remove(m);
	QBUILTIN(qb::remove, m);
	// ar_mgr.ark_taken = taken0;
	Ent (G->ar_mgr).set (&qfields::ark_taken, taken0);
	// }
}

// vr_arena_test.qc:1871
void VR_AT7_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT7_Begin, 1);
	float n0, t0, t1;
	int p, d3;
	// if(!ar_mgr) { VR_AT_Check(FALSE, "test 7 needs the arena (vrarena, or vr_arena 1)"); VR_AT_End(); return; }
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check(G->cVR_OffHand, QSTR(74525, "test 7 needs the arena (vrarena, or vr_arena 1)"));
		qc::VR_AT_End();
		return;
	}
	// entity p = VR_PlayerAlive();
	p = qc::VR_PlayerAlive();
	// if(p == world) { VR_AT_Check(FALSE, "test 7 needs a player"); VR_AT_End(); return; }
	if (p == G->world.ofs ())
	{
		qc::VR_AT_Check(G->cVR_OffHand, QSTR(74526, "test 7 needs a player"));
		qc::VR_AT_End();
		return;
	}
	// VR_AT7_Guns(p);
	qc::VR_AT7_Guns(p);
	// float n0 = VR_AT_LyingBodies();
	n0 = qc::VR_AT_LyingBodies();
	// cvar_set("vr_arena_corpse_fade", "2");
	QBUILTIN(qb::cvar_set, QSTR(51564, "vr_arena_corpse_fade"), QSTR(54925, "2"));
	// cvar_set("vr_arena_corpse_max", ftos(n0 + 3));
	QBUILTIN(qb::ftos, n0 + 3.0f);
	QBUILTIN(qb::cvar_set, QSTR(51565, "vr_arena_corpse_max"), F(OFS_RETURN));
	// vr_at7_held0 = p.mainhand_held;
	G->vr_at7_held0 = E(p)->mainhand_held;
	// vr_at7_b0 = VR_AT7_Body();
	G->vr_at7_b0 = Ent (qc::VR_AT7_Body());
	// VR_Hand_Take(p, cVR_MainHand, vr_at7_b0); // (a hand on it)
	qc::VR_Hand_Take(p, G->TRUE_, G->vr_at7_b0.ofs ());
	// vr_at7_b1 = VR_AT7_Body();
	G->vr_at7_b1 = Ent (qc::VR_AT7_Body());
	// vr_at7_b2 = VR_AT7_Body();
	G->vr_at7_b2 = Ent (qc::VR_AT7_Body());
	// vr_at7_b3 = VR_AT7_Body();
	G->vr_at7_b3 = Ent (qc::VR_AT7_Body());
	// VR_AT_Check(VR_AT_LyingBodies() == n0 + 3, "bodies: past vr_arena_corpse_max the oldest fades");
	F(OFS_RETURN) = qc::VR_AT_LyingBodies();
	qc::VR_AT_Check(float(F(OFS_RETURN) == (n0 + 3.0f)), QSTR(74527, "bodies: past vr_arena_corpse_max the oldest fades"));
	// VR_AT_Check(VR_ARENA_BodyLies(vr_at7_b0) && !VR_ARENA_BodyLies(vr_at7_b1),
	t0 = qc::VR_ARENA_BodyLies(G->vr_at7_b0.ofs ());
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = !qc::VR_ARENA_BodyLies(G->vr_at7_b1.ofs ());
	}
	// "bodies: one held is kept, the next oldest fades");
	qc::VR_AT_Check(float(t0 && t1), QSTR(74528, "bodies: one held is kept, the next oldest fades"));
	// VR_AT_Check(vr_at7_b2.ar_expire >= time + 1.5 - 0.01 && vr_at7_b2.ar_expire <= time + 2.5 + 0.01,
	t1 = (G->time + 1.5f) - 0.00999999978f;
	t0 = E(G->vr_at7_b2)->ar_expire >= t1;
	if (QI(t0))
	{
		t1 = E(G->vr_at7_b2)->ar_expire <= ((G->time + 2.5f) + 0.00999999978f);
	}
	// "bodies: one's time is vr_arena_corpse_fade give or take a quarter");
	qc::VR_AT_Check(float(t0 && t1), QSTR(74529, "bodies: one's time is vr_arena_corpse_fade give or take a qu..."));
	// cvar_set("vr_arena_corpse_max", "0");
	QBUILTIN(qb::cvar_set, QSTR(51565, "vr_arena_corpse_max"), QSTR(53525, "0"));
	// vr_at7_b4 = VR_AT7_Body();
	G->vr_at7_b4 = Ent (qc::VR_AT7_Body());
	// vr_at7_b4.vr_corpse = 1; // (still dying)
	Ent (G->vr_at7_b4).set (&qfields::vr_corpse, 1.0f);
	// vr_at7_b5 = VR_AT7_Body();
	G->vr_at7_b5 = Ent (qc::VR_AT7_Body());
	// vr_at7_b5.fg_state = 1;  // (pulled by a force grab)
	Ent (G->vr_at7_b5).set (&qfields::fg_state, 1.0f);
	// cvar_set("vr_arena_item_waves", "2");
	QBUILTIN(qb::cvar_set, QSTR(51574, "vr_arena_item_waves"), QSTR(54925, "2"));
	// vr_at7_d1 = VR_AT7_Drop(1, "progs/w_medkit.mdl");
	G->vr_at7_d1 = Ent (qc::VR_AT7_Drop(1.0f, QSTR(74530, "progs/w_medkit.mdl")));
	// vr_at7_d2 = VR_AT7_Drop(2, "progs/w_medkit.mdl");
	G->vr_at7_d2 = Ent (qc::VR_AT7_Drop(2.0f, QSTR(74530, "progs/w_medkit.mdl")));
	// entity d3 = VR_AT7_Drop(2, "");
	d3 = qc::VR_AT7_Drop(2.0f, QSTR(53425, ""));
	// vr_at7_d4 = VR_AT7_Drop(1, "progs/w_medkit.mdl");
	G->vr_at7_d4 = Ent (qc::VR_AT7_Drop(1.0f, QSTR(74530, "progs/w_medkit.mdl")));
	// vr_at7_d4.fg_state = 1;
	Ent (G->vr_at7_d4).set (&qfields::fg_state, 1.0f);
	// VR_ARENA_DropsExpire(3);
	qc::VR_ARENA_DropsExpire(3.0f);
	// VR_AT_Check(!VR_AT_Live(d3), "drops: one picked up goes at the next clear");
	qc::VR_AT_Check(float(!qc::VR_AT_Live(d3)), QSTR(74531, "drops: one picked up goes at the next clear"));
	// VR_AT_Check(vr_at7_d1.ar_expiring && !vr_at7_d2.ar_expiring, "drops: two clears old they fade, one clear old not");
	t0 = E(G->vr_at7_d1)->ar_expiring;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = !E(G->vr_at7_d2)->ar_expiring;
	}
	qc::VR_AT_Check(float(t0 && t1), QSTR(74532, "drops: two clears old they fade, one clear old not"));
	// vr_at_step = 1;
	G->vr_at_step = 1.0f;
	// vr_at_until = time + 20;
	G->vr_at_until = G->time + 20.0f;
	// dprint("arena: test 7 cleanup\n");
	QBUILTIN(qb::dprint, QSTR(74533, "arena: test 7 cleanup\n"));
	// }
}

// vr_arena_test.qc:1914
void VR_AT7_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT7_Frame, 1);
	float t0, t1;
	int p;
	// entity p = VR_PlayerAlive();
	p = qc::VR_PlayerAlive();
	// if(vr_at_step == 1)
	if (G->vr_at_step == 1.0f)
	{
		// if(p) { VR_Hand_Take(p, cVR_MainHand, vr_at7_b0); } // (held: taken again every beat, as a held ragdoll's limb is)
		if (p)
		{
			qc::VR_Hand_Take(p, G->TRUE_, G->vr_at7_b0.ofs ());
		}
		// VR_ARENA_Leftovers();
		qc::VR_ARENA_Leftovers();
		// if(VR_AT_Live(vr_at7_b1) || VR_AT_Live(vr_at7_b2) || VR_AT_Live(vr_at7_b3) || VR_AT_Live(vr_at7_d1)) { return; }
		t0 = qc::VR_AT_Live(G->vr_at7_b1.ofs ());
		if (!(t0 != 0.0f))
		{
			F(OFS_RETURN) = qc::VR_AT_Live(G->vr_at7_b2.ofs ());
		}
		if (((t0 || F(OFS_RETURN)) || qc::VR_AT_Live(G->vr_at7_b3.ofs ())) || qc::VR_AT_Live(G->vr_at7_d1.ofs ()))
		{
			return;
		}
		// VR_AT_Check(VR_AT_Live(vr_at7_b0) && vr_at7_b0.alpha == 0, "bodies: held, it outlives its time, seen whole");
		t0 = qc::VR_AT_Live(G->vr_at7_b0.ofs ());
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = E(G->vr_at7_b0)->alpha == 0.0f;
		}
		qc::VR_AT_Check(float(t0 && t1), QSTR(74534, "bodies: held, it outlives its time, seen whole"));
		// VR_AT_Check(VR_AT_Live(vr_at7_b5), "bodies: pulled by a force grab, it outlives its time");
		qc::VR_AT_Check(qc::VR_AT_Live(G->vr_at7_b5.ofs ()), QSTR(74535, "bodies: pulled by a force grab, it outlives its time"));
		// VR_AT_Check(VR_AT_Live(vr_at7_b4), "bodies: still dying, it outlives its time");
		qc::VR_AT_Check(qc::VR_AT_Live(G->vr_at7_b4.ofs ()), QSTR(74536, "bodies: still dying, it outlives its time"));
		// VR_AT_Check(VR_AT_Live(vr_at7_d4), "drops: pulled by a force grab, it outlives its time");
		qc::VR_AT_Check(qc::VR_AT_Live(G->vr_at7_d4.ofs ()), QSTR(74537, "drops: pulled by a force grab, it outlives its time"));
		// VR_AT_Check(VR_AT_Live(vr_at7_d2), "drops: one clear old, it lies on");
		qc::VR_AT_Check(qc::VR_AT_Live(G->vr_at7_d2.ofs ()), QSTR(74538, "drops: one clear old, it lies on"));
		// if(p) { VR_Hand_Take(p, cVR_MainHand, vr_at7_held0); }
		if (p)
		{
			qc::VR_Hand_Take(p, G->TRUE_, G->vr_at7_held0.ofs ());
		}
		// vr_at7_b5.fg_state = 0;
		Ent (G->vr_at7_b5).set (&qfields::fg_state, 0.0f);
		// vr_at7_d4.fg_state = 0;
		Ent (G->vr_at7_d4).set (&qfields::fg_state, 0.0f);
		// vr_at7_b4.vr_corpse = 2;
		Ent (G->vr_at7_b4).set (&qfields::vr_corpse, 2.0f);
		// vr_at7_let = time;
		G->vr_at7_let = G->time;
		// vr_at_step = 2;
		G->vr_at_step = 2.0f;
		// return;
		return;
	}
	// if(VR_AT_Live(vr_at7_b0) || VR_AT_Live(vr_at7_b5) || VR_AT_Live(vr_at7_b4) || VR_AT_Live(vr_at7_d4)) { return; }
	t0 = qc::VR_AT_Live(G->vr_at7_b0.ofs ());
	if (!(t0 != 0.0f))
	{
		F(OFS_RETURN) = qc::VR_AT_Live(G->vr_at7_b5.ofs ());
	}
	if (((t0 || F(OFS_RETURN)) || qc::VR_AT_Live(G->vr_at7_b4.ofs ())) || qc::VR_AT_Live(G->vr_at7_d4.ofs ()))
	{
		return;
	}
	// VR_AT_Check(time - vr_at7_let <= AR_HELD_GRACE + 0.1, "let go of, they fade out and go");
	qc::VR_AT_Check(float((G->time - G->vr_at7_let) <= 3.0999999f), QSTR(74540, "let go of, they fade out and go"));
	// remove(vr_at7_d2);
	QBUILTIN(qb::remove, G->vr_at7_d2);
	// VR_AT_End();
	qc::VR_AT_End();
	// }
}

// vr_arena_test.qc:1951
float VR_AT8_Bodies ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT8_Bodies, 3);
	float n;
	int e;
	// float n = 0;
	n = 0.0f;
	// entity e = nextent(world);
	e = QBUILTINI(qb::nextent, G->world);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(substring(e.classname, 0, 8) == "monster_" && e.health <= 0) { n = n + 1; }
		if (QCPP_SEQ(QBUILTINI(qb::substring, E(e)->classname.bits (), 0.0f, 8.0f), QSTR(57159, "monster_")) && E(e)->health <= 0.0f)
		{
			n = n + 1.0f;
		}
		// e = nextent(e);
		e = QBUILTINI(qb::nextent, e);
	}
	// }
	// return n;
	return n;
}

// vr_arena_test.qc:1963
void VR_AT8_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT8_Begin, 1);
	float n;
	int p, e, next;
	// if(ar_mgr) { VR_AT_Check(FALSE, "test 8 needs a map with no arena (e1m1)"); VR_AT_End(); return; }
	if (G->ar_mgr)
	{
		qc::VR_AT_Check(G->cVR_OffHand, QSTR(74541, "test 8 needs a map with no arena (e1m1)"));
		qc::VR_AT_End();
		return;
	}
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// if(p == world) { VR_AT_Check(FALSE, "test 8 needs a player"); VR_AT_End(); return; }
	if (p == G->world.ofs ())
	{
		qc::VR_AT_Check(G->cVR_OffHand, QSTR(74542, "test 8 needs a player"));
		qc::VR_AT_End();
		return;
	}
	// float n = 0;
	n = 0.0f;
	// entity e = findflags(world, flags, FL_MONSTER);
	e = QBUILTINI(qb::findflags, G->world, fld::flags, G->FL_MONSTER_);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// entity next = findflags(e, flags, FL_MONSTER);
		next = QBUILTINI(qb::findflags, e, fld::flags, G->FL_MONSTER_);
		// if(e.health > 0 && e.takedamage) { T_Damage(e, p, p, e.health + 1); n = n + 1; }
		if ((E(e)->health > 0.0f) && E(e)->takedamage)
		{
			qc::T_Damage(e, p, p, E(e)->health + 1.0f);
			n = n + 1.0f;
		}
		// e = next;
		e = next;
	}
	// }
	// VR_AT_Check(n > 0, "the map's monsters felled");
	qc::VR_AT_Check(float(n > 0.0f), QSTR(74543, "the map's monsters felled"));
	// vr_at8_n0 = -1;
	G->vr_at8_n0 = -1.0f;
	// vr_at8_t0 = time;
	G->vr_at8_t0 = G->time;
	// vr_at_until = time + AR_T8_WAIT + 10;
	G->vr_at_until = (G->time + G->VR_MELEE_JUMP_) + 10.0f;
	// dprint(sprintf("arena: test 8 felled %g monsters\n", n));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74544, "arena: test 8 felled %g monsters\n"), n));
	// }
}

// vr_arena_test.qc:1983
void VR_AT8_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT8_Frame, 2);
	float n1, marked, t0;
	int e;
	// if(vr_at8_n0 < 0) { vr_at8_n0 = VR_AT8_Bodies(); return; } // (a frame on: their deaths through)
	if (G->vr_at8_n0 < 0.0f)
	{
		G->vr_at8_n0 = qc::VR_AT8_Bodies();
		return;
	}
	// if(time < vr_at8_t0 + AR_T8_WAIT) { return; }
	if (G->time < (G->vr_at8_t0 + G->VR_MELEE_JUMP_))
	{
		return;
	}
	// float n1 = VR_AT8_Bodies();
	n1 = qc::VR_AT8_Bodies();
	// float marked = 0;
	marked = 0.0f;
	// entity e = nextent(world);
	e = QBUILTINI(qb::nextent, G->world);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.ar_expiring || e.ar_fell || e.ar_expire) { marked = marked + 1; }
		t0 = E(e)->ar_expiring;
		t0 = t0 || E(e)->ar_fell;
		if (t0 || E(e)->ar_expire)
		{
			marked = marked + 1.0f;
		}
		// e = nextent(e);
		e = QBUILTINI(qb::nextent, e);
	}
	// }
	// time - vr_at8_t0, marked));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74545, "arena: t8 bodies %g -> %g after %g s, marked by the arena's ..."), G->vr_at8_n0, n1, G->time - G->vr_at8_t0, marked));
	// VR_AT_Check(vr_at8_n0 > 0, "the felled monsters left bodies");
	qc::VR_AT_Check(float(G->vr_at8_n0 > 0.0f), QSTR(74546, "the felled monsters left bodies"));
	// VR_AT_Check(marked == 0, "off the arena the cleanup marks nothing");
	qc::VR_AT_Check(float(marked == 0.0f), QSTR(74547, "off the arena the cleanup marks nothing"));
	// VR_AT_End();
	qc::VR_AT_End();
	// }
}

// vr_arena_test.qc:2024
float VR_AT9_Wave (float i)
{
	const FnFrame frame (fnum::VR_AT9_Wave, 2);
	// if(i == 0) { return 1; }
	if (i == 0.0f)
	{
		return 1.0f;
	}
	// if(i == 1) { return 5; }
	if (i == 1.0f)
	{
		return 5.0f;
	}
	// if(i == 2) { return 10; }
	if (i == 2.0f)
	{
		return 10.0f;
	}
	// return 20;
	return 20.0f;
}

// vr_arena_test.qc:2033
void VR_AT9_Next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT9_Next, 2);
	// vr_at9_target = VR_AT9_Wave(vr_at9_n);
	F(OFS_PARM0) = G->vr_at9_n;
	QCPP_CALL(756517, 1, qct::VR_AT9_Wave);
	G->vr_at9_target = F(OFS_RETURN);
	// VR_ARENA_FastForward(vr_at9_target);
	F(OFS_PARM0) = G->vr_at9_target;
	QCPP_CALL(756520, 1, qct::VR_ARENA_FastForward);
	// vr_at9_peak = 0;
	G->vr_at9_peak = 0.0f;
	// vr_at9_kill = time + AR_T9_KILL;
	G->vr_at9_kill = G->time + G->FL_CLIENT_;
	// vr_at_until = time + 200;
	G->vr_at_until = G->time + 200.0f;
	// }
}

// vr_arena_test.qc:2042
void VR_AT9_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT9_Begin, 1);
	float t1 = F(87717); // (read before written on a path: the VM's slot)
	float i, w, n1, t0;
	// if(!ar_mgr) { VR_AT_Check(FALSE, "test 9 needs the arena (vrarena, or vr_arena 1)"); VR_AT_End(); return; }
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check(G->cVR_OffHand, QSTR(74548, "test 9 needs the arena (vrarena, or vr_arena 1)"));
		qc::VR_AT_End();
		return;
	}
	// for(i = 0; i < AR_T9_WAVES; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)) break;
		// float w = VR_AT9_Wave(i);
		w = qc::VR_AT9_Wave(i);
		// cvar_set("vr_arena_wave_size", "1");
		QBUILTIN(qb::cvar_set, QSTR(51591, "vr_arena_wave_size"), QSTR(54853, "1"));
		// VR_ARENA_Plan(w);
		qc::VR_ARENA_Plan(w);
		// float n1 = ar_plan_n;
		n1 = G->ar_plan_n;
		// cvar_set("vr_arena_wave_size", "1.75");
		QBUILTIN(qb::cvar_set, QSTR(51591, "vr_arena_wave_size"), QSTR(74492, "1.75"));
		// VR_ARENA_Plan(w);
		qc::VR_ARENA_Plan(w);
		// dprint(sprintf("arena: t9 table wave %g total %g (size 1: %g) pool %g\n", w, ar_plan_n, n1, VR_ARENA_Pool(w)));
		F(OFS_RETURN) = qc::VR_ARENA_Pool(w);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74549, "arena: t9 table wave %g total %g (size 1: %g) pool %g\n"), w, G->ar_plan_n, n1, F(OFS_RETURN)));
		// VR_AT_Check(ar_plan_n > n1, sprintf("wave %g is bigger at wave size 1.75 than at 1", w));
		t0 = G->ar_plan_n > n1;
		QBUILTIN(qb::sprintf, QSTR(74550, "wave %g is bigger at wave size 1.75 than at 1"), w);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// }
		i = i + 1.0f;
	}
	// VR_AT_Check(VR_ARENA_Pool(1) == 6 && VR_ARENA_Pool(5) == 7 && VR_ARENA_Pool(9) == 8 && VR_ARENA_Pool(20) == 8,
	t0 = qc::VR_ARENA_Pool(1.0f) == 6.0f;
	if (QI(t0))
	{
		t1 = qc::VR_ARENA_Pool(5.0f) == 7.0f;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = qc::VR_ARENA_Pool(9.0f) == 8.0f;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = qc::VR_ARENA_Pool(20.0f) == 8.0f;
	}
	// "the pool grows 6, 7, 8 and stops at the field's cap");
	qc::VR_AT_Check(float(t0 && t1), QSTR(74551, "the pool grows 6, 7, 8 and stops at the field's cap"));
	// cvar_set("vr_arena_alive_grow", "0");
	QBUILTIN(qb::cvar_set, QSTR(51557, "vr_arena_alive_grow"), QSTR(53525, "0"));
	// VR_AT_Check(VR_ARENA_Pool(20) == 6, "vr_arena_alive_grow 0: the pool never grows");
	qc::VR_AT_Check(float(qc::VR_ARENA_Pool(20.0f) == 6.0f), QSTR(74552, "vr_arena_alive_grow 0: the pool never grows"));
	// cvar_set("vr_arena_alive_grow", "4");
	QBUILTIN(qb::cvar_set, QSTR(51557, "vr_arena_alive_grow"), QSTR(54990, "4"));
	// VR_AT_SetSkill(0);
	qc::VR_AT_SetSkill(0.0f);
	// VR_AT_Check(VR_ARENA_Pool(1) == 4, "the pool at Easy is the difficulty's share of it (6 is 4)");
	qc::VR_AT_Check(float(qc::VR_ARENA_Pool(1.0f) == 4.0f), QSTR(74553, "the pool at Easy is the difficulty's share of it (6 is 4)"));
	// VR_AT_SetSkill(3);
	qc::VR_AT_SetSkill(3.0f);
	// VR_AT_Check(VR_ARENA_Pool(1) == 9, "the pool at Nightmare is the difficulty's share of it (6 is 9)");
	qc::VR_AT_Check(float(qc::VR_ARENA_Pool(1.0f) == 9.0f), QSTR(74554, "the pool at Nightmare is the difficulty's share of it (6 is ..."));
	// VR_ARENA_Plan(40);
	qc::VR_ARENA_Plan(40.0f);
	// dprint(sprintf("arena: t9 wave 40 at Nightmare plans %g\n", ar_plan_n));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74555, "arena: t9 wave 40 at Nightmare plans %g\n"), G->ar_plan_n));
	// VR_AT_Check(ar_plan_n < AR_PLAN_MAX, "a Nightmare wave 40 is planned whole, under the plan's cap");
	qc::VR_AT_Check(float(G->ar_plan_n < 40.0f), QSTR(74556, "a Nightmare wave 40 is planned whole, under the plan's cap"));
	// VR_AT_SetSkill(1);
	qc::VR_AT_SetSkill(1.0f);
	// vr_at9_n = 0;
	G->vr_at9_n = 0.0f;
	// VR_AT9_Next();
	qc::VR_AT9_Next();
	// dprint("arena: test 9 the wave flow\n");
	QBUILTIN(qb::dprint, QSTR(74557, "arena: test 9 the wave flow\n"));
	// }
}

// vr_arena_test.qc:2080
void VR_AT9_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT9_Frame, 2);
	float up, w, lo, t0, t1;
	// if(ar_wave != vr_at9_target) { return; } // (its jump: the wave has not begun yet)
	if (G->ar_wave != G->vr_at9_target)
	{
		return;
	}
	// float up = VR_ARENA_CountAlive();
	up = qc::VR_ARENA_CountAlive();
	// if(up > vr_at9_peak) { vr_at9_peak = up; }
	if (up > G->vr_at9_peak)
	{
		G->vr_at9_peak = up;
	}
	// if(VR_ARENA_Between()) // (the wave is over: its clear ran, the next one waits for its rest)
	t0 = qc::VR_ARENA_Between() != 0.0f;
	if (QI(t0))
	{
		// float w = ar_wave;
		w = G->ar_wave;
		// float lo = VR_ARENA_SkillTime(VR_ARENA_Opt_Gap(), AR_TICK);
		F(OFS_PARM0) = qc::VR_ARENA_Opt_Gap();
		F(OFS_PARM1) = G->cVR_Forcegrab_AfterFoe;
		QCPP_CALL(756644, 2, qct::VR_ARENA_SkillTime);
		lo = F(OFS_RETURN);
		// ar_plan_live, ar_wave_kills, ar_pool, ar_wave_peak, ar_gap_n));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74558, "arena: t9 wave %g total %g spawned %g felled %g pool %g peak..."), w, G->ar_plan_n, G->ar_plan_live, G->ar_wave_kills, G->ar_pool, G->ar_wave_peak, G->ar_gap_n));
		// lo, 2 * lo, time - ar_wave_at));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74559, "arena: t9 wave %g gap range %g..%g s (allowed %g..%g), took ..."), w, G->ar_gap_lo, G->ar_gap_hi, lo, 2.0f * lo, G->time - G->ar_wave_at));
		// VR_AT_Check(ar_plan_left == 0 && ar_plan_live == ar_plan_n, sprintf("wave %g put its whole plan in the field", w));
		t0 = (G->ar_plan_left == 0.0f) && (G->ar_plan_live == G->ar_plan_n);
		QBUILTIN(qb::sprintf, QSTR(74560, "wave %g put its whole plan in the field"), w);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT_Check(ar_wave_kills == ar_plan_n, sprintf("wave %g ended with every one of its foes felled", w));
		t0 = G->ar_wave_kills == G->ar_plan_n;
		QBUILTIN(qb::sprintf, QSTR(74561, "wave %g ended with every one of its foes felled"), w);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT_Check(ar_wave_peak <= ar_pool && vr_at9_peak <= ar_pool, sprintf("wave %g never had more up than its pool", w));
		t1 = G->vr_at9_peak <= G->ar_pool;
		t0 = (G->ar_wave_peak <= G->ar_pool) && t1;
		QBUILTIN(qb::sprintf, QSTR(74562, "wave %g never had more up than its pool"), w);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT_Check(ar_wave_peak >= min(ar_pool, ar_plan_n) - 1, sprintf("wave %g filled its pool (or nearly)", w));
		t0 = qbi::min_(G->ar_pool, G->ar_plan_n) - 1.0f;
		t0 = G->ar_wave_peak >= t0;
		QBUILTIN(qb::sprintf, QSTR(74563, "wave %g filled its pool (or nearly)"), w);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT_Check(time - ar_wave_at < AR_STALL, sprintf("wave %g ended, not stalled", w));
		t0 = (G->time - G->ar_wave_at) < G->VR_GRENSHOT_KNOCK_MIN_;
		QBUILTIN(qb::sprintf, QSTR(74564, "wave %g ended, not stalled"), w);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// if(ar_plan_n > VR_ARENA_Opt_Burst())
		F(OFS_RETURN) = qc::VR_ARENA_Opt_Burst();
		if (G->ar_plan_n > F(OFS_RETURN))
		{
			// VR_AT_Check(ar_gap_n >= 1, sprintf("wave %g trickled in after its burst", w));
			t0 = G->ar_gap_n >= 1.0f;
			QBUILTIN(qb::sprintf, QSTR(74565, "wave %g trickled in after its burst"), w);
			qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		}
		// if(ar_gap_n > 0)
		if (G->ar_gap_n > 0.0f)
		{
			// VR_AT_Check(ar_gap_lo >= lo - AR_T9_EPS && ar_gap_hi <= 2 * lo + AR_T9_EPS,
			t0 = G->ar_gap_lo >= (lo - G->VR_MELEE_FREE_GRIP_) && G->ar_gap_hi <= ((2.0f * lo) + G->VR_MELEE_FREE_GRIP_);
			// sprintf("wave %g's gaps are within vr_arena_spawn_gap's range", w));
			QBUILTIN(qb::sprintf, QSTR(74566, "wave %g's gaps are within vr_arena_spawn_gap's range"), w);
			qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		}
		// vr_at9_n = vr_at9_n + 1;
		G->vr_at9_n = G->vr_at9_n + 1.0f;
		// if(vr_at9_n >= AR_T9_WAVES) { VR_AT_End(); return; }
		if (G->vr_at9_n >= G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			qc::VR_AT_End();
			return;
		}
		// VR_AT9_Next();
		qc::VR_AT9_Next();
		// return;
		return;
	}
	// if(time >= vr_at9_kill && up > 0)
	if ((G->time >= G->vr_at9_kill) && (up > 0.0f))
	{
		// VR_AT_KillOne(ar_wave);
		qc::VR_AT_KillOne(G->ar_wave);
		// vr_at9_kill = time + AR_T9_KILL;
		G->vr_at9_kill = G->time + G->FL_CLIENT_;
	}
	// }
}

// vr_arena_test.qc:2132
float VR_AT10_Plates (float xMask)
{
	const FnFrame frame (fnum::VR_AT10_Plates, 2);
	float n, i, t0;
	// float n = 0;
	n = 0.0f;
	// for(i = 0; i < 10; i++) { if(xMask & VR_AgArmor_Bit(i)) { n = n + 1; } }
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < 10.0f)) break;
		t0 = (float)((int)xMask & (int)qc::VR_AgArmor_Bit(i));
		if (t0 != 0.0f)
		{
			n = n + 1.0f;
		}
		i = i + 1.0f;
	}
	// return n;
	return n;
}

// vr_arena_test.qc:2141
void VR_AT10_Cell (float xWave, float xBoss, float xBossWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT10_Cell, 2);
	float t1 = F(87717); // (read before written on a path: the VM's slot)
	float c, best, pcs, want, wtype, wpcs, ternary, n, okType, okMask, seenBest, k, share, ternary_77518, t0;
	int where, ternary_77516, ternary_77517;
	// float c = VR_ARENA_ArmourChance(xWave);
	c = qc::VR_ARENA_ArmourChance(xWave);
	// float best = VR_ARENA_ArmourBest(xWave);
	best = qc::VR_ARENA_ArmourBest(xWave);
	// float pcs = VR_ARENA_ArmourPieces(xWave);
	pcs = qc::VR_ARENA_ArmourPieces(xWave);
	// float want = c;
	want = c;
	// float wtype = 0;
	wtype = 0.0f;
	// float wpcs = pcs;
	wpcs = pcs;
	// if(xBoss) { want = c > 0 ? 1 : 0; wtype = min(3, best + 1); wpcs = min(10, pcs + AR_ARM_BOSS_PCS); }
	if (xBoss != 0.0f)
	{
		if (c > 0.0f)
		{
			ternary = 1.0f;
		}
		else
		{
			ternary = 0.0f;
		}
		want = ternary;
		wtype = qbi::min_(3.0f, best + 1.0f);
		wpcs = qbi::min_(10.0f, pcs + G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// else if(xBossWave && c > 0) { want = clamp(c + AR_ARM_GUARD, 0, AR_ARM_CAP); }
	}
	else if (xBossWave && (c > 0.0f))
	{
		want = qc::clamp(c + G->VR_PARRY_ROCK_, 0.0f, G->VR_SKEWER_HILT_);
	}
	// float n = 0;
	n = 0.0f;
	// float okType = TRUE;
	okType = G->TRUE_;
	// float okMask = TRUE;
	okMask = G->TRUE_;
	// float seenBest = FALSE;
	seenBest = 0.0f;
	// VR_ARENA_ArmourSeed(xWave);
	qc::VR_ARENA_ArmourSeed(xWave);
	// for(k = 0; k < AR_T10_N; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(k < G->GH_HOLD_SPEED_)) break;
		// VR_ARENA_ArmourRoll(xWave, xBoss, xBossWave);
		qc::VR_ARENA_ArmourRoll(xWave, xBoss, xBossWave);
		// if(ar_arm_type <= 0) { if(ar_arm_mask) { okMask = FALSE; } continue; }
		if (G->ar_arm_type <= 0.0f)
		{
			if (G->ar_arm_mask != 0.0f)
			{
				okMask = G->cVR_OffHand;
			}
			// n = n + 1;
		}
		else
		{
			n = n + 1.0f;
			// if(xBoss && ar_arm_type != wtype) { okType = FALSE; }
			if (xBoss && (G->ar_arm_type != wtype))
			{
				okType = G->cVR_OffHand;
			}
			// if(!xBoss && (ar_arm_type < 1 || ar_arm_type > best)) { okType = FALSE; }
			t0 = !xBoss;
			if (QI(t0))
			{
				t1 = (G->ar_arm_type < 1.0f) || (G->ar_arm_type > best);
			}
			if (t0 && t1)
			{
				okType = G->cVR_OffHand;
			}
			// if(ar_arm_type == best) { seenBest = TRUE; }
			if (G->ar_arm_type == best)
			{
				seenBest = G->TRUE_;
			}
			// if((ar_arm_mask & 3) != 3 || VR_AT10_Plates(ar_arm_mask) != wpcs) { okMask = FALSE; }
			t0 = (float)((int)G->ar_arm_mask & (int)3.0f) != 3.0f;
			if (!QI(t0))
			{
				t1 = qc::VR_AT10_Plates(G->ar_arm_mask) != wpcs;
			}
			if (t0 || t1)
			{
				okMask = G->cVR_OffHand;
			}
			// }
		}
		k = k + 1.0f;
	}
	// float share = n / AR_T10_N;
	share = n / G->GH_HOLD_SPEED_;
	// string where = sprintf("skill %g wave %g%s%s", VR_ARENA_SkillLevel(), xWave, xBoss ? " boss" : "", xBossWave ? " (boss wave)" : "");
	F(OFS_RETURN) = qc::VR_ARENA_SkillLevel();
	t1 = F(OFS_RETURN);
	if (xBoss != 0.0f)
	{
		ternary_77516 = QSTR(74568, " boss");
	}
	else
	{
		ternary_77516 = QSTR(53425, "");
	}
	if (xBossWave != 0.0f)
	{
		ternary_77517 = QSTR(74569, " (boss wave)");
	}
	else
	{
		ternary_77517 = QSTR(53425, "");
	}
	where = QBUILTINI(qb::sprintf, QSTR(74567, "skill %g wave %g%s%s"), t1, xWave, ternary_77516, ternary_77517);
	// dprint(sprintf("arena: t10 %s: chance %g got %g, best %g, plates %g\n", where, want, share, xBoss ? wtype : best, wpcs));
	if (xBoss != 0.0f)
	{
		ternary_77518 = wtype;
	}
	else
	{
		ternary_77518 = best;
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74570, "arena: t10 %s: chance %g got %g, best %g, plates %g\n"), where, want, share, ternary_77518, wpcs));
	// VR_AT_Check(fabs(share - want) <= AR_T10_TOL, sprintf("%s: %g armoured, the table says %g", where, share, want));
	t0 = qbi::fabs(share - want) <= G->ad_CINECAM_ANGLEBLEND;
	QBUILTIN(qb::sprintf, QSTR(74571, "%s: %g armoured, the table says %g"), where, share, want);
	qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	// VR_AT_Check(okType, sprintf("%s: every type within the table's (best %g)", where, best));
	QBUILTIN(qb::sprintf, QSTR(74572, "%s: every type within the table's (best %g)"), where, best);
	qc::VR_AT_Check(okType, QI(F(OFS_RETURN)));
	// VR_AT_Check(okMask, sprintf("%s: every armour the cuirass, the helmet and %g plates in all", where, wpcs));
	QBUILTIN(qb::sprintf, QSTR(74573, "%s: every armour the cuirass, the helmet and %g plates in al..."), where, wpcs);
	qc::VR_AT_Check(okMask, QI(F(OFS_RETURN)));
	// if(n > 0 && !xBoss && best > 1) { VR_AT_Check(seenBest, sprintf("%s: the best type turns up", where)); }
	t0 = (n > 0.0f) && (!xBoss);
	if (t0 && (best > 1.0f))
	{
		QBUILTIN(qb::sprintf, QSTR(74574, "%s: the best type turns up"), where);
		qc::VR_AT_Check(seenBest, QI(F(OFS_RETURN)));
	}
	// }
}

// vr_arena_test.qc:2185
void VR_AT10_Gates ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT10_Gates, 2);
	float t1 = F(87717); // (read before written on a path: the VM's slot)
	bool t0;
	// VR_AT_SetSkill(0);
	qc::VR_AT_SetSkill(0.0f);
	// VR_AT_Check(VR_ARENA_ArmourFrom() == 7, "Easy: armour from wave 7");
	qc::VR_AT_Check(float(qc::VR_ARENA_ArmourFrom() == 7.0f), QSTR(74575, "Easy: armour from wave 7"));
	// VR_AT_Check(VR_ARENA_ArmourBest(14) == 1 && VR_ARENA_ArmourBest(15) == 2 && VR_ARENA_ArmourBest(25) == 3, "Easy: yellow from 15, red from 25");
	t0 = qc::VR_ARENA_ArmourBest(14.0f) == 1.0f;
	if (t0)
	{
		t1 = qc::VR_ARENA_ArmourBest(15.0f) == 2.0f;
	}
	t0 = t0 && t1;
	if (t0)
	{
		t1 = qc::VR_ARENA_ArmourBest(25.0f) == 3.0f;
	}
	qc::VR_AT_Check(float(t0 && t1), QSTR(74576, "Easy: yellow from 15, red from 25"));
	// VR_AT_SetSkill(1);
	qc::VR_AT_SetSkill(1.0f);
	// VR_AT_Check(VR_ARENA_ArmourFrom() == 4, "Normal: armour from wave 4");
	qc::VR_AT_Check(float(qc::VR_ARENA_ArmourFrom() == 4.0f), QSTR(74577, "Normal: armour from wave 4"));
	// VR_AT_Check(VR_ARENA_ArmourChance(3) == 0 && fabs(VR_ARENA_ArmourChance(4) - 0.10) < 0.001 &&
	t0 = qc::VR_ARENA_ArmourChance(3.0f) == 0.0f;
	if (t0)
	{
		t1 = qbi::fabs(qc::VR_ARENA_ArmourChance(4.0f) - 0.100000001f) < 0.00100000005f;
	}
	t0 = t0 && t1;
	if (t0)
	{
		// fabs(VR_ARENA_ArmourChance(12) - 0.34) < 0.001 && fabs(VR_ARENA_ArmourChance(20) - 0.58) < 0.001 &&
		t1 = qbi::fabs(qc::VR_ARENA_ArmourChance(12.0f) - 0.340000004f) < 0.00100000005f;
	}
	t0 = t0 && t1;
	if (t0)
	{
		t1 = qbi::fabs(qc::VR_ARENA_ArmourChance(20.0f) - 0.579999983f) < 0.00100000005f;
	}
	t0 = t0 && t1;
	if (t0)
	{
		// VR_ARENA_ArmourChance(40) == AR_ARM_CAP, "Normal: 0 at 3, 10% at 4, 34% at 12, 58% at 20, the cap by 40");
		F(OFS_RETURN) = qc::VR_ARENA_ArmourChance(40.0f);
		t1 = F(OFS_RETURN) == G->VR_SKEWER_HILT_;
	}
	qc::VR_AT_Check(float(t0 && t1), QSTR(74578, "Normal: 0 at 3, 10% at 4, 34% at 12, 58% at 20, the cap by 4..."));
	// VR_AT_Check(VR_ARENA_ArmourBest(11) == 1 && VR_ARENA_ArmourBest(12) == 2 && VR_ARENA_ArmourBest(21) == 2 && VR_ARENA_ArmourBest(22) == 3, "Normal: yellow from 1
	t0 = qc::VR_ARENA_ArmourBest(11.0f) == 1.0f;
	if (t0)
	{
		t1 = qc::VR_ARENA_ArmourBest(12.0f) == 2.0f;
	}
	t0 = t0 && t1;
	if (t0)
	{
		t1 = qc::VR_ARENA_ArmourBest(21.0f) == 2.0f;
	}
	t0 = t0 && t1;
	if (t0)
	{
		t1 = qc::VR_ARENA_ArmourBest(22.0f) == 3.0f;
	}
	qc::VR_AT_Check(float(t0 && t1), QSTR(74579, "Normal: yellow from 12, red from 22"));
	// VR_AT_Check(VR_ARENA_ArmourPieces(4) == 2 && VR_ARENA_ArmourPieces(7) == 3 && VR_ARENA_ArmourPieces(10) == 4 &&
	t0 = qc::VR_ARENA_ArmourPieces(4.0f) == 2.0f;
	if (t0)
	{
		t1 = qc::VR_ARENA_ArmourPieces(7.0f) == 3.0f;
	}
	t0 = t0 && t1;
	if (t0)
	{
		t1 = qc::VR_ARENA_ArmourPieces(10.0f) == 4.0f;
	}
	t0 = t0 && t1;
	if (t0)
	{
		// VR_ARENA_ArmourPieces(28) == 10 && VR_ARENA_ArmourPieces(40) == 10, "Normal: plates 2 at 4, 3 at 7, 4 at 10, all ten from 28");
		t1 = qc::VR_ARENA_ArmourPieces(28.0f) == 10.0f;
	}
	t0 = t0 && t1;
	if (t0)
	{
		t1 = qc::VR_ARENA_ArmourPieces(40.0f) == 10.0f;
	}
	qc::VR_AT_Check(float(t0 && t1), QSTR(74580, "Normal: plates 2 at 4, 3 at 7, 4 at 10, all ten from 28"));
	// VR_AT_SetSkill(2);
	qc::VR_AT_SetSkill(2.0f);
	// VR_AT_Check(VR_ARENA_ArmourFrom() == 2 && fabs(VR_ARENA_ArmourChance(2) - 0.125) < 0.001, "Hard: from wave 2 at 12.5%");
	t0 = qc::VR_ARENA_ArmourFrom() == 2.0f;
	if (t0)
	{
		t1 = qbi::fabs(qc::VR_ARENA_ArmourChance(2.0f) - 0.125f) < 0.00100000005f;
	}
	qc::VR_AT_Check(float(t0 && t1), QSTR(74581, "Hard: from wave 2 at 12.5%"));
	// VR_AT_Check(VR_ARENA_ArmourBest(10) == 2 && VR_ARENA_ArmourBest(20) == 3 && VR_ARENA_ArmourBest(9) == 1, "Hard: yellow from 10, red from 20");
	t0 = qc::VR_ARENA_ArmourBest(10.0f) == 2.0f;
	if (t0)
	{
		t1 = qc::VR_ARENA_ArmourBest(20.0f) == 3.0f;
	}
	t0 = t0 && t1;
	if (t0)
	{
		t1 = qc::VR_ARENA_ArmourBest(9.0f) == 1.0f;
	}
	qc::VR_AT_Check(float(t0 && t1), QSTR(74582, "Hard: yellow from 10, red from 20"));
	// VR_AT_SetSkill(3);
	qc::VR_AT_SetSkill(3.0f);
	// VR_AT_Check(VR_ARENA_ArmourFrom() == 2 && fabs(VR_ARENA_ArmourChance(2) - 0.15) < 0.001, "Nightmare: from wave 2 at 15%");
	t0 = qc::VR_ARENA_ArmourFrom() == 2.0f;
	if (t0)
	{
		t1 = qbi::fabs(qc::VR_ARENA_ArmourChance(2.0f) - 0.150000006f) < 0.00100000005f;
	}
	qc::VR_AT_Check(float(t0 && t1), QSTR(74583, "Nightmare: from wave 2 at 15%"));
	// VR_AT_Check(VR_ARENA_ArmourBest(8) == 2 && VR_ARENA_ArmourBest(18) == 3 && VR_ARENA_ArmourBest(7) == 1, "Nightmare: yellow from 8, red from 18");
	t0 = qc::VR_ARENA_ArmourBest(8.0f) == 2.0f;
	if (t0)
	{
		t1 = qc::VR_ARENA_ArmourBest(18.0f) == 3.0f;
	}
	t0 = t0 && t1;
	if (t0)
	{
		t1 = qc::VR_ARENA_ArmourBest(7.0f) == 1.0f;
	}
	qc::VR_AT_Check(float(t0 && t1), QSTR(74584, "Nightmare: yellow from 8, red from 18"));
	// VR_AT_Check(VR_ARENA_ArmourPieces(4) == 3 && VR_ARENA_ArmourPieces(18) == 10, "Nightmare: 3 plates at 4, all ten at 18");
	t0 = qc::VR_ARENA_ArmourPieces(4.0f) == 3.0f;
	if (t0)
	{
		t1 = qc::VR_ARENA_ArmourPieces(18.0f) == 10.0f;
	}
	qc::VR_AT_Check(float(t0 && t1), QSTR(74585, "Nightmare: 3 plates at 4, all ten at 18"));
	// }
}

// vr_arena_test.qc:2207
void VR_AT10_Tables (float xPart)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT10_Tables, 3);
	float t1 = F(87717); // (read before written on a path: the VM's slot)
	float sk, w, i, bare, from, onlyHum, bossOk, bosses, boss5, gunsOff, t0;
	// float sk = xPart - 1;
	sk = xPart - 1.0f;
	// if(xPart == 0) { VR_AT10_Gates(); return; }
	if (xPart == 0.0f)
	{
		qc::VR_AT10_Gates();
		return;
	}
	// if(xPart <= 4)
	if (xPart <= 4.0f)
	{
		// VR_AT_SetSkill(sk);
		qc::VR_AT_SetSkill(sk);
		// float from = VR_ARENA_ArmourFrom();
		from = qc::VR_ARENA_ArmourFrom();
		// VR_AT10_Cell(from - 1, FALSE, FALSE); // (none before the first wave)
		qc::VR_AT10_Cell(from - 1.0f, G->cVR_OffHand, G->cVR_OffHand);
		// VR_AT10_Cell(from, FALSE, FALSE);
		qc::VR_AT10_Cell(from, G->cVR_OffHand, G->cVR_OffHand);
		// VR_AT10_Cell(12, FALSE, FALSE);
		qc::VR_AT10_Cell(12.0f, G->cVR_OffHand, G->cVR_OffHand);
		// VR_AT10_Cell(24, FALSE, FALSE);
		qc::VR_AT10_Cell(24.0f, G->cVR_OffHand, G->cVR_OffHand);
		// VR_AT10_Cell(36, FALSE, FALSE);
		qc::VR_AT10_Cell(36.0f, G->cVR_OffHand, G->cVR_OffHand);
		// VR_AT10_Cell(from - 1, TRUE, TRUE);  // (a boss before the first wave: bare)
		qc::VR_AT10_Cell(from - 1.0f, G->TRUE_, G->TRUE_);
		// VR_AT10_Cell(max(from, 5), TRUE, TRUE);
		F(OFS_PARM0) = qbi::max_(from, 5.0f);
		F(OFS_PARM1) = G->TRUE_;
		F(OFS_PARM2) = G->TRUE_;
		QCPP_CALL(757136, 3, qct::VR_AT10_Cell);
		// VR_AT10_Cell(24, TRUE, TRUE);
		qc::VR_AT10_Cell(24.0f, G->TRUE_, G->TRUE_);
		// VR_AT10_Cell(15, FALSE, TRUE);
		qc::VR_AT10_Cell(15.0f, G->cVR_OffHand, G->TRUE_);
		// bare = TRUE;
		bare = G->TRUE_;
		// float onlyHum = TRUE;
		onlyHum = G->TRUE_;
		// float bossOk = TRUE;
		bossOk = G->TRUE_;
		// float bosses = 0;
		bosses = 0.0f;
		// for(w = 1; w <= 30; w++)
		w = 1.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(w <= 30.0f)) break;
			// VR_ARENA_Plan(w);
			qc::VR_ARENA_Plan(w);
			// for(i = 0; i < ar_plan_n; i++)
			i = 0.0f;
			for (;;)
			{
				frame.loop (2);
				if (!(i < G->ar_plan_n)) break;
				// if(ar_plan_armour[i] > 0 && w < VR_ARENA_ArmourFrom()) { bare = FALSE; }
				t0 = (qc::ArrayGet_ar_plan_armour(i), F(OFS_RETURN)) > 0.0f;
				if (QI(t0))
				{
					t1 = w < qc::VR_ARENA_ArmourFrom();
				}
				if (t0 && t1)
				{
					bare = G->cVR_OffHand;
				}
				// if(ar_plan_armour[i] > 0 && !VR_AT_IsHumanoid(ar_plan_kind[i])) { onlyHum = FALSE; }
				t0 = (qc::ArrayGet_ar_plan_armour(i), F(OFS_RETURN)) > 0.0f;
				if (QI(t0))
				{
					t1 = !qc::VR_AT_IsHumanoid((qc::ArrayGet_ar_plan_kind(i), F(OFS_RETURN)));
				}
				if (t0 && t1)
				{
					onlyHum = G->cVR_OffHand;
				}
				// if(ar_plan_boss[i] > 0 && VR_AT_IsHumanoid(ar_plan_kind[i]) && w >= VR_ARENA_ArmourFrom())
				t0 = (qc::ArrayGet_ar_plan_boss(i), F(OFS_RETURN)) > 0.0f && qc::VR_AT_IsHumanoid((qc::ArrayGet_ar_plan_kind(i), F(OFS_RETURN)));
				if (QI(t0))
				{
					t1 = w >= qc::VR_ARENA_ArmourFrom();
				}
				if (t0 && t1)
				{
					// bosses = bosses + 1;
					bosses = bosses + 1.0f;
					// if(ar_plan_armour[i] != min(3, VR_ARENA_ArmourBest(w) + 1)) { bossOk = FALSE; }
					qc::ArrayGet_ar_plan_armour(i);
					t0 = F(OFS_RETURN);
					t1 = qc::VR_ARENA_ArmourBest(w) + 1.0f;
					t0 = t0 != qbi::min_(3.0f, t1);
					if (QI(t0))
					{
						bossOk = G->cVR_OffHand;
					}
					// }
				}
				i = i + 1.0f;
			}
			// }
			w = w + 1.0f;
		}
		// VR_AT_Check(bare, sprintf("skill %g: no plan armours a foe before wave %g", sk, VR_ARENA_ArmourFrom()));
		F(OFS_RETURN) = qc::VR_ARENA_ArmourFrom();
		QBUILTIN(qb::sprintf, QSTR(74586, "skill %g: no plan armours a foe before wave %g"), sk, F(OFS_RETURN));
		qc::VR_AT_Check(bare, QI(F(OFS_RETURN)));
		// VR_AT_Check(onlyHum, sprintf("skill %g: only grunts and enforcers are armoured", sk));
		QBUILTIN(qb::sprintf, QSTR(74587, "skill %g: only grunts and enforcers are armoured"), sk);
		qc::VR_AT_Check(onlyHum, QI(F(OFS_RETURN)));
		// VR_AT_Check(bossOk, sprintf("skill %g: each of its %g humanoid bosses a type above its wave's", sk, bosses));
		QBUILTIN(qb::sprintf, QSTR(74588, "skill %g: each of its %g humanoid bosses a type above its wa..."), sk, bosses);
		qc::VR_AT_Check(bossOk, QI(F(OFS_RETURN)));
		// return;
		return;
	}
	// VR_AT_SetSkill(1);
	qc::VR_AT_SetSkill(1.0f);
	// VR_ARENA_Plan(5);
	qc::VR_ARENA_Plan(5.0f);
	// float boss5 = -1;
	boss5 = -1.0f;
	// for(i = 0; i < ar_plan_n; i++) { if(ar_plan_boss[i] > 0) { boss5 = i; } }
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < G->ar_plan_n)) break;
		t0 = (qc::ArrayGet_ar_plan_boss(i), F(OFS_RETURN)) > 0.0f;
		if (QI(t0))
		{
			boss5 = i;
		}
		i = i + 1.0f;
	}
	// VR_AT_Check(boss5 >= 0 && ar_plan_armour[boss5] == 2 && VR_AT10_Plates(ar_plan_amask[boss5]) == 6,
	t0 = boss5 >= 0.0f;
	if (QI(t0))
	{
		t1 = (qc::ArrayGet_ar_plan_armour(boss5), F(OFS_RETURN)) == 2.0f;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = qc::VR_AT10_Plates((qc::ArrayGet_ar_plan_amask(boss5), F(OFS_RETURN))) == 6.0f;
	}
	// "Normal: wave 5's enforcer boss wears yellow, 6 plates");
	qc::VR_AT_Check(float(t0 && t1), QSTR(74589, "Normal: wave 5's enforcer boss wears yellow, 6 plates"));
	// cvar_set("vr_arena_foe_armor", "0");
	QBUILTIN(qb::cvar_set, QSTR(51569, "vr_arena_foe_armor"), QSTR(53525, "0"));
	// VR_ARENA_Plan(20);
	qc::VR_ARENA_Plan(20.0f);
	// float gunsOff = VR_AT_GunSum();
	gunsOff = qc::VR_AT_GunSum();
	// bare = TRUE;
	bare = G->TRUE_;
	// for(i = 0; i < ar_plan_n; i++) { if(ar_plan_armour[i] > 0) { bare = FALSE; } }
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < G->ar_plan_n)) break;
		t0 = (qc::ArrayGet_ar_plan_armour(i), F(OFS_RETURN)) > 0.0f;
		if (QI(t0))
		{
			bare = G->cVR_OffHand;
		}
		i = i + 1.0f;
	}
	// VR_AT_Check(bare && VR_ARENA_ArmourChance(30) == 0, "vr_arena_foe_armor 0: nobody armoured");
	t0 = bare != 0.0f;
	if (QI(t0))
	{
		t0 = qc::VR_ARENA_ArmourChance(30.0f) == 0.0f;
	}
	qc::VR_AT_Check(float(bare && t0), QSTR(74590, "vr_arena_foe_armor 0: nobody armoured"));
	// cvar_set("vr_arena_foe_armor", "1");
	QBUILTIN(qb::cvar_set, QSTR(51569, "vr_arena_foe_armor"), QSTR(54853, "1"));
	// VR_ARENA_Plan(20);
	qc::VR_ARENA_Plan(20.0f);
	// VR_AT_Check(VR_AT_GunSum() == gunsOff, "the armour never moves the plan's guns (its own stream)");
	qc::VR_AT_Check(float(qc::VR_AT_GunSum() == gunsOff), QSTR(74591, "the armour never moves the plan's guns (its own stream)"));
	// cvar_set("vr_arena_foe_armor_scale", "0");
	QBUILTIN(qb::cvar_set, QSTR(51571, "vr_arena_foe_armor_scale"), QSTR(53525, "0"));
	// VR_AT_Check(VR_ARENA_ArmourChance(30) == 0, "an armour chance of 0: nobody armoured");
	qc::VR_AT_Check(float(qc::VR_ARENA_ArmourChance(30.0f) == 0.0f), QSTR(74592, "an armour chance of 0: nobody armoured"));
	// cvar_set("vr_arena_foe_armor_scale", "2");
	QBUILTIN(qb::cvar_set, QSTR(51571, "vr_arena_foe_armor_scale"), QSTR(54925, "2"));
	// VR_AT_Check(fabs(VR_ARENA_ArmourChance(4) - 0.2) < 0.001, "an armour chance of 2: 20% at its first wave");
	qc::VR_AT_Check(float(qbi::fabs(qc::VR_ARENA_ArmourChance(4.0f) - 0.200000003f) < 0.00100000005f), QSTR(74593, "an armour chance of 2: 20% at its first wave"));
	// cvar_set("vr_arena_foe_armor_scale", "1");
	QBUILTIN(qb::cvar_set, QSTR(51571, "vr_arena_foe_armor_scale"), QSTR(54853, "1"));
	// cvar_set("vr_arena_foe_armor_from", "8");
	QBUILTIN(qb::cvar_set, QSTR(51570, "vr_arena_foe_armor_from"), QSTR(56223, "8"));
	// VR_AT_Check(VR_ARENA_ArmourChance(7) == 0 && VR_ARENA_ArmourChance(8) > 0, "armour from wave 8: none at 7");
	t0 = qc::VR_ARENA_ArmourChance(7.0f) == 0.0f;
	if (QI(t0))
	{
		t1 = qc::VR_ARENA_ArmourChance(8.0f) > 0.0f;
	}
	qc::VR_AT_Check(float(t0 && t1), QSTR(74594, "armour from wave 8: none at 7"));
	// cvar_set("vr_arena_foe_armor_from", "4");
	QBUILTIN(qb::cvar_set, QSTR(51570, "vr_arena_foe_armor_from"), QSTR(54990, "4"));
	// VR_AT_Check(VR_ARENA_ArmourWorth(100, 1) == 125 && VR_ARENA_ArmourWorth(100, 2) == 150 &&
	t0 = qc::VR_ARENA_ArmourWorth(100.0f, 1.0f) == 125.0f;
	if (QI(t0))
	{
		t1 = qc::VR_ARENA_ArmourWorth(100.0f, 2.0f) == 150.0f;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// VR_ARENA_ArmourWorth(400, 3) == 700 && VR_ARENA_ArmourWorth(100, 0) == 100, "an armoured kill: 1.25 / 1.5 / 1.75");
		t1 = qc::VR_ARENA_ArmourWorth(400.0f, 3.0f) == 700.0f;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = qc::VR_ARENA_ArmourWorth(100.0f, 0.0f) == 100.0f;
	}
	qc::VR_AT_Check(float(t0 && t1), QSTR(74595, "an armoured kill: 1.25 / 1.5 / 1.75"));
	// }
}

// vr_arena_test.qc:2288
void VR_AT10_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT10_Begin, 1);
	// if(!ar_mgr) { VR_AT_Check(FALSE, "test 10 needs the arena (vrarena, or vr_arena 1)"); VR_AT_End(); return; }
	if (!G->ar_mgr)
	{
		F(OFS_PARM0) = G->cVR_OffHand;
		I(OFS_PARM1) = QSTR(74596, "test 10 needs the arena (vrarena, or vr_arena 1)");
		QCPP_CALL(757361, 2, qct::VR_AT_Check);
		QCPP_CALL(757362, 0, qct::VR_AT_End);
		return;
	}
	// vr_at10_part = 0;
	G->vr_at10_part = 0.0f;
	// vr_at_until = time + 60;
	G->vr_at_until = G->time + 60.0f;
	// }
}

// vr_arena_test.qc:2295
void VR_AT10_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT10_Frame, 3);
	float i, planned, worn, match, want, seq, t0, t1;
	int e, boss, p, keep, g_;
	glm::vec3 v0;
	// entity boss = world;
	boss = G->world.ofs ();
	// if(vr_at10_part < AR_T10_PARTS)
	if (G->vr_at10_part < G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// VR_AT10_Tables(vr_at10_part);
		qc::VR_AT10_Tables(G->vr_at10_part);
		// vr_at10_part = vr_at10_part + 1;
		G->vr_at10_part = G->vr_at10_part + 1.0f;
		// if(vr_at10_part < AR_T10_PARTS) { return; }
		if (G->vr_at10_part < G->QVR_HS_RIGHT_HIP_HOLSTER_)
		{
			return;
		}
		// VR_AT_SetSkill(1);
		qc::VR_AT_SetSkill(1.0f);
		// cvar_set("vr_agarmor_skill1", "1");
		QBUILTIN(qb::cvar_set, QSTR(51200, "vr_agarmor_skill1"), QSTR(54853, "1"));
		// vr_at10_seq = vr_ar_seq;
		G->vr_at10_seq = G->vr_ar_seq;
		// VR_ARENA_FastForward(5);
		qc::VR_ARENA_FastForward(5.0f);
		// vr_at_until = time + 60;
		G->vr_at_until = G->time + 60.0f;
		// dprint("arena: test 10 live wave 5\n");
		QBUILTIN(qb::dprint, QSTR(74597, "arena: test 10 live wave 5\n"));
		// return;
		return;
	}
	// if(vr_at_step == 0)
	if (G->vr_at_step == 0.0f)
	{
		// if(ar_wave < 5 || ar_plan_left > 0) { return; } // (the whole wave in, its boss too)
		t1 = G->ar_plan_left > 0.0f;
		if ((G->ar_wave < 5.0f) || t1)
		{
			return;
		}
		// float planned = 0;
		planned = 0.0f;
		// float worn = 0;
		worn = 0.0f;
		// float match = TRUE;
		match = G->TRUE_;
		// for(i = 0; i < ar_plan_n; i++) { if(ar_plan_armour[i] > 0) { planned = planned + 1; } }
		i = 0.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(i < G->ar_plan_n)) break;
			t0 = (qc::ArrayGet_ar_plan_armour(i), F(OFS_RETURN)) > 0.0f;
			if (QI(t0))
			{
				planned = planned + 1.0f;
			}
			i = i + 1.0f;
		}
		// e = findflags(world, ar_slot, ar_wave);
		e = QBUILTINI(qb::findflags, G->world, fld::ar_slot, G->ar_wave);
		// while(e)
		for (;;)
		{
			frame.loop (1);
			if (!e) break;
			// if(e.ar_slot == ar_wave && e.health > 0)
			t0 = E(e)->ar_slot == G->ar_wave;
			if (QI(t0))
			{
				t1 = E(e)->health > 0.0f;
			}
			if (t0 && t1)
			{
				// if(e.vr_ar_type > 0) { worn = worn + 1; }
				if (E(e)->vr_ar_type > 0.0f)
				{
					worn = worn + 1.0f;
				}
				// if(e.vr_ar_type != e.ar_armour) { match = FALSE; }
				t1 = E(e)->ar_armour;
				if (E(e)->vr_ar_type != t1)
				{
					match = G->cVR_OffHand;
				}
				// if(e.ar_tier >= AR_BOSS_MARK) { boss = e; }
				if (E(e)->ar_tier >= G->FL_CLIENT_)
				{
					boss = e;
				}
				// e = findflags(e, ar_slot, ar_wave);
			}
			e = QBUILTINI(qb::findflags, e, fld::ar_slot, G->ar_wave);
		}
		// }
		// planned, ar_plan_n, worn, vr_ar_seq - vr_at10_seq));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74598, "arena: t10 live wave 5: %g of %g planned armoured, %g wearin..."), planned, G->ar_plan_n, worn, G->vr_ar_seq - G->vr_at10_seq));
		// VR_AT_Check(worn == planned, sprintf("wave 5's foes wear the plan's armour (%g, %g planned)", worn, planned));
		t0 = worn == planned;
		QBUILTIN(qb::sprintf, QSTR(74599, "wave 5's foes wear the plan's armour (%g, %g planned)"), worn, planned);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT_Check(match, "every foe's armour is the one the arena gave it");
		qc::VR_AT_Check(match, QSTR(74600, "every foe's armour is the one the arena gave it"));
		// VR_AT_Check(vr_ar_seq == vr_at10_seq, "the skill's own roll was held for every wave foe (no double roll)");
		qc::VR_AT_Check(float(G->vr_ar_seq == G->vr_at10_seq), QSTR(74601, "the skill's own roll was held for every wave foe (no double ..."));
		// VR_AT_Check(worn < ar_plan_n, "with the skill's roll certain, the wave still has bare foes (the arena's roll rules)");
		qc::VR_AT_Check(float(worn < G->ar_plan_n), QSTR(74602, "with the skill's roll certain, the wave still has bare foes ..."));
		// VR_AT_Check(boss != world && boss.vr_ar_type == 2 && VR_AT10_Plates(boss.vr_ar_mask) == 6, "the boss enforcer in yellow, 6 plates");
		t0 = boss != G->world.ofs ();
		if (QI(t0))
		{
			t1 = E(boss)->vr_ar_type == 2.0f;
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = qc::VR_AT10_Plates(E(boss)->vr_ar_mask) == 6.0f;
		}
		qc::VR_AT_Check(float(t0 && t1), QSTR(74603, "the boss enforcer in yellow, 6 plates"));
		// if(boss != world)
		if (boss != G->world.ofs ())
		{
			// entity p = VR_PlayerAlive();
			p = qc::VR_PlayerAlive();
			// vr_at10_score = ar_score;
			G->vr_at10_score = G->ar_score;
			// T_Damage(boss, p, p, boss.health + 1000);
			qc::T_Damage(boss, p, p, E(boss)->health + 1000.0f);
			// float want = VR_ARENA_ArmourWorth(VR_ARENA_KillScore(VR_ARENA_TierOf(boss.ar_tier), 1), 2);
			want = qc::VR_ARENA_ArmourWorth(qc::VR_ARENA_KillScore(qc::VR_ARENA_TierOf(E(boss)->ar_tier), 1.0f), 2.0f);
			// VR_AT_Check(ar_score - vr_at10_score == want, sprintf("the armoured boss's kill pays %g (got %g)", want, ar_score - vr_at10_score));
			t0 = (G->ar_score - G->vr_at10_score) == want;
			t1 = G->ar_score - G->vr_at10_score;
			QBUILTIN(qb::sprintf, QSTR(74604, "the armoured boss's kill pays %g (got %g)"), want, t1);
			qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		}
		// entity keep = self;
		keep = G->self.ofs ();
		// float seq = vr_ar_seq;
		seq = G->vr_ar_seq;
		// entity g = spawn();
		g_ = QBUILTINI(qb::spawn);
		// self = g;
		G->self = Ent (g_);
		// g.classname = "monster_army";
		Ent (g_).set (&qfields::classname, game::Str (QSTR(53651, "monster_army")));
		// setorigin(g, VR_PlayerAlive().origin + '0 0 4096'); // (out of the way; it is removed at once)
		v0 = E(qc::VR_PlayerAlive())->origin;
		QBUILTIN(qb::setorigin, g_, v0 + glm::vec3(0.0f, 0.0f, 4096.0f));
		// monster_vr_grunt();
		qc::monster_vr_grunt();
		// self = keep;
		G->self = Ent (keep);
		// VR_AT_Check(vr_ar_seq == seq + 1 && g.vr_ar_type > 0 && g.ar_armour == 0, "a grunt outside the waves rolls the skill's armour as before");
		t0 = G->vr_ar_seq == (seq + 1.0f);
		if (QI(t0))
		{
			t1 = E(g_)->vr_ar_type > 0.0f;
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = E(g_)->ar_armour == 0.0f;
		}
		qc::VR_AT_Check(float(t0 && t1), QSTR(74605, "a grunt outside the waves rolls the skill's armour as before"));
		// dprint(sprintf("arena: t10 outside grunt: type %g pieces %g\n", g.vr_ar_type, g.vr_ar_mask));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74606, "arena: t10 outside grunt: type %g pieces %g\n"), E(g_)->vr_ar_type, E(g_)->vr_ar_mask));
		// remove(g);
		QBUILTIN(qb::remove, g_);
		// VR_AT_End();
		qc::VR_AT_End();
	}
	// }
}

// vr_arena_test.qc:2383
float VR_AT11_Wid (float i)
{
	const FnFrame frame (fnum::VR_AT11_Wid, 2);
	// if(i == 0) { return WID_SUPER_SHOTGUN; }
	if (i == 0.0f)
	{
		return 5.0f;
	}
	// if(i == 1) { return WID_NAILGUN; }
	if (i == 1.0f)
	{
		return 6.0f;
	}
	// if(i == 2) { return WID_SUPER_NAILGUN; }
	if (i == 2.0f)
	{
		return 7.0f;
	}
	// if(i == 3) { return WID_GRENADE_LAUNCHER; }
	if (i == 3.0f)
	{
		return 8.0f;
	}
	// if(i == 4) { return WID_ROCKET_LAUNCHER; }
	if (i == 4.0f)
	{
		return 10.0f;
	}
	// return WID_LIGHTNING;
	return 11.0f;
}

// vr_arena_test.qc:2393
int VR_AT11_Name (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT11_Name, 2);
	// if(wid == WID_SUPER_SHOTGUN)    { return "the super shotgun"; }
	if (wid == 5.0f)
	{
		return QSTR(60091, "the super shotgun");
	}
	// if(wid == WID_NAILGUN)          { return "the nail gun"; }
	if (wid == 6.0f)
	{
		return QSTR(74607, "the nail gun");
	}
	// if(wid == WID_SUPER_NAILGUN)    { return "the super nail gun"; }
	if (wid == 7.0f)
	{
		return QSTR(74608, "the super nail gun");
	}
	// if(wid == WID_GRENADE_LAUNCHER) { return "the grenade launcher"; }
	if (wid == 8.0f)
	{
		return QSTR(74609, "the grenade launcher");
	}
	// if(wid == WID_ROCKET_LAUNCHER)  { return "the rocket launcher"; }
	if (wid == 10.0f)
	{
		return QSTR(74610, "the rocket launcher");
	}
	// return "the lightning gun";
	return QSTR(74611, "the lightning gun");
}

// vr_arena_test.qc:2404
float VR_AT11_Lying (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT11_Lying, 5);
	float n;
	int e;
	// float n = 0;
	n = 0.0f;
	// for(entity e = find(world, classname, "thrown_weapon"); e; e = find(e, classname, "thrown_weapon"))
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.weapon == wid) { n = n + 1; }
		if (E(e)->weapon == wid)
		{
			n = n + 1.0f;
		}
		// }
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(53762, "thrown_weapon"));
	}
	// return n;
	return n;
}

// vr_arena_test.qc:2416
void VR_AT11_Clear (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT11_Clear, 4);
	int e, nx;
	// entity e = find(world, classname, "thrown_weapon");
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// entity nx = find(e, classname, "thrown_weapon");
		nx = QBUILTINI(qb::find, e, fld::classname, QSTR(53762, "thrown_weapon"));
		// if(e.weapon == wid) { remove(e); }
		if (E(e)->weapon == wid)
		{
			QBUILTIN(qb::remove, e);
		}
		// e = nx;
		e = nx;
	}
	// }
	// }
}

// vr_arena_test.qc:2429
int VR_AT11_Foe (glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT11_Foe, 1);
	int f;
	// entity f = spawn();
	f = QBUILTINI(qb::spawn);
	// f.classname = "vr_at11_foe";
	Ent (f).set (&qfields::classname, game::Str (QSTR(74612, "vr_at11_foe")));
	// setorigin(f, at);
	QBUILTIN(qb::setorigin, f, at);
	// return f;
	return f;
}

// vr_arena_test.qc:2437
void VR_AT11_Eligible (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT11_Eligible, 1);
	float i, wid, wid_77502, t0;
	// for(i = 0; i < VR_AT11_N; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < G->QVR_HS_RIGHT_HIP_HOLSTER_)) break;
		// float wid = VR_AT11_Wid(i);
		wid = qc::VR_AT11_Wid(i);
		// VR_WeaponUtil_EntDelWeapon(p, wid);
		qc::VR_WeaponUtil_EntDelWeapon(p, wid);
		// VR_AT_Check(!VR_WeaponUtil_EntHasWeapon(p, wid),
		t0 = !qc::VR_WeaponUtil_EntHasWeapon(p, wid);
		// sprintf("the run leaves the player with no %s (its map has no pickup that could change that)", VR_AT11_Name(wid)));
		I(OFS_RETURN) = qc::VR_AT11_Name(wid);
		QBUILTIN(qb::sprintf, QSTR(74613, "the run leaves the player with no %s (its map has no pickup ..."), F(OFS_RETURN));
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// }
		i = i + 1.0f;
	}
	// for(i = 0; i < VR_AT11_N; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < G->QVR_HS_RIGHT_HIP_HOLSTER_)) break;
		// float wid = VR_AT11_Wid(i);
		wid_77502 = qc::VR_AT11_Wid(i);
		// VR_AT_Check(VR_WeaponUtil_EntIsEligibleForWeapon(p, wid),
		F(OFS_RETURN) = qc::VR_WeaponUtil_EntIsEligibleForWeapon(p, wid_77502);
		// sprintf("in the run %s is eligible with the player holding none of it", VR_AT11_Name(wid)));
		t0 = F(OFS_RETURN);
		I(OFS_RETURN) = qc::VR_AT11_Name(wid_77502);
		QBUILTIN(qb::sprintf, QSTR(74614, "in the run %s is eligible with the player holding none of it"), F(OFS_RETURN));
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// }
		i = i + 1.0f;
	}
	// VR_AT_Check(VR_WeaponUtil_EntIsEligibleForWeapon(p, WID_ADROCKET) == VR_Pack_WeaponAvailable(WID_ADROCKET),
	F(OFS_RETURN) = qc::VR_WeaponUtil_EntIsEligibleForWeapon(p, 20.0f);
	t0 = F(OFS_RETURN);
	// "in the run a soldier's launcher this pack has not is out of its loot as ever");
	qc::VR_AT_Check(float(t0 == qc::VR_Pack_WeaponAvailable(20.0f)), QSTR(74615, "in the run a soldier's launcher this pack has not is out of ..."));
	// VR_AT_Check(VR_WeaponUtil_EntIsEligibleForWeapon(p, WID_SUPERAXE) == VR_Pack_WeaponAvailable(WID_SUPERAXE),
	F(OFS_RETURN) = qc::VR_WeaponUtil_EntIsEligibleForWeapon(p, 18.0f);
	t0 = F(OFS_RETURN);
	// "in the run MG3's super axe follows the pack, not the run");
	qc::VR_AT_Check(float(t0 == qc::VR_Pack_WeaponAvailable(18.0f)), QSTR(74616, "in the run MG3's super axe follows the pack, not the run"));
	// }
}

// vr_arena_test.qc:2460
void VR_AT11_Drops (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT11_Drops, 3);
	float n, t0, t1;
	int foe, keep, g_;
	// entity foe = VR_AT11_Foe(p.origin + '0 0 4096');
	foe = qc::VR_AT11_Foe(E(p)->origin + glm::vec3(0.0f, 0.0f, 4096.0f));
	// n = VR_AT11_Lying(WID_ROCKET_LAUNCHER);
	n = qc::VR_AT11_Lying(10.0f);
	// VR_AT_Check(TryEnemyDrop(foe, p, WID_ROCKET_LAUNCHER, 1) && VR_AT11_Lying(WID_ROCKET_LAUNCHER) == n + 1,
	t0 = qc::TryEnemyDrop(foe, p, 10.0f, 1.0f);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		F(OFS_RETURN) = qc::VR_AT11_Lying(10.0f);
		t1 = F(OFS_RETURN) == (n + 1.0f);
	}
	// "in the run a foe's rocket launcher falls: the ogres the waves send from their wave on carry them");
	qc::VR_AT_Check(float(t0 && t1), QSTR(74617, "in the run a foe's rocket launcher falls: the ogres the wave..."));
	// VR_AT11_Clear(WID_ROCKET_LAUNCHER);
	qc::VR_AT11_Clear(10.0f);
	// n = VR_AT11_Lying(WID_LIGHTNING);
	n = qc::VR_AT11_Lying(11.0f);
	// VR_AT_Check(TryAmmoBoxDrop(foe, p, WID_LIGHTNING, 1) && VR_AT11_Lying(WID_LIGHTNING) == n + 1,
	t0 = qc::TryAmmoBoxDrop(foe, p, 11.0f, 1.0f);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		F(OFS_RETURN) = qc::VR_AT11_Lying(11.0f);
		t1 = F(OFS_RETURN) == (n + 1.0f);
	}
	// "in the run an ammo box's lightning gun falls");
	qc::VR_AT_Check(float(t0 && t1), QSTR(74618, "in the run an ammo box's lightning gun falls"));
	// VR_AT11_Clear(WID_LIGHTNING);
	qc::VR_AT11_Clear(11.0f);
	// cvar_set("vr_enemy_drops", ftos(QVR_ENEMYDROPS_DISABLE));
	QBUILTIN(qb::ftos, G->VR_ATT_DAGGER_);
	QBUILTIN(qb::cvar_set, QSTR(52121, "vr_enemy_drops"), F(OFS_RETURN));
	// n = VR_AT11_Lying(WID_ROCKET_LAUNCHER);
	n = qc::VR_AT11_Lying(10.0f);
	// VR_AT_Check(!TryEnemyDrop(foe, p, WID_ROCKET_LAUNCHER, 1) && VR_AT11_Lying(WID_ROCKET_LAUNCHER) == n,
	t0 = !qc::TryEnemyDrop(foe, p, 10.0f, 1.0f);
	if (QI(t0))
	{
		t1 = qc::VR_AT11_Lying(10.0f) == n;
	}
	// "vr_enemy_drops never: not in a run either");
	qc::VR_AT_Check(float(t0 && t1), QSTR(74619, "vr_enemy_drops never: not in a run either"));
	// cvar_set("vr_enemy_drops", ftos(QVR_ENEMYDROPS_WHENELIGIBLE));
	QBUILTIN(qb::ftos, G->cVR_OffHand);
	QBUILTIN(qb::cvar_set, QSTR(52121, "vr_enemy_drops"), F(OFS_RETURN));
	// cvar_set("vr_arena", "0");
	QBUILTIN(qb::cvar_set, QSTR(51555, "vr_arena"), QSTR(53525, "0"));
	// if(VR_ARK_Running())
	t0 = qc::VR_ARK_Running() != 0.0f;
	if (QI(t0))
	{
		// VR_AT_Check(FALSE, "test 11 needs a map that is not an arena map: its name alone keeps the run on");
		qc::VR_AT_Check(G->cVR_OffHand, QSTR(74620, "test 11 needs a map that is not an arena map: its name alone..."));
		// else
		// VR_AT_Check(!VR_WeaponUtil_EntIsEligibleForWeapon(p, WID_ROCKET_LAUNCHER),
	}
	else
	{
		// "out of the run the rocket launcher is owned-or-nothing again");
		qc::VR_AT_Check(float(!qc::VR_WeaponUtil_EntIsEligibleForWeapon(p, 10.0f)), QSTR(74621, "out of the run the rocket launcher is owned-or-nothing again"));
		// n = VR_AT11_Lying(WID_ROCKET_LAUNCHER);
		n = qc::VR_AT11_Lying(10.0f);
		// VR_AT_Check(!TryEnemyDrop(foe, p, WID_ROCKET_LAUNCHER, 1) && VR_AT11_Lying(WID_ROCKET_LAUNCHER) == n,
		t0 = !qc::TryEnemyDrop(foe, p, 10.0f, 1.0f);
		if (QI(t0))
		{
			t1 = qc::VR_AT11_Lying(10.0f) == n;
		}
		// "out of the run a foe keeps its launcher to itself until a player has one");
		qc::VR_AT_Check(float(t0 && t1), QSTR(74622, "out of the run a foe keeps its launcher to itself until a pl..."));
		// cvar_set("vr_arena", "1");
	}
	QBUILTIN(qb::cvar_set, QSTR(51555, "vr_arena"), QSTR(54853, "1"));
	// entity keep = self;
	keep = G->self.ofs ();
	// entity g = spawn();
	g_ = QBUILTINI(qb::spawn);
	// self = g;
	G->self = Ent (g_);
	// g.classname = "monster_army";
	Ent (g_).set (&qfields::classname, game::Str (QSTR(53651, "monster_army")));
	// setorigin(g, p.origin + '0 0 4096');
	QBUILTIN(qb::setorigin, g_, E(p)->origin + glm::vec3(0.0f, 0.0f, 4096.0f));
	// g.weapon = WID_ROCKET_LAUNCHER;
	Ent (g_).set (&qfields::weapon, 10.0f);
	// vr_ar_hold_roll = 1; // (as VR_ARENA_SpawnMonster holds a wave foe's armour roll, and its gun, to itself)
	G->vr_ar_hold_roll = 1.0f;
	// monster_vr_grunt();
	qc::monster_vr_grunt();
	// vr_ar_hold_roll = 0;
	G->vr_ar_hold_roll = 0.0f;
	// self = keep;
	G->self = Ent (keep);
	// g.vr_ag_kind, g.vr_ag_wid, g.vr_ag_prop != world, g.vr_ag_reserve));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74623, "arena: t11 grunt: kind %g, wid %g, in hand %g, reserve %g\n"), E(g_)->vr_ag_kind, E(g_)->vr_ag_wid, float(E(g_)->vr_ag_prop != G->world), E(g_)->vr_ag_reserve));
	// VR_AT_Check(g.vr_ag_wid == WID_ROCKET_LAUNCHER && g.vr_ag_prop != world,
	t0 = E(g_)->vr_ag_wid == 10.0f;
	if (QI(t0))
	{
		t1 = E(g_)->vr_ag_prop != G->world;
	}
	// "an armed grunt holds the rocket launcher it was given, although no player owns one");
	qc::VR_AT_Check(float(t0 && t1), QSTR(74624, "an armed grunt holds the rocket launcher it was given, altho..."));
	// remove(g);
	QBUILTIN(qb::remove, g_);
	// }
}

// vr_arena_test.qc:2519
void VR_AT11_Plans ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT11_Plans, 4);
	float hums, t2, t3, w, i, t, t0;
	// float hums = 0;
	hums = 0.0f;
	// float t2 = 0;
	t2 = 0.0f;
	// float t3 = 0;
	t3 = 0.0f;
	// for(w = 18; w <= 30; w++)
	w = 18.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(w <= 30.0f)) break;
		// VR_ARENA_Plan(w);
		qc::VR_ARENA_Plan(w);
		// for(float i = 0; i < ar_plan_n; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(i < G->ar_plan_n)) break;
			// if(!VR_AT_IsHumanoid(ar_plan_kind[i])) { continue; }
			t0 = qc::VR_AT_IsHumanoid((qc::ArrayGet_ar_plan_kind(i), F(OFS_RETURN)));
			if (!QI(t0))
			{
				// hums = hums + 1;
			}
			else
			{
				hums = hums + 1.0f;
				// float t = VR_ARENA_WeaponTier(ar_plan_kind[i], ar_plan_gun[i]);
				qc::ArrayGet_ar_plan_kind(i);
				t0 = F(OFS_RETURN);
				qc::ArrayGet_ar_plan_gun(i);
				t = qc::VR_ARENA_WeaponTier(t0, F(OFS_RETURN));
				// if(t == 2) { t2 = t2 + 1; }
				if (t == 2.0f)
				{
					t2 = t2 + 1.0f;
				}
				// if(t == 3) { t3 = t3 + 1; }
				if (t == 3.0f)
				{
					t3 = t3 + 1.0f;
				}
				// }
			}
			i = i + 1.0f;
		}
		// }
		w = w + 1.0f;
	}
	// dprint(sprintf("arena: t11 plans 18..30: %g humanoids, %g at tier 2, %g at tier 3\n", hums, t2, t3));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74625, "arena: t11 plans 18..30: %g humanoids, %g at tier 2, %g at t..."), hums, t2, t3));
	// VR_AT_Check(t2 + t3 > 0 && t3 > 0,
	t0 = ((t2 + t3) > 0.0f) && (t3 > 0.0f);
	// sprintf("the waves from 18 on bring %g tier-2 and %g tier-3 humanoids, whatever the player holds", t2, t3));
	QBUILTIN(qb::sprintf, QSTR(74626, "the waves from 18 on bring %g tier-2 and %g tier-3 humanoids..."), t2, t3);
	qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	// }
}

// vr_arena_test.qc:2542
void VR_AT11_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT11_Begin, 1);
	int p;
	// if(!ar_mgr) { VR_AT_Check(FALSE, "test 11 needs the arena running (vrtesthall with vr_arena 1)"); VR_AT_End(); return; }
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check(G->cVR_OffHand, QSTR(74627, "test 11 needs the arena running (vrtesthall with vr_arena 1)"));
		qc::VR_AT_End();
		return;
	}
	// entity p = VR_PlayerAlive();
	p = qc::VR_PlayerAlive();
	// if(!p) { VR_AT_Check(FALSE, "test 11 needs a player"); VR_AT_End(); return; }
	if (!p)
	{
		qc::VR_AT_Check(G->cVR_OffHand, QSTR(74628, "test 11 needs a player"));
		qc::VR_AT_End();
		return;
	}
	// cvar_set("vr_enemy_drops", ftos(QVR_ENEMYDROPS_WHENELIGIBLE));
	QBUILTIN(qb::ftos, G->cVR_OffHand);
	QBUILTIN(qb::cvar_set, QSTR(52121, "vr_enemy_drops"), F(OFS_RETURN));
	// cvar_set("vr_ammobox_drops", ftos(QVR_AMMOBOXDROPS_WHENELIGIBLE));
	QBUILTIN(qb::ftos, G->cVR_OffHand);
	QBUILTIN(qb::cvar_set, QSTR(51552, "vr_ammobox_drops"), F(OFS_RETURN));
	// VR_AT11_Eligible(p);
	qc::VR_AT11_Eligible(p);
	// VR_AT11_Drops(p);
	qc::VR_AT11_Drops(p);
	// VR_AT11_Plans();
	qc::VR_AT11_Plans();
	// VR_ARENA_FastForward(20);
	qc::VR_ARENA_FastForward(20.0f);
	// vr_at_until = time + 90;
	G->vr_at_until = G->time + 90.0f;
	// dprint("arena: test 11 live wave 20\n");
	QBUILTIN(qb::dprint, QSTR(74629, "arena: test 11 live wave 20\n"));
	// }
}

// vr_arena_test.qc:2562
void VR_AT11_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT11_Frame, 4);
	float planned, worn, hums, held, owns, tier, i, code, i_77509, t0, t1;
	int p, e;
	// if(ar_wave < 20 || ar_plan_left > 0) { return; } // (the whole wave in, as test 10 waits for it)
	t1 = G->ar_plan_left > 0.0f;
	if ((G->ar_wave < 20.0f) || t1)
	{
		return;
	}
	// entity p = VR_PlayerAlive();
	p = qc::VR_PlayerAlive();
	// float planned = 0;
	planned = 0.0f;
	// float worn = 0;
	worn = 0.0f;
	// float hums = 0;
	hums = 0.0f;
	// float held = 0;
	held = 0.0f;
	// float owns = 0;
	owns = 0.0f;
	// for(float i = 0; i < ar_plan_n; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < G->ar_plan_n)) break;
		// if(VR_AT_IsHumanoid(ar_plan_kind[i]) && VR_ARENA_WeaponTier(ar_plan_kind[i], ar_plan_gun[i]) >= 2) { planned = planned + 1; }
		t0 = qc::VR_AT_IsHumanoid((qc::ArrayGet_ar_plan_kind(i), F(OFS_RETURN)));
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			qc::ArrayGet_ar_plan_kind(i);
			t1 = F(OFS_RETURN);
			qc::ArrayGet_ar_plan_gun(i);
			t1 = qc::VR_ARENA_WeaponTier(t1, F(OFS_RETURN)) >= 2.0f;
		}
		if (t0 && t1)
		{
			planned = planned + 1.0f;
		}
		// }
		i = i + 1.0f;
	}
	// for(entity e = findflags(world, ar_slot, ar_wave); e; e = findflags(e, ar_slot, ar_wave))
	e = QBUILTINI(qb::findflags, G->world, fld::ar_slot, G->ar_wave);
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.ar_slot != ar_wave || e.health <= 0) { continue; }
		t0 = E(e)->ar_slot != G->ar_wave;
		if (!QI(t0))
		{
			t1 = E(e)->health <= 0.0f;
		}
		if (t0 || t1)
		{
			// if(!e.vr_ag) { continue; } // (a grunt or an enforcer: what the waves send in armed)
		}
		else if (!QI(E(e)->vr_ag))
		{
			// hums = hums + 1;
		}
		else
		{
			hums = hums + 1.0f;
			// if(e.vr_ag_prop != world) { held = held + 1; }
			if (E(e)->vr_ag_prop != G->world)
			{
				held = held + 1.0f;
			}
			// float code = e.vr_ag_wid;
			code = E(e)->vr_ag_wid;
			// if(VR_AG_Decode(e.vr_ag_code) && vr_ag_dec_wid == e.vr_ag_wid) { code = e.vr_ag_code; }
			t0 = qc::VR_AG_Decode(E(e)->vr_ag_code);
			t1 = t0 != 0.0f;
			if (QI(t1))
			{
				t1 = G->vr_ag_dec_wid == E(e)->vr_ag_wid;
			}
			if (t0 && t1)
			{
				code = E(e)->vr_ag_code;
			}
			// tier = VR_ARENA_WeaponTier(AR_SP_GRUNT, code);
			tier = qc::VR_ARENA_WeaponTier(G->cVR_OffHand, code);
			// if(tier >= 2) { worn = worn + 1; }
			if (tier >= 2.0f)
			{
				worn = worn + 1.0f;
			}
			// }
		}
		e = QBUILTINI(qb::findflags, e, fld::ar_slot, G->ar_wave);
	}
	// for(float i = 0; i < VR_AT11_N; i++) { if(VR_WeaponUtil_EntHasWeapon(p, VR_AT11_Wid(i))) { owns = owns + 1; } }
	i_77509 = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i_77509 < G->QVR_HS_RIGHT_HIP_HOLSTER_)) break;
		F(OFS_RETURN) = qc::VR_AT11_Wid(i_77509);
		t0 = qc::VR_WeaponUtil_EntHasWeapon(p, F(OFS_RETURN)) != 0.0f;
		if (QI(t0))
		{
			owns = owns + 1.0f;
		}
		i_77509 = i_77509 + 1.0f;
	}
	// ar_wave, hums, held, worn, planned, owns, VR_AT11_N));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74630, "arena: t11 live wave %g: %g armed humanoids (%g holding a gu..."), G->ar_wave, hums, held, worn, planned, owns, G->QVR_HS_RIGHT_HIP_HOLSTER_));
	// VR_AT_Check(owns == 0, sprintf("wave %g arrives with the player owning none of its humanoids' guns", ar_wave));
	t0 = owns == 0.0f;
	QBUILTIN(qb::sprintf, QSTR(74631, "wave %g arrives with the player owning none of its humanoids..."), G->ar_wave);
	qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	// VR_AT_Check(planned > 0, sprintf("wave %g's plan has strong guns for its humanoids (%g of them)", ar_wave, planned));
	t0 = planned > 0.0f;
	QBUILTIN(qb::sprintf, QSTR(74632, "wave %g's plan has strong guns for its humanoids (%g of them..."), G->ar_wave, planned);
	qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	// VR_AT_Check(worn == planned, sprintf("its humanoids hold its %g tier-2 and tier-3 guns (%g hold one)", planned, worn));
	t0 = worn == planned;
	QBUILTIN(qb::sprintf, QSTR(74633, "its humanoids hold its %g tier-2 and tier-3 guns (%g hold on..."), planned, worn);
	qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	// VR_AT_Check(held >= worn, "and those guns are props in their hands, not a number in a field");
	qc::VR_AT_Check(float(held >= worn), QSTR(74634, "and those guns are props in their hands, not a number in a f..."));
	// VR_AT_End();
	qc::VR_AT_End();
	// }
}

// vr_arena_test.qc:2627
void VR_AT12_SkillBegin (float xSkill)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT12_SkillBegin, 2);
	float i;
	// VR_AT_SetSkill(xSkill);
	qc::VR_AT_SetSkill(xSkill);
	// for(i = 0; i < AR_T12_ROWS; i++) { vr_at12_first[i] = 0; vr_at12_ntr[i] = 0; vr_at12_npool[i] = 0; }
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < 34.0f)) break;
		qc::ArraySet_vr_at12_first(i, 0.0f);
		qc::ArraySet_vr_at12_ntr(i, 0.0f);
		qc::ArraySet_vr_at12_npool(i, 0.0f);
		i = i + 1.0f;
	}
	// vr_at12_early = 0;
	G->vr_at12_early = 0.0f;
	// vr_at12_bad = 0;
	G->vr_at12_bad = 0.0f;
	// vr_at12_short = 0;
	G->vr_at12_short = 0.0f;
	// vr_at12_trickled = 0;
	G->vr_at12_trickled = 0.0f;
	// vr_at12_bossDealt = 0;
	G->vr_at12_bossDealt = 0.0f;
	// vr_at12_offrow = 0;
	G->vr_at12_offrow = 0.0f;
	// }
}

// vr_arena_test.qc:2641
void VR_AT12_Count ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT12_Count, 1);
	float t1 = F(87717); // (read before written on a path: the VM's slot)
	float i, j, t0;
	// for(i = 0; i < AR_T12_ROWS; i++) { vr_at12_cnt[i] = 0; }
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < 34.0f)) break;
		qc::ArraySet_vr_at12_cnt(i, 0.0f);
		i = i + 1.0f;
	}
	// for(float j = 0; j < ar_plan_n; j++)
	j = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(j < G->ar_plan_n)) break;
		// if(!VR_AT_IsHumanoid(ar_plan_kind[j]) || ar_plan_boss[j] || ar_plan_gun[j] == AR_FIST) { continue; }
		t0 = !qc::VR_AT_IsHumanoid((qc::ArrayGet_ar_plan_kind(j), F(OFS_RETURN)));
		if (!QI(t0))
		{
			qc::ArrayGet_ar_plan_boss(j);
		}
		t0 = t0 || F(OFS_RETURN);
		if (!QI(t0))
		{
			qc::ArrayGet_ar_plan_gun(j);
			t1 = F(OFS_RETURN) == G->MGH_HORDE_SQUAD_CAT_ERROR_;
		}
		if (t0 || t1)
		{
			// i = VR_ARENA_GunRow(ar_plan_gun[j]);
		}
		else
		{
			i = qc::VR_ARENA_GunRow((qc::ArrayGet_ar_plan_gun(j), F(OFS_RETURN)));
			// if(i < 0) { vr_at12_offrow = vr_at12_offrow + 1; continue; }
			if (i < 0.0f)
			{
				G->vr_at12_offrow = G->vr_at12_offrow + 1.0f;
				// vr_at12_cnt[i] = vr_at12_cnt[i] + 1;
			}
			else
			{
				t0 = (qc::ArrayGet_vr_at12_cnt(i), F(OFS_RETURN)) + 1.0f;
				qc::ArraySet_vr_at12_cnt(i, t0);
				// }
			}
		}
		j = j + 1.0f;
	}
	// }
}

// vr_arena_test.qc:2655
void VR_AT12_Seed (float xSkill, float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT12_Seed, 2);
	float i, w, j, free, need, n, c, t0;
	bool t1;
	// cvar_set("vr_arena_seed", ftos(s));
	QBUILTIN(qb::ftos, s);
	QBUILTIN(qb::cvar_set, QSTR(51584, "vr_arena_seed"), F(OFS_RETURN));
	// for(w = 1; w <= AR_T12_LAST; w++)
	w = 1.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(w <= G->IID_LAVA_NAILGUN_)) break;
		// VR_ARENA_Plan(w);
		qc::VR_ARENA_Plan(w);
		// VR_AT12_Count();
		qc::VR_AT12_Count();
		// float free = 0;
		free = 0.0f;
		// for(j = 0; j < ar_plan_n; j++)
		j = 0.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(j < G->ar_plan_n)) break;
			// if(VR_AT_IsHumanoid(ar_plan_kind[j]) && !ar_plan_boss[j]) { free = free + 1; }
			t0 = qc::VR_AT_IsHumanoid((qc::ArrayGet_ar_plan_kind(j), F(OFS_RETURN)));
			t1 = t0 != 0.0f;
			if (t1)
			{
				t1 = !(qc::ArrayGet_ar_plan_boss(j), F(OFS_RETURN));
			}
			if (t0 && t1)
			{
				free = free + 1.0f;
			}
			// if(ar_plan_boss[j] && ar_plan_dealt[j]) { vr_at12_bossDealt = vr_at12_bossDealt + 1; }
			t0 = (qc::ArrayGet_ar_plan_boss(j), F(OFS_RETURN));
			if (t0 != 0.0f)
			{
				qc::ArrayGet_ar_plan_dealt(j);
			}
			if (t0 && F(OFS_RETURN))
			{
				G->vr_at12_bossDealt = G->vr_at12_bossDealt + 1.0f;
			}
			// }
			j = j + 1.0f;
		}
		// float need = 0;
		need = 0.0f;
		// for(i = 0; i < AR_T12_ROWS; i++) { need = need + VR_ARENA_GunCarriers(i, w); }
		i = 0.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(i < 34.0f)) break;
			need = need + qc::VR_ARENA_GunCarriers(i, w);
			i = i + 1.0f;
		}
		// if(need > free && xSkill == 1)
		t1 = xSkill == 1.0f;
		if ((need > free) && t1)
		{
			// dprint(sprintf("arena: t12 skill %g seed %g wave %g short: %g carriers, %g humanoids\n", xSkill, s, w, need, free));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74640, "arena: t12 skill %g seed %g wave %g short: %g carriers, %g h..."), xSkill, s, w, need, free));
		}
		// for(i = 0; i < AR_T12_ROWS; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(i < 34.0f)) break;
			// float n = vr_at12_cnt[i];
			n = (qc::ArrayGet_vr_at12_cnt(i), F(OFS_RETURN));
			// if(n > 0 && (vr_at12_first[i] == 0 || w < vr_at12_first[i])) { vr_at12_first[i] = w; }
			t0 = n > 0.0f;
			if (QI(t0))
			{
				t1 = (qc::ArrayGet_vr_at12_first(i), F(OFS_RETURN)) == 0.0f || w < (qc::ArrayGet_vr_at12_first(i), F(OFS_RETURN));
			}
			if (t0 && t1)
			{
				qc::ArraySet_vr_at12_first(i, w);
			}
			// if(w >= VR_ARENA_GunPoolFrom(i)) { vr_at12_npool[i] = vr_at12_npool[i] + n; }
			t0 = w >= qc::VR_ARENA_GunPoolFrom(i);
			if (QI(t0))
			{
				t0 = (qc::ArrayGet_vr_at12_npool(i), F(OFS_RETURN)) + n;
				qc::ArraySet_vr_at12_npool(i, t0);
				// else if(w >= VR_ARENA_GunEligible(i)) { vr_at12_ntr[i] = vr_at12_ntr[i] + n; }
			}
			else
			{
				t0 = w >= qc::VR_ARENA_GunEligible(i);
				if (QI(t0))
				{
					t0 = (qc::ArrayGet_vr_at12_ntr(i), F(OFS_RETURN)) + n;
					qc::ArraySet_vr_at12_ntr(i, t0);
				}
				// if(VR_ARENA_GunFrom(i) <= 0) { continue; }
			}
			t0 = qc::VR_ARENA_GunFrom(i) <= 0.0f;
			if (QI(t0))
			{
				// if(w < VR_ARENA_GunEligible(i) && n > 0) { vr_at12_early = vr_at12_early + 1; }
			}
			else
			{
				t0 = w < qc::VR_ARENA_GunEligible(i);
				t1 = n > 0.0f;
				if (t0 && t1)
				{
					G->vr_at12_early = G->vr_at12_early + 1.0f;
				}
				// float c = VR_ARENA_GunCarriers(i, w);
				c = qc::VR_ARENA_GunCarriers(i, w);
				// if(c <= 0) { continue; }
				if (c <= 0.0f)
				{
					// if(need > free) { vr_at12_short = vr_at12_short + 1; continue; }
				}
				else if (need > free)
				{
					G->vr_at12_short = G->vr_at12_short + 1.0f;
					// vr_at12_trickled = vr_at12_trickled + 1;
				}
				else
				{
					G->vr_at12_trickled = G->vr_at12_trickled + 1.0f;
					// if(n != c)
					if (n != c)
					{
						// vr_at12_bad = vr_at12_bad + 1;
						G->vr_at12_bad = G->vr_at12_bad + 1.0f;
						// i, VR_ARENA_GunName(i), n, c));
						I(OFS_RETURN) = qc::VR_ARENA_GunName(i);
						QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74644, "arena: t12 skill %g seed %g wave %g row %g (%s): %g carriers..."), xSkill, s, w, i, F(OFS_RETURN), n, c));
					}
					// }
				}
			}
			i = i + 1.0f;
		}
		// }
		w = w + 1.0f;
	}
	// }
}

// vr_arena_test.qc:2701
void VR_AT12_Finish (float xSkill)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT12_Finish, 1);
	float i, from, t0, t1, t2, t3;
	// for(i = 0; i < AR_T12_ROWS; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < 34.0f)) break;
		// float from = VR_ARENA_GunFrom(i);
		from = qc::VR_ARENA_GunFrom(i);
		// dprint(sprintf("arena: t12 skill %g row %g %s tier %g ok %g ", xSkill, i, VR_ARENA_GunName(i),
		I(OFS_RETURN) = qc::VR_ARENA_GunName(i);
		// VR_ARENA_GunTier(i), VR_ARENA_GunOk(i)));
		t0 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VR_ARENA_GunTier(i);
		t1 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VR_ARENA_GunOk(i);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74645, "arena: t12 skill %g row %g %s tier %g ok %g "), xSkill, i, t0, t1, F(OFS_RETURN)));
		// dprint(sprintf("eligible %g pool from %g first seen %g trickle %g pool %g\n", VR_ARENA_GunEligible(i),
		F(OFS_RETURN) = qc::VR_ARENA_GunEligible(i);
		// VR_ARENA_GunPoolFrom(i), vr_at12_first[i], vr_at12_ntr[i], vr_at12_npool[i]));
		t0 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VR_ARENA_GunPoolFrom(i);
		t1 = F(OFS_RETURN);
		qc::ArrayGet_vr_at12_first(i);
		t2 = F(OFS_RETURN);
		qc::ArrayGet_vr_at12_ntr(i);
		t3 = F(OFS_RETURN);
		qc::ArrayGet_vr_at12_npool(i);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74646, "eligible %g pool from %g first seen %g trickle %g pool %g\n"), t0, t1, t2, t3, F(OFS_RETURN)));
		// if(!VR_ARENA_GunOk(i))
		t0 = qc::VR_ARENA_GunOk(i);
		if (!QI(t0))
		{
			// VR_AT_Check(vr_at12_first[i] == 0, sprintf("skill %g: %s (not in this game) never comes", xSkill, VR_ARENA_GunName(i)));
			t0 = (qc::ArrayGet_vr_at12_first(i), F(OFS_RETURN)) == 0.0f;
			I(OFS_RETURN) = qc::VR_ARENA_GunName(i);
			QBUILTIN(qb::sprintf, QSTR(74647, "skill %g: %s (not in this game) never comes"), xSkill, F(OFS_RETURN));
			qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
			// else if(from > 0)
		}
		else if (from > 0.0f)
		{
			// VR_AT_Check(vr_at12_first[i] == VR_ARENA_GunEligible(i),
			qc::ArrayGet_vr_at12_first(i);
			t0 = F(OFS_RETURN);
			t0 = t0 == qc::VR_ARENA_GunEligible(i);
			// sprintf("skill %g: %s first at wave %g, the table's %g", xSkill, VR_ARENA_GunName(i),
			I(OFS_RETURN) = qc::VR_ARENA_GunName(i);
			// vr_at12_first[i], VR_ARENA_GunEligible(i)));
			t1 = F(OFS_RETURN);
			qc::ArrayGet_vr_at12_first(i);
			t2 = F(OFS_RETURN);
			F(OFS_RETURN) = qc::VR_ARENA_GunEligible(i);
			QBUILTIN(qb::sprintf, QSTR(74648, "skill %g: %s first at wave %g, the table's %g"), xSkill, t1, t2, F(OFS_RETURN));
			qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
			// else
			// VR_AT_Check(vr_at12_first[i] > 0, sprintf("skill %g: %s (a bottom rung) comes", xSkill, VR_ARENA_GunName(i)));
		}
		else
		{
			t0 = (qc::ArrayGet_vr_at12_first(i), F(OFS_RETURN)) > 0.0f;
			I(OFS_RETURN) = qc::VR_ARENA_GunName(i);
			QBUILTIN(qb::sprintf, QSTR(74649, "skill %g: %s (a bottom rung) comes"), xSkill, F(OFS_RETURN));
			qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
			// }
		}
		i = i + 1.0f;
	}
	// VR_AT_Check(vr_at12_first[1] == 2, sprintf("skill %g: the nail pistol first at wave 2 (its own plan)", xSkill));
	t0 = G->vr_at12_first[1] == 2.0f;
	QBUILTIN(qb::sprintf, QSTR(74650, "skill %g: the nail pistol first at wave 2 (its own plan)"), xSkill);
	qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	// VR_AT_Check(vr_at12_first[0] == AR_GUN_FIRST, sprintf("skill %g: the shotgun first at wave 3", xSkill));
	t0 = G->vr_at12_first[0] == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	QBUILTIN(qb::sprintf, QSTR(74651, "skill %g: the shotgun first at wave 3"), xSkill);
	qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	// VR_AT_Check(vr_at12_early == 0, sprintf("skill %g: no gun before its wave (%g seen)", xSkill, vr_at12_early));
	t0 = G->vr_at12_early == 0.0f;
	QBUILTIN(qb::sprintf, QSTR(74652, "skill %g: no gun before its wave (%g seen)"), xSkill, G->vr_at12_early);
	qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	// VR_AT_Check(vr_at12_offrow == 0, sprintf("skill %g: every humanoid's gun is one of the table's (%g not)", xSkill, vr_at12_offrow));
	t0 = G->vr_at12_offrow == 0.0f;
	QBUILTIN(qb::sprintf, QSTR(74653, "skill %g: every humanoid's gun is one of the table's (%g not..."), xSkill, G->vr_at12_offrow);
	qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	// VR_AT_Check(vr_at12_bad == 0 && vr_at12_trickled > 0, sprintf("skill %g: every trickle wave carries the table's count (%g of %g off)",
	t0 = (G->vr_at12_bad == 0.0f) && (G->vr_at12_trickled > 0.0f);
	// xSkill, vr_at12_bad, vr_at12_trickled));
	QBUILTIN(qb::sprintf, QSTR(74654, "skill %g: every trickle wave carries the table's count (%g o..."), xSkill, G->vr_at12_bad, G->vr_at12_trickled);
	qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	// VR_AT_Check(vr_at12_bossDealt == 0, sprintf("skill %g: the bosses keep their own picks", xSkill));
	t0 = G->vr_at12_bossDealt == 0.0f;
	QBUILTIN(qb::sprintf, QSTR(74655, "skill %g: the bosses keep their own picks"), xSkill);
	qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	// if(xSkill == 1) { VR_AT_Check(vr_at12_short == 0, "Normal: no trickle wave is short of humanoids"); }
	if (xSkill == 1.0f)
	{
		qc::VR_AT_Check(float(G->vr_at12_short == 0.0f), QSTR(74656, "Normal: no trickle wave is short of humanoids"));
	}
	// dprint(sprintf("arena: t12 skill %g trickle waves %g, short %g\n", xSkill, vr_at12_trickled, vr_at12_short));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74657, "arena: t12 skill %g trickle waves %g, short %g\n"), xSkill, G->vr_at12_trickled, G->vr_at12_short));
	// }
}

// vr_arena_test.qc:2738
float VR_AT12_SkillAt (float k)
{
	const FnFrame frame (fnum::VR_AT12_SkillAt, 2);
	// float(float k) VR_AT12_SkillAt = { if(k == 0) { return 1; } if(k == 1) { return 0; } return k; }
	if (k == 0.0f)
	{
		return 1.0f;
	}
	if (k == 1.0f)
	{
		return 0.0f;
	}
	return k;
}

// vr_arena_test.qc:2741
void VR_AT12_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT12_Run, 2);
	float t1 = F(77504); // (read before written on a path: the VM's slot)
	float sng, pf, i, rowsOk, t0;
	// float sng = VR_ARENA_GunRow(WID_SUPER_NAILGUN);
	sng = qc::VR_ARENA_GunRow(7.0f);
	// float pf = VR_ARENA_GunPoolFrom(sng);
	pf = qc::VR_ARENA_GunPoolFrom(sng);
	// float rowsOk = TRUE;
	rowsOk = G->TRUE_;
	// for(i = 0; i < AR_GUN_N; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < G->IID_PLASMA_GUN_)) break;
		// if(VR_ARENA_GunRow(VR_ARENA_GunWid(i)) != i) { rowsOk = FALSE; }
		t0 = qc::VR_ARENA_GunRow(qc::VR_ARENA_GunWid(i)) != i;
		if (QI(t0))
		{
			rowsOk = G->cVR_OffHand;
		}
		// if(i > 0 && VR_ARENA_GunFrom(i) < VR_ARENA_GunFrom(i - 1)) { rowsOk = FALSE; }
		t0 = i > 0.0f;
		if (QI(t0))
		{
			F(OFS_RETURN) = qc::VR_ARENA_GunFrom(i);
			t1 = F(OFS_RETURN);
			t1 = t1 < qc::VR_ARENA_GunFrom(i - 1.0f);
		}
		if (t0 && t1)
		{
			rowsOk = G->cVR_OffHand;
		}
		// }
		i = i + 1.0f;
	}
	// VR_AT_Check(rowsOk, "each row of the weapon schedule is its own code, the rows in the order of their waves");
	qc::VR_AT_Check(rowsOk, QSTR(74658, "each row of the weapon schedule is its own code, the rows in..."));
	// VR_AT_Check(VR_ARENA_WeaponTier(AR_SP_GRUNT, WID_REVOLVER) == 2 && VR_ARENA_WeaponTier(AR_SP_GRUNT, WID_ENFRIFLE) == 2 &&
	t0 = qc::VR_ARENA_WeaponTier(G->cVR_OffHand, 31.0f) == 2.0f;
	if (QI(t0))
	{
		t1 = qc::VR_ARENA_WeaponTier(G->cVR_OffHand, 16.0f) == 2.0f;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// VR_ARENA_WeaponTier(AR_SP_GRUNT, WID_ADPYRO) == 3 && VR_ARENA_WeaponTier(AR_SP_GRUNT, WID_CROWBAR) == 1 &&
		t1 = qc::VR_ARENA_WeaponTier(G->cVR_OffHand, 26.0f) == 3.0f;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = qc::VR_ARENA_WeaponTier(G->cVR_OffHand, 17.0f) == 1.0f;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// VR_ARENA_WeaponTier(AR_SP_GRUNT, VR_AG_CODE_ADMELEE + VR_ADMELEE_DKNIGHT) == 2,
		t1 = qc::VR_ARENA_WeaponTier(G->cVR_OffHand, 112.0f) == 2.0f;
	}
	// "the new rows' tiers: the revolver and the rifles the second, the flamethrower the third, the crowbar the first");
	qc::VR_AT_Check(float(t0 && t1), QSTR(74659, "the new rows' tiers: the revolver and the rifles the second,..."));
	// VR_AT_Check(VR_ARENA_GunWeight(sng, pf) > 0 && VR_ARENA_GunWeight(sng, pf) < VR_ARENA_GunWeight(sng, pf + 4),
	t0 = qc::VR_ARENA_GunWeight(sng, pf) > 0.0f;
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VR_ARENA_GunWeight(sng, pf);
		F(OFS_PARM0) = sng;
		F(OFS_PARM1) = pf + 4.0f;
		t1 = F(OFS_RETURN);
		QCPP_CALL(758518, 2, qct::VR_ARENA_GunWeight);
		t1 = t1 < F(OFS_RETURN);
	}
	// "a gun joining the pool starts rarer than it gets");
	qc::VR_AT_Check(float(t0 && t1), QSTR(74660, "a gun joining the pool starts rarer than it gets"));
	// VR_AT_Check(VR_ARENA_GunWeight(0, 25) < VR_ARENA_GunWeight(0, 5) && VR_ARENA_GunWeight(0, 60) > 0,
	F(OFS_RETURN) = qc::VR_ARENA_GunWeight(0.0f, 25.0f);
	t0 = F(OFS_RETURN);
	t0 = t0 < qc::VR_ARENA_GunWeight(0.0f, 5.0f);
	if (QI(t0))
	{
		t1 = qc::VR_ARENA_GunWeight(0.0f, 60.0f) > 0.0f;
	}
	// "the shotgun fades from the pool as the waves go, never to nothing");
	qc::VR_AT_Check(float(t0 && t1), QSTR(74661, "the shotgun fades from the pool as the waves go, never to no..."));
	// VR_AT_Check(VR_ARENA_GunWeight(sng, pf - 1) == 0 && VR_ARENA_GunCarriers(sng, pf - 1) == 2 &&
	t0 = qc::VR_ARENA_GunWeight(sng, pf - 1.0f) == 0.0f;
	if (QI(t0))
	{
		t1 = qc::VR_ARENA_GunCarriers(sng, pf - 1.0f) == 2.0f;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// VR_ARENA_GunCarriers(sng, pf) == 0, "a gun on its trickle is not in the pool, then is only the pool");
		t1 = qc::VR_ARENA_GunCarriers(sng, pf) == 0.0f;
	}
	qc::VR_AT_Check(float(t0 && t1), QSTR(74662, "a gun on its trickle is not in the pool, then is only the po..."));
	// vr_at12_k = 0;
	G->vr_at12_k = 0.0f;
	// vr_at12_s = 1;
	G->vr_at12_s = 1.0f;
	// VR_AT12_SkillBegin(VR_AT12_SkillAt(0));
	qc::VR_AT12_SkillBegin(qc::VR_AT12_SkillAt(0.0f));
	// vr_at_until = time + 120;
	G->vr_at_until = G->time + 120.0f;
	// }
}

// vr_arena_test.qc:2772
void VR_AT12_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT12_Frame, 2);
	float sk;
	// float sk = VR_AT12_SkillAt(vr_at12_k);
	sk = qc::VR_AT12_SkillAt(G->vr_at12_k);
	// VR_AT12_Seed(sk, vr_at12_s);
	qc::VR_AT12_Seed(sk, G->vr_at12_s);
	// vr_at12_s = vr_at12_s + 1;
	G->vr_at12_s = G->vr_at12_s + 1.0f;
	// if(vr_at12_s <= AR_T12_SEEDS) { return; }
	if (G->vr_at12_s <= G->IID_NAILS_)
	{
		return;
	}
	// VR_AT12_Finish(sk);
	qc::VR_AT12_Finish(sk);
	// vr_at12_k = vr_at12_k + 1;
	G->vr_at12_k = G->vr_at12_k + 1.0f;
	// vr_at12_s = 1;
	G->vr_at12_s = 1.0f;
	// if(vr_at12_k >= 4) { VR_AT_SetSkill(1); VR_AT_End(); return; }
	if (G->vr_at12_k >= 4.0f)
	{
		qc::VR_AT_SetSkill(1.0f);
		qc::VR_AT_End();
		return;
	}
	// VR_AT12_SkillBegin(VR_AT12_SkillAt(vr_at12_k));
	qc::VR_AT12_SkillBegin(qc::VR_AT12_SkillAt(G->vr_at12_k));
	// }
}

// vr_arena_test.qc:2795
float VR_AT13_Wave (float i)
{
	const FnFrame frame (fnum::VR_AT13_Wave, 2);
	// float(float i) VR_AT13_Wave = { if(i == 0) { return 8; } if(i == 1) { return 12; } return 16; }
	if (i == 0.0f)
	{
		return 8.0f;
	}
	if (i == 1.0f)
	{
		return 12.0f;
	}
	return 16.0f;
}

// vr_arena_test.qc:2798
int VR_AT13_Blocker (glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT13_Blocker, 1);
	int b;
	// entity b = spawn();
	b = QBUILTINI(qb::spawn);
	// b.classname = "vr_at13_blocker";
	Ent (b).set (&qfields::classname, game::Str (QSTR(74663, "vr_at13_blocker")));
	// setmodel(b, "progs/player.mdl");
	QBUILTIN(qb::setmodel, b, QSTR(55482, "progs/player.mdl"));
	// b.solid = SOLID_TRIGGER;
	Ent (b).set (&qfields::solid, G->TRUE_);
	// setsize(b, '-16 -16 0', '16 16 56');
	QBUILTIN(qb::setsize, b, glm::vec3(-16.0f, -16.0f, 0.0f), glm::vec3(16.0f, 16.0f, 56.0f));
	// setorigin(b, xAt);
	QBUILTIN(qb::setorigin, b, xAt);
	// return b;
	return b;
}

// vr_arena_test.qc:2809
void VR_AT13_Next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT13_Next, 2);
	// vr_at13_target = VR_AT13_Wave(vr_at13_n);
	F(OFS_PARM0) = G->vr_at13_n;
	QCPP_CALL(758617, 1, qct::VR_AT13_Wave);
	G->vr_at13_target = F(OFS_RETURN);
	// VR_ARENA_FastForward(vr_at13_target);
	F(OFS_PARM0) = G->vr_at13_target;
	QCPP_CALL(758620, 1, qct::VR_ARENA_FastForward);
	// vr_at13_kill = time + AR_T13_KILL;
	G->vr_at13_kill = G->time + G->TRUE_;
	// vr_at_until = time + 240;
	G->vr_at_until = G->time + 240.0f;
	// }
}

// vr_arena_test.qc:2817
void VR_AT13_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT13_Begin, 1);
	float i, total, t0;
	int g_, it, p, b, s;
	glm::vec3 f;
	// if(!ar_mgr) { VR_AT_Check(FALSE, "test 13 needs the arena (vrarena)"); VR_AT_End(); return; }
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check(G->cVR_OffHand, QSTR(74664, "test 13 needs the arena (vrarena)"));
		qc::VR_AT_End();
		return;
	}
	// entity g = VR_ARENA_SpawnSpot(1, 0);
	g_ = qc::VR_ARENA_SpawnSpot(1.0f, 0.0f);
	// entity it = VR_ARENA_ItemSpot(0);
	it = qc::VR_ARENA_ItemSpot(0.0f);
	// entity p = VR_PlayerAlive();
	p = qc::VR_PlayerAlive();
	// if(!g || !it || !p) { VR_AT_Check(FALSE, "test 13 needs vrarena's places and a player"); VR_AT_End(); return; }
	t0 = QCPP_ENOT(g_) || QCPP_ENOT(it);
	if (t0 || QCPP_ENOT(p))
	{
		qc::VR_AT_Check(G->cVR_OffHand, QSTR(74665, "test 13 needs vrarena's places and a player"));
		qc::VR_AT_End();
		return;
	}
	// entity b = VR_AT13_Blocker(g.origin + '0 0 8');
	b = qc::VR_AT13_Blocker(E(g_)->origin + glm::vec3(0.0f, 0.0f, 8.0f));
	// VR_AT_Check(VR_ARENA_PlaceTaken(g.origin), "a thing standing on a spawn place takes it");
	qc::VR_AT_Check(qc::VR_ARENA_PlaceTaken(E(g_)->origin), QSTR(74666, "a thing standing on a spawn place takes it"));
	// remove(b);
	QBUILTIN(qb::remove, b);
	// VR_AT_Check(!VR_ARENA_PlaceTaken(g.origin), "the same place empty is free");
	qc::VR_AT_Check(float(!qc::VR_ARENA_PlaceTaken(E(g_)->origin)), QSTR(74667, "the same place empty is free"));
	// b = VR_AT13_Blocker(it.origin + '0 0 8');
	b = qc::VR_AT13_Blocker(E(it)->origin + glm::vec3(0.0f, 0.0f, 8.0f));
	// vector f = VR_ARENA_FreeNear(it.origin);
	f = qc::VR_ARENA_FreeNear(E(it)->origin);
	// VR_AT_Check(ar_place_ok && f != it.origin, "a drop's place with a thing on it is stepped round");
	t0 = G->ar_place_ok != 0.0f;
	if (QI(t0))
	{
		t0 = qvne(f, E(it)->origin);
	}
	qc::VR_AT_Check(float(G->ar_place_ok && t0), QSTR(74668, "a drop's place with a thing on it is stepped round"));
	// VR_AT_Check(VR_ARENA_BoxBlocker(f + '-16 -16 8', f + '32 32 64', world) == world, "the step's box is clear");
	I(OFS_RETURN) = qc::VR_ARENA_BoxBlocker(f + glm::vec3(-16.0f, -16.0f, 8.0f), f + glm::vec3(32.0f, 32.0f, 64.0f), G->world.ofs ());
	qc::VR_AT_Check(float(I(OFS_RETURN) == G->world.ofs ()), QSTR(74669, "the step's box is clear"));
	// remove(b);
	QBUILTIN(qb::remove, b);
	// setorigin(p, g.origin + '0 0 24');
	QBUILTIN(qb::setorigin, p, E(g_)->origin + glm::vec3(0.0f, 0.0f, 24.0f));
	// p.velocity = '0 0 0';
	Ent (p).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// float total = 0;
	total = 0.0f;
	// entity s = find(world, classname, "info_arena_item");
	s = QBUILTINI(qb::find, G->world, fld::classname, QSTR(72278, "info_arena_item"));
	// while(s) { total = total + 1; s = find(s, classname, "info_arena_item"); }
	for (;;)
	{
		frame.loop (1);
		if (!s) break;
		total = total + 1.0f;
		s = QBUILTINI(qb::find, s, fld::classname, QSTR(72278, "info_arena_item"));
	}
	// for(i = 0; i < total; i++) { VR_ARENA_SpawnDrop(1, VR_ARENA_ItemSpot(i).origin); }
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < total)) break;
		qc::VR_ARENA_SpawnDrop(1.0f, E(qc::VR_ARENA_ItemSpot(i))->origin);
		i = i + 1.0f;
	}
	// ar_overlaps = 0;
	G->ar_overlaps = 0.0f;
	// ar_spawn_scans = 0;
	G->ar_spawn_scans = 0.0f;
	// vr_at13_planned = 0;
	G->vr_at13_planned = 0.0f;
	// vr_at13_n = 0;
	G->vr_at13_n = 0.0f;
	// VR_AT13_Next();
	qc::VR_AT13_Next();
	// dprint(sprintf("arena: t13 player on %s, %g medkits laid on the item points\n", vtos(g.origin), total));
	QBUILTIN(qb::vtos, E(g_)->origin);
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74670, "arena: t13 player on %s, %g medkits laid on the item points\n"), F(OFS_RETURN), total));
	// }
}

// vr_arena_test.qc:2852
void VR_AT13_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT13_Frame, 2);
	float t0;
	// if(ar_wave != vr_at13_target) { return; }
	if (G->ar_wave != G->vr_at13_target)
	{
		return;
	}
	// if(VR_ARENA_Between()) // (its clear ran: its drops are down)
	t0 = qc::VR_ARENA_Between() != 0.0f;
	if (QI(t0))
	{
		// vr_at13_planned = vr_at13_planned + ar_plan_n;
		G->vr_at13_planned = G->vr_at13_planned + G->ar_plan_n;
		// ar_wave, ar_plan_live, ar_wave_kills, ar_drop_health, ar_drop_armour, ar_spawn_scans, ar_overlaps));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74671, "arena: t13 wave %g: %g foes in, %g felled, %g medkits %g arm..."), G->ar_wave, G->ar_plan_live, G->ar_wave_kills, G->ar_drop_health, G->ar_drop_armour, G->ar_spawn_scans, G->ar_overlaps));
		// VR_AT_Check(ar_plan_live == ar_plan_n, sprintf("wave %g put its whole plan in the field", ar_wave));
		t0 = G->ar_plan_live == G->ar_plan_n;
		QBUILTIN(qb::sprintf, QSTR(74560, "wave %g put its whole plan in the field"), G->ar_wave);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT_Check(ar_drop_health == VR_ARENA_MedkitCount(ar_wave),
		F(OFS_RETURN) = qc::VR_ARENA_MedkitCount(G->ar_wave);
		t0 = G->ar_drop_health == F(OFS_RETURN);
		// sprintf("wave %g's medkits all found room beside the ones lying there", ar_wave));
		QBUILTIN(qb::sprintf, QSTR(74672, "wave %g's medkits all found room beside the ones lying there"), G->ar_wave);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// vr_at13_n = vr_at13_n + 1;
		G->vr_at13_n = G->vr_at13_n + 1.0f;
		// if(vr_at13_n >= 3)
		if (G->vr_at13_n >= 3.0f)
		{
			// VR_AT_Check(ar_spawn_scans >= vr_at13_planned, sprintf("every spawn was scanned (%g)", ar_spawn_scans));
			t0 = G->ar_spawn_scans >= G->vr_at13_planned;
			QBUILTIN(qb::sprintf, QSTR(74673, "every spawn was scanned (%g)"), G->ar_spawn_scans);
			qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
			// VR_AT_Check(ar_overlaps == 0, sprintf("no spawn overlapped anything (%g did)", ar_overlaps));
			t0 = G->ar_overlaps == 0.0f;
			QBUILTIN(qb::sprintf, QSTR(74674, "no spawn overlapped anything (%g did)"), G->ar_overlaps);
			qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
			// VR_AT_End();
			qc::VR_AT_End();
			// return;
			return;
		}
		// VR_AT13_Next();
		qc::VR_AT13_Next();
		// return;
		return;
	}
	// if(time >= vr_at13_kill && VR_ARENA_CountAlive() > 0)
	if (G->time >= G->vr_at13_kill && qc::VR_ARENA_CountAlive() > 0.0f)
	{
		// VR_AT_KillOne(ar_wave);
		qc::VR_AT_KillOne(G->ar_wave);
		// vr_at13_kill = time + AR_T13_KILL;
		G->vr_at13_kill = G->time + G->TRUE_;
	}
	// }
}

// vr_arena_test.qc:2892
void VR_AT14_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT14_Begin, 1);
	float t1 = F(87717); // (read before written on a path: the VM's slot)
	bool t0;
	// if(!ar_mgr) { VR_AT_Check(FALSE, "test 14 needs the arena"); VR_AT_End(); return; }
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check(G->cVR_OffHand, QSTR(74675, "test 14 needs the arena"));
		qc::VR_AT_End();
		return;
	}
	// VR_AT_Check(VR_ARENA_BossName(5) == "an enforcer" && VR_ARENA_BossName(6) == "", "a boss wave's countdown names its boss");
	t0 = QCPP_SEQ(qc::VR_ARENA_BossName(5.0f), QSTR(72330, "an enforcer"));
	if (t0)
	{
		t1 = QCPP_SEQ(qc::VR_ARENA_BossName(6.0f), QSTR(53425, ""));
	}
	qc::VR_AT_Check(float(t0 && t1), QSTR(74676, "a boss wave's countdown names its boss"));
	// vr_at14_from = 4;
	G->vr_at14_from = 4.0f;
	// vr_at14_state = 0;
	G->vr_at14_state = 0.0f;
	// VR_ARENA_FastForward(vr_at14_from);
	qc::VR_ARENA_FastForward(G->vr_at14_from);
	// vr_at_until = time + 200;
	G->vr_at_until = G->time + 200.0f;
	// }
}

// vr_arena_test.qc:2902
void VR_AT14_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT14_Frame, 2);
	float t1 = F(87717); // (read before written on a path: the VM's slot)
	float rest, cd, t0;
	// if(vr_at14_state == 0) // (the wave cleared by the test, a foe at a time)
	if (G->vr_at14_state == 0.0f)
	{
		// if(ar_wave != vr_at14_from || VR_ARENA_Between()) { return; }
		if (G->ar_wave != G->vr_at14_from || qc::VR_ARENA_Between())
		{
			return;
		}
		// if(ar_plan_left == 0 && VR_ARENA_CountAlive() > 0) { VR_AT_KillOne(ar_wave); }
		t0 = G->ar_plan_left == 0.0f;
		if (QI(t0))
		{
			t1 = qc::VR_ARENA_CountAlive() > 0.0f;
		}
		if (t0 && t1)
		{
			qc::VR_AT_KillOne(G->ar_wave);
			// else if(VR_ARENA_CountAlive() > 0) { VR_AT_KillOne(ar_wave); }
		}
		else
		{
			t0 = qc::VR_ARENA_CountAlive() > 0.0f;
			if (QI(t0))
			{
				qc::VR_AT_KillOne(G->ar_wave);
			}
			// if(ar_plan_left == 0 && VR_ARENA_CountAlive() == 0) { vr_at14_state = 1; }
		}
		t0 = G->ar_plan_left == 0.0f;
		if (QI(t0))
		{
			t1 = qc::VR_ARENA_CountAlive() == 0.0f;
		}
		if (t0 && t1)
		{
			G->vr_at14_state = 1.0f;
		}
		// return;
		return;
	}
	// if(vr_at14_state == 1) // (the rest: until the countdown begins)
	if (G->vr_at14_state == 1.0f)
	{
		// if(ar_count_at <= 0) { return; }
		if (G->ar_count_at <= 0.0f)
		{
			return;
		}
		// vr_at14_count_at = ar_count_at;
		G->vr_at14_count_at = G->ar_count_at;
		// vr_at14_sounds = ar_count_sounds - 1; // (the countdown's first tick came with its start)
		G->vr_at14_sounds = G->ar_count_sounds - 1.0f;
		// float rest = ar_count_at - ar_rest_at;
		rest = G->ar_count_at - G->ar_rest_at;
		// dprint(sprintf("arena: t14 skill %g wave %g clear, rest %g s (table %g)\n", skill, vr_at14_from, rest, VR_ARENA_RestTime()));
		F(OFS_RETURN) = qc::VR_ARENA_RestTime();
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74677, "arena: t14 skill %g wave %g clear, rest %g s (table %g)\n"), G->skill, G->vr_at14_from, rest, F(OFS_RETURN)));
		// VR_AT_Check(fabs(rest - VR_ARENA_RestTime()) < AR_T14_EPS, sprintf("skill %g: the rest is %g s", skill, VR_ARENA_RestTime()));
		F(OFS_RETURN) = qbi::fabs(rest - qc::VR_ARENA_RestTime());
		t0 = F(OFS_RETURN) < G->VR_MELEE_FREE_GRIP_;
		F(OFS_RETURN) = qc::VR_ARENA_RestTime();
		QBUILTIN(qb::sprintf, QSTR(74678, "skill %g: the rest is %g s"), G->skill, F(OFS_RETURN));
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// vr_at14_state = 2;
		G->vr_at14_state = 2.0f;
		// return;
		return;
	}
	// if(vr_at14_state == 2) // (the countdown: until the next wave begins)
	if (G->vr_at14_state == 2.0f)
	{
		// if(ar_wave != vr_at14_from + 1) { return; }
		if (G->ar_wave != (G->vr_at14_from + 1.0f))
		{
			return;
		}
		// float cd = ar_wave_at - vr_at14_count_at;
		cd = G->ar_wave_at - G->vr_at14_count_at;
		// dprint(sprintf("arena: t14 skill %g wave %g countdown %g s, %g lines\n", skill, ar_wave, cd, ar_count_said));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74679, "arena: t14 skill %g wave %g countdown %g s, %g lines\n"), G->skill, G->ar_wave, cd, G->ar_count_said));
		// VR_AT_Check(fabs(cd - 5) < AR_T14_EPS, sprintf("skill %g: the countdown is 5 s", skill));
		t0 = qbi::fabs(cd - 5.0f) < G->VR_MELEE_FREE_GRIP_;
		QBUILTIN(qb::sprintf, QSTR(74680, "skill %g: the countdown is 5 s"), G->skill);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT_Check(ar_count_said == 5, sprintf("skill %g: the countdown said 5 lines", skill));
		t0 = G->ar_count_said == 5.0f;
		QBUILTIN(qb::sprintf, QSTR(74681, "skill %g: the countdown said 5 lines"), G->skill);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// dprint(sprintf("arena: t14 skill %g countdown sounds %g\n", skill, ar_count_sounds - vr_at14_sounds));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74682, "arena: t14 skill %g countdown sounds %g\n"), G->skill, G->ar_count_sounds - G->vr_at14_sounds));
		// VR_AT_Check(ar_count_sounds - vr_at14_sounds == 6, sprintf("skill %g: the countdown beeped 6 times", skill));
		t0 = (G->ar_count_sounds - G->vr_at14_sounds) == 6.0f;
		QBUILTIN(qb::sprintf, QSTR(74683, "skill %g: the countdown beeped 6 times"), G->skill);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// if(skill >= 2) { VR_AT_End(); return; }
		if (G->skill >= 2.0f)
		{
			qc::VR_AT_End();
			return;
		}
		// VR_AT_SetSkill(2);
		qc::VR_AT_SetSkill(2.0f);
		// vr_at14_from = ar_wave;
		G->vr_at14_from = G->ar_wave;
		// vr_at14_state = 0;
		G->vr_at14_state = 0.0f;
		// return;
		return;
	}
	// }
}

// vr_arena_test.qc:2956
void VR_AT15_Picks (float xSeed, float xRow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT15_Picks, 2);
	float t1 = F(77508); // (read before written on a path: the VM's slot)
	float i, j, t0;
	int p;
	glm::vec3 f;
	// cvar_set("vr_arena_seed", ftos(xSeed));
	QBUILTIN(qb::ftos, xSeed);
	QBUILTIN(qb::cvar_set, QSTR(51584, "vr_arena_seed"), F(OFS_RETURN));
	// VR_ARENA_ScatterBegin(4);
	qc::VR_ARENA_ScatterBegin(4.0f);
	// entity p = VR_PlayerAlive();
	p = qc::VR_PlayerAlive();
	// for(i = 0; i < AR_T15_PICKS; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < 6.0f)) break;
		// vector f = VR_ARENA_ScatterPlace();
		f = qc::VR_ARENA_ScatterPlace();
		// VR_AT_Check(ar_place_ok, sprintf("seed %g: pick %g found a place", xSeed, i));
		QBUILTIN(qb::sprintf, QSTR(74684, "seed %g: pick %g found a place"), xSeed, i);
		qc::VR_AT_Check(G->ar_place_ok, QI(F(OFS_RETURN)));
		// VR_AT_Check(!p || vlen(f + '0 0 24' - p.origin) >= AR_SCATTER_NEAR, sprintf("seed %g: pick %g off the player", xSeed, i));
		t0 = QCPP_ENOT(p);
		if (!QI(t0))
		{
			t1 = qbi::vlen((f + glm::vec3(0.0f, 0.0f, 24.0f)) - E(p)->origin) >= G->QVR_VRBITS0_MAINHAND_RELOADING_;
		}
		t0 = t0 || t1;
		QBUILTIN(qb::sprintf, QSTR(74685, "seed %g: pick %g off the player"), xSeed, i);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// vr_at15_pick[xRow * AR_T15_PICKS + i] = f;
		qc::ArraySet_vr_at15_pick((((xRow * 6.0f) + i) * 3.0f) / 3.0f, f);
		// for(j = 0; j < i; j++)
		j = 0.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(j < i)) break;
			// VR_AT_Check(vlen(vr_at15_pick[xRow * AR_T15_PICKS + j] - f) >= AR_SCATTER_GAP,
			F(OFS_RETURN) = qbi::vlen((qc::ArrayGet_vr_at15_pick((((xRow * 6.0f) + j) * 3.0f) / 3.0f), QV(OFS_RETURN)) - f);
			t0 = F(OFS_RETURN) >= G->ad_SPEED_ROCSTEERDIS;
			// sprintf("seed %g: picks %g and %g apart", xSeed, j, i));
			QBUILTIN(qb::sprintf, QSTR(74688, "seed %g: picks %g and %g apart"), xSeed, j, i);
			qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
			// }
			j = j + 1.0f;
		}
		// }
		i = i + 1.0f;
	}
	// vr_at15_high = vr_at15_high + ar_sc_high;
	G->vr_at15_high = G->vr_at15_high + G->ar_sc_high;
	// dprint(sprintf("arena: t15 seed %g picks %s %s %s ... (%g up high)\n", xSeed, vtos(vr_at15_pick[xRow * AR_T15_PICKS]),
	QBUILTIN(qb::vtos, (qc::ArrayGet_vr_at15_pick(((xRow * 6.0f) * 3.0f) / 3.0f), QV(OFS_RETURN)));
	// vtos(vr_at15_pick[xRow * AR_T15_PICKS + 1]), vtos(vr_at15_pick[xRow * AR_T15_PICKS + 2]), ar_sc_high));
	F(OFS_PARM0) = (((xRow * 6.0f) + 1.0f) * 3.0f) / 3.0f;
	t0 = F(OFS_RETURN);
	QCPP_CALL(759017, 1, qct::ArrayGet_vr_at15_pick);
	QBUILTIN(qb::vtos, QV(OFS_RETURN));
	F(OFS_PARM0) = (((xRow * 6.0f) + 2.0f) * 3.0f) / 3.0f;
	t1 = F(OFS_RETURN);
	QCPP_CALL(759025, 1, qct::ArrayGet_vr_at15_pick);
	QBUILTIN(qb::vtos, QV(OFS_RETURN));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74689, "arena: t15 seed %g picks %s %s %s ... (%g up high)\n"), xSeed, t0, t1, F(OFS_RETURN), G->ar_sc_high));
	// }
}

// vr_arena_test.qc:2981
float VR_AT15_OnPlace (glm::vec3 f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT15_OnPlace, 1);
	float k;
	glm::vec3 d, v0;
	// for(k = 0; k < ar_nav_n; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(k < G->ar_nav_n)) break;
		// vector d = (navplace(k) - '0 0 24') - f;
		v0 = QBUILTINV(qb::navplace, k) - glm::vec3(0.0f, 0.0f, 24.0f);
		d = v0 - f;
		// if(fabs(d_z) < 24 && vlen(d - d_z * '0 0 1') < 40) { return TRUE; }
		if (qbi::fabs(d.z) < 24.0f && qbi::vlen(d - (d.z * glm::vec3(0.0f, 0.0f, 1.0f))) < 40.0f)
		{
			return G->TRUE_;
		}
		// }
		k = k + 1.0f;
	}
	// return FALSE;
	return 0.0f;
}

// vr_arena_test.qc:2992
void VR_AT15_Places ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT15_Places, 3);
	float t4 = F(87717); // (read before written on a path: the VM's slot)
	float k, bad, top, inside, floored, covers, a, same;
	glm::vec3 v0 = QV(77522); // (read before written on a path: the VM's slot)
	glm::vec3 o, c, m, first, second;
	// float bad = 0;
	bad = 0.0f;
	// float top = 0;
	top = 0.0f;
	// for(k = 0; k < ar_nav_n; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop (2);
		v0.x = k < G->ar_nav_n;
		if (!QI(v0.x)) break;
		// vector o = navplace(k);
		o = QBUILTINV(qb::navplace, k);
		// tracebox(o, VEC_HULL_MIN, VEC_HULL_MAX, o, TRUE, world);
		QBUILTIN(qb::tracebox, o, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_, o, G->TRUE_, G->world);
		// float inside = trace_startsolid;
		inside = G->trace_startsolid;
		// tracebox(o, VEC_HULL_MIN, VEC_HULL_MAX, o - '0 0 4', TRUE, world); // (his box stands on it: on a stair's edge too)
		QBUILTIN(qb::tracebox, o, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_, o - glm::vec3(0.0f, 0.0f, 4.0f), G->TRUE_, G->world);
		// float floored = trace_fraction < 1 && !trace_startsolid;
		v0.x = G->trace_fraction < 1.0f;
		t4 = !G->trace_startsolid;
		floored = v0.x && t4;
		// if(inside || !floored)
		v0.x = !floored;
		v0.x = inside || v0.x;
		if (QI(v0.x))
		{
			// if(bad < 4) { dprint(sprintf("arena: t15 bad place %s: inside %g floor %g\n", vtos(o), inside, floored)); }
			v0.x = bad < 4.0f;
			if (QI(v0.x))
			{
				QBUILTIN(qb::vtos, o);
				QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74690, "arena: t15 bad place %s: inside %g floor %g\n"), F(OFS_RETURN), inside, floored));
			}
			// bad = bad + 1;
			bad = bad + 1.0f;
			// continue;
			// if(o_z - 24 > top) { top = o_z - 24; }
		}
		else
		{
			v0.x = o.z - 24.0f;
			v0.x = v0.x > top;
			if (QI(v0.x))
			{
				top = o.z - 24.0f;
			}
			// }
		}
		k = k + 1.0f;
	}
	// ar_nav_hi_n, bad, top));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74691, "arena: t15 %g walkable places (%g high), %g bad, highest flo..."), G->ar_nav_n, G->ar_nav_hi_n, bad, top));
	// VR_AT_Check(ar_nav_n >= 300, sprintf("the arena's walkable places found (%g)", ar_nav_n));
	v0.x = G->ar_nav_n >= 300.0f;
	QBUILTIN(qb::sprintf, QSTR(74692, "the arena's walkable places found (%g)"), G->ar_nav_n);
	qc::VR_AT_Check(v0.x, QI(F(OFS_RETURN)));
	// VR_AT_Check(ar_nav_n < AR_NAV_MAX, "the walk ended before its cap");
	qc::VR_AT_Check(float(G->ar_nav_n < G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_), QSTR(74693, "the walk ended before its cap"));
	// VR_AT_Check(bad == 0, sprintf("every walkable place has the player's room and floor under it (%g not)", bad));
	v0.x = bad == 0.0f;
	QBUILTIN(qb::sprintf, QSTR(74694, "every walkable place has the player's room and floor under i..."), bad);
	qc::VR_AT_Check(v0.x, QI(F(OFS_RETURN)));
	// VR_AT_Check(ar_nav_hi_n >= 20, sprintf("the high places are walked to (%g)", ar_nav_hi_n));
	v0.x = G->ar_nav_hi_n >= 20.0f;
	QBUILTIN(qb::sprintf, QSTR(74695, "the high places are walked to (%g)"), G->ar_nav_hi_n);
	qc::VR_AT_Check(v0.x, QI(F(OFS_RETURN)));
	// VR_AT_Check(top >= 250, sprintf("the tower tops and the wall walk are among them (highest %g)", top));
	v0.x = top >= 250.0f;
	QBUILTIN(qb::sprintf, QSTR(74696, "the tower tops and the wall walk are among them (highest %g)"), top);
	qc::VR_AT_Check(v0.x, QI(F(OFS_RETURN)));
	// float covers = 0;
	covers = 0.0f;
	// for(k = 0; k < ar_nav_n; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop (2);
		v0.x = k < G->ar_nav_n;
		if (!QI(v0.x)) break;
		// vector c = navplace(k);
		c = QBUILTINV(qb::navplace, k);
		// for(a = 0; a < 8; a++)
		a = 0.0f;
		for (;;)
		{
			frame.loop (2);
			v0.x = a < 8.0f;
			if (!QI(v0.x)) break;
			// vector m = '0 0 0';
			m = glm::vec3(0.0f, 0.0f, 0.0f);
			// m_x = 8 * rint(512 * cos(a * 0.785398) / 8); // (45 deg)
			v0.x = 512.0f * qbi::cos(a * 0.785398006f);
			m.x = 8.0f * qbi::rint(v0.x / 8.0f);
			// m_y = 8 * rint(512 * sin(a * 0.785398) / 8);
			v0.x = 512.0f * qbi::sin(a * 0.785398006f);
			m.y = 8.0f * qbi::rint(v0.x / 8.0f);
			// if(fabs(c_x - m_x) < 48 && fabs(c_y - m_y) < 48 && c_z - 24 > 40 && c_z - 24 < 60)
			v0.x = qbi::fabs(c.x - m.x) < 48.0f;
			if (QI(v0.x))
			{
				t4 = qbi::fabs(c.y - m.y) < 48.0f;
			}
			v0.x = v0.x && t4;
			if (QI(v0.x))
			{
				t4 = (c.z - 24.0f) > 40.0f;
			}
			v0.x = v0.x && t4;
			if (QI(v0.x))
			{
				t4 = (c.z - 24.0f) < 60.0f;
			}
			v0.x = v0.x && t4;
			if (QI(v0.x))
			{
				// if(covers < 4) { dprint(sprintf("arena: t15 a place on a cover's top %s\n", vtos(c))); }
				v0.x = covers < 4.0f;
				if (QI(v0.x))
				{
					QBUILTIN(qb::vtos, c);
					QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74697, "arena: t15 a place on a cover's top %s\n"), F(OFS_RETURN)));
				}
				// covers = covers + 1;
				covers = covers + 1.0f;
			}
			// }
			a = a + 1.0f;
		}
		// }
		k = k + 1.0f;
	}
	// VR_AT_Check(covers == 0, sprintf("no place on top of a 48-high cover (%g)", covers));
	v0.x = covers == 0.0f;
	QBUILTIN(qb::sprintf, QSTR(74698, "no place on top of a 48-high cover (%g)"), covers);
	qc::VR_AT_Check(v0.x, QI(F(OFS_RETURN)));
	// vr_at15_high = 0;
	G->vr_at15_high = 0.0f;
	// VR_AT15_Picks(3, 0);
	qc::VR_AT15_Picks(3.0f, 0.0f);
	// VR_AT15_Picks(11, 1);
	qc::VR_AT15_Picks(11.0f, 1.0f);
	// VR_AT15_Picks(29, 2);
	qc::VR_AT15_Picks(29.0f, 2.0f);
	// float same = 0;
	same = 0.0f;
	// for(k = 0; k < AR_T15_PICKS; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop (2);
		v0.x = k < 6.0f;
		if (!QI(v0.x)) break;
		// if(vlen(vr_at15_pick[k] - vr_at15_pick[AR_T15_PICKS + k]) < 1) { same = same + 1; }
		v0.x = k * 3.0f;
		qc::ArrayGet_vr_at15_pick(v0.x / 3.0f);
		v0.x = 6.0f + k;
		v0.x = v0.x * 3.0f;
		F(OFS_PARM0) = v0.x / 3.0f;
		v0.x = F(OFS_RETURN);
		QCPP_CALL(759230, 1, qct::ArrayGet_vr_at15_pick);
		v0.x = qbi::vlen(v0 - QV(OFS_RETURN)) < 1.0f;
		if (QI(v0.x))
		{
			same = same + 1.0f;
		}
		// if(vlen(vr_at15_pick[k] - vr_at15_pick[2 * AR_T15_PICKS + k]) < 1) { same = same + 1; }
		v0.x = k * 3.0f;
		qc::ArrayGet_vr_at15_pick(v0.x / 3.0f);
		v0.x = 12.0f + k;
		v0.x = v0.x * 3.0f;
		F(OFS_PARM0) = v0.x / 3.0f;
		v0.x = F(OFS_RETURN);
		QCPP_CALL(759243, 1, qct::ArrayGet_vr_at15_pick);
		v0.x = qbi::vlen(v0 - QV(OFS_RETURN)) < 1.0f;
		if (QI(v0.x))
		{
			same = same + 1.0f;
		}
		// }
		k = k + 1.0f;
	}
	// VR_AT_Check(same <= 2, sprintf("the picks differ seed to seed (%g of 12 the same)", same));
	v0.x = same <= 2.0f;
	QBUILTIN(qb::sprintf, QSTR(74699, "the picks differ seed to seed (%g of 12 the same)"), same);
	qc::VR_AT_Check(v0.x, QI(F(OFS_RETURN)));
	// VR_AT_Check(vr_at15_high > 0, sprintf("some picks land up high (%g of 18)", vr_at15_high));
	v0.x = G->vr_at15_high > 0.0f;
	QBUILTIN(qb::sprintf, QSTR(74700, "some picks land up high (%g of 18)"), G->vr_at15_high);
	qc::VR_AT_Check(v0.x, QI(F(OFS_RETURN)));
	// vector first = vr_at15_pick[0];
	first = G->vr_at15_pick[0];
	// vector second = vr_at15_pick[1];
	second = G->vr_at15_pick[1];
	// VR_AT15_Picks(3, 1);
	qc::VR_AT15_Picks(3.0f, 1.0f);
	// VR_AT_Check(vlen(vr_at15_pick[AR_T15_PICKS] - first) < 1 && vlen(vr_at15_pick[AR_T15_PICKS + 1] - second) < 1,
	v0.x = qbi::vlen(G->vr_at15_pick[6] - first) < 1.0f;
	if (QI(v0.x))
	{
		t4 = qbi::vlen(G->vr_at15_pick[7] - second) < 1.0f;
	}
	// "the same seed picks the same places");
	qc::VR_AT_Check(float(v0.x && t4), QSTR(74701, "the same seed picks the same places"));
	// cvar_set("vr_arena_seed", "7");
	QBUILTIN(qb::cvar_set, QSTR(51584, "vr_arena_seed"), QSTR(58852, "7"));
	// }
}

// vr_arena_test.qc:3061
void VR_AT15_Clear ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT15_Clear, 9);
	float total, shards, kits, bad, inside, floored, dry, placed, t0;
	int t2 = I(87717); // (read before written on a path: the VM's slot)
	int e, line;
	glm::vec3 one, c;
	// float total = 0;
	total = 0.0f;
	// float shards = 0;
	shards = 0.0f;
	// float kits = 0;
	kits = 0.0f;
	// float bad = 0;
	bad = 0.0f;
	// vector one = '0 0 0';
	one = glm::vec3(0.0f, 0.0f, 0.0f);
	// entity e = findflags(world, ar_drop, 3);
	e = QBUILTINI(qb::findflags, G->world, fld::ar_drop, 3.0f);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.ar_drop_wave == vr_at15_from && e.model != "")
		t0 = E(e)->ar_drop_wave == G->vr_at15_from;
		if (QI(t0))
		{
			t2 = QI(QCPP_SNE(E(e)->model, QSTR(53425, "")));
		}
		if (t0 && QF(t2))
		{
			// total = total + 1;
			total = total + 1.0f;
			// if(e.classname == "item_armor_shard") { shards = shards + 1; }
			if (QCPP_SEQ(E(e)->classname, QSTR(53901, "item_armor_shard")))
			{
				shards = shards + 1.0f;
			}
			// if(e.ar_drop == 1) { kits = kits + 1; }
			if (E(e)->ar_drop == 1.0f)
			{
				kits = kits + 1.0f;
			}
			// vector c = e.origin + 0.5 * (e.mins + e.maxs);
			c = E(e)->origin + (0.5f * (E(e)->mins + E(e)->maxs));
			// c_z = e.origin_z + e.mins_z;
			c.z = E(e)->origin.z + E(e)->mins.z;
			// if(total == 1) { one = c; }
			if (total == 1.0f)
			{
				one = c;
			}
			// tracebox(e.origin, e.mins, e.maxs, e.origin, TRUE, world);
			QBUILTIN(qb::tracebox, E(e)->origin, E(e)->mins, E(e)->maxs, E(e)->origin, G->TRUE_, G->world);
			// float inside = trace_startsolid;
			inside = G->trace_startsolid;
			// traceline(c + '0 0 4', c - '0 0 12', TRUE, world);
			QBUILTIN(qb::traceline, c + glm::vec3(0.0f, 0.0f, 4.0f), c - glm::vec3(0.0f, 0.0f, 12.0f), G->TRUE_, G->world);
			// float floored = trace_fraction < 1;
			floored = G->trace_fraction < 1.0f;
			// float dry = pointcontents(c + '0 0 8') == CONTENT_EMPTY;
			QBUILTIN(qb::pointcontents, c + glm::vec3(0.0f, 0.0f, 8.0f));
			dry = F(OFS_RETURN) == G->MGH_HORDE_SQUAD_CAT_ERROR_;
			// float placed = VR_AT15_OnPlace(c);
			placed = qc::VR_AT15_OnPlace(c);
			// if(inside || !floored || !dry || !placed)
			t0 = (inside || (!floored)) || (!dry);
			t2 = QI(!placed);
			if (t0 || QF(t2))
			{
				// bad = bad + 1;
				bad = bad + 1.0f;
				// vtos(c), inside, floored, dry, placed));
				QBUILTIN(qb::vtos, c);
				QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74702, "arena: t15 bad supply %s at %s: inside %g floor %g dry %g on..."), E(e)->classname.bits (), F(OFS_RETURN), inside, floored, dry, placed));
			}
			// e = findflags(e, ar_drop, 3);
		}
		e = QBUILTINI(qb::findflags, e, fld::ar_drop, 3.0f);
	}
	// }
	// string line = VR_ARENA_SupplyLine();
	line = qc::VR_ARENA_SupplyLine();
	// vr_at15_from, total, kits, shards, ar_sc_n, ar_sc_high));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74703, "arena: t15 wave %g clear: %g supplies (%g medkits, %g shards..."), G->vr_at15_from, total, kits, shards, G->ar_sc_n, G->ar_sc_high));
	// dprint(sprintf("%g bad; the line: %s\n", bad, line));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74704, "%g bad; the line: %s\n"), bad, line));
	// VR_AT_Check(shards >= 1 && shards <= 2 && shards == ar_drop_shards, sprintf("wave %g: 1 or 2 shards (%g)", vr_at15_from, shards));
	t0 = (shards >= 1.0f) && (shards <= 2.0f);
	t2 = QI(shards == G->ar_drop_shards);
	t0 = t0 && QF(t2);
	QBUILTIN(qb::sprintf, QSTR(74705, "wave %g: 1 or 2 shards (%g)"), G->vr_at15_from, shards);
	qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	// VR_AT_Check(kits == ar_drop_health && kits == VR_ARENA_MedkitCount(vr_at15_from), sprintf("wave %g: its medkits", vr_at15_from));
	t0 = kits == G->ar_drop_health;
	if (QI(t0))
	{
		t2 = QI(kits == qc::VR_ARENA_MedkitCount(G->vr_at15_from));
	}
	t0 = t0 && QF(t2);
	QBUILTIN(qb::sprintf, QSTR(74706, "wave %g: its medkits"), G->vr_at15_from);
	qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	// VR_AT_Check(total == ar_drop_health + ar_drop_armour + ar_drop_shards, sprintf("wave %g: every supply lies there", vr_at15_from));
	t0 = total == ((G->ar_drop_health + G->ar_drop_armour) + G->ar_drop_shards);
	QBUILTIN(qb::sprintf, QSTR(74707, "wave %g: every supply lies there"), G->vr_at15_from);
	qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	// VR_AT_Check(ar_sc_n == total, sprintf("wave %g: every supply on a random place", vr_at15_from));
	t0 = G->ar_sc_n == total;
	QBUILTIN(qb::sprintf, QSTR(74708, "wave %g: every supply on a random place"), G->vr_at15_from);
	qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	// VR_AT_Check(bad == 0, sprintf("wave %g: every supply on a walkable place, on its floor, clear and dry", vr_at15_from));
	t0 = bad == 0.0f;
	QBUILTIN(qb::sprintf, QSTR(74709, "wave %g: every supply on a walkable place, on its floor, cle..."), G->vr_at15_from);
	qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	// VR_AT_Check(line != "" && (VR_ARENA_Between()), sprintf("wave %g: its supplies' line said", vr_at15_from));
	t0 = QCPP_SNE(line, QSTR(53425, ""));
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VR_ARENA_Between();
	}
	t0 = t0 && F(OFS_RETURN);
	QBUILTIN(qb::sprintf, QSTR(74710, "wave %g: its supplies' line said"), G->vr_at15_from);
	qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	// if(vr_at15_n > 0) { VR_AT_Check(vlen(one - vr_at15_last) > 1, "two clears' supplies land apart"); }
	if (G->vr_at15_n > 0.0f)
	{
		qc::VR_AT_Check(float(qbi::vlen(one - G->vr_at15_last) > 1.0f), QSTR(74711, "two clears' supplies land apart"));
	}
	// vr_at15_last = one;
	G->vr_at15_last = one;
	// }
}

// vr_arena_test.qc:3108
void VR_AT15_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT15_Begin, 1);
	// if(!ar_mgr) { VR_AT_Check(FALSE, "test 15 needs the arena (vrarena)"); VR_AT_End(); return; }
	if (!G->ar_mgr)
	{
		F(OFS_PARM0) = G->cVR_OffHand;
		I(OFS_PARM1) = QSTR(74712, "test 15 needs the arena (vrarena)");
		QCPP_CALL(759459, 2, qct::VR_AT_Check);
		QCPP_CALL(759460, 0, qct::VR_AT_End);
		return;
	}
	// vr_at15_state = 0;
	G->vr_at15_state = 0.0f;
	// vr_at15_n = 0;
	G->vr_at15_n = 0.0f;
	// vr_at_until = time + 240;
	G->vr_at_until = G->time + 240.0f;
	// }
}

// vr_arena_test.qc:3116
void VR_AT15_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT15_Frame, 2);
	float t0;
	int t1 = I(87717); // (read before written on a path: the VM's slot)
	int e;
	// if(vr_at15_state == 0) // (the walk over the map: until it is done)
	if (G->vr_at15_state == 0.0f)
	{
		// if(!VR_ARNAV_Ready()) { return; }
		t0 = qc::VR_ARNAV_Ready();
		if (!QI(t0))
		{
			return;
		}
		// VR_AT15_Places();
		qc::VR_AT15_Places();
		// vr_at15_from = 3;
		G->vr_at15_from = 3.0f;
		// VR_ARENA_FastForward(vr_at15_from);
		qc::VR_ARENA_FastForward(G->vr_at15_from);
		// vr_at15_state = 1;
		G->vr_at15_state = 1.0f;
		// return;
		return;
	}
	// if(vr_at15_state == 1) // (the wave cleared by the test, a foe at a time)
	if (G->vr_at15_state == 1.0f)
	{
		// if(ar_wave != vr_at15_from) { return; }
		if (G->ar_wave != G->vr_at15_from)
		{
			return;
		}
		// if(VR_ARENA_Between()) { vr_at15_state = 2; return; }
		t0 = qc::VR_ARENA_Between() != 0.0f;
		if (QI(t0))
		{
			G->vr_at15_state = 2.0f;
			return;
		}
		// if(VR_ARENA_CountAlive() > 0) { VR_AT_KillOne(ar_wave); }
		t0 = qc::VR_ARENA_CountAlive() > 0.0f;
		if (QI(t0))
		{
			qc::VR_AT_KillOne(G->ar_wave);
		}
		// return;
		return;
	}
	// if(vr_at15_state == 2) // (its supplies settled on their floors)
	if (G->vr_at15_state == 2.0f)
	{
		// entity e = findflags(world, ar_drop, 3);
		e = QBUILTINI(qb::findflags, G->world, fld::ar_drop, 3.0f);
		// while(e)
		for (;;)
		{
			frame.loop (1);
			if (!e) break;
			// if(e.ar_drop_wave == vr_at15_from && e.think == PlaceItem) { return; }
			t0 = E(e)->ar_drop_wave == G->vr_at15_from;
			if (QI(t0))
			{
				t1 = QI(E(e)->think == G->PlaceItem);
			}
			if (t0 && QF(t1))
			{
				return;
			}
			// e = findflags(e, ar_drop, 3);
			e = QBUILTINI(qb::findflags, e, fld::ar_drop, 3.0f);
		}
		// }
		// VR_AT15_Clear();
		qc::VR_AT15_Clear();
		// vr_at15_n = vr_at15_n + 1;
		G->vr_at15_n = G->vr_at15_n + 1.0f;
		// if(vr_at15_n >= 2) { VR_AT_End(); return; }
		if (G->vr_at15_n >= 2.0f)
		{
			qc::VR_AT_End();
			return;
		}
		// vr_at15_from = vr_at15_from + 1;
		G->vr_at15_from = G->vr_at15_from + 1.0f;
		// vr_at15_state = 1;
		G->vr_at15_state = 1.0f;
		// return;
		return;
	}
	// }
}

// vr_arena_test.qc:3162
float VR_AT16_Marks (float xMarked)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT16_Marks, 6);
	float up, marked;
	int e;
	// float up = 0;
	up = 0.0f;
	// float marked = 0;
	marked = 0.0f;
	// entity e = findflags(world, ar_slot, ar_wave);
	e = QBUILTINI(qb::findflags, G->world, fld::ar_slot, G->ar_wave);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.health > 0) { up = up + 1; if(e.vr_xray) { marked = marked + 1; } }
		if (E(e)->health > 0.0f)
		{
			up = up + 1.0f;
			if (E(e)->vr_xray != 0.0f)
			{
				marked = marked + 1.0f;
			}
			// else if(e.vr_xray) { marked = marked + 100; }
		}
		else if (E(e)->vr_xray != 0.0f)
		{
			marked = marked + 100.0f;
		}
		// e = findflags(e, ar_slot, ar_wave);
		e = QBUILTINI(qb::findflags, e, fld::ar_slot, G->ar_wave);
	}
	// }
	// if(xMarked) { return marked == up && up > 0; }
	if (xMarked != 0.0f)
	{
		return (marked == up) && (up > 0.0f);
	}
	// return marked == 0;
	return marked == 0.0f;
}

// vr_arena_test.qc:3177
void VR_AT16_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT16_Begin, 1);
	// if(!ar_mgr) { VR_AT_Check(FALSE, "test 16 needs the arena (vrarena)"); VR_AT_End(); return; }
	if (!G->ar_mgr)
	{
		F(OFS_PARM0) = G->cVR_OffHand;
		I(OFS_PARM1) = QSTR(74713, "test 16 needs the arena (vrarena)");
		QCPP_CALL(759564, 2, qct::VR_AT_Check);
		QCPP_CALL(759565, 0, qct::VR_AT_End);
		return;
	}
	// cvar_set("vr_arena_alive_max", "8"); // (the whole wave up at once)
	I(OFS_PARM0) = QSTR(51558, "vr_arena_alive_max");
	I(OFS_PARM1) = QSTR(56223, "8");
	QCPP_BUILTIN(759569, 2, 49); // cvar_set
	// cvar_set("vr_arena_burst", "8");
	I(OFS_PARM0) = QSTR(51563, "vr_arena_burst");
	I(OFS_PARM1) = QSTR(56223, "8");
	QCPP_BUILTIN(759572, 2, 49); // cvar_set
	// vr_at16_from = 6;
	G->vr_at16_from = 6.0f;
	// VR_ARENA_FastForward(vr_at16_from);
	F(OFS_PARM0) = G->vr_at16_from;
	QCPP_CALL(759575, 1, qct::VR_ARENA_FastForward);
	// vr_at16_state = 0;
	G->vr_at16_state = 0.0f;
	// vr_at16_at = 0;
	G->vr_at16_at = 0.0f;
	// vr_at_until = time + 120;
	G->vr_at_until = G->time + 120.0f;
	// }
}

// vr_arena_test.qc:3189
void VR_AT16_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT16_Frame, 2);
	float alive, left, t0;
	// if(ar_wave != vr_at16_from || VR_ARENA_Between()) { return; }
	t0 = G->ar_wave != G->vr_at16_from;
	if (!QI(t0))
	{
		F(OFS_RETURN) = qc::VR_ARENA_Between();
	}
	if (t0 || F(OFS_RETURN))
	{
		return;
	}
	// float alive = VR_ARENA_CountAlive();
	alive = qc::VR_ARENA_CountAlive();
	// float left = ar_plan_left + alive;
	left = G->ar_plan_left + alive;
	// if(vr_at16_state == 0) // (down to three, a foe at a time, the director's beat between blows)
	if (G->vr_at16_state == 0.0f)
	{
		// if(time < vr_at16_at + 0.6) { return; }
		if (G->time < (G->vr_at16_at + 0.600000024f))
		{
			return;
		}
		// if(left > 3) { if(VR_AT_KillOne(ar_wave)) { vr_at16_at = time; } return; }
		if (left > 3.0f)
		{
			t0 = qc::VR_AT_KillOne(G->ar_wave) != 0.0f;
			if (QI(t0))
			{
				G->vr_at16_at = G->time;
			}
			return;
		}
		// VR_AT_Check(left == 3, sprintf("three of the wave left (%g)", left));
		t0 = left == 3.0f;
		QBUILTIN(qb::sprintf, QSTR(74714, "three of the wave left (%g)"), left);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT_Check(VR_AT16_Marks(FALSE), "with three left no foe is marked");
		qc::VR_AT_Check(qc::VR_AT16_Marks(G->cVR_OffHand), QSTR(74715, "with three left no foe is marked"));
		// VR_AT_Check(cvar_hget(cvarh_vr_arena_xray_shown) == 0, sprintf("with three left none is outlined (%g)",
		t0 = qbi::cvar_hget(G->cvarh_vr_arena_xray_shown) == 0.0f;
		// cvar_hget(cvarh_vr_arena_xray_shown)));
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_arena_xray_shown);
		QBUILTIN(qb::sprintf, QSTR(74716, "with three left none is outlined (%g)"), F(OFS_RETURN));
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT_KillOne(ar_wave);
		qc::VR_AT_KillOne(G->ar_wave);
		// vr_at16_at = time;
		G->vr_at16_at = G->time;
		// vr_at16_state = 1;
		G->vr_at16_state = 1.0f;
		// return;
		return;
	}
	// if(time < vr_at16_at + 0.6) { return; } // (a fall wakes the director at once; a frame drawn since)
	if (G->time < (G->vr_at16_at + 0.600000024f))
	{
		return;
	}
	// if(vr_at16_state == 1) // (two left: marked, and outlined beyond a short distance)
	if (G->vr_at16_state == 1.0f)
	{
		// VR_AT_Check(left == 2, sprintf("two of the wave left (%g)", left));
		t0 = left == 2.0f;
		QBUILTIN(qb::sprintf, QSTR(74717, "two of the wave left (%g)"), left);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT_Check(VR_AT16_Marks(TRUE), "with two left every foe up is marked");
		qc::VR_AT_Check(qc::VR_AT16_Marks(G->TRUE_), QSTR(74718, "with two left every foe up is marked"));
		// cvar_set("vr_arena_xray_distance", "32");
		QBUILTIN(qb::cvar_set, QSTR(74192, "vr_arena_xray_distance"), QSTR(74719, "32"));
		// vr_at16_at = time;
		G->vr_at16_at = G->time;
		// vr_at16_state = 2;
		G->vr_at16_state = 2.0f;
		// return;
		return;
	}
	// if(vr_at16_state == 2)
	if (G->vr_at16_state == 2.0f)
	{
		// VR_AT_Check(cvar_hget(cvarh_vr_arena_xray_shown) == alive, sprintf("with two left both are outlined beyond 32 (%g of %g)",
		t0 = qbi::cvar_hget(G->cvarh_vr_arena_xray_shown) == alive;
		// cvar_hget(cvarh_vr_arena_xray_shown), alive));
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_arena_xray_shown);
		QBUILTIN(qb::sprintf, QSTR(74720, "with two left both are outlined beyond 32 (%g of %g)"), F(OFS_RETURN), alive);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// cvar_set("vr_arena_xray_distance", "5000");
		QBUILTIN(qb::cvar_set, QSTR(74192, "vr_arena_xray_distance"), QSTR(74721, "5000"));
		// vr_at16_at = time;
		G->vr_at16_at = G->time;
		// vr_at16_state = 3;
		G->vr_at16_state = 3.0f;
		// return;
		return;
	}
	// if(vr_at16_state == 3)
	if (G->vr_at16_state == 3.0f)
	{
		// VR_AT_Check(cvar_hget(cvarh_vr_arena_xray_shown) == 0, sprintf("none is outlined nearer than 5000 (%g)",
		t0 = qbi::cvar_hget(G->cvarh_vr_arena_xray_shown) == 0.0f;
		// cvar_hget(cvarh_vr_arena_xray_shown)));
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_arena_xray_shown);
		QBUILTIN(qb::sprintf, QSTR(74722, "none is outlined nearer than 5000 (%g)"), F(OFS_RETURN));
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// cvar_set("vr_arena_xray_distance", "32");
		QBUILTIN(qb::cvar_set, QSTR(74192, "vr_arena_xray_distance"), QSTR(74719, "32"));
		// cvar_set("vr_arena_xray", "0");
		QBUILTIN(qb::cvar_set, QSTR(51592, "vr_arena_xray"), QSTR(53525, "0"));
		// vr_at16_at = time;
		G->vr_at16_at = G->time;
		// vr_at16_state = 4;
		G->vr_at16_state = 4.0f;
		// return;
		return;
	}
	// VR_AT_Check(VR_AT16_Marks(FALSE), "off: no foe is marked");
	qc::VR_AT_Check(qc::VR_AT16_Marks(G->cVR_OffHand), QSTR(74723, "off: no foe is marked"));
	// VR_AT_Check(cvar_hget(cvarh_vr_arena_xray_shown) == 0, sprintf("off: none is outlined (%g)", cvar_hget(cvarh_vr_arena_xray_shown)));
	t0 = qbi::cvar_hget(G->cvarh_vr_arena_xray_shown) == 0.0f;
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_arena_xray_shown);
	QBUILTIN(qb::sprintf, QSTR(74724, "off: none is outlined (%g)"), F(OFS_RETURN));
	qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	// VR_AT_End();
	qc::VR_AT_End();
	// }
}

// vr_arena_test.qc:3249
void VR_AT17_Wall (glm::vec3 c, glm::vec3 n, glm::vec3 lo, glm::vec3 hi, int what)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT17_Wall, 2);
	float half, b, worst, worstAt, bottom, gap, t0;
	glm::vec3 at;
	// float half = hi_x * (fabs(n_x) + fabs(n_y)); // (the box's reach towards the wall)
	t0 = qbi::fabs(n.x);
	t0 = t0 + qbi::fabs(n.y);
	half = hi.x * t0;
	// float worst = 1000;
	worst = 1000.0f;
	// float worstAt = 0;
	worstAt = 0.0f;
	// for(b = 0; b < 8; b++)
	b = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(b < 8.0f)) break;
		// float bottom = 1;
		bottom = 1.0f;
		// if(b == 1) { bottom = 17; }      // over the skirting
		if (b == 1.0f)
		{
			bottom = 17.0f;
		}
		// if(b == 2) { bottom = 40; }
		if (b == 2.0f)
		{
			bottom = 40.0f;
		}
		// if(b == 3) { bottom = 81; }      // over the wainscot
		if (b == 3.0f)
		{
			bottom = 81.0f;
		}
		// if(b == 4) { bottom = 97; }      // over the rail (where the author stood)
		if (b == 4.0f)
		{
			bottom = 97.0f;
		}
		// if(b == 5) { bottom = 100; }     // a sconce behind it (and an ogre still under a deck)
		if (b == 5.0f)
		{
			bottom = 100.0f;
		}
		// if(b == 6) { bottom = 257; }     // on a deck's level, by an upright
		if (b == 6.0f)
		{
			bottom = 257.0f;
		}
		// if(b == 7) { bottom = 288; }     // ... over a lamp's level
		if (b == 7.0f)
		{
			bottom = 288.0f;
		}
		// vector at = c + '0 0 1' * (bottom - lo_z);
		at = c + (glm::vec3(0.0f, 0.0f, 1.0f) * (bottom - lo.z));
		// tracebox(at + n * 128, lo, hi, at, TRUE, world);
		QBUILTIN(qb::tracebox, at + (n * 128.0f), lo, hi, at, G->TRUE_, G->world);
		// float gap = (trace_endpos - c) * n - half; // (how far out of the wall its face stopped)
		gap = qdot(G->trace_endpos - c, n) - half;
		// if(gap < worst) { worst = gap; worstAt = bottom; }
		if (gap < worst)
		{
			worst = gap;
			worstAt = bottom;
		}
		// }
		b = b + 1.0f;
	}
	// VR_AT_Check(worst >= 15.9, sprintf("%s: %s stops %g out of the wall (at %g up; want 16)", what, vtos(c), worst,
	t0 = worst >= 15.8999996f;
	QBUILTIN(qb::vtos, c);
	// worstAt));
	QBUILTIN(qb::sprintf, QSTR(74726, "%s: %s stops %g out of the wall (at %g up; want 16)"), what, F(OFS_RETURN), worst, worstAt);
	qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	// }
}

// vr_arena_test.qc:3274
void VR_AT17_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT17_Run, 1);
	float i, seen, t0;
	glm::vec3 c, n;
	// if(!ar_mgr) { VR_AT_Check(FALSE, "test 17 needs the arena (vrarena)"); return; }
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check(G->cVR_OffHand, QSTR(74727, "test 17 needs the arena (vrarena)"));
		return;
	}
	// for(i = 0; i < 8; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < 8.0f)) break;
		// vector c = [800, 0, 0]; // (the middle of each wall, on the floor: its inward normal points at the centre)
		c = glm::vec3(800.0f, 0.0f, 0.0f);
		// if(i == 1) { c = [700, 700, 0]; }
		if (i == 1.0f)
		{
			c = glm::vec3(700.0f, 700.0f, 0.0f);
		}
		// if(i == 2) { c = [0, 800, 0]; }
		if (i == 2.0f)
		{
			c = glm::vec3(0.0f, 800.0f, 0.0f);
		}
		// if(i == 3) { c = [-700, 700, 0]; }
		if (i == 3.0f)
		{
			c = glm::vec3(-700.0f, 700.0f, 0.0f);
		}
		// if(i == 4) { c = [-800, 0, 0]; }
		if (i == 4.0f)
		{
			c = glm::vec3(-800.0f, 0.0f, 0.0f);
		}
		// if(i == 5) { c = [-700, -700, 0]; }
		if (i == 5.0f)
		{
			c = glm::vec3(-700.0f, -700.0f, 0.0f);
		}
		// if(i == 6) { c = [0, -800, 0]; }
		if (i == 6.0f)
		{
			c = glm::vec3(0.0f, -800.0f, 0.0f);
		}
		// if(i == 7) { c = [700, -700, 0]; }
		if (i == 7.0f)
		{
			c = glm::vec3(700.0f, -700.0f, 0.0f);
		}
		// vector n = normalize('0 0 0' - c);
		n = qbi::normalize(glm::vec3(0.0f, 0.0f, 0.0f) - c);
		// VR_AT17_Wall(c, n, VEC_HULL_MIN, VEC_HULL_MAX, "a player");
		qc::VR_AT17_Wall(c, n, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_, QSTR(74753, "a player"));
		// VR_AT17_Wall(c, n, VEC_HULL2_MIN, VEC_HULL2_MAX, "an ogre");
		qc::VR_AT17_Wall(c, n, G->VEC_HULL2_MIN_, G->VEC_HULL2_MAX_, QSTR(72331, "an ogre"));
		// traceline(c + n * 64 + '0 0 90', c + '0 0 90', TRUE, world);
		QBUILTIN(qb::traceline, (c + (n * 64.0f)) + glm::vec3(0.0f, 0.0f, 90.0f), c + glm::vec3(0.0f, 0.0f, 90.0f), G->TRUE_, G->world);
		// float seen = (trace_endpos - c) * n;
		seen = qdot(G->trace_endpos - c, n);
		// VR_AT_Check(fabs(seen - 8) < 0.1, sprintf("a shot meets the rail itself at %s (%g out; want 8)", vtos(c), seen));
		t0 = qbi::fabs(seen - 8.0f) < 0.100000001f;
		QBUILTIN(qb::vtos, c);
		QBUILTIN(qb::sprintf, QSTR(74754, "a shot meets the rail itself at %s (%g out; want 8)"), F(OFS_RETURN), seen);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// }
		i = i + 1.0f;
	}
	// }
}

// vr_arena_test.qc:3301
void VR_AT18_Check ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT18_Check, 4);
	float total, t0, t1, t4, t5;
	int t6 = I(87728); // (read before written on a path: the VM's slot)
	int p;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// VR_AT_Check(p != world, "there is a player");
	qc::VR_AT_Check(float(p != G->world.ofs ()), QSTR(74755, "there is a player"));
	// if(!p) { return; }
	if (!p)
	{
		return;
	}
	// float total = p.ammo_shells + p.ammo_nails + p.ammo_rockets + p.ammo_cells + p.ammo_lava_nails +
	t0 = E(p)->ammo_shells + E(p)->ammo_nails;
	t0 = t0 + E(p)->ammo_rockets;
	t0 = t0 + E(p)->ammo_cells;
	t0 = t0 + E(p)->ammo_lava_nails;
	// p.ammo_multi_rockets + p.ammo_plasma;
	t0 = t0 + E(p)->ammo_multi_rockets;
	total = t0 + E(p)->ammo_plasma;
	// VR_AT_Check(total == 0, sprintf("no ammunition at the start (shells %g, nails %g, rockets %g, cells %g, others %g)",
	t0 = total == 0.0f;
	// p.ammo_shells, p.ammo_nails, p.ammo_rockets, p.ammo_cells, p.ammo_lava_nails +
	// p.ammo_multi_rockets + p.ammo_plasma));
	t1 = E(p)->ammo_lava_nails + E(p)->ammo_multi_rockets;
	QBUILTIN(qb::sprintf, QSTR(74756, "no ammunition at the start (shells %g, nails %g, rockets %g,..."), E(p)->ammo_shells, E(p)->ammo_nails, E(p)->ammo_rockets, E(p)->ammo_cells, t1 + E(p)->ammo_plasma);
	qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	// VR_AT_Check(p.currentammo == 0, "nothing in the hands' counter");
	qc::VR_AT_Check(float(E(p)->currentammo == 0.0f), QSTR(74757, "nothing in the hands' counter"));
	// VR_AT_Check(VRGetEntWeapon(p, cVR_MainHand) == WID_FIST && VRGetEntWeapon(p, cVR_OffHand) == WID_FIST,
	t0 = E(p)->weapon;
	t5 = (t0 + (E(p)->weapon2 * 0.0f)) == 0.0f;
	if (QI(t5))
	{
		t4 = E(p)->weapon2;
		t6 = QI(((E(p)->weapon * 0.0f) + t4) == 0.0f);
	}
	// "fists in both hands");
	qc::VR_AT_Check(float(t5 && QF(t6)), QSTR(74758, "fists in both hands"));
	// }
}

// vr_arena_test.qc:3316
void VR_AT18_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT18_Frame, 1);
	// if(!ar_stripped) { return; } // (the run's first frame hasn't come yet)
	if (!QI(G->ar_stripped))
	{
		return;
	}
	// VR_AT18_Check();
	QCPP_CALL(759915, 0, qct::VR_AT18_Check);
	// VR_AT_End();
	QCPP_CALL(759916, 0, qct::VR_AT_End);
	// }
}

// vr_arena_test.qc:3329
void VR_AT19_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT19_Begin, 1);
	// if(!ar_mgr) { VR_AT_Check(FALSE, "test 19 needs the arena (vrarena)"); VR_AT_End(); return; }
	if (!G->ar_mgr)
	{
		F(OFS_PARM0) = G->cVR_OffHand;
		I(OFS_PARM1) = QSTR(74759, "test 19 needs the arena (vrarena)");
		QCPP_CALL(759921, 2, qct::VR_AT_Check);
		QCPP_CALL(759922, 0, qct::VR_AT_End);
		return;
	}
	// vr_at_until = time + 120;
	G->vr_at_until = G->time + 120.0f;
	// vr_at_step = 0;
	G->vr_at_step = 0.0f;
	// }
}

// vr_arena_test.qc:3336
void VR_AT19_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT19_Frame, 4);
	float t1 = F(87728); // (read before written on a path: the VM's slot)
	float t0;
	int p, e, pack, oself, oother;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// if(vr_at_step == 0)
	if (G->vr_at_step == 0.0f)
	{
		// if(!ar_stripped || !p) { return; }
		if ((!G->ar_stripped) || QCPP_ENOT(p))
		{
			return;
		}
		// p.flags |= FL_GODMODE;
		Ent (p).set (&qfields::flags, (float)((int)E(p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
		// VR_AT18_Check();
		qc::VR_AT18_Check();
		// vr_at_step = 1;
		G->vr_at_step = 1.0f;
		// return;
		return;
	}
	// if(ar_wave < 1) { return; }
	if (G->ar_wave < 1.0f)
	{
		return;
	}
	// if(vr_at_step == 1)
	t0 = G->vr_at_step == 1.0f;
	if (QI(t0))
	{
		// VR_AT_Check(ar_wave == 1, "wave 1 comes by itself");
		qc::VR_AT_Check(float(G->ar_wave == 1.0f), QSTR(74760, "wave 1 comes by itself"));
		// vr_at_step = 2;
		G->vr_at_step = 2.0f;
	}
	// e = findflags(world, ar_slot, ar_wave);
	e = QBUILTINI(qb::findflags, G->world, fld::ar_slot, G->ar_wave);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.health > 0) { T_Damage(e, p, p, e.health + 1); }
		t0 = E(e)->health > 0.0f;
		if (QI(t0))
		{
			t0 = E(e)->health + 1.0f;
			qc::T_Damage(e, p, p, t0);
		}
		// e = findflags(e, ar_slot, ar_wave);
		e = QBUILTINI(qb::findflags, e, fld::ar_slot, G->ar_wave);
	}
	// }
	// entity pack = find(world, classname, "vr_wornpack");
	pack = QBUILTINI(qb::find, G->world, fld::classname, QSTR(58772, "vr_wornpack"));
	// while(pack && !(pack.vr_wp_state == VR_WP_DEAD && pack.ammo_shells + pack.ammo_nails + pack.ammo_rockets + pack.ammo_cells > 0))
	for (;;)
	{
		frame.loop (1);
		if (pack)
		{
			t0 = E(pack)->vr_wp_state == G->VR_ATT_DAGGER_;
			if (QI(t0))
			{
				t1 = E(pack)->ammo_shells + E(pack)->ammo_nails;
				t1 = t1 + E(pack)->ammo_rockets;
				t1 = (t1 + E(pack)->ammo_cells) > 0.0f;
			}
			t0 = !(t0 && t1);
		}
		t0 = QF(pack) && t0;
		if (!QI(t0)) break;
		// pack = find(pack, classname, "vr_wornpack");
		pack = QBUILTINI(qb::find, pack, fld::classname, QSTR(58772, "vr_wornpack"));
	}
	// }
	// if(!pack)
	if (!pack)
	{
		// pack = nextent(world);
		pack = QBUILTINI(qb::nextent, G->world);
		// while(pack && pack.handtouch != BackpackTouch) { pack = nextent(pack); }
		for (;;)
		{
			frame.loop (1);
			if (pack)
			{
				t0 = E(pack)->handtouch != G->BackpackTouch;
			}
			t0 = QF(pack) && t0;
			if (!QI(t0)) break;
			pack = QBUILTINI(qb::nextent, pack);
		}
	}
	// if(!pack) { return; }
	if (!pack)
	{
		return;
	}
	// VR_AT_Check(p.ammo_shells + p.ammo_nails + p.ammo_rockets + p.ammo_cells == 0, "still none until a hand takes some");
	t0 = E(p)->ammo_shells + E(p)->ammo_nails;
	t0 = t0 + E(p)->ammo_rockets;
	qc::VR_AT_Check(float((t0 + E(p)->ammo_cells) == 0.0f), QSTR(74761, "still none until a hand takes some"));
	// entity oself = self;
	oself = G->self.ofs ();
	// entity oother = other;
	oother = G->other.ofs ();
	// self = pack;
	G->self = Ent (pack);
	// other = p;
	G->other = Ent (p);
	// BackpackTouch();
	qc::BackpackTouch();
	// self = oself;
	G->self = Ent (oself);
	// other = oother;
	G->other = Ent (oother);
	// VR_AT_Check(p.ammo_shells + p.ammo_nails + p.ammo_rockets + p.ammo_cells > 0,
	t0 = E(p)->ammo_shells + E(p)->ammo_nails;
	t0 = t0 + E(p)->ammo_rockets;
	t0 = (t0 + E(p)->ammo_cells) > 0.0f;
	// p.ammo_shells, p.ammo_nails, p.ammo_rockets, p.ammo_cells));
	QBUILTIN(qb::sprintf, QSTR(74762, "wave %g: a fallen foe's pack gives ammunition (shells %g, na..."), G->ar_wave, E(p)->ammo_shells, E(p)->ammo_nails, E(p)->ammo_rockets, E(p)->ammo_cells);
	qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	// VR_AT_End();
	qc::VR_AT_End();
	// }
}

// vr_arena_test.qc:3391
void VR_AT30_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT30_Begin, 3);
	float sk, w, i, h, t0;
	// cvar_set("vr_arena_seed", "4242");
	QBUILTIN(qb::cvar_set, QSTR(51584, "vr_arena_seed"), QSTR(74763, "4242"));
	// for(sk = 0; sk < 4; sk++)
	sk = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(sk < 4.0f)) break;
		// VR_AT_SetSkill(sk);
		qc::VR_AT_SetSkill(sk);
		// for(w = 1; w <= 30; w++)
		w = 1.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(w <= 30.0f)) break;
			// VR_ARENA_Plan(w);
			qc::VR_ARENA_Plan(w);
			// float h = ar_plan_n;
			h = G->ar_plan_n;
			// for(i = 0; i < ar_plan_n; i++)
			i = 0.0f;
			for (;;)
			{
				frame.loop (2);
				if (!(i < G->ar_plan_n)) break;
				// h = VR_ARENA_Mod(h * 31 + ar_plan_kind[i], 1000003);
				t0 = h * 31.0f;
				h = qc::VR_ARENA_Mod(t0 + (qc::ArrayGet_ar_plan_kind(i), F(OFS_RETURN)), 1000003.0f);
				// h = VR_ARENA_Mod(h * 31 + ar_plan_gun[i] + 1, 1000003);
				t0 = h * 31.0f;
				t0 = t0 + (qc::ArrayGet_ar_plan_gun(i), F(OFS_RETURN));
				h = qc::VR_ARENA_Mod(t0 + 1.0f, 1000003.0f);
				// h = VR_ARENA_Mod(h * 31 + ar_plan_tier[i], 1000003);
				t0 = h * 31.0f;
				h = qc::VR_ARENA_Mod(t0 + (qc::ArrayGet_ar_plan_tier(i), F(OFS_RETURN)), 1000003.0f);
				// h = VR_ARENA_Mod(h * 31 + ar_plan_boss[i], 1000003);
				t0 = h * 31.0f;
				h = qc::VR_ARENA_Mod(t0 + (qc::ArrayGet_ar_plan_boss(i), F(OFS_RETURN)), 1000003.0f);
				// h = VR_ARENA_Mod(h * 31 + ar_plan_armour[i], 1000003);
				t0 = h * 31.0f;
				h = qc::VR_ARENA_Mod(t0 + (qc::ArrayGet_ar_plan_armour(i), F(OFS_RETURN)), 1000003.0f);
				// h = VR_ARENA_Mod(h * 31 + ar_plan_amask[i], 1000003);
				t0 = h * 31.0f;
				h = qc::VR_ARENA_Mod(t0 + (qc::ArrayGet_ar_plan_amask(i), F(OFS_RETURN)), 1000003.0f);
				// }
				i = i + 1.0f;
			}
			// dprint(sprintf("arenaplan skill %g wave %g foes %g hash %g\n", sk, w, ar_plan_n, h));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74764, "arenaplan skill %g wave %g foes %g hash %g\n"), sk, w, G->ar_plan_n, h));
			// }
			w = w + 1.0f;
		}
		// }
		sk = sk + 1.0f;
	}
	// VR_AT_SetSkill(1);
	qc::VR_AT_SetSkill(1.0f);
	// VR_ARENA_FastForward(6);
	qc::VR_ARENA_FastForward(6.0f);
	// }
}

// vr_arena_test.qc:3420
void VR_AT30_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT30_Frame, 2);
	// if(ar_wave == 6 && ar_plan_n - ar_plan_left >= 3)
	if (G->ar_wave == 6.0f && (G->ar_plan_n - G->ar_plan_left) >= 3.0f)
	{
		// VR_AT_Check(TRUE, "wave 6's first foes in");
		qc::VR_AT_Check(G->TRUE_, QSTR(74765, "wave 6's first foes in"));
		// VR_AT_End();
		qc::VR_AT_End();
	}
	// }
}

// vr_arena_test.qc:3434
void VR_AT31_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT31_Run, 10);
	float t0;
	bool t1;
	// VR_AT_Check(ar_preset_n == 3 && vr_ar_preset_skipped == 0 && vr_ar_preset_foes == 8,
	t0 = (G->ar_preset_n == 3.0f) && (G->vr_ar_preset_skipped == 0.0f);
	t0 = t0 && (G->vr_ar_preset_foes == 8.0f);
	// sprintf("the preset's waves %g, skipped %g, foes %g", ar_preset_n, vr_ar_preset_skipped, vr_ar_preset_foes));
	QBUILTIN(qb::sprintf, QSTR(74766, "the preset's waves %g, skipped %g, foes %g"), G->ar_preset_n, G->vr_ar_preset_skipped, G->vr_ar_preset_foes);
	qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	// VR_ARENA_Plan(1);
	qc::VR_ARENA_Plan(1.0f);
	// VR_AT_Check(ar_plan_n == 3 && ar_plan_kind[0] == AR_SP_GRUNT && ar_plan_kind[1] == AR_SP_GRUNT && ar_plan_kind[2] == AR_SP_ZOMBIE,
	t0 = (G->ar_plan_n == 3.0f) && (G->ar_plan_kind[0] == G->cVR_OffHand);
	t0 = t0 && (G->ar_plan_kind[1] == G->cVR_OffHand);
	t0 = t0 && (G->ar_plan_kind[2] == G->VR_ATT_DAGGER_);
	// sprintf("wave 1: two grunts and a zombie (%g foes)", ar_plan_n));
	QBUILTIN(qb::sprintf, QSTR(74767, "wave 1: two grunts and a zombie (%g foes)"), G->ar_plan_n);
	qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	// VR_AT_Check(ar_plan_gun[0] == WID_NAILGUN && ar_plan_armour[0] == 1 && ar_plan_amask[0] == 3 && ar_plan_at[0] == 0 && ar_plan_at[2] == 1,
	t0 = (G->ar_plan_gun[0] == 6.0f) && (G->ar_plan_armour[0] == 1.0f);
	t0 = t0 && (G->ar_plan_amask[0] == 3.0f);
	t0 = t0 && (G->ar_plan_at[0] == 0.0f);
	t0 = t0 && (G->ar_plan_at[2] == 1.0f);
	// sprintf("wave 1: a grunt's nailgun %g, green %g, chest and helmet %g; the zombie's delay %g", ar_plan_gun[0], ar_plan_armour[0], ar_plan_amask[0], ar_plan_at[2]
	QBUILTIN(qb::sprintf, QSTR(74768, "wave 1: a grunt's nailgun %g, green %g, chest and helmet %g;..."), G->ar_plan_gun[0], G->ar_plan_armour[0], G->ar_plan_amask[0], G->ar_plan_at[2]);
	qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	// VR_ARENA_Plan(2);
	qc::VR_ARENA_Plan(2.0f);
	// VR_AT_Check(ar_plan_n == 4 && ar_plan_kind[0] == AR_SP_ENFORCER && ar_plan_gun[0] == AR_FIST && ar_plan_armour[0] == 3 && ar_plan_amask[0] == 1023 &&
	t0 = (G->ar_plan_n == 4.0f) && (G->ar_plan_kind[0] == G->TRUE_);
	t0 = t0 && (G->ar_plan_gun[0] == G->MGH_HORDE_SQUAD_CAT_ERROR_);
	t0 = t0 && (G->ar_plan_armour[0] == 3.0f);
	t1 = G->ar_plan_amask[0] == 1023.0f;
	t0 = t0 && t1;
	if (QI(t0))
	{
		// ar_plan_infect[0] == VR_Infect_ByName("shambler"), sprintf("wave 2: the enforcer: fists %g, red %g, full %g, infected %g", ar_plan_gun[0], ar_plan_armour[0], ar
		F(OFS_RETURN) = qc::VR_Infect_ByName(QSTR(55683, "shambler"));
		t1 = G->ar_plan_infect[0] == F(OFS_RETURN);
	}
	t0 = t0 && t1;
	QBUILTIN(qb::sprintf, QSTR(74769, "wave 2: the enforcer: fists %g, red %g, full %g, infected %g"), G->ar_plan_gun[0], G->ar_plan_armour[0], G->ar_plan_amask[0], G->ar_plan_infect[0]);
	qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	// VR_AT_Check(ar_plan_kind[1] == AR_SP_PGRUNT && ar_plan_kind[2] == AR_SP_PGRUNT && ar_plan_armour[1] == 0, "wave 2: two of id's grunts");
	t0 = (G->ar_plan_kind[1] == G->IID_HORN_OF_CONJURING_) && (G->ar_plan_kind[2] == G->IID_HORN_OF_CONJURING_);
	qc::VR_AT_Check(float(t0 && float(G->ar_plan_armour[1] == 0.0f)), QSTR(74770, "wave 2: two of id's grunts"));
	// VR_AT_Check(ar_plan_kind[3] == AR_SP_AKNIGHT && ar_plan_gun[3] == WID_AXE && ar_plan_gun2[3] == WID_AXE && ar_plan_boss[3] == 1 && ar_plan_armour[3] == 2,
	t0 = (G->ar_plan_kind[3] == G->IID_WETSUIT_) && (G->ar_plan_gun[3] == 2.0f);
	t0 = t0 && (G->ar_plan_gun2[3] == 2.0f);
	t0 = t0 && (G->ar_plan_boss[3] == 1.0f);
	t0 = t0 && (G->ar_plan_armour[3] == 2.0f);
	// sprintf("wave 2: the armed knight: axes %g %g, boss %g, yellow %g", ar_plan_gun[3], ar_plan_gun2[3], ar_plan_boss[3], ar_plan_armour[3]));
	QBUILTIN(qb::sprintf, QSTR(74771, "wave 2: the armed knight: axes %g %g, boss %g, yellow %g"), G->ar_plan_gun[3], G->ar_plan_gun2[3], G->ar_plan_boss[3], G->ar_plan_armour[3]);
	qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	// VR_AT_Check(VR_ARENA_IsBossWave(2) && !VR_ARENA_IsBossWave(1) && !VR_ARENA_IsBossWave(3) && VR_ARENA_BossName(2) == "armed_knight", "the boss waves are the ones
	t0 = qc::VR_ARENA_IsBossWave(2.0f);
	t1 = t0 != 0.0f;
	if (t1)
	{
		t1 = !qc::VR_ARENA_IsBossWave(1.0f);
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = !qc::VR_ARENA_IsBossWave(3.0f);
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = QCPP_SEQ(qc::VR_ARENA_BossName(2.0f), QSTR(72218, "armed_knight"));
	}
	qc::VR_AT_Check(float(t0 && t1), QSTR(74772, "the boss waves are the ones with a boss"));
	// VR_ARENA_Plan(3);
	qc::VR_ARENA_Plan(3.0f);
	// VR_AT_Check(ar_plan_n == 1 && ar_plan_kind[0] == AR_SP_DOG, "wave 3: a dog");
	qc::VR_AT_Check(float(float(G->ar_plan_n == 1.0f) && float(G->ar_plan_kind[0] == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)), QSTR(74773, "wave 3: a dog"));
	// VR_ARENA_Plan(7);
	qc::VR_ARENA_Plan(7.0f);
	// VR_AT_Check(ar_plan_n == 1 && ar_plan_kind[0] == AR_SP_DOG, "past its end: its last wave");
	qc::VR_AT_Check(float(float(G->ar_plan_n == 1.0f) && float(G->ar_plan_kind[0] == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)), QSTR(74774, "past its end: its last wave"));
	// VR_AT_Check(stof(arenawavesfield(1, -1, 1)) == 3, "wave 2's pool");
	qc::VR_AT_Check(float(QBUILTINF(qb::stof, QBUILTINF(qb::arenawavesfield, 1.0f, -1.0f, 1.0f)) == 3.0f), QSTR(74775, "wave 2's pool"));
	// }
}

// vr_arena_test.qc:3466
float VR_AT32_ClassRow (int xClass)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT32_ClassRow, 1);
	float i, t0;
	// for(i = 0; i < VR_WAVE_KINDS_N; i++) { if(VR_WAVE_KINDS[i].classname == xClass) { return i; } }
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < 15.0f)) break;
		t0 = QCPP_SEQ((qc::ArrayGet_VR_WAVE_KINDS((i * 4.0f) + 1.0f), I(OFS_RETURN)), xClass);
		if (QI(t0))
		{
			return i;
		}
		i = i + 1.0f;
	}
	// return -1;
	return -1.0f;
}

// vr_arena_test.qc:3473
void VR_AT32_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT32_Begin, 8);
	// vr_at_until = time + 400;
	G->vr_at_until = G->time + 400.0f;
	// at32_wave = 0;
	G->at32_wave = 0.0f;
	// at32_checked = 0;
	G->at32_checked = 0.0f;
	// at32_waves_done = 0;
	G->at32_waves_done = 0.0f;
	// at32_rose = 0;
	G->at32_rose = 0.0f;
	// at32_riser = world;
	G->at32_riser = G->world;
	// VR_ARENA_FastForward(1);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(760306, 1, qct::VR_ARENA_FastForward);
	// }
}

// vr_arena_test.qc:3484
void VR_AT32_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT32_Frame, 2);
	float t1 = F(77510); // (read before written on a path: the VM's slot)
	float i, armed, ternary, ternary_77505, kills, was, tries, t0;
	int p, e, next;
	// if(ar_preset_over)
	if (G->ar_preset_over != 0.0f)
	{
		// VR_AT_Check(at32_waves_done == 3 && at32_rose == 1, sprintf("all three waves came, one riser (%g, %g); ARENA CLEARED", at32_waves_done, at32_rose));
		t0 = (G->at32_waves_done == 3.0f) && (G->at32_rose == 1.0f);
		QBUILTIN(qb::sprintf, QSTR(74776, "all three waves came, one riser (%g, %g); ARENA CLEARED"), G->at32_waves_done, G->at32_rose);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT_End();
		qc::VR_AT_End();
		// return;
		return;
	}
	// if(ar_wave <= 0 || VR_ARENA_Between()) { return; }
	t0 = G->ar_wave <= 0.0f;
	if (!QI(t0))
	{
		F(OFS_RETURN) = qc::VR_ARENA_Between();
	}
	if (t0 || F(OFS_RETURN))
	{
		return;
	}
	// if(ar_wave != at32_wave)
	if (G->ar_wave != G->at32_wave)
	{
		// at32_wave = ar_wave;
		G->at32_wave = G->ar_wave;
		// at32_checked = 0;
		G->at32_checked = 0.0f;
		// for(i = 0; i < 7; i++) { at32_plan[i] = 0; at32_seen[i] = 0; }
		i = 0.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(i < 7.0f)) break;
			qc::ArraySet_at32_plan(i, 0.0f);
			qc::ArraySet_at32_seen(i, 0.0f);
			i = i + 1.0f;
		}
		// for(i = 0; i < ar_plan_n; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(i < G->ar_plan_n)) break;
			// float armed = VR_ARENA_ArmedRow(ar_plan_kind[i]) >= 0;
			armed = qc::VR_ARENA_ArmedRow((qc::ArrayGet_ar_plan_kind(i), F(OFS_RETURN))) >= 0.0f;
			// at32_plan[0] += VR_AT32_ClassRow(VR_ARENA_ClassName(ar_plan_kind[i])) + 1;
			t0 = qc::VR_AT32_ClassRow(QI(QF(qc::VR_ARENA_ClassName((qc::ArrayGet_ar_plan_kind(i), F(OFS_RETURN)))))) + 1.0f;
			G->at32_plan[0] = G->at32_plan[0] + t0;
			// at32_plan[1] += armed ? ar_plan_gun[i] + 2 : 0;
			if (armed != 0.0f)
			{
				ternary = (qc::ArrayGet_ar_plan_gun(i), F(OFS_RETURN)) + 2.0f;
			}
			else
			{
				ternary = 0.0f;
			}
			G->at32_plan[1] = G->at32_plan[1] + ternary;
			// at32_plan[2] += ar_plan_gun2[i] > 0;
			t0 = (qc::ArrayGet_ar_plan_gun2(i), F(OFS_RETURN)) > 0.0f;
			G->at32_plan[2] = G->at32_plan[2] + t0;
			// at32_plan[3] += ar_plan_armour[i];
			qc::ArrayGet_ar_plan_armour(i);
			G->at32_plan[3] = G->at32_plan[3] + F(OFS_RETURN);
			// at32_plan[4] += ar_plan_amask[i];
			qc::ArrayGet_ar_plan_amask(i);
			G->at32_plan[4] = G->at32_plan[4] + F(OFS_RETURN);
			// at32_plan[5] += ar_plan_infect[i];
			qc::ArrayGet_ar_plan_infect(i);
			G->at32_plan[5] = G->at32_plan[5] + F(OFS_RETURN);
			// at32_plan[6] += ar_plan_boss[i] > 0;
			t0 = (qc::ArrayGet_ar_plan_boss(i), F(OFS_RETURN)) > 0.0f;
			G->at32_plan[6] = G->at32_plan[6] + t0;
			// }
			i = i + 1.0f;
		}
	}
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// entity e = findflags(world, ar_slot, ar_wave);
	e = QBUILTINI(qb::findflags, G->world, fld::ar_slot, G->ar_wave);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// entity next = findflags(e, ar_slot, ar_wave);
		next = QBUILTINI(qb::findflags, e, fld::ar_slot, G->ar_wave);
		// if(e.ar_slot == ar_wave && e.health > 0 && e.takedamage)
		t0 = E(e)->ar_slot == G->ar_wave && E(e)->health > 0.0f;
		t1 = E(e)->takedamage;
		if (t0 && t1)
		{
			// if(e == at32_riser)
			if (e == G->at32_riser.ofs ())
			{
				// at32_riser = world;
				G->at32_riser = G->world;
				// T_Damage(e, p, p, 100000);
				qc::T_Damage(e, p, p, 100000.0f);
				// VR_AT_Check(e.ar_slot == -ar_wave, "the riser's fall is the kill");
				t1 = 0.0f - G->ar_wave;
				qc::VR_AT_Check(float(E(e)->ar_slot == t1), QSTR(74779, "the riser's fall is the kill"));
				// else
				// at32_seen[0] += VR_AT32_ClassRow(e.classname) + 1;
			}
			else
			{
				t0 = qc::VR_AT32_ClassRow(QI(E(e)->classname.bits ())) + 1.0f;
				G->at32_seen[0] = G->at32_seen[0] + t0;
				// at32_seen[1] += e.vr_ag ? e.vr_ag_code + 2 : 0;
				if (E(e)->vr_ag != 0.0f)
				{
					ternary_77505 = E(e)->vr_ag_code + 2.0f;
				}
				else
				{
					ternary_77505 = 0.0f;
				}
				G->at32_seen[1] = G->at32_seen[1] + ternary_77505;
				// at32_seen[2] += e.vr_ag_prop2 != world;
				G->at32_seen[2] = G->at32_seen[2] + (E(e)->vr_ag_prop2 != G->world);
				// at32_seen[3] += e.vr_ar_type;
				G->at32_seen[3] = G->at32_seen[3] + E(e)->vr_ar_type;
				// at32_seen[4] += e.vr_ar_mask;
				G->at32_seen[4] = G->at32_seen[4] + E(e)->vr_ar_mask;
				// at32_seen[5] += e.vr_mg3_infected;
				G->at32_seen[5] = G->at32_seen[5] + E(e)->vr_mg3_infected;
				// at32_seen[6] += e.ar_tier >= AR_BOSS_MARK;
				G->at32_seen[6] = G->at32_seen[6] + (E(e)->ar_tier >= G->FL_CLIENT_);
				// if(e.classname == "monster_zombie")
				if (QCPP_SEQ(E(e)->classname, QSTR(53635, "monster_zombie")))
				{
					// VR_AT_Check(time >= ar_wave_at + 1, sprintf("a delayed entry waits: in at %g s", time - ar_wave_at));
					t0 = G->time >= (G->ar_wave_at + 1.0f);
					t1 = G->time - G->ar_wave_at;
					QBUILTIN(qb::sprintf, QSTR(74780, "a delayed entry waits: in at %g s"), t1);
					qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
				}
				// float kills = ar_wave_kills;
				kills = G->ar_wave_kills;
				// float was = e.vr_mg3_infected;
				was = E(e)->vr_mg3_infected;
				// for(tries = 0; tries < 6 && e.health > 0 && e.vr_mg3_infected == was; tries++) { T_Damage(e, p, p, 100000); }
				tries = 0.0f;
				for (;;)
				{
					frame.loop (2);
					t0 = tries < 6.0f;
					if (QI(t0))
					{
						t1 = E(e)->health > 0.0f;
					}
					t0 = t0 && t1;
					if (QI(t0))
					{
						t1 = E(e)->vr_mg3_infected == was;
					}
					if (!(t0 && t1)) break;
					qc::T_Damage(e, p, p, 100000.0f);
					tries = tries + 1.0f;
				}
				// if(was)
				if (was != 0.0f)
				{
					// at32_rose = at32_rose + 1;
					G->at32_rose = G->at32_rose + 1.0f;
					// at32_riser = e;
					G->at32_riser = Ent (e);
					// VR_AT_Check(e.health > 0 && e.classname == "monster_shambler" && e.ar_slot == ar_wave && ar_wave_kills == kills && !e.vr_ag,
					t0 = E(e)->health > 0.0f;
					if (QI(t0))
					{
						t1 = QCPP_SEQ(E(e)->classname, QSTR(53630, "monster_shambler"));
					}
					t0 = (t0 && t1) && E(e)->ar_slot == G->ar_wave;
					t1 = G->ar_wave_kills == kills;
					t0 = t0 && t1;
					if (QI(t0))
					{
						t1 = !E(e)->vr_ag;
					}
					t0 = t0 && t1;
					// sprintf("the infected enforcer rose a shambler, the same foe, no kill yet (%s health %g slot %g kills %g)", e.classname, e.health, e.ar_slot, ar_wave_kills));
					QBUILTIN(qb::sprintf, QSTR(74781, "the infected enforcer rose a shambler, the same foe, no kill..."), E(e)->classname.bits (), E(e)->health, E(e)->ar_slot, G->ar_wave_kills);
					qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
					// VR_AT_Check(VR_ARENA_CountAlive() >= 1, "the wave waits for the riser");
					qc::VR_AT_Check(float(qc::VR_ARENA_CountAlive() >= 1.0f), QSTR(74782, "the wave waits for the riser"));
					// else
					// for(tries = 0; tries < 6 && e.health > 0; tries++) { T_Damage(e, p, p, 100000); }
				}
				else
				{
					tries = 0.0f;
					for (;;)
					{
						frame.loop (2);
						t0 = tries < 6.0f;
						if (QI(t0))
						{
							t1 = E(e)->health > 0.0f;
						}
						if (!(t0 && t1)) break;
						qc::T_Damage(e, p, p, 100000.0f);
						tries = tries + 1.0f;
					}
					// e = next;
				}
			}
		}
		e = next;
	}
	// }
	// if(!at32_checked && ar_plan_left == 0 && VR_ARENA_CountAlive() == 0 && ar_wave_kills == ar_plan_n)
	t1 = G->ar_plan_left == 0.0f;
	t0 = (!G->at32_checked) && t1;
	if (QI(t0))
	{
		t1 = qc::VR_ARENA_CountAlive() == 0.0f;
	}
	t0 = t0 && t1;
	if (t0 && (G->ar_wave_kills == G->ar_plan_n))
	{
		// at32_checked = 1;
		G->at32_checked = 1.0f;
		// at32_waves_done = at32_waves_done + 1;
		G->at32_waves_done = G->at32_waves_done + 1.0f;
		// for(i = 0; i < 7; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(i < 7.0f)) break;
			// VR_AT_Check(at32_plan[i] == at32_seen[i], sprintf("wave %g came as written: field %g: %g, written %g", ar_wave, i, at32_seen[i], at32_plan[i]));
			qc::ArrayGet_at32_plan(i);
			t0 = F(OFS_RETURN);
			t0 = t0 == (qc::ArrayGet_at32_seen(i), F(OFS_RETURN));
			qc::ArrayGet_at32_seen(i);
			t1 = F(OFS_RETURN);
			qc::ArrayGet_at32_plan(i);
			QBUILTIN(qb::sprintf, QSTR(74785, "wave %g came as written: field %g: %g, written %g"), G->ar_wave, i, t1, F(OFS_RETURN));
			qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
			// }
			i = i + 1.0f;
		}
		// VR_AT_Check(ar_wave_kills == ar_plan_n, sprintf("wave %g: %g kills, %g foes", ar_wave, ar_wave_kills, ar_plan_n));
		t0 = G->ar_wave_kills == G->ar_plan_n;
		QBUILTIN(qb::sprintf, QSTR(74786, "wave %g: %g kills, %g foes"), G->ar_wave, G->ar_wave_kills, G->ar_plan_n);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	}
	// }
}

// vr_arena_test.qc:3570
void VR_AT33_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT33_Run, 10);
	float t0;
	// VR_AT_Check(ar_preset_n == 1 && vr_ar_preset_skipped == 6 && vr_ar_preset_foes == 1,
	t0 = (G->ar_preset_n == 1.0f) && (G->vr_ar_preset_skipped == 6.0f);
	t0 = t0 && (G->vr_ar_preset_foes == 1.0f);
	// sprintf("the bad preset still plays: waves %g, skipped %g, foes %g", ar_preset_n, vr_ar_preset_skipped, vr_ar_preset_foes));
	QBUILTIN(qb::sprintf, QSTR(74787, "the bad preset still plays: waves %g, skipped %g, foes %g"), G->ar_preset_n, G->vr_ar_preset_skipped, G->vr_ar_preset_foes);
	qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	// VR_ARENA_Plan(1);
	qc::VR_ARENA_Plan(1.0f);
	// VR_AT_Check(ar_plan_n == 1 && ar_plan_kind[0] == AR_SP_DOG, sprintf("only what it can make: a dog (%g foes)", ar_plan_n));
	t0 = (G->ar_plan_n == 1.0f) && (G->ar_plan_kind[0] == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	QBUILTIN(qb::sprintf, QSTR(74788, "only what it can make: a dog (%g foes)"), G->ar_plan_n);
	qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	// }
}

// vr_arena_test.qc:3578
void VR_AT34_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT34_Run, 2);
	float t0;
	// VR_AT_Check(!isarenamap(mapname) && ar_mgr != world, sprintf("%s runs the arena: its name is assigned", mapname));
	t0 = !QBUILTINF(qb::isarenamap, G->mapname);
	t0 = t0 && (G->ar_mgr != G->world);
	QBUILTIN(qb::sprintf, QSTR(74789, "%s runs the arena: its name is assigned"), G->mapname);
	qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	// VR_AT_Check(ar_preset_n == 1, sprintf("its preset loaded (%g waves)", ar_preset_n));
	t0 = G->ar_preset_n == 1.0f;
	QBUILTIN(qb::sprintf, QSTR(74790, "its preset loaded (%g waves)"), G->ar_preset_n);
	qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	// VR_ARENA_Plan(1);
	qc::VR_ARENA_Plan(1.0f);
	// VR_AT_Check(ar_plan_n == 3 && ar_plan_kind[2] == AR_SP_ZOMBIE, "its first wave as written");
	qc::VR_AT_Check(float(float(G->ar_plan_n == 3.0f) && float(G->ar_plan_kind[2] == G->VR_ATT_DAGGER_)), QSTR(74791, "its first wave as written"));
	// }
}

// vr_arena_test.qc:3602
int VR_AT35_Block (glm::vec3 xLo, glm::vec3 xHi)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT35_Block, 1);
	int b;
	// entity b = spawn();
	b = QBUILTINI(qb::spawn);
	// b.classname = "vr_at35_block";
	Ent (b).set (&qfields::classname, game::Str (QSTR(74792, "vr_at35_block")));
	// b.solid = SOLID_BBOX;
	Ent (b).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// b.movetype = MOVETYPE_NONE;
	Ent (b).set (&qfields::movetype, 0.0f);
	// setorigin(b, '0 0 0');
	QBUILTIN(qb::setorigin, b, glm::vec3(0.0f, 0.0f, 0.0f));
	// setsize(b, xLo, xHi);
	QBUILTIN(qb::setsize, b, xLo, xHi);
	// return b;
	return b;
}

// vr_arena_test.qc:3613
void VR_AT35_Spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT35_Spawn, 4);
	float ternary;
	int p, oself;
	glm::vec3 v0;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// makevectors([0, p.v_angle_y, 0]);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->v_angle.y);
	// entity oself = self;
	oself = G->self.ofs ();
	// self = spawn();
	G->self = Ent (QBUILTINI(qb::spawn));
	// at35_m = self;
	G->at35_m = G->self;
	// setorigin(self, p.origin + v_forward * 200 + '0 0 8');
	QBUILTIN(qb::setorigin, G->self, (E(p)->origin + (G->v_forward * 200.0f)) + glm::vec3(0.0f, 0.0f, 8.0f));
	// self.angles = [0, p.v_angle_y + 180, 0];
	v0 = glm::vec3(0.0f, 1.0f, 0.0f) * (E(p)->v_angle.y + 180.0f);
	game::self ().set (&qfields::angles, v0);
	// self.weapon = at35_kind < 2 ? WID_NAILGUN : WID_AXE;
	if (G->at35_kind < 2.0f)
	{
		ternary = 6.0f;
	}
	else
	{
		ternary = 2.0f;
	}
	game::self ().set (&qfields::weapon, ternary);
	// self.vr_mg3_infected = at35_row;
	game::self ().set (&qfields::vr_mg3_infected, G->at35_row);
	// VR_Infect_Precache(at35_row);
	qc::VR_Infect_Precache(G->at35_row);
	// if(at35_kind == VR_AM_GRUNT) { monster_vr_grunt(); }
	if (G->at35_kind == G->cVR_OffHand)
	{
		qc::monster_vr_grunt();
		// else if(at35_kind == VR_AM_ENFORCER) { monster_vr_enforcer(); }
	}
	else if (G->at35_kind == G->TRUE_)
	{
		qc::monster_vr_enforcer();
		// else if(at35_kind == VR_AM_KNIGHT) { monster_vr_knight(); }
	}
	else if (G->at35_kind == G->VR_ATT_DAGGER_)
	{
		qc::monster_vr_knight();
		// else { monster_vr_hknight(); }
	}
	else
	{
		qc::monster_vr_hknight();
		// self = oself;
	}
	G->self = Ent (oself);
	// at35_state = 1;
	G->at35_state = 1.0f;
	// }
}

// vr_arena_test.qc:3633
void VR_AT35_Next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT35_Next, 1);
	// if(at35_m) { remove(at35_m); }
	if (G->at35_m)
	{
		QBUILTIN(qb::remove, G->at35_m);
	}
	// if(at35_b1) { remove(at35_b1); }
	if (G->at35_b1)
	{
		QBUILTIN(qb::remove, G->at35_b1);
	}
	// if(at35_b2) { remove(at35_b2); }
	if (G->at35_b2)
	{
		QBUILTIN(qb::remove, G->at35_b2);
	}
	// at35_m = world;
	G->at35_m = G->world;
	// at35_b1 = world;
	G->at35_b1 = G->world;
	// at35_b2 = world;
	G->at35_b2 = G->world;
	// at35_room = at35_room + 1;
	G->at35_room = G->at35_room + 1.0f;
	// if(at35_room > 2) { at35_room = 0; at35_row = at35_row + 1; }
	if (G->at35_room > 2.0f)
	{
		G->at35_room = 0.0f;
		G->at35_row = G->at35_row + 1.0f;
	}
	// if(at35_row >= VR_INFECT_N) { at35_row = 1; at35_kind = at35_kind + 1; }
	if (G->at35_row >= 10.0f)
	{
		G->at35_row = 1.0f;
		G->at35_kind = G->at35_kind + 1.0f;
	}
	// at35_state = 0;
	G->at35_state = 0.0f;
	// }
}

// vr_arena_test.qc:3647
void VR_AT35_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT35_Begin, 11);
	// vr_at_until = time + 600;
	G->vr_at_until = G->time + 600.0f;
	// ar_mgr.think = SUB_Null; // (no waves)
	Ent (G->ar_mgr).set (&qfields::think, G->SUB_Null);
	// ar_mgr.nextthink = 0;
	Ent (G->ar_mgr).set (&qfields::nextthink, 0.0f);
	// at35_kind = 0;
	G->at35_kind = 0.0f;
	// at35_row = 1;
	G->at35_row = 1.0f;
	// at35_room = 0;
	G->at35_room = 0.0f;
	// at35_state = 0;
	G->at35_state = 0.0f;
	// at35_m = world;
	G->at35_m = G->world;
	// }
}

// vr_arena_test.qc:3659
void VR_AT35_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT35_Frame, 2);
	float t1 = F(87728); // (read before written on a path: the VM's slot)
	float tries, t0;
	int m, what, p, ternary, want;
	glm::vec3 o;
	// if(at35_kind >= VR_AM_COUNT)
	if (G->at35_kind >= G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// VR_AT_End();
		qc::VR_AT_End();
		// return;
		return;
	}
	// if(at35_state == 0) { VR_AT35_Spawn(); return; }
	if (G->at35_state == 0.0f)
	{
		qc::VR_AT35_Spawn();
		return;
	}
	// entity m = at35_m;
	m = G->at35_m.ofs ();
	// string what = sprintf("armed kind %g row %s room %g", at35_kind, VR_INFECT_ROWS[at35_row].name, at35_room);
	qc::ArrayGet_VR_INFECT_ROWS(G->at35_row * 6.0f);
	what = QBUILTINI(qb::sprintf, QSTR(74793, "armed kind %g row %s room %g"), G->at35_kind, F(OFS_RETURN), G->at35_room);
	// if(at35_state == 1)
	if (G->at35_state == 1.0f)
	{
		// if(!m.takedamage) { return; } // (its own start's think)
		if (!QI(E(m)->takedamage))
		{
			return;
		}
		// VR_AgArmor_Give(m, 1, 1023); // (after its own start's roll for the skill)
		qc::VR_AgArmor_Give(m, 1.0f, 1023.0f);
		// vector o = m.origin;
		o = E(m)->origin;
		// if(at35_room == 1)
		if (G->at35_room == 1.0f)
		{
			// at35_b1 = VR_AT35_Block(o + '20 -400 -60', o + '400 400 300');
			G->at35_b1 = Ent (qc::VR_AT35_Block(o + glm::vec3(20.0f, -400.0f, -60.0f), o + glm::vec3(400.0f, 400.0f, 300.0f)));
			// at35_b2 = VR_AT35_Block(o + '-400 -400 -60', o + '-20 400 300');
			G->at35_b2 = Ent (qc::VR_AT35_Block(o + glm::vec3(-400.0f, -400.0f, -60.0f), o + glm::vec3(-20.0f, 400.0f, 300.0f)));
			// else if(at35_room == 2)
		}
		else if (G->at35_room == 2.0f)
		{
			// at35_b1 = VR_AT35_Block(o + '-140 -140 -60', o + '140 140 300');
			G->at35_b1 = Ent (qc::VR_AT35_Block(o + glm::vec3(-140.0f, -140.0f, -60.0f), o + glm::vec3(140.0f, 140.0f, 300.0f)));
		}
		// at35_kills = killed_monsters;
		G->at35_kills = G->killed_monsters;
		// at35_drops = vr_mg3_infected_drops;
		G->at35_drops = G->vr_mg3_infected_drops;
		// entity p = VR_Player();
		p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		// VR_AT_Check(m.vr_ag != 0 && m.vr_ar_type == 1, sprintf("%s: armed and armoured (armed %g, type %g)", what, m.vr_ag, m.vr_ar_type));
		t0 = E(m)->vr_ag != 0.0f;
		if (QI(t0))
		{
			t1 = E(m)->vr_ar_type == 1.0f;
		}
		t0 = t0 && t1;
		QBUILTIN(qb::sprintf, QSTR(74812, "%s: armed and armoured (armed %g, type %g)"), what, E(m)->vr_ag, E(m)->vr_ar_type);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// T_Damage(m, p, p, 100000);
		qc::T_Damage(m, p, p, 100000.0f);
		// for(tries = 0; tries < 6 && m.vr_mg3_infected; tries++) { T_Damage(m, p, p, 100000); }
		tries = 0.0f;
		for (;;)
		{
			frame.loop (4);
			t1 = E(m)->vr_mg3_infected;
			if (!((tries < 6.0f) && t1)) break;
			qc::T_Damage(m, p, p, 100000.0f);
			tries = tries + 1.0f;
		}
		// VR_AT_Check(vr_mg3_infected_drops == at35_drops + 1 && m.vr_ag == 0 && m.vr_ag_prop == world && m.vr_hum_look == 0,
		t0 = G->vr_mg3_infected_drops == (G->at35_drops + 1.0f);
		if (QI(t0))
		{
			t1 = E(m)->vr_ag == 0.0f;
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = E(m)->vr_ag_prop == G->world;
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = E(m)->vr_hum_look == 0.0f;
		}
		t0 = t0 && t1;
		// sprintf("%s: his weapon fell, the armed layer gone (look %g)", what, m.vr_hum_look));
		QBUILTIN(qb::sprintf, QSTR(74813, "%s: his weapon fell, the armed layer gone (look %g)"), what, E(m)->vr_hum_look);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT_Check(m.vr_ar_type == 0 && m.vr_ar_mask == 0, sprintf("%s: his plates shed", what));
		t0 = E(m)->vr_ar_type == 0.0f;
		if (QI(t0))
		{
			t1 = E(m)->vr_ar_mask == 0.0f;
		}
		t0 = t0 && t1;
		QBUILTIN(qb::sprintf, QSTR(74814, "%s: his plates shed"), what);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// if(at35_room == 2)
		if (G->at35_room == 2.0f)
		{
			// VR_AT_Check(m.health <= 0 && killed_monsters == at35_kills + 1, sprintf("%s: no room: he doesn't rise, counted (health %g, kills +%g)", what, m.health, killed_m
			t0 = E(m)->health <= 0.0f;
			if (QI(t0))
			{
				t1 = G->killed_monsters == (G->at35_kills + 1.0f);
			}
			t0 = t0 && t1;
			QBUILTIN(qb::sprintf, QSTR(74815, "%s: no room: he doesn't rise, counted (health %g, kills +%g)"), what, E(m)->health, G->killed_monsters - G->at35_kills);
			qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
			// at35_m = m.classname == "" ? world : world; // (his body's the game's now: gibbed, it goes on its own)
			if (QCPP_SEQ(E(m)->classname, QSTR(53425, "")))
			{
				ternary = G->world.ofs ();
			}
			else
			{
				ternary = G->world.ofs ();
			}
			G->at35_m = Ent (ternary);
			// VR_AT35_Next();
			qc::VR_AT35_Next();
			// return;
			return;
		}
		// string want = VR_INFECT_ROWS[at35_row].classname;
		want = (qc::ArrayGet_VR_INFECT_ROWS((G->at35_row * 6.0f) + 1.0f), I(OFS_RETURN));
		// if(at35_room == 1 && (want == "monster_ogre" || want == "monster_shambler" || want == "monster_shalrath")) { want = "monster_zombie"; }
		t0 = G->at35_room == 1.0f;
		if (QI(t0))
		{
			t1 = QCPP_SEQ(want, QSTR(53624, "monster_ogre")) || QCPP_SEQ(want, QSTR(53630, "monster_shambler"));
			t1 = t1 || QCPP_SEQ(want, QSTR(53653, "monster_shalrath"));
		}
		if (t0 && t1)
		{
			want = QSTR(53635, "monster_zombie");
		}
		// VR_AT_Check(m.classname == want && m.health > 0 && killed_monsters == at35_kills, sprintf("%s: rose as %s (%s, health %g, kills +%g)", what, want, m.classname, 
		t0 = QCPP_SEQ(E(m)->classname, want);
		if (QI(t0))
		{
			t1 = E(m)->health > 0.0f;
		}
		t0 = t0 && t1;
		t0 = t0 && (G->killed_monsters == G->at35_kills);
		QBUILTIN(qb::sprintf, QSTR(74816, "%s: rose as %s (%s, health %g, kills +%g)"), what, want, E(m)->classname.bits (), E(m)->health, G->killed_monsters - G->at35_kills);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// at35_state = 2;
		G->at35_state = 2.0f;
		// at35_at = time + 0.2;
		G->at35_at = G->time + 0.200000003f;
		// return;
		return;
	}
	// if(time < at35_at) { return; }
	if (G->time < G->at35_at)
	{
		return;
	}
	// VR_AT_Check(m.classname != "" && m.health > 0 && (m.solid == SOLID_SLIDEBOX || m.vr_knockdown) && m.takedamage && m.nextthink > time - 0.2, sprintf("%s: up and 
	t0 = QCPP_SNE(E(m)->classname, QSTR(53425, ""));
	if (QI(t0))
	{
		t1 = E(m)->health > 0.0f;
	}
	t0 = (t0 && t1) && ((E(m)->solid == G->QVR_HS_LEFT_SHOULDER_HOLSTER_) || E(m)->vr_knockdown);
	t1 = E(m)->takedamage;
	t0 = (t0 && t1) && E(m)->nextthink > (G->time - 0.200000003f);
	QBUILTIN(qb::sprintf, QSTR(74817, "%s: up and running a moment later (%s health %g solid %g dmg..."), what, E(m)->classname.bits (), E(m)->health, E(m)->solid, E(m)->takedamage, E(m)->frame);
	qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	// VR_AT35_Next();
	qc::VR_AT35_Next();
	// }
}

// vr_arena_test.qc:3746
float VR_AT36_Kind (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT36_Kind, 2);
	// if(xKind == 0) { return AR_SP_GRUNT; }
	if (xKind == 0.0f)
	{
		return 0.0f;
	}
	// if(xKind == 1) { return AR_SP_KNIGHT; }
	if (xKind == 1.0f)
	{
		return G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	// if(xKind == 2) { return AR_SP_OGRE; }
	if (xKind == 2.0f)
	{
		return G->AID_LAVA_NAILS_;
	}
	// return AR_SP_DOG;
	return G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
}

// vr_arena_test.qc:3755
glm::vec3 VR_AT36_Floor (float xSlot)
{
	const FnFrame frame (fnum::VR_AT36_Floor, 2);
	float k, ternary_77507;
	glm::vec3 v, ternary, v0;
	// vector v = xSlot < 4 ? '600 200 0' : '230 230 0';
	if (xSlot < 4.0f)
	{
		ternary = glm::vec3(600.0f, 200.0f, 0.0f);
	}
	else
	{
		ternary = glm::vec3(230.0f, 230.0f, 0.0f);
	}
	v = ternary;
	// float k = xSlot < 4 ? xSlot : xSlot - 4;
	if (xSlot < 4.0f)
	{
		ternary_77507 = xSlot;
	}
	else
	{
		ternary_77507 = xSlot - 4.0f;
	}
	k = ternary_77507;
	// if(k == 1) { v = [0 - v_y, v_x, 0]; }
	if (k == 1.0f)
	{
		v0.x = 0.0f - v.y;
		v0.y = v.x;
		v0.z = 0.0f;
		v = v0;
		// return v;
		return v;
	}
	// else if(k == 2) { v = [0 - v_x, 0 - v_y, 0]; }
	if (k == 2.0f)
	{
		v0.x = 0.0f - v.x;
		v0.y = 0.0f - v.y;
		v0.z = 0.0f;
		v = v0;
		// return v;
		return v;
	}
	// else if(k == 3) { v = [v_y, 0 - v_x, 0]; }
	if (k == 3.0f)
	{
		v0.x = v.y;
		v0.y = 0.0f - v.x;
		v0.z = 0.0f;
		v = v0;
	}
	// return v;
	return v;
}

// vr_arena_test.qc:3765
int VR_AT36_Where (glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT36_Where, 2);
	float ax, ay, along, across, t0;
	// float ax = fabs(xAt_x);
	ax = qbi::fabs(xAt.x);
	// float ay = fabs(xAt_y);
	ay = qbi::fabs(xAt.y);
	// float along = max(ax, ay);
	along = qbi::max_(ax, ay);
	// float across = min(ax, ay);
	across = qbi::min_(ax, ay);
	// if(xAt_z > 116) { return "top"; }
	if (xAt.z > 116.0f)
	{
		return QSTR(58652, "top");
	}
	// if(xAt_z > 32) { return "stair"; }
	if (xAt.z > 32.0f)
	{
		return QSTR(74824, "stair");
	}
	// if(along < 440 && along > 200 && across < 90) { return "stair foot"; }
	t0 = (along < 440.0f) && (along > 200.0f);
	if (t0 && (across < 90.0f))
	{
		return QSTR(74825, "stair foot");
	}
	// if(ax + ay < 458 || along < 280) { return "dais side"; }
	if (((ax + ay) < 458.0f) || (along < 280.0f))
	{
		return QSTR(74827, "dais side");
	}
	// return "floor";
	return QSTR(61084, "floor");
}

// vr_arena_test.qc:3778
void VR_AT36_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT36_Begin, 1);
	float i;
	// if(!ar_mgr) { VR_AT_Check(FALSE, "test 36 needs the arena on (map vrarena)"); VR_AT_End(); return; }
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check(G->cVR_OffHand, QSTR(74828, "test 36 needs the arena on (map vrarena)"));
		qc::VR_AT_End();
		return;
	}
	// vr_at_until = time + 2 * AT36_KINDS * AT36_SLOTS * (AT36_CAP + 1) + 60;
	G->vr_at_until = (G->time + 1664.0f) + 60.0f;
	// ar_mgr.think = SUB_Null; // (no waves)
	Ent (G->ar_mgr).set (&qfields::think, G->SUB_Null);
	// ar_mgr.nextthink = 0;
	Ent (G->ar_mgr).set (&qfields::nextthink, 0.0f);
	// at36_kind = 0;
	G->at36_kind = 0.0f;
	// at36_dir = 0;
	G->at36_dir = 0.0f;
	// at36_slot = 0;
	G->at36_slot = 0.0f;
	// at36_state = 0;
	G->at36_state = 0.0f;
	// at36_m = world;
	G->at36_m = G->world;
	// for(i = 0; i < 8; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < 8.0f)) break;
		// at36_sum_level[i] = 0;
		qc::ArraySet_at36_sum_level(i, 0.0f);
		// at36_sum_arrive[i] = 0;
		qc::ArraySet_at36_sum_arrive(i, 0.0f);
		// at36_sum_stall[i] = 0;
		qc::ArraySet_at36_sum_stall(i, 0.0f);
		// at36_capped[i] = 0;
		qc::ArraySet_at36_capped(i, 0.0f);
		// at36_nolevel[i] = 0;
		qc::ArraySet_at36_nolevel(i, 0.0f);
		// }
		i = i + 1.0f;
	}
	// }
}

// vr_arena_test.qc:3800
void VR_AT36_Spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT36_Spawn, 4);
	float kind, t1;
	int p, oself;
	glm::vec3 floorAt, at, v0;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// vector floorAt = VR_AT36_Floor(at36_slot);
	floorAt = qc::VR_AT36_Floor(G->at36_slot);
	// if(at36_dir == 0)
	if (G->at36_dir == 0.0f)
	{
		// setorigin(p, '0 0 137');
		QBUILTIN(qb::setorigin, p, glm::vec3(0.0f, 0.0f, 137.0f));
		// at = floorAt + '0 0 25';
		at = floorAt + glm::vec3(0.0f, 0.0f, 25.0f);
		// else
		// setorigin(p, floorAt + '0 0 25');
	}
	else
	{
		QBUILTIN(qb::setorigin, p, floorAt + glm::vec3(0.0f, 0.0f, 25.0f));
		// at = normalize(floorAt) * -130;
		at = qbi::normalize(floorAt) * -130.0f;
		// at_z = 121;
		at.z = 121.0f;
		// p.velocity = '0 0 0';
	}
	Ent (p).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// p.flags = p.flags | FL_GODMODE; // (as test 41)
	Ent (p).set (&qfields::flags, (float)((int)E(p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	// float kind = VR_AT36_Kind(at36_kind);
	kind = qc::VR_AT36_Kind(G->at36_kind);
	// entity oself = self;
	oself = G->self.ofs ();
	// self = spawn();
	G->self = Ent (QBUILTINI(qb::spawn));
	// at36_m = self;
	G->at36_m = G->self;
	// self.classname = VR_ARENA_ClassName(kind);
	I(OFS_RETURN) = qc::VR_ARENA_ClassName(kind);
	game::self ().set (&qfields::classname, game::Str (I(OFS_RETURN)));
	// setorigin(self, at);
	QBUILTIN(qb::setorigin, G->self, at);
	// self.angles = [0, vectoyaw(p.origin - at), 0];
	v0 = glm::vec3(0.0f, 1.0f, 0.0f) * QBUILTINF(qb::vectoyaw, E(p)->origin - at);
	game::self ().set (&qfields::angles, v0);
	// if(VR_ARENA_ArmsHumanoid(kind)) { self.weapon = AR_FIST; self.weapon2 = 0; }
	t1 = qc::VR_ARENA_ArmsHumanoid(kind) != 0.0f;
	if (QI(t1))
	{
		game::self ().set (&qfields::weapon, G->MGH_HORDE_SQUAD_CAT_ERROR_);
		game::self ().set (&qfields::weapon2, 0.0f);
	}
	// vr_ar_hold_roll = 1;
	G->vr_ar_hold_roll = 1.0f;
	// vr_agr_hold = vr_agr_hold + 1;
	G->vr_agr_hold = G->vr_agr_hold + 1.0f;
	// VR_ARENA_CallSpawn(kind);
	qc::VR_ARENA_CallSpawn(kind);
	// vr_agr_hold = vr_agr_hold - 1;
	G->vr_agr_hold = G->vr_agr_hold - 1.0f;
	// vr_ar_hold_roll = 0;
	G->vr_ar_hold_roll = 0.0f;
	// self = oself;
	G->self = Ent (oself);
	// at36_state = 1;
	G->at36_state = 1.0f;
	// }
}

// vr_arena_test.qc:3835
void VR_AT36_Close (float xArrived)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT36_Close, 5);
	float idx, took, ternary, lev, ternary_77505, t0;
	int m, ternary_77506, ternary_77507, ternary_77508;
	// entity m = at36_m;
	m = G->at36_m.ofs ();
	// float idx = at36_kind * 2 + at36_dir;
	idx = (G->at36_kind * 2.0f) + G->at36_dir;
	// float took = xArrived ? time - at36_t0 : AT36_CAP;
	if (xArrived != 0.0f)
	{
		ternary = G->time - G->at36_t0;
	}
	else
	{
		ternary = G->IID_ROCKETS_;
	}
	took = ternary;
	// float lev = at36_level >= 0 ? at36_level : AT36_CAP;
	if (G->at36_level >= 0.0f)
	{
		ternary_77505 = G->at36_level;
	}
	else
	{
		ternary_77505 = G->IID_ROCKETS_;
	}
	lev = ternary_77505;
	// at36_sum_level[idx] = at36_sum_level[idx] + lev;
	t0 = (qc::ArrayGet_at36_sum_level(idx), F(OFS_RETURN)) + lev;
	qc::ArraySet_at36_sum_level(idx, t0);
	// at36_sum_arrive[idx] = at36_sum_arrive[idx] + took;
	t0 = (qc::ArrayGet_at36_sum_arrive(idx), F(OFS_RETURN)) + took;
	qc::ArraySet_at36_sum_arrive(idx, t0);
	// at36_sum_stall[idx] = at36_sum_stall[idx] + at36_stall;
	qc::ArrayGet_at36_sum_stall(idx);
	qc::ArraySet_at36_sum_stall(idx, F(OFS_RETURN) + G->at36_stall);
	// if(!xArrived) { at36_capped[idx] = at36_capped[idx] + 1; }
	if (!QI(xArrived))
	{
		t0 = (qc::ArrayGet_at36_capped(idx), F(OFS_RETURN)) + 1.0f;
		qc::ArraySet_at36_capped(idx, t0);
	}
	// if(at36_level < 0) { at36_nolevel[idx] = at36_nolevel[idx] + 1; }
	if (G->at36_level < 0.0f)
	{
		t0 = (qc::ArrayGet_at36_nolevel(idx), F(OFS_RETURN)) + 1.0f;
		qc::ArraySet_at36_nolevel(idx, t0);
	}
	// dprint(sprintf("arenapath: %s %s slot %g size %g: level %.1f there %.1f%s", m.classname, at36_dir ? "down" : "up", at36_slot,
	if (G->at36_dir != 0.0f)
	{
		ternary_77506 = QSTR(54440, "down");
	}
	else
	{
		ternary_77506 = QSTR(54791, "up");
		// m.maxs_x, lev, took, xArrived ? "" : " CAPPED"));
	}
	if (xArrived != 0.0f)
	{
		ternary_77507 = QSTR(53425, "");
	}
	else
	{
		ternary_77507 = QSTR(74845, " CAPPED");
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74844, "arenapath: %s %s slot %g size %g: level %.1f there %.1f%s"), E(m)->classname.bits (), ternary_77506, G->at36_slot, E(m)->maxs.x, lev, took, ternary_77507));
	// at36_stall > 0 ? VR_AT36_Where(at36_stallat) : "-", m.origin));
	if (G->at36_stall > 0.0f)
	{
		t0 = QF(qc::VR_AT36_Where(G->at36_stallat));
		ternary_77508 = QI(t0);
	}
	else
	{
		ternary_77508 = QSTR(58150, "-");
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74846, " stall %.1f last at %v (%s) ended %v\n"), G->at36_stall, G->at36_stallat, ternary_77508, E(m)->origin));
	// remove(m);
	QBUILTIN(qb::remove, m);
	// at36_m = world;
	G->at36_m = G->world;
	// at36_state = 0;
	G->at36_state = 0.0f;
	// at36_slot = at36_slot + 1;
	G->at36_slot = G->at36_slot + 1.0f;
	// if(at36_slot >= AT36_SLOTS)
	if (G->at36_slot >= G->FL_CLIENT_)
	{
		// at36_slot = 0;
		G->at36_slot = 0.0f;
		// at36_dir = at36_dir + 1;
		G->at36_dir = G->at36_dir + 1.0f;
		// if(at36_dir >= 2)
		if (G->at36_dir >= 2.0f)
		{
			// at36_dir = 0;
			G->at36_dir = 0.0f;
			// at36_kind = at36_kind + 1;
			G->at36_kind = G->at36_kind + 1.0f;
		}
		// }
	}
}

// vr_arena_test.qc:3866
void VR_AT36_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT36_Frame, 2);
	float i, n, onLevel, t0, t1, t2;
	int name, way, ternary, m, p;
	glm::vec3 d, moved;
	// if(at36_kind >= AT36_KINDS)
	if (G->at36_kind >= G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// float n = AT36_SLOTS;
		n = G->FL_CLIENT_;
		// for(i = 0; i < 8; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(i < 8.0f)) break;
			// string name = VR_ARENA_ClassName(VR_AT36_Kind(floor(i / 2)));
			name = qc::VR_ARENA_ClassName(qc::VR_AT36_Kind(qbi::floor(i / 2.0f)));
			// string way = (i & 1) ? "down" : "up";
			if ((float)((int)i & (int)1.0f) != 0.0f)
			{
				ternary = QSTR(54440, "down");
			}
			else
			{
				ternary = QSTR(54791, "up");
			}
			way = ternary;
			// at36_sum_level[i] / n, at36_sum_arrive[i] / n, at36_sum_stall[i] / n, at36_capped[i], n));
			t0 = (qc::ArrayGet_at36_sum_level(i), F(OFS_RETURN)) / n;
			t1 = (qc::ArrayGet_at36_sum_arrive(i), F(OFS_RETURN)) / n;
			t2 = (qc::ArrayGet_at36_sum_stall(i), F(OFS_RETURN)) / n;
			qc::ArrayGet_at36_capped(i);
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74847, "arenapath: SUM %s %s: level %.1f there %.1f stall %.1f cappe..."), name, way, t0, t1, t2, F(OFS_RETURN), n));
			// VR_AT_Check(at36_nolevel[i] == 0, sprintf("%s %s: all reached his level inside %g s (%g did not)", name, way, AT36_CAP, at36_nolevel[i]));
			t0 = (qc::ArrayGet_at36_nolevel(i), F(OFS_RETURN)) == 0.0f;
			qc::ArrayGet_at36_nolevel(i);
			QBUILTIN(qb::sprintf, QSTR(74848, "%s %s: all reached his level inside %g s (%g did not)"), name, way, G->IID_ROCKETS_, F(OFS_RETURN));
			qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
			// VR_AT_Check(at36_capped[i] == 0, sprintf("%s %s: all got to him inside %g s (%g did not)", name, way, AT36_CAP, at36_capped[i]));
			t0 = (qc::ArrayGet_at36_capped(i), F(OFS_RETURN)) == 0.0f;
			qc::ArrayGet_at36_capped(i);
			QBUILTIN(qb::sprintf, QSTR(74849, "%s %s: all got to him inside %g s (%g did not)"), name, way, G->IID_ROCKETS_, F(OFS_RETURN));
			qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
			// }
			i = i + 1.0f;
		}
		// VR_AT_End();
		qc::VR_AT_End();
		// return;
		return;
	}
	// if(at36_state == 0)
	if (G->at36_state == 0.0f)
	{
		// if(VR_Player() == world) { return; } // (the player not in yet: the map's first frames)
		QBUILTIN(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		if (I(OFS_RETURN) == G->world.ofs ())
		{
			return;
		}
		// VR_AT36_Spawn();
		qc::VR_AT36_Spawn();
		// return;
		return;
	}
	// entity m = at36_m;
	m = G->at36_m.ofs ();
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// if(at36_state == 1)
	if (G->at36_state == 1.0f)
	{
		// if(!m.takedamage) { return; } // (its own start's think)
		if (!QI(E(m)->takedamage))
		{
			return;
		}
		// m.enemy = p;
		Ent (m).set (&qfields::enemy, Ent (p));
		// m.think = FoundTarget;
		Ent (m).set (&qfields::think, G->FoundTarget);
		// m.nextthink = time + 0.05;
		Ent (m).set (&qfields::nextthink, G->time + 0.0500000007f);
		// at36_t0 = time;
		G->at36_t0 = G->time;
		// at36_level = -1;
		G->at36_level = -1.0f;
		// at36_stall = 0;
		G->at36_stall = 0.0f;
		// at36_stallat = '0 0 0';
		G->at36_stallat = glm::vec3(0.0f, 0.0f, 0.0f);
		// at36_sample = time + 0.5;
		G->at36_sample = G->time + 0.5f;
		// at36_was = m.origin;
		G->at36_was = E(m)->origin;
		// at36_state = 2;
		G->at36_state = 2.0f;
		// return;
		return;
	}
	// float onLevel = fabs((m.origin_z + m.mins_z) - (p.origin_z + p.mins_z)) <= AT36_LEVEL;
	t0 = E(m)->origin.z + E(m)->mins.z;
	onLevel = qbi::fabs(t0 - (E(p)->origin.z + E(p)->mins.z)) <= G->VR_MELEE_JUMP_;
	// if(onLevel && at36_level < 0) { at36_level = time - at36_t0; }
	if (onLevel && (G->at36_level < 0.0f))
	{
		G->at36_level = G->time - G->at36_t0;
	}
	// vector d = m.origin - p.origin;
	d = E(m)->origin - E(p)->origin;
	// d_z = 0;
	d.z = 0.0f;
	// if(onLevel && vlen(d) < AT36_REACH) { VR_AT36_Close(TRUE); return; }
	t0 = onLevel != 0.0f;
	if (QI(t0))
	{
		t0 = qbi::vlen(d) < G->TOOCLOSE_CHARMER_DISTANCE_;
	}
	if (onLevel && t0)
	{
		qc::VR_AT36_Close(G->TRUE_);
		return;
	}
	// if(time - at36_t0 >= AT36_CAP) { VR_AT36_Close(FALSE); return; }
	if ((G->time - G->at36_t0) >= G->IID_ROCKETS_)
	{
		qc::VR_AT36_Close(G->cVR_OffHand);
		return;
	}
	// if(time >= at36_sample)
	if (G->time >= G->at36_sample)
	{
		// vector moved = m.origin - at36_was;
		moved = E(m)->origin - G->at36_was;
		// moved_z = 0;
		moved.z = 0.0f;
		// if(vlen(moved) < 8)
		t0 = qbi::vlen(moved) < 8.0f;
		if (QI(t0))
		{
			// at36_stall = at36_stall + 0.5;
			G->at36_stall = G->at36_stall + 0.5f;
			// at36_stallat = m.origin;
			G->at36_stallat = E(m)->origin;
		}
		// at36_was = m.origin;
		G->at36_was = E(m)->origin;
		// at36_sample = time + 0.5;
		G->at36_sample = G->time + 0.5f;
	}
	// }
}

// vr_arena_test.qc:3959
float VR_AT41_Kind (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT41_Kind, 2);
	// if(xKind == 0) { return AR_SP_GRUNT; }
	if (xKind == 0.0f)
	{
		return 0.0f;
	}
	// if(xKind == 1) { return AR_SP_ENFORCER; }
	if (xKind == 1.0f)
	{
		return G->TRUE_;
	}
	// if(xKind == 2) { return AR_SP_KNIGHT; }
	if (xKind == 2.0f)
	{
		return G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	// if(xKind == 3) { return AR_SP_OGRE; }
	if (xKind == 3.0f)
	{
		return G->AID_LAVA_NAILS_;
	}
	// return AR_SP_DOG;
	return G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
}

// vr_arena_test.qc:3969
glm::vec3 VR_AT41_Turn (glm::vec3 xAt, float xTower)
{
	QCPP_ENTERF(21498, 2);
	float k, t0, t1, t2, t3;
	// float k = xTower - 4 * floor(xTower / 4);
	t0 = 4.0f * qbi::floor(xTower / 4.0f);
	k = xTower - t0;
	// if(k == 1) { return [0 - xAt_y, xAt_x, xAt_z]; }
	if (k == 1.0f)
	{
		t1 = 0.0f - xAt.y;
		t2 = xAt.x;
		t3 = xAt.z;
		I(OFS_RETURN + 0) = QI(t1); I(OFS_RETURN + 1) = QI(t2); I(OFS_RETURN + 2) = QI(t3); QCPP_LEAVE(); return QV(OFS_RETURN);
	}
	// if(k == 2) { return [0 - xAt_x, 0 - xAt_y, xAt_z]; }
	if (k == 2.0f)
	{
		t1 = 0.0f - xAt.x;
		t2 = 0.0f - xAt.y;
		t3 = xAt.z;
		I(OFS_RETURN + 0) = QI(t1); I(OFS_RETURN + 1) = QI(t2); I(OFS_RETURN + 2) = QI(t3); QCPP_LEAVE(); return QV(OFS_RETURN);
	}
	// if(k == 3) { return [xAt_y, 0 - xAt_x, xAt_z]; }
	if (k == 3.0f)
	{
		t1 = xAt.y;
		t2 = 0.0f - xAt.x;
		t3 = xAt.z;
		I(OFS_RETURN + 0) = QI(t1); I(OFS_RETURN + 1) = QI(t2); I(OFS_RETURN + 2) = QI(t3); QCPP_LEAVE(); return QV(OFS_RETURN);
	}
	// return xAt;
	return QRET(xAt);
}

// vr_arena_test.qc:3977
glm::vec3 VR_AT41_Top (float xTower)
{
	const FnFrame frame (fnum::VR_AT41_Top, 3);
	// vector(float xTower) VR_AT41_Top = { return VR_AT41_Turn('402 402 281', xTower); }
	return qc::VR_AT41_Turn(glm::vec3(402.0f, 402.0f, 281.0f), xTower);
}

// vr_arena_test.qc:3978
glm::vec3 VR_AT41_Floor (float xTower)
{
	const FnFrame frame (fnum::VR_AT41_Floor, 3);
	// vector(float xTower) VR_AT41_Floor = { return VR_AT41_Turn('620 260 25', xTower); } // (the NE tower's: past its east face)
	return qc::VR_AT41_Turn(glm::vec3(620.0f, 260.0f, 25.0f), xTower);
}

// vr_arena_test.qc:3983
float VR_AT41_SkipKinds ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT41_SkipKinds, 2);
	float mask, t1;
	bool t0;
	// float mask = cvar_hget(cvarh_vr_nav_test_kinds);
	mask = qbi::cvar_hget(G->cvarh_vr_nav_test_kinds);
	// while(mask > 0 && at41_kind < AT41_KINDS && !(mask & pow(2, at41_kind))) { at41_kind = at41_kind + 1; }
	for (;;)
	{
		frame.loop (4);
		t1 = G->at41_kind < G->AID_LAVA_NAILS_;
		t0 = (mask > 0.0f) && t1;
		if (t0)
		{
			t1 = (float)((int)mask & (int)QBUILTINF(qb::pow, 2.0f, G->at41_kind));
			t1 = !t1;
		}
		if (!(t0 && t1)) break;
		G->at41_kind = G->at41_kind + 1.0f;
	}
	// return at41_kind;
	return G->at41_kind;
}

// vr_arena_test.qc:3990
void VR_AT41_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT41_Begin, 1);
	float i;
	// if(!ar_mgr) { VR_AT_Check(FALSE, "test 41 needs the arena on (map vrarena)"); VR_AT_End(); return; }
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check(G->cVR_OffHand, QSTR(74856, "test 41 needs the arena on (map vrarena)"));
		qc::VR_AT_End();
		return;
	}
	// vr_at_until = time + AT41_KINDS * AT41_DIRS * AT41_TOWERS * (AT41_CAP + 1) + 60;
	G->vr_at_until = (G->time + 2460.0f) + 60.0f;
	// ar_mgr.think = SUB_Null; // (no waves)
	Ent (G->ar_mgr).set (&qfields::think, G->SUB_Null);
	// ar_mgr.nextthink = 0;
	Ent (G->ar_mgr).set (&qfields::nextthink, 0.0f);
	// at41_kind = 0;
	G->at41_kind = 0.0f;
	// VR_AT41_SkipKinds();
	qc::VR_AT41_SkipKinds();
	// at41_dir = 0;
	G->at41_dir = 0.0f;
	// at41_tower = 0;
	G->at41_tower = 0.0f;
	// at41_state = 0;
	G->at41_state = 0.0f;
	// at41_m = world;
	G->at41_m = G->world;
	// for(i = 0; i < 15; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < 15.0f)) break;
		// at41_sum_level[i] = 0;
		qc::ArraySet_at41_sum_level(i, 0.0f);
		// at41_sum_arrive[i] = 0;
		qc::ArraySet_at41_sum_arrive(i, 0.0f);
		// at41_sum_stall[i] = 0;
		qc::ArraySet_at41_sum_stall(i, 0.0f);
		// at41_capped[i] = 0;
		qc::ArraySet_at41_capped(i, 0.0f);
		// }
		i = i + 1.0f;
	}
	// }
}

// vr_arena_test.qc:4012
void VR_AT41_Spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT41_Spawn, 4);
	float kind;
	int p, oself;
	glm::vec3 at, v0;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// if(at41_dir == 0) { setorigin(p, VR_AT41_Top(at41_tower)); at = VR_AT41_Floor(at41_tower); }
	if (G->at41_dir == 0.0f)
	{
		QSETV(OFS_RETURN, qc::VR_AT41_Top(G->at41_tower));
		QBUILTIN(qb::setorigin, p, QV(OFS_RETURN));
		at = qc::VR_AT41_Floor(G->at41_tower);
		// else if(at41_dir == 1) { setorigin(p, VR_AT41_Floor(at41_tower)); at = VR_AT41_Top(at41_tower); }
	}
	else if (G->at41_dir == 1.0f)
	{
		QSETV(OFS_RETURN, qc::VR_AT41_Floor(G->at41_tower));
		QBUILTIN(qb::setorigin, p, QV(OFS_RETURN));
		at = qc::VR_AT41_Top(G->at41_tower);
		// else { setorigin(p, VR_AT41_Top(at41_tower + 1)); at = VR_AT41_Top(at41_tower); }
	}
	else
	{
		QSETV(OFS_RETURN, qc::VR_AT41_Top(G->at41_tower + 1.0f));
		QBUILTIN(qb::setorigin, p, QV(OFS_RETURN));
		at = qc::VR_AT41_Top(G->at41_tower);
		// p.velocity = '0 0 0';
	}
	Ent (p).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// p.flags = p.flags | FL_GODMODE; // (a `god` typed with the map's load can come before the player: shot dead, the test stood)
	Ent (p).set (&qfields::flags, (float)((int)E(p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	// float kind = VR_AT41_Kind(at41_kind);
	kind = qc::VR_AT41_Kind(G->at41_kind);
	// entity oself = self;
	oself = G->self.ofs ();
	// self = spawn();
	G->self = Ent (QBUILTINI(qb::spawn));
	// at41_m = self;
	G->at41_m = G->self;
	// self.classname = VR_ARENA_ClassName(kind);
	I(OFS_RETURN) = qc::VR_ARENA_ClassName(kind);
	game::self ().set (&qfields::classname, game::Str (I(OFS_RETURN)));
	// setorigin(self, at);
	QBUILTIN(qb::setorigin, G->self, at);
	// self.angles = [0, vectoyaw(p.origin - at), 0];
	v0 = glm::vec3(0.0f, 1.0f, 0.0f) * QBUILTINF(qb::vectoyaw, E(p)->origin - at);
	game::self ().set (&qfields::angles, v0);
	// if(kind == AR_SP_GRUNT) { self.weapon = WID_SHOTGUN; self.weapon2 = 0; }
	if (kind == G->cVR_OffHand)
	{
		game::self ().set (&qfields::weapon, 4.0f);
		game::self ().set (&qfields::weapon2, 0.0f);
		// else if(kind == AR_SP_ENFORCER) { self.weapon = WID_ENFRIFLE; self.weapon2 = 0; }
	}
	else if (kind == G->TRUE_)
	{
		game::self ().set (&qfields::weapon, 16.0f);
		game::self ().set (&qfields::weapon2, 0.0f);
	}
	// vr_ar_hold_roll = 1;
	G->vr_ar_hold_roll = 1.0f;
	// vr_agr_hold = vr_agr_hold + 1;
	G->vr_agr_hold = G->vr_agr_hold + 1.0f;
	// VR_ARENA_CallSpawn(kind);
	qc::VR_ARENA_CallSpawn(kind);
	// vr_agr_hold = vr_agr_hold - 1;
	G->vr_agr_hold = G->vr_agr_hold - 1.0f;
	// vr_ar_hold_roll = 0;
	G->vr_ar_hold_roll = 0.0f;
	// self = oself;
	G->self = Ent (oself);
	// at41_state = 1;
	G->at41_state = 1.0f;
	// }
}

// vr_arena_test.qc:4039
void VR_AT41_Close (float xArrived)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT41_Close, 5);
	float idx, took, ternary, lev, ternary_77505, t0;
	int m, way, ternary_77507, ternary_77508, ternary_77509;
	// entity m = at41_m;
	m = G->at41_m.ofs ();
	// float idx = at41_kind * 3 + at41_dir;
	idx = (G->at41_kind * 3.0f) + G->at41_dir;
	// float took = xArrived ? time - at41_t0 : AT41_CAP;
	if (xArrived != 0.0f)
	{
		ternary = G->time - G->at41_t0;
	}
	else
	{
		ternary = G->IID_ANTIGRAV_;
	}
	took = ternary;
	// float lev = at41_level >= 0 ? at41_level : AT41_CAP;
	if (G->at41_level >= 0.0f)
	{
		ternary_77505 = G->at41_level;
	}
	else
	{
		ternary_77505 = G->IID_ANTIGRAV_;
	}
	lev = ternary_77505;
	// at41_sum_level[idx] = at41_sum_level[idx] + lev;
	t0 = (qc::ArrayGet_at41_sum_level(idx), F(OFS_RETURN)) + lev;
	qc::ArraySet_at41_sum_level(idx, t0);
	// at41_sum_arrive[idx] = at41_sum_arrive[idx] + took;
	t0 = (qc::ArrayGet_at41_sum_arrive(idx), F(OFS_RETURN)) + took;
	qc::ArraySet_at41_sum_arrive(idx, t0);
	// at41_sum_stall[idx] = at41_sum_stall[idx] + at41_stall;
	qc::ArrayGet_at41_sum_stall(idx);
	qc::ArraySet_at41_sum_stall(idx, F(OFS_RETURN) + G->at41_stall);
	// if(!xArrived) { at41_capped[idx] = at41_capped[idx] + 1; }
	if (!QI(xArrived))
	{
		t0 = (qc::ArrayGet_at41_capped(idx), F(OFS_RETURN)) + 1.0f;
		qc::ArraySet_at41_capped(idx, t0);
	}
	// string way = at41_dir == 0 ? "up" : (at41_dir == 1 ? "down" : "across");
	if (G->at41_dir == 0.0f)
	{
		ternary_77507 = QSTR(54791, "up");
	}
	else
	{
		if (G->at41_dir == 1.0f)
		{
			ternary_77508 = QSTR(54440, "down");
		}
		else
		{
			ternary_77508 = QSTR(74865, "across");
		}
		ternary_77507 = ternary_77508;
	}
	way = ternary_77507;
	// took, xArrived ? "" : " CAPPED"));
	if (xArrived != 0.0f)
	{
		ternary_77509 = QSTR(53425, "");
	}
	else
	{
		ternary_77509 = QSTR(74845, " CAPPED");
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74866, "towerpath: %s %s tower %g size %g: level %.1f there %.1f%s"), E(m)->classname.bits (), way, G->at41_tower, E(m)->maxs.x, lev, took, ternary_77509));
	// dprint(sprintf(" stall %.1f last at %v ended %v\n", at41_stall, at41_stallat, m.origin));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74867, " stall %.1f last at %v ended %v\n"), G->at41_stall, G->at41_stallat, E(m)->origin));
	// remove(m);
	QBUILTIN(qb::remove, m);
	// at41_m = world;
	G->at41_m = G->world;
	// at41_state = 0;
	G->at41_state = 0.0f;
	// at41_tower = at41_tower + 1;
	G->at41_tower = G->at41_tower + 1.0f;
	// if(at41_tower >= AT41_TOWERS)
	if (G->at41_tower >= G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// at41_tower = 0;
		G->at41_tower = 0.0f;
		// at41_dir = at41_dir + 1;
		G->at41_dir = G->at41_dir + 1.0f;
		// if(at41_dir >= AT41_DIRS)
		if (G->at41_dir >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			// at41_dir = 0;
			G->at41_dir = 0.0f;
			// at41_kind = at41_kind + 1;
			G->at41_kind = G->at41_kind + 1.0f;
			// VR_AT41_SkipKinds();
			qc::VR_AT41_SkipKinds();
		}
		// }
	}
}

// vr_arena_test.qc:4070
void VR_AT41_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT41_Frame, 2);
	float i, n, capped, dir, onLevel, reach, ternary_77514, t0, t1, t2;
	int name, way, ternary, ternary_77506, m, p;
	glm::vec3 d, moved;
	// if(at41_kind >= AT41_KINDS)
	if (G->at41_kind >= G->AID_LAVA_NAILS_)
	{
		// float n = AT41_TOWERS;
		n = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		// float capped = 0;
		capped = 0.0f;
		// for(i = 0; i < 15; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(i < 15.0f)) break;
			// string name = VR_ARENA_ClassName(VR_AT41_Kind(floor(i / 3)));
			name = qc::VR_ARENA_ClassName(qc::VR_AT41_Kind(qbi::floor(i / 3.0f)));
			// float dir = i - 3 * floor(i / 3);
			t0 = 3.0f * qbi::floor(i / 3.0f);
			dir = i - t0;
			// string way = dir == 0 ? "up" : (dir == 1 ? "down" : "across");
			if (dir == 0.0f)
			{
				ternary = QSTR(54791, "up");
			}
			else
			{
				if (dir == 1.0f)
				{
					ternary_77506 = QSTR(54440, "down");
				}
				else
				{
					ternary_77506 = QSTR(74865, "across");
				}
				ternary = ternary_77506;
			}
			way = ternary;
			// capped = capped + at41_capped[i];
			capped = capped + (qc::ArrayGet_at41_capped(i), F(OFS_RETURN));
			// at41_sum_level[i] / n, at41_sum_arrive[i] / n, at41_sum_stall[i] / n, at41_capped[i], n));
			t0 = (qc::ArrayGet_at41_sum_level(i), F(OFS_RETURN)) / n;
			t1 = (qc::ArrayGet_at41_sum_arrive(i), F(OFS_RETURN)) / n;
			t2 = (qc::ArrayGet_at41_sum_stall(i), F(OFS_RETURN)) / n;
			qc::ArrayGet_at41_capped(i);
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74868, "towerpath: SUM %s %s: level %.1f there %.1f stall %.1f cappe..."), name, way, t0, t1, t2, F(OFS_RETURN), n));
			// VR_AT_Check(at41_capped[i] == 0, sprintf("%s %s: all got to him inside %g s (%g did not)", name, way, AT41_CAP, at41_capped[i]));
			t0 = (qc::ArrayGet_at41_capped(i), F(OFS_RETURN)) == 0.0f;
			qc::ArrayGet_at41_capped(i);
			QBUILTIN(qb::sprintf, QSTR(74849, "%s %s: all got to him inside %g s (%g did not)"), name, way, G->IID_ANTIGRAV_, F(OFS_RETURN));
			qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
			// }
			i = i + 1.0f;
		}
		// dprint(sprintf("towerpath: capped %g of %g\n", capped, AT41_KINDS * AT41_DIRS * AT41_TOWERS));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74869, "towerpath: capped %g of %g\n"), capped, 60.0f));
		// VR_AT_End();
		qc::VR_AT_End();
		// return;
		return;
	}
	// if(at41_state == 0)
	if (G->at41_state == 0.0f)
	{
		// if(VR_Player() == world) { return; } // (the player not in yet: the map's first frames)
		QBUILTIN(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		if (I(OFS_RETURN) == G->world.ofs ())
		{
			return;
		}
		// VR_AT41_Spawn();
		qc::VR_AT41_Spawn();
		// return;
		return;
	}
	// entity m = at41_m;
	m = G->at41_m.ofs ();
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// if(at41_state == 1)
	if (G->at41_state == 1.0f)
	{
		// if(!m.takedamage) { return; } // (its own start's think)
		if (!QI(E(m)->takedamage))
		{
			return;
		}
		// m.enemy = p;
		Ent (m).set (&qfields::enemy, Ent (p));
		// m.think = FoundTarget;
		Ent (m).set (&qfields::think, G->FoundTarget);
		// m.nextthink = time + 0.05;
		Ent (m).set (&qfields::nextthink, G->time + 0.0500000007f);
		// at41_t0 = time;
		G->at41_t0 = G->time;
		// at41_level = -1;
		G->at41_level = -1.0f;
		// at41_stall = 0;
		G->at41_stall = 0.0f;
		// at41_stallat = '0 0 0';
		G->at41_stallat = glm::vec3(0.0f, 0.0f, 0.0f);
		// at41_sample = time + 0.5;
		G->at41_sample = G->time + 0.5f;
		// at41_was = m.origin;
		G->at41_was = E(m)->origin;
		// at41_state = 2;
		G->at41_state = 2.0f;
		// return;
		return;
	}
	// float onLevel = fabs((m.origin_z + m.mins_z) - (p.origin_z + p.mins_z)) <= AT41_LEVEL;
	t0 = E(m)->origin.z + E(m)->mins.z;
	onLevel = qbi::fabs(t0 - (E(p)->origin.z + E(p)->mins.z)) <= G->VR_MELEE_JUMP_;
	// if(onLevel && at41_level < 0) { at41_level = time - at41_t0; }
	if (onLevel && (G->at41_level < 0.0f))
	{
		G->at41_level = G->time - G->at41_t0;
	}
	// vector d = m.origin - p.origin;
	d = E(m)->origin - E(p)->origin;
	// d_z = 0;
	d.z = 0.0f;
	// float reach = (m.vr_ag && VR_WP_CarriesRanged(m)) ? 400 : 120;
	t0 = E(m)->vr_ag;
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qc::VR_WP_CarriesRanged(m);
	}
	if (t0 && F(OFS_RETURN))
	{
		ternary_77514 = 400.0f;
	}
	else
	{
		ternary_77514 = 120.0f;
	}
	reach = ternary_77514;
	// if(onLevel && vlen(d) < reach) { VR_AT41_Close(TRUE); return; }
	t0 = onLevel != 0.0f;
	if (QI(t0))
	{
		t0 = qbi::vlen(d) < reach;
	}
	if (onLevel && t0)
	{
		qc::VR_AT41_Close(G->TRUE_);
		return;
	}
	// if(time - at41_t0 >= AT41_CAP) { VR_AT41_Close(FALSE); return; }
	if ((G->time - G->at41_t0) >= G->IID_ANTIGRAV_)
	{
		qc::VR_AT41_Close(G->cVR_OffHand);
		return;
	}
	// if(time >= at41_sample)
	if (G->time >= G->at41_sample)
	{
		// vector moved = m.origin - at41_was;
		moved = E(m)->origin - G->at41_was;
		// moved_z = 0;
		moved.z = 0.0f;
		// if(vlen(moved) < 8)
		t0 = qbi::vlen(moved) < 8.0f;
		if (QI(t0))
		{
			// at41_stall = at41_stall + 0.5;
			G->at41_stall = G->at41_stall + 0.5f;
			// at41_stallat = m.origin;
			G->at41_stallat = E(m)->origin;
		}
		// at41_was = m.origin;
		G->at41_was = E(m)->origin;
		// at41_sample = time + 0.5;
		G->at41_sample = G->time + 0.5f;
	}
	// }
}

// vr_arena_test.qc:4165
void VR_AT43_Crate (glm::vec3 xAt, float xLarge, float xUp)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT43_Crate, 2);
	float ternary;
	int oself;
	// entity oself = self;
	oself = G->self.ofs ();
	// self = spawn();
	G->self = Ent (QBUILTINI(qb::spawn));
	// self.spawnflags = xLarge ? 1 : 0;
	if (xLarge != 0.0f)
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	game::self ().set (&qfields::spawnflags, ternary);
	// setorigin(self, xAt);
	QBUILTIN(qb::setorigin, G->self, xAt);
	// vr_crate();
	qc::vr_crate();
	// if(self.classname == "vr_crate" && xUp > 0) { setorigin(self, self.origin + [0, 0, xUp + 0.1]); }
	if (QCPP_SEQ(E(G->self)->classname, QSTR(55168, "vr_crate")) && (xUp > 0.0f))
	{
		QBUILTIN(qb::setorigin, G->self, E(G->self)->origin + (glm::vec3(0.0f, 0.0f, 1.0f) * (xUp + 0.100000001f)));
	}
	// self = oself;
	G->self = Ent (oself);
	// };
}

// vr_arena_test.qc:4177
void VR_AT43_Clear ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT43_Clear, 2);
	int e, n;
	// entity e = nextent(world);
	e = QBUILTINI(qb::nextent, G->world);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// entity n = nextent(e);
		n = QBUILTINI(qb::nextent, e);
		// if(e.classname == "vr_crate") { remove(e); }
		if (QCPP_SEQ(E(e)->classname, QSTR(55168, "vr_crate")))
		{
			QBUILTIN(qb::remove, e);
		}
		// e = n;
		e = n;
	}
	// }
	// };
}

// vr_arena_test.qc:4189
void VR_AT43_Pile ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT43_Pile, 1);
	float i;
	glm::vec3 v0;
	// for(i = 0; i < 4; i++) { VR_AT43_Crate([212, -60 + 40 * i, 100], TRUE, 0); }
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < 4.0f)) break;
		v0.x = 212.0f;
		v0.y = -60.0f + (40.0f * i);
		v0.z = 100.0f;
		qc::VR_AT43_Crate(v0, G->TRUE_, 0.0f);
		i = i + 1.0f;
	}
	// for(i = 0; i < 3; i++) { VR_AT43_Crate([212, -40 + 40 * i, 100], TRUE, 48); }
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < 3.0f)) break;
		v0.x = 212.0f;
		v0.y = -40.0f + (40.0f * i);
		v0.z = 100.0f;
		qc::VR_AT43_Crate(v0, G->TRUE_, 48.0f);
		i = i + 1.0f;
	}
	// };
}

// vr_arena_test.qc:4196
void VR_AT43_Props ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT43_Props, 2);
	float i, j;
	int oself;
	glm::vec3 v0;
	// if(at43_phase == 0)
	if (G->at43_phase == 0.0f)
	{
		// VR_AT43_Clear(); // (the arena's own crates: vr_crates' layout)
		qc::VR_AT43_Clear();
		// else if(at43_phase == 1)
	}
	else if (G->at43_phase == 1.0f)
	{
		// VR_AT43_Pile();
		qc::VR_AT43_Pile();
		// else if(at43_phase >= 2 && at43_phase <= 4)
	}
	else if ((G->at43_phase >= 2.0f) && (G->at43_phase <= 4.0f))
	{
		// VR_AT43_Clear();
		qc::VR_AT43_Clear();
		// if(at43_phase == 4)
		if (G->at43_phase == 4.0f)
		{
			// entity oself = self;
			oself = G->self.ofs ();
			// self = spawn();
			G->self = Ent (QBUILTINI(qb::spawn));
			// setorigin(self, AT43_BARREL);
			QBUILTIN(qb::setorigin, G->self, G->AT43_BARREL_);
			// vr_barrel();
			qc::vr_barrel();
			// self = oself;
			G->self = Ent (oself);
		}
		// else if(at43_phase == 5)
	}
	else if (G->at43_phase == 5.0f)
	{
		// VR_AT43_Clear();
		qc::VR_AT43_Clear();
		// at43_batches0 = navobstacles(2);
		G->at43_batches0 = QBUILTINF(qb::navobstacles, 2.0f);
		// for(i = 0; i < 5; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(i < 5.0f)) break;
			// for(j = 0; j < 12; j++) { VR_AT43_Crate([-740 + 48 * i, -264 + 48 * j, 20], FALSE, 0); }
			j = 0.0f;
			for (;;)
			{
				frame.loop (2);
				if (!(j < 12.0f)) break;
				v0.x = -740.0f + (48.0f * i);
				v0.y = -264.0f + (48.0f * j);
				v0.z = 20.0f;
				qc::VR_AT43_Crate(v0, G->cVR_OffHand, 0.0f);
				j = j + 1.0f;
			}
			// }
			i = i + 1.0f;
		}
	}
	// at43_wait0 = time;
	G->at43_wait0 = G->time;
	// at43_state = 1;
	G->at43_state = 1.0f;
	// };
}

// vr_arena_test.qc:4234
float VR_AT43_Marks ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT43_Marks, 2);
	// if(at43_phase == 1) { return 7; }
	if (G->at43_phase == 1.0f)
	{
		return 7.0f;
	}
	// if(at43_phase == 4) { return 1; }
	if (G->at43_phase == 4.0f)
	{
		return 1.0f;
	}
	// if(at43_phase == 5) { return 60; }
	if (G->at43_phase == 5.0f)
	{
		return 60.0f;
	}
	// return 0;
	return 0.0f;
}

// vr_arena_test.qc:4242
void VR_AT43_Spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT43_Spawn, 4);
	int p, oself;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// setorigin(p, '0 0 137');
	QBUILTIN(qb::setorigin, p, glm::vec3(0.0f, 0.0f, 137.0f));
	// p.velocity = '0 0 0';
	Ent (p).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// p.flags = p.flags | FL_GODMODE; // (as test 41)
	Ent (p).set (&qfields::flags, (float)((int)E(p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	// entity oself = self;
	oself = G->self.ofs ();
	// self = spawn();
	G->self = Ent (QBUILTINI(qb::spawn));
	// at43_m = self;
	G->at43_m = G->self;
	// self.classname = VR_ARENA_ClassName(AR_SP_KNIGHT);
	I(OFS_RETURN) = qc::VR_ARENA_ClassName(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	game::self ().set (&qfields::classname, game::Str (I(OFS_RETURN)));
	// setorigin(self, AT43_KNIGHT);
	QBUILTIN(qb::setorigin, G->self, G->AT43_KNIGHT_);
	// self.angles = [0, 180, 0];
	game::self ().set (&qfields::angles, glm::vec3(0.0f, 180.0f, 0.0f));
	// vr_ar_hold_roll = 1;
	G->vr_ar_hold_roll = 1.0f;
	// vr_agr_hold = vr_agr_hold + 1;
	G->vr_agr_hold = G->vr_agr_hold + 1.0f;
	// VR_ARENA_CallSpawn(AR_SP_KNIGHT);
	qc::VR_ARENA_CallSpawn(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// vr_agr_hold = vr_agr_hold - 1;
	G->vr_agr_hold = G->vr_agr_hold - 1.0f;
	// vr_ar_hold_roll = 0;
	G->vr_ar_hold_roll = 0.0f;
	// self = oself;
	G->self = Ent (oself);
	// at43_state = 2;
	G->at43_state = 2.0f;
	// };
}

// vr_arena_test.qc:4263
void VR_AT43_Close (float xArrived)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT43_Close, 2);
	float took, t0;
	int name, ternary, ternary_77502, ternary_77503, ternary_77504, ternary_77506;
	// string name = at43_phase == 0 ? "open" : (at43_phase == 1 ? "blocked" : (at43_phase == 2 ? "cleared" :
	if (G->at43_phase == 0.0f)
	{
		ternary = QSTR(74872, "open");
	}
	else
	{
		if (G->at43_phase == 1.0f)
		{
			ternary_77502 = QSTR(58493, "blocked");
		}
		else
		{
			if (G->at43_phase == 2.0f)
			{
				ternary_77503 = QSTR(58773, "cleared");
				// (at43_phase == 3 ? "late" : "barrel")));
			}
			else
			{
				if (G->at43_phase == 3.0f)
				{
					ternary_77504 = QSTR(74873, "late");
				}
				else
				{
					ternary_77504 = QSTR(61311, "barrel");
				}
				ternary_77503 = ternary_77504;
			}
			ternary_77502 = ternary_77503;
		}
		ternary = ternary_77502;
	}
	name = ternary;
	// float took = time - at43_t0;
	took = G->time - G->at43_t0;
	// xArrived ? "there in" : "CAPPED at", took, at43_east, at43_near, at43_stall, at43_m.origin));
	if (xArrived != 0.0f)
	{
		ternary_77506 = QSTR(74875, "there in");
	}
	else
	{
		ternary_77506 = QSTR(74876, "CAPPED at");
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74874, "navprops: %s: %s %.1f s, east flight %g, nearest the barrel ..."), name, ternary_77506, took, G->at43_east, G->at43_near, G->at43_stall, E(G->at43_m)->origin));
	// VR_AT_Check(xArrived, sprintf("%s: the knight reached him inside %g s", name, AT43_CAP));
	QBUILTIN(qb::sprintf, QSTR(74877, "%s: the knight reached him inside %g s"), name, G->IID_LAVA_NAILGUN_);
	qc::VR_AT_Check(xArrived, QI(F(OFS_RETURN)));
	// if(at43_phase == 0 || at43_phase == 2) { VR_AT_Check(at43_east, sprintf("%s: it came up the east flight", name)); }
	if ((G->at43_phase == 0.0f) || (G->at43_phase == 2.0f))
	{
		QBUILTIN(qb::sprintf, QSTR(74878, "%s: it came up the east flight"), name);
		qc::VR_AT_Check(G->at43_east, QI(F(OFS_RETURN)));
	}
	// if(at43_phase == 1) { VR_AT_Check(!at43_east, "blocked: it kept off the east flight the crates block"); }
	if (G->at43_phase == 1.0f)
	{
		qc::VR_AT_Check(float(!G->at43_east), QSTR(74879, "blocked: it kept off the east flight the crates block"));
	}
	// if(at43_phase == 3) { VR_AT_Check(!at43_east, "late: on its way when the crates came, it found another way"); }
	if (G->at43_phase == 3.0f)
	{
		qc::VR_AT_Check(float(!G->at43_east), QSTR(74880, "late: on its way when the crates came, it found another way"));
	}
	// if(at43_phase == 4)
	if (G->at43_phase == 4.0f)
	{
		// VR_AT_Check(at43_near >= 25, sprintf("barrel: it went round the barrel (nearest %.1f, touching 23.5)", at43_near));
		t0 = G->at43_near >= 25.0f;
		QBUILTIN(qb::sprintf, QSTR(74881, "barrel: it went round the barrel (nearest %.1f, touching 23...."), G->at43_near);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT_Check(at43_stall <= 1, sprintf("barrel: no stall (%.1f s)", at43_stall));
		t0 = G->at43_stall <= 1.0f;
		QBUILTIN(qb::sprintf, QSTR(74882, "barrel: no stall (%.1f s)"), G->at43_stall);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	}
	// remove(at43_m);
	QBUILTIN(qb::remove, G->at43_m);
	// at43_m = world;
	G->at43_m = G->world;
	// at43_phase = at43_phase + 1;
	G->at43_phase = G->at43_phase + 1.0f;
	// at43_state = 0;
	G->at43_state = 0.0f;
	// };
}

// vr_arena_test.qc:4285
void VR_AT43_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT43_Begin, 1);
	// if(!ar_mgr) { VR_AT_Check(FALSE, "test 43 needs the arena on (map vrarena)"); VR_AT_End(); return; }
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check(G->cVR_OffHand, QSTR(74883, "test 43 needs the arena on (map vrarena)"));
		qc::VR_AT_End();
		return;
	}
	// vr_at_until = time + 5 * (AT43_CAP + AT43_SETTLE + 1) + 2 * AT43_SETTLE + AT43_QUIET / 72 + 30;
	G->vr_at_until = (((G->time + 255.0f) + 40.0f) + 5.0f) + 30.0f;
	// ar_mgr.think = SUB_Null; // (no waves)
	Ent (G->ar_mgr).set (&qfields::think, G->SUB_Null);
	// ar_mgr.nextthink = 0;
	Ent (G->ar_mgr).set (&qfields::nextthink, 0.0f);
	// at43_phase = 0;
	G->at43_phase = 0.0f;
	// at43_state = 0;
	G->at43_state = 0.0f;
	// at43_m = world;
	G->at43_m = G->world;
	// };
}

// vr_arena_test.qc:4296
void VR_AT43_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT43_Frame, 2);
	float t1 = F(77519); // (read before written on a path: the VM's slot)
	float marks, left, batches, extra, feet, onLevel, reach, ternary, t0, t2;
	int m, p;
	glm::vec3 b, d, moved;
	// if(at43_phase >= 6)
	if (G->at43_phase >= 6.0f)
	{
		// VR_AT43_Clear();
		qc::VR_AT43_Clear();
		// VR_AT_End();
		qc::VR_AT_End();
		// return;
		return;
	}
	// if(at43_state == 0) { VR_AT43_Props(); return; }
	if (G->at43_state == 0.0f)
	{
		qc::VR_AT43_Props();
		return;
	}
	// if(at43_state == 1)
	if (G->at43_state == 1.0f)
	{
		// float marks = navobstacles(1);
		marks = QBUILTINF(qb::navobstacles, 1.0f);
		// float left = navobstacles(0);
		left = QBUILTINF(qb::navobstacles, 0.0f);
		// if(left > 0 || marks != VR_AT43_Marks()) // (exactly its own: the last phase's gone)
		t0 = left > 0.0f;
		if (!QI(t0))
		{
			t1 = marks != qc::VR_AT43_Marks();
		}
		if (t0 || t1)
		{
			// if(time - at43_wait0 > AT43_SETTLE)
			if ((G->time - G->at43_wait0) > G->VR_MELEE_JUMP_)
			{
				// VR_AT_Check(FALSE, sprintf("phase %g: the mesh never settled (%g blocking, %g left to do)", at43_phase, marks, left));
				QBUILTIN(qb::sprintf, QSTR(74884, "phase %g: the mesh never settled (%g blocking, %g left to do..."), G->at43_phase, marks, left);
				qc::VR_AT_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
				// at43_phase = 6;
				G->at43_phase = 6.0f;
			}
			// return;
			return;
		}
		// dprint(sprintf("navprops: phase %g: %g props blocking, settled in %.2f s\n", at43_phase, marks, time - at43_wait0));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74885, "navprops: phase %g: %g props blocking, settled in %.2f s\n"), G->at43_phase, marks, G->time - G->at43_wait0));
		// if(at43_phase == 5)
		if (G->at43_phase == 5.0f)
		{
			// float batches = navobstacles(2) - at43_batches0;
			QBUILTIN(qb::navobstacles, 2.0f);
			batches = F(OFS_RETURN) - G->at43_batches0;
			// marks, batches, navobstacles(4), navobstacles(5), navobstacles(6), navobstacles(3)));
			QBUILTIN(qb::navobstacles, 4.0f);
			t0 = F(OFS_RETURN);
			QBUILTIN(qb::navobstacles, 5.0f);
			t1 = F(OFS_RETURN);
			QBUILTIN(qb::navobstacles, 6.0f);
			t2 = F(OFS_RETURN);
			QBUILTIN(qb::navobstacles, 3.0f);
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74886, "navprops: room: %g crates blocking in %g batches; rebuilds %..."), marks, batches, t0, t1, t2, F(OFS_RETURN)));
			// VR_AT_Check(navobstacles(6) < 2, sprintf("room: the main thread's part of a rebuild under 2 ms (%.2f)", navobstacles(6)));
			t0 = QBUILTINF(qb::navobstacles, 6.0f) < 2.0f;
			QBUILTIN(qb::navobstacles, 6.0f);
			QBUILTIN(qb::sprintf, QSTR(74887, "room: the main thread's part of a rebuild under 2 ms (%.2f)"), F(OFS_RETURN));
			qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
			// at43_batches0 = navobstacles(2);
			G->at43_batches0 = QBUILTINF(qb::navobstacles, 2.0f);
			// at43_quiet = AT43_QUIET;
			G->at43_quiet = G->ad_ART_JUMPHEIGHT;
			// at43_state = 4;
			G->at43_state = 4.0f;
			// return;
			return;
		}
		// if(VR_Player() == world) { return; } // (the player not in yet)
		QBUILTIN(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		if (I(OFS_RETURN) == G->world.ofs ())
		{
			return;
		}
		// VR_AT43_Spawn();
		qc::VR_AT43_Spawn();
		// return;
		return;
	}
	// if(at43_state == 4)
	if (G->at43_state == 4.0f)
	{
		// float extra = navobstacles(2) - at43_batches0;
		QBUILTIN(qb::navobstacles, 2.0f);
		extra = F(OFS_RETURN) - G->at43_batches0;
		// at43_quiet = at43_quiet - 1;
		G->at43_quiet = G->at43_quiet - 1.0f;
		// if(at43_quiet > 0 && extra == 0) { return; }
		if ((G->at43_quiet > 0.0f) && (extra == 0.0f))
		{
			return;
		}
		// VR_AT_Check(extra == 0, sprintf("room: no rebuild while the crates lie (%g)", extra));
		t0 = extra == 0.0f;
		QBUILTIN(qb::sprintf, QSTR(74888, "room: no rebuild while the crates lie (%g)"), extra);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// dprint(sprintf("navprops: room: %g rebuilds in the quiet 5 s\n", extra));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74889, "navprops: room: %g rebuilds in the quiet 5 s\n"), extra));
		// at43_phase = 6;
		G->at43_phase = 6.0f;
		// return;
		return;
	}
	// entity m = at43_m;
	m = G->at43_m.ofs ();
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// if(at43_state == 2)
	if (G->at43_state == 2.0f)
	{
		// if(!m.takedamage) { return; } // (its own start's think)
		if (!QI(E(m)->takedamage))
		{
			return;
		}
		// m.enemy = p;
		Ent (m).set (&qfields::enemy, Ent (p));
		// m.think = FoundTarget;
		Ent (m).set (&qfields::think, G->FoundTarget);
		// m.nextthink = time + 0.05;
		Ent (m).set (&qfields::nextthink, G->time + 0.0500000007f);
		// at43_t0 = time;
		G->at43_t0 = G->time;
		// at43_east = 0;
		G->at43_east = 0.0f;
		// at43_near = 99999;
		G->at43_near = 99999.0f;
		// at43_stall = 0;
		G->at43_stall = 0.0f;
		// at43_sample = time + 0.5;
		G->at43_sample = G->time + 0.5f;
		// at43_was = m.origin;
		G->at43_was = E(m)->origin;
		// at43_state = 3;
		G->at43_state = 3.0f;
		// if(at43_phase == 3) { VR_AT43_Pile(); } // (late: the pile comes while it is on its way)
		if (G->at43_phase == 3.0f)
		{
			qc::VR_AT43_Pile();
		}
		// return;
		return;
	}
	// float feet = m.origin_z + m.mins_z;
	t1 = E(m)->mins.z;
	feet = E(m)->origin.z + t1;
	// if(m.origin_x > 228 && m.origin_x < 390 && fabs(m.origin_y) < 60 && feet > 6) { at43_east = 1; }
	t0 = E(m)->origin.x > 228.0f;
	if (QI(t0))
	{
		t1 = E(m)->origin.x < 390.0f;
	}
	t0 = (t0 && t1) && qbi::fabs(E(m)->origin.y) < 60.0f;
	if (t0 && (feet > 6.0f))
	{
		G->at43_east = 1.0f;
	}
	// vector b = m.origin - AT43_BARREL;
	b = E(m)->origin - G->AT43_BARREL_;
	// b_z = 0;
	b.z = 0.0f;
	// at43_near = min(at43_near, vlen(b));
	G->at43_near = qbi::min_(G->at43_near, qbi::vlen(b));
	// float onLevel = fabs(feet - (p.origin_z + p.mins_z)) <= 20;
	onLevel = qbi::fabs(feet - (E(p)->origin.z + E(p)->mins.z)) <= 20.0f;
	// vector d = m.origin - p.origin;
	d = E(m)->origin - E(p)->origin;
	// d_z = 0;
	d.z = 0.0f;
	// float reach = (m.vr_ag && VR_WP_CarriesRanged(m)) ? 400 : 120;
	t0 = E(m)->vr_ag;
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qc::VR_WP_CarriesRanged(m);
	}
	if (t0 && F(OFS_RETURN))
	{
		ternary = 400.0f;
	}
	else
	{
		ternary = 120.0f;
	}
	reach = ternary;
	// if(onLevel && vlen(d) < reach) { VR_AT43_Close(TRUE); return; }
	t0 = onLevel != 0.0f;
	if (QI(t0))
	{
		t0 = qbi::vlen(d) < reach;
	}
	if (onLevel && t0)
	{
		qc::VR_AT43_Close(G->TRUE_);
		return;
	}
	// if(time - at43_t0 >= AT43_CAP) { VR_AT43_Close(FALSE); return; }
	if ((G->time - G->at43_t0) >= G->IID_LAVA_NAILGUN_)
	{
		qc::VR_AT43_Close(G->cVR_OffHand);
		return;
	}
	// if(time >= at43_sample)
	if (G->time >= G->at43_sample)
	{
		// vector moved = m.origin - at43_was;
		moved = E(m)->origin - G->at43_was;
		// moved_z = 0;
		moved.z = 0.0f;
		// if(vlen(moved) < 8) { at43_stall = at43_stall + 0.5; }
		t0 = qbi::vlen(moved) < 8.0f;
		if (QI(t0))
		{
			G->at43_stall = G->at43_stall + 0.5f;
		}
		// at43_was = m.origin;
		G->at43_was = E(m)->origin;
		// at43_sample = time + 0.5;
		G->at43_sample = G->time + 0.5f;
	}
	// };
}

// vr_arena_test.qc:4385
float VR_Infect_TestOne (int e, float xRow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Infect_TestOne, 3);
	float tries, ok, t1;
	int want;
	// if(e.vr_mg3_infected != xRow) { return 0; }
	if (E(e)->vr_mg3_infected != xRow)
	{
		return 0.0f;
	}
	// string want = VR_INFECT_ROWS[xRow].classname;
	want = (qc::ArrayGet_VR_INFECT_ROWS((xRow * 6.0f) + 1.0f), I(OFS_RETURN));
	// e.takedamage = DAMAGE_AIM; // (its own start's think hasn't come: this is its one frame)
	Ent (e).set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// for(tries = 0; tries < 6 && e.vr_mg3_infected; tries++) { T_Damage(e, world, world, 100000); }
	tries = 0.0f;
	for (;;)
	{
		frame.loop (4);
		t1 = E(e)->vr_mg3_infected;
		if (!((tries < 6.0f) && t1)) break;
		qc::T_Damage(e, G->world.ofs (), G->world.ofs (), 100000.0f);
		tries = tries + 1.0f;
	}
	// float ok = e.classname == want && e.health > 0;
	ok = QCPP_SEQ(E(e)->classname, want) && E(e)->health > 0.0f;
	// if(!ok) { dprint(sprintf("infect test: row %g: %s health %g\n", xRow, e.classname, e.health)); }
	if (!QI(ok))
	{
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74891, "infect test: row %g: %s health %g\n"), xRow, E(e)->classname.bits (), E(e)->health));
	}
	// remove(e);
	QBUILTIN(qb::remove, e);
	// return ok;
	return ok;
}

// vr_arena_test.qc:4419
void VR_AT37_Hold (int p, float ssg, float rev, float ng, float sng)
{
	const FnFrame frame (fnum::VR_AT37_Hold, 2);
	// if(ssg) { VR_WeaponUtil_EntAddWeapon(p, WID_SUPER_SHOTGUN); } else { VR_WeaponUtil_EntDelWeapon(p, WID_SUPER_SHOTGUN); }
	if (ssg != 0.0f)
	{
		qc::VR_WeaponUtil_EntAddWeapon(p, 5.0f);
	}
	else
	{
		qc::VR_WeaponUtil_EntDelWeapon(p, 5.0f);
		// if(rev) { VR_WeaponUtil_EntAddWeapon(p, WID_REVOLVER); } else { VR_WeaponUtil_EntDelWeapon(p, WID_REVOLVER); }
	}
	if (rev != 0.0f)
	{
		qc::VR_WeaponUtil_EntAddWeapon(p, 31.0f);
	}
	else
	{
		qc::VR_WeaponUtil_EntDelWeapon(p, 31.0f);
		// if(ng)  { VR_WeaponUtil_EntAddWeapon(p, WID_NAILGUN); } else { VR_WeaponUtil_EntDelWeapon(p, WID_NAILGUN); }
	}
	if (ng != 0.0f)
	{
		qc::VR_WeaponUtil_EntAddWeapon(p, 6.0f);
	}
	else
	{
		qc::VR_WeaponUtil_EntDelWeapon(p, 6.0f);
		// if(sng) { VR_WeaponUtil_EntAddWeapon(p, WID_SUPER_NAILGUN); } else { VR_WeaponUtil_EntDelWeapon(p, WID_SUPER_NAILGUN); }
	}
	if (sng != 0.0f)
	{
		qc::VR_WeaponUtil_EntAddWeapon(p, 7.0f);
		// }
		return;
	}
	// if(sng) { VR_WeaponUtil_EntAddWeapon(p, WID_SUPER_NAILGUN); } else { VR_WeaponUtil_EntDelWeapon(p, WID_SUPER_NAILGUN); }
	qc::VR_WeaponUtil_EntDelWeapon(p, 7.0f);
	// }
}

// vr_arena_test.qc:4428
void VR_AT37_Row (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT37_Row, 6);
	float mode;
	int cls_;
	// float mode = QVR_AMMOBOXDROPS_WHENELIGIBLE;
	mode = 0.0f;
	// string cls = ITEM_NAME_SPIKES;
	cls_ = G->ITEM_NAME_SPIKES_;
	// at37_exp_np = 0;
	G->at37_exp_np = 0.0f;
	// at37_exp_rv = 0;
	G->at37_exp_rv = 0.0f;
	// if(at37_row == 0) { at37_name = "nail box, no nail weapon"; VR_AT37_Hold(p, 0, 0, 0, 0); at37_exp_np = 0.054; }
	if (G->at37_row == 0.0f)
	{
		G->at37_name = game::Str (QSTR(74892, "nail box, no nail weapon"));
		qc::VR_AT37_Hold(p, 0.0f, 0.0f, 0.0f, 0.0f);
		G->at37_exp_np = 0.0540000014f;
	}
	// if(at37_row == 1) { at37_name = "nail box, nailgun"; VR_AT37_Hold(p, 0, 0, 1, 0); at37_exp_np = 0.0324; }
	if (G->at37_row == 1.0f)
	{
		G->at37_name = game::Str (QSTR(74894, "nail box, nailgun"));
		qc::VR_AT37_Hold(p, 0.0f, 0.0f, 1.0f, 0.0f);
		G->at37_exp_np = 0.0324000008f;
	}
	// if(at37_row == 2) { at37_name = "nail box, nailgun and super nailgun"; VR_AT37_Hold(p, 0, 0, 1, 1); at37_exp_np = 0.0162; }
	if (G->at37_row == 2.0f)
	{
		G->at37_name = game::Str (QSTR(74896, "nail box, nailgun and super nailgun"));
		qc::VR_AT37_Hold(p, 0.0f, 0.0f, 1.0f, 1.0f);
		G->at37_exp_np = 0.0162000004f;
	}
	// if(at37_row == 3) { at37_name = "shell box, no super shotgun, no revolver"; cls = ITEM_NAME_SHELLS; VR_AT37_Hold(p, 0, 0, 0, 0); }
	if (G->at37_row == 3.0f)
	{
		G->at37_name = game::Str (QSTR(74898, "shell box, no super shotgun, no revolver"));
		cls_ = G->ITEM_NAME_SHELLS_;
		qc::VR_AT37_Hold(p, 0.0f, 0.0f, 0.0f, 0.0f);
	}
	// if(at37_row == 4) { at37_name = "shell box, super shotgun"; cls = ITEM_NAME_SHELLS; VR_AT37_Hold(p, 1, 0, 0, 0); at37_exp_rv = 0.036; }
	if (G->at37_row == 4.0f)
	{
		G->at37_name = game::Str (QSTR(74899, "shell box, super shotgun"));
		cls_ = G->ITEM_NAME_SHELLS_;
		qc::VR_AT37_Hold(p, 1.0f, 0.0f, 0.0f, 0.0f);
		G->at37_exp_rv = 0.0359999985f;
	}
	// if(at37_row == 5) { at37_name = "shell box, a revolver only"; cls = ITEM_NAME_SHELLS; VR_AT37_Hold(p, 0, 1, 0, 0); at37_exp_rv = 0.036; }
	if (G->at37_row == 5.0f)
	{
		G->at37_name = game::Str (QSTR(74901, "shell box, a revolver only"));
		cls_ = G->ITEM_NAME_SHELLS_;
		qc::VR_AT37_Hold(p, 0.0f, 1.0f, 0.0f, 0.0f);
		G->at37_exp_rv = 0.0359999985f;
	}
	// if(at37_row == 6) { at37_name = "nail box, drops disabled"; mode = QVR_AMMOBOXDROPS_DISABLE; VR_AT37_Hold(p, 1, 1, 0, 0); }
	if (G->at37_row == 6.0f)
	{
		G->at37_name = game::Str (QSTR(74902, "nail box, drops disabled"));
		mode = G->VR_ATT_DAGGER_;
		qc::VR_AT37_Hold(p, 1.0f, 1.0f, 0.0f, 0.0f);
	}
	// if(at37_row == 7) { at37_name = "shell box, always, nothing held"; cls = ITEM_NAME_SHELLS; mode = QVR_AMMOBOXDROPS_ALWAYS; VR_AT37_Hold(p, 0, 0, 0, 0); at37_exp
	if (G->at37_row == 7.0f)
	{
		G->at37_name = game::Str (QSTR(74903, "shell box, always, nothing held"));
		cls_ = G->ITEM_NAME_SHELLS_;
		mode = G->TRUE_;
		qc::VR_AT37_Hold(p, 0.0f, 0.0f, 0.0f, 0.0f);
		G->at37_exp_rv = 0.0359999985f;
	}
	// cvar_set("vr_ammobox_drops", ftos(mode));
	QBUILTIN(qb::ftos, mode);
	QBUILTIN(qb::cvar_set, QSTR(51552, "vr_ammobox_drops"), F(OFS_RETURN));
	// at37_done = 0;
	G->at37_done = 0.0f;
	// at37_np = 0;
	G->at37_np = 0.0f;
	// at37_rv = 0;
	G->at37_rv = 0.0f;
	// at37_box.classname = cls;
	Ent (G->at37_box).set (&qfields::classname, game::Str (cls_));
	// }
}

// vr_arena_test.qc:4470
int VR_AT38_Board ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT38_Board, 4);
	float t0;
	int e, text, o;
	// entity e = find(world, classname, "info_arena_banner");
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(72402, "info_arena_banner"));
	// if(!e) { return "(no board)"; }
	if (!e)
	{
		return QSTR(74904, "(no board)");
	}
	// string text = worldtext_hgettext(e.ar_banner_h);
	text = QBUILTINI(qb::worldtext_hgettext, E(e)->ar_banner_h);
	// entity o = find(e, classname, "info_arena_banner");
	o = QBUILTINI(qb::find, e, fld::classname, QSTR(72402, "info_arena_banner"));
	// while(o)
	for (;;)
	{
		frame.loop (1);
		if (!o) break;
		// if(worldtext_hgettext(o.ar_banner_h) != text) { return "(boards differ)"; }
		t0 = QCPP_SNE(QBUILTINI(qb::worldtext_hgettext, E(o)->ar_banner_h), text);
		if (QI(t0))
		{
			return QSTR(74905, "(boards differ)");
		}
		// o = find(o, classname, "info_arena_banner");
		o = QBUILTINI(qb::find, o, fld::classname, QSTR(72402, "info_arena_banner"));
	}
	// }
	// return text;
	return text;
}

// vr_arena_test.qc:4485
int VR_AT38_Text (float xWave, float xBoss, float xShow, float xValue, float xSecs, float xScore)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT38_Text, 9);
	// return sprintf("{arena:%.0f %.0f %.0f %.0f %.0f %.0f %.0f}", xWave, xBoss, xShow, xValue, ar_plan_n, xSecs, xScore);
	return QBUILTINI(qb::sprintf, QSTR(72401, "{arena:%.0f %.0f %.0f %.0f %.0f %.0f %.0f}"), xWave, xBoss, xShow, xValue, G->ar_plan_n, xSecs, xScore);
}

// vr_arena_test.qc:4491
int VR_AT38_Fight (float xBoss, float xWave, float xLeft, float xSecs, float xScore)
{
	const FnFrame frame (fnum::VR_AT38_Fight, 7);
	// return VR_AT38_Text(xWave, xBoss, AR_BANNER_SHOW_FOES, xLeft, xSecs, xScore);
	return qc::VR_AT38_Text(xWave, xBoss, 0.0f, xLeft, xSecs, xScore);
}

// vr_arena_test.qc:4497
float VR_AT38_Read (float xX, float xY, float xW, float xH, float xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT38_Read, 1);
	// return panelboard_read(VR_AT38_Board(), xX, xY, xW, xH, xWhat);
	return QBUILTINF(qb::panelboard_read, QF(qc::VR_AT38_Board()), xX, xY, xW, xH, xWhat);
}

// vr_arena_test.qc:4500
float VR_AT38_Wave ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT38_Wave, 6);
	// float() VR_AT38_Wave  = { return VR_AT38_Read(4, 2, 48, 34, 1); }
	F(OFS_PARM0) = 4.0f;
	F(OFS_PARM1) = 2.0f;
	F(OFS_PARM2) = 48.0f;
	F(OFS_PARM3) = 34.0f;
	F(OFS_PARM4) = 1.0f;
	QCPP_CALL(762575, 5, qct::VR_AT38_Read);
	return F(OFS_RETURN);
}

// vr_arena_test.qc:4501
float VR_AT38_Mid ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT38_Mid, 6);
	// float() VR_AT38_Mid   = { return VR_AT38_Read(58, 2, 72, 37, 1); }
	F(OFS_PARM0) = 58.0f;
	F(OFS_PARM1) = 2.0f;
	F(OFS_PARM2) = 72.0f;
	F(OFS_PARM3) = 37.0f;
	F(OFS_PARM4) = 1.0f;
	QCPP_CALL(762582, 5, qct::VR_AT38_Read);
	return F(OFS_RETURN);
}

// vr_arena_test.qc:4502
float VR_AT38_Time ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT38_Time, 6);
	// float() VR_AT38_Time  = { return VR_AT38_Read(137, 3, 109, 16, 1); }
	F(OFS_PARM0) = 137.0f;
	F(OFS_PARM1) = 3.0f;
	F(OFS_PARM2) = 109.0f;
	F(OFS_PARM3) = 16.0f;
	F(OFS_PARM4) = 1.0f;
	QCPP_CALL(762589, 5, qct::VR_AT38_Read);
	return F(OFS_RETURN);
}

// vr_arena_test.qc:4503
float VR_AT38_Score ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT38_Score, 6);
	// float() VR_AT38_Score = { return VR_AT38_Read(137, 22, 109, 16, 1); }
	F(OFS_PARM0) = 137.0f;
	F(OFS_PARM1) = 22.0f;
	F(OFS_PARM2) = 109.0f;
	F(OFS_PARM3) = 16.0f;
	F(OFS_PARM4) = 1.0f;
	QCPP_CALL(762596, 5, qct::VR_AT38_Read);
	return F(OFS_RETURN);
}

// vr_arena_test.qc:4504
float VR_AT38_Bar ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT38_Bar, 6);
	// float() VR_AT38_Bar   = { return VR_AT38_Read(58, 36, 72, 2, 0); }
	F(OFS_PARM0) = 58.0f;
	F(OFS_PARM1) = 36.0f;
	F(OFS_PARM2) = 72.0f;
	F(OFS_PARM3) = 2.0f;
	F(OFS_PARM4) = 0.0f;
	QCPP_CALL(762603, 5, qct::VR_AT38_Read);
	return F(OFS_RETURN);
}

// vr_arena_test.qc:4508
void VR_AT38_Keep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT38_Keep, 1);
	// vr_at38_hwave = VR_AT38_Wave();
	QCPP_CALL(762605, 0, qct::VR_AT38_Wave);
	G->vr_at38_hwave = F(OFS_RETURN);
	// vr_at38_hmid = VR_AT38_Mid();
	QCPP_CALL(762607, 0, qct::VR_AT38_Mid);
	G->vr_at38_hmid = F(OFS_RETURN);
	// vr_at38_htime = VR_AT38_Time();
	QCPP_CALL(762609, 0, qct::VR_AT38_Time);
	G->vr_at38_htime = F(OFS_RETURN);
	// vr_at38_hscore = VR_AT38_Score();
	QCPP_CALL(762611, 0, qct::VR_AT38_Score);
	G->vr_at38_hscore = F(OFS_RETURN);
	// }
}

// vr_arena_test.qc:4516
void VR_AT38_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT38_Begin, 3);
	float next, t0;
	int oself;
	// vr_test_flags = VR_TEST_LOUD | VR_TEST_QUIET; // (broadcast: the verdict is seen with developer 0, for -QuitOn)
	G->vr_test_flags = 3.0f;
	// VR_AT_Check(isarenamap("vrarena"), "isarenamap takes vrarena");
	qc::VR_AT_Check(QBUILTINF(qb::isarenamap, QSTR(74906, "vrarena")), QSTR(74907, "isarenamap takes vrarena"));
	// VR_AT_Check(!isarenamap("e1m1"), "isarenamap refuses e1m1");
	qc::VR_AT_Check(float(!QBUILTINF(qb::isarenamap, QSTR(56156, "e1m1"))), QSTR(74908, "isarenamap refuses e1m1"));
	// VR_AT_Check(!isarenamap(""), "isarenamap refuses no name");
	qc::VR_AT_Check(float(!QBUILTINF(qb::isarenamap, QSTR(53425, ""))), QSTR(74909, "isarenamap refuses no name"));
	// if(mapname == "e1m1")
	if (QCPP_SEQ(G->mapname, QSTR(56156, "e1m1")))
	{
		// VR_AT_Check(!ar_mgr, "no arena runs in e1m1");
		qc::VR_AT_Check(float(QCPP_ENOT(G->ar_mgr)), QSTR(74910, "no arena runs in e1m1"));
		// VR_AT_Check(!VR_ARENA_On(), "VR_ARENA_On refuses e1m1");
		qc::VR_AT_Check(float(!qc::VR_ARENA_On()), QSTR(74911, "VR_ARENA_On refuses e1m1"));
		// entity oself = self;
		oself = G->self.ofs ();
		// self = spawn();
		G->self = Ent (QBUILTINI(qb::spawn));
		// self.classname = "info_arena_banner";
		game::self ().set (&qfields::classname, game::Str (QSTR(72402, "info_arena_banner")));
		// info_arena_banner();
		qc::info_arena_banner();
		// self = oself;
		G->self = Ent (oself);
		// VR_AT_Check(ar_banner_n == 0, sprintf("a banner placed off the arena is no board (%g)", ar_banner_n));
		t0 = G->ar_banner_n == 0.0f;
		QBUILTIN(qb::sprintf, QSTR(74912, "a banner placed off the arena is no board (%g)"), G->ar_banner_n);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT_Check(!find(world, classname, "info_arena_banner"), "and it is gone");
		qc::VR_AT_Check(float(QCPP_ENOT(QBUILTINI(qb::find, G->world, fld::classname, QSTR(72402, "info_arena_banner")))), QSTR(74913, "and it is gone"));
		// float next = worldtext_hmake();
		next = QBUILTINF(qb::worldtext_hmake);
		// VR_AT_Check(next == 0, sprintf("the map's list of texts is empty: nothing to draw (next handle %g)", next));
		t0 = next == 0.0f;
		QBUILTIN(qb::sprintf, QSTR(74914, "the map's list of texts is empty: nothing to draw (next hand..."), next);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT_End();
		qc::VR_AT_End();
		// return;
		return;
	}
	// if(!ar_mgr) { VR_AT_Check(FALSE, "test 38 needs an arena map"); VR_AT_End(); return; }
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check(G->cVR_OffHand, QSTR(74915, "test 38 needs an arena map"));
		qc::VR_AT_End();
		return;
	}
	// VR_AT_Check(isarenamap(mapname), sprintf("%s is an arena map", mapname));
	QBUILTIN(qb::isarenamap, G->mapname);
	t0 = F(OFS_RETURN);
	QBUILTIN(qb::sprintf, QSTR(74916, "%s is an arena map"), G->mapname);
	qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	// VR_AT_Check(VR_ARENA_On(), "VR_ARENA_On takes it");
	qc::VR_AT_Check(qc::VR_ARENA_On(), QSTR(74917, "VR_ARENA_On takes it"));
	// VR_AT_Check(ar_banner_n >= 1, sprintf("the map places banners (%g)", ar_banner_n));
	t0 = G->ar_banner_n >= 1.0f;
	QBUILTIN(qb::sprintf, QSTR(74918, "the map places banners (%g)"), G->ar_banner_n);
	qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	// cvar_set("vr_arena_alive_max", "8");
	QBUILTIN(qb::cvar_set, QSTR(51558, "vr_arena_alive_max"), QSTR(56223, "8"));
	// cvar_set("vr_arena_burst", "8");
	QBUILTIN(qb::cvar_set, QSTR(51563, "vr_arena_burst"), QSTR(56223, "8"));
	// vr_at38_state = 0;
	G->vr_at38_state = 0.0f;
	// vr_at38_at = time;
	G->vr_at38_at = G->time;
	// vr_at_until = time + 120;
	G->vr_at_until = G->time + 120.0f;
	// }
}

// vr_arena_test.qc:4551
void VR_AT38_Frame ()
{
	QCPP_ENTERF(21529, 2);
	float t1 = F(77503); // (read before written on a path: the VM's slot)
	float next, ternary, t0;
	int want;
	// if(vr_at38_state != 5 && (ar_bn_on == 0 || VR_AT38_Read(0, 0, 1, 1, 0) < 0)) { return; }
	t0 = G->vr_at38_state != 5.0f;
	if (QI(t0))
	{
		t1 = G->ar_bn_on == 0.0f || qc::VR_AT38_Read(0.0f, 0.0f, 1.0f, 1.0f, 0.0f) < 0.0f;
	}
	if (t0 && t1)
	{
		QCPP_LEAVE(); return;
	}
	// if(vr_at38_state == 0) // (the board before the run: the wave's still to come, the clock not started)
	if (G->vr_at38_state == 0.0f)
	{
		// if(!VR_ARENA_Between()) { return; }
		t0 = qc::VR_ARENA_Between();
		if (!QI(t0))
		{
			QCPP_LEAVE(); return;
		}
		// float next = VR_ARENA_BannerValue(AR_BANNER_SHOW_NEXT);
		next = qc::VR_ARENA_BannerValue(1.0f);
		// want = VR_AT38_Text(0, 0, AR_BANNER_SHOW_NEXT, next, 0, ar_score);
		want = qc::VR_AT38_Text(0.0f, 0.0f, 1.0f, next, 0.0f, G->ar_score);
		// VR_AT_Check(VR_AT38_Board() == want, sprintf("before the run: [%s], wanted [%s]", VR_AT38_Board(), want));
		t0 = QCPP_SEQ(qc::VR_AT38_Board(), want);
		I(OFS_RETURN) = qc::VR_AT38_Board();
		QBUILTIN(qb::sprintf, QSTR(74919, "before the run: [%s], wanted [%s]"), F(OFS_RETURN), want);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT_Check(next >= 1, sprintf("the next wave's seconds (%g)", next));
		t0 = next >= 1.0f;
		QBUILTIN(qb::sprintf, QSTR(74920, "the next wave's seconds (%g)"), next);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT_Check(VR_AT38_Read(0, 0, 250, 1, 0) > 0.95, sprintf("pixels: the frame is lit (%g)", VR_AT38_Read(0, 0, 250, 1, 0)));
		t0 = qc::VR_AT38_Read(0.0f, 0.0f, 250.0f, 1.0f, 0.0f) > 0.949999988f;
		F(OFS_RETURN) = qc::VR_AT38_Read(0.0f, 0.0f, 250.0f, 1.0f, 0.0f);
		QBUILTIN(qb::sprintf, QSTR(74921, "pixels: the frame is lit (%g)"), F(OFS_RETURN));
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT_Check(VR_AT38_Read(4, 11, 48, 24, 0) > 0.01, sprintf("pixels: the wave's tile has its dashes (%g)", VR_AT38_Read(4, 11, 48, 24, 0)));
		t0 = qc::VR_AT38_Read(4.0f, 11.0f, 48.0f, 24.0f, 0.0f) > 0.00999999978f;
		F(OFS_RETURN) = qc::VR_AT38_Read(4.0f, 11.0f, 48.0f, 24.0f, 0.0f);
		QBUILTIN(qb::sprintf, QSTR(74922, "pixels: the wave's tile has its dashes (%g)"), F(OFS_RETURN));
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT_Check(VR_AT38_Read(58, 11, 72, 24, 0) > 0.05, sprintf("pixels: the middle has its seconds (%g)", VR_AT38_Read(58, 11, 72, 24, 0)));
		t0 = qc::VR_AT38_Read(58.0f, 11.0f, 72.0f, 24.0f, 0.0f) > 0.0500000007f;
		F(OFS_RETURN) = qc::VR_AT38_Read(58.0f, 11.0f, 72.0f, 24.0f, 0.0f);
		QBUILTIN(qb::sprintf, QSTR(74923, "pixels: the middle has its seconds (%g)"), F(OFS_RETURN));
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT_Check(VR_AT38_Read(56, 3, 2, 34, 0) == 0, sprintf("pixels: nothing runs over between the tiles (%g)", VR_AT38_Read(56, 3, 2, 34, 0)));
		t0 = qc::VR_AT38_Read(56.0f, 3.0f, 2.0f, 34.0f, 0.0f) == 0.0f;
		F(OFS_RETURN) = qc::VR_AT38_Read(56.0f, 3.0f, 2.0f, 34.0f, 0.0f);
		QBUILTIN(qb::sprintf, QSTR(74924, "pixels: nothing runs over between the tiles (%g)"), F(OFS_RETURN));
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT_Check(VR_AT38_Bar() == 0, sprintf("pixels: no foes' bar between waves (%g)", VR_AT38_Bar()));
		t0 = qc::VR_AT38_Bar() == 0.0f;
		F(OFS_RETURN) = qc::VR_AT38_Bar();
		QBUILTIN(qb::sprintf, QSTR(74925, "pixels: no foes' bar between waves (%g)"), F(OFS_RETURN));
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT38_Keep();
		qc::VR_AT38_Keep();
		// vr_at38_left = next;
		G->vr_at38_left = next;
		// vr_at38_state = 1;
		G->vr_at38_state = 1.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_at38_state == 1) // (the countdown falls)
	if (G->vr_at38_state == 1.0f)
	{
		// if(VR_ARENA_BannerValue(AR_BANNER_SHOW_NEXT) >= vr_at38_left) { return; }
		F(OFS_RETURN) = qc::VR_ARENA_BannerValue(1.0f);
		if (F(OFS_RETURN) >= G->vr_at38_left)
		{
			QCPP_LEAVE(); return;
		}
		// want = VR_AT38_Text(0, 0, AR_BANNER_SHOW_NEXT, vr_at38_left - 1, 0, ar_score);
		want = qc::VR_AT38_Text(0.0f, 0.0f, 1.0f, G->vr_at38_left - 1.0f, 0.0f, G->ar_score);
		// VR_AT_Check(VR_AT38_Board() == want, sprintf("the countdown falls: [%s]", VR_AT38_Board()));
		t0 = QCPP_SEQ(qc::VR_AT38_Board(), want);
		I(OFS_RETURN) = qc::VR_AT38_Board();
		QBUILTIN(qb::sprintf, QSTR(74926, "the countdown falls: [%s]"), F(OFS_RETURN));
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT_Check(VR_AT38_Mid() != vr_at38_hmid, "pixels: the middle changes with the seconds");
		F(OFS_RETURN) = qc::VR_AT38_Mid();
		qc::VR_AT_Check(float(F(OFS_RETURN) != G->vr_at38_hmid), QSTR(74927, "pixels: the middle changes with the seconds"));
		// VR_AT_Check(VR_AT38_Wave() == vr_at38_hwave, "pixels: the wave's tile doesn't");
		F(OFS_RETURN) = qc::VR_AT38_Wave();
		qc::VR_AT_Check(float(F(OFS_RETURN) == G->vr_at38_hwave), QSTR(74928, "pixels: the wave's tile doesn't"));
		// VR_AT_Check(VR_AT38_Score() == vr_at38_hscore, "pixels: nor the score's");
		F(OFS_RETURN) = qc::VR_AT38_Score();
		qc::VR_AT_Check(float(F(OFS_RETURN) == G->vr_at38_hscore), QSTR(74929, "pixels: nor the score's"));
		// ark_open = 1;
		G->ark_open = 1.0f;
		// ark_open_at = time;
		G->ark_open_at = G->time;
		// VR_ARK_Hold();
		qc::VR_ARK_Hold();
		// vr_at38_state = 8;
		G->vr_at38_state = 8.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_at38_state == 8) // (CHOOSE A PERK, and back)
	if (G->vr_at38_state == 8.0f)
	{
		// if(VR_AT38_Mid() == vr_at38_hmid) { return; } // (its seconds: until the middle has moved on from them)
		F(OFS_RETURN) = qc::VR_AT38_Mid();
		if (F(OFS_RETURN) == G->vr_at38_hmid)
		{
			QCPP_LEAVE(); return;
		}
		// VR_AT_Check(VR_ARENA_BannerShow() == AR_BANNER_SHOW_PERK, "the cards up: the board says so");
		qc::VR_AT_Check(float(qc::VR_ARENA_BannerShow() == 2.0f), QSTR(74930, "the cards up: the board says so"));
		// VR_AT_Check(VR_AT38_Board() == VR_AT38_Text(0, 0, AR_BANNER_SHOW_PERK, 0, 0, ar_score), sprintf("perk: [%s]", VR_AT38_Board()));
		I(OFS_RETURN) = qc::VR_AT38_Board();
		t0 = F(OFS_RETURN);
		t0 = QCPP_SEQ(QI(t0), qc::VR_AT38_Text(0.0f, 0.0f, 2.0f, 0.0f, 0.0f, G->ar_score));
		I(OFS_RETURN) = qc::VR_AT38_Board();
		QBUILTIN(qb::sprintf, QSTR(74931, "perk: [%s]"), F(OFS_RETURN));
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT_Check(VR_AT38_Read(58, 11, 72, 24, 0) > 0.05, sprintf("pixels: the middle has its word (%g)", VR_AT38_Read(58, 11, 72, 24, 0)));
		t0 = qc::VR_AT38_Read(58.0f, 11.0f, 72.0f, 24.0f, 0.0f) > 0.0500000007f;
		F(OFS_RETURN) = qc::VR_AT38_Read(58.0f, 11.0f, 72.0f, 24.0f, 0.0f);
		QBUILTIN(qb::sprintf, QSTR(74932, "pixels: the middle has its word (%g)"), F(OFS_RETURN));
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_ARK_CloseOffer();
		qc::VR_ARK_CloseOffer();
		// VR_ARENA_FastForward(6); // (a plain wave, with a few foes)
		qc::VR_ARENA_FastForward(6.0f);
		// vr_at38_wave = 6;
		G->vr_at38_wave = 6.0f;
		// vr_at38_state = 2;
		G->vr_at38_state = 2.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(ar_wave != vr_at38_wave || VR_ARENA_Between()) { return; }
	t0 = G->ar_wave != G->vr_at38_wave;
	if (!QI(t0))
	{
		F(OFS_RETURN) = qc::VR_ARENA_Between();
	}
	if (t0 || F(OFS_RETURN))
	{
		QCPP_LEAVE(); return;
	}
	// if(vr_at38_state == 2) // (the wave is on: it is all up there, the clock started with it)
	if (G->vr_at38_state == 2.0f)
	{
		// if(VR_ARENA_CountAlive() < 1) { return; }
		t0 = qc::VR_ARENA_CountAlive() < 1.0f;
		if (QI(t0))
		{
			QCPP_LEAVE(); return;
		}
		// VR_AT_Check(ar_foes_left == ar_plan_n, sprintf("all its foes are left (%g of %g)", ar_foes_left, ar_plan_n));
		t0 = G->ar_foes_left == G->ar_plan_n;
		QBUILTIN(qb::sprintf, QSTR(74933, "all its foes are left (%g of %g)"), G->ar_foes_left, G->ar_plan_n);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// want = VR_AT38_Fight(0, ar_wave, ar_plan_n, VR_ARENA_BannerSeconds(), ar_score);
		F(OFS_RETURN) = qc::VR_ARENA_BannerSeconds();
		want = qc::VR_AT38_Fight(0.0f, G->ar_wave, G->ar_plan_n, F(OFS_RETURN), G->ar_score);
		// VR_AT_Check(VR_AT38_Board() == want, sprintf("wave on: [%s], wanted [%s]", VR_AT38_Board(), want));
		t0 = QCPP_SEQ(qc::VR_AT38_Board(), want);
		I(OFS_RETURN) = qc::VR_AT38_Board();
		QBUILTIN(qb::sprintf, QSTR(74934, "wave on: [%s], wanted [%s]"), F(OFS_RETURN), want);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT_Check(VR_AT38_Wave() != vr_at38_hwave, "pixels: the wave's tile has its number");
		F(OFS_RETURN) = qc::VR_AT38_Wave();
		qc::VR_AT_Check(float(F(OFS_RETURN) != G->vr_at38_hwave), QSTR(74935, "pixels: the wave's tile has its number"));
		// vr_at38_bar = VR_AT38_Bar();
		G->vr_at38_bar = qc::VR_AT38_Bar();
		// VR_AT_Check(vr_at38_bar > 0.95, sprintf("pixels: the foes' bar is full (%g)", vr_at38_bar));
		t0 = G->vr_at38_bar > 0.949999988f;
		QBUILTIN(qb::sprintf, QSTR(74936, "pixels: the foes' bar is full (%g)"), G->vr_at38_bar);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT38_Keep();
		qc::VR_AT38_Keep();
		// vr_at38_left = ar_plan_n;
		G->vr_at38_left = G->ar_plan_n;
		// vr_at38_score = ar_score;
		G->vr_at38_score = G->ar_score;
		// vr_at38_secs = VR_ARENA_BannerSeconds();
		G->vr_at38_secs = qc::VR_ARENA_BannerSeconds();
		// VR_AT_KillOne(ar_wave);
		qc::VR_AT_KillOne(G->ar_wave);
		// vr_at38_at = time;
		G->vr_at38_at = G->time;
		// vr_at38_state = 3;
		G->vr_at38_state = 3.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_at38_state == 3) // (a foe down: within the director's beat, the board says so)
	if (G->vr_at38_state == 3.0f)
	{
		// if(time < vr_at38_at + 0.2) { return; } // (a fall wakes the director within 0.05 s)
		if (G->time < (G->vr_at38_at + 0.200000003f))
		{
			QCPP_LEAVE(); return;
		}
		// VR_AT_Check(ar_foes_left == vr_at38_left - 1, sprintf("foes left falls (%g from %g)", ar_foes_left, vr_at38_left));
		t0 = G->ar_foes_left == (G->vr_at38_left - 1.0f);
		QBUILTIN(qb::sprintf, QSTR(74937, "foes left falls (%g from %g)"), G->ar_foes_left, G->vr_at38_left);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT_Check(ar_score > vr_at38_score, sprintf("the score rises (%g from %g)", ar_score, vr_at38_score));
		t0 = G->ar_score > G->vr_at38_score;
		QBUILTIN(qb::sprintf, QSTR(74938, "the score rises (%g from %g)"), G->ar_score, G->vr_at38_score);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// want = VR_AT38_Fight(0, ar_wave, vr_at38_left - 1, VR_ARENA_BannerSeconds(), ar_score);
		t0 = G->vr_at38_left - 1.0f;
		F(OFS_RETURN) = qc::VR_ARENA_BannerSeconds();
		want = qc::VR_AT38_Fight(0.0f, G->ar_wave, t0, F(OFS_RETURN), G->ar_score);
		// VR_AT_Check(VR_AT38_Board() == want, sprintf("a foe down: [%s], wanted [%s]", VR_AT38_Board(), want));
		t0 = QCPP_SEQ(qc::VR_AT38_Board(), want);
		I(OFS_RETURN) = qc::VR_AT38_Board();
		QBUILTIN(qb::sprintf, QSTR(74939, "a foe down: [%s], wanted [%s]"), F(OFS_RETURN), want);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT_Check(VR_AT38_Mid() != vr_at38_hmid, "pixels: the foes' number changes");
		F(OFS_RETURN) = qc::VR_AT38_Mid();
		qc::VR_AT_Check(float(F(OFS_RETURN) != G->vr_at38_hmid), QSTR(74940, "pixels: the foes' number changes"));
		// VR_AT_Check(VR_AT38_Score() != vr_at38_hscore, "pixels: the score's does");
		F(OFS_RETURN) = qc::VR_AT38_Score();
		qc::VR_AT_Check(float(F(OFS_RETURN) != G->vr_at38_hscore), QSTR(74941, "pixels: the score's does"));
		// VR_AT_Check(VR_AT38_Wave() == vr_at38_hwave, "pixels: the wave's tile doesn't");
		F(OFS_RETURN) = qc::VR_AT38_Wave();
		qc::VR_AT_Check(float(F(OFS_RETURN) == G->vr_at38_hwave), QSTR(74928, "pixels: the wave's tile doesn't"));
		// VR_AT_Check(VR_AT38_Bar() < vr_at38_bar && VR_AT38_Bar() > 0, sprintf("pixels: the bar falls (%g from %g)", VR_AT38_Bar(), vr_at38_bar));
		F(OFS_RETURN) = qc::VR_AT38_Bar();
		t0 = F(OFS_RETURN) < G->vr_at38_bar;
		if (QI(t0))
		{
			t1 = qc::VR_AT38_Bar() > 0.0f;
		}
		t0 = t0 && t1;
		F(OFS_RETURN) = qc::VR_AT38_Bar();
		QBUILTIN(qb::sprintf, QSTR(74942, "pixels: the bar falls (%g from %g)"), F(OFS_RETURN), G->vr_at38_bar);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT38_Keep();
		qc::VR_AT38_Keep();
		// vr_at38_at = time;
		G->vr_at38_at = G->time;
		// vr_at38_state = 4;
		G->vr_at38_state = 4.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_at38_state == 4) // (the time runs on, two whole seconds)
	if (G->vr_at38_state == 4.0f)
	{
		// if(VR_ARENA_BannerSeconds() < vr_at38_secs + 2) { return; }
		F(OFS_RETURN) = qc::VR_ARENA_BannerSeconds();
		if (F(OFS_RETURN) < (G->vr_at38_secs + 2.0f))
		{
			QCPP_LEAVE(); return;
		}
		// want = VR_AT38_Fight(0, ar_wave, ar_foes_left, VR_ARENA_BannerSeconds(), ar_score);
		F(OFS_RETURN) = qc::VR_ARENA_BannerSeconds();
		want = qc::VR_AT38_Fight(0.0f, G->ar_wave, G->ar_foes_left, F(OFS_RETURN), G->ar_score);
		// VR_AT_Check(VR_AT38_Board() == want, sprintf("time runs: [%s], wanted [%s]", VR_AT38_Board(), want));
		t0 = QCPP_SEQ(qc::VR_AT38_Board(), want);
		I(OFS_RETURN) = qc::VR_AT38_Board();
		QBUILTIN(qb::sprintf, QSTR(74943, "time runs: [%s], wanted [%s]"), F(OFS_RETURN), want);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT_Check(VR_AT38_Time() != vr_at38_htime, "pixels: the time's row changes");
		F(OFS_RETURN) = qc::VR_AT38_Time();
		qc::VR_AT_Check(float(F(OFS_RETURN) != G->vr_at38_htime), QSTR(74944, "pixels: the time's row changes"));
		// VR_AT_Check(VR_AT38_Wave() == vr_at38_hwave, "pixels: the wave's tile doesn't");
		F(OFS_RETURN) = qc::VR_AT38_Wave();
		qc::VR_AT_Check(float(F(OFS_RETURN) == G->vr_at38_hwave), QSTR(74928, "pixels: the wave's tile doesn't"));
		// VR_AT_Check(VR_AT38_Score() == vr_at38_hscore, "pixels: nor the score's");
		F(OFS_RETURN) = qc::VR_AT38_Score();
		qc::VR_AT_Check(float(F(OFS_RETURN) == G->vr_at38_hscore), QSTR(74929, "pixels: nor the score's"));
		// cvar_set("vr_arena_banners", "0");
		QBUILTIN(qb::cvar_set, QSTR(51560, "vr_arena_banners"), QSTR(53525, "0"));
		// vr_at38_state = 5;
		G->vr_at38_state = 5.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_at38_state == 5) // (off: the boards are empty, and the image is let go; on: back at once)
	if (G->vr_at38_state == 5.0f)
	{
		// if(ar_bn_on != 1 || panelboard_read("", 0, 0, 0, 0, 2) != 0) { return; }
		t0 = G->ar_bn_on != 1.0f;
		if (!QI(t0))
		{
			t1 = QBUILTINF(qb::panelboard_read, QSTR(53425, ""), 0.0f, 0.0f, 0.0f, 0.0f, 2.0f) != 0.0f;
		}
		if (t0 || t1)
		{
			QCPP_LEAVE(); return;
		}
		// VR_AT_Check(VR_AT38_Board() == "", sprintf("off: the boards are empty: [%s]", VR_AT38_Board()));
		t0 = QCPP_SEQ(qc::VR_AT38_Board(), QSTR(53425, ""));
		I(OFS_RETURN) = qc::VR_AT38_Board();
		QBUILTIN(qb::sprintf, QSTR(74945, "off: the boards are empty: [%s]"), F(OFS_RETURN));
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT_Check(panelboard_read("", 0, 0, 0, 0, 2) == 0, "off: no image kept");
		qc::VR_AT_Check(float(QBUILTINF(qb::panelboard_read, QSTR(53425, ""), 0.0f, 0.0f, 0.0f, 0.0f, 2.0f) == 0.0f), QSTR(74946, "off: no image kept"));
		// cvar_set("vr_arena_banners", "1");
		QBUILTIN(qb::cvar_set, QSTR(51560, "vr_arena_banners"), QSTR(54853, "1"));
		// vr_at38_state = 6;
		G->vr_at38_state = 6.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_at38_state == 6)
	if (G->vr_at38_state == 6.0f)
	{
		// want = VR_AT38_Fight(0, ar_wave, ar_foes_left, VR_ARENA_BannerSeconds(), ar_score);
		F(OFS_RETURN) = qc::VR_ARENA_BannerSeconds();
		want = qc::VR_AT38_Fight(0.0f, G->ar_wave, G->ar_foes_left, F(OFS_RETURN), G->ar_score);
		// VR_AT_Check(VR_AT38_Board() == want, sprintf("on again: [%s], wanted [%s]", VR_AT38_Board(), want));
		t0 = QCPP_SEQ(qc::VR_AT38_Board(), want);
		I(OFS_RETURN) = qc::VR_AT38_Board();
		QBUILTIN(qb::sprintf, QSTR(74947, "on again: [%s], wanted [%s]"), F(OFS_RETURN), want);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT_Check(VR_AT38_Read(4, 11, 48, 24, 0) > 0.05, "pixels: drawn again");
		qc::VR_AT_Check(float(qc::VR_AT38_Read(4.0f, 11.0f, 48.0f, 24.0f, 0.0f) > 0.0500000007f), QSTR(74948, "pixels: drawn again"));
		// VR_AT38_Keep();
		qc::VR_AT38_Keep();
		// vr_at38_wave = ar_wave + 1;
		G->vr_at38_wave = G->ar_wave + 1.0f;
		// VR_ARENA_FastForward(vr_at38_wave); // (the wave changes)
		qc::VR_ARENA_FastForward(G->vr_at38_wave);
		// vr_at38_state = 7;
		G->vr_at38_state = 7.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_at38_state == 7)
	if (G->vr_at38_state == 7.0f)
	{
		// if(time < ar_wave_at + 0.1) { return; }
		if (G->time < (G->ar_wave_at + 0.100000001f))
		{
			QCPP_LEAVE(); return;
		}
		// want = VR_AT38_Fight(VR_ARENA_IsBossWave(ar_wave) ? 1 : 0, vr_at38_wave, ar_plan_n, VR_ARENA_BannerSeconds(), ar_score);
		t0 = qc::VR_ARENA_IsBossWave(G->ar_wave) != 0.0f;
		if (QI(t0))
		{
			ternary = 1.0f;
		}
		else
		{
			ternary = 0.0f;
		}
		F(OFS_RETURN) = qc::VR_ARENA_BannerSeconds();
		want = qc::VR_AT38_Fight(ternary, G->vr_at38_wave, G->ar_plan_n, F(OFS_RETURN), G->ar_score);
		// VR_AT_Check(VR_AT38_Board() == want, sprintf("the wave changes: [%s], wanted [%s]", VR_AT38_Board(), want));
		t0 = QCPP_SEQ(qc::VR_AT38_Board(), want);
		I(OFS_RETURN) = qc::VR_AT38_Board();
		QBUILTIN(qb::sprintf, QSTR(74949, "the wave changes: [%s], wanted [%s]"), F(OFS_RETURN), want);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT_Check(VR_AT38_Wave() != vr_at38_hwave, "pixels: the wave's tile changes");
		F(OFS_RETURN) = qc::VR_AT38_Wave();
		qc::VR_AT_Check(float(F(OFS_RETURN) != G->vr_at38_hwave), QSTR(74950, "pixels: the wave's tile changes"));
		// VR_AT38_Keep();
		qc::VR_AT38_Keep();
		// ar_down = 1; // (the run's end, the board's part: the flag it reads)
		G->ar_down = 1.0f;
		// vr_at38_state = 9;
		G->vr_at38_state = 9.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_at38_state == 9) // (YOU FELL: over the wave's and the foes' tiles, in the warning's red)
	if (G->vr_at38_state == 9.0f)
	{
		// if(VR_ARENA_BannerShow() != AR_BANNER_SHOW_FELL || VR_AT38_Mid() == vr_at38_hmid) { return; }
		t0 = qc::VR_ARENA_BannerShow() != 3.0f;
		if (!QI(t0))
		{
			F(OFS_RETURN) = qc::VR_AT38_Mid();
			t1 = F(OFS_RETURN) == G->vr_at38_hmid;
		}
		if (t0 || t1)
		{
			QCPP_LEAVE(); return;
		}
		// VR_AT_Check(VR_AT38_Read(4, 11, 126, 24, 3) > 0.15, sprintf("pixels: YOU FELL is red (%g)", VR_AT38_Read(4, 11, 126, 24, 3)));
		t0 = qc::VR_AT38_Read(4.0f, 11.0f, 126.0f, 24.0f, 3.0f) > 0.150000006f;
		F(OFS_RETURN) = qc::VR_AT38_Read(4.0f, 11.0f, 126.0f, 24.0f, 3.0f);
		QBUILTIN(qb::sprintf, QSTR(74951, "pixels: YOU FELL is red (%g)"), F(OFS_RETURN));
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT_Check(VR_AT38_Read(0, 0, 250, 1, 3) > 0.15, sprintf("pixels: and the frame (%g)", VR_AT38_Read(0, 0, 250, 1, 3)));
		t0 = qc::VR_AT38_Read(0.0f, 0.0f, 250.0f, 1.0f, 3.0f) > 0.150000006f;
		F(OFS_RETURN) = qc::VR_AT38_Read(0.0f, 0.0f, 250.0f, 1.0f, 3.0f);
		QBUILTIN(qb::sprintf, QSTR(74952, "pixels: and the frame (%g)"), F(OFS_RETURN));
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT_Check(ar_run_end > 0, "the clock stopped");
		qc::VR_AT_Check(float(G->ar_run_end > 0.0f), QSTR(74953, "the clock stopped"));
		// VR_AT38_Keep();
		qc::VR_AT38_Keep();
		// ar_down = 0;
		G->ar_down = 0.0f;
		// ar_preset_over = 1;
		G->ar_preset_over = 1.0f;
		// vr_at38_state = 10;
		G->vr_at38_state = 10.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_at38_state == 10) // (CLEARED)
	if (G->vr_at38_state == 10.0f)
	{
		// if(VR_ARENA_BannerShow() != AR_BANNER_SHOW_CLEAR || VR_AT38_Mid() == vr_at38_hmid) { return; }
		t0 = qc::VR_ARENA_BannerShow() != 4.0f;
		if (!QI(t0))
		{
			F(OFS_RETURN) = qc::VR_AT38_Mid();
			t1 = F(OFS_RETURN) == G->vr_at38_hmid;
		}
		if (t0 || t1)
		{
			QCPP_LEAVE(); return;
		}
		// VR_AT_Check(VR_AT38_Read(4, 11, 126, 24, 0) > 0.05, sprintf("pixels: CLEARED is up (%g)", VR_AT38_Read(4, 11, 126, 24, 0)));
		t0 = qc::VR_AT38_Read(4.0f, 11.0f, 126.0f, 24.0f, 0.0f) > 0.0500000007f;
		F(OFS_RETURN) = qc::VR_AT38_Read(4.0f, 11.0f, 126.0f, 24.0f, 0.0f);
		QBUILTIN(qb::sprintf, QSTR(74954, "pixels: CLEARED is up (%g)"), F(OFS_RETURN));
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT_Check(VR_AT38_Read(4, 11, 126, 24, 3) < 0.15, sprintf("pixels: and not red (%g)", VR_AT38_Read(4, 11, 126, 24, 3)));
		t0 = qc::VR_AT38_Read(4.0f, 11.0f, 126.0f, 24.0f, 3.0f) < 0.150000006f;
		F(OFS_RETURN) = qc::VR_AT38_Read(4.0f, 11.0f, 126.0f, 24.0f, 3.0f);
		QBUILTIN(qb::sprintf, QSTR(74955, "pixels: and not red (%g)"), F(OFS_RETURN));
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// ar_preset_over = 0;
		G->ar_preset_over = 0.0f;
		// VR_AT_End();
		qc::VR_AT_End();
	}
	// }
	QCPP_LEAVE(); return;
}

// vr_arena_test.qc:4702
void VR_AT37_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT37_Begin, 1);
	float t0, t1;
	int p;
	// entity p = VR_PlayerAlive();
	p = qc::VR_PlayerAlive();
	// if(!p) { VR_AT_Check(FALSE, "test 37 needs a player"); VR_AT_End(); return; }
	if (!p)
	{
		qc::VR_AT_Check(G->cVR_OffHand, QSTR(74956, "test 37 needs a player"));
		qc::VR_AT_End();
		return;
	}
	// if(VR_ARK_Running()) { VR_AT_Check(FALSE, "test 37 runs off the arena (map e1m1)"); VR_AT_End(); return; }
	t0 = qc::VR_ARK_Running() != 0.0f;
	if (QI(t0))
	{
		qc::VR_AT_Check(G->cVR_OffHand, QSTR(74957, "test 37 runs off the arena (map e1m1)"));
		qc::VR_AT_End();
		return;
	}
	// vr_test_flags = VR_TEST_LOUD | VR_TEST_QUIET; // (broadcast: the verdict is seen with developer 0, for -QuitOn)
	G->vr_test_flags = 3.0f;
	// at37_save_mode = cvar_hget(cvarh_vr_ammobox_drops);
	G->at37_save_mode = qbi::cvar_hget(G->cvarh_vr_ammobox_drops);
	// VR_AT_Check(cvar_hget(cvarh_vr_ammobox_drops_chance_mult) == 1, "the ammo box chance multiplier is at its default 1 (a tunable)");
	qc::VR_AT_Check(float(qbi::cvar_hget(G->cvarh_vr_ammobox_drops_chance_mult) == 1.0f), QSTR(74958, "the ammo box chance multiplier is at its default 1 (a tunabl..."));
	// at37_had = VR_WeaponUtil_EntHasWeapon(p, WID_SUPER_SHOTGUN) + 2 * VR_WeaponUtil_EntHasWeapon(p, WID_REVOLVER) +
	F(OFS_RETURN) = qc::VR_WeaponUtil_EntHasWeapon(p, 5.0f);
	t0 = F(OFS_RETURN);
	t1 = 2.0f * qc::VR_WeaponUtil_EntHasWeapon(p, 31.0f);
	t0 = t0 + t1;
	// 4 * VR_WeaponUtil_EntHasWeapon(p, WID_NAILGUN) + 8 * VR_WeaponUtil_EntHasWeapon(p, WID_SUPER_NAILGUN);
	t1 = 4.0f * qc::VR_WeaponUtil_EntHasWeapon(p, 6.0f);
	t0 = t0 + t1;
	t1 = 8.0f * qc::VR_WeaponUtil_EntHasWeapon(p, 7.0f);
	G->at37_had = t0 + t1;
	// at37_box = spawn();
	G->at37_box = Ent (QBUILTINI(qb::spawn));
	// setorigin(at37_box, p.origin + '0 0 4096');
	QBUILTIN(qb::setorigin, G->at37_box, E(p)->origin + glm::vec3(0.0f, 0.0f, 4096.0f));
	// at37_row = 0;
	G->at37_row = 0.0f;
	// vr_at_until = time + 120;
	G->vr_at_until = G->time + 120.0f;
	// VR_AT37_Row(p);
	qc::VR_AT37_Row(p);
	// }
}

// vr_arena_test.qc:4719
void VR_AT37_Finish ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT37_Finish, 1);
	int p;
	// entity p = VR_PlayerAlive();
	p = qc::VR_PlayerAlive();
	// if(p)
	if (p)
	{
		// VR_AT37_Hold(p, at37_had & 1, (at37_had & 2) != 0, (at37_had & 4) != 0, (at37_had & 8) != 0);
		qc::VR_AT37_Hold(p, (float)((int)G->at37_had & (int)1.0f), float((float)((int)G->at37_had & (int)2.0f) != 0.0f), float((float)((int)G->at37_had & (int)4.0f) != 0.0f), float((float)((int)G->at37_had & (int)8.0f) != 0.0f));
	}
	// remove(at37_box);
	QBUILTIN(qb::remove, G->at37_box);
	// cvar_set("vr_ammobox_drops", ftos(at37_save_mode));
	QBUILTIN(qb::ftos, G->at37_save_mode);
	QBUILTIN(qb::cvar_set, QSTR(51552, "vr_ammobox_drops"), F(OFS_RETURN));
	// VR_AT_End();
	qc::VR_AT_End();
	// }
}

// vr_arena_test.qc:4731
void VR_AT37_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT37_Frame, 1);
	float i, rnp, rrv, t0;
	int p, e, nx;
	// entity p = VR_PlayerAlive();
	p = qc::VR_PlayerAlive();
	// if(!p) { VR_AT_Check(FALSE, "test 37 lost its player"); VR_AT37_Finish(); return; }
	if (!p)
	{
		qc::VR_AT_Check(G->cVR_OffHand, QSTR(74959, "test 37 lost its player"));
		qc::VR_AT37_Finish();
		return;
	}
	// for(i = 0; i < AT37_BATCH; i++) { SpawnAmmoBoxWeaponsImpl(at37_box, p); }
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < G->VR_SHOVE_FRICTION_)) break;
		qc::SpawnAmmoBoxWeaponsImpl(G->at37_box.ofs (), p);
		i = i + 1.0f;
	}
	// at37_done = at37_done + AT37_BATCH;
	G->at37_done = G->at37_done + G->VR_SHOVE_FRICTION_;
	// entity e = find(world, classname, "thrown_weapon");
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// entity nx = find(e, classname, "thrown_weapon");
		nx = QBUILTINI(qb::find, e, fld::classname, QSTR(53762, "thrown_weapon"));
		// if(e.origin_z > p.origin_z + 3000)
		if (E(e)->origin.z > (E(p)->origin.z + 3000.0f))
		{
			// if(e.weapon == WID_NAILPISTOL) { at37_np = at37_np + 1; }
			if (E(e)->weapon == 29.0f)
			{
				G->at37_np = G->at37_np + 1.0f;
			}
			// if(e.weapon == WID_REVOLVER)   { at37_rv = at37_rv + 1; }
			if (E(e)->weapon == 31.0f)
			{
				G->at37_rv = G->at37_rv + 1.0f;
			}
			// remove(e);
			QBUILTIN(qb::remove, e);
		}
		// e = nx;
		e = nx;
	}
	// }
	// if(at37_done < AT37_BOXES) { return; }
	if (G->at37_done < G->ad_CT_AXE)
	{
		return;
	}
	// bprint(sprintf("arena37: row %g (%s): %g boxes, %g nail pistols, %g revolvers\n", at37_row, at37_name, at37_done, at37_np, at37_rv));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(74960, "arena37: row %g (%s): %g boxes, %g nail pistols, %g revolver..."), G->at37_row, G->at37_name, G->at37_done, G->at37_np, G->at37_rv));
	// float rnp = at37_np / at37_done;
	rnp = G->at37_np / G->at37_done;
	// float rrv = at37_rv / at37_done;
	rrv = G->at37_rv / G->at37_done;
	// if(at37_exp_np == 0) { VR_AT_Check(at37_np == 0, sprintf("%s: no nail pistol (%g)", at37_name, at37_np)); }
	if (G->at37_exp_np == 0.0f)
	{
		t0 = G->at37_np == 0.0f;
		QBUILTIN(qb::sprintf, QSTR(74961, "%s: no nail pistol (%g)"), G->at37_name, G->at37_np);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// else { VR_AT_Check(fabs(rnp - at37_exp_np) <= AT37_TOL, sprintf("%s: nail pistol %g in %g boxes (expected %g)", at37_name, at37_np, at37_done, at37_exp_np * at3
	}
	else
	{
		t0 = qbi::fabs(rnp - G->at37_exp_np) <= G->AT37_TOL_;
		QBUILTIN(qb::sprintf, QSTR(74962, "%s: nail pistol %g in %g boxes (expected %g)"), G->at37_name, G->at37_np, G->at37_done, G->at37_exp_np * G->at37_done);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// if(at37_exp_rv == 0) { VR_AT_Check(at37_rv == 0, sprintf("%s: no revolver (%g)", at37_name, at37_rv)); }
	}
	if (G->at37_exp_rv == 0.0f)
	{
		t0 = G->at37_rv == 0.0f;
		QBUILTIN(qb::sprintf, QSTR(74963, "%s: no revolver (%g)"), G->at37_name, G->at37_rv);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// else { VR_AT_Check(fabs(rrv - at37_exp_rv) <= AT37_TOL, sprintf("%s: revolver %g in %g boxes (expected %g)", at37_name, at37_rv, at37_done, at37_exp_rv * at37_d
	}
	else
	{
		t0 = qbi::fabs(rrv - G->at37_exp_rv) <= G->AT37_TOL_;
		QBUILTIN(qb::sprintf, QSTR(74964, "%s: revolver %g in %g boxes (expected %g)"), G->at37_name, G->at37_rv, G->at37_done, G->at37_exp_rv * G->at37_done);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// at37_row = at37_row + 1;
	}
	G->at37_row = G->at37_row + 1.0f;
	// if(at37_row >= AT37_ROWS) { VR_AT37_Finish(); return; }
	if (G->at37_row >= G->FL_CLIENT_)
	{
		qc::VR_AT37_Finish();
		return;
	}
	// VR_AT37_Row(p);
	qc::VR_AT37_Row(p);
	// }
}

// vr_arena_test.qc:4785
float VR_AT39_Read (float xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT39_Read, 7);
	// float(float xWhat) VR_AT39_Read = { return panelboard_read("", 0, 0, 0, 0, xWhat); }
	return QBUILTINF(qb::panelboard_read, QSTR(53425, ""), 0.0f, 0.0f, 0.0f, 0.0f, xWhat);
}

// vr_arena_test.qc:4789
void VR_AT39_Hand (float xLook)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT39_Hand, 2);
	// if(xLook) { localcmd("vr_mock_hand off -0.05 1.40 -0.35 0 -80 0\n"); }
	if (xLook != 0.0f)
	{
		QBUILTIN(qb::localcmd, QSTR(74965, "vr_mock_hand off -0.05 1.40 -0.35 0 -80 0\n"));
		// }
		return;
	}
	// else { localcmd("vr_mock_hand off -0.05 1.40 -0.35 0 90 0\n"); }
	QBUILTIN(qb::localcmd, QSTR(74966, "vr_mock_hand off -0.05 1.40 -0.35 0 90 0\n"));
	// }
}

// vr_arena_test.qc:4796
float VR_AT39_Shown (int xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT39_Shown, 2);
	float ink, t0, t1;
	// if(VR_AT39_Read(6) - vr_at39_taken0 < ar_said_n - vr_at39_said0) { return 0; }
	F(OFS_RETURN) = qc::VR_AT39_Read(6.0f);
	t1 = G->ar_said_n - G->vr_at39_said0;
	if ((F(OFS_RETURN) - G->vr_at39_taken0) < t1)
	{
		return 0.0f;
	}
	// if(VR_AT39_Read(5) < 3 || VR_AT39_Read(4) < 0) { return 0; }
	if (qc::VR_AT39_Read(5.0f) < 3.0f || qc::VR_AT39_Read(4.0f) < 0.0f)
	{
		return 0.0f;
	}
	// float ink = VR_AT39_Read(4);
	ink = qc::VR_AT39_Read(4.0f);
	// VR_AT_Check(ink > 0.003, sprintf("%s: its words in the hologram's image (ink %g)", xWhat, ink));
	t0 = ink > 0.00300000003f;
	QBUILTIN(qb::sprintf, QSTR(74968, "%s: its words in the hologram's image (ink %g)"), xWhat, ink);
	qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	// vr_at39_ok = vr_at39_ok + 1;
	G->vr_at39_ok = G->vr_at39_ok + 1.0f;
	// dprint(sprintf("arena: test 39: %s on the wrist (ink %g, %g frames)\n", xWhat, ink, VR_AT39_Read(5)));
	F(OFS_RETURN) = qc::VR_AT39_Read(5.0f);
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74969, "arena: test 39: %s on the wrist (ink %g, %g frames)\n"), xWhat, ink, F(OFS_RETURN)));
	// vr_at39_n = ar_said_n;
	G->vr_at39_n = G->ar_said_n;
	// return 1;
	return 1.0f;
}

// vr_arena_test.qc:4808
void VR_AT39_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT39_Begin, 2);
	// vr_test_flags = VR_TEST_LOUD | VR_TEST_QUIET; // (broadcast: the verdict is seen with developer 0, for -QuitOn)
	G->vr_test_flags = 3.0f;
	// if(!ar_mgr) { VR_AT_Check(FALSE, "test 39 needs an arena map"); VR_AT_End(); return; }
	if (!G->ar_mgr)
	{
		F(OFS_PARM0) = G->cVR_OffHand;
		I(OFS_PARM1) = QSTR(74970, "test 39 needs an arena map");
		QCPP_CALL(763590, 2, qct::VR_AT_Check);
		QCPP_CALL(763591, 0, qct::VR_AT_End);
		return;
	}
	// cvar_set("vr_arena_wrist", "1");
	I(OFS_PARM0) = QSTR(74193, "vr_arena_wrist");
	I(OFS_PARM1) = QSTR(54853, "1");
	QCPP_BUILTIN(763595, 2, 49); // cvar_set
	// cvar_set("vr_arena_perks", "1");
	I(OFS_PARM0) = QSTR(51579, "vr_arena_perks");
	I(OFS_PARM1) = QSTR(54853, "1");
	QCPP_BUILTIN(763598, 2, 49); // cvar_set
	// VR_AT39_Hand(1);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(763600, 1, qct::VR_AT39_Hand);
	// vr_at39_said0 = vr_at39_n = ar_said_n;
	G->vr_at39_n = G->ar_said_n;
	G->vr_at39_said0 = G->ar_said_n;
	// vr_at39_taken0 = VR_AT39_Read(6);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(763604, 1, qct::VR_AT39_Read);
	G->vr_at39_taken0 = F(OFS_RETURN);
	// vr_at39_view0 = VR_AT39_Read(7);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(763607, 1, qct::VR_AT39_Read);
	G->vr_at39_view0 = F(OFS_RETURN);
	// vr_at39_buzz0 = VR_AT39_Read(8);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(763610, 1, qct::VR_AT39_Read);
	G->vr_at39_buzz0 = F(OFS_RETURN);
	// vr_at39_ok = 0;
	G->vr_at39_ok = 0.0f;
	// vr_at39_state = 1;
	G->vr_at39_state = 1.0f;
	// vr_at_until = time + 120;
	G->vr_at_until = G->time + 120.0f;
	// }
}

// vr_arena_test.qc:4824
void VR_AT39_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT39_Frame, 2);
	float t1 = F(87728); // (read before written on a path: the VM's slot)
	float t0;
	// if(vr_at39_state < 10 && VR_AT39_Read(7) != vr_at39_view0)
	t0 = G->vr_at39_state < 10.0f;
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VR_AT39_Read(7.0f);
		t1 = F(OFS_RETURN) != G->vr_at39_view0;
	}
	if (t0 && t1)
	{
		// VR_AT_Check(FALSE, sprintf("on: an arena message showed in the middle of the view (%g)", VR_AT39_Read(7) - vr_at39_view0));
		F(OFS_RETURN) = qc::VR_AT39_Read(7.0f);
		QBUILTIN(qb::sprintf, QSTR(74971, "on: an arena message showed in the middle of the view (%g)"), F(OFS_RETURN) - G->vr_at39_view0);
		qc::VR_AT_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
		// VR_AT_End();
		qc::VR_AT_End();
		// return;
		return;
	}
	// if(vr_at39_state == 1) // (the countdown to wave 1)
	if (G->vr_at39_state == 1.0f)
	{
		// if(ar_said_n == vr_at39_n || !VR_ARENA_Between() || ar_count <= 0) { return; }
		t0 = G->ar_said_n == G->vr_at39_n;
		if (!QI(t0))
		{
			t1 = !qc::VR_ARENA_Between();
		}
		t0 = t0 || t1;
		if (t0 || (G->ar_count <= 0.0f))
		{
			return;
		}
		// if(VR_AT39_Shown("the countdown")) { vr_at39_state = 2; }
		t0 = qc::VR_AT39_Shown(QSTR(74972, "the countdown")) != 0.0f;
		if (QI(t0))
		{
			G->vr_at39_state = 2.0f;
		}
		// return;
		return;
	}
	// if(vr_at39_state == 2) // (wave 1 comes in)
	if (G->vr_at39_state == 2.0f)
	{
		// if(ar_said_n == vr_at39_n || VR_ARENA_Between() || ar_wave != 1) { return; }
		t0 = G->ar_said_n == G->vr_at39_n;
		if (!QI(t0))
		{
			F(OFS_RETURN) = qc::VR_ARENA_Between();
		}
		if ((t0 || F(OFS_RETURN)) || (G->ar_wave != 1.0f))
		{
			return;
		}
		// if(!VR_AT39_Shown("wave 1")) { return; }
		t0 = qc::VR_AT39_Shown(QSTR(74973, "wave 1"));
		if (!QI(t0))
		{
			return;
		}
		// VR_AT39_Hand(0);
		qc::VR_AT39_Hand(0.0f);
		// vr_at39_state = 3;
		G->vr_at39_state = 3.0f;
		// return;
		return;
	}
	// if(vr_at39_state == 3) // (wave 1's line gone, the gadget away)
	if (G->vr_at39_state == 3.0f)
	{
		// if(VR_AT39_Read(5) >= 0) { return; }
		t0 = qc::VR_AT39_Read(5.0f) >= 0.0f;
		if (QI(t0))
		{
			return;
		}
		// vr_at39_state = 4;
		G->vr_at39_state = 4.0f;
		// return;
		return;
	}
	// if(vr_at39_state == 4) // (its foes down: the clear comes out of view)
	if (G->vr_at39_state == 4.0f)
	{
		// if(!VR_ARENA_Between()) { VR_AT_KillOne(1); return; }
		t0 = qc::VR_ARENA_Between();
		if (!QI(t0))
		{
			qc::VR_AT_KillOne(1.0f);
			return;
		}
		// if(ar_said_n == vr_at39_n || VR_AT39_Read(6) - vr_at39_taken0 < ar_said_n - vr_at39_said0) { return; }
		t0 = G->ar_said_n == G->vr_at39_n;
		if (!QI(t0))
		{
			F(OFS_RETURN) = qc::VR_AT39_Read(6.0f);
			t1 = (F(OFS_RETURN) - G->vr_at39_taken0) < (G->ar_said_n - G->vr_at39_said0);
		}
		if (t0 || t1)
		{
			return;
		}
		// VR_AT_Check(VR_AT39_Read(8) == vr_at39_buzz0 + 1, sprintf("out of view: the clear buzzed once (%g)", VR_AT39_Read(8) - vr_at39_buzz0));
		F(OFS_RETURN) = qc::VR_AT39_Read(8.0f);
		t0 = F(OFS_RETURN) == (G->vr_at39_buzz0 + 1.0f);
		F(OFS_RETURN) = qc::VR_AT39_Read(8.0f);
		QBUILTIN(qb::sprintf, QSTR(74974, "out of view: the clear buzzed once (%g)"), F(OFS_RETURN) - G->vr_at39_buzz0);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// vr_at39_frames = 0;
		G->vr_at39_frames = 0.0f;
		// vr_at39_state = 5;
		G->vr_at39_state = 5.0f;
		// return;
		return;
	}
	// if(vr_at39_state == 5) // (half a second out of view: not shown)
	if (G->vr_at39_state == 5.0f)
	{
		// vr_at39_frames = vr_at39_frames + 1;
		G->vr_at39_frames = G->vr_at39_frames + 1.0f;
		// if(vr_at39_frames < 36) { return; }
		if (G->vr_at39_frames < 36.0f)
		{
			return;
		}
		// VR_AT_Check(VR_AT39_Read(5) == 0, sprintf("out of view: the clear not shown (%g frames)", VR_AT39_Read(5)));
		t0 = qc::VR_AT39_Read(5.0f) == 0.0f;
		F(OFS_RETURN) = qc::VR_AT39_Read(5.0f);
		QBUILTIN(qb::sprintf, QSTR(74975, "out of view: the clear not shown (%g frames)"), F(OFS_RETURN));
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT39_Hand(1);
		qc::VR_AT39_Hand(1.0f);
		// vr_at39_state = 6;
		G->vr_at39_state = 6.0f;
		// return;
		return;
	}
	// if(vr_at39_state == 6) // (raised: the clear shows; then a perk's choice)
	if (G->vr_at39_state == 6.0f)
	{
		// if(!VR_AT39_Shown("wave 1 clear, the wrist raised")) { return; }
		t0 = qc::VR_AT39_Shown(QSTR(74976, "wave 1 clear, the wrist raised"));
		if (!QI(t0))
		{
			return;
		}
		// VR_ARK_Offer(5);
		qc::VR_ARK_Offer(5.0f);
		// VR_AT_Check(ark_open && ark_offer_n > 0, sprintf("a perk's cards are up (%g)", ark_offer_n));
		t0 = G->ark_open && (G->ark_offer_n > 0.0f);
		QBUILTIN(qb::sprintf, QSTR(74977, "a perk's cards are up (%g)"), G->ark_offer_n);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT_Check(VR_ARK_CardPick(0) == 1, "the first card taken");
		qc::VR_AT_Check(float(qc::VR_ARK_CardPick(0.0f) == 1.0f), QSTR(74978, "the first card taken"));
		// vr_at39_state = 7;
		G->vr_at39_state = 7.0f;
		// return;
		return;
	}
	// if(vr_at39_state == 7) // (the perk taken: in place of the clear, no buzz)
	if (G->vr_at39_state == 7.0f)
	{
		// if(!VR_AT39_Shown("a perk taken")) { return; }
		t0 = qc::VR_AT39_Shown(QSTR(74979, "a perk taken"));
		if (!QI(t0))
		{
			return;
		}
		// VR_AT_Check(VR_AT39_Read(8) == vr_at39_buzz0 + 1, sprintf("in view: no more buzzes (%g)", VR_AT39_Read(8) - vr_at39_buzz0));
		F(OFS_RETURN) = qc::VR_AT39_Read(8.0f);
		t0 = F(OFS_RETURN) == (G->vr_at39_buzz0 + 1.0f);
		F(OFS_RETURN) = qc::VR_AT39_Read(8.0f);
		QBUILTIN(qb::sprintf, QSTR(74980, "in view: no more buzzes (%g)"), F(OFS_RETURN) - G->vr_at39_buzz0);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_ARENA_Show(VR_Player(), sprintf("YOU FELL AT WAVE %g\n\nscore %g\n", ar_wave, ar_score), 9); // (the director's own line)
		QBUILTIN(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		t0 = F(OFS_RETURN);
		QBUILTIN(qb::sprintf, QSTR(72339, "YOU FELL AT WAVE %g\n\nscore %g\n"), G->ar_wave, G->ar_score);
		qc::VR_ARENA_Show(QI(t0), QI(F(OFS_RETURN)), 9.0f);
		// vr_at39_state = 8;
		G->vr_at39_state = 8.0f;
		// return;
		return;
	}
	// if(vr_at39_state == 8) // (the fall; then off)
	if (G->vr_at39_state == 8.0f)
	{
		// if(!VR_AT39_Shown("a fall")) { return; }
		t0 = qc::VR_AT39_Shown(QSTR(74981, "a fall"));
		if (!QI(t0))
		{
			return;
		}
		// VR_AT_Check(vr_at39_ok == 5, sprintf("five messages seen on the wrist (%g)", vr_at39_ok));
		t0 = G->vr_at39_ok == 5.0f;
		QBUILTIN(qb::sprintf, QSTR(74982, "five messages seen on the wrist (%g)"), G->vr_at39_ok);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// cvar_set("vr_arena_wrist", "0");
		QBUILTIN(qb::cvar_set, QSTR(74193, "vr_arena_wrist"), QSTR(53525, "0"));
		// vr_at39_taken0 = VR_AT39_Read(6);
		G->vr_at39_taken0 = qc::VR_AT39_Read(6.0f);
		// vr_at39_view0 = VR_AT39_Read(7);
		G->vr_at39_view0 = qc::VR_AT39_Read(7.0f);
		// vr_at39_state = 10;
		G->vr_at39_state = 10.0f;
		// return;
		return;
	}
	// if(vr_at39_state == 10) // (off: the next two show in view, the wrist takes none)
	if (G->vr_at39_state == 10.0f)
	{
		// if(ar_said_n < vr_at39_n + 2 || VR_AT39_Read(7) < vr_at39_view0 + 2) { return; }
		t0 = G->ar_said_n < (G->vr_at39_n + 2.0f);
		if (!QI(t0))
		{
			F(OFS_RETURN) = qc::VR_AT39_Read(7.0f);
			t1 = F(OFS_RETURN) < (G->vr_at39_view0 + 2.0f);
		}
		if (t0 || t1)
		{
			return;
		}
		// VR_AT_Check(VR_AT39_Read(7) - vr_at39_view0 == ar_said_n - vr_at39_n,
		F(OFS_RETURN) = qc::VR_AT39_Read(7.0f);
		t0 = (F(OFS_RETURN) - G->vr_at39_view0) == (G->ar_said_n - G->vr_at39_n);
		// sprintf("off: every message in the view (%g of %g)", VR_AT39_Read(7) - vr_at39_view0, ar_said_n - vr_at39_n));
		F(OFS_RETURN) = qc::VR_AT39_Read(7.0f);
		QBUILTIN(qb::sprintf, QSTR(74983, "off: every message in the view (%g of %g)"), F(OFS_RETURN) - G->vr_at39_view0, G->ar_said_n - G->vr_at39_n);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT_Check(VR_AT39_Read(6) == vr_at39_taken0, sprintf("off: none on the wrist (%g)", VR_AT39_Read(6) - vr_at39_taken0));
		F(OFS_RETURN) = qc::VR_AT39_Read(6.0f);
		t0 = F(OFS_RETURN) == G->vr_at39_taken0;
		F(OFS_RETURN) = qc::VR_AT39_Read(6.0f);
		QBUILTIN(qb::sprintf, QSTR(74984, "off: none on the wrist (%g)"), F(OFS_RETURN) - G->vr_at39_taken0);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// VR_AT_End();
		qc::VR_AT_End();
	}
	// }
}

// vr_arena_test.qc:4923
void VR_AT42_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT42_Begin, 1);
	float k, wid, ternary_77505, ternary_77506, ternary_77507, t0, t1;
	int p, keep, g_, ternary, ternary_77508, ternary_77509;
	glm::vec3 v0;
	// entity p = VR_PlayerAlive();
	p = qc::VR_PlayerAlive();
	// if(!ar_mgr || !p || time < 2) // (the map's start: its arena and its player a few frames in; the frames retry)
	t0 = QCPP_ENOT(G->ar_mgr) || QCPP_ENOT(p);
	if (t0 || (G->time < 2.0f))
	{
		// if(vr_at42_wait <= 0) { vr_at42_wait = time + 30; }
		if (G->vr_at42_wait <= 0.0f)
		{
			G->vr_at42_wait = G->time + 30.0f;
		}
		// if(time > vr_at42_wait) { VR_AT_Check(FALSE, "test 42 needs the arena running (vrarena) and a player"); VR_AT_End(); }
		if (G->time > G->vr_at42_wait)
		{
			qc::VR_AT_Check(G->cVR_OffHand, QSTR(74985, "test 42 needs the arena running (vrarena) and a player"));
			qc::VR_AT_End();
		}
		// vr_at_step = 0;
		G->vr_at_step = 0.0f;
		// return;
		return;
	}
	// entity keep = self;
	keep = G->self.ofs ();
	// p.flags = p.flags | FL_GODMODE;
	t1 = QF(QCPP_ADDRESS(p, fld::flags, 763883));
	QCPP_STOREP(QI(t1), QI((float)((int)E(p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_)));
	// p.angles = [0, p.angles_y, 0]; // (turned to face them, level: the screenshot shows them)
	v0 = glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->angles.y;
	Ent (p).set (&qfields::angles, v0);
	// p.v_angle = p.angles;
	Ent (p).set (&qfields::v_angle, E(p)->angles);
	// p.fixangle = TRUE;
	Ent (p).set (&qfields::fixangle, G->TRUE_);
	// makevectors(p.angles);
	QBUILTIN(qb::makevectors, E(p)->angles);
	// for(k = 0; k < 3; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(k < 3.0f)) break;
		// entity g = spawn();
		g_ = QBUILTINI(qb::spawn);
		// self = g;
		G->self = Ent (g_);
		// g.classname = k < 2 ? "monster_knight" : "monster_hell_knight";
		if (k < 2.0f)
		{
			ternary = QSTR(53524, "monster_knight");
		}
		else
		{
			ternary = QSTR(53638, "monster_hell_knight");
		}
		Ent (g_).set (&qfields::classname, game::Str (ternary));
		// float wid = WID_SHOTGUN;
		wid = 4.0f;
		// if(k == 1) { wid = WID_SUPER_NAILGUN; }
		if (k == 1.0f)
		{
			wid = 7.0f;
		}
		// if(k == 2) { wid = WID_ROCKET_LAUNCHER; }
		if (k == 2.0f)
		{
			wid = 10.0f;
		}
		// vr_at42_wid[k] = wid;
		qc::ArraySet_vr_at42_wid(k, wid);
		// setorigin(g, p.origin + v_forward * (k == 2 ? 300 : 420) + v_right * (k == 0 ? -140 : k == 1 ? 140 : 0) + '0 0 24');
		v0 = E(p)->origin;
		if (k == 2.0f)
		{
			ternary_77505 = 300.0f;
		}
		else
		{
			ternary_77505 = 420.0f;
		}
		v0 = v0 + (G->v_forward * ternary_77505);
		if (k == 0.0f)
		{
			ternary_77506 = -140.0f;
		}
		else
		{
			if (k == 1.0f)
			{
				ternary_77507 = 140.0f;
			}
			else
			{
				ternary_77507 = 0.0f;
			}
			ternary_77506 = ternary_77507;
		}
		QBUILTIN(qb::setorigin, g_, (v0 + (G->v_right * ternary_77506)) + glm::vec3(0.0f, 0.0f, 24.0f));
		// g.angles = [0, p.angles_y + 180, 0];
		v0 = glm::vec3(0.0f, 1.0f, 0.0f) * (E(p)->angles.y + 180.0f);
		Ent (g_).set (&qfields::angles, v0);
		// g.weapon = wid;
		Ent (g_).set (&qfields::weapon, wid);
		// vr_ar_hold_roll = 1;
		G->vr_ar_hold_roll = 1.0f;
		// if(k < 2) { monster_vr_knight(); } else { monster_vr_hknight(); }
		if (k < 2.0f)
		{
			qc::monster_vr_knight();
		}
		else
		{
			qc::monster_vr_hknight();
			// vr_ar_hold_roll = 0;
		}
		G->vr_ar_hold_roll = 0.0f;
		// if(k == 2)
		if (k == 2.0f)
		{
			// VR_AgArmor_Give(g, 3, 1023);
			qc::VR_AgArmor_Give(g_, 3.0f, 1023.0f);
			// g.health = VR_ARENA_BossHealth(g.health, 1);
			F(OFS_RETURN) = qc::VR_ARENA_BossHealth(E(g_)->health, 1.0f);
			Ent (g_).set (&qfields::health, F(OFS_RETURN));
		}
		// g.enemy = p;
		Ent (g_).set (&qfields::enemy, Ent (p));
		// vr_at42_g[k] = g;
		qc::ArraySet_vr_at42_g(k, g_);
		// self = keep;
		G->self = Ent (keep);
		// VR_AT_Check(g.vr_ag_wid == wid && g.vr_ag_prop != world,
		t0 = E(g_)->vr_ag_wid == wid && E(g_)->vr_ag_prop != G->world;
		// sprintf("%s given weapon %g holds it (%g, %s)", k < 2 ? "a knight" : "the death knight boss", wid,
		if (k < 2.0f)
		{
			ternary_77508 = QSTR(74990, "a knight");
		}
		else
		{
			ternary_77508 = QSTR(74991, "the death knight boss");
			// g.vr_ag_wid, g.vr_ag_prop ? "a prop in its hand" : "nothing"));
		}
		t1 = E(g_)->vr_ag_prop.bits ();
		if (QI(t1))
		{
			ternary_77509 = QSTR(74992, "a prop in its hand");
		}
		else
		{
			ternary_77509 = QSTR(54842, "nothing");
		}
		QBUILTIN(qb::sprintf, QSTR(74989, "%s given weapon %g holds it (%g, %s)"), ternary_77508, wid, E(g_)->vr_ag_wid, ternary_77509);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// }
		k = k + 1.0f;
	}
	// VR_AT_Check(vr_at42_g[2].vr_ar_type == 3, sprintf("the death knight boss wears red armour (type %g)", vr_at42_g[2].vr_ar_type));
	t0 = E(G->vr_at42_g[2])->vr_ar_type == 3.0f;
	QBUILTIN(qb::sprintf, QSTR(74993, "the death knight boss wears red armour (type %g)"), E(G->vr_at42_g[2])->vr_ar_type);
	qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	// vr_at42_shot = 0;
	G->vr_at42_shot = 0.0f;
	// vr_at_step = 1;
	G->vr_at_step = 1.0f;
	// vr_at_until = time + 60;
	G->vr_at_until = G->time + 60.0f;
	// }
}

// vr_arena_test.qc:4973
void VR_AT42_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT42_Frame, 2);
	float t1 = F(77511); // (read before written on a path: the VM's slot)
	float k, fired, lying, t0;
	int p, ternary, f, e, w;
	glm::vec3 v0;
	// if(vr_at_step == 0) { VR_AT42_Begin(); return; } // (still waiting for the arena and the player)
	if (G->vr_at_step == 0.0f)
	{
		qc::VR_AT42_Begin();
		return;
	}
	// entity p = VR_PlayerAlive();
	p = qc::VR_PlayerAlive();
	// if(!p) { VR_AT_Check(FALSE, "the player died"); VR_AT_End(); return; }
	if (!p)
	{
		qc::VR_AT_Check(G->cVR_OffHand, QSTR(74994, "the player died"));
		qc::VR_AT_End();
		return;
	}
	// if(vr_at_step == 1) // (each has fired its gun at him)
	if (G->vr_at_step == 1.0f)
	{
		// float fired = 0;
		fired = 0.0f;
		// for(k = 0; k < 3; k++) { fired = fired + (vr_at42_g[k].vr_ag_total_shots > 0); }
		k = 0.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(k < 3.0f)) break;
			t0 = E((qc::ArrayGet_vr_at42_g(k), I(OFS_RETURN)))->vr_ag_total_shots;
			fired = fired + (t0 > 0.0f);
			k = k + 1.0f;
		}
		// if(!vr_at42_shot && vr_at42_g[2].vr_ag_total_shots > 0) // (the boss's first shot)
		t0 = !G->vr_at42_shot;
		if (QI(t0))
		{
			t1 = E(G->vr_at42_g[2])->vr_ag_total_shots > 0.0f;
		}
		if (t0 && t1)
		{
			// vr_at42_shot = 1;
			G->vr_at42_shot = 1.0f;
			// localcmd("screenshot\n");
			QBUILTIN(qb::localcmd, QSTR(58264, "screenshot\n"));
		}
		// if(fired < 3 && time < vr_at_until - 5) { return; } // (55 s for the three to fire: a knight off to the side may take its time)
		t0 = fired < 3.0f;
		if (QI(t0))
		{
			t1 = G->time < (G->vr_at_until - 5.0f);
		}
		if (t0 && t1)
		{
			return;
		}
		// for(k = 0; k < 3; k++)
		k = 0.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(k < 3.0f)) break;
			// VR_AT_Check(vr_at42_g[k].vr_ag_total_shots > 0 && vr_at42_g[k].vr_ag_wid == vr_at42_wid[k],
			t0 = E((qc::ArrayGet_vr_at42_g(k), I(OFS_RETURN)))->vr_ag_total_shots;
			t0 = t0 > 0.0f;
			if (QI(t0))
			{
				t1 = E((qc::ArrayGet_vr_at42_g(k), I(OFS_RETURN)))->vr_ag_wid;
				t1 = t1 == (qc::ArrayGet_vr_at42_wid(k), F(OFS_RETURN));
			}
			t0 = t0 && t1;
			// sprintf("%s fired its weapon %g at the player (%g shots)", k < 2 ? "a knight" : "the death knight boss",
			if (k < 2.0f)
			{
				ternary = QSTR(74990, "a knight");
			}
			else
			{
				ternary = QSTR(74991, "the death knight boss");
				// vr_at42_wid[k], vr_at42_g[k].vr_ag_total_shots));
			}
			qc::ArrayGet_vr_at42_wid(k);
			t1 = F(OFS_RETURN);
			QBUILTIN(qb::sprintf, QSTR(74997, "%s fired its weapon %g at the player (%g shots)"), ternary, t1, E((qc::ArrayGet_vr_at42_g(k), I(OFS_RETURN)))->vr_ag_total_shots);
			qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
			// }
			k = k + 1.0f;
		}
		// vr_at_step = 2;
		G->vr_at_step = 2.0f;
		// vr_at_until = time + 8;
		G->vr_at_until = G->time + 8.0f;
		// return;
		return;
	}
	// if(vr_at_step == 2) // (each felled drops its gun)
	if (G->vr_at_step == 2.0f)
	{
		// for(k = 0; k < 3; k++) // (felled, not gibbed, as test 40: its armour soaked up, a blow it shrugged off again)
		k = 0.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(k < 3.0f)) break;
			// entity f = vr_at42_g[k];
			f = (qc::ArrayGet_vr_at42_g(k), I(OFS_RETURN));
			// if(f.health > 0 && f.takedamage)
			t1 = E(f)->takedamage;
			if ((E(f)->health > 0.0f) && t1)
			{
				// vr_at42_at[k] = f.origin;
				qc::ArraySet_vr_at42_at((k * 3.0f) / 3.0f, E(f)->origin);
				// T_Damage(f, p, p, f.health + f.armorvalue + 20);
				t1 = E(f)->armorvalue;
				qc::T_Damage(f, p, p, (E(f)->health + t1) + 20.0f);
			}
			// }
			k = k + 1.0f;
		}
		// float lying = 0;
		lying = 0.0f;
		// for(k = 0; k < 3; k++)
		k = 0.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(k < 3.0f)) break;
			// entity e = find(world, classname, "thrown_weapon");
			e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
			// while(e)
			for (;;)
			{
				frame.loop (1);
				if (!e) break;
				// if(e.weapon == vr_at42_wid[k] && vlen(e.origin - vr_at42_at[k]) < 320) { lying = lying + 1; break; }
				t0 = E(e)->weapon;
				t0 = t0 == (qc::ArrayGet_vr_at42_wid(k), F(OFS_RETURN));
				if (QI(t0))
				{
					v0 = E(e)->origin;
					t1 = qbi::vlen(v0 - (qc::ArrayGet_vr_at42_at((k * 3.0f) / 3.0f), QV(OFS_RETURN))) < 320.0f;
				}
				if (t0 && t1)
				{
					lying = lying + 1.0f;
					break;
				}
				// e = find(e, classname, "thrown_weapon");
				e = QBUILTINI(qb::find, e, fld::classname, QSTR(53762, "thrown_weapon"));
			}
			// }
			// }
			k = k + 1.0f;
		}
		// if(lying < 3 && time < vr_at_until) { return; }
		if ((lying < 3.0f) && (G->time < G->vr_at_until))
		{
			return;
		}
		// for(entity w = find(world, classname, "thrown_weapon"); w; w = find(w, classname, "thrown_weapon"))
		w = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
		for (;;)
		{
			frame.loop (1);
			if (!w) break;
			// vlen(w.origin - vr_at42_at[0]), vlen(w.origin - vr_at42_at[1]), vlen(w.origin - vr_at42_at[2])));
			t0 = qbi::vlen(E(w)->origin - G->vr_at42_at[0]);
			t1 = qbi::vlen(E(w)->origin - G->vr_at42_at[1]);
			F(OFS_RETURN) = qbi::vlen(E(w)->origin - G->vr_at42_at[2]);
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(75000, "arena: t42 lying %s (weapon %g) at %.0f / %.0f / %.0f from t..."), E(w)->netname.bits (), E(w)->weapon, t0, t1, F(OFS_RETURN)));
			// }
			w = QBUILTINI(qb::find, w, fld::classname, QSTR(53762, "thrown_weapon"));
		}
		// VR_AT_Check(lying == 3, sprintf("each felled dropped its gun by it (%g of 3)", lying));
		t0 = lying == 3.0f;
		QBUILTIN(qb::sprintf, QSTR(75001, "each felled dropped its gun by it (%g of 3)"), lying);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// p.flags = p.flags - (p.flags & FL_GODMODE);
		t0 = E(p)->flags - (float)((int)E(p)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		Ent (p).set (&qfields::flags, t0);
		// VR_AT_End();
		qc::VR_AT_End();
	}
	// }
}

// vr_arena_test.qc:5054
float VR_AT40_Next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT40_Next, 2);
	float r, c, hi;
	bool t0;
	// float r = vr_at40_row;
	r = G->vr_at40_row;
	// float c = vr_at40_code + 1;
	c = G->vr_at40_code + 1.0f;
	// while(r < AR_GUN_N)
	for (;;)
	{
		frame.loop (2);
		if (!(r < G->IID_PLASMA_GUN_)) break;
		// VR_ARENA_GunRowSet(r);
		qc::VR_ARENA_GunRowSet(r);
		// if(c < ar_gr_lo) { c = ar_gr_lo; }
		if (c < G->ar_gr_lo)
		{
			c = G->ar_gr_lo;
		}
		// float hi = ar_gr_hi;
		hi = G->ar_gr_hi;
		// for(; c <= hi; c++)
		for (;;)
		{
			frame.loop (2);
			if (!(c <= hi)) break;
			// if(VR_AG_Decode(c)) { vr_at40_row = r; vr_at40_code = c; return TRUE; }
			t0 = qc::VR_AG_Decode(c) != 0.0f;
			if (t0)
			{
				G->vr_at40_row = r;
				G->vr_at40_code = c;
				return G->TRUE_;
			}
			// }
			c = c + 1.0f;
		}
		// r = r + 1;
		r = r + 1.0f;
		// c = 0;
		c = 0.0f;
	}
	// }
	// return FALSE;
	return 0.0f;
}

// vr_arena_test.qc:5074
void VR_AT40_ClearDrops ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT40_ClearDrops, 4);
	int e, nx;
	// entity e = find(world, classname, "thrown_weapon");
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// entity nx = find(e, classname, "thrown_weapon");
		nx = QBUILTINI(qb::find, e, fld::classname, QSTR(53762, "thrown_weapon"));
		// remove(e);
		QBUILTIN(qb::remove, e);
		// e = nx;
		e = nx;
	}
	// }
	// }
}

// vr_arena_test.qc:5085
void VR_AT40_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT40_Begin, 1);
	int p;
	// if(!ar_mgr) { VR_AT_Check(FALSE, "test 40 needs the arena running (vrarena)"); VR_AT_End(); return; }
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check(G->cVR_OffHand, QSTR(75002, "test 40 needs the arena running (vrarena)"));
		qc::VR_AT_End();
		return;
	}
	// entity p = VR_PlayerAlive();
	p = qc::VR_PlayerAlive();
	// if(!p) { VR_AT_Check(FALSE, "test 40 needs a player"); VR_AT_End(); return; }
	if (!p)
	{
		qc::VR_AT_Check(G->cVR_OffHand, QSTR(75003, "test 40 needs a player"));
		qc::VR_AT_End();
		return;
	}
	// cvar_set("vr_agrunt_flaregun", "0"); // (no flare gun drawn as a second weapon: the drop is the given one)
	QBUILTIN(qb::cvar_set, QSTR(51280, "vr_agrunt_flaregun"), QSTR(53525, "0"));
	// p.flags = p.flags | FL_NOTARGET;
	Ent (p).set (&qfields::flags, (float)((int)E(p)->flags | (int)G->VR_HANDGUARD_MAIN_));
	// vr_at40_row = 0;
	G->vr_at40_row = 0.0f;
	// vr_at40_code = 0;
	G->vr_at40_code = 0.0f;
	// vr_at40_cases = 0;
	G->vr_at40_cases = 0.0f;
	// vr_at40_taken = 0;
	G->vr_at40_taken = 0.0f;
	// vr_at_step = 0;
	G->vr_at_step = 0.0f;
	// vr_at_until = time + 240;
	G->vr_at_until = G->time + 240.0f;
	// }
}

// vr_arena_test.qc:5100
void VR_AT40_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT40_Frame, 1);
	float t1 = F(77518); // (read before written on a path: the VM's slot)
	float t5 = F(87732); // (read before written on a path: the VM's slot)
	float wid, slot, now, want, wantFlags, held, flags, kindMask, ok, cls_, t0, t2, t4;
	int p, keep, name, g_, ternary, f, w, e;
	glm::vec3 v0;
	// entity p = VR_PlayerAlive();
	p = qc::VR_PlayerAlive();
	// if(!p) { VR_AT_Check(FALSE, "the player died"); VR_AT_End(); return; }
	if (!p)
	{
		qc::VR_AT_Check(G->cVR_OffHand, QSTR(74994, "the player died"));
		qc::VR_AT_End();
		return;
	}
	// entity keep = self;
	keep = G->self.ofs ();
	// if(vr_at_step == 0)
	if (G->vr_at_step == 0.0f)
	{
		// if(!VR_AT40_Next())
		t0 = qc::VR_AT40_Next();
		if (!QI(t0))
		{
			// dprint(sprintf("arena: t40 %g codes tried, %g taken and held\n", vr_at40_cases, vr_at40_taken));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(75004, "arena: t40 %g codes tried, %g taken and held\n"), G->vr_at40_cases, G->vr_at40_taken));
			// VR_AT_Check(vr_at40_cases > 0 && vr_at40_taken == vr_at40_cases,
			t0 = (G->vr_at40_cases > 0.0f) && (G->vr_at40_taken == G->vr_at40_cases);
			// vr_at40_taken, vr_at40_cases));
			QBUILTIN(qb::sprintf, QSTR(75005, "every weapon of the schedule a foe drops is the player's to ..."), G->vr_at40_taken, G->vr_at40_cases);
			qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
			// p.flags = p.flags - (p.flags & FL_NOTARGET);
			t0 = E(p)->flags - (float)((int)E(p)->flags & (int)G->VR_HANDGUARD_MAIN_);
			Ent (p).set (&qfields::flags, t0);
			// VR_AT_End();
			qc::VR_AT_End();
			// return;
			return;
		}
		// vr_at40_cases = vr_at40_cases + 1;
		G->vr_at40_cases = G->vr_at40_cases + 1.0f;
		// VR_AT40_ClearDrops();
		qc::VR_AT40_ClearDrops();
		// VR_AG_Decode(vr_at40_code);
		qc::VR_AG_Decode(G->vr_at40_code);
		// float wid = vr_ag_dec_wid;
		wid = G->vr_ag_dec_wid;
		// makevectors([0, p.angles_y, 0]);
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->angles.y);
		// entity g = spawn();
		g_ = QBUILTINI(qb::spawn);
		// self = g;
		G->self = Ent (g_);
		// g.classname = "monster_army";
		Ent (g_).set (&qfields::classname, game::Str (QSTR(53651, "monster_army")));
		// float slot = vr_at40_cases - 5 * floor(vr_at40_cases / 5) - 2;
		t0 = 5.0f * qbi::floor(G->vr_at40_cases / 5.0f);
		slot = (G->vr_at40_cases - t0) - 2.0f;
		// setorigin(g, p.origin + v_forward * 128 + v_right * (56 * slot) + '0 0 8');
		v0 = E(p)->origin + (G->v_forward * 128.0f);
		QBUILTIN(qb::setorigin, g_, (v0 + (G->v_right * (56.0f * slot))) + glm::vec3(0.0f, 0.0f, 8.0f));
		// g.angles = [0, p.angles_y + 180, 0];
		v0 = glm::vec3(0.0f, 1.0f, 0.0f) * (E(p)->angles.y + 180.0f);
		Ent (g_).set (&qfields::angles, v0);
		// g.weapon = vr_at40_code;
		Ent (g_).set (&qfields::weapon, G->vr_at40_code);
		// vr_ar_hold_roll = 1; // (as VR_ARENA_SpawnMonster spawns a wave's humanoid: its plan's weapon held)
		G->vr_ar_hold_roll = 1.0f;
		// monster_vr_grunt();
		qc::monster_vr_grunt();
		// vr_ar_hold_roll = 0;
		G->vr_ar_hold_roll = 0.0f;
		// self = keep;
		G->self = Ent (keep);
		// name = VR_ARENA_GunName(vr_at40_row);
		name = qc::VR_ARENA_GunName(G->vr_at40_row);
		// g.vr_ag_wid, g.vr_ag_prop ? "a prop in its hand" : "nothing"));
		if (E(g_)->vr_ag_prop)
		{
			ternary = QSTR(74992, "a prop in its hand");
		}
		else
		{
			ternary = QSTR(54842, "nothing");
		}
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(75006, "arena: t40 row %g (%s) code %g: grunt holds %g (%s)\n"), G->vr_at40_row, name, G->vr_at40_code, E(g_)->vr_ag_wid, ternary));
		// VR_AT_Check(g.vr_ag_wid == wid && g.vr_ag_prop != world,
		t0 = E(g_)->vr_ag_wid == wid;
		if (QI(t0))
		{
			t1 = E(g_)->vr_ag_prop != G->world;
		}
		t0 = t0 && t1;
		// sprintf("%s (code %g): a grunt given it holds it", name, vr_at40_code));
		QBUILTIN(qb::sprintf, QSTR(75007, "%s (code %g): a grunt given it holds it"), name, G->vr_at40_code);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// vr_at40_g = g;
		G->vr_at40_g = Ent (g_);
		// vr_at40_at = time;
		G->vr_at40_at = G->time;
		// vr_at_step = 2;
		G->vr_at_step = 2.0f;
		// return;
		return;
	}
	// if(vr_at_step == 2) // (felled once it has started: a monster takes no damage before its first think)
	if (G->vr_at_step == 2.0f)
	{
		// entity f = vr_at40_g;
		f = G->vr_at40_g.ofs ();
		// if(f.takedamage == DAMAGE_NO && time < vr_at40_at + 2) { return; }
		t0 = E(f)->takedamage == G->cVR_OffHand;
		if (QI(t0))
		{
			t1 = G->time < (G->vr_at40_at + 2.0f);
		}
		if (t0 && t1)
		{
			return;
		}
		// vr_at40_org = f.origin;
		G->vr_at40_org = E(f)->origin;
		// T_Damage(f, p, p, f.health + 20);
		qc::T_Damage(f, p, p, E(f)->health + 20.0f);
		// if(f.health > 0 && time < vr_at40_at + 2) { return; } // (a blow it shrugged off: again next frame)
		t0 = E(f)->health > 0.0f;
		if (QI(t0))
		{
			t1 = G->time < (G->vr_at40_at + 2.0f);
		}
		if (t0 && t1)
		{
			return;
		}
		// VR_AT_Check(f.health <= 0, sprintf("%s (code %g): its grunt felled (health %g)", VR_ARENA_GunName(vr_at40_row),
		t0 = E(f)->health <= 0.0f;
		I(OFS_RETURN) = qc::VR_ARENA_GunName(G->vr_at40_row);
		// vr_at40_code, f.health));
		QBUILTIN(qb::sprintf, QSTR(75008, "%s (code %g): its grunt felled (health %g)"), F(OFS_RETURN), G->vr_at40_code, E(f)->health);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// vr_at40_at = time;
		G->vr_at40_at = G->time;
		// vr_at_step = 1;
		G->vr_at_step = 1.0f;
		// return;
		return;
	}
	// name = VR_ARENA_GunName(vr_at40_row);
	name = qc::VR_ARENA_GunName(G->vr_at40_row);
	// if(vr_at_step == 3) // (a gun: its trigger held a frame at a time until it fires, as a hand holds it)
	if (G->vr_at_step == 3.0f)
	{
		// self = p;
		G->self = Ent (p);
		// W_Attack();
		qc::W_Attack();
		// self = keep;
		G->self = Ent (keep);
		// float now = VRGetEntWeaponClip(p, cVR_MainHand);
		now = qc::VRGetEntWeaponClip(p, G->TRUE_);
		// if(now >= vr_at40_clip && time < vr_at40_at + 1.5) { return; }
		t0 = now >= G->vr_at40_clip;
		if (QI(t0))
		{
			t1 = G->time < (G->vr_at40_at + 1.5f);
		}
		if (t0 && t1)
		{
			return;
		}
		// dprint(sprintf("arena: t40 %s: fired, %g -> %g rounds\n", name, vr_at40_clip, now));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(75009, "arena: t40 %s: fired, %g -> %g rounds\n"), name, G->vr_at40_clip, now));
		// VR_AT_Check(now < vr_at40_clip, sprintf("%s fires in the player's hand (%g -> %g rounds)", name, vr_at40_clip, now));
		t0 = now < G->vr_at40_clip;
		QBUILTIN(qb::sprintf, QSTR(75010, "%s fires in the player's hand (%g -> %g rounds)"), name, G->vr_at40_clip, now);
		qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
		// if(now < vr_at40_clip) { vr_at40_taken = vr_at40_taken + 1; }
		if (now < G->vr_at40_clip)
		{
			G->vr_at40_taken = G->vr_at40_taken + 1.0f;
		}
		// VRSetEntWeapon(p, cVR_MainHand, WID_FIST);
		qc::VRSetEntWeapon(p, G->TRUE_, 0.0f);
		// vr_at_step = 0;
		G->vr_at_step = 0.0f;
		// return;
		return;
	}
	// VR_AG_Decode(vr_at40_code);
	qc::VR_AG_Decode(G->vr_at40_code);
	// float want = vr_ag_dec_wid;
	want = G->vr_ag_dec_wid;
	// float wantFlags = vr_ag_dec_flags;
	wantFlags = G->vr_ag_dec_flags;
	// entity w = world;
	w = G->world.ofs ();
	// for(entity e = find(world, classname, "thrown_weapon"); e; e = find(e, classname, "thrown_weapon"))
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if((e.weapon == want) && (vlen(e.origin - vr_at40_org) < 320)) { w = e; }
		t0 = E(e)->weapon == want;
		if (QI(t0))
		{
			t1 = qbi::vlen(E(e)->origin - G->vr_at40_org) < 320.0f;
		}
		if (t0 && t1)
		{
			w = e;
		}
		// }
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(53762, "thrown_weapon"));
	}
	// if(!w && time < vr_at40_at + 2) { return; }
	if (QCPP_ENOT(w) && G->time < (G->vr_at40_at + 2.0f))
	{
		return;
	}
	// vr_at_step = 0;
	G->vr_at_step = 0.0f;
	// VR_AT_Check(w != world, sprintf("%s (code %g): dropped, it lies on the floor", name, vr_at40_code));
	t0 = w != G->world.ofs ();
	QBUILTIN(qb::sprintf, QSTR(75011, "%s (code %g): dropped, it lies on the floor"), name, G->vr_at40_code);
	qc::VR_AT_Check(t0, QI(F(OFS_RETURN)));
	// if(!w) { return; }
	if (!w)
	{
		return;
	}
	// self = p;
	G->self = Ent (p);
	// VR_ClassTest_Take(w);
	qc::VR_ClassTest_Take(w);
	// self = keep;
	G->self = Ent (keep);
	// float held = VRGetEntWeapon(p, cVR_MainHand);
	t0 = E(p)->weapon;
	held = t0 + (E(p)->weapon2 * 0.0f);
	// float flags = VRGetEntWeaponFlags(p, cVR_MainHand);
	t2 = E(p)->weaponflags;
	flags = t2 + (E(p)->weaponflags2 * 0.0f);
	// float kindMask = QVR_WPNFLAG_SWORD_KIND | QVR_WPNFLAG_USE_SECONDARY_AMMO;
	kindMask = 3841.0f;
	// float ok = ((held == want) && ((want != WID_SWORD) || ((flags & kindMask) == (wantFlags & kindMask))));
	t4 = held == want;
	if (QI(t4))
	{
		t5 = want != 13.0f || (float)((int)flags & (int)kindMask) == (float)((int)wantFlags & (int)kindMask);
	}
	ok = t4 && t5;
	// VR_AT_Check(ok, sprintf("%s (code %g): taken, the main hand holds it (weapon %g flags %g)", name, vr_at40_code, held, flags));
	QBUILTIN(qb::sprintf, QSTR(75012, "%s (code %g): taken, the main hand holds it (weapon %g flags..."), name, G->vr_at40_code, held, flags);
	qc::VR_AT_Check(ok, QI(F(OFS_RETURN)));
	// float cls = VR_AG_Class(want);
	cls_ = qc::VR_AG_Class(want);
	// if(ok && (cls != VR_AG_CLASS_MELEE) && (cls != VR_AG_CLASS_FISTS))
	if ((ok && (cls_ != 1.0f)) && (cls_ != 0.0f))
	{
		// vr_at40_clip = VRGetEntWeaponClip(p, cVR_MainHand);
		G->vr_at40_clip = qc::VRGetEntWeaponClip(p, G->TRUE_);
		// dprint(sprintf("arena: t40 %s: taken with %g rounds in it\n", name, vr_at40_clip));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(75013, "arena: t40 %s: taken with %g rounds in it\n"), name, G->vr_at40_clip));
		// VR_AT_Check(vr_at40_clip > 0, sprintf("%s: it comes loaded (%g)", name, vr_at40_clip));
		t4 = G->vr_at40_clip > 0.0f;
		QBUILTIN(qb::sprintf, QSTR(75014, "%s: it comes loaded (%g)"), name, G->vr_at40_clip);
		qc::VR_AT_Check(t4, QI(F(OFS_RETURN)));
		// p.attack_finished = 0;
		Ent (p).set (&qfields::attack_finished, 0.0f);
		// vr_at40_at = time;
		G->vr_at40_at = G->time;
		// vr_at_step = 3;
		G->vr_at_step = 3.0f;
		// return;
		return;
	}
	// if(ok) { vr_at40_taken = vr_at40_taken + 1; }
	if (ok != 0.0f)
	{
		G->vr_at40_taken = G->vr_at40_taken + 1.0f;
	}
	// VRSetEntWeapon(p, cVR_MainHand, WID_FIST);
	qc::VRSetEntWeapon(p, G->TRUE_, 0.0f);
	// }
}

// vr_arena_test.qc:5213
void VR_ARENA_Test_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Test_Frame, 2);
	float c;
	int ternary;
	bool t0;
	// float c = cvar_hget(cvarh_vr_arena_test);
	c = qbi::cvar_hget(G->cvarh_vr_arena_test);
	// if(c == 0)
	if (c == 0.0f)
	{
		// if(vr_at_case) { VR_AT_Restore(); VR_AT_DirBack(); VR_AT_SetSkill(vr_at_skill0); vr_at_case = 0; dprint("arena: test stopped\n"); }
		if (G->vr_at_case != 0.0f)
		{
			qc::VR_AT_Restore();
			qc::VR_AT_DirBack();
			qc::VR_AT_SetSkill(G->vr_at_skill0);
			G->vr_at_case = 0.0f;
			QBUILTIN(qb::dprint, QSTR(75015, "arena: test stopped\n"));
		}
		// return;
		return;
	}
	// if(vr_at_case == 0)
	if (G->vr_at_case == 0.0f)
	{
		// vr_at_case = c;
		G->vr_at_case = c;
		// VR_Test_BeginFlags("arena", VR_TEST_QUIET);
		qc::VR_Test_BeginFlags(QSTR(75016, "arena"), G->VR_ATT_DAGGER_);
		// vr_at_step = 0;
		G->vr_at_step = 0.0f;
		// vr_at_until = time + 30;
		G->vr_at_until = G->time + 30.0f;
		// VR_AT_Save();
		qc::VR_AT_Save();
		// vr_at_skill0 = cvar_hget(cvarh_skill);
		G->vr_at_skill0 = qbi::cvar_hget(G->cvarh_skill);
		// VR_AT_SetDefaults();
		qc::VR_AT_SetDefaults();
		// vr_at_dir0 = ar_dir;
		G->vr_at_dir0 = G->ar_dir;
		// if(VR_AT_Classic(c)) { ar_dir = 0; } // (the classic waves: the tests' numbers are theirs)
		t0 = qc::VR_AT_Classic(c) != 0.0f;
		if (t0)
		{
			G->ar_dir = 0.0f;
		}
		// dprint(sprintf("arena: test %g begin (%s director)\n", c, VR_ARENA_DirOn() ? "budget" : "classic"));
		t0 = qc::VR_ARENA_DirOn() != 0.0f;
		if (t0)
		{
			ternary = QSTR(75018, "budget");
		}
		else
		{
			ternary = QSTR(75019, "classic");
		}
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(75017, "arena: test %g begin (%s director)\n"), c, ternary));
		// if(c == 1)
		if (c == 1.0f)
		{
			// VR_AT_Plans();
			qc::VR_AT_Plans();
			// VR_AT_HookCheck();
			qc::VR_AT_HookCheck();
			// VR_AT_End();
			qc::VR_AT_End();
			// return;
			return;
		}
		// if(c == 2) { VR_AT2_Begin(); return; }
		if (c == 2.0f)
		{
			qc::VR_AT2_Begin();
			return;
		}
		// if(c == 3) { VR_AT3_Begin(); return; }
		if (c == 3.0f)
		{
			qc::VR_AT3_Begin();
			return;
		}
		// if(c == 4) { VR_AT4_Begin(); return; }
		if (c == 4.0f)
		{
			qc::VR_AT4_Begin();
			return;
		}
		// if(c == 5) { VR_AT5_Begin(); return; }
		if (c == 5.0f)
		{
			qc::VR_AT5_Begin();
			return;
		}
		// if(c == 6) { VR_AT6_Begin(); return; }
		if (c == 6.0f)
		{
			qc::VR_AT6_Begin();
			return;
		}
		// if(c == 7) { VR_AT7_Begin(); return; }
		if (c == 7.0f)
		{
			qc::VR_AT7_Begin();
			return;
		}
		// if(c == 8) { VR_AT8_Begin(); return; }
		if (c == 8.0f)
		{
			qc::VR_AT8_Begin();
			return;
		}
		// if(c == 9) { VR_AT9_Begin(); return; }
		if (c == 9.0f)
		{
			qc::VR_AT9_Begin();
			return;
		}
		// if(c == 10) { VR_AT10_Begin(); return; }
		if (c == 10.0f)
		{
			qc::VR_AT10_Begin();
			return;
		}
		// if(c == 11) { VR_AT11_Begin(); return; }
		if (c == 11.0f)
		{
			qc::VR_AT11_Begin();
			return;
		}
		// if(c == 12) { VR_AT12_Run(); return; }
		if (c == 12.0f)
		{
			qc::VR_AT12_Run();
			return;
		}
		// if(c == 13) { VR_AT13_Begin(); return; }
		if (c == 13.0f)
		{
			qc::VR_AT13_Begin();
			return;
		}
		// if(c == 14) { VR_AT14_Begin(); return; }
		if (c == 14.0f)
		{
			qc::VR_AT14_Begin();
			return;
		}
		// if(c == 15) { VR_AT15_Begin(); return; }
		if (c == 15.0f)
		{
			qc::VR_AT15_Begin();
			return;
		}
		// if(c == 16) { VR_AT16_Begin(); return; }
		if (c == 16.0f)
		{
			qc::VR_AT16_Begin();
			return;
		}
		// if(c == 17) { VR_AT17_Run(); VR_AT_End(); return; }
		if (c == 17.0f)
		{
			qc::VR_AT17_Run();
			qc::VR_AT_End();
			return;
		}
		// if(c == 18) { return; } // (its frame: once the strip has been)
		if (c == 18.0f)
		{
			return;
		}
		// if(c == 19) { VR_AT19_Begin(); return; }
		if (c == 19.0f)
		{
			qc::VR_AT19_Begin();
			return;
		}
		// if(c == 30) { VR_AT30_Begin(); return; }
		if (c == 30.0f)
		{
			qc::VR_AT30_Begin();
			return;
		}
		// if(c == 31) { VR_AT31_Run(); VR_AT_End(); return; }
		if (c == 31.0f)
		{
			qc::VR_AT31_Run();
			qc::VR_AT_End();
			return;
		}
		// if(c == 32) { VR_AT32_Begin(); return; }
		if (c == 32.0f)
		{
			qc::VR_AT32_Begin();
			return;
		}
		// if(c == 33) { VR_AT33_Run(); VR_AT_End(); return; }
		if (c == 33.0f)
		{
			qc::VR_AT33_Run();
			qc::VR_AT_End();
			return;
		}
		// if(c == 34) { VR_AT34_Run(); VR_AT_End(); return; }
		if (c == 34.0f)
		{
			qc::VR_AT34_Run();
			qc::VR_AT_End();
			return;
		}
		// if(c == 35) { VR_AT35_Begin(); return; }
		if (c == 35.0f)
		{
			qc::VR_AT35_Begin();
			return;
		}
		// if(c == 36) { VR_AT36_Begin(); return; }
		if (c == 36.0f)
		{
			qc::VR_AT36_Begin();
			return;
		}
		// if(c == 37) { VR_AT37_Begin(); return; }
		if (c == 37.0f)
		{
			qc::VR_AT37_Begin();
			return;
		}
		// if(c == 38) { VR_AT38_Begin(); return; }
		if (c == 38.0f)
		{
			qc::VR_AT38_Begin();
			return;
		}
		// if(c == 39) { VR_AT39_Begin(); return; }
		if (c == 39.0f)
		{
			qc::VR_AT39_Begin();
			return;
		}
		// if(c == 40) { VR_AT40_Begin(); return; }
		if (c == 40.0f)
		{
			qc::VR_AT40_Begin();
			return;
		}
		// if(c == 41) { VR_AT41_Begin(); return; }
		if (c == 41.0f)
		{
			qc::VR_AT41_Begin();
			return;
		}
		// if(c == 42) { VR_AT42_Begin(); return; }
		if (c == 42.0f)
		{
			qc::VR_AT42_Begin();
			return;
		}
		// if(c == 43) { VR_AT43_Begin(); return; }
		if (c == 43.0f)
		{
			qc::VR_AT43_Begin();
			return;
		}
		// VR_AT_Check(FALSE, "no such arena test");
		qc::VR_AT_Check(G->cVR_OffHand, QSTR(75020, "no such arena test"));
		// VR_AT_End();
		qc::VR_AT_End();
		// return;
		return;
	}
	// if(vr_at_case != c) { return; } // (a different case asked for while one runs: the running one finishes)
	if (G->vr_at_case != c)
	{
		return;
	}
	// if(time > vr_at_until)
	if (G->time > G->vr_at_until)
	{
		// VR_AT_Check(FALSE, "the test timed out");
		qc::VR_AT_Check(G->cVR_OffHand, QSTR(75021, "the test timed out"));
		// VR_AT_End();
		qc::VR_AT_End();
		// return;
		return;
	}
	// if(vr_at_case == 2) { VR_AT2_Frame(); return; }
	if (G->vr_at_case == 2.0f)
	{
		qc::VR_AT2_Frame();
		return;
	}
	// if(vr_at_case == 3) { VR_AT3_Frame(); return; }
	if (G->vr_at_case == 3.0f)
	{
		qc::VR_AT3_Frame();
		return;
	}
	// if(vr_at_case == 4) { VR_AT4_Frame(); return; }
	if (G->vr_at_case == 4.0f)
	{
		qc::VR_AT4_Frame();
		return;
	}
	// if(vr_at_case == 5) { VR_AT5_Frame(); return; }
	if (G->vr_at_case == 5.0f)
	{
		qc::VR_AT5_Frame();
		return;
	}
	// if(vr_at_case == 6) { VR_AT6_Frame(); return; }
	if (G->vr_at_case == 6.0f)
	{
		qc::VR_AT6_Frame();
		return;
	}
	// if(vr_at_case == 7) { VR_AT7_Frame(); return; }
	if (G->vr_at_case == 7.0f)
	{
		qc::VR_AT7_Frame();
		return;
	}
	// if(vr_at_case == 8) { VR_AT8_Frame(); return; }
	if (G->vr_at_case == 8.0f)
	{
		qc::VR_AT8_Frame();
		return;
	}
	// if(vr_at_case == 9) { VR_AT9_Frame(); return; }
	if (G->vr_at_case == 9.0f)
	{
		qc::VR_AT9_Frame();
		return;
	}
	// if(vr_at_case == 10) { VR_AT10_Frame(); return; }
	if (G->vr_at_case == 10.0f)
	{
		qc::VR_AT10_Frame();
		return;
	}
	// if(vr_at_case == 11) { VR_AT11_Frame(); return; }
	if (G->vr_at_case == 11.0f)
	{
		qc::VR_AT11_Frame();
		return;
	}
	// if(vr_at_case == 12) { VR_AT12_Frame(); return; }
	if (G->vr_at_case == 12.0f)
	{
		qc::VR_AT12_Frame();
		return;
	}
	// if(vr_at_case == 13) { VR_AT13_Frame(); return; }
	if (G->vr_at_case == 13.0f)
	{
		qc::VR_AT13_Frame();
		return;
	}
	// if(vr_at_case == 14) { VR_AT14_Frame(); return; }
	if (G->vr_at_case == 14.0f)
	{
		qc::VR_AT14_Frame();
		return;
	}
	// if(vr_at_case == 15) { VR_AT15_Frame(); return; }
	if (G->vr_at_case == 15.0f)
	{
		qc::VR_AT15_Frame();
		return;
	}
	// if(vr_at_case == 16) { VR_AT16_Frame(); return; }
	if (G->vr_at_case == 16.0f)
	{
		qc::VR_AT16_Frame();
		return;
	}
	// if(vr_at_case == 18) { VR_AT18_Frame(); return; }
	if (G->vr_at_case == 18.0f)
	{
		qc::VR_AT18_Frame();
		return;
	}
	// if(vr_at_case == 19) { VR_AT19_Frame(); return; }
	if (G->vr_at_case == 19.0f)
	{
		qc::VR_AT19_Frame();
		return;
	}
	// if(vr_at_case == 30) { VR_AT30_Frame(); return; }
	if (G->vr_at_case == 30.0f)
	{
		qc::VR_AT30_Frame();
		return;
	}
	// if(vr_at_case == 32) { VR_AT32_Frame(); return; }
	if (G->vr_at_case == 32.0f)
	{
		qc::VR_AT32_Frame();
		return;
	}
	// if(vr_at_case == 35) { VR_AT35_Frame(); return; }
	if (G->vr_at_case == 35.0f)
	{
		qc::VR_AT35_Frame();
		return;
	}
	// if(vr_at_case == 36) { VR_AT36_Frame(); return; }
	if (G->vr_at_case == 36.0f)
	{
		qc::VR_AT36_Frame();
		return;
	}
	// if(vr_at_case == 37) { VR_AT37_Frame(); return; }
	if (G->vr_at_case == 37.0f)
	{
		qc::VR_AT37_Frame();
		return;
	}
	// if(vr_at_case == 38) { VR_AT38_Frame(); return; }
	if (G->vr_at_case == 38.0f)
	{
		qc::VR_AT38_Frame();
		return;
	}
	// if(vr_at_case == 39) { VR_AT39_Frame(); return; }
	if (G->vr_at_case == 39.0f)
	{
		qc::VR_AT39_Frame();
		return;
	}
	// if(vr_at_case == 40) { VR_AT40_Frame(); return; }
	if (G->vr_at_case == 40.0f)
	{
		qc::VR_AT40_Frame();
		return;
	}
	// if(vr_at_case == 41) { VR_AT41_Frame(); return; }
	if (G->vr_at_case == 41.0f)
	{
		qc::VR_AT41_Frame();
		return;
	}
	// if(vr_at_case == 42) { VR_AT42_Frame(); return; }
	if (G->vr_at_case == 42.0f)
	{
		qc::VR_AT42_Frame();
		return;
	}
	// if(vr_at_case == 43) { VR_AT43_Frame(); return; }
	if (G->vr_at_case == 43.0f)
	{
		qc::VR_AT43_Frame();
		return;
	}
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_VR_AT_CVARS ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_VR_AT_CVARS (F(OFS_PARM0));
}
void ArraySet_vr_at_keep ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_vr_at_keep (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArrayGet_vr_at_keep ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_vr_at_keep (F(OFS_PARM0));
}
void ArraySet_vr_at12_first ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_vr_at12_first (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArraySet_vr_at12_ntr ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_vr_at12_ntr (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArraySet_vr_at12_npool ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_vr_at12_npool (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArraySet_vr_at12_cnt ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_vr_at12_cnt (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArrayGet_vr_at12_cnt ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_vr_at12_cnt (F(OFS_PARM0));
}
void ArrayGet_vr_at12_first ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_vr_at12_first (F(OFS_PARM0));
}
void ArrayGet_vr_at12_npool ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_vr_at12_npool (F(OFS_PARM0));
}
void ArrayGet_vr_at12_ntr ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_vr_at12_ntr (F(OFS_PARM0));
}
void ArraySet_vr_at15_pick ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_vr_at15_pick (F(OFS_PARM0), QV(OFS_PARM1));
	QCPP_DONEG();
}
void ArrayGet_vr_at15_pick ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_vr_at15_pick (F(OFS_PARM0));
}
void ArraySet_at32_plan ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_at32_plan (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArraySet_at32_seen ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_at32_seen (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArrayGet_at32_plan ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_at32_plan (F(OFS_PARM0));
}
void ArrayGet_at32_seen ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_at32_seen (F(OFS_PARM0));
}
void ArraySet_at36_sum_level ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_at36_sum_level (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArraySet_at36_sum_arrive ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_at36_sum_arrive (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArraySet_at36_sum_stall ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_at36_sum_stall (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArraySet_at36_capped ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_at36_capped (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArraySet_at36_nolevel ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_at36_nolevel (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArrayGet_at36_sum_level ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_at36_sum_level (F(OFS_PARM0));
}
void ArrayGet_at36_sum_arrive ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_at36_sum_arrive (F(OFS_PARM0));
}
void ArrayGet_at36_sum_stall ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_at36_sum_stall (F(OFS_PARM0));
}
void ArrayGet_at36_capped ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_at36_capped (F(OFS_PARM0));
}
void ArrayGet_at36_nolevel ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_at36_nolevel (F(OFS_PARM0));
}
void ArraySet_at41_sum_level ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_at41_sum_level (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArraySet_at41_sum_arrive ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_at41_sum_arrive (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArraySet_at41_sum_stall ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_at41_sum_stall (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArraySet_at41_capped ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_at41_capped (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArrayGet_at41_sum_level ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_at41_sum_level (F(OFS_PARM0));
}
void ArrayGet_at41_sum_arrive ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_at41_sum_arrive (F(OFS_PARM0));
}
void ArrayGet_at41_sum_stall ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_at41_sum_stall (F(OFS_PARM0));
}
void ArrayGet_at41_capped ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_at41_capped (F(OFS_PARM0));
}
void ArraySet_vr_at42_wid ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_vr_at42_wid (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArraySet_vr_at42_g ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_vr_at42_g (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void ArrayGet_vr_at42_g ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_vr_at42_g (F(OFS_PARM0));
}
void ArrayGet_vr_at42_wid ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_vr_at42_wid (F(OFS_PARM0));
}
void ArraySet_vr_at42_at ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_vr_at42_at (F(OFS_PARM0), QV(OFS_PARM1));
	QCPP_DONEG();
}
void ArrayGet_vr_at42_at ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_vr_at42_at (F(OFS_PARM0));
}
void VR_AT_Save ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT_Save ();
	QCPP_DONEG();
}
void VR_AT_Restore ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT_Restore ();
	QCPP_DONEG();
}
void VR_AT_SetSkill ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT_SetSkill (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AT_SetDefaults ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT_SetDefaults ();
	QCPP_DONEG();
}
void VR_AT_Check ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT_Check (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_AT_Classic ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT_Classic (F(OFS_PARM0));
}
void VR_AT_DirBack ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT_DirBack ();
	QCPP_DONEG();
}
void VR_AT_End ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT_End ();
	QCPP_DONEG();
}
void VR_AT_CountKind ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT_CountKind (F(OFS_PARM0));
}
void VR_AT_IsHumanoid ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT_IsHumanoid (F(OFS_PARM0));
}
void VR_AT_HumanoidMaxTier ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT_HumanoidMaxTier ();
}
void VR_AT_HumanoidCount ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT_HumanoidCount ();
}
void VR_AT_BossCount ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT_BossCount ();
}
void VR_AT_GunCount ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT_GunCount (F(OFS_PARM0));
}
void VR_AT_OffSchedule ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT_OffSchedule (F(OFS_PARM0));
}
void VR_AT_GunSum ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT_GunSum ();
}
void VR_AT_Plans ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT_Plans ();
	QCPP_DONEG();
}
void VR_AT_InUse ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT_InUse (I(OFS_PARM0));
}
void VR_AT_HookCheck ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT_HookCheck ();
	QCPP_DONEG();
}
void VR_AT2_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT2_Begin ();
	QCPP_DONEG();
}
void VR_AT_KillOne ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT_KillOne (F(OFS_PARM0));
}
void VR_AT2_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT2_Frame ();
	QCPP_DONEG();
}
void VR_AT3_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT3_Begin ();
	QCPP_DONEG();
}
void VR_AT3_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT3_Frame ();
	QCPP_DONEG();
}
void VR_AT_FloorUnder ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT_FloorUnder (QV(OFS_PARM0));
}
void VR_AT4_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT4_Begin ();
	QCPP_DONEG();
}
void VR_AT4_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT4_Frame ();
	QCPP_DONEG();
}
void VR_AT5_Factor ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT5_Factor ();
}
void VR_AT5_FactorAt ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT5_FactorAt (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), I(OFS_PARM4));
	QCPP_DONEG();
}
void VR_AT5_PlanSize ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT5_PlanSize (F(OFS_PARM0));
}
void VR_AT5_PlanSizes ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT5_PlanSizes (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4), I(OFS_PARM5));
	QCPP_DONEG();
}
void VR_AT5_Caps ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT5_Caps (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
	QCPP_DONEG();
}
void VR_AT5_Gate ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT5_Gate (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4), I(OFS_PARM5));
	QCPP_DONEG();
}
void VR_AT5_Unarmed ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT5_Unarmed ();
}
void VR_AT5_Early ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT5_Early ();
	QCPP_DONEG();
}
void VR_AT5_Bestiary ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT5_Bestiary ();
	QCPP_DONEG();
}
void VR_AT5_ObeyGates ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT5_ObeyGates (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AT5_PlanBosses ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT5_PlanBosses (F(OFS_PARM0));
}
void VR_AT5_BossPlan ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT5_BossPlan (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), I(OFS_PARM3));
	QCPP_DONEG();
}
void VR_AT5_Bosses ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT5_Bosses ();
	QCPP_DONEG();
}
void VR_AT5_ArmourGap ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT5_ArmourGap ();
}
void VR_AT5_OfferDupes ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT5_OfferDupes (F(OFS_PARM0));
}
void VR_AT5_Supplies ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT5_Supplies ();
	QCPP_DONEG();
}
void VR_AT5_BossWave ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT5_BossWave ();
	QCPP_DONEG();
}
void VR_AT5_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT5_Frame ();
	QCPP_DONEG();
}
void VR_AT5_Scaling ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT5_Scaling ();
	QCPP_DONEG();
}
void VR_AT5_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT5_Begin ();
	QCPP_DONEG();
}
void VR_AT_LyingBodies ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT_LyingBodies ();
}
void VR_AT_FoeGuns ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT_FoeGuns ();
}
void VR_AT_Live ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT_Live (I(OFS_PARM0));
}
void VR_AT6_Edicts ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT6_Edicts ();
}
void VR_AT6_CountClass ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT6_CountClass (I(OFS_PARM0));
}
void VR_AT6_Drops ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT6_Drops ();
}
void VR_AT6_Bodies ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT6_Bodies ();
}
void VR_AT6_Stuck ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT6_Stuck ();
}
void VR_AT6_Passing ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT6_Passing (F(OFS_PARM0));
}
void VR_AT_GunBad ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT_GunBad (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_AT_GunScan ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT_GunScan ();
	QCPP_DONEG();
}
void VR_AT6_KillOne ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT6_KillOne (F(OFS_PARM0));
}
void VR_AT6_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT6_Begin ();
	QCPP_DONEG();
}
void VR_AT6_Finish ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT6_Finish ();
	QCPP_DONEG();
}
void VR_AT6_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT6_Frame ();
	QCPP_DONEG();
}
void VR_AT7_Body ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_AT7_Body ();
}
void VR_AT7_Drop ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_AT7_Drop (F(OFS_PARM0), I(OFS_PARM1));
}
void VR_AT7_Gun ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_AT7_Gun (I(OFS_PARM0));
}
void VR_AT7_PutAway ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT7_PutAway (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AT7_Guns ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT7_Guns (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AT7_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT7_Begin ();
	QCPP_DONEG();
}
void VR_AT7_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT7_Frame ();
	QCPP_DONEG();
}
void VR_AT8_Bodies ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT8_Bodies ();
}
void VR_AT8_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT8_Begin ();
	QCPP_DONEG();
}
void VR_AT8_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT8_Frame ();
	QCPP_DONEG();
}
void VR_AT9_Wave ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT9_Wave (F(OFS_PARM0));
}
void VR_AT9_Next ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT9_Next ();
	QCPP_DONEG();
}
void VR_AT9_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT9_Begin ();
	QCPP_DONEG();
}
void VR_AT9_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT9_Frame ();
	QCPP_DONEG();
}
void VR_AT10_Plates ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT10_Plates (F(OFS_PARM0));
}
void VR_AT10_Cell ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT10_Cell (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_AT10_Gates ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT10_Gates ();
	QCPP_DONEG();
}
void VR_AT10_Tables ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT10_Tables (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AT10_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT10_Begin ();
	QCPP_DONEG();
}
void VR_AT10_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT10_Frame ();
	QCPP_DONEG();
}
void VR_AT11_Wid ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT11_Wid (F(OFS_PARM0));
}
void VR_AT11_Name ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_AT11_Name (F(OFS_PARM0));
}
void VR_AT11_Lying ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT11_Lying (F(OFS_PARM0));
}
void VR_AT11_Clear ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT11_Clear (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AT11_Foe ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_AT11_Foe (QV(OFS_PARM0));
}
void VR_AT11_Eligible ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT11_Eligible (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AT11_Drops ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT11_Drops (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AT11_Plans ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT11_Plans ();
	QCPP_DONEG();
}
void VR_AT11_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT11_Begin ();
	QCPP_DONEG();
}
void VR_AT11_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT11_Frame ();
	QCPP_DONEG();
}
void VR_AT12_SkillBegin ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT12_SkillBegin (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AT12_Count ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT12_Count ();
	QCPP_DONEG();
}
void VR_AT12_Seed ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT12_Seed (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_AT12_Finish ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT12_Finish (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AT12_SkillAt ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT12_SkillAt (F(OFS_PARM0));
}
void VR_AT12_Run ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT12_Run ();
	QCPP_DONEG();
}
void VR_AT12_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT12_Frame ();
	QCPP_DONEG();
}
void VR_AT13_Wave ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT13_Wave (F(OFS_PARM0));
}
void VR_AT13_Blocker ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_AT13_Blocker (QV(OFS_PARM0));
}
void VR_AT13_Next ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT13_Next ();
	QCPP_DONEG();
}
void VR_AT13_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT13_Begin ();
	QCPP_DONEG();
}
void VR_AT13_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT13_Frame ();
	QCPP_DONEG();
}
void VR_AT14_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT14_Begin ();
	QCPP_DONEG();
}
void VR_AT14_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT14_Frame ();
	QCPP_DONEG();
}
void VR_AT15_Picks ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT15_Picks (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_AT15_OnPlace ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT15_OnPlace (QV(OFS_PARM0));
}
void VR_AT15_Places ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT15_Places ();
	QCPP_DONEG();
}
void VR_AT15_Clear ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT15_Clear ();
	QCPP_DONEG();
}
void VR_AT15_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT15_Begin ();
	QCPP_DONEG();
}
void VR_AT15_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT15_Frame ();
	QCPP_DONEG();
}
void VR_AT16_Marks ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT16_Marks (F(OFS_PARM0));
}
void VR_AT16_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT16_Begin ();
	QCPP_DONEG();
}
void VR_AT16_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT16_Frame ();
	QCPP_DONEG();
}
void VR_AT17_Wall ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT17_Wall (QV(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2), QV(OFS_PARM3), I(OFS_PARM4));
	QCPP_DONEG();
}
void VR_AT17_Run ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT17_Run ();
	QCPP_DONEG();
}
void VR_AT18_Check ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT18_Check ();
	QCPP_DONEG();
}
void VR_AT18_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT18_Frame ();
	QCPP_DONEG();
}
void VR_AT19_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT19_Begin ();
	QCPP_DONEG();
}
void VR_AT19_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT19_Frame ();
	QCPP_DONEG();
}
void VR_AT30_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT30_Begin ();
	QCPP_DONEG();
}
void VR_AT30_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT30_Frame ();
	QCPP_DONEG();
}
void VR_AT31_Run ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT31_Run ();
	QCPP_DONEG();
}
void VR_AT32_ClassRow ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT32_ClassRow (I(OFS_PARM0));
}
void VR_AT32_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT32_Begin ();
	QCPP_DONEG();
}
void VR_AT32_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT32_Frame ();
	QCPP_DONEG();
}
void VR_AT33_Run ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT33_Run ();
	QCPP_DONEG();
}
void VR_AT34_Run ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT34_Run ();
	QCPP_DONEG();
}
void VR_AT35_Block ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_AT35_Block (QV(OFS_PARM0), QV(OFS_PARM1));
}
void VR_AT35_Spawn ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT35_Spawn ();
	QCPP_DONEG();
}
void VR_AT35_Next ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT35_Next ();
	QCPP_DONEG();
}
void VR_AT35_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT35_Begin ();
	QCPP_DONEG();
}
void VR_AT35_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT35_Frame ();
	QCPP_DONEG();
}
void VR_AT36_Kind ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT36_Kind (F(OFS_PARM0));
}
void VR_AT36_Floor ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AT36_Floor (F(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VR_AT36_Where ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_AT36_Where (QV(OFS_PARM0));
}
void VR_AT36_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT36_Begin ();
	QCPP_DONEG();
}
void VR_AT36_Spawn ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT36_Spawn ();
	QCPP_DONEG();
}
void VR_AT36_Close ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT36_Close (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AT36_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT36_Frame ();
	QCPP_DONEG();
}
void VR_AT41_Kind ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT41_Kind (F(OFS_PARM0));
}
void VR_AT41_Turn ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AT41_Turn (QV(OFS_PARM0), F(OFS_PARM1));
	QSETV(OFS_RETURN, r);
}
void VR_AT41_Top ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AT41_Top (F(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VR_AT41_Floor ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AT41_Floor (F(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VR_AT41_SkipKinds ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT41_SkipKinds ();
}
void VR_AT41_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT41_Begin ();
	QCPP_DONEG();
}
void VR_AT41_Spawn ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT41_Spawn ();
	QCPP_DONEG();
}
void VR_AT41_Close ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT41_Close (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AT41_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT41_Frame ();
	QCPP_DONEG();
}
void VR_AT43_Crate ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT43_Crate (QV(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_AT43_Clear ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT43_Clear ();
	QCPP_DONEG();
}
void VR_AT43_Pile ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT43_Pile ();
	QCPP_DONEG();
}
void VR_AT43_Props ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT43_Props ();
	QCPP_DONEG();
}
void VR_AT43_Marks ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT43_Marks ();
}
void VR_AT43_Spawn ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT43_Spawn ();
	QCPP_DONEG();
}
void VR_AT43_Close ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT43_Close (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AT43_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT43_Begin ();
	QCPP_DONEG();
}
void VR_AT43_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT43_Frame ();
	QCPP_DONEG();
}
void VR_Infect_TestOne ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Infect_TestOne (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_AT37_Hold ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT37_Hold (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
	QCPP_DONEG();
}
void VR_AT37_Row ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT37_Row (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AT38_Board ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_AT38_Board ();
}
void VR_AT38_Text ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_AT38_Text (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4), F(OFS_PARM5));
}
void VR_AT38_Fight ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_AT38_Fight (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
}
void VR_AT38_Read ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT38_Read (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
}
void VR_AT38_Wave ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT38_Wave ();
}
void VR_AT38_Mid ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT38_Mid ();
}
void VR_AT38_Time ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT38_Time ();
}
void VR_AT38_Score ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT38_Score ();
}
void VR_AT38_Bar ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT38_Bar ();
}
void VR_AT38_Keep ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT38_Keep ();
	QCPP_DONEG();
}
void VR_AT38_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT38_Begin ();
	QCPP_DONEG();
}
void VR_AT38_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT38_Frame ();
	QCPP_DONEG();
}
void VR_AT37_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT37_Begin ();
	QCPP_DONEG();
}
void VR_AT37_Finish ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT37_Finish ();
	QCPP_DONEG();
}
void VR_AT37_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT37_Frame ();
	QCPP_DONEG();
}
void VR_AT39_Read ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT39_Read (F(OFS_PARM0));
}
void VR_AT39_Hand ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT39_Hand (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AT39_Shown ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT39_Shown (I(OFS_PARM0));
}
void VR_AT39_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT39_Begin ();
	QCPP_DONEG();
}
void VR_AT39_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT39_Frame ();
	QCPP_DONEG();
}
void VR_AT42_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT42_Begin ();
	QCPP_DONEG();
}
void VR_AT42_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT42_Frame ();
	QCPP_DONEG();
}
void VR_AT40_Next ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AT40_Next ();
}
void VR_AT40_ClearDrops ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT40_ClearDrops ();
	QCPP_DONEG();
}
void VR_AT40_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT40_Begin ();
	QCPP_DONEG();
}
void VR_AT40_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AT40_Frame ();
	QCPP_DONEG();
}
void VR_ARENA_Test_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_ARENA_Test_Frame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
