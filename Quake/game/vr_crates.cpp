// vr_crates.cpp -- the game code of QuakeC's vr_crates.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "console.h"
#include "vr_dynamite.h"
#include "vr/vr_crates.hpp"
#include "vr/vr_server_ctx.hpp"
#include "vr/vr_shared_world.hpp"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/items.h"
#include "decls/vr_agarmor.h"
#include "decls/vr_ad.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_crates.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
// sysaudit2: the things that made an impact sound this frame (VR_ImpactSound_Due): one sound a frame for each thing
// hit, not one in the whole world (a second player's hit in the same frame was silent). Server-only, a frame's.
struct ImpactSoundFrame
{
	float time = -1.0f;
	int count = 0;
	int ents[8] = {};
};
qvr::seat::SharedWorld<ImpactSoundFrame, qvr::seat::Replication::Authoritative> impactSounds {"impact sounds"};
namespace fld
{
constexpr int classname = 28;
constexpr int angles_z = 21;
constexpr int origin_z = 12;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Crates_Precache = 1562;
constexpr int VR_Crate_Is = 1563;
constexpr int VR_CratePiece_Is = 1564;
constexpr int VR_Prop_Metal = 1565;
constexpr int VR_Crate_Wooden = 1566;
constexpr int VR_Hit_Metal = 1567;
constexpr int VR_Hit_Armoured = 1568;
constexpr int VR_MaterialOf = 1569;
constexpr int VR_Material_Fleshy = 1570;
constexpr int VR_ImpactFx = 1571;
constexpr int VR_Melee_HitSoundOn = 1572;
constexpr int VR_Blunt_HitLayer = 1573;
constexpr int VR_HitBlood = 1574;
constexpr int VR_HitNonFlesh = 1575;
constexpr int VR_HitBloodSplash = 1576;
constexpr int VR_Crate_HidesFrom = 1577;
constexpr int VR_SolidProp_Impact = 1578;
constexpr int VR_Crate_SlamFrame = 1579;
constexpr int VR_Crate_SlamReleased = 1580;
constexpr int VR_Crate_Impact = 1581;
constexpr int VR_Crate_Volume = 1582;
constexpr int VR_Crate_Pain = 1583;
constexpr int VR_Crate_ShieldShot = 1584;
constexpr int VR_Crate_MonsterShot = 1585;
constexpr int VR_Crate_ShotAim = 1586;
constexpr int VR_CratePiece_Gone = 1587;
constexpr int VR_CratePiece_Burst = 1588;
constexpr int VR_CratePiece_BurnAway = 1589;
constexpr int VR_CratePiece_Damage = 1590;
constexpr int VR_CratePiece_Die = 1591;
constexpr int VR_CratePiece_Struck = 1592;
constexpr int VR_CratePiece_Impact = 1593;
constexpr int VR_CratePiece_Think = 1594;
constexpr int VR_CratePiece_Touch = 1595;
constexpr int VR_CratePiece_Setup = 1596;
constexpr int VR_CratePiece_MakeRoom = 1597;
constexpr int VR_Crate_Pieces = 1598;
constexpr int VR_Crate_Item = 1599;
constexpr int VR_Crate_Contents = 1600;
constexpr int VR_Crate_Break = 1601;
constexpr int VR_Crate_FullHealth = 1602;
constexpr int VR_Crate_Setup = 1603;
constexpr int vr_crate = 1604;
constexpr int vr_barrel = 1605;
constexpr int VR_Crates_Frame = 1606;
constexpr int SUB_Null = 879;
constexpr int SUB_Remove = 881;
constexpr int MG_func_explode_die = 1777;
constexpr int barrel_explode = 2417;
constexpr int forcegrabbable_touch = 3016;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm blunt_hit_layer_s_s_s {55130}; // "blunt hit layer: %s%s%s on %s\n"
constexpr game::StrImm crate_a_piece_burns_away_at {55145}; // "crate: a piece burns away at %v\n"
constexpr game::StrImm crate_a_piece_bursts_at_v {55144}; // "crate: a piece bursts at %v\n"
constexpr game::StrImm crate_at_v_hit_by_s {55141}; // "crate at %v: hit by %s for %.1f, %.1f left\n"
constexpr game::StrImm crate_break_sound_volume_2f_nl {55167}; // "crate: break sound volume %.2f\n"
constexpr game::StrImm crate_breaks_at_v_by_s {55166}; // "crate: breaks at %v (by %s)\n"
constexpr game::StrImm crate_holds_s_its_contents_s {55160}; // "crate: holds %s (its contents)%s\n"
constexpr game::StrImm crate_holds_s_nl {55157}; // "crate: holds %s\n"
constexpr game::StrImm crate_knock_s_volume_2f_nl {55142}; // "crate: knock %s volume %.2f\n"
constexpr game::StrImm crate_s_at_v_box_v {55159}; // "crate: %s at %v, box %v .. %v, scale %v, velocity %v\n"
constexpr game::StrImm crates_s_can_t_see_s {55133}; // "crates: %s can't see %s: %s %v in the way\n"
constexpr game::StrImm crates_s_sees_s_nothing_in {55132}; // "crates: %s sees %s (nothing in the way)\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm explo_box {55113}; // "explo_box"
constexpr game::StrImm fisthit_wav {53746}; // "fisthit.wav"
constexpr game::StrImm func_vr_target {55121}; // "func_vr_target"
constexpr game::StrImm hit_s_at_1f_m_s {55140}; // "hit %s at %.1f m/s"
constexpr game::StrImm hit_s_is_metal_sparks_at {55126}; // "hit: %s is metal: sparks at %v%s%s\n"
constexpr game::StrImm hit_s_is_wood_splinters_at {55128}; // "hit: %s is wood: splinters at %v\n"
constexpr game::StrImm item_cells {51087}; // "item_cells"
constexpr game::StrImm item_health {54263}; // "item_health"
constexpr game::StrImm item_rockets {51083}; // "item_rockets"
constexpr game::StrImm item_shells {51081}; // "item_shells"
constexpr game::StrImm item_spikes {51082}; // "item_spikes"
constexpr game::StrImm items_r_item1_wav {53884}; // "items/r_item1.wav"
constexpr game::StrImm main {53500}; // "main"
constexpr game::StrImm maps_b_batt0_bsp {53963}; // "maps/b_batt0.bsp"
constexpr game::StrImm maps_b_bh10_bsp {53883}; // "maps/b_bh10.bsp"
constexpr game::StrImm maps_b_nail0_bsp {53954}; // "maps/b_nail0.bsp"
constexpr game::StrImm maps_b_rock0_bsp {53958}; // "maps/b_rock0.bsp"
constexpr game::StrImm maps_b_shell0_bsp {53949}; // "maps/b_shell0.bsp"
constexpr game::StrImm melee_sound_s_on_metal_s {55129}; // "melee sound: %s on metal (%s)\n"
constexpr game::StrImm misc_explobox {55114}; // "misc_explobox"
constexpr game::StrImm misc_explobox2 {55115}; // "misc_explobox2"
constexpr game::StrImm monster_enforcer {53646}; // "monster_enforcer"
constexpr game::StrImm monster_hell_knight {53638}; // "monster_hell_knight"
constexpr game::StrImm monster_knight {53524}; // "monster_knight"
constexpr game::StrImm monster_ranged_knight {53640}; // "monster_ranged_knight"
constexpr game::StrImm none {53498}; // "none"
constexpr game::StrImm not_made {55161}; // ", not made"
constexpr game::StrImm off {53501}; // "off"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_vr_barrel_mdl {55092}; // "progs/vr_barrel.mdl"
constexpr game::StrImm progs_vr_crate1_mdl {55090}; // "progs/vr_crate1.mdl"
constexpr game::StrImm progs_vr_crate2_mdl {55091}; // "progs/vr_crate2.mdl"
constexpr game::StrImm progs_vr_plank1_mdl {55093}; // "progs/vr_plank1.mdl"
constexpr game::StrImm progs_vr_plank2_mdl {55094}; // "progs/vr_plank2.mdl"
constexpr game::StrImm progs_vr_plank3_mdl {55095}; // "progs/vr_plank3.mdl"
constexpr game::StrImm progs_vr_plank4_mdl {55096}; // "progs/vr_plank4.mdl"
constexpr game::StrImm s_met_s_at_1f_m {55134}; // "%s: met %s at %.1f m/s (%.2f s after the throw; hurts fro..."
constexpr game::StrImm s_thrown_into_s_at_1f {55135}; // "%s: thrown into %s at %.1f u/s (%.1f m/s against it): %.1..."
constexpr game::StrImm shot_s_held_by_s_takes {55143}; // "shot: %s held by %s takes it (%.0f units before %s)\n"
constexpr game::StrImm size {54730}; // "size"
constexpr game::StrImm slam_s_held_over_the_head {55136}; // "slam: %s held over the head\n"
constexpr game::StrImm slam_s_let_go_of_from {55138}; // "slam: %s let go of from over the head\n"
constexpr game::StrImm slam_s_swung_down_at_1f {55137}; // "slam: %s swung down at %.1f m/s onto %s: %.1f damage to i..."
constexpr game::StrImm slam_s_thrown_down_from_over {55139}; // "slam: %s thrown down from over the head hit %s at %.1f m/..."
constexpr game::StrImm sound {55127}; // ", sound "
constexpr game::StrImm space_plus_space {55131}; // " + "
constexpr game::StrImm star {55122}; // "*"
constexpr game::StrImm the_level {54288}; // "the level"
constexpr game::StrImm the_s_hand_s_touch_at {55152}; // "the %s hand's touch at %.2f m/s"
constexpr game::StrImm thrown_hit_s_at_1f_m {55153}; // "thrown, hit %s at %.1f m/s"
constexpr game::StrImm trigger_multiple {55123}; // "trigger_multiple"
constexpr game::StrImm trigger_once {55124}; // "trigger_once"
constexpr game::StrImm trigger_secret {55125}; // "trigger_secret"
constexpr game::StrImm vr_crate {55168}; // "vr_crate"
constexpr game::StrImm vr_crate_break1_wav {55097}; // "vr/crate_break1.wav"
constexpr game::StrImm vr_crate_break2_wav {55098}; // "vr/crate_break2.wav"
constexpr game::StrImm vr_crate_break3_wav {55099}; // "vr/crate_break3.wav"
constexpr game::StrImm vr_crate_broken {55118}; // "vr_crate_broken"
constexpr game::StrImm vr_crate_dust1_wav {55103}; // "vr/crate_dust1.wav"
constexpr game::StrImm vr_crate_dust2_wav {55104}; // "vr/crate_dust2.wav"
constexpr game::StrImm vr_crate_hit1_wav {55100}; // "vr/crate_hit1.wav"
constexpr game::StrImm vr_crate_hit2_wav {55101}; // "vr/crate_hit2.wav"
constexpr game::StrImm vr_crate_hit3_wav {55102}; // "vr/crate_hit3.wav"
constexpr game::StrImm vr_crate_piece {55119}; // "vr_crate_piece"
constexpr game::StrImm vr_crate_piece_gone {55120}; // "vr_crate_piece_gone"
constexpr game::StrImm vr_fueltank {55116}; // "vr_fueltank"
constexpr game::StrImm vr_fueltank_worn {55117}; // "vr_fueltank_worn"
constexpr game::StrImm vr_phys_metal_h1_wav {55109}; // "vr/phys/metal_h1.wav"
constexpr game::StrImm vr_phys_metal_h2_wav {55110}; // "vr/phys/metal_h2.wav"
constexpr game::StrImm vr_phys_metal_h3_wav {55111}; // "vr/phys/metal_h3.wav"
constexpr game::StrImm vr_phys_metal_h4_wav {55112}; // "vr/phys/metal_h4.wav"
constexpr game::StrImm vr_phys_wood_m1_wav {55105}; // "vr/phys/wood_m1.wav"
constexpr game::StrImm vr_phys_wood_m2_wav {55106}; // "vr/phys/wood_m2.wav"
constexpr game::StrImm vr_phys_wood_m3_wav {55107}; // "vr/phys/wood_m3.wav"
constexpr game::StrImm vr_phys_wood_m4_wav {55108}; // "vr/phys/wood_m4.wav"
constexpr game::StrImm vr_pole_solid {53488}; // "vr_pole_solid"
constexpr game::StrImm weapons_lock4_wav {53947}; // "weapons/lock4.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_crates.qc:42
void VR_Crates_Precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crates_Precache);
	G->vr_crates_done = 0.0f;
	bi::precache_model (qstr::progs_vr_crate1_mdl);
	bi::precache_model (qstr::progs_vr_crate2_mdl);
	bi::precache_model (qstr::progs_vr_barrel_mdl);
	bi::precache_model (qstr::progs_vr_plank1_mdl);
	bi::precache_model (qstr::progs_vr_plank2_mdl);
	bi::precache_model (qstr::progs_vr_plank3_mdl);
	bi::precache_model (qstr::progs_vr_plank4_mdl);
	bi::precache_sound (qstr::vr_crate_break1_wav);
	bi::precache_sound (qstr::vr_crate_break2_wav);
	bi::precache_sound (qstr::vr_crate_break3_wav);
	bi::precache_sound (qstr::vr_crate_hit1_wav);
	bi::precache_sound (qstr::vr_crate_hit2_wav);
	bi::precache_sound (qstr::vr_crate_hit3_wav);
	bi::precache_sound (qstr::vr_crate_dust1_wav);
	bi::precache_sound (qstr::vr_crate_dust2_wav);
	bi::precache_sound (qstr::vr_phys_wood_m1_wav);
	bi::precache_sound (qstr::vr_phys_wood_m2_wav);
	bi::precache_sound (qstr::vr_phys_wood_m3_wav);
	bi::precache_sound (qstr::vr_phys_wood_m4_wav);
	// (an explosive box struck: VR_Metal_Sound)
	bi::precache_sound (qstr::vr_phys_metal_h1_wav);
	bi::precache_sound (qstr::vr_phys_metal_h2_wav);
	bi::precache_sound (qstr::vr_phys_metal_h3_wav);
	bi::precache_sound (qstr::vr_phys_metal_h4_wav);
	bi::precache_model (qstr::maps_b_shell0_bsp);
	bi::precache_model (qstr::maps_b_nail0_bsp);
	bi::precache_model (qstr::maps_b_rock0_bsp);
	bi::precache_model (qstr::maps_b_batt0_bsp);
	bi::precache_model (qstr::maps_b_bh10_bsp);
	bi::precache_sound (qstr::weapons_lock4_wav);
	bi::precache_sound (qstr::items_r_item1_wav);
}

