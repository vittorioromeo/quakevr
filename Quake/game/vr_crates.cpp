// vr_crates.cpp -- the game code of QuakeC's vr_crates.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int angles_z = 21;
constexpr int origin_z = 12;
} // namespace fld
namespace qb
{
} // namespace qb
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
	// vr_crates_done = FALSE;
	G->vr_crates_done = G->cVR_OffHand;
	// precache_model("progs/vr_crate1.mdl");
	bi::precache_model (qstr::progs_vr_crate1_mdl);
	// precache_model("progs/vr_crate2.mdl");
	bi::precache_model (qstr::progs_vr_crate2_mdl);
	// precache_model("progs/vr_barrel.mdl");
	bi::precache_model (qstr::progs_vr_barrel_mdl);
	// precache_model("progs/vr_plank1.mdl");
	bi::precache_model (qstr::progs_vr_plank1_mdl);
	// precache_model("progs/vr_plank2.mdl");
	bi::precache_model (qstr::progs_vr_plank2_mdl);
	// precache_model("progs/vr_plank3.mdl");
	bi::precache_model (qstr::progs_vr_plank3_mdl);
	// precache_model("progs/vr_plank4.mdl");
	bi::precache_model (qstr::progs_vr_plank4_mdl);
	// precache_sound("vr/crate_break1.wav");
	bi::precache_sound (qstr::vr_crate_break1_wav);
	// precache_sound("vr/crate_break2.wav");
	bi::precache_sound (qstr::vr_crate_break2_wav);
	// precache_sound("vr/crate_break3.wav");
	bi::precache_sound (qstr::vr_crate_break3_wav);
	// precache_sound("vr/crate_hit1.wav");
	bi::precache_sound (qstr::vr_crate_hit1_wav);
	// precache_sound("vr/crate_hit2.wav");
	bi::precache_sound (qstr::vr_crate_hit2_wav);
	// precache_sound("vr/crate_hit3.wav");
	bi::precache_sound (qstr::vr_crate_hit3_wav);
	// precache_sound("vr/crate_dust1.wav");
	bi::precache_sound (qstr::vr_crate_dust1_wav);
	// precache_sound("vr/crate_dust2.wav");
	bi::precache_sound (qstr::vr_crate_dust2_wav);
	// precache_sound("vr/phys/wood_m1.wav");
	bi::precache_sound (qstr::vr_phys_wood_m1_wav);
	// precache_sound("vr/phys/wood_m2.wav");
	bi::precache_sound (qstr::vr_phys_wood_m2_wav);
	// precache_sound("vr/phys/wood_m3.wav");
	bi::precache_sound (qstr::vr_phys_wood_m3_wav);
	// precache_sound("vr/phys/wood_m4.wav");
	bi::precache_sound (qstr::vr_phys_wood_m4_wav);
	// precache_sound("vr/phys/metal_h1.wav"); // (an explosive box struck: VR_Metal_Sound)
	bi::precache_sound (qstr::vr_phys_metal_h1_wav);
	// precache_sound("vr/phys/metal_h2.wav");
	bi::precache_sound (qstr::vr_phys_metal_h2_wav);
	// precache_sound("vr/phys/metal_h3.wav");
	bi::precache_sound (qstr::vr_phys_metal_h3_wav);
	// precache_sound("vr/phys/metal_h4.wav");
	bi::precache_sound (qstr::vr_phys_metal_h4_wav);
	// precache_model("maps/b_shell0.bsp");
	bi::precache_model (qstr::maps_b_shell0_bsp);
	// precache_model("maps/b_nail0.bsp");
	bi::precache_model (qstr::maps_b_nail0_bsp);
	// precache_model("maps/b_rock0.bsp");
	bi::precache_model (qstr::maps_b_rock0_bsp);
	// precache_model("maps/b_batt0.bsp");
	bi::precache_model (qstr::maps_b_batt0_bsp);
	// precache_model("maps/b_bh10.bsp");
	bi::precache_model (qstr::maps_b_bh10_bsp);
	// precache_sound("weapons/lock4.wav");
	bi::precache_sound (qstr::weapons_lock4_wav);
	// precache_sound("items/r_item1.wav");
	bi::precache_sound (qstr::items_r_item1_wav);
	// };
}

// vr_crates.qc:78
float VR_Crate_Is (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crate_Is);
	float t1 = F (80421); // (read before written on a path: the VM's slot)
	float t0;
	// return e.vr_cratekind == 1 || e.vr_cratekind == 2;
	t0 = E (e)->vr_cratekind == 1.0f;
	if (!QI (t0))
	{
		t1 = E (e)->vr_cratekind == 2.0f;
	}
	return t0 || t1;
}

// vr_crates.qc:84
float VR_CratePiece_Is (Ent e)
{
	const FnFrame frame (fnum::VR_CratePiece_Is);
	// return e.vr_cratekind == 3;
	return E (e)->vr_cratekind == 3.0f;
}

// vr_crates.qc:93
float VR_Prop_Metal (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Prop_Metal);
	int t1 = I (80421); // (read before written on a path: the VM's slot)
	int t0;
	// The expansions' explosive boxes: the rerelease's brush box (func_explode: Dimensions of the Past, Dimension of the
	// Machine) and Arcane Dimensions' (ad_misc_explobox*: its explobox class).
	if (E (e)->th_die == G->MG_func_explode_die || (G->ad_CT_EXPLO_BOX != 0.0f && E (e)->ad_classtype == G->ad_CT_EXPLO_BOX))
	{
		return 1.0f;
	}
	// return e.th_die == barrel_explode || e.classname == "explo_box" || e.classname == "misc_explobox" ||
	t0 = QI (E (e)->th_die == G->barrel_explode);
	if (!t0)
	{
		t1 = QI (QCPP_SEQ (E (e)->classname, qstr::explo_box));
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		t1 = QI (QCPP_SEQ (E (e)->classname, qstr::misc_explobox));
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		// e.classname == "misc_explobox2" ||
		t1 = QI (QCPP_SEQ (E (e)->classname, qstr::misc_explobox2));
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		// e.classname == "vr_fueltank" || e.classname == "vr_fueltank_worn"; // (the flamethrowers' tanks: never blood)
		t1 = QI (QCPP_SEQ (E (e)->classname, qstr::vr_fueltank));
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		t1 = QI (QCPP_SEQ (E (e)->classname, qstr::vr_fueltank_worn));
	}
	return QF (t0) || QF (t1);
}

// vr_crates.qc:103
float VR_Crate_Wooden (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crate_Wooden);
	float t1 = F (80421); // (read before written on a path: the VM's slot)
	float t0;
	// if(VR_Prop_Metal(e))
	t0 = qc::VR_Prop_Metal (e) != 0.0f;
	if (QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// return e.vr_cratekind > 0 || e.vr_blocksight > 0 || e.classname == "vr_crate_broken" || e.classname == "vr_crate_piece" ||
	t0 = E (e)->vr_cratekind > 0.0f;
	if (!QI (t0))
	{
		t1 = E (e)->vr_blocksight > 0.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = QCPP_SEQ (E (e)->classname, qstr::vr_crate_broken);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = QCPP_SEQ (E (e)->classname, qstr::vr_crate_piece);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// e.classname == "vr_crate_piece_gone" || e.classname == "func_vr_target"; // (a target board: vr_tutorial.qc)
		t1 = QCPP_SEQ (E (e)->classname, qstr::vr_crate_piece_gone);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = QCPP_SEQ (E (e)->classname, qstr::func_vr_target);
	}
	return t0 || t1;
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
	float t1 = F (80421); // (read before written on a path: the VM's slot)
	float t0;
	// if(e == world) { return FALSE; }
	if (e == G->world)
	{
		return 0.0f;
	}
	// if(e.classname == "vr_pole_solid") { return e.rope_style >= 1; } // (ropes8a: a metal pole)
	if (QCPP_SEQ (E (e)->classname, qstr::vr_pole_solid))
	{
		return E (e)->rope_style >= 1.0f;
	}
	// if(VR_Rope_IsChain(e)) { return TRUE; } // (ropes8c: a chain's links)
	t0 = qc::VR_Rope_IsChain (e) != 0.0f;
	if (QI (t0))
	{
		return G->TRUE_;
	}
	// if(VR_Prop_Metal(e)) { return TRUE; }
	t0 = qc::VR_Prop_Metal (e) != 0.0f;
	if (QI (t0))
	{
		return G->TRUE_;
	}
	// if(VR_Crate_Wooden(e)) { return FALSE; }
	t0 = qc::VR_Crate_Wooden (e) != 0.0f;
	if (QI (t0))
	{
		return 0.0f;
	}
	// (sysdmg, systems audit A top 6: an AD func_breakable is metal only when AD made it metal; its wood, glass, stone
	// first: VR_AD_BreakMaterial)
	if (qc::AD_BreakKind (e) != 0.0f)
	{
		return VR_AD_BreakMaterial (e) == 3.0f ? G->TRUE_ : 0.0f;
	}
	// return e.solid == SOLID_BSP || substring(e.model, 0, 1) == "*" ||
	t0 = E (e)->solid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	if (!QI (t0))
	{
		t1 = QCPP_SEQ (bi::substring (E (e)->model, 0.0f, 1.0f).id (), qstr::star);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// e.classname == "trigger_multiple" || e.classname == "trigger_once" || e.classname == "trigger_secret";
		t1 = QCPP_SEQ (E (e)->classname, qstr::trigger_multiple);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = QCPP_SEQ (E (e)->classname, qstr::trigger_once);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = QCPP_SEQ (E (e)->classname, qstr::trigger_secret);
	}
	return t0 || t1;
}

// vr_crates.qc:140
float VR_Hit_Armoured (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_Armoured);
	float t0, t1;
	int c;
	// string c = e.classname;
	c = E (e)->classname.id ();
	// return c == "monster_knight" || c == "monster_hell_knight" || c == "monster_enforcer" || c == "monster_ranged_knight" ||
	t0 = QCPP_SEQ (c, qstr::monster_knight) || QCPP_SEQ (c, qstr::monster_hell_knight);
	t0 = t0 || QCPP_SEQ (c, qstr::monster_enforcer);
	t1 = QCPP_SEQ (c, qstr::monster_ranged_knight);
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// (e.vr_ad_mon & VR_ADM_ARMOUR) || // AD support: AD's monsters in plate (vr_ad_monsters.qc)
		t1 = (float)((int)E (e)->vr_ad_mon & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// e.vr_ar_mask != 0; // anyone wearing plates (vr_agarmor.qc; an armoured grunt clangs)
		t1 = E (e)->vr_ar_mask != 0.0f;
	}
	return t0 || t1;
}

// vr_crates.qc:151
float VR_MaterialOf (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MaterialOf);
	float ternary, t0;
	// if(VR_WallTorch_IsTorch(e)) { return VR_MAT_TORCH; } // (the identity survives being knocked off by the hit)
	t0 = qc::VR_WallTorch_IsTorch (e) != 0.0f;
	if (QI (t0))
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
	t0 = qc::VR_Rope_IsChain (e) != 0.0f;
	if (QI (t0))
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
	t0 = qc::VR_Hit_Metal (e) != 0.0f;
	if (QI (t0))
	{
		return 3.0f;
	}
	// if(VR_Crate_Wooden(e)) { return VR_MAT_WOOD; }
	t0 = qc::VR_Crate_Wooden (e) != 0.0f;
	if (QI (t0))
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
	t0 = qc::VR_Hit_Armoured (e) != 0.0f;
	if (QI (t0))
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
	float t0;
	int s, ternary;
	// impact(m, xKind, org, dir, amount);
	bi::impact (m, xKind, org, dir, amount);
	// string s = "";
	s = qstr::empty.id ();
	// if(time > vr_metal_soundtime)
	// (sysaudit2: per thing hit: VR_ImpactSound_Due; vr_metal_soundtime still the last sound's time)
	if (qc::VR_ImpactSound_Due (xTarg, 0.0f) != 0.0f)
	{
		// s = impactsound(m, xKind, VR_IMPACT_SOUND);
		s = bi::impactsound (m, xKind, 0.0f).id ();
		// if(s != "")
		if (QI (QCPP_SNE (s, qstr::empty)))
		{
			// vr_metal_soundtime = time;
			G->vr_metal_soundtime = G->time;
			qc::VR_ImpactSound_Due (xTarg, 1.0f);
			// sound(xTarg, CHAN_AUTO, s, 0.8, ATTN_NORM);
			qc::sound (xTarg, G->cVR_OffHand, Str (s), 0.800000012f, G->TRUE_);
		}
		// if(VR_Mat_Is(m, VR_MATP_SPARKS) && xKind != VR_HIT_SAW)
	}
	t0 = qc::VR_Mat_Is (m, 32.0f);
	if (t0 && (xKind != 8.0f))
	{
		// vr_metal_hits++;
		G->vr_metal_hits = G->vr_metal_hits + 1.0f;
		// dprint(sprintf("hit: %s is metal: sparks at %v%s%s\n", xTarg.classname, org, s != "" ? ", sound " : "", s));
		if (QI (QCPP_SNE (s, qstr::empty)))
		{
			ternary = qstr::sound.id ();
		}
		else
		{
			ternary = qstr::empty.id ();
		}
		bi::dprint (bi::sprintf (qstr::hit_s_is_metal_sparks_at, E (xTarg)->classname.bits (), org, ternary, s));
		// };
		return;
	}
	// else if(VR_Mat_Is(m, VR_MATP_SPLINTERS))
	t0 = qc::VR_Mat_Is (m, 16.0f) != 0.0f;
	if (QI (t0))
	{
		// vr_splinters_sent++;
		G->vr_splinters_sent = G->vr_splinters_sent + 1.0f;
		// dprint(sprintf("hit: %s is wood: splinters at %v\n", xTarg.classname, org));
		bi::dprint (bi::sprintf (qstr::hit_s_is_wood_splinters_at, E (xTarg)->classname.bits (), org));
		// };
		return;
	}
	// else if(VR_Material_Fleshy(m))
	t0 = qc::VR_Material_Fleshy (m) != 0.0f;
	if (QI (t0))
	{
		// vr_blood_sent++;
		G->vr_blood_sent = G->vr_blood_sent + 1.0f;
	}
	// };
}

