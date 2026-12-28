// vr_agarmor.cpp -- the game code of QuakeC's vr_agarmor.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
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
constexpr float plateCount = 10.0f;
namespace g
{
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
constexpr int SUB_Null = 879;
constexpr int forcegrabbable_touch = 3016;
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


// vr_agarmor.qc:30
float VR_AgArmor_Share (float i)
{
	const FnFrame frame (fnum::VR_AgArmor_Share);
	if (i == 0.0f)
	{
		return 30.0f;
	}
	if (i == 1.0f)
	{
		return 12.0f;
	}
	if (i < 4.0f)
	{
		return 7.0f;
	}
	if (i < 6.0f)
	{
		return 6.0f;
	}
	if (i < 8.0f)
	{
		return 8.0f;
	}
	return 6.0f;
}

// vr_agarmor.qc:40
float VR_AgArmor_Bit (float i)
{
	const FnFrame frame (fnum::VR_AgArmor_Bit);
	float b = 1.0f;
	while (frame.turn () && (i > 0.0f))
	{
		b = b * 2.0f;
		i = i - 1.0f;
	}
	return b;
}

// vr_agarmor.qc:50
float VR_AgArmor_On (Ent e, float i)
{
	const FnFrame frame (fnum::VR_AgArmor_On);
	// float(entity e, float i) VR_AgArmor_On = { return (e.vr_ar_mask & VR_AgArmor_Bit(i)) != 0; };
	float t0 = E (e)->vr_ar_mask;
	return ((float)((int)t0 & (int)qc::VR_AgArmor_Bit (i))) != 0.0f;
}

// vr_agarmor.qc:54
float VR_AgArmor_Frac (float type)
{
	const FnFrame frame (fnum::VR_AgArmor_Frac);
	if (type >= 3.0f)
	{
		return 0.800000012f;
	}
	if (type == 2.0f)
	{
		return 0.600000024f;
	}
	return 0.300000012f;
}

// vr_agarmor.qc:61
float VR_AgArmor_Full (float type, float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_Full);
	// float(float type, float i) VR_AgArmor_Full = { return max(1, rint((50 + 50 * type) * VR_AgArmor_Share(i) / 96)); };
	float t0 = 50.0f + (50.0f * type);
	return qbi::max_ (1.0f, qbi::rint ((t0 * qc::VR_AgArmor_Share (i)) / 96.0f));
}

// vr_agarmor.qc:68
float VR_AgArmor_ShareOf (Ent e, float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_ShareOf);
	glm::vec3 v0;
	float slots = bi::ragdollbone (e, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_ARMOR_BEAST);
	if (slots <= 0.0f)
	{
		return qc::VR_AgArmor_Share (i);
	}
	v0.x = 4.0f;
	v0.y = i;
	v0.z = 0.0f;
	float owner = bi::ragdollbone (e, v0, qk::QVR_ARMOR_BEAST);
	owner = owner >= 0.0f ? owner : i;
	float t90 = qc::VR_AgArmor_Share (owner);
	v0.x = 5.0f;
	v0.y = i;
	v0.z = 0.0f;
	float t0 = t90;
	return t0 / qbi::max_ (1.0f, bi::ragdollbone (e, v0, qk::QVR_ARMOR_BEAST));
}

// vr_agarmor.qc:82
float VR_AgArmor_PoolScale (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_PoolScale);
	float ternary, ternary_77502;
	if (QCPP_SEQ (E (e)->classname, qstr::monster_dog))
	{
		ternary = G->cvarh_vr_agarmor_pool_dog;
	}
	else
	{
		if (QCPP_SEQ (E (e)->classname, qstr::monster_ogre))
		{
			ternary_77502 = G->cvarh_vr_agarmor_pool_ogre;
		}
		else
		{
			ternary_77502 = QCPP_SEQ (E (e)->classname, qstr::monster_wizard)
			                    ? G->cvarh_vr_agarmor_pool_scrag
			                    : (QCPP_SEQ (E (e)->classname, qstr::monster_demon1) ? G->cvarh_vr_agarmor_pool_fiend : 0.0f);
		}
		ternary = ternary_77502;
	}
	float h = ternary;
	if (h != 0.0f)
	{
		return qbi::max_ (0.0f, qbi::cvar_hget (h));
	}
	return 1.0f;
}

// vr_agarmor.qc:90
float VR_AgArmor_FullOf (Ent e, float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_FullOf);
	float scale = bi::ragdollbone (e, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_ARMOR_BEAST) > 0.0f
	                  ? qc::VR_AgArmor_PoolScale (e)
	                  : 1.0f;
	float t0 = 50.0f + (50.0f * E (e)->vr_ar_type);
	return qbi::max_ (1.0f, qbi::rint (((t0 * qc::VR_AgArmor_ShareOf (e, i)) / 96.0f) * scale));
}

// vr_agarmor.qc:98
void VR_AgArmor_Wear (Ent e, float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_Wear);
	float b = qc::VR_AgArmor_Bit (i);
	e.set (&qfields::vr_ar_wear, E (e)->vr_ar_wear - (float)((int)E (e)->vr_ar_wear & (int)b));
	e.set (&qfields::vr_ar_wear2, E (e)->vr_ar_wear2 - (float)((int)E (e)->vr_ar_wear2 & (int)b));
	if (!QI (qc::VR_AgArmor_On (e, i)))
	{
		return;
	}
	float t0 = QCPP_LOADF (e, game::at (G->vr_ar_hp, i));
	float left = t0 / qc::VR_AgArmor_FullOf (e, i);
	if (left <= 0.660000026f)
	{
		e.set (&qfields::vr_ar_wear, (float)((int)E (e)->vr_ar_wear | (int)b));
	}
	if (left <= 0.330000013f)
	{
		e.set (&qfields::vr_ar_wear2, (float)((int)E (e)->vr_ar_wear2 | (int)b));
	}
}

// vr_agarmor.qc:113
void VR_AgArmor_Give (Ent e, float type, float mask)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_Give);
	float i, t1;
	glm::vec3 v0;
	float beast = bi::ragdollbone (e, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_ARMOR_BEAST);
	if (beast > 0.0f)
	{
		// (the Armour Studio's part worn alone: that piece alone, agarmor::give exact)
		if ((float)((int)mask & (int)1.0f) && (!G->vr_ar_give_exact))
		{
			mask = (float)((int)mask | (int)bi::ragdollbone (e, glm::vec3 (1.0f, 0.0f, 0.0f), qk::QVR_ARMOR_BEAST));
		}
		// for(i = VR_AR_PIECES; i < VR_AR_SLOTS; i++)
		i = plateCount;
		while (frame.turn () && (i < qk::VR_AR_SLOTS))
		{
			v0.x = 4.0f;
			v0.y = i;
			v0.z = 0.0f;
			float owner = bi::ragdollbone (e, v0, qk::QVR_ARMOR_BEAST);
			// if(owner >= 0 && owner < VR_AR_PIECES && (mask & VR_AgArmor_Bit(owner)))
			t1 = owner < plateCount;
			if ((owner >= 0.0f) && t1 && (float)((int)mask & (int)qc::VR_AgArmor_Bit (owner)))
			{
				mask = (float)((int)mask | (int)qc::VR_AgArmor_Bit (i));
			}
			i = i + 1.0f;
		}
		mask = (float)((int)mask & (int)beast);
	}
	e.set (&qfields::vr_ar_type, type);
	e.set (&qfields::vr_ar_mask, type > 0.0f ? mask : 0.0f);
	e.set (&qfields::vr_ar_wear, 0.0f);
	e.set (&qfields::vr_ar_wear2, 0.0f);
	i = 0.0f;
	while (frame.turn () && (i < qk::VR_AR_SLOTS))
	{
		float on = (E (e)->vr_ar_type > 0.0f) && qc::VR_AgArmor_On (e, i);
		int t91 = game::at (G->vr_ar_hp, i);
		t1 = QF (t91);
		float ternary_77507 = on != 0.0f ? qc::VR_AgArmor_FullOf (e, i) : 0.0f;
		QSETF (e, QI (t1), 235596, ternary_77507);
		i = i + 1.0f;
	}
	if (type > 0.0f)
	{
		bi::precache_sound (qstr::items_armor1_wav);
		// (VR_AgArmor_Break's)
		bi::precache_sound (qstr::vr_armor_crack_wav);
	}
}