// vr_crates.qc:78
float VR_Crate_Is (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crate_Is);
	return (E (e)->vr_cratekind == 1.0f) || (E (e)->vr_cratekind == 2.0f);
}

// vr_crates.qc:84
float VR_CratePiece_Is (Ent e)
{
	const FnFrame frame (fnum::VR_CratePiece_Is);
	return E (e)->vr_cratekind == 3.0f;
}

// vr_crates.qc:93
float VR_Prop_Metal (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Prop_Metal);
	// The expansions' explosive boxes: the rerelease's brush box (func_explode: Dimensions of the Past, Dimension of the
	// Machine) and Arcane Dimensions' (ad_misc_explobox*: its explobox class).
	if (E (e)->th_die == game::Fn (fnum::MG_func_explode_die) || (6650.0f != 0.0f && E (e)->ad_classtype == 6650.0f))
	{
		return 1.0f;
	}
	// (the flamethrowers' tanks: never blood)
	return (E (e)->th_die == game::Fn (fnum::barrel_explode)) || QCPP_SEQ (E (e)->classname, qstr::explo_box) ||
	       QCPP_SEQ (E (e)->classname, qstr::misc_explobox) || QCPP_SEQ (E (e)->classname, qstr::misc_explobox2) ||
	       QCPP_SEQ (E (e)->classname, qstr::vr_fueltank) || QCPP_SEQ (E (e)->classname, qstr::vr_fueltank_worn);
}

// vr_crates.qc:103
float VR_Crate_Wooden (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crate_Wooden);
	if (qc::VR_Prop_Metal (e) != 0.0f)
	{
		return 0.0f;
	}
	// (a target board: vr_tutorial.qc)
	return (E (e)->vr_cratekind > 0.0f) || (E (e)->vr_blocksight > 0.0f) ||
	       QCPP_SEQ (E (e)->classname, qstr::vr_crate_broken) || QCPP_SEQ (E (e)->classname, qstr::vr_crate_piece) ||
	       QCPP_SEQ (E (e)->classname, qstr::vr_crate_piece_gone) || QCPP_SEQ (E (e)->classname, qstr::func_vr_target);
}

// vr_crates.qc:116
// sysdmg (A top 6): an AD func_breakable's material by AD's kind (AD_BreakKind: its .style): wood, flesh and custom
// as wood, metal as metal, rock, brick, glass and ceramic as stone (no glass material: the nearest hard one)
static float VR_AD_BreakMaterial (Ent e)
{
	const float k = qc::AD_BreakKind (e); // (VR_PROPK_: 3 wood, 4 glass, 5 stone, 6 metal)
	if (k == 3.0f)
	{
		return 4.0f; // VR_MAT_WOOD
	}
	if (k == 6.0f)
	{
		return 3.0f; // VR_MAT_METAL
	}
	return 1.0f; // VR_MAT_STONE
}

float VR_Hit_Metal (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_Metal);
	if (e == G->world)
	{
		return 0.0f;
	}
	// (ropes8a: a metal pole)
	if (QCPP_SEQ (E (e)->classname, qstr::vr_pole_solid))
	{
		return E (e)->rope_style >= 1.0f;
	}
	// (ropes8c: a chain's links)
	if (qc::VR_Rope_IsChain (e) != 0.0f)
	{
		return 1.0f;
	}
	if (qc::VR_Prop_Metal (e) != 0.0f)
	{
		return 1.0f;
	}
	if (qc::VR_Crate_Wooden (e) != 0.0f)
	{
		return 0.0f;
	}
	// (sysdmg, systems audit A top 6: an AD func_breakable is metal only when AD made it metal; its wood, glass, stone
	// first: VR_AD_BreakMaterial)
	if (qc::AD_BreakKind (e) != 0.0f)
	{
		return VR_AD_BreakMaterial (e) == 3.0f ? 1.0f : 0.0f;
	}
	return (E (e)->solid == qk::SOLID_BSP) || QCPP_SEQ (bi::substring (E (e)->model, 0.0f, 1.0f).id (), qstr::star) ||
	       QCPP_SEQ (E (e)->classname, qstr::trigger_multiple) || QCPP_SEQ (E (e)->classname, qstr::trigger_once) ||
	       QCPP_SEQ (E (e)->classname, qstr::trigger_secret);
}

// vr_crates.qc:140
float VR_Hit_Armoured (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_Armoured);
	int c = E (e)->classname.id ();
	float t0 = QCPP_SEQ (c, qstr::monster_knight) || QCPP_SEQ (c, qstr::monster_hell_knight) ||
	           QCPP_SEQ (c, qstr::monster_enforcer);
	float t1 = QCPP_SEQ (c, qstr::monster_ranged_knight);
	// AD support: AD's monsters in plate (vr_ad_monsters.qc)
	// anyone wearing plates (vr_agarmor.qc; an armoured grunt clangs)
	return t0 || t1 || (float)((int)E (e)->vr_ad_mon & (int)qk::VR_ADM_ARMOUR) || (E (e)->vr_ar_mask != 0.0f);
}

// vr_crates.qc:151
float VR_MaterialOf (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MaterialOf);
	float ternary;
	// if(VR_WallTorch_IsTorch(e)) { return VR_MAT_TORCH; } // (the identity survives being knocked off by the hit)
	if (qc::VR_WallTorch_IsTorch (e) != 0.0f)
	{
		return 7.0f;
	}
	// if(e.classname == "vr_pole_solid") { return e.rope_style >= 1 ? VR_MAT_METAL : VR_MAT_WOOD; } // (ropes8a: a pole)
	if (QCPP_SEQ (E (e)->classname, qstr::vr_pole_solid))
	{
		if (E (e)->rope_style >= 1.0f)
		{
			ternary = 3.0f;
			return ternary;
		}
		ternary = 4.0f;
		return ternary;
	}
	// if(VR_Rope_IsChain(e)) { return VR_MAT_METAL; } // (ropes8c: a chain's links)
	if (qc::VR_Rope_IsChain (e) != 0.0f)
	{
		return 3.0f;
	}
	// if(e.vr_shootnade) { return VR_MAT_GRENADE; }
	if (E (e)->vr_shootnade != 0.0f)
	{
		return 8.0f;
	}
	// (sysdmg, A top 6: an AD breakable's own kind: its wood burns and sounds as wood)
	if (qc::AD_BreakKind (e) != 0.0f)
	{
		return VR_AD_BreakMaterial (e);
	}
	// if(VR_Hit_Metal(e)) { return VR_MAT_METAL; }
	if (qc::VR_Hit_Metal (e) != 0.0f)
	{
		return 3.0f;
	}
	// if(VR_Crate_Wooden(e)) { return VR_MAT_WOOD; }
	if (qc::VR_Crate_Wooden (e) != 0.0f)
	{
		return 4.0f;
	}
	// (sysaudit2: a statue (Rogue's stone knights) is stone for every hit, as it bleeds for none: VR_Hit_Statue, the one
	// rule; it was armour here, so nails puffed blood off it)
	if (qc::VR_Hit_Statue (e) != 0.0f)
	{
		return 1.0f; // VR_MAT_STONE
	}
	// if(VR_Hit_Armoured(e)) { return VR_MAT_ARMOUR; }
	if (qc::VR_Hit_Armoured (e) != 0.0f)
	{
		return 6.0f;
	}
	// return VR_MAT_FLESH;
	return 5.0f;
}