// vr_crates.qc:204
Str VR_Melee_HitSoundOn (Ent self, Ent xTarg, Str xSound, float xBlade)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_HitSoundOn);
	float blade, ternary;
	int s;
	bool t0;
	// if(VR_Hit_Metal(xTarg))
	t0 = qc::VR_Hit_Metal (xTarg) != 0.0f;
	if (t0)
	{
		// float blade = xBlade && !vr_melee_blunt;
		blade = xBlade && (!G->vr_melee_blunt);
		// string s = impactsound(VR_MAT_METAL, VR_Hit_BlowKind(self, self, blade ? VR_HIT_BLADE : VR_HIT_BASH), VR_IMPACT_SOUND);
		if (blade != 0.0f)
		{
			ternary = 6.0f;
		}
		else
		{
			ternary = 9.0f;
		}
		F (OFS_RETURN) = qc::VR_Hit_BlowKind (self, self, ternary);
		s = bi::impactsound (3.0f, F (OFS_RETURN), 0.0f).id ();
		// dprint(sprintf("melee sound: %s on metal (%s)\n", s, xTarg.classname));
		bi::dprint (bi::sprintf (qstr::melee_sound_s_on_metal_s, s, E (xTarg)->classname.bits ()));
		// return s;
		return Str (s);
	}
	// return VR_Melee_HitSound(xSound);
	return qc::VR_Melee_HitSound (xSound);
}

// vr_crates.qc:224
void VR_Blunt_HitLayer (Ent xFrom, float xChan, Ent xTarg)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Blunt_HitLayer);
	float vol, m, ternary, ternary_77507;
	int s, s2, ternary_77508;
	// float vol = min(1, cvar_hget(cvarh_vr_snd_hit_layer));
	vol = qbi::min_ (1.0f, qbi::cvar_hget (G->cvarh_vr_snd_hit_layer));
	// if(vol <= 0 || (xTarg != world && VR_Hit_Metal(xTarg)))
	if (vol <= 0.0f || (xTarg != G->world && qc::VR_Hit_Metal (xTarg)))
	{
		// return;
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
	m = ternary;
	// string s = impactsound(m, VR_HIT_BLOW, VR_IMPACT_LAYER);
	s = bi::impactsound (m, 5.0f, 1.0f).id ();
	// string s2 = impactsound(m, VR_HIT_BLOW, VR_IMPACT_OVER);
	s2 = bi::impactsound (m, 5.0f, 2.0f).id ();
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
	// if(s2 != "")
	if (QI (QCPP_SNE (s2, qstr::empty)))
	{
		// VR_SoundVaried(xFrom, xChan, s2, vol, ATTN_NORM);
		qc::VR_SoundVaried (xFrom, xChan, Str (s2), vol, G->TRUE_);
		// vol = vol * 0.5;
		vol = vol * 0.5f;
	}
	// VR_SoundVaried(xFrom, xChan, s, vol, ATTN_NORM);
	qc::VR_SoundVaried (xFrom, xChan, Str (s), vol, G->TRUE_);
	// dprint(sprintf("blunt hit layer: %s%s%s on %s\n", s, s2 != "" ? " + " : "", s2, xTarg.classname));
	if (QI (QCPP_SNE (s2, qstr::empty)))
	{
		ternary_77508 = qstr::space_plus_space.id ();
	}
	else
	{
		ternary_77508 = qstr::empty.id ();
	}
	bi::dprint (bi::sprintf (qstr::blunt_hit_layer_s_s_s, s, ternary_77508, s2, E (xTarg)->classname.bits ()));
	// };
}

// vr_crates.qc:253
void VR_HitBlood (Ent targ, glm::vec3 org, glm::vec3 vel, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HitBlood);
	float m, bleed, t0;
	// float m = VR_MaterialOf(targ);
	m = qc::VR_MaterialOf (targ);
	// float bleed = 1;
	bleed = 1.0f;
	// if(VR_Material_Fleshy(m))
	t0 = qc::VR_Material_Fleshy (m) != 0.0f;
	if (QI (t0))
	{
		// bleed = VR_AgArmor_HitFx(targ, org, vel, damage);
		bleed = qc::VR_AgArmor_HitFx (targ, org, vel, damage);
	}
	// if(bleed > 0)
	if (bleed > 0.0f)
	{
		// VR_ImpactFx(m, VR_HIT_BLOW, targ, org, vel, damage * bleed);
		qc::VR_ImpactFx (m, 5.0f, targ, org, vel, damage * bleed);
	}
	// };
}

// vr_crates.qc:272
float VR_HitNonFlesh (Ent targ, glm::vec3 org, glm::vec3 dir, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HitNonFlesh);
	float m, t0, t1, t2;
	glm::vec3 back, v0, v1;
	// float m = VR_MaterialOf(targ);
	m = qc::VR_MaterialOf (targ);
	// if(m == VR_MAT_TORCH)
	if (m == 7.0f)
	{
		// return TRUE; // (its row: nothing)
		return G->TRUE_;
	}
	// vector back = normalize(-dir) * 60 + [crandom() * 20, crandom() * 20, random() * 20];
	v0 = qbi::normalize (glm::vec3 (0.0f, 0.0f, 0.0f) - dir) * 60.0f;
	t0 = qc::crandom () * 20.0f;
	t1 = qc::crandom () * 20.0f;
	t2 = qbi::random () * 20.0f;
	v1.x = t0;
	v1.y = t1;
	v1.z = t2;
	back = v0 + v1;
	// if(VR_Material_Fleshy(m))
	t0 = qc::VR_Material_Fleshy (m) != 0.0f;
	if (QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// VR_ImpactFx(m, VR_HIT_PELLET, targ, org, back, damage);
	qc::VR_ImpactFx (m, 4.0f, targ, org, back, damage);
	// return TRUE;
	return G->TRUE_;
}

// vr_crates.qc:290
void VR_HitBloodSplash (Ent targ, glm::vec3 org, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HitBloodSplash);
	float m, bleed, t0;
	// float m = VR_MaterialOf(targ);
	m = qc::VR_MaterialOf (targ);
	// float bleed = 1;
	bleed = 1.0f;
	// if(VR_Material_Fleshy(m))
	t0 = qc::VR_Material_Fleshy (m) != 0.0f;
	if (QI (t0))
	{
		// bleed = VR_AgArmor_HitFx(targ, org, '0 0 0', damage);
		bleed = qc::VR_AgArmor_HitFx (targ, org, glm::vec3 (0.0f, 0.0f, 0.0f), damage);
	}
	// if(bleed > 0)
	if (bleed > 0.0f)
	{
		// VR_ImpactFx(m, VR_HIT_SPLASH, targ, org, '0 0 0', damage * bleed);
		qc::VR_ImpactFx (m, 7.0f, targ, org, glm::vec3 (0.0f, 0.0f, 0.0f), damage * bleed);
	}
	// };
}

// vr_crates.qc:310
float VR_Crate_HidesFrom (Ent xLooker, Ent xTarget, glm::vec3 xEye)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crate_HidesFrom);
	float t1 = F (80421); // (read before written on a path: the VM's slot)
	float t0;
	int blocker;
	glm::vec3 at;
	// if(!cvar_hget(cvarh_vr_crate_sight))
	t0 = qbi::cvar_hget (G->cvarh_vr_crate_sight);
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// vector at = xTarget.origin + xTarget.view_ofs;
	at = E (xTarget)->origin + E (xTarget)->view_ofs;
	// if(xTarget.classname == "player")
	if (QCPP_SEQ (E (xTarget)->classname, qstr::player))
	{
		// if(xTarget.mainhand_held.vr_blocksight || xTarget.offhand_held.vr_blocksight)
		t0 = E (E (xTarget)->mainhand_held)->vr_blocksight;
		t1 = t0 != 0.0f;
		if (!QI (t1))
		{
			t1 = E (E (xTarget)->offhand_held)->vr_blocksight;
		}
		if (t0 || t1)
		{
			// return FALSE;
			return 0.0f;
		}
		// at = VRGetHeadPos(xTarget);
		at = qc::VRGetHeadPos (xTarget);
	}
	// entity blocker = sightblocked(xEye, at, xLooker, xTarget);
	blocker = bi::sightblocked (xEye, at, xLooker, xTarget).ofs ();
	// if(blocker == world)
	if (blocker == G->world.ofs ())
	{
		// if(cvar_hget(cvarh_vr_debug_crates) >= 2 && xTarget.classname == "player")
		if (qbi::cvar_hget (G->cvarh_vr_debug_crates) >= 2.0f && QCPP_SEQ (E (xTarget)->classname, qstr::player))
		{
			// dprint(sprintf("crates: %s sees %s (nothing in the way)\n", xLooker.classname, xTarget.netname));
			bi::dprint (
			    bi::sprintf (qstr::crates_s_sees_s_nothing_in, E (xLooker)->classname.bits (), E (xTarget)->netname.bits ()));
		}
		// return FALSE;
		return 0.0f;
	}
	// if(cvar_hget(cvarh_vr_debug_crates) && xTarget.classname == "player")
	t0 = qbi::cvar_hget (G->cvarh_vr_debug_crates);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = QCPP_SEQ (E (xTarget)->classname, qstr::player);
	}
	if (t0 && t1)
	{
		// blocker.origin));
		bi::dprint (bi::sprintf (qstr::crates_s_can_t_see_s,
		                         E (xLooker)->classname.bits (),
		                         E (xTarget)->netname.bits (),
		                         E (blocker)->classname.bits (),
		                         E (blocker)->origin));
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_crates.qc:350
void VR_SolidProp_Impact (float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SolidProp_Impact);
	float approach, speed, dmg, ternary_77505, t0, t2;
	int t1 = I (77510); // (read before written on a path: the VM's slot)
	int thrower, ternary;
	// float approach = xSpeed * VRMetersToUnits();
	approach = xSpeed * qc::VRMetersToUnits ();
	// VR_Prop_Flung(approach, approach - vlen(other.velocity), FALSE);
	t0 = approach - qbi::vlen (E (G->other)->velocity);
	qc::VR_Prop_Flung (approach, t0, G->cVR_OffHand);
	// entity thrower = VR_Throw_Thrower(self); // (its owner; past vr_throw_self_grace the player who threw it)
	thrower = qc::VR_Throw_Thrower (G->self).ofs ();
	// if(self.throwhit == QVR_THROWHIT_NEVER_HIT && thrower.classname == "player")
	t0 = E (G->self)->throwhit == G->cVR_OffHand;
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
		// float speed = max(vlen(self.velocity), xSpeed * VRMetersToUnits());
		t0 = qbi::vlen (E (G->self)->velocity);
		t1 = QI (xSpeed * qc::VRMetersToUnits ());
		speed = qbi::max_ (t0, QF (t1));
		// if(time - self.carry_thrown > VR_THROWN_BOX_TIME || speed < VR_Thrown_HitSpeed(self))
		t0 = (G->time - E (G->self)->carry_thrown) > G->VR_ATT_DAGGER_;
		if (!QI (t0))
		{
			t1 = QI (speed < qc::VR_Thrown_HitSpeed (G->self));
		}
		if (t0 || QF (t1))
		{
			// if(cvar_hget(cvarh_developer))
			t0 = qbi::cvar_hget (G->cvarh_developer) != 0.0f;
			if (QI (t0))
			{
				// self.classname, other == world ? "the level" : other.classname, speed / VRMetersToUnits(),
				if (G->other == G->world)
				{
					ternary = qstr::the_level.id ();
				}
				else
				{
					ternary = E (G->other)->classname.id ();
				}
				t0 = speed / qc::VRMetersToUnits ();
				// time - self.carry_thrown, VR_Thrown_HitSpeed(self) / VRMetersToUnits()));
				t1 = QI (G->time - E (G->self)->carry_thrown);
				t2 = qc::VR_Thrown_HitSpeed (G->self);
				t2 = t2 / qc::VRMetersToUnits ();
				bi::dprint (bi::sprintf (qstr::s_met_s_at_1f_m, E (G->self)->classname.bits (), ternary, t0, t1, t2));
			}
			// self.throwhit = QVR_THROWHIT_HIT;
			game::self ().set (&qfields::throwhit, G->TRUE_);
			// self.owner = world; // the throw is over: no longer the thrower's (his traces pass his own missiles)
			game::self ().set (&qfields::owner, G->world);
			// else if(other != world && other.takedamage && other != self.owner)
		}
		else
		{
			t1 = QI (E (G->other)->takedamage);
			t0 = (G->other != G->world) && QF (t1);
			if (QI (t0))
			{
				t1 = QI (G->other != E (G->self)->owner);
			}
			if (t0 && QF (t1))
			{
				// self.throwhit = QVR_THROWHIT_HIT;
				game::self ().set (&qfields::throwhit, G->TRUE_);
				// float dmg = VR_Thrown_Damage(self, speed);
				dmg = qc::VR_Thrown_Damage (G->self, speed);
				// other.classname, speed, xSpeed, dmg, self.vr_throw_2h ? 2 : 1, VR_Thrown_2hMult(self)));
				if (E (G->self)->vr_throw_2h != 0.0f)
				{
					ternary_77505 = 2.0f;
				}
				else
				{
					ternary_77505 = 1.0f;
				}
				F (OFS_RETURN) = qc::VR_Thrown_2hMult (G->self);
				bi::dprint (bi::sprintf (qstr::s_thrown_into_s_at_1f,
				                         E (G->self)->classname.bits (),
				                         E (G->other)->classname.bits (),
				                         speed,
				                         xSpeed,
				                         dmg,
				                         ternary_77505,
				                         F (OFS_RETURN)));
				// systhrow (sysauditB top 3): the one strike, a thrown weapon's too (vr_carry.cpp VR_Thrown_Strike): the
				// zone (a brick to the head), the material (no blood from a crate), the sound, dismember and decap, and a
				// stagger by its momentum (a thrown prop never staggered)
				qc::VR_Thrown_Strike (G->self, G->other, Ent (thrower), dmg, 9.0f, qc::VR_Thrown_Mass (G->self), speed); // VR_HIT_BASH
				// self.vr_fling_hit = time; // (not hit again as a flung prop as it bounces off: VR_FLING_REHIT)
				game::self ().set (&qfields::vr_fling_hit, G->time);
				// self.owner = world; // (as above)
				game::self ().set (&qfields::owner, G->world);
				// self.vr_throw_self = 0;
				game::self ().set (&qfields::vr_throw_self, 0.0f);
			}
			// if(self.throwhit != QVR_THROWHIT_NEVER_HIT && self.carry_player == world && self.owner.classname == "player")
		}
	}
	t0 = E (G->self)->throwhit != G->cVR_OffHand;
	if (QI (t0))
	{
		t1 = QI (E (G->self)->carry_player == G->world);
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (QCPP_SEQ (E (E (G->self)->owner)->classname, qstr::player));
	}
	if (t0 && QF (t1))
	{
		// self.owner = world;
		game::self ().set (&qfields::owner, G->world);
	}
	// };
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
	e.set (&qfields::handtouch, G->SUB_Null); // nothing to take (VR_Carry_Setup keeps it as carry_use)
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
	e.set (&qfields::solid, G->AID_LAVA_NAILS_); // SOLID_NOT_BUT_TOUCHABLE
	// FL_FORCEGRABBABLE | FL_EASYHANDTOUCH
	e.set (&qfields::flags,
	       (float)((int)(float)((int)E (e)->flags | (int)G->FL_FORCEGRABBABLE_) |
	               (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_));
	e.set (&qfields::handtouch, G->SUB_Null); // nothing to take (VR_Carry_Setup keeps it as carry_use)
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
		e.set (&qfields::vr_impact, G->VR_SolidProp_Impact);
	}
	else
	{
		qc::VR_LightProp_Setup (e);
		e.set (&qfields::touch, G->forcegrabbable_touch);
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
	const bool breakable = kind != 0.0f && kind != 1.0f && kind != G->VR_ATT_DAGGER_; // (NONE, GIB, PIECE)
	return breakable && qc::VR_Thrown_Mass (e) >= qbi::cvar_hget (G->cvarh_vr_prop_impact_min_mass);
}
} // namespace

