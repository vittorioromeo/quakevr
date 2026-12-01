// vr_agarmor.cpp -- the game code of QuakeC's vr_agarmor.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_agarmor.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/player.h"
#include "decls/vr_arena.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_carry.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_agarmor.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
constexpr int vr_ar_cut_at = 15012;
constexpr int vr_ar_cut_ang = 15057;
constexpr int vr_ar_pel = 15123;
constexpr int vr_ar_share = 15139;
constexpr int vr_ar_cut_ent = 15010;
constexpr int vr_ar_cut_mask = 15011;
constexpr int world = 30;
constexpr int parm0 = 4;
constexpr int VR_AR_SLOTS_ = 688;
constexpr int parm1 = 7;
constexpr int return_ = 1;
constexpr int parm2 = 10;
constexpr int parm3 = 13;
constexpr int parm4 = 16;
} // namespace g
namespace fld
{
constexpr int vr_ar_mask = 987;
constexpr int classname = 28;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AgArmor_Share = 3449;
constexpr int VR_AgArmor_Bit = 3450;
constexpr int VR_AgArmor_On = 3451;
constexpr int VR_AgArmor_Frac = 3452;
constexpr int VR_AgArmor_Full = 3453;
constexpr int VR_AgArmor_ShareOf = 3454;
constexpr int VR_AgArmor_PoolScale = 3455;
constexpr int VR_AgArmor_FullOf = 3456;
constexpr int VR_AgArmor_Wear = 3457;
constexpr int VR_AgArmor_Give = 3458;
constexpr int VR_AgArmor_SetCmd = 3459;
constexpr int VR_AgArmor_Rand = 3460;
constexpr int VR_AgArmor_SkillValue = 3461;
constexpr int VR_AgArmor_Roll = 3462;
constexpr int VR_AgArmor_Spawn = 3463;
constexpr int VR_AgArmor_Toolgun = 3464;
constexpr int VR_AgArmor_ModelOf = 3465;
constexpr int VR_AgArmor_Model = 3466;
constexpr int VR_AgArmor_PrecacheOf = 3467;
constexpr int VR_BeastArmour_Precache = 3468;
constexpr int VR_BeastArmour_Spawn = 3469;
constexpr int VR_AgArmor_DebrisTime = 3470;
constexpr int VR_AgArmor_DebrisFade = 3471;
constexpr int VR_AgArmor_DebrisGrabbed = 3472;
constexpr int VR_AgArmor_DebrisOf = 3473;
constexpr int VR_AgArmor_DebrisAt = 3474;
constexpr int VR_AgArmor_DebrisBroken = 3475;
constexpr int VR_AgArmor_Debris = 3476;
constexpr int VR_AgArmor_Break = 3477;
constexpr int VR_AgArmor_Shed = 3478;
constexpr int VR_AgArmor_CutPrepare = 3479;
constexpr int VR_AgArmor_Holds = 3481;
constexpr int VR_AgArmor_Flight = 3482;
constexpr int VR_AgArmor_Shot = 3483;
constexpr int VR_AgArmor_PushScale = 3484;
constexpr int VR_AgArmor_PieceAt = 3485;
constexpr int VR_AgArmor_Through = 3486;
constexpr int VR_AgArmor_HitFx = 3487;
constexpr int VR_AgArmor_PelletsClear = 3488;
constexpr int VR_AgArmor_PelletAdd = 3489;
constexpr int VR_AgArmor_Guard = 3490;
constexpr int VR_AgArmor_Damage = 3491;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm agarmor_piece_g_split_in_two {57980}; // "agarmor: piece %g split in two (%s, %s), %g apart\n"
constexpr game::StrImm agarmor_piece_g_stops_the_cut {57994}; // "agarmor: piece %g stops the cut\n"
constexpr game::StrImm agarmor_s_gibbed_g_plates_shed {57982}; // "agarmor: %s gibbed: %g plates shed (pieces %g)\n"
constexpr game::StrImm agarmor_s_kind_g_piece_g {57981}; // "agarmor: %s (kind %g): piece %g broke (left %g)\n"
constexpr game::StrImm agarmor_s_kind_g_wears_type {57877}; // "agarmor: %s (kind %g) wears type %g, pieces %g\n"
constexpr game::StrImm agarmor_s_wears_type_g_pieces {57978}; // "agarmor: %s wears type %g, pieces %g\n"
constexpr game::StrImm agarmor_the_helmet_stops_the_head {57993}; // "agarmor: the helmet stops the head pop\n"
constexpr game::StrImm agarmor_toolgun_s_kind_g_wears {57890}; // "agarmor: toolgun: %s (kind %g) wears type %g, pieces %g\n"
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm bounds_check_failed_nl {76599}; // "bounds check failed\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm items_armor1_wav {53900}; // "items/armor1.wav"
constexpr game::StrImm monster_demon1 {53520}; // "monster_demon1"
constexpr game::StrImm monster_dog {53519}; // "monster_dog"
constexpr game::StrImm monster_ogre {53624}; // "monster_ogre"
constexpr game::StrImm monster_wizard {53633}; // "monster_wizard"
constexpr game::StrImm progs_soldier_mdl {55480}; // "progs/soldier.mdl"
constexpr game::StrImm progs_soldier_mdl_plate0 {57891}; // "progs/soldier.mdl#plate0"
constexpr game::StrImm progs_soldier_mdl_plate1 {57892}; // "progs/soldier.mdl#plate1"
constexpr game::StrImm progs_soldier_mdl_plate2 {57893}; // "progs/soldier.mdl#plate2"
constexpr game::StrImm progs_soldier_mdl_plate3 {57894}; // "progs/soldier.mdl#plate3"
constexpr game::StrImm progs_soldier_mdl_plate4 {57895}; // "progs/soldier.mdl#plate4"
constexpr game::StrImm progs_soldier_mdl_plate5 {57896}; // "progs/soldier.mdl#plate5"
constexpr game::StrImm progs_soldier_mdl_plate6 {57897}; // "progs/soldier.mdl#plate6"
constexpr game::StrImm progs_soldier_mdl_plate7 {57898}; // "progs/soldier.mdl#plate7"
constexpr game::StrImm progs_soldier_mdl_plate8 {57899}; // "progs/soldier.mdl#plate8"
constexpr game::StrImm progs_soldier_mdl_plate9 {57900}; // "progs/soldier.mdl#plate9"
constexpr game::StrImm progs_vrbody_mdl {57956}; // "progs/vrbody.mdl"
constexpr game::StrImm progs_vrbody_mdl_plate0 {57957}; // "progs/vrbody.mdl#plate0"
constexpr game::StrImm progs_vrbody_mdl_plate1 {57958}; // "progs/vrbody.mdl#plate1"
constexpr game::StrImm progs_vrbody_mdl_plate2 {57959}; // "progs/vrbody.mdl#plate2"
constexpr game::StrImm progs_vrbody_mdl_plate3 {57960}; // "progs/vrbody.mdl#plate3"
constexpr game::StrImm progs_vrbody_mdl_plate4 {57961}; // "progs/vrbody.mdl#plate4"
constexpr game::StrImm progs_vrbody_mdl_plate5 {57962}; // "progs/vrbody.mdl#plate5"
constexpr game::StrImm progs_vrbody_mdl_plate6 {57963}; // "progs/vrbody.mdl#plate6"
constexpr game::StrImm progs_vrbody_mdl_plate7 {57964}; // "progs/vrbody.mdl#plate7"
constexpr game::StrImm progs_vrbody_mdl_plate8 {57965}; // "progs/vrbody.mdl#plate8"
constexpr game::StrImm progs_vrbody_mdl_plate9 {57966}; // "progs/vrbody.mdl#plate9"
constexpr game::StrImm progs_vrdcrossbow_mdl {57923}; // "progs/vrdcrossbow.mdl"
constexpr game::StrImm progs_vrdcrossbow_mdl_plate0 {57924}; // "progs/vrdcrossbow.mdl#plate0"
constexpr game::StrImm progs_vrdcrossbow_mdl_plate1 {57925}; // "progs/vrdcrossbow.mdl#plate1"
constexpr game::StrImm progs_vrdcrossbow_mdl_plate2 {57926}; // "progs/vrdcrossbow.mdl#plate2"
constexpr game::StrImm progs_vrdcrossbow_mdl_plate3 {57927}; // "progs/vrdcrossbow.mdl#plate3"
constexpr game::StrImm progs_vrdcrossbow_mdl_plate4 {57928}; // "progs/vrdcrossbow.mdl#plate4"
constexpr game::StrImm progs_vrdcrossbow_mdl_plate5 {57929}; // "progs/vrdcrossbow.mdl#plate5"
constexpr game::StrImm progs_vrdcrossbow_mdl_plate6 {57930}; // "progs/vrdcrossbow.mdl#plate6"
constexpr game::StrImm progs_vrdcrossbow_mdl_plate7 {57931}; // "progs/vrdcrossbow.mdl#plate7"
constexpr game::StrImm progs_vrdcrossbow_mdl_plate8 {57932}; // "progs/vrdcrossbow.mdl#plate8"
constexpr game::StrImm progs_vrdcrossbow_mdl_plate9 {57933}; // "progs/vrdcrossbow.mdl#plate9"
constexpr game::StrImm progs_vrdguard_mdl {57912}; // "progs/vrdguard.mdl"
constexpr game::StrImm progs_vrdguard_mdl_plate0 {57913}; // "progs/vrdguard.mdl#plate0"
constexpr game::StrImm progs_vrdguard_mdl_plate1 {57914}; // "progs/vrdguard.mdl#plate1"
constexpr game::StrImm progs_vrdguard_mdl_plate2 {57915}; // "progs/vrdguard.mdl#plate2"
constexpr game::StrImm progs_vrdguard_mdl_plate3 {57916}; // "progs/vrdguard.mdl#plate3"
constexpr game::StrImm progs_vrdguard_mdl_plate4 {57917}; // "progs/vrdguard.mdl#plate4"
constexpr game::StrImm progs_vrdguard_mdl_plate5 {57918}; // "progs/vrdguard.mdl#plate5"
constexpr game::StrImm progs_vrdguard_mdl_plate6 {57919}; // "progs/vrdguard.mdl#plate6"
constexpr game::StrImm progs_vrdguard_mdl_plate7 {57920}; // "progs/vrdguard.mdl#plate7"
constexpr game::StrImm progs_vrdguard_mdl_plate8 {57921}; // "progs/vrdguard.mdl#plate8"
constexpr game::StrImm progs_vrdguard_mdl_plate9 {57922}; // "progs/vrdguard.mdl#plate9"
constexpr game::StrImm progs_vrenforcer_mdl {57901}; // "progs/vrenforcer.mdl"
constexpr game::StrImm progs_vrenforcer_mdl_plate0 {57902}; // "progs/vrenforcer.mdl#plate0"
constexpr game::StrImm progs_vrenforcer_mdl_plate1 {57903}; // "progs/vrenforcer.mdl#plate1"
constexpr game::StrImm progs_vrenforcer_mdl_plate2 {57904}; // "progs/vrenforcer.mdl#plate2"
constexpr game::StrImm progs_vrenforcer_mdl_plate3 {57905}; // "progs/vrenforcer.mdl#plate3"
constexpr game::StrImm progs_vrenforcer_mdl_plate4 {57906}; // "progs/vrenforcer.mdl#plate4"
constexpr game::StrImm progs_vrenforcer_mdl_plate5 {57907}; // "progs/vrenforcer.mdl#plate5"
constexpr game::StrImm progs_vrenforcer_mdl_plate6 {57908}; // "progs/vrenforcer.mdl#plate6"
constexpr game::StrImm progs_vrenforcer_mdl_plate7 {57909}; // "progs/vrenforcer.mdl#plate7"
constexpr game::StrImm progs_vrenforcer_mdl_plate8 {57910}; // "progs/vrenforcer.mdl#plate8"
constexpr game::StrImm progs_vrenforcer_mdl_plate9 {57911}; // "progs/vrenforcer.mdl#plate9"
constexpr game::StrImm progs_vrgrunt_mdl {57967}; // "progs/vrgrunt.mdl"
constexpr game::StrImm progs_vrgrunt_mdl_plate0 {57968}; // "progs/vrgrunt.mdl#plate0"
constexpr game::StrImm progs_vrgrunt_mdl_plate1 {57969}; // "progs/vrgrunt.mdl#plate1"
constexpr game::StrImm progs_vrgrunt_mdl_plate2 {57970}; // "progs/vrgrunt.mdl#plate2"
constexpr game::StrImm progs_vrgrunt_mdl_plate3 {57971}; // "progs/vrgrunt.mdl#plate3"
constexpr game::StrImm progs_vrgrunt_mdl_plate4 {57972}; // "progs/vrgrunt.mdl#plate4"
constexpr game::StrImm progs_vrgrunt_mdl_plate5 {57973}; // "progs/vrgrunt.mdl#plate5"
constexpr game::StrImm progs_vrgrunt_mdl_plate6 {57974}; // "progs/vrgrunt.mdl#plate6"
constexpr game::StrImm progs_vrgrunt_mdl_plate7 {57975}; // "progs/vrgrunt.mdl#plate7"
constexpr game::StrImm progs_vrgrunt_mdl_plate8 {57976}; // "progs/vrgrunt.mdl#plate8"
constexpr game::StrImm progs_vrgrunt_mdl_plate9 {57977}; // "progs/vrgrunt.mdl#plate9"
constexpr game::StrImm progs_vrhknight_mdl {57945}; // "progs/vrhknight.mdl"
constexpr game::StrImm progs_vrhknight_mdl_plate0 {57946}; // "progs/vrhknight.mdl#plate0"
constexpr game::StrImm progs_vrhknight_mdl_plate1 {57947}; // "progs/vrhknight.mdl#plate1"
constexpr game::StrImm progs_vrhknight_mdl_plate2 {57948}; // "progs/vrhknight.mdl#plate2"
constexpr game::StrImm progs_vrhknight_mdl_plate3 {57949}; // "progs/vrhknight.mdl#plate3"
constexpr game::StrImm progs_vrhknight_mdl_plate4 {57950}; // "progs/vrhknight.mdl#plate4"
constexpr game::StrImm progs_vrhknight_mdl_plate5 {57951}; // "progs/vrhknight.mdl#plate5"
constexpr game::StrImm progs_vrhknight_mdl_plate6 {57952}; // "progs/vrhknight.mdl#plate6"
constexpr game::StrImm progs_vrhknight_mdl_plate7 {57953}; // "progs/vrhknight.mdl#plate7"
constexpr game::StrImm progs_vrhknight_mdl_plate8 {57954}; // "progs/vrhknight.mdl#plate8"
constexpr game::StrImm progs_vrhknight_mdl_plate9 {57955}; // "progs/vrhknight.mdl#plate9"
constexpr game::StrImm progs_vrknight_mdl {57934}; // "progs/vrknight.mdl"
constexpr game::StrImm progs_vrknight_mdl_plate0 {57935}; // "progs/vrknight.mdl#plate0"
constexpr game::StrImm progs_vrknight_mdl_plate1 {57936}; // "progs/vrknight.mdl#plate1"
constexpr game::StrImm progs_vrknight_mdl_plate2 {57937}; // "progs/vrknight.mdl#plate2"
constexpr game::StrImm progs_vrknight_mdl_plate3 {57938}; // "progs/vrknight.mdl#plate3"
constexpr game::StrImm progs_vrknight_mdl_plate4 {57939}; // "progs/vrknight.mdl#plate4"
constexpr game::StrImm progs_vrknight_mdl_plate5 {57940}; // "progs/vrknight.mdl#plate5"
constexpr game::StrImm progs_vrknight_mdl_plate6 {57941}; // "progs/vrknight.mdl#plate6"
constexpr game::StrImm progs_vrknight_mdl_plate7 {57942}; // "progs/vrknight.mdl#plate7"
constexpr game::StrImm progs_vrknight_mdl_plate8 {57943}; // "progs/vrknight.mdl#plate8"
constexpr game::StrImm progs_vrknight_mdl_plate9 {57944}; // "progs/vrknight.mdl#plate9"
constexpr game::StrImm vr_ar_debris {57979}; // "vr_ar_debris"
constexpr game::StrImm vr_armor_crack_wav {57876}; // "vr/armor_crack.wav"
constexpr game::StrImm weapons_ric1_wav {56971}; // "weapons/ric1.wav"
constexpr game::StrImm weapons_ric2_wav {56972}; // "weapons/ric2.wav"
constexpr game::StrImm weapons_ric3_wav {56973}; // "weapons/ric3.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_agarmor.qc:728
void ArraySet_vr_ar_cut_at (float indexs___, glm::vec3 value___)
{
	QCPP_ENTERF (24880);
	// vector vr_ar_cut_at[15];  // (VR_AR_SLOTS)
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
						G->vr_ar_cut_at[0] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 2.0f)
					{
						G->vr_ar_cut_at[1] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 3.0f)
					{
						G->vr_ar_cut_at[2] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 4.0f)
				{
					G->vr_ar_cut_at[3] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 5.0f)
				{
					G->vr_ar_cut_at[4] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 6.0f)
				{
					G->vr_ar_cut_at[5] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 7.0f)
				{
					G->vr_ar_cut_at[6] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 12.0f)
			{
				if (indexs___ < 8.0f)
				{
					G->vr_ar_cut_at[7] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 9.0f)
				{
					G->vr_ar_cut_at[8] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 10.0f)
				{
					G->vr_ar_cut_at[9] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 11.0f)
				{
					G->vr_ar_cut_at[10] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 12.0f)
			{
				G->vr_ar_cut_at[11] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 13.0f)
			{
				G->vr_ar_cut_at[12] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 14.0f)
			{
				G->vr_ar_cut_at[13] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 15.0f)
			{
				G->vr_ar_cut_at[14] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_agarmor.qc:729
void ArraySet_vr_ar_cut_ang (float indexs___, glm::vec3 value___)
{
	QCPP_ENTERF (24881);
	// vector vr_ar_cut_ang[15];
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
						G->vr_ar_cut_ang[0] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 2.0f)
					{
						G->vr_ar_cut_ang[1] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 3.0f)
					{
						G->vr_ar_cut_ang[2] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 4.0f)
				{
					G->vr_ar_cut_ang[3] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 5.0f)
				{
					G->vr_ar_cut_ang[4] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 6.0f)
				{
					G->vr_ar_cut_ang[5] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 7.0f)
				{
					G->vr_ar_cut_ang[6] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 12.0f)
			{
				if (indexs___ < 8.0f)
				{
					G->vr_ar_cut_ang[7] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 9.0f)
				{
					G->vr_ar_cut_ang[8] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 10.0f)
				{
					G->vr_ar_cut_ang[9] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 11.0f)
				{
					G->vr_ar_cut_ang[10] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 12.0f)
			{
				G->vr_ar_cut_ang[11] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 13.0f)
			{
				G->vr_ar_cut_ang[12] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 14.0f)
			{
				G->vr_ar_cut_ang[13] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 15.0f)
			{
				G->vr_ar_cut_ang[14] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_agarmor.qc:728
void ArrayGet_vr_ar_cut_at (float __indexg)
{
	QCPP_ENTERF (24882);
	// vector vr_ar_cut_at[15];  // (VR_AR_SLOTS)
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 8.0f)
		{
			if (__indexg < 4.0f)
			{
				if (__indexg < 1.0f)
				{
					QCPP_RETURNG (g::vr_ar_cut_at);
					return;
				}
				if (__indexg < 2.0f)
				{
					QCPP_RETURNG (g::vr_ar_cut_at + 3);
					return;
				}
				if (__indexg < 3.0f)
				{
					QCPP_RETURNG (g::vr_ar_cut_at + 6);
					return;
				}
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::vr_ar_cut_at + 9);
				return;
			}
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG (g::vr_ar_cut_at + 12);
				return;
			}
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG (g::vr_ar_cut_at + 15);
				return;
			}
			if (__indexg < 7.0f)
			{
				QCPP_RETURNG (g::vr_ar_cut_at + 18);
				return;
			}
		}
		if (__indexg < 12.0f)
		{
			if (__indexg < 8.0f)
			{
				QCPP_RETURNG (g::vr_ar_cut_at + 21);
				return;
			}
			if (__indexg < 9.0f)
			{
				QCPP_RETURNG (g::vr_ar_cut_at + 24);
				return;
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG (g::vr_ar_cut_at + 27);
				return;
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG (g::vr_ar_cut_at + 30);
				return;
			}
		}
		if (__indexg < 12.0f)
		{
			QCPP_RETURNG (g::vr_ar_cut_at + 33);
			return;
		}
		if (__indexg < 13.0f)
		{
			QCPP_RETURNG (g::vr_ar_cut_at + 36);
			return;
		}
		if (__indexg < 14.0f)
		{
			QCPP_RETURNG (g::vr_ar_cut_at + 39);
			return;
		}
		if (__indexg < 15.0f)
		{
			QCPP_RETURNG (g::vr_ar_cut_at + 42);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 15.0f));
	QCPP_RETURNG (g::vr_ar_cut_at + 42);
	return;
}