// vr_agarmor.qc:155
float VR_AgArmor_SetCmd (Ent e, float type, float pieces)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_SetCmd);
	if (!(float)((int)E (e)->flags & (int)qk::FL_MONSTER) && !E (e)->vr_corpse)
	{
		return 0.0f;
	}
	G->vr_ar_give_exact = (float)((int)pieces & (int)qk::VR_AR_EXACT) != 0.0f ? 1.0f : 0.0f;
	qc::VR_AgArmor_Give (e, qbi::max_ (0.0f, qbi::min_ (3.0f, type)), pieces - (float)((int)pieces & (int)qk::VR_AR_EXACT));
	G->vr_ar_give_exact = 0.0f;
	bi::dprint (bi::sprintf (qstr::agarmor_s_kind_g_wears_type,
	                         E (e)->classname.bits (),
	                         E (e)->vr_ag_kind,
	                         E (e)->vr_ar_type,
	                         E (e)->vr_ar_mask));
	return 1.0f;
}

// vr_agarmor.qc:178
float VR_AgArmor_Rand (float k, glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_Rand);
	float a = 0.618034005f;
	if (k == 1.0f)
	{
		a = 0.754877687f;
	}
	else if (k == 2.0f)
	{
		a = 0.569840312f;
	}
	else if (k >= 3.0f)
	{
		a = 0.414213568f + (k * 0.0731000006f);
	}
	float x = ((((G->vr_ar_seq * a) + (at.x * 0.0137f)) + (at.y * 0.00710000005f)) + (at.z * 0.00289999996f)) +
	          (k * 0.310000002f);
	// (the map's content seed, vr_fresh_map_seeds: another spread each new start; 0 as before)
	if (G->vr_map_content_seed > 0.0f)
	{
		float s = G->vr_map_content_seed - (30011.0f * qbi::floor (G->vr_map_content_seed / 30011.0f));
		float o = (s + 1.0f) * (0.381966025f + (k * 0.123400003f));
		x = x + (o - qbi::floor (o));
	}
	return x - qbi::floor (x);
}

// vr_agarmor.qc:196
float VR_AgArmor_SkillValue (float sk, float what)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_SkillValue);
	float h, ternary, ternary_77503, ternary_77504, ternary_77505, ternary_77506, ternary_77507, ternary_77508,
	    ternary_77509;
	if (sk <= 0.0f)
	{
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
	}
	else if (sk == 1.0f)
	{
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
	}
	else if (sk == 2.0f)
	{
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
	G->vr_ar_seq = G->vr_ar_seq + 1.0f;
	G->vr_ar_roll_type = 0.0f;
	G->vr_ar_roll_mask = 0.0f;
	sk = qbi::max_ (0.0f, qbi::min_ (3.0f, qbi::floor (sk)));
	chance = qc::VR_AgArmor_SkillValue (sk, 0.0f);
	// (Armored Foes: one the skill left bare armoured after all, at this chance)
	t0 = qbi::cvar_hget (G->cvarh_vr_run_armoredfoes) != 0.0f;
	if (QI (t0))
	{
		boost = qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_armoredfoes_chance)));
		t0 = 1.0f - qbi::min_ (1.0f, qbi::max_ (0.0f, chance));
		t1 = 1.0f - boost;
		chance = 1.0f - (t0 * t1);
	}
	t0 = chance <= 0.0f;
	if (!QI (t0))
	{
		t1 = qc::VR_AgArmor_Rand (0.0f, at) >= chance;
	}
	if (t0 || t1)
	{
		return;
	}
	best = qbi::max_ (1.0f, qbi::min_ (3.0f, qbi::floor (qc::VR_AgArmor_SkillValue (sk, 1.0f))));
	t0 = best - 1.0f;
	G->vr_ar_roll_type = 1.0f + qbi::min_ (t0, qbi::floor (qc::VR_AgArmor_Rand (1.0f, at) * best));
	// float n = max(1, min(VR_AR_PIECES, floor(VR_AgArmor_SkillValue(sk, 2))));
	F (OFS_RETURN) = qbi::floor (qc::VR_AgArmor_SkillValue (sk, 2.0f));
	n = qbi::max_ (1.0f, qbi::min_ (plateCount, F (OFS_RETURN)));
	if (n >= 2.0f)
	{
		ternary = 3.0f;
	}
	else
	{
		ternary = 1.0f;
	}
	G->vr_ar_roll_mask = ternary;
	left = n - 2.0f;
	k = 3.0f;
	for (;;)
	{
		frame.loop ();
		if (!(left > 0.0f))
			break;
		i = 2.0f + qbi::floor (qc::VR_AgArmor_Rand (k, at) * 8.0f);
		k = k + 1.0f;
		tries = 0.0f;
	s235841:
		frame.loop ();
		F (OFS_RETURN) = qc::VR_AgArmor_Bit (i);
		if ((float)((int)G->vr_ar_roll_mask & (int)F (OFS_RETURN)) != 0.0f)
		{
			// (the next one round: 2..9)
			t0 = 2.0f + (i - 1.0f);
			t1 = 8.0f * qbi::floor ((i - 1.0f) / 8.0f);
			i = t0 - t1;
			tries = tries + 1.0f;
			if (!(tries > 8.0f))
				goto s235841;
		}
		F (OFS_RETURN) = qc::VR_AgArmor_Bit (i);
		G->vr_ar_roll_mask = (float)((int)G->vr_ar_roll_mask | (int)F (OFS_RETURN));
		left = left - 1.0f;
	}
}

// vr_agarmor.qc:252
void VR_AgArmor_Spawn (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_Spawn);
	if (E (e)->vr_ag_kind <= 5.0f)
	{
		// (its plates ahead of its first break; the level's load did the armed kinds)
		qc::VR_AgArmor_PrecacheOf (E (e)->model);
	}
	// (VR_AM_GRUNT 0, VR_AM_ENFORCER 1, VR_AM_KNIGHT 2, VR_AM_DKNIGHT 3, VR_AM_DGUARD 4, VR_AM_DCROSSBOW 5: v
	if (((E (e)->vr_ag_kind > 5.0f) || G->deathmatch) || G->vr_ar_hold_roll)
	{
		// (P2: the enforcer too, by the same chances: no free set; the knights too (agent/dknight))
		return;
	}
	qc::VR_AgArmor_Roll (qbi::cvar_hget (G->cvarh_skill), E (e)->origin);
	if (G->vr_ar_roll_type > 0.0f)
	{
		qc::VR_AgArmor_Give (e, G->vr_ar_roll_type, G->vr_ar_roll_mask);
	}
}

// vr_agarmor.qc:278
void VR_AgArmor_Toolgun (Ent e, float armour, float pieces)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_Toolgun);
	float ternary, ternary_77506;
	if (armour >= 4.0f)
	{
		ternary = 1.0f + qbi::floor (qbi::random () * 2.99900007f);
	}
	else
	{
		ternary = qbi::max_ (0.0f, qbi::min_ (3.0f, qbi::floor (armour)));
	}
	float type = ternary;
	float mask = 3.0f;
	if (pieces == 1.0f)
	{
		mask = 1023.0f;
	}
	else if (pieces >= 2.0f)
	{
		// for(i = 2; i < VR_AR_PIECES; i++)
		float i = 2.0f;
		while (frame.turn () && (i < plateCount))
		{
			if (qbi::random () < 0.5f)
			{
				mask = (float)((int)mask | (int)qc::VR_AgArmor_Bit (i));
			}
			i = i + 1.0f;
		}
	}
	if (type > 0.0f)
	{
		// (a beast's pieces ahead of their first break: its roll, which precaches them, held)
		qc::VR_BeastArmour_Precache (e);
	}
	if (type > 0.0f)
	{
		ternary_77506 = mask;
	}
	else
	{
		ternary_77506 = 0.0f;
	}
	qc::VR_AgArmor_Give (e, type, ternary_77506);
	bi::dprint (bi::sprintf (qstr::agarmor_toolgun_s_kind_g_wears,
	                         E (e)->classname.bits (),
	                         E (e)->vr_ag_kind,
	                         E (e)->vr_ar_type,
	                         E (e)->vr_ar_mask));
}