// vr_crates.qc:417
void VR_Crate_SlamFrame (Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crate_SlamFrame);
	float t4 = F (80421); // (read before written on a path: the VM's slot)
	float m2u, speed, need, dmg, t0;
	int struck, ternary, ternary_77515, crate;
	glm::vec3 mid, head, vel, v4, v12;
	// if(!cvar_hget(cvarh_vr_carry_slam) || !VR_Crate_Is(xBox) || xBox.takedamage == DAMAGE_NO || xBox.health <= 0)
	t0 = !qbi::cvar_hget (G->cvarh_vr_carry_slam);
	if (!QI (t0))
	{
		t4 = !slamCan (xBox); // (systhrow: any breakable prop heavy enough, not crates only)
	}
	t0 = t0 || t4;
	if (!QI (t0))
	{
		t4 = E (xBox)->takedamage == G->cVR_OffHand;
	}
	if ((t0 || t4) || E (xBox)->health <= 0.0f)
	{
		// return;
		return;
	}
	// float m2u = VRMetersToUnits();
	m2u = qc::VRMetersToUnits ();
	// vector mid = (VRGetHandPos(cVR_MainHand) + VRGetHandPos(cVR_OffHand)) * 0.5;
	v4 = (E (G->self)->handpos * 1.0f) + (E (G->self)->offhandpos * 0.0f);
	mid = (v4 + ((E (G->self)->handpos * 0.0f) + (E (G->self)->offhandpos * 1.0f))) * 0.5f;
	// vector head = VRGetHeadPos(self);
	head = qc::VRGetHeadPos (G->self);
	// if(mid_z >= head_z + cvar_hget(cvarh_vr_carry_slam_height) * 0.01 * m2u)
	t0 = qbi::cvar_hget (G->cvarh_vr_carry_slam_height) * 0.00999999978f;
	if (mid.z >= (head.z + (t0 * m2u)))
	{
		// if(xBox.vr_slam_armed < time)
		if (E (xBox)->vr_slam_armed < G->time)
		{
			// dprint(sprintf("slam: %s held over the head\n", xBox.model));
			bi::dprint (bi::sprintf (qstr::slam_s_held_over_the_head, E (xBox)->model.bits ()));
		}
		// xBox.vr_slam_armed = time + max(0, cvar_hget(cvarh_vr_carry_slam_window));
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_carry_slam_window);
		F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
		xBox.set (&qfields::vr_slam_armed, G->time + F (OFS_RETURN));
		// return; // (still up: not swung down yet)
		return;
	}
	// if(time > xBox.vr_slam_armed)
	if (G->time > E (xBox)->vr_slam_armed)
	{
		// return;
		return;
	}
	// vector vel = (VRGetHandVel(cVR_MainHand) + VRGetHandVel(cVR_OffHand)) * 0.5; // m/s
	v12 = (E (G->self)->handvel * 1.0f) + (E (G->self)->offhandvel * 0.0f);
	vel = (v12 + ((E (G->self)->handvel * 0.0f) + (E (G->self)->offhandvel * 1.0f))) * 0.5f;
	// float speed = vlen(vel);
	speed = qbi::vlen (vel);
	// float need = max(0.1, cvar_hget(cvarh_vr_carry_slam_speed));
	need = qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_carry_slam_speed));
	// if(speed < need || vel_z > -0.3 * speed)
	if (speed < need || vel.z > (-0.300000012f * speed))
	{
		// return;
		return;
	}
	// tracebox(xBox.origin, xBox.mins, xBox.maxs, xBox.origin + vel * m2u * (frametime + 0.03), FALSE, self);
	bi::tracebox (E (xBox)->origin,
	              E (xBox)->mins,
	              E (xBox)->maxs,
	              E (xBox)->origin + ((vel * m2u) * (G->frametime + 0.0299999993f)),
	              G->cVR_OffHand,
	              G->self);
	// entity struck = trace_ent;
	struck = G->trace_ent.ofs ();
	// if((trace_fraction >= 1 && !trace_startsolid) || struck == xBox)
	t0 = (G->trace_fraction >= 1.0f) && (!G->trace_startsolid);
	if (t0 || (struck == xBox.ofs ()))
	{
		// return;
		return;
	}
	// float dmg = 0;
	dmg = 0.0f;
	// if(struck != world && struck.takedamage && struck.health > 0)
	t4 = E (struck)->takedamage;
	t0 = (struck != G->world.ofs ()) && t4;
	if (QI (t0))
	{
		t4 = E (struck)->health > 0.0f;
	}
	if (t0 && t4)
	{
		// dmg = cvar_hget(cvarh_vr_dmg_fist) * VR_Carry_PunchMult(self, cVR_MainHand) * VR_Weight_MeleeMult(self, cVR_MainHand) *
		t0 = qbi::cvar_hget (G->cvarh_vr_dmg_fist);
		t0 = t0 * qc::VR_Carry_PunchMult (G->self, G->TRUE_);
		t0 = t0 * qc::VR_Weight_MeleeMult (G->self, G->TRUE_);
		// cvar_hget(cvarh_vr_melee_dmg_multiplier) * min(speed / need, 2) * max(0, cvar_hget(cvarh_vr_carry_slam_damage));
		t0 = t0 * qbi::cvar_hget (G->cvarh_vr_melee_dmg_multiplier);
		t0 = t0 * qbi::min_ (speed / need, 2.0f);
		dmg = t0 * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_carry_slam_damage));
	}
	// struck == world ? "the level" : struck.classname, dmg));
	if (struck == G->world.ofs ())
	{
		ternary = qstr::the_level.id ();
	}
	else
	{
		ternary = E (struck)->classname.id ();
	}
	bi::dprint (bi::sprintf (qstr::slam_s_swung_down_at_1f, E (xBox)->model.bits (), speed, ternary, dmg));
	// VR_SoundVaried(xBox, CHAN_AUTO, VR_Prop_Metal(struck) ? impactsound(VR_MAT_METAL, VR_Hit_BlowKind(xBox, self, VR_HIT_BASH), VR_IMPACT_SOUND) : "fisthit.wav", 1,
	t0 = qc::VR_Prop_Metal (Ent (struck)) != 0.0f;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_Hit_BlowKind (xBox, G->self, 9.0f);
		t0 = bi::impactsound (3.0f, F (OFS_RETURN), 0.0f).bits ();
		ternary_77515 = QI (t0);
	}
	else
	{
		ternary_77515 = qstr::fisthit_wav.id ();
	}
	qc::VR_SoundVaried (xBox, G->cVR_OffHand, Str (ternary_77515), 1.0f, G->TRUE_);
	// entity crate = xBox;
	crate = xBox.ofs ();
	// if(dmg > 0)
	if (dmg > 0.0f)
	{
		// if(struck.flags & FL_MONSTER)
		if ((float)((int)E (struck)->flags & (int)G->FL_MONSTER_) != 0.0f)
		{
			// VR_Blunt_HitLayer(crate, CHAN_AUTO, struck);
			qc::VR_Blunt_HitLayer (Ent (crate), G->cVR_OffHand, Ent (struck));
			// spawn_touchblood(dmg);
			qc::spawn_touchblood (game::self (), dmg);
		}
		// T_Damage(struck, crate, self, dmg);
		qc::T_Damage (Ent (struck), Ent (crate), G->self, dmg);
	}
	// if(crate.takedamage != DAMAGE_NO && crate.health > 0)
	if (E (crate)->takedamage != G->cVR_OffHand && E (crate)->health > 0.0f)
	{
		// T_Damage(crate, struck, self, crate.health + 1);
		qc::T_Damage (Ent (crate), Ent (struck), G->self, E (crate)->health + 1.0f);
	}
	// };
}

// vr_crates.qc:481
void VR_Crate_SlamReleased (Ent xBox, float xHands)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crate_SlamReleased);
	float t1 = F (80421); // (read before written on a path: the VM's slot)
	int t0;
	// xBox.vr_slam_thrown = 0;
	xBox.set (&qfields::vr_slam_thrown, 0.0f);
	// if(xHands == 2 && VR_Crate_Is(xBox) && time <= xBox.vr_slam_armed && cvar_hget(cvarh_vr_carry_slam))
	t0 = QI (xHands == 2.0f);
	if (t0)
	{
		F (OFS_RETURN) = slamCan (xBox) ? 1.0f : 0.0f; // (systhrow: VR_Crate_Is before)
	}
	t0 = QI (QF (t0) && F (OFS_RETURN));
	if (t0)
	{
		t1 = G->time <= E (xBox)->vr_slam_armed;
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_carry_slam);
	}
	if (QF (t0) && F (OFS_RETURN))
	{
		// xBox.vr_slam_thrown = time;
		xBox.set (&qfields::vr_slam_thrown, G->time);
		// dprint(sprintf("slam: %s let go of from over the head\n", xBox.model));
		bi::dprint (bi::sprintf (qstr::slam_s_let_go_of_from, E (xBox)->model.bits ()));
	}
	// xBox.vr_slam_armed = 0;
	xBox.set (&qfields::vr_slam_armed, 0.0f);
	// };
}