// vr_agarmor.qc:729
void ArrayGet_vr_ar_cut_ang (float __indexg)
{
	QCPP_ENTERF (24883);
	// vector vr_ar_cut_ang[15];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 8.0f)
		{
			if (__indexg < 4.0f)
			{
				if (__indexg < 1.0f)
				{
					QCPP_RETURNG (g::vr_ar_cut_ang);
					return;
				}
				if (__indexg < 2.0f)
				{
					QCPP_RETURNG (g::vr_ar_cut_ang + 3);
					return;
				}
				if (__indexg < 3.0f)
				{
					QCPP_RETURNG (g::vr_ar_cut_ang + 6);
					return;
				}
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::vr_ar_cut_ang + 9);
				return;
			}
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG (g::vr_ar_cut_ang + 12);
				return;
			}
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG (g::vr_ar_cut_ang + 15);
				return;
			}
			if (__indexg < 7.0f)
			{
				QCPP_RETURNG (g::vr_ar_cut_ang + 18);
				return;
			}
		}
		if (__indexg < 12.0f)
		{
			if (__indexg < 8.0f)
			{
				QCPP_RETURNG (g::vr_ar_cut_ang + 21);
				return;
			}
			if (__indexg < 9.0f)
			{
				QCPP_RETURNG (g::vr_ar_cut_ang + 24);
				return;
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG (g::vr_ar_cut_ang + 27);
				return;
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG (g::vr_ar_cut_ang + 30);
				return;
			}
		}
		if (__indexg < 12.0f)
		{
			QCPP_RETURNG (g::vr_ar_cut_ang + 33);
			return;
		}
		if (__indexg < 13.0f)
		{
			QCPP_RETURNG (g::vr_ar_cut_ang + 36);
			return;
		}
		if (__indexg < 14.0f)
		{
			QCPP_RETURNG (g::vr_ar_cut_ang + 39);
			return;
		}
		if (__indexg < 15.0f)
		{
			QCPP_RETURNG (g::vr_ar_cut_ang + 42);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 15.0f));
	QCPP_RETURNG (g::vr_ar_cut_ang + 42);
	return;
}

// vr_agarmor.qc:945
void ArraySet_vr_ar_pel (float indexs___, float value___)
{
	QCPP_ENTERF (24884);
	// float vr_ar_pel[15]; // (VR_AR_SLOTS)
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
						G->vr_ar_pel[0] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 2.0f)
					{
						G->vr_ar_pel[1] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 3.0f)
					{
						G->vr_ar_pel[2] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 4.0f)
				{
					G->vr_ar_pel[3] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 5.0f)
				{
					G->vr_ar_pel[4] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 6.0f)
				{
					G->vr_ar_pel[5] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 7.0f)
				{
					G->vr_ar_pel[6] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 12.0f)
			{
				if (indexs___ < 8.0f)
				{
					G->vr_ar_pel[7] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 9.0f)
				{
					G->vr_ar_pel[8] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 10.0f)
				{
					G->vr_ar_pel[9] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 11.0f)
				{
					G->vr_ar_pel[10] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 12.0f)
			{
				G->vr_ar_pel[11] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 13.0f)
			{
				G->vr_ar_pel[12] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 14.0f)
			{
				G->vr_ar_pel[13] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 15.0f)
			{
				G->vr_ar_pel[14] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_agarmor.qc:945
void ArrayGet_vr_ar_pel (float __indexg)
{
	QCPP_ENTERF (24885);
	// float vr_ar_pel[15]; // (VR_AR_SLOTS)
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 8.0f)
		{
			if (__indexg < 4.0f)
			{
				if (__indexg < 1.0f)
				{
					QCPP_RETURNG (g::vr_ar_pel);
					return;
				}
				if (__indexg < 2.0f)
				{
					QCPP_RETURNG (g::vr_ar_pel + 1);
					return;
				}
				if (__indexg < 3.0f)
				{
					QCPP_RETURNG (g::vr_ar_pel + 2);
					return;
				}
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::vr_ar_pel + 3);
				return;
			}
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG (g::vr_ar_pel + 4);
				return;
			}
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG (g::vr_ar_pel + 5);
				return;
			}
			if (__indexg < 7.0f)
			{
				QCPP_RETURNG (g::vr_ar_pel + 6);
				return;
			}
		}
		if (__indexg < 12.0f)
		{
			if (__indexg < 8.0f)
			{
				QCPP_RETURNG (g::vr_ar_pel + 7);
				return;
			}
			if (__indexg < 9.0f)
			{
				QCPP_RETURNG (g::vr_ar_pel + 8);
				return;
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG (g::vr_ar_pel + 9);
				return;
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG (g::vr_ar_pel + 10);
				return;
			}
		}
		if (__indexg < 12.0f)
		{
			QCPP_RETURNG (g::vr_ar_pel + 11);
			return;
		}
		if (__indexg < 13.0f)
		{
			QCPP_RETURNG (g::vr_ar_pel + 12);
			return;
		}
		if (__indexg < 14.0f)
		{
			QCPP_RETURNG (g::vr_ar_pel + 13);
			return;
		}
		if (__indexg < 15.0f)
		{
			QCPP_RETURNG (g::vr_ar_pel + 14);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 15.0f));
	QCPP_RETURNG (g::vr_ar_pel + 14);
	return;
}

// vr_agarmor.qc:976
void ArraySet_vr_ar_share (float indexs___, float value___)
{
	QCPP_ENTERF (24886);
	// float vr_ar_share[15];  // this hit's share per piece (VR_AR_SLOTS)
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
						G->vr_ar_share[0] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 2.0f)
					{
						G->vr_ar_share[1] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 3.0f)
					{
						G->vr_ar_share[2] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 4.0f)
				{
					G->vr_ar_share[3] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 5.0f)
				{
					G->vr_ar_share[4] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 6.0f)
				{
					G->vr_ar_share[5] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 7.0f)
				{
					G->vr_ar_share[6] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 12.0f)
			{
				if (indexs___ < 8.0f)
				{
					G->vr_ar_share[7] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 9.0f)
				{
					G->vr_ar_share[8] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 10.0f)
				{
					G->vr_ar_share[9] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 11.0f)
				{
					G->vr_ar_share[10] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 12.0f)
			{
				G->vr_ar_share[11] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 13.0f)
			{
				G->vr_ar_share[12] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 14.0f)
			{
				G->vr_ar_share[13] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 15.0f)
			{
				G->vr_ar_share[14] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_agarmor.qc:976
void ArrayGet_vr_ar_share (float __indexg)
{
	QCPP_ENTERF (24887);
	// float vr_ar_share[15];  // this hit's share per piece (VR_AR_SLOTS)
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 8.0f)
		{
			if (__indexg < 4.0f)
			{
				if (__indexg < 1.0f)
				{
					QCPP_RETURNG (g::vr_ar_share);
					return;
				}
				if (__indexg < 2.0f)
				{
					QCPP_RETURNG (g::vr_ar_share + 1);
					return;
				}
				if (__indexg < 3.0f)
				{
					QCPP_RETURNG (g::vr_ar_share + 2);
					return;
				}
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::vr_ar_share + 3);
				return;
			}
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG (g::vr_ar_share + 4);
				return;
			}
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG (g::vr_ar_share + 5);
				return;
			}
			if (__indexg < 7.0f)
			{
				QCPP_RETURNG (g::vr_ar_share + 6);
				return;
			}
		}
		if (__indexg < 12.0f)
		{
			if (__indexg < 8.0f)
			{
				QCPP_RETURNG (g::vr_ar_share + 7);
				return;
			}
			if (__indexg < 9.0f)
			{
				QCPP_RETURNG (g::vr_ar_share + 8);
				return;
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG (g::vr_ar_share + 9);
				return;
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG (g::vr_ar_share + 10);
				return;
			}
		}
		if (__indexg < 12.0f)
		{
			QCPP_RETURNG (g::vr_ar_share + 11);
			return;
		}
		if (__indexg < 13.0f)
		{
			QCPP_RETURNG (g::vr_ar_share + 12);
			return;
		}
		if (__indexg < 14.0f)
		{
			QCPP_RETURNG (g::vr_ar_share + 13);
			return;
		}
		if (__indexg < 15.0f)
		{
			QCPP_RETURNG (g::vr_ar_share + 14);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 15.0f));
	QCPP_RETURNG (g::vr_ar_share + 14);
	return;
}


// vr_agarmor.qc:30
float VR_AgArmor_Share (float i)
{
	const FnFrame frame (fnum::VR_AgArmor_Share);
	// if(i == 0) return 30;
	if (i == 0.0f)
	{
		return 30.0f;
	}
	// if(i == 1) return 12;
	if (i == 1.0f)
	{
		return 12.0f;
	}
	// if(i < 4) return 7;
	if (i < 4.0f)
	{
		return 7.0f;
	}
	// if(i < 6) return 6;
	if (i < 6.0f)
	{
		return 6.0f;
	}
	// if(i < 8) return 8;
	if (i < 8.0f)
	{
		return 8.0f;
	}
	// return 6;
	return 6.0f;
}

// vr_agarmor.qc:40
float VR_AgArmor_Bit (float i)
{
	const FnFrame frame (fnum::VR_AgArmor_Bit);
	float b;
	// float b = 1;
	b = 1.0f;
	// while(i > 0)
	for (;;)
	{
		frame.loop ();
		if (!(i > 0.0f))
			break;
		// b = b * 2;
		b = b * 2.0f;
		// i = i - 1;
		i = i - 1.0f;
	}
	// }
	// return b;
	return b;
}

// vr_agarmor.qc:50
float VR_AgArmor_On (Ent e, float i)
{
	const FnFrame frame (fnum::VR_AgArmor_On);
	float t0;
	// float(entity e, float i) VR_AgArmor_On = { return (e.vr_ar_mask & VR_AgArmor_Bit(i)) != 0; };
	t0 = E (e)->vr_ar_mask;
	t0 = (float)((int)t0 & (int)qc::VR_AgArmor_Bit (i));
	return t0 != 0.0f;
}

// vr_agarmor.qc:54
float VR_AgArmor_Frac (float type)
{
	const FnFrame frame (fnum::VR_AgArmor_Frac);
	// if(type >= 3) return 0.8;
	if (type >= 3.0f)
	{
		return 0.800000012f;
	}
	// if(type == 2) return 0.6;
	if (type == 2.0f)
	{
		return 0.600000024f;
	}
	// return 0.3;
	return 0.300000012f;
}

// vr_agarmor.qc:61
float VR_AgArmor_Full (float type, float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_Full);
	float t0;
	// float(float type, float i) VR_AgArmor_Full = { return max(1, rint((50 + 50 * type) * VR_AgArmor_Share(i) / 96)); };
	t0 = 50.0f + (50.0f * type);
	t0 = t0 * qc::VR_AgArmor_Share (i);
	return qbi::max_ (1.0f, qbi::rint (t0 / 96.0f));
}

// vr_agarmor.qc:68
float VR_AgArmor_ShareOf (Ent e, float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_ShareOf);
	float slots, owner, ternary, t0;
	glm::vec3 v0;
	// float slots = ragdollbone(e, '0 0 0', QVR_ARMOR_BEAST);
	slots = bi::ragdollbone (e, glm::vec3 (0.0f, 0.0f, 0.0f), G->QVR_ARMOR_BEAST_);
	// if(slots <= 0)
	if (slots <= 0.0f)
	{
		// return VR_AgArmor_Share(i);
		return qc::VR_AgArmor_Share (i);
	}
	// float owner = ragdollbone(e, [4, i, 0], QVR_ARMOR_BEAST);
	v0.x = 4.0f;
	v0.y = i;
	v0.z = 0.0f;
	owner = bi::ragdollbone (e, v0, G->QVR_ARMOR_BEAST_);
	// owner = owner >= 0 ? owner : i;
	if (owner >= 0.0f)
	{
		ternary = owner;
	}
	else
	{
		ternary = i;
	}
	owner = ternary;
	// return VR_AgArmor_Share(owner) / max(1, ragdollbone(e, [5, i, 0], QVR_ARMOR_BEAST));
	F (OFS_RETURN) = qc::VR_AgArmor_Share (owner);
	v0.x = 5.0f;
	v0.y = i;
	v0.z = 0.0f;
	t0 = F (OFS_RETURN);
	t0 = t0 / qbi::max_ (1.0f, bi::ragdollbone (e, v0, G->QVR_ARMOR_BEAST_));
	return t0;
}

// vr_agarmor.qc:82
float VR_AgArmor_PoolScale (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_PoolScale);
	float h, ternary, ternary_77502, ternary_77503, ternary_77504, ternary_77505;
	int t0;
	// float h = e.classname == "monster_dog" ? cvarh_vr_agarmor_pool_dog : e.classname == "monster_ogre" ? cvarh_vr_agarmor_pool_ogre :
	if (QCPP_SEQ (E (e)->classname, qstr::monster_dog))
	{
		ternary = G->cvarh_vr_agarmor_pool_dog;
	}
	else
	{
		if (QCPP_SEQ (E (e)->classname, qstr::monster_ogre))
		{
			ternary_77502 = G->cvarh_vr_agarmor_pool_ogre;
			// e.classname == "monster_wizard" ? cvarh_vr_agarmor_pool_scrag : e.classname == "monster_demon1" ? cvarh_vr_agarmor_pool_fiend : 0;
		}
		else
		{
			if (QCPP_SEQ (E (e)->classname, qstr::monster_wizard))
			{
				ternary_77503 = G->cvarh_vr_agarmor_pool_scrag;
			}
			else
			{
				if (QCPP_SEQ (E (e)->classname, qstr::monster_demon1))
				{
					ternary_77504 = G->cvarh_vr_agarmor_pool_fiend;
				}
				else
				{
					ternary_77504 = 0.0f;
				}
				ternary_77503 = ternary_77504;
			}
			ternary_77502 = ternary_77503;
		}
		ternary = ternary_77502;
	}
	h = ternary;
	// return h ? max(0, cvar_hget(h)) : 1;
	if (h != 0.0f)
	{
		t0 = QI (qbi::max_ (0.0f, qbi::cvar_hget (h)));
		ternary_77505 = QF (t0);
		return ternary_77505;
	}
	ternary_77505 = 1.0f;
	return ternary_77505;
}

// vr_agarmor.qc:90
float VR_AgArmor_FullOf (Ent e, float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_FullOf);
	float scale, ternary, t0;
	// float scale = ragdollbone(e, '0 0 0', QVR_ARMOR_BEAST) > 0 ? VR_AgArmor_PoolScale(e) : 1;
	t0 = bi::ragdollbone (e, glm::vec3 (0.0f, 0.0f, 0.0f), G->QVR_ARMOR_BEAST_) > 0.0f;
	if (QI (t0))
	{
		t0 = qc::VR_AgArmor_PoolScale (e);
		ternary = t0;
	}
	else
	{
		ternary = 1.0f;
	}
	scale = ternary;
	// return max(1, rint((50 + 50 * e.vr_ar_type) * VR_AgArmor_ShareOf(e, i) / 96 * scale));
	t0 = 50.0f + (50.0f * E (e)->vr_ar_type);
	t0 = t0 * qc::VR_AgArmor_ShareOf (e, i);
	return qbi::max_ (1.0f, qbi::rint ((t0 / 96.0f) * scale));
}