// vr_agarmor.qc:307
Str VR_AgArmor_ModelOf (Str base, float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_ModelOf);
	if (QCPP_SEQ (base, qstr::progs_soldier_mdl))
	{
		if (i == 0.0f)
		{
			return qstr::progs_soldier_mdl_plate0;
		}
		if (i == 1.0f)
		{
			return qstr::progs_soldier_mdl_plate1;
		}
		if (i == 2.0f)
		{
			return qstr::progs_soldier_mdl_plate2;
		}
		if (i == 3.0f)
		{
			return qstr::progs_soldier_mdl_plate3;
		}
		if (i == 4.0f)
		{
			return qstr::progs_soldier_mdl_plate4;
		}
		if (i == 5.0f)
		{
			return qstr::progs_soldier_mdl_plate5;
		}
		if (i == 6.0f)
		{
			return qstr::progs_soldier_mdl_plate6;
		}
		if (i == 7.0f)
		{
			return qstr::progs_soldier_mdl_plate7;
		}
		if (i == 8.0f)
		{
			return qstr::progs_soldier_mdl_plate8;
		}
		return qstr::progs_soldier_mdl_plate9;
	}
	if (QCPP_SEQ (base, qstr::progs_vrenforcer_mdl))
	{
		if (i == 0.0f)
		{
			return qstr::progs_vrenforcer_mdl_plate0;
		}
		if (i == 1.0f)
		{
			return qstr::progs_vrenforcer_mdl_plate1;
		}
		if (i == 2.0f)
		{
			return qstr::progs_vrenforcer_mdl_plate2;
		}
		if (i == 3.0f)
		{
			return qstr::progs_vrenforcer_mdl_plate3;
		}
		if (i == 4.0f)
		{
			return qstr::progs_vrenforcer_mdl_plate4;
		}
		if (i == 5.0f)
		{
			return qstr::progs_vrenforcer_mdl_plate5;
		}
		if (i == 6.0f)
		{
			return qstr::progs_vrenforcer_mdl_plate6;
		}
		if (i == 7.0f)
		{
			return qstr::progs_vrenforcer_mdl_plate7;
		}
		if (i == 8.0f)
		{
			return qstr::progs_vrenforcer_mdl_plate8;
		}
		return qstr::progs_vrenforcer_mdl_plate9;
	}
	if (QCPP_SEQ (base, qstr::progs_vrdguard_mdl))
	{
		if (i == 0.0f)
		{
			return qstr::progs_vrdguard_mdl_plate0;
		}
		if (i == 1.0f)
		{
			return qstr::progs_vrdguard_mdl_plate1;
		}
		if (i == 2.0f)
		{
			return qstr::progs_vrdguard_mdl_plate2;
		}
		if (i == 3.0f)
		{
			return qstr::progs_vrdguard_mdl_plate3;
		}
		if (i == 4.0f)
		{
			return qstr::progs_vrdguard_mdl_plate4;
		}
		if (i == 5.0f)
		{
			return qstr::progs_vrdguard_mdl_plate5;
		}
		if (i == 6.0f)
		{
			return qstr::progs_vrdguard_mdl_plate6;
		}
		if (i == 7.0f)
		{
			return qstr::progs_vrdguard_mdl_plate7;
		}
		if (i == 8.0f)
		{
			return qstr::progs_vrdguard_mdl_plate8;
		}
		return qstr::progs_vrdguard_mdl_plate9;
	}
	if (QCPP_SEQ (base, qstr::progs_vrdcrossbow_mdl))
	{
		if (i == 0.0f)
		{
			return qstr::progs_vrdcrossbow_mdl_plate0;
		}
		if (i == 1.0f)
		{
			return qstr::progs_vrdcrossbow_mdl_plate1;
		}
		if (i == 2.0f)
		{
			return qstr::progs_vrdcrossbow_mdl_plate2;
		}
		if (i == 3.0f)
		{
			return qstr::progs_vrdcrossbow_mdl_plate3;
		}
		if (i == 4.0f)
		{
			return qstr::progs_vrdcrossbow_mdl_plate4;
		}
		if (i == 5.0f)
		{
			return qstr::progs_vrdcrossbow_mdl_plate5;
		}
		if (i == 6.0f)
		{
			return qstr::progs_vrdcrossbow_mdl_plate6;
		}
		if (i == 7.0f)
		{
			return qstr::progs_vrdcrossbow_mdl_plate7;
		}
		if (i == 8.0f)
		{
			return qstr::progs_vrdcrossbow_mdl_plate8;
		}
		return qstr::progs_vrdcrossbow_mdl_plate9;
	}
	if (QCPP_SEQ (base, qstr::progs_vrknight_mdl))
	{
		if (i == 0.0f)
		{
			return qstr::progs_vrknight_mdl_plate0;
		}
		if (i == 1.0f)
		{
			return qstr::progs_vrknight_mdl_plate1;
		}
		if (i == 2.0f)
		{
			return qstr::progs_vrknight_mdl_plate2;
		}
		if (i == 3.0f)
		{
			return qstr::progs_vrknight_mdl_plate3;
		}
		if (i == 4.0f)
		{
			return qstr::progs_vrknight_mdl_plate4;
		}
		if (i == 5.0f)
		{
			return qstr::progs_vrknight_mdl_plate5;
		}
		if (i == 6.0f)
		{
			return qstr::progs_vrknight_mdl_plate6;
		}
		if (i == 7.0f)
		{
			return qstr::progs_vrknight_mdl_plate7;
		}
		if (i == 8.0f)
		{
			return qstr::progs_vrknight_mdl_plate8;
		}
		return qstr::progs_vrknight_mdl_plate9;
	}
	if (QCPP_SEQ (base, qstr::progs_vrhknight_mdl))
	{
		if (i == 0.0f)
		{
			return qstr::progs_vrhknight_mdl_plate0;
		}
		if (i == 1.0f)
		{
			return qstr::progs_vrhknight_mdl_plate1;
		}
		if (i == 2.0f)
		{
			return qstr::progs_vrhknight_mdl_plate2;
		}
		if (i == 3.0f)
		{
			return qstr::progs_vrhknight_mdl_plate3;
		}
		if (i == 4.0f)
		{
			return qstr::progs_vrhknight_mdl_plate4;
		}
		if (i == 5.0f)
		{
			return qstr::progs_vrhknight_mdl_plate5;
		}
		if (i == 6.0f)
		{
			return qstr::progs_vrhknight_mdl_plate6;
		}
		if (i == 7.0f)
		{
			return qstr::progs_vrhknight_mdl_plate7;
		}
		if (i == 8.0f)
		{
			return qstr::progs_vrhknight_mdl_plate8;
		}
		return qstr::progs_vrhknight_mdl_plate9;
	}
	// (the player's plates' debris, whatever build is drawn: vr_playerplates.qc)
	if (QCPP_SEQ (base, qstr::progs_vrbody_mdl))
	{
		if (i == 0.0f)
		{
			return qstr::progs_vrbody_mdl_plate0;
		}
		if (i == 1.0f)
		{
			return qstr::progs_vrbody_mdl_plate1;
		}
		if (i == 2.0f)
		{
			return qstr::progs_vrbody_mdl_plate2;
		}
		if (i == 3.0f)
		{
			return qstr::progs_vrbody_mdl_plate3;
		}
		if (i == 4.0f)
		{
			return qstr::progs_vrbody_mdl_plate4;
		}
		if (i == 5.0f)
		{
			return qstr::progs_vrbody_mdl_plate5;
		}
		if (i == 6.0f)
		{
			return qstr::progs_vrbody_mdl_plate6;
		}
		if (i == 7.0f)
		{
			return qstr::progs_vrbody_mdl_plate7;
		}
		if (i == 8.0f)
		{
			return qstr::progs_vrbody_mdl_plate8;
		}
		return qstr::progs_vrbody_mdl_plate9;
	}
	if (QI (QCPP_SNE (base, qstr::progs_vrgrunt_mdl)))
	{
		return qstr::empty;
	}
	if (i == 0.0f)
	{
		return qstr::progs_vrgrunt_mdl_plate0;
	}
	if (i == 1.0f)
	{
		return qstr::progs_vrgrunt_mdl_plate1;
	}
	if (i == 2.0f)
	{
		return qstr::progs_vrgrunt_mdl_plate2;
	}
	if (i == 3.0f)
	{
		return qstr::progs_vrgrunt_mdl_plate3;
	}
	if (i == 4.0f)
	{
		return qstr::progs_vrgrunt_mdl_plate4;
	}
	if (i == 5.0f)
	{
		return qstr::progs_vrgrunt_mdl_plate5;
	}
	if (i == 6.0f)
	{
		return qstr::progs_vrgrunt_mdl_plate6;
	}
	if (i == 7.0f)
	{
		return qstr::progs_vrgrunt_mdl_plate7;
	}
	if (i == 8.0f)
	{
		return qstr::progs_vrgrunt_mdl_plate8;
	}
	return qstr::progs_vrgrunt_mdl_plate9;
}

// vr_agarmor.qc:413
Str VR_AgArmor_Model (Ent e, float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_Model);
	if (bi::ragdollbone (e, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_ARMOR_BEAST) > 0.0f)
	{
		// (a beast's piece: its own model, vr_beastarmour.cpp)
		return bi::limbmodel (e, qk::QVR_ARMOR_BEAST_MODEL - i);
	}
	return qc::VR_AgArmor_ModelOf (E (e)->model, i);
}