// vr_crates.qc:496
void VR_Crate_Impact (float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crate_Impact);
	float hurt, threshold, t0, t1;
	int ternary, ternary_77503;
	// VR_SolidProp_Impact(xSpeed);
	qc::VR_SolidProp_Impact (xSpeed);
	// if(self.vr_slam_thrown && self.carry_player == world && self.takedamage != DAMAGE_NO && self.health > 0)
	t0 = E (G->self)->vr_slam_thrown;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (G->self)->carry_player == G->world;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (G->self)->takedamage != G->cVR_OffHand;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (G->self)->health > 0.0f;
	}
	if (t0 && t1)
	{
		// if(time > self.vr_slam_thrown + 3)
		if (G->time > (E (G->self)->vr_slam_thrown + 3.0f))
		{
			// self.vr_slam_thrown = 0;
			game::self ().set (&qfields::vr_slam_thrown, 0.0f);
			// else if(xSpeed >= cvar_hget(cvarh_vr_crate_slam_throw_speed))
		}
		else
		{
			t0 = xSpeed >= qbi::cvar_hget (G->cvarh_vr_crate_slam_throw_speed);
			if (QI (t0))
			{
				// self.vr_slam_thrown = 0;
				game::self ().set (&qfields::vr_slam_thrown, 0.0f);
				// float hurt = self.max_health * max(0, cvar_hget(cvarh_vr_crate_slam_throw_damage));
				t0 = E (G->self)->max_health;
				hurt = t0 * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_crate_slam_throw_damage));
				// other == world ? "the level" : other.classname, xSpeed, hurt, self.health));
				if (G->other == G->world)
				{
					ternary = qstr::the_level.id ();
				}
				else
				{
					ternary = E (G->other)->classname.id ();
				}
				bi::dprint (bi::sprintf (qstr::slam_s_thrown_down_from_over,
				                         E (G->self)->model.bits (),
				                         ternary,
				                         xSpeed,
				                         hurt,
				                         E (G->self)->health));
				// T_Damage(self, world, world, hurt);
				qc::T_Damage (G->self, G->world, G->world, hurt);
				// if(self.takedamage == DAMAGE_NO || self.health <= 0)
				t0 = E (G->self)->takedamage == G->cVR_OffHand;
				if (!QI (t0))
				{
					t1 = E (G->self)->health <= 0.0f;
				}
				if (t0 || t1)
				{
					// return;
					return;
				}
				// float threshold = cvar_hget(cvarh_vr_crate_impact);
			}
		}
	}
	threshold = qbi::cvar_hget (G->cvarh_vr_crate_impact);
	// if(threshold <= 0 || xSpeed < threshold * 0.7 || self.takedamage == DAMAGE_NO || self.health <= 0)
	t0 = threshold <= 0.0f;
	if (!QI (t0))
	{
		t1 = xSpeed < (threshold * 0.699999988f);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (G->self)->takedamage == G->cVR_OffHand;
	}
	if ((t0 || t1) || E (G->self)->health <= 0.0f)
	{
		// return;
		return;
	}
	// VR_Prop_Impact(self, xSpeed / threshold, self.velocity, sprintf("hit %s at %.1f m/s",
	t0 = xSpeed / threshold;
	// other == world ? "the level" : other.classname, xSpeed), world);
	if (G->other == G->world)
	{
		ternary_77503 = qstr::the_level.id ();
	}
	else
	{
		ternary_77503 = E (G->other)->classname.id ();
	}
	bi::sprintf (qstr::hit_s_at_1f_m_s, ternary_77503, xSpeed);
	qc::VR_Prop_Impact (G->self, t0, E (G->self)->velocity, Str (QI (F (OFS_RETURN))), G->world);
	// };
}

// vr_crates.qc:530
float VR_Crate_Volume (float xBase, float xTimes)
{
	const FnFrame frame (fnum::VR_Crate_Volume);
	// return min(max(xBase * xTimes, 0), 4);
	return qbi::min_ (qbi::max_ (xBase * xTimes, 0.0f), 4.0f);
}

// vr_crates.qc:537
void VR_Crate_Pain (Ent self, Ent attacker, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crate_Pain);
	float k, v, t0;
	int s, ternary, ternary_77504;
	// dprint(sprintf("crate at %v: hit by %s for %.1f, %.1f left\n", self.origin, attacker.classname, damage, self.health));
	bi::dprint (
	    bi::sprintf (qstr::crate_at_v_hit_by_s, self->origin, E (attacker)->classname.bits (), damage, self->health));
	// if(time < self.vr_crate_hittime + 0.1)
	if (G->time < (self->vr_crate_hittime + 0.100000001f))
	{
		// return;
		return;
	}
	// self.vr_crate_hittime = time;
	self.set (&qfields::vr_crate_hittime, G->time);
	// float k = floor(random() * 3);
	k = qbi::floor (qbi::random () * 3.0f);
	// string s = k < 1 ? "vr/crate_hit1.wav" : (k < 2 ? "vr/crate_hit2.wav" : "vr/crate_hit3.wav");
	if (k < 1.0f)
	{
		ternary = qstr::vr_crate_hit1_wav.id ();
	}
	else
	{
		if (k < 2.0f)
		{
			ternary_77504 = qstr::vr_crate_hit2_wav.id ();
		}
		else
		{
			ternary_77504 = qstr::vr_crate_hit3_wav.id ();
		}
		ternary = ternary_77504;
	}
	s = ternary;
	// float v = VR_Crate_Volume(min(1, 0.55 + damage * 0.03), cvar_hget(cvarh_vr_crate_hit_volume));
	t0 = qbi::min_ (1.0f, 0.550000012f + (damage * 0.0299999993f));
	v = qc::VR_Crate_Volume (t0, qbi::cvar_hget (G->cvarh_vr_crate_hit_volume));
	// VR_SoundVaried(self, CHAN_AUTO, s, v, ATTN_NORM);
	qc::VR_SoundVaried (self, G->cVR_OffHand, Str (s), v, G->TRUE_);
	// dprint(sprintf("crate: knock %s volume %.2f\n", s, v));
	bi::dprint (bi::sprintf (qstr::crate_knock_s_volume_2f_nl, s, v));
	// };
}

// vr_crates.qc:559
void VR_Crate_ShieldShot (Ent xHeld, glm::vec3 xA, glm::vec3 xB, float xShield)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crate_ShieldShot);
	float t, t0;
	int t1 = I (80421); // (read before written on a path: the VM's slot)
	// if(xHeld == world || xHeld.carry_player == world || !xHeld.takedamage || !xHeld.vr_blocksight ||
	t0 = xHeld == G->world;
	if (!QI (t0))
	{
		t1 = QI (E (xHeld)->carry_player == G->world);
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (!E (xHeld)->takedamage);
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (!E (xHeld)->vr_blocksight);
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		// !(VR_Crate_Is(xHeld) || xShield >= 2))
		t1 = QI (qc::VR_Crate_Is (xHeld));
		t1 = QI (!(QF (t1) || (xShield >= 2.0f)));
	}
	if (t0 || QF (t1))
	{
		// return;
		return;
	}
	// float t = heldshape(xHeld, xA, xB);
	t = bi::heldshape (xHeld, xA, xB);
	// if(t >= trace_fraction)
	if (t >= G->trace_fraction)
	{
		// return;
		return;
	}
	// if(cvar_hget(cvarh_vr_debug_shots))
	t0 = qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f;
	if (QI (t0))
	{
		// xHeld.carry_player.netname, vlen(xB - xA) * (trace_fraction - t), trace_ent.classname));
		t0 = E (xHeld)->carry_player.bits ();
		F (OFS_RETURN) = qbi::vlen (xB - xA);
		bi::dprint (bi::sprintf (qstr::shot_s_held_by_s_takes,
		                         E (xHeld)->classname.bits (),
		                         E (QI (t0))->netname.bits (),
		                         F (OFS_RETURN) * (G->trace_fraction - t),
		                         E (G->trace_ent)->classname.bits ()));
	}
	// trace_ent = xHeld;
	G->trace_ent = xHeld;
	// trace_fraction = t;
	G->trace_fraction = t;
	// trace_endpos = xA + (xB - xA) * t;
	G->trace_endpos = xA + ((xB - xA) * t);
	// trace_plane_normal = normalize(xA - xB);
	G->trace_plane_normal = qbi::normalize (xA - xB);
	// trace_allsolid = FALSE;
	G->trace_allsolid = G->cVR_OffHand;
	// trace_startsolid = FALSE;
	G->trace_startsolid = G->cVR_OffHand;
	// trace_inopen = TRUE;
	G->trace_inopen = G->TRUE_;
	// trace_inwater = FALSE;
	G->trace_inwater = G->cVR_OffHand;
	// };
}

// vr_crates.qc:590
void VR_Crate_MonsterShot (glm::vec3 xA, glm::vec3 xB)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crate_MonsterShot);
	float shield;
	int p;
	// float shield = cvar_hget(cvarh_vr_crate_shield);
	shield = qbi::cvar_hget (G->cvarh_vr_crate_shield);
	// if(shield <= 0)
	if (shield <= 0.0f)
	{
		// return;
		return;
	}
	// for(entity p = VR_Player(); p != world; p = VR_NextPlayer(p))
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!(p != G->world.ofs ()))
			break;
		// VR_Crate_ShieldShot(p.mainhand_held, xA, xB, shield);
		qc::VR_Crate_ShieldShot (E (p)->mainhand_held, xA, xB, shield);
		// if(p.offhand_held != p.mainhand_held)
		if (E (p)->offhand_held != E (p)->mainhand_held)
		{
			// VR_Crate_ShieldShot(p.offhand_held, xA, xB, shield);
			qc::VR_Crate_ShieldShot (E (p)->offhand_held, xA, xB, shield);
		}
		// }
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	// };
}

// vr_crates.qc:611
glm::vec3 VR_Crate_ShotAim (glm::vec3 xSrc, glm::vec3 xDir, Ent xEnemy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crate_ShotAim);
	float crouched, along, far_, most, passes, t0, t5;
	glm::vec3 flat, to, v0;
	// float crouched = VRHasBit(xEnemy.vrbits0, QVR_VRBITS0_CROUCHED);
	crouched = !(!(float)((int)E (xEnemy)->vrbits0 & (int)8388608.0f));
	// if((!cvar_hget(cvarh_vr_hull_hit_head) && !crouched) || xEnemy.classname != "player" || xEnemy.headpos == '0 0 0')
	t0 = !qbi::cvar_hget (G->cvarh_vr_hull_hit_head);
	t5 = !crouched;
	t0 = t0 && t5;
	if (!QI (t0))
	{
		t5 = QCPP_SNE (E (xEnemy)->classname, qstr::player);
	}
	t0 = t0 || t5;
	if (!QI (t0))
	{
		t5 = qveq (E (xEnemy)->headpos, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	if (t0 || t5)
	{
		// return xDir;
		return xDir;
	}
	// vector flat = xDir;
	flat = xDir;
	// flat_z = 0;
	flat.z = 0.0f;
	// float along = vlen(flat);
	along = qbi::vlen (flat);
	// vector to = xEnemy.origin - xSrc;
	to = E (xEnemy)->origin - xSrc;
	// to_z = 0;
	to.z = 0.0f;
	// float far = vlen(to);
	far_ = qbi::vlen (to);
	// if(along < 0.01 || far < 1)
	if ((along < 0.00999999978f) || (far_ < 1.0f))
	{
		// return xDir;
		return xDir;
	}
	// float most = xEnemy.absmax_z;
	most = E (xEnemy)->absmax.z;
	// if(cvar_hget(cvarh_vr_hull_hit_head))
	t0 = qbi::cvar_hget (G->cvarh_vr_hull_hit_head) != 0.0f;
	if (QI (t0))
	{
		// most = xEnemy.absmin_z + 0.7 * (xEnemy.headpos_z + VR_SHOT_OVER_HEAD - xEnemy.absmin_z);
		most = E (xEnemy)->absmin.z +
		       (0.699999988f * ((E (xEnemy)->headpos.z + G->AID_LAVA_NAILS_) - E (xEnemy)->absmin.z));
	}
	// if(crouched && xEnemy.vr_prone)
	if (crouched && E (xEnemy)->vr_prone)
	{
		// most = min(most, xEnemy.absmin_z + 0.6 * min(32, max(12, cvar_hget(cvarh_vr_prone_height))));
		t0 = E (xEnemy)->absmin.z;
		t5 = 0.600000024f * qbi::min_ (32.0f, qbi::max_ (12.0f, qbi::cvar_hget (G->cvarh_vr_prone_height)));
		most = qbi::min_ (most, t0 + t5);
	}
	// if(crouched)
	if (crouched != 0.0f)
	{
		// most = min(most, xEnemy.absmin_z + 0.6 * cvar_hget(cvarh_vr_crouch_height));
		t0 = E (xEnemy)->absmin.z;
		t5 = 0.600000024f * qbi::cvar_hget (G->cvarh_vr_crouch_height);
		most = qbi::min_ (most, t0 + t5);
	}
	// float passes = xSrc_z + xDir_z * far / along; // the height it passes him at
	passes = xSrc.z + ((xDir.z * far_) / along);
	// if(passes <= most)
	if (passes <= most)
	{
		// return xDir;
		return xDir;
	}
	// return normalize(flat * (far / along) + '0 0 1' * (most - xSrc_z));
	v0 = flat * (far_ / along);
	return qbi::normalize (v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * (most - xSrc.z)));
}