// vr_crates.qc:164
float VR_Material_Fleshy (float m)
{
	const FnFrame frame (fnum::VR_Material_Fleshy);
	// return VR_Mat_Is(m, VR_MATP_BLEEDS); // (the material table: flesh, armoured or not)
	return qc::VR_Mat_Is (m, 4.0f);
}

// sysaudit2: whether a hit on xTarg may sound now (none of its own yet this frame; 8 things a frame at most); `take`:
// noted as sounded.
float VR_ImpactSound_Due (Ent xTarg, float take)
{
	QCPP_VM ();
	auto& frame = impactSounds.get ();
	if (frame.time != G->time)
	{
		frame.time = G->time;
		frame.count = 0;
	}
	for (int i = 0; i < frame.count; i++)
	{
		if (frame.ents[i] == xTarg.ofs ())
		{
			return 0.0f;
		}
	}
	if (frame.count >= 8)
	{
		return 0.0f;
	}
	if (take != 0.0f)
	{
		frame.ents[frame.count++] = xTarg.ofs ();
	}
	return 1.0f;
}

// vr_crates.qc:173
void VR_ImpactFx (float m, float xKind, Ent xTarg, glm::vec3 org, glm::vec3 dir, float amount)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ImpactFx);
	int ternary;
	bi::impact (m, xKind, org, dir, amount);
	int s = qstr::empty.id ();
	// (sysaudit2: per thing hit: VR_ImpactSound_Due; vr_metal_soundtime still the last sound's time)
	if (qc::VR_ImpactSound_Due (xTarg, 0.0f) != 0.0f)
	{
		// s = impactsound(m, xKind, VR_IMPACT_SOUND);
		s = bi::impactsound (m, xKind, 0.0f).id ();
		if (QI (QCPP_SNE (s, qstr::empty)))
		{
			G->vr_metal_soundtime = G->time;
			qc::VR_ImpactSound_Due (xTarg, 1.0f);
			qc::sound (xTarg, qk::CHAN_AUTO, Str (s), 0.800000012f, qk::ATTN_NORM);
		}
		// if(VR_Mat_Is(m, VR_MATP_SPARKS) && xKind != VR_HIT_SAW)
	}
	if (qc::VR_Mat_Is (m, 32.0f) && (xKind != 8.0f))
	{
		G->vr_metal_hits = G->vr_metal_hits + 1.0f;
		if (QI (QCPP_SNE (s, qstr::empty)))
		{
			ternary = qstr::sound.id ();
		}
		else
		{
			ternary = qstr::empty.id ();
		}
		bi::dprint (bi::sprintf (qstr::hit_s_is_metal_sparks_at, E (xTarg)->classname.bits (), org, ternary, s));
		return;
	}
	// else if(VR_Mat_Is(m, VR_MATP_SPLINTERS))
	if (qc::VR_Mat_Is (m, 16.0f) != 0.0f)
	{
		G->vr_splinters_sent = G->vr_splinters_sent + 1.0f;
		bi::dprint (bi::sprintf (qstr::hit_s_is_wood_splinters_at, E (xTarg)->classname.bits (), org));
		return;
	}
	if (qc::VR_Material_Fleshy (m) != 0.0f)
	{
		G->vr_blood_sent = G->vr_blood_sent + 1.0f;
	}
}

// vr_crates.qc:204
Str VR_Melee_HitSoundOn (Ent self, Ent xTarg, Str xSound, float xBlade)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_HitSoundOn);
	if (qc::VR_Hit_Metal (xTarg) != 0.0f)
	{
		float blade = xBlade && (!G->vr_melee_blunt);
		// string s = impactsound(VR_MAT_METAL, VR_Hit_BlowKind(self, self, blade ? VR_HIT_BLADE : VR_HIT_BASH), VR_IMPACT_SOUND);
		float t90 = qc::VR_Hit_BlowKind (self, self, blade != 0.0f ? 6.0f : 9.0f);
		int s = bi::impactsound (3.0f, t90, 0.0f).id ();
		bi::dprint (bi::sprintf (qstr::melee_sound_s_on_metal_s, s, E (xTarg)->classname.bits ()));
		return Str (s);
	}
	return qc::VR_Melee_HitSound (xSound);
}

// vr_crates.qc:224
void VR_Blunt_HitLayer (Ent xFrom, float xChan, Ent xTarg)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Blunt_HitLayer);
	float ternary, ternary_77507;
	int ternary_77508;
	float vol = qbi::min_ (1.0f, qbi::cvar_hget (G->cvarh_vr_snd_hit_layer));
	if (vol <= 0.0f || (xTarg != G->world && qc::VR_Hit_Metal (xTarg)))
	{
		return;
	}
	// float m = (xTarg == world || (!xTarg.takedamage && !xTarg.vr_gib)) ? VR_MAT_STONE : VR_MaterialOf(xTarg);
	if (xTarg == G->world || (!E (xTarg)->takedamage && !E (xTarg)->vr_gib))
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = qc::VR_MaterialOf (xTarg);
	}
	float m = ternary;
	// string s = impactsound(m, VR_HIT_BLOW, VR_IMPACT_LAYER);
	int s = bi::impactsound (m, 5.0f, 1.0f).id ();
	// string s2 = impactsound(m, VR_HIT_BLOW, VR_IMPACT_OVER);
	int s2 = bi::impactsound (m, 5.0f, 2.0f).id ();
	// vol = vol * (m == VR_MAT_STONE ? 0.6 : 0.8);
	if (m == 1.0f)
	{
		ternary_77507 = 0.600000024f;
	}
	else
	{
		ternary_77507 = 0.800000012f;
	}
	vol = vol * ternary_77507;
	if (QI (QCPP_SNE (s2, qstr::empty)))
	{
		qc::VR_SoundVaried (xFrom, xChan, Str (s2), vol, qk::ATTN_NORM);
		vol = vol * 0.5f;
	}
	qc::VR_SoundVaried (xFrom, xChan, Str (s), vol, qk::ATTN_NORM);
	if (QI (QCPP_SNE (s2, qstr::empty)))
	{
		ternary_77508 = qstr::space_plus_space.id ();
	}
	else
	{
		ternary_77508 = qstr::empty.id ();
	}
	bi::dprint (bi::sprintf (qstr::blunt_hit_layer_s_s_s, s, ternary_77508, s2, E (xTarg)->classname.bits ()));
}

// vr_crates.qc:253
void VR_HitBlood (Ent targ, glm::vec3 org, glm::vec3 vel, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HitBlood);
	float m = qc::VR_MaterialOf (targ);
	float bleed = 1.0f;
	if (qc::VR_Material_Fleshy (m) != 0.0f)
	{
		bleed = qc::VR_AgArmor_HitFx (targ, org, vel, damage);
	}
	if (bleed > 0.0f)
	{
		// VR_ImpactFx(m, VR_HIT_BLOW, targ, org, vel, damage * bleed);
		qc::VR_ImpactFx (m, 5.0f, targ, org, vel, damage * bleed);
	}
}

// vr_crates.qc:272
float VR_HitNonFlesh (Ent targ, glm::vec3 org, glm::vec3 dir, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HitNonFlesh);
	glm::vec3 v1;
	float m = qc::VR_MaterialOf (targ);
	// if(m == VR_MAT_TORCH)
	if (m == 7.0f)
	{
		// (its row: nothing)
		return 1.0f;
	}
	glm::vec3 v0 = qbi::normalize (glm::vec3 (0.0f, 0.0f, 0.0f) - dir) * 60.0f;
	float t0 = qc::crandom () * 20.0f;
	float t1 = qc::crandom () * 20.0f;
	float t2 = qbi::random () * 20.0f;
	v1.x = t0;
	v1.y = t1;
	v1.z = t2;
	glm::vec3 back = v0 + v1;
	if (qc::VR_Material_Fleshy (m) != 0.0f)
	{
		return 0.0f;
	}
	// VR_ImpactFx(m, VR_HIT_PELLET, targ, org, back, damage);
	qc::VR_ImpactFx (m, 4.0f, targ, org, back, damage);
	return 1.0f;
}

// vr_crates.qc:290
void VR_HitBloodSplash (Ent targ, glm::vec3 org, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HitBloodSplash);
	float m = qc::VR_MaterialOf (targ);
	float bleed = 1.0f;
	if (qc::VR_Material_Fleshy (m) != 0.0f)
	{
		bleed = qc::VR_AgArmor_HitFx (targ, org, glm::vec3 (0.0f, 0.0f, 0.0f), damage);
	}
	if (bleed > 0.0f)
	{
		// VR_ImpactFx(m, VR_HIT_SPLASH, targ, org, '0 0 0', damage * bleed);
		qc::VR_ImpactFx (m, 7.0f, targ, org, glm::vec3 (0.0f, 0.0f, 0.0f), damage * bleed);
	}
}

// vr_crates.qc:310
float VR_Crate_HidesFrom (Ent xLooker, Ent xTarget, glm::vec3 xEye)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crate_HidesFrom);
	if (!QI (qbi::cvar_hget (G->cvarh_vr_crate_sight)))
	{
		return 0.0f;
	}
	glm::vec3 at = E (xTarget)->origin + E (xTarget)->view_ofs;
	if (QCPP_SEQ (E (xTarget)->classname, qstr::player))
	{
		float t0 = E (E (xTarget)->mainhand_held)->vr_blocksight;
		float t1 = t0 != 0.0f;
		if (!QI (t1))
		{
			t1 = E (E (xTarget)->offhand_held)->vr_blocksight;
		}
		if (t0 || t1)
		{
			return 0.0f;
		}
		at = qc::VRGetHeadPos (xTarget);
	}
	int blocker = bi::sightblocked (xEye, at, xLooker, xTarget).ofs ();
	if (blocker == G->world.ofs ())
	{
		if (qbi::cvar_hget (G->cvarh_vr_debug_crates) >= 2.0f && QCPP_SEQ (E (xTarget)->classname, qstr::player))
		{
			bi::dprint (
			    bi::sprintf (qstr::crates_s_sees_s_nothing_in, E (xLooker)->classname.bits (), E (xTarget)->netname.bits ()));
		}
		return 0.0f;
	}
	if (qbi::cvar_hget (G->cvarh_vr_debug_crates) && QCPP_SEQ (E (xTarget)->classname, qstr::player))
	{
		bi::dprint (bi::sprintf (qstr::crates_s_can_t_see_s,
		                         E (xLooker)->classname.bits (),
		                         E (xTarget)->netname.bits (),
		                         E (blocker)->classname.bits (),
		                         E (blocker)->origin));
	}
	return 1.0f;
}