// vr_agarmor.qc:431
void VR_AgArmor_PrecacheOf (Str base)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_PrecacheOf);
	float t0 = (G->deathmatch != 0.0f) || QCPP_SEQ (qc::VR_AgArmor_ModelOf (base, 0.0f), qstr::empty);
	if (G->deathmatch || t0)
	{
		return;
	}
	// for(i = 0; i < VR_AR_PIECES; i++)
	float i = 0.0f;
	while (frame.turn () && (i < plateCount))
	{
		bi::precache_model (Str (QI (qc::VR_AgArmor_ModelOf (base, i).bits ())));
		G->vr_ar_precached = G->vr_ar_precached + 1.0f;
		i = i + 1.0f;
	}
	if (qbi::cvar_hget (G->cvarh_vr_agarmor_split) != 0.0f)
	{
		int t = bi::spawn ().ofs ();
		Ent (t).set (&qfields::model, base);
		// for(i = 0; i < VR_AR_PIECES * 2; i++)
		i = 0.0f;
		while (frame.turn () && (i < 20.0f))
		{
			int hm = bi::limbmodel (Ent (t), qk::QVR_ARMOR_HALF - i).id ();
			if (QI (QCPP_SNE (hm, qstr::empty)))
			{
				bi::precache_model (Str (hm));
				G->vr_ar_half_precached = G->vr_ar_half_precached + 1.0f;
			}
			i = i + 1.0f;
		}
		bi::remove (Ent (t));
	}
	bi::precache_sound (qstr::items_armor1_wav);
	// precache_sound(VR_AR_BREAK_SOUND);
	bi::precache_sound (Str (G->VR_AR_BREAK_SOUND_));
}

// vr_agarmor.qc:472
float VR_BeastArmour_Precache (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BeastArmour_Precache);
	float ternary;
	glm::vec3 v0;
	float slots = bi::ragdollbone (e, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_ARMOR_BEAST);
	if ((slots <= 0.0f) || G->deathmatch)
	{
		return 0.0f;
	}
	float i = 0.0f;
	while (frame.turn () && (i < qk::VR_AR_SLOTS))
	{
		if ((float)((int)slots & (int)qc::VR_AgArmor_Bit (i)))
		{
			v0.x = 3.0f;
			v0.y = i;
			v0.z = 0.0f;
			ternary = bi::ragdollbone (e, v0, qk::QVR_ARMOR_BEAST);
		}
		else
		{
			ternary = 0.0f;
		}
		float n = ternary;
		float j = 0.0f;
		while (frame.turn () && (j < n))
		{
			bi::precache_model (bi::limbmodel (e, qk::QVR_ARMOR_BEAST_MODEL - (i + (qk::VR_AR_STRIDE * j))));
			G->vr_ar_precached = G->vr_ar_precached + 1.0f;
			j = j + 1.0f;
		}
		i = i + 1.0f;
	}
	bi::precache_sound (qstr::items_armor1_wav);
	// precache_sound(VR_AR_BREAK_SOUND);
	bi::precache_sound (Str (G->VR_AR_BREAK_SOUND_));
	return 1.0f;
}

// vr_agarmor.qc:495
void VR_BeastArmour_Spawn (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BeastArmour_Spawn);
	if (((!qbi::cvar_hget (G->cvarh_vr_agarmor_beasts) || G->deathmatch) || G->vr_ar_hold_roll ||
	     (E (e)->vr_ar_type > 0.0f)) ||
	    !qc::VR_BeastArmour_Precache (e))
	{
		return;
	}
	qc::VR_AgArmor_Roll (qbi::cvar_hget (G->cvarh_skill), E (e)->origin);
	G->vr_ar_beast_rolls = G->vr_ar_beast_rolls + 1.0f;
	if (G->vr_ar_roll_type > 0.0f)
	{
		qc::VR_AgArmor_Give (e, G->vr_ar_roll_type, G->vr_ar_roll_mask);
		G->vr_ar_beast_armoured = G->vr_ar_beast_armoured + (E (e)->vr_ar_mask != 0.0f);
		bi::dprint (
		    bi::sprintf (qstr::agarmor_s_wears_type_g_pieces, E (e)->classname.bits (), E (e)->vr_ar_type, E (e)->vr_ar_mask));
	}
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
	if (self->carry_player != G->world)
	{
		self.set (&qfields::wait, 0.0f);
		self.set (&qfields::alpha, 1.0f);
		float t90 = qc::VR_AgArmor_DebrisTime ();
		self.set (&qfields::nextthink, G->time + t90);
		return;
	}
	if (!QI (self->wait))
	{
		self.set (&qfields::wait, G->time);
	}
	float a = 1.0f - (G->time - self->wait);
	if (a <= 0.0500000007f)
	{
		bi::remove (self);
		return;
	}
	self.set (&qfields::alpha, a);
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// vr_agarmor.qc:540
void VR_AgArmor_DebrisGrabbed (Ent h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_DebrisGrabbed);
	if (QI (QCPP_SNE (E (h)->classname, qstr::vr_ar_debris)))
	{
		return;
	}
	h.set (&qfields::wait, 0.0f);
	h.set (&qfields::alpha, 1.0f);
	h.set (&qfields::think, game::Fn (fnum::VR_AgArmor_DebrisFade));
	float t90 = qc::VR_AgArmor_DebrisTime ();
	h.set (&qfields::nextthink, G->time + t90);
	G->vr_ar_debris_grabs = G->vr_ar_debris_grabs + 1.0f;
}

// vr_agarmor.qc:555
Ent VR_AgArmor_DebrisOf (Str m, float type, float i, glm::vec3 at, glm::vec3 ang, glm::vec3 vel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_DebrisOf);
	if (QCPP_SEQ (m, qstr::empty) || qveq (at, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// (no rig, no shell)
		return G->world;
	}
	// (made as it loads: vr_agarmor.cpp derivedFile)
	bi::precache_model (m);
	int h = bi::spawn ().ofs ();
	Ent (h).set (&qfields::classname, qstr::vr_ar_debris);
	bi::setmodel (Ent (h), m);
	// (battered and scorched: make_agarmor.py's last three)
	Ent (h).set (&qfields::skin, qbi::max_ (0.0f, type - 1.0f) + 6.0f);
	bi::setorigin (Ent (h), at);
	Ent (h).set (&qfields::angles, ang);
	Ent (h).set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
	Ent (h).set (&qfields::takedamage, qk::DAMAGE_NO);
	// (never FL_FORCEGRABBABLE, never an item)
	Ent (h).set (&qfields::flags, 0.0f);
	Ent (h).set (&qfields::velocity, vel);
	glm::vec3 v0 = bi::modelbounds (Ent (h), 0.0f);
	bi::setsize (Ent (h), v0, bi::modelbounds (Ent (h), 1.0f));
	Ent (h).set (&qfields::solid, qk::SOLID_NOT_BUT_TOUCHABLE);
	Ent (h).set (&qfields::handtouch, game::Fn (fnum::SUB_Null));
	Ent (h).set (&qfields::touch, game::Fn (fnum::forcegrabbable_touch));
	Ent (h).set (&qfields::throwhit, qk::QVR_THROWHIT_HIT);
	qc::SetThrownWeaponDealDamage (Ent (h), 0.0f);
	qc::SetThrownWeaponDisappearOnHit (Ent (h), 0.0f);
	qc::VR_Carry_Setup (Ent (h));
	Ent (h).set (&qfields::vr_rigid, 1.0f);
	Ent (h).set (&qfields::vr_prop_mass, i == 0.0f ? 4.0f : 1.5f);
	float t0 = qc::crandom () * 4.0f;
	float t1 = qc::crandom () * 4.0f;
	float t2 = qc::crandom () * 4.0f;
	v0.x = t0;
	v0.y = t1;
	v0.z = t2;
	Ent (h).set (&qfields::vr_spin, v0);
	Ent (h).set (&qfields::think, game::Fn (fnum::VR_AgArmor_DebrisFade));
	float t90 = qc::VR_AgArmor_DebrisTime ();
	Ent (h).set (&qfields::nextthink, G->time + t90);
	G->vr_ar_debris_made = G->vr_ar_debris_made + 1.0f;
	return Ent (h);
}