// vr_crates.qc:654
void VR_CratePiece_Gone (Ent xPiece)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CratePiece_Gone);
	int t0;
	// VR_Carry_Forget(xPiece);
	qc::VR_Carry_Forget (xPiece);
	// xPiece.takedamage = DAMAGE_NO;
	xPiece.set (&qfields::takedamage, 0.0f);
	// xPiece.th_die = SUB_Null;
	xPiece.set (&qfields::th_die, G->SUB_Null);
	// xPiece.vr_cratekind = 0;
	xPiece.set (&qfields::vr_cratekind, 0.0f);
	// xPiece.touch = SUB_Null;
	xPiece.set (&qfields::touch, G->SUB_Null);
	// xPiece.handtouch = SUB_Null;
	xPiece.set (&qfields::handtouch, G->SUB_Null);
	// xPiece.vr_wpntouch = SUB_Null;
	xPiece.set (&qfields::vr_wpntouch, G->SUB_Null);
	// xPiece.flags = xPiece.flags - (xPiece.flags & FL_FORCEGRABBABLE);
	t0 = QI (E (xPiece)->flags - (float)((int)E (xPiece)->flags & (int)G->FL_FORCEGRABBABLE_));
	xPiece.set (&qfields::flags, QF (t0));
	// xPiece.movetype = MOVETYPE_NONE;
	xPiece.set (&qfields::movetype, 0.0f);
	// xPiece.solid = SOLID_NOT;
	xPiece.set (&qfields::solid, 0.0f);
	// xPiece.velocity = '0 0 0';
	xPiece.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// xPiece.avelocity = '0 0 0';
	xPiece.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// xPiece.vr_spin = '0 0 0';
	xPiece.set (&qfields::vr_spin, glm::vec3 (0.0f, 0.0f, 0.0f));
	// xPiece.vr_rigid = 0;
	xPiece.set (&qfields::vr_rigid, 0.0f);
	// xPiece.model = string_null;
	xPiece.set (&qfields::model, G->string_null);
	// xPiece.modelindex = 0;
	xPiece.set (&qfields::modelindex, 0.0f);
	// setorigin(xPiece, xPiece.origin);
	bi::setorigin (xPiece, E (xPiece)->origin);
	// xPiece.think = SUB_Remove;
	xPiece.set (&qfields::think, G->SUB_Remove);
	// xPiece.nextthink = time + 0.1;
	xPiece.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// vr_crates.qc:679
void VR_CratePiece_Burst (Ent xPiece, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CratePiece_Burst);
	int ternary;
	glm::vec3 org;
	bool t0;
	// vector org = (xPiece.absmin + xPiece.absmax) * 0.5;
	org = (E (xPiece)->absmin + E (xPiece)->absmax) * 0.5f;
	// dprint(sprintf("crate: a piece bursts at %v\n", org));
	bi::dprint (bi::sprintf (qstr::crate_a_piece_bursts_at_v, org));
	// particle2(org, xDir, QVR_PARTICLE_PRESET_WOODDUST, 10);
	bi::particle2 (org, xDir, G->VR_GRAB_AMMO_POUCH_, 10.0f);
	// if(vr_crate_piecesoundtime != time)
	if (G->vr_crate_piecesoundtime != G->time)
	{
		// vr_crate_piecesoundtime = time;
		G->vr_crate_piecesoundtime = G->time;
		// sound(xPiece, CHAN_AUTO, random() < 0.5 ? "vr/crate_dust1.wav" : "vr/crate_dust2.wav", 0.7, ATTN_NORM);
		t0 = qbi::random () < 0.5f;
		if (t0)
		{
			ternary = qstr::vr_crate_dust1_wav.id ();
		}
		else
		{
			ternary = qstr::vr_crate_dust2_wav.id ();
		}
		qc::sound (xPiece, G->cVR_OffHand, Str (ternary), 0.699999988f, G->TRUE_);
	}
	// VR_CratePiece_Gone(xPiece);
	qc::VR_CratePiece_Gone (xPiece);
	// };
}

// vr_crates.qc:693
void VR_CratePiece_BurnAway (Ent xPiece)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CratePiece_BurnAway);
	int ternary;
	glm::vec3 org;
	bool t0;
	// vector org = (xPiece.absmin + xPiece.absmax) * 0.5;
	org = (E (xPiece)->absmin + E (xPiece)->absmax) * 0.5f;
	// dprint(sprintf("crate: a piece burns away at %v\n", org));
	bi::dprint (bi::sprintf (qstr::crate_a_piece_burns_away_at, org));
	// particle2(org, '0 0 50', QVR_PARTICLE_PRESET_LAVASPIKE, 14);
	bi::particle2 (org, glm::vec3 (0.0f, 0.0f, 50.0f), G->MOVETYPE_BOUNCE_, 14.0f);
	// particle2(org, '0 0 25', QVR_PARTICLE_PRESET_SMOKE, 4);
	bi::particle2 (org, glm::vec3 (0.0f, 0.0f, 25.0f), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 4.0f);
	// if(vr_crate_piecesoundtime != time)
	if (G->vr_crate_piecesoundtime != G->time)
	{
		// vr_crate_piecesoundtime = time;
		G->vr_crate_piecesoundtime = G->time;
		// sound(xPiece, CHAN_AUTO, random() < 0.5 ? "vr/crate_dust1.wav" : "vr/crate_dust2.wav", 0.35, ATTN_NORM);
		t0 = qbi::random () < 0.5f;
		if (t0)
		{
			ternary = qstr::vr_crate_dust1_wav.id ();
		}
		else
		{
			ternary = qstr::vr_crate_dust2_wav.id ();
		}
		qc::sound (xPiece, G->cVR_OffHand, Str (ternary), 0.349999994f, G->TRUE_);
	}
	// VR_CratePiece_Gone(xPiece);
	qc::VR_CratePiece_Gone (xPiece);
	// };
}

// vr_crates.qc:710
float VR_CratePiece_Damage (Ent targ, Ent inflictor, Ent, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CratePiece_Damage);
	float t1;
	int t0;
	glm::vec3 dir, v0;
	// if((targ.carry_player != world && !vr_prop_held_hit) || damage <= 0 || !targ.takedamage)
	t0 = QI ((E (targ)->carry_player != G->world) && (!G->vr_prop_held_hit));
	t1 = damage <= 0.0f;
	t0 = QI (QF (t0) || t1);
	if (!t0)
	{
		t1 = !E (targ)->takedamage;
	}
	if (QF (t0) || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(VR_Burn_JustLit(targ))
	t0 = QI (qc::VR_Burn_JustLit (targ) != 0.0f);
	if (t0)
	{
		// return TRUE; // set on fire by this very hit (a lava nail, a thrown torch): it burns, it doesn't burst
		return G->TRUE_;
	}
	// targ.health = targ.health - damage;
	targ.set (&qfields::health, E (targ)->health - damage);
	// if(targ.health > 0)
	if (E (targ)->health > 0.0f)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// vector dir = '0 0 0';
	dir = glm::vec3 (0.0f, 0.0f, 0.0f);
	// if(inflictor != world && inflictor != targ)
	if ((inflictor != G->world) && (inflictor != targ))
	{
		// dir = normalize((targ.absmin + targ.absmax) * 0.5 - (inflictor.absmin + inflictor.absmax) * 0.5);
		v0 = (E (targ)->absmin + E (targ)->absmax) * 0.5f;
		dir = qbi::normalize (v0 - ((E (inflictor)->absmin + E (inflictor)->absmax) * 0.5f));
	}
	// VR_CratePiece_Burst(targ, dir);
	qc::VR_CratePiece_Burst (targ, dir);
	// return TRUE;
	return G->TRUE_;
}

// vr_crates.qc:734
void VR_CratePiece_Die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CratePiece_Die);
	// VR_CratePiece_Burst(self, '0 0 0');
	qc::VR_CratePiece_Burst (self, glm::vec3 (0.0f, 0.0f, 0.0f));
	// };
}

// vr_crates.qc:743
void VR_CratePiece_Struck (Ent xPlayer, float xHand, Ent xPiece)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CratePiece_Struck);
	float speed, t1, t2;
	int ternary;
	glm::vec3 handVel, v3;
	// vector handVel = VRGetEntHandVel(xPlayer, xHand);
	handVel = (E (xPlayer)->handvel * float (xHand != G->cVR_OffHand)) +
	          (E (xPlayer)->offhandvel * float (xHand == G->cVR_OffHand));
	// float speed = min(vlen(handVel), vlen(handVel - xPiece.velocity * (1 / VRMetersToUnits())));
	F (OFS_RETURN) = qbi::vlen (handVel);
	v3 = E (xPiece)->velocity;
	t1 = F (OFS_RETURN);
	t2 = 1.0f / qc::VRMetersToUnits ();
	speed = qbi::min_ (t1, qbi::vlen (handVel - (v3 * t2)));
	// if(speed < max(0.1, cvar_hget(cvarh_vr_melee_speed)) || !xPiece.takedamage ||
	t1 = speed < qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_melee_speed));
	if (!QI (t1))
	{
		t2 = !E (xPiece)->takedamage;
	}
	t1 = t1 || t2;
	if (!QI (t1))
	{
		// (xPiece.carry_letgo == xPlayer && time < xPiece.carry_letgo_time + 0.4) || time < xPiece.vr_gib_hittime + VR_GIB_HIT_GAP)
		t2 = E (xPiece)->carry_letgo == xPlayer && G->time < (E (xPiece)->carry_letgo_time + 0.400000006f);
	}
	if ((t1 || t2) || G->time < (E (xPiece)->vr_gib_hittime + G->VR_PARRY_ROCK_))
	{
		// return;
		return;
	}
	// if(VR_Burn_PieceStruck(xPlayer, xHand, xPiece))
	t1 = qc::VR_Burn_PieceStruck (xPlayer, xHand, xPiece) != 0.0f;
	if (QI (t1))
	{
		// return; // a lit torch's swing: set on fire
		return;
	}
	// xPiece.vr_gib_hittime = time;
	xPiece.set (&qfields::vr_gib_hittime, G->time);
	// VR_Prop_Impact(xPiece, speed / VR_Prop_BreakSpeed(xPiece, VR_PROPK_PIECE), normalize(handVel),
	t1 = speed / qc::VR_Prop_BreakSpeed (xPiece, G->VR_ATT_DAGGER_);
	QSETV (OFS_RETURN, qbi::normalize (handVel));
	// sprintf("the %s hand's touch at %.2f m/s", xHand == cVR_MainHand ? "main" : "off", speed), xPlayer);
	v3 = QV (OFS_RETURN);
	if (xHand == G->TRUE_)
	{
		ternary = qstr::main.id ();
	}
	else
	{
		ternary = qstr::off.id ();
	}
	bi::sprintf (qstr::the_s_hand_s_touch_at, ternary, speed);
	qc::VR_Prop_Impact (xPiece, t1, v3, Str (QI (F (OFS_RETURN))), xPlayer);
	// };
}

// vr_crates.qc:764
void VR_CratePiece_Impact (float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CratePiece_Impact);
	float hard, t0;
	int t1 = I (80424); // (read before written on a path: the VM's slot)
	int ternary;
	// float hard = cvar_hget(cvarh_vr_crate_piece_impact);
	hard = qbi::cvar_hget (G->cvarh_vr_crate_piece_impact);
	// if(hard <= 0 || self.carry_player != world || !self.carry_thrown || time - self.carry_thrown > VR_THROWN_BOX_TIME ||
	t0 = hard <= 0.0f;
	if (!QI (t0))
	{
		t1 = QI (E (G->self)->carry_player != G->world);
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (!E (G->self)->carry_thrown);
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI ((G->time - E (G->self)->carry_thrown) > G->VR_ATT_DAGGER_);
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		// !(self.carry_letgo.flags & FL_CLIENT) || xSpeed < hard * 0.5)
		t1 = QI (!(float)((int)E (E (G->self)->carry_letgo)->flags & (int)G->FL_CLIENT_));
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (xSpeed < (hard * 0.5f));
	}
	if (t0 || QF (t1))
	{
		// return;
		return;
	}
	// VR_Prop_Impact(self, xSpeed / hard, self.velocity, sprintf("thrown, hit %s at %.1f m/s",
	t0 = xSpeed / hard;
	// other == world ? "the level" : other.classname, xSpeed), world);
	if (G->other == G->world)
	{
		ternary = qstr::the_level.id ();
	}
	else
	{
		ternary = E (G->other)->classname.id ();
	}
	bi::sprintf (qstr::thrown_hit_s_at_1f_m, ternary, xSpeed);
	qc::VR_Prop_Impact (G->self, t0, E (G->self)->velocity, Str (QI (F (OFS_RETURN))), G->world);
	// };
}