// vr_crates.qc:350
void VR_SolidProp_Impact (float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SolidProp_Impact);
	int t1 = I (77510); // (read before written on a path: the VM's slot)
	float approach = xSpeed * qc::VRMetersToUnits ();
	qc::VR_Prop_Flung (approach, approach - qbi::vlen (E (G->other)->velocity), 0.0f);
	// (its owner; past vr_throw_self_grace the player who threw it)
	int thrower = qc::VR_Throw_Thrower (G->self).ofs ();
	float t0 = E (G->self)->throwhit == qk::QVR_THROWHIT_NEVER_HIT;
	if (QI (t0))
	{
		t1 = QI (QCPP_SEQ (E (thrower)->classname, qstr::player));
		// systhrow (sysauditB Thrown 9): any thrower's throw (a monster's, a bot's: VR_Carry_Throw by it), not only a
		// player's; a thing never thrown (carry_thrown 0) keeps its owner as before (a monster's dropped prop)
		if (!t1 && thrower != G->world.ofs () && E (G->self)->carry_thrown > 0.0f)
		{
			t1 = 1;
		}
	}
	if (t0 && QF (t1))
	{
		t0 = qbi::vlen (E (G->self)->velocity);
		t1 = QI (xSpeed * qc::VRMetersToUnits ());
		float speed = qbi::max_ (t0, QF (t1));
		if (((G->time - E (G->self)->carry_thrown) > qk::VR_THROWN_BOX_TIME) || (speed < qc::VR_Thrown_HitSpeed (G->self)))
		{
			if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
			{
				int ternary = G->other == G->world ? qstr::the_level.id () : E (G->other)->classname.id ();
				t0 = speed / qc::VRMetersToUnits ();
				t1 = QI (G->time - E (G->self)->carry_thrown);
				float t2 = qc::VR_Thrown_HitSpeed (G->self);
				t2 = t2 / qc::VRMetersToUnits ();
				bi::dprint (bi::sprintf (qstr::s_met_s_at_1f_m, E (G->self)->classname.bits (), ternary, t0, t1, t2));
			}
			game::self ().set (&qfields::throwhit, qk::QVR_THROWHIT_HIT);
			// the throw is over: no longer the thrower's (his traces pass his own missiles)
			game::self ().set (&qfields::owner, G->world);
		}
		else
		{
			if ((G->other != G->world) && E (G->other)->takedamage && (G->other != E (G->self)->owner))
			{
				game::self ().set (&qfields::throwhit, qk::QVR_THROWHIT_HIT);
				float dmg = qc::VR_Thrown_Damage (G->self, speed);
				float ternary_77505 = E (G->self)->vr_throw_2h != 0.0f ? 2.0f : 1.0f;
				float t90 = qc::VR_Thrown_2hMult (G->self);
				bi::dprint (bi::sprintf (qstr::s_thrown_into_s_at_1f,
				                         E (G->self)->classname.bits (),
				                         E (G->other)->classname.bits (),
				                         speed,
				                         xSpeed,
				                         dmg,
				                         ternary_77505,
				                         t90));
				// systhrow (sysauditB top 3): the one strike, a thrown weapon's too (vr_carry.cpp VR_Thrown_Strike): the
				// zone (a brick to the head), the material (no blood from a crate), the sound, dismember and decap, and a
				// stagger by its momentum (a thrown prop never staggered)
				qc::VR_Thrown_Strike (G->self, G->other, Ent (thrower), dmg, 9.0f, qc::VR_Thrown_Mass (G->self), speed); // VR_HIT_BASH
				// (not hit again as a flung prop as it bounces off: VR_FLING_REHIT)
				game::self ().set (&qfields::vr_fling_hit, G->time);
				// (as above)
				game::self ().set (&qfields::owner, G->world);
				game::self ().set (&qfields::vr_throw_self, 0.0f);
			}
		}
	}
	if ((E (G->self)->throwhit != qk::QVR_THROWHIT_NEVER_HIT) && (E (G->self)->carry_player == G->world) &&
	    QCPP_SEQ (E (E (G->self)->owner)->classname, qstr::player))
	{
		game::self ().set (&qfields::owner, G->world);
	}
}

// doorgrab: the one set-up of a solid physics prop (a crate, a barrel, an explosive box, a broken door's solid piece):
// carried by hand (VR_Carry_Setup; nothing to take by touch), a Box3D body players, monsters and shots meet
// (vr_rigid 2, SOLID_BBOX: its Quake box kept round it as it turns), solid again once let go (carry_solid,
// carry_rigid: the torso's collision and the walk's load while carried). C++ only, no table line.
void VR_SolidProp_Setup (Ent e)
{
	QCPP_VM ();
	constexpr float movetypeToss = 6.0f; // MOVETYPE_TOSS
	constexpr float solidBbox = 2.0f; // SOLID_BBOX
	e.set (&qfields::handtouch, game::Fn (fnum::SUB_Null)); // nothing to take (VR_Carry_Setup keeps it as carry_use)
	qc::VR_Carry_Setup (e);
	e.set (&qfields::movetype, movetypeToss);
	e.set (&qfields::solid, solidBbox);
	e.set (&qfields::vr_rigid, 2.0f);
	e.set (&qfields::carry_solid, solidBbox);
	e.set (&qfields::carry_rigid, 2.0f);
}

// doorgrab: the one set-up of a light physics prop lying about (a crate's board, a rock or brick, a broken door's small
// piece): taken by a hand's touch, force grabbed, carried, nudged and thrown (VR_Carry_Setup, a Box3D body: vr_rigid 1),
// never in a player's way (SOLID_NOT_BUT_TOUCHABLE). Its caller sets its touch (forcegrabbable_touch, by its own
// function: saves name it) and its vr_impact. C++ only, no table line.
void VR_LightProp_Setup (Ent e)
{
	QCPP_VM ();
	constexpr float movetypeToss = 6.0f; // MOVETYPE_TOSS
	constexpr float throwhitHit = 1.0f; // QVR_THROWHIT_HIT
	e.set (&qfields::movetype, movetypeToss);
	e.set (&qfields::solid, qk::SOLID_NOT_BUT_TOUCHABLE); // SOLID_NOT_BUT_TOUCHABLE
	// FL_FORCEGRABBABLE | FL_EASYHANDTOUCH
	e.set (&qfields::flags,
	       (float)((int)(float)((int)E (e)->flags | (int)qk::FL_FORCEGRABBABLE) | (int)qk::FL_EASYHANDTOUCH));
	e.set (&qfields::handtouch, game::Fn (fnum::SUB_Null)); // nothing to take (VR_Carry_Setup keeps it as carry_use)
	e.set (&qfields::throwhit, throwhitHit);
	e.set (&qfields::owner, G->world);
	qc::SetThrownWeaponDealDamage (e, 0.0f);
	qc::SetThrownWeaponDisappearOnHit (e, 0.0f);
	qc::VR_Carry_Setup (e); // carried, nudged, thrown; a rigid body (vr_rigid 1)
}

// doorgrab: a broken door's piece (the engine's vr_geomoddoors.cpp makes it, "vr_door_bit", and asks this once: its
// model, box and place set, not yet linked). xSolid: a big one, handled as a crate is in every way (one or two hands,
// dragged, pushed, kicked, stood on, thrown: its hits by its weight, VR_SolidProp_Impact); else a small one, as a
// crate's board or a brick (picked up, force grabbed, thrown). Its weight is the engine's (its volume, its door's
// material, Door Debris Weight: box3d's densityOf).
void VR_DoorBit_Setup (Ent e, float xSolid)
{
	QCPP_VM ();
	if (xSolid != 0.0f)
	{
		qc::VR_SolidProp_Setup (e);
		e.set (&qfields::vr_impact, game::Fn (fnum::VR_SolidProp_Impact));
	}
	else
	{
		qc::VR_LightProp_Setup (e);
		e.set (&qfields::touch, game::Fn (fnum::forcegrabbable_touch));
	}
	bi::setorigin (e, E (e)->origin); // (linked as it is now)
}

namespace
{
// systhrow (sysaudit Props 5): what the overhead slam takes: a crate or barrel as before, or any breakable prop
// (VR_Prop_Kind: wood, an explosive box, AD's breakables; not a gib nor a crate's piece) heavy enough to hurt as it
// lands (vr_prop_impact_min_mass). Was crates only (VR_Crate_Is). Flat has no slam input (not asked).
bool slamCan (Ent e)
{
	QCPP_VM ();
	if (qc::VR_Crate_Is (e) != 0.0f)
	{
		return true;
	}
	const float kind = qc::VR_Prop_Kind (e);
	const bool breakable = kind != 0.0f && kind != 1.0f && kind != 2.0f; // (NONE, GIB, PIECE)
	return breakable && qc::VR_Thrown_Mass (e) >= qbi::cvar_hget (G->cvarh_vr_prop_impact_min_mass);
}
} // namespace