// vr_agarmor.qc:98
void VR_AgArmor_Wear (Ent e, float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_Wear);
	float b, left, t0;
	// float b = VR_AgArmor_Bit(i);
	b = qc::VR_AgArmor_Bit (i);
	// e.vr_ar_wear = e.vr_ar_wear - (e.vr_ar_wear & b);
	t0 = E (e)->vr_ar_wear - (float)((int)E (e)->vr_ar_wear & (int)b);
	e.set (&qfields::vr_ar_wear, t0);
	// e.vr_ar_wear2 = e.vr_ar_wear2 - (e.vr_ar_wear2 & b);
	t0 = E (e)->vr_ar_wear2 - (float)((int)E (e)->vr_ar_wear2 & (int)b);
	e.set (&qfields::vr_ar_wear2, t0);
	// if(!VR_AgArmor_On(e, i))
	t0 = qc::VR_AgArmor_On (e, i);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// float left = e.vr_ar_hp[i] / VR_AgArmor_FullOf(e, i);
	t0 = QCPP_LOADF (e, (qc::ArrayGet_vr_ar_hp (i), I (OFS_RETURN)));
	left = t0 / qc::VR_AgArmor_FullOf (e, i);
	// if(left <= 0.66) e.vr_ar_wear = e.vr_ar_wear | b;
	if (left <= 0.660000026f)
	{
		e.set (&qfields::vr_ar_wear, (float)((int)E (e)->vr_ar_wear | (int)b));
	}
	// if(left <= 0.33) e.vr_ar_wear2 = e.vr_ar_wear2 | b;
	if (left <= 0.330000013f)
	{
		e.set (&qfields::vr_ar_wear2, (float)((int)E (e)->vr_ar_wear2 | (int)b));
	}
	// };
}

// vr_agarmor.qc:113
void VR_AgArmor_Give (Ent e, float type, float mask)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_Give);
	float i, beast, owner, ternary, on, ternary_77507, t0, t1;
	glm::vec3 v0;
	// float beast = ragdollbone(e, '0 0 0', QVR_ARMOR_BEAST);
	beast = bi::ragdollbone (e, glm::vec3 (0.0f, 0.0f, 0.0f), G->QVR_ARMOR_BEAST_);
	// if(beast > 0)
	if (beast > 0.0f)
	{
		// if((mask & 1) && !vr_ar_give_exact) // (the Armour Studio's part worn alone: that piece alone, agarmor::give exact)
		t0 = (float)((int)mask & (int)1.0f);
		if (t0 && (!G->vr_ar_give_exact))
		{
			// mask = mask | ragdollbone(e, '1 0 0', QVR_ARMOR_BEAST);
			mask = (float)((int)mask | (int)bi::ragdollbone (e, glm::vec3 (1.0f, 0.0f, 0.0f), G->QVR_ARMOR_BEAST_));
		}
		// for(i = VR_AR_PIECES; i < VR_AR_SLOTS; i++)
		i = G->MOVETYPE_BOUNCE_;
		for (;;)
		{
			frame.loop ();
			if (!(i < G->VR_GRAB_AMMO_POUCH_))
				break;
			// float owner = ragdollbone(e, [4, i, 0], QVR_ARMOR_BEAST);
			v0.x = 4.0f;
			v0.y = i;
			v0.z = 0.0f;
			owner = bi::ragdollbone (e, v0, G->QVR_ARMOR_BEAST_);
			// if(owner >= 0 && owner < VR_AR_PIECES && (mask & VR_AgArmor_Bit(owner)))
			t1 = owner < G->MOVETYPE_BOUNCE_;
			t0 = (owner >= 0.0f) && t1;
			if (QI (t0))
			{
				t1 = (float)((int)mask & (int)qc::VR_AgArmor_Bit (owner));
			}
			if (t0 && t1)
			{
				// mask = mask | VR_AgArmor_Bit(i);
				mask = (float)((int)mask | (int)qc::VR_AgArmor_Bit (i));
			}
			// }
			i = i + 1.0f;
		}
		// mask = mask & beast;
		mask = (float)((int)mask & (int)beast);
	}
	// e.vr_ar_type = type;
	e.set (&qfields::vr_ar_type, type);
	// e.vr_ar_mask = (type > 0) ? mask : 0;
	if (type > 0.0f)
	{
		ternary = mask;
	}
	else
	{
		ternary = 0.0f;
	}
	e.set (&qfields::vr_ar_mask, ternary);
	// e.vr_ar_wear = 0;
	e.set (&qfields::vr_ar_wear, 0.0f);
	// e.vr_ar_wear2 = 0;
	e.set (&qfields::vr_ar_wear2, 0.0f);
	// for(i = 0; i < VR_AR_SLOTS; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->VR_GRAB_AMMO_POUCH_))
			break;
		// float on = (e.vr_ar_type > 0) && VR_AgArmor_On(e, i);
		t0 = E (e)->vr_ar_type > 0.0f;
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_AgArmor_On (e, i);
		}
		on = t0 && F (OFS_RETURN);
		// e.vr_ar_hp[i] = on ? VR_AgArmor_FullOf(e, i) : 0;
		qc::ArrayGet_vr_ar_hp (i);
		t1 = F (OFS_RETURN);
		if (on != 0.0f)
		{
			t0 = qc::VR_AgArmor_FullOf (e, i);
			ternary_77507 = t0;
		}
		else
		{
			ternary_77507 = 0.0f;
		}
		QSETF (e, QI (t1), 235596, ternary_77507);
		// }
		i = i + 1.0f;
	}
	// if(type > 0)
	if (type > 0.0f)
	{
		// precache_sound("items/armor1.wav");
		bi::precache_sound (qstr::items_armor1_wav);
		// precache_sound("vr/armor_crack.wav"); // (VR_AgArmor_Break's)
		bi::precache_sound (qstr::vr_armor_crack_wav);
	}
	// };
}

// vr_agarmor.qc:155
float VR_AgArmor_SetCmd (Ent e, float type, float pieces)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_SetCmd);
	float t1 = F (82832); // (read before written on a path: the VM's slot)
	float ternary, t0;
	// if(!(e.flags & FL_MONSTER) && !e.vr_corpse)
	t0 = !(float)((int)E (e)->flags & (int)G->FL_MONSTER_);
	if (QI (t0))
	{
		t1 = !E (e)->vr_corpse;
	}
	if (t0 && t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// vr_ar_give_exact = (pieces & VR_AR_EXACT) ? 1 : 0;
	if ((float)((int)pieces & (int)G->FL_FORCEGRABBABLE_) != 0.0f)
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	G->vr_ar_give_exact = ternary;
	// VR_AgArmor_Give(e, max(0, min(3, type)), pieces - (pieces & VR_AR_EXACT));
	F (OFS_RETURN) = qbi::min_ (3.0f, type);
	F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
	qc::VR_AgArmor_Give (e, F (OFS_RETURN), pieces - (float)((int)pieces & (int)G->FL_FORCEGRABBABLE_));
	// vr_ar_give_exact = 0;
	G->vr_ar_give_exact = 0.0f;
	// dprint(sprintf("agarmor: %s (kind %g) wears type %g, pieces %g\n", e.classname, e.vr_ag_kind, e.vr_ar_type, e.vr_ar_mask));
	bi::dprint (bi::sprintf (qstr::agarmor_s_kind_g_wears_type,
	                         E (e)->classname.bits (),
	                         E (e)->vr_ag_kind,
	                         E (e)->vr_ar_type,
	                         E (e)->vr_ar_mask));
	// return TRUE;
	return G->TRUE_;
}

// vr_agarmor.qc:178
float VR_AgArmor_Rand (float k, glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_Rand);
	float a, x, s, o, t0;
	// float a = 0.6180339887;
	a = 0.618034005f;
	// if(k == 1) a = 0.7548776662;
	if (k == 1.0f)
	{
		a = 0.754877687f;
		// else if(k == 2) a = 0.5698402910;
	}
	else if (k == 2.0f)
	{
		a = 0.569840312f;
		// else if(k >= 3) a = 0.4142135624 + k * 0.0731;
	}
	else if (k >= 3.0f)
	{
		a = 0.414213568f + (k * 0.0731000006f);
	}
	// float x = vr_ar_seq * a + at_x * 0.0137 + at_y * 0.0071 + at_z * 0.0029 + k * 0.31;
	t0 = (G->vr_ar_seq * a) + (at.x * 0.0137f);
	t0 = t0 + (at.y * 0.00710000005f);
	t0 = t0 + (at.z * 0.00289999996f);
	x = t0 + (k * 0.310000002f);
	// if(vr_map_content_seed > 0) // (the map's content seed, vr_fresh_map_seeds: another spread each new start; 0 as before)
	if (G->vr_map_content_seed > 0.0f)
	{
		// float s = vr_map_content_seed - 30011 * floor(vr_map_content_seed / 30011);
		t0 = 30011.0f * qbi::floor (G->vr_map_content_seed / 30011.0f);
		s = G->vr_map_content_seed - t0;
		// float o = (s + 1) * (0.3819660113 + k * 0.1234);
		o = (s + 1.0f) * (0.381966025f + (k * 0.123400003f));
		// x = x + (o - floor(o));
		t0 = o - qbi::floor (o);
		x = x + t0;
	}
	// return x - floor(x);
	t0 = x - qbi::floor (x);
	return t0;
}

// vr_agarmor.qc:196
float VR_AgArmor_SkillValue (float sk, float what)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_SkillValue);
	float h, ternary, ternary_77503, ternary_77504, ternary_77505, ternary_77506, ternary_77507, ternary_77508,
	    ternary_77509;
	// if(sk <= 0)
	if (sk <= 0.0f)
	{
		// h = what == 0 ? cvarh_vr_agarmor_skill0 : (what == 1 ? cvarh_vr_agarmor_skill0_type : cvarh_vr_agarmor_skill0_pieces);
		if (what == 0.0f)
		{
			ternary = G->cvarh_vr_agarmor_skill0;
		}
		else
		{
			if (what == 1.0f)
			{
				ternary_77503 = G->cvarh_vr_agarmor_skill0_type;
			}
			else
			{
				ternary_77503 = G->cvarh_vr_agarmor_skill0_pieces;
			}
			ternary = ternary_77503;
		}
		h = ternary;
		// else if(sk == 1)
	}
	else if (sk == 1.0f)
	{
		// h = what == 0 ? cvarh_vr_agarmor_skill1 : (what == 1 ? cvarh_vr_agarmor_skill1_type : cvarh_vr_agarmor_skill1_pieces);
		if (what == 0.0f)
		{
			ternary_77504 = G->cvarh_vr_agarmor_skill1;
		}
		else
		{
			if (what == 1.0f)
			{
				ternary_77505 = G->cvarh_vr_agarmor_skill1_type;
			}
			else
			{
				ternary_77505 = G->cvarh_vr_agarmor_skill1_pieces;
			}
			ternary_77504 = ternary_77505;
		}
		h = ternary_77504;
		// else if(sk == 2)
	}
	else if (sk == 2.0f)
	{
		// h = what == 0 ? cvarh_vr_agarmor_skill2 : (what == 1 ? cvarh_vr_agarmor_skill2_type : cvarh_vr_agarmor_skill2_pieces);
		if (what == 0.0f)
		{
			ternary_77506 = G->cvarh_vr_agarmor_skill2;
		}
		else
		{
			if (what == 1.0f)
			{
				ternary_77507 = G->cvarh_vr_agarmor_skill2_type;
			}
			else
			{
				ternary_77507 = G->cvarh_vr_agarmor_skill2_pieces;
			}
			ternary_77506 = ternary_77507;
		}
		h = ternary_77506;
		// else
		// h = what == 0 ? cvarh_vr_agarmor_skill3 : (what == 1 ? cvarh_vr_agarmor_skill3_type : cvarh_vr_agarmor_skill3_pieces);
	}
	else
	{
		if (what == 0.0f)
		{
			ternary_77508 = G->cvarh_vr_agarmor_skill3;
		}
		else
		{
			if (what == 1.0f)
			{
				ternary_77509 = G->cvarh_vr_agarmor_skill3_type;
			}
			else
			{
				ternary_77509 = G->cvarh_vr_agarmor_skill3_pieces;
			}
			ternary_77508 = ternary_77509;
		}
		h = ternary_77508;
		// return cvar_hget(h);
	}
	return qbi::cvar_hget (h);
}

// vr_agarmor.qc:211
void VR_AgArmor_Roll (float sk, glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_Roll);
	float t1 = F (82832); // (read before written on a path: the VM's slot)
	float chance, boost, best, n, ternary, left, k, i, tries, t0;
	// vr_ar_seq = vr_ar_seq + 1;
	G->vr_ar_seq = G->vr_ar_seq + 1.0f;
	// vr_ar_roll_type = 0;
	G->vr_ar_roll_type = 0.0f;
	// vr_ar_roll_mask = 0;
	G->vr_ar_roll_mask = 0.0f;
	// sk = max(0, min(3, floor(sk)));
	sk = qbi::max_ (0.0f, qbi::min_ (3.0f, qbi::floor (sk)));
	// float chance = VR_AgArmor_SkillValue(sk, 0);
	chance = qc::VR_AgArmor_SkillValue (sk, 0.0f);
	// if(cvar_hget(cvarh_vr_run_armoredfoes)) // (Armored Foes: one the skill left bare armoured after all, at this chance)
	t0 = qbi::cvar_hget (G->cvarh_vr_run_armoredfoes) != 0.0f;
	if (QI (t0))
	{
		// float boost = min(1, max(0, cvar_hget(cvarh_vr_armoredfoes_chance)));
		boost = qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_armoredfoes_chance)));
		// chance = 1 - (1 - min(1, max(0, chance))) * (1 - boost);
		t0 = 1.0f - qbi::min_ (1.0f, qbi::max_ (0.0f, chance));
		t1 = 1.0f - boost;
		chance = 1.0f - (t0 * t1);
	}
	// if(chance <= 0 || VR_AgArmor_Rand(0, at) >= chance)
	t0 = chance <= 0.0f;
	if (!QI (t0))
	{
		t1 = qc::VR_AgArmor_Rand (0.0f, at) >= chance;
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// float best = max(1, min(3, floor(VR_AgArmor_SkillValue(sk, 1))));
	best = qbi::max_ (1.0f, qbi::min_ (3.0f, qbi::floor (qc::VR_AgArmor_SkillValue (sk, 1.0f))));
	// vr_ar_roll_type = 1 + min(best - 1, floor(VR_AgArmor_Rand(1, at) * best));
	t0 = best - 1.0f;
	G->vr_ar_roll_type = 1.0f + qbi::min_ (t0, qbi::floor (qc::VR_AgArmor_Rand (1.0f, at) * best));
	// float n = max(1, min(VR_AR_PIECES, floor(VR_AgArmor_SkillValue(sk, 2))));
	F (OFS_RETURN) = qbi::floor (qc::VR_AgArmor_SkillValue (sk, 2.0f));
	n = qbi::max_ (1.0f, qbi::min_ (G->MOVETYPE_BOUNCE_, F (OFS_RETURN)));
	// vr_ar_roll_mask = n >= 2 ? 3 : 1;
	if (n >= 2.0f)
	{
		ternary = 3.0f;
	}
	else
	{
		ternary = 1.0f;
	}
	G->vr_ar_roll_mask = ternary;
	// float left = n - 2;
	left = n - 2.0f;
	// float k = 3;
	k = 3.0f;
	// while(left > 0)
	for (;;)
	{
		frame.loop ();
		if (!(left > 0.0f))
			break;
		// float i = 2 + floor(VR_AgArmor_Rand(k, at) * 8);
		i = 2.0f + qbi::floor (qc::VR_AgArmor_Rand (k, at) * 8.0f);
		// k = k + 1;
		k = k + 1.0f;
		// float tries = 0;
		tries = 0.0f;
		// while(vr_ar_roll_mask & VR_AgArmor_Bit(i))
	s235841:
		frame.loop ();
		F (OFS_RETURN) = qc::VR_AgArmor_Bit (i);
		if ((float)((int)G->vr_ar_roll_mask & (int)F (OFS_RETURN)) != 0.0f)
		{
			// i = 2 + (i - 1) - 8 * floor((i - 1) / 8); // (the next one round: 2..9)
			t0 = 2.0f + (i - 1.0f);
			t1 = 8.0f * qbi::floor ((i - 1.0f) / 8.0f);
			i = t0 - t1;
			// tries = tries + 1;
			tries = tries + 1.0f;
			// if(tries > 8) break;
			if (!(tries > 8.0f))
				goto s235841;
		}
		// vr_ar_roll_mask = vr_ar_roll_mask | VR_AgArmor_Bit(i);
		F (OFS_RETURN) = qc::VR_AgArmor_Bit (i);
		G->vr_ar_roll_mask = (float)((int)G->vr_ar_roll_mask | (int)F (OFS_RETURN));
		// left = left - 1;
		left = left - 1.0f;
	}
	// }
	// };
}

// vr_agarmor.qc:252
void VR_AgArmor_Spawn (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_Spawn);
	// if(e.vr_ag_kind <= 5)
	if (E (e)->vr_ag_kind <= 5.0f)
	{
		// VR_AgArmor_PrecacheOf(e.model); // (its plates ahead of its first break; the level's load did the armed kinds)
		qc::VR_AgArmor_PrecacheOf (E (e)->model);
	}
	// if(e.vr_ag_kind > 5 || deathmatch || vr_ar_hold_roll) // (VR_AM_GRUNT 0, VR_AM_ENFORCER 1, VR_AM_KNIGHT 2, VR_AM_DKNIGHT 3, VR_AM_DGUARD 4, VR_AM_DCROSSBOW 5: v
	if (((E (e)->vr_ag_kind > 5.0f) || G->deathmatch) || G->vr_ar_hold_roll)
	{
		// return; // (P2: the enforcer too, by the same chances: no free set; the knights too (agent/dknight))
		return;
	}
	// VR_AgArmor_Roll(cvar_hget(cvarh_skill), e.origin);
	qc::VR_AgArmor_Roll (qbi::cvar_hget (G->cvarh_skill), E (e)->origin);
	// if(vr_ar_roll_type > 0)
	if (G->vr_ar_roll_type > 0.0f)
	{
		// VR_AgArmor_Give(e, vr_ar_roll_type, vr_ar_roll_mask);
		qc::VR_AgArmor_Give (e, G->vr_ar_roll_type, G->vr_ar_roll_mask);
	}
	// };
}