// vr_agarmor.qc:594
Ent VR_AgArmor_DebrisAt (Ent e, float i, glm::vec3 at, glm::vec3 ang, glm::vec3 vel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_DebrisAt);
	int t90 = qc::VR_AgArmor_Model (e, i).id ();
	int h = qc::VR_AgArmor_DebrisOf (Str (t90), E (e)->vr_ar_type, i, at, ang, vel).ofs ();
	if (h != G->world.ofs () && bi::ragdollbone (e, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_ARMOR_BEAST) > 0.0f)
	{
		glm::vec3 worn = bi::limbpiece (e, i, 18.0f);
		if ((worn.x > 0.0f) && (worn.x != 1.0f))
		{
			Ent (h).set (&qfields::scale, worn.x);
			glm::vec3 v0 = bi::modelbounds (Ent (h), 0.0f) * worn.x;
			bi::setsize (Ent (h), v0, bi::modelbounds (Ent (h), 1.0f) * worn.x);
		}
	}
	return Ent (h);
}

// vr_agarmor.qc:619
float VR_AgArmor_DebrisBroken (Ent e, Str whole, float type, float i, glm::vec3 at, glm::vec3 ang, glm::vec3 vel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_DebrisBroken);
	// if(cvar_hget(cvarh_vr_agarmor_split) && i != VR_AR_HELMET && i < VR_AR_PIECES)
	if (qbi::cvar_hget (G->cvarh_vr_agarmor_split) && (i != qk::VR_AR_HELMET) && (i < plateCount))
	{
		int m0 = bi::limbmodel (e, qk::QVR_ARMOR_HALF - (2.0f * i)).id ();
		int m1 = bi::limbmodel (e, (qk::QVR_ARMOR_HALF - (2.0f * i)) - 1.0f).id ();
		glm::vec3 a0 = bi::limbpiece (e, i, 16.0f);
		glm::vec3 a1 = bi::limbpiece (e, i, 17.0f);
		if (QCPP_SNE (m0, qstr::empty) && QCPP_SNE (m1, qstr::empty) && qvne (a0, glm::vec3 (0.0f, 0.0f, 0.0f)) &&
		    qvne (a1, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			glm::vec3 apart = qbi::normalize (a1 - a0) *
			                  qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agarmor_split_impulse));
			int h0 = qc::VR_AgArmor_DebrisOf (Str (m0), type, i, a0, ang, vel - apart).ofs ();
			int h1 = qc::VR_AgArmor_DebrisOf (Str (m1), type, i, a1, ang, vel + apart).ofs ();
			float n = 0.0f;
			G->vr_ar_split_mass = 0.0f;
			if (h0 != G->world.ofs ())
			{
				G->vr_ar_split_whole = E (h0)->vr_prop_mass;
				Ent (h0).set (&qfields::vr_prop_mass, E (h0)->vr_prop_mass * 0.5f);
				G->vr_ar_split_mass = G->vr_ar_split_mass + E (h0)->vr_prop_mass;
				n = n + 1.0f;
			}
			if (h1 != G->world.ofs ())
			{
				G->vr_ar_split_whole = E (h1)->vr_prop_mass;
				Ent (h1).set (&qfields::vr_prop_mass, E (h1)->vr_prop_mass * 0.5f);
				G->vr_ar_split_mass = G->vr_ar_split_mass + E (h1)->vr_prop_mass;
				n = n + 1.0f;
			}
			G->vr_ar_split_made = G->vr_ar_split_made + 1.0f;
			bi::dprint (bi::sprintf (qstr::agarmor_piece_g_split_in_two, i, m0, m1, qbi::vlen (a1 - a0)));
			return n;
		}
	}
	int t91 = qc::VR_AgArmor_DebrisOf (whole, type, i, at, ang, vel).ofs ();
	return t91 != G->world.ofs ();
}

// vr_agarmor.qc:657
float VR_AgArmor_Debris (Ent e, float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_Debris);
	glm::vec3 v0;
	v0.x = 3.0f;
	v0.y = i;
	v0.z = 0.0f;
	float n = bi::ragdollbone (e, v0, qk::QVR_ARMOR_BEAST);
	if (n > 1.0f)
	{
		float made = 0.0f;
		float j = 0.0f;
		while (frame.turn () && (j < n))
		{
			float code = i + (qk::VR_AR_STRIDE * j);
			glm::vec3 pa = bi::limbpiece (e, code, 10.0f);
			glm::vec3 po = pa - ((E (e)->absmin + E (e)->absmax) * 0.5f);
			po.z = 0.0f;
			bi::limbpiece (e, code, 11.0f);
			// (its code: its own model and worn size)
			I (OFS_RETURN) = qc::VR_AgArmor_DebrisAt (e,
			                                          code,
			                                          pa,
			                                          QV (OFS_RETURN),
			                                          (E (e)->velocity +
			                                           (qbi::normalize (po) * (60.0f + (40.0f * qbi::random ())))) +
			                                              glm::vec3 (0.0f, 0.0f, 120.0f))
			                     .ofs ();
			made = made + (I (OFS_RETURN) != G->world.ofs ());
			j = j + 1.0f;
		}
		return made;
	}
	glm::vec3 at = bi::limbpiece (e, i, 10.0f);
	glm::vec3 out = at - ((E (e)->absmin + E (e)->absmax) * 0.5f);
	out.z = 0.0f;
	float t0 = qc::VR_AgArmor_Model (e, i).bits ();
	bi::limbpiece (e, i, 11.0f);
	return qc::VR_AgArmor_DebrisBroken (e,
	                                    Str (QI (t0)),
	                                    E (e)->vr_ar_type,
	                                    i,
	                                    at,
	                                    QV (OFS_RETURN),
	                                    (E (e)->velocity + (qbi::normalize (out) * (60.0f + (40.0f * qbi::random ())))) +
	                                        glm::vec3 (0.0f, 0.0f, 120.0f));
}

// vr_agarmor.qc:682
void VR_AgArmor_Break (Ent e, float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_Break);
	int t90 = game::at (G->vr_ar_hp, i);
	QSETF (e, t90, 236728, 0.0f);
	int t0 = QI (E (e)->vr_ar_mask);
	float t1 = E (e)->vr_ar_mask;
	t1 = (float)((int)t1 & (int)qc::VR_AgArmor_Bit (i));
	e.set (&qfields::vr_ar_mask, QF (t0) - t1);
	// precache_sound(VR_AR_BREAK_SOUND);
	bi::precache_sound (Str (G->VR_AR_BREAK_SOUND_));
	// sound(e, CHAN_AUTO, VR_AR_BREAK_SOUND, max(0, min(4, cvar_hget(cvarh_vr_agrunt_armor_crack_volume))),
	t0 = QI (qbi::max_ (0.0f, qbi::min_ (4.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_armor_crack_volume))));
	qc::sound (e,
	           0.0f,
	           Str (G->VR_AR_BREAK_SOUND_),
	           QF (t0),
	           qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_armor_crack_attn)));
	// vr_ar_break_sound_last = VR_AR_BREAK_SOUND;
	G->vr_ar_break_sound_last = game::Str (G->VR_AR_BREAK_SOUND_);
	qc::VR_AgArmor_Debris (e, i);
	bi::dprint (
	    bi::sprintf (qstr::agarmor_s_kind_g_piece_g, E (e)->classname.bits (), E (e)->vr_ag_kind, i, E (e)->vr_ar_mask));
}

// vr_agarmor.qc:697
void VR_AgArmor_Shed (Ent self, Ent e, float dm)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_Shed);
	float t1 = F (82832); // (read before written on a path: the VM's slot)
	float ternary;
	glm::vec3 v0;
	float n = 0.0f;
	float i = 0.0f;
	while (frame.turn ())
	{
		float t0 = i < qk::VR_AR_SLOTS;
		if (QI (t0))
		{
			t1 = E (e)->vr_ar_type > 0.0f;
		}
		if (!(t0 && t1))
			break;
		if (qc::VR_AgArmor_On (e, i) != 0.0f)
		{
			v0.x = 3.0f;
			v0.y = i;
			v0.z = 0.0f;
			ternary = qbi::max_ (1.0f, bi::ragdollbone (e, v0, qk::QVR_ARMOR_BEAST));
		}
		else
		{
			ternary = 0.0f;
		}
		float m = ternary;
		// (a beast's part of several pieces: each one)
		float j = 0.0f;
		while (frame.turn () && (j < m))
		{
			float code = i + (qk::VR_AR_STRIDE * j);
			glm::vec3 at = bi::limbpiece (e, code, 10.0f);
			glm::vec3 out = qbi::normalize (at - ((E (e)->absmin + E (e)->absmax) * 0.5f));
			v0 = qc::VR_Gore_Fling (qc::VelocityForDamage (self, dm)) * 0.600000024f;
			glm::vec3 vel = (v0 + (out * (80.0f + (60.0f * qbi::random ())))) + glm::vec3 (0.0f, 0.0f, 80.0f);
			bi::limbpiece (e, code, 11.0f);
			I (OFS_RETURN) = qc::VR_AgArmor_DebrisAt (e, code, at, QV (OFS_RETURN), vel).ofs ();
			n = n + (I (OFS_RETURN) != G->world.ofs ());
			j = j + 1.0f;
		}
		i = i + 1.0f;
	}
	if (E (e)->vr_ar_type > 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::agarmor_s_gibbed_g_plates_shed, E (e)->classname.bits (), n, E (e)->vr_ar_mask));
	}
	e.set (&qfields::vr_ar_mask, 0.0f);
	e.set (&qfields::vr_ar_type, 0.0f);
	e.set (&qfields::vr_ar_wear, 0.0f);
	e.set (&qfields::vr_ar_wear2, 0.0f);
}