// vr_crates.qc:417
void VR_Crate_SlamFrame (Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crate_SlamFrame);
	float t4;
	int ternary_77515;
	float t0 = !qbi::cvar_hget (G->cvarh_vr_carry_slam);
	if (!QI (t0))
	{
		t4 = !slamCan (xBox); // (systhrow: any breakable prop heavy enough, not crates only)
	}
	if ((t0 || t4 || (E (xBox)->takedamage == qk::DAMAGE_NO)) || E (xBox)->health <= 0.0f)
	{
		return;
	}
	float m2u = qc::VRMetersToUnits ();
	// vector mid = (VRGetHandPos(cVR_MainHand) + VRGetHandPos(cVR_OffHand)) * 0.5;
	glm::vec3 v4 = (E (G->self)->handpos * 1.0f) + (E (G->self)->offhandpos * 0.0f);
	glm::vec3 mid = (v4 + ((E (G->self)->handpos * 0.0f) + (E (G->self)->offhandpos * 1.0f))) * 0.5f;
	glm::vec3 head = qc::VRGetHeadPos (G->self);
	if (mid.z >= (head.z + ((qbi::cvar_hget (G->cvarh_vr_carry_slam_height) * 0.00999999978f) * m2u)))
	{
		if (E (xBox)->vr_slam_armed < G->time)
		{
			bi::dprint (bi::sprintf (qstr::slam_s_held_over_the_head, E (xBox)->model.bits ()));
		}
		xBox.set (&qfields::vr_slam_armed, G->time + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_carry_slam_window)));
		// (still up: not swung down yet)
		return;
	}
	if (G->time > E (xBox)->vr_slam_armed)
	{
		return;
	}
	// vector vel = (VRGetHandVel(cVR_MainHand) + VRGetHandVel(cVR_OffHand)) * 0.5; // m/s
	glm::vec3 v12 = (E (G->self)->handvel * 1.0f) + (E (G->self)->offhandvel * 0.0f);
	glm::vec3 vel = (v12 + ((E (G->self)->handvel * 0.0f) + (E (G->self)->offhandvel * 1.0f))) * 0.5f;
	float speed = qbi::vlen (vel);
	float need = qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_carry_slam_speed));
	if (speed < need || vel.z > (-0.300000012f * speed))
	{
		return;
	}
	bi::tracebox (E (xBox)->origin,
	              E (xBox)->mins,
	              E (xBox)->maxs,
	              E (xBox)->origin + ((vel * m2u) * (G->frametime + 0.0299999993f)),
	              0.0f,
	              G->self);
	int struck = G->trace_ent.ofs ();
	if (((G->trace_fraction >= 1.0f) && (!G->trace_startsolid)) || (struck == xBox.ofs ()))
	{
		return;
	}
	float dmg = 0.0f;
	if ((struck != G->world.ofs ()) && E (struck)->takedamage && (E (struck)->health > 0.0f))
	{
		t0 = qbi::cvar_hget (G->cvarh_vr_dmg_fist);
		t0 = t0 * qc::VR_Carry_PunchMult (G->self, qk::cVR_MainHand);
		t0 = t0 * qc::VR_Weight_MeleeMult (G->self, qk::cVR_MainHand);
		t0 = t0 * qbi::cvar_hget (G->cvarh_vr_melee_dmg_multiplier);
		dmg = (t0 * qbi::min_ (speed / need, 2.0f)) * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_carry_slam_damage));
	}
	bi::dprint (bi::sprintf (qstr::slam_s_swung_down_at_1f,
	                         E (xBox)->model.bits (),
	                         speed,
	                         struck == G->world.ofs () ? qstr::the_level.id () : E (struck)->classname.id (),
	                         dmg));
	// VR_SoundVaried(xBox, CHAN_AUTO, VR_Prop_Metal(struck) ? impactsound(VR_MAT_METAL, VR_Hit_BlowKind(xBox, self, VR_HIT_BASH), VR_IMPACT_SOUND) : "fisthit.wav", 1,
	if (qc::VR_Prop_Metal (Ent (struck)) != 0.0f)
	{
		float t92 = qc::VR_Hit_BlowKind (xBox, G->self, 9.0f);
		t0 = bi::impactsound (3.0f, t92, 0.0f).bits ();
		ternary_77515 = QI (t0);
	}
	else
	{
		ternary_77515 = qstr::fisthit_wav.id ();
	}
	qc::VR_SoundVaried (xBox, 0.0f, Str (ternary_77515), 1.0f, 1.0f);
	int crate = xBox.ofs ();
	if (dmg > 0.0f)
	{
		if ((float)((int)E (struck)->flags & (int)qk::FL_MONSTER) != 0.0f)
		{
			qc::VR_Blunt_HitLayer (Ent (crate), qk::CHAN_AUTO, Ent (struck));
			qc::spawn_touchblood (game::self (), dmg);
		}
		qc::T_Damage (Ent (struck), Ent (crate), G->self, dmg);
	}
	if (E (crate)->takedamage != qk::DAMAGE_NO && E (crate)->health > 0.0f)
	{
		qc::T_Damage (Ent (crate), Ent (struck), G->self, E (crate)->health + 1.0f);
	}
}

// vr_crates.qc:481
void VR_Crate_SlamReleased (Ent xBox, float xHands)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crate_SlamReleased);
	float t90;
	xBox.set (&qfields::vr_slam_thrown, 0.0f);
	int t0 = QI (xHands == 2.0f);
	if (t0)
	{
		t90 = slamCan (xBox) ? 1.0f : 0.0f; // (systhrow: VR_Crate_Is before)
	}
	if (QF (t0) && t90 && (G->time <= E (xBox)->vr_slam_armed) && qbi::cvar_hget (G->cvarh_vr_carry_slam))
	{
		xBox.set (&qfields::vr_slam_thrown, G->time);
		bi::dprint (bi::sprintf (qstr::slam_s_let_go_of_from, E (xBox)->model.bits ()));
	}
	xBox.set (&qfields::vr_slam_armed, 0.0f);
}

// vr_crates.qc:496
void VR_Crate_Impact (float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crate_Impact);
	qc::VR_SolidProp_Impact (xSpeed);
	float t0 = E (G->self)->vr_slam_thrown;
	if (t0 && (t0 != 0.0f) && (E (G->self)->carry_player == G->world) && (E (G->self)->takedamage != qk::DAMAGE_NO) &&
	    (E (G->self)->health > 0.0f))
	{
		if (G->time > (E (G->self)->vr_slam_thrown + 3.0f))
		{
			game::self ().set (&qfields::vr_slam_thrown, 0.0f);
		}
		else
		{
			if (xSpeed >= qbi::cvar_hget (G->cvarh_vr_crate_slam_throw_speed))
			{
				game::self ().set (&qfields::vr_slam_thrown, 0.0f);
				float hurt = E (G->self)->max_health *
				             qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_crate_slam_throw_damage));
				bi::dprint (bi::sprintf (qstr::slam_s_thrown_down_from_over,
				                         E (G->self)->model.bits (),
				                         G->other == G->world ? qstr::the_level.id () : E (G->other)->classname.id (),
				                         xSpeed,
				                         hurt,
				                         E (G->self)->health));
				qc::T_Damage (G->self, G->world, G->world, hurt);
				if ((E (G->self)->takedamage == qk::DAMAGE_NO) || (E (G->self)->health <= 0.0f))
				{
					return;
				}
			}
		}
	}
	float threshold = qbi::cvar_hget (G->cvarh_vr_crate_impact);
	if (((threshold <= 0.0f) || (xSpeed < (threshold * 0.699999988f)) || (E (G->self)->takedamage == qk::DAMAGE_NO)) ||
	    E (G->self)->health <= 0.0f)
	{
		return;
	}
	t0 = xSpeed / threshold;
	bi::sprintf (qstr::hit_s_at_1f_m_s, G->other == G->world ? qstr::the_level.id () : E (G->other)->classname.id (), xSpeed);
	qc::VR_Prop_Impact (G->self, t0, E (G->self)->velocity, Str (QI (F (OFS_RETURN))), G->world);
}

// vr_crates.qc:530
float VR_Crate_Volume (float xBase, float xTimes)
{
	const FnFrame frame (fnum::VR_Crate_Volume);
	return qbi::min_ (qbi::max_ (xBase * xTimes, 0.0f), 4.0f);
}

// vr_crates.qc:537
void VR_Crate_Pain (Ent self, Ent attacker, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crate_Pain);
	bi::dprint (
	    bi::sprintf (qstr::crate_at_v_hit_by_s, self->origin, E (attacker)->classname.bits (), damage, self->health));
	if (G->time < (self->vr_crate_hittime + 0.100000001f))
	{
		return;
	}
	self.set (&qfields::vr_crate_hittime, G->time);
	float k = qbi::floor (qbi::random () * 3.0f);
	int s = k < 1.0f ? qstr::vr_crate_hit1_wav.id ()
	                 : (k < 2.0f ? qstr::vr_crate_hit2_wav.id () : qstr::vr_crate_hit3_wav.id ());
	float v = qc::VR_Crate_Volume (qbi::min_ (1.0f, 0.550000012f + (damage * 0.0299999993f)),
	                               qbi::cvar_hget (G->cvarh_vr_crate_hit_volume));
	qc::VR_SoundVaried (self, qk::CHAN_AUTO, Str (s), v, qk::ATTN_NORM);
	bi::dprint (bi::sprintf (qstr::crate_knock_s_volume_2f_nl, s, v));
}

// vr_crates.qc:559
void VR_Crate_ShieldShot (Ent xHeld, glm::vec3 xA, glm::vec3 xB, float xShield)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crate_ShieldShot);
	if ((xHeld == G->world) || (E (xHeld)->carry_player == G->world) || !E (xHeld)->takedamage ||
	    !E (xHeld)->vr_blocksight || !(qc::VR_Crate_Is (xHeld) || (xShield >= 2.0f)))
	{
		return;
	}
	float t = bi::heldshape (xHeld, xA, xB);
	if (t >= G->trace_fraction)
	{
		return;
	}
	if (qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::shot_s_held_by_s_takes,
		                         E (xHeld)->classname.bits (),
		                         E (QI (E (xHeld)->carry_player.bits ()))->netname.bits (),
		                         qbi::vlen (xB - xA) * (G->trace_fraction - t),
		                         E (G->trace_ent)->classname.bits ()));
	}
	G->trace_ent = xHeld;
	G->trace_fraction = t;
	G->trace_endpos = xA + ((xB - xA) * t);
	G->trace_plane_normal = qbi::normalize (xA - xB);
	G->trace_allsolid = 0.0f;
	G->trace_startsolid = 0.0f;
	G->trace_inopen = 1.0f;
	G->trace_inwater = 0.0f;
}

// vr_crates.qc:590
void VR_Crate_MonsterShot (glm::vec3 xA, glm::vec3 xB)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crate_MonsterShot);
	float shield = qbi::cvar_hget (G->cvarh_vr_crate_shield);
	if (shield <= 0.0f)
	{
		return;
	}
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && (p != G->world.ofs ()))
	{
		qc::VR_Crate_ShieldShot (E (p)->mainhand_held, xA, xB, shield);
		if (E (p)->offhand_held != E (p)->mainhand_held)
		{
			qc::VR_Crate_ShieldShot (E (p)->offhand_held, xA, xB, shield);
		}
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
}

// vr_crates.qc:611
glm::vec3 VR_Crate_ShotAim (glm::vec3 xSrc, glm::vec3 xDir, Ent xEnemy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crate_ShotAim);
	// float crouched = VRHasBit(xEnemy.vrbits0, QVR_VRBITS0_CROUCHED);
	float crouched = !(!(float)((int)E (xEnemy)->vrbits0 & (int)8388608.0f));
	if ((!qbi::cvar_hget (G->cvarh_vr_hull_hit_head) && !crouched) || QCPP_SNE (E (xEnemy)->classname, qstr::player) ||
	    qveq (E (xEnemy)->headpos, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		return xDir;
	}
	glm::vec3 flat = xDir;
	flat.z = 0.0f;
	float along = qbi::vlen (flat);
	glm::vec3 to = E (xEnemy)->origin - xSrc;
	to.z = 0.0f;
	float far_ = qbi::vlen (to);
	if ((along < 0.00999999978f) || (far_ < 1.0f))
	{
		return xDir;
	}
	float most = E (xEnemy)->absmax.z;
	if (qbi::cvar_hget (G->cvarh_vr_hull_hit_head) != 0.0f)
	{
		most = E (xEnemy)->absmin.z +
		       (0.699999988f * ((E (xEnemy)->headpos.z + qk::VR_SHOT_OVER_HEAD) - E (xEnemy)->absmin.z));
	}
	if (crouched && E (xEnemy)->vr_prone)
	{
		most = qbi::min_ (most,
		                  E (xEnemy)->absmin.z +
		                      (0.600000024f *
		                       qbi::min_ (32.0f, qbi::max_ (12.0f, qbi::cvar_hget (G->cvarh_vr_prone_height)))));
	}
	if (crouched != 0.0f)
	{
		most = qbi::min_ (most, E (xEnemy)->absmin.z + (0.600000024f * qbi::cvar_hget (G->cvarh_vr_crouch_height)));
	}
	// the height it passes him at
	float passes = xSrc.z + ((xDir.z * far_) / along);
	if (passes <= most)
	{
		return xDir;
	}
	return qbi::normalize ((flat * (far_ / along)) + (glm::vec3 (0.0f, 0.0f, 1.0f) * (most - xSrc.z)));
}