// vr_agarmor.qc:278
void VR_AgArmor_Toolgun (Ent e, float armour, float pieces)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_Toolgun);
	float type, ternary, mask, i, ternary_77506;
	bool t0;
	// float type = armour >= 4 ? 1 + floor(random() * 2.999) : max(0, min(3, floor(armour)));
	if (armour >= 4.0f)
	{
		ternary = 1.0f + qbi::floor (qbi::random () * 2.99900007f);
	}
	else
	{
		ternary = qbi::max_ (0.0f, qbi::min_ (3.0f, qbi::floor (armour)));
	}
	type = ternary;
	// float mask = 3;
	mask = 3.0f;
	// if(pieces == 1)
	if (pieces == 1.0f)
	{
		// mask = 1023;
		mask = 1023.0f;
		// else if(pieces >= 2)
	}
	else if (pieces >= 2.0f)
	{
		// for(i = 2; i < VR_AR_PIECES; i++)
		i = 2.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < G->MOVETYPE_BOUNCE_))
				break;
			// if(random() < 0.5) mask = mask | VR_AgArmor_Bit(i);
			t0 = qbi::random () < 0.5f;
			if (t0)
			{
				mask = (float)((int)mask | (int)qc::VR_AgArmor_Bit (i));
			}
			// }
			i = i + 1.0f;
		}
	}
	// if(type > 0)
	if (type > 0.0f)
	{
		// VR_BeastArmour_Precache(e); // (a beast's pieces ahead of their first break: its roll, which precaches them, held)
		qc::VR_BeastArmour_Precache (e);
	}
	// VR_AgArmor_Give(e, type, type > 0 ? mask : 0);
	if (type > 0.0f)
	{
		ternary_77506 = mask;
	}
	else
	{
		ternary_77506 = 0.0f;
	}
	qc::VR_AgArmor_Give (e, type, ternary_77506);
	// dprint(sprintf("agarmor: toolgun: %s (kind %g) wears type %g, pieces %g\n", e.classname, e.vr_ag_kind, e.vr_ar_type, e.vr_ar_mask));
	bi::dprint (bi::sprintf (qstr::agarmor_toolgun_s_kind_g_wears,
	                         E (e)->classname.bits (),
	                         E (e)->vr_ag_kind,
	                         E (e)->vr_ar_type,
	                         E (e)->vr_ar_mask));
	// };
}

// vr_agarmor.qc:307
Str VR_AgArmor_ModelOf (Str base, float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_ModelOf);
	// if(base == "progs/soldier.mdl")
	if (QCPP_SEQ (base, qstr::progs_soldier_mdl))
	{
		// if(i == 0) return "progs/soldier.mdl#plate0";
		if (i == 0.0f)
		{
			return qstr::progs_soldier_mdl_plate0;
		}
		// if(i == 1) return "progs/soldier.mdl#plate1";
		if (i == 1.0f)
		{
			return qstr::progs_soldier_mdl_plate1;
		}
		// if(i == 2) return "progs/soldier.mdl#plate2";
		if (i == 2.0f)
		{
			return qstr::progs_soldier_mdl_plate2;
		}
		// if(i == 3) return "progs/soldier.mdl#plate3";
		if (i == 3.0f)
		{
			return qstr::progs_soldier_mdl_plate3;
		}
		// if(i == 4) return "progs/soldier.mdl#plate4";
		if (i == 4.0f)
		{
			return qstr::progs_soldier_mdl_plate4;
		}
		// if(i == 5) return "progs/soldier.mdl#plate5";
		if (i == 5.0f)
		{
			return qstr::progs_soldier_mdl_plate5;
		}
		// if(i == 6) return "progs/soldier.mdl#plate6";
		if (i == 6.0f)
		{
			return qstr::progs_soldier_mdl_plate6;
		}
		// if(i == 7) return "progs/soldier.mdl#plate7";
		if (i == 7.0f)
		{
			return qstr::progs_soldier_mdl_plate7;
		}
		// if(i == 8) return "progs/soldier.mdl#plate8";
		if (i == 8.0f)
		{
			return qstr::progs_soldier_mdl_plate8;
		}
		// return "progs/soldier.mdl#plate9";
		return qstr::progs_soldier_mdl_plate9;
	}
	// if(base == "progs/vrenforcer.mdl")
	if (QCPP_SEQ (base, qstr::progs_vrenforcer_mdl))
	{
		// if(i == 0) return "progs/vrenforcer.mdl#plate0";
		if (i == 0.0f)
		{
			return qstr::progs_vrenforcer_mdl_plate0;
		}
		// if(i == 1) return "progs/vrenforcer.mdl#plate1";
		if (i == 1.0f)
		{
			return qstr::progs_vrenforcer_mdl_plate1;
		}
		// if(i == 2) return "progs/vrenforcer.mdl#plate2";
		if (i == 2.0f)
		{
			return qstr::progs_vrenforcer_mdl_plate2;
		}
		// if(i == 3) return "progs/vrenforcer.mdl#plate3";
		if (i == 3.0f)
		{
			return qstr::progs_vrenforcer_mdl_plate3;
		}
		// if(i == 4) return "progs/vrenforcer.mdl#plate4";
		if (i == 4.0f)
		{
			return qstr::progs_vrenforcer_mdl_plate4;
		}
		// if(i == 5) return "progs/vrenforcer.mdl#plate5";
		if (i == 5.0f)
		{
			return qstr::progs_vrenforcer_mdl_plate5;
		}
		// if(i == 6) return "progs/vrenforcer.mdl#plate6";
		if (i == 6.0f)
		{
			return qstr::progs_vrenforcer_mdl_plate6;
		}
		// if(i == 7) return "progs/vrenforcer.mdl#plate7";
		if (i == 7.0f)
		{
			return qstr::progs_vrenforcer_mdl_plate7;
		}
		// if(i == 8) return "progs/vrenforcer.mdl#plate8";
		if (i == 8.0f)
		{
			return qstr::progs_vrenforcer_mdl_plate8;
		}
		// return "progs/vrenforcer.mdl#plate9";
		return qstr::progs_vrenforcer_mdl_plate9;
	}
	// if(base == "progs/vrdguard.mdl")
	if (QCPP_SEQ (base, qstr::progs_vrdguard_mdl))
	{
		// if(i == 0) return "progs/vrdguard.mdl#plate0";
		if (i == 0.0f)
		{
			return qstr::progs_vrdguard_mdl_plate0;
		}
		// if(i == 1) return "progs/vrdguard.mdl#plate1";
		if (i == 1.0f)
		{
			return qstr::progs_vrdguard_mdl_plate1;
		}
		// if(i == 2) return "progs/vrdguard.mdl#plate2";
		if (i == 2.0f)
		{
			return qstr::progs_vrdguard_mdl_plate2;
		}
		// if(i == 3) return "progs/vrdguard.mdl#plate3";
		if (i == 3.0f)
		{
			return qstr::progs_vrdguard_mdl_plate3;
		}
		// if(i == 4) return "progs/vrdguard.mdl#plate4";
		if (i == 4.0f)
		{
			return qstr::progs_vrdguard_mdl_plate4;
		}
		// if(i == 5) return "progs/vrdguard.mdl#plate5";
		if (i == 5.0f)
		{
			return qstr::progs_vrdguard_mdl_plate5;
		}
		// if(i == 6) return "progs/vrdguard.mdl#plate6";
		if (i == 6.0f)
		{
			return qstr::progs_vrdguard_mdl_plate6;
		}
		// if(i == 7) return "progs/vrdguard.mdl#plate7";
		if (i == 7.0f)
		{
			return qstr::progs_vrdguard_mdl_plate7;
		}
		// if(i == 8) return "progs/vrdguard.mdl#plate8";
		if (i == 8.0f)
		{
			return qstr::progs_vrdguard_mdl_plate8;
		}
		// return "progs/vrdguard.mdl#plate9";
		return qstr::progs_vrdguard_mdl_plate9;
	}
	// if(base == "progs/vrdcrossbow.mdl")
	if (QCPP_SEQ (base, qstr::progs_vrdcrossbow_mdl))
	{
		// if(i == 0) return "progs/vrdcrossbow.mdl#plate0";
		if (i == 0.0f)
		{
			return qstr::progs_vrdcrossbow_mdl_plate0;
		}
		// if(i == 1) return "progs/vrdcrossbow.mdl#plate1";
		if (i == 1.0f)
		{
			return qstr::progs_vrdcrossbow_mdl_plate1;
		}
		// if(i == 2) return "progs/vrdcrossbow.mdl#plate2";
		if (i == 2.0f)
		{
			return qstr::progs_vrdcrossbow_mdl_plate2;
		}
		// if(i == 3) return "progs/vrdcrossbow.mdl#plate3";
		if (i == 3.0f)
		{
			return qstr::progs_vrdcrossbow_mdl_plate3;
		}
		// if(i == 4) return "progs/vrdcrossbow.mdl#plate4";
		if (i == 4.0f)
		{
			return qstr::progs_vrdcrossbow_mdl_plate4;
		}
		// if(i == 5) return "progs/vrdcrossbow.mdl#plate5";
		if (i == 5.0f)
		{
			return qstr::progs_vrdcrossbow_mdl_plate5;
		}
		// if(i == 6) return "progs/vrdcrossbow.mdl#plate6";
		if (i == 6.0f)
		{
			return qstr::progs_vrdcrossbow_mdl_plate6;
		}
		// if(i == 7) return "progs/vrdcrossbow.mdl#plate7";
		if (i == 7.0f)
		{
			return qstr::progs_vrdcrossbow_mdl_plate7;
		}
		// if(i == 8) return "progs/vrdcrossbow.mdl#plate8";
		if (i == 8.0f)
		{
			return qstr::progs_vrdcrossbow_mdl_plate8;
		}
		// return "progs/vrdcrossbow.mdl#plate9";
		return qstr::progs_vrdcrossbow_mdl_plate9;
	}
	// if(base == "progs/vrknight.mdl")
	if (QCPP_SEQ (base, qstr::progs_vrknight_mdl))
	{
		// if(i == 0) return "progs/vrknight.mdl#plate0";
		if (i == 0.0f)
		{
			return qstr::progs_vrknight_mdl_plate0;
		}
		// if(i == 1) return "progs/vrknight.mdl#plate1";
		if (i == 1.0f)
		{
			return qstr::progs_vrknight_mdl_plate1;
		}
		// if(i == 2) return "progs/vrknight.mdl#plate2";
		if (i == 2.0f)
		{
			return qstr::progs_vrknight_mdl_plate2;
		}
		// if(i == 3) return "progs/vrknight.mdl#plate3";
		if (i == 3.0f)
		{
			return qstr::progs_vrknight_mdl_plate3;
		}
		// if(i == 4) return "progs/vrknight.mdl#plate4";
		if (i == 4.0f)
		{
			return qstr::progs_vrknight_mdl_plate4;
		}
		// if(i == 5) return "progs/vrknight.mdl#plate5";
		if (i == 5.0f)
		{
			return qstr::progs_vrknight_mdl_plate5;
		}
		// if(i == 6) return "progs/vrknight.mdl#plate6";
		if (i == 6.0f)
		{
			return qstr::progs_vrknight_mdl_plate6;
		}
		// if(i == 7) return "progs/vrknight.mdl#plate7";
		if (i == 7.0f)
		{
			return qstr::progs_vrknight_mdl_plate7;
		}
		// if(i == 8) return "progs/vrknight.mdl#plate8";
		if (i == 8.0f)
		{
			return qstr::progs_vrknight_mdl_plate8;
		}
		// return "progs/vrknight.mdl#plate9";
		return qstr::progs_vrknight_mdl_plate9;
	}
	// if(base == "progs/vrhknight.mdl")
	if (QCPP_SEQ (base, qstr::progs_vrhknight_mdl))
	{
		// if(i == 0) return "progs/vrhknight.mdl#plate0";
		if (i == 0.0f)
		{
			return qstr::progs_vrhknight_mdl_plate0;
		}
		// if(i == 1) return "progs/vrhknight.mdl#plate1";
		if (i == 1.0f)
		{
			return qstr::progs_vrhknight_mdl_plate1;
		}
		// if(i == 2) return "progs/vrhknight.mdl#plate2";
		if (i == 2.0f)
		{
			return qstr::progs_vrhknight_mdl_plate2;
		}
		// if(i == 3) return "progs/vrhknight.mdl#plate3";
		if (i == 3.0f)
		{
			return qstr::progs_vrhknight_mdl_plate3;
		}
		// if(i == 4) return "progs/vrhknight.mdl#plate4";
		if (i == 4.0f)
		{
			return qstr::progs_vrhknight_mdl_plate4;
		}
		// if(i == 5) return "progs/vrhknight.mdl#plate5";
		if (i == 5.0f)
		{
			return qstr::progs_vrhknight_mdl_plate5;
		}
		// if(i == 6) return "progs/vrhknight.mdl#plate6";
		if (i == 6.0f)
		{
			return qstr::progs_vrhknight_mdl_plate6;
		}
		// if(i == 7) return "progs/vrhknight.mdl#plate7";
		if (i == 7.0f)
		{
			return qstr::progs_vrhknight_mdl_plate7;
		}
		// if(i == 8) return "progs/vrhknight.mdl#plate8";
		if (i == 8.0f)
		{
			return qstr::progs_vrhknight_mdl_plate8;
		}
		// return "progs/vrhknight.mdl#plate9";
		return qstr::progs_vrhknight_mdl_plate9;
	}
	// if(base == "progs/vrbody.mdl") // (the player's plates' debris, whatever build is drawn: vr_playerplates.qc)
	if (QCPP_SEQ (base, qstr::progs_vrbody_mdl))
	{
		// if(i == 0) return "progs/vrbody.mdl#plate0";
		if (i == 0.0f)
		{
			return qstr::progs_vrbody_mdl_plate0;
		}
		// if(i == 1) return "progs/vrbody.mdl#plate1";
		if (i == 1.0f)
		{
			return qstr::progs_vrbody_mdl_plate1;
		}
		// if(i == 2) return "progs/vrbody.mdl#plate2";
		if (i == 2.0f)
		{
			return qstr::progs_vrbody_mdl_plate2;
		}
		// if(i == 3) return "progs/vrbody.mdl#plate3";
		if (i == 3.0f)
		{
			return qstr::progs_vrbody_mdl_plate3;
		}
		// if(i == 4) return "progs/vrbody.mdl#plate4";
		if (i == 4.0f)
		{
			return qstr::progs_vrbody_mdl_plate4;
		}
		// if(i == 5) return "progs/vrbody.mdl#plate5";
		if (i == 5.0f)
		{
			return qstr::progs_vrbody_mdl_plate5;
		}
		// if(i == 6) return "progs/vrbody.mdl#plate6";
		if (i == 6.0f)
		{
			return qstr::progs_vrbody_mdl_plate6;
		}
		// if(i == 7) return "progs/vrbody.mdl#plate7";
		if (i == 7.0f)
		{
			return qstr::progs_vrbody_mdl_plate7;
		}
		// if(i == 8) return "progs/vrbody.mdl#plate8";
		if (i == 8.0f)
		{
			return qstr::progs_vrbody_mdl_plate8;
		}
		// return "progs/vrbody.mdl#plate9";
		return qstr::progs_vrbody_mdl_plate9;
	}
	// if(base != "progs/vrgrunt.mdl") return "";
	if (QI (QCPP_SNE (base, qstr::progs_vrgrunt_mdl)))
	{
		return qstr::empty;
	}
	// if(i == 0) return "progs/vrgrunt.mdl#plate0";
	if (i == 0.0f)
	{
		return qstr::progs_vrgrunt_mdl_plate0;
	}
	// if(i == 1) return "progs/vrgrunt.mdl#plate1";
	if (i == 1.0f)
	{
		return qstr::progs_vrgrunt_mdl_plate1;
	}
	// if(i == 2) return "progs/vrgrunt.mdl#plate2";
	if (i == 2.0f)
	{
		return qstr::progs_vrgrunt_mdl_plate2;
	}
	// if(i == 3) return "progs/vrgrunt.mdl#plate3";
	if (i == 3.0f)
	{
		return qstr::progs_vrgrunt_mdl_plate3;
	}
	// if(i == 4) return "progs/vrgrunt.mdl#plate4";
	if (i == 4.0f)
	{
		return qstr::progs_vrgrunt_mdl_plate4;
	}
	// if(i == 5) return "progs/vrgrunt.mdl#plate5";
	if (i == 5.0f)
	{
		return qstr::progs_vrgrunt_mdl_plate5;
	}
	// if(i == 6) return "progs/vrgrunt.mdl#plate6";
	if (i == 6.0f)
	{
		return qstr::progs_vrgrunt_mdl_plate6;
	}
	// if(i == 7) return "progs/vrgrunt.mdl#plate7";
	if (i == 7.0f)
	{
		return qstr::progs_vrgrunt_mdl_plate7;
	}
	// if(i == 8) return "progs/vrgrunt.mdl#plate8";
	if (i == 8.0f)
	{
		return qstr::progs_vrgrunt_mdl_plate8;
	}
	// return "progs/vrgrunt.mdl#plate9";
	return qstr::progs_vrgrunt_mdl_plate9;
}

// vr_agarmor.qc:413
Str VR_AgArmor_Model (Ent e, float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_Model);
	float t0;
	// if(ragdollbone(e, '0 0 0', QVR_ARMOR_BEAST) > 0)
	t0 = bi::ragdollbone (e, glm::vec3 (0.0f, 0.0f, 0.0f), G->QVR_ARMOR_BEAST_) > 0.0f;
	if (QI (t0))
	{
		// return limbmodel(e, QVR_ARMOR_BEAST_MODEL - i); // (a beast's piece: its own model, vr_beastarmour.cpp)
		return bi::limbmodel (e, G->QVR_ARMOR_BEAST_MODEL_ - i);
	}
	// return VR_AgArmor_ModelOf(e.model, i);
	return qc::VR_AgArmor_ModelOf (E (e)->model, i);
}