// vr_crates.qc:778
void VR_CratePiece_Think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CratePiece_Think);
	float t1 = F (80424); // (read before written on a path: the VM's slot)
	float life;
	// if(!self.takedamage && self.vr_cratekind == 3)
	if (!self->takedamage && self->vr_cratekind == 3.0f)
	{
		// self.takedamage = DAMAGE_YES; // (not DAMAGE_AIM: no autoaim at it)
		self.set (&qfields::takedamage, G->TRUE_);
	}
	// float life = cvar_hget(cvarh_vr_crate_piece_time);
	life = qbi::cvar_hget (G->cvarh_vr_crate_piece_time);
	// if(self.carry_player != world || life <= 0 || time < self.vr_crate_born + life)
	t1 = life <= 0.0f;
	if (((self->carry_player != G->world) || t1) || G->time < (self->vr_crate_born + life))
	{
		// self.alpha = 0;
		self.set (&qfields::alpha, 0.0f);
		// self.nextthink = time + 1;
		self.set (&qfields::nextthink, G->time + 1.0f);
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
		// VR_Carry_Forget(self);
		qc::VR_Carry_Forget (self);
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// vr_crates.qc:805
void VR_CratePiece_Touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CratePiece_Touch);
	// forcegrabbable_touch();
	qc::forcegrabbable_touch ();
	// };
}

// vr_crates.qc:810
void VR_CratePiece_Setup (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CratePiece_Setup);
	// p.classname = "vr_crate_piece";
	p.set (&qfields::classname, qstr::vr_crate_piece);
	// p.vr_cratekind = 3;
	p.set (&qfields::vr_cratekind, 3.0f);
	// (MOVETYPE_TOSS, SOLID_NOT_BUT_TOUCHABLE, FL_FORCEGRABBABLE | FL_EASYHANDTOUCH, handtouch, throwhit, owner, a thrown
	// thing that deals no damage of its own and stays, VR_Carry_Setup: the light props' one)
	qc::VR_LightProp_Setup (p);
	// p.touch = VR_CratePiece_Touch;
	p.set (&qfields::touch, G->VR_CratePiece_Touch);
	// p.vr_impact = VR_CratePiece_Impact;
	p.set (&qfields::vr_impact, G->VR_CratePiece_Impact);
	// p.health = 1;
	p.set (&qfields::health, 1.0f);
	// p.takedamage = DAMAGE_NO; // armed in a moment (VR_CratePiece_Think)
	p.set (&qfields::takedamage, 0.0f);
	// p.th_die = VR_CratePiece_Die;
	p.set (&qfields::th_die, G->VR_CratePiece_Die);
	// p.vr_crate_born = time;
	p.set (&qfields::vr_crate_born, G->time);
	// p.think = VR_CratePiece_Think;
	p.set (&qfields::think, G->VR_CratePiece_Think);
	// p.nextthink = time + 0.15;
	p.set (&qfields::nextthink, G->time + 0.150000006f);
	// };
}

// vr_crates.qc:834
void VR_CratePiece_MakeRoom (float xMore)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CratePiece_MakeRoom);
	float most, count, t0, t1;
	int e, oldest;
	// float most = max(0, cvar_hget(cvarh_vr_crate_piece_max));
	most = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_crate_piece_max));
	// float count = 0;
	count = 0.0f;
	// entity e = find(world, classname, "vr_crate_piece");
	e = bi::find (G->world, fld::classname, qstr::vr_crate_piece).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// count++;
		count = count + 1.0f;
		// e = find(e, classname, "vr_crate_piece");
		e = bi::find (Ent (e), fld::classname, qstr::vr_crate_piece).ofs ();
	}
	// }
	// while(count + xMore > most && count > 0)
	for (;;)
	{
		frame.loop ();
		t1 = count > 0.0f;
		if (!(((count + xMore) > most) && t1))
			break;
		// entity oldest = world;
		oldest = G->world.ofs ();
		// e = find(world, classname, "vr_crate_piece");
		e = bi::find (G->world, fld::classname, qstr::vr_crate_piece).ofs ();
		// while(e)
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			// if(e.vr_cratekind == 3 && e.carry_player == world && (oldest == world || e.vr_crate_born < oldest.vr_crate_born))
			t0 = E (e)->vr_cratekind == 3.0f;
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
				// oldest = e;
				oldest = e;
			}
			// e = find(e, classname, "vr_crate_piece");
			e = bi::find (Ent (e), fld::classname, qstr::vr_crate_piece).ofs ();
		}
		// }
		// if(oldest == world)
		if (oldest == G->world.ofs ())
		{
			// return;
			return;
		}
		// VR_CratePiece_Burst(oldest, '0 0 0');
		qc::VR_CratePiece_Burst (Ent (oldest), glm::vec3 (0.0f, 0.0f, 0.0f));
		// oldest.classname = "vr_crate_piece_gone"; // (counted no more)
		Ent (oldest).set (&qfields::classname, qstr::vr_crate_piece_gone);
		// count--;
		count = count + -1.0f;
	}
	// }
	// };
}

// vr_crates.qc:867
void VR_Crate_Pieces (Ent crate, glm::vec3 mid, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crate_Pieces);
	float n, ternary, i, k, t6, t7;
	int p, ternary_77514, ternary_77515, ternary_77516;
	glm::vec3 half, at, away, v0, v1;
	// float n = floor(max(0, cvar_hget(cvarh_vr_crate_pieces)) * (crate.vr_cratekind == 2 ? 1.5 : 1) + 0.5);
	t7 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_crate_pieces));
	if (E (crate)->vr_cratekind == 2.0f)
	{
		ternary = 1.5f;
	}
	else
	{
		ternary = 1.0f;
	}
	n = qbi::floor ((t7 * ternary) + 0.5f);
	// n = min(n, max(0, cvar_hget(cvarh_vr_crate_piece_max)));
	n = qbi::min_ (n, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_crate_piece_max)));
	// if(n <= 0)
	if (n <= 0.0f)
	{
		// return;
		return;
	}
	// VR_CratePiece_MakeRoom(n);
	qc::VR_CratePiece_MakeRoom (n);
	// vector half = (crate.absmax - crate.absmin) * 0.35;
	half = (E (crate)->absmax - E (crate)->absmin) * 0.349999994f;
	// for(float i = 0; i < n; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < n))
			break;
		// entity p = spawn();
		p = bi::spawn ().ofs ();
		// float k = random();
		k = qbi::random ();
		// setmodel(p, k < 0.25 ? "progs/vr_plank1.mdl" : (k < 0.55 ? "progs/vr_plank2.mdl" :
		if (k < 0.25f)
		{
			ternary_77514 = qstr::progs_vr_plank1_mdl.id ();
		}
		else
		{
			if (k < 0.550000012f)
			{
				ternary_77515 = qstr::progs_vr_plank2_mdl.id ();
				// (k < 0.8 ? "progs/vr_plank3.mdl" : "progs/vr_plank4.mdl")));
			}
			else
			{
				if (k < 0.800000012f)
				{
					ternary_77516 = qstr::progs_vr_plank3_mdl.id ();
				}
				else
				{
					ternary_77516 = qstr::progs_vr_plank4_mdl.id ();
				}
				ternary_77515 = ternary_77516;
			}
			ternary_77514 = ternary_77515;
		}
		bi::setmodel (Ent (p), Str (ternary_77514));
		// p.skin = crate.skin;
		Ent (p).set (&qfields::skin, E (crate)->skin);
		// vector at = mid;
		at = mid;
		// at_x = at_x + crandom() * half_x;
		t6 = qc::crandom () * half.x;
		at.x = at.x + t6;
		// at_y = at_y + crandom() * half_y;
		t6 = qc::crandom () * half.y;
		at.y = at.y + t6;
		// at_z = at_z + random() * half_z; // (the upper half: none starts in the floor)
		t6 = qbi::random () * half.z;
		at.z = at.z + t6;
		// setorigin(p, at);
		bi::setorigin (Ent (p), at);
		// p.angles = '0 0 0' + '1 0 0' * (random() * 360) + '0 1 0' * (random() * 360) + '0 0 1' * (random() * 360);
		t6 = qbi::random () * 360.0f;
		v0 = glm::vec3 (0.0f, 0.0f, 0.0f) + (glm::vec3 (1.0f, 0.0f, 0.0f) * t6);
		t6 = qbi::random () * 360.0f;
		v0 = v0 + (glm::vec3 (0.0f, 1.0f, 0.0f) * t6);
		t6 = qbi::random () * 360.0f;
		v0 = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * t6);
		Ent (p).set (&qfields::angles, v0);
		// vector away = normalize(at - mid + '0 0 1' * crandom());
		v0 = at - mid;
		v1 = glm::vec3 (0.0f, 0.0f, 1.0f) * qc::crandom ();
		away = qbi::normalize (v0 + v1);
		// p.velocity = away * (60 + random() * 120) + '0 0 1' * (40 + random() * 100) + dir * 120;
		t6 = qbi::random () * 120.0f;
		v0 = away * (60.0f + t6);
		t6 = qbi::random () * 100.0f;
		v0 = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * (40.0f + t6));
		Ent (p).set (&qfields::velocity, v0 + (dir * 120.0f));
		// p.vr_spin = '1 0 0' * crandom() * 9 + '0 1 0' * crandom() * 9 + '0 0 1' * crandom() * 9;
		v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * qc::crandom ();
		v0 = v0 * 9.0f;
		v1 = glm::vec3 (0.0f, 1.0f, 0.0f) * qc::crandom ();
		v0 = v0 + (v1 * 9.0f);
		v1 = glm::vec3 (0.0f, 0.0f, 1.0f) * qc::crandom ();
		Ent (p).set (&qfields::vr_spin, v0 + (v1 * 9.0f));
		// VR_CratePiece_Setup(p);
		qc::VR_CratePiece_Setup (Ent (p));
		// VR_Burn_NewPiece(crate, p); // burnt through: charred; broken while burning: on fire
		qc::VR_Burn_NewPiece (crate, Ent (p));
		// }
		i = i + 1.0f;
	}
	// };
}

// vr_crates.qc:904
void VR_Crate_Item (glm::vec3 at, float kind, glm::vec3 mid, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crate_Item);
	float t2 = F (80424); // (read before written on a path: the VM's slot)
	float pop, t0;
	int oself;
	glm::vec3 away, v0, v1, v2;
	// entity oself = self;
	oself = G->self.ofs ();
	// self = spawn();
	G->self = Ent (bi::spawn ().ofs ());
	// setorigin(self, at - '16 16 0');
	bi::setorigin (G->self, at - glm::vec3 (16.0f, 16.0f, 0.0f));
	// if(kind == 0)      { self.classname = "item_shells"; item_shells(); }
	switch (qcpp_case (kind))
	{
		case 0:
			game::self ().set (&qfields::classname, qstr::item_shells);
			qc::item_shells (game::self ());
			// else if(kind == 1) { self.classname = "item_spikes"; item_spikes(); }
			break;
		case 1:
			game::self ().set (&qfields::classname, qstr::item_spikes);
			qc::item_spikes (game::self ());
			// else if(kind == 2) { self.classname = "item_rockets"; item_rockets(); }
			break;
		case 2:
			game::self ().set (&qfields::classname, qstr::item_rockets);
			qc::item_rockets (game::self ());
			// else if(kind == 3) { self.classname = "item_cells"; item_cells(); }
			break;
		case 3:
			game::self ().set (&qfields::classname, qstr::item_cells);
			qc::item_cells (game::self ());
			// else               { self.classname = "item_health"; self.spawnflags = 1; item_health(); } // H_ROTTEN: the small one (15)
			break;
		default:
			game::self ().set (&qfields::classname, qstr::item_health);
			game::self ().set (&qfields::spawnflags, 1.0f);
			qc::item_health (game::self ());
			// dprint(sprintf("crate: holds %s\n", self.classname));
			break;
	}
	bi::dprint (bi::sprintf (qstr::crate_holds_s_nl, E (G->self)->classname.bits ()));
	// if(VRPlaceItemNow())
	t0 = qc::VRPlaceItemNow () != 0.0f;
	if (QI (t0))
	{
		// float pop = max(0, cvar_hget(cvarh_vr_crate_item_pop)) * VRMetersToUnits();
		t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_crate_item_pop));
		pop = t0 * qc::VRMetersToUnits ();
		// if(pop > 0 && self.movetype != MOVETYPE_NONE)
		t0 = pop > 0.0f;
		if (QI (t0))
		{
			t2 = E (G->self)->movetype != G->cVR_OffHand;
		}
		if (t0 && t2)
		{
			// vector away = at - mid;
			away = at - mid;
			// away_z = 0;
			away.z = 0.0f;
			// away = normalize(away) + dir * 0.5 + ('1 0 0' * crandom() + '0 1 0' * crandom()) * 0.3;
			v0 = qbi::normalize (away) + (dir * 0.5f);
			v1 = glm::vec3 (1.0f, 0.0f, 0.0f) * qc::crandom ();
			v2 = glm::vec3 (0.0f, 1.0f, 0.0f) * qc::crandom ();
			away = v0 + ((v1 + v2) * 0.300000012f);
			// away_z = 0;
			away.z = 0.0f;
			// away = normalize(away);
			away = qbi::normalize (away);
			// self.velocity = away * pop * (0.35 + random() * 0.2) + '0 0 1' * pop * (0.85 + random() * 0.3);
			v0 = away * pop;
			t0 = qbi::random () * 0.200000003f;
			v0 = v0 * (0.349999994f + t0);
			v1 = glm::vec3 (0.0f, 0.0f, 1.0f) * pop;
			t0 = qbi::random () * 0.300000012f;
			v0 = v0 + (v1 * (0.850000024f + t0));
			game::self ().set (&qfields::velocity, v0);
			// self.flags &= ~FL_ONGROUND;
			game::self ().set (&qfields::flags, (float)((int)E (G->self)->flags & (int)-513.0f));
		}
		// self.maxs, self.model_scale + '1 1 1', self.velocity));
		bi::dprint (bi::sprintf (qstr::crate_s_at_v_box_v,
		                         E (G->self)->classname.bits (),
		                         E (G->self)->origin,
		                         E (G->self)->mins,
		                         E (G->self)->maxs,
		                         E (G->self)->model_scale + glm::vec3 (1.0f, 1.0f, 1.0f),
		                         E (G->self)->velocity));
	}
	// self = oself;
	G->self = Ent (oself);
	// };
}