// vr_crates.qc:654
void VR_CratePiece_Gone (Ent xPiece)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CratePiece_Gone);
	qc::VR_Carry_Forget (xPiece);
	xPiece.set (&qfields::takedamage, qk::DAMAGE_NO);
	xPiece.set (&qfields::th_die, game::Fn (fnum::SUB_Null));
	xPiece.set (&qfields::vr_cratekind, 0.0f);
	xPiece.set (&qfields::touch, game::Fn (fnum::SUB_Null));
	xPiece.set (&qfields::handtouch, game::Fn (fnum::SUB_Null));
	xPiece.set (&qfields::vr_wpntouch, game::Fn (fnum::SUB_Null));
	xPiece.set (&qfields::flags, E (xPiece)->flags - (float)((int)E (xPiece)->flags & (int)qk::FL_FORCEGRABBABLE));
	xPiece.set (&qfields::movetype, qk::MOVETYPE_NONE);
	xPiece.set (&qfields::solid, qk::SOLID_NOT);
	xPiece.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	xPiece.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	xPiece.set (&qfields::vr_spin, glm::vec3 (0.0f, 0.0f, 0.0f));
	xPiece.set (&qfields::vr_rigid, 0.0f);
	xPiece.set (&qfields::model, G->string_null);
	xPiece.set (&qfields::modelindex, 0.0f);
	bi::setorigin (xPiece, E (xPiece)->origin);
	xPiece.set (&qfields::think, game::Fn (fnum::SUB_Remove));
	xPiece.set (&qfields::nextthink, G->time + 0.100000001f);
}

// vr_crates.qc:679
void VR_CratePiece_Burst (Ent xPiece, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CratePiece_Burst);
	int ternary;
	glm::vec3 org = (E (xPiece)->absmin + E (xPiece)->absmax) * 0.5f;
	bi::dprint (bi::sprintf (qstr::crate_a_piece_bursts_at_v, org));
	bi::particle2 (org, xDir, qk::QVR_PARTICLE_PRESET_WOODDUST, 10.0f);
	if (G->vr_crate_piecesoundtime != G->time)
	{
		G->vr_crate_piecesoundtime = G->time;
		if (qbi::random () < 0.5f)
		{
			ternary = qstr::vr_crate_dust1_wav.id ();
		}
		else
		{
			ternary = qstr::vr_crate_dust2_wav.id ();
		}
		qc::sound (xPiece, qk::CHAN_AUTO, Str (ternary), 0.699999988f, qk::ATTN_NORM);
	}
	qc::VR_CratePiece_Gone (xPiece);
}

// vr_crates.qc:693
void VR_CratePiece_BurnAway (Ent xPiece)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CratePiece_BurnAway);
	int ternary;
	glm::vec3 org = (E (xPiece)->absmin + E (xPiece)->absmax) * 0.5f;
	bi::dprint (bi::sprintf (qstr::crate_a_piece_burns_away_at, org));
	bi::particle2 (org, glm::vec3 (0.0f, 0.0f, 50.0f), qk::QVR_PARTICLE_PRESET_LAVASPIKE, 14.0f);
	bi::particle2 (org, glm::vec3 (0.0f, 0.0f, 25.0f), qk::QVR_PARTICLE_PRESET_SMOKE, 4.0f);
	if (G->vr_crate_piecesoundtime != G->time)
	{
		G->vr_crate_piecesoundtime = G->time;
		if (qbi::random () < 0.5f)
		{
			ternary = qstr::vr_crate_dust1_wav.id ();
		}
		else
		{
			ternary = qstr::vr_crate_dust2_wav.id ();
		}
		qc::sound (xPiece, qk::CHAN_AUTO, Str (ternary), 0.349999994f, qk::ATTN_NORM);
	}
	qc::VR_CratePiece_Gone (xPiece);
}

// vr_crates.qc:710
float VR_CratePiece_Damage (Ent targ, Ent inflictor, Ent, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CratePiece_Damage);
	if (((E (targ)->carry_player != G->world) && (!G->vr_prop_held_hit)) || (damage <= 0.0f) || !E (targ)->takedamage)
	{
		return 0.0f;
	}
	if (qc::VR_Burn_JustLit (targ) != 0.0f)
	{
		// set on fire by this very hit (a lava nail, a thrown torch): it burns, it doesn't burst
		return 1.0f;
	}
	targ.set (&qfields::health, E (targ)->health - damage);
	if (E (targ)->health > 0.0f)
	{
		return 1.0f;
	}
	glm::vec3 dir = glm::vec3 (0.0f, 0.0f, 0.0f);
	if ((inflictor != G->world) && (inflictor != targ))
	{
		dir = qbi::normalize (
		    ((E (targ)->absmin + E (targ)->absmax) * 0.5f) - ((E (inflictor)->absmin + E (inflictor)->absmax) * 0.5f));
	}
	qc::VR_CratePiece_Burst (targ, dir);
	return 1.0f;
}

// vr_crates.qc:734
void VR_CratePiece_Die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CratePiece_Die);
	qc::VR_CratePiece_Burst (self, glm::vec3 (0.0f, 0.0f, 0.0f));
}

// vr_crates.qc:743
void VR_CratePiece_Struck (Ent xPlayer, float xHand, Ent xPiece)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CratePiece_Struck);
	glm::vec3 handVel = (E (xPlayer)->handvel * float (xHand != qk::cVR_OffHand)) +
	                    (E (xPlayer)->offhandvel * float (xHand == qk::cVR_OffHand));
	float t90 = qbi::vlen (handVel);
	glm::vec3 v3 = E (xPiece)->velocity;
	float t1 = t90;
	float speed = qbi::min_ (t1, qbi::vlen (handVel - (v3 * (1.0f / qc::VRMetersToUnits ()))));
	if (((speed < qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_melee_speed))) || !E (xPiece)->takedamage ||
	     (E (xPiece)->carry_letgo == xPlayer && G->time < (E (xPiece)->carry_letgo_time + 0.400000006f))) ||
	    G->time < (E (xPiece)->vr_gib_hittime + qk::VR_GIB_HIT_GAP))
	{
		return;
	}
	if (qc::VR_Burn_PieceStruck (xPlayer, xHand, xPiece) != 0.0f)
	{
		// a lit torch's swing: set on fire
		return;
	}
	xPiece.set (&qfields::vr_gib_hittime, G->time);
	t1 = speed / qc::VR_Prop_BreakSpeed (xPiece, qk::VR_PROPK_PIECE);
	QSETV (OFS_RETURN, qbi::normalize (handVel));
	v3 = QV (OFS_RETURN);
	bi::sprintf (qstr::the_s_hand_s_touch_at, xHand == qk::cVR_MainHand ? qstr::main.id () : qstr::off.id (), speed);
	qc::VR_Prop_Impact (xPiece, t1, v3, Str (QI (F (OFS_RETURN))), xPlayer);
}

// vr_crates.qc:764
void VR_CratePiece_Impact (float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CratePiece_Impact);
	float hard = qbi::cvar_hget (G->cvarh_vr_crate_piece_impact);
	if ((hard <= 0.0f) || (E (G->self)->carry_player != G->world) || !E (G->self)->carry_thrown ||
	    ((G->time - E (G->self)->carry_thrown) > qk::VR_THROWN_BOX_TIME) ||
	    !(float)((int)E (E (G->self)->carry_letgo)->flags & (int)qk::FL_CLIENT) || (xSpeed < (hard * 0.5f)))
	{
		return;
	}
	float t0 = xSpeed / hard;
	bi::sprintf (qstr::thrown_hit_s_at_1f_m,
	             G->other == G->world ? qstr::the_level.id () : E (G->other)->classname.id (),
	             xSpeed);
	qc::VR_Prop_Impact (G->self, t0, E (G->self)->velocity, Str (QI (F (OFS_RETURN))), G->world);
}

// vr_crates.qc:778
void VR_CratePiece_Think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CratePiece_Think);
	if (!self->takedamage && self->vr_cratekind == 3.0f)
	{
		// (not DAMAGE_AIM: no autoaim at it)
		self.set (&qfields::takedamage, qk::DAMAGE_YES);
	}
	float life = qbi::cvar_hget (G->cvarh_vr_crate_piece_time);
	if (((self->carry_player != G->world) || (life <= 0.0f)) || G->time < (self->vr_crate_born + life))
	{
		self.set (&qfields::alpha, 0.0f);
		self.set (&qfields::nextthink, G->time + 1.0f);
		return;
	}
	if (!QI (self->alpha))
	{
		self.set (&qfields::alpha, 1.0f);
	}
	self.set (&qfields::alpha, self->alpha - 0.0500000007f);
	if (self->alpha <= 0.0500000007f)
	{
		qc::VR_Carry_Forget (self);
		bi::remove (self);
		return;
	}
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// vr_crates.qc:805
void VR_CratePiece_Touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CratePiece_Touch);
	qc::forcegrabbable_touch ();
}

// vr_crates.qc:810
void VR_CratePiece_Setup (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CratePiece_Setup);
	p.set (&qfields::classname, qstr::vr_crate_piece);
	p.set (&qfields::vr_cratekind, 3.0f);
	// (MOVETYPE_TOSS, SOLID_NOT_BUT_TOUCHABLE, FL_FORCEGRABBABLE | FL_EASYHANDTOUCH, handtouch, throwhit, owner, a thrown
	// thing that deals no damage of its own and stays, VR_Carry_Setup: the light props' one)
	qc::VR_LightProp_Setup (p);
	p.set (&qfields::touch, game::Fn (fnum::VR_CratePiece_Touch));
	p.set (&qfields::vr_impact, game::Fn (fnum::VR_CratePiece_Impact));
	p.set (&qfields::health, 1.0f);
	// armed in a moment (VR_CratePiece_Think)
	p.set (&qfields::takedamage, qk::DAMAGE_NO);
	p.set (&qfields::th_die, game::Fn (fnum::VR_CratePiece_Die));
	p.set (&qfields::vr_crate_born, G->time);
	p.set (&qfields::think, game::Fn (fnum::VR_CratePiece_Think));
	p.set (&qfields::nextthink, G->time + 0.150000006f);
}