// vr_agarmor.qc:431
void VR_AgArmor_PrecacheOf (Str base)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_PrecacheOf);
	float i, t0;
	int t, hm;
	// if(deathmatch || VR_AgArmor_ModelOf(base, 0) == "")
	t0 = G->deathmatch != 0.0f;
	if (!QI (t0))
	{
		t0 = QCPP_SEQ (qc::VR_AgArmor_ModelOf (base, 0.0f), qstr::empty);
	}
	if (G->deathmatch || t0)
	{
		// return;
		return;
	}
	// for(i = 0; i < VR_AR_PIECES; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->MOVETYPE_BOUNCE_))
			break;
		// precache_model(VR_AgArmor_ModelOf(base, i));
		bi::precache_model (Str (QI (qc::VR_AgArmor_ModelOf (base, i).bits ())));
		// vr_ar_precached = vr_ar_precached + 1;
		G->vr_ar_precached = G->vr_ar_precached + 1.0f;
		// }
		i = i + 1.0f;
	}
	// if(cvar_hget(cvarh_vr_agarmor_split))
	t0 = qbi::cvar_hget (G->cvarh_vr_agarmor_split) != 0.0f;
	if (QI (t0))
	{
		// entity t = spawn();
		t = bi::spawn ().ofs ();
		// t.model = base;
		Ent (t).set (&qfields::model, base);
		// for(i = 0; i < VR_AR_PIECES * 2; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < 20.0f))
				break;
			// string hm = limbmodel(t, QVR_ARMOR_HALF - i);
			hm = bi::limbmodel (Ent (t), G->QVR_ARMOR_HALF_ - i).id ();
			// if(hm != "")
			if (QI (QCPP_SNE (hm, qstr::empty)))
			{
				// precache_model(hm);
				bi::precache_model (Str (hm));
				// vr_ar_half_precached = vr_ar_half_precached + 1;
				G->vr_ar_half_precached = G->vr_ar_half_precached + 1.0f;
			}
			// }
			i = i + 1.0f;
		}
		// remove(t);
		bi::remove (Ent (t));
	}
	// precache_sound("items/armor1.wav");
	bi::precache_sound (qstr::items_armor1_wav);
	// precache_sound(VR_AR_BREAK_SOUND);
	bi::precache_sound (Str (G->VR_AR_BREAK_SOUND_));
	// };
}

// vr_agarmor.qc:472
float VR_BeastArmour_Precache (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BeastArmour_Precache);
	float slots, i, j, n, ternary, t0;
	glm::vec3 v0;
	// float slots = ragdollbone(e, '0 0 0', QVR_ARMOR_BEAST);
	slots = bi::ragdollbone (e, glm::vec3 (0.0f, 0.0f, 0.0f), G->QVR_ARMOR_BEAST_);
	// if(slots <= 0 || deathmatch)
	if ((slots <= 0.0f) || G->deathmatch)
	{
		// return FALSE;
		return 0.0f;
	}
	// for(i = 0; i < VR_AR_SLOTS; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->VR_GRAB_AMMO_POUCH_))
			break;
		// float n = (slots & VR_AgArmor_Bit(i)) ? ragdollbone(e, [3, i, 0], QVR_ARMOR_BEAST) : 0;
		t0 = (float)((int)slots & (int)qc::VR_AgArmor_Bit (i));
		if (t0 != 0.0f)
		{
			v0.x = 3.0f;
			v0.y = i;
			v0.z = 0.0f;
			t0 = bi::ragdollbone (e, v0, G->QVR_ARMOR_BEAST_);
			ternary = t0;
		}
		else
		{
			ternary = 0.0f;
		}
		n = ternary;
		// for(j = 0; j < n; j++)
		j = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(j < n))
				break;
			// precache_model(limbmodel(e, QVR_ARMOR_BEAST_MODEL - (i + VR_AR_STRIDE * j)));
			bi::precache_model (
			    bi::limbmodel (e, G->QVR_ARMOR_BEAST_MODEL_ - (i + (G->QVR_VRBITS0_MAINHAND_PREVGRABBING_ * j))));
			// vr_ar_precached = vr_ar_precached + 1;
			G->vr_ar_precached = G->vr_ar_precached + 1.0f;
			// }
			j = j + 1.0f;
		}
		// }
		i = i + 1.0f;
	}
	// precache_sound("items/armor1.wav");
	bi::precache_sound (qstr::items_armor1_wav);
	// precache_sound(VR_AR_BREAK_SOUND);
	bi::precache_sound (Str (G->VR_AR_BREAK_SOUND_));
	// return TRUE;
	return G->TRUE_;
}

// vr_agarmor.qc:495
void VR_BeastArmour_Spawn (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BeastArmour_Spawn);
	float t1 = F (82832); // (read before written on a path: the VM's slot)
	float t0;
	// if(!cvar_hget(cvarh_vr_agarmor_beasts) || deathmatch || vr_ar_hold_roll || e.vr_ar_type > 0 || !VR_BeastArmour_Precache(e))
	t0 = !qbi::cvar_hget (G->cvarh_vr_agarmor_beasts);
	t0 = (t0 || G->deathmatch) || G->vr_ar_hold_roll;
	if (!QI (t0))
	{
		t1 = E (e)->vr_ar_type > 0.0f;
	}
	if ((t0 || t1) || !qc::VR_BeastArmour_Precache (e))
	{
		// return;
		return;
	}
	// VR_AgArmor_Roll(cvar_hget(cvarh_skill), e.origin);
	qc::VR_AgArmor_Roll (qbi::cvar_hget (G->cvarh_skill), E (e)->origin);
	// vr_ar_beast_rolls = vr_ar_beast_rolls + 1;
	G->vr_ar_beast_rolls = G->vr_ar_beast_rolls + 1.0f;
	// if(vr_ar_roll_type > 0)
	if (G->vr_ar_roll_type > 0.0f)
	{
		// VR_AgArmor_Give(e, vr_ar_roll_type, vr_ar_roll_mask);
		qc::VR_AgArmor_Give (e, G->vr_ar_roll_type, G->vr_ar_roll_mask);
		// vr_ar_beast_armoured = vr_ar_beast_armoured + (e.vr_ar_mask != 0);
		G->vr_ar_beast_armoured = G->vr_ar_beast_armoured + (E (e)->vr_ar_mask != 0.0f);
		// dprint(sprintf("agarmor: %s wears type %g, pieces %g\n", e.classname, e.vr_ar_type, e.vr_ar_mask));
		bi::dprint (
		    bi::sprintf (qstr::agarmor_s_wears_type_g_pieces, E (e)->classname.bits (), E (e)->vr_ar_type, E (e)->vr_ar_mask));
	}
	// };
}

// vr_agarmor.qc:512
float VR_AgArmor_DebrisTime ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_DebrisTime);
	// float() VR_AgArmor_DebrisTime = { return max(0.1, cvar_hget(cvarh_vr_agarmor_debris_time)); };
	F (OFS_PARM0) = G->cvarh_vr_agarmor_debris_time;
	QCPP_BUILTIN (236340, 1, 241); // cvar_hget
	F (OFS_PARM0) = 0.100000001f;
	F (OFS_PARM1) = F (OFS_RETURN);
	QCPP_BUILTIN (236343, 2, 58); // max
	return F (OFS_RETURN);
}

// vr_agarmor.qc:516
void VR_AgArmor_DebrisFade (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_DebrisFade);
	float a;
	// if(self.carry_player != world)
	if (self->carry_player != G->world)
	{
		// self.wait = 0;
		self.set (&qfields::wait, 0.0f);
		// self.alpha = 1;
		self.set (&qfields::alpha, 1.0f);
		// self.nextthink = time + VR_AgArmor_DebrisTime();
		F (OFS_RETURN) = qc::VR_AgArmor_DebrisTime ();
		self.set (&qfields::nextthink, G->time + F (OFS_RETURN));
		// return;
		return;
	}
	// if(!self.wait)
	if (!QI (self->wait))
	{
		// self.wait = time;
		self.set (&qfields::wait, G->time);
	}
	// float a = 1 - (time - self.wait);
	a = 1.0f - (G->time - self->wait);
	// if(a <= 0.05)
	if (a <= 0.0500000007f)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// self.alpha = a;
	self.set (&qfields::alpha, a);
	// self.nextthink = time + 0.05;
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
	// };
}

// vr_agarmor.qc:540
void VR_AgArmor_DebrisGrabbed (Ent h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_DebrisGrabbed);
	// if(h.classname != "vr_ar_debris")
	if (QI (QCPP_SNE (E (h)->classname, qstr::vr_ar_debris)))
	{
		// return;
		return;
	}
	// h.wait = 0;
	h.set (&qfields::wait, 0.0f);
	// h.alpha = 1;
	h.set (&qfields::alpha, 1.0f);
	// h.think = VR_AgArmor_DebrisFade;
	h.set (&qfields::think, G->VR_AgArmor_DebrisFade);
	// h.nextthink = time + VR_AgArmor_DebrisTime();
	F (OFS_RETURN) = qc::VR_AgArmor_DebrisTime ();
	h.set (&qfields::nextthink, G->time + F (OFS_RETURN));
	// vr_ar_debris_grabs = vr_ar_debris_grabs + 1;
	G->vr_ar_debris_grabs = G->vr_ar_debris_grabs + 1.0f;
	// };
}

// vr_agarmor.qc:555
Ent VR_AgArmor_DebrisOf (Str m, float type, float i, glm::vec3 at, glm::vec3 ang, glm::vec3 vel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_DebrisOf);
	float ternary, t0, t1, t2;
	int h;
	glm::vec3 v0;
	// if(m == "" || at == '0 0 0')
	if (QCPP_SEQ (m, qstr::empty) || qveq (at, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// return world; // (no rig, no shell)
		return G->world;
	}
	// precache_model(m); // (made as it loads: vr_agarmor.cpp derivedFile)
	bi::precache_model (m);
	// entity h = spawn();
	h = bi::spawn ().ofs ();
	// h.classname = "vr_ar_debris";
	Ent (h).set (&qfields::classname, qstr::vr_ar_debris);
	// setmodel(h, m);
	bi::setmodel (Ent (h), m);
	// h.skin = max(0, type - 1) + 6; // (battered and scorched: make_agarmor.py's last three)
	t0 = qbi::max_ (0.0f, type - 1.0f) + 6.0f;
	Ent (h).set (&qfields::skin, t0);
	// setorigin(h, at);
	bi::setorigin (Ent (h), at);
	// h.angles = ang;
	Ent (h).set (&qfields::angles, ang);
	// h.movetype = MOVETYPE_BOUNCE;
	Ent (h).set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
	// h.takedamage = DAMAGE_NO;
	Ent (h).set (&qfields::takedamage, 0.0f);
	// h.flags = 0; // (never FL_FORCEGRABBABLE, never an item)
	Ent (h).set (&qfields::flags, 0.0f);
	// h.velocity = vel;
	Ent (h).set (&qfields::velocity, vel);
	// setsize(h, modelbounds(h, 0), modelbounds(h, 1));
	v0 = bi::modelbounds (Ent (h), 0.0f);
	bi::setsize (Ent (h), v0, bi::modelbounds (Ent (h), 1.0f));
	// h.solid = SOLID_NOT_BUT_TOUCHABLE;
	Ent (h).set (&qfields::solid, G->AID_LAVA_NAILS_);
	// h.handtouch = SUB_Null;
	Ent (h).set (&qfields::handtouch, G->SUB_Null);
	// h.touch = forcegrabbable_touch;
	Ent (h).set (&qfields::touch, G->forcegrabbable_touch);
	// h.throwhit = QVR_THROWHIT_HIT;
	Ent (h).set (&qfields::throwhit, G->TRUE_);
	// SetThrownWeaponDealDamage(h, FALSE);
	qc::SetThrownWeaponDealDamage (Ent (h), G->cVR_OffHand);
	// SetThrownWeaponDisappearOnHit(h, FALSE);
	qc::SetThrownWeaponDisappearOnHit (Ent (h), G->cVR_OffHand);
	// VR_Carry_Setup(h);
	qc::VR_Carry_Setup (Ent (h));
	// h.vr_rigid = 1;
	Ent (h).set (&qfields::vr_rigid, 1.0f);
	// h.vr_prop_mass = i == 0 ? 4 : 1.5;
	if (i == 0.0f)
	{
		ternary = 4.0f;
	}
	else
	{
		ternary = 1.5f;
	}
	Ent (h).set (&qfields::vr_prop_mass, ternary);
	// h.vr_spin = [crandom() * 4, crandom() * 4, crandom() * 4];
	t0 = qc::crandom () * 4.0f;
	t1 = qc::crandom () * 4.0f;
	t2 = qc::crandom () * 4.0f;
	v0.x = t0;
	v0.y = t1;
	v0.z = t2;
	Ent (h).set (&qfields::vr_spin, v0);
	// h.think = VR_AgArmor_DebrisFade;
	Ent (h).set (&qfields::think, G->VR_AgArmor_DebrisFade);
	// h.nextthink = time + VR_AgArmor_DebrisTime();
	F (OFS_RETURN) = qc::VR_AgArmor_DebrisTime ();
	Ent (h).set (&qfields::nextthink, G->time + F (OFS_RETURN));
	// vr_ar_debris_made = vr_ar_debris_made + 1;
	G->vr_ar_debris_made = G->vr_ar_debris_made + 1.0f;
	// return h;
	return Ent (h);
}

// vr_agarmor.qc:594
Ent VR_AgArmor_DebrisAt (Ent e, float i, glm::vec3 at, glm::vec3 ang, glm::vec3 vel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_DebrisAt);
	int h;
	glm::vec3 worn, v0, v1;
	// entity h = VR_AgArmor_DebrisOf(VR_AgArmor_Model(e, i), e.vr_ar_type, i, at, ang, vel);
	I (OFS_RETURN) = qc::VR_AgArmor_Model (e, i).id ();
	h = qc::VR_AgArmor_DebrisOf (Str (QI (F (OFS_RETURN))), E (e)->vr_ar_type, i, at, ang, vel).ofs ();
	// if(h != world && ragdollbone(e, '0 0 0', QVR_ARMOR_BEAST) > 0)
	if (h != G->world.ofs () && bi::ragdollbone (e, glm::vec3 (0.0f, 0.0f, 0.0f), G->QVR_ARMOR_BEAST_) > 0.0f)
	{
		// vector worn = limbpiece(e, i, 18);
		worn = bi::limbpiece (e, i, 18.0f);
		// if(worn_x > 0 && worn_x != 1)
		if ((worn.x > 0.0f) && (worn.x != 1.0f))
		{
			// h.scale = worn_x;
			Ent (h).set (&qfields::scale, worn.x);
			// setsize(h, modelbounds(h, 0) * worn_x, modelbounds(h, 1) * worn_x);
			v0 = bi::modelbounds (Ent (h), 0.0f) * worn.x;
			v1 = bi::modelbounds (Ent (h), 1.0f) * worn.x;
			bi::setsize (Ent (h), v0, v1);
		}
		// return h;
	}
	return Ent (h);
}

// vr_agarmor.qc:619
float VR_AgArmor_DebrisBroken (Ent e, Str whole, float type, float i, glm::vec3 at, glm::vec3 ang, glm::vec3 vel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_DebrisBroken);
	float n, t0;
	int m0, m1, h0, h1;
	glm::vec3 a0, a1, apart, v0;
	// if(cvar_hget(cvarh_vr_agarmor_split) && i != VR_AR_HELMET && i < VR_AR_PIECES)
	t0 = qbi::cvar_hget (G->cvarh_vr_agarmor_split);
	t0 = t0 && (i != G->TRUE_);
	if (t0 && (i < G->MOVETYPE_BOUNCE_))
	{
		// string m0 = limbmodel(e, QVR_ARMOR_HALF - 2 * i);
		m0 = bi::limbmodel (e, G->QVR_ARMOR_HALF_ - (2.0f * i)).id ();
		// string m1 = limbmodel(e, QVR_ARMOR_HALF - 2 * i - 1);
		m1 = bi::limbmodel (e, (G->QVR_ARMOR_HALF_ - (2.0f * i)) - 1.0f).id ();
		// vector a0 = limbpiece(e, i, 16);
		a0 = bi::limbpiece (e, i, 16.0f);
		// vector a1 = limbpiece(e, i, 17);
		a1 = bi::limbpiece (e, i, 17.0f);
		// if(m0 != "" && m1 != "" && a0 != '0 0 0' && a1 != '0 0 0')
		t0 = QCPP_SNE (m0, qstr::empty) && QCPP_SNE (m1, qstr::empty);
		t0 = t0 && qvne (a0, glm::vec3 (0.0f, 0.0f, 0.0f));
		if (t0 && qvne (a1, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			// vector apart = normalize(a1 - a0) * max(0, cvar_hget(cvarh_vr_agarmor_split_impulse));
			v0 = qbi::normalize (a1 - a0);
			apart = v0 * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agarmor_split_impulse));
			// entity h0 = VR_AgArmor_DebrisOf(m0, type, i, a0, ang, vel - apart);
			h0 = qc::VR_AgArmor_DebrisOf (Str (m0), type, i, a0, ang, vel - apart).ofs ();
			// entity h1 = VR_AgArmor_DebrisOf(m1, type, i, a1, ang, vel + apart);
			h1 = qc::VR_AgArmor_DebrisOf (Str (m1), type, i, a1, ang, vel + apart).ofs ();
			// float n = 0;
			n = 0.0f;
			// vr_ar_split_mass = 0;
			G->vr_ar_split_mass = 0.0f;
			// if(h0 != world)
			if (h0 != G->world.ofs ())
			{
				// vr_ar_split_whole = h0.vr_prop_mass;
				G->vr_ar_split_whole = E (h0)->vr_prop_mass;
				// h0.vr_prop_mass = h0.vr_prop_mass * 0.5;
				Ent (h0).set (&qfields::vr_prop_mass, E (h0)->vr_prop_mass * 0.5f);
				// vr_ar_split_mass = vr_ar_split_mass + h0.vr_prop_mass;
				G->vr_ar_split_mass = G->vr_ar_split_mass + E (h0)->vr_prop_mass;
				// n = n + 1;
				n = n + 1.0f;
			}
			// if(h1 != world)
			if (h1 != G->world.ofs ())
			{
				// vr_ar_split_whole = h1.vr_prop_mass;
				G->vr_ar_split_whole = E (h1)->vr_prop_mass;
				// h1.vr_prop_mass = h1.vr_prop_mass * 0.5;
				Ent (h1).set (&qfields::vr_prop_mass, E (h1)->vr_prop_mass * 0.5f);
				// vr_ar_split_mass = vr_ar_split_mass + h1.vr_prop_mass;
				G->vr_ar_split_mass = G->vr_ar_split_mass + E (h1)->vr_prop_mass;
				// n = n + 1;
				n = n + 1.0f;
			}
			// vr_ar_split_made = vr_ar_split_made + 1;
			G->vr_ar_split_made = G->vr_ar_split_made + 1.0f;
			// dprint(sprintf("agarmor: piece %g split in two (%s, %s), %g apart\n", i, m0, m1, vlen(a1 - a0)));
			F (OFS_RETURN) = qbi::vlen (a1 - a0);
			bi::dprint (bi::sprintf (qstr::agarmor_piece_g_split_in_two, i, m0, m1, F (OFS_RETURN)));
			// return n;
			return n;
		}
		// return VR_AgArmor_DebrisOf(whole, type, i, at, ang, vel) != world;
	}
	I (OFS_RETURN) = qc::VR_AgArmor_DebrisOf (whole, type, i, at, ang, vel).ofs ();
	return I (OFS_RETURN) != G->world.ofs ();
}