// vr_crates.qc:937
void VR_Crate_Contents (Ent crate, glm::vec3 mid, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crate_Contents);
	float nails, rockets, cells, pick, kind, t0;
	int t1 = I (77518); // (read before written on a path: the VM's slot)
	int e, ternary, player;
	glm::vec3 at;
	// vector at = mid;
	at = mid;
	// at_z = crate.absmin_z + 1;
	at.z = E (crate)->absmin.z + 1.0f;
	// Generated crates use the existing saved contents field. An authored crate keeps its own contents.
	if (crate->contents == Str::engine ("vr_dynamite") || crate->contents == Str::engine ("vr_dynbundle"))
	{
		dynamite::supply (mid, crate->contents == Str::engine ("vr_dynbundle"));
		return;
	}
	// if(crate.contents != NULLSTR)
	if (QI (QCPP_SNE (E (crate)->contents, I (616))))
	{
		// if(crate.contents != "none")
		if (QI (QCPP_SNE (E (crate)->contents, qstr::none)))
		{
			// entity e = VR_Tut_Make(crate.contents, at, 0, NULLSTR, '0 0 0');
			e = qc::VR_Tut_Make (E (crate)->contents, at, 0.0f, Str (QI (0.0f)), glm::vec3 (0.0f, 0.0f, 0.0f)).ofs ();
			// if(e != world && crate.contents_name != NULLSTR)
			t0 = e != G->world.ofs ();
			if (QI (t0))
			{
				t1 = QI (QCPP_SNE (E (crate)->contents_name, I (616)));
			}
			if (t0 && QF (t1))
			{
				// e.targetname = crate.contents_name; // (what a GRABBED tip follows: vr_tips.qc)
				Ent (e).set (&qfields::targetname, E (crate)->contents_name);
			}
			// dprint(sprintf("crate: holds %s (its contents)%s\n", crate.contents, e == world ? ", not made" : ""));
			if (e == G->world.ofs ())
			{
				ternary = qstr::not_made.id ();
			}
			else
			{
				ternary = qstr::empty.id ();
			}
			bi::dprint (bi::sprintf (qstr::crate_holds_s_its_contents_s, E (crate)->contents.bits (), ternary));
		}
		// return;
		return;
	}
	// entity player = VR_Player();
	player = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(player != world && random() < cvar_hget(cvarh_vr_crate_ammo))
	t0 = player != G->world.ofs ();
	if (QI (t0))
	{
		F (OFS_RETURN) = qbi::random ();
		t1 = QI (F (OFS_RETURN));
		t1 = QI (QF (t1) < qbi::cvar_hget (G->cvarh_vr_crate_ammo));
	}
	if (t0 && QF (t1))
	{
		// float nails = (VR_WeaponUtil_EntIsEligibleForWeapon(player, WID_NAILGUN) ||
		t0 = qc::VR_WeaponUtil_EntIsEligibleForWeapon (Ent (player), 6.0f);
		if (!(t0 != 0.0f))
		{
			// VR_WeaponUtil_EntIsEligibleForWeapon(player, WID_SUPER_NAILGUN));
			F (OFS_RETURN) = qc::VR_WeaponUtil_EntIsEligibleForWeapon (Ent (player), 7.0f);
		}
		nails = t0 || F (OFS_RETURN);
		// float rockets = (VR_WeaponUtil_EntIsEligibleForWeapon(player, WID_GRENADE_LAUNCHER) ||
		t0 = qc::VR_WeaponUtil_EntIsEligibleForWeapon (Ent (player), 8.0f);
		if (!(t0 != 0.0f))
		{
			// VR_WeaponUtil_EntIsEligibleForWeapon(player, WID_ROCKET_LAUNCHER));
			F (OFS_RETURN) = qc::VR_WeaponUtil_EntIsEligibleForWeapon (Ent (player), 10.0f);
		}
		rockets = t0 || F (OFS_RETURN);
		// float cells = VR_WeaponUtil_EntIsEligibleForWeapon(player, WID_LIGHTNING);
		cells = qc::VR_WeaponUtil_EntIsEligibleForWeapon (Ent (player), 11.0f);
		// float pick = floor(random() * (1 + nails + rockets + cells) * 0.999);
		pick = qbi::floor ((qbi::random () * (((1.0f + nails) + rockets) + cells)) * 0.999000013f);
		// float kind = 0;
		kind = 0.0f;
		// if(pick > 0 && nails)
		if ((pick > 0.0f) && nails)
		{
			// kind = 1;
			kind = 1.0f;
			// pick--;
			pick = pick + -1.0f;
		}
		// if(pick > 0 && rockets)
		if ((pick > 0.0f) && rockets)
		{
			// kind = 2;
			kind = 2.0f;
			// pick--;
			pick = pick + -1.0f;
		}
		// if(pick > 0 && cells)
		if ((pick > 0.0f) && cells)
		{
			// kind = 3;
			kind = 3.0f;
		}
		// VR_Crate_Item(at - '6 0 0', kind, mid, dir);
		qc::VR_Crate_Item (at - glm::vec3 (6.0f, 0.0f, 0.0f), kind, mid, dir);
	}
	// if(random() < cvar_hget(cvarh_vr_crate_health_box))
	t0 = qbi::random ();
	t0 = t0 < qbi::cvar_hget (G->cvarh_vr_crate_health_box);
	if (QI (t0))
	{
		// VR_Crate_Item(at + '6 0 0', 4, mid, dir);
		qc::VR_Crate_Item (at + glm::vec3 (6.0f, 0.0f, 0.0f), 4.0f, mid, dir);
	}
	// };
}

// vr_crates.qc:993
void VR_Crate_Break ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crate_Break);
	float k, ternary_77509;
	int crate, ternary, ternary_77508;
	glm::vec3 mid, dir;
	// entity crate = self;
	crate = G->self.ofs ();
	// vector mid = (crate.absmin + crate.absmax) * 0.5;
	mid = (E (crate)->absmin + E (crate)->absmax) * 0.5f;
	// vector dir = '0 0 0';
	dir = glm::vec3 (0.0f, 0.0f, 0.0f);
	// if(damage_inflictor != world && damage_inflictor != crate)
	if ((G->damage_inflictor != G->world) && (G->damage_inflictor.ofs () != crate))
	{
		// dir = normalize(mid - (damage_inflictor.absmin + damage_inflictor.absmax) * 0.5);
		dir = qbi::normalize (mid - ((E (G->damage_inflictor)->absmin + E (G->damage_inflictor)->absmax) * 0.5f));
	}
	// dprint(sprintf("crate: breaks at %v (by %s)\n", mid, damage_inflictor.classname));
	bi::dprint (bi::sprintf (qstr::crate_breaks_at_v_by_s, mid, E (G->damage_inflictor)->classname.bits ()));
	// VR_Carry_Forget(crate); // (broken in a hand)
	qc::VR_Carry_Forget (Ent (crate));
	// float k = floor(random() * 3);
	k = qbi::floor (qbi::random () * 3.0f);
	// sound(crate, CHAN_AUTO, k < 1 ? "vr/crate_break1.wav" : (k < 2 ? "vr/crate_break2.wav" : "vr/crate_break3.wav"),
	if (k < 1.0f)
	{
		ternary = qstr::vr_crate_break1_wav.id ();
	}
	else
	{
		if (k < 2.0f)
		{
			ternary_77508 = qstr::vr_crate_break2_wav.id ();
		}
		else
		{
			ternary_77508 = qstr::vr_crate_break3_wav.id ();
		}
		ternary = ternary_77508;
		// VR_Crate_Volume(1, cvar_hget(cvarh_vr_crate_break_volume)), ATTN_NORM);
	}
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_crate_break_volume);
	F (OFS_RETURN) = qc::VR_Crate_Volume (1.0f, F (OFS_RETURN));
	qc::sound (Ent (crate), G->cVR_OffHand, Str (ternary), F (OFS_RETURN), G->TRUE_);
	// dprint(sprintf("crate: break sound volume %.2f\n", VR_Crate_Volume(1, cvar_hget(cvarh_vr_crate_break_volume))));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_crate_break_volume);
	F (OFS_RETURN) = qc::VR_Crate_Volume (1.0f, F (OFS_RETURN));
	bi::dprint (bi::sprintf (qstr::crate_break_sound_volume_2f_nl, F (OFS_RETURN)));
	// particle2(mid, dir, QVR_PARTICLE_PRESET_WOODDUST, crate.vr_cratekind == 2 ? 45 : 30);
	if (E (crate)->vr_cratekind == 2.0f)
	{
		ternary_77509 = 45.0f;
	}
	else
	{
		ternary_77509 = 30.0f;
	}
	bi::particle2 (mid, dir, G->VR_GRAB_AMMO_POUCH_, ternary_77509);
	// crate.takedamage = DAMAGE_NO;
	Ent (crate).set (&qfields::takedamage, 0.0f);
	// crate.th_die = SUB_Null;
	Ent (crate).set (&qfields::th_die, G->SUB_Null);
	// crate.vr_blocksight = 0;
	Ent (crate).set (&qfields::vr_blocksight, 0.0f);
	// crate.vr_rigid = 0;
	Ent (crate).set (&qfields::vr_rigid, 0.0f);
	// crate.movetype = MOVETYPE_NONE;
	Ent (crate).set (&qfields::movetype, 0.0f);
	// crate.solid = SOLID_NOT;
	Ent (crate).set (&qfields::solid, 0.0f);
	// crate.velocity = '0 0 0';
	Ent (crate).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// crate.avelocity = '0 0 0';
	Ent (crate).set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// crate.vr_spin = '0 0 0';
	Ent (crate).set (&qfields::vr_spin, glm::vec3 (0.0f, 0.0f, 0.0f));
	// crate.model = string_null;
	Ent (crate).set (&qfields::model, G->string_null);
	// crate.modelindex = 0;
	Ent (crate).set (&qfields::modelindex, 0.0f);
	// setorigin(crate, crate.origin);
	bi::setorigin (Ent (crate), E (crate)->origin);
	// VR_Crate_Pieces(crate, mid, dir);
	qc::VR_Crate_Pieces (Ent (crate), mid, dir);
	// VR_Crate_Contents(crate, mid, dir);
	qc::VR_Crate_Contents (Ent (crate), mid, dir);
	// if(crate.target != NULLSTR)
	if (QI (QCPP_SNE (E (crate)->target, I (616))))
	{
		// activator = damage_attacker;
		G->activator = G->damage_attacker;
		// SUB_UseTargets(); // (a placed crate's "target": fired as it breaks)
		qc::SUB_UseTargets ();
	}
	// crate.vr_cratekind = 0;
	Ent (crate).set (&qfields::vr_cratekind, 0.0f);
	// crate.classname = "vr_crate_broken";
	Ent (crate).set (&qfields::classname, qstr::vr_crate_broken);
	// crate.think = SUB_Remove;
	Ent (crate).set (&qfields::think, G->SUB_Remove);
	// crate.nextthink = time + 0.1;
	Ent (crate).set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// vr_crates.qc:1043