// vr_crates.qc:834
void VR_CratePiece_MakeRoom (float xMore)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CratePiece_MakeRoom);
	float most = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_crate_piece_max));
	float count = 0.0f;
	int e = bi::find (G->world, fld::classname, qstr::vr_crate_piece).ofs ();
	while (frame.turn () && e)
	{
		count = count + 1.0f;
		e = bi::find (Ent (e), fld::classname, qstr::vr_crate_piece).ofs ();
	}
	while (frame.turn ())
	{
		float t1 = count > 0.0f;
		if (!(((count + xMore) > most) && t1))
			break;
		int oldest = G->world.ofs ();
		e = bi::find (G->world, fld::classname, qstr::vr_crate_piece).ofs ();
		while (frame.turn () && e)
		{
			float t0 = E (e)->vr_cratekind == 3.0f;
			if (QI (t0))
			{
				t1 = E (e)->carry_player == G->world;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = oldest == G->world.ofs () || E (e)->vr_crate_born < E (oldest)->vr_crate_born;
			}
			if (t0 && t1)
			{
				oldest = e;
			}
			e = bi::find (Ent (e), fld::classname, qstr::vr_crate_piece).ofs ();
		}
		if (oldest == G->world.ofs ())
		{
			return;
		}
		qc::VR_CratePiece_Burst (Ent (oldest), glm::vec3 (0.0f, 0.0f, 0.0f));
		// (counted no more)
		Ent (oldest).set (&qfields::classname, qstr::vr_crate_piece_gone);
		count = count + -1.0f;
	}
}

// vr_crates.qc:867
void VR_Crate_Pieces (Ent crate, glm::vec3 mid, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crate_Pieces);
	float n = qbi::floor (
	    (qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_crate_pieces)) * (E (crate)->vr_cratekind == 2.0f ? 1.5f : 1.0f)) +
	    0.5f);
	n = qbi::min_ (n, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_crate_piece_max)));
	if (n <= 0.0f)
	{
		return;
	}
	qc::VR_CratePiece_MakeRoom (n);
	glm::vec3 half = (E (crate)->absmax - E (crate)->absmin) * 0.349999994f;
	float i = 0.0f;
	while (frame.turn () && (i < n))
	{
		int p = bi::spawn ().ofs ();
		float k = qbi::random ();
		bi::setmodel (Ent (p),
		              Str (k < 0.25f ? qstr::progs_vr_plank1_mdl.id ()
		                             : (k < 0.550000012f ? qstr::progs_vr_plank2_mdl.id ()
		                                                 : (k < 0.800000012f ? qstr::progs_vr_plank3_mdl.id ()
		                                                                     : qstr::progs_vr_plank4_mdl.id ()))));
		Ent (p).set (&qfields::skin, E (crate)->skin);
		glm::vec3 at = mid;
		at.x = at.x + (qc::crandom () * half.x);
		at.y = at.y + (qc::crandom () * half.y);
		// (the upper half: none starts in the floor)
		at.z = at.z + (qbi::random () * half.z);
		bi::setorigin (Ent (p), at);
		glm::vec3 v0 = glm::vec3 (0.0f, 0.0f, 0.0f) + (glm::vec3 (1.0f, 0.0f, 0.0f) * (qbi::random () * 360.0f));
		v0 = v0 + (glm::vec3 (0.0f, 1.0f, 0.0f) * (qbi::random () * 360.0f));
		Ent (p).set (&qfields::angles, v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * (qbi::random () * 360.0f)));
		glm::vec3 away = qbi::normalize ((at - mid) + (glm::vec3 (0.0f, 0.0f, 1.0f) * qc::crandom ()));
		v0 = away * (60.0f + (qbi::random () * 120.0f));
		Ent (p).set (&qfields::velocity,
		             (v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * (40.0f + (qbi::random () * 100.0f)))) + (dir * 120.0f));
		v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * qc::crandom ();
		v0 = v0 * 9.0f;
		v0 = v0 + ((glm::vec3 (0.0f, 1.0f, 0.0f) * qc::crandom ()) * 9.0f);
		Ent (p).set (&qfields::vr_spin, v0 + ((glm::vec3 (0.0f, 0.0f, 1.0f) * qc::crandom ()) * 9.0f));
		qc::VR_CratePiece_Setup (Ent (p));
		// burnt through: charred; broken while burning: on fire
		qc::VR_Burn_NewPiece (crate, Ent (p));
		i = i + 1.0f;
	}
}

// vr_crates.qc:904
void VR_Crate_Item (glm::vec3 at, float kind, glm::vec3 mid, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crate_Item);
	int oself = G->self.ofs ();
	G->self = Ent (bi::spawn ().ofs ());
	bi::setorigin (G->self, at - glm::vec3 (16.0f, 16.0f, 0.0f));
	switch (qcpp_case (kind))
	{
		case 0:
			game::self ().set (&qfields::classname, qstr::item_shells);
			qc::item_shells (game::self ());
			break;
		case 1:
			game::self ().set (&qfields::classname, qstr::item_spikes);
			qc::item_spikes (game::self ());
			break;
		case 2:
			game::self ().set (&qfields::classname, qstr::item_rockets);
			qc::item_rockets (game::self ());
			break;
		case 3:
			game::self ().set (&qfields::classname, qstr::item_cells);
			qc::item_cells (game::self ());
			// H_ROTTEN: the small one (15)
			break;
		default:
			game::self ().set (&qfields::classname, qstr::item_health);
			game::self ().set (&qfields::spawnflags, 1.0f);
			qc::item_health (game::self ());
			break;
	}
	bi::dprint (bi::sprintf (qstr::crate_holds_s_nl, E (G->self)->classname.bits ()));
	if (qc::VRPlaceItemNow () != 0.0f)
	{
		float t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_crate_item_pop));
		float pop = t0 * qc::VRMetersToUnits ();
		if ((pop > 0.0f) && (E (G->self)->movetype != qk::MOVETYPE_NONE))
		{
			glm::vec3 away = at - mid;
			away.z = 0.0f;
			glm::vec3 v0 = qbi::normalize (away) + (dir * 0.5f);
			glm::vec3 v1 = glm::vec3 (1.0f, 0.0f, 0.0f) * qc::crandom ();
			away = v0 + ((v1 + (glm::vec3 (0.0f, 1.0f, 0.0f) * qc::crandom ())) * 0.300000012f);
			away.z = 0.0f;
			away = qbi::normalize (away);
			v0 = away * pop;
			v0 = v0 * (0.349999994f + (qbi::random () * 0.200000003f));
			game::self ().set (&qfields::velocity,
			                   v0 + ((glm::vec3 (0.0f, 0.0f, 1.0f) * pop) *
			                         (0.850000024f + (qbi::random () * 0.300000012f))));
			// self.flags &= ~FL_ONGROUND;
			game::self ().set (&qfields::flags, (float)((int)E (G->self)->flags & (int)-513.0f));
		}
		bi::dprint (bi::sprintf (qstr::crate_s_at_v_box_v,
		                         E (G->self)->classname.bits (),
		                         E (G->self)->origin,
		                         E (G->self)->mins,
		                         E (G->self)->maxs,
		                         E (G->self)->model_scale + glm::vec3 (1.0f, 1.0f, 1.0f),
		                         E (G->self)->velocity));
	}
	G->self = Ent (oself);
}

// vr_crates.qc:937
void VR_Crate_Contents (Ent crate, glm::vec3 mid, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crate_Contents);
	int t1 = I (77518); // (read before written on a path: the VM's slot)
	glm::vec3 at = mid;
	at.z = E (crate)->absmin.z + 1.0f;
	// Generated crates use the existing saved contents field. An authored crate keeps its own contents.
	if (crate->contents == Str::engine ("vr_dynamite") || crate->contents == Str::engine ("vr_dynbundle"))
	{
		dynamite::supply (mid, crate->contents == Str::engine ("vr_dynbundle"));
		return;
	}
	if (QI (QCPP_SNE (E (crate)->contents, I (616))))
	{
		if (QI (QCPP_SNE (E (crate)->contents, qstr::none)))
		{
			int e = qc::VR_Tut_Make (E (crate)->contents, at, 0.0f, Str (QI (0.0f)), glm::vec3 (0.0f, 0.0f, 0.0f)).ofs ();
			if ((e != G->world.ofs ()) && QCPP_SNE (E (crate)->contents_name, I (616)))
			{
				// (what a GRABBED tip follows: vr_tips.qc)
				Ent (e).set (&qfields::targetname, E (crate)->contents_name);
			}
			bi::dprint (bi::sprintf (qstr::crate_holds_s_its_contents_s,
			                         E (crate)->contents.bits (),
			                         e == G->world.ofs () ? qstr::not_made.id () : qstr::empty.id ()));
		}
		return;
	}
	int player = bi::find (G->world, fld::classname, qstr::player).ofs ();
	float t0 = player != G->world.ofs ();
	if (QI (t0))
	{
		t1 = QI (qbi::random ());
		t1 = QI (QF (t1) < qbi::cvar_hget (G->cvarh_vr_crate_ammo));
	}
	if (t0 && QF (t1))
	{
		// (party-aware, as the monsters' drops: the player who broke it decides, else any player)
		const Ent breaker = qc::VR_Loot_Killer ();
		const auto usable = [breaker] (float wid) { return qc::VR_Loot_Eligible (breaker, wid, false); };
		float nails = usable (6.0f) || usable (7.0f); // WID_NAILGUN, WID_SUPER_NAILGUN
		float rockets = usable (8.0f) || usable (10.0f); // WID_GRENADE_LAUNCHER, WID_ROCKET_LAUNCHER
		float cells = usable (11.0f); // WID_LIGHTNING
		float pick = qbi::floor ((qbi::random () * (((1.0f + nails) + rockets) + cells)) * 0.999000013f);
		float kind = 0.0f;
		if ((pick > 0.0f) && nails)
		{
			kind = 1.0f;
			pick = pick + -1.0f;
		}
		if ((pick > 0.0f) && rockets)
		{
			kind = 2.0f;
			pick = pick + -1.0f;
		}
		if ((pick > 0.0f) && cells)
		{
			kind = 3.0f;
		}
		qc::VR_Crate_Item (at - glm::vec3 (6.0f, 0.0f, 0.0f), kind, mid, dir);
	}
	if (qbi::random () < qbi::cvar_hget (G->cvarh_vr_crate_health_box))
	{
		qc::VR_Crate_Item (at + glm::vec3 (6.0f, 0.0f, 0.0f), 4.0f, mid, dir);
	}
}