// vr_agarmor.qc:657
float VR_AgArmor_Debris (Ent e, float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_Debris);
	float n, j, made, code, t0, t3;
	glm::vec3 pa, po, at, out, v0, v1, v2;
	// float n = ragdollbone(e, [3, i, 0], QVR_ARMOR_BEAST);
	v0.x = 3.0f;
	v0.y = i;
	v0.z = 0.0f;
	n = bi::ragdollbone (e, v0, G->QVR_ARMOR_BEAST_);
	// if(n > 1)
	if (n > 1.0f)
	{
		// float j, made = 0;
		made = 0.0f;
		// for(j = 0; j < n; j++)
		j = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(j < n))
				break;
			// float code = i + VR_AR_STRIDE * j;
			code = i + (G->QVR_VRBITS0_MAINHAND_PREVGRABBING_ * j);
			// vector pa = limbpiece(e, code, 10);
			pa = bi::limbpiece (e, code, 10.0f);
			// vector po = pa - (e.absmin + e.absmax) * 0.5;
			po = pa - ((E (e)->absmin + E (e)->absmax) * 0.5f);
			// po_z = 0;
			po.z = 0.0f;
			// made = made + (VR_AgArmor_DebrisAt(e, code, pa, limbpiece(e, code, 11), e.velocity + normalize(po) * (60 + 40 * random()) +
			bi::limbpiece (e, code, 11.0f);
			v0 = E (e)->velocity;
			v1 = QV (OFS_RETURN);
			v2 = qbi::normalize (po);
			t0 = 40.0f * qbi::random ();
			// '0 0 120') != world); // (its code: its own model and worn size)
			I (OFS_RETURN) = qc::VR_AgArmor_DebrisAt (e, code, pa, v1, (v0 + (v2 * (60.0f + t0))) + glm::vec3 (0.0f, 0.0f, 120.0f))
			                     .ofs ();
			made = made + (I (OFS_RETURN) != G->world.ofs ());
			// }
			j = j + 1.0f;
		}
		// return made;
		return made;
	}
	// vector at = limbpiece(e, i, 10);
	at = bi::limbpiece (e, i, 10.0f);
	// vector out = at - (e.absmin + e.absmax) * 0.5;
	out = at - ((E (e)->absmin + E (e)->absmax) * 0.5f);
	// out_z = 0;
	out.z = 0.0f;
	// return VR_AgArmor_DebrisBroken(e, VR_AgArmor_Model(e, i), e.vr_ar_type, i, at, limbpiece(e, i, 11),
	t0 = qc::VR_AgArmor_Model (e, i).bits ();
	bi::limbpiece (e, i, 11.0f);
	// e.velocity + normalize(out) * (60 + 40 * random()) + '0 0 120');
	v0 = E (e)->velocity;
	v1 = QV (OFS_RETURN);
	v2 = qbi::normalize (out);
	t3 = 40.0f * qbi::random ();
	return qc::VR_AgArmor_DebrisBroken (e,
	                                    Str (QI (t0)),
	                                    E (e)->vr_ar_type,
	                                    i,
	                                    at,
	                                    v1,
	                                    (v0 + (v2 * (60.0f + t3))) + glm::vec3 (0.0f, 0.0f, 120.0f));
}

// vr_agarmor.qc:682
void VR_AgArmor_Break (Ent e, float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_Break);
	float t1;
	int t0;
	// e.vr_ar_hp[i] = 0;
	qc::ArrayGet_vr_ar_hp (i);
	QSETF (e, I (OFS_RETURN), 236728, 0.0f);
	// e.vr_ar_mask = e.vr_ar_mask - (e.vr_ar_mask & VR_AgArmor_Bit(i));
	t0 = QI (E (e)->vr_ar_mask);
	t1 = E (e)->vr_ar_mask;
	t1 = (float)((int)t1 & (int)qc::VR_AgArmor_Bit (i));
	t0 = QI (QF (t0) - t1);
	e.set (&qfields::vr_ar_mask, QF (t0));
	// precache_sound(VR_AR_BREAK_SOUND);
	bi::precache_sound (Str (G->VR_AR_BREAK_SOUND_));
	// sound(e, CHAN_AUTO, VR_AR_BREAK_SOUND, max(0, min(4, cvar_hget(cvarh_vr_agrunt_armor_crack_volume))),
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_armor_crack_volume);
	F (OFS_RETURN) = qbi::min_ (4.0f, F (OFS_RETURN));
	F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
	// max(0, cvar_hget(cvarh_vr_agrunt_armor_crack_attn)));
	t0 = QI (F (OFS_RETURN));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_armor_crack_attn);
	F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
	qc::sound (e, G->cVR_OffHand, Str (G->VR_AR_BREAK_SOUND_), QF (t0), F (OFS_RETURN));
	// vr_ar_break_sound_last = VR_AR_BREAK_SOUND;
	G->vr_ar_break_sound_last = game::Str (G->VR_AR_BREAK_SOUND_);
	// VR_AgArmor_Debris(e, i);
	qc::VR_AgArmor_Debris (e, i);
	// dprint(sprintf("agarmor: %s (kind %g): piece %g broke (left %g)\n", e.classname, e.vr_ag_kind, i, e.vr_ar_mask));
	bi::dprint (
	    bi::sprintf (qstr::agarmor_s_kind_g_piece_g, E (e)->classname.bits (), E (e)->vr_ag_kind, i, E (e)->vr_ar_mask));
	// };
}

// vr_agarmor.qc:697
void VR_AgArmor_Shed (Ent self, Ent e, float dm)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_Shed);
	float t1 = F (82832); // (read before written on a path: the VM's slot)
	float i, n, j, m, ternary, code, t0;
	glm::vec3 at, out, vel, v0;
	// float n = 0;
	n = 0.0f;
	// for(i = 0; i < VR_AR_SLOTS && e.vr_ar_type > 0; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		t0 = i < G->VR_GRAB_AMMO_POUCH_;
		if (QI (t0))
		{
			t1 = E (e)->vr_ar_type > 0.0f;
		}
		if (!(t0 && t1))
			break;
		// float m = VR_AgArmor_On(e, i) ? max(1, ragdollbone(e, [3, i, 0], QVR_ARMOR_BEAST)) : 0;
		t0 = qc::VR_AgArmor_On (e, i) != 0.0f;
		if (QI (t0))
		{
			v0.x = 3.0f;
			v0.y = i;
			v0.z = 0.0f;
			t0 = qbi::max_ (1.0f, bi::ragdollbone (e, v0, G->QVR_ARMOR_BEAST_));
			ternary = t0;
		}
		else
		{
			ternary = 0.0f;
		}
		m = ternary;
		// for(j = 0; j < m; j++) // (a beast's part of several pieces: each one)
		j = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(j < m))
				break;
			// float code = i + VR_AR_STRIDE * j;
			code = i + (G->QVR_VRBITS0_MAINHAND_PREVGRABBING_ * j);
			// vector at = limbpiece(e, code, 10);
			at = bi::limbpiece (e, code, 10.0f);
			// vector out = normalize(at - (e.absmin + e.absmax) * 0.5);
			out = qbi::normalize (at - ((E (e)->absmin + E (e)->absmax) * 0.5f));
			// vector vel = VR_Gore_Fling(VelocityForDamage(dm)) * 0.6 + out * (80 + 60 * random()) + '0 0 80';
			v0 = qc::VR_Gore_Fling (qc::VelocityForDamage (self, dm)) * 0.600000024f;
			t0 = 60.0f * qbi::random ();
			vel = (v0 + (out * (80.0f + t0))) + glm::vec3 (0.0f, 0.0f, 80.0f);
			// n = n + (VR_AgArmor_DebrisAt(e, code, at, limbpiece(e, code, 11), vel) != world);
			bi::limbpiece (e, code, 11.0f);
			I (OFS_RETURN) = qc::VR_AgArmor_DebrisAt (e, code, at, QV (OFS_RETURN), vel).ofs ();
			n = n + (I (OFS_RETURN) != G->world.ofs ());
			// }
			j = j + 1.0f;
		}
		// }
		i = i + 1.0f;
	}
	// if(e.vr_ar_type > 0)
	if (E (e)->vr_ar_type > 0.0f)
	{
		// dprint(sprintf("agarmor: %s gibbed: %g plates shed (pieces %g)\n", e.classname, n, e.vr_ar_mask));
		bi::dprint (bi::sprintf (qstr::agarmor_s_gibbed_g_plates_shed, E (e)->classname.bits (), n, E (e)->vr_ar_mask));
	}
	// e.vr_ar_mask = 0;
	e.set (&qfields::vr_ar_mask, 0.0f);
	// e.vr_ar_type = 0;
	e.set (&qfields::vr_ar_type, 0.0f);
	// e.vr_ar_wear = 0;
	e.set (&qfields::vr_ar_wear, 0.0f);
	// e.vr_ar_wear2 = 0;
	e.set (&qfields::vr_ar_wear2, 0.0f);
	// };
}

// vr_agarmor.qc:733
void VR_AgArmor_CutPrepare (Ent e, float takes)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_CutPrepare);
	float t1 = F (82832); // (read before written on a path: the VM's slot)
	float i, t0;
	// vr_ar_cut_ent = e;
	G->vr_ar_cut_ent = e;
	// vr_ar_cut_mask = 0;
	G->vr_ar_cut_mask = 0.0f;
	// if(e.vr_ar_type <= 0 || !e.vr_ar_mask || !takes)
	t0 = E (e)->vr_ar_type <= 0.0f;
	if (!QI (t0))
	{
		t1 = !E (e)->vr_ar_mask;
	}
	t0 = t0 || t1;
	if (t0 || (!takes))
	{
		// return;
		return;
	}
	// for(i = 0; i < VR_AR_SLOTS; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->VR_GRAB_AMMO_POUCH_))
			break;
		// if(VR_AgArmor_On(e, i) && (ragdollbone(e, [i, 0, 0], QVR_ARMOR_PIECE_BONES) & takes))
		t0 = qc::VR_AgArmor_On (e, i);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = (float)((int)bi::ragdollbone (e, glm::vec3 (1.0f, 0.0f, 0.0f) * i, G->QVR_ARMOR_PIECE_BONES_) & (int)takes);
		}
		if (t0 && t1)
		{
			// vr_ar_cut_mask = vr_ar_cut_mask | VR_AgArmor_Bit(i);
			F (OFS_RETURN) = qc::VR_AgArmor_Bit (i);
			G->vr_ar_cut_mask = (float)((int)G->vr_ar_cut_mask | (int)F (OFS_RETURN));
			// vr_ar_cut_at[i] = limbpiece(e, i, 10);
			t0 = i * 3.0f;
			qc::ArraySet_vr_ar_cut_at (t0 / 3.0f, bi::limbpiece (e, i, 10.0f));
			// vr_ar_cut_ang[i] = limbpiece(e, i, 11);
			t0 = i * 3.0f;
			qc::ArraySet_vr_ar_cut_ang (t0 / 3.0f, bi::limbpiece (e, i, 11.0f));
		}
		// }
		i = i + 1.0f;
	}
	// };
}

// vr_agarmor.qc:754
void VR_AgArmor_CutDone (Ent p0, float p1, glm::vec3 p2)
{
	qcvm_t* const vm = qcvm;
	float* const qg = vm->globals;
	qcpp_parm (qg, OFS_PARM0, p0);
	qcpp_parm (qg, OFS_PARM1, p1);
	qcpp_parm (qg, OFS_PARM2, p2);
	QCCpp_EnterFn (vm, 3480);
	constexpr int l_locked_4967 = 77509;
	constexpr int l_e = 77499;
	constexpr int l_locked_4968 = 77510;
	constexpr int l_done = 77500;
	constexpr int l_vel = 77501;
	constexpr int l_return = 1;
	constexpr int l_n = 77505;
	constexpr int l_i = 77504;
	constexpr int l_locked_4972 = 77511;
	constexpr int l_v = 77506;
	// if(vr_ar_cut_ent != e || !vr_ar_cut_mask || !done)
	F (l_locked_4967) = I (g::vr_ar_cut_ent) != I (l_e);
	F (l_locked_4968) = !F (g::vr_ar_cut_mask);
	F (l_locked_4967) = F (l_locked_4967) || F (l_locked_4968);
	F (l_locked_4968) = !F (l_done);
	F (l_locked_4967) = F (l_locked_4967) || F (l_locked_4968);
	if (I (l_locked_4967))
	{
		// vr_ar_cut_ent = world;
		I (g::vr_ar_cut_ent) = I (g::world);
		// return;
		QCPP_RETURN (0, 236924);
		return;
	}
	// vr_ar_cut_ent = world;
	I (g::vr_ar_cut_ent) = I (g::world);
	// if(vlen(vel) > 400)
	QCPP_VSTORE (g::parm0, l_vel);
	QCPP_BUILTIN (236927, 1, 11); // vlen
	F (l_locked_4967) = F (l_return) > 400.0f;
	if (I (l_locked_4967))
	{
		// vel = normalize(vel) * 400;
		QCPP_VSTORE (g::parm0, l_vel);
		QCPP_BUILTIN (236931, 1, 8); // normalize
		QCPP_MULVF (l_vel, l_return, 11069);
	}
	// float n = 0;
	F (l_n) = 0.0f;
	// for(i = 0; i < VR_AR_SLOTS; i++)
	F (l_i) = 0.0f;
	for (;;)
	{
		F (l_locked_4967) = F (l_i) < F (g::VR_AR_SLOTS_);
		if (!I (l_locked_4967))
			break;
		// if(vr_ar_cut_mask & VR_AgArmor_Bit(i))
		I (g::parm0) = I (l_i);
		QCPP_CALL (236938, 1, qct::VR_AgArmor_Bit);
		F (l_locked_4967) = (float)((int)F (g::vr_ar_cut_mask) & (int)F (l_return));
		F (l_locked_4967) = F (l_locked_4967) != 0.0f;
		if (I (l_locked_4967))
		{
			// e.vr_ar_hp[i] = 0;
			I (g::parm0) = I (l_i);
			QCPP_CALL (236943, 1, qct::ArrayGet_vr_ar_hp);
			I (l_locked_4967) = QCPP_ADDRESS (I (l_e), I (l_return), 236944);
			QCPP_STOREP (I (l_locked_4967), I (616));
			// e.vr_ar_mask = e.vr_ar_mask - (e.vr_ar_mask & VR_AgArmor_Bit(i));
			I (l_locked_4967) = QCPP_LOAD (I (l_e), fld::vr_ar_mask);
			I (l_locked_4968) = QCPP_LOAD (I (l_e), fld::vr_ar_mask);
			I (g::parm0) = I (l_i);
			QCPP_CALL (236949, 1, qct::VR_AgArmor_Bit);
			F (l_locked_4968) = (float)((int)F (l_locked_4968) & (int)F (l_return));
			F (l_locked_4967) = F (l_locked_4967) - F (l_locked_4968);
			I (l_locked_4968) = QCPP_ADDRESS (I (l_e), fld::vr_ar_mask, 236952);
			QCPP_STOREP (I (l_locked_4968), I (l_locked_4967));
			// VR_AgArmor_Wear(e, i);
			I (g::parm0) = I (l_e);
			I (g::parm1) = I (l_i);
			QCPP_CALL (236956, 2, qct::VR_AgArmor_Wear);
			// vector v = vel * 0.6 + [crandom() * 60, crandom() * 60, 60 + random() * 60];
			QCPP_MULVF (l_locked_4972, l_vel, 6484);
			QCPP_CALL (236958, 0, qct::crandom);
			F (l_locked_4967) = F (l_return) * 60.0f;
			QCPP_CALL (236960, 0, qct::crandom);
			F (l_locked_4968) = F (l_return) * 60.0f;
			QCPP_BUILTIN (236962, 0, 7); // random
			F (82834) = F (l_return) * 60.0f;
			F (82834) = 60.0f + F (82834);
			I (82839) = I (l_locked_4967);
			I (82840) = I (l_locked_4968);
			I (82841) = I (82834);
			QCPP_VADD (l_v, l_locked_4972, 82839);
			// n = n + (VR_AgArmor_DebrisAt(e, i, vr_ar_cut_at[i], vr_ar_cut_ang[i], v) != world);
			F (l_locked_4967) = F (l_i) * 3.0f;
			F (g::parm0) = F (l_locked_4967) / 3.0f;
			QCPP_CALL (236971, 1, qct::ArrayGet_vr_ar_cut_at);
			F (l_locked_4967) = F (l_i) * 3.0f;
			F (g::parm0) = F (l_locked_4967) / 3.0f;
			I (l_locked_4967) = I (g::return_);
			QCPP_CALL (236975, 1, qct::ArrayGet_vr_ar_cut_ang);
			I (g::parm0) = I (l_e);
			I (g::parm1) = I (l_i);
			QCPP_VSTORE (g::parm2, l_locked_4967);
			QCPP_VSTORE (g::parm3, l_return);
			QCPP_VSTORE (g::parm4, l_v);
			QCPP_CALL (236981, 5, qct::VR_AgArmor_DebrisAt);
			F (l_locked_4967) = I (l_return) != I (g::world);
			F (l_n) = F (l_n) + F (l_locked_4967);
		}
		// }
		F (l_i) = F (l_i) + 1.0f;
	}
	// dprint(sprintf("agarmor: %s's cut dislodged %g plates (pieces %g -> left %g)\n", e.classname, n, vr_ar_cut_mask, e.vr_ar_mask));
	I (g::parm1) = QCPP_LOAD (I (l_e), fld::classname);
	I (g::parm4) = QCPP_LOAD (I (l_e), fld::vr_ar_mask);
	I (g::parm0) = PR_SetEngineString ("agarmor: %s's cut dislodged %g plates (pieces %g -> left %g)\n");
	I (g::parm2) = I (l_n);
	I (g::parm3) = I (g::vr_ar_cut_mask);
	QCPP_BUILTIN (236991, 5, 65); // sprintf
	I (g::parm0) = I (l_return);
	QCPP_BUILTIN (236993, 1, 22); // dprint
	// vr_ar_cut_mask = 0;
	F (g::vr_ar_cut_mask) = 0.0f;
	// };
	QCPP_RETURN (0, 236995);
	return;
}