// vr_agarmor.qc:733
void VR_AgArmor_CutPrepare (Ent e, float takes)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_CutPrepare);
	G->vr_ar_cut_ent = e;
	G->vr_ar_cut_mask = 0.0f;
	if ((E (e)->vr_ar_type <= 0.0f) || !E (e)->vr_ar_mask || (!takes))
	{
		return;
	}
	float i = 0.0f;
	while (frame.turn () && (i < qk::VR_AR_SLOTS))
	{
		float t0 = qc::VR_AgArmor_On (e, i);
		float t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = (float)((int)bi::ragdollbone (e, glm::vec3 (1.0f, 0.0f, 0.0f) * i, qk::QVR_ARMOR_PIECE_BONES) & (int)takes);
		}
		if (t0 && t1)
		{
			float t90 = qc::VR_AgArmor_Bit (i);
			G->vr_ar_cut_mask = (float)((int)G->vr_ar_cut_mask | (int)t90);
			t0 = i * 3.0f;
			game::ref (G->vr_ar_cut_at, t0 / 3.0f) = bi::limbpiece (e, i, 10.0f);
			t0 = i * 3.0f;
			game::ref (G->vr_ar_cut_ang, t0 / 3.0f) = bi::limbpiece (e, i, 11.0f);
		}
		i = i + 1.0f;
	}
}

// vr_agarmor.qc:754
void VR_AgArmor_CutDone (Ent p0, float p1, glm::vec3 p2)
{
	qcvm_t* const vm = qcvm;
	float* const qg = vm->globals;
	QG_VIEW* const G = (QG_VIEW*)qg;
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
	F (l_locked_4967) = I (g::vr_ar_cut_ent) != I (l_e);
	F (l_locked_4968) = !F (g::vr_ar_cut_mask);
	F (l_locked_4967) = F (l_locked_4967) || F (l_locked_4968);
	F (l_locked_4968) = !F (l_done);
	F (l_locked_4967) = F (l_locked_4967) || F (l_locked_4968);
	if (I (l_locked_4967))
	{
		I (g::vr_ar_cut_ent) = I (g::world);
		QCPP_RETURN (0, 236924);
		return;
	}
	I (g::vr_ar_cut_ent) = I (g::world);
	QCPP_VSTORE (g::parm0, l_vel);
	QCPP_BUILTIN (236927, 1, 11); // vlen
	F (l_locked_4967) = F (l_return) > 400.0f;
	if (I (l_locked_4967))
	{
		QCPP_VSTORE (g::parm0, l_vel);
		QCPP_BUILTIN (236931, 1, 8); // normalize
		QCPP_MULVF (l_vel, l_return, 11069);
	}
	F (l_n) = 0.0f;
	// for(i = 0; i < VR_AR_SLOTS; i++)
	F (l_i) = 0.0f;
	for (;;)
	{
		F (l_locked_4967) = F (l_i) < F (g::VR_AR_SLOTS_);
		if (!I (l_locked_4967))
			break;
		I (g::parm0) = I (l_i);
		QCPP_CALL (236938, 1, game::entry<qc::VR_AgArmor_Bit>);
		F (l_locked_4967) = (float)((int)F (g::vr_ar_cut_mask) & (int)F (l_return));
		F (l_locked_4967) = F (l_locked_4967) != 0.0f;
		if (I (l_locked_4967))
		{
			I (g::parm0) = I (l_i);
			I (OFS_RETURN) = game::at (G->vr_ar_hp, F (OFS_PARM0));
			I (l_locked_4967) = QCPP_ADDRESS (I (l_e), I (l_return), 236944);
			QCPP_STOREP (I (l_locked_4967), I (616));
			I (l_locked_4967) = QCPP_LOAD (I (l_e), fld::vr_ar_mask);
			I (l_locked_4968) = QCPP_LOAD (I (l_e), fld::vr_ar_mask);
			I (g::parm0) = I (l_i);
			QCPP_CALL (236949, 1, game::entry<qc::VR_AgArmor_Bit>);
			F (l_locked_4968) = (float)((int)F (l_locked_4968) & (int)F (l_return));
			F (l_locked_4967) = F (l_locked_4967) - F (l_locked_4968);
			I (l_locked_4968) = QCPP_ADDRESS (I (l_e), fld::vr_ar_mask, 236952);
			QCPP_STOREP (I (l_locked_4968), I (l_locked_4967));
			I (g::parm0) = I (l_e);
			I (g::parm1) = I (l_i);
			QCPP_CALL (236956, 2, game::entry<qc::VR_AgArmor_Wear>);
			QCPP_MULVF (l_locked_4972, l_vel, 6484);
			QCPP_CALL (236958, 0, game::entry<qc::crandom>);
			F (l_locked_4967) = F (l_return) * 60.0f;
			QCPP_CALL (236960, 0, game::entry<qc::crandom>);
			F (l_locked_4968) = F (l_return) * 60.0f;
			QCPP_BUILTIN (236962, 0, 7); // random
			F (82834) = F (l_return) * 60.0f;
			F (82834) = 60.0f + F (82834);
			I (82839) = I (l_locked_4967);
			I (82840) = I (l_locked_4968);
			I (82841) = I (82834);
			QCPP_VADD (l_v, l_locked_4972, 82839);
			F (l_locked_4967) = F (l_i) * 3.0f;
			F (g::parm0) = F (l_locked_4967) / 3.0f;
			QSETV (OFS_RETURN, game::at (G->vr_ar_cut_at, F (OFS_PARM0)));
			F (l_locked_4967) = F (l_i) * 3.0f;
			F (g::parm0) = F (l_locked_4967) / 3.0f;
			I (l_locked_4967) = I (g::return_);
			QSETV (OFS_RETURN, game::at (G->vr_ar_cut_ang, F (OFS_PARM0)));
			I (g::parm0) = I (l_e);
			I (g::parm1) = I (l_i);
			QCPP_VSTORE (g::parm2, l_locked_4967);
			QCPP_VSTORE (g::parm3, l_return);
			QCPP_VSTORE (g::parm4, l_v);
			QCPP_CALL (236981, 5, game::entry<qc::VR_AgArmor_DebrisAt>);
			F (l_locked_4967) = I (l_return) != I (g::world);
			F (l_n) = F (l_n) + F (l_locked_4967);
		}
		F (l_i) = F (l_i) + 1.0f;
	}
	I (g::parm1) = QCPP_LOAD (I (l_e), fld::classname);
	I (g::parm4) = QCPP_LOAD (I (l_e), fld::vr_ar_mask);
	I (g::parm0) = PR_SetEngineString ("agarmor: %s's cut dislodged %g plates (pieces %g -> left %g)\n");
	I (g::parm2) = I (l_n);
	I (g::parm3) = I (g::vr_ar_cut_mask);
	QCPP_BUILTIN (236991, 5, 65); // sprintf
	I (g::parm0) = I (l_return);
	QCPP_BUILTIN (236993, 1, 22); // dprint
	F (g::vr_ar_cut_mask) = 0.0f;
	QCPP_RETURN (0, 236995);
	return;
}