// vr_crates.qc:993
void VR_Crate_Break ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crate_Break);
	int crate = G->self.ofs ();
	glm::vec3 mid = (E (crate)->absmin + E (crate)->absmax) * 0.5f;
	glm::vec3 dir = glm::vec3 (0.0f, 0.0f, 0.0f);
	if ((G->damage_inflictor != G->world) && (G->damage_inflictor.ofs () != crate))
	{
		dir = qbi::normalize (mid - ((E (G->damage_inflictor)->absmin + E (G->damage_inflictor)->absmax) * 0.5f));
	}
	bi::dprint (bi::sprintf (qstr::crate_breaks_at_v_by_s, mid, E (G->damage_inflictor)->classname.bits ()));
	// (broken in a hand)
	qc::VR_Carry_Forget (Ent (crate));
	float k = qbi::floor (qbi::random () * 3.0f);
	int ternary = k < 1.0f ? qstr::vr_crate_break1_wav.id ()
	                       : (k < 2.0f ? qstr::vr_crate_break2_wav.id () : qstr::vr_crate_break3_wav.id ());
	qc::sound (Ent (crate),
	           qk::CHAN_AUTO,
	           Str (ternary),
	           qc::VR_Crate_Volume (1.0f, qbi::cvar_hget (G->cvarh_vr_crate_break_volume)),
	           qk::ATTN_NORM);
	bi::dprint (bi::sprintf (qstr::crate_break_sound_volume_2f_nl,
	                         qc::VR_Crate_Volume (1.0f, qbi::cvar_hget (G->cvarh_vr_crate_break_volume))));
	bi::particle2 (mid, dir, qk::QVR_PARTICLE_PRESET_WOODDUST, E (crate)->vr_cratekind == 2.0f ? 45.0f : 30.0f);
	Ent (crate).set (&qfields::takedamage, qk::DAMAGE_NO);
	Ent (crate).set (&qfields::th_die, game::Fn (fnum::SUB_Null));
	Ent (crate).set (&qfields::vr_blocksight, 0.0f);
	Ent (crate).set (&qfields::vr_rigid, 0.0f);
	Ent (crate).set (&qfields::movetype, qk::MOVETYPE_NONE);
	Ent (crate).set (&qfields::solid, qk::SOLID_NOT);
	Ent (crate).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	Ent (crate).set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	Ent (crate).set (&qfields::vr_spin, glm::vec3 (0.0f, 0.0f, 0.0f));
	Ent (crate).set (&qfields::model, G->string_null);
	Ent (crate).set (&qfields::modelindex, 0.0f);
	bi::setorigin (Ent (crate), E (crate)->origin);
	qc::VR_Crate_Pieces (Ent (crate), mid, dir);
	qc::VR_Crate_Contents (Ent (crate), mid, dir);
	if (QI (QCPP_SNE (E (crate)->target, I (616))))
	{
		G->activator = G->damage_attacker;
		// (a placed crate's "target": fired as it breaks)
		qc::SUB_UseTargets ();
	}
	Ent (crate).set (&qfields::vr_cratekind, 0.0f);
	Ent (crate).set (&qfields::classname, qstr::vr_crate_broken);
	Ent (crate).set (&qfields::think, game::Fn (fnum::SUB_Remove));
	Ent (crate).set (&qfields::nextthink, G->time + 0.100000001f);
}

// vr_crates.qc:1043
float VR_Crate_FullHealth (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crate_FullHealth);
	float size = bi::propvalue (e, qstr::size);
	if (size <= 0.0f)
	{
		size = 1.0f;
	}
	float t1 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_crate_health));
	float ternary = E (e)->vr_cratekind == 2.0f ? 1.60000002f : 1.0f;
	// A mapper's "vr_hpscale" on the crate: its health times that (vrtutorial's keycard crate, 0.7; 0 or none: 1).
	// (The field is the monsters' Monster Health mark; a crate is never FL_MONSTER, so it is free here.)
	if (E (e)->vr_hpscale > 0.0f)
	{
		ternary = ternary * E (e)->vr_hpscale;
	}
	return ((t1 * ternary) * size) * size;
}

// vr_crates.qc:1054
void VR_Crate_Setup (Ent e, float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crate_Setup);
	float ternary;
	e.set (&qfields::classname, qstr::vr_crate);
	e.set (&qfields::vr_cratekind, kind);
	e.set (&qfields::vr_blocksight, 1.0f);
	// (handtouch, VR_Carry_Setup, MOVETYPE_TOSS, SOLID_BBOX, vr_rigid 2, carry_solid, carry_rigid: the solid props' one)
	qc::VR_SolidProp_Setup (e);
	e.set (&qfields::vr_impact, game::Fn (fnum::VR_Crate_Impact));
	e.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	float h = qc::VR_Crate_FullHealth (e);
	e.set (&qfields::health, qbi::max_ (1.0f, h));
	e.set (&qfields::max_health, E (e)->health);
	// e.takedamage = h > 0 ? DAMAGE_AIM : DAMAGE_NO;
	if (h > 0.0f)
	{
		ternary = qk::DAMAGE_AIM;
	}
	else
	{
		ternary = 0.0f;
	}
	e.set (&qfields::takedamage, ternary);
	e.set (&qfields::th_die, game::Fn (fnum::VR_Crate_Break));
	e.set (&qfields::th_pain, game::Fn (fnum::VR_Crate_Pain));
	// (linked as solid)
	bi::setorigin (e, E (e)->origin);
}

/*QUAKED vr_crate (0.6 0.45 0.25) (-16 -16 0) (16 16 32) LARGE
Quake VR: a wooden crate, placed by hand: a heavy physics prop (pushed, tipped, stacked, stood on, carried by hand) that
breaks into light pieces when shot, struck, blown up or hit hard, sometimes holding a small box of ammo or health
(Crates' settings), and hides the player from monsters behind it. Small: 32 units a side; LARGE: 40 x 40 x 48. "angle":
its yaw; "skin": 0 pine, 1 brown, 2 weathered. It rests on whatever is below its origin (within 128 units). Placed whatever
Crates' options are. "contents": what it holds instead of the random box (a classname, as func_vr_restock's: item_key1,
item_health...; "none": nothing); "contents_name": the targetname given to what it holds (a GRABBED func_vr_tip's
target: a tip on it once a hand takes it); "target": fired as it breaks (the activator: what broke it); "vr_hpscale": its
health times this (0.7: 70% of a crate's; none: as Crates' settings make it).
*/
// vr_crates.qc:1086
void vr_crate ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_crate);
	const Ent self = game::self ();
	float ternary;
	int ternary_77501;
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = 1.0f;
	}
	float kind = ternary;
	// (precached: VR_Crates_Precache)
	if (kind == 2.0f)
	{
		ternary_77501 = qstr::progs_vr_crate2_mdl.id ();
	}
	else
	{
		ternary_77501 = qstr::progs_vr_crate1_mdl.id ();
	}
	bi::setmodel (G->self, Str (ternary_77501));
	if (!QI (bi::crateplace (G->self)))
	{
		bi::remove (G->self);
		return;
	}
	// (what its "contents" names: vr_tutorial.qc)
	qc::VR_Tut_Precache (self->contents, Str (QI (0.0f)));
	qc::VR_Crate_Setup (G->self, kind);
}

/*QUAKED vr_barrel (0.6 0.45 0.25) (-11 -11 -16) (11 11 16) LYING
Quake VR: a wooden barrel, placed by hand (vrstart's, by the pier and the pavilion): a crate in all but its shape (a
heavy physics prop: pushed, tipped, rolled, stood on, carried by hand; broken into boards by shots, blows, explosions
and hard hits, sometimes holding a small box of ammo or health; it hides the player from monsters behind it). 22 units
across, 32 high; its origin is its middle. "angle": its yaw; "skin": 0 pine, 1 brown, 2 weathered; LYING: on its side
(along its yaw's left). It rests on whatever is below its origin (within 128 units). Placed whatever Crates' options are.
*/
// vr_crates.qc:1106
void vr_barrel (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_barrel);
	// (precached: VR_Crates_Precache)
	bi::setmodel (self, qstr::progs_vr_barrel_mdl);
	glm::vec3 half = glm::vec3 (11.5f, 11.5f, 16.0f);
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		QSETF (self, fld::angles_z, 142680, 90.0f);
		// (any yaw: the lying barrel's box round it, the physics' shape is the model's)
		half = glm::vec3 (16.0f, 16.0f, 11.5f);
	}
	// (nomonsters)
	bi::traceline (self->origin + glm::vec3 (0.0f, 0.0f, 1.0f), self->origin - glm::vec3 (0.0f, 0.0f, 128.0f), 1.0f, self);
	if ((G->trace_fraction < 1.0f) && (!G->trace_startsolid))
	{
		QSETF (self, fld::origin_z, 142698, (G->trace_endpos.z + half.z) + 0.0199999996f);
	}
	bi::setsize (self, -1.0f * half, half);
	bi::setorigin (self, self->origin);
	self.set (&qfields::flags, (float)((int)self->flags | (int)qk::FL_ONGROUND));
	self.set (&qfields::groundentity, G->world);
	// (a small crate's health, pieces and sounds)
	qc::VR_Crate_Setup (self, 1.0f);
}

// vr_crates.qc:1128
void VR_Crates_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crates_Frame);
	if (G->vr_crates_done != 0.0f)
	{
		return;
	}
	G->vr_crates_done = 1.0f;
	if (G->spawnServerFromSaveFile != 0.0f)
	{
		// a saved game: its entities replace these
		return;
	}
	float n = bi::crateplan ();
	const auto supplies = G->deathmatch || qbi::cvar_hget (G->cvarh_vr_run_meleeonly)
	                          ? qvr::crates::Supplies {}
	                          : qvr::crates::supplies (qvr::ServerCtx {});
	float i = 0.0f;
	while (frame.turn () && (i < n))
	{
		int e = bi::spawn ().ofs ();
		bi::cratemodel (i);
		bi::setmodel (Ent (e), Str (QI (F (OFS_RETURN))));
		// its skin, turn, place and box
		float kind = bi::crateput (Ent (e), i);
		if (!QI (kind))
		{
			bi::remove (Ent (e));
		}
		else
		{
			qc::VR_Crate_Setup (Ent (e), kind);
			// (a stack's top comes after the crate under it)
			qc::VR_Crowbar_OnCrate (Ent (e), i);
			// (vr_crate_flaregun; after the crowbar: it lies beside one there)
			qc::VR_FlareGun_OnCrate (Ent (e), i);
			if (const auto loot = supplies.inCrate (static_cast<int> (i)); loot != qvr::crates::Supply::None)
				Ent (e).set (&qfields::contents,
				             Str::engine (loot == qvr::crates::Supply::Bundle ? "vr_dynbundle" : "vr_dynamite"));
		}
		i = i + 1.0f;
	}
	for (const auto& spot : supplies.loose)
		dynamite::supply (spot.at, spot.kind == qvr::crates::Supply::Bundle);
	if (qbi::cvar_hget (G->cvarh_developer))
		Con_Printf ("campaign supplies: %d loose, %d in crates\n",
		            static_cast<int> (supplies.loose.size ()),
		            static_cast<int> (supplies.crates.size ()));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