// vr_agarmor.qc:789
float VR_AgArmor_Holds (Ent e, float joint)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_Holds);
	float i, ternary, takes, t0, t1;
	// if(vr_ar_plate_hit_ent == e && vr_ar_plate_hit_time == time && e.vr_ar_type > 0 &&
	t1 = G->vr_ar_plate_hit_time == G->time;
	t0 = (G->vr_ar_plate_hit_ent == e) && t1;
	if (QI (t0))
	{
		t1 = E (e)->vr_ar_type > 0.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// cvar_hget(joint == 0 ? cvarh_vr_agarmor_helmet_head : cvarh_vr_agarmor_block_cuts))
		t1 = joint == 0.0f;
		if (QI (t1))
		{
			ternary = G->cvarh_vr_agarmor_helmet_head;
		}
		else
		{
			ternary = G->cvarh_vr_agarmor_block_cuts;
		}
		F (OFS_RETURN) = qbi::cvar_hget (ternary);
	}
	if (t0 && F (OFS_RETURN))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// if(e.vr_ar_type <= 0 || !e.vr_ar_mask)
	t0 = E (e)->vr_ar_type <= 0.0f;
	if (!QI (t0))
	{
		t1 = !E (e)->vr_ar_mask;
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(joint == 0)
	if (joint == 0.0f)
	{
		// return cvar_hget(cvarh_vr_agarmor_helmet_head) && VR_AgArmor_On(e, VR_AR_HELMET);
		t0 = qbi::cvar_hget (G->cvarh_vr_agarmor_helmet_head);
		if (t0 != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_AgArmor_On (e, G->TRUE_);
		}
		return t0 && F (OFS_RETURN);
	}
	// if(!cvar_hget(cvarh_vr_agarmor_block_cuts))
	t0 = qbi::cvar_hget (G->cvarh_vr_agarmor_block_cuts);
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// float takes = ragdolllimbs(e, 4, joint);
	takes = bi::ragdolllimbs (e, 4.0f, joint);
	// for(i = 2; i < VR_AR_SLOTS; i++)
	i = 2.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->VR_GRAB_AMMO_POUCH_))
			break;
		// if(VR_AgArmor_On(e, i) && (ragdollbone(e, [i, 0, 0], QVR_ARMOR_PIECE_BONES) & takes))
		t0 = qc::VR_AgArmor_On (e, i);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = (float)((int)bi::ragdollbone (e, glm::vec3 (1.0f, 0.0f, 0.0f) * i, G->QVR_ARMOR_PIECE_BONES_) & (int)takes);
		}
		if (t0 && t1)
		{
			// return TRUE;
			return G->TRUE_;
		}
		// }
		i = i + 1.0f;
	}
	// return FALSE;
	return 0.0f;
}

// vr_agarmor.qc:838
void VR_AgArmor_Flight (Ent targ, glm::vec3 from, glm::vec3)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_Flight);
	// vr_ar_fly_ent = targ;
	G->vr_ar_fly_ent = targ;
	// vr_ar_fly_time = time;
	G->vr_ar_fly_time = G->time;
	// vr_ar_fly_from = from;
	G->vr_ar_fly_from = from;
	// };
}

// vr_agarmor.qc:848
void VR_AgArmor_Shot (Ent targ, glm::vec3 at, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_Shot);
	float t1 = F (82832); // (read before written on a path: the VM's slot)
	float along, t0;
	glm::vec3 from, way;
	// vr_ar_shot_ent = world;
	G->vr_ar_shot_ent = G->world;
	// if(targ.vr_ar_type <= 0 || !targ.vr_ar_mask || dir == '0 0 0')
	t0 = E (targ)->vr_ar_type <= 0.0f || !E (targ)->vr_ar_mask;
	if (t0 || qveq (dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// return;
		return;
	}
	// vr_ar_shot_ent = targ;
	G->vr_ar_shot_ent = targ;
	// vr_ar_shot_time = time;
	G->vr_ar_shot_time = G->time;
	// vr_ar_shot_at = at;
	G->vr_ar_shot_at = at;
	// vector from = at;
	from = at;
	// vector way = normalize(dir);
	way = qbi::normalize (dir);
	// float along = (at - vr_ar_fly_from) * way;
	along = qdot (at - G->vr_ar_fly_from, way);
	// if(vr_ar_fly_ent == targ && vr_ar_fly_time == time && along >= 0 && along <= VR_AR_SHOT_BACK &&
	t0 = (G->vr_ar_fly_ent == targ) && (G->vr_ar_fly_time == G->time);
	t0 = t0 && (along >= 0.0f);
	t1 = along <= G->QVR_VRBITS0_OFFHAND_RELOADING_;
	t0 = t0 && t1;
	if (QI (t0))
	{
		// vlen(at - (vr_ar_fly_from + way * along)) <= VR_AR_SHOT_NEAR)
		t1 = qbi::vlen (at - (G->vr_ar_fly_from + (way * along))) <= G->QVR_VRBITS0_MAINHAND_PREVGRABBING_;
	}
	if (t0 && t1)
	{
		// from = vr_ar_fly_from + way * VR_AR_SHOT_BACK;
		from = G->vr_ar_fly_from + (way * G->QVR_VRBITS0_OFFHAND_RELOADING_);
	}
	// vr_ar_shot_piece = ragdollbone(targ, from, QVR_ARMOR_SHOT, dir);
	G->vr_ar_shot_piece = bi::ragdollbone (targ, from, G->QVR_ARMOR_SHOT_, dir);
	// vr_ar_shots = vr_ar_shots + 1;
	G->vr_ar_shots = G->vr_ar_shots + 1.0f;
	// };
}

// vr_agarmor.qc:875
float VR_AgArmor_PushScale (Ent targ, glm::vec3 at, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_PushScale);
	float t1 = F (82832); // (read before written on a path: the VM's slot)
	float p, t0;
	// if(targ.vr_ar_type <= 0 || !targ.vr_ar_mask || dir == '0 0 0')
	t0 = E (targ)->vr_ar_type <= 0.0f || !E (targ)->vr_ar_mask;
	if (t0 || qveq (dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// return 1;
		return 1.0f;
	}
	// float p = ragdollbone(targ, at, QVR_ARMOR_SHOT, normalize(dir));
	p = bi::ragdollbone (targ, at, G->QVR_ARMOR_SHOT_, qbi::normalize (dir));
	// if(p < 0 || p >= VR_AR_SLOTS || !VR_AgArmor_On(targ, p))
	t1 = p >= G->VR_GRAB_AMMO_POUCH_;
	if (((p < 0.0f) || t1) || !qc::VR_AgArmor_On (targ, p))
	{
		// return 1;
		return 1.0f;
	}
	// return max(0, cvar_hget(cvarh_vr_agarmor_impulse));
	return qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agarmor_impulse));
}

// vr_agarmor.qc:890
float VR_AgArmor_PieceAt (Ent targ, glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_PieceAt);
	bool t1;
	// if(vr_ar_shot_ent == targ && vr_ar_shot_time == time && vlen(at - vr_ar_shot_at) <= VR_AR_SHOT_NEAR)
	t1 = G->vr_ar_shot_time == G->time;
	if (((G->vr_ar_shot_ent == targ) && t1) && qbi::vlen (at - G->vr_ar_shot_at) <= G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)
	{
		// return vr_ar_shot_piece;
		return G->vr_ar_shot_piece;
	}
	// return ragdollbone(targ, at, QVR_ARMOR_PIECE_AT);
	return bi::ragdollbone (targ, at, G->QVR_ARMOR_PIECE_AT_);
}

// vr_agarmor.qc:901
float VR_AgArmor_Through (Ent targ, float p, float damage, float rule)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_Through);
	float save, t0;
	// if(rule)
	if (rule != 0.0f)
	{
		// return 0;
		return 0.0f;
	}
	// float save = min(ceil(VR_AgArmor_Frac(targ.vr_ar_type) * damage), damage);
	save = qbi::min_ (qbi::ceil (qc::VR_AgArmor_Frac (E (targ)->vr_ar_type) * damage), damage);
	// return damage - min(save, targ.vr_ar_hp[p]);
	t0 = damage - qbi::min_ (save, QCPP_LOADF (targ, (qc::ArrayGet_vr_ar_hp (p), I (OFS_RETURN))));
	return t0;
}

// vr_agarmor.qc:920
float VR_AgArmor_HitFx (Ent targ, glm::vec3 org, glm::vec3 vel, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_HitFx);
	float t1 = F (82832); // (read before written on a path: the VM's slot)
	float p, through, t0;
	glm::vec3 out, ternary, v0;
	// if(targ.vr_ar_type <= 0 || !targ.vr_ar_mask || damage <= 0)
	t0 = E (targ)->vr_ar_type <= 0.0f || !E (targ)->vr_ar_mask;
	if (t0 || (damage <= 0.0f))
	{
		// return 1;
		return 1.0f;
	}
	// float p = VR_AgArmor_PieceAt(targ, org);
	p = qc::VR_AgArmor_PieceAt (targ, org);
	// if(p < 0 || p >= VR_AR_SLOTS || !VR_AgArmor_On(targ, p))
	t1 = p >= G->VR_GRAB_AMMO_POUCH_;
	if (((p < 0.0f) || t1) || !qc::VR_AgArmor_On (targ, p))
	{
		// return 1;
		return 1.0f;
	}
	// float through = max(0, VR_AgArmor_Through(targ, p, damage, cvar_hget(cvarh_vr_agarmor_rule))) / damage;
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agarmor_rule);
	F (OFS_RETURN) = qc::VR_AgArmor_Through (targ, p, damage, F (OFS_RETURN));
	through = qbi::max_ (0.0f, F (OFS_RETURN)) / damage;
	// vector out = vel == '0 0 0' ? '0 0 1' : normalize(vel); // (the blood's way: off the surface)
	if (qveq (vel, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		ternary = glm::vec3 (0.0f, 0.0f, 1.0f);
	}
	else
	{
		ternary = qbi::normalize (vel);
	}
	out = ternary;
	// particle2(org, (out + '0 0 0.3') * 60, QVR_PARTICLE_PRESET_SPARKS, max(6, min(16, 4 + damage)));
	v0 = (out + glm::vec3 (0.0f, 0.0f, 0.300000012f)) * 60.0f;
	F (OFS_RETURN) = qbi::min_ (16.0f, 4.0f + damage);
	F (OFS_RETURN) = qbi::max_ (6.0f, F (OFS_RETURN));
	bi::particle2 (org, v0, G->AID_LAVA_NAILS_, F (OFS_RETURN));
	// vr_ar_fx_sparks = vr_ar_fx_sparks + 1;
	G->vr_ar_fx_sparks = G->vr_ar_fx_sparks + 1.0f;
	// vr_ar_fx_bled = vr_ar_fx_bled + (through > 0);
	G->vr_ar_fx_bled = G->vr_ar_fx_bled + (through > 0.0f);
	// vr_ar_fx_ent = targ;
	G->vr_ar_fx_ent = targ;
	// vr_ar_fx_time = time;
	G->vr_ar_fx_time = G->time;
	// return through;
	return through;
}

// vr_agarmor.qc:949
void VR_AgArmor_PelletsClear ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_PelletsClear);
	float i;
	// vr_ar_pel_ent = world;
	G->vr_ar_pel_ent = G->world;
	// vr_ar_pel_sum = 0;
	G->vr_ar_pel_sum = 0.0f;
	// for(i = 0; i < VR_AR_SLOTS; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->VR_GRAB_AMMO_POUCH_))
			break;
		// vr_ar_pel[i] = 0;
		qc::ArraySet_vr_ar_pel (i, 0.0f);
		// }
		i = i + 1.0f;
	}
	// };
}

// vr_agarmor.qc:960
void VR_AgArmor_PelletAdd (Ent hit, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_PelletAdd);
	float t1 = F (82832); // (read before written on a path: the VM's slot)
	float p, t0;
	// if(hit.vr_ar_type <= 0 || !hit.vr_ar_mask || !VR_Hit_On(hit))
	t0 = E (hit)->vr_ar_type <= 0.0f;
	if (!QI (t0))
	{
		t1 = !E (hit)->vr_ar_mask;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !qc::VR_Hit_On (hit);
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// vr_ar_pel_ent = hit;
	G->vr_ar_pel_ent = hit;
	// vr_ar_pel_sum = vr_ar_pel_sum + damage;
	G->vr_ar_pel_sum = G->vr_ar_pel_sum + damage;
	// float p = VR_AgArmor_PieceAt(hit, hit_at);
	p = qc::VR_AgArmor_PieceAt (hit, G->hit_at);
	// if(p >= 0 && p < VR_AR_SLOTS)
	if ((p >= 0.0f) && (p < G->VR_GRAB_AMMO_POUCH_))
	{
		// vr_ar_pel[p] = vr_ar_pel[p] + damage;
		t0 = (qc::ArrayGet_vr_ar_pel (p), F (OFS_RETURN)) + damage;
		qc::ArraySet_vr_ar_pel (p, t0);
	}
	// };
}

// vr_agarmor.qc:985
void VR_AgArmor_Guard (Ent targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_Guard);
	float p, t0;
	// if(targ.vr_ar_type <= 0 || !targ.vr_ar_mask || vr_decap_ent != targ || vr_decap_time != time)
	t0 = E (targ)->vr_ar_type <= 0.0f || !E (targ)->vr_ar_mask;
	t0 = t0 || (G->vr_decap_ent != targ);
	if (t0 || (G->vr_decap_time != G->time))
	{
		// return;
		return;
	}
	// if(vr_decap_limb < 0)
	if (G->vr_decap_limb < 0.0f)
	{
		// if(cvar_hget(cvarh_vr_agarmor_helmet_head) && VR_AgArmor_On(targ, VR_AR_HELMET))
		t0 = qbi::cvar_hget (G->cvarh_vr_agarmor_helmet_head);
		if (t0 != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_AgArmor_On (targ, G->TRUE_);
		}
		if (t0 && F (OFS_RETURN))
		{
			// vr_decap_ent = world;
			G->vr_decap_ent = G->world;
			// dprint("agarmor: the helmet stops the head pop\n");
			bi::dprint (qstr::agarmor_the_helmet_stops_the_head);
		}
		// return;
		return;
	}
	// if(!cvar_hget(cvarh_vr_agarmor_block_cuts))
	t0 = qbi::cvar_hget (G->cvarh_vr_agarmor_block_cuts);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// float p = VR_AgArmor_PieceAt(targ, vr_decap_at);
	p = qc::VR_AgArmor_PieceAt (targ, G->vr_decap_at);
	// if(p >= 2 && p < VR_AR_SLOTS && VR_AgArmor_On(targ, p))
	if (((p >= 2.0f) && (p < G->VR_GRAB_AMMO_POUCH_)) && qc::VR_AgArmor_On (targ, p))
	{
		// vr_decap_ent = world;
		G->vr_decap_ent = G->world;
		// dprint(sprintf("agarmor: piece %g stops the cut\n", p));
		bi::dprint (bi::sprintf (qstr::agarmor_piece_g_stops_the_cut, p));
	}
	// };
}