// vr_agarmor.qc:789
float VR_AgArmor_Holds (Ent e, float joint)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_Holds);
	float t0 = (G->vr_ar_plate_hit_ent == e) && (G->vr_ar_plate_hit_time == G->time) && (E (e)->vr_ar_type > 0.0f);
	if (QI (t0))
	{
		F (OFS_RETURN) = qbi::cvar_hget (joint == 0.0f ? G->cvarh_vr_agarmor_helmet_head : G->cvarh_vr_agarmor_block_cuts);
	}
	if (t0 && F (OFS_RETURN))
	{
		return 1.0f;
	}
	if ((E (e)->vr_ar_type <= 0.0f) || !E (e)->vr_ar_mask)
	{
		return 0.0f;
	}
	if (joint == 0.0f)
	{
		t0 = qbi::cvar_hget (G->cvarh_vr_agarmor_helmet_head);
		if (t0 != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_AgArmor_On (e, qk::VR_AR_HELMET);
		}
		return t0 && F (OFS_RETURN);
	}
	if (!QI (qbi::cvar_hget (G->cvarh_vr_agarmor_block_cuts)))
	{
		return 0.0f;
	}
	float takes = bi::ragdolllimbs (e, 4.0f, joint);
	float i = 2.0f;
	while (frame.turn () && (i < qk::VR_AR_SLOTS))
	{
		t0 = qc::VR_AgArmor_On (e, i);
		float t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = (float)((int)bi::ragdollbone (e, glm::vec3 (1.0f, 0.0f, 0.0f) * i, qk::QVR_ARMOR_PIECE_BONES) & (int)takes);
		}
		if (t0 && t1)
		{
			return 1.0f;
		}
		i = i + 1.0f;
	}
	return 0.0f;
}

// vr_agarmor.qc:838
void VR_AgArmor_Flight (Ent targ, glm::vec3 from, glm::vec3)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_Flight);
	G->vr_ar_fly_ent = targ;
	G->vr_ar_fly_time = G->time;
	G->vr_ar_fly_from = from;
}

// vr_agarmor.qc:848
void VR_AgArmor_Shot (Ent targ, glm::vec3 at, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_Shot);
	G->vr_ar_shot_ent = G->world;
	if (E (targ)->vr_ar_type <= 0.0f || !E (targ)->vr_ar_mask || qveq (dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		return;
	}
	G->vr_ar_shot_ent = targ;
	G->vr_ar_shot_time = G->time;
	G->vr_ar_shot_at = at;
	glm::vec3 from = at;
	glm::vec3 way = qbi::normalize (dir);
	float along = qdot (at - G->vr_ar_fly_from, way);
	if ((G->vr_ar_fly_ent == targ) && (G->vr_ar_fly_time == G->time) && (along >= 0.0f) &&
	    (along <= qk::VR_AR_SHOT_BACK) && (qbi::vlen (at - (G->vr_ar_fly_from + (way * along))) <= qk::VR_AR_SHOT_NEAR))
	{
		from = G->vr_ar_fly_from + (way * qk::VR_AR_SHOT_BACK);
	}
	G->vr_ar_shot_piece = bi::ragdollbone (targ, from, qk::QVR_ARMOR_SHOT, dir);
	G->vr_ar_shots = G->vr_ar_shots + 1.0f;
}

// vr_agarmor.qc:875
float VR_AgArmor_PushScale (Ent targ, glm::vec3 at, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_PushScale);
	if (E (targ)->vr_ar_type <= 0.0f || !E (targ)->vr_ar_mask || qveq (dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		return 1.0f;
	}
	float p = bi::ragdollbone (targ, at, qk::QVR_ARMOR_SHOT, qbi::normalize (dir));
	float t1 = p >= qk::VR_AR_SLOTS;
	if (((p < 0.0f) || t1) || !qc::VR_AgArmor_On (targ, p))
	{
		return 1.0f;
	}
	return qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agarmor_impulse));
}

// vr_agarmor.qc:890
float VR_AgArmor_PieceAt (Ent targ, glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_PieceAt);
	bool t1 = G->vr_ar_shot_time == G->time;
	if (((G->vr_ar_shot_ent == targ) && t1) && qbi::vlen (at - G->vr_ar_shot_at) <= qk::VR_AR_SHOT_NEAR)
	{
		return G->vr_ar_shot_piece;
	}
	return bi::ragdollbone (targ, at, qk::QVR_ARMOR_PIECE_AT);
}

// vr_agarmor.qc:901
float VR_AgArmor_Through (Ent targ, float p, float damage, float rule)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_Through);
	if (rule != 0.0f)
	{
		return 0.0f;
	}
	float save = qbi::min_ (qbi::ceil (qc::VR_AgArmor_Frac (E (targ)->vr_ar_type) * damage), damage);
	return damage - qbi::min_ (save, QCPP_LOADF (targ, game::at (G->vr_ar_hp, p)));
}

// vr_agarmor.qc:920
float VR_AgArmor_HitFx (Ent targ, glm::vec3 org, glm::vec3 vel, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_HitFx);
	if (E (targ)->vr_ar_type <= 0.0f || !E (targ)->vr_ar_mask || (damage <= 0.0f))
	{
		return 1.0f;
	}
	float p = qc::VR_AgArmor_PieceAt (targ, org);
	float t1 = p >= qk::VR_AR_SLOTS;
	if (((p < 0.0f) || t1) || !qc::VR_AgArmor_On (targ, p))
	{
		return 1.0f;
	}
	float through = qbi::max_ (0.0f, qc::VR_AgArmor_Through (targ, p, damage, qbi::cvar_hget (G->cvarh_vr_agarmor_rule))) /
	                damage;
	// (the blood's way: off the surface)
	glm::vec3 out = qveq (vel, glm::vec3 (0.0f, 0.0f, 0.0f)) ? glm::vec3 (0.0f, 0.0f, 1.0f) : qbi::normalize (vel);
	glm::vec3 v0 = (out + glm::vec3 (0.0f, 0.0f, 0.300000012f)) * 60.0f;
	bi::particle2 (org, v0, qk::QVR_PARTICLE_PRESET_SPARKS, qbi::max_ (6.0f, qbi::min_ (16.0f, 4.0f + damage)));
	G->vr_ar_fx_sparks = G->vr_ar_fx_sparks + 1.0f;
	G->vr_ar_fx_bled = G->vr_ar_fx_bled + (through > 0.0f);
	G->vr_ar_fx_ent = targ;
	G->vr_ar_fx_time = G->time;
	return through;
}

// vr_agarmor.qc:949
void VR_AgArmor_PelletsClear ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_PelletsClear);
	G->vr_ar_pel_ent = G->world;
	G->vr_ar_pel_sum = 0.0f;
	float i = 0.0f;
	while (frame.turn () && (i < qk::VR_AR_SLOTS))
	{
		game::ref (G->vr_ar_pel, i) = 0.0f;
		i = i + 1.0f;
	}
}

// vr_agarmor.qc:960
void VR_AgArmor_PelletAdd (Ent hit, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_PelletAdd);
	if ((E (hit)->vr_ar_type <= 0.0f) || !E (hit)->vr_ar_mask || !qc::VR_Hit_On (hit))
	{
		return;
	}
	G->vr_ar_pel_ent = hit;
	G->vr_ar_pel_sum = G->vr_ar_pel_sum + damage;
	float p = qc::VR_AgArmor_PieceAt (hit, G->hit_at);
	if ((p >= 0.0f) && (p < qk::VR_AR_SLOTS))
	{
		float t0 = game::at (G->vr_ar_pel, p) + damage;
		game::ref (G->vr_ar_pel, p) = t0;
	}
}

// vr_agarmor.qc:985
void VR_AgArmor_Guard (Ent targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_Guard);
	if (E (targ)->vr_ar_type <= 0.0f || !E (targ)->vr_ar_mask || (G->vr_decap_ent != targ) || (G->vr_decap_time != G->time))
	{
		return;
	}
	if (G->vr_decap_limb < 0.0f)
	{
		float t0 = qbi::cvar_hget (G->cvarh_vr_agarmor_helmet_head);
		if (t0 != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_AgArmor_On (targ, qk::VR_AR_HELMET);
		}
		if (t0 && F (OFS_RETURN))
		{
			G->vr_decap_ent = G->world;
			bi::dprint (qstr::agarmor_the_helmet_stops_the_head);
		}
		return;
	}
	if (!QI (qbi::cvar_hget (G->cvarh_vr_agarmor_block_cuts)))
	{
		return;
	}
	float p = qc::VR_AgArmor_PieceAt (targ, G->vr_decap_at);
	if (((p >= 2.0f) && (p < qk::VR_AR_SLOTS)) && qc::VR_AgArmor_On (targ, p))
	{
		G->vr_decap_ent = G->world;
		bi::dprint (bi::sprintf (qstr::agarmor_piece_g_stops_the_cut, p));
	}
}