float VR_Crate_FullHealth (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crate_FullHealth);
	float size, ternary, t1;
	// float size = propvalue(e, "size");
	size = bi::propvalue (e, qstr::size);
	// if(size <= 0)
	if (size <= 0.0f)
	{
		// size = 1;
		size = 1.0f;
	}
	// return max(0, cvar_hget(cvarh_vr_crate_health)) * (e.vr_cratekind == 2 ? 1.6 : 1) * size * size;
	t1 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_crate_health));
	if (E (e)->vr_cratekind == 2.0f)
	{
		ternary = 1.60000002f;
	}
	else
	{
		ternary = 1.0f;
	}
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
	float h, ternary;
	// e.classname = "vr_crate";
	e.set (&qfields::classname, qstr::vr_crate);
	// e.vr_cratekind = kind;
	e.set (&qfields::vr_cratekind, kind);
	// e.vr_blocksight = 1;
	e.set (&qfields::vr_blocksight, 1.0f);
	// (handtouch, VR_Carry_Setup, MOVETYPE_TOSS, SOLID_BBOX, vr_rigid 2, carry_solid, carry_rigid: the solid props' one)
	qc::VR_SolidProp_Setup (e);
	// e.vr_impact = VR_Crate_Impact;
	e.set (&qfields::vr_impact, G->VR_Crate_Impact);
	// e.velocity = '0 0 0';
	e.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// float h = VR_Crate_FullHealth(e);
	h = qc::VR_Crate_FullHealth (e);
	// e.health = max(1, h);
	e.set (&qfields::health, qbi::max_ (1.0f, h));
	// e.max_health = e.health;
	e.set (&qfields::max_health, E (e)->health);
	// e.takedamage = h > 0 ? DAMAGE_AIM : DAMAGE_NO;
	if (h > 0.0f)
	{
		ternary = G->VR_ATT_DAGGER_;
	}
	else
	{
		ternary = G->cVR_OffHand;
	}
	e.set (&qfields::takedamage, ternary);
	// e.th_die = VR_Crate_Break;
	e.set (&qfields::th_die, G->VR_Crate_Break);
	// e.th_pain = VR_Crate_Pain;
	e.set (&qfields::th_pain, G->VR_Crate_Pain);
	// setorigin(e, e.origin); // (linked as solid)
	bi::setorigin (e, E (e)->origin);
	// };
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
	float kind, ternary, t0;
	int ternary_77501;
	// float kind = (self.spawnflags & 1) ? 2 : 1;
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = 1.0f;
	}
	kind = ternary;
	// setmodel(self, kind == 2 ? "progs/vr_crate2.mdl" : "progs/vr_crate1.mdl"); // (precached: VR_Crates_Precache)
	if (kind == 2.0f)
	{
		ternary_77501 = qstr::progs_vr_crate2_mdl.id ();
	}
	else
	{
		ternary_77501 = qstr::progs_vr_crate1_mdl.id ();
	}
	bi::setmodel (G->self, Str (ternary_77501));
	// if(!crateplace(self))
	t0 = bi::crateplace (G->self);
	if (!QI (t0))
	{
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// VR_Tut_Precache(self.contents, NULLSTR); // (what its "contents" names: vr_tutorial.qc)
	qc::VR_Tut_Precache (self->contents, Str (QI (0.0f)));
	// VR_Crate_Setup(self, kind);
	qc::VR_Crate_Setup (G->self, kind);
	// };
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
	glm::vec3 half;
	// setmodel(self, "progs/vr_barrel.mdl"); // (precached: VR_Crates_Precache)
	bi::setmodel (self, qstr::progs_vr_barrel_mdl);
	// vector half = '11.5 11.5 16';
	half = glm::vec3 (11.5f, 11.5f, 16.0f);
	// if(self.spawnflags & 1)
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		// self.angles_z = 90;
		QSETF (self, fld::angles_z, 142680, 90.0f);
		// half = '16 16 11.5'; // (any yaw: the lying barrel's box round it, the physics' shape is the model's)
		half = glm::vec3 (16.0f, 16.0f, 11.5f);
	}
	// traceline(self.origin + '0 0 1', self.origin - '0 0 128', TRUE, self); // (nomonsters)
	bi::traceline (self->origin + glm::vec3 (0.0f, 0.0f, 1.0f), self->origin - glm::vec3 (0.0f, 0.0f, 128.0f), G->TRUE_, self);
	// if(trace_fraction < 1 && !trace_startsolid)
	if ((G->trace_fraction < 1.0f) && (!G->trace_startsolid))
	{
		// self.origin_z = trace_endpos_z + half_z + 0.02;
		QSETF (self, fld::origin_z, 142698, (G->trace_endpos.z + half.z) + 0.0199999996f);
	}
	// setsize(self, -1 * half, half);
	bi::setsize (self, -1.0f * half, half);
	// setorigin(self, self.origin);
	bi::setorigin (self, self->origin);
	// self.flags = self.flags | FL_ONGROUND;
	self.set (&qfields::flags, (float)((int)self->flags | (int)G->FL_ONGROUND_));
	// self.groundentity = world;
	self.set (&qfields::groundentity, G->world);
	// VR_Crate_Setup(self, 1); // (a small crate's health, pieces and sounds)
	qc::VR_Crate_Setup (self, 1.0f);
	// };
}

// vr_crates.qc:1128
void VR_Crates_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crates_Frame);
	float n, i, kind;
	int e;
	// if(vr_crates_done)
	if (G->vr_crates_done != 0.0f)
	{
		// return;
		return;
	}
	// vr_crates_done = TRUE;
	G->vr_crates_done = G->TRUE_;
	// if(spawnServerFromSaveFile)
	if (G->spawnServerFromSaveFile != 0.0f)
	{
		// return; // a saved game: its entities replace these
		return;
	}
	// float n = crateplan();
	n = bi::crateplan ();
	const auto supplies = G->deathmatch || qbi::cvar_hget (G->cvarh_vr_run_meleeonly)
	                          ? qvr::crates::Supplies {}
	                          : qvr::crates::supplies (qvr::ServerCtx {});
	// for(float i = 0; i < n; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < n))
			break;
		// entity e = spawn();
		e = bi::spawn ().ofs ();
		// setmodel(e, cratemodel(i));
		bi::cratemodel (i);
		bi::setmodel (Ent (e), Str (QI (F (OFS_RETURN))));
		// float kind = crateput(e, i); // its skin, turn, place and box
		kind = bi::crateput (Ent (e), i);
		// if(!kind)
		if (!QI (kind))
		{
			// remove(e);
			bi::remove (Ent (e));
			// continue;
			// VR_Crate_Setup(e, kind);
		}
		else
		{
			qc::VR_Crate_Setup (Ent (e), kind);
			// VR_Crowbar_OnCrate(e, i); // (a stack's top comes after the crate under it)
			qc::VR_Crowbar_OnCrate (Ent (e), i);
			// VR_FlareGun_OnCrate(e, i); // (vr_crate_flaregun; after the crowbar: it lies beside one there)
			qc::VR_FlareGun_OnCrate (Ent (e), i);
			if (const auto loot = supplies.inCrate (static_cast<int> (i)); loot != qvr::crates::Supply::None)
				Ent (e).set (&qfields::contents,
				             Str::engine (loot == qvr::crates::Supply::Bundle ? "vr_dynbundle" : "vr_dynamite"));
			// }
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
namespace qct
{
void VR_Crates_Precache ()
{
	float* const qg = qcvm->globals;
	qc::VR_Crates_Precache ();
	QCPP_DONEG ();
}
void VR_Crate_Is ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Crate_Is (Ent (I (OFS_PARM0)));
}
void VR_CratePiece_Is ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_CratePiece_Is (Ent (I (OFS_PARM0)));
}
void VR_Prop_Metal ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Prop_Metal (Ent (I (OFS_PARM0)));
}
void VR_Crate_Wooden ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Crate_Wooden (Ent (I (OFS_PARM0)));
}
void VR_Hit_Metal ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Hit_Metal (Ent (I (OFS_PARM0)));
}
void VR_Hit_Armoured ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Hit_Armoured (Ent (I (OFS_PARM0)));
}
void VR_MaterialOf ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_MaterialOf (Ent (I (OFS_PARM0)));
}
void VR_Material_Fleshy ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Material_Fleshy (F (OFS_PARM0));
}
void VR_ImpactFx ()
{
	float* const qg = qcvm->globals;
	qc::VR_ImpactFx (F (OFS_PARM0), F (OFS_PARM1), Ent (I (OFS_PARM2)), QV (OFS_PARM3), QV (OFS_PARM4), F (OFS_PARM5));
	QCPP_DONEG ();
}
void VR_Melee_HitSoundOn ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Melee_HitSoundOn (game::self (), Ent (I (OFS_PARM0)), Str (I (OFS_PARM1)), F (OFS_PARM2)).id ();
}
void VR_Blunt_HitLayer ()
{
	float* const qg = qcvm->globals;
	qc::VR_Blunt_HitLayer (Ent (I (OFS_PARM0)), F (OFS_PARM1), Ent (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_HitBlood ()
{
	float* const qg = qcvm->globals;
	qc::VR_HitBlood (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_HitNonFlesh ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_HitNonFlesh (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3));
}
void VR_HitBloodSplash ()
{
	float* const qg = qcvm->globals;
	qc::VR_HitBloodSplash (Ent (I (OFS_PARM0)), QV (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_Crate_HidesFrom ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Crate_HidesFrom (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), QV (OFS_PARM2));
}
void VR_SolidProp_Impact ()
{
	float* const qg = qcvm->globals;
	qc::VR_SolidProp_Impact (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_DoorBit_Setup ()
{
	float* const qg = qcvm->globals;
	qc::VR_DoorBit_Setup (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Crate_SlamFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Crate_SlamFrame (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Crate_SlamReleased ()
{
	float* const qg = qcvm->globals;
	qc::VR_Crate_SlamReleased (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Crate_Impact ()
{
	float* const qg = qcvm->globals;
	qc::VR_Crate_Impact (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Crate_Volume ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Crate_Volume (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_Crate_Pain ()
{
	float* const qg = qcvm->globals;
	qc::VR_Crate_Pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Crate_ShieldShot ()
{
	float* const qg = qcvm->globals;
	qc::VR_Crate_ShieldShot (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_Crate_MonsterShot ()
{
	float* const qg = qcvm->globals;
	qc::VR_Crate_MonsterShot (QV (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Crate_ShotAim ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Crate_ShotAim (QV (OFS_PARM0), QV (OFS_PARM1), Ent (I (OFS_PARM2)));
	QSETV (OFS_RETURN, r);
}
void VR_CratePiece_Gone ()
{
	float* const qg = qcvm->globals;
	qc::VR_CratePiece_Gone (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_CratePiece_Burst ()
{
	float* const qg = qcvm->globals;
	qc::VR_CratePiece_Burst (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_CratePiece_BurnAway ()
{
	float* const qg = qcvm->globals;
	qc::VR_CratePiece_BurnAway (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_CratePiece_Damage ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_CratePiece_Damage (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3));
}
void VR_CratePiece_Die ()
{
	float* const qg = qcvm->globals;
	qc::VR_CratePiece_Die (game::self ());
	QCPP_DONEG ();
}
void VR_CratePiece_Struck ()
{
	float* const qg = qcvm->globals;
	qc::VR_CratePiece_Struck (Ent (I (OFS_PARM0)), F (OFS_PARM1), Ent (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_CratePiece_Impact ()
{
	float* const qg = qcvm->globals;
	qc::VR_CratePiece_Impact (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_CratePiece_Think ()
{
	float* const qg = qcvm->globals;
	qc::VR_CratePiece_Think (game::self ());
	QCPP_DONEG ();
}
void VR_CratePiece_Touch ()
{
	float* const qg = qcvm->globals;
	qc::VR_CratePiece_Touch ();
	QCPP_DONEG ();
}
void VR_CratePiece_Setup ()
{
	float* const qg = qcvm->globals;
	qc::VR_CratePiece_Setup (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_CratePiece_MakeRoom ()
{
	float* const qg = qcvm->globals;
	qc::VR_CratePiece_MakeRoom (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Crate_Pieces ()
{
	float* const qg = qcvm->globals;
	qc::VR_Crate_Pieces (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_Crate_Item ()
{
	float* const qg = qcvm->globals;
	qc::VR_Crate_Item (QV (OFS_PARM0), F (OFS_PARM1), QV (OFS_PARM2), QV (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_Crate_Contents ()
{
	float* const qg = qcvm->globals;
	qc::VR_Crate_Contents (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_Crate_Break ()
{
	float* const qg = qcvm->globals;
	qc::VR_Crate_Break ();
	QCPP_DONEG ();
}
void VR_Crate_FullHealth ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Crate_FullHealth (Ent (I (OFS_PARM0)));
}
void VR_Crate_Setup ()
{
	float* const qg = qcvm->globals;
	qc::VR_Crate_Setup (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void vr_crate ()
{
	float* const qg = qcvm->globals;
	qc::vr_crate ();
	QCPP_DONEG ();
}
void vr_barrel ()
{
	float* const qg = qcvm->globals;
	qc::vr_barrel (game::self ());
	QCPP_DONEG ();
}
void VR_Crates_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Crates_Frame ();
	QCPP_DONEG ();
}
} // namespace qct