// vr_agarmor.qc:1012
float VR_AgArmor_Damage (Ent targ, Ent inflictor, Ent attacker, float damage, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_Damage);
	float i, p, head, facing, sh, ternary, frac, rule, saved, cost, part, save, ternary_77528, r, t0, t1, t2;
	glm::vec3 at, from, d, pos;
	// vector at = (targ.absmin + targ.absmax) * 0.5;
	at = (E (targ)->absmin + E (targ)->absmax) * 0.5f;
	// vr_ar_last_save = 0;
	G->vr_ar_last_save = 0.0f;
	// vr_ar_last_piece = -1;
	G->vr_ar_last_piece = -1.0f;
	// vr_ar_plate_hit_ent = world;
	G->vr_ar_plate_hit_ent = G->world;
	// if(targ.vr_ar_type <= 0 || damage <= 0)
	if ((E (targ)->vr_ar_type <= 0.0f) || (damage <= 0.0f))
	{
		// return damage;
		return damage;
	}
	// if(inflictor != world && inflictor != attacker && inflictor == vr_ar_block_inf && targ == vr_ar_block_ent &&
	t0 = (inflictor != G->world) && (inflictor != attacker);
	t0 = t0 && (inflictor == G->vr_ar_block_inf);
	t0 = t0 && (targ == G->vr_ar_block_ent);
	// time == vr_ar_block_time && cvar_hget(cvarh_vr_agarmor_rule))
	t0 = t0 && (G->time == G->vr_ar_block_time);
	if (QI (t0))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agarmor_rule);
	}
	if (t0 && F (OFS_RETURN))
	{
		// vr_ar_last_save = damage;
		G->vr_ar_last_save = damage;
		// return 0;
		return 0.0f;
	}
	// if(!targ.vr_ar_mask)
	if (!QI (E (targ)->vr_ar_mask))
	{
		// return damage;
		return damage;
	}
	// VR_AgArmor_Guard(targ);
	qc::VR_AgArmor_Guard (targ);
	// for(i = 0; i < VR_AR_SLOTS; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->VR_GRAB_AMMO_POUCH_))
			break;
		// vr_ar_share[i] = 0;
		qc::ArraySet_vr_ar_share (i, 0.0f);
		// }
		i = i + 1.0f;
	}
	// if(VR_Hit_Pellets() > 0 && vr_ar_pel_ent == targ && vr_ar_pel_sum > 0)
	t0 = qc::VR_Hit_Pellets () > 0.0f;
	t0 = t0 && (G->vr_ar_pel_ent == targ);
	t1 = G->vr_ar_pel_sum > 0.0f;
	if (t0 && t1)
	{
		// for(i = 0; i < VR_AR_SLOTS; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < G->VR_GRAB_AMMO_POUCH_))
				break;
			// vr_ar_share[i] = vr_ar_pel[i] / vr_ar_pel_sum;
			qc::ArrayGet_vr_ar_pel (i);
			qc::ArraySet_vr_ar_share (i, F (OFS_RETURN) / G->vr_ar_pel_sum);
			// }
			i = i + 1.0f;
		}
		// at = hit_at;
		at = G->hit_at;
		// else if(VR_Hit_On(targ))
	}
	else
	{
		t0 = qc::VR_Hit_On (targ) != 0.0f;
		if (QI (t0))
		{
			// p = VR_AgArmor_PieceAt(targ, hit_at);
			p = qc::VR_AgArmor_PieceAt (targ, G->hit_at);
			// vr_ar_last_piece = p;
			G->vr_ar_last_piece = p;
			// at = hit_at;
			at = G->hit_at;
			// if(p >= 0 && p < VR_AR_SLOTS)
			t1 = p < G->VR_GRAB_AMMO_POUCH_;
			if ((p >= 0.0f) && t1)
			{
				// vr_ar_share[p] = 1;
				qc::ArraySet_vr_ar_share (p, 1.0f);
			}
			// float head = cvar_hget(cvarh_vr_headshot_mult);
			head = qbi::cvar_hget (G->cvarh_vr_headshot_mult);
			// if(p == VR_AR_HELMET && VR_Hit_Zone(targ) == VR_REGION_HEAD && VR_AgArmor_On(targ, p) && cvar_hget(cvarh_vr_agarmor_helmet_head) &&
			t0 = ((p == G->TRUE_ && qc::VR_Hit_Zone (targ) == 1.0f) && qc::VR_AgArmor_On (targ, p)) &&
			     qbi::cvar_hget (G->cvarh_vr_agarmor_helmet_head);
			if (QI (t0))
			{
				// cvar_hget(cvarh_vr_positional_damage) && head > 1)
				F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_positional_damage);
			}
			t1 = head > 1.0f;
			if ((t0 && F (OFS_RETURN)) && t1)
			{
				// damage = damage * (1 + (head - 1) * 0.5) / head;
				damage = (damage * (1.0f + ((head - 1.0f) * 0.5f))) / head;
			}
			// else if(vr_limb_wear_ent == targ && vr_limb_wear_time == time)
		}
		else if ((G->vr_limb_wear_ent == targ) && (G->vr_limb_wear_time == G->time))
		{
			// p = VR_AgArmor_PieceAt(targ, vr_limb_wear_at);
			p = qc::VR_AgArmor_PieceAt (targ, G->vr_limb_wear_at);
			// vr_ar_last_piece = p;
			G->vr_ar_last_piece = p;
			// at = vr_limb_wear_at;
			at = G->vr_limb_wear_at;
			// if(p >= 0 && p < VR_AR_SLOTS)
			t1 = p < G->VR_GRAB_AMMO_POUCH_;
			if ((p >= 0.0f) && t1)
			{
				// vr_ar_share[p] = 1;
				qc::ArraySet_vr_ar_share (p, 1.0f);
			}
			// else
			// vector from = attacker.origin;
		}
		else
		{
			from = E (attacker)->origin;
			// if(inflictor != world && inflictor != targ)
			t1 = inflictor != targ;
			if ((inflictor != G->world) && t1)
			{
				// from = (inflictor.absmin + inflictor.absmax) * 0.5;
				from = (E (inflictor)->absmin + E (inflictor)->absmax) * 0.5f;
			}
			// vector d = from - at;
			d = from - at;
			// float facing = 0;
			facing = 0.0f;
			// for(i = 0; i < VR_AR_SLOTS; i++)
			i = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(i < G->VR_GRAB_AMMO_POUCH_))
					break;
				// vector pos = limbpiece(targ, i, 10);
				pos = bi::limbpiece (targ, i, 10.0f);
				// if(vlen(d) < 1 || pos == '0 0 0' || (pos - at) * d >= 0)
				t0 = qbi::vlen (d) < 1.0f;
				t1 = qveq (pos, glm::vec3 (0.0f, 0.0f, 0.0f));
				t0 = t0 || t1;
				if (!QI (t0))
				{
					t1 = qdot (pos - at, d) >= 0.0f;
				}
				if (t0 || t1)
				{
					// float sh = (i < VR_AR_PIECES || VR_AgArmor_On(targ, i)) ? VR_AgArmor_ShareOf(targ, i) : 0;
					t0 = i < G->MOVETYPE_BOUNCE_;
					if (!QI (t0))
					{
						F (OFS_RETURN) = qc::VR_AgArmor_On (targ, i);
					}
					if (t0 || F (OFS_RETURN))
					{
						t0 = qc::VR_AgArmor_ShareOf (targ, i);
						ternary = t0;
					}
					else
					{
						ternary = 0.0f;
					}
					sh = ternary;
					// facing = facing + sh;
					facing = facing + sh;
					// vr_ar_share[i] = sh;
					qc::ArraySet_vr_ar_share (i, sh);
				}
				// }
				i = i + 1.0f;
			}
			// for(i = 0; i < VR_AR_SLOTS; i++)
			i = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(i < G->VR_GRAB_AMMO_POUCH_))
					break;
				// vr_ar_share[i] = vr_ar_share[i] / max(1, facing);
				qc::ArrayGet_vr_ar_share (i);
				t0 = F (OFS_RETURN);
				t0 = t0 / qbi::max_ (1.0f, facing);
				qc::ArraySet_vr_ar_share (i, t0);
				// }
				i = i + 1.0f;
			}
			// if(vr_ar_last_piece >= 0 && VR_AgArmor_On(targ, vr_ar_last_piece))
		}
	}
	t0 = G->vr_ar_last_piece >= 0.0f;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_AgArmor_On (targ, G->vr_ar_last_piece);
	}
	if (t0 && F (OFS_RETURN))
	{
		// vr_ar_plate_hit_ent = targ; // (a corpse's piece this hit wears pops nothing: VR_AgArmor_Holds)
		G->vr_ar_plate_hit_ent = targ;
		// vr_ar_plate_hit_time = time;
		G->vr_ar_plate_hit_time = G->time;
	}
	// float frac = VR_AgArmor_Frac(targ.vr_ar_type);
	frac = qc::VR_AgArmor_Frac (E (targ)->vr_ar_type);
	// float rule = cvar_hget(cvarh_vr_agarmor_rule);
	rule = qbi::cvar_hget (G->cvarh_vr_agarmor_rule);
	// float saved = 0;
	saved = 0.0f;
	// float cost = VR_ARK_PlateCost(attacker); // (1; the Survival Arena's Can Opener: a plate pays twice what it saves)
	cost = qc::VR_ARK_PlateCost (attacker);
	// for(i = 0; i < VR_AR_SLOTS; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->VR_GRAB_AMMO_POUCH_))
			break;
		// if(vr_ar_share[i] > 0 && VR_AgArmor_On(targ, i))
		t0 = (qc::ArrayGet_vr_ar_share (i), F (OFS_RETURN)) > 0.0f;
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_AgArmor_On (targ, i);
		}
		if (t0 && F (OFS_RETURN))
		{
			// float part = damage * vr_ar_share[i];
			part = damage * (qc::ArrayGet_vr_ar_share (i), F (OFS_RETURN));
			// float save = rule ? part : ceil(frac * part);
			if (rule != 0.0f)
			{
				ternary_77528 = part;
			}
			else
			{
				ternary_77528 = qbi::ceil (frac * part);
			}
			save = ternary_77528;
			// save = min(save, part);
			save = qbi::min_ (save, part);
			// if(!rule && save * cost > targ.vr_ar_hp[i])
			t0 = !rule;
			if (QI (t0))
			{
				t1 = save * cost;
				t2 = QCPP_LOADF (targ, (qc::ArrayGet_vr_ar_hp (i), I (OFS_RETURN)));
				t1 = t1 > t2;
			}
			if (t0 && t1)
			{
				// save = targ.vr_ar_hp[i] / cost;
				t0 = QCPP_LOADF (targ, (qc::ArrayGet_vr_ar_hp (i), I (OFS_RETURN)));
				save = t0 / cost;
			}
			// targ.vr_ar_hp[i] = max(0, targ.vr_ar_hp[i] - save * cost);
			qc::ArrayGet_vr_ar_hp (i);
			t0 = F (OFS_RETURN);
			t1 = QCPP_LOADF (targ, (qc::ArrayGet_vr_ar_hp (i), I (OFS_RETURN)));
			F (OFS_RETURN) = qbi::max_ (0.0f, t1 - (save * cost));
			t1 = QF (QCPP_ADDRESS (targ, QI (t0), 237604));
			QCPP_STOREP (QI (t1), I (OFS_RETURN));
			// saved = saved + save;
			saved = saved + save;
			// if(targ.vr_ar_hp[i] <= 0)
			t0 = QCPP_LOADF (targ, (qc::ArrayGet_vr_ar_hp (i), I (OFS_RETURN)));
			if (t0 <= 0.0f)
			{
				// VR_AgArmor_Break(targ, i);
				qc::VR_AgArmor_Break (targ, i);
			}
			// VR_AgArmor_Wear(targ, i);
			qc::VR_AgArmor_Wear (targ, i);
		}
		// }
		i = i + 1.0f;
	}
	// if(saved > 0)
	if (saved > 0.0f)
	{
		// if(vr_ar_fx_ent != targ || vr_ar_fx_time != time)
		if ((G->vr_ar_fx_ent != targ) || (G->vr_ar_fx_time != G->time))
		{
			// particle2(at, '0 0 40', QVR_PARTICLE_PRESET_SPARKS, max(6, min(16, 4 + saved)));
			F (OFS_RETURN) = qbi::min_ (16.0f, 4.0f + saved);
			F (OFS_RETURN) = qbi::max_ (6.0f, F (OFS_RETURN));
			bi::particle2 (at, glm::vec3 (0.0f, 0.0f, 40.0f), G->AID_LAVA_NAILS_, F (OFS_RETURN));
			// vr_ar_fx_sparks = vr_ar_fx_sparks + 1;
			G->vr_ar_fx_sparks = G->vr_ar_fx_sparks + 1.0f;
			// vr_ar_fx_bled = vr_ar_fx_bled + (saved < damage);
			G->vr_ar_fx_bled = G->vr_ar_fx_bled + (saved < damage);
		}
		// float r = random();
		r = qbi::random ();
		// if(r < 0.33) sound(targ, CHAN_AUTO, "weapons/ric1.wav", 0.8, ATTN_NORM);
		if (r < 0.330000013f)
		{
			qc::sound (targ, G->cVR_OffHand, qstr::weapons_ric1_wav, 0.800000012f, G->TRUE_);
			// else if(r < 0.66) sound(targ, CHAN_AUTO, "weapons/ric2.wav", 0.8, ATTN_NORM);
		}
		else if (r < 0.660000026f)
		{
			qc::sound (targ, G->cVR_OffHand, qstr::weapons_ric2_wav, 0.800000012f, G->TRUE_);
			// else sound(targ, CHAN_AUTO, "weapons/ric3.wav", 0.8, ATTN_NORM);
		}
		else
		{
			qc::sound (targ, G->cVR_OffHand, qstr::weapons_ric3_wav, 0.800000012f, G->TRUE_);
			// vr_ar_last_save = saved;
		}
	}
	G->vr_ar_last_save = saved;
	// if(saved > 0 && vr_ar_last_piece >= 0)
	if ((saved > 0.0f) && (G->vr_ar_last_piece >= 0.0f))
	{
		// vr_ar_block_inf = inflictor; // (its blast this frame: above)
		G->vr_ar_block_inf = inflictor;
		// vr_ar_block_ent = targ;
		G->vr_ar_block_ent = targ;
		// vr_ar_block_time = time;
		G->vr_ar_block_time = G->time;
	}
	// return damage - saved;
	return damage - saved;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArraySet_vr_ar_cut_at ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_ar_cut_at (F (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_ar_cut_ang ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_ar_cut_ang (F (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_vr_ar_cut_at ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_ar_cut_at (F (OFS_PARM0));
}
void ArrayGet_vr_ar_cut_ang ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_ar_cut_ang (F (OFS_PARM0));
}
void ArraySet_vr_ar_pel ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_ar_pel (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_vr_ar_pel ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_ar_pel (F (OFS_PARM0));
}
void ArraySet_vr_ar_share ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_ar_share (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_vr_ar_share ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_ar_share (F (OFS_PARM0));
}
void VR_AgArmor_Share ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AgArmor_Share (F (OFS_PARM0));
}
void VR_AgArmor_Bit ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AgArmor_Bit (F (OFS_PARM0));
}
void VR_AgArmor_On ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AgArmor_On (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_AgArmor_Frac ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AgArmor_Frac (F (OFS_PARM0));
}
void VR_AgArmor_Full ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AgArmor_Full (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_AgArmor_ShareOf ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AgArmor_ShareOf (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_AgArmor_PoolScale ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AgArmor_PoolScale (Ent (I (OFS_PARM0)));
}
void VR_AgArmor_FullOf ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AgArmor_FullOf (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_AgArmor_Wear ()
{
	float* const qg = qcvm->globals;
	qc::VR_AgArmor_Wear (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AgArmor_Give ()
{
	float* const qg = qcvm->globals;
	qc::VR_AgArmor_Give (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_AgArmor_SetCmd ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AgArmor_SetCmd (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_AgArmor_Rand ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AgArmor_Rand (F (OFS_PARM0), QV (OFS_PARM1));
}
void VR_AgArmor_SkillValue ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AgArmor_SkillValue (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_AgArmor_Roll ()
{
	float* const qg = qcvm->globals;
	qc::VR_AgArmor_Roll (F (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AgArmor_Spawn ()
{
	float* const qg = qcvm->globals;
	qc::VR_AgArmor_Spawn (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AgArmor_Toolgun ()
{
	float* const qg = qcvm->globals;
	qc::VR_AgArmor_Toolgun (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_AgArmor_ModelOf ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AgArmor_ModelOf (Str (I (OFS_PARM0)), F (OFS_PARM1)).id ();
}
void VR_AgArmor_Model ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AgArmor_Model (Ent (I (OFS_PARM0)), F (OFS_PARM1)).id ();
}
void VR_AgArmor_PrecacheOf ()
{
	float* const qg = qcvm->globals;
	qc::VR_AgArmor_PrecacheOf (Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_BeastArmour_Precache ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_BeastArmour_Precache (Ent (I (OFS_PARM0)));
}
void VR_BeastArmour_Spawn ()
{
	float* const qg = qcvm->globals;
	qc::VR_BeastArmour_Spawn (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AgArmor_DebrisTime ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AgArmor_DebrisTime ();
}
void VR_AgArmor_DebrisFade ()
{
	float* const qg = qcvm->globals;
	qc::VR_AgArmor_DebrisFade (game::self ());
	QCPP_DONEG ();
}
void VR_AgArmor_DebrisGrabbed ()
{
	float* const qg = qcvm->globals;
	qc::VR_AgArmor_DebrisGrabbed (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AgArmor_DebrisOf ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AgArmor_DebrisOf (Str (I (OFS_PARM0)),
	                                          F (OFS_PARM1),
	                                          F (OFS_PARM2),
	                                          QV (OFS_PARM3),
	                                          QV (OFS_PARM4),
	                                          QV (OFS_PARM5))
	                     .ofs ();
}
void VR_AgArmor_DebrisAt ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AgArmor_DebrisAt (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2), QV (OFS_PARM3), QV (OFS_PARM4))
	                     .ofs ();
}
void VR_AgArmor_DebrisBroken ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AgArmor_DebrisBroken (Ent (I (OFS_PARM0)),
	                                              Str (I (OFS_PARM1)),
	                                              F (OFS_PARM2),
	                                              F (OFS_PARM3),
	                                              QV (OFS_PARM4),
	                                              QV (OFS_PARM5),
	                                              QV (OFS_PARM6));
}
void VR_AgArmor_Debris ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AgArmor_Debris (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_AgArmor_Break ()
{
	float* const qg = qcvm->globals;
	qc::VR_AgArmor_Break (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AgArmor_Shed ()
{
	float* const qg = qcvm->globals;
	qc::VR_AgArmor_Shed (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AgArmor_CutPrepare ()
{
	float* const qg = qcvm->globals;
	qc::VR_AgArmor_CutPrepare (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AgArmor_CutDone ()
{
	float* const qg = qcvm->globals;
	qc::VR_AgArmor_CutDone (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_AgArmor_Holds ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AgArmor_Holds (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_AgArmor_Flight ()
{
	float* const qg = qcvm->globals;
	qc::VR_AgArmor_Flight (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_AgArmor_Shot ()
{
	float* const qg = qcvm->globals;
	qc::VR_AgArmor_Shot (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_AgArmor_PushScale ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AgArmor_PushScale (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2));
}
void VR_AgArmor_PieceAt ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AgArmor_PieceAt (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
}
void VR_AgArmor_Through ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AgArmor_Through (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
}
void VR_AgArmor_HitFx ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AgArmor_HitFx (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3));
}
void VR_AgArmor_PelletsClear ()
{
	float* const qg = qcvm->globals;
	qc::VR_AgArmor_PelletsClear ();
	QCPP_DONEG ();
}
void VR_AgArmor_PelletAdd ()
{
	float* const qg = qcvm->globals;
	qc::VR_AgArmor_PelletAdd (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AgArmor_Guard ()
{
	float* const qg = qcvm->globals;
	qc::VR_AgArmor_Guard (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AgArmor_Damage ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AgArmor_Damage (Ent (I (OFS_PARM0)),
	                                        Ent (I (OFS_PARM1)),
	                                        Ent (I (OFS_PARM2)),
	                                        F (OFS_PARM3),
	                                        F (OFS_PARM4));
}
} // namespace qct