// vr_agarmor.qc:1012
float VR_AgArmor_Damage (Ent targ, Ent inflictor, Ent attacker, float damage, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_Damage);
	float p;
	glm::vec3 at = (E (targ)->absmin + E (targ)->absmax) * 0.5f;
	G->vr_ar_last_save = 0.0f;
	G->vr_ar_last_piece = -1.0f;
	G->vr_ar_plate_hit_ent = G->world;
	if ((E (targ)->vr_ar_type <= 0.0f) || (damage <= 0.0f))
	{
		return damage;
	}
	float t0 = (inflictor != G->world) && (inflictor != attacker) && (inflictor == G->vr_ar_block_inf) &&
	           (targ == G->vr_ar_block_ent) && (G->time == G->vr_ar_block_time);
	if (QI (t0))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agarmor_rule);
	}
	if (t0 && F (OFS_RETURN))
	{
		G->vr_ar_last_save = damage;
		return 0.0f;
	}
	if (!QI (E (targ)->vr_ar_mask))
	{
		return damage;
	}
	qc::VR_AgArmor_Guard (targ);
	float i = 0.0f;
	while (frame.turn () && (i < qk::VR_AR_SLOTS))
	{
		game::ref (G->vr_ar_share, i) = 0.0f;
		i = i + 1.0f;
	}
	t0 = (qc::VR_Hit_Pellets () > 0.0f) && (G->vr_ar_pel_ent == targ);
	float t1 = G->vr_ar_pel_sum > 0.0f;
	if (t0 && t1)
	{
		i = 0.0f;
		while (frame.turn () && (i < qk::VR_AR_SLOTS))
		{
			F (OFS_RETURN) = game::at (G->vr_ar_pel, i);
			game::ref (G->vr_ar_share, i) = F (OFS_RETURN) / G->vr_ar_pel_sum;
			i = i + 1.0f;
		}
		at = G->hit_at;
	}
	else
	{
		if (qc::VR_Hit_On (targ) != 0.0f)
		{
			p = qc::VR_AgArmor_PieceAt (targ, G->hit_at);
			G->vr_ar_last_piece = p;
			at = G->hit_at;
			if ((p >= 0.0f) && (p < qk::VR_AR_SLOTS))
			{
				game::ref (G->vr_ar_share, p) = 1.0f;
			}
			float head = qbi::cvar_hget (G->cvarh_vr_headshot_mult);
			// if(p == VR_AR_HELMET && VR_Hit_Zone(targ) == VR_REGION_HEAD && VR_AgArmor_On(targ, p) && cvar_hget(cvarh_vr_agarmor_helmet_head) &&
			t0 = ((p == 1.0f && qc::VR_Hit_Zone (targ) == 1.0f) && qc::VR_AgArmor_On (targ, p)) &&
			     qbi::cvar_hget (G->cvarh_vr_agarmor_helmet_head);
			if (QI (t0))
			{
				F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_positional_damage);
			}
			t1 = head > 1.0f;
			if ((t0 && F (OFS_RETURN)) && t1)
			{
				damage = (damage * (1.0f + ((head - 1.0f) * 0.5f))) / head;
			}
		}
		else if ((G->vr_limb_wear_ent == targ) && (G->vr_limb_wear_time == G->time))
		{
			p = qc::VR_AgArmor_PieceAt (targ, G->vr_limb_wear_at);
			G->vr_ar_last_piece = p;
			at = G->vr_limb_wear_at;
			t1 = p < qk::VR_AR_SLOTS;
			if ((p >= 0.0f) && t1)
			{
				game::ref (G->vr_ar_share, p) = 1.0f;
			}
		}
		else
		{
			glm::vec3 from = E (attacker)->origin;
			t1 = inflictor != targ;
			if ((inflictor != G->world) && t1)
			{
				from = (E (inflictor)->absmin + E (inflictor)->absmax) * 0.5f;
			}
			glm::vec3 d = from - at;
			float facing = 0.0f;
			i = 0.0f;
			while (frame.turn () && (i < qk::VR_AR_SLOTS))
			{
				glm::vec3 pos = bi::limbpiece (targ, i, 10.0f);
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
					t0 = i < plateCount;
					if (!QI (t0))
					{
						F (OFS_RETURN) = qc::VR_AgArmor_On (targ, i);
					}
					float sh = t0 || F (OFS_RETURN) ? qc::VR_AgArmor_ShareOf (targ, i) : 0.0f;
					facing = facing + sh;
					game::ref (G->vr_ar_share, i) = sh;
				}
				i = i + 1.0f;
			}
			i = 0.0f;
			while (frame.turn () && (i < qk::VR_AR_SLOTS))
			{
				F (OFS_RETURN) = game::at (G->vr_ar_share, i);
				t0 = F (OFS_RETURN);
				t0 = t0 / qbi::max_ (1.0f, facing);
				game::ref (G->vr_ar_share, i) = t0;
				i = i + 1.0f;
			}
		}
	}
	t0 = G->vr_ar_last_piece >= 0.0f;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_AgArmor_On (targ, G->vr_ar_last_piece);
	}
	if (t0 && F (OFS_RETURN))
	{
		// (a corpse's piece this hit wears pops nothing: VR_AgArmor_Holds)
		G->vr_ar_plate_hit_ent = targ;
		G->vr_ar_plate_hit_time = G->time;
	}
	float frac = qc::VR_AgArmor_Frac (E (targ)->vr_ar_type);
	float rule = qbi::cvar_hget (G->cvarh_vr_agarmor_rule);
	float saved = 0.0f;
	// (1; the Survival Arena's Can Opener: a plate pays twice what it saves)
	float cost = qc::VR_ARK_PlateCost (attacker);
	i = 0.0f;
	while (frame.turn () && (i < qk::VR_AR_SLOTS))
	{
		t0 = (F (OFS_RETURN) = game::at (G->vr_ar_share, i)) > 0.0f;
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_AgArmor_On (targ, i);
		}
		if (t0 && F (OFS_RETURN))
		{
			float part = damage * game::at (G->vr_ar_share, i);
			float save = rule != 0.0f ? part : qbi::ceil (frac * part);
			save = qbi::min_ (save, part);
			t0 = !rule;
			if (QI (t0))
			{
				t1 = save * cost;
				float t2 = QCPP_LOADF (targ, game::at (G->vr_ar_hp, i));
				t1 = t1 > t2;
			}
			if (t0 && t1)
			{
				t0 = QCPP_LOADF (targ, game::at (G->vr_ar_hp, i));
				save = t0 / cost;
			}
			int t90 = game::at (G->vr_ar_hp, i);
			t0 = QF (t90);
			t1 = QCPP_LOADF (targ, game::at (G->vr_ar_hp, i));
			F (OFS_RETURN) = qbi::max_ (0.0f, t1 - (save * cost));
			t1 = QF (QCPP_ADDRESS (targ, QI (t0), 237604));
			QCPP_STOREP (QI (t1), I (OFS_RETURN));
			saved = saved + save;
			t0 = QCPP_LOADF (targ, game::at (G->vr_ar_hp, i));
			if (t0 <= 0.0f)
			{
				qc::VR_AgArmor_Break (targ, i);
			}
			qc::VR_AgArmor_Wear (targ, i);
		}
		i = i + 1.0f;
	}
	if (saved > 0.0f)
	{
		if ((G->vr_ar_fx_ent != targ) || (G->vr_ar_fx_time != G->time))
		{
			bi::particle2 (at,
			               glm::vec3 (0.0f, 0.0f, 40.0f),
			               qk::QVR_PARTICLE_PRESET_SPARKS,
			               qbi::max_ (6.0f, qbi::min_ (16.0f, 4.0f + saved)));
			G->vr_ar_fx_sparks = G->vr_ar_fx_sparks + 1.0f;
			G->vr_ar_fx_bled = G->vr_ar_fx_bled + (saved < damage);
		}
		float r = qbi::random ();
		if (r < 0.330000013f)
		{
			qc::sound (targ, qk::CHAN_AUTO, qstr::weapons_ric1_wav, 0.800000012f, qk::ATTN_NORM);
		}
		else if (r < 0.660000026f)
		{
			qc::sound (targ, qk::CHAN_AUTO, qstr::weapons_ric2_wav, 0.800000012f, qk::ATTN_NORM);
		}
		else
		{
			qc::sound (targ, qk::CHAN_AUTO, qstr::weapons_ric3_wav, 0.800000012f, qk::ATTN_NORM);
		}
	}
	G->vr_ar_last_save = saved;
	if ((saved > 0.0f) && (G->vr_ar_last_piece >= 0.0f))
	{
		// (its blast this frame: above)
		G->vr_ar_block_inf = inflictor;
		G->vr_ar_block_ent = targ;
		G->vr_ar_block_time = G->time;
	}
	return damage - saved;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
