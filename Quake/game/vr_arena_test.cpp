// vr_arena_test.cpp -- the game code of QuakeC's vr_arena_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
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
#include "vr/vr_host_status.h" // (VR_ArenaNoSave)
#include "Zancle/Math/Fmin.hpp" // (za::fmin: the t6 drops probe)
#include "vr/vr_weapon_ids.h"
#include "vr/vr_agpose_shared.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int VR_INFECT_ROWS_ = 22171;
constexpr int VR_WAVE_KINDS_ = 38256;
constexpr int VR_AT_CVARS_ = 45444;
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
constexpr int FoundTarget = 629;
constexpr int PlaceItem = 803;
constexpr int BackpackTouch = 875;
constexpr int SUB_Null = 879;
constexpr int wpnthrow_handtouch = 3022;
constexpr int VR_EnemyWeapons_FadeThink = 3536;
} // namespace fnum
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;

// arenafix: hand-written check texts (an engine string points at them until the map changes: file scope)
char vr_at11_fallen_msg[192];
char vr_at6_drops_msg[256];
char vr_at10_boss_msg[256];
} // namespace

namespace qc
{


// vr_arena_test.qc:132
void VR_AT_Save ()
{
	QCPP_FN (VR_AT_Save);
	// for(i = 0; i < VR_AT_NCVARS; i++) { vr_at_keep[i] = cvar(VR_AT_CVARS[i].name); }
	float i = 0.0f;
	while (frame.turn () && (i < qk::VR_AT_NCVARS))
	{
		game::ref (G->vr_at_keep, i) = bi::cvar (Str (QI (F (g::VR_AT_CVARS_ + game::arrayIndex (i * 2.0f, 72)))));
		i = i + 1.0f;
	}
}

// vr_arena_test.qc:138
void VR_AT_Restore ()
{
	QCPP_FN (VR_AT_Restore);
	// for(i = 0; i < VR_AT_NCVARS; i++) { cvar_set(VR_AT_CVARS[i].name, ftos(vr_at_keep[i])); }
	float i = 0.0f;
	while (frame.turn () && (i < qk::VR_AT_NCVARS))
	{
		int t90 = I (g::VR_AT_CVARS_ + game::arrayIndex (i * 2.0f, 72));
		float t0 = QF (t90);
		bi::cvar_set (Str (QI (t0)), Str (QI (bi::ftos (game::at (G->vr_at_keep, i)).bits ())));
		i = i + 1.0f;
	}
}

// vr_arena_test.qc:146
void VR_AT_SetSkill (float xSkill)
{
	QCPP_FN (VR_AT_SetSkill);
	bi::cvar_set (QS ("skill"), Str (QI (bi::ftos (xSkill).bits ())));
	G->skill = xSkill;
}

// vr_arena_test.qc:153
void VR_AT_SetDefaults ()
{
	QCPP_FN (VR_AT_SetDefaults);
	float i = 0.0f;
	while (frame.turn () && (i < qk::VR_AT_NCVARS))
	{
		// if(VR_AT_CVARS[i].value != "") { cvar_set(VR_AT_CVARS[i].name, VR_AT_CVARS[i].value); }
		if (QCPP_SNE (I (g::VR_AT_CVARS_ + game::arrayIndex ((i * 2.0f) + 1.0f, 72)), QS ("")))
		{
			int t90 = I (g::VR_AT_CVARS_ + game::arrayIndex (i * 2.0f, 72));
			F (OFS_PARM0) = (i * 2.0f) + 1.0f;
			bi::cvar_set (Str (t90), Str (I (g::VR_AT_CVARS_ + game::arrayIndex (F (OFS_PARM0), 72))));
		}
		i = i + 1.0f;
	}
	// (Normal, where the skill's factor is exactly 1: every family's own numbers mean the cvars)
	qc::VR_AT_SetSkill (1.0f);
}

// vr_arena_test.qc:162
void VR_AT_Check (float ok, Str what)
{
	const FnFrame frame (fnum::VR_AT_Check);
	// void(float ok, string what) VR_AT_Check = { VR_Test_Check(ok, what); }; // (`arena: FAIL <what>`)
	qc::VR_Test_Check (ok, what);
}

// vr_arena_test.qc:167
float VR_AT_Classic (float c)
{
	const FnFrame frame (fnum::VR_AT_Classic);
	// float(float c) VR_AT_Classic = { return c != 6 && c != 42; } (44: vr_arena_coop_test.cpp)
	return (c != 6.0f) && (c != 42.0f) && (c != 44.0f) && (c != 46.0f);
}

// vr_arena_test.qc:168
void VR_AT_DirBack ()
{
	QCPP_FN (VR_AT_DirBack);
	// void() VR_AT_DirBack = { ar_dir = vr_at_dir0; }
	G->ar_dir = G->vr_at_dir0;
}

// vr_arena_test.qc:171
void VR_AT_End ()
{
	QCPP_FN (VR_AT_End);
	bi::sprintf (QS ("test %g over:"), G->vr_at_case);
	qc::VR_Test_VerdictPart (Str (QI (F (OFS_RETURN))));
	qc::VR_AT_Restore ();
	qc::VR_AT_DirBack ();
	qc::VR_AT_SetSkill (G->vr_at_skill0);
	bi::cvar_set (QS ("vr_arena_test"), QS ("0"));
	G->vr_at_case = 0.0f;
}

// vr_arena_test.qc:185
float VR_AT_CountKind (float xKind)
{
	QCPP_FN (VR_AT_CountKind);
	float n = 0.0f;
	float i = 0.0f;
	while (frame.turn () && (i < G->ar_plan_n))
	{
		if (game::at (G->ar_plan_kind, i) == xKind)
		{
			n = n + 1.0f;
		}
		i = i + 1.0f;
	}
	return n;
}

// vr_arena_test.qc:192
float VR_AT_IsHumanoid (float xKind)
{
	QCPP_FN (VR_AT_IsHumanoid);
	// float(float xKind) VR_AT_IsHumanoid = { return xKind == AR_SP_GRUNT || xKind == AR_SP_ENFORCER; }
	return (xKind == qk::AR_SP_GRUNT) || (xKind == qk::AR_SP_ENFORCER);
}

// vr_arena_test.qc:196
float VR_AT_HumanoidMaxTier ()
{
	QCPP_FN (VR_AT_HumanoidMaxTier);
	float m = 0.0f;
	float i = 0.0f;
	while (frame.turn () && (i < G->ar_plan_n))
	{
		if (!QI (qc::VR_AT_IsHumanoid (game::at (G->ar_plan_kind, i))))
		{
		}
		else
		{
			float t0 = game::at (G->ar_plan_kind, i);
			float t90 = game::at (G->ar_plan_gun, i);
			float t = qc::VR_ARENA_WeaponTier (t0, t90);
			if (t > m)
			{
				m = t;
			}
		}
		i = i + 1.0f;
	}
	return m;
}

// vr_arena_test.qc:209
float VR_AT_HumanoidCount ()
{
	QCPP_FN (VR_AT_HumanoidCount);
	float n = 0.0f;
	float i = 0.0f;
	while (frame.turn () && (i < G->ar_plan_n))
	{
		float t90 = game::at (G->ar_plan_kind, i);
		if (t90 == qk::AR_SP_GRUNT)
		{
			n = n + 1.0f;
		}
		i = i + 1.0f;
	}
	return n;
}

// vr_arena_test.qc:217
float VR_AT_BossCount ()
{
	QCPP_FN (VR_AT_BossCount);
	float n = 0.0f;
	float i = 0.0f;
	while (frame.turn () && (i < G->ar_plan_n))
	{
		if (game::at (G->ar_plan_boss, i) != 0.0f)
		{
			n = n + 1.0f;
		}
		i = i + 1.0f;
	}
	return n;
}

// vr_arena_test.qc:226
float VR_AT_GunCount (float xWid)
{
	QCPP_FN (VR_AT_GunCount);
	float n = 0.0f;
	float j = 0.0f;
	while (frame.turn () && (j < G->ar_plan_n))
	{
		float t0 = qc::VR_AT_IsHumanoid (game::at (G->ar_plan_kind, j));
		bool t1 = (t0 != 0.0f) && !game::at (G->ar_plan_boss, j);
		if (t0 && t1 && (game::at (G->ar_plan_gun, j) == xWid))
		{
			n = n + 1.0f;
		}
		j = j + 1.0f;
	}
	return n;
}

// vr_arena_test.qc:251
float VR_AT_OffSchedule (float xWave)
{
	QCPP_FN (VR_AT_OffSchedule);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	float bad = 0.0f;
	float j = 0.0f;
	while (frame.turn () && (j < G->ar_plan_n))
	{
		bool t0 = !qc::VR_AT_IsHumanoid ((F (OFS_RETURN) = game::at (G->ar_plan_kind, j)));
		if (!t0)
		{
			F (OFS_RETURN) = game::at (G->ar_plan_boss, j);
		}
		t0 = t0 || F (OFS_RETURN);
		if (!t0)
		{
			t1 = game::at (G->ar_plan_gun, j) == qk::AR_FIST;
		}
		if (t0 || t1)
		{
		}
		else
		{
			t0 = xWave == 2.0f;
			if (t0)
			{
				t1 = game::at (G->ar_plan_gun, j) == WID_NAILPISTOL;
			}
			if (t0 && t1)
			{
			}
			else
			{
				float ok = 0.0f;
				float i = qc::VR_ARENA_GunRow (game::at (G->ar_plan_gun, j));
				t0 = i >= 0.0f;
				if (t0)
				{
					t1 = xWave >= qc::VR_ARENA_GunEligible (i);
				}
				if (t0 && t1)
				{
					ok = 1.0f;
				}
				if (!QI (ok))
				{
					bad = bad + 1.0f;
				}
			}
		}
		j = j + 1.0f;
	}
	return bad;
}

// vr_arena_test.qc:268
float VR_AT_GunSum ()
{
	QCPP_FN (VR_AT_GunSum);
	float s = 0.0f;
	float i = 0.0f;
	while (frame.turn () && (i < G->ar_plan_n))
	{
		s = s + (game::at (G->ar_plan_gun, i) * (i + 1.0f));
		i = i + 1.0f;
	}
	return s;
}

// vr_arena_test.qc:276
void VR_AT_Plans ()
{
	QCPP_FN (VR_AT_Plans);
	qc::VR_ARENA_Plan (1.0f);
	bool t1 = G->ar_plan_n <= 2.0f;
	qc::VR_AT_Check (float ((G->ar_plan_n >= 1.0f) && t1), QS ("wave 1 size"));
	F (OFS_RETURN) = qc::VR_AT_HumanoidCount ();
	qc::VR_AT_Check (float (F (OFS_RETURN) == G->ar_plan_n), QS ("wave 1 is grunts only"));
	float i = 0.0f;
	while (frame.turn () && (i < G->ar_plan_n))
	{
		F (OFS_RETURN) = game::at (G->ar_plan_gun, i);
		qc::VR_AT_Check (float (F (OFS_RETURN) == qk::AR_FIST), QS ("wave 1 unarmed"));
		i = i + 1.0f;
	}
	qc::VR_AT_Check (float (qc::VR_AT_BossCount () == 0.0f), QS ("wave 1 has no boss"));
	qc::VR_ARENA_Plan (2.0f);
	qc::VR_AT_Check (float (G->ar_plan_n == 2.0f), QS ("wave 2 size"));
	float fists = 0.0f;
	float nailp = 0.0f;
	i = 0.0f;
	while (frame.turn () && (i < G->ar_plan_n))
	{
		F (OFS_RETURN) = game::at (G->ar_plan_gun, i);
		if (F (OFS_RETURN) == qk::AR_FIST)
		{
			fists = fists + 1.0f;
		}
		if (game::at (G->ar_plan_gun, i) == WID_NAILPISTOL)
		{
			nailp = nailp + 1.0f;
		}
		i = i + 1.0f;
	}
	qc::VR_AT_Check (float (fists == 1.0f), QS ("wave 2 keeps an unarmed grunt"));
	qc::VR_AT_Check (float (nailp == 1.0f), QS ("wave 2 brings a nail pistol"));
	qc::VR_AT_Check (float (qc::VR_AT_HumanoidMaxTier () == 1.0f), QS ("wave 2 stays on the first rung"));
	qc::VR_ARENA_Plan (3.0f);
	qc::VR_AT_Check (float ((qc::VR_AT_HumanoidCount () >= 3.0f) && (qc::VR_AT_HumanoidCount () <= 4.0f)),
	                 QS ("wave 3 grunt count"));
	qc::VR_AT_Check (float (qc::VR_AT_CountKind (qk::AR_SP_ZOMBIE) == 1.0f), QS ("wave 3 brings a zombie"));
	qc::VR_AT_Check (float ((qc::VR_AT_GunCount (WID_SUPER_SHOTGUN) == 1.0f) &&
	                        (qc::VR_AT_HumanoidMaxTier () <= 2.0f) && (qc::VR_AT_OffSchedule (3.0f) == 0.0f)),
	                 QS ("wave 3 brings one super shotgun, the rest the bottom rungs"));
	qc::VR_ARENA_Plan (4.0f);
	qc::VR_AT_Check (float (qc::VR_AT_CountKind (qk::AR_SP_KNIGHT) == 1.0f), QS ("wave 4 brings a knight"));
	qc::VR_AT_Check (float (qc::VR_AT_HumanoidCount () == 4.0f), QS ("wave 4 grunt count"));
	qc::VR_AT_Check (float ((qc::VR_AT_GunCount (WID_SUPER_SHOTGUN) == 1.0f) &&
	                        (qc::VR_AT_GunCount (WID_NAILGUN) == 0.0f) && (qc::VR_AT_OffSchedule (4.0f) == 0.0f)),
	                 QS ("wave 4 brings one super shotgun again, no nailgun yet"));
	qc::VR_AT_Check (float ((qc::VR_AT_CountKind (qk::AR_SP_OGRE) == 0.0f) && (qc::VR_AT_CountKind (qk::AR_SP_FIEND) == 0.0f) &&
	                        (qc::VR_AT_CountKind (qk::AR_SP_HKNIGHT) == 0.0f) &&
	                        (qc::VR_AT_CountKind (qk::AR_SP_DOG) == 0.0f)),
	                 QS ("wave 4 monster mix"));
	qc::VR_ARENA_Plan (5.0f);
	qc::VR_AT_Check (float (qc::VR_AT_BossCount () == 1.0f), QS ("wave 5 has one boss"));
	qc::VR_AT_Check (float (G->ar_plan_boss[0] && (G->ar_plan_kind[0] == qk::AR_SP_ENFORCER)),
	                 QS ("wave 5's boss is an enforcer"));
	qc::VR_AT_Check (float (G->ar_plan_tier[0] == 1.0f), QS ("wave 5's boss holds a first rung gun"));
	qc::VR_AT_Check (float (qc::VR_ARENA_KillScore (G->ar_plan_tier[0], 1.0f) == 400.0f),
	                 QS ("a first rung boss is scored four of its rung"));
	qc::VR_AT_Check (float ((qc::VR_AT_GunCount (WID_SUPER_SHOTGUN) == 2.0f) &&
	                        (qc::VR_AT_GunCount (WID_NAILGUN) == 1.0f) && (qc::VR_AT_HumanoidMaxTier () <= 2.0f)),
	                 QS ("wave 5: two super shotguns and the first nailgun, nothing past the second rung"));
	qc::VR_ARENA_Plan (10.0f);
	float t0 = qc::VR_AT_BossCount () == 1.0f;
	t1 = G->ar_plan_kind[0] == qk::AR_SP_OGRE;
	qc::VR_AT_Check (float (t0 && t1), QS ("wave 10's boss is an ogre"));
	qc::VR_AT_Check (float ((qc::VR_AT_GunCount (WID_GRENADE_LAUNCHER) == 1.0f) &&
	                        (qc::VR_AT_GunCount (WID_ROCKET_LAUNCHER) == 0.0f)),
	                 QS ("wave 10 brings the first grenade launcher, no rockets yet"));
	qc::VR_ARENA_Plan (15.0f);
	qc::VR_AT_Check (float ((qc::VR_AT_BossCount () == 1.0f) && (G->ar_plan_kind[0] == qk::AR_SP_OGRE)),
	                 QS ("wave 15's boss is an ogre"));
	qc::VR_ARENA_Plan (20.0f);
	qc::VR_AT_Check (float ((qc::VR_AT_BossCount () == 1.0f) && (G->ar_plan_kind[0] == qk::AR_SP_HKNIGHT)),
	                 QS ("wave 20's boss is a death knight"));
	qc::VR_AT_Check (float (qc::VR_AT_HumanoidMaxTier () <= 3.0f), QS ("wave 20 reaches the third rung"));
	float w = 1.0f;
	while (frame.turn () && (w <= 24.0f))
	{
		qc::VR_ARENA_Plan (w);
		// VR_AT_Check(ar_plan_n >= 1 && ar_plan_n <= AR_PLAN_MAX, "a wave is planned 1 to the cap");
		qc::VR_AT_Check (float ((G->ar_plan_n >= 1.0f) && (G->ar_plan_n <= 40.0f)), QS ("a wave is planned 1 to the cap"));
		qc::VR_AT_Check (float (qc::VR_AT_HumanoidCount () <= 7.0f), QS ("a wave's grunts are capped"));
		qc::VR_AT_Check (float (qc::VR_AT_CountKind (qk::AR_SP_ENFORCER) <= 4.0f), QS ("a wave's enforcers are capped"));
		t0 = qc::VR_AT_OffSchedule (w) == 0.0f;
		bi::sprintf (QS ("wave %g: no gun before the schedule's wave for it"), w);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		if (w < qk::AR_GUN_FIRST)
		{
			qc::VR_AT_Check (float (qc::VR_AT_HumanoidMaxTier () <= 1.0f),
			                 QS ("nothing past the bottom rungs before wave 3"));
		}
		if (w < qk::AR_W_ZOMBIE)
		{
			qc::VR_AT_Check (float (qc::VR_AT_CountKind (qk::AR_SP_ZOMBIE) == 0.0f), QS ("no zombie before wave 2"));
		}
		if (w < 4.0f)
		{
			qc::VR_AT_Check (float (qc::VR_AT_CountKind (qk::AR_SP_KNIGHT) == 0.0f), QS ("no knight before wave 4"));
		}
		if (w < qk::AR_W_DOG)
		{
			qc::VR_AT_Check (float (qc::VR_AT_CountKind (qk::AR_SP_DOG) == 0.0f), QS ("no dog before wave 6"));
		}
		if (w < qk::AR_W_OGRE)
		{
			qc::VR_AT_Check (float (qc::VR_AT_CountKind (qk::AR_SP_OGRE) == 0.0f), QS ("no ogre before wave 8"));
		}
		if (w < qk::AR_W_FIEND)
		{
			qc::VR_AT_Check (float (qc::VR_AT_CountKind (qk::AR_SP_FIEND) == 0.0f), QS ("no fiend before wave 12"));
		}
		if (w < qk::AR_W_HKNIGHT)
		{
			qc::VR_AT_Check (float (qc::VR_AT_CountKind (qk::AR_SP_HKNIGHT) == 0.0f), QS ("no death knight before wave 16"));
		}
		float boss = qc::VR_ARENA_IsBossWave (w);
		qc::VR_AT_Check (float (boss == float (qc::VR_ARENA_Mod (w, 5.0f) == 0.0f)), QS ("the boss cadence"));
		int ternary = boss != 0.0f ? QI (qc::VR_AT_BossCount () == 1.0f) : QI (qc::VR_AT_BossCount () == 0.0f);
		qc::VR_AT_Check (QF (ternary), QS ("one boss on a boss wave"));
		w = w + 1.0f;
	}
	float tier3 = 0.0f;
	w = 19.0f;
	while (frame.turn () && (w <= 24.0f))
	{
		qc::VR_ARENA_Plan (w);
		if (qc::VR_AT_HumanoidMaxTier () == 3.0f)
		{
			tier3 = 1.0f;
		}
		w = w + 1.0f;
	}
	qc::VR_AT_Check (float (tier3 == 1.0f), QS ("the third rung comes once the waves reach it"));
	qc::VR_AT_Check (float (qc::VR_ARENA_KillScore (1.0f, 0.0f) == 100.0f), QS ("a first rung kill is 100"));
	qc::VR_AT_Check (float (qc::VR_ARENA_KillScore (2.0f, 0.0f) == 200.0f), QS ("a second rung kill is 200"));
	qc::VR_AT_Check (float (qc::VR_ARENA_KillScore (3.0f, 0.0f) == 300.0f), QS ("a third rung kill is 300"));
	qc::VR_AT_Check (float (qc::VR_ARENA_KillScore (1.0f, 1.0f) == 400.0f), QS ("a boss kill is four of its tier"));
	qc::VR_AT_Check (float (qc::VR_ARENA_KillScore (3.0f, 1.0f) == 1200.0f), QS ("a third rung boss is 1200"));
	qc::VR_AT_Check (float (qc::VR_ARENA_KillScore (0.0f, 0.0f) == 100.0f), QS ("an unset tier counts as the first rung"));
	qc::VR_AT_Check (float (qc::VR_ARENA_WaveBonus (3.0f) == 750.0f), QS ("a wave clear is 250 times the wave"));
	qc::VR_AT_Check (float (qc::VR_ARENA_MedkitCount (1.0f) == 2.0f), QS ("two medkits after a wave"));
	qc::VR_AT_Check (float (qc::VR_ARENA_MedkitCount (9.0f) == 2.0f), QS ("a wave clear's medkits do not thin out"));
	qc::VR_AT_Check (float (qc::VR_ARENA_ArmourKind (4.0f) == 1.0f), QS ("an armour after every 4 waves"));
	qc::VR_AT_Check (float (qc::VR_ARENA_ArmourKind (5.0f) == 0.0f), QS ("no armour between"));
	qc::VR_AT_Check (float (qc::VR_ARENA_ArmourKind (12.0f) == 2.0f), QS ("the heavier armour from wave 12"));
	qc::VR_AT_Check (float (qc::VR_ARENA_ArmourKind (16.0f) == 1.0f), QS ("the light armour still comes"));
	qc::VR_AT_Check (float (qc::VR_ARENA_WeaponTier (qk::AR_SP_GRUNT, qk::AR_FIST) == 1.0f),
	                 QS ("fists are the first rung"));
	qc::VR_AT_Check (float (qc::VR_ARENA_WeaponTier (qk::AR_SP_GRUNT, WID_SHOTGUN) == 1.0f),
	                 QS ("a shotgun is the first rung"));
	qc::VR_AT_Check (float (qc::VR_ARENA_WeaponTier (qk::AR_SP_GRUNT, WID_NAILPISTOL) == 1.0f),
	                 QS ("a nail pistol is the first rung"));
	qc::VR_AT_Check (float (qc::VR_ARENA_WeaponTier (qk::AR_SP_GRUNT, WID_AXE) == 1.0f), QS ("an axe is the first rung"));
	qc::VR_AT_Check (float (qc::VR_ARENA_WeaponTier (qk::AR_SP_GRUNT, WID_SUPER_SHOTGUN) == 2.0f),
	                 QS ("a super shotgun is the second rung"));
	qc::VR_AT_Check (float (qc::VR_ARENA_WeaponTier (qk::AR_SP_GRUNT, WID_NAILGUN) == 2.0f),
	                 QS ("a nail gun is the second rung"));
	qc::VR_AT_Check (float (qc::VR_ARENA_WeaponTier (qk::AR_SP_GRUNT, WID_LIGHTNING) == 3.0f),
	                 QS ("lightning is the third rung"));
	qc::VR_AT_Check (float (qc::VR_ARENA_WeaponTier (qk::AR_SP_GRUNT, WID_ROCKET_LAUNCHER) == 3.0f),
	                 QS ("a rocket launcher is the third rung"));
	qc::VR_AT_Check (float (qc::VR_ARENA_WeaponTier (qk::AR_SP_OGRE, 0.0f) == 2.0f),
	                 QS ("an ogre is worth the second rung"));
	qc::VR_AT_Check (float (qc::VR_ARENA_WeaponTier (qk::AR_SP_FIEND, 0.0f) == 2.0f),
	                 QS ("a fiend is worth the second rung"));
	qc::VR_AT_Check (float (qc::VR_ARENA_WeaponTier (qk::AR_SP_HKNIGHT, 0.0f) == 3.0f),
	                 QS ("a death knight is worth the third rung"));
	bi::cvar_set (QS ("vr_arena_boss_every"), QS ("0"));
	float anyboss = 0.0f;
	w = 1.0f;
	while (frame.turn () && (w <= 20.0f))
	{
		qc::VR_ARENA_Plan (w);
		if (qc::VR_AT_BossCount () != 0.0f)
		{
			anyboss = 1.0f;
		}
		w = w + 1.0f;
	}
	qc::VR_AT_Check (float (anyboss == 0.0f), QS ("vr_arena_boss_every 0: no boss waves"));
	bi::cvar_set (QS ("vr_arena_boss_every"), QS ("3"));
	qc::VR_ARENA_Plan (3.0f);
	qc::VR_AT_Check (float (qc::VR_AT_BossCount () == 1.0f), QS ("vr_arena_boss_every 3: wave 3 has a boss"));
	qc::VR_ARENA_Plan (4.0f);
	qc::VR_AT_Check (float (qc::VR_AT_BossCount () == 0.0f), QS ("vr_arena_boss_every 3: wave 4 has none"));
	bi::cvar_set (QS ("vr_arena_boss_every"), QS ("5"));
	bi::cvar_set (QS ("vr_arena_score_kill"), QS ("50"));
	qc::VR_AT_Check (float (qc::VR_ARENA_KillScore (2.0f, 0.0f) == 100.0f),
	                 QS ("vr_arena_score_kill 50: a second rung kill is 100"));
	bi::cvar_set (QS ("vr_arena_score_kill"), QS ("100"));
	bi::cvar_set (QS ("vr_arena_medkits_after"), QS ("0"));
	qc::VR_AT_Check (float (qc::VR_ARENA_MedkitCount (3.0f) == 0.0f), QS ("vr_arena_medkits_after 0: no medkits"));
	bi::cvar_set (QS ("vr_arena_medkits_after"), QS ("2"));
	bi::cvar_set (QS ("vr_arena_armor_every"), QS ("0"));
	qc::VR_AT_Check (float (qc::VR_ARENA_ArmourKind (4.0f) == 0.0f), QS ("vr_arena_armor_every 0: no armour"));
	bi::cvar_set (QS ("vr_arena_armor_every"), QS ("4"));
	bi::cvar_set (QS ("vr_arena_seed"), QS ("7"));
	qc::VR_ARENA_Plan (7.0f);
	G->vr_at_a[0] = qc::VR_AT_GunSum ();
	G->vr_at_a[3] = G->ar_plan_n;
	qc::VR_ARENA_Plan (11.0f);
	G->vr_at_a[1] = qc::VR_AT_GunSum ();
	G->vr_at_a[4] = G->ar_plan_n;
	qc::VR_ARENA_Plan (19.0f);
	G->vr_at_a[2] = qc::VR_AT_GunSum ();
	G->vr_at_a[5] = G->ar_plan_n;
	qc::VR_ARENA_Plan (7.0f);
	G->vr_at_b[0] = qc::VR_AT_GunSum ();
	G->vr_at_b[3] = G->ar_plan_n;
	qc::VR_ARENA_Plan (11.0f);
	G->vr_at_b[1] = qc::VR_AT_GunSum ();
	G->vr_at_b[4] = G->ar_plan_n;
	qc::VR_ARENA_Plan (19.0f);
	G->vr_at_b[2] = qc::VR_AT_GunSum ();
	G->vr_at_b[5] = G->ar_plan_n;
	qc::VR_AT_Check (float ((G->vr_at_a[0] == G->vr_at_b[0]) && (G->vr_at_a[1] == G->vr_at_b[1]) &&
	                        (G->vr_at_a[2] == G->vr_at_b[2]) && (G->vr_at_a[3] == G->vr_at_b[3]) &&
	                        (G->vr_at_a[4] == G->vr_at_b[4]) && (G->vr_at_a[5] == G->vr_at_b[5])),
	                 QS ("the same seed draws the same ladder twice"));
	bi::cvar_set (QS ("vr_arena_seed"), QS ("2031"));
	qc::VR_ARENA_Plan (7.0f);
	G->vr_at_b[0] = qc::VR_AT_GunSum ();
	qc::VR_ARENA_Plan (11.0f);
	G->vr_at_b[1] = qc::VR_AT_GunSum ();
	qc::VR_ARENA_Plan (19.0f);
	G->vr_at_b[2] = qc::VR_AT_GunSum ();
	qc::VR_AT_Check (float ((G->vr_at_b[0] != G->vr_at_a[0]) || (G->vr_at_b[1] != G->vr_at_a[1]) ||
	                        (G->vr_at_b[2] != G->vr_at_a[2])),
	                 QS ("another seed draws another ladder"));
	bi::cvar_set (QS ("vr_arena_seed"), QS ("7"));
	qc::VR_ARENA_Plan (13.0f);
	G->vr_at_a[0] = qc::VR_AT_GunSum ();
	float n13 = G->ar_plan_n;
	qc::VR_ARENA_Plan (13.0f);
	float t90 = qc::VR_AT_GunSum ();
	qc::VR_AT_Check (float ((G->vr_at_a[0] == t90) && (n13 == G->ar_plan_n)), QS ("a wave re-planned is the same wave"));
}

// vr_arena_test.qc:454
float VR_AT_InUse (Ent xEnt)
{
	QCPP_FN (VR_AT_InUse);
	int e = bi::findflags (G->world, fld::ar_slot, E (xEnt)->ar_slot).ofs ();
	while (frame.turn () && e)
	{
		if (e == xEnt.ofs ())
		{
			return 1.0f;
		}
		e = bi::findflags (Ent (e), fld::ar_slot, E (xEnt)->ar_slot).ofs ();
	}
	return 0.0f;
}

// vr_arena_test.qc:465
void VR_AT_HookCheck ()
{
	QCPP_FN (VR_AT_HookCheck);
	int save = G->self.ofs ();
	int mgr0 = G->ar_mgr.ofs ();
	float wave0 = G->ar_wave;
	float score0 = G->ar_score;
	float kills0 = G->ar_kills;
	// (the hook's own gate: the arena runs)
	if (!G->ar_mgr)
	{
		G->ar_mgr = Ent (bi::spawn ().ofs ());
	}
	G->ar_wave = 3.0f;
	G->ar_score = 0.0f;
	G->ar_kills = 0.0f;
	int dummy = bi::spawn ().ofs ();
	G->self = Ent (dummy);
	Ent (dummy).set (&qfields::classname, QS ("monster_army"));
	Ent (dummy).set (&qfields::ar_slot, 3.0f);
	Ent (dummy).set (&qfields::ar_tier, 2.0f);
	qc::VR_ARENA_MonsterDie (game::self ());
	qc::VR_AT_Check (float (G->ar_score == 200.0f), QS ("a second rung fall is scored 200"));
	qc::VR_AT_Check (float (G->ar_kills == 1.0f), QS ("a fall is counted once"));
	qc::VR_AT_Check (float (E (dummy)->ar_slot == -3.0f), QS ("the fall's monster stops being counted"));
	qc::VR_AT_Check (float (qc::VR_ARENA_CountAlive () == 0.0f), QS ("a fallen monster is not alive"));
	qc::VR_ARENA_MonsterDie (game::self ());
	qc::VR_AT_Check (float ((G->ar_score == 200.0f) && (G->ar_kills == 1.0f)), QS ("the same fall is not scored twice"));
	Ent (dummy).set (&qfields::ar_slot, 3.0f);
	// dummy.ar_tier = 2 + AR_BOSS_MARK;
	Ent (dummy).set (&qfields::ar_tier, 10.0f);
	qc::VR_ARENA_MonsterDie (game::self ());
	qc::VR_AT_Check (float (G->ar_score == 1000.0f), QS ("a boss fall is scored four of its tier"));
	int body = bi::spawn ().ofs ();
	Ent (body).set (&qfields::classname, QS ("monster_army"));
	Ent (body).set (&qfields::ar_slot, -1.0f);
	int foe = bi::spawn ().ofs ();
	Ent (foe).set (&qfields::classname, QS ("monster_army"));
	Ent (foe).set (&qfields::ar_slot, 5.0f);
	Ent (foe).set (&qfields::health, 30.0f);
	int holder = qc::VR_PlayerAlive ().ofs ();
	int held0 = G->world.ofs ();
	if (holder)
	{
		held0 = E (holder)->mainhand_held.ofs ();
		qc::VR_Hand_Take (Ent (holder), qk::cVR_MainHand, Ent (foe));
		Ent (foe).set (&qfields::carry_player, Ent (holder));
	}
	qc::VR_ARENA_ClearField (5.0f);
	qc::VR_AT_Check (qc::VR_AT_InUse (Ent (body)), QS ("a stalled wave's clear leaves an older wave's body"));
	qc::VR_AT_Check (float (!qc::VR_AT_InUse (Ent (foe))), QS ("a stalled wave's clear takes its foe still up"));
	if (holder)
	{
		qc::VR_AT_Check (float (E (holder)->mainhand_held == G->world),
		                 QS ("a stalled wave's foe in a hand is let go of first"));
		qc::VR_Hand_Take (Ent (holder), qk::cVR_MainHand, Ent (held0));
	}
	if (qc::VR_AT_InUse (Ent (foe)) != 0.0f)
	{
		bi::remove (Ent (foe));
	}
	if (qc::VR_AT_InUse (Ent (body)) != 0.0f)
	{
		bi::remove (Ent (body));
	}
	bi::remove (Ent (dummy));
	G->self = Ent (save);
	if (!mgr0)
	{
		bi::remove (G->ar_mgr);
	}
	G->ar_mgr = Ent (mgr0);
	G->ar_wave = wave0;
	G->ar_score = score0;
	G->ar_kills = kills0;
}

// vr_arena_test.qc:534
void VR_AT2_Begin ()
{
	QCPP_FN (VR_AT2_Begin);
	if (!G->ar_mgr)
	{
		F (OFS_PARM0) = 0.0f;
		I (OFS_PARM1) = QS ("test 2 needs the arena on (vr_arena 1)").id ();
		QCPP_CALL (752708, 2, game::entry<qc::VR_AT_Check>);
		qc::VR_AT_End ();
		return;
	}
	// (the field's cap, small enough for the waves to have to respect it)
	bi::cvar_set (QS ("vr_arena_max_alive"), QS ("2"));
	G->vr_at_until = G->time + 60.0f;
	bi::dprint (QS ("arena: test 2 waves\n"));
}

// vr_arena_test.qc:545
float VR_AT_KillOne (float xWave)
{
	QCPP_FN (VR_AT_KillOne);
	int p = qc::VR_PlayerAlive ().ofs ();
	if (p == G->world.ofs ())
	{
		return 0.0f;
	}
	int e = bi::findflags (G->world, fld::ar_slot, xWave).ofs ();
	while (frame.turn () && e)
	{
		int next = bi::findflags (Ent (e), fld::ar_slot, xWave).ofs ();
		if ((E (e)->health > 0.0f) && E (e)->takedamage)
		{
			qc::T_Damage (Ent (e), Ent (p), Ent (p), E (e)->health + 100.0f);
			return 1.0f;
		}
		e = next;
	}
	return 0.0f;
}

// vr_arena_test.qc:564
void VR_AT2_Frame ()
{
	QCPP_FN (VR_AT2_Frame);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	int e;
	int p = qc::VR_PlayerAlive ().ofs ();
	if (!p)
	{
		qc::VR_AT_Check (0.0f, QS ("test 2 needs a player in the map"));
		qc::VR_AT_End ();
		return;
	}
	// (wave 1: its foes, all of them unarmed grunts)
	if (G->vr_at_step == 0.0f)
	{
		if ((G->ar_wave < 1.0f) || (G->ar_plan_live < G->ar_plan_n))
		{
			return;
		}
		float armed = 0.0f;
		float fists = 0.0f;
		float up = 0.0f;
		e = bi::findflags (G->world, fld::ar_slot, 1.0f).ofs ();
		while (frame.turn () && e)
		{
			if (E (e)->health > 0.0f)
			{
				up = up + 1.0f;
				if (E (e)->vr_ag != 0.0f)
				{
					armed = armed + 1.0f;
				}
				if (E (e)->vr_ag_code == qk::AR_FIST)
				{
					fists = fists + 1.0f;
				}
			}
			e = bi::findflags (Ent (e), fld::ar_slot, 1.0f).ofs ();
		}
		qc::VR_AT_Check (float ((G->ar_plan_n >= 1.0f) && (G->ar_plan_n <= 2.0f)),
		                 QS ("wave 1 puts 1 to 2 foes in the field"));
		qc::VR_AT_Check (float (up == G->ar_plan_n), QS ("wave 1's plan is in the field"));
		qc::VR_AT_Check (float (armed == up), QS ("wave 1's foes are armed humanoids"));
		qc::VR_AT_Check (float (fists == up), QS ("wave 1's foes are at their fists"));
		qc::VR_AT_Check (float (G->ar_alive_peak <= 2.0f), QS ("the field's cap is held"));
		G->vr_at_kills0 = G->ar_kills;
		G->vr_at_score0 = G->ar_score;
		G->vr_at_step = 1.0f;
		G->vr_at_until = G->time + 60.0f;
		return;
	}
	// (one fall: the score's path through combat.qc)
	if (G->vr_at_step == 1.0f)
	{
		if (!QI (qc::VR_AT_KillOne (1.0f)))
		{
			return;
		}
		G->vr_at_step = 2.0f;
		G->vr_at_until = G->time + 60.0f;
		return;
	}
	// (that fall was scored the way the arena says)
	if (G->vr_at_step == 2.0f)
	{
		int d = bi::findflags (G->world, fld::ar_slot, 1.0f).ofs ();
		// (what the blow left behind, so a miss here says where it went)
		while (frame.turn () && d)
		{
			bi::dprint (bi::sprintf (QS ("arena: t2 foe health %g slot %g tier %g takedamage %g class %s\n"),
			                         E (d)->health,
			                         E (d)->ar_slot,
			                         E (d)->ar_tier,
			                         E (d)->takedamage,
			                         E (d)->classname.bits ()));
			d = bi::findflags (Ent (d), fld::ar_slot, 1.0f).ofs ();
		}
		float t90 = qc::VR_ARENA_CountAlive ();
		bi::dprint (
		    bi::sprintf (QS ("arena: t2 kills %g score %g wave %g alive %g\n"), G->ar_kills, G->ar_score, G->ar_wave, t90));
		qc::VR_AT_Check (float ((G->ar_kills - G->vr_at_kills0) == 1.0f), QS ("combat.qc's hook counted the fall"));
		qc::VR_AT_Check (float ((G->ar_score - G->vr_at_score0) == 100.0f), QS ("an unarmed fall is worth 100"));
		G->vr_at_step = 3.0f;
		return;
	}
	// (the rest of the wave goes: its clear drops the medkits)
	if (G->vr_at_step == 3.0f)
	{
		qc::VR_AT_KillOne (1.0f);
		if (G->ar_wave >= 2.0f)
		{
			float kits = 0.0f;
			int it = bi::findflags (G->world, fld::ar_drop, 1.0f).ofs ();
			while (frame.turn () && it)
			{
				kits = kits + 1.0f;
				it = bi::findflags (Ent (it), fld::ar_drop, 1.0f).ofs ();
			}
			float t91 = qc::VR_ARENA_MedkitCount (1.0f);
			qc::VR_AT_Check (float (G->ar_drop_health == t91), QS ("the wave clear made its medkits"));
			qc::VR_AT_Check (float (kits >= 1.0f), QS ("the medkits are in the map"));
			qc::VR_AT_Check (float (G->ar_score >= 350.0f), QS ("the wave clear's bonus was paid"));
			G->vr_at_step = 4.0f;
			G->vr_at_until = G->time + 60.0f;
		}
		return;
	}
	// (wave 2: the ladder's next rung, a nail pistol)
	if (G->vr_at_step == 4.0f)
	{
		if (G->ar_plan_live < G->ar_plan_n)
		{
			return;
		}
		float got = 0.0f;
		e = bi::findflags (G->world, fld::ar_slot, 2.0f).ofs ();
		while (frame.turn () && e)
		{
			// if(e.health > 0 && e.vr_ag_code == WID_NAILPISTOL) { got = 1; }
			float t0 = E (e)->health > 0.0f;
			if (QI (t0))
			{
				t1 = E (e)->vr_ag_code == 29.0f;
			}
			if (t0 && t1)
			{
				got = 1.0f;
			}
			e = bi::findflags (Ent (e), fld::ar_slot, 2.0f).ofs ();
		}
		qc::VR_AT_Check (float (G->ar_wave == 2.0f), QS ("the arena went on to wave 2"));
		qc::VR_AT_Check (float (got == 1.0f), QS ("wave 2 brings a nail pistol"));
		qc::VR_AT_Check (float (G->ar_alive_peak <= 2.0f), QS ("the field's cap held across the waves"));
		qc::VR_AT_End ();
		return;
	}
}

// vr_arena_test.qc:666
void VR_AT3_Begin ()
{
	QCPP_FN (VR_AT3_Begin);
	if (!G->ar_mgr)
	{
		F (OFS_PARM0) = 0.0f;
		I (OFS_PARM1) = QS ("test 3 needs the arena on (vr_arena 1)").id ();
		QCPP_CALL (752941, 2, game::entry<qc::VR_AT_Check>);
		qc::VR_AT_End ();
		return;
	}
	qc::VR_ARENA_FastForward (5.0f);
	G->vr_at_until = G->time + 40.0f;
	bi::dprint (QS ("arena: test 3 boss\n"));
}

// vr_arena_test.qc:674
void VR_AT3_Frame ()
{
	QCPP_FN (VR_AT3_Frame);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	float t0;
	if (G->vr_at_step == 0.0f)
	{
		if (G->ar_wave < 5.0f)
		{
			return;
		}
		int boss = G->world.ofs ();
		int e = bi::findflags (G->world, fld::ar_slot, 5.0f).ofs ();
		while (frame.turn () && e)
		{
			t0 = E (e)->health > 0.0f;
			if (QI (t0))
			{
				t1 = E (e)->ar_tier >= qk::AR_BOSS_MARK;
			}
			if (t0 && t1)
			{
				boss = e;
			}
			e = bi::findflags (Ent (e), fld::ar_slot, 5.0f).ofs ();
		}
		// (it comes in halfway through its wave, after the opening burst and its warning)
		if (!boss)
		{
			return;
		}
		qc::VR_AT_Check (float (G->ar_wave == 5.0f), QS ("the arena jumped to its boss wave"));
		float ib = 0.0f;
		while (frame.turn ())
		{
			t0 = ib < G->ar_plan_n;
			if (QI (t0))
			{
				t1 = !game::at (G->ar_plan_boss, ib);
			}
			if (!(t0 && t1))
				break;
			ib = ib + 1.0f;
		}
		qc::VR_AT_Check (float ((ib < G->ar_plan_n) && (game::at (G->ar_plan_kind, ib) == qk::AR_SP_ENFORCER)),
		                 QS ("wave 5's plan has its boss, an enforcer"));
		float t90 = qc::VR_ARENA_Opt_Burst ();
		qc::VR_AT_Check (float (ib >= qbi::min_ (t90, G->ar_plan_n - 1.0f)),
		                 QS ("wave 5's boss comes in after the opening burst"));
		qc::VR_AT_Check (float (G->ar_plan_live > ib), QS ("the boss came in after the foes planned ahead of it"));
		qc::VR_AT_Check (float (qc::VR_AT_BossCount () == 1.0f), QS ("a boss wave has one boss"));
		qc::VR_AT_Check (float (E (boss)->vr_ag == 1.0f), QS ("the boss is an armed humanoid"));
		// VR_AT_Check(boss.ar_tier == 1 + AR_BOSS_MARK, "the boss is worth a boss's tier");
		qc::VR_AT_Check (float (E (boss)->ar_tier == 9.0f), QS ("the boss is worth a boss's tier"));
		qc::VR_AT_Check (float (E (boss)->vr_ag_code > 0.0f), QS ("the boss holds a gun"));
		float t91 = qc::VR_ARENA_FieldCap ();
		qc::VR_AT_Check (float (G->ar_alive_peak <= t91), QS ("the boss wave respects the field's cap"));
		qc::VR_AT_End ();
		return;
	}
}

// vr_arena_test.qc:712
float VR_AT_FloorUnder (glm::vec3 p)
{
	QCPP_FN (VR_AT_FloorUnder);
	// (TRUE: its own foes are not what is being looked for)
	bi::traceline (p + glm::vec3 (0.0f, 0.0f, 4.0f), p + glm::vec3 (0.0f, 0.0f, -600.0f), 1.0f, G->world);
	if ((G->trace_allsolid || G->trace_startsolid) || (G->trace_fraction >= 1.0f))
	{
		return 9999.0f;
	}
	return p.z - G->trace_endpos.z;
}

// vr_arena_test.qc:719
void VR_AT4_Begin ()
{
	QCPP_FN (VR_AT4_Begin);
	if (!G->ar_mgr)
	{
		F (OFS_PARM0) = 0.0f;
		I (OFS_PARM1) = QS ("test 4 needs the arena on (vr_arena 1)").id ();
		QCPP_CALL (753051, 2, game::entry<qc::VR_AT_Check>);
		qc::VR_AT_End ();
		return;
	}
	G->vr_at_step = 0.0f;
	G->vr_at_until = G->time + 60.0f;
	bi::dprint (QS ("arena: t4 places\n"));
}

// vr_arena_test.qc:727
void VR_AT4_Frame ()
{
	QCPP_FN (VR_AT4_Frame);
	float t10 = F (87717); // (read before written on a path: the VM's slot)
	if (G->vr_at_step == 0.0f)
	{
		if (G->ar_wave < 1.0f)
		{
			return;
		}
		float ground = qc::VR_ARENA_SpotCount (1.0f);
		float high = qc::VR_ARENA_SpotCount (2.0f);
		bi::dprint (bi::sprintf (QS ("arena: t4 places: ground %g high %g\n"), ground, high));
		glm::vec3 g_ = qc::VR_ARENA_SpawnPlace (0.0f);
		glm::vec3 h = qc::VR_ARENA_SpawnPlace (1.0f);
		float fg = qc::VR_AT_FloorUnder (g_);
		float fh = qc::VR_AT_FloorUnder (h);
		bi::dprint (bi::sprintf (QS ("arena: t4 ground place %g %g %g, %g down\n"), g_.x, g_.y, g_.z, fg));
		bi::dprint (bi::sprintf (QS ("arena: t4 high place %g %g %g, %g down\n"), h.x, h.y, h.z, fh));
		qc::VR_AT_Check (float (fg < 300.0f), QS ("a foe put on a ground place has ground under it"));
		qc::VR_AT_Check (float (fh < 300.0f), QS ("a foe put on a high place has ground to drop onto"));
		qc::VR_AT_Check (float (qbi::vlen (g_ - h) > 1.0f), QS ("the two kinds of place are not the same place"));
		if (high > 0.0f)
		{
			qc::VR_AT_Check (float (ground > 0.0f), QS ("a map with high places has ground places too"));
			qc::VR_AT_Check (float (h.z > g_.z), QS ("the high places are above the ground ones"));
		}
		int dummy = bi::spawn ().ofs ();
		Ent (dummy).set (&qfields::classname, QS ("arena_test_place"));
		Ent (dummy).set (&qfields::origin, g_);
		// (a place only counts as held while something live is standing on it)
		Ent (dummy).set (&qfields::health, 1.0f);
		Ent (dummy).set (&qfields::ar_slot, G->ar_wave);
		glm::vec3 next = qc::VR_ARENA_SpawnPlace (0.0f);
		bi::dprint (bi::sprintf (QS ("arena: t4 past a taken place: %g %g %g\n"), next.x, next.y, next.z));
		qc::VR_AT_Check (float (qbi::vlen (next - g_) > 1.0f), QS ("a place already holding a foe is passed over"));
		qc::VR_AT_Check (float (qc::VR_AT_FloorUnder (next) < 600.0f), QS ("the place it fell back to has ground under it"));
		bi::remove (Ent (dummy));
		G->vr_at_step = 1.0f;
		return;
	}
	float nfoes = 0.0f;
	float ntilted = 0.0f;
	int f = bi::nextent (G->world).ofs ();
	while (frame.turn () && f)
	{
		float t0 = E (f)->ar_slot > 0.0f;
		if (QI (t0))
		{
			t10 = E (f)->health > 0.0f;
		}
		t0 = t0 && t10;
		if (QI (t0))
		{
			t10 = (float)((int)E (f)->flags & (int)qk::FL_MONSTER);
		}
		if (t0 && t10)
		{
			nfoes = nfoes + 1.0f;
			t0 = qbi::fabs (E (f)->angles.x) > 0.00999999978f;
			if (!QI (t0))
			{
				t10 = qbi::fabs (E (f)->angles.z) > 0.00999999978f;
			}
			if (t0 || t10)
			{
				ntilted = ntilted + 1.0f;
				bi::dprint (bi::sprintf (QS ("arena: t4 %s tilted: pitch %g roll %g\n"),
				                         E (f)->classname.bits (),
				                         E (f)->angles.x,
				                         E (f)->angles.z));
			}
		}
		f = bi::nextent (Ent (f)).ofs ();
	}
	if (nfoes < qbi::min_ (2.0f, G->ar_plan_n))
	{
		return;
	}
	bi::dprint (bi::sprintf (QS ("arena: t4 foes in the field %g, tilted %g\n"), nfoes, ntilted));
	qc::VR_AT_Check (float (ntilted == 0.0f), QS ("the wave's foes come in upright (no pitch, no roll)"));
	qc::VR_AT_End ();
}

// vr_arena_test.qc:806
float VR_AT5_Factor ()
{
	QCPP_FN (VR_AT5_Factor);
	// float() VR_AT5_Factor = { return VR_ARENA_Skill(VR_AT5_EASY, VR_AT5_HARD, VR_AT5_NIGHTMARE); }
	return qc::VR_ARENA_Skill (qk::VR_AT5_EASY, qk::VR_AT5_HARD, qk::VR_AT5_NIGHTMARE);
}

// vr_arena_test.qc:811
void VR_AT5_FactorAt (float xImpact, float xEasy, float xHard, float xNight, Str xWhat)
{
	QCPP_FN (VR_AT5_FactorAt);
	bi::cvar_set (QS ("vr_arena_skill_impact"), Str (QI (bi::ftos (xImpact).bits ())));
	qc::VR_AT_SetSkill (0.0f);
	float t0 = qc::VR_AT5_Factor () == xEasy;
	bi::sprintf (QS ("%s at Easy"), xWhat);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_AT_SetSkill (1.0f);
	t0 = qc::VR_AT5_Factor () == 1.0f;
	bi::sprintf (QS ("%s at Normal"), xWhat);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_AT_SetSkill (2.0f);
	t0 = qc::VR_AT5_Factor () == xHard;
	bi::sprintf (QS ("%s at Hard"), xWhat);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_AT_SetSkill (3.0f);
	t0 = qc::VR_AT5_Factor () == xNight;
	bi::sprintf (QS ("%s at Nightmare"), xWhat);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	float sk = 0.0f;
	while (frame.turn () && (sk <= 3.0f))
	{
		qc::VR_AT_SetSkill (sk);
		t0 = qbi::cvar_hget (G->cvarh_vr_arena_skill_impact);
		bi::dprint (bi::sprintf (QS ("arena: t5 impact %g skill %g factor %g\n"), t0, sk, qc::VR_AT5_Factor ()));
		sk = sk + 1.0f;
	}
}

// vr_arena_test.qc:828
float VR_AT5_PlanSize (float xWave)
{
	QCPP_FN (VR_AT5_PlanSize);
	// float(float xWave) VR_AT5_PlanSize = { VR_ARENA_Plan(xWave); return ar_plan_n; }
	qc::VR_ARENA_Plan (xWave);
	return G->ar_plan_n;
}

// vr_arena_test.qc:832
void VR_AT5_PlanSizes (float xWave, float xEasy, float xNormal, float xHard, float xNight, Str xWhat)
{
	QCPP_FN (VR_AT5_PlanSizes);
	float sk = 0.0f;
	while (frame.turn () && (sk <= 3.0f))
	{
		float want = sk == 0.0f ? xEasy : (sk == 1.0f ? xNormal : (sk == 2.0f ? xHard : xNight));
		qc::VR_AT_SetSkill (sk);
		float got = qc::VR_AT5_PlanSize (xWave);
		float t0 = got == want;
		bi::sprintf (QS ("%s at skill %g plans %g foes (want %g)"), xWhat, sk, got, want);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		bi::dprint (bi::sprintf (QS ("arena: t5 %s skill %g -> %g foes\n"), xWhat, sk, got));
		sk = sk + 1.0f;
	}
	qc::VR_AT_SetSkill (1.0f);
}

// vr_arena_test.qc:848
void VR_AT5_Caps (float xKnob, float xEasy, float xNormal, float xHard, float xNight)
{
	QCPP_FN (VR_AT5_Caps);
	bi::cvar_set (QS ("vr_arena_max_alive"), Str (QI (bi::ftos (xKnob).bits ())));
	float sk = 0.0f;
	while (frame.turn () && (sk <= 3.0f))
	{
		float want = sk == 0.0f ? xEasy : (sk == 1.0f ? xNormal : (sk == 2.0f ? xHard : xNight));
		qc::VR_AT_SetSkill (sk);
		float got = qc::VR_ARENA_FieldCap ();
		// VR_AT_Check(got == want && got >= 1 && got <= AR_FIELD_MAX,
		float t0 = (got == want) && (got >= 1.0f) && (got <= 16.0f);
		bi::sprintf (QS ("vr_arena_max_alive %g at skill %g is the field's cap %g (got %g)"), xKnob, sk, want, got);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		bi::dprint (bi::sprintf (QS ("arena: t5 cap of knob %g at skill %g -> %g up at once\n"), xKnob, sk, got));
		sk = sk + 1.0f;
	}
	bi::cvar_set (QS ("vr_arena_max_alive"), QS ("8"));
	qc::VR_AT_SetSkill (1.0f);
}

// vr_arena_test.qc:868
void VR_AT5_Gate (float xGate, float xEasy, float xNormal, float xHard, float xNight, Str xWhat)
{
	QCPP_FN (VR_AT5_Gate);
	float sk = 0.0f;
	while (frame.turn () && (sk <= 3.0f))
	{
		float want = sk == 0.0f ? xEasy : (sk == 1.0f ? xNormal : (sk == 2.0f ? xHard : xNight));
		qc::VR_AT_SetSkill (sk);
		float got = qc::VR_ARENA_WaveAdj (xGate);
		float t0 = (got == want) && (got >= 2.0f);
		bi::sprintf (QS ("%s arrives at wave %g at skill %g (got %g)"), xWhat, want, sk, got);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		bi::dprint (bi::sprintf (QS ("arena: t5 %s at skill %g -> wave %g\n"), xWhat, sk, got));
		sk = sk + 1.0f;
	}
	qc::VR_AT_SetSkill (1.0f);
}

// vr_arena_test.qc:883
float VR_AT5_Unarmed ()
{
	QCPP_FN (VR_AT5_Unarmed);
	float n = 0.0f;
	float i = 0.0f;
	while (frame.turn () && (i < G->ar_plan_n))
	{
		if (qc::VR_AT_IsHumanoid (game::at (G->ar_plan_kind, i)) && (game::at (G->ar_plan_gun, i) == qk::AR_FIST))
		{
			n = n + 1.0f;
		}
		i = i + 1.0f;
	}
	return n;
}

// vr_arena_test.qc:896
void VR_AT5_Early ()
{
	QCPP_FN (VR_AT5_Early);
	qc::VR_AT_SetSkill (0.0f);
	float e = qc::VR_ARENA_EarlyUnarmed ();
	float ew = qc::VR_ARENA_WaveAdj (4.0f);
	qc::VR_AT_SetSkill (1.0f);
	float n = qc::VR_ARENA_EarlyUnarmed ();
	float nw = qc::VR_ARENA_WaveAdj (4.0f);
	qc::VR_AT_SetSkill (2.0f);
	float h = qc::VR_ARENA_EarlyUnarmed ();
	qc::VR_AT_SetSkill (3.0f);
	float m = qc::VR_ARENA_EarlyUnarmed ();
	float mw = qc::VR_ARENA_WaveAdj (4.0f);
	qc::VR_AT_Check (float ((e > n) && (n > h) && (h > m)),
	                 QS ("more of the first waves' humanoids come unarmed at Easy, fewer at Nightmare"));
	qc::VR_AT_Check (float ((m > 0.0f) && (e <= 0.5f)), QS ("the unarmed share stays a share"));
	bool t0 = (ew == 7.0f) && (nw == 4.0f);
	bool t1 = mw == 2.0f;
	qc::VR_AT_Check (float (t0 && t1), QS ("and its window reaches wave 7 at Easy, wave 4 at Normal, wave 2 at Nightmare"));
	qc::VR_ARENA_Plan (3.0f);
	qc::VR_AT_Check (float (qc::VR_AT5_Unarmed () == 0.0f), QS ("no unarmed grunt at wave 3 at Nightmare"));
	qc::VR_ARENA_Plan (4.0f);
	qc::VR_AT_Check (float (qc::VR_AT5_Unarmed () == 0.0f), QS ("no unarmed grunt at wave 4 at Nightmare"));
	bi::cvar_set (QS ("vr_arena_skill_impact"), QS ("0"));
	qc::VR_AT_SetSkill (3.0f);
	qc::VR_AT_Check (float ((qc::VR_ARENA_EarlyUnarmed () == 0.200000003f) && (qc::VR_ARENA_WaveAdj (4.0f) == 4.0f)),
	                 QS ("vr_arena_skill_impact 0 leaves the early waves as the knobs set them"));
	bi::cvar_set (QS ("vr_arena_skill_impact"), QS ("1"));
	bi::dprint (
	    bi::sprintf (QS ("arena: t5 unarmed share %g %g %g %g (Easy Normal Hard Nightmare), window wave %g / %g / %g\n"),
	                 e,
	                 n,
	                 h,
	                 m,
	                 ew,
	                 nw,
	                 mw));
	qc::VR_AT_SetSkill (1.0f);
}

// vr_arena_test.qc:922
void VR_AT5_Bestiary ()
{
	QCPP_FN (VR_AT5_Bestiary);
	qc::VR_AT_SetSkill (1.0f);
	qc::VR_AT_Check (float ((qc::VR_ARENA_ClassicKind (5.0f, 1.0f) == qk::AR_SP_ZOMBIE) &&
	                        (qc::VR_ARENA_ClassicKind (6.0f, 1.0f) == qk::AR_SP_DOG)),
	                 QS ("a dog from wave 6 at Normal"));
	qc::VR_AT_Check (float ((qc::VR_ARENA_ClassicKind (3.0f, 2.0f) == qk::AR_SP_ZOMBIE) &&
	                        (qc::VR_ARENA_ClassicKind (4.0f, 2.0f) == qk::AR_SP_KNIGHT)),
	                 QS ("a knight from wave 4 at Normal"));
	qc::VR_AT_Check (float ((qc::VR_ARENA_ClassicKind (7.0f, 2.0f) == qk::AR_SP_KNIGHT) &&
	                        (qc::VR_ARENA_ClassicKind (8.0f, 2.0f) == qk::AR_SP_OGRE)),
	                 QS ("an ogre from wave 8 at Normal"));
	qc::VR_AT_Check (float ((qc::VR_ARENA_ClassicKind (11.0f, 3.0f) == qk::AR_SP_KNIGHT) &&
	                        (qc::VR_ARENA_ClassicKind (12.0f, 3.0f) == qk::AR_SP_FIEND)),
	                 QS ("a fiend from wave 12 at Normal"));
	qc::VR_AT_Check (float ((qc::VR_ARENA_ClassicKind (15.0f, 3.0f) == qk::AR_SP_FIEND) &&
	                        (qc::VR_ARENA_ClassicKind (16.0f, 3.0f) == qk::AR_SP_HKNIGHT)),
	                 QS ("a death knight from wave 16 at Normal"));
	qc::VR_AT_Check (float ((qc::VR_ARENA_BossKind (9.0f) == qk::AR_SP_ENFORCER) &&
	                        (qc::VR_ARENA_BossKind (10.0f) == qk::AR_SP_OGRE)),
	                 QS ("an ogre boss from wave 10 at Normal"));
	qc::VR_AT_Check (float ((qc::VR_ARENA_BossKind (15.0f) == qk::AR_SP_OGRE) &&
	                        (qc::VR_ARENA_BossKind (16.0f) == qk::AR_SP_HKNIGHT)),
	                 QS ("a death knight boss from wave 16 at Normal"));
	qc::VR_AT_SetSkill (3.0f);
	qc::VR_AT_Check (float ((qc::VR_ARENA_ClassicKind (1.0f, 1.0f) == qk::AR_SP_ZOMBIE) &&
	                        (qc::VR_ARENA_ClassicKind (2.0f, 1.0f) == qk::AR_SP_DOG)),
	                 QS ("a dog from wave 2 at Nightmare"));
	// VR_AT_Check(VR_ARENA_ClassicKind(3, 2) == AR_SP_KNIGHT && VR_ARENA_ClassicKind(4, 2) == AR_SP_OGRE, "a knight from wave 2 and an ogre from wave 4 at Nightmare")
	qc::VR_AT_Check (float ((qc::VR_ARENA_ClassicKind (3.0f, 2.0f) == qk::AR_SP_KNIGHT) &&
	                        (qc::VR_ARENA_ClassicKind (4.0f, 2.0f) == qk::AR_SP_OGRE)),
	                 QS ("a knight from wave 2 and an ogre from wave 4 at Nightmare"));
	qc::VR_AT_Check (float ((qc::VR_ARENA_ClassicKind (7.0f, 3.0f) == qk::AR_SP_KNIGHT) &&
	                        (qc::VR_ARENA_ClassicKind (8.0f, 3.0f) == qk::AR_SP_FIEND)),
	                 QS ("a fiend from wave 8 at Nightmare"));
	qc::VR_AT_Check (float ((qc::VR_ARENA_ClassicKind (11.0f, 3.0f) == qk::AR_SP_FIEND) &&
	                        (qc::VR_ARENA_ClassicKind (12.0f, 3.0f) == qk::AR_SP_HKNIGHT)),
	                 QS ("a death knight from wave 12 at Nightmare"));
	qc::VR_AT_Check (float ((qc::VR_ARENA_BossKind (5.0f) == qk::AR_SP_ENFORCER) &&
	                        (qc::VR_ARENA_BossKind (6.0f) == qk::AR_SP_OGRE)),
	                 QS ("an ogre boss from wave 6 at Nightmare"));
	qc::VR_AT_Check (float ((qc::VR_ARENA_BossKind (11.0f) == qk::AR_SP_OGRE) &&
	                        (qc::VR_ARENA_BossKind (12.0f) == qk::AR_SP_HKNIGHT)),
	                 QS ("a death knight boss from wave 12 at Nightmare"));
	qc::VR_AT_SetSkill (0.0f);
	qc::VR_AT_Check (float ((qc::VR_ARENA_ClassicKind (8.0f, 1.0f) == qk::AR_SP_ZOMBIE) &&
	                        (qc::VR_ARENA_ClassicKind (9.0f, 1.0f) == qk::AR_SP_DOG)),
	                 QS ("a dog not before wave 9 at Easy"));
	qc::VR_AT_Check (float ((qc::VR_ARENA_ClassicKind (3.0f, 2.0f) == qk::AR_SP_ZOMBIE) &&
	                        (qc::VR_ARENA_ClassicKind (7.0f, 2.0f) == qk::AR_SP_KNIGHT)),
	                 QS ("a knight from wave 7 at Easy"));
	qc::VR_AT_Check (float ((qc::VR_ARENA_ClassicKind (10.0f, 2.0f) == qk::AR_SP_KNIGHT) &&
	                        (qc::VR_ARENA_ClassicKind (11.0f, 2.0f) == qk::AR_SP_OGRE)),
	                 QS ("an ogre not before wave 11 at Easy"));
	qc::VR_AT_Check (float ((qc::VR_ARENA_ClassicKind (18.0f, 3.0f) == qk::AR_SP_FIEND) &&
	                        (qc::VR_ARENA_ClassicKind (19.0f, 3.0f) == qk::AR_SP_HKNIGHT)),
	                 QS ("a death knight not before wave 19 at Easy"));
	float t124 = qc::VR_ARENA_BossKind (12.0f);
	qc::VR_AT_Check (float ((t124 == qk::AR_SP_ENFORCER) && (qc::VR_ARENA_BossKind (13.0f) == qk::AR_SP_OGRE)),
	                 QS ("an ogre boss not before wave 13 at Easy"));
	bi::dprint (QS (
	    "arena: t5 boss kinds: an ogre boss from wave 13 / 10 / 6 and a death knight boss from wave 19 / 16 / 12 (Easy Normal Nightmare)\n"));
	qc::VR_AT_SetSkill (1.0f);
}

// vr_arena_test.qc:954
void VR_AT5_ObeyGates (float xSkill)
{
	QCPP_FN (VR_AT5_ObeyGates);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	float t0;
	float seen2 = 0.0f;
	float seen3 = 0.0f;
	float first2 = 0.0f;
	qc::VR_AT_SetSkill (xSkill);
	float g2 = qc::VR_ARENA_WaveAdj (qk::AR_W_TIER2);
	float g3 = qc::VR_ARENA_WaveAdj (qk::AR_W_TIER3);
	float gd = qc::VR_ARENA_WaveAdj (qk::AR_W_DOG);
	float go = qc::VR_ARENA_WaveAdj (qk::AR_W_OGRE);
	float gf = qc::VR_ARENA_WaveAdj (qk::AR_W_FIEND);
	float gh = qc::VR_ARENA_WaveAdj (qk::AR_W_HKNIGHT);
	float w = 1.0f;
	while (frame.turn () && (w <= 34.0f))
	{
		qc::VR_ARENA_Plan (w);
		t0 = qc::VR_AT_OffSchedule (w) == 0.0f;
		bi::sprintf (QS ("wave %g: no gun before the schedule's wave for it at skill %g"), w, xSkill);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// (the second rung's first gun, the super shotgun)
		g2 = qc::VR_ARENA_GunEligible (3.0f);
		// (the third rung's first gun, the grenade launcher)
		g3 = qc::VR_ARENA_GunEligible (6.0f);
		if (w < gd)
		{
			t0 = qc::VR_AT_CountKind (qk::AR_SP_DOG) == 0.0f;
			bi::sprintf (QS ("no dog before wave %g at skill %g"), gd, xSkill);
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		if (w < go)
		{
			t0 = qc::VR_AT_CountKind (qk::AR_SP_OGRE) == 0.0f;
			bi::sprintf (QS ("no ogre before wave %g at skill %g"), go, xSkill);
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		if (w < gf)
		{
			t0 = qc::VR_AT_CountKind (qk::AR_SP_FIEND) == 0.0f;
			bi::sprintf (QS ("no fiend before wave %g at skill %g"), gf, xSkill);
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		if (w < gh)
		{
			t0 = qc::VR_AT_CountKind (qk::AR_SP_HKNIGHT) == 0.0f;
			bi::sprintf (QS ("no death knight before wave %g at skill %g"), gh, xSkill);
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		t0 = w >= g2;
		if (QI (t0))
		{
			t1 = qc::VR_AT_HumanoidMaxTier () >= 2.0f;
		}
		if (t0 && t1)
		{
			seen2 = 1.0f;
			if (!QI (first2))
			{
				first2 = w;
			}
		}
		t0 = w >= g3;
		if (QI (t0))
		{
			t1 = qc::VR_AT_HumanoidMaxTier () >= 3.0f;
		}
		if (t0 && t1)
		{
			seen3 = 1.0f;
		}
		w = w + 1.0f;
	}
	t0 = (seen2 && (first2 >= g2)) && first2 <= (g2 + 6.0f);
	bi::sprintf (QS ("the second rung arrives at wave %g (its gate %g) at skill %g"), first2, g2, xSkill);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	bi::sprintf (QS ("the third rung arrives too at skill %g"), xSkill);
	qc::VR_AT_Check (seen3, Str (QI (F (OFS_RETURN))));
	bi::dprint (
	    bi::sprintf (QS ("arena: t5 gates at skill %g: second rung %g, third rung %g, dog %g, ogre %g, fiend %g, death knight %g\n"),
	                 xSkill,
	                 g2,
	                 g3,
	                 gd,
	                 go,
	                 gf,
	                 gh));
	qc::VR_AT_SetSkill (1.0f);
}

// vr_arena_test.qc:1000
float VR_AT5_PlanBosses (float xWave)
{
	QCPP_FN (VR_AT5_PlanBosses);
	float n = 0.0f;
	qc::VR_ARENA_Plan (xWave);
	float i = 0.0f;
	while (frame.turn () && (i < G->ar_plan_n))
	{
		if (game::at (G->ar_plan_boss, i) != 0.0f)
		{
			n = n + 1.0f;
		}
		i = i + 1.0f;
	}
	return n;
}

// vr_arena_test.qc:1010
void VR_AT5_BossPlan (float xWave, float xSkill, float xWant, Str xWhat)
{
	QCPP_FN (VR_AT5_BossPlan);
	qc::VR_AT_SetSkill (xSkill);
	float got = qc::VR_AT5_PlanBosses (xWave);
	float sz = qc::VR_AT5_PlanSize (xWave);
	float t0 = got == xWant;
	bi::sprintf (QS ("%s: wave %g at skill %g plans %g bosses (want %g)"), xWhat, xWave, xSkill, got, xWant);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_AT_Check(sz >= 1 && sz <= AR_PLAN_MAX, sprintf("%s: its plan of %g foes stays under the cap", xWhat, sz));
	t0 = (sz >= 1.0f) && (sz <= 40.0f);
	bi::sprintf (QS ("%s: its plan of %g foes stays under the cap"), xWhat, sz);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	bi::dprint (
	    bi::sprintf (QS ("arena: t5 %s: wave %g at skill %g -> %g foes, %g of them bosses\n"), xWhat, xWave, xSkill, sz, got));
	qc::VR_AT_SetSkill (1.0f);
}

// vr_arena_test.qc:1022
void VR_AT5_Bosses ()
{
	QCPP_FN (VR_AT5_Bosses);
	float t0;
	float sk = 0.0f;
	while (frame.turn () && (sk <= 3.0f))
	{
		qc::VR_AT_SetSkill (sk);
		float wantEvery = sk < 1.0f ? 6.0f : 5.0f;
		float wantTwice = sk >= 3.0f ? 1.0f : 0.0f;
		t0 = qc::VR_ARENA_BossEvery () == wantEvery;
		bi::sprintf (QS ("a boss every %g waves at skill %g"), wantEvery, sk);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = qc::VR_ARENA_BossTwice () == wantTwice;
		bi::sprintf (QS ("%g big ones on a boss wave at skill %g"), 1.0f + wantTwice, sk);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = qc::VR_ARENA_BossEvery ();
		bi::dprint (bi::sprintf (QS ("arena: t5 boss gap at skill %g -> every %g waves, %g big ones\n"),
		                         sk,
		                         t0,
		                         1.0f + qc::VR_ARENA_BossTwice ()));
		sk = sk + 1.0f;
	}
	qc::VR_AT_SetSkill (0.0f);
	qc::VR_AT_Check (float (!qc::VR_ARENA_IsBossWave (5.0f)), QS ("no boss wave on wave 5 at Easy"));
	qc::VR_AT_Check (qc::VR_ARENA_IsBossWave (6.0f), QS ("the boss wave comes on wave 6 at Easy"));
	qc::VR_AT_Check (qc::VR_ARENA_IsBossWave (12.0f), QS ("and on wave 12 (a boss every 6 there)"));
	qc::VR_AT_SetSkill (1.0f);
	qc::VR_AT_Check (float (qc::VR_ARENA_IsBossWave (5.0f) && !qc::VR_ARENA_IsBossWave (6.0f)),
	                 QS ("at Normal wave 5 as the knob says"));
	qc::VR_AT_SetSkill (3.0f);
	qc::VR_AT_Check (qc::VR_ARENA_IsBossWave (5.0f), QS ("and at Nightmare"));
	bi::cvar_set (QS ("vr_arena_skill_impact"), QS ("0"));
	sk = 0.0f;
	while (frame.turn () && (sk <= 3.0f))
	{
		qc::VR_AT_SetSkill (sk);
		qc::VR_AT_Check (float (qc::VR_ARENA_BossEvery () == 5.0f),
		                 QS ("at impact 0 the gap is vr_arena_boss_every at every skill"));
		qc::VR_AT_Check (float (!qc::VR_ARENA_BossTwice ()), QS ("at impact 0 a boss wave brings the one it always had"));
		sk = sk + 1.0f;
	}
	bi::cvar_set (QS ("vr_arena_skill_impact"), QS ("1"));
	bi::cvar_set (QS ("vr_arena_boss_every"), QS ("0"));
	sk = 0.0f;
	while (frame.turn () && (sk <= 3.0f))
	{
		qc::VR_AT_SetSkill (sk);
		qc::VR_AT_Check (float ((qc::VR_ARENA_BossEvery () == 0.0f) && !qc::VR_ARENA_IsBossWave (5.0f) &&
		                        !qc::VR_ARENA_IsBossWave (6.0f)),
		                 QS ("vr_arena_boss_every 0 means no boss waves at any skill"));
		sk = sk + 1.0f;
	}
	bi::cvar_set (QS ("vr_arena_boss_every"), QS ("5"));
	qc::VR_AT_SetSkill (1.0f);
	qc::VR_AT5_BossPlan (5.0f, 0.0f, 0.0f, QS ("Easy holds its boss wave back"));
	qc::VR_AT5_BossPlan (6.0f, 0.0f, 1.0f, QS ("Easy's boss wave, a wave later"));
	qc::VR_AT5_BossPlan (12.0f, 0.0f, 1.0f, QS ("Easy's next one"));
	qc::VR_AT5_BossPlan (5.0f, 1.0f, 1.0f, QS ("Normal's boss wave"));
	qc::VR_AT5_BossPlan (10.0f, 1.0f, 1.0f, QS ("and the next, still the one it had"));
	qc::VR_AT5_BossPlan (5.0f, 2.0f, 1.0f, QS ("Hard's"));
	qc::VR_AT5_BossPlan (5.0f, 3.0f, 2.0f, QS ("Nightmare brings two at once"));
	qc::VR_AT5_BossPlan (10.0f, 3.0f, 2.0f, QS ("two on every boss wave there"));
	qc::VR_AT5_BossPlan (15.0f, 3.0f, 2.0f, QS ("two even where its boss is a death knight"));
	qc::VR_AT_SetSkill (3.0f);
	qc::VR_ARENA_Plan (10.0f);
	qc::VR_AT_Check (float ((G->ar_plan_boss[0] == 1.0f) && (G->ar_plan_boss[1] == 2.0f)),
	                 QS ("its second big one is the flagged half one"));
	qc::VR_AT_Check (float ((G->ar_plan_kind[0] == qk::AR_SP_OGRE) && (G->ar_plan_kind[1] == qk::AR_SP_OGRE)),
	                 QS ("the same ogre twice"));
	qc::VR_ARENA_Plan (15.0f);
	float t1 = G->ar_plan_kind[1] == qk::AR_SP_HKNIGHT;
	qc::VR_AT_Check (float ((G->ar_plan_kind[0] == qk::AR_SP_HKNIGHT) && t1),
	                 QS ("the same death knight twice where its boss is one"));
	bi::dprint (bi::sprintf (QS ("arena: t5 a Nightmare boss wave plans kind %g (boss %g) and %g (boss %g)\n"),
	                         G->ar_plan_kind[0],
	                         G->ar_plan_boss[0],
	                         G->ar_plan_kind[1],
	                         G->ar_plan_boss[1]));
	qc::VR_AT_SetSkill (1.0f);
	sk = 0.0f;
	while (frame.turn () && (sk <= 3.0f))
	{
		qc::VR_AT_SetSkill (sk);
		float want1 = sk < 1.0f ? 76.0f : (sk < 2.0f ? 101.0f : (sk < 3.0f ? 126.0f : 151.0f));
		float want2 = sk < 1.0f ? 38.0f : (sk < 2.0f ? 51.0f : (sk < 3.0f ? 63.0f : 76.0f));
		t0 = qc::VR_ARENA_BossHealth (80.0f, 1.0f) == want1;
		bi::sprintf (QS ("a boss's bulk at skill %g is %g"), sk, want1);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = qc::VR_ARENA_BossHealth (80.0f, 2.0f) == want2;
		bi::sprintf (QS ("and its second half that (%g) at skill %g"), want2, sk);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = qc::VR_ARENA_BossHealth (80.0f, 1.0f);
		F (OFS_RETURN) = qc::VR_ARENA_BossHealth (80.0f, 2.0f);
		bi::dprint (bi::sprintf (QS ("arena: t5 boss bulk at skill %g -> %g and %g\n"), sk, t0, F (OFS_RETURN)));
		sk = sk + 1.0f;
	}
	bi::cvar_set (QS ("vr_arena_skill_impact"), QS ("0"));
	sk = 0.0f;
	while (frame.turn () && (sk <= 3.0f))
	{
		qc::VR_AT_SetSkill (sk);
		qc::VR_AT_Check (float ((qc::VR_ARENA_BossHealth (80.0f, 1.0f) == 101.0f) &&
		                        (qc::VR_ARENA_BossHealth (80.0f, 2.0f) == 51.0f)),
		                 QS ("at impact 0 a boss is vr_arena_boss_health's own bulk at every skill"));
		sk = sk + 1.0f;
	}
	bi::cvar_set (QS ("vr_arena_skill_impact"), QS ("1"));
	qc::VR_AT_SetSkill (3.0f);
	bi::cvar_set (QS ("vr_arena_boss_health"), QS ("2"));
	qc::VR_AT_Check (float (qc::VR_ARENA_BossHealth (80.0f, 1.0f) == 241.0f),
	                 QS ("vr_arena_boss_health 2 times Nightmare's 1.5"));
	qc::VR_AT_Check (float (qc::VR_ARENA_BossHealth (80.0f, 2.0f) == 121.0f), QS ("and its second one half that"));
	bi::cvar_set (QS ("vr_arena_boss_health"), QS ("1.25"));
	bi::cvar_set (QS ("vr_arena_skill_impact"), QS ("4"));
	qc::VR_AT_SetSkill (0.0f);
	qc::VR_AT_Check (float ((qc::VR_ARENA_BossHealth (80.0f, 1.0f) == 1.0f) &&
	                        (qc::VR_ARENA_BossHealth (80.0f, 2.0f) == 1.0f)),
	                 QS ("a boss is never left with no bulk"));
	bi::cvar_set (QS ("vr_arena_skill_impact"), QS ("1"));
	qc::VR_AT_SetSkill (1.0f);
}

// vr_arena_test.qc:1129
float VR_AT5_ArmourGap ()
{
	QCPP_FN (VR_AT5_ArmourGap);
	float first = 0.0f;
	float w = 1.0f;
	while (frame.turn () && (w <= 24.0f))
	{
		if (!QI (qc::VR_ARENA_ArmourKind (w)))
		{
		}
		else if (!QI (first))
		{
			first = w;
		}
		else
		{
			return w - first;
		}
		w = w + 1.0f;
	}
	return 0.0f;
}

// vr_arena_test.qc:1143
float VR_AT5_OfferDupes (float xWave)
{
	QCPP_FN (VR_AT5_OfferDupes);
	float dup = 0.0f;
	qc::VR_ARK_Choose (xWave);
	float i = 0.0f;
	while (frame.turn () && (i < G->ark_offer_n))
	{
		float j = i + 1.0f;
		while (frame.turn () && (j < G->ark_offer_n))
		{
			float t0 = game::at (G->ark_offer_bit, i);
			if (t0 == game::at (G->ark_offer_bit, j))
			{
				dup = dup + 1.0f;
			}
			j = j + 1.0f;
		}
		i = i + 1.0f;
	}
	return dup;
}

// vr_arena_test.qc:1159
void VR_AT5_Supplies ()
{
	QCPP_FN (VR_AT5_Supplies);
	float sk = 0.0f;
	while (frame.turn () && (sk <= 3.0f))
	{
		qc::VR_AT_SetSkill (sk);
		float want = sk < 1.0f ? 3.0f : (sk < 2.0f ? 2.0f : (sk < 3.0f ? 2.0f : 1.0f));
		float t0 = qc::VR_ARENA_MedkitCount (3.0f) == want;
		bi::sprintf (QS ("a wave clear drops %g medkits at skill %g"), want, sk);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = qc::VR_ARENA_MedkitCount (9.0f) == want;
		bi::sprintf (QS ("its medkits do not thin out with the wave (skill %g)"), sk);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		want = sk < 1.0f ? 3.0f : (sk < 2.0f ? 4.0f : (sk < 3.0f ? 5.0f : 6.0f));
		t0 = qc::VR_AT5_ArmourGap () == want;
		bi::sprintf (QS ("an armour every %g waves at skill %g"), want, sk);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		want = sk < 1.0f ? 75.0f : (sk < 2.0f ? 100.0f : (sk < 3.0f ? 125.0f : 150.0f));
		t0 = qc::VR_ARENA_KillScore (1.0f, 0.0f) == want;
		bi::sprintf (QS ("a first rung kill is worth %g at skill %g"), want, sk);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		want = sk < 1.0f ? 900.0f : (sk < 2.0f ? 1200.0f : (sk < 3.0f ? 1500.0f : 1800.0f));
		t0 = qc::VR_ARENA_KillScore (3.0f, 1.0f) == want;
		bi::sprintf (QS ("a third rung boss is worth %g at skill %g"), want, sk);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		want = sk < 1.0f ? 563.0f : (sk < 2.0f ? 750.0f : (sk < 3.0f ? 938.0f : 1125.0f));
		t0 = qc::VR_ARENA_WaveBonus (3.0f) == want;
		bi::sprintf (QS ("a wave clear's bonus is %g at skill %g"), want, sk);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		want = sk < 1.0f ? 2.0f : (sk < 2.0f ? 3.0f : (sk < 3.0f ? 4.0f : 5.0f));
		t0 = qc::VR_ARK_Opt_Count () == want;
		bi::sprintf (QS ("a boss clear offers %g cards at skill %g"), want, sk);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = qc::VR_ARENA_MedkitCount (3.0f);
		float t1 = qc::VR_AT5_ArmourGap ();
		float t2 = qc::VR_ARENA_KillScore (1.0f, 0.0f);
		float t3 = qc::VR_ARENA_WaveBonus (3.0f);
		F (OFS_RETURN) = qc::VR_ARK_Opt_Count ();
		bi::dprint (
		    bi::sprintf (QS ("arena: t5 at skill %g: %g medkits, an armour every %g waves, a kill %g, a clear %g, %g cards\n"),
		                 sk,
		                 t0,
		                 t1,
		                 t2,
		                 t3,
		                 F (OFS_RETURN)));
		sk = sk + 1.0f;
	}
	qc::VR_AT_SetSkill (0.0f);
	qc::VR_AT_Check (float ((qc::VR_ARENA_ArmourKind (3.0f) == 1.0f) && (qc::VR_ARENA_ArmourKind (4.0f) == 0.0f)),
	                 QS ("at Easy its armour comes on wave 3, not 4"));
	qc::VR_AT_SetSkill (3.0f);
	qc::VR_AT_Check (float ((qc::VR_ARENA_ArmourKind (4.0f) == 0.0f) && (qc::VR_ARENA_ArmourKind (6.0f) == 1.0f)),
	                 QS ("at Nightmare it waits until wave 6"));
	qc::VR_AT_Check (float ((qc::VR_ARENA_ArmourKind (12.0f) != 0.0f) && (qc::VR_ARENA_ArmourKind (18.0f) == 2.0f)),
	                 QS ("and the heavier one still from wave 12 on"));
	qc::VR_AT_SetSkill (1.0f);
	bi::cvar_set (QS ("vr_arena_medkits_after"), QS ("4"));
	qc::VR_AT_SetSkill (0.0f);
	qc::VR_AT_Check (float (qc::VR_ARENA_MedkitCount (3.0f) == qk::AR_KIT_MAX),
	                 QS ("an Easy clear never drops more than vr_arena_medkits_after's 4"));
	qc::VR_AT_SetSkill (3.0f);
	qc::VR_AT_Check (float (qc::VR_ARENA_MedkitCount (3.0f) == 3.0f),
	                 QS ("a Nightmare clear thins even vr_arena_medkits_after 4 (to 3)"));
	bi::cvar_set (QS ("vr_arena_medkits_after"), QS ("1"));
	sk = 0.0f;
	while (frame.turn () && (sk <= 3.0f))
	{
		qc::VR_AT_SetSkill (sk);
		qc::VR_AT_Check (float (qc::VR_ARENA_MedkitCount (3.0f) >= 1.0f),
		                 QS ("a wave clear still gives at least one medkit"));
		sk = sk + 1.0f;
	}
	bi::cvar_set (QS ("vr_arena_medkits_after"), QS ("0"));
	sk = 0.0f;
	while (frame.turn () && (sk <= 3.0f))
	{
		qc::VR_AT_SetSkill (sk);
		qc::VR_AT_Check (float (qc::VR_ARENA_MedkitCount (3.0f) == 0.0f),
		                 QS ("vr_arena_medkits_after 0: no medkits at any skill"));
		sk = sk + 1.0f;
	}
	bi::cvar_set (QS ("vr_arena_armor_every"), QS ("12"));
	qc::VR_AT_SetSkill (3.0f);
	qc::VR_AT_Check (float (qc::VR_AT5_ArmourGap () == qk::AR_ARMOR_MAX),
	                 QS ("a Nightmare gap never stretches past vr_arena_armor_every's 12"));
	bi::cvar_set (QS ("vr_arena_armor_every"), QS ("0"));
	sk = 0.0f;
	while (frame.turn () && (sk <= 3.0f))
	{
		qc::VR_AT_SetSkill (sk);
		qc::VR_AT_Check (float (qc::VR_AT5_ArmourGap () == 0.0f), QS ("vr_arena_armor_every 0: no armour at any skill"));
		sk = sk + 1.0f;
	}
	bi::cvar_set (QS ("vr_arena_score_kill"), QS ("50"));
	qc::VR_AT_SetSkill (0.0f);
	qc::VR_AT_Check (float (qc::VR_ARENA_KillScore (1.0f, 0.0f) == 38.0f), QS ("vr_arena_score_kill 50 at Easy is 38"));
	qc::VR_AT_SetSkill (3.0f);
	qc::VR_AT_Check (float (qc::VR_ARENA_KillScore (1.0f, 0.0f) == 75.0f), QS ("and at Nightmare 75"));
	bi::cvar_set (QS ("vr_arena_score_kill"), QS ("1"));
	qc::VR_AT_SetSkill (0.0f);
	qc::VR_AT_Check (float (qc::VR_ARENA_KillScore (1.0f, 0.0f) >= 1.0f), QS ("a kill is never worth nothing"));
	bi::cvar_set (QS ("vr_arena_score_kill"), QS ("100"));
	bi::cvar_set (QS ("vr_arena_perk_count"), QS ("5"));
	qc::VR_AT_SetSkill (3.0f);
	qc::VR_AT_Check (float (qc::VR_ARK_Opt_Count () == qk::ARK_POOL_N),
	                 QS ("a Nightmare boss clear never offers more than the pool's size"));
	qc::VR_AT_Check (float (qc::VR_AT5_OfferDupes (5.0f) == 0.0f), QS ("and its offer is a different perk on each card"));
	qc::VR_AT_SetSkill (0.0f);
	qc::VR_AT_Check (float (qc::VR_ARK_Opt_Count () == 4.0f), QS ("an Easy one offers four of them"));
	qc::VR_AT_Check (float (qc::VR_AT5_OfferDupes (10.0f) == 0.0f), QS ("and nothing is offered twice there either"));
	bi::cvar_set (QS ("vr_arena_perk_count"), QS ("3"));
	// (the knobs back to their defaults first: this block reads vr_arena_medkits_after 2 ...)
	qc::VR_AT_SetDefaults ();
	bi::cvar_set (QS ("vr_arena_skill_impact"), QS ("0"));
	sk = 0.0f;
	while (frame.turn () && (sk <= 3.0f))
	{
		qc::VR_AT_SetSkill (sk);
		qc::VR_AT_Check (float (qc::VR_ARENA_MedkitCount (3.0f) == 2.0f),
		                 QS ("at impact 0 a wave clear drops vr_arena_medkits_after's 2"));
		qc::VR_AT_Check (float (qc::VR_AT5_ArmourGap () == 4.0f),
		                 QS ("at impact 0 an armour comes every vr_arena_armor_every's 4"));
		qc::VR_AT_Check (float (qc::VR_ARENA_KillScore (1.0f, 0.0f) == 100.0f),
		                 QS ("at impact 0 a kill is vr_arena_score_kill's 100"));
		qc::VR_AT_Check (float (qc::VR_ARENA_WaveBonus (3.0f) == 750.0f), QS ("at impact 0 a clear is 250 times the wave"));
		qc::VR_AT_Check (float (qc::VR_ARK_Opt_Count () == 3.0f),
		                 QS ("at impact 0 a boss clear offers vr_arena_perk_count's 3"));
		sk = sk + 1.0f;
	}
	// (the knobs back to their defaults, the skill back to Normal)
	qc::VR_AT_SetDefaults ();
}

// vr_arena_test.qc:1259
void VR_AT5_BossWave ()
{
	QCPP_FN (VR_AT5_BossWave);
	if (!G->ar_mgr)
	{
		F (OFS_PARM0) = 0.0f;
		I (OFS_PARM1) = QS ("test 5's live boss wave needs the arena on (vr_arena 1)").id ();
		QCPP_CALL (754756, 2, game::entry<qc::VR_AT_Check>);
		qc::VR_AT_End ();
		return;
	}
	qc::VR_AT_SetSkill (3.0f);
	qc::VR_AT_Check (qc::VR_ARENA_IsBossWave (5.0f), QS ("wave 5 is a boss wave at Nightmare"));
	qc::VR_ARENA_FastForward (5.0f);
	G->vr_at_step = 1.0f;
	G->vr_at_until = G->time + 90.0f;
	bi::dprint (QS ("arena: t5 boss wave (Nightmare)\n"));
}

// vr_arena_test.qc:1275
// A boss's health with an elite's health factor taken out (VR_Attr_Gain's ceil(health * h) undone: h >= 1).
static float VR_AT5_PlanBulk (int b)
{
	const float health = E (b)->health;
	if (!(int (E (b)->vr_attrs) & int (2.0f))) // (VR_ATTR_ELITE)
		return health;
	const float h = qc::VR_Attr_StatOf (2.0f, 9.0f); // (VR_ATTR_ST_HEALTH)
	return h > 1.0f ? qbi::floor (health / h + 0.001f) : health;
}

void VR_AT5_Frame ()
{
	QCPP_FN (VR_AT5_Frame);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	float t0;
	int boss1 = G->world.ofs ();
	int boss2 = G->world.ofs ();
	float n = 0.0f;
	if (G->vr_at_step != 1.0f)
	{
		return;
	}
	// (its jump has not landed yet)
	if (G->ar_wave < 5.0f)
	{
		return;
	}
	int e = bi::findflags (G->world, fld::ar_slot, 5.0f).ofs ();
	while (frame.turn () && e)
	{
		t0 = E (e)->health > 0.0f;
		if (QI (t0))
		{
			t1 = E (e)->ar_tier >= qk::AR_BOSS_MARK;
		}
		if (t0 && t1)
		{
			n = n + 1.0f;
			if (boss1 == G->world.ofs ())
			{
				boss1 = e;
			}
			else if (boss2 == G->world.ofs ())
			{
				boss2 = e;
			}
		}
		e = bi::findflags (Ent (e), fld::ar_slot, 5.0f).ofs ();
	}
	// (its second big one comes a beat after the first)
	if (n < 2.0f)
	{
		return;
	}
	t0 = n == 2.0f;
	bi::sprintf (QS ("a Nightmare boss wave has its two big ones in the field (%g)"), n);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_AT_Check (float ((E (boss1)->vr_ag == 1.0f) && (E (boss2)->vr_ag == 1.0f)), QS ("both of them armed humanoids"));
	// VR_AT_Check(boss1.ar_tier == 1 + AR_BOSS_MARK && boss2.ar_tier == 1 + AR_BOSS_MARK, "both worth a boss's tier");
	qc::VR_AT_Check (float ((E (boss1)->ar_tier == 9.0f) && (E (boss2)->ar_tier == 9.0f)), QS ("both worth a boss's tier"));
	qc::VR_AT_Check (float (QCPP_SEQ (E (boss1)->classname, E (boss2)->classname)), QS ("the same kind of big one"));
	// (An elite's bulk is its plan's times the elite's health factor, ceil'd: taken out again here. The arena makes its
	// armed humanoids elites from vr_elite_arena_wave 4 by a hash of wave and index (ROUND26 "Enemy attributes; the
	// elite"): wave 5's second big one is one, 76 * 1.5 = 114; testfix1.)
	// hi = max(VR_AT5_PlanBulk(boss1), VR_AT5_PlanBulk(boss2));
	float hi = qbi::max_ (VR_AT5_PlanBulk (boss1), VR_AT5_PlanBulk (boss2));
	// lo = min(VR_AT5_PlanBulk(boss1), VR_AT5_PlanBulk(boss2));
	float lo = qbi::min_ (VR_AT5_PlanBulk (boss1), VR_AT5_PlanBulk (boss2));
	t0 = (hi == 151.0f) && (lo == 76.0f);
	bi::sprintf (QS ("their bulk %g and %g (want 151 and 76)"), hi, lo);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	bi::dprint (bi::sprintf (QS ("arena: t5 live boss wave %g: bulk %g and %g, tiers %g and %g, %s\n"),
	                         G->ar_wave,
	                         hi,
	                         lo,
	                         E (boss1)->ar_tier,
	                         E (boss2)->ar_tier,
	                         E (boss1)->classname.bits ()));
	G->vr_at_step = 0.0f;
	qc::VR_AT_End ();
}

// vr_arena_test.qc:1317
void VR_AT5_Scaling ()
{
	QCPP_FN (VR_AT5_Scaling);
	float t0;
	qc::VR_AT_SetSkill (0.0f);
	float w1easy = qc::VR_AT5_PlanSize (1.0f);
	qc::VR_AT_SetSkill (1.0f);
	float w1norm = qc::VR_AT5_PlanSize (1.0f);
	qc::VR_AT_SetSkill (3.0f);
	float w1night = qc::VR_AT5_PlanSize (1.0f);
	qc::VR_AT_Check (float (w1easy == 1.0f), QS ("wave 1 at Easy is a single unarmed grunt"));
	bool t1 = w1norm <= 2.0f;
	qc::VR_AT_Check (float ((w1norm >= 1.0f) && t1), QS ("wave 1 at Normal is one or two grunts"));
	qc::VR_AT_Check (float (w1night >= w1norm), QS ("wave 1 at Nightmare is not thinner than at Normal"));
	bi::dprint (bi::sprintf (QS ("arena: t5 wave 1 -> %g %g %g foes (Easy Normal Nightmare)\n"), w1easy, w1norm, w1night));
	qc::VR_AT5_PlanSizes (6.0f, 5.0f, 5.0f, 5.0f, 6.0f, QS ("wave 6"));
	qc::VR_AT5_PlanSizes (11.0f, 5.0f, 7.0f, 8.0f, 10.0f, QS ("wave 11"));
	qc::VR_AT5_PlanSizes (14.0f, 5.0f, 6.0f, 7.0f, 8.0f, QS ("wave 14"));
	qc::VR_AT5_PlanSizes (15.0f, 5.0f, 6.0f, 7.0f, 8.0f, QS ("wave 15 (a boss wave)"));
	qc::VR_AT5_Caps (8.0f, 6.0f, 8.0f, 10.0f, 12.0f);
	// (16 at Nightmare: AR_FIELD_MAX holds)
	qc::VR_AT5_Caps (12.0f, 9.0f, 12.0f, 15.0f, 16.0f);
	float w = 1.0f;
	while (frame.turn () && (w <= 40.0f))
	{
		qc::VR_AT_SetSkill (3.0f);
		qc::VR_ARENA_Plan (w);
		// VR_AT_Check(ar_plan_n >= 1 && ar_plan_n <= AR_PLAN_MAX, sprintf("wave %g at Nightmare plans within the cap", w));
		t0 = (G->ar_plan_n >= 1.0f) && (G->ar_plan_n <= 40.0f);
		bi::sprintf (QS ("wave %g at Nightmare plans within the cap"), w);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_AT_SetSkill (1.0f);
		qc::VR_ARENA_Plan (w);
		// VR_AT_Check(ar_plan_n >= 1 && ar_plan_n <= AR_PLAN_MAX, sprintf("wave %g at Normal plans within the cap", w));
		t1 = G->ar_plan_n <= 40.0f;
		t0 = (G->ar_plan_n >= 1.0f) && t1;
		bi::sprintf (QS ("wave %g at Normal plans within the cap"), w);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		w = w + 1.0f;
	}
	bi::cvar_set (QS ("vr_arena_max_alive"), QS ("0"));
	qc::VR_AT_SetSkill (3.0f);
	qc::VR_AT_Check (float (qc::VR_ARENA_FieldCap () == 1.0f),
	                 QS ("vr_arena_max_alive 0 plays by its clamp (one foe up at once)"));
	bi::cvar_set (QS ("vr_arena_max_alive"), QS ("99"));
	// VR_AT_Check(VR_ARENA_FieldCap() == AR_FIELD_MAX, "vr_arena_max_alive 99 plays by its clamp (AR_FIELD_MAX)");
	qc::VR_AT_Check (float (qc::VR_ARENA_FieldCap () == 16.0f),
	                 QS ("vr_arena_max_alive 99 plays by its clamp (AR_FIELD_MAX)"));
	bi::cvar_set (QS ("vr_arena_max_alive"), QS ("8"));
	qc::VR_AT_SetSkill (1.0f);
	bi::cvar_set (QS ("vr_arena_skill_impact"), QS ("4"));
	qc::VR_AT_SetSkill (0.0f);
	qc::VR_AT_Check (float (qc::VR_ARENA_FieldCap () == 1.0f), QS ("a factor of 0 leaves the field's cap at one"));
	w = 1.0f;
	while (frame.turn () && (w <= 20.0f))
	{
		qc::VR_ARENA_Plan (w);
		t0 = G->ar_plan_n >= 1.0f;
		bi::sprintf (QS ("wave %g still plans a foe at a factor of 0"), w);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		w = w + 1.0f;
	}
	bi::cvar_set (QS ("vr_arena_skill_impact"), QS ("1"));
	qc::VR_AT_SetSkill (1.0f);
	qc::VR_AT_SetSkill (0.0f);
	t0 = qc::VR_ARENA_SkillTime (6.0f, 1.0f) == 8.0f;
	if (QI (t0))
	{
		F (OFS_PARM0) = qc::VR_ARENA_Opt_Gap ();
		F (OFS_PARM1) = qk::AR_TICK;
		QCPP_CALL (755034, 2, game::entry<qc::VR_ARENA_SkillTime>);
		t1 = F (OFS_RETURN) == 2.0f;
	}
	qc::VR_AT_Check (float (t0 && t1), QS ("at Easy the arena waits longer between waves and between its foes"));
	qc::VR_AT_SetSkill (1.0f);
	t0 = qc::VR_ARENA_SkillTime (6.0f, 1.0f) == 6.0f;
	if (QI (t0))
	{
		F (OFS_PARM0) = qc::VR_ARENA_Opt_Gap ();
		F (OFS_PARM1) = qk::AR_TICK;
		QCPP_CALL (755049, 2, game::entry<qc::VR_ARENA_SkillTime>);
		t1 = F (OFS_RETURN) == 1.5f;
	}
	qc::VR_AT_Check (float (t0 && t1), QS ("at Normal the beats are the knobs themselves"));
	qc::VR_AT_SetSkill (2.0f);
	t0 = qc::VR_ARENA_SkillTime (6.0f, 1.0f) == 4.80000019f;
	if (QI (t0))
	{
		F (OFS_PARM0) = qc::VR_ARENA_Opt_Gap ();
		F (OFS_PARM1) = qk::AR_TICK;
		QCPP_CALL (755064, 2, game::entry<qc::VR_ARENA_SkillTime>);
		t1 = F (OFS_RETURN) == 1.20000005f;
	}
	qc::VR_AT_Check (float (t0 && t1), QS ("at Hard they are shorter"));
	qc::VR_AT_SetSkill (3.0f);
	t0 = qc::VR_ARENA_SkillTime (6.0f, 1.0f) == 4.0f;
	if (QI (t0))
	{
		F (OFS_PARM0) = qc::VR_ARENA_Opt_Gap ();
		F (OFS_PARM1) = qk::AR_TICK;
		QCPP_CALL (755079, 2, game::entry<qc::VR_ARENA_SkillTime>);
		t1 = F (OFS_RETURN) == 1.0f;
	}
	qc::VR_AT_Check (float (t0 && t1), QS ("at Nightmare shortest"));
	F (OFS_PARM0) = qc::VR_ARENA_Opt_Gap ();
	F (OFS_PARM1) = qk::AR_TICK;
	QCPP_CALL (755087, 2, game::entry<qc::VR_ARENA_SkillTime>);
	qc::VR_AT_Check (float (F (OFS_RETURN) >= qk::AR_TICK), QS ("a wave's foes never come in faster than its beat"));
	bi::cvar_set (QS ("vr_arena_skill_impact"), QS ("4"));
	qc::VR_AT_SetSkill (0.0f);
	qc::VR_AT_Check (float (qc::VR_ARENA_SkillTime (6.0f, 1.0f) == 6.0f),
	                 QS ("a factor of 0 leaves the beats as the knobs set them"));
	bi::cvar_set (QS ("vr_arena_skill_impact"), QS ("1"));
	bi::dprint (QS ("arena: t5 beats: wave delay 8 6 4.8 4 and spawn gap 2 1.5 1.2 1 (Easy Normal Hard Nightmare)\n"));
	qc::VR_AT_SetSkill (1.0f);
}

// vr_arena_test.qc:1395
void VR_AT5_Begin ()
{
	QCPP_FN (VR_AT5_Begin);
	bi::cvar_set (QS ("vr_arena_skill_impact"), QS ("1"));
	// the table's own steps
	qc::VR_AT5_FactorAt (1.0f, qk::VR_AT5_EASY, qk::VR_AT5_HARD, qk::VR_AT5_NIGHTMARE, QS ("impact 1"));
	// the skill changes nothing
	qc::VR_AT5_FactorAt (0.0f, 1.0f, 1.0f, 1.0f, QS ("impact 0"));
	// the deviation from 1 doubled
	qc::VR_AT5_FactorAt (2.0f, 0.5f, 1.5f, 2.0f, QS ("impact 2"));
	bi::cvar_set (QS ("vr_arena_skill_impact"), QS ("10"));
	qc::VR_AT_SetSkill (1.0f);
	qc::VR_AT_Check (float (qc::VR_ARENA_Skill (0.0f, 5.0f, 9.0f) == 1.0f), QS ("Normal is always as the knobs say"));
	qc::VR_AT_SetSkill (0.0f);
	qc::VR_AT_Check (float (qc::VR_ARENA_Skill (0.0f, 2.0f, 3.0f) == 0.0f), QS ("the factor is never below 0"));
	bi::cvar_set (QS ("vr_arena_skill_impact"), QS ("1"));
	qc::VR_AT_SetSkill (0.0f);
	float soft = qc::VR_AT5_Factor ();
	qc::VR_AT_SetSkill (2.0f);
	float hard = qc::VR_AT5_Factor ();
	qc::VR_AT_SetSkill (3.0f);
	float worst = qc::VR_AT5_Factor ();
	qc::VR_AT_Check (float ((soft < 1.0f) && (hard > 1.0f) && (worst > hard)),
	                 QS ("Easy softer, Hard and Nightmare harder"));
	// (what the factor does to a wave: its counts, the field's cap, the arena's beats)
	qc::VR_AT5_Scaling ();
	qc::VR_AT5_Gate (qk::AR_W_TIER2, 13.0f, 10.0f, 8.0f, 6.0f, QS ("the ladder's second rung"));
	qc::VR_AT5_Gate (qk::AR_W_TIER3, 21.0f, 18.0f, 16.0f, 14.0f, QS ("the ladder's third rung"));
	qc::VR_AT5_Gate (qk::AR_W_KNIGHT, 7.0f, 4.0f, 2.0f, 2.0f, QS ("the knights"));
	qc::VR_AT5_Gate (qk::AR_W_DOG, 9.0f, 6.0f, 4.0f, 2.0f, QS ("the dogs"));
	qc::VR_AT5_Gate (qk::AR_W_OGRE, 11.0f, 8.0f, 6.0f, 4.0f, QS ("the ogres"));
	qc::VR_AT5_Gate (qk::AR_W_FIEND, 15.0f, 12.0f, 10.0f, 8.0f, QS ("the fiends"));
	qc::VR_AT5_Gate (qk::AR_W_HKNIGHT, 19.0f, 16.0f, 14.0f, 12.0f, QS ("the death knights"));
	qc::VR_AT5_Gate (4.0f, 7.0f, 4.0f, 2.0f, 2.0f, QS ("the unarmed window of the early waves"));
	bi::cvar_set (QS ("vr_arena_skill_impact"), QS ("0"));
	qc::VR_AT5_Gate (qk::AR_W_FIEND, 12.0f, 12.0f, 12.0f, 12.0f, QS ("the fiends at impact 0"));
	bi::cvar_set (QS ("vr_arena_skill_impact"), QS ("2"));
	qc::VR_AT5_Gate (qk::AR_W_HKNIGHT, 22.0f, 16.0f, 12.0f, 8.0f, QS ("the death knights at impact 2"));
	bi::cvar_set (QS ("vr_arena_skill_impact"), QS ("4"));
	qc::VR_AT5_Gate (qk::AR_W_HKNIGHT, 28.0f, 16.0f, 8.0f, 2.0f, QS ("the death knights at impact 4 (wave 2 is the floor)"));
	bi::cvar_set (QS ("vr_arena_skill_impact"), QS ("1"));
	// (the first waves' unarmed share and its window)
	qc::VR_AT5_Early ();
	// (which species, and which boss, from which wave)
	qc::VR_AT5_Bestiary ();
	// (the live plans obey the gates at Normal ...)
	qc::VR_AT5_ObeyGates (1.0f);
	// (... and at Nightmare, where everything arrives early)
	qc::VR_AT5_ObeyGates (3.0f);
	// (a boss wave's gap, how many big ones it brings, and how big they are)
	qc::VR_AT5_Bosses ();
	// (a wave clear's medkits and armour, a kill's and a clear's score, a boss clear's offers)
	qc::VR_AT5_Supplies ();
	qc::VR_AT5_BossWave ();
}

// vr_arena_test.qc:1456
float VR_AT_LyingBodies ()
{
	QCPP_FN (VR_AT_LyingBodies);
	float n = 0.0f;
	int e = bi::findflags (G->world, fld::ar_expiring, 1.0f).ofs ();
	while (frame.turn () && e)
	{
		n = n + qc::VR_ARENA_BodyLies (Ent (e));
		e = bi::findflags (Ent (e), fld::ar_expiring, 1.0f).ofs ();
	}
	return n;
}

// vr_arena_test.qc:1465
float VR_AT_FoeGuns ()
{
	QCPP_FN (VR_AT_FoeGuns);
	float n = 0.0f;
	int e = bi::find (G->world, fld::classname, QS ("thrown_weapon")).ofs ();
	while (frame.turn () && e)
	{
		n = n + qc::VR_EnemyWeapons_CountedIn (Ent (e), 1.0f);
		e = bi::find (Ent (e), fld::classname, QS ("thrown_weapon")).ofs ();
	}
	return n;
}

// vr_arena_test.qc:1474
float VR_AT_Live (Ent xEnt)
{
	QCPP_FN (VR_AT_Live);
	if (xEnt == G->world)
	{
		return 0.0f;
	}
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		if (e == xEnt.ofs ())
		{
			return 1.0f;
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	return 0.0f;
}

// vr_arena_test.qc:1509
float VR_AT6_Edicts ()
{
	QCPP_FN (VR_AT6_Edicts);
	float n = 0.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		n = n + 1.0f;
		e = bi::nextent (Ent (e)).ofs ();
	}
	return n;
}

// vr_arena_test.qc:1517
float VR_AT6_CountClass (Str xClass)
{
	QCPP_FN (VR_AT6_CountClass);
	float n = 0.0f;
	int e = bi::find (G->world, fld::classname, xClass).ofs ();
	while (frame.turn () && e)
	{
		n = n + 1.0f;
		e = bi::find (Ent (e), fld::classname, xClass).ofs ();
	}
	return n;
}

// vr_arena_test.qc:1525
float VR_AT6_Drops ()
{
	QCPP_FN (VR_AT6_Drops);
	int t1 = I (87717); // (read before written on a path: the VM's slot)
	float n = 0.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		// (a drop still lying there: not picked up)
		float t0 = E (e)->ar_drop > 0.0f;
		if (QI (t0))
		{
			t1 = QI (QCPP_SNE (E (e)->model, QS ("")));
		}
		if (t0 && QF (t1))
		{
			n = n + 1.0f;
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	return n;
}

// vr_arena_test.qc:1537
float VR_AT6_Bodies ()
{
	QCPP_FN (VR_AT6_Bodies);
	float n = 0.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		if (E (e)->ar_slot < 0.0f)
		{
			n = n + 1.0f;
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	return n;
}

// vr_arena_test.qc:1550
float VR_AT6_Stuck ()
{
	QCPP_FN (VR_AT6_Stuck);
	float n = 0.0f;
	int e = bi::find (G->world, fld::classname, QS ("thrown_weapon")).ofs ();
	while (frame.turn () && e)
	{
		int t0 = QI (QCPP_SNE (E (e)->model, QS ("")));
		if (t0)
		{
			F (OFS_RETURN) = qc::VR_AxeStick_IsStuck (Ent (e));
		}
		if (QF (t0) && F (OFS_RETURN))
		{
			n = n + 1.0f;
		}
		e = bi::find (Ent (e), fld::classname, QS ("thrown_weapon")).ofs ();
	}
	return n;
}

// vr_arena_test.qc:1564
float VR_AT6_Passing (float xKept)
{
	QCPP_FN (VR_AT6_Passing);
	float t0;
	int t1 = I (87717); // (read before written on a path: the VM's slot)
	float n = 0.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		if (xKept != 0.0f)
		{
			t0 = QCPP_SEQ (E (e)->classname, QS ("thrown_weapon"));
			if (QI (t0))
			{
				t1 = QI (QCPP_SNE (E (e)->model, QS ("")));
			}
			t0 = t0 && QF (t1);
			if (QI (t0))
			{
				t1 = QI (!E (e)->vr_drop_fade);
			}
			t0 = t0 && QF (t1);
			if (QI (t0))
			{
				t1 = QI (qc::VR_AxeStick_IsStuck (Ent (e)) || (E (e)->vr_monster_drop <= 0.0f));
			}
			if (t0 && QF (t1))
			{
				t1 = QI (E (e)->weaponinst != G->world);
				n = (n + 1.0f) + QF (t1);
			}
		}
		else
		{
			t0 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
			t1 = QI ((t0 != 0.0f) && (E (e)->health > 0.0f));
			t0 = t0 && QF (t1);
			if (!QI (t0))
			{
				t1 = QI (QCPP_SEQ (E (e)->classname, QS ("vr_smallgib")));
			}
			t0 = t0 || QF (t1);
			if (!QI (t0))
			{
				t1 = QI (QCPP_SEQ (E (e)->classname, QS ("vr_limb")));
			}
			t0 = t0 || QF (t1);
			if (!QI (t0))
			{
				t1 = QI (QCPP_SEQ (E (e)->classname, QS ("vr_limb_fountain")));
			}
			t0 = t0 || QF (t1);
			if (!QI (t0))
			{
				t1 = QI (QCPP_SEQ (E (e)->classname, QS ("vr_ar_debris")));
			}
			t0 = t0 || QF (t1);
			if (!QI (t0))
			{
				t1 = QI (QCPP_SEQ (E (e)->classname, QS ("vr_blow")));
			}
			t0 = t0 || QF (t1);
			if (!QI (t0))
			{
				t1 = QI (QCPP_SEQ (E (e)->classname, QS ("bullethole")));
			}
			t0 = t0 || QF (t1);
			if (!QI (t0))
			{
				t1 = QI (QCPP_SEQ (E (e)->classname, QS ("vr_wornpack")));
			}
			if (t0 || QF (t1))
			{
				n = n + 1.0f;
			}
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	return n;
}

// vr_arena_test.qc:1597
void VR_AT_GunBad (Ent e, Str xWhy)
{
	QCPP_FN (VR_AT_GunBad);
	if (E (e)->vr_at_gunbad == 1.0f)
	{
		return;
	}
	e.set (&qfields::vr_at_gunbad, 1.0f);
	G->vr_at6_gunbad = G->vr_at6_gunbad + 1.0f;
	if (G->vr_at6_gunbad <= 8.0f)
	{
		bi::dprint (bi::sprintf (QS ("arena: t6 broken gun #%g: %s %s at %v: %s;"),
		                         G->vr_at6_gunbad,
		                         E (e)->classname.bits (),
		                         E (e)->netname.bits (),
		                         E (e)->origin,
		                         xWhy));
		bi::dprint (bi::sprintf (QS (" owner %s (health %g), alpha %g, fade %g, flags %g, solid %g, movetype %g;"),
		                         E (E (e)->owner)->classname.bits (),
		                         E (E (e)->owner)->health,
		                         E (e)->alpha,
		                         E (e)->vr_drop_fade,
		                         E (e)->flags,
		                         E (e)->solid,
		                         E (e)->movetype));
		bi::dprint (
		    bi::sprintf (QS (" nextthink in %g, born %g, now %g\n"), E (e)->nextthink - G->time, E (e)->vr_drop_born, G->time));
	}
}

// vr_arena_test.qc:1612
void VR_AT_GunScan ()
{
	QCPP_FN (VR_AT_GunScan);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	int t0;
	int e = bi::find (G->world, fld::classname, QS ("thrown_weapon")).ofs ();
	while (frame.turn () && e)
	{
		if (QCPP_SEQ (E (e)->model, QS ("")))
		{
		}
		else
		{
			G->vr_at6_gunscans = G->vr_at6_gunscans + 1.0f;
			if (E (e)->vr_drop_fade != 0.0f)
			{
				if (G->time > ((E (e)->vr_drop_fade + qk::VR_DROPCAP_FADE) + 0.5f))
				{
					qc::VR_AT_GunBad (Ent (e), QS ("its fade stalled"));
				}
			}
			else
			{
				if ((E (e)->carry_player == G->world) && (E (e)->fg_state == 0.0f) &&
				    ((E (e)->solid == qk::SOLID_NOT) || (E (e)->handtouch != game::Fn (fnum::wpnthrow_handtouch))))
				{
					qc::VR_AT_GunBad (Ent (e), QS ("not to be taken (no hand touch or force grab), not fading"));
				}
				t0 = QI (E (e)->vr_rigid);
				t1 = (QF (t0) != 0.0f) && (E (e)->carry_player == G->world);
				t0 = QI (QF (t0) && t1);
				if (t0)
				{
					t1 = !qc::VR_AxeStick_IsStuck (Ent (e));
				}
				t0 = QI (QF (t0) && t1);
				if (t0)
				{
					t1 = !bi::physicsdamp (Ent (e), glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f, 1.0f, 0.0f, glm::vec3 (0.0f, 0.0f, 0.0f));
				}
				if (QF (t0) && t1)
				{
					if (E (e)->vr_at_gunbad == 0.0f)
					{
						Ent (e).set (&qfields::vr_at_gunbad, 2.0f);
					}
					else if (E (e)->vr_at_gunbad >= 2.0f)
					{
						t1 = QF (QCPP_ADDRESS (e, fld::vr_at_gunbad, 755594));
						QCPP_STOREP (QI (t1), QI (E (e)->vr_at_gunbad + 1.0f));
					}
					if (E (e)->vr_at_gunbad >= 4.0f)
					{
						qc::VR_AT_GunBad (Ent (e), QS ("no rigid body"));
					}
				}
				else if (E (e)->vr_at_gunbad >= 2.0f)
				{
					Ent (e).set (&qfields::vr_at_gunbad, 0.0f);
				}
			}
		}
		e = bi::find (Ent (e), fld::classname, QS ("thrown_weapon")).ofs ();
	}
	e = bi::find (G->world, fld::classname, QS ("vr_ag_weapon")).ofs ();
	while (frame.turn () && e)
	{
		G->vr_at6_gunscans = G->vr_at6_gunscans + 1.0f;
		int g_ = E (e)->owner.ofs ();
		t0 = QI (QCPP_SNE (E (e)->model, QS ("")));
		if (t0)
		{
			t1 = (g_ == G->world.ofs ()) || ((E (g_)->vr_ag_prop.ofs () != e) && (E (g_)->vr_ag_prop2.ofs () != e));
		}
		if (QF (t0) && t1)
		{
			qc::VR_AT_GunBad (Ent (e), QS ("a foe's held weapon its holder no longer holds"));
		}
		e = bi::find (Ent (e), fld::classname, QS ("vr_ag_weapon")).ofs ();
	}
}

// vr_arena_test.qc:1660
float VR_AT6_KillOne (float xWave)
{
	QCPP_FN (VR_AT6_KillOne);
	int p = qc::VR_PlayerAlive ().ofs ();
	if (p == G->world.ofs ())
	{
		return 0.0f;
	}
	int e = bi::findflags (G->world, fld::ar_slot, xWave).ofs ();
	while (frame.turn () && e)
	{
		int next = bi::findflags (Ent (e), fld::ar_slot, xWave).ofs ();
		if ((E (e)->health > 0.0f) && E (e)->takedamage && (E (e)->ar_slot == xWave) && (G->time >= E (e)->vr_at6_spare))
		{
			G->vr_at6_blows = G->vr_at6_blows + 1.0f;
			float mode = qc::VR_ARENA_Mod (G->vr_at6_blows, 3.0f);
			if ((mode == 2.0f) && E (e)->vr_ag_prop.bits () && !E (e)->vr_at6_spare)
			{
				bi::makevectors (E (e)->angles);
				qc::VR_AG_Disarm (Ent (e), (G->v_right * qc::crandom ()) - G->v_forward, 150.0f, QS ("the soak's blow"));
				Ent (e).set (&qfields::vr_at6_spare, G->time + qk::AR_T6_SPARE);
				return 1.0f;
			}
			qc::T_Damage (Ent (e), Ent (p), Ent (p), E (e)->health + (mode == 0.0f ? 100.0f : 1.0f));
			return 1.0f;
		}
		e = next;
	}
	return 0.0f;
}

// vr_arena_test.qc:1687
void VR_AT6_Begin ()
{
	QCPP_FN (VR_AT6_Begin);
	G->vr_at6_gunbad = 0.0f;
	G->vr_at6_blows = 0.0f;
	G->vr_at6_gunscans = 0.0f;
	F (OFS_PARM0) = G->cvarh_vr_arena_wave_rest;
	QCPP_BUILTIN (755722, 1, 241); // cvar_hget
	G->vr_at6_delay = F (OFS_RETURN);
	bi::cvar_set (QS ("vr_arena_wave_rest"), QS ("1"));
	// (the soak: no countdown either; VR_AT_End puts it back)
	bi::cvar_set (QS ("vr_arena_countdown"), QS ("0"));
	// (the default's bigger waves: the soak is bounded with them)
	bi::cvar_set (QS ("vr_arena_wave_size"), QS ("1.75"));
	G->vr_at6_wave = G->ar_wave;
	G->vr_at6_e0 = 0.0f;
	G->vr_at6_lo0 = 100000.0f;
	G->vr_at6_lo1 = 100000.0f;
	G->vr_at6_peak = 0.0f;
	G->vr_at6_long = 0.0f;
	G->vr_at_until = G->time + 400.0f;
	bi::sprintf (QS ("arena: test 6 soak to wave %g\n"), qk::AR_T6_WAVES);
	bi::dprint (Str (QI (F (OFS_RETURN))));
}

// vr_arena_test.qc:1706
void VR_AT6_Finish ()
{
	QCPP_FN (VR_AT6_Finish);
	int w;
	float e1 = qc::VR_AT6_Edicts ();
	float d1 = qc::VR_AT6_Drops ();
	float waves = G->ar_wave - G->vr_at6_w0;
	// float span = (AR_T6_WAVES - AR_T6_FROM) - (AR_T6_SPAN - 1);
	float span = 13.0f;
	float grow = G->vr_at6_lo1 - G->vr_at6_lo0;
	bi::dprint (bi::sprintf (QS ("arena: t6 waves %g edicts %g -> %g (peak %g) drops %g -> %g\n"),
	                         waves,
	                         G->vr_at6_e0,
	                         e1,
	                         G->vr_at6_peak,
	                         G->vr_at6_d0,
	                         d1));
	bi::dprint (bi::sprintf (QS ("arena: t6 floor %g -> %g over %g waves\n"), G->vr_at6_lo0, G->vr_at6_lo1, span));
	float t0 = qc::VR_AT6_Bodies ();
	float t1 = qc::VR_AT6_CountClass (QS ("thrown_weapon"));
	float t90 = qc::VR_AT6_Stuck ();
	bi::dprint (
	    bi::sprintf (QS ("arena: t6 bodies %g guns %g (stuck %g) longest wave %g s\n"), t0, t1, t90, G->vr_at6_long));
	t0 = qc::VR_AT6_Passing (0.0f);
	bi::dprint (
	    bi::sprintf (QS ("arena: t6 left out of the floor at the end: %g passing, %g the player's own guns and stuck blades\n"),
	                 t0,
	                 qc::VR_AT6_Passing (1.0f)));
	qc::VR_AT_Check (float (G->ar_wave >= qk::AR_T6_WAVES), QS ("the soak reached its last wave"));
	qc::VR_AT_Check (float (G->vr_at6_long < qk::AR_STALL), QS ("no wave stalled"));
	// VR_AT_Check(grow <= AR_T6_LEAK * span, "the map grows no faster than a wave clear's drops");
	qc::VR_AT_Check (float (grow <= span), QS ("the map grows no faster than a wave clear's drops"));
	t0 = qc::VR_AT_LyingBodies ();
	qc::VR_AT_Check (float (t0 <= qbi::cvar_hget (G->cvarh_vr_arena_corpse_max)),
	                 QS ("no more bodies lie than vr_arena_corpse_max"));
	t0 = qc::VR_AT_FoeGuns ();
	qc::VR_AT_Check (float (t0 <= qbi::cvar_hget (G->cvarh_vr_arena_gun_max)),
	                 QS ("no more of the foes' guns lie than vr_arena_gun_max"));
	// arenafix (2026-12-04): the check was "d1 <= 5 * (vr_arena_item_waves + 1)", a count from before the budget
	// director: its clears drop up to ~14 supplies (2 medkits, armour, up to 9 shards, ammo, a power-up), so 15 lying
	// was crossed on vrtesthall (18: clears 30 and 31 only, the expiry right) on 2026-12-02's next as on today's. What it
	// stands for, checked directly: no supply older than vr_arena_item_waves clears still lies there (fading is going).
	float oldest = 100000.0f;
	{
		// what lies at the end, by the clear that dropped it ("w<wave>:<n>", fading ones apart)
		int byWave[64] = {};
		int fading = 0;
		for (int d = bi::nextent (G->world).ofs (); d; d = bi::nextent (Ent (d)).ofs ())
		{
			if (E (d)->ar_drop <= 0.0f || !QCPP_SNE (E (d)->model, QS ("")))
				continue;
			if (E (d)->ar_expiring > 0.0f)
				fading++;
			else
			{
				byWave[int (E (d)->ar_drop_wave) & 63]++;
				oldest = za::fmin (oldest, E (d)->ar_drop_wave);
			}
		}
		int at = q_snprintf (vr_at6_drops_msg, sizeof vr_at6_drops_msg, "arena: t6 drops lying at wave %g:", G->ar_wave);
		for (int w = 0; w < 64 && at > 0 && at < int (sizeof vr_at6_drops_msg) - 16; w++)
			if (byWave[w])
				at += q_snprintf (vr_at6_drops_msg + at, sizeof vr_at6_drops_msg - at, " w%d:%d", w, byWave[w]);
		q_snprintf (vr_at6_drops_msg + at, sizeof vr_at6_drops_msg - at, " (fading %d)\n", fading);
		bi::dprint (Str (PR_SetEngineString (vr_at6_drops_msg)));
	}
	// (was: VR_AT_Check(d1 <= AR_T6_DROPS * (cvar_hget(cvarh_vr_arena_item_waves) + 1), "a wave clear's drops go vr_arena_item_waves clears on");)
	// The last clear was wave ar_wave - 1 (or ar_wave, between its clear and the next wave): its expiry fades the
	// clears up to (that wave - item_waves), so what lies is from ar_wave - item_waves on.
	t0 = qbi::cvar_hget (G->cvarh_vr_arena_item_waves);
	qc::VR_AT_Check (float (t0 <= 0.0f || oldest >= G->ar_wave - t0),
	                 QS ("a wave clear's drops go vr_arena_item_waves clears on"));
	bi::dprint (bi::sprintf (QS ("arena: t6 gun scan: %g weapons scanned, %g broken, %g fades mended\n"),
	                         G->vr_at6_gunscans,
	                         G->vr_at6_gunbad,
	                         G->vr_dropcap_mended));
	int pl = qc::VR_PlayerAlive ().ofs ();
	// entity w = CreateThrownWeapon(pl, WID_SHOTGUN, 0, world, pl.origin + '64 0 16', '0 0 0', '0 0 0', '0 0 0', FALSE, FALSE, 0);
	F (54559) = 0.0f;
	F (54562) = 0.0f;
	F (54605) = 0.0f;
	w = QCALLI (qc::CreateThrownWeapon,
	            pl,
	            4.0f,
	            0.0f,
	            G->world,
	            E (pl)->origin + glm::vec3 (64.0f, 0.0f, 16.0f),
	            glm::vec3 (0.0f, 0.0f, 0.0f),
	            glm::vec3 (0.0f, 0.0f, 0.0f),
	            glm::vec3 (0.0f, 0.0f, 0.0f));
	qc::VR_EnemyWeapons_Fade (Ent (w));
	Ent (w).set (&qfields::think, game::Fn (fnum::SUB_Null));
	qc::VR_EnemyWeapons_MendFades ();
	float on = E (w)->think == game::Fn (fnum::VR_EnemyWeapons_FadeThink);
	Ent (w).set (&qfields::think, game::Fn (fnum::SUB_Null));
	Ent (w).set (&qfields::vr_drop_fade, G->time - 5.0f);
	qc::VR_EnemyWeapons_MendFades ();
	qc::VR_AT_Check (float (on && !qc::VR_AT_Live (Ent (w))),
	                 QS ("a stopped gun fade is taken up again, a long overdue one removed"));
	qc::VR_AT_Check (float ((G->vr_at6_gunscans > 0.0f) && (G->vr_at6_gunbad == 0.0f)),
	                 QS ("no broken guns (no body, not to be taken, a stalled fade, an orphaned held one)"));
	bi::cvar_set (QS ("vr_arena_wave_rest"), Str (QI (bi::ftos (G->vr_at6_delay).bits ())));
	qc::VR_AT_End ();
}

// vr_arena_test.qc:1747
void VR_AT6_Frame ()
{
	QCPP_FN (VR_AT6_Frame);
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check (0.0f, QS ("test 6 needs the arena (vrarena, or vr_arena 1)"));
		qc::VR_AT6_Finish ();
		return;
	}
	// (a new wave: count what the last one left)
	if (G->ar_wave != G->vr_at6_wave)
	{
		G->vr_at6_wave = G->ar_wave;
		G->vr_at_until = G->time + 400.0f;
		float n = qc::VR_AT6_Edicts ();
		if (n > G->vr_at6_peak)
		{
			G->vr_at6_peak = n;
		}
		if (G->ar_wave == qk::AR_T6_FROM)
		{
			G->vr_at6_e0 = n;
			G->vr_at6_d0 = qc::VR_AT6_Drops ();
			G->vr_at6_w0 = G->ar_wave;
		}
		float passing = qc::VR_AT6_Passing (0.0f);
		float kept = qc::VR_AT6_Passing (1.0f);
		float net = ((n - qc::VR_AT6_Drops ()) - passing) - kept;
		// if((ar_wave >= AR_T6_FROM && ar_wave < AR_T6_FROM + AR_T6_SPAN) || ar_wave > AR_T6_WAVES - AR_T6_SPAN)
		if (((G->ar_wave >= qk::AR_T6_FROM) && (G->ar_wave < 20.0f)) || (G->ar_wave > 28.0f))
		{
			bi::dprint (
			    bi::sprintf (QS ("arena: t6 wave %g: %g staying (left out: %g passing, %g the player's and stuck)\n"),
			                 G->ar_wave,
			                 net,
			                 passing,
			                 kept));
		}
		// if(ar_wave >= AR_T6_FROM && ar_wave < AR_T6_FROM + AR_T6_SPAN && net < vr_at6_lo0) { vr_at6_lo0 = net; }
		if ((G->ar_wave >= qk::AR_T6_FROM) && (G->ar_wave < 20.0f) && (net < G->vr_at6_lo0))
		{
			G->vr_at6_lo0 = net;
		}
		// if(ar_wave > AR_T6_WAVES - AR_T6_SPAN && net < vr_at6_lo1) { vr_at6_lo1 = net; }
		if ((G->ar_wave > 28.0f) && (net < G->vr_at6_lo1))
		{
			G->vr_at6_lo1 = net;
		}
		if (qc::VR_ARENA_Mod (G->ar_wave, 4.0f) == 0.0f)
		{
			float t0 = qc::VR_AT6_Drops ();
			float t1 = qc::VR_AT6_Bodies ();
			float t2 = qc::VR_AT6_CountClass (QS ("thrown_weapon"));
			float t90 = qc::VR_AT6_Stuck ();
			bi::dprint (bi::sprintf (QS ("arena: t6 wave %g edicts %g drops %g bodies %g guns %g (stuck %g) score %g\n"),
			                         G->ar_wave,
			                         n,
			                         t0,
			                         t1,
			                         t2,
			                         t90,
			                         G->ar_score));
			// (Box3D's memory as the soak goes: its contact manifolds' pools, MP_PLAN B21)
			bi::localcmd (QS ("vr_physics_mem\n"));
		}
		if (G->ar_wave >= qk::AR_T6_WAVES)
		{
			qc::VR_AT6_Finish ();
			return;
		}
	}
	if (G->ar_wave >= 1.0f && (G->time - G->ar_wave_at) > G->vr_at6_long)
	{
		G->vr_at6_long = G->time - G->ar_wave_at;
	}
	qc::VR_AT_GunScan ();
	qc::VR_AT6_KillOne (G->ar_wave);
}

// vr_arena_test.qc:1796
Ent VR_AT7_Body ()
{
	QCPP_FN (VR_AT7_Body);
	int b = bi::spawn ().ofs ();
	Ent (b).set (&qfields::classname, QS ("vr_at7_body"));
	Ent (b).set (&qfields::health, -10.0f);
	Ent (b).set (&qfields::ar_slot, -1.0f);
	qc::VR_ARENA_BodyDown (Ent (b));
	return Ent (b);
}

// vr_arena_test.qc:1806
Ent VR_AT7_Drop (float xWave, Str xModel)
{
	QCPP_FN (VR_AT7_Drop);
	int d = bi::spawn ().ofs ();
	Ent (d).set (&qfields::classname, QS ("vr_at7_drop"));
	Ent (d).set (&qfields::ar_drop, 1.0f);
	Ent (d).set (&qfields::ar_drop_wave, xWave);
	Ent (d).set (&qfields::model, xModel);
	return Ent (d);
}

// vr_arena_test.qc:1816
Ent VR_AT7_Gun (Ent xBy)
{
	QCPP_FN (VR_AT7_Gun);
	// entity g = CreateThrownWeapon(xBy, WID_SHOTGUN, 0, WeaponInst_New(WeaponIdToBaseClipSize(WID_SHOTGUN)),
	int t90 = qc::WeaponInst_New (qc::WeaponIdToBaseClipSize (4.0f)).ofs ();
	F (54559) = 0.0f;
	F (54562) = 0.0f;
	F (54605) = 0.0f;
	int g_ = QCALLI (qc::CreateThrownWeapon,
	                 xBy,
	                 4.0f,
	                 0.0f,
	                 QF (t90),
	                 E (xBy)->origin + glm::vec3 (0.0f, 0.0f, 24.0f),
	                 glm::vec3 (0.0f, 0.0f, 0.0f),
	                 glm::vec3 (0.0f, 0.0f, 0.0f),
	                 glm::vec3 (0.0f, 0.0f, 0.0f));
	return Ent (g_);
}

// vr_arena_test.qc:1824
void VR_AT7_PutAway (Ent g_)
{
	QCPP_FN (VR_AT7_PutAway);
	if (g_ != G->world && !E (g_)->vr_drop_fade)
	{
		qc::VR_Carry_Forget (g_);
		bi::remove (g_);
	}
}

// vr_arena_test.qc:1830
void VR_AT7_Guns (Ent p)
{
	QCPP_FN (VR_AT7_Guns);
	float g0 = qc::VR_AT_FoeGuns ();
	float taken0 = E (G->ar_mgr)->ark_taken;
	G->ar_mgr.set (&qfields::ark_taken, 0.0f);
	bi::cvar_set (QS ("vr_arena_gun_max"), Str (QI (bi::ftos (g0 + 2.0f).bits ())));
	int m = bi::spawn ().ofs ();
	Ent (m).set (&qfields::classname, QS ("vr_at7_foe"));
	Ent (m).set (&qfields::flags, qk::FL_MONSTER);
	bi::setorigin (Ent (m), E (p)->origin);
	int g1 = qc::VR_AT7_Gun (Ent (m)).ofs ();
	int g2 = qc::VR_AT7_Gun (Ent (m)).ofs ();
	qc::VR_AT_Check (float ((g1 != G->world.ofs ()) && (g2 != G->world.ofs ())), QS ("guns: a foe's drop made"));
	if ((g1 == G->world.ofs ()) || (g2 == G->world.ofs ()))
	{
		bi::remove (Ent (m));
		G->ar_mgr.set (&qfields::ark_taken, taken0);
		return;
	}
	qc::VR_AT_Check (qc::VR_EnemyWeapons_CountedIn (Ent (g1), 1.0f), QS ("guns: a foe's drop is counted"));
	// (pulled by a force grab: spared)
	Ent (g1).set (&qfields::fg_state, 1.0f);
	int g3 = qc::VR_AT7_Gun (Ent (m)).ofs ();
	qc::VR_AT_Check (float (qc::VR_AT_FoeGuns () == (g0 + 2.0f)), QS ("guns: past vr_arena_gun_max the oldest fades"));
	qc::VR_AT_Check (float (!E (g1)->vr_drop_fade && E (g2)->vr_drop_fade),
	                 QS ("guns: one pulled is spared, the next oldest fades"));
	int gp = qc::VR_AT7_Gun (p).ofs ();
	qc::VR_AT_Check (float (!qc::VR_EnemyWeapons_CountedIn (Ent (gp), 1.0f)),
	                 QS ("guns: one the player dropped is never counted"));
	qc::VR_AT_Check (float ((qc::VR_AT_FoeGuns () == (g0 + 2.0f)) && !E (g3)->vr_drop_fade),
	                 QS ("guns: and takes nothing's place"));
	G->ar_mgr.set (&qfields::ark_taken, qk::ARK_SPOIL);
	int g4 = qc::VR_AT7_Gun (Ent (m)).ofs ();
	int g5 = qc::VR_AT7_Gun (Ent (m)).ofs ();
	qc::VR_AT_Check (float ((qc::VR_AT_FoeGuns () == (g0 + 4.0f)) && !E (g3)->vr_drop_fade),
	                 QS ("guns: Spoils keeps twice vr_arena_gun_max"));
	G->ar_mgr.set (&qfields::ark_taken, 0.0f);
	int g6 = qc::VR_AT7_Gun (Ent (m)).ofs ();
	qc::VR_AT_Check (float ((qc::VR_AT_FoeGuns () == (g0 + 2.0f)) && !E (g1)->vr_drop_fade),
	                 QS ("guns: Spoils gone, the cap is vr_arena_gun_max again"));
	Ent (g1).set (&qfields::fg_state, 0.0f);
	qc::VR_AT7_PutAway (Ent (g1));
	qc::VR_AT7_PutAway (Ent (g2));
	qc::VR_AT7_PutAway (Ent (g3));
	qc::VR_AT7_PutAway (Ent (g4));
	qc::VR_AT7_PutAway (Ent (g5));
	qc::VR_AT7_PutAway (Ent (g6));
	qc::VR_AT7_PutAway (Ent (gp));
	bi::remove (Ent (m));
	G->ar_mgr.set (&qfields::ark_taken, taken0);
}

// vr_arena_test.qc:1871
void VR_AT7_Begin ()
{
	QCPP_FN (VR_AT7_Begin);
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check (0.0f, QS ("test 7 needs the arena (vrarena, or vr_arena 1)"));
		qc::VR_AT_End ();
		return;
	}
	int p = qc::VR_PlayerAlive ().ofs ();
	if (p == G->world.ofs ())
	{
		qc::VR_AT_Check (0.0f, QS ("test 7 needs a player"));
		qc::VR_AT_End ();
		return;
	}
	qc::VR_AT7_Guns (Ent (p));
	float n0 = qc::VR_AT_LyingBodies ();
	bi::cvar_set (QS ("vr_arena_corpse_fade"), QS ("2"));
	bi::cvar_set (QS ("vr_arena_corpse_max"), Str (QI (bi::ftos (n0 + 3.0f).bits ())));
	G->vr_at7_held0 = E (p)->mainhand_held;
	G->vr_at7_b0 = qc::VR_AT7_Body ();
	// (a hand on it)
	qc::VR_Hand_Take (Ent (p), qk::cVR_MainHand, G->vr_at7_b0);
	G->vr_at7_b1 = qc::VR_AT7_Body ();
	G->vr_at7_b2 = qc::VR_AT7_Body ();
	G->vr_at7_b3 = qc::VR_AT7_Body ();
	qc::VR_AT_Check (float (qc::VR_AT_LyingBodies () == (n0 + 3.0f)),
	                 QS ("bodies: past vr_arena_corpse_max the oldest fades"));
	qc::VR_AT_Check (float (qc::VR_ARENA_BodyLies (G->vr_at7_b0) && !qc::VR_ARENA_BodyLies (G->vr_at7_b1)),
	                 QS ("bodies: one held is kept, the next oldest fades"));
	qc::VR_AT_Check (float ((E (G->vr_at7_b2)->ar_expire >= ((G->time + 1.5f) - 0.00999999978f)) &&
	                        (E (G->vr_at7_b2)->ar_expire <= ((G->time + 2.5f) + 0.00999999978f))),
	                 QS ("bodies: one's time is vr_arena_corpse_fade give or take a quarter"));
	bi::cvar_set (QS ("vr_arena_corpse_max"), QS ("0"));
	G->vr_at7_b4 = qc::VR_AT7_Body ();
	// (still dying)
	G->vr_at7_b4.set (&qfields::vr_corpse, 1.0f);
	G->vr_at7_b5 = qc::VR_AT7_Body ();
	// (pulled by a force grab)
	G->vr_at7_b5.set (&qfields::fg_state, 1.0f);
	bi::cvar_set (QS ("vr_arena_item_waves"), QS ("2"));
	G->vr_at7_d1 = qc::VR_AT7_Drop (1.0f, QS ("progs/w_medkit.mdl"));
	G->vr_at7_d2 = qc::VR_AT7_Drop (2.0f, QS ("progs/w_medkit.mdl"));
	int d3 = qc::VR_AT7_Drop (2.0f, QS ("")).ofs ();
	G->vr_at7_d4 = qc::VR_AT7_Drop (1.0f, QS ("progs/w_medkit.mdl"));
	G->vr_at7_d4.set (&qfields::fg_state, 1.0f);
	qc::VR_ARENA_DropsExpire (3.0f);
	qc::VR_AT_Check (float (!qc::VR_AT_Live (Ent (d3))), QS ("drops: one picked up goes at the next clear"));
	qc::VR_AT_Check (float (E (G->vr_at7_d1)->ar_expiring && !E (G->vr_at7_d2)->ar_expiring),
	                 QS ("drops: two clears old they fade, one clear old not"));
	G->vr_at_step = 1.0f;
	G->vr_at_until = G->time + 20.0f;
	bi::dprint (QS ("arena: test 7 cleanup\n"));
}

// vr_arena_test.qc:1914
void VR_AT7_Frame ()
{
	QCPP_FN (VR_AT7_Frame);
	float t0;
	int p = qc::VR_PlayerAlive ().ofs ();
	if (G->vr_at_step == 1.0f)
	{
		// (held: taken again every beat, as a held ragdoll's limb is)
		if (p)
		{
			qc::VR_Hand_Take (Ent (p), qk::cVR_MainHand, G->vr_at7_b0);
		}
		qc::VR_ARENA_Leftovers ();
		t0 = qc::VR_AT_Live (G->vr_at7_b1);
		if (!(t0 != 0.0f))
		{
			F (OFS_RETURN) = qc::VR_AT_Live (G->vr_at7_b2);
		}
		if (((t0 || F (OFS_RETURN)) || qc::VR_AT_Live (G->vr_at7_b3)) || qc::VR_AT_Live (G->vr_at7_d1))
		{
			return;
		}
		qc::VR_AT_Check (float (qc::VR_AT_Live (G->vr_at7_b0) && (E (G->vr_at7_b0)->alpha == 0.0f)),
		                 QS ("bodies: held, it outlives its time, seen whole"));
		qc::VR_AT_Check (qc::VR_AT_Live (G->vr_at7_b5), QS ("bodies: pulled by a force grab, it outlives its time"));
		qc::VR_AT_Check (qc::VR_AT_Live (G->vr_at7_b4), QS ("bodies: still dying, it outlives its time"));
		qc::VR_AT_Check (qc::VR_AT_Live (G->vr_at7_d4), QS ("drops: pulled by a force grab, it outlives its time"));
		qc::VR_AT_Check (qc::VR_AT_Live (G->vr_at7_d2), QS ("drops: one clear old, it lies on"));
		if (p)
		{
			qc::VR_Hand_Take (Ent (p), qk::cVR_MainHand, G->vr_at7_held0);
		}
		G->vr_at7_b5.set (&qfields::fg_state, 0.0f);
		G->vr_at7_d4.set (&qfields::fg_state, 0.0f);
		G->vr_at7_b4.set (&qfields::vr_corpse, 2.0f);
		G->vr_at7_let = G->time;
		G->vr_at_step = 2.0f;
		return;
	}
	t0 = qc::VR_AT_Live (G->vr_at7_b0);
	if (!(t0 != 0.0f))
	{
		F (OFS_RETURN) = qc::VR_AT_Live (G->vr_at7_b5);
	}
	if (((t0 || F (OFS_RETURN)) || qc::VR_AT_Live (G->vr_at7_b4)) || qc::VR_AT_Live (G->vr_at7_d4))
	{
		return;
	}
	// VR_AT_Check(time - vr_at7_let <= AR_HELD_GRACE + 0.1, "let go of, they fade out and go");
	qc::VR_AT_Check (float ((G->time - G->vr_at7_let) <= 3.0999999f), QS ("let go of, they fade out and go"));
	bi::remove (G->vr_at7_d2);
	qc::VR_AT_End ();
}

// vr_arena_test.qc:1951
float VR_AT8_Bodies ()
{
	QCPP_FN (VR_AT8_Bodies);
	float n = 0.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		if (QCPP_SEQ (bi::substring (E (e)->classname, 0.0f, 8.0f).id (), QS ("monster_")) && E (e)->health <= 0.0f)
		{
			n = n + 1.0f;
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	return n;
}

// vr_arena_test.qc:1963
void VR_AT8_Begin ()
{
	QCPP_FN (VR_AT8_Begin);
	if (G->ar_mgr)
	{
		qc::VR_AT_Check (0.0f, QS ("test 8 needs a map with no arena (e1m1)"));
		qc::VR_AT_End ();
		return;
	}
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	if (p == G->world.ofs ())
	{
		qc::VR_AT_Check (0.0f, QS ("test 8 needs a player"));
		qc::VR_AT_End ();
		return;
	}
	qc::VR_AT_Check (VR_ArenaNoSave () == 0 ? 1.0f : 0.0f, Str::engine ("the same map saves with no arena"));
	float n = 0.0f;
	int e = bi::findflags (G->world, fld::flags, qk::FL_MONSTER).ofs ();
	while (frame.turn () && e)
	{
		int next = bi::findflags (Ent (e), fld::flags, qk::FL_MONSTER).ofs ();
		if ((E (e)->health > 0.0f) && E (e)->takedamage)
		{
			qc::T_Damage (Ent (e), Ent (p), Ent (p), E (e)->health + 1.0f);
			n = n + 1.0f;
		}
		e = next;
	}
	qc::VR_AT_Check (float (n > 0.0f), QS ("the map's monsters felled"));
	G->vr_at8_n0 = -1.0f;
	G->vr_at8_t0 = G->time;
	G->vr_at_until = (G->time + qk::AR_T8_WAIT) + 10.0f;
	bi::dprint (bi::sprintf (QS ("arena: test 8 felled %g monsters\n"), n));
}

// vr_arena_test.qc:1983
void VR_AT8_Frame ()
{
	QCPP_FN (VR_AT8_Frame);
	// (a frame on: their deaths through)
	if (G->vr_at8_n0 < 0.0f)
	{
		G->vr_at8_n0 = qc::VR_AT8_Bodies ();
		return;
	}
	if (G->time < (G->vr_at8_t0 + qk::AR_T8_WAIT))
	{
		return;
	}
	float n1 = qc::VR_AT8_Bodies ();
	float marked = 0.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		if (E (e)->ar_expiring || E (e)->ar_fell || E (e)->ar_expire)
		{
			marked = marked + 1.0f;
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	bi::dprint (bi::sprintf (QS ("arena: t8 bodies %g -> %g after %g s, marked by the arena's cleanup %g\n"),
	                         G->vr_at8_n0,
	                         n1,
	                         G->time - G->vr_at8_t0,
	                         marked));
	qc::VR_AT_Check (float (G->vr_at8_n0 > 0.0f), QS ("the felled monsters left bodies"));
	qc::VR_AT_Check (float (marked == 0.0f), QS ("off the arena the cleanup marks nothing"));
	qc::VR_AT_End ();
}

// vr_arena_test.qc:2024
float VR_AT9_Wave (float i)
{
	const FnFrame frame (fnum::VR_AT9_Wave);
	if (i == 0.0f)
	{
		return 1.0f;
	}
	if (i == 1.0f)
	{
		return 5.0f;
	}
	if (i == 2.0f)
	{
		return 10.0f;
	}
	return 20.0f;
}

// vr_arena_test.qc:2033
void VR_AT9_Next ()
{
	QCPP_FN (VR_AT9_Next);
	G->vr_at9_target = qc::VR_AT9_Wave (G->vr_at9_n);
	qc::VR_ARENA_FastForward (G->vr_at9_target);
	G->vr_at9_peak = 0.0f;
	G->vr_at9_kill = G->time + qk::AR_T9_KILL;
	G->vr_at_until = G->time + 200.0f;
}

// vr_arena_test.qc:2042
void VR_AT9_Begin ()
{
	QCPP_FN (VR_AT9_Begin);
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check (0.0f, QS ("test 9 needs the arena (vrarena, or vr_arena 1)"));
		qc::VR_AT_End ();
		return;
	}
	float i = 0.0f;
	while (frame.turn () && (i < qk::AR_T9_WAVES))
	{
		float w = qc::VR_AT9_Wave (i);
		bi::cvar_set (QS ("vr_arena_wave_size"), QS ("1"));
		qc::VR_ARENA_Plan (w);
		float n1 = G->ar_plan_n;
		bi::cvar_set (QS ("vr_arena_wave_size"), QS ("1.75"));
		qc::VR_ARENA_Plan (w);
		F (OFS_RETURN) = qc::VR_ARENA_Pool (w);
		bi::dprint (
		    bi::sprintf (QS ("arena: t9 table wave %g total %g (size 1: %g) pool %g\n"), w, G->ar_plan_n, n1, F (OFS_RETURN)));
		float t0 = G->ar_plan_n > n1;
		bi::sprintf (QS ("wave %g is bigger at wave size 1.75 than at 1"), w);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		i = i + 1.0f;
	}
	qc::VR_AT_Check (float ((qc::VR_ARENA_Pool (1.0f) == 6.0f) && (qc::VR_ARENA_Pool (5.0f) == 7.0f) &&
	                        (qc::VR_ARENA_Pool (9.0f) == 8.0f) && (qc::VR_ARENA_Pool (20.0f) == 8.0f)),
	                 QS ("the pool grows 6, 7, 8 and stops at the field's cap"));
	bi::cvar_set (QS ("vr_arena_alive_grow"), QS ("0"));
	qc::VR_AT_Check (float (qc::VR_ARENA_Pool (20.0f) == 6.0f), QS ("vr_arena_alive_grow 0: the pool never grows"));
	bi::cvar_set (QS ("vr_arena_alive_grow"), QS ("4"));
	qc::VR_AT_SetSkill (0.0f);
	qc::VR_AT_Check (float (qc::VR_ARENA_Pool (1.0f) == 4.0f),
	                 QS ("the pool at Easy is the difficulty's share of it (6 is 4)"));
	qc::VR_AT_SetSkill (3.0f);
	qc::VR_AT_Check (float (qc::VR_ARENA_Pool (1.0f) == 9.0f),
	                 QS ("the pool at Nightmare is the difficulty's share of it (6 is 9)"));
	qc::VR_ARENA_Plan (40.0f);
	bi::dprint (bi::sprintf (QS ("arena: t9 wave 40 at Nightmare plans %g\n"), G->ar_plan_n));
	// VR_AT_Check(ar_plan_n < AR_PLAN_MAX, "a Nightmare wave 40 is planned whole, under the plan's cap");
	qc::VR_AT_Check (float (G->ar_plan_n < 40.0f), QS ("a Nightmare wave 40 is planned whole, under the plan's cap"));
	qc::VR_AT_SetSkill (1.0f);
	G->vr_at9_n = 0.0f;
	qc::VR_AT9_Next ();
	bi::dprint (QS ("arena: test 9 the wave flow\n"));
}

// vr_arena_test.qc:2080
void VR_AT9_Frame ()
{
	QCPP_FN (VR_AT9_Frame);
	// (its jump: the wave has not begun yet)
	if (G->ar_wave != G->vr_at9_target)
	{
		return;
	}
	float up = qc::VR_ARENA_CountAlive ();
	if (up > G->vr_at9_peak)
	{
		G->vr_at9_peak = up;
	}
	// (the wave is over: its clear ran, the next one waits for its rest)
	if (qc::VR_ARENA_Between () != 0.0f)
	{
		float w = G->ar_wave;
		F (OFS_PARM0) = qc::VR_ARENA_Opt_Gap ();
		F (OFS_PARM1) = qk::AR_TICK;
		QCPP_CALL (756644, 2, game::entry<qc::VR_ARENA_SkillTime>);
		float lo = F (OFS_RETURN);
		bi::dprint (bi::sprintf (QS ("arena: t9 wave %g total %g spawned %g felled %g pool %g peak %g gaps %g\n"),
		                         w,
		                         G->ar_plan_n,
		                         G->ar_plan_live,
		                         G->ar_wave_kills,
		                         G->ar_pool,
		                         G->ar_wave_peak,
		                         G->ar_gap_n));
		bi::dprint (bi::sprintf (QS ("arena: t9 wave %g gap range %g..%g s (allowed %g..%g), took %g s\n"),
		                         w,
		                         G->ar_gap_lo,
		                         G->ar_gap_hi,
		                         lo,
		                         2.0f * lo,
		                         G->time - G->ar_wave_at));
		float t0 = (G->ar_plan_left == 0.0f) && (G->ar_plan_live == G->ar_plan_n);
		bi::sprintf (QS ("wave %g put its whole plan in the field"), w);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = G->ar_wave_kills == G->ar_plan_n;
		bi::sprintf (QS ("wave %g ended with every one of its foes felled"), w);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = (G->ar_wave_peak <= G->ar_pool) && float (G->vr_at9_peak <= G->ar_pool);
		bi::sprintf (QS ("wave %g never had more up than its pool"), w);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = qbi::min_ (G->ar_pool, G->ar_plan_n) - 1.0f;
		t0 = G->ar_wave_peak >= t0;
		bi::sprintf (QS ("wave %g filled its pool (or nearly)"), w);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = (G->time - G->ar_wave_at) < qk::AR_STALL;
		bi::sprintf (QS ("wave %g ended, not stalled"), w);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		F (OFS_RETURN) = qc::VR_ARENA_Opt_Burst ();
		if (G->ar_plan_n > F (OFS_RETURN))
		{
			t0 = G->ar_gap_n >= 1.0f;
			bi::sprintf (QS ("wave %g trickled in after its burst"), w);
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		if (G->ar_gap_n > 0.0f)
		{
			// VR_AT_Check(ar_gap_lo >= lo - AR_T9_EPS && ar_gap_hi <= 2 * lo + AR_T9_EPS,
			t0 = G->ar_gap_lo >= (lo - 0.0500000007f) && G->ar_gap_hi <= ((2.0f * lo) + 0.0500000007f);
			bi::sprintf (QS ("wave %g's gaps are within vr_arena_spawn_gap's range"), w);
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		G->vr_at9_n = G->vr_at9_n + 1.0f;
		if (G->vr_at9_n >= qk::AR_T9_WAVES)
		{
			qc::VR_AT_End ();
			return;
		}
		qc::VR_AT9_Next ();
		return;
	}
	if ((G->time >= G->vr_at9_kill) && (up > 0.0f))
	{
		qc::VR_AT_KillOne (G->ar_wave);
		G->vr_at9_kill = G->time + qk::AR_T9_KILL;
	}
}

// vr_arena_test.qc:2132
float VR_AT10_Plates (float xMask)
{
	const FnFrame frame (fnum::VR_AT10_Plates);
	float n = 0.0f;
	float i = 0.0f;
	while (frame.turn () && (i < 10.0f))
	{
		if ((float)((int)xMask & (int)qc::VR_AgArmor_Bit (i)))
		{
			n = n + 1.0f;
		}
		i = i + 1.0f;
	}
	return n;
}

// vr_arena_test.qc:2141
void VR_AT10_Cell (float xWave, float xBoss, float xBossWave)
{
	QCPP_FN (VR_AT10_Cell);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	float t0;
	float c = qc::VR_ARENA_ArmourChance (xWave);
	float best = qc::VR_ARENA_ArmourBest (xWave);
	float pcs = qc::VR_ARENA_ArmourPieces (xWave);
	float want = c;
	float wtype = 0.0f;
	float wpcs = pcs;
	if (xBoss != 0.0f)
	{
		want = c > 0.0f ? 1.0f : 0.0f;
		wtype = qbi::min_ (3.0f, best + 1.0f);
		wpcs = qbi::min_ (10.0f, pcs + qk::AR_ARM_BOSS_PCS);
	}
	else if (xBossWave && (c > 0.0f))
	{
		want = qc::clamp (c + qk::AR_ARM_GUARD, 0.0f, qk::AR_ARM_CAP);
	}
	float n = 0.0f;
	float okType = 1.0f;
	float okMask = 1.0f;
	float seenBest = 0.0f;
	qc::VR_ARENA_ArmourSeed (xWave);
	float k = 0.0f;
	while (frame.turn () && (k < qk::AR_T10_N))
	{
		qc::VR_ARENA_ArmourRoll (xWave, xBoss, xBossWave);
		if (G->ar_arm_type <= 0.0f)
		{
			if (G->ar_arm_mask != 0.0f)
			{
				okMask = 0.0f;
			}
		}
		else
		{
			n = n + 1.0f;
			if (xBoss && (G->ar_arm_type != wtype))
			{
				okType = 0.0f;
			}
			t0 = !xBoss;
			if (QI (t0))
			{
				t1 = (G->ar_arm_type < 1.0f) || (G->ar_arm_type > best);
			}
			if (t0 && t1)
			{
				okType = 0.0f;
			}
			if (G->ar_arm_type == best)
			{
				seenBest = 1.0f;
			}
			t0 = (float)((int)G->ar_arm_mask & (int)3.0f) != 3.0f;
			if (!QI (t0))
			{
				t1 = qc::VR_AT10_Plates (G->ar_arm_mask) != wpcs;
			}
			if (t0 || t1)
			{
				okMask = 0.0f;
			}
		}
		k = k + 1.0f;
	}
	float share = n / qk::AR_T10_N;
	F (OFS_RETURN) = qc::VR_ARENA_SkillLevel ();
	int where = bi::sprintf (QS ("skill %g wave %g%s%s"),
	                         F (OFS_RETURN),
	                         xWave,
	                         xBoss != 0.0f ? QS (" boss").id () : QS ("").id (),
	                         xBossWave != 0.0f ? QS (" (boss wave)").id () : QS ("").id ())
	                .id ();
	bi::dprint (bi::sprintf (QS ("arena: t10 %s: chance %g got %g, best %g, plates %g\n"),
	                         where,
	                         want,
	                         share,
	                         xBoss != 0.0f ? wtype : best,
	                         wpcs));
	// VR_AT_Check(fabs(share - want) <= AR_T10_TOL, sprintf("%s: %g armoured, the table says %g", where, share, want));
	t0 = qbi::fabs (share - want) <= 0.0299999993f;
	bi::sprintf (QS ("%s: %g armoured, the table says %g"), where, share, want);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	bi::sprintf (QS ("%s: every type within the table's (best %g)"), where, best);
	qc::VR_AT_Check (okType, Str (QI (F (OFS_RETURN))));
	bi::sprintf (QS ("%s: every armour the cuirass, the helmet and %g plates in all"), where, wpcs);
	qc::VR_AT_Check (okMask, Str (QI (F (OFS_RETURN))));
	if ((n > 0.0f) && (!xBoss) && (best > 1.0f))
	{
		bi::sprintf (QS ("%s: the best type turns up"), where);
		qc::VR_AT_Check (seenBest, Str (QI (F (OFS_RETURN))));
	}
}

// vr_arena_test.qc:2185
void VR_AT10_Gates ()
{
	QCPP_FN (VR_AT10_Gates);
	qc::VR_AT_SetSkill (0.0f);
	qc::VR_AT_Check (float (qc::VR_ARENA_ArmourFrom () == 7.0f), QS ("Easy: armour from wave 7"));
	qc::VR_AT_Check (float ((qc::VR_ARENA_ArmourBest (14.0f) == 1.0f) && (qc::VR_ARENA_ArmourBest (15.0f) == 2.0f) &&
	                        (qc::VR_ARENA_ArmourBest (25.0f) == 3.0f)),
	                 QS ("Easy: yellow from 15, red from 25"));
	qc::VR_AT_SetSkill (1.0f);
	qc::VR_AT_Check (float (qc::VR_ARENA_ArmourFrom () == 4.0f), QS ("Normal: armour from wave 4"));
	qc::VR_AT_Check (float ((qc::VR_ARENA_ArmourChance (3.0f) == 0.0f) &&
	                        (qbi::fabs (qc::VR_ARENA_ArmourChance (4.0f) - 0.100000001f) < 0.00100000005f) &&
	                        (qbi::fabs (qc::VR_ARENA_ArmourChance (12.0f) - 0.340000004f) < 0.00100000005f) &&
	                        (qbi::fabs (qc::VR_ARENA_ArmourChance (20.0f) - 0.579999983f) < 0.00100000005f) &&
	                        (qc::VR_ARENA_ArmourChance (40.0f) == qk::AR_ARM_CAP)),
	                 QS ("Normal: 0 at 3, 10% at 4, 34% at 12, 58% at 20, the cap by 40"));
	// VR_AT_Check(VR_ARENA_ArmourBest(11) == 1 && VR_ARENA_ArmourBest(12) == 2 && VR_ARENA_ArmourBest(21) == 2 && VR_ARENA_ArmourBest(22) == 3, "Normal: yellow from 1
	qc::VR_AT_Check (float ((qc::VR_ARENA_ArmourBest (11.0f) == 1.0f) && (qc::VR_ARENA_ArmourBest (12.0f) == 2.0f) &&
	                        (qc::VR_ARENA_ArmourBest (21.0f) == 2.0f) && (qc::VR_ARENA_ArmourBest (22.0f) == 3.0f)),
	                 QS ("Normal: yellow from 12, red from 22"));
	qc::VR_AT_Check (float ((qc::VR_ARENA_ArmourPieces (4.0f) == 2.0f) && (qc::VR_ARENA_ArmourPieces (7.0f) == 3.0f) &&
	                        (qc::VR_ARENA_ArmourPieces (10.0f) == 4.0f) && (qc::VR_ARENA_ArmourPieces (28.0f) == 10.0f) &&
	                        (qc::VR_ARENA_ArmourPieces (40.0f) == 10.0f)),
	                 QS ("Normal: plates 2 at 4, 3 at 7, 4 at 10, all ten from 28"));
	qc::VR_AT_SetSkill (2.0f);
	qc::VR_AT_Check (float ((qc::VR_ARENA_ArmourFrom () == 2.0f) &&
	                        (qbi::fabs (qc::VR_ARENA_ArmourChance (2.0f) - 0.125f) < 0.00100000005f)),
	                 QS ("Hard: from wave 2 at 12.5%"));
	qc::VR_AT_Check (float ((qc::VR_ARENA_ArmourBest (10.0f) == 2.0f) && (qc::VR_ARENA_ArmourBest (20.0f) == 3.0f) &&
	                        (qc::VR_ARENA_ArmourBest (9.0f) == 1.0f)),
	                 QS ("Hard: yellow from 10, red from 20"));
	qc::VR_AT_SetSkill (3.0f);
	qc::VR_AT_Check (float ((qc::VR_ARENA_ArmourFrom () == 2.0f) &&
	                        (qbi::fabs (qc::VR_ARENA_ArmourChance (2.0f) - 0.150000006f) < 0.00100000005f)),
	                 QS ("Nightmare: from wave 2 at 15%"));
	qc::VR_AT_Check (float ((qc::VR_ARENA_ArmourBest (8.0f) == 2.0f) && (qc::VR_ARENA_ArmourBest (18.0f) == 3.0f) &&
	                        (qc::VR_ARENA_ArmourBest (7.0f) == 1.0f)),
	                 QS ("Nightmare: yellow from 8, red from 18"));
	qc::VR_AT_Check (float ((qc::VR_ARENA_ArmourPieces (4.0f) == 3.0f) && (qc::VR_ARENA_ArmourPieces (18.0f) == 10.0f)),
	                 QS ("Nightmare: 3 plates at 4, all ten at 18"));
}

// vr_arena_test.qc:2207
void VR_AT10_Tables (float xPart)
{
	QCPP_FN (VR_AT10_Tables);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	float i, bare;
	float sk = xPart - 1.0f;
	if (xPart == 0.0f)
	{
		qc::VR_AT10_Gates ();
		return;
	}
	if (xPart <= 4.0f)
	{
		qc::VR_AT_SetSkill (sk);
		float from = qc::VR_ARENA_ArmourFrom ();
		// (none before the first wave)
		qc::VR_AT10_Cell (from - 1.0f, 0.0f, 0.0f);
		qc::VR_AT10_Cell (from, 0.0f, 0.0f);
		qc::VR_AT10_Cell (12.0f, 0.0f, 0.0f);
		qc::VR_AT10_Cell (24.0f, 0.0f, 0.0f);
		qc::VR_AT10_Cell (36.0f, 0.0f, 0.0f);
		// (a boss before the first wave: bare)
		qc::VR_AT10_Cell (from - 1.0f, 1.0f, 1.0f);
		F (OFS_PARM0) = qbi::max_ (from, 5.0f);
		F (OFS_PARM1) = 1.0f;
		F (OFS_PARM2) = 1.0f;
		QCPP_CALL (757136, 3, game::entry<qc::VR_AT10_Cell>);
		qc::VR_AT10_Cell (24.0f, 1.0f, 1.0f);
		qc::VR_AT10_Cell (15.0f, 0.0f, 1.0f);
		bare = 1.0f;
		float onlyHum = 1.0f;
		float bossOk = 1.0f;
		float bosses = 0.0f;
		float w = 1.0f;
		while (frame.turn () && (w <= 30.0f))
		{
			qc::VR_ARENA_Plan (w);
			i = 0.0f;
			while (frame.turn () && (i < G->ar_plan_n))
			{
				float t0 = game::at (G->ar_plan_armour, i) > 0.0f;
				if (QI (t0))
				{
					t1 = w < qc::VR_ARENA_ArmourFrom ();
				}
				if (t0 && t1)
				{
					bare = 0.0f;
				}
				t0 = game::at (G->ar_plan_armour, i) > 0.0f;
				if (QI (t0))
				{
					t1 = !qc::VR_AT_IsHumanoid (game::at (G->ar_plan_kind, i));
				}
				if (t0 && t1)
				{
					onlyHum = 0.0f;
				}
				t0 = game::at (G->ar_plan_boss, i) > 0.0f && qc::VR_AT_IsHumanoid (game::at (G->ar_plan_kind, i));
				if (QI (t0))
				{
					t1 = w >= qc::VR_ARENA_ArmourFrom ();
				}
				if (t0 && t1)
				{
					bosses = bosses + 1.0f;
					t0 = game::at (G->ar_plan_armour, i);
					t1 = qc::VR_ARENA_ArmourBest (w) + 1.0f;
					if (t0 != qbi::min_ (3.0f, t1))
					{
						bossOk = 0.0f;
					}
				}
				i = i + 1.0f;
			}
			w = w + 1.0f;
		}
		F (OFS_RETURN) = qc::VR_ARENA_ArmourFrom ();
		bi::sprintf (QS ("skill %g: no plan armours a foe before wave %g"), sk, F (OFS_RETURN));
		qc::VR_AT_Check (bare, Str (QI (F (OFS_RETURN))));
		bi::sprintf (QS ("skill %g: only grunts and enforcers are armoured"), sk);
		qc::VR_AT_Check (onlyHum, Str (QI (F (OFS_RETURN))));
		bi::sprintf (QS ("skill %g: each of its %g humanoid bosses a type above its wave's"), sk, bosses);
		qc::VR_AT_Check (bossOk, Str (QI (F (OFS_RETURN))));
		return;
	}
	qc::VR_AT_SetSkill (1.0f);
	qc::VR_ARENA_Plan (5.0f);
	float boss5 = -1.0f;
	i = 0.0f;
	while (frame.turn () && (i < G->ar_plan_n))
	{
		if (game::at (G->ar_plan_boss, i) > 0.0f)
		{
			boss5 = i;
		}
		i = i + 1.0f;
	}
	qc::VR_AT_Check (float ((boss5 >= 0.0f) && (game::at (G->ar_plan_armour, boss5) == 2.0f) &&
	                        (qc::VR_AT10_Plates (game::at (G->ar_plan_amask, boss5)) == 6.0f)),
	                 QS ("Normal: wave 5's enforcer boss wears yellow, 6 plates"));
	bi::cvar_set (QS ("vr_arena_foe_armor"), QS ("0"));
	qc::VR_ARENA_Plan (20.0f);
	float gunsOff = qc::VR_AT_GunSum ();
	bare = 1.0f;
	i = 0.0f;
	while (frame.turn () && (i < G->ar_plan_n))
	{
		if (game::at (G->ar_plan_armour, i) > 0.0f)
		{
			bare = 0.0f;
		}
		i = i + 1.0f;
	}
	qc::VR_AT_Check (float (bare && (qc::VR_ARENA_ArmourChance (30.0f) == 0.0f)),
	                 QS ("vr_arena_foe_armor 0: nobody armoured"));
	bi::cvar_set (QS ("vr_arena_foe_armor"), QS ("1"));
	qc::VR_ARENA_Plan (20.0f);
	qc::VR_AT_Check (float (qc::VR_AT_GunSum () == gunsOff), QS ("the armour never moves the plan's guns (its own stream)"));
	bi::cvar_set (QS ("vr_arena_foe_armor_scale"), QS ("0"));
	qc::VR_AT_Check (float (qc::VR_ARENA_ArmourChance (30.0f) == 0.0f), QS ("an armour chance of 0: nobody armoured"));
	bi::cvar_set (QS ("vr_arena_foe_armor_scale"), QS ("2"));
	qc::VR_AT_Check (float (qbi::fabs (qc::VR_ARENA_ArmourChance (4.0f) - 0.200000003f) < 0.00100000005f),
	                 QS ("an armour chance of 2: 20% at its first wave"));
	bi::cvar_set (QS ("vr_arena_foe_armor_scale"), QS ("1"));
	bi::cvar_set (QS ("vr_arena_foe_armor_from"), QS ("8"));
	qc::VR_AT_Check (float ((qc::VR_ARENA_ArmourChance (7.0f) == 0.0f) && (qc::VR_ARENA_ArmourChance (8.0f) > 0.0f)),
	                 QS ("armour from wave 8: none at 7"));
	bi::cvar_set (QS ("vr_arena_foe_armor_from"), QS ("4"));
	qc::VR_AT_Check (float ((qc::VR_ARENA_ArmourWorth (100.0f, 1.0f) == 125.0f) &&
	                        (qc::VR_ARENA_ArmourWorth (100.0f, 2.0f) == 150.0f) &&
	                        (qc::VR_ARENA_ArmourWorth (400.0f, 3.0f) == 700.0f) &&
	                        (qc::VR_ARENA_ArmourWorth (100.0f, 0.0f) == 100.0f)),
	                 QS ("an armoured kill: 1.25 / 1.5 / 1.75"));
}

// vr_arena_test.qc:2288
void VR_AT10_Begin ()
{
	QCPP_FN (VR_AT10_Begin);
	if (!G->ar_mgr)
	{
		F (OFS_PARM0) = 0.0f;
		I (OFS_PARM1) = QS ("test 10 needs the arena (vrarena, or vr_arena 1)").id ();
		QCPP_CALL (757361, 2, game::entry<qc::VR_AT_Check>);
		qc::VR_AT_End ();
		return;
	}
	G->vr_at10_part = 0.0f;
	G->vr_at_until = G->time + 60.0f;
}

// vr_arena_test.qc:2295
void VR_AT10_Frame ()
{
	QCPP_FN (VR_AT10_Frame);
	float t0;
	int boss = G->world.ofs ();
	if (G->vr_at10_part < qk::AR_T10_PARTS)
	{
		qc::VR_AT10_Tables (G->vr_at10_part);
		G->vr_at10_part = G->vr_at10_part + 1.0f;
		if (G->vr_at10_part < qk::AR_T10_PARTS)
		{
			return;
		}
		qc::VR_AT_SetSkill (1.0f);
		bi::cvar_set (QS ("vr_agarmor_skill1"), QS ("1"));
		G->vr_at10_seq = G->vr_ar_seq;
		qc::VR_ARENA_FastForward (5.0f);
		G->vr_at_until = G->time + 60.0f;
		bi::dprint (QS ("arena: test 10 live wave 5\n"));
		return;
	}
	if (G->vr_at_step == 0.0f)
	{
		// (the whole wave in, its boss too)
		float t1 = G->ar_plan_left > 0.0f;
		if ((G->ar_wave < 5.0f) || t1)
		{
			return;
		}
		float planned = 0.0f;
		float worn = 0.0f;
		float match = 1.0f;
		float i = 0.0f;
		while (frame.turn () && (i < G->ar_plan_n))
		{
			if (game::at (G->ar_plan_armour, i) > 0.0f)
			{
				planned = planned + 1.0f;
			}
			i = i + 1.0f;
		}
		int e = bi::findflags (G->world, fld::ar_slot, G->ar_wave).ofs ();
		while (frame.turn () && e)
		{
			t0 = E (e)->ar_slot == G->ar_wave;
			if (QI (t0))
			{
				t1 = E (e)->health > 0.0f;
			}
			if (t0 && t1)
			{
				if (E (e)->vr_ar_type > 0.0f)
				{
					worn = worn + 1.0f;
				}
				t1 = E (e)->ar_armour;
				if (E (e)->vr_ar_type != t1)
				{
					match = 0.0f;
				}
				if (E (e)->ar_tier >= qk::AR_BOSS_MARK)
				{
					boss = e;
				}
			}
			e = bi::findflags (Ent (e), fld::ar_slot, G->ar_wave).ofs ();
		}
		bi::dprint (
		    bi::sprintf (QS ("arena: t10 live wave 5: %g of %g planned armoured, %g wearing it, skill seq moved %g\n"),
		                 planned,
		                 G->ar_plan_n,
		                 worn,
		                 G->vr_ar_seq - G->vr_at10_seq));
		t0 = worn == planned;
		bi::sprintf (QS ("wave 5's foes wear the plan's armour (%g, %g planned)"), worn, planned);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_AT_Check (match, QS ("every foe's armour is the one the arena gave it"));
		qc::VR_AT_Check (float (G->vr_ar_seq == G->vr_at10_seq),
		                 QS ("the skill's own roll was held for every wave foe (no double roll)"));
		qc::VR_AT_Check (float (worn < G->ar_plan_n),
		                 QS ("with the skill's roll certain, the wave still has bare foes (the arena's roll rules)"));
		qc::VR_AT_Check (float ((boss != G->world.ofs ()) && (E (boss)->vr_ar_type == 2.0f) &&
		                        (qc::VR_AT10_Plates (E (boss)->vr_ar_mask) == 6.0f)),
		                 QS ("the boss enforcer in yellow, 6 plates"));
		if (boss != G->world.ofs ())
		{
			int p = qc::VR_PlayerAlive ().ofs ();
			G->vr_at10_score = G->ar_score;
			// arenafix (2026-12-04): under vr_agarmor_rule 1 (the default since 2026-10-30) a plate stops a whole hit
			// until its pool is gone, and the boss wears all 6: when only plated pieces face the player, one blow of
			// health + 1000 is stopped whole (seen in ~2 of 30 runs: health 101 -> 101, the kill paying 0). The check is
			// the kill's pay, so the blow repeats (each one breaks the plates it struck) until the boss falls.
			const float hp0 = E (boss)->health;
			float blows = 0.0f, plated0 = 0.0f;
			while (E (boss)->health > 0.0f && blows < 8.0f)
			{
				qc::T_Damage (Ent (boss), Ent (p), Ent (p), E (boss)->health + 1000.0f);
				if (blows == 0.0f)
					plated0 = G->vr_ar_last_save;
				blows = blows + 1.0f;
			}
			q_snprintf (vr_at10_boss_msg,
			            sizeof vr_at10_boss_msg,
			            "arena: t10 boss: health %g -> %g in %g blows (the first's plates took %g), score %g -> %g\n",
			            hp0,
			            E (boss)->health,
			            blows,
			            plated0,
			            G->vr_at10_score,
			            G->ar_score);
			bi::dprint (Str (PR_SetEngineString (vr_at10_boss_msg)));
			float want = qc::VR_ARENA_ArmourWorth (qc::VR_ARENA_KillScore (qc::VR_ARENA_TierOf (E (boss)->ar_tier), 1.0f),
			                                       2.0f);
			t0 = (G->ar_score - G->vr_at10_score) == want;
			bi::sprintf (QS ("the armoured boss's kill pays %g (got %g)"), want, G->ar_score - G->vr_at10_score);
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		int keep = G->self.ofs ();
		float seq = G->vr_ar_seq;
		int g_ = bi::spawn ().ofs ();
		G->self = Ent (g_);
		Ent (g_).set (&qfields::classname, QS ("monster_army"));
		// (out of the way; it is removed at once)
		bi::setorigin (Ent (g_), E (qc::VR_PlayerAlive ())->origin + glm::vec3 (0.0f, 0.0f, 4096.0f));
		qc::monster_vr_grunt ();
		G->self = Ent (keep);
		qc::VR_AT_Check (float ((G->vr_ar_seq == (seq + 1.0f)) && (E (g_)->vr_ar_type > 0.0f) && (E (g_)->ar_armour == 0.0f)),
		                 QS ("a grunt outside the waves rolls the skill's armour as before"));
		bi::dprint (
		    bi::sprintf (QS ("arena: t10 outside grunt: type %g pieces %g\n"), E (g_)->vr_ar_type, E (g_)->vr_ar_mask));
		bi::remove (Ent (g_));
		qc::VR_AT_End ();
	}
}

// vr_arena_test.qc:2383
float VR_AT11_Wid (float i)
{
	const FnFrame frame (fnum::VR_AT11_Wid);
	if (i == 0.0f)
	{
		return WID_SUPER_SHOTGUN;
	}
	if (i == 1.0f)
	{
		return WID_NAILGUN;
	}
	if (i == 2.0f)
	{
		return WID_SUPER_NAILGUN;
	}
	if (i == 3.0f)
	{
		return WID_GRENADE_LAUNCHER;
	}
	if (i == 4.0f)
	{
		return WID_ROCKET_LAUNCHER;
	}
	return WID_LIGHTNING;
}

// vr_arena_test.qc:2393
Str VR_AT11_Name (float wid)
{
	QCPP_FN (VR_AT11_Name);
	if (wid == WID_SUPER_SHOTGUN)
	{
		return QS ("the super shotgun");
	}
	if (wid == WID_NAILGUN)
	{
		return QS ("the nail gun");
	}
	if (wid == WID_SUPER_NAILGUN)
	{
		return QS ("the super nail gun");
	}
	if (wid == WID_GRENADE_LAUNCHER)
	{
		return QS ("the grenade launcher");
	}
	if (wid == WID_ROCKET_LAUNCHER)
	{
		return QS ("the rocket launcher");
	}
	return QS ("the lightning gun");
}

// vr_arena_test.qc:2404
float VR_AT11_Lying (float wid)
{
	QCPP_FN (VR_AT11_Lying);
	float n = 0.0f;
	int e = bi::find (G->world, fld::classname, QS ("thrown_weapon")).ofs ();
	while (frame.turn () && e)
	{
		if (E (e)->weapon == wid)
		{
			n = n + 1.0f;
		}
		e = bi::find (Ent (e), fld::classname, QS ("thrown_weapon")).ofs ();
	}
	return n;
}

// vr_arena_test.qc:2416
void VR_AT11_Clear (float wid)
{
	QCPP_FN (VR_AT11_Clear);
	int e = bi::find (G->world, fld::classname, QS ("thrown_weapon")).ofs ();
	while (frame.turn () && e)
	{
		int nx = bi::find (Ent (e), fld::classname, QS ("thrown_weapon")).ofs ();
		if (E (e)->weapon == wid)
		{
			bi::remove (Ent (e));
		}
		e = nx;
	}
}

// vr_arena_test.qc:2429
Ent VR_AT11_Foe (glm::vec3 at)
{
	QCPP_FN (VR_AT11_Foe);
	int f = bi::spawn ().ofs ();
	Ent (f).set (&qfields::classname, QS ("vr_at11_foe"));
	bi::setorigin (Ent (f), at);
	return Ent (f);
}

// vr_arena_test.qc:2437
void VR_AT11_Eligible (Ent p)
{
	QCPP_FN (VR_AT11_Eligible);
	float t0;
	float i = 0.0f;
	while (frame.turn () && (i < qk::VR_AT11_N))
	{
		float wid = qc::VR_AT11_Wid (i);
		qc::VR_WeaponUtil_EntDelWeapon (p, wid);
		t0 = !qc::VR_WeaponUtil_EntHasWeapon (p, wid);
		I (OFS_RETURN) = qc::VR_AT11_Name (wid).id ();
		bi::sprintf (QS ("the run leaves the player with no %s (its map has no pickup that could change that)"),
		             F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		i = i + 1.0f;
	}
	i = 0.0f;
	while (frame.turn () && (i < qk::VR_AT11_N))
	{
		float wid_77502 = qc::VR_AT11_Wid (i);
		t0 = qc::VR_WeaponUtil_EntIsEligibleForWeapon (p, wid_77502);
		I (OFS_RETURN) = qc::VR_AT11_Name (wid_77502).id ();
		bi::sprintf (QS ("in the run %s is eligible with the player holding none of it"), F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		i = i + 1.0f;
	}
	// VR_AT_Check(VR_WeaponUtil_EntIsEligibleForWeapon(p, WID_ADROCKET) == VR_Pack_WeaponAvailable(WID_ADROCKET),
	t0 = qc::VR_WeaponUtil_EntIsEligibleForWeapon (p, 20.0f);
	qc::VR_AT_Check (float (t0 == qc::VR_Pack_WeaponAvailable (20.0f)),
	                 QS ("in the run a soldier's launcher this pack has not is out of its loot as ever"));
	// VR_AT_Check(VR_WeaponUtil_EntIsEligibleForWeapon(p, WID_SUPERAXE) == VR_Pack_WeaponAvailable(WID_SUPERAXE),
	t0 = qc::VR_WeaponUtil_EntIsEligibleForWeapon (p, 18.0f);
	qc::VR_AT_Check (float (t0 == qc::VR_Pack_WeaponAvailable (18.0f)),
	                 QS ("in the run MG3's super axe follows the pack, not the run"));
}

// vr_arena_test.qc:2460
void VR_AT11_Drops (Ent p)
{
	QCPP_FN (VR_AT11_Drops);
	int foe = qc::VR_AT11_Foe (E (p)->origin + glm::vec3 (0.0f, 0.0f, 4096.0f)).ofs ();
	float n = qc::VR_AT11_Lying (WID_ROCKET_LAUNCHER);
	qc::VR_AT_Check (float (qc::TryEnemyDrop (Ent (foe), p, WID_ROCKET_LAUNCHER, 1.0f) &&
	                        (qc::VR_AT11_Lying (WID_ROCKET_LAUNCHER) == (n + 1.0f))),
	                 QS ("in the run a foe's rocket launcher falls: the ogres the waves send from their wave on carry them"));
	qc::VR_AT11_Clear (WID_ROCKET_LAUNCHER);
	n = qc::VR_AT11_Lying (WID_LIGHTNING);
	qc::VR_AT_Check (float (qc::TryAmmoBoxDrop (Ent (foe), p, WID_LIGHTNING, 1.0f) &&
	                        (qc::VR_AT11_Lying (WID_LIGHTNING) == (n + 1.0f))),
	                 QS ("in the run an ammo box's lightning gun falls"));
	qc::VR_AT11_Clear (WID_LIGHTNING);
	bi::cvar_set (QS ("vr_enemy_drops"), Str (QI (bi::ftos (qk::QVR_ENEMYDROPS_DISABLE).bits ())));
	n = qc::VR_AT11_Lying (WID_ROCKET_LAUNCHER);
	qc::VR_AT_Check (float (!qc::TryEnemyDrop (Ent (foe), p, WID_ROCKET_LAUNCHER, 1.0f) &&
	                        (qc::VR_AT11_Lying (WID_ROCKET_LAUNCHER) == n)),
	                 QS ("vr_enemy_drops never: not in a run either"));
	bi::cvar_set (QS ("vr_enemy_drops"), Str (QI (bi::ftos (qk::QVR_ENEMYDROPS_WHENELIGIBLE).bits ())));
	bi::cvar_set (QS ("vr_arena"), QS ("0"));
	if (qc::VR_ARK_Running () != 0.0f)
	{
		qc::VR_AT_Check (0.0f, QS ("test 11 needs a map that is not an arena map: its name alone keeps the run on"));
		// VR_AT_Check(!VR_WeaponUtil_EntIsEligibleForWeapon(p, WID_ROCKET_LAUNCHER),
	}
	else
	{
		qc::VR_AT_Check (float (!qc::VR_WeaponUtil_EntIsEligibleForWeapon (p, 10.0f)),
		                 QS ("out of the run the rocket launcher is owned-or-nothing again"));
		n = qc::VR_AT11_Lying (WID_ROCKET_LAUNCHER);
		qc::VR_AT_Check (float (!qc::TryEnemyDrop (Ent (foe), p, WID_ROCKET_LAUNCHER, 1.0f) &&
		                        (qc::VR_AT11_Lying (WID_ROCKET_LAUNCHER) == n)),
		                 QS ("out of the run a foe keeps its launcher to itself until a player has one"));
	}
	bi::cvar_set (QS ("vr_arena"), QS ("1"));
	int keep = G->self.ofs ();
	int g_ = bi::spawn ().ofs ();
	G->self = Ent (g_);
	Ent (g_).set (&qfields::classname, QS ("monster_army"));
	bi::setorigin (Ent (g_), E (p)->origin + glm::vec3 (0.0f, 0.0f, 4096.0f));
	Ent (g_).set (&qfields::weapon, WID_ROCKET_LAUNCHER);
	// (as VR_ARENA_SpawnMonster holds a wave foe's armour roll, and its gun, to itself)
	G->vr_ar_hold_roll = 1.0f;
	qc::monster_vr_grunt ();
	G->vr_ar_hold_roll = 0.0f;
	G->self = Ent (keep);
	bi::dprint (bi::sprintf (QS ("arena: t11 grunt: kind %g, wid %g, in hand %g, reserve %g\n"),
	                         E (g_)->vr_ag_kind,
	                         E (g_)->vr_ag_wid,
	                         float (E (g_)->vr_ag_prop != G->world),
	                         E (g_)->vr_ag_reserve));
	qc::VR_AT_Check (float ((E (g_)->vr_ag_wid == WID_ROCKET_LAUNCHER) && (E (g_)->vr_ag_prop != G->world)),
	                 QS ("an armed grunt holds the rocket launcher it was given, although no player owns one"));
	bi::remove (Ent (g_));
}

// vr_arena_test.qc:2519
void VR_AT11_Plans ()
{
	QCPP_FN (VR_AT11_Plans);
	float t0;
	float hums = 0.0f;
	float t2 = 0.0f;
	float t3 = 0.0f;
	float w = 18.0f;
	while (frame.turn () && (w <= 30.0f))
	{
		qc::VR_ARENA_Plan (w);
		float i = 0.0f;
		while (frame.turn () && (i < G->ar_plan_n))
		{
			if (!QI (qc::VR_AT_IsHumanoid (game::at (G->ar_plan_kind, i))))
			{
			}
			else
			{
				hums = hums + 1.0f;
				t0 = game::at (G->ar_plan_kind, i);
				F (OFS_RETURN) = game::at (G->ar_plan_gun, i);
				float t = qc::VR_ARENA_WeaponTier (t0, F (OFS_RETURN));
				if (t == 2.0f)
				{
					t2 = t2 + 1.0f;
				}
				if (t == 3.0f)
				{
					t3 = t3 + 1.0f;
				}
			}
			i = i + 1.0f;
		}
		w = w + 1.0f;
	}
	bi::dprint (bi::sprintf (QS ("arena: t11 plans 18..30: %g humanoids, %g at tier 2, %g at tier 3\n"), hums, t2, t3));
	t0 = ((t2 + t3) > 0.0f) && (t3 > 0.0f);
	bi::sprintf (QS ("the waves from 18 on bring %g tier-2 and %g tier-3 humanoids, whatever the player holds"), t2, t3);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
}

// vr_arena_test.qc:2542
void VR_AT11_Begin ()
{
	QCPP_FN (VR_AT11_Begin);
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check (0.0f, QS ("test 11 needs the arena running (vrtesthall with vr_arena 1)"));
		qc::VR_AT_End ();
		return;
	}
	int p = qc::VR_PlayerAlive ().ofs ();
	if (!p)
	{
		qc::VR_AT_Check (0.0f, QS ("test 11 needs a player"));
		qc::VR_AT_End ();
		return;
	}
	qc::VR_AT_Check (VR_ArenaNoSave () != 0 ? 1.0f : 0.0f, Str::engine ("no saving while an arena runs on an ordinary map"));
	bi::cvar_set (QS ("vr_enemy_drops"), Str (QI (bi::ftos (qk::QVR_ENEMYDROPS_WHENELIGIBLE).bits ())));
	bi::cvar_set (QS ("vr_ammobox_drops"), Str (QI (bi::ftos (qk::QVR_AMMOBOXDROPS_WHENELIGIBLE).bits ())));
	qc::VR_AT11_Eligible (Ent (p));
	qc::VR_AT11_Drops (Ent (p));
	qc::VR_AT11_Plans ();
	qc::VR_ARENA_FastForward (20.0f);
	G->vr_at_until = G->time + 90.0f;
	bi::dprint (QS ("arena: test 11 live wave 20\n"));
}

// vr_arena_test.qc:2562
void VR_AT11_Frame ()
{
	QCPP_FN (VR_AT11_Frame);
	float t0;
	// (the whole wave in, as test 10 waits for it)
	float t1 = G->ar_plan_left > 0.0f;
	if ((G->ar_wave < 20.0f) || t1)
	{
		return;
	}
	int p = qc::VR_PlayerAlive ().ofs ();
	float planned = 0.0f;
	float worn = 0.0f;
	float hums = 0.0f;
	float held = 0.0f;
	float owns = 0.0f;
	float i = 0.0f;
	while (frame.turn () && (i < G->ar_plan_n))
	{
		t0 = qc::VR_AT_IsHumanoid (game::at (G->ar_plan_kind, i));
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = game::at (G->ar_plan_kind, i);
			F (OFS_RETURN) = game::at (G->ar_plan_gun, i);
			t1 = qc::VR_ARENA_WeaponTier (t1, F (OFS_RETURN)) >= 2.0f;
		}
		if (t0 && t1)
		{
			planned = planned + 1.0f;
		}
		i = i + 1.0f;
	}
	int e = bi::findflags (G->world, fld::ar_slot, G->ar_wave).ofs ();
	while (frame.turn () && e)
	{
		t0 = E (e)->ar_slot != G->ar_wave;
		if (!QI (t0))
		{
			t1 = E (e)->health <= 0.0f;
		}
		if (t0 || t1)
		{
			// (a grunt or an enforcer: what the waves send in armed)
		}
		else if (!QI (E (e)->vr_ag))
		{
		}
		else
		{
			hums = hums + 1.0f;
			if (E (e)->vr_ag_prop != G->world)
			{
				held = held + 1.0f;
			}
			float code = E (e)->vr_ag_wid;
			t0 = qc::VR_AG_Decode (E (e)->vr_ag_code);
			t1 = (t0 != 0.0f) && (G->vr_ag_dec_wid == E (e)->vr_ag_wid);
			if (t0 && t1)
			{
				code = E (e)->vr_ag_code;
			}
			float tier = qc::VR_ARENA_WeaponTier (qk::AR_SP_GRUNT, code);
			if (tier >= 2.0f)
			{
				worn = worn + 1.0f;
			}
		}
		e = bi::findflags (Ent (e), fld::ar_slot, G->ar_wave).ofs ();
	}
	float i_77509 = 0.0f;
	while (frame.turn () && (i_77509 < qk::VR_AT11_N))
	{
		F (OFS_RETURN) = qc::VR_AT11_Wid (i_77509);
		if (qc::VR_WeaponUtil_EntHasWeapon (Ent (p), F (OFS_RETURN)) != 0.0f)
		{
			owns = owns + 1.0f;
		}
		i_77509 = i_77509 + 1.0f;
	}
	bi::dprint (
	    bi::sprintf (QS ("arena: t11 live wave %g: %g armed humanoids (%g holding a gun), %g of %g strong guns worn, player owns %g of %g\n"),
	                 G->ar_wave,
	                 hums,
	                 held,
	                 worn,
	                 planned,
	                 owns,
	                 qk::VR_AT11_N));
	t0 = owns == 0.0f;
	bi::sprintf (QS ("wave %g arrives with the player owning none of its humanoids' guns"), G->ar_wave);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = planned > 0.0f;
	bi::sprintf (QS ("wave %g's plan has strong guns for its humanoids (%g of them)"), G->ar_wave, planned);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// arenafix (2026-12-04): the count is taken once the whole wave is in, and its first arrivals have fought by then
	// (the god player draws their fire; a stray shot, a grenade or a rocket can kill a humanoid of the wave). Without
	// sv_random_seed 1 that happened in about half the runs, on 2026-12-02's next as on today's: "4 of 5". A humanoid
	// that fell before the count may have been a strong one: each of the wave's fallen (ar_wave_kills) may stand in
	// for one, never more than planned, and most of the wave must be alive to count.
	{
		const float fallen = G->ar_wave_kills;
		const bool ok = worn <= planned && worn + fallen >= planned && fallen <= hums;
		if (fallen == 0.0f)
		{
			bi::sprintf (QS ("its humanoids hold its %g tier-2 and tier-3 guns (%g hold one)"), planned, worn);
			qc::VR_AT_Check (float (ok), Str (QI (F (OFS_RETURN))));
		}
		else
		{
			q_snprintf (vr_at11_fallen_msg,
			            sizeof vr_at11_fallen_msg,
			            "its humanoids hold its %g tier-2 and tier-3 guns (%g hold one; %g of the wave fell before the count)",
			            planned,
			            worn,
			            fallen);
			qc::VR_AT_Check (float (ok), Str (PR_SetEngineString (vr_at11_fallen_msg)));
		}
	}
	qc::VR_AT_Check (float (held >= worn), QS ("and those guns are props in their hands, not a number in a field"));
	qc::VR_AT_End ();
}

// vr_arena_test.qc:2627
void VR_AT12_SkillBegin (float xSkill)
{
	QCPP_FN (VR_AT12_SkillBegin);
	qc::VR_AT_SetSkill (xSkill);
	// for(i = 0; i < AR_T12_ROWS; i++) { vr_at12_first[i] = 0; vr_at12_ntr[i] = 0; vr_at12_npool[i] = 0; }
	float i = 0.0f;
	while (frame.turn () && (i < 34.0f))
	{
		game::ref (G->vr_at12_first, i) = 0.0f;
		game::ref (G->vr_at12_ntr, i) = 0.0f;
		game::ref (G->vr_at12_npool, i) = 0.0f;
		i = i + 1.0f;
	}
	G->vr_at12_early = 0.0f;
	G->vr_at12_bad = 0.0f;
	G->vr_at12_short = 0.0f;
	G->vr_at12_trickled = 0.0f;
	G->vr_at12_bossDealt = 0.0f;
	G->vr_at12_offrow = 0.0f;
}

// vr_arena_test.qc:2641
void VR_AT12_Count ()
{
	QCPP_FN (VR_AT12_Count);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	// for(i = 0; i < AR_T12_ROWS; i++) { vr_at12_cnt[i] = 0; }
	float i = 0.0f;
	while (frame.turn () && (i < 34.0f))
	{
		game::ref (G->vr_at12_cnt, i) = 0.0f;
		i = i + 1.0f;
	}
	float j = 0.0f;
	while (frame.turn () && (j < G->ar_plan_n))
	{
		float t0 = !qc::VR_AT_IsHumanoid ((F (OFS_RETURN) = game::at (G->ar_plan_kind, j)));
		if (!QI (t0))
		{
			F (OFS_RETURN) = game::at (G->ar_plan_boss, j);
		}
		t0 = t0 || F (OFS_RETURN);
		if (!QI (t0))
		{
			t1 = game::at (G->ar_plan_gun, j) == qk::AR_FIST;
		}
		if (t0 || t1)
		{
		}
		else
		{
			i = qc::VR_ARENA_GunRow (game::at (G->ar_plan_gun, j));
			if (i < 0.0f)
			{
				G->vr_at12_offrow = G->vr_at12_offrow + 1.0f;
			}
			else
			{
				t0 = game::at (G->vr_at12_cnt, i) + 1.0f;
				game::ref (G->vr_at12_cnt, i) = t0;
			}
		}
		j = j + 1.0f;
	}
}

// vr_arena_test.qc:2655
void VR_AT12_Seed (float xSkill, float s)
{
	QCPP_FN (VR_AT12_Seed);
	float t0;
	bi::cvar_set (QS ("vr_arena_seed"), Str (QI (bi::ftos (s).bits ())));
	float w = 1.0f;
	while (frame.turn () && (w <= qk::AR_T12_LAST))
	{
		qc::VR_ARENA_Plan (w);
		qc::VR_AT12_Count ();
		float free = 0.0f;
		float j = 0.0f;
		while (frame.turn () && (j < G->ar_plan_n))
		{
			if (qc::VR_AT_IsHumanoid (game::at (G->ar_plan_kind, j)) && !game::at (G->ar_plan_boss, j))
			{
				free = free + 1.0f;
			}
			t0 = (F (OFS_RETURN) = game::at (G->ar_plan_boss, j));
			if (t0 != 0.0f)
			{
				F (OFS_RETURN) = game::at (G->ar_plan_dealt, j);
			}
			if (t0 && F (OFS_RETURN))
			{
				G->vr_at12_bossDealt = G->vr_at12_bossDealt + 1.0f;
			}
			j = j + 1.0f;
		}
		float need = 0.0f;
		// for(i = 0; i < AR_T12_ROWS; i++) { need = need + VR_ARENA_GunCarriers(i, w); }
		float i = 0.0f;
		while (frame.turn () && (i < 34.0f))
		{
			need = need + qc::VR_ARENA_GunCarriers (i, w);
			i = i + 1.0f;
		}
		bool t1 = xSkill == 1.0f;
		if ((need > free) && t1)
		{
			bi::dprint (
			    bi::sprintf (QS ("arena: t12 skill %g seed %g wave %g short: %g carriers, %g humanoids\n"), xSkill, s, w, need, free));
		}
		// for(i = 0; i < AR_T12_ROWS; i++)
		i = 0.0f;
		while (frame.turn () && (i < 34.0f))
		{
			float n = game::at (G->vr_at12_cnt, i);
			t0 = n > 0.0f;
			if (QI (t0))
			{
				t1 = game::at (G->vr_at12_first, i) == 0.0f || w < game::at (G->vr_at12_first, i);
			}
			if (t0 && t1)
			{
				game::ref (G->vr_at12_first, i) = w;
			}
			if (w >= qc::VR_ARENA_GunPoolFrom (i))
			{
				t0 = game::at (G->vr_at12_npool, i) + n;
				game::ref (G->vr_at12_npool, i) = t0;
			}
			else
			{
				if (w >= qc::VR_ARENA_GunEligible (i))
				{
					t0 = game::at (G->vr_at12_ntr, i) + n;
					game::ref (G->vr_at12_ntr, i) = t0;
				}
			}
			if (qc::VR_ARENA_GunFrom (i) <= 0.0f)
			{
			}
			else
			{
				t0 = w < qc::VR_ARENA_GunEligible (i);
				t1 = n > 0.0f;
				if (t0 && t1)
				{
					G->vr_at12_early = G->vr_at12_early + 1.0f;
				}
				float c = qc::VR_ARENA_GunCarriers (i, w);
				if (c <= 0.0f)
				{
				}
				else if (need > free)
				{
					G->vr_at12_short = G->vr_at12_short + 1.0f;
				}
				else
				{
					G->vr_at12_trickled = G->vr_at12_trickled + 1.0f;
					if (n != c)
					{
						G->vr_at12_bad = G->vr_at12_bad + 1.0f;
						I (OFS_RETURN) = qc::VR_ARENA_GunName (i).id ();
						bi::dprint (
						    bi::sprintf (QS ("arena: t12 skill %g seed %g wave %g row %g (%s): %g carriers, table %g\n"),
						                 xSkill,
						                 s,
						                 w,
						                 i,
						                 F (OFS_RETURN),
						                 n,
						                 c));
					}
				}
			}
			i = i + 1.0f;
		}
		w = w + 1.0f;
	}
}

// vr_arena_test.qc:2701
void VR_AT12_Finish (float xSkill)
{
	QCPP_FN (VR_AT12_Finish);
	float t0;
	// for(i = 0; i < AR_T12_ROWS; i++)
	float i = 0.0f;
	while (frame.turn () && (i < 34.0f))
	{
		float from = qc::VR_ARENA_GunFrom (i);
		int t90 = qc::VR_ARENA_GunName (i).id ();
		t0 = QF (t90);
		float t1 = qc::VR_ARENA_GunTier (i);
		bi::dprint (
		    bi::sprintf (QS ("arena: t12 skill %g row %g %s tier %g ok %g "), xSkill, i, t0, t1, qc::VR_ARENA_GunOk (i)));
		t0 = qc::VR_ARENA_GunEligible (i);
		t1 = qc::VR_ARENA_GunPoolFrom (i);
		float t2 = game::at (G->vr_at12_first, i);
		float t3 = game::at (G->vr_at12_ntr, i);
		float t95 = game::at (G->vr_at12_npool, i);
		bi::dprint (bi::sprintf (QS ("eligible %g pool from %g first seen %g trickle %g pool %g\n"), t0, t1, t2, t3, t95));
		if (!QI (qc::VR_ARENA_GunOk (i)))
		{
			t0 = game::at (G->vr_at12_first, i) == 0.0f;
			I (OFS_RETURN) = qc::VR_ARENA_GunName (i).id ();
			bi::sprintf (QS ("skill %g: %s (not in this game) never comes"), xSkill, F (OFS_RETURN));
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		else if (from > 0.0f)
		{
			t0 = game::at (G->vr_at12_first, i);
			t0 = t0 == qc::VR_ARENA_GunEligible (i);
			int t96 = qc::VR_ARENA_GunName (i).id ();
			t1 = QF (t96);
			t2 = game::at (G->vr_at12_first, i);
			F (OFS_RETURN) = qc::VR_ARENA_GunEligible (i);
			bi::sprintf (QS ("skill %g: %s first at wave %g, the table's %g"), xSkill, t1, t2, F (OFS_RETURN));
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		else
		{
			t0 = game::at (G->vr_at12_first, i) > 0.0f;
			I (OFS_RETURN) = qc::VR_ARENA_GunName (i).id ();
			bi::sprintf (QS ("skill %g: %s (a bottom rung) comes"), xSkill, F (OFS_RETURN));
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		i = i + 1.0f;
	}
	t0 = G->vr_at12_first[1] == 2.0f;
	bi::sprintf (QS ("skill %g: the nail pistol first at wave 2 (its own plan)"), xSkill);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = G->vr_at12_first[0] == qk::AR_GUN_FIRST;
	bi::sprintf (QS ("skill %g: the shotgun first at wave 3"), xSkill);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = G->vr_at12_early == 0.0f;
	bi::sprintf (QS ("skill %g: no gun before its wave (%g seen)"), xSkill, G->vr_at12_early);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = G->vr_at12_offrow == 0.0f;
	bi::sprintf (QS ("skill %g: every humanoid's gun is one of the table's (%g not)"), xSkill, G->vr_at12_offrow);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = (G->vr_at12_bad == 0.0f) && (G->vr_at12_trickled > 0.0f);
	bi::sprintf (QS ("skill %g: every trickle wave carries the table's count (%g of %g off)"),
	             xSkill,
	             G->vr_at12_bad,
	             G->vr_at12_trickled);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = G->vr_at12_bossDealt == 0.0f;
	bi::sprintf (QS ("skill %g: the bosses keep their own picks"), xSkill);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	if (xSkill == 1.0f)
	{
		qc::VR_AT_Check (float (G->vr_at12_short == 0.0f), QS ("Normal: no trickle wave is short of humanoids"));
	}
	bi::dprint (
	    bi::sprintf (QS ("arena: t12 skill %g trickle waves %g, short %g\n"), xSkill, G->vr_at12_trickled, G->vr_at12_short));
}

// vr_arena_test.qc:2738
float VR_AT12_SkillAt (float k)
{
	const FnFrame frame (fnum::VR_AT12_SkillAt);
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
	QCPP_FN (VR_AT12_Run);
	float t1 = F (77504); // (read before written on a path: the VM's slot)
	float t0;
	float sng = qc::VR_ARENA_GunRow (WID_SUPER_NAILGUN);
	float pf = qc::VR_ARENA_GunPoolFrom (sng);
	float rowsOk = 1.0f;
	float i = 0.0f;
	while (frame.turn () && (i < qk::AR_GUN_N))
	{
		if (qc::VR_ARENA_GunRow (qc::VR_ARENA_GunWid (i)) != i)
		{
			rowsOk = 0.0f;
		}
		t0 = i > 0.0f;
		if (QI (t0))
		{
			t1 = qc::VR_ARENA_GunFrom (i);
			t1 = t1 < qc::VR_ARENA_GunFrom (i - 1.0f);
		}
		if (t0 && t1)
		{
			rowsOk = 0.0f;
		}
		i = i + 1.0f;
	}
	qc::VR_AT_Check (rowsOk, QS ("each row of the weapon schedule is its own code, the rows in the order of their waves"));
	// VR_AT_Check(VR_ARENA_WeaponTier(AR_SP_GRUNT, WID_REVOLVER) == 2 && VR_ARENA_WeaponTier(AR_SP_GRUNT, WID_ENFRIFLE) == 2 &&
	t0 = qc::VR_ARENA_WeaponTier (qk::AR_SP_GRUNT, WID_REVOLVER) == 2.0f;
	if (QI (t0))
	{
		t1 = qc::VR_ARENA_WeaponTier (qk::AR_SP_GRUNT, 16.0f) == 2.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// VR_ARENA_WeaponTier(AR_SP_GRUNT, WID_ADPYRO) == 3 && VR_ARENA_WeaponTier(AR_SP_GRUNT, WID_CROWBAR) == 1 &&
		t1 = qc::VR_ARENA_WeaponTier (qk::AR_SP_GRUNT, WID_ADPYRO) == 3.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = qc::VR_ARENA_WeaponTier (qk::AR_SP_GRUNT, 17.0f) == 1.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// VR_ARENA_WeaponTier(AR_SP_GRUNT, VR_AG_CODE_ADMELEE + VR_ADMELEE_DKNIGHT) == 2,
		t1 = qc::VR_ARENA_WeaponTier (qk::AR_SP_GRUNT, 112.0f) == 2.0f;
	}
	qc::VR_AT_Check (float (t0 && t1),
	                 QS ("the new rows' tiers: the revolver and the rifles the second, the flamethrower the third, the crowbar the first"));
	t0 = qc::VR_ARENA_GunWeight (sng, pf) > 0.0f;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_ARENA_GunWeight (sng, pf);
		F (OFS_PARM0) = sng;
		F (OFS_PARM1) = pf + 4.0f;
		t1 = F (OFS_RETURN);
		QCPP_CALL (758518, 2, game::entry<qc::VR_ARENA_GunWeight>);
		t1 = t1 < F (OFS_RETURN);
	}
	qc::VR_AT_Check (float (t0 && t1), QS ("a gun joining the pool starts rarer than it gets"));
	t0 = qc::VR_ARENA_GunWeight (0.0f, 25.0f);
	qc::VR_AT_Check (float ((t0 < qc::VR_ARENA_GunWeight (0.0f, 5.0f)) && (qc::VR_ARENA_GunWeight (0.0f, 60.0f) > 0.0f)),
	                 QS ("the shotgun fades from the pool as the waves go, never to nothing"));
	qc::VR_AT_Check (float ((qc::VR_ARENA_GunWeight (sng, pf - 1.0f) == 0.0f) &&
	                        (qc::VR_ARENA_GunCarriers (sng, pf - 1.0f) == 2.0f) &&
	                        (qc::VR_ARENA_GunCarriers (sng, pf) == 0.0f)),
	                 QS ("a gun on its trickle is not in the pool, then is only the pool"));
	G->vr_at12_k = 0.0f;
	G->vr_at12_s = 1.0f;
	qc::VR_AT12_SkillBegin (qc::VR_AT12_SkillAt (0.0f));
	G->vr_at_until = G->time + 120.0f;
}

// vr_arena_test.qc:2772
void VR_AT12_Frame ()
{
	QCPP_FN (VR_AT12_Frame);
	float sk = qc::VR_AT12_SkillAt (G->vr_at12_k);
	qc::VR_AT12_Seed (sk, G->vr_at12_s);
	G->vr_at12_s = G->vr_at12_s + 1.0f;
	if (G->vr_at12_s <= qk::AR_T12_SEEDS)
	{
		return;
	}
	qc::VR_AT12_Finish (sk);
	G->vr_at12_k = G->vr_at12_k + 1.0f;
	G->vr_at12_s = 1.0f;
	if (G->vr_at12_k >= 4.0f)
	{
		qc::VR_AT_SetSkill (1.0f);
		qc::VR_AT_End ();
		return;
	}
	qc::VR_AT12_SkillBegin (qc::VR_AT12_SkillAt (G->vr_at12_k));
}

// vr_arena_test.qc:2795
float VR_AT13_Wave (float i)
{
	const FnFrame frame (fnum::VR_AT13_Wave);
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
Ent VR_AT13_Blocker (glm::vec3 xAt)
{
	QCPP_FN (VR_AT13_Blocker);
	int b = bi::spawn ().ofs ();
	Ent (b).set (&qfields::classname, QS ("vr_at13_blocker"));
	bi::setmodel (Ent (b), QS ("progs/player.mdl"));
	Ent (b).set (&qfields::solid, qk::SOLID_TRIGGER);
	bi::setsize (Ent (b), glm::vec3 (-16.0f, -16.0f, 0.0f), glm::vec3 (16.0f, 16.0f, 56.0f));
	bi::setorigin (Ent (b), xAt);
	return Ent (b);
}

// vr_arena_test.qc:2809
void VR_AT13_Next ()
{
	QCPP_FN (VR_AT13_Next);
	G->vr_at13_target = qc::VR_AT13_Wave (G->vr_at13_n);
	qc::VR_ARENA_FastForward (G->vr_at13_target);
	G->vr_at13_kill = G->time + qk::AR_T13_KILL;
	G->vr_at_until = G->time + 240.0f;
}

// vr_arena_test.qc:2817
void VR_AT13_Begin ()
{
	QCPP_FN (VR_AT13_Begin);
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check (0.0f, QS ("test 13 needs the arena (vrarena)"));
		qc::VR_AT_End ();
		return;
	}
	int g_ = qc::VR_ARENA_SpawnSpot (1.0f, 0.0f).ofs ();
	int it = qc::VR_ARENA_ItemSpot (0.0f).ofs ();
	int p = qc::VR_PlayerAlive ().ofs ();
	if (QCPP_ENOT (g_) || QCPP_ENOT (it) || QCPP_ENOT (p))
	{
		qc::VR_AT_Check (0.0f, QS ("test 13 needs vrarena's places and a player"));
		qc::VR_AT_End ();
		return;
	}
	int b = qc::VR_AT13_Blocker (E (g_)->origin + glm::vec3 (0.0f, 0.0f, 8.0f)).ofs ();
	qc::VR_AT_Check (qc::VR_ARENA_PlaceTaken (E (g_)->origin), QS ("a thing standing on a spawn place takes it"));
	bi::remove (Ent (b));
	qc::VR_AT_Check (float (!qc::VR_ARENA_PlaceTaken (E (g_)->origin)), QS ("the same place empty is free"));
	b = qc::VR_AT13_Blocker (E (it)->origin + glm::vec3 (0.0f, 0.0f, 8.0f)).ofs ();
	glm::vec3 f = qc::VR_ARENA_FreeNear (E (it)->origin);
	qc::VR_AT_Check (float (G->ar_place_ok && (G->ar_place_ok != 0.0f) && qvne (f, E (it)->origin)),
	                 QS ("a drop's place with a thing on it is stepped round"));
	int t90 = qc::VR_ARENA_BoxBlocker (f + glm::vec3 (-16.0f, -16.0f, 8.0f), f + glm::vec3 (32.0f, 32.0f, 64.0f), G->world)
	              .ofs ();
	qc::VR_AT_Check (float (t90 == G->world.ofs ()), QS ("the step's box is clear"));
	bi::remove (Ent (b));
	bi::setorigin (Ent (p), E (g_)->origin + glm::vec3 (0.0f, 0.0f, 24.0f));
	Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	float total = 0.0f;
	int s = bi::find (G->world, fld::classname, QS ("info_arena_item")).ofs ();
	while (frame.turn () && s)
	{
		total = total + 1.0f;
		s = bi::find (Ent (s), fld::classname, QS ("info_arena_item")).ofs ();
	}
	float i = 0.0f;
	while (frame.turn () && (i < total))
	{
		qc::VR_ARENA_SpawnDrop (1.0f, E (qc::VR_ARENA_ItemSpot (i))->origin);
		i = i + 1.0f;
	}
	G->ar_overlaps = 0.0f;
	G->ar_spawn_scans = 0.0f;
	G->vr_at13_planned = 0.0f;
	G->vr_at13_n = 0.0f;
	qc::VR_AT13_Next ();
	bi::dprint (bi::sprintf (QS ("arena: t13 player on %s, %g medkits laid on the item points\n"),
	                         bi::vtos (E (g_)->origin).bits (),
	                         total));
}

// vr_arena_test.qc:2852
void VR_AT13_Frame ()
{
	QCPP_FN (VR_AT13_Frame);
	if (G->ar_wave != G->vr_at13_target)
	{
		return;
	}
	// (its clear ran: its drops are down)
	if (qc::VR_ARENA_Between () != 0.0f)
	{
		G->vr_at13_planned = G->vr_at13_planned + G->ar_plan_n;
		bi::dprint (
		    bi::sprintf (QS ("arena: t13 wave %g: %g foes in, %g felled, %g medkits %g armour dropped, scans %g overlaps %g\n"),
		                 G->ar_wave,
		                 G->ar_plan_live,
		                 G->ar_wave_kills,
		                 G->ar_drop_health,
		                 G->ar_drop_armour,
		                 G->ar_spawn_scans,
		                 G->ar_overlaps));
		float t0 = G->ar_plan_live == G->ar_plan_n;
		bi::sprintf (QS ("wave %g put its whole plan in the field"), G->ar_wave);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		F (OFS_RETURN) = qc::VR_ARENA_MedkitCount (G->ar_wave);
		t0 = G->ar_drop_health == F (OFS_RETURN);
		bi::sprintf (QS ("wave %g's medkits all found room beside the ones lying there"), G->ar_wave);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		G->vr_at13_n = G->vr_at13_n + 1.0f;
		if (G->vr_at13_n >= 3.0f)
		{
			t0 = G->ar_spawn_scans >= G->vr_at13_planned;
			bi::sprintf (QS ("every spawn was scanned (%g)"), G->ar_spawn_scans);
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
			t0 = G->ar_overlaps == 0.0f;
			bi::sprintf (QS ("no spawn overlapped anything (%g did)"), G->ar_overlaps);
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
			qc::VR_AT_End ();
			return;
		}
		qc::VR_AT13_Next ();
		return;
	}
	if (G->time >= G->vr_at13_kill && qc::VR_ARENA_CountAlive () > 0.0f)
	{
		qc::VR_AT_KillOne (G->ar_wave);
		G->vr_at13_kill = G->time + qk::AR_T13_KILL;
	}
}

// vr_arena_test.qc:2892
void VR_AT14_Begin ()
{
	QCPP_FN (VR_AT14_Begin);
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check (0.0f, QS ("test 14 needs the arena"));
		qc::VR_AT_End ();
		return;
	}
	qc::VR_AT_Check (float (QCPP_SEQ (qc::VR_ARENA_BossName (5.0f), QS ("an enforcer")) &&
	                        QCPP_SEQ (qc::VR_ARENA_BossName (6.0f), QS (""))),
	                 QS ("a boss wave's countdown names its boss"));
	G->vr_at14_from = 4.0f;
	G->vr_at14_state = 0.0f;
	qc::VR_ARENA_FastForward (G->vr_at14_from);
	G->vr_at_until = G->time + 200.0f;
}

// vr_arena_test.qc:2902
void VR_AT14_Frame ()
{
	QCPP_FN (VR_AT14_Frame);
	float t0;
	// (the wave cleared by the test, a foe at a time)
	if (G->vr_at14_state == 0.0f)
	{
		if (G->ar_wave != G->vr_at14_from || qc::VR_ARENA_Between ())
		{
			return;
		}
		if ((G->ar_plan_left == 0.0f) && (qc::VR_ARENA_CountAlive () > 0.0f))
		{
			qc::VR_AT_KillOne (G->ar_wave);
		}
		else
		{
			if (qc::VR_ARENA_CountAlive () > 0.0f)
			{
				qc::VR_AT_KillOne (G->ar_wave);
			}
		}
		if ((G->ar_plan_left == 0.0f) && (qc::VR_ARENA_CountAlive () == 0.0f))
		{
			G->vr_at14_state = 1.0f;
		}
		return;
	}
	// (the rest: until the countdown begins)
	if (G->vr_at14_state == 1.0f)
	{
		if (G->ar_count_at <= 0.0f)
		{
			return;
		}
		G->vr_at14_count_at = G->ar_count_at;
		// (the countdown's first tick came with its start)
		G->vr_at14_sounds = G->ar_count_sounds - 1.0f;
		float rest = G->ar_count_at - G->ar_rest_at;
		float t90 = qc::VR_ARENA_RestTime ();
		bi::dprint (
		    bi::sprintf (QS ("arena: t14 skill %g wave %g clear, rest %g s (table %g)\n"), G->skill, G->vr_at14_from, rest, t90));
		// VR_AT_Check(fabs(rest - VR_ARENA_RestTime()) < AR_T14_EPS, sprintf("skill %g: the rest is %g s", skill, VR_ARENA_RestTime()));
		float t91 = qbi::fabs (rest - qc::VR_ARENA_RestTime ());
		t0 = t91 < 0.0500000007f;
		F (OFS_RETURN) = qc::VR_ARENA_RestTime ();
		bi::sprintf (QS ("skill %g: the rest is %g s"), G->skill, F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		G->vr_at14_state = 2.0f;
		return;
	}
	// (the countdown: until the next wave begins)
	if (G->vr_at14_state == 2.0f)
	{
		if (G->ar_wave != (G->vr_at14_from + 1.0f))
		{
			return;
		}
		float cd = G->ar_wave_at - G->vr_at14_count_at;
		bi::dprint (
		    bi::sprintf (QS ("arena: t14 skill %g wave %g countdown %g s, %g lines\n"), G->skill, G->ar_wave, cd, G->ar_count_said));
		// VR_AT_Check(fabs(cd - 5) < AR_T14_EPS, sprintf("skill %g: the countdown is 5 s", skill));
		t0 = qbi::fabs (cd - 5.0f) < 0.0500000007f;
		bi::sprintf (QS ("skill %g: the countdown is 5 s"), G->skill);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = G->ar_count_said == 5.0f;
		bi::sprintf (QS ("skill %g: the countdown said 5 lines"), G->skill);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		bi::dprint (
		    bi::sprintf (QS ("arena: t14 skill %g countdown sounds %g\n"), G->skill, G->ar_count_sounds - G->vr_at14_sounds));
		t0 = (G->ar_count_sounds - G->vr_at14_sounds) == 6.0f;
		bi::sprintf (QS ("skill %g: the countdown beeped 6 times"), G->skill);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		if (G->skill >= 2.0f)
		{
			qc::VR_AT_End ();
			return;
		}
		qc::VR_AT_SetSkill (2.0f);
		G->vr_at14_from = G->ar_wave;
		G->vr_at14_state = 0.0f;
		return;
	}
}

// vr_arena_test.qc:2956
void VR_AT15_Picks (float xSeed, float xRow)
{
	QCPP_FN (VR_AT15_Picks);
	float t0;
	bi::cvar_set (QS ("vr_arena_seed"), Str (QI (bi::ftos (xSeed).bits ())));
	qc::VR_ARENA_ScatterBegin (4.0f);
	int p = qc::VR_PlayerAlive ().ofs ();
	// for(i = 0; i < AR_T15_PICKS; i++)
	float i = 0.0f;
	while (frame.turn () && (i < 6.0f))
	{
		glm::vec3 f = qc::VR_ARENA_ScatterPlace ();
		bi::sprintf (QS ("seed %g: pick %g found a place"), xSeed, i);
		qc::VR_AT_Check (G->ar_place_ok, Str (QI (F (OFS_RETURN))));
		t0 = QCPP_ENOT (p) || (qbi::vlen ((f + glm::vec3 (0.0f, 0.0f, 24.0f)) - E (p)->origin) >= qk::AR_SCATTER_NEAR);
		bi::sprintf (QS ("seed %g: pick %g off the player"), xSeed, i);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// vr_at15_pick[xRow * AR_T15_PICKS + i] = f;
		game::ref (G->vr_at15_pick, (((xRow * 6.0f) + i) * 3.0f) / 3.0f) = f;
		float j = 0.0f;
		while (frame.turn () && (j < i))
		{
			// VR_AT_Check(vlen(vr_at15_pick[xRow * AR_T15_PICKS + j] - f) >= AR_SCATTER_GAP,
			F (OFS_RETURN) = qbi::vlen (game::at (G->vr_at15_pick, (((xRow * 6.0f) + j) * 3.0f) / 3.0f) - f);
			t0 = F (OFS_RETURN) >= qk::AR_SCATTER_GAP;
			bi::sprintf (QS ("seed %g: picks %g and %g apart"), xSeed, j, i);
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
			j = j + 1.0f;
		}
		i = i + 1.0f;
	}
	G->vr_at15_high = G->vr_at15_high + G->ar_sc_high;
	// dprint(sprintf("arena: t15 seed %g picks %s %s %s ... (%g up high)\n", xSeed, vtos(vr_at15_pick[xRow * AR_T15_PICKS]),
	bi::vtos (game::at (G->vr_at15_pick, ((xRow * 6.0f) * 3.0f) / 3.0f));
	// vtos(vr_at15_pick[xRow * AR_T15_PICKS + 1]), vtos(vr_at15_pick[xRow * AR_T15_PICKS + 2]), ar_sc_high));
	F (OFS_PARM0) = (((xRow * 6.0f) + 1.0f) * 3.0f) / 3.0f;
	t0 = F (OFS_RETURN);
	QSETV (OFS_RETURN, game::at (G->vr_at15_pick, F (OFS_PARM0)));
	bi::vtos (QV (OFS_RETURN));
	F (OFS_PARM0) = (((xRow * 6.0f) + 2.0f) * 3.0f) / 3.0f;
	float t1 = F (OFS_RETURN);
	QSETV (OFS_RETURN, game::at (G->vr_at15_pick, F (OFS_PARM0)));
	bi::dprint (bi::sprintf (QS ("arena: t15 seed %g picks %s %s %s ... (%g up high)\n"),
	                         xSeed,
	                         t0,
	                         t1,
	                         bi::vtos (QV (OFS_RETURN)).bits (),
	                         G->ar_sc_high));
}

// vr_arena_test.qc:2981
float VR_AT15_OnPlace (glm::vec3 f)
{
	QCPP_FN (VR_AT15_OnPlace);
	float k = 0.0f;
	while (frame.turn () && (k < G->ar_nav_n))
	{
		glm::vec3 v0 = bi::navplace (k) - glm::vec3 (0.0f, 0.0f, 24.0f);
		glm::vec3 d = v0 - f;
		if (qbi::fabs (d.z) < 24.0f && qbi::vlen (d - (d.z * glm::vec3 (0.0f, 0.0f, 1.0f))) < 40.0f)
		{
			return 1.0f;
		}
		k = k + 1.0f;
	}
	return 0.0f;
}

// vr_arena_test.qc:2992
void VR_AT15_Places ()
{
	QCPP_FN (VR_AT15_Places);
	float t4 = F (87717); // (read before written on a path: the VM's slot)
	glm::vec3 v0 = QV (77522); // (read before written on a path: the VM's slot)
	float bad = 0.0f;
	float top = 0.0f;
	float k = 0.0f;
	while (frame.turn ())
	{
		v0.x = k < G->ar_nav_n;
		if (!QI (v0.x))
			break;
		glm::vec3 o = bi::navplace (k);
		bi::tracebox (o, qk::VEC_HULL_MIN, qk::VEC_HULL_MAX, o, 1.0f, G->world);
		float inside = G->trace_startsolid;
		// (his box stands on it: on a stair's edge too)
		bi::tracebox (o, qk::VEC_HULL_MIN, qk::VEC_HULL_MAX, o - glm::vec3 (0.0f, 0.0f, 4.0f), 1.0f, G->world);
		v0.x = G->trace_fraction < 1.0f;
		t4 = !G->trace_startsolid;
		float floored = v0.x && t4;
		v0.x = !floored;
		v0.x = inside || v0.x;
		if (QI (v0.x))
		{
			v0.x = bad < 4.0f;
			if (QI (v0.x))
			{
				bi::dprint (
				    bi::sprintf (QS ("arena: t15 bad place %s: inside %g floor %g\n"), bi::vtos (o).bits (), inside, floored));
			}
			bad = bad + 1.0f;
		}
		else
		{
			v0.x = o.z - 24.0f;
			v0.x = v0.x > top;
			if (QI (v0.x))
			{
				top = o.z - 24.0f;
			}
		}
		k = k + 1.0f;
	}
	bi::dprint (bi::sprintf (QS ("arena: t15 %g walkable places (%g high), %g bad, highest floor %g\n"),
	                         G->ar_nav_n,
	                         G->ar_nav_hi_n,
	                         bad,
	                         top));
	v0.x = G->ar_nav_n >= 300.0f;
	bi::sprintf (QS ("the arena's walkable places found (%g)"), G->ar_nav_n);
	qc::VR_AT_Check (v0.x, Str (QI (F (OFS_RETURN))));
	qc::VR_AT_Check (float (G->ar_nav_n < qk::AR_NAV_MAX), QS ("the walk ended before its cap"));
	v0.x = bad == 0.0f;
	bi::sprintf (QS ("every walkable place has the player's room and floor under it (%g not)"), bad);
	qc::VR_AT_Check (v0.x, Str (QI (F (OFS_RETURN))));
	v0.x = G->ar_nav_hi_n >= 20.0f;
	bi::sprintf (QS ("the high places are walked to (%g)"), G->ar_nav_hi_n);
	qc::VR_AT_Check (v0.x, Str (QI (F (OFS_RETURN))));
	v0.x = top >= 250.0f;
	bi::sprintf (QS ("the tower tops and the wall walk are among them (highest %g)"), top);
	qc::VR_AT_Check (v0.x, Str (QI (F (OFS_RETURN))));
	float covers = 0.0f;
	k = 0.0f;
	while (frame.turn ())
	{
		v0.x = k < G->ar_nav_n;
		if (!QI (v0.x))
			break;
		glm::vec3 c = bi::navplace (k);
		float a = 0.0f;
		while (frame.turn ())
		{
			v0.x = a < 8.0f;
			if (!QI (v0.x))
				break;
			glm::vec3 m = glm::vec3 (0.0f, 0.0f, 0.0f);
			// (45 deg)
			v0.x = 512.0f * qbi::cos (a * 0.785398006f);
			m.x = 8.0f * qbi::rint (v0.x / 8.0f);
			v0.x = 512.0f * qbi::sin (a * 0.785398006f);
			m.y = 8.0f * qbi::rint (v0.x / 8.0f);
			v0.x = qbi::fabs (c.x - m.x) < 48.0f;
			if (QI (v0.x))
			{
				t4 = qbi::fabs (c.y - m.y) < 48.0f;
			}
			v0.x = v0.x && t4;
			if (QI (v0.x))
			{
				t4 = (c.z - 24.0f) > 40.0f;
			}
			v0.x = v0.x && t4;
			if (QI (v0.x))
			{
				t4 = (c.z - 24.0f) < 60.0f;
			}
			v0.x = v0.x && t4;
			if (QI (v0.x))
			{
				v0.x = covers < 4.0f;
				if (QI (v0.x))
				{
					bi::dprint (bi::sprintf (QS ("arena: t15 a place on a cover's top %s\n"), bi::vtos (c).bits ()));
				}
				covers = covers + 1.0f;
			}
			a = a + 1.0f;
		}
		k = k + 1.0f;
	}
	v0.x = covers == 0.0f;
	bi::sprintf (QS ("no place on top of a 48-high cover (%g)"), covers);
	qc::VR_AT_Check (v0.x, Str (QI (F (OFS_RETURN))));
	G->vr_at15_high = 0.0f;
	qc::VR_AT15_Picks (3.0f, 0.0f);
	qc::VR_AT15_Picks (11.0f, 1.0f);
	qc::VR_AT15_Picks (29.0f, 2.0f);
	float same = 0.0f;
	// for(k = 0; k < AR_T15_PICKS; k++)
	k = 0.0f;
	while (frame.turn ())
	{
		v0.x = k < 6.0f;
		if (!QI (v0.x))
			break;
		// if(vlen(vr_at15_pick[k] - vr_at15_pick[AR_T15_PICKS + k]) < 1) { same = same + 1; }
		v0.x = k * 3.0f;
		QSETV (OFS_RETURN, game::at (G->vr_at15_pick, v0.x / 3.0f));
		v0.x = 6.0f + k;
		v0.x = v0.x * 3.0f;
		F (OFS_PARM0) = v0.x / 3.0f;
		v0.x = F (OFS_RETURN);
		QSETV (OFS_RETURN, game::at (G->vr_at15_pick, F (OFS_PARM0)));
		v0.x = qbi::vlen (v0 - QV (OFS_RETURN)) < 1.0f;
		if (QI (v0.x))
		{
			same = same + 1.0f;
		}
		// if(vlen(vr_at15_pick[k] - vr_at15_pick[2 * AR_T15_PICKS + k]) < 1) { same = same + 1; }
		v0.x = k * 3.0f;
		QSETV (OFS_RETURN, game::at (G->vr_at15_pick, v0.x / 3.0f));
		v0.x = 12.0f + k;
		v0.x = v0.x * 3.0f;
		F (OFS_PARM0) = v0.x / 3.0f;
		v0.x = F (OFS_RETURN);
		QSETV (OFS_RETURN, game::at (G->vr_at15_pick, F (OFS_PARM0)));
		v0.x = qbi::vlen (v0 - QV (OFS_RETURN)) < 1.0f;
		if (QI (v0.x))
		{
			same = same + 1.0f;
		}
		k = k + 1.0f;
	}
	v0.x = same <= 2.0f;
	bi::sprintf (QS ("the picks differ seed to seed (%g of 12 the same)"), same);
	qc::VR_AT_Check (v0.x, Str (QI (F (OFS_RETURN))));
	v0.x = G->vr_at15_high > 0.0f;
	bi::sprintf (QS ("some picks land up high (%g of 18)"), G->vr_at15_high);
	qc::VR_AT_Check (v0.x, Str (QI (F (OFS_RETURN))));
	glm::vec3 first = G->vr_at15_pick[0];
	glm::vec3 second = G->vr_at15_pick[1];
	qc::VR_AT15_Picks (3.0f, 1.0f);
	// VR_AT_Check(vlen(vr_at15_pick[AR_T15_PICKS] - first) < 1 && vlen(vr_at15_pick[AR_T15_PICKS + 1] - second) < 1,
	v0.x = qbi::vlen (G->vr_at15_pick[6] - first) < 1.0f;
	if (QI (v0.x))
	{
		t4 = qbi::vlen (G->vr_at15_pick[7] - second) < 1.0f;
	}
	qc::VR_AT_Check (float (v0.x && t4), QS ("the same seed picks the same places"));
	bi::cvar_set (QS ("vr_arena_seed"), QS ("7"));
}

// vr_arena_test.qc:3061
void VR_AT15_Clear ()
{
	QCPP_FN (VR_AT15_Clear);
	float t0;
	int t2 = I (87717); // (read before written on a path: the VM's slot)
	float total = 0.0f;
	float shards = 0.0f;
	float kits = 0.0f;
	float bad = 0.0f;
	glm::vec3 one = glm::vec3 (0.0f, 0.0f, 0.0f);
	int e = bi::findflags (G->world, fld::ar_drop, 3.0f).ofs ();
	while (frame.turn () && e)
	{
		t0 = E (e)->ar_drop_wave == G->vr_at15_from;
		if (QI (t0))
		{
			t2 = QI (QCPP_SNE (E (e)->model, QS ("")));
		}
		if (t0 && QF (t2))
		{
			total = total + 1.0f;
			if (QCPP_SEQ (E (e)->classname, QS ("item_armor_shard")))
			{
				shards = shards + 1.0f;
			}
			if (E (e)->ar_drop == 1.0f)
			{
				kits = kits + 1.0f;
			}
			glm::vec3 c = E (e)->origin + (0.5f * (E (e)->mins + E (e)->maxs));
			c.z = E (e)->origin.z + E (e)->mins.z;
			if (total == 1.0f)
			{
				one = c;
			}
			bi::tracebox (E (e)->origin, E (e)->mins, E (e)->maxs, E (e)->origin, 1.0f, G->world);
			float inside = G->trace_startsolid;
			bi::traceline (c + glm::vec3 (0.0f, 0.0f, 4.0f), c - glm::vec3 (0.0f, 0.0f, 12.0f), 1.0f, G->world);
			float floored = G->trace_fraction < 1.0f;
			float dry = bi::pointcontents (c + glm::vec3 (0.0f, 0.0f, 8.0f)) == qk::CONTENT_EMPTY;
			float placed = qc::VR_AT15_OnPlace (c);
			t0 = (inside || (!floored)) || (!dry);
			t2 = QI (!placed);
			if (t0 || QF (t2))
			{
				bad = bad + 1.0f;
				bi::dprint (bi::sprintf (QS ("arena: t15 bad supply %s at %s: inside %g floor %g dry %g on a place %g\n"),
				                         E (e)->classname.bits (),
				                         bi::vtos (c).bits (),
				                         inside,
				                         floored,
				                         dry,
				                         placed));
			}
		}
		e = bi::findflags (Ent (e), fld::ar_drop, 3.0f).ofs ();
	}
	int line = qc::VR_ARENA_SupplyLine ().id ();
	bi::dprint (
	    bi::sprintf (QS ("arena: t15 wave %g clear: %g supplies (%g medkits, %g shards), %g on random places, %g up high, "),
	                 G->vr_at15_from,
	                 total,
	                 kits,
	                 shards,
	                 G->ar_sc_n,
	                 G->ar_sc_high));
	bi::dprint (bi::sprintf (QS ("%g bad; the line: %s\n"), bad, line));
	t0 = (shards >= 1.0f) && (shards <= 2.0f) && float (shards == G->ar_drop_shards);
	bi::sprintf (QS ("wave %g: 1 or 2 shards (%g)"), G->vr_at15_from, shards);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = (kits == G->ar_drop_health) && (kits == qc::VR_ARENA_MedkitCount (G->vr_at15_from));
	bi::sprintf (QS ("wave %g: its medkits"), G->vr_at15_from);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = total == ((G->ar_drop_health + G->ar_drop_armour) + G->ar_drop_shards);
	bi::sprintf (QS ("wave %g: every supply lies there"), G->vr_at15_from);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = G->ar_sc_n == total;
	bi::sprintf (QS ("wave %g: every supply on a random place"), G->vr_at15_from);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = bad == 0.0f;
	bi::sprintf (QS ("wave %g: every supply on a walkable place, on its floor, clear and dry"), G->vr_at15_from);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = QCPP_SNE (line, QS (""));
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_ARENA_Between ();
	}
	t0 = t0 && F (OFS_RETURN);
	bi::sprintf (QS ("wave %g: its supplies' line said"), G->vr_at15_from);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	if (G->vr_at15_n > 0.0f)
	{
		qc::VR_AT_Check (float (qbi::vlen (one - G->vr_at15_last) > 1.0f), QS ("two clears' supplies land apart"));
	}
	G->vr_at15_last = one;
}

// vr_arena_test.qc:3108
void VR_AT15_Begin ()
{
	QCPP_FN (VR_AT15_Begin);
	if (!G->ar_mgr)
	{
		F (OFS_PARM0) = 0.0f;
		I (OFS_PARM1) = QS ("test 15 needs the arena (vrarena)").id ();
		QCPP_CALL (759459, 2, game::entry<qc::VR_AT_Check>);
		qc::VR_AT_End ();
		return;
	}
	// arenafix (2026-12-04): its places are vrarena's (the tower tops and the wall walk up at 256, wave 3's supplies
	// among them); on vrtesthall with vr_arena 1 it ran and failed those two checks: one clear failure instead.
	if (QCPP_SNE (G->mapname, QS ("vrarena")))
	{
		qc::VR_AT_Check (0.0f,
		                 Str (PR_SetEngineString ("test 15 needs vrarena (its tower tops and wall walk), not this map")));
		qc::VR_AT_End ();
		return;
	}
	G->vr_at15_state = 0.0f;
	G->vr_at15_n = 0.0f;
	G->vr_at_until = G->time + 240.0f;
}

// vr_arena_test.qc:3116
void VR_AT15_Frame ()
{
	QCPP_FN (VR_AT15_Frame);
	int t1 = I (87717); // (read before written on a path: the VM's slot)
	// (the walk over the map: until it is done)
	if (G->vr_at15_state == 0.0f)
	{
		if (!QI (qc::VR_ARNAV_Ready ()))
		{
			return;
		}
		qc::VR_AT15_Places ();
		G->vr_at15_from = 3.0f;
		qc::VR_ARENA_FastForward (G->vr_at15_from);
		G->vr_at15_state = 1.0f;
		return;
	}
	// (the wave cleared by the test, a foe at a time)
	if (G->vr_at15_state == 1.0f)
	{
		if (G->ar_wave != G->vr_at15_from)
		{
			return;
		}
		if (qc::VR_ARENA_Between () != 0.0f)
		{
			G->vr_at15_state = 2.0f;
			return;
		}
		if (qc::VR_ARENA_CountAlive () > 0.0f)
		{
			qc::VR_AT_KillOne (G->ar_wave);
		}
		return;
	}
	// (its supplies settled on their floors)
	if (G->vr_at15_state == 2.0f)
	{
		int e = bi::findflags (G->world, fld::ar_drop, 3.0f).ofs ();
		while (frame.turn () && e)
		{
			float t0 = E (e)->ar_drop_wave == G->vr_at15_from;
			if (QI (t0))
			{
				t1 = QI (E (e)->think == game::Fn (fnum::PlaceItem));
			}
			if (t0 && QF (t1))
			{
				return;
			}
			e = bi::findflags (Ent (e), fld::ar_drop, 3.0f).ofs ();
		}
		qc::VR_AT15_Clear ();
		G->vr_at15_n = G->vr_at15_n + 1.0f;
		if (G->vr_at15_n >= 2.0f)
		{
			qc::VR_AT_End ();
			return;
		}
		G->vr_at15_from = G->vr_at15_from + 1.0f;
		G->vr_at15_state = 1.0f;
		return;
	}
}

// vr_arena_test.qc:3162
float VR_AT16_Marks (float xMarked)
{
	QCPP_FN (VR_AT16_Marks);
	float up = 0.0f;
	float marked = 0.0f;
	int e = bi::findflags (G->world, fld::ar_slot, G->ar_wave).ofs ();
	while (frame.turn () && e)
	{
		if (E (e)->health > 0.0f)
		{
			up = up + 1.0f;
			if (E (e)->vr_xray != 0.0f)
			{
				marked = marked + 1.0f;
			}
		}
		else if (E (e)->vr_xray != 0.0f)
		{
			marked = marked + 100.0f;
		}
		e = bi::findflags (Ent (e), fld::ar_slot, G->ar_wave).ofs ();
	}
	if (xMarked != 0.0f)
	{
		return (marked == up) && (up > 0.0f);
	}
	return marked == 0.0f;
}

// vr_arena_test.qc:3177
void VR_AT16_Begin ()
{
	QCPP_FN (VR_AT16_Begin);
	if (!G->ar_mgr)
	{
		F (OFS_PARM0) = 0.0f;
		I (OFS_PARM1) = QS ("test 16 needs the arena (vrarena)").id ();
		QCPP_CALL (759564, 2, game::entry<qc::VR_AT_Check>);
		qc::VR_AT_End ();
		return;
	}
	// (the whole wave up at once)
	bi::cvar_set (QS ("vr_arena_alive_max"), QS ("8"));
	bi::cvar_set (QS ("vr_arena_burst"), QS ("8"));
	G->vr_at16_from = 6.0f;
	qc::VR_ARENA_FastForward (G->vr_at16_from);
	G->vr_at16_state = 0.0f;
	G->vr_at16_at = 0.0f;
	G->vr_at_until = G->time + 120.0f;
}

// vr_arena_test.qc:3189
void VR_AT16_Frame ()
{
	QCPP_FN (VR_AT16_Frame);
	float t0 = G->ar_wave != G->vr_at16_from;
	if (!QI (t0))
	{
		F (OFS_RETURN) = qc::VR_ARENA_Between ();
	}
	if (t0 || F (OFS_RETURN))
	{
		return;
	}
	float alive = qc::VR_ARENA_CountAlive ();
	float left = G->ar_plan_left + alive;
	// (down to three, a foe at a time, the director's beat between blows)
	if (G->vr_at16_state == 0.0f)
	{
		if (G->time < (G->vr_at16_at + 0.600000024f))
		{
			return;
		}
		if (left > 3.0f)
		{
			if (qc::VR_AT_KillOne (G->ar_wave) != 0.0f)
			{
				G->vr_at16_at = G->time;
			}
			return;
		}
		t0 = left == 3.0f;
		bi::sprintf (QS ("three of the wave left (%g)"), left);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_AT_Check (qc::VR_AT16_Marks (0.0f), QS ("with three left no foe is marked"));
		t0 = qbi::cvar_hget (G->cvarh_vr_arena_xray_shown) == 0.0f;
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_arena_xray_shown);
		bi::sprintf (QS ("with three left none is outlined (%g)"), F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_AT_KillOne (G->ar_wave);
		G->vr_at16_at = G->time;
		G->vr_at16_state = 1.0f;
		return;
	}
	// (a fall wakes the director at once; a frame drawn since)
	if (G->time < (G->vr_at16_at + 0.600000024f))
	{
		return;
	}
	// (two left: marked, and outlined beyond a short distance)
	if (G->vr_at16_state == 1.0f)
	{
		t0 = left == 2.0f;
		bi::sprintf (QS ("two of the wave left (%g)"), left);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_AT_Check (qc::VR_AT16_Marks (1.0f), QS ("with two left every foe up is marked"));
		bi::cvar_set (QS ("vr_arena_xray_distance"), QS ("32"));
		G->vr_at16_at = G->time;
		G->vr_at16_state = 2.0f;
		return;
	}
	if (G->vr_at16_state == 2.0f)
	{
		t0 = qbi::cvar_hget (G->cvarh_vr_arena_xray_shown) == alive;
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_arena_xray_shown);
		bi::sprintf (QS ("with two left both are outlined beyond 32 (%g of %g)"), F (OFS_RETURN), alive);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		bi::cvar_set (QS ("vr_arena_xray_distance"), QS ("5000"));
		G->vr_at16_at = G->time;
		G->vr_at16_state = 3.0f;
		return;
	}
	if (G->vr_at16_state == 3.0f)
	{
		t0 = qbi::cvar_hget (G->cvarh_vr_arena_xray_shown) == 0.0f;
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_arena_xray_shown);
		bi::sprintf (QS ("none is outlined nearer than 5000 (%g)"), F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		bi::cvar_set (QS ("vr_arena_xray_distance"), QS ("32"));
		bi::cvar_set (QS ("vr_arena_xray"), QS ("0"));
		G->vr_at16_at = G->time;
		G->vr_at16_state = 4.0f;
		return;
	}
	qc::VR_AT_Check (qc::VR_AT16_Marks (0.0f), QS ("off: no foe is marked"));
	t0 = qbi::cvar_hget (G->cvarh_vr_arena_xray_shown) == 0.0f;
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_arena_xray_shown);
	bi::sprintf (QS ("off: none is outlined (%g)"), F (OFS_RETURN));
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_AT_End ();
}

// vr_arena_test.qc:3249
void VR_AT17_Wall (glm::vec3 c, glm::vec3 n, glm::vec3 lo, glm::vec3 hi, Str what)
{
	QCPP_FN (VR_AT17_Wall);
	// (the box's reach towards the wall)
	float half = hi.x * (qbi::fabs (n.x) + qbi::fabs (n.y));
	float worst = 1000.0f;
	float worstAt = 0.0f;
	float b = 0.0f;
	while (frame.turn () && (b < 8.0f))
	{
		float bottom = 1.0f;
		// over the skirting
		if (b == 1.0f)
		{
			bottom = 17.0f;
		}
		if (b == 2.0f)
		{
			bottom = 40.0f;
		}
		// over the wainscot
		if (b == 3.0f)
		{
			bottom = 81.0f;
		}
		// over the rail (where the author stood)
		if (b == 4.0f)
		{
			bottom = 97.0f;
		}
		// a sconce behind it (and an ogre still under a deck)
		if (b == 5.0f)
		{
			bottom = 100.0f;
		}
		// on a deck's level, by an upright
		if (b == 6.0f)
		{
			bottom = 257.0f;
		}
		// ... over a lamp's level
		if (b == 7.0f)
		{
			bottom = 288.0f;
		}
		glm::vec3 at = c + (glm::vec3 (0.0f, 0.0f, 1.0f) * (bottom - lo.z));
		bi::tracebox (at + (n * 128.0f), lo, hi, at, 1.0f, G->world);
		// (how far out of the wall its face stopped)
		float gap = qdot (G->trace_endpos - c, n) - half;
		if (gap < worst)
		{
			worst = gap;
			worstAt = bottom;
		}
		b = b + 1.0f;
	}
	float t0 = worst >= 15.8999996f;
	bi::vtos (c);
	bi::sprintf (QS ("%s: %s stops %g out of the wall (at %g up; want 16)"), what, F (OFS_RETURN), worst, worstAt);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
}

// vr_arena_test.qc:3274
void VR_AT17_Run ()
{
	QCPP_FN (VR_AT17_Run);
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check (0.0f, QS ("test 17 needs the arena (vrarena)"));
		return;
	}
	float i = 0.0f;
	while (frame.turn () && (i < 8.0f))
	{
		// (the middle of each wall, on the floor: its inward normal points at the centre)
		glm::vec3 c = glm::vec3 (800.0f, 0.0f, 0.0f);
		if (i == 1.0f)
		{
			c = glm::vec3 (700.0f, 700.0f, 0.0f);
		}
		if (i == 2.0f)
		{
			c = glm::vec3 (0.0f, 800.0f, 0.0f);
		}
		if (i == 3.0f)
		{
			c = glm::vec3 (-700.0f, 700.0f, 0.0f);
		}
		if (i == 4.0f)
		{
			c = glm::vec3 (-800.0f, 0.0f, 0.0f);
		}
		if (i == 5.0f)
		{
			c = glm::vec3 (-700.0f, -700.0f, 0.0f);
		}
		if (i == 6.0f)
		{
			c = glm::vec3 (0.0f, -800.0f, 0.0f);
		}
		if (i == 7.0f)
		{
			c = glm::vec3 (700.0f, -700.0f, 0.0f);
		}
		glm::vec3 n = qbi::normalize (glm::vec3 (0.0f, 0.0f, 0.0f) - c);
		qc::VR_AT17_Wall (c, n, qk::VEC_HULL_MIN, qk::VEC_HULL_MAX, QS ("a player"));
		qc::VR_AT17_Wall (c, n, qk::VEC_HULL2_MIN, qk::VEC_HULL2_MAX, QS ("an ogre"));
		bi::traceline ((c + (n * 64.0f)) + glm::vec3 (0.0f, 0.0f, 90.0f), c + glm::vec3 (0.0f, 0.0f, 90.0f), 1.0f, G->world);
		float seen = qdot (G->trace_endpos - c, n);
		float t0 = qbi::fabs (seen - 8.0f) < 0.100000001f;
		bi::vtos (c);
		bi::sprintf (QS ("a shot meets the rail itself at %s (%g out; want 8)"), F (OFS_RETURN), seen);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		i = i + 1.0f;
	}
}

// vr_arena_test.qc:3301
void VR_AT18_Check ()
{
	QCPP_FN (VR_AT18_Check);
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	qc::VR_AT_Check (float (p != G->world.ofs ()), QS ("there is a player"));
	if (!p)
	{
		return;
	}
	float total = (((((E (p)->ammo_shells + E (p)->ammo_nails) + E (p)->ammo_rockets) + E (p)->ammo_cells) +
	                E (p)->ammo_lava_nails) +
	               E (p)->ammo_multi_rockets) +
	              E (p)->ammo_plasma;
	float t0 = total == 0.0f;
	float t1 = E (p)->ammo_lava_nails + E (p)->ammo_multi_rockets;
	bi::sprintf (QS ("no ammunition at the start (shells %g, nails %g, rockets %g, cells %g, others %g)"),
	             E (p)->ammo_shells,
	             E (p)->ammo_nails,
	             E (p)->ammo_rockets,
	             E (p)->ammo_cells,
	             t1 + E (p)->ammo_plasma);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_AT_Check (float (E (p)->currentammo == 0.0f), QS ("nothing in the hands' counter"));
	// VR_AT_Check(VRGetEntWeapon(p, cVR_MainHand) == WID_FIST && VRGetEntWeapon(p, cVR_OffHand) == WID_FIST,
	qc::VR_AT_Check (float (((E (p)->weapon + (E (p)->weapon2 * 0.0f)) == WID_FIST) &&
	                        (((E (p)->weapon * 0.0f) + E (p)->weapon2) == WID_FIST)),
	                 QS ("fists in both hands"));
}

// vr_arena_test.qc:3316
void VR_AT18_Frame ()
{
	QCPP_FN (VR_AT18_Frame);
	// (the run's first frame hasn't come yet)
	if (!QI (G->ar_stripped))
	{
		return;
	}
	qc::VR_AT18_Check ();
	qc::VR_AT_End ();
}

// vr_arena_test.qc:3329
void VR_AT19_Begin ()
{
	QCPP_FN (VR_AT19_Begin);
	if (!G->ar_mgr)
	{
		F (OFS_PARM0) = 0.0f;
		I (OFS_PARM1) = QS ("test 19 needs the arena (vrarena)").id ();
		QCPP_CALL (759921, 2, game::entry<qc::VR_AT_Check>);
		qc::VR_AT_End ();
		return;
	}
	G->vr_at_until = G->time + 120.0f;
	G->vr_at_step = 0.0f;
}

// vr_arena_test.qc:3336
void VR_AT19_Frame ()
{
	QCPP_FN (VR_AT19_Frame);
	float t1 = F (87728); // (read before written on a path: the VM's slot)
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	if (G->vr_at_step == 0.0f)
	{
		if ((!G->ar_stripped) || QCPP_ENOT (p))
		{
			return;
		}
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_GODMODE));
		qc::VR_AT18_Check ();
		G->vr_at_step = 1.0f;
		return;
	}
	if (G->ar_wave < 1.0f)
	{
		return;
	}
	float t0 = G->vr_at_step == 1.0f;
	if (QI (t0))
	{
		qc::VR_AT_Check (float (G->ar_wave == 1.0f), QS ("wave 1 comes by itself"));
		G->vr_at_step = 2.0f;
	}
	int e = bi::findflags (G->world, fld::ar_slot, G->ar_wave).ofs ();
	while (frame.turn () && e)
	{
		t0 = E (e)->health > 0.0f;
		if (QI (t0))
		{
			t0 = E (e)->health + 1.0f;
			qc::T_Damage (Ent (e), Ent (p), Ent (p), t0);
		}
		e = bi::findflags (Ent (e), fld::ar_slot, G->ar_wave).ofs ();
	}
	int pack = bi::find (G->world, fld::classname, QS ("vr_wornpack")).ofs ();
	while (frame.turn ())
	{
		if (pack)
		{
			t0 = E (pack)->vr_wp_state == qk::VR_WP_DEAD;
			if (QI (t0))
			{
				t1 = E (pack)->ammo_shells + E (pack)->ammo_nails;
				t1 = t1 + E (pack)->ammo_rockets;
				t1 = (t1 + E (pack)->ammo_cells) > 0.0f;
			}
			t0 = !(t0 && t1);
		}
		t0 = QF (pack) && t0;
		if (!QI (t0))
			break;
		pack = bi::find (Ent (pack), fld::classname, QS ("vr_wornpack")).ofs ();
	}
	if (!pack)
	{
		pack = bi::nextent (G->world).ofs ();
		while (frame.turn ())
		{
			if (pack)
			{
				t0 = E (pack)->handtouch != game::Fn (fnum::BackpackTouch);
			}
			t0 = QF (pack) && t0;
			if (!QI (t0))
				break;
			pack = bi::nextent (Ent (pack)).ofs ();
		}
	}
	if (!pack)
	{
		return;
	}
	qc::VR_AT_Check (float ((((E (p)->ammo_shells + E (p)->ammo_nails) + E (p)->ammo_rockets) + E (p)->ammo_cells) == 0.0f),
	                 QS ("still none until a hand takes some"));
	int oself = G->self.ofs ();
	int oother = G->other.ofs ();
	G->self = Ent (pack);
	G->other = Ent (p);
	qc::BackpackTouch ();
	G->self = Ent (oself);
	G->other = Ent (oother);
	t0 = E (p)->ammo_shells + E (p)->ammo_nails;
	t0 = t0 + E (p)->ammo_rockets;
	t0 = (t0 + E (p)->ammo_cells) > 0.0f;
	bi::sprintf (QS ("wave %g: a fallen foe's pack gives ammunition (shells %g, nails %g, rockets %g, cells %g)"),
	             G->ar_wave,
	             E (p)->ammo_shells,
	             E (p)->ammo_nails,
	             E (p)->ammo_rockets,
	             E (p)->ammo_cells);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_AT_End ();
}

// vr_arena_test.qc:3391
void VR_AT30_Begin ()
{
	QCPP_FN (VR_AT30_Begin);
	bi::cvar_set (QS ("vr_arena_seed"), QS ("4242"));
	float sk = 0.0f;
	while (frame.turn () && (sk < 4.0f))
	{
		qc::VR_AT_SetSkill (sk);
		float w = 1.0f;
		while (frame.turn () && (w <= 30.0f))
		{
			qc::VR_ARENA_Plan (w);
			float h = G->ar_plan_n;
			float i = 0.0f;
			while (frame.turn () && (i < G->ar_plan_n))
			{
				h = qc::VR_ARENA_Mod ((h * 31.0f) + game::at (G->ar_plan_kind, i), 1000003.0f);
				float t0 = h * 31.0f;
				t0 = t0 + game::at (G->ar_plan_gun, i);
				h = qc::VR_ARENA_Mod (t0 + 1.0f, 1000003.0f);
				h = qc::VR_ARENA_Mod ((h * 31.0f) + game::at (G->ar_plan_tier, i), 1000003.0f);
				h = qc::VR_ARENA_Mod ((h * 31.0f) + game::at (G->ar_plan_boss, i), 1000003.0f);
				h = qc::VR_ARENA_Mod ((h * 31.0f) + game::at (G->ar_plan_armour, i), 1000003.0f);
				h = qc::VR_ARENA_Mod ((h * 31.0f) + game::at (G->ar_plan_amask, i), 1000003.0f);
				i = i + 1.0f;
			}
			bi::dprint (bi::sprintf (QS ("arenaplan skill %g wave %g foes %g hash %g\n"), sk, w, G->ar_plan_n, h));
			w = w + 1.0f;
		}
		sk = sk + 1.0f;
	}
	qc::VR_AT_SetSkill (1.0f);
	qc::VR_ARENA_FastForward (6.0f);
}

// vr_arena_test.qc:3420
void VR_AT30_Frame ()
{
	QCPP_FN (VR_AT30_Frame);
	if (G->ar_wave == 6.0f && (G->ar_plan_n - G->ar_plan_left) >= 3.0f)
	{
		qc::VR_AT_Check (1.0f, QS ("wave 6's first foes in"));
		qc::VR_AT_End ();
	}
}

// vr_arena_test.qc:3434
void VR_AT31_Run ()
{
	QCPP_FN (VR_AT31_Run);
	float t0 = (G->ar_preset_n == 3.0f) && (G->vr_ar_preset_skipped == 0.0f) && (G->vr_ar_preset_foes == 8.0f);
	bi::sprintf (QS ("the preset's waves %g, skipped %g, foes %g"), G->ar_preset_n, G->vr_ar_preset_skipped, G->vr_ar_preset_foes);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_ARENA_Plan (1.0f);
	t0 = (G->ar_plan_n == 3.0f) && (G->ar_plan_kind[0] == qk::AR_SP_GRUNT) && (G->ar_plan_kind[1] == qk::AR_SP_GRUNT) &&
	     (G->ar_plan_kind[2] == qk::AR_SP_ZOMBIE);
	bi::sprintf (QS ("wave 1: two grunts and a zombie (%g foes)"), G->ar_plan_n);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = (G->ar_plan_gun[0] == WID_NAILGUN) && (G->ar_plan_armour[0] == 1.0f) && (G->ar_plan_amask[0] == 3.0f) &&
	     (G->ar_plan_at[0] == 0.0f) && (G->ar_plan_at[2] == 1.0f);
	// sprintf("wave 1: a grunt's nailgun %g, green %g, chest and helmet %g; the zombie's delay %g", ar_plan_gun[0], ar_plan_armour[0], ar_plan_amask[0], ar_plan_at[2]
	bi::sprintf (QS ("wave 1: a grunt's nailgun %g, green %g, chest and helmet %g; the zombie's delay %g"),
	             G->ar_plan_gun[0],
	             G->ar_plan_armour[0],
	             G->ar_plan_amask[0],
	             G->ar_plan_at[2]);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_ARENA_Plan (2.0f);
	t0 = (G->ar_plan_n == 4.0f) && (G->ar_plan_kind[0] == qk::AR_SP_ENFORCER) && (G->ar_plan_gun[0] == qk::AR_FIST) &&
	     (G->ar_plan_armour[0] == 3.0f);
	bool t1 = G->ar_plan_amask[0] == 1023.0f;
	t0 = t0 && t1;
	if (QI (t0))
	{
		// ar_plan_infect[0] == VR_Infect_ByName("shambler"), sprintf("wave 2: the enforcer: fists %g, red %g, full %g, infected %g", ar_plan_gun[0], ar_plan_armour[0], ar
		F (OFS_RETURN) = qc::VR_Infect_ByName (QS ("shambler"));
		t1 = G->ar_plan_infect[0] == F (OFS_RETURN);
	}
	t0 = t0 && t1;
	bi::sprintf (QS ("wave 2: the enforcer: fists %g, red %g, full %g, infected %g"),
	             G->ar_plan_gun[0],
	             G->ar_plan_armour[0],
	             G->ar_plan_amask[0],
	             G->ar_plan_infect[0]);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_AT_Check (float ((G->ar_plan_kind[1] == qk::AR_SP_PGRUNT) && (G->ar_plan_kind[2] == qk::AR_SP_PGRUNT) &&
	                        (G->ar_plan_armour[1] == 0.0f)),
	                 QS ("wave 2: two of id's grunts"));
	// VR_AT_Check(ar_plan_kind[3] == AR_SP_AKNIGHT && ar_plan_gun[3] == WID_AXE && ar_plan_gun2[3] == WID_AXE && ar_plan_boss[3] == 1 && ar_plan_armour[3] == 2,
	t0 = (G->ar_plan_kind[3] == qk::AR_SP_AKNIGHT) && (G->ar_plan_gun[3] == 2.0f) && (G->ar_plan_gun2[3] == 2.0f) &&
	     (G->ar_plan_boss[3] == 1.0f) && (G->ar_plan_armour[3] == 2.0f);
	bi::sprintf (QS ("wave 2: the armed knight: axes %g %g, boss %g, yellow %g"),
	             G->ar_plan_gun[3],
	             G->ar_plan_gun2[3],
	             G->ar_plan_boss[3],
	             G->ar_plan_armour[3]);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_AT_Check(VR_ARENA_IsBossWave(2) && !VR_ARENA_IsBossWave(1) && !VR_ARENA_IsBossWave(3) && VR_ARENA_BossName(2) == "armed_knight", "the boss waves are the ones
	qc::VR_AT_Check (float (qc::VR_ARENA_IsBossWave (2.0f) && !qc::VR_ARENA_IsBossWave (1.0f) &&
	                        !qc::VR_ARENA_IsBossWave (3.0f) && QCPP_SEQ (qc::VR_ARENA_BossName (2.0f), QS ("armed_knight"))),
	                 QS ("the boss waves are the ones with a boss"));
	qc::VR_ARENA_Plan (3.0f);
	qc::VR_AT_Check (float ((G->ar_plan_n == 1.0f) && (G->ar_plan_kind[0] == qk::AR_SP_DOG)), QS ("wave 3: a dog"));
	qc::VR_ARENA_Plan (7.0f);
	qc::VR_AT_Check (float ((G->ar_plan_n == 1.0f) && (G->ar_plan_kind[0] == qk::AR_SP_DOG)),
	                 QS ("past its end: its last wave"));
	qc::VR_AT_Check (float (bi::stof (bi::arenawavesfield (1.0f, -1.0f, 1.0f)) == 3.0f), QS ("wave 2's pool"));
}

// vr_arena_test.qc:3466
float VR_AT32_ClassRow (Str xClass)
{
	QCPP_FN (VR_AT32_ClassRow);
	// for(i = 0; i < VR_WAVE_KINDS_N; i++) { if(VR_WAVE_KINDS[i].classname == xClass) { return i; } }
	float i = 0.0f;
	while (frame.turn () && (i < 15.0f))
	{
		if (QCPP_SEQ (I (g::VR_WAVE_KINDS_ + game::arrayIndex ((i * 4.0f) + 1.0f, 60)), xClass))
		{
			return i;
		}
		i = i + 1.0f;
	}
	return -1.0f;
}

// vr_arena_test.qc:3473
void VR_AT32_Begin ()
{
	QCPP_FN (VR_AT32_Begin);
	G->vr_at_until = G->time + 400.0f;
	G->at32_wave = 0.0f;
	G->at32_checked = 0.0f;
	G->at32_waves_done = 0.0f;
	G->at32_rose = 0.0f;
	G->at32_riser = G->world;
	qc::VR_ARENA_FastForward (1.0f);
}

// vr_arena_test.qc:3484
void VR_AT32_Frame ()
{
	QCPP_FN (VR_AT32_Frame);
	float t1;
	float i, ternary, t0;
	if (G->ar_preset_over != 0.0f)
	{
		t0 = (G->at32_waves_done == 3.0f) && (G->at32_rose == 1.0f);
		bi::sprintf (QS ("all three waves came, one riser (%g, %g); ARENA CLEARED"), G->at32_waves_done, G->at32_rose);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_AT_End ();
		return;
	}
	t0 = G->ar_wave <= 0.0f;
	if (!QI (t0))
	{
		F (OFS_RETURN) = qc::VR_ARENA_Between ();
	}
	if (t0 || F (OFS_RETURN))
	{
		return;
	}
	if (G->ar_wave != G->at32_wave)
	{
		G->at32_wave = G->ar_wave;
		G->at32_checked = 0.0f;
		i = 0.0f;
		while (frame.turn () && (i < 7.0f))
		{
			game::ref (G->at32_plan, i) = 0.0f;
			game::ref (G->at32_seen, i) = 0.0f;
			i = i + 1.0f;
		}
		i = 0.0f;
		while (frame.turn () && (i < G->ar_plan_n))
		{
			float armed = qc::VR_ARENA_ArmedRow (game::at (G->ar_plan_kind, i)) >= 0.0f;
			t0 = qc::VR_AT32_ClassRow (Str (QI (qc::VR_ARENA_ClassName (game::at (G->ar_plan_kind, i)).bits ()))) + 1.0f;
			G->at32_plan[0] = G->at32_plan[0] + t0;
			if (armed != 0.0f)
			{
				ternary = game::at (G->ar_plan_gun, i) + 2.0f;
			}
			else
			{
				ternary = 0.0f;
			}
			G->at32_plan[1] = G->at32_plan[1] + ternary;
			G->at32_plan[2] = G->at32_plan[2] + float (game::at (G->ar_plan_gun2, i) > 0.0f);
			G->at32_plan[3] = G->at32_plan[3] + game::at (G->ar_plan_armour, i);
			G->at32_plan[4] = G->at32_plan[4] + game::at (G->ar_plan_amask, i);
			G->at32_plan[5] = G->at32_plan[5] + game::at (G->ar_plan_infect, i);
			G->at32_plan[6] = G->at32_plan[6] + float (game::at (G->ar_plan_boss, i) > 0.0f);
			i = i + 1.0f;
		}
	}
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	int e = bi::findflags (G->world, fld::ar_slot, G->ar_wave).ofs ();
	while (frame.turn () && e)
	{
		int next = bi::findflags (Ent (e), fld::ar_slot, G->ar_wave).ofs ();
		t0 = E (e)->ar_slot == G->ar_wave && E (e)->health > 0.0f;
		t1 = E (e)->takedamage;
		if (t0 && t1)
		{
			if (e == G->at32_riser.ofs ())
			{
				G->at32_riser = G->world;
				qc::T_Damage (Ent (e), Ent (p), Ent (p), 100000.0f);
				qc::VR_AT_Check (float (E (e)->ar_slot == (0.0f - G->ar_wave)), QS ("the riser's fall is the kill"));
			}
			else
			{
				t0 = qc::VR_AT32_ClassRow (E (e)->classname) + 1.0f;
				G->at32_seen[0] = G->at32_seen[0] + t0;
				G->at32_seen[1] = G->at32_seen[1] + (E (e)->vr_ag != 0.0f ? E (e)->vr_ag_code + 2.0f : 0.0f);
				G->at32_seen[2] = G->at32_seen[2] + (E (e)->vr_ag_prop2 != G->world);
				G->at32_seen[3] = G->at32_seen[3] + E (e)->vr_ar_type;
				G->at32_seen[4] = G->at32_seen[4] + E (e)->vr_ar_mask;
				G->at32_seen[5] = G->at32_seen[5] + E (e)->vr_mg3_infected;
				G->at32_seen[6] = G->at32_seen[6] + (E (e)->ar_tier >= qk::AR_BOSS_MARK);
				if (QCPP_SEQ (E (e)->classname, QS ("monster_zombie")))
				{
					t0 = G->time >= (G->ar_wave_at + 1.0f);
					t1 = G->time - G->ar_wave_at;
					bi::sprintf (QS ("a delayed entry waits: in at %g s"), t1);
					qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
				}
				float kills = G->ar_wave_kills;
				float was = E (e)->vr_mg3_infected;
				float tries = 0.0f;
				while (frame.turn ())
				{
					t0 = tries < 6.0f;
					if (QI (t0))
					{
						t1 = E (e)->health > 0.0f;
					}
					t0 = t0 && t1;
					if (QI (t0))
					{
						t1 = E (e)->vr_mg3_infected == was;
					}
					if (!(t0 && t1))
						break;
					qc::T_Damage (Ent (e), Ent (p), Ent (p), 100000.0f);
					tries = tries + 1.0f;
				}
				if (was != 0.0f)
				{
					G->at32_rose = G->at32_rose + 1.0f;
					G->at32_riser = Ent (e);
					t0 = ((E (e)->health > 0.0f) && QCPP_SEQ (E (e)->classname, QS ("monster_shambler"))) &&
					     E (e)->ar_slot == G->ar_wave && (G->ar_wave_kills == kills) && !E (e)->vr_ag;
					bi::sprintf (QS ("the infected enforcer rose a shambler, the same foe, no kill yet (%s health %g slot %g kills %g)"),
					             E (e)->classname.bits (),
					             E (e)->health,
					             E (e)->ar_slot,
					             G->ar_wave_kills);
					qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
					qc::VR_AT_Check (float (qc::VR_ARENA_CountAlive () >= 1.0f), QS ("the wave waits for the riser"));
				}
				else
				{
					tries = 0.0f;
					while (frame.turn ())
					{
						t0 = tries < 6.0f;
						if (QI (t0))
						{
							t1 = E (e)->health > 0.0f;
						}
						if (!(t0 && t1))
							break;
						qc::T_Damage (Ent (e), Ent (p), Ent (p), 100000.0f);
						tries = tries + 1.0f;
					}
				}
			}
		}
		e = next;
	}
	t1 = G->ar_plan_left == 0.0f;
	if ((!G->at32_checked) && t1 && (qc::VR_ARENA_CountAlive () == 0.0f) && (G->ar_wave_kills == G->ar_plan_n))
	{
		G->at32_checked = 1.0f;
		G->at32_waves_done = G->at32_waves_done + 1.0f;
		i = 0.0f;
		while (frame.turn () && (i < 7.0f))
		{
			t0 = game::at (G->at32_plan, i);
			t0 = t0 == game::at (G->at32_seen, i);
			t1 = game::at (G->at32_seen, i);
			F (OFS_RETURN) = game::at (G->at32_plan, i);
			bi::sprintf (QS ("wave %g came as written: field %g: %g, written %g"), G->ar_wave, i, t1, F (OFS_RETURN));
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
			i = i + 1.0f;
		}
		t0 = G->ar_wave_kills == G->ar_plan_n;
		bi::sprintf (QS ("wave %g: %g kills, %g foes"), G->ar_wave, G->ar_wave_kills, G->ar_plan_n);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	}
}

// vr_arena_test.qc:3570
void VR_AT33_Run ()
{
	QCPP_FN (VR_AT33_Run);
	float t0 = (G->ar_preset_n == 1.0f) && (G->vr_ar_preset_skipped == 6.0f) && (G->vr_ar_preset_foes == 1.0f);
	bi::sprintf (QS ("the bad preset still plays: waves %g, skipped %g, foes %g"),
	             G->ar_preset_n,
	             G->vr_ar_preset_skipped,
	             G->vr_ar_preset_foes);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_ARENA_Plan (1.0f);
	t0 = (G->ar_plan_n == 1.0f) && (G->ar_plan_kind[0] == qk::AR_SP_DOG);
	bi::sprintf (QS ("only what it can make: a dog (%g foes)"), G->ar_plan_n);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
}

// vr_arena_test.qc:3578
void VR_AT34_Run ()
{
	QCPP_FN (VR_AT34_Run);
	float t0 = !bi::isarenamap (G->mapname) && (G->ar_mgr != G->world);
	bi::sprintf (QS ("%s runs the arena: its name is assigned"), G->mapname);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = G->ar_preset_n == 1.0f;
	bi::sprintf (QS ("its preset loaded (%g waves)"), G->ar_preset_n);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_ARENA_Plan (1.0f);
	qc::VR_AT_Check (float ((G->ar_plan_n == 3.0f) && (G->ar_plan_kind[2] == qk::AR_SP_ZOMBIE)),
	                 QS ("its first wave as written"));
}

// vr_arena_test.qc:3602
Ent VR_AT35_Block (glm::vec3 xLo, glm::vec3 xHi)
{
	QCPP_FN (VR_AT35_Block);
	int b = bi::spawn ().ofs ();
	Ent (b).set (&qfields::classname, QS ("vr_at35_block"));
	Ent (b).set (&qfields::solid, qk::SOLID_BBOX);
	Ent (b).set (&qfields::movetype, qk::MOVETYPE_NONE);
	bi::setorigin (Ent (b), glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::setsize (Ent (b), xLo, xHi);
	return Ent (b);
}

// vr_arena_test.qc:3613
void VR_AT35_Spawn ()
{
	QCPP_FN (VR_AT35_Spawn);
	float ternary;
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_angle.y);
	int oself = G->self.ofs ();
	G->self = Ent (bi::spawn ().ofs ());
	G->at35_m = G->self;
	bi::setorigin (G->self, (E (p)->origin + (G->v_forward * 200.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f));
	glm::vec3 v0 = glm::vec3 (0.0f, 1.0f, 0.0f) * (E (p)->v_angle.y + 180.0f);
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
	game::self ().set (&qfields::vr_mg3_infected, G->at35_row);
	qc::VR_Infect_Precache (G->at35_row);
	if (G->at35_kind == qk::VR_AM_GRUNT)
	{
		qc::monster_vr_grunt ();
	}
	else if (G->at35_kind == qk::VR_AM_ENFORCER)
	{
		qc::monster_vr_enforcer ();
	}
	else if (G->at35_kind == qk::VR_AM_KNIGHT)
	{
		qc::monster_vr_knight ();
	}
	else
	{
		qc::monster_vr_hknight ();
	}
	G->self = Ent (oself);
	G->at35_state = 1.0f;
}

// vr_arena_test.qc:3633
void VR_AT35_Next ()
{
	QCPP_FN (VR_AT35_Next);
	if (G->at35_m)
	{
		bi::remove (G->at35_m);
	}
	if (G->at35_b1)
	{
		bi::remove (G->at35_b1);
	}
	if (G->at35_b2)
	{
		bi::remove (G->at35_b2);
	}
	G->at35_m = G->world;
	G->at35_b1 = G->world;
	G->at35_b2 = G->world;
	G->at35_room = G->at35_room + 1.0f;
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
	G->at35_state = 0.0f;
}

// vr_arena_test.qc:3647
void VR_AT35_Begin ()
{
	QCPP_FN (VR_AT35_Begin);
	G->vr_at_until = G->time + 600.0f;
	// (no waves)
	G->ar_mgr.set (&qfields::think, game::Fn (fnum::SUB_Null));
	G->ar_mgr.set (&qfields::nextthink, 0.0f);
	G->at35_kind = 0.0f;
	G->at35_row = 1.0f;
	G->at35_room = 0.0f;
	G->at35_state = 0.0f;
	G->at35_m = G->world;
}

// vr_arena_test.qc:3659
void VR_AT35_Frame ()
{
	QCPP_FN (VR_AT35_Frame);
	float t0;
	if (G->at35_kind >= qk::VR_AM_COUNT)
	{
		qc::VR_AT_End ();
		return;
	}
	if (G->at35_state == 0.0f)
	{
		qc::VR_AT35_Spawn ();
		return;
	}
	int m = G->at35_m.ofs ();
	// string what = sprintf("armed kind %g row %s room %g", at35_kind, VR_INFECT_ROWS[at35_row].name, at35_room);
	I (OFS_RETURN) = I (g::VR_INFECT_ROWS_ + game::arrayIndex (G->at35_row * 6.0f, 60));
	int what = bi::sprintf (QS ("armed kind %g row %s room %g"), G->at35_kind, F (OFS_RETURN), G->at35_room).id ();
	if (G->at35_state == 1.0f)
	{
		// (its own start's think)
		if (!QI (E (m)->takedamage))
		{
			return;
		}
		// (after its own start's roll for the skill)
		qc::VR_AgArmor_Give (Ent (m), 1.0f, 1023.0f);
		glm::vec3 o = E (m)->origin;
		if (G->at35_room == 1.0f)
		{
			G->at35_b1 = qc::VR_AT35_Block (o + glm::vec3 (20.0f, -400.0f, -60.0f), o + glm::vec3 (400.0f, 400.0f, 300.0f));
			G->at35_b2 = qc::VR_AT35_Block (o + glm::vec3 (-400.0f, -400.0f, -60.0f),
			                                o + glm::vec3 (-20.0f, 400.0f, 300.0f));
		}
		else if (G->at35_room == 2.0f)
		{
			G->at35_b1 = qc::VR_AT35_Block (o + glm::vec3 (-140.0f, -140.0f, -60.0f),
			                                o + glm::vec3 (140.0f, 140.0f, 300.0f));
		}
		G->at35_kills = G->killed_monsters;
		G->at35_drops = G->vr_mg3_infected_drops;
		int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
		t0 = (E (m)->vr_ag != 0.0f) && (E (m)->vr_ar_type == 1.0f);
		bi::sprintf (QS ("%s: armed and armoured (armed %g, type %g)"), what, E (m)->vr_ag, E (m)->vr_ar_type);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::T_Damage (Ent (m), Ent (p), Ent (p), 100000.0f);
		float tries = 0.0f;
		while (frame.turn ())
		{
			float t1 = E (m)->vr_mg3_infected;
			if (!((tries < 6.0f) && t1))
				break;
			qc::T_Damage (Ent (m), Ent (p), Ent (p), 100000.0f);
			tries = tries + 1.0f;
		}
		t0 = (G->vr_mg3_infected_drops == (G->at35_drops + 1.0f)) && (E (m)->vr_ag == 0.0f) &&
		     (E (m)->vr_ag_prop == G->world) && (E (m)->vr_hum_look == 0.0f);
		bi::sprintf (QS ("%s: his weapon fell, the armed layer gone (look %g)"), what, E (m)->vr_hum_look);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = (E (m)->vr_ar_type == 0.0f) && (E (m)->vr_ar_mask == 0.0f);
		bi::sprintf (QS ("%s: his plates shed"), what);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		if (G->at35_room == 2.0f)
		{
			// VR_AT_Check(m.health <= 0 && killed_monsters == at35_kills + 1, sprintf("%s: no room: he doesn't rise, counted (health %g, kills +%g)", what, m.health, killed_m
			t0 = (E (m)->health <= 0.0f) && (G->killed_monsters == (G->at35_kills + 1.0f));
			bi::sprintf (QS ("%s: no room: he doesn't rise, counted (health %g, kills +%g)"),
			             what,
			             E (m)->health,
			             G->killed_monsters - G->at35_kills);
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
			// (his body's the game's now: gibbed, it goes on its own)
			G->at35_m = Ent (QCPP_SEQ (E (m)->classname, QS ("")) ? G->world.ofs () : G->world.ofs ());
			qc::VR_AT35_Next ();
			return;
		}
		// string want = VR_INFECT_ROWS[at35_row].classname;
		int want = I (g::VR_INFECT_ROWS_ + game::arrayIndex ((G->at35_row * 6.0f) + 1.0f, 60));
		if ((G->at35_room == 1.0f) && (QCPP_SEQ (want, QS ("monster_ogre")) || QCPP_SEQ (want, QS ("monster_shambler")) ||
		                               QCPP_SEQ (want, QS ("monster_shalrath"))))
		{
			want = QS ("monster_zombie").id ();
		}
		// VR_AT_Check(m.classname == want && m.health > 0 && killed_monsters == at35_kills, sprintf("%s: rose as %s (%s, health %g, kills +%g)", what, want, m.classname,
		t0 = QCPP_SEQ (E (m)->classname, want) && (E (m)->health > 0.0f) && (G->killed_monsters == G->at35_kills);
		bi::sprintf (QS ("%s: rose as %s (%s, health %g, kills +%g)"),
		             what,
		             want,
		             E (m)->classname.bits (),
		             E (m)->health,
		             G->killed_monsters - G->at35_kills);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		G->at35_state = 2.0f;
		G->at35_at = G->time + 0.200000003f;
		return;
	}
	if (G->time < G->at35_at)
	{
		return;
	}
	// VR_AT_Check(m.classname != "" && m.health > 0 && (m.solid == SOLID_SLIDEBOX || m.vr_knockdown) && m.takedamage && m.nextthink > time - 0.2, sprintf("%s: up and
	t0 = ((QCPP_SNE (E (m)->classname, QS ("")) && (E (m)->health > 0.0f)) &&
	      ((E (m)->solid == qk::SOLID_SLIDEBOX) || E (m)->vr_knockdown) && E (m)->takedamage) &&
	     E (m)->nextthink > (G->time - 0.200000003f);
	bi::sprintf (QS ("%s: up and running a moment later (%s health %g solid %g dmg %g frame %g)"),
	             what,
	             E (m)->classname.bits (),
	             E (m)->health,
	             E (m)->solid,
	             E (m)->takedamage,
	             E (m)->frame);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_AT35_Next ();
}

// vr_arena_test.qc:3746
float VR_AT36_Kind (float xKind)
{
	QCPP_FN (VR_AT36_Kind);
	if (xKind == 0.0f)
	{
		return qk::AR_SP_GRUNT;
	}
	if (xKind == 1.0f)
	{
		return qk::AR_SP_KNIGHT;
	}
	if (xKind == 2.0f)
	{
		return qk::AR_SP_OGRE;
	}
	return qk::AR_SP_DOG;
}

// vr_arena_test.qc:3755
glm::vec3 VR_AT36_Floor (float xSlot)
{
	const FnFrame frame (fnum::VR_AT36_Floor);
	float ternary_77507;
	glm::vec3 ternary, v0;
	if (xSlot < 4.0f)
	{
		ternary = glm::vec3 (600.0f, 200.0f, 0.0f);
	}
	else
	{
		ternary = glm::vec3 (230.0f, 230.0f, 0.0f);
	}
	glm::vec3 v = ternary;
	if (xSlot < 4.0f)
	{
		ternary_77507 = xSlot;
	}
	else
	{
		ternary_77507 = xSlot - 4.0f;
	}
	float k = ternary_77507;
	if (k == 1.0f)
	{
		v0.x = 0.0f - v.y;
		v0.y = v.x;
		v0.z = 0.0f;
		v = v0;
		return v;
	}
	if (k == 2.0f)
	{
		v0.x = 0.0f - v.x;
		v0.y = 0.0f - v.y;
		v0.z = 0.0f;
		v = v0;
		return v;
	}
	if (k == 3.0f)
	{
		v0.x = v.y;
		v0.y = 0.0f - v.x;
		v0.z = 0.0f;
		v = v0;
	}
	return v;
}

// vr_arena_test.qc:3765
Str VR_AT36_Where (glm::vec3 xAt)
{
	QCPP_FN (VR_AT36_Where);
	float ax = qbi::fabs (xAt.x);
	float ay = qbi::fabs (xAt.y);
	float along = qbi::max_ (ax, ay);
	float across = qbi::min_ (ax, ay);
	if (xAt.z > 116.0f)
	{
		return QS ("top");
	}
	if (xAt.z > 32.0f)
	{
		return QS ("stair");
	}
	if ((along < 440.0f) && (along > 200.0f) && (across < 90.0f))
	{
		return QS ("stair foot");
	}
	if (((ax + ay) < 458.0f) || (along < 280.0f))
	{
		return QS ("dais side");
	}
	return QS ("floor");
}

// vr_arena_test.qc:3778
void VR_AT36_Begin ()
{
	QCPP_FN (VR_AT36_Begin);
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check (0.0f, QS ("test 36 needs the arena on (map vrarena)"));
		qc::VR_AT_End ();
		return;
	}
	// vr_at_until = time + 2 * AT36_KINDS * AT36_SLOTS * (AT36_CAP + 1) + 60;
	G->vr_at_until = (G->time + 1664.0f) + 60.0f;
	// (no waves)
	G->ar_mgr.set (&qfields::think, game::Fn (fnum::SUB_Null));
	G->ar_mgr.set (&qfields::nextthink, 0.0f);
	G->at36_kind = 0.0f;
	G->at36_dir = 0.0f;
	G->at36_slot = 0.0f;
	G->at36_state = 0.0f;
	G->at36_m = G->world;
	float i = 0.0f;
	while (frame.turn () && (i < 8.0f))
	{
		game::ref (G->at36_sum_level, i) = 0.0f;
		game::ref (G->at36_sum_arrive, i) = 0.0f;
		game::ref (G->at36_sum_stall, i) = 0.0f;
		game::ref (G->at36_capped, i) = 0.0f;
		game::ref (G->at36_nolevel, i) = 0.0f;
		i = i + 1.0f;
	}
}

// vr_arena_test.qc:3800
void VR_AT36_Spawn ()
{
	QCPP_FN (VR_AT36_Spawn);
	glm::vec3 at;
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	glm::vec3 floorAt = qc::VR_AT36_Floor (G->at36_slot);
	if (G->at36_dir == 0.0f)
	{
		bi::setorigin (Ent (p), glm::vec3 (0.0f, 0.0f, 137.0f));
		at = floorAt + glm::vec3 (0.0f, 0.0f, 25.0f);
	}
	else
	{
		bi::setorigin (Ent (p), floorAt + glm::vec3 (0.0f, 0.0f, 25.0f));
		at = qbi::normalize (floorAt) * -130.0f;
		at.z = 121.0f;
	}
	Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// (as test 41)
	Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_GODMODE));
	float kind = qc::VR_AT36_Kind (G->at36_kind);
	int oself = G->self.ofs ();
	G->self = Ent (bi::spawn ().ofs ());
	G->at36_m = G->self;
	int t90 = qc::VR_ARENA_ClassName (kind).id ();
	game::self ().set (&qfields::classname, game::Str (t90));
	bi::setorigin (G->self, at);
	glm::vec3 v0 = glm::vec3 (0.0f, 1.0f, 0.0f) * bi::vectoyaw (E (p)->origin - at);
	game::self ().set (&qfields::angles, v0);
	if (qc::VR_ARENA_ArmsHumanoid (kind) != 0.0f)
	{
		game::self ().set (&qfields::weapon, qk::AR_FIST);
		game::self ().set (&qfields::weapon2, 0.0f);
	}
	G->vr_ar_hold_roll = 1.0f;
	G->vr_agr_hold = G->vr_agr_hold + 1.0f;
	qc::VR_ARENA_CallSpawn (kind);
	G->vr_agr_hold = G->vr_agr_hold - 1.0f;
	G->vr_ar_hold_roll = 0.0f;
	G->self = Ent (oself);
	G->at36_state = 1.0f;
}

// vr_arena_test.qc:3835
void VR_AT36_Close (float xArrived)
{
	QCPP_FN (VR_AT36_Close);
	int ternary_77508;
	int m = G->at36_m.ofs ();
	float idx = (G->at36_kind * 2.0f) + G->at36_dir;
	float took = xArrived != 0.0f ? G->time - G->at36_t0 : qk::AT36_CAP;
	float lev = G->at36_level >= 0.0f ? G->at36_level : qk::AT36_CAP;
	float t0 = game::at (G->at36_sum_level, idx) + lev;
	game::ref (G->at36_sum_level, idx) = t0;
	t0 = game::at (G->at36_sum_arrive, idx) + took;
	game::ref (G->at36_sum_arrive, idx) = t0;
	F (OFS_RETURN) = game::at (G->at36_sum_stall, idx);
	game::ref (G->at36_sum_stall, idx) = F (OFS_RETURN) + G->at36_stall;
	if (!QI (xArrived))
	{
		t0 = game::at (G->at36_capped, idx) + 1.0f;
		game::ref (G->at36_capped, idx) = t0;
	}
	if (G->at36_level < 0.0f)
	{
		t0 = game::at (G->at36_nolevel, idx) + 1.0f;
		game::ref (G->at36_nolevel, idx) = t0;
	}
	int ternary_77506 = G->at36_dir != 0.0f ? QS ("down").id () : QS ("up").id ();
	bi::dprint (bi::sprintf (QS ("arenapath: %s %s slot %g size %g: level %.1f there %.1f%s"),
	                         E (m)->classname.bits (),
	                         ternary_77506,
	                         G->at36_slot,
	                         E (m)->maxs.x,
	                         lev,
	                         took,
	                         xArrived != 0.0f ? QS ("").id () : QS (" CAPPED").id ()));
	if (G->at36_stall > 0.0f)
	{
		t0 = qc::VR_AT36_Where (G->at36_stallat).bits ();
		ternary_77508 = QI (t0);
	}
	else
	{
		ternary_77508 = QS ("-").id ();
	}
	bi::dprint (
	    bi::sprintf (QS (" stall %.1f last at %v (%s) ended %v\n"), G->at36_stall, G->at36_stallat, ternary_77508, E (m)->origin));
	bi::remove (Ent (m));
	G->at36_m = G->world;
	G->at36_state = 0.0f;
	G->at36_slot = G->at36_slot + 1.0f;
	if (G->at36_slot >= qk::AT36_SLOTS)
	{
		G->at36_slot = 0.0f;
		G->at36_dir = G->at36_dir + 1.0f;
		if (G->at36_dir >= 2.0f)
		{
			G->at36_dir = 0.0f;
			G->at36_kind = G->at36_kind + 1.0f;
		}
	}
}

// vr_arena_test.qc:3866
void VR_AT36_Frame ()
{
	QCPP_FN (VR_AT36_Frame);
	if (G->at36_kind >= qk::AT36_KINDS)
	{
		float n = qk::AT36_SLOTS;
		float i = 0.0f;
		while (frame.turn () && (i < 8.0f))
		{
			int name = qc::VR_ARENA_ClassName (qc::VR_AT36_Kind (qbi::floor (i / 2.0f))).id ();
			int way = (float)((int)i & (int)1.0f) != 0.0f ? QS ("down").id () : QS ("up").id ();
			float t0 = game::at (G->at36_sum_level, i) / n;
			float t1 = game::at (G->at36_sum_arrive, i) / n;
			float t2 = game::at (G->at36_sum_stall, i) / n;
			float t90 = game::at (G->at36_capped, i);
			bi::dprint (bi::sprintf (QS ("arenapath: SUM %s %s: level %.1f there %.1f stall %.1f capped %g of %g\n"),
			                         name,
			                         way,
			                         t0,
			                         t1,
			                         t2,
			                         t90,
			                         n));
			t0 = game::at (G->at36_nolevel, i) == 0.0f;
			F (OFS_RETURN) = game::at (G->at36_nolevel, i);
			bi::sprintf (QS ("%s %s: all reached his level inside %g s (%g did not)"), name, way, qk::AT36_CAP, F (OFS_RETURN));
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
			t0 = game::at (G->at36_capped, i) == 0.0f;
			F (OFS_RETURN) = game::at (G->at36_capped, i);
			bi::sprintf (QS ("%s %s: all got to him inside %g s (%g did not)"), name, way, qk::AT36_CAP, F (OFS_RETURN));
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
			i = i + 1.0f;
		}
		qc::VR_AT_End ();
		return;
	}
	if (G->at36_state == 0.0f)
	{
		// (the player not in yet: the map's first frames)
		if (bi::find (G->world, fld::classname, QS ("player")).ofs () == G->world.ofs ())
		{
			return;
		}
		qc::VR_AT36_Spawn ();
		return;
	}
	int m = G->at36_m.ofs ();
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	if (G->at36_state == 1.0f)
	{
		// (its own start's think)
		if (!QI (E (m)->takedamage))
		{
			return;
		}
		Ent (m).set (&qfields::enemy, Ent (p));
		Ent (m).set (&qfields::think, game::Fn (fnum::FoundTarget));
		Ent (m).set (&qfields::nextthink, G->time + 0.0500000007f);
		G->at36_t0 = G->time;
		G->at36_level = -1.0f;
		G->at36_stall = 0.0f;
		G->at36_stallat = glm::vec3 (0.0f, 0.0f, 0.0f);
		G->at36_sample = G->time + 0.5f;
		G->at36_was = E (m)->origin;
		G->at36_state = 2.0f;
		return;
	}
	float onLevel = qbi::fabs ((E (m)->origin.z + E (m)->mins.z) - (E (p)->origin.z + E (p)->mins.z)) <= qk::AT36_LEVEL;
	if (onLevel && (G->at36_level < 0.0f))
	{
		G->at36_level = G->time - G->at36_t0;
	}
	glm::vec3 d = E (m)->origin - E (p)->origin;
	d.z = 0.0f;
	if (onLevel && (qbi::vlen (d) < qk::AT36_REACH))
	{
		qc::VR_AT36_Close (1.0f);
		return;
	}
	if ((G->time - G->at36_t0) >= qk::AT36_CAP)
	{
		qc::VR_AT36_Close (0.0f);
		return;
	}
	if (G->time >= G->at36_sample)
	{
		glm::vec3 moved = E (m)->origin - G->at36_was;
		moved.z = 0.0f;
		if (qbi::vlen (moved) < 8.0f)
		{
			G->at36_stall = G->at36_stall + 0.5f;
			G->at36_stallat = E (m)->origin;
		}
		G->at36_was = E (m)->origin;
		G->at36_sample = G->time + 0.5f;
	}
}

// vr_arena_test.qc:3959
float VR_AT41_Kind (float xKind)
{
	QCPP_FN (VR_AT41_Kind);
	if (xKind == 0.0f)
	{
		return qk::AR_SP_GRUNT;
	}
	if (xKind == 1.0f)
	{
		return qk::AR_SP_ENFORCER;
	}
	if (xKind == 2.0f)
	{
		return qk::AR_SP_KNIGHT;
	}
	if (xKind == 3.0f)
	{
		return qk::AR_SP_OGRE;
	}
	return qk::AR_SP_DOG;
}

// vr_arena_test.qc:3969
glm::vec3 VR_AT41_Turn (glm::vec3 xAt, float xTower)
{
	QCPP_ENTERF (21498);
	float t1, t2, t3;
	float k = xTower - (4.0f * qbi::floor (xTower / 4.0f));
	if (k == 1.0f)
	{
		t1 = 0.0f - xAt.y;
		t2 = xAt.x;
		t3 = xAt.z;
		I (OFS_RETURN + 0) = QI (t1);
		I (OFS_RETURN + 1) = QI (t2);
		I (OFS_RETURN + 2) = QI (t3);
		QCPP_LEAVE ();
		return QV (OFS_RETURN);
	}
	if (k == 2.0f)
	{
		t1 = 0.0f - xAt.x;
		t2 = 0.0f - xAt.y;
		t3 = xAt.z;
		I (OFS_RETURN + 0) = QI (t1);
		I (OFS_RETURN + 1) = QI (t2);
		I (OFS_RETURN + 2) = QI (t3);
		QCPP_LEAVE ();
		return QV (OFS_RETURN);
	}
	if (k == 3.0f)
	{
		t1 = xAt.y;
		t2 = 0.0f - xAt.x;
		t3 = xAt.z;
		I (OFS_RETURN + 0) = QI (t1);
		I (OFS_RETURN + 1) = QI (t2);
		I (OFS_RETURN + 2) = QI (t3);
		QCPP_LEAVE ();
		return QV (OFS_RETURN);
	}
	return QRET (xAt);
}

// vr_arena_test.qc:3977
glm::vec3 VR_AT41_Top (float xTower)
{
	const FnFrame frame (fnum::VR_AT41_Top);
	// vector(float xTower) VR_AT41_Top = { return VR_AT41_Turn('402 402 281', xTower); }
	return qc::VR_AT41_Turn (glm::vec3 (402.0f, 402.0f, 281.0f), xTower);
}

// vr_arena_test.qc:3978
glm::vec3 VR_AT41_Floor (float xTower)
{
	const FnFrame frame (fnum::VR_AT41_Floor);
	// vector(float xTower) VR_AT41_Floor = { return VR_AT41_Turn('620 260 25', xTower); } // (the NE tower's: past its east face)
	return qc::VR_AT41_Turn (glm::vec3 (620.0f, 260.0f, 25.0f), xTower);
}

// vr_arena_test.qc:3983
float VR_AT41_SkipKinds ()
{
	QCPP_FN (VR_AT41_SkipKinds);
	float mask = qbi::cvar_hget (G->cvarh_vr_nav_test_kinds);
	while (frame.turn ())
	{
		float t1 = G->at41_kind < qk::AT41_KINDS;
		bool t0 = (mask > 0.0f) && t1;
		if (t0)
		{
			t1 = !((float)((int)mask & (int)bi::pow (2.0f, G->at41_kind)));
		}
		if (!(t0 && t1))
			break;
		G->at41_kind = G->at41_kind + 1.0f;
	}
	return G->at41_kind;
}

// vr_arena_test.qc:3990
void VR_AT41_Begin ()
{
	QCPP_FN (VR_AT41_Begin);
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check (0.0f, QS ("test 41 needs the arena on (map vrarena)"));
		qc::VR_AT_End ();
		return;
	}
	// vr_at_until = time + AT41_KINDS * AT41_DIRS * AT41_TOWERS * (AT41_CAP + 1) + 60;
	G->vr_at_until = (G->time + 2460.0f) + 60.0f;
	// (no waves)
	G->ar_mgr.set (&qfields::think, game::Fn (fnum::SUB_Null));
	G->ar_mgr.set (&qfields::nextthink, 0.0f);
	G->at41_kind = 0.0f;
	qc::VR_AT41_SkipKinds ();
	G->at41_dir = 0.0f;
	G->at41_tower = 0.0f;
	G->at41_state = 0.0f;
	G->at41_m = G->world;
	float i = 0.0f;
	while (frame.turn () && (i < 15.0f))
	{
		game::ref (G->at41_sum_level, i) = 0.0f;
		game::ref (G->at41_sum_arrive, i) = 0.0f;
		game::ref (G->at41_sum_stall, i) = 0.0f;
		game::ref (G->at41_capped, i) = 0.0f;
		i = i + 1.0f;
	}
}

// vr_arena_test.qc:4012
void VR_AT41_Spawn ()
{
	QCPP_FN (VR_AT41_Spawn);
	glm::vec3 at;
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	if (G->at41_dir == 0.0f)
	{
		bi::setorigin (Ent (p), qc::VR_AT41_Top (G->at41_tower));
		at = qc::VR_AT41_Floor (G->at41_tower);
	}
	else if (G->at41_dir == 1.0f)
	{
		bi::setorigin (Ent (p), qc::VR_AT41_Floor (G->at41_tower));
		at = qc::VR_AT41_Top (G->at41_tower);
	}
	else
	{
		bi::setorigin (Ent (p), qc::VR_AT41_Top (G->at41_tower + 1.0f));
		at = qc::VR_AT41_Top (G->at41_tower);
	}
	Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// (a `god` typed with the map's load can come before the player: shot dead, the test stood)
	Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_GODMODE));
	float kind = qc::VR_AT41_Kind (G->at41_kind);
	int oself = G->self.ofs ();
	G->self = Ent (bi::spawn ().ofs ());
	G->at41_m = G->self;
	int t90 = qc::VR_ARENA_ClassName (kind).id ();
	game::self ().set (&qfields::classname, game::Str (t90));
	bi::setorigin (G->self, at);
	glm::vec3 v0 = glm::vec3 (0.0f, 1.0f, 0.0f) * bi::vectoyaw (E (p)->origin - at);
	game::self ().set (&qfields::angles, v0);
	if (kind == qk::AR_SP_GRUNT)
	{
		game::self ().set (&qfields::weapon, WID_SHOTGUN);
		game::self ().set (&qfields::weapon2, 0.0f);
	}
	else if (kind == qk::AR_SP_ENFORCER)
	{
		game::self ().set (&qfields::weapon, WID_ENFRIFLE);
		game::self ().set (&qfields::weapon2, 0.0f);
	}
	G->vr_ar_hold_roll = 1.0f;
	G->vr_agr_hold = G->vr_agr_hold + 1.0f;
	qc::VR_ARENA_CallSpawn (kind);
	G->vr_agr_hold = G->vr_agr_hold - 1.0f;
	G->vr_ar_hold_roll = 0.0f;
	G->self = Ent (oself);
	G->at41_state = 1.0f;
}

// vr_arena_test.qc:4039
void VR_AT41_Close (float xArrived)
{
	QCPP_FN (VR_AT41_Close);
	int m = G->at41_m.ofs ();
	float idx = (G->at41_kind * 3.0f) + G->at41_dir;
	float took = xArrived != 0.0f ? G->time - G->at41_t0 : qk::AT41_CAP;
	float lev = G->at41_level >= 0.0f ? G->at41_level : qk::AT41_CAP;
	float t0 = game::at (G->at41_sum_level, idx) + lev;
	game::ref (G->at41_sum_level, idx) = t0;
	t0 = game::at (G->at41_sum_arrive, idx) + took;
	game::ref (G->at41_sum_arrive, idx) = t0;
	F (OFS_RETURN) = game::at (G->at41_sum_stall, idx);
	game::ref (G->at41_sum_stall, idx) = F (OFS_RETURN) + G->at41_stall;
	if (!QI (xArrived))
	{
		t0 = game::at (G->at41_capped, idx) + 1.0f;
		game::ref (G->at41_capped, idx) = t0;
	}
	int way = G->at41_dir == 0.0f ? QS ("up").id () : (G->at41_dir == 1.0f ? QS ("down").id () : QS ("across").id ());
	bi::dprint (bi::sprintf (QS ("towerpath: %s %s tower %g size %g: level %.1f there %.1f%s"),
	                         E (m)->classname.bits (),
	                         way,
	                         G->at41_tower,
	                         E (m)->maxs.x,
	                         lev,
	                         took,
	                         xArrived != 0.0f ? QS ("").id () : QS (" CAPPED").id ()));
	bi::dprint (bi::sprintf (QS (" stall %.1f last at %v ended %v\n"), G->at41_stall, G->at41_stallat, E (m)->origin));
	bi::remove (Ent (m));
	G->at41_m = G->world;
	G->at41_state = 0.0f;
	G->at41_tower = G->at41_tower + 1.0f;
	if (G->at41_tower >= qk::AT41_TOWERS)
	{
		G->at41_tower = 0.0f;
		G->at41_dir = G->at41_dir + 1.0f;
		if (G->at41_dir >= qk::AT41_DIRS)
		{
			G->at41_dir = 0.0f;
			G->at41_kind = G->at41_kind + 1.0f;
			qc::VR_AT41_SkipKinds ();
		}
	}
}

// vr_arena_test.qc:4070
void VR_AT41_Frame ()
{
	QCPP_FN (VR_AT41_Frame);
	float t0;
	if (G->at41_kind >= qk::AT41_KINDS)
	{
		float n = qk::AT41_TOWERS;
		float capped = 0.0f;
		float i = 0.0f;
		while (frame.turn () && (i < 15.0f))
		{
			int name = qc::VR_ARENA_ClassName (qc::VR_AT41_Kind (qbi::floor (i / 3.0f))).id ();
			float dir = i - (3.0f * qbi::floor (i / 3.0f));
			int way = dir == 0.0f ? QS ("up").id () : (dir == 1.0f ? QS ("down").id () : QS ("across").id ());
			capped = capped + game::at (G->at41_capped, i);
			t0 = game::at (G->at41_sum_level, i) / n;
			float t1 = game::at (G->at41_sum_arrive, i) / n;
			float t2 = game::at (G->at41_sum_stall, i) / n;
			float t90 = game::at (G->at41_capped, i);
			bi::dprint (bi::sprintf (QS ("towerpath: SUM %s %s: level %.1f there %.1f stall %.1f capped %g of %g\n"),
			                         name,
			                         way,
			                         t0,
			                         t1,
			                         t2,
			                         t90,
			                         n));
			t0 = game::at (G->at41_capped, i) == 0.0f;
			F (OFS_RETURN) = game::at (G->at41_capped, i);
			bi::sprintf (QS ("%s %s: all got to him inside %g s (%g did not)"), name, way, qk::AT41_CAP, F (OFS_RETURN));
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
			i = i + 1.0f;
		}
		// dprint(sprintf("towerpath: capped %g of %g\n", capped, AT41_KINDS * AT41_DIRS * AT41_TOWERS));
		bi::dprint (bi::sprintf (QS ("towerpath: capped %g of %g\n"), capped, 60.0f));
		qc::VR_AT_End ();
		return;
	}
	if (G->at41_state == 0.0f)
	{
		// (the player not in yet: the map's first frames)
		if (bi::find (G->world, fld::classname, QS ("player")).ofs () == G->world.ofs ())
		{
			return;
		}
		qc::VR_AT41_Spawn ();
		return;
	}
	int m = G->at41_m.ofs ();
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	if (G->at41_state == 1.0f)
	{
		// (its own start's think)
		if (!QI (E (m)->takedamage))
		{
			return;
		}
		Ent (m).set (&qfields::enemy, Ent (p));
		Ent (m).set (&qfields::think, game::Fn (fnum::FoundTarget));
		Ent (m).set (&qfields::nextthink, G->time + 0.0500000007f);
		G->at41_t0 = G->time;
		G->at41_level = -1.0f;
		G->at41_stall = 0.0f;
		G->at41_stallat = glm::vec3 (0.0f, 0.0f, 0.0f);
		G->at41_sample = G->time + 0.5f;
		G->at41_was = E (m)->origin;
		G->at41_state = 2.0f;
		return;
	}
	float onLevel = qbi::fabs ((E (m)->origin.z + E (m)->mins.z) - (E (p)->origin.z + E (p)->mins.z)) <= qk::AT41_LEVEL;
	if (onLevel && (G->at41_level < 0.0f))
	{
		G->at41_level = G->time - G->at41_t0;
	}
	glm::vec3 d = E (m)->origin - E (p)->origin;
	d.z = 0.0f;
	t0 = E (m)->vr_ag;
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_WP_CarriesRanged (Ent (m));
	}
	float reach = t0 && F (OFS_RETURN) ? 400.0f : 120.0f;
	if (onLevel && (qbi::vlen (d) < reach))
	{
		qc::VR_AT41_Close (1.0f);
		return;
	}
	if ((G->time - G->at41_t0) >= qk::AT41_CAP)
	{
		qc::VR_AT41_Close (0.0f);
		return;
	}
	if (G->time >= G->at41_sample)
	{
		glm::vec3 moved = E (m)->origin - G->at41_was;
		moved.z = 0.0f;
		if (qbi::vlen (moved) < 8.0f)
		{
			G->at41_stall = G->at41_stall + 0.5f;
			G->at41_stallat = E (m)->origin;
		}
		G->at41_was = E (m)->origin;
		G->at41_sample = G->time + 0.5f;
	}
}

// vr_arena_test.qc:4165
void VR_AT43_Crate (glm::vec3 xAt, float xLarge, float xUp)
{
	QCPP_FN (VR_AT43_Crate);
	float ternary;
	int oself = G->self.ofs ();
	G->self = Ent (bi::spawn ().ofs ());
	if (xLarge != 0.0f)
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	game::self ().set (&qfields::spawnflags, ternary);
	bi::setorigin (G->self, xAt);
	qc::vr_crate ();
	if (QCPP_SEQ (E (G->self)->classname, QS ("vr_crate")) && (xUp > 0.0f))
	{
		bi::setorigin (G->self, E (G->self)->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * (xUp + 0.100000001f)));
	}
	G->self = Ent (oself);
}

// vr_arena_test.qc:4177
void VR_AT43_Clear ()
{
	QCPP_FN (VR_AT43_Clear);
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		int n = bi::nextent (Ent (e)).ofs ();
		if (QCPP_SEQ (E (e)->classname, QS ("vr_crate")))
		{
			bi::remove (Ent (e));
		}
		e = n;
	}
}

// vr_arena_test.qc:4189
void VR_AT43_Pile ()
{
	QCPP_FN (VR_AT43_Pile);
	glm::vec3 v0;
	float i = 0.0f;
	while (frame.turn () && (i < 4.0f))
	{
		v0.x = 212.0f;
		v0.y = -60.0f + (40.0f * i);
		v0.z = 100.0f;
		qc::VR_AT43_Crate (v0, 1.0f, 0.0f);
		i = i + 1.0f;
	}
	i = 0.0f;
	while (frame.turn () && (i < 3.0f))
	{
		v0.x = 212.0f;
		v0.y = -40.0f + (40.0f * i);
		v0.z = 100.0f;
		qc::VR_AT43_Crate (v0, 1.0f, 48.0f);
		i = i + 1.0f;
	}
}

// vr_arena_test.qc:4196
void VR_AT43_Props ()
{
	QCPP_FN (VR_AT43_Props);
	glm::vec3 v0;
	if (G->at43_phase == 0.0f)
	{
		// (the arena's own crates: vr_crates' layout)
		qc::VR_AT43_Clear ();
	}
	else if (G->at43_phase == 1.0f)
	{
		qc::VR_AT43_Pile ();
	}
	else if ((G->at43_phase >= 2.0f) && (G->at43_phase <= 4.0f))
	{
		qc::VR_AT43_Clear ();
		if (G->at43_phase == 4.0f)
		{
			int oself = G->self.ofs ();
			G->self = Ent (bi::spawn ().ofs ());
			bi::setorigin (G->self, qk::AT43_BARREL);
			qc::vr_barrel (game::self ());
			G->self = Ent (oself);
		}
	}
	else if (G->at43_phase == 5.0f)
	{
		qc::VR_AT43_Clear ();
		G->at43_batches0 = bi::navobstacles (2.0f);
		float i = 0.0f;
		while (frame.turn () && (i < 5.0f))
		{
			float j = 0.0f;
			while (frame.turn () && (j < 12.0f))
			{
				v0.x = -740.0f + (48.0f * i);
				v0.y = -264.0f + (48.0f * j);
				v0.z = 20.0f;
				qc::VR_AT43_Crate (v0, 0.0f, 0.0f);
				j = j + 1.0f;
			}
			i = i + 1.0f;
		}
	}
	G->at43_wait0 = G->time;
	G->at43_state = 1.0f;
}

// vr_arena_test.qc:4234
float VR_AT43_Marks ()
{
	QCPP_FN (VR_AT43_Marks);
	if (G->at43_phase == 1.0f)
	{
		return 7.0f;
	}
	if (G->at43_phase == 4.0f)
	{
		return 1.0f;
	}
	if (G->at43_phase == 5.0f)
	{
		return 60.0f;
	}
	return 0.0f;
}

// vr_arena_test.qc:4242
void VR_AT43_Spawn ()
{
	QCPP_FN (VR_AT43_Spawn);
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	bi::setorigin (Ent (p), glm::vec3 (0.0f, 0.0f, 137.0f));
	Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// (as test 41)
	Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_GODMODE));
	int oself = G->self.ofs ();
	G->self = Ent (bi::spawn ().ofs ());
	G->at43_m = G->self;
	int t90 = qc::VR_ARENA_ClassName (qk::AR_SP_KNIGHT).id ();
	game::self ().set (&qfields::classname, game::Str (t90));
	bi::setorigin (G->self, qk::AT43_KNIGHT);
	game::self ().set (&qfields::angles, glm::vec3 (0.0f, 180.0f, 0.0f));
	G->vr_ar_hold_roll = 1.0f;
	G->vr_agr_hold = G->vr_agr_hold + 1.0f;
	qc::VR_ARENA_CallSpawn (qk::AR_SP_KNIGHT);
	G->vr_agr_hold = G->vr_agr_hold - 1.0f;
	G->vr_ar_hold_roll = 0.0f;
	G->self = Ent (oself);
	G->at43_state = 2.0f;
}

// vr_arena_test.qc:4263
void VR_AT43_Close (float xArrived)
{
	QCPP_FN (VR_AT43_Close);
	int name = G->at43_phase == 0.0f
	               ? QS ("open").id ()
	               : (G->at43_phase == 1.0f
	                      ? QS ("blocked").id ()
	                      : (G->at43_phase == 2.0f ? QS ("cleared").id ()
	                                               : (G->at43_phase == 3.0f ? QS ("late").id () : QS ("barrel").id ())));
	float took = G->time - G->at43_t0;
	bi::dprint (
	    bi::sprintf (QS ("navprops: %s: %s %.1f s, east flight %g, nearest the barrel %.1f, stall %.1f, ended %v\n"),
	                 name,
	                 xArrived != 0.0f ? QS ("there in").id () : QS ("CAPPED at").id (),
	                 took,
	                 G->at43_east,
	                 G->at43_near,
	                 G->at43_stall,
	                 E (G->at43_m)->origin));
	bi::sprintf (QS ("%s: the knight reached him inside %g s"), name, qk::AT43_CAP);
	qc::VR_AT_Check (xArrived, Str (QI (F (OFS_RETURN))));
	if ((G->at43_phase == 0.0f) || (G->at43_phase == 2.0f))
	{
		bi::sprintf (QS ("%s: it came up the east flight"), name);
		qc::VR_AT_Check (G->at43_east, Str (QI (F (OFS_RETURN))));
	}
	if (G->at43_phase == 1.0f)
	{
		qc::VR_AT_Check (float (!G->at43_east), QS ("blocked: it kept off the east flight the crates block"));
	}
	if (G->at43_phase == 3.0f)
	{
		qc::VR_AT_Check (float (!G->at43_east), QS ("late: on its way when the crates came, it found another way"));
	}
	if (G->at43_phase == 4.0f)
	{
		float t0 = G->at43_near >= 25.0f;
		bi::sprintf (QS ("barrel: it went round the barrel (nearest %.1f, touching 23.5)"), G->at43_near);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = G->at43_stall <= 1.0f;
		bi::sprintf (QS ("barrel: no stall (%.1f s)"), G->at43_stall);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	}
	bi::remove (G->at43_m);
	G->at43_m = G->world;
	G->at43_phase = G->at43_phase + 1.0f;
	G->at43_state = 0.0f;
}

// vr_arena_test.qc:4285
void VR_AT43_Begin ()
{
	QCPP_FN (VR_AT43_Begin);
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check (0.0f, QS ("test 43 needs the arena on (map vrarena)"));
		qc::VR_AT_End ();
		return;
	}
	// vr_at_until = time + 5 * (AT43_CAP + AT43_SETTLE + 1) + 2 * AT43_SETTLE + AT43_QUIET / 72 + 30;
	G->vr_at_until = (((G->time + 255.0f) + 40.0f) + 5.0f) + 30.0f;
	// (no waves)
	G->ar_mgr.set (&qfields::think, game::Fn (fnum::SUB_Null));
	G->ar_mgr.set (&qfields::nextthink, 0.0f);
	G->at43_phase = 0.0f;
	G->at43_state = 0.0f;
	G->at43_m = G->world;
}

// vr_arena_test.qc:4296
void VR_AT43_Frame ()
{
	QCPP_FN (VR_AT43_Frame);
	float t0;
	if (G->at43_phase >= 6.0f)
	{
		qc::VR_AT43_Clear ();
		qc::VR_AT_End ();
		return;
	}
	if (G->at43_state == 0.0f)
	{
		qc::VR_AT43_Props ();
		return;
	}
	if (G->at43_state == 1.0f)
	{
		float marks = bi::navobstacles (1.0f);
		float left = bi::navobstacles (0.0f);
		// (exactly its own: the last phase's gone)
		if ((left > 0.0f) || (marks != qc::VR_AT43_Marks ()))
		{
			if ((G->time - G->at43_wait0) > qk::AT43_SETTLE)
			{
				bi::sprintf (QS ("phase %g: the mesh never settled (%g blocking, %g left to do)"), G->at43_phase, marks, left);
				qc::VR_AT_Check (0.0f, Str (QI (F (OFS_RETURN))));
				G->at43_phase = 6.0f;
			}
			return;
		}
		bi::dprint (bi::sprintf (QS ("navprops: phase %g: %g props blocking, settled in %.2f s\n"),
		                         G->at43_phase,
		                         marks,
		                         G->time - G->at43_wait0));
		if (G->at43_phase == 5.0f)
		{
			bi::navobstacles (2.0f);
			float batches = F (OFS_RETURN) - G->at43_batches0;
			t0 = bi::navobstacles (4.0f);
			float t1 = bi::navobstacles (5.0f);
			float t2 = bi::navobstacles (6.0f);
			bi::dprint (
			    bi::sprintf (QS ("navprops: room: %g crates blocking in %g batches; rebuilds %.1f ms on the pool in all (worst batch %.1f ms), worst main-thread put-in %.2f ms; %g tiles rebuilt or given back since the load\n"),
			                 marks,
			                 batches,
			                 t0,
			                 t1,
			                 t2,
			                 bi::navobstacles (3.0f)));
			t0 = bi::navobstacles (6.0f) < 2.0f;
			bi::navobstacles (6.0f);
			bi::sprintf (QS ("room: the main thread's part of a rebuild under 2 ms (%.2f)"), F (OFS_RETURN));
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
			G->at43_batches0 = bi::navobstacles (2.0f);
			G->at43_quiet = qk::AT43_QUIET;
			G->at43_state = 4.0f;
			return;
		}
		// (the player not in yet)
		if (bi::find (G->world, fld::classname, QS ("player")).ofs () == G->world.ofs ())
		{
			return;
		}
		qc::VR_AT43_Spawn ();
		return;
	}
	if (G->at43_state == 4.0f)
	{
		bi::navobstacles (2.0f);
		float extra = F (OFS_RETURN) - G->at43_batches0;
		G->at43_quiet = G->at43_quiet - 1.0f;
		if ((G->at43_quiet > 0.0f) && (extra == 0.0f))
		{
			return;
		}
		t0 = extra == 0.0f;
		bi::sprintf (QS ("room: no rebuild while the crates lie (%g)"), extra);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		bi::dprint (bi::sprintf (QS ("navprops: room: %g rebuilds in the quiet 5 s\n"), extra));
		G->at43_phase = 6.0f;
		return;
	}
	int m = G->at43_m.ofs ();
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	if (G->at43_state == 2.0f)
	{
		// (its own start's think)
		if (!QI (E (m)->takedamage))
		{
			return;
		}
		Ent (m).set (&qfields::enemy, Ent (p));
		Ent (m).set (&qfields::think, game::Fn (fnum::FoundTarget));
		Ent (m).set (&qfields::nextthink, G->time + 0.0500000007f);
		G->at43_t0 = G->time;
		G->at43_east = 0.0f;
		G->at43_near = 99999.0f;
		G->at43_stall = 0.0f;
		G->at43_sample = G->time + 0.5f;
		G->at43_was = E (m)->origin;
		G->at43_state = 3.0f;
		// (late: the pile comes while it is on its way)
		if (G->at43_phase == 3.0f)
		{
			qc::VR_AT43_Pile ();
		}
		return;
	}
	float feet = E (m)->origin.z + E (m)->mins.z;
	if (((E (m)->origin.x > 228.0f) && (E (m)->origin.x < 390.0f)) && qbi::fabs (E (m)->origin.y) < 60.0f && (feet > 6.0f))
	{
		G->at43_east = 1.0f;
	}
	glm::vec3 b = E (m)->origin - qk::AT43_BARREL;
	b.z = 0.0f;
	G->at43_near = qbi::min_ (G->at43_near, qbi::vlen (b));
	float onLevel = qbi::fabs (feet - (E (p)->origin.z + E (p)->mins.z)) <= 20.0f;
	glm::vec3 d = E (m)->origin - E (p)->origin;
	d.z = 0.0f;
	t0 = E (m)->vr_ag;
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_WP_CarriesRanged (Ent (m));
	}
	float reach = t0 && F (OFS_RETURN) ? 400.0f : 120.0f;
	if (onLevel && (qbi::vlen (d) < reach))
	{
		qc::VR_AT43_Close (1.0f);
		return;
	}
	if ((G->time - G->at43_t0) >= qk::AT43_CAP)
	{
		qc::VR_AT43_Close (0.0f);
		return;
	}
	if (G->time >= G->at43_sample)
	{
		glm::vec3 moved = E (m)->origin - G->at43_was;
		moved.z = 0.0f;
		if (qbi::vlen (moved) < 8.0f)
		{
			G->at43_stall = G->at43_stall + 0.5f;
		}
		G->at43_was = E (m)->origin;
		G->at43_sample = G->time + 0.5f;
	}
}

// vr_arena_test.qc:4385
float VR_Infect_TestOne (Ent e, float xRow)
{
	QCPP_FN (VR_Infect_TestOne);
	if (E (e)->vr_mg3_infected != xRow)
	{
		return 0.0f;
	}
	// string want = VR_INFECT_ROWS[xRow].classname;
	int want = I (g::VR_INFECT_ROWS_ + game::arrayIndex ((xRow * 6.0f) + 1.0f, 60));
	// (its own start's think hasn't come: this is its one frame)
	e.set (&qfields::takedamage, qk::DAMAGE_AIM);
	float tries = 0.0f;
	while (frame.turn ())
	{
		float t1 = E (e)->vr_mg3_infected;
		if (!((tries < 6.0f) && t1))
			break;
		qc::T_Damage (e, G->world, G->world, 100000.0f);
		tries = tries + 1.0f;
	}
	float ok = QCPP_SEQ (E (e)->classname, want) && E (e)->health > 0.0f;
	if (!QI (ok))
	{
		bi::dprint (bi::sprintf (QS ("infect test: row %g: %s health %g\n"), xRow, E (e)->classname.bits (), E (e)->health));
	}
	bi::remove (e);
	return ok;
}

// vr_arena_test.qc:4419
void VR_AT37_Hold (Ent p, float ssg, float rev, float ng, float sng)
{
	const FnFrame frame (fnum::VR_AT37_Hold);
	if (ssg != 0.0f)
	{
		qc::VR_WeaponUtil_EntAddWeapon (p, WID_SUPER_SHOTGUN);
	}
	else
	{
		qc::VR_WeaponUtil_EntDelWeapon (p, WID_SUPER_SHOTGUN);
	}
	if (rev != 0.0f)
	{
		qc::VR_WeaponUtil_EntAddWeapon (p, WID_REVOLVER);
	}
	else
	{
		qc::VR_WeaponUtil_EntDelWeapon (p, WID_REVOLVER);
	}
	if (ng != 0.0f)
	{
		qc::VR_WeaponUtil_EntAddWeapon (p, WID_NAILGUN);
	}
	else
	{
		qc::VR_WeaponUtil_EntDelWeapon (p, WID_NAILGUN);
		// if(sng) { VR_WeaponUtil_EntAddWeapon(p, WID_SUPER_NAILGUN); } else { VR_WeaponUtil_EntDelWeapon(p, WID_SUPER_NAILGUN); }
	}
	if (sng != 0.0f)
	{
		qc::VR_WeaponUtil_EntAddWeapon (p, 7.0f);
		return;
	}
	// if(sng) { VR_WeaponUtil_EntAddWeapon(p, WID_SUPER_NAILGUN); } else { VR_WeaponUtil_EntDelWeapon(p, WID_SUPER_NAILGUN); }
	qc::VR_WeaponUtil_EntDelWeapon (p, 7.0f);
}

// vr_arena_test.qc:4428
void VR_AT37_Row (Ent p)
{
	QCPP_FN (VR_AT37_Row);
	float mode = qk::QVR_AMMOBOXDROPS_WHENELIGIBLE;
	// string cls = ITEM_NAME_SPIKES;
	int cls_ = G->ITEM_NAME_SPIKES_;
	G->at37_exp_np = 0.0f;
	G->at37_exp_rv = 0.0f;
	if (G->at37_row == 0.0f)
	{
		G->at37_name = QS ("nail box, no nail weapon");
		qc::VR_AT37_Hold (p, 0.0f, 0.0f, 0.0f, 0.0f);
		G->at37_exp_np = 0.0540000014f;
	}
	if (G->at37_row == 1.0f)
	{
		G->at37_name = QS ("nail box, nailgun");
		qc::VR_AT37_Hold (p, 0.0f, 0.0f, 1.0f, 0.0f);
		G->at37_exp_np = 0.0324000008f;
	}
	if (G->at37_row == 2.0f)
	{
		G->at37_name = QS ("nail box, nailgun and super nailgun");
		qc::VR_AT37_Hold (p, 0.0f, 0.0f, 1.0f, 1.0f);
		G->at37_exp_np = 0.0162000004f;
	}
	// if(at37_row == 3) { at37_name = "shell box, no super shotgun, no revolver"; cls = ITEM_NAME_SHELLS; VR_AT37_Hold(p, 0, 0, 0, 0); }
	if (G->at37_row == 3.0f)
	{
		G->at37_name = QS ("shell box, no super shotgun, no revolver");
		cls_ = G->ITEM_NAME_SHELLS_;
		qc::VR_AT37_Hold (p, 0.0f, 0.0f, 0.0f, 0.0f);
	}
	// if(at37_row == 4) { at37_name = "shell box, super shotgun"; cls = ITEM_NAME_SHELLS; VR_AT37_Hold(p, 1, 0, 0, 0); at37_exp_rv = 0.036; }
	if (G->at37_row == 4.0f)
	{
		G->at37_name = QS ("shell box, super shotgun");
		cls_ = G->ITEM_NAME_SHELLS_;
		qc::VR_AT37_Hold (p, 1.0f, 0.0f, 0.0f, 0.0f);
		G->at37_exp_rv = 0.0359999985f;
	}
	// if(at37_row == 5) { at37_name = "shell box, a revolver only"; cls = ITEM_NAME_SHELLS; VR_AT37_Hold(p, 0, 1, 0, 0); at37_exp_rv = 0.036; }
	if (G->at37_row == 5.0f)
	{
		G->at37_name = QS ("shell box, a revolver only");
		cls_ = G->ITEM_NAME_SHELLS_;
		qc::VR_AT37_Hold (p, 0.0f, 1.0f, 0.0f, 0.0f);
		G->at37_exp_rv = 0.0359999985f;
	}
	if (G->at37_row == 6.0f)
	{
		G->at37_name = QS ("nail box, drops disabled");
		mode = qk::QVR_AMMOBOXDROPS_DISABLE;
		qc::VR_AT37_Hold (p, 1.0f, 1.0f, 0.0f, 0.0f);
	}
	// if(at37_row == 7) { at37_name = "shell box, always, nothing held"; cls = ITEM_NAME_SHELLS; mode = QVR_AMMOBOXDROPS_ALWAYS; VR_AT37_Hold(p, 0, 0, 0, 0); at37_exp
	if (G->at37_row == 7.0f)
	{
		G->at37_name = QS ("shell box, always, nothing held");
		cls_ = G->ITEM_NAME_SHELLS_;
		mode = qk::QVR_AMMOBOXDROPS_ALWAYS;
		qc::VR_AT37_Hold (p, 0.0f, 0.0f, 0.0f, 0.0f);
		G->at37_exp_rv = 0.0359999985f;
	}
	bi::cvar_set (QS ("vr_ammobox_drops"), Str (QI (bi::ftos (mode).bits ())));
	G->at37_done = 0.0f;
	G->at37_np = 0.0f;
	G->at37_rv = 0.0f;
	G->at37_box.set (&qfields::classname, game::Str (cls_));
}

// vr_arena_test.qc:4470
Str VR_AT38_Board ()
{
	QCPP_FN (VR_AT38_Board);
	int e = bi::find (G->world, fld::classname, QS ("info_arena_banner")).ofs ();
	if (!e)
	{
		return QS ("(no board)");
	}
	int text = bi::worldtext_hgettext (E (e)->ar_banner_h).id ();
	int o = bi::find (Ent (e), fld::classname, QS ("info_arena_banner")).ofs ();
	while (frame.turn () && o)
	{
		if (QCPP_SNE (bi::worldtext_hgettext (E (o)->ar_banner_h).id (), text))
		{
			return QS ("(boards differ)");
		}
		o = bi::find (Ent (o), fld::classname, QS ("info_arena_banner")).ofs ();
	}
	return Str (text);
}

// vr_arena_test.qc:4485
Str VR_AT38_Text (float xWave, float xBoss, float xShow, float xValue, float xSecs, float xScore)
{
	QCPP_FN (VR_AT38_Text);
	return bi::sprintf (QS ("{arena:%.0f %.0f %.0f %.0f %.0f %.0f %.0f}"), xWave, xBoss, xShow, xValue, G->ar_plan_n, xSecs, xScore);
}

// vr_arena_test.qc:4491
Str VR_AT38_Fight (float xBoss, float xWave, float xLeft, float xSecs, float xScore)
{
	const FnFrame frame (fnum::VR_AT38_Fight);
	// return VR_AT38_Text(xWave, xBoss, AR_BANNER_SHOW_FOES, xLeft, xSecs, xScore);
	return qc::VR_AT38_Text (xWave, xBoss, 0.0f, xLeft, xSecs, xScore);
}

// vr_arena_test.qc:4497
float VR_AT38_Read (float xX, float xY, float xW, float xH, float xWhat)
{
	QCPP_FN (VR_AT38_Read);
	return bi::panelboard_read (Str (QI (qc::VR_AT38_Board ().bits ())), xX, xY, xW, xH, xWhat);
}

// vr_arena_test.qc:4500
float VR_AT38_Wave ()
{
	QCPP_FN (VR_AT38_Wave);
	// float() VR_AT38_Wave  = { return VR_AT38_Read(4, 2, 48, 34, 1); }
	return qc::VR_AT38_Read (4.0f, 2.0f, 48.0f, 34.0f, 1.0f);
}

// vr_arena_test.qc:4501
float VR_AT38_Mid ()
{
	QCPP_FN (VR_AT38_Mid);
	// float() VR_AT38_Mid   = { return VR_AT38_Read(58, 2, 72, 37, 1); }
	return qc::VR_AT38_Read (58.0f, 2.0f, 72.0f, 37.0f, 1.0f);
}

// vr_arena_test.qc:4502
float VR_AT38_Time ()
{
	QCPP_FN (VR_AT38_Time);
	// float() VR_AT38_Time  = { return VR_AT38_Read(137, 3, 109, 16, 1); }
	return qc::VR_AT38_Read (137.0f, 3.0f, 109.0f, 16.0f, 1.0f);
}

// vr_arena_test.qc:4503
float VR_AT38_Score ()
{
	QCPP_FN (VR_AT38_Score);
	// float() VR_AT38_Score = { return VR_AT38_Read(137, 22, 109, 16, 1); }
	return qc::VR_AT38_Read (137.0f, 22.0f, 109.0f, 16.0f, 1.0f);
}

// vr_arena_test.qc:4504
float VR_AT38_Bar ()
{
	QCPP_FN (VR_AT38_Bar);
	// float() VR_AT38_Bar   = { return VR_AT38_Read(58, 36, 72, 2, 0); }
	return qc::VR_AT38_Read (58.0f, 36.0f, 72.0f, 2.0f, 0.0f);
}

// vr_arena_test.qc:4508
void VR_AT38_Keep ()
{
	QCPP_FN (VR_AT38_Keep);
	G->vr_at38_hwave = qc::VR_AT38_Wave ();
	G->vr_at38_hmid = qc::VR_AT38_Mid ();
	G->vr_at38_htime = qc::VR_AT38_Time ();
	G->vr_at38_hscore = qc::VR_AT38_Score ();
}

// vr_arena_test.qc:4516
void VR_AT38_Begin ()
{
	QCPP_FN (VR_AT38_Begin);
	float t0;
	// vr_test_flags = VR_TEST_LOUD | VR_TEST_QUIET; // (broadcast: the verdict is seen with developer 0, for -QuitOn)
	G->vr_test_flags = 3.0f;
	qc::VR_AT_Check (bi::isarenamap (QS ("vrarena")), QS ("isarenamap takes vrarena"));
	qc::VR_AT_Check (float (!bi::isarenamap (QS ("e1m1"))), QS ("isarenamap refuses e1m1"));
	qc::VR_AT_Check (float (!bi::isarenamap (QS (""))), QS ("isarenamap refuses no name"));
	if (QCPP_SEQ (G->mapname, QS ("e1m1")))
	{
		qc::VR_AT_Check (float (QCPP_ENOT (G->ar_mgr)), QS ("no arena runs in e1m1"));
		qc::VR_AT_Check (float (!qc::VR_ARENA_On ()), QS ("VR_ARENA_On refuses e1m1"));
		int oself = G->self.ofs ();
		G->self = Ent (bi::spawn ().ofs ());
		game::self ().set (&qfields::classname, QS ("info_arena_banner"));
		qc::info_arena_banner (game::self ());
		G->self = Ent (oself);
		t0 = G->ar_banner_n == 0.0f;
		bi::sprintf (QS ("a banner placed off the arena is no board (%g)"), G->ar_banner_n);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_AT_Check (float (QCPP_ENOT (bi::find (G->world, fld::classname, QS ("info_arena_banner")).ofs ())),
		                 QS ("and it is gone"));
		float next = bi::worldtext_hmake ();
		t0 = next == 0.0f;
		bi::sprintf (QS ("the map's list of texts is empty: nothing to draw (next handle %g)"), next);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_AT_End ();
		return;
	}
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check (0.0f, QS ("test 38 needs an arena map"));
		qc::VR_AT_End ();
		return;
	}
	t0 = bi::isarenamap (G->mapname);
	bi::sprintf (QS ("%s is an arena map"), G->mapname);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_AT_Check (qc::VR_ARENA_On (), QS ("VR_ARENA_On takes it"));
	t0 = G->ar_banner_n >= 1.0f;
	bi::sprintf (QS ("the map places banners (%g)"), G->ar_banner_n);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	bi::cvar_set (QS ("vr_arena_alive_max"), QS ("8"));
	bi::cvar_set (QS ("vr_arena_burst"), QS ("8"));
	G->vr_at38_state = 0.0f;
	G->vr_at38_at = G->time;
	G->vr_at_until = G->time + 120.0f;
}

// vr_arena_test.qc:4551
void VR_AT38_Frame ()
{
	QCPP_ENTERF (21529);
	float t1 = F (77503); // (read before written on a path: the VM's slot)
	int want;
	float t0 = G->vr_at38_state != 5.0f;
	if (QI (t0))
	{
		t1 = G->ar_bn_on == 0.0f || qc::VR_AT38_Read (0.0f, 0.0f, 1.0f, 1.0f, 0.0f) < 0.0f;
	}
	if (t0 && t1)
	{
		QCPP_LEAVE ();
		return;
	}
	// (the board before the run: the wave's still to come, the clock not started)
	if (G->vr_at38_state == 0.0f)
	{
		if (!QI (qc::VR_ARENA_Between ()))
		{
			QCPP_LEAVE ();
			return;
		}
		// float next = VR_ARENA_BannerValue(AR_BANNER_SHOW_NEXT);
		float next = qc::VR_ARENA_BannerValue (1.0f);
		// want = VR_AT38_Text(0, 0, AR_BANNER_SHOW_NEXT, next, 0, ar_score);
		want = qc::VR_AT38_Text (0.0f, 0.0f, 1.0f, next, 0.0f, G->ar_score).id ();
		t0 = QCPP_SEQ (qc::VR_AT38_Board (), want);
		I (OFS_RETURN) = qc::VR_AT38_Board ().id ();
		bi::sprintf (QS ("before the run: [%s], wanted [%s]"), F (OFS_RETURN), want);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = next >= 1.0f;
		bi::sprintf (QS ("the next wave's seconds (%g)"), next);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = qc::VR_AT38_Read (0.0f, 0.0f, 250.0f, 1.0f, 0.0f) > 0.949999988f;
		F (OFS_RETURN) = qc::VR_AT38_Read (0.0f, 0.0f, 250.0f, 1.0f, 0.0f);
		bi::sprintf (QS ("pixels: the frame is lit (%g)"), F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = qc::VR_AT38_Read (4.0f, 11.0f, 48.0f, 24.0f, 0.0f) > 0.00999999978f;
		F (OFS_RETURN) = qc::VR_AT38_Read (4.0f, 11.0f, 48.0f, 24.0f, 0.0f);
		bi::sprintf (QS ("pixels: the wave's tile has its dashes (%g)"), F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = qc::VR_AT38_Read (58.0f, 11.0f, 72.0f, 24.0f, 0.0f) > 0.0500000007f;
		F (OFS_RETURN) = qc::VR_AT38_Read (58.0f, 11.0f, 72.0f, 24.0f, 0.0f);
		bi::sprintf (QS ("pixels: the middle has its seconds (%g)"), F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = qc::VR_AT38_Read (56.0f, 3.0f, 2.0f, 34.0f, 0.0f) == 0.0f;
		F (OFS_RETURN) = qc::VR_AT38_Read (56.0f, 3.0f, 2.0f, 34.0f, 0.0f);
		bi::sprintf (QS ("pixels: nothing runs over between the tiles (%g)"), F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = qc::VR_AT38_Bar () == 0.0f;
		F (OFS_RETURN) = qc::VR_AT38_Bar ();
		bi::sprintf (QS ("pixels: no foes' bar between waves (%g)"), F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_AT38_Keep ();
		G->vr_at38_left = next;
		G->vr_at38_state = 1.0f;
		QCPP_LEAVE ();
		return;
	}
	// (the countdown falls)
	if (G->vr_at38_state == 1.0f)
	{
		// if(VR_ARENA_BannerValue(AR_BANNER_SHOW_NEXT) >= vr_at38_left) { return; }
		float t90 = qc::VR_ARENA_BannerValue (1.0f);
		if (t90 >= G->vr_at38_left)
		{
			QCPP_LEAVE ();
			return;
		}
		// want = VR_AT38_Text(0, 0, AR_BANNER_SHOW_NEXT, vr_at38_left - 1, 0, ar_score);
		want = qc::VR_AT38_Text (0.0f, 0.0f, 1.0f, G->vr_at38_left - 1.0f, 0.0f, G->ar_score).id ();
		t0 = QCPP_SEQ (qc::VR_AT38_Board (), want);
		I (OFS_RETURN) = qc::VR_AT38_Board ().id ();
		bi::sprintf (QS ("the countdown falls: [%s]"), F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		float t91 = qc::VR_AT38_Mid ();
		qc::VR_AT_Check (float (t91 != G->vr_at38_hmid), QS ("pixels: the middle changes with the seconds"));
		float t92 = qc::VR_AT38_Wave ();
		qc::VR_AT_Check (float (t92 == G->vr_at38_hwave), QS ("pixels: the wave's tile doesn't"));
		float t93 = qc::VR_AT38_Score ();
		qc::VR_AT_Check (float (t93 == G->vr_at38_hscore), QS ("pixels: nor the score's"));
		G->ark_open = 1.0f;
		G->ark_open_at = G->time;
		qc::VR_ARK_Hold ();
		G->vr_at38_state = 8.0f;
		QCPP_LEAVE ();
		return;
	}
	// (CHOOSE A PERK, and back)
	if (G->vr_at38_state == 8.0f)
	{
		// (its seconds: until the middle has moved on from them)
		float t94 = qc::VR_AT38_Mid ();
		if (t94 == G->vr_at38_hmid)
		{
			QCPP_LEAVE ();
			return;
		}
		// VR_AT_Check(VR_ARENA_BannerShow() == AR_BANNER_SHOW_PERK, "the cards up: the board says so");
		qc::VR_AT_Check (float (qc::VR_ARENA_BannerShow () == 2.0f), QS ("the cards up: the board says so"));
		// VR_AT_Check(VR_AT38_Board() == VR_AT38_Text(0, 0, AR_BANNER_SHOW_PERK, 0, 0, ar_score), sprintf("perk: [%s]", VR_AT38_Board()));
		int t95 = qc::VR_AT38_Board ().id ();
		t0 = QF (t95);
		t0 = QCPP_SEQ (QI (t0), qc::VR_AT38_Text (0.0f, 0.0f, 2.0f, 0.0f, 0.0f, G->ar_score));
		I (OFS_RETURN) = qc::VR_AT38_Board ().id ();
		bi::sprintf (QS ("perk: [%s]"), F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = qc::VR_AT38_Read (58.0f, 11.0f, 72.0f, 24.0f, 0.0f) > 0.0500000007f;
		F (OFS_RETURN) = qc::VR_AT38_Read (58.0f, 11.0f, 72.0f, 24.0f, 0.0f);
		bi::sprintf (QS ("pixels: the middle has its word (%g)"), F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_ARK_CloseOffer ();
		// (a plain wave, with a few foes)
		qc::VR_ARENA_FastForward (6.0f);
		G->vr_at38_wave = 6.0f;
		G->vr_at38_state = 2.0f;
		QCPP_LEAVE ();
		return;
	}
	t0 = G->ar_wave != G->vr_at38_wave;
	if (!QI (t0))
	{
		F (OFS_RETURN) = qc::VR_ARENA_Between ();
	}
	if (t0 || F (OFS_RETURN))
	{
		QCPP_LEAVE ();
		return;
	}
	// (the wave is on: it is all up there, the clock started with it)
	if (G->vr_at38_state == 2.0f)
	{
		if (qc::VR_ARENA_CountAlive () < 1.0f)
		{
			QCPP_LEAVE ();
			return;
		}
		t0 = G->ar_foes_left == G->ar_plan_n;
		bi::sprintf (QS ("all its foes are left (%g of %g)"), G->ar_foes_left, G->ar_plan_n);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		float t96 = qc::VR_ARENA_BannerSeconds ();
		want = qc::VR_AT38_Fight (0.0f, G->ar_wave, G->ar_plan_n, t96, G->ar_score).id ();
		t0 = QCPP_SEQ (qc::VR_AT38_Board (), want);
		I (OFS_RETURN) = qc::VR_AT38_Board ().id ();
		bi::sprintf (QS ("wave on: [%s], wanted [%s]"), F (OFS_RETURN), want);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		F (OFS_RETURN) = qc::VR_AT38_Wave ();
		qc::VR_AT_Check (float (F (OFS_RETURN) != G->vr_at38_hwave), QS ("pixels: the wave's tile has its number"));
		G->vr_at38_bar = qc::VR_AT38_Bar ();
		t0 = G->vr_at38_bar > 0.949999988f;
		bi::sprintf (QS ("pixels: the foes' bar is full (%g)"), G->vr_at38_bar);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_AT38_Keep ();
		G->vr_at38_left = G->ar_plan_n;
		G->vr_at38_score = G->ar_score;
		G->vr_at38_secs = qc::VR_ARENA_BannerSeconds ();
		qc::VR_AT_KillOne (G->ar_wave);
		G->vr_at38_at = G->time;
		G->vr_at38_state = 3.0f;
		QCPP_LEAVE ();
		return;
	}
	// (a foe down: within the director's beat, the board says so)
	if (G->vr_at38_state == 3.0f)
	{
		// (a fall wakes the director within 0.05 s)
		if (G->time < (G->vr_at38_at + 0.200000003f))
		{
			QCPP_LEAVE ();
			return;
		}
		t0 = G->ar_foes_left == (G->vr_at38_left - 1.0f);
		bi::sprintf (QS ("foes left falls (%g from %g)"), G->ar_foes_left, G->vr_at38_left);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = G->ar_score > G->vr_at38_score;
		bi::sprintf (QS ("the score rises (%g from %g)"), G->ar_score, G->vr_at38_score);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = G->vr_at38_left - 1.0f;
		float t97 = qc::VR_ARENA_BannerSeconds ();
		want = qc::VR_AT38_Fight (0.0f, G->ar_wave, t0, t97, G->ar_score).id ();
		t0 = QCPP_SEQ (qc::VR_AT38_Board (), want);
		I (OFS_RETURN) = qc::VR_AT38_Board ().id ();
		bi::sprintf (QS ("a foe down: [%s], wanted [%s]"), F (OFS_RETURN), want);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		float t98 = qc::VR_AT38_Mid ();
		qc::VR_AT_Check (float (t98 != G->vr_at38_hmid), QS ("pixels: the foes' number changes"));
		float t99 = qc::VR_AT38_Score ();
		qc::VR_AT_Check (float (t99 != G->vr_at38_hscore), QS ("pixels: the score's does"));
		float t100 = qc::VR_AT38_Wave ();
		qc::VR_AT_Check (float (t100 == G->vr_at38_hwave), QS ("pixels: the wave's tile doesn't"));
		F (OFS_RETURN) = qc::VR_AT38_Bar ();
		t0 = (F (OFS_RETURN) < G->vr_at38_bar) && (qc::VR_AT38_Bar () > 0.0f);
		F (OFS_RETURN) = qc::VR_AT38_Bar ();
		bi::sprintf (QS ("pixels: the bar falls (%g from %g)"), F (OFS_RETURN), G->vr_at38_bar);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_AT38_Keep ();
		G->vr_at38_at = G->time;
		G->vr_at38_state = 4.0f;
		QCPP_LEAVE ();
		return;
	}
	// (the time runs on, two whole seconds)
	if (G->vr_at38_state == 4.0f)
	{
		float t101 = qc::VR_ARENA_BannerSeconds ();
		if (t101 < (G->vr_at38_secs + 2.0f))
		{
			QCPP_LEAVE ();
			return;
		}
		float t102 = qc::VR_ARENA_BannerSeconds ();
		want = qc::VR_AT38_Fight (0.0f, G->ar_wave, G->ar_foes_left, t102, G->ar_score).id ();
		t0 = QCPP_SEQ (qc::VR_AT38_Board (), want);
		I (OFS_RETURN) = qc::VR_AT38_Board ().id ();
		bi::sprintf (QS ("time runs: [%s], wanted [%s]"), F (OFS_RETURN), want);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		float t103 = qc::VR_AT38_Time ();
		qc::VR_AT_Check (float (t103 != G->vr_at38_htime), QS ("pixels: the time's row changes"));
		float t104 = qc::VR_AT38_Wave ();
		qc::VR_AT_Check (float (t104 == G->vr_at38_hwave), QS ("pixels: the wave's tile doesn't"));
		float t105 = qc::VR_AT38_Score ();
		qc::VR_AT_Check (float (t105 == G->vr_at38_hscore), QS ("pixels: nor the score's"));
		bi::cvar_set (QS ("vr_arena_banners"), QS ("0"));
		G->vr_at38_state = 5.0f;
		QCPP_LEAVE ();
		return;
	}
	// (off: the boards are empty, and the image is let go; on: back at once)
	if (G->vr_at38_state == 5.0f)
	{
		if ((G->ar_bn_on != 1.0f) || (bi::panelboard_read (QS (""), 0.0f, 0.0f, 0.0f, 0.0f, 2.0f) != 0.0f))
		{
			QCPP_LEAVE ();
			return;
		}
		t0 = QCPP_SEQ (qc::VR_AT38_Board (), QS (""));
		I (OFS_RETURN) = qc::VR_AT38_Board ().id ();
		bi::sprintf (QS ("off: the boards are empty: [%s]"), F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_AT_Check (float (bi::panelboard_read (QS (""), 0.0f, 0.0f, 0.0f, 0.0f, 2.0f) == 0.0f),
		                 QS ("off: no image kept"));
		bi::cvar_set (QS ("vr_arena_banners"), QS ("1"));
		G->vr_at38_state = 6.0f;
		QCPP_LEAVE ();
		return;
	}
	if (G->vr_at38_state == 6.0f)
	{
		float t106 = qc::VR_ARENA_BannerSeconds ();
		want = qc::VR_AT38_Fight (0.0f, G->ar_wave, G->ar_foes_left, t106, G->ar_score).id ();
		t0 = QCPP_SEQ (qc::VR_AT38_Board (), want);
		I (OFS_RETURN) = qc::VR_AT38_Board ().id ();
		bi::sprintf (QS ("on again: [%s], wanted [%s]"), F (OFS_RETURN), want);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_AT_Check (float (qc::VR_AT38_Read (4.0f, 11.0f, 48.0f, 24.0f, 0.0f) > 0.0500000007f),
		                 QS ("pixels: drawn again"));
		qc::VR_AT38_Keep ();
		G->vr_at38_wave = G->ar_wave + 1.0f;
		// (the wave changes)
		qc::VR_ARENA_FastForward (G->vr_at38_wave);
		G->vr_at38_state = 7.0f;
		QCPP_LEAVE ();
		return;
	}
	if (G->vr_at38_state == 7.0f)
	{
		if (G->time < (G->ar_wave_at + 0.100000001f))
		{
			QCPP_LEAVE ();
			return;
		}
		float ternary = qc::VR_ARENA_IsBossWave (G->ar_wave) != 0.0f ? 1.0f : 0.0f;
		float t107 = qc::VR_ARENA_BannerSeconds ();
		want = qc::VR_AT38_Fight (ternary, G->vr_at38_wave, G->ar_plan_n, t107, G->ar_score).id ();
		t0 = QCPP_SEQ (qc::VR_AT38_Board (), want);
		I (OFS_RETURN) = qc::VR_AT38_Board ().id ();
		bi::sprintf (QS ("the wave changes: [%s], wanted [%s]"), F (OFS_RETURN), want);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		float t108 = qc::VR_AT38_Wave ();
		qc::VR_AT_Check (float (t108 != G->vr_at38_hwave), QS ("pixels: the wave's tile changes"));
		qc::VR_AT38_Keep ();
		// (the run's end, the board's part: the flag it reads)
		G->ar_down = 1.0f;
		G->vr_at38_state = 9.0f;
		QCPP_LEAVE ();
		return;
	}
	// (YOU FELL: over the wave's and the foes' tiles, in the warning's red)
	if (G->vr_at38_state == 9.0f)
	{
		// if(VR_ARENA_BannerShow() != AR_BANNER_SHOW_FELL || VR_AT38_Mid() == vr_at38_hmid) { return; }
		t0 = qc::VR_ARENA_BannerShow () != 3.0f;
		if (!QI (t0))
		{
			float t109 = qc::VR_AT38_Mid ();
			t1 = t109 == G->vr_at38_hmid;
		}
		if (t0 || t1)
		{
			QCPP_LEAVE ();
			return;
		}
		t0 = qc::VR_AT38_Read (4.0f, 11.0f, 126.0f, 24.0f, 3.0f) > 0.150000006f;
		F (OFS_RETURN) = qc::VR_AT38_Read (4.0f, 11.0f, 126.0f, 24.0f, 3.0f);
		bi::sprintf (QS ("pixels: YOU FELL is red (%g)"), F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = qc::VR_AT38_Read (0.0f, 0.0f, 250.0f, 1.0f, 3.0f) > 0.150000006f;
		F (OFS_RETURN) = qc::VR_AT38_Read (0.0f, 0.0f, 250.0f, 1.0f, 3.0f);
		bi::sprintf (QS ("pixels: and the frame (%g)"), F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_AT_Check (float (G->ar_run_end > 0.0f), QS ("the clock stopped"));
		qc::VR_AT38_Keep ();
		G->ar_down = 0.0f;
		G->ar_preset_over = 1.0f;
		G->vr_at38_state = 10.0f;
		QCPP_LEAVE ();
		return;
	}
	// (CLEARED)
	if (G->vr_at38_state == 10.0f)
	{
		// if(VR_ARENA_BannerShow() != AR_BANNER_SHOW_CLEAR || VR_AT38_Mid() == vr_at38_hmid) { return; }
		t0 = qc::VR_ARENA_BannerShow () != 4.0f;
		if (!QI (t0))
		{
			float t110 = qc::VR_AT38_Mid ();
			t1 = t110 == G->vr_at38_hmid;
		}
		if (t0 || t1)
		{
			QCPP_LEAVE ();
			return;
		}
		t0 = qc::VR_AT38_Read (4.0f, 11.0f, 126.0f, 24.0f, 0.0f) > 0.0500000007f;
		F (OFS_RETURN) = qc::VR_AT38_Read (4.0f, 11.0f, 126.0f, 24.0f, 0.0f);
		bi::sprintf (QS ("pixels: CLEARED is up (%g)"), F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = qc::VR_AT38_Read (4.0f, 11.0f, 126.0f, 24.0f, 3.0f) < 0.150000006f;
		F (OFS_RETURN) = qc::VR_AT38_Read (4.0f, 11.0f, 126.0f, 24.0f, 3.0f);
		bi::sprintf (QS ("pixels: and not red (%g)"), F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		G->ar_preset_over = 0.0f;
		qc::VR_AT_End ();
	}
	QCPP_LEAVE ();
	return;
}

// vr_arena_test.qc:4702
void VR_AT37_Begin ()
{
	QCPP_FN (VR_AT37_Begin);
	int p = qc::VR_PlayerAlive ().ofs ();
	if (!p)
	{
		qc::VR_AT_Check (0.0f, QS ("test 37 needs a player"));
		qc::VR_AT_End ();
		return;
	}
	if (qc::VR_ARK_Running () != 0.0f)
	{
		qc::VR_AT_Check (0.0f, QS ("test 37 runs off the arena (map e1m1)"));
		qc::VR_AT_End ();
		return;
	}
	// vr_test_flags = VR_TEST_LOUD | VR_TEST_QUIET; // (broadcast: the verdict is seen with developer 0, for -QuitOn)
	G->vr_test_flags = 3.0f;
	G->at37_save_mode = qbi::cvar_hget (G->cvarh_vr_ammobox_drops);
	qc::VR_AT_Check (float (qbi::cvar_hget (G->cvarh_vr_ammobox_drops_chance_mult) == 1.0f),
	                 QS ("the ammo box chance multiplier is at its default 1 (a tunable)"));
	// at37_had = VR_WeaponUtil_EntHasWeapon(p, WID_SUPER_SHOTGUN) + 2 * VR_WeaponUtil_EntHasWeapon(p, WID_REVOLVER) +
	float t0 = qc::VR_WeaponUtil_EntHasWeapon (Ent (p), 5.0f);
	t0 = t0 + (2.0f * qc::VR_WeaponUtil_EntHasWeapon (Ent (p), 31.0f));
	// 4 * VR_WeaponUtil_EntHasWeapon(p, WID_NAILGUN) + 8 * VR_WeaponUtil_EntHasWeapon(p, WID_SUPER_NAILGUN);
	t0 = t0 + (4.0f * qc::VR_WeaponUtil_EntHasWeapon (Ent (p), 6.0f));
	G->at37_had = t0 + (8.0f * qc::VR_WeaponUtil_EntHasWeapon (Ent (p), WID_SUPER_NAILGUN));
	G->at37_box = Ent (bi::spawn ().ofs ());
	bi::setorigin (G->at37_box, E (p)->origin + glm::vec3 (0.0f, 0.0f, 4096.0f));
	G->at37_row = 0.0f;
	G->vr_at_until = G->time + 120.0f;
	qc::VR_AT37_Row (Ent (p));
}

// vr_arena_test.qc:4719
void VR_AT37_Finish ()
{
	QCPP_FN (VR_AT37_Finish);
	int p = qc::VR_PlayerAlive ().ofs ();
	if (p)
	{
		qc::VR_AT37_Hold (Ent (p),
		                  (float)((int)G->at37_had & (int)1.0f),
		                  float ((float)((int)G->at37_had & (int)2.0f) != 0.0f),
		                  float ((float)((int)G->at37_had & (int)4.0f) != 0.0f),
		                  float ((float)((int)G->at37_had & (int)8.0f) != 0.0f));
	}
	bi::remove (G->at37_box);
	bi::cvar_set (QS ("vr_ammobox_drops"), Str (QI (bi::ftos (G->at37_save_mode).bits ())));
	qc::VR_AT_End ();
}

// vr_arena_test.qc:4731
void VR_AT37_Frame ()
{
	QCPP_FN (VR_AT37_Frame);
	float t0;
	int p = qc::VR_PlayerAlive ().ofs ();
	if (!p)
	{
		qc::VR_AT_Check (0.0f, QS ("test 37 lost its player"));
		qc::VR_AT37_Finish ();
		return;
	}
	float i = 0.0f;
	while (frame.turn () && (i < qk::AT37_BATCH))
	{
		qc::SpawnAmmoBoxWeaponsImpl (G->at37_box, Ent (p));
		i = i + 1.0f;
	}
	G->at37_done = G->at37_done + qk::AT37_BATCH;
	int e = bi::find (G->world, fld::classname, QS ("thrown_weapon")).ofs ();
	while (frame.turn () && e)
	{
		int nx = bi::find (Ent (e), fld::classname, QS ("thrown_weapon")).ofs ();
		if (E (e)->origin.z > (E (p)->origin.z + 3000.0f))
		{
			if (E (e)->weapon == WID_NAILPISTOL)
			{
				G->at37_np = G->at37_np + 1.0f;
			}
			if (E (e)->weapon == WID_REVOLVER)
			{
				G->at37_rv = G->at37_rv + 1.0f;
			}
			bi::remove (Ent (e));
		}
		e = nx;
	}
	if (G->at37_done < qk::AT37_BOXES)
	{
		return;
	}
	bi::bprint (bi::sprintf (QS ("arena37: row %g (%s): %g boxes, %g nail pistols, %g revolvers\n"),
	                         G->at37_row,
	                         G->at37_name,
	                         G->at37_done,
	                         G->at37_np,
	                         G->at37_rv));
	float rnp = G->at37_np / G->at37_done;
	float rrv = G->at37_rv / G->at37_done;
	if (G->at37_exp_np == 0.0f)
	{
		t0 = G->at37_np == 0.0f;
		bi::sprintf (QS ("%s: no nail pistol (%g)"), G->at37_name, G->at37_np);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// else { VR_AT_Check(fabs(rnp - at37_exp_np) <= AT37_TOL, sprintf("%s: nail pistol %g in %g boxes (expected %g)", at37_name, at37_np, at37_done, at37_exp_np * at3
	}
	else
	{
		t0 = qbi::fabs (rnp - G->at37_exp_np) <= qk::AT37_TOL;
		bi::sprintf (QS ("%s: nail pistol %g in %g boxes (expected %g)"),
		             G->at37_name,
		             G->at37_np,
		             G->at37_done,
		             G->at37_exp_np * G->at37_done);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	}
	if (G->at37_exp_rv == 0.0f)
	{
		t0 = G->at37_rv == 0.0f;
		bi::sprintf (QS ("%s: no revolver (%g)"), G->at37_name, G->at37_rv);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// else { VR_AT_Check(fabs(rrv - at37_exp_rv) <= AT37_TOL, sprintf("%s: revolver %g in %g boxes (expected %g)", at37_name, at37_rv, at37_done, at37_exp_rv * at37_d
	}
	else
	{
		t0 = qbi::fabs (rrv - G->at37_exp_rv) <= qk::AT37_TOL;
		bi::sprintf (QS ("%s: revolver %g in %g boxes (expected %g)"),
		             G->at37_name,
		             G->at37_rv,
		             G->at37_done,
		             G->at37_exp_rv * G->at37_done);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	}
	G->at37_row = G->at37_row + 1.0f;
	if (G->at37_row >= qk::AT37_ROWS)
	{
		qc::VR_AT37_Finish ();
		return;
	}
	qc::VR_AT37_Row (Ent (p));
}

// vr_arena_test.qc:4785
float VR_AT39_Read (float xWhat)
{
	QCPP_FN (VR_AT39_Read);
	// float(float xWhat) VR_AT39_Read = { return panelboard_read("", 0, 0, 0, 0, xWhat); }
	return bi::panelboard_read (QS (""), 0.0f, 0.0f, 0.0f, 0.0f, xWhat);
}

// vr_arena_test.qc:4789
void VR_AT39_Hand (float xLook)
{
	QCPP_FN (VR_AT39_Hand);
	if (xLook != 0.0f)
	{
		bi::localcmd (QS ("vr_mock_hand off -0.05 1.40 -0.35 0 -80 0\n"));
		return;
	}
	bi::localcmd (QS ("vr_mock_hand off -0.05 1.40 -0.35 0 90 0\n"));
}

// vr_arena_test.qc:4796
float VR_AT39_Shown (Str xWhat)
{
	QCPP_FN (VR_AT39_Shown);
	F (OFS_RETURN) = qc::VR_AT39_Read (6.0f);
	if ((F (OFS_RETURN) - G->vr_at39_taken0) < (G->ar_said_n - G->vr_at39_said0))
	{
		return 0.0f;
	}
	if (qc::VR_AT39_Read (5.0f) < 3.0f || qc::VR_AT39_Read (4.0f) < 0.0f)
	{
		return 0.0f;
	}
	float ink = qc::VR_AT39_Read (4.0f);
	float t0 = ink > 0.00300000003f;
	bi::sprintf (QS ("%s: its words in the hologram's image (ink %g)"), xWhat, ink);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	G->vr_at39_ok = G->vr_at39_ok + 1.0f;
	bi::dprint (
	    bi::sprintf (QS ("arena: test 39: %s on the wrist (ink %g, %g frames)\n"), xWhat, ink, qc::VR_AT39_Read (5.0f)));
	G->vr_at39_n = G->ar_said_n;
	return 1.0f;
}

// vr_arena_test.qc:4808
void VR_AT39_Begin ()
{
	QCPP_FN (VR_AT39_Begin);
	// vr_test_flags = VR_TEST_LOUD | VR_TEST_QUIET; // (broadcast: the verdict is seen with developer 0, for -QuitOn)
	G->vr_test_flags = 3.0f;
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check (0.0f, QS ("test 39 needs an arena map"));
		qc::VR_AT_End ();
		return;
	}
	bi::cvar_set (QS ("vr_arena_wrist"), QS ("1"));
	bi::cvar_set (QS ("vr_arena_perks"), QS ("1"));
	qc::VR_AT39_Hand (1.0f);
	G->vr_at39_n = G->ar_said_n;
	G->vr_at39_said0 = G->ar_said_n;
	G->vr_at39_taken0 = qc::VR_AT39_Read (6.0f);
	G->vr_at39_view0 = qc::VR_AT39_Read (7.0f);
	G->vr_at39_buzz0 = qc::VR_AT39_Read (8.0f);
	G->vr_at39_ok = 0.0f;
	G->vr_at39_state = 1.0f;
	G->vr_at_until = G->time + 120.0f;
}

// vr_arena_test.qc:4824
void VR_AT39_Frame ()
{
	QCPP_FN (VR_AT39_Frame);
	float t1 = F (87728); // (read before written on a path: the VM's slot)
	float t0 = G->vr_at39_state < 10.0f;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_AT39_Read (7.0f);
		t1 = F (OFS_RETURN) != G->vr_at39_view0;
	}
	if (t0 && t1)
	{
		F (OFS_RETURN) = qc::VR_AT39_Read (7.0f);
		bi::sprintf (QS ("on: an arena message showed in the middle of the view (%g)"), F (OFS_RETURN) - G->vr_at39_view0);
		qc::VR_AT_Check (0.0f, Str (QI (F (OFS_RETURN))));
		qc::VR_AT_End ();
		return;
	}
	// (the countdown to wave 1)
	if (G->vr_at39_state == 1.0f)
	{
		if ((G->ar_said_n == G->vr_at39_n) || !qc::VR_ARENA_Between () || (G->ar_count <= 0.0f))
		{
			return;
		}
		if (qc::VR_AT39_Shown (QS ("the countdown")) != 0.0f)
		{
			G->vr_at39_state = 2.0f;
		}
		return;
	}
	// (wave 1 comes in)
	if (G->vr_at39_state == 2.0f)
	{
		if (((G->ar_said_n == G->vr_at39_n) || qc::VR_ARENA_Between ()) || (G->ar_wave != 1.0f))
		{
			return;
		}
		if (!QI (qc::VR_AT39_Shown (QS ("wave 1"))))
		{
			return;
		}
		qc::VR_AT39_Hand (0.0f);
		G->vr_at39_state = 3.0f;
		return;
	}
	// (wave 1's line gone, the gadget away)
	if (G->vr_at39_state == 3.0f)
	{
		if (qc::VR_AT39_Read (5.0f) >= 0.0f)
		{
			return;
		}
		G->vr_at39_state = 4.0f;
		return;
	}
	// (its foes down: the clear comes out of view)
	if (G->vr_at39_state == 4.0f)
	{
		if (!QI (qc::VR_ARENA_Between ()))
		{
			qc::VR_AT_KillOne (1.0f);
			return;
		}
		t0 = G->ar_said_n == G->vr_at39_n;
		if (!QI (t0))
		{
			float t91 = qc::VR_AT39_Read (6.0f);
			t1 = (t91 - G->vr_at39_taken0) < (G->ar_said_n - G->vr_at39_said0);
		}
		if (t0 || t1)
		{
			return;
		}
		float t92 = qc::VR_AT39_Read (8.0f);
		t0 = t92 == (G->vr_at39_buzz0 + 1.0f);
		F (OFS_RETURN) = qc::VR_AT39_Read (8.0f);
		bi::sprintf (QS ("out of view: the clear buzzed once (%g)"), F (OFS_RETURN) - G->vr_at39_buzz0);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		G->vr_at39_frames = 0.0f;
		G->vr_at39_state = 5.0f;
		return;
	}
	// (half a second out of view: not shown)
	if (G->vr_at39_state == 5.0f)
	{
		G->vr_at39_frames = G->vr_at39_frames + 1.0f;
		if (G->vr_at39_frames < 36.0f)
		{
			return;
		}
		t0 = qc::VR_AT39_Read (5.0f) == 0.0f;
		F (OFS_RETURN) = qc::VR_AT39_Read (5.0f);
		bi::sprintf (QS ("out of view: the clear not shown (%g frames)"), F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_AT39_Hand (1.0f);
		G->vr_at39_state = 6.0f;
		return;
	}
	// (raised: the clear shows; then a perk's choice)
	if (G->vr_at39_state == 6.0f)
	{
		if (!QI (qc::VR_AT39_Shown (QS ("wave 1 clear, the wrist raised"))))
		{
			return;
		}
		qc::VR_ARK_Offer (5.0f);
		t0 = G->ark_open && (G->ark_offer_n > 0.0f);
		bi::sprintf (QS ("a perk's cards are up (%g)"), G->ark_offer_n);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_AT_Check (float (qc::VR_ARK_CardPick (0.0f) == 1.0f), QS ("the first card taken"));
		G->vr_at39_state = 7.0f;
		return;
	}
	// (the perk taken: in place of the clear, no buzz)
	if (G->vr_at39_state == 7.0f)
	{
		if (!QI (qc::VR_AT39_Shown (QS ("a perk taken"))))
		{
			return;
		}
		float t93 = qc::VR_AT39_Read (8.0f);
		t0 = t93 == (G->vr_at39_buzz0 + 1.0f);
		F (OFS_RETURN) = qc::VR_AT39_Read (8.0f);
		bi::sprintf (QS ("in view: no more buzzes (%g)"), F (OFS_RETURN) - G->vr_at39_buzz0);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// (the director's own line)
		t0 = bi::find (G->world, fld::classname, QS ("player")).bits ();
		bi::sprintf (QS ("YOU FELL AT WAVE %g\n\nscore %g\n"), G->ar_wave, G->ar_score);
		qc::VR_ARENA_Show (Ent (QI (t0)), Str (QI (F (OFS_RETURN))), 9.0f);
		G->vr_at39_state = 8.0f;
		return;
	}
	// (the fall; then off)
	if (G->vr_at39_state == 8.0f)
	{
		if (!QI (qc::VR_AT39_Shown (QS ("a fall"))))
		{
			return;
		}
		t0 = G->vr_at39_ok == 5.0f;
		bi::sprintf (QS ("five messages seen on the wrist (%g)"), G->vr_at39_ok);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		bi::cvar_set (QS ("vr_arena_wrist"), QS ("0"));
		G->vr_at39_taken0 = qc::VR_AT39_Read (6.0f);
		G->vr_at39_view0 = qc::VR_AT39_Read (7.0f);
		G->vr_at39_state = 10.0f;
		return;
	}
	// (off: the next two show in view, the wrist takes none)
	if (G->vr_at39_state == 10.0f)
	{
		t0 = G->ar_said_n < (G->vr_at39_n + 2.0f);
		if (!QI (t0))
		{
			float t94 = qc::VR_AT39_Read (7.0f);
			t1 = t94 < (G->vr_at39_view0 + 2.0f);
		}
		if (t0 || t1)
		{
			return;
		}
		float t95 = qc::VR_AT39_Read (7.0f);
		t0 = (t95 - G->vr_at39_view0) == (G->ar_said_n - G->vr_at39_n);
		F (OFS_RETURN) = qc::VR_AT39_Read (7.0f);
		bi::sprintf (QS ("off: every message in the view (%g of %g)"),
		             F (OFS_RETURN) - G->vr_at39_view0,
		             G->ar_said_n - G->vr_at39_n);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		float t96 = qc::VR_AT39_Read (6.0f);
		t0 = t96 == G->vr_at39_taken0;
		F (OFS_RETURN) = qc::VR_AT39_Read (6.0f);
		bi::sprintf (QS ("off: none on the wrist (%g)"), F (OFS_RETURN) - G->vr_at39_taken0);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_AT_End ();
	}
}

// vr_arena_test.qc:4923
void VR_AT42_Begin ()
{
	QCPP_FN (VR_AT42_Begin);
	float t0;
	int p = qc::VR_PlayerAlive ().ofs ();
	// (the map's start: its arena and its player a few frames in; the frames retry)
	if (QCPP_ENOT (G->ar_mgr) || QCPP_ENOT (p) || (G->time < 2.0f))
	{
		if (G->vr_at42_wait <= 0.0f)
		{
			G->vr_at42_wait = G->time + 30.0f;
		}
		if (G->time > G->vr_at42_wait)
		{
			qc::VR_AT_Check (0.0f, QS ("test 42 needs the arena running (vrarena) and a player"));
			qc::VR_AT_End ();
		}
		G->vr_at_step = 0.0f;
		return;
	}
	int keep = G->self.ofs ();
	QSETF (p, fld::flags, 763883, (float)((int)E (p)->flags | (int)qk::FL_GODMODE));
	// (turned to face them, level: the screenshot shows them)
	Ent (p).set (&qfields::angles, glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	Ent (p).set (&qfields::v_angle, E (p)->angles);
	Ent (p).set (&qfields::fixangle, 1.0f);
	bi::makevectors (E (p)->angles);
	float k = 0.0f;
	while (frame.turn () && (k < 3.0f))
	{
		int g_ = bi::spawn ().ofs ();
		G->self = Ent (g_);
		Ent (g_).set (&qfields::classname,
		              game::Str (k < 2.0f ? QS ("monster_knight").id () : QS ("monster_hell_knight").id ()));
		float wid = WID_SHOTGUN;
		if (k == 1.0f)
		{
			wid = WID_SUPER_NAILGUN;
		}
		if (k == 2.0f)
		{
			wid = WID_ROCKET_LAUNCHER;
		}
		game::ref (G->vr_at42_wid, k) = wid;
		glm::vec3 v0 = E (p)->origin;
		v0 = v0 + (G->v_forward * (k == 2.0f ? 300.0f : 420.0f));
		bi::setorigin (Ent (g_),
		               (v0 + (G->v_right * (k == 0.0f ? -140.0f : (k == 1.0f ? 140.0f : 0.0f)))) +
		                   glm::vec3 (0.0f, 0.0f, 24.0f));
		Ent (g_).set (&qfields::angles, glm::vec3 (0.0f, 1.0f, 0.0f) * (E (p)->angles.y + 180.0f));
		Ent (g_).set (&qfields::weapon, wid);
		G->vr_ar_hold_roll = 1.0f;
		if (k < 2.0f)
		{
			qc::monster_vr_knight ();
		}
		else
		{
			qc::monster_vr_hknight ();
		}
		G->vr_ar_hold_roll = 0.0f;
		if (k == 2.0f)
		{
			qc::VR_AgArmor_Give (Ent (g_), 3.0f, 1023.0f);
			F (OFS_RETURN) = qc::VR_ARENA_BossHealth (E (g_)->health, 1.0f);
			Ent (g_).set (&qfields::health, F (OFS_RETURN));
		}
		Ent (g_).set (&qfields::enemy, Ent (p));
		game::ref (G->vr_at42_g, k) = g_;
		G->self = Ent (keep);
		t0 = E (g_)->vr_ag_wid == wid && E (g_)->vr_ag_prop != G->world;
		bi::sprintf (QS ("%s given weapon %g holds it (%g, %s)"),
		             k < 2.0f ? QS ("a knight").id () : QS ("the death knight boss").id (),
		             wid,
		             E (g_)->vr_ag_wid,
		             QI (E (g_)->vr_ag_prop.bits ()) ? QS ("a prop in its hand").id () : QS ("nothing").id ());
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		k = k + 1.0f;
	}
	t0 = E (G->vr_at42_g[2])->vr_ar_type == 3.0f;
	bi::sprintf (QS ("the death knight boss wears red armour (type %g)"), E (G->vr_at42_g[2])->vr_ar_type);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	G->vr_at42_shot = 0.0f;
	G->vr_at_step = 1.0f;
	G->vr_at_until = G->time + 60.0f;
}

// vr_arena_test.qc:4973
void VR_AT42_Frame ()
{
	QCPP_FN (VR_AT42_Frame);
	float t1 = F (77511); // (read before written on a path: the VM's slot)
	float k, t0;
	// (still waiting for the arena and the player)
	if (G->vr_at_step == 0.0f)
	{
		qc::VR_AT42_Begin ();
		return;
	}
	int p = qc::VR_PlayerAlive ().ofs ();
	if (!p)
	{
		qc::VR_AT_Check (0.0f, QS ("the player died"));
		qc::VR_AT_End ();
		return;
	}
	// (each has fired its gun at him)
	if (G->vr_at_step == 1.0f)
	{
		float fired = 0.0f;
		k = 0.0f;
		while (frame.turn () && (k < 3.0f))
		{
			fired = fired + (E (game::at (G->vr_at42_g, k))->vr_ag_total_shots > 0.0f);
			k = k + 1.0f;
		}
		// (the boss's first shot)
		t0 = !G->vr_at42_shot;
		if (QI (t0))
		{
			t1 = E (G->vr_at42_g[2])->vr_ag_total_shots > 0.0f;
		}
		if (t0 && t1)
		{
			G->vr_at42_shot = 1.0f;
			bi::localcmd (QS ("screenshot\n"));
		}
		// (55 s for the three to fire: a knight off to the side may take its time)
		t0 = fired < 3.0f;
		if (QI (t0))
		{
			t1 = G->time < (G->vr_at_until - 5.0f);
		}
		if (t0 && t1)
		{
			return;
		}
		k = 0.0f;
		while (frame.turn () && (k < 3.0f))
		{
			t0 = E (game::at (G->vr_at42_g, k))->vr_ag_total_shots;
			t0 = t0 > 0.0f;
			if (QI (t0))
			{
				t1 = E (game::at (G->vr_at42_g, k))->vr_ag_wid;
				t1 = t1 == game::at (G->vr_at42_wid, k);
			}
			t0 = t0 && t1;
			int ternary = k < 2.0f ? QS ("a knight").id () : QS ("the death knight boss").id ();
			t1 = game::at (G->vr_at42_wid, k);
			bi::sprintf (QS ("%s fired its weapon %g at the player (%g shots)"),
			             ternary,
			             t1,
			             E (game::at (G->vr_at42_g, k))->vr_ag_total_shots);
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
			k = k + 1.0f;
		}
		G->vr_at_step = 2.0f;
		G->vr_at_until = G->time + 8.0f;
		return;
	}
	// (each felled drops its gun)
	if (G->vr_at_step == 2.0f)
	{
		// (felled, not gibbed, as test 40: its armour soaked up, a blow it shrugged off again)
		k = 0.0f;
		while (frame.turn () && (k < 3.0f))
		{
			int f = game::at (G->vr_at42_g, k);
			t1 = E (f)->takedamage;
			if ((E (f)->health > 0.0f) && t1)
			{
				game::ref (G->vr_at42_at, (k * 3.0f) / 3.0f) = E (f)->origin;
				t1 = E (f)->armorvalue;
				qc::T_Damage (Ent (f), Ent (p), Ent (p), (E (f)->health + t1) + 20.0f);
			}
			k = k + 1.0f;
		}
		float lying = 0.0f;
		k = 0.0f;
		while (frame.turn () && (k < 3.0f))
		{
			int e = bi::find (G->world, fld::classname, QS ("thrown_weapon")).ofs ();
			while (frame.turn () && e)
			{
				t0 = E (e)->weapon;
				t0 = t0 == game::at (G->vr_at42_wid, k);
				if (QI (t0))
				{
					t1 = qbi::vlen (E (e)->origin - game::at (G->vr_at42_at, (k * 3.0f) / 3.0f)) < 320.0f;
				}
				if (t0 && t1)
				{
					lying = lying + 1.0f;
					break;
				}
				e = bi::find (Ent (e), fld::classname, QS ("thrown_weapon")).ofs ();
			}
			k = k + 1.0f;
		}
		if ((lying < 3.0f) && (G->time < G->vr_at_until))
		{
			return;
		}
		int w = bi::find (G->world, fld::classname, QS ("thrown_weapon")).ofs ();
		while (frame.turn () && w)
		{
			t0 = qbi::vlen (E (w)->origin - G->vr_at42_at[0]);
			t1 = qbi::vlen (E (w)->origin - G->vr_at42_at[1]);
			F (OFS_RETURN) = qbi::vlen (E (w)->origin - G->vr_at42_at[2]);
			bi::dprint (bi::sprintf (QS ("arena: t42 lying %s (weapon %g) at %.0f / %.0f / %.0f from the three\n"),
			                         E (w)->netname.bits (),
			                         E (w)->weapon,
			                         t0,
			                         t1,
			                         F (OFS_RETURN)));
			w = bi::find (Ent (w), fld::classname, QS ("thrown_weapon")).ofs ();
		}
		t0 = lying == 3.0f;
		bi::sprintf (QS ("each felled dropped its gun by it (%g of 3)"), lying);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_GODMODE));
		qc::VR_AT_End ();
	}
}

// vr_arena_test.qc:5054
float VR_AT40_Next ()
{
	QCPP_FN (VR_AT40_Next);
	float r = G->vr_at40_row;
	float c = G->vr_at40_code + 1.0f;
	while (frame.turn () && (r < qk::AR_GUN_N))
	{
		qc::VR_ARENA_GunRowSet (r);
		if (c < G->ar_gr_lo)
		{
			c = G->ar_gr_lo;
		}
		float hi = G->ar_gr_hi;
		while (frame.turn () && (c <= hi))
		{
			if (qc::VR_AG_Decode (c) != 0.0f)
			{
				G->vr_at40_row = r;
				G->vr_at40_code = c;
				return 1.0f;
			}
			c = c + 1.0f;
		}
		r = r + 1.0f;
		c = 0.0f;
	}
	return 0.0f;
}

// vr_arena_test.qc:5074
void VR_AT40_ClearDrops ()
{
	QCPP_FN (VR_AT40_ClearDrops);
	int e = bi::find (G->world, fld::classname, QS ("thrown_weapon")).ofs ();
	while (frame.turn () && e)
	{
		int nx = bi::find (Ent (e), fld::classname, QS ("thrown_weapon")).ofs ();
		bi::remove (Ent (e));
		e = nx;
	}
}

// vr_arena_test.qc:5085
void VR_AT40_Begin ()
{
	QCPP_FN (VR_AT40_Begin);
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check (0.0f, QS ("test 40 needs the arena running (vrarena)"));
		qc::VR_AT_End ();
		return;
	}
	int p = qc::VR_PlayerAlive ().ofs ();
	if (!p)
	{
		qc::VR_AT_Check (0.0f, QS ("test 40 needs a player"));
		qc::VR_AT_End ();
		return;
	}
	// (no flare gun drawn as a second weapon: the drop is the given one)
	bi::cvar_set (QS ("vr_agrunt_flaregun"), QS ("0"));
	Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
	G->vr_at40_row = 0.0f;
	G->vr_at40_code = 0.0f;
	G->vr_at40_cases = 0.0f;
	G->vr_at40_taken = 0.0f;
	G->vr_at_step = 0.0f;
	G->vr_at_until = G->time + 240.0f;
}

// vr_arena_test.qc:5100
void VR_AT40_Frame ()
{
	QCPP_FN (VR_AT40_Frame);
	float t1 = F (77518); // (read before written on a path: the VM's slot)
	float t0;
	int name;
	int p = qc::VR_PlayerAlive ().ofs ();
	if (!p)
	{
		qc::VR_AT_Check (0.0f, QS ("the player died"));
		qc::VR_AT_End ();
		return;
	}
	int keep = G->self.ofs ();
	if (G->vr_at_step == 0.0f)
	{
		if (!QI (qc::VR_AT40_Next ()))
		{
			bi::dprint (
			    bi::sprintf (QS ("arena: t40 %g codes tried, %g taken and held\n"), G->vr_at40_cases, G->vr_at40_taken));
			t0 = (G->vr_at40_cases > 0.0f) && (G->vr_at40_taken == G->vr_at40_cases);
			bi::sprintf (QS ("every weapon of the schedule a foe drops is the player's to take (%g of %g)"),
			             G->vr_at40_taken,
			             G->vr_at40_cases);
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
			Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET));
			qc::VR_AT_End ();
			return;
		}
		G->vr_at40_cases = G->vr_at40_cases + 1.0f;
		qc::VR_AT40_ClearDrops ();
		qc::VR_AG_Decode (G->vr_at40_code);
		float wid = G->vr_ag_dec_wid;
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
		int g_ = bi::spawn ().ofs ();
		G->self = Ent (g_);
		Ent (g_).set (&qfields::classname, QS ("monster_army"));
		float slot = (G->vr_at40_cases - (5.0f * qbi::floor (G->vr_at40_cases / 5.0f))) - 2.0f;
		bi::setorigin (Ent (g_),
		               ((E (p)->origin + (G->v_forward * 128.0f)) + (G->v_right * (56.0f * slot))) +
		                   glm::vec3 (0.0f, 0.0f, 8.0f));
		Ent (g_).set (&qfields::angles, glm::vec3 (0.0f, 1.0f, 0.0f) * (E (p)->angles.y + 180.0f));
		Ent (g_).set (&qfields::weapon, G->vr_at40_code);
		// (as VR_ARENA_SpawnMonster spawns a wave's humanoid: its plan's weapon held)
		G->vr_ar_hold_roll = 1.0f;
		qc::monster_vr_grunt ();
		G->vr_ar_hold_roll = 0.0f;
		G->self = Ent (keep);
		name = qc::VR_ARENA_GunName (G->vr_at40_row).id ();
		bi::dprint (bi::sprintf (QS ("arena: t40 row %g (%s) code %g: grunt holds %g (%s)\n"),
		                         G->vr_at40_row,
		                         name,
		                         G->vr_at40_code,
		                         E (g_)->vr_ag_wid,
		                         E (g_)->vr_ag_prop ? QS ("a prop in its hand").id () : QS ("nothing").id ()));
		t0 = (E (g_)->vr_ag_wid == wid) && (E (g_)->vr_ag_prop != G->world);
		bi::sprintf (QS ("%s (code %g): a grunt given it holds it"), name, G->vr_at40_code);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		G->vr_at40_g = Ent (g_);
		G->vr_at40_at = G->time;
		G->vr_at_step = 2.0f;
		return;
	}
	// (felled once it has started: a monster takes no damage before its first think)
	if (G->vr_at_step == 2.0f)
	{
		int f = G->vr_at40_g.ofs ();
		if ((E (f)->takedamage == qk::DAMAGE_NO) && (G->time < (G->vr_at40_at + 2.0f)))
		{
			return;
		}
		G->vr_at40_org = E (f)->origin;
		qc::T_Damage (Ent (f), Ent (p), Ent (p), E (f)->health + 20.0f);
		// (a blow it shrugged off: again next frame)
		if ((E (f)->health > 0.0f) && (G->time < (G->vr_at40_at + 2.0f)))
		{
			return;
		}
		t0 = E (f)->health <= 0.0f;
		I (OFS_RETURN) = qc::VR_ARENA_GunName (G->vr_at40_row).id ();
		bi::sprintf (QS ("%s (code %g): its grunt felled (health %g)"), F (OFS_RETURN), G->vr_at40_code, E (f)->health);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		G->vr_at40_at = G->time;
		G->vr_at_step = 1.0f;
		return;
	}
	name = qc::VR_ARENA_GunName (G->vr_at40_row).id ();
	// (a gun: its trigger held a frame at a time until it fires, as a hand holds it)
	if (G->vr_at_step == 3.0f)
	{
		G->self = Ent (p);
		qc::W_Attack ();
		G->self = Ent (keep);
		float now = qc::VRGetEntWeaponClip (Ent (p), qk::cVR_MainHand);
		if ((now >= G->vr_at40_clip) && (G->time < (G->vr_at40_at + 1.5f)))
		{
			return;
		}
		bi::dprint (bi::sprintf (QS ("arena: t40 %s: fired, %g -> %g rounds\n"), name, G->vr_at40_clip, now));
		t0 = now < G->vr_at40_clip;
		bi::sprintf (QS ("%s fires in the player's hand (%g -> %g rounds)"), name, G->vr_at40_clip, now);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		if (now < G->vr_at40_clip)
		{
			G->vr_at40_taken = G->vr_at40_taken + 1.0f;
		}
		qc::VRSetEntWeapon (Ent (p), qk::cVR_MainHand, WID_FIST);
		G->vr_at_step = 0.0f;
		return;
	}
	qc::VR_AG_Decode (G->vr_at40_code);
	float want = G->vr_ag_dec_wid;
	float wantFlags = G->vr_ag_dec_flags;
	int w = G->world.ofs ();
	int e = bi::find (G->world, fld::classname, QS ("thrown_weapon")).ofs ();
	while (frame.turn () && e)
	{
		t0 = E (e)->weapon == want;
		if (QI (t0))
		{
			t1 = qbi::vlen (E (e)->origin - G->vr_at40_org) < 320.0f;
		}
		if (t0 && t1)
		{
			w = e;
		}
		e = bi::find (Ent (e), fld::classname, QS ("thrown_weapon")).ofs ();
	}
	if (QCPP_ENOT (w) && G->time < (G->vr_at40_at + 2.0f))
	{
		return;
	}
	G->vr_at_step = 0.0f;
	t0 = w != G->world.ofs ();
	bi::sprintf (QS ("%s (code %g): dropped, it lies on the floor"), name, G->vr_at40_code);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	if (!w)
	{
		return;
	}
	G->self = Ent (p);
	qc::VR_ClassTest_Take (Ent (w));
	G->self = Ent (keep);
	// float held = VRGetEntWeapon(p, cVR_MainHand);
	float held = E (p)->weapon + (E (p)->weapon2 * 0.0f);
	// float flags = VRGetEntWeaponFlags(p, cVR_MainHand);
	float flags = E (p)->weaponflags + (E (p)->weaponflags2 * 0.0f);
	// float kindMask = QVR_WPNFLAG_SWORD_KIND | QVR_WPNFLAG_USE_SECONDARY_AMMO;
	float kindMask = 3841.0f;
	float ok = (held == want) &&
	           (want != WID_SWORD || (float)((int)flags & (int)kindMask) == (float)((int)wantFlags & (int)kindMask));
	bi::sprintf (QS ("%s (code %g): taken, the main hand holds it (weapon %g flags %g)"), name, G->vr_at40_code, held, flags);
	qc::VR_AT_Check (ok, Str (QI (F (OFS_RETURN))));
	float cls_ = qc::VR_AG_Class (want);
	if ((ok && (cls_ != VR_AG_CLASS_MELEE)) && (cls_ != VR_AG_CLASS_FISTS))
	{
		G->vr_at40_clip = qc::VRGetEntWeaponClip (Ent (p), qk::cVR_MainHand);
		bi::dprint (bi::sprintf (QS ("arena: t40 %s: taken with %g rounds in it\n"), name, G->vr_at40_clip));
		float t4 = G->vr_at40_clip > 0.0f;
		bi::sprintf (QS ("%s: it comes loaded (%g)"), name, G->vr_at40_clip);
		qc::VR_AT_Check (t4, Str (QI (F (OFS_RETURN))));
		Ent (p).set (&qfields::attack_finished, 0.0f);
		G->vr_at40_at = G->time;
		G->vr_at_step = 3.0f;
		return;
	}
	if (ok != 0.0f)
	{
		G->vr_at40_taken = G->vr_at40_taken + 1.0f;
	}
	qc::VRSetEntWeapon (Ent (p), qk::cVR_MainHand, WID_FIST);
}

// vr_arena_test.qc:5213
void VR_ARENA_Test_Frame ()
{
	QCPP_FN (VR_ARENA_Test_Frame);
	int ternary;
	float c = qbi::cvar_hget (G->cvarh_vr_arena_test);
	if (c == 0.0f)
	{
		if (G->vr_at_case != 0.0f)
		{
			qc::VR_AT_Restore ();
			qc::VR_AT_DirBack ();
			qc::VR_AT_SetSkill (G->vr_at_skill0);
			G->vr_at_case = 0.0f;
			bi::dprint (QS ("arena: test stopped\n"));
		}
		return;
	}
	if (G->vr_at_case == 0.0f)
	{
		G->vr_at_case = c;
		qc::VR_Test_BeginFlags (QS ("arena"), qk::VR_TEST_QUIET);
		G->vr_at_step = 0.0f;
		G->vr_at_until = G->time + 30.0f;
		qc::VR_AT_Save ();
		G->vr_at_skill0 = qbi::cvar_hget (G->cvarh_skill);
		qc::VR_AT_SetDefaults ();
		G->vr_at_dir0 = G->ar_dir;
		// (the classic waves: the tests' numbers are theirs)
		if (qc::VR_AT_Classic (c) != 0.0f)
		{
			G->ar_dir = 0.0f;
		}
		if (qc::VR_ARENA_DirOn () != 0.0f)
		{
			ternary = QS ("budget").id ();
		}
		else
		{
			ternary = QS ("classic").id ();
		}
		bi::dprint (bi::sprintf (QS ("arena: test %g begin (%s director)\n"), c, ternary));
		if (c == 1.0f)
		{
			qc::VR_AT_Plans ();
			qc::VR_AT_HookCheck ();
			qc::VR_AT_End ();
			return;
		}
		if (c == 2.0f)
		{
			qc::VR_AT2_Begin ();
			return;
		}
		if (c == 3.0f)
		{
			qc::VR_AT3_Begin ();
			return;
		}
		if (c == 4.0f)
		{
			qc::VR_AT4_Begin ();
			return;
		}
		if (c == 5.0f)
		{
			qc::VR_AT5_Begin ();
			return;
		}
		if (c == 6.0f)
		{
			qc::VR_AT6_Begin ();
			return;
		}
		if (c == 7.0f)
		{
			qc::VR_AT7_Begin ();
			return;
		}
		if (c == 8.0f)
		{
			qc::VR_AT8_Begin ();
			return;
		}
		if (c == 9.0f)
		{
			qc::VR_AT9_Begin ();
			return;
		}
		if (c == 10.0f)
		{
			qc::VR_AT10_Begin ();
			return;
		}
		if (c == 11.0f)
		{
			qc::VR_AT11_Begin ();
			return;
		}
		if (c == 12.0f)
		{
			qc::VR_AT12_Run ();
			return;
		}
		if (c == 13.0f)
		{
			qc::VR_AT13_Begin ();
			return;
		}
		if (c == 14.0f)
		{
			qc::VR_AT14_Begin ();
			return;
		}
		if (c == 15.0f)
		{
			qc::VR_AT15_Begin ();
			return;
		}
		if (c == 16.0f)
		{
			qc::VR_AT16_Begin ();
			return;
		}
		if (c == 17.0f)
		{
			qc::VR_AT17_Run ();
			qc::VR_AT_End ();
			return;
		}
		// (its frame: once the strip has been)
		if (c == 18.0f)
		{
			return;
		}
		if (c == 19.0f)
		{
			qc::VR_AT19_Begin ();
			return;
		}
		if (c == 30.0f)
		{
			qc::VR_AT30_Begin ();
			return;
		}
		if (c == 31.0f)
		{
			qc::VR_AT31_Run ();
			qc::VR_AT_End ();
			return;
		}
		if (c == 32.0f)
		{
			qc::VR_AT32_Begin ();
			return;
		}
		if (c == 33.0f)
		{
			qc::VR_AT33_Run ();
			qc::VR_AT_End ();
			return;
		}
		if (c == 34.0f)
		{
			qc::VR_AT34_Run ();
			qc::VR_AT_End ();
			return;
		}
		if (c == 35.0f)
		{
			qc::VR_AT35_Begin ();
			return;
		}
		if (c == 36.0f)
		{
			qc::VR_AT36_Begin ();
			return;
		}
		if (c == 37.0f)
		{
			qc::VR_AT37_Begin ();
			return;
		}
		if (c == 38.0f)
		{
			qc::VR_AT38_Begin ();
			return;
		}
		if (c == 39.0f)
		{
			qc::VR_AT39_Begin ();
			return;
		}
		if (c == 40.0f)
		{
			qc::VR_AT40_Begin ();
			return;
		}
		if (c == 41.0f)
		{
			qc::VR_AT41_Begin ();
			return;
		}
		if (c == 42.0f)
		{
			qc::VR_AT42_Begin ();
			return;
		}
		if (c == 43.0f)
		{
			qc::VR_AT43_Begin ();
			return;
		}
		// if(c == 44) { VR_AT44_Begin(); return; } // (vr_arena_coop_test.cpp)
		if (c == 44.0f)
		{
			qc::VR_AT44_Begin ();
			return;
		}
		// if(c == 45) { VR_AT45_Begin(); return; } // (vr_arena_coop_test.cpp)
		if (c == 45.0f)
		{
			qc::VR_AT45_Begin ();
			return;
		}
		// if(c == 46) { VR_AT46_Begin(); return; } // (vr_arena_ogre_test.cpp)
		if (c == 46.0f)
		{
			qc::VR_AT46_Begin ();
			return;
		}
		qc::VR_AT_Check (0.0f, QS ("no such arena test"));
		qc::VR_AT_End ();
		return;
	}
	// (a different case asked for while one runs: the running one finishes)
	if (G->vr_at_case != c)
	{
		return;
	}
	if (G->time > G->vr_at_until)
	{
		qc::VR_AT_Check (0.0f, QS ("the test timed out"));
		qc::VR_AT_End ();
		return;
	}
	if (G->vr_at_case == 2.0f)
	{
		qc::VR_AT2_Frame ();
		return;
	}
	if (G->vr_at_case == 3.0f)
	{
		qc::VR_AT3_Frame ();
		return;
	}
	if (G->vr_at_case == 4.0f)
	{
		qc::VR_AT4_Frame ();
		return;
	}
	if (G->vr_at_case == 5.0f)
	{
		qc::VR_AT5_Frame ();
		return;
	}
	if (G->vr_at_case == 6.0f)
	{
		qc::VR_AT6_Frame ();
		return;
	}
	if (G->vr_at_case == 7.0f)
	{
		qc::VR_AT7_Frame ();
		return;
	}
	if (G->vr_at_case == 8.0f)
	{
		qc::VR_AT8_Frame ();
		return;
	}
	if (G->vr_at_case == 9.0f)
	{
		qc::VR_AT9_Frame ();
		return;
	}
	if (G->vr_at_case == 10.0f)
	{
		qc::VR_AT10_Frame ();
		return;
	}
	if (G->vr_at_case == 11.0f)
	{
		qc::VR_AT11_Frame ();
		return;
	}
	if (G->vr_at_case == 12.0f)
	{
		qc::VR_AT12_Frame ();
		return;
	}
	if (G->vr_at_case == 13.0f)
	{
		qc::VR_AT13_Frame ();
		return;
	}
	if (G->vr_at_case == 14.0f)
	{
		qc::VR_AT14_Frame ();
		return;
	}
	if (G->vr_at_case == 15.0f)
	{
		qc::VR_AT15_Frame ();
		return;
	}
	if (G->vr_at_case == 16.0f)
	{
		qc::VR_AT16_Frame ();
		return;
	}
	if (G->vr_at_case == 18.0f)
	{
		qc::VR_AT18_Frame ();
		return;
	}
	if (G->vr_at_case == 19.0f)
	{
		qc::VR_AT19_Frame ();
		return;
	}
	if (G->vr_at_case == 30.0f)
	{
		qc::VR_AT30_Frame ();
		return;
	}
	if (G->vr_at_case == 32.0f)
	{
		qc::VR_AT32_Frame ();
		return;
	}
	if (G->vr_at_case == 35.0f)
	{
		qc::VR_AT35_Frame ();
		return;
	}
	if (G->vr_at_case == 36.0f)
	{
		qc::VR_AT36_Frame ();
		return;
	}
	if (G->vr_at_case == 37.0f)
	{
		qc::VR_AT37_Frame ();
		return;
	}
	if (G->vr_at_case == 38.0f)
	{
		qc::VR_AT38_Frame ();
		return;
	}
	if (G->vr_at_case == 39.0f)
	{
		qc::VR_AT39_Frame ();
		return;
	}
	if (G->vr_at_case == 40.0f)
	{
		qc::VR_AT40_Frame ();
		return;
	}
	if (G->vr_at_case == 41.0f)
	{
		qc::VR_AT41_Frame ();
		return;
	}
	if (G->vr_at_case == 42.0f)
	{
		qc::VR_AT42_Frame ();
		return;
	}
	if (G->vr_at_case == 43.0f)
	{
		qc::VR_AT43_Frame ();
		return;
	}
	if (G->vr_at_case == 44.0f)
	{
		qc::VR_AT44_Frame ();
		return;
	}
	if (G->vr_at_case == 45.0f)
	{
		qc::VR_AT45_Frame ();
		return;
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
