// buttons.cpp -- the game code of QuakeC's buttons.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "console.h"
#include "vr/vr_tracy.h" // (QVR_TRACY_SCOPE: the game functions' zones)
#include "vr/vr_hubchoice.hpp"
#include "vr/vr_levelexit.h" // (VR_LevelExitButton)
#include "vr/vr_box3d.hpp"
#include "vr/vr_flatkick.hpp"
#include "vr/vr_flatlegsweep.hpp"
#include "vr/vr_flatpress.hpp" // (flathandpress2: flatpress::claims, VR_Button_PressBy)
#include "vr/vr_move.hpp"
#include "vr/vr_server.hpp"
#include "decls/base.h"
#include "decls/dwell.h"
#include "decls/frikbot.h"
#include "decls/hip.h"
#include "decls/honey.h"
#include "decls/orig_mon.h"
#include "decls/orig_mon_demon.h"
#include "decls/orig_mon_dog.h"
#include "decls/orig_mon_enforcer.h"
#include "decls/orig_mon_hknight.h"
#include "decls/orig_mon_knight.h"
#include "decls/orig_mon_ogre.h"
#include "decls/orig_mon_shambler.h"
#include "decls/orig_mon_soldier.h"
#include "decls/orig_mon_zombie.h"
#include "decls/rogue.h"
#include "decls/rogue_dragon.h"
#include "decls/rogue_morph.h"
#include "decls/rogue_mummy.h"
#include "decls/rogue_s.h"
#include "decls/rogue_wrath.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_mg.h"
#include "decls/vr_mg3.h"
#include "decls/vr_mg3_chthon.h"
#include "decls/vr_mg3_rknight.h"
#include "decls/vr_mg3_shub.h"
#include "decls/vr_mg3_supershambler.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "gview/buttons.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int state = 529;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int frame = 30;
constexpr int flags = 76;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_PrecacheOwnModel = 2243;
constexpr int VRButtonPressHaptic = 2244;
constexpr int button_done = 2246;
constexpr int button_return = 2247;
constexpr int button_blocked = 2248;
constexpr int button_campaign_unavailable = 2249;
constexpr int button_campaign_unavailable_text = 2250;
constexpr int button_fire = 2251;
constexpr int button_use = 2252;
constexpr int button_touch = 2253;
constexpr int button_handtouch = 2254;
constexpr int button_wpntouch = 2255;
constexpr int VR_Buttons_List = 2256;
constexpr int VR_Seg_Slab = 2257;
constexpr int VR_SegmentMeetsBox = 2258;
constexpr int VR_Button_Pressable = 2259;
constexpr int VR_Button_PressBy = 2260;
constexpr int VR_Buttons_PropFrame = 2261;
constexpr int VR_Buttons_WeaponFrame = 2262;
constexpr int VR_Button_Thrown = 2263;
constexpr int VR_Button_PressedBy = 2264;
constexpr int button_touch_any = 2265;
constexpr int button_killed = 2266;
constexpr int func_button = 2267;
constexpr int func_particle_emitter_think = 2268;
constexpr int func_particle_emitter = 2269;
constexpr int func_worldtext_banner_think = 2270;
constexpr int VR_WorldTextUtil_GetPageStringCharStartIdx = 2271;
constexpr int VR_WorldTextUtil_SetPageStringCharStartIdx = 2272;
constexpr int VR_WorldTextUtil_InitializePages = 2273;
constexpr int func_worldtext_banner = 2274;
constexpr int func_weapon_dispenser_use = 2275;
constexpr int func_weapon_dispenser = 2276;
constexpr int VR_WeaponGrabbable_Lowest = 2277;
constexpr int VR_WeaponGrabbable_Clear = 2278;
constexpr int VR_WeaponGrabbable_Make = 2279;
constexpr int func_weapon_grabbable = 2280;
constexpr int VR_WeaponClass_Spawn = 2281;
constexpr int weapon_axe = 2282;
constexpr int weapon_knight_sword = 2283;
constexpr int weapon_hknight_sword = 2284;
constexpr int weapon_dagger = 2285;
constexpr int weapon_spear = 2286;
constexpr int weapon_chainsaw = 2287;
constexpr int weapon_gruntgun = 2288;
constexpr int weapon_enfrifle = 2289;
constexpr int VR_EnemyDispenser_Model = 2290;
constexpr int VR_EnemyDispenser_Spawn = 2291;
constexpr int func_enemy_dispenser_use = 2292;
constexpr int func_enemy_dispenser = 2293;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm arcane_dimensions_is_not_installed_nl {56411}; // "Arcane Dimensions is not installed.\nOfficial Campaigns s..."
constexpr game::StrImm assertion_failure_nl_func_worldtext {56446}; // "Assertion failure!\n'func_worldtext_banner' at 750\nExpre..."
constexpr game::StrImm assertion_failure_nl_vr_worldtextutil {56438}; // "Assertion failure!\n'VR_WorldTextUtil_GetPageStringCharSt..."
constexpr game::StrImm assertion_failure_nl_vr_worldtextutil_2 {
    56439}; // "Assertion failure!\n'VR_WorldTextUtil_GetPageStringCharSt..."
constexpr game::StrImm assertion_failure_nl_vr_worldtextutil_3 {
    56440}; // "Assertion failure!\n'VR_WorldTextUtil_GetPageStringCharSt..."
constexpr game::StrImm assertion_failure_nl_vr_worldtextutil_4 {
    56442}; // "Assertion failure!\n'VR_WorldTextUtil_SetPageStringCharSt..."
constexpr game::StrImm assertion_failure_nl_vr_worldtextutil_5 {
    56443}; // "Assertion failure!\n'VR_WorldTextUtil_SetPageStringCharSt..."
constexpr game::StrImm assertion_failure_nl_vr_worldtextutil_6 {
    56444}; // "Assertion failure!\n'VR_WorldTextUtil_SetPageStringCharSt..."
constexpr game::StrImm assertion_failure_nl_vr_worldtextutil_7 {
    56445}; // "Assertion failure!\n'VR_WorldTextUtil_InitializePages' at..."
constexpr game::StrImm box {56425}; // "box"
constexpr game::StrImm button_hand_g_at_v_0f {56418}; // "button:   hand %g at %v, %.0f from the button's middle %v..."
constexpr game::StrImm button_hand_g_holds_s_box {56423}; // "button: hand %g holds %s, box %v to %v, reach %.1f\n"
constexpr game::StrImm button_hand_g_weapon_line_v {56427}; // "button: hand %g weapon line %v to %v, reach %.1f\n"
constexpr game::StrImm button_s_in_frame_0f_by {56402}; // "button: %s in, frame %.0f, by %s\n"
constexpr game::StrImm button_s_target_s_pressed_by {56416}; // "button: %s (target \"%s\") pressed by %s: %s\n"
constexpr game::StrImm buttons_airbut1_wav {56434}; // "buttons/airbut1.wav"
constexpr game::StrImm buttons_switch02_wav {56436}; // "buttons/switch02.wav"
constexpr game::StrImm buttons_switch04_wav {56437}; // "buttons/switch04.wav"
constexpr game::StrImm buttons_switch21_wav {56435}; // "buttons/switch21.wav"
constexpr game::StrImm campaign_unavailable_restore_its_owned {
    56414}; // "Campaign unavailable. Restore its owned data; Quake is av..."
constexpr game::StrImm congratulations_you_have_hands_nl {56420}; // "Congratulations! You have hands.\n"
constexpr game::StrImm dwell_is_not_installed_nl_official {56412}; // "Dwell is not installed.\nOfficial Campaigns says what it ..."
constexpr game::StrImm effects_button {56419}; // "EFFECTS BUTTON!"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm func_button {54047}; // "func_button"
constexpr game::StrImm hand_g {54540}; // "hand %g"
constexpr game::StrImm mge2m2_electrode_button {56415}; // "mge2m2_electrode_button"
constexpr game::StrImm misc_sacrifice {56478}; // "misc_sacrifice"
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm monster_army_infected {56472}; // "monster_army_infected"
constexpr game::StrImm monster_demodog {55938}; // "monster_demodog"
constexpr game::StrImm monster_demon1 {53520}; // "monster_demon1"
constexpr game::StrImm monster_dog {53519}; // "monster_dog"
constexpr game::StrImm monster_dragon {53660}; // "monster_dragon"
constexpr game::StrImm monster_enforcer {53646}; // "monster_enforcer"
constexpr game::StrImm monster_enforcer_infected {56474}; // "monster_enforcer_infected"
constexpr game::StrImm monster_ghost {56477}; // "monster_ghost"
constexpr game::StrImm monster_gremlin {53518}; // "monster_gremlin"
constexpr game::StrImm monster_hell_knight {53638}; // "monster_hell_knight"
constexpr game::StrImm monster_hell_knight_infected {56475}; // "monster_hell_knight_infected"
constexpr game::StrImm monster_knight {53524}; // "monster_knight"
constexpr game::StrImm monster_knight_infected {56473}; // "monster_knight_infected"
constexpr game::StrImm monster_lava_man {53859}; // "monster_lava_man"
constexpr game::StrImm monster_morph {53776}; // "monster_morph"
constexpr game::StrImm monster_mummy {53721}; // "monster_mummy"
constexpr game::StrImm monster_ogre {53624}; // "monster_ogre"
constexpr game::StrImm monster_ogre_marksman {53665}; // "monster_ogre_marksman"
constexpr game::StrImm monster_ogre_rocket {53870}; // "monster_ogre_rocket"
constexpr game::StrImm monster_oldone_new {53860}; // "monster_oldone_new"
constexpr game::StrImm monster_orb {53627}; // "monster_orb"
constexpr game::StrImm monster_ranged_knight {53640}; // "monster_ranged_knight"
constexpr game::StrImm monster_scourge {53656}; // "monster_scourge"
constexpr game::StrImm monster_shalrath {53653}; // "monster_shalrath"
constexpr game::StrImm monster_shambler {53630}; // "monster_shambler"
constexpr game::StrImm monster_shub_eye {53861}; // "monster_shub_eye"
constexpr game::StrImm monster_shub_seeker {53862}; // "monster_shub_seeker"
constexpr game::StrImm monster_slime {56476}; // "monster_slime"
constexpr game::StrImm monster_super_shambler {53773}; // "monster_super_shambler"
constexpr game::StrImm monster_super_wrath {53774}; // "monster_super_wrath"
constexpr game::StrImm monster_sword {53775}; // "monster_sword"
constexpr game::StrImm monster_szombie {56479}; // "monster_szombie"
constexpr game::StrImm monster_tarbaby {53521}; // "monster_tarbaby"
constexpr game::StrImm monster_wizard {53633}; // "monster_wizard"
constexpr game::StrImm monster_wrath {53644}; // "monster_wrath"
constexpr game::StrImm monster_zombie {53635}; // "monster_zombie"
constexpr game::StrImm needs_dawn_of_the_machine_from {56481}; // "Needs Dawn of the Machine (from the Quake re-release)"
constexpr game::StrImm needs_dissolution_of_eternity_a_quake {56483}; // "Needs Dissolution of Eternity (a Quake mission pack)"
constexpr game::StrImm needs_scourge_of_armagon_a_quake {56484}; // "Needs Scourge of Armagon (a Quake mission pack)"
constexpr game::StrImm needs_the_full_quake_not_the {56482}; // "Needs the full Quake (not the shareware)"
constexpr game::StrImm nl_unavailable {56433}; // "\n(unavailable)"
constexpr game::StrImm owned {56480}; // "owned/"
constexpr game::StrImm owned_mg3_progs_dog_explosive_mdl {56459}; // "owned/mg3/progs/dog_explosive.mdl"
constexpr game::StrImm owned_mg3_progs_lavaman_mdl {56463}; // "owned/mg3/progs/lavaman.mdl"
constexpr game::StrImm owned_mg3_progs_ogre_rocket_mdl {56458}; // "owned/mg3/progs/ogre_rocket.mdl"
constexpr game::StrImm owned_mg3_progs_player_hanging_animated {56462}; // "owned/mg3/progs/player_hanging_animated.mdl"
constexpr game::StrImm owned_mg3_progs_rknight_mdl {56460}; // "owned/mg3/progs/rknight.mdl"
constexpr game::StrImm owned_mg3_progs_shambler_blood_mdl {56464}; // "owned/mg3/progs/shambler_blood.mdl"
constexpr game::StrImm owned_mg3_progs_teleporter_eye_blink {56461}; // "owned/mg3/progs/teleporter_eye_blink.mdl"
constexpr game::StrImm owned_mg3_progs_teleporter_eye_mdl {56465}; // "owned/mg3/progs/teleporter_eye.mdl"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_boss_mdl {56466}; // "progs/boss.mdl"
constexpr game::StrImm progs_demon_mdl {55468}; // "progs/demon.mdl"
constexpr game::StrImm progs_dog_mdl {55469}; // "progs/dog.mdl"
constexpr game::StrImm progs_dragon_mdl {56457}; // "progs/dragon.mdl"
constexpr game::StrImm progs_e1_mon_kami_mdl {56467}; // "progs/e1/mon_kami.mdl"
constexpr game::StrImm progs_e2_mon_brute_mdl {56469}; // "progs/e2/mon_brute.mdl"
constexpr game::StrImm progs_e2_mon_excavator_mdl {56470}; // "progs/e2/mon_excavator.mdl"
constexpr game::StrImm progs_enforcer_mdl {55470}; // "progs/enforcer.mdl"
constexpr game::StrImm progs_grem_mdl {56451}; // "progs/grem.mdl"
constexpr game::StrImm progs_hknight_mdl {55472}; // "progs/hknight.mdl"
constexpr game::StrImm progs_knight_mdl {55473}; // "progs/knight.mdl"
constexpr game::StrImm progs_mon_d1boss_mdl {56471}; // "progs/mon_d1boss.mdl"
constexpr game::StrImm progs_morph_eg_mdl {56456}; // "progs/morph_eg.mdl"
constexpr game::StrImm progs_mummy_mdl {56453}; // "progs/mummy.mdl"
constexpr game::StrImm progs_ogre_mdl {55360}; // "progs/ogre.mdl"
constexpr game::StrImm progs_player_mdl {55482}; // "progs/player.mdl"
constexpr game::StrImm progs_s_wrath_mdl {56455}; // "progs/s_wrath.mdl"
constexpr game::StrImm progs_scor_mdl {56452}; // "progs/scor.mdl"
constexpr game::StrImm progs_shalrath_mdl {55477}; // "progs/shalrath.mdl"
constexpr game::StrImm progs_sword_mdl {53587}; // "progs/sword.mdl"
constexpr game::StrImm progs_tarbaby_mdl {56450}; // "progs/tarbaby.mdl"
constexpr game::StrImm progs_wrath_mdl {56454}; // "progs/wrath.mdl"
constexpr game::StrImm progs_zombie_mdl {55615}; // "progs/zombie.mdl"
constexpr game::StrImm quoth_is_not_installed_nl_official {56413}; // "Quoth is not installed.\nOfficial Campaigns says what it ..."
constexpr game::StrImm s_on_it {56429}; // "%s on it"
constexpr game::StrImm s_thrown_at_it_0f_u {56431}; // "%s thrown at it, %.0f u/s"
constexpr game::StrImm shape {56424}; // "shape"
constexpr game::StrImm star {55122}; // "*"
constexpr game::StrImm stepped_on {56430}; // "stepped on"
constexpr game::StrImm the_body_hands_not_tracked {56421}; // "the body (hands not tracked)"
constexpr game::StrImm the_line_from_hand_g_to {56422}; // "the line from hand %g to its muzzle"
constexpr game::StrImm the_s_held_in_hand_g {56426}; // "the %s held in hand %g (its %s)"
constexpr game::StrImm the_weapon_in_hand_g_all {56428}; // "the weapon in hand %g (all of it: %v to %v)"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm used_or_shot {56417}; // "used or shot"
constexpr game::StrImm vr_activestartpaknameidx_1 {56403}; // "vr_activestartpaknameidx 1; "
constexpr game::StrImm vr_activestartpaknameidx_2 {56404}; // "vr_activestartpaknameidx 2; "
constexpr game::StrImm vr_activestartpaknameidx_3 {56405}; // "vr_activestartpaknameidx 3; "
constexpr game::StrImm vr_activestartpaknameidx_4 {56406}; // "vr_activestartpaknameidx 4; "
constexpr game::StrImm vr_activestartpaknameidx_5 {56407}; // "vr_activestartpaknameidx 5; "
constexpr game::StrImm vr_activestartpaknameidx_6 {56408}; // "vr_activestartpaknameidx 6; "
constexpr game::StrImm vr_activestartpaknameidx_7 {56409}; // "vr_activestartpaknameidx 7; "
constexpr game::StrImm vr_activestartpaknameidx_8 {56410}; // "vr_activestartpaknameidx 8; "
constexpr game::StrImm vr_continue {56432}; // "vr_continue"
constexpr game::StrImm vr_smallgib {55205}; // "vr_smallgib"
constexpr game::StrImm vr_test_statue {56485}; // "vr_test_statue"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// buttons.qc:8
void VR_PrecacheOwnModel (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PrecacheOwnModel);
	// if(strlen(self.model) > 0 && substring(self.model, 0, 1) != "*")
	if (bi::strlen (self->model) > 0.0f && QCPP_SNE (bi::substring (self->model, 0.0f, 1.0f).id (), qstr::star))
	{
		// precache_model(self.model);
		bi::precache_model (self->model);
	}
	// };
}

// buttons.qc:16
void VRButtonPressHaptic (Ent entPlayer)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRButtonPressHaptic);
	float t0;
	// if(!entPlayer.ishuman)
	if (!QI (E (entPlayer)->ishuman))
	{
		// return;
		return;
	}
	// entity oldSelf = self;
	// self = entPlayer;
	const SelfScope selfScope (entPlayer);
	// if(VRIsTouchingHandFake(entPlayer))
	t0 = qc::VRIsTouchingHandFake (entPlayer) != 0.0f;
	if (QI (t0))
	{
		// haptic(0, 0.0, 0.3, 75, 1.0);
		bi::haptic (0.0f, 0.0f, 0.300000012f, 75.0f, 1.0f);
		// haptic(1, 0.0, 0.3, 75, 1.0);
		bi::haptic (1.0f, 0.0f, 0.300000012f, 75.0f, 1.0f);
		// else
		// haptic(VRGetTouchingHand(entPlayer), 0.0, 0.3, 75, 1.0);
	}
	else
	{
		bi::haptic (qc::VRGetTouchingHand (entPlayer), 0.0f, 0.300000012f, 75.0f, 1.0f);
		// self = oldSelf;
	}
	// }
}

// buttons.qc:38
void button_wait ()
{
	QCPP_ENTERF (2245);
	int t0;
	// self.state = STATE_TOP;
	QSETF (G->self, fld::state, 176482, 0.0f);
	// self.nextthink = self.ltime + self.wait;
	t0 = QI (E (G->self)->ltime + E (G->self)->wait);
	QSETF (G->self, fld::nextthink, 176487, QF (t0));
	// self.think = button_return;
	QSETI (G->self, fld::think, 176489, G->button_return);
	// activator = self.enemy;
	G->activator = E (G->self)->enemy;
	// SUB_UseTargets();
	qc::SUB_UseTargets ();
	// self.frame = 1;            // use alternate textures
	QSETF (G->self, fld::frame, 176493, 1.0f);
	// if(cvar_hget(cvarh_vr_debug_wallbuttons))
	t0 = QI (qbi::cvar_hget (G->cvarh_vr_debug_wallbuttons) != 0.0f);
	if (t0)
	{
		// dprint(sprintf("button: %s in, frame %.0f, by %s\n", self.model, self.frame, self.enemy.classname));
		bi::dprint (bi::sprintf (qstr::button_s_in_frame_0f_by,
		                         E (G->self)->model.bits (),
		                         E (G->self)->frame,
		                         E (E (G->self)->enemy)->classname.bits ()));
	}
	// };
	QCPP_LEAVE ();
	return;
}

// buttons.qc:52
void button_done (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::button_done);
	// self.state = STATE_BOTTOM;
	self.set (&qfields::state, qk::STATE_BOTTOM);
	// };
}

// buttons.qc:57
void button_return (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::button_return);
	glm::vec3 porg;
	// porg_x = self.absmin_x + ((self.absmax_x - self.absmin_x) / 2);
	porg.x = self->absmin.x + ((self->absmax.x - self->absmin.x) / 2.0f);
	// porg_y = self.absmin_y + ((self.absmax_y - self.absmin_y) / 2);
	porg.y = self->absmin.y + ((self->absmax.y - self->absmin.y) / 2.0f);
	// porg_z = self.absmin_z + ((self.absmax_z - self.absmin_z) / 2);
	porg.z = self->absmin.z + ((self->absmax.z - self->absmin.z) / 2.0f);
	// particle2(porg, '0 0 0', QVR_PARTICLE_PRESET_SPARKS, 64);
	bi::particle2 (porg, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_SPARKS, 64.0f);
	// self.state = STATE_DOWN;
	self.set (&qfields::state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// SUB_CalcMove (self.pos1, self.speed, button_done);
	qc::SUB_CalcMove (self, self->pos1, self->speed, G->button_done);
	// self.frame = 0;            // use normal textures
	self.set (&qfields::frame, 0.0f);
	// if(self.health)
	if (self->health != 0.0f)
	{
		// self.takedamage = DAMAGE_YES;    // can be shot again
		self.set (&qfields::takedamage, qk::DAMAGE_YES);
	}
	// };
}

// buttons.qc:76
void button_blocked ()
{
	const FnFrame frame (fnum::button_blocked);
	// };
}

// buttons.qc:87
float button_campaign_unavailable (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::button_campaign_unavailable);
	float t0;
	int prefix;
	// if(self.buttonEffect != 3) return FALSE;
	if (self->buttonEffect != 3.0f)
	{
		return 0.0f;
	}
	// string prefix = substring(self.targetname, 0, 28);
	prefix = bi::substring (self->targetname, 0.0f, 28.0f).id ();
	// if(prefix == "vr_activestartpaknameidx 1; ") return !VR_Pack_Hipnotic();
	if (QCPP_SEQ (prefix, qstr::vr_activestartpaknameidx_1))
	{
		t0 = !qc::VR_Pack_Hipnotic ();
		return t0;
	}
	// if(prefix == "vr_activestartpaknameidx 2; ") return !VR_Pack_Rogue();
	if (QCPP_SEQ (prefix, qstr::vr_activestartpaknameidx_2))
	{
		t0 = !qc::VR_Pack_Rogue ();
		return t0;
	}
	// if(prefix == "vr_activestartpaknameidx 3; ") return cvar_hget(cvarh_vr_dopa_status) != 1;
	if (QCPP_SEQ (prefix, qstr::vr_activestartpaknameidx_3))
	{
		t0 = qbi::cvar_hget (G->cvarh_vr_dopa_status) != 1.0f;
		return t0;
	}
	// if(prefix == "vr_activestartpaknameidx 4; ") return cvar_hget(cvarh_vr_mg1_status) != 1;
	if (QCPP_SEQ (prefix, qstr::vr_activestartpaknameidx_4))
	{
		t0 = qbi::cvar_hget (G->cvarh_vr_mg1_status) != 1.0f;
		return t0;
	}
	// if(prefix == "vr_activestartpaknameidx 5; ") return cvar_hget(cvarh_vr_mg3_status) != 1;
	if (QCPP_SEQ (prefix, qstr::vr_activestartpaknameidx_5))
	{
		t0 = qbi::cvar_hget (G->cvarh_vr_mg3_status) != 1.0f;
		return t0;
	}
	// if(prefix == "vr_activestartpaknameidx 6; ") return cvar_hget(cvarh_vr_ad_status) != 1;
	if (QCPP_SEQ (prefix, qstr::vr_activestartpaknameidx_6))
	{
		t0 = qbi::cvar_hget (G->cvarh_vr_ad_status) != 1.0f;
		return t0;
	}
	// if(prefix == "vr_activestartpaknameidx 7; ") return cvar_hget(cvarh_vr_dwell_status) != 1;
	if (QCPP_SEQ (prefix, qstr::vr_activestartpaknameidx_7))
	{
		t0 = qbi::cvar_hget (G->cvarh_vr_dwell_status) != 1.0f;
		return t0;
	}
	// if(prefix == "vr_activestartpaknameidx 8; ") return cvar_hget(cvarh_vr_quoth_status) != 1;
	if (QCPP_SEQ (prefix, qstr::vr_activestartpaknameidx_8))
	{
		t0 = qbi::cvar_hget (G->cvarh_vr_quoth_status) != 1.0f;
		return t0;
	}
	// return FALSE;
	return 0.0f;
}

// buttons.qc:103
Str button_campaign_unavailable_text (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::button_campaign_unavailable_text);
	int prefix;
	// string prefix = substring(self.targetname, 0, 28);
	prefix = bi::substring (self->targetname, 0.0f, 28.0f).id ();
	// if(prefix == "vr_activestartpaknameidx 6; ") return "Arcane Dimensions is not installed.\nOfficial Campaigns says what it needs.";
	if (QCPP_SEQ (prefix, qstr::vr_activestartpaknameidx_6))
	{
		return qstr::arcane_dimensions_is_not_installed_nl;
	}
	// if(prefix == "vr_activestartpaknameidx 7; ") return "Dwell is not installed.\nOfficial Campaigns says what it needs.";
	if (QCPP_SEQ (prefix, qstr::vr_activestartpaknameidx_7))
	{
		return qstr::dwell_is_not_installed_nl_official;
	}
	// if(prefix == "vr_activestartpaknameidx 8; ") return "Quoth is not installed.\nOfficial Campaigns says what it needs.";
	if (QCPP_SEQ (prefix, qstr::vr_activestartpaknameidx_8))
	{
		return qstr::quoth_is_not_installed_nl_official;
	}
	// return "Campaign unavailable. Restore its owned data; Quake is available.";
	return qstr::campaign_unavailable_restore_its_owned;
}

// A headset's button ("{vronly}" first in its label: the hub's VR Calibration) never answers a player on a flat screen.
static bool buttonRefuses (Ent self, Ent player)
{
	return qvr::flatpress::refuses (NUM_FOR_EDICT (PROG_TO_EDICT (player.ofs ())),
	                                NUM_FOR_EDICT (PROG_TO_EDICT (self.ofs ())));
}

// buttons.qc:112
void button_fire (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::button_fire);
	float h, t0;
	int t1 = I (80712); // (read before written on a path: the VM's slot)
	int ternary;
	glm::vec3 hp, ternary_77504, v0;
	// if(self.buttonEffect == 3 && !(self.enemy.flags & FL_CLIENT))
	t0 = self->buttonEffect == 3.0f;
	if (QI (t0))
	{
		t1 = QI (!(float)((int)E (self->enemy)->flags & (int)qk::FL_CLIENT));
	}
	if (t0 && QF (t1))
	{
		// return;
		return;
	}
	if (buttonRefuses (self, self->enemy))
	{
		return;
	}
	// if(VR_AD_ButtonFire()) return; // AD support: preserve AD targets and states
	t0 = qc::VR_AD_ButtonFire (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if(button_campaign_unavailable())
	t0 = qc::button_campaign_unavailable (self) != 0.0f;
	if (QI (t0))
	{
		// if(self.enemy.classname == "player")
		if (QCPP_SEQ (E (self->enemy)->classname, qstr::player))
		{
			// centerprint(self.enemy, button_campaign_unavailable_text());
			I (OFS_RETURN) = qc::button_campaign_unavailable_text (self).id ();
			qc::centerprint (self->enemy, Str (QI (F (OFS_RETURN))));
		}
		// return;
		return;
	}
	// if(self.state == STATE_UP || self.state == STATE_TOP || self.state == STATE_DISABLED)
	t0 = self->state == qk::STATE_UP;
	if (!QI (t0))
	{
		t1 = QI (self->state == qk::STATE_TOP);
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (self->state == qk::STATE_DISABLED);
	}
	if (t0 || QF (t1))
	{
		// return;
		return;
	}
	// if(MG1_Campaign() && self.classname == "mge2m2_electrode_button") {
	t0 = qc::MG1_Campaign ();
	t1 = QI (t0 != 0.0f);
	if (t1)
	{
		t1 = QI (QCPP_SEQ (self->classname, qstr::mge2m2_electrode_button));
	}
	if (t0 && QF (t1))
	{
		// if(self.MG1_electrode_pressed) return;
		if (self->MG1_electrode_pressed != 0.0f)
		{
			return;
		}
		// MG1_ElectrodePressed();
		qc::MG1_ElectrodePressed (self);
	}
	// if(cvar_hget(cvarh_vr_debug_wallbuttons))
	t0 = qbi::cvar_hget (G->cvarh_vr_debug_wallbuttons) != 0.0f;
	if (QI (t0))
	{
		// dprint(sprintf("button: %s (target \"%s\") pressed by %s: %s\n", self.model, self.target, self.enemy.classname,
		t0 = self->enemy.bits ();
		// vr_button_how != NULLSTR ? vr_button_how : "used or shot"));
		if (QI (QCPP_SNE (G->vr_button_how, I (616))))
		{
			ternary = G->vr_button_how.id ();
		}
		else
		{
			ternary = qstr::used_or_shot.id ();
		}
		bi::dprint (bi::sprintf (qstr::button_s_target_s_pressed_by,
		                         self->model.bits (),
		                         self->target.bits (),
		                         E (QI (t0))->classname.bits (),
		                         ternary));
		// if(self.enemy.classname == "player")
		if (QCPP_SEQ (E (self->enemy)->classname, qstr::player))
		{
			// float h = VRGetTouchingHand(self.enemy);
			h = qc::VRGetTouchingHand (self->enemy);
			// vector hp = h == cVR_OffHand ? self.enemy.offhandpos : self.enemy.handpos;
			if (h == qk::cVR_OffHand)
			{
				ternary_77504 = E (self->enemy)->offhandpos;
			}
			else
			{
				ternary_77504 = E (self->enemy)->handpos;
			}
			hp = ternary_77504;
			// h, hp, vlen(hp - realorigin(self)), realorigin(self), vlen(hp - self.enemy.origin), self.enemy.origin,
			t0 = qbi::vlen (hp - qc::realorigin (self));
			QSETV (OFS_RETURN, qc::realorigin (self));
			QSETV (OFS_PARM0, hp - E (self->enemy)->origin);
			v0 = QV (OFS_RETURN);
			QCPP_BUILTIN (176715, 1, 11); // vlen
			// time));
			bi::dprint (
			    bi::sprintf (qstr::button_hand_g_at_v_0f, h, hp, t0, v0, F (OFS_RETURN), E (self->enemy)->origin, G->time));
		}
		// vr_button_how = NULLSTR;
	}
	G->vr_button_how = game::Str (QI (0.0f));
	// particle2(realorigin(self), '0 0 0', QVR_PARTICLE_PRESET_SPARKS, 64);
	QSETV (OFS_PARM0, qc::realorigin (self));
	QSETV (OFS_PARM1, glm::vec3 (0.0f, 0.0f, 0.0f));
	F (OFS_PARM2) = qk::QVR_PARTICLE_PRESET_SPARKS;
	F (OFS_PARM3) = 64.0f;
	QCPP_BUILTIN (176735, 4, 67); // particle2
	// if(MG_WorldCampaign() && self.items) {
	t0 = qc::MG_WorldCampaign ();
	if (t0 && self->items)
	{
		// sound(self, CHAN_ITEM, self.noise4, 1, ATTN_NORM);
		qc::sound (self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, self->noise4, 1.0f, qk::ATTN_NORM);
		// if(MGH_Active()) MGH_horde_key_spend(self.items);
		t0 = qc::MGH_Active () != 0.0f;
		if (QI (t0))
		{
			qc::MGH_horde_key_spend (self->items);
		}
		// if(!(self.spawnflags & 32)) self.items = 0;
		if (!QI ((float)((int)self->spawnflags & (int)32.0f)))
		{
			self.set (&qfields::items, 0.0f);
		}
		// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
	}
	qc::sound (self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	// self.state = STATE_UP;
	self.set (&qfields::state, qk::STATE_UP);
	// SUB_CalcMove(self.pos2, self.speed, button_wait);
	qc::SUB_CalcMove (self, self->pos2, self->speed, G->button_wait);
	// if(self.buttonEffect == 1) // Test
	if (self->buttonEffect == 1.0f)
	{
		// bprint("EFFECTS BUTTON!");
		bi::bprint (qstr::effects_button);
		// };
		return;
	}
	// else if(self.buttonEffect == 2) // Tutorial button
	if (self->buttonEffect == 2.0f)
	{
		// bprint("Congratulations! You have hands.\n");
		bi::bprint (qstr::congratulations_you_have_hands_nl);
		// };
		return;
	}
	// else if(self.buttonEffect == 3) // Command button
	if (self->buttonEffect == 3.0f)
	{
		// localcmd(self.targetname);
		VR_LevelExitButton (); // (a map it starts comes through the fade)
		bi::localcmd (self->targetname);
	}
	// };
}

// buttons.qc:185
void button_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::button_use);
	// self.enemy = activator;
	self.set (&qfields::enemy, G->activator);
	// button_fire();
	qc::button_fire (self);
	// };
}

// buttons.qc:191
void button_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::button_touch);
	const Ent self = game::self ();
	float t1 = F (80712); // (read before written on a path: the VM's slot)
	float t0;
	// if(VR_AD_ButtonTouch()) return; // AD support
	t0 = qc::VR_AD_ButtonTouch () != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if(other.classname != "player")
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		// return;
		return;
	}
	// if(self.state == STATE_UP || self.state == STATE_TOP || self.state == STATE_DISABLED)
	t0 = self->state == qk::STATE_UP;
	if (!QI (t0))
	{
		t1 = self->state == qk::STATE_TOP;
	}
	if ((t0 || t1) || self->state == qk::STATE_DISABLED)
	{
		// vr_button_how = NULLSTR;
		G->vr_button_how = game::Str (QI (0.0f));
		// return;
		return;
	}
	// if(!MG_ButtonCanTouch(other)) return;
	t0 = qc::MG_ButtonCanTouch (self, G->other);
	if (!QI (t0) || buttonRefuses (self, G->other))
	{
		return;
	}
	// VRButtonPressHaptic(other);
	qc::VRButtonPressHaptic (G->other);
	// self.enemy = other;
	self.set (&qfields::enemy, G->other);
	// button_fire();
	qc::button_fire (self);
	// };
}

// buttons.qc:219
void button_handtouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::button_handtouch);
	int ternary, t0;
	// if(other.classname == "player")
	if (QCPP_SEQ (E (G->other)->classname, qstr::player))
	{
		// vr_button_how = VRIsTouchingHandFake(other) ? "the body (hands not tracked)" :
		t0 = QI (qc::VRIsTouchingHandFake (G->other) != 0.0f);
		if (t0)
		{
			ternary = qstr::the_body_hands_not_tracked.id ();
			// sprintf("hand %g", VRGetTouchingHand(other));
		}
		else
		{
			F (OFS_RETURN) = qc::VRGetTouchingHand (G->other);
			ternary = bi::sprintf (qstr::hand_g, F (OFS_RETURN)).id ();
		}
		G->vr_button_how = game::Str (ternary);
	}
	// button_touch();
	qc::button_touch ();
	// };
}

// buttons.qc:229
void button_wpntouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::button_wpntouch);
	// if(other.classname == "player")
	if (QCPP_SEQ (E (G->other)->classname, qstr::player))
	{
		// vr_button_how = sprintf("the line from hand %g to its muzzle", VRGetTouchingHand(other));
		F (OFS_RETURN) = qc::VRGetTouchingHand (G->other);
		G->vr_button_how = game::Str (bi::sprintf (qstr::the_line_from_hand_g_to, F (OFS_RETURN)).id ());
	}
	// button_touch();
	qc::button_touch ();
	// };
}

// buttons.qc:246
void VR_Buttons_List ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Buttons_List);
	float t1 = F (80712); // (read before written on a path: the VM's slot)
	float t0, t2;
	int b;
	// vr_buttons = world;
	G->vr_buttons = G->world;
	// entity b = nextent(world);
	b = bi::nextent (G->world).ofs ();
	// while(b != world)
	for (;;)
	{
		frame.loop ();
		if (!(b != G->world.ofs ()))
			break;
		// if(b.classname != "func_button" && !(MG1_Campaign() && b.classname == "mge2m2_electrode_button")) { b = nextent(b); continue; }
		t0 = QCPP_SNE (E (b)->classname, qstr::func_button);
		if (QI (t0))
		{
			t1 = qc::MG1_Campaign ();
			t2 = t1 != 0.0f;
			if (QI (t2))
			{
				t2 = QCPP_SEQ (E (b)->classname, qstr::mge2m2_electrode_button);
			}
			t1 = !(t1 && t2);
		}
		if (t0 && t1)
		{
			b = bi::nextent (Ent (b)).ofs ();
			continue;
		}
		// if(b.vr_wpntouch == button_wpntouch)
		if (E (b)->vr_wpntouch == G->button_wpntouch)
		{
			// b.vr_button_next = vr_buttons;
			Ent (b).set (&qfields::vr_button_next, G->vr_buttons);
			// vr_buttons = b;
			G->vr_buttons = Ent (b);
		}
		// b = nextent(b);
		b = bi::nextent (Ent (b)).ofs ();
	}
	// }
	// vr_buttons_listed = TRUE;
	G->vr_buttons_listed = 1.0f;
	// };
}

// buttons.qc:266
float VR_Seg_Slab (float xA, float xD, float xLo, float xHi)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Seg_Slab);
	float ta, tb, t0;
	// if(fabs(xD) < 0.001)
	t0 = qbi::fabs (xD) < 0.00100000005f;
	if (QI (t0))
	{
		// return xA >= xLo && xA <= xHi;
		return (xA >= xLo) && (xA <= xHi);
	}
	// float ta = (xLo - xA) / xD;
	ta = (xLo - xA) / xD;
	// float tb = (xHi - xA) / xD;
	tb = (xHi - xA) / xD;
	// vr_seg_t0 = max(vr_seg_t0, min(ta, tb));
	G->vr_seg_t0 = qbi::max_ (G->vr_seg_t0, qbi::min_ (ta, tb));
	// vr_seg_t1 = min(vr_seg_t1, max(ta, tb));
	G->vr_seg_t1 = qbi::min_ (G->vr_seg_t1, qbi::max_ (ta, tb));
	// return vr_seg_t0 <= vr_seg_t1;
	return G->vr_seg_t0 <= G->vr_seg_t1;
}

// buttons.qc:279
float VR_SegmentMeetsBox (glm::vec3 xA, glm::vec3 xB, float xR, glm::vec3 xLo, glm::vec3 xHi)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SegmentMeetsBox);
	float t3;
	glm::vec3 d, r;
	// vector d = xB - xA;
	d = xB - xA;
	// vector r = '1 1 1' * xR;
	r = glm::vec3 (1.0f, 1.0f, 1.0f) * xR;
	// xLo = xLo - r;
	xLo = xLo - r;
	// xHi = xHi + r;
	xHi = xHi + r;
	// vr_seg_t0 = 0;
	G->vr_seg_t0 = 0.0f;
	// vr_seg_t1 = 1;
	G->vr_seg_t1 = 1.0f;
	// if(!VR_Seg_Slab(xA_x, d_x, xLo_x, xHi_x))
	t3 = qc::VR_Seg_Slab (xA.x, d.x, xLo.x, xHi.x);
	if (!QI (t3))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!VR_Seg_Slab(xA_y, d_y, xLo_y, xHi_y))
	t3 = qc::VR_Seg_Slab (xA.y, d.y, xLo.y, xHi.y);
	if (!QI (t3))
	{
		// return FALSE;
		return 0.0f;
	}
	// return VR_Seg_Slab(xA_z, d_z, xLo_z, xHi_z);
	return qc::VR_Seg_Slab (xA.z, d.z, xLo.z, xHi.z);
}

// buttons.qc:299
float VR_Button_Pressable (Ent xButton)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Button_Pressable);
	float t0;
	int t1 = I (80712); // (read before written on a path: the VM's slot)
	// if(!VR_AD_ButtonEnabled(xButton)) return FALSE; // AD support: an AD button its map has disabled (vr_ad_bridge.qc)
	t0 = qc::VR_AD_ButtonEnabled (xButton);
	if (!QI (t0))
	{
		return 0.0f;
	}
	// return xButton.solid == SOLID_BSP && xButton.vr_wpntouch == button_wpntouch && xButton.state != STATE_UP &&
	t0 = E (xButton)->solid == qk::SOLID_BSP;
	if (QI (t0))
	{
		t1 = QI (E (xButton)->vr_wpntouch == G->button_wpntouch);
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (E (xButton)->state != qk::STATE_UP);
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		// xButton.state != STATE_TOP && xButton.state != STATE_DISABLED;
		t1 = QI (E (xButton)->state != qk::STATE_TOP);
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (E (xButton)->state != qk::STATE_DISABLED);
	}
	return t0 && QF (t1);
}

// buttons.qc:307. Hand -1: a foot (no buzz in a hand).
void VR_Button_PressBy (Ent xPlayer, float xHand, Ent xButton)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Button_PressBy);
	int oself, t0;
	const bool foot = xHand < 0.0f;
	// (flathandpress2: a weapon or a prop never presses a wall button a flat hand reaches for: the hand's touch does. A kick
	// at it is meant.)
	if ((!foot && qvr::flatpress::claims (NUM_FOR_EDICT (PROG_TO_EDICT (xPlayer.ofs ())),
	                                      NUM_FOR_EDICT (PROG_TO_EDICT (xButton.ofs ())))) ||
	    buttonRefuses (xButton, xPlayer))
	{
		return;
	}
	// xPlayer.touchinghand = xHand; // the buzz's hand (VRButtonPressHaptic)
	if (!foot)
	{
		xPlayer.set (&qfields::touchinghand, xHand);
	}
	// entity oself = self;
	oself = G->self.ofs ();
	// self = xButton;
	G->self = xButton;
	// if(!MG_ButtonCanTouch(xPlayer)) { self = oself; return; }
	t0 = QI (qc::MG_ButtonCanTouch (game::self (), xPlayer));
	if (!t0)
	{
		G->self = Ent (oself);
		return;
	}
	// self.enemy = xPlayer;
	game::self ().set (&qfields::enemy, xPlayer);
	// VRButtonPressHaptic(xPlayer);
	if (!foot)
	{
		qc::VRButtonPressHaptic (xPlayer);
	}
	// button_fire();
	qc::button_fire (game::self ());
	// self = oself;
	G->self = Ent (oself);
	// };
}

// buttons.qc:322
void VR_Buttons_PropFrame (Ent xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Buttons_PropFrame);
	float t7 = F (80712); // (read before written on a path: the VM's slot)
	float reach, meets, overlaps, t0;
	int t8 = I (80715); // (read before written on a path: the VM's slot)
	int held, b, how;
	glm::vec3 lo, hi;
	// entity held = VR_Carry_Held(xPlayer, xHand);
	held = qc::VR_Carry_Held (xPlayer, xHand).ofs ();
	// if(held == world || (xHand == cVR_OffHand && held == xPlayer.mainhand_held)) // (held in both: once)
	t0 = held == G->world.ofs ();
	if (!QI (t0))
	{
		t7 = xHand == qk::cVR_OffHand;
		if (QI (t7))
		{
			t8 = QI (held == E (xPlayer)->mainhand_held.ofs ());
		}
		t7 = t7 && QF (t8);
	}
	if (t0 || t7)
	{
		// return;
		return;
	}
	// float reach = max(0, cvar_hget(cvarh_vr_button_prop_reach)) * 0.01 * VRMetersToUnits();
	t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_button_prop_reach)) * 0.00999999978f;
	reach = t0 * qc::VRMetersToUnits ();
	// if(cvar_hget(cvarh_vr_debug_wallbuttons) >= 2)
	t0 = qbi::cvar_hget (G->cvarh_vr_debug_wallbuttons) >= 2.0f;
	if (QI (t0))
	{
		// held.absmax, reach));
		bi::dprint (bi::sprintf (qstr::button_hand_g_holds_s_box,
		                         xHand,
		                         E (held)->classname.bits (),
		                         E (held)->absmin,
		                         E (held)->absmax,
		                         reach));
	}
	// for(b = vr_buttons; b != world; b = b.vr_button_next)
	b = G->vr_buttons.ofs ();
	for (;;)
	{
		frame.loop ();
		if (!(b != G->world.ofs ()))
			break;
		// if(!VR_Button_Pressable(b))
		t0 = qc::VR_Button_Pressable (Ent (b));
		if (!QI (t0))
		{
			// continue;
			// vector lo = b.origin + b.mins;
		}
		else
		{
			lo = E (b)->origin + E (b)->mins;
			// vector hi = b.origin + b.maxs;
			hi = E (b)->origin + E (b)->maxs;
			// float meets = heldbox(held, lo, hi, reach);
			meets = bi::heldbox (Ent (held), lo, hi, reach);
			// string how = "shape";
			how = qstr::shape.id ();
			// if(meets < 0)
			if (meets < 0.0f)
			{
				// how = "box";
				how = qstr::box.id ();
				// float overlaps = (held.absmin_x <= hi_x + reach) && (held.absmax_x >= lo_x - reach) &&
				t7 = hi.x + reach;
				t0 = E (held)->absmin.x <= t7;
				if (QI (t0))
				{
					t7 = E (held)->absmax.x >= (lo.x - reach);
				}
				t0 = t0 && t7;
				if (QI (t0))
				{
					// (held.absmin_y <= hi_y + reach) && (held.absmax_y >= lo_y - reach) &&
					t7 = E (held)->absmin.y <= (hi.y + reach);
				}
				t0 = t0 && t7;
				if (QI (t0))
				{
					t7 = E (held)->absmax.y >= (lo.y - reach);
				}
				t0 = t0 && t7;
				if (QI (t0))
				{
					// (held.absmin_z <= hi_z + reach) && (held.absmax_z >= lo_z - reach);
					t7 = E (held)->absmin.z <= (hi.z + reach);
				}
				t0 = t0 && t7;
				if (QI (t0))
				{
					t7 = E (held)->absmax.z >= (lo.z - reach);
				}
				overlaps = t0 && t7;
				// meets = overlaps;
				meets = overlaps;
			}
			// if(meets > 0)
			if (meets > 0.0f)
			{
				// vr_button_how = sprintf("the %s held in hand %g (its %s)", held.classname, xHand, how);
				G->vr_button_how = game::Str (
				    bi::sprintf (qstr::the_s_held_in_hand_g, E (held)->classname.bits (), xHand, how).id ());
				// VR_Button_PressBy(xPlayer, xHand, b);
				qc::VR_Button_PressBy (xPlayer, xHand, Ent (b));
			}
			// }
		}
		b = E (b)->vr_button_next.ofs ();
	}
	// };
}

// buttons.qc:367
void VR_Buttons_WeaponFrame ()
{
	QVR_TRACY_SCOPE (tracyZone, "game: VR_Buttons_WeaponFrame");
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Buttons_WeaponFrame);
	const Ent self = game::self ();
	float t4 = F (80717); // (read before written on a path: the VM's slot)
	float props, reach, h, thing, t0;
	int p, b;
	glm::vec3 lineNear, lineFar, v0;
	// if(!vr_buttons_listed)
	if (!QI (G->vr_buttons_listed))
	{
		// VR_Buttons_List();
		qc::VR_Buttons_List ();
	}
	// if(vr_buttons == world || !VRHandsTracked(self))
	t0 = G->vr_buttons == G->world;
	if (!QI (t0))
	{
		t4 = !(!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED)));
	}
	if (t0 || t4)
	{
		// return;
		return;
	}
	// float props = cvar_hget(cvarh_vr_button_prop);
	props = qbi::cvar_hget (G->cvarh_vr_button_prop);
	// float reach = max(0, cvar_hget(cvarh_vr_button_weapon_reach)) * 0.01 * VRMetersToUnits();
	t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_button_weapon_reach)) * 0.00999999978f;
	reach = t0 * qc::VRMetersToUnits ();
	// entity p = self;
	p = G->self.ofs ();
	// for(h = 0; h < 2; ++h)
	h = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(h < 2.0f))
			break;
		// if(props)
		if (props != 0.0f)
		{
			// VR_Buttons_PropFrame(p, h);
			qc::VR_Buttons_PropFrame (Ent (p), h);
		}
		// float thing = VR_Melee_Thing(p, h);
		thing = qc::VR_Melee_Thing (Ent (p), h);
		// if(!VR_Melee_HoldsWeapon(thing) || !VR_Melee_Line(p, h, thing))
		t0 = !qc::VR_Melee_HoldsWeapon (thing);
		if (!QI (t0))
		{
			t4 = !qc::VR_Melee_Line (Ent (p), h, thing);
		}
		if (t0 || t4)
		{
			// continue;
			// vector lineNear = vr_mline_near;
		}
		else
		{
			lineNear = G->vr_mline_near;
			// vector lineFar = vr_mline_far;
			lineFar = G->vr_mline_far;
			// if(cvar_hget(cvarh_vr_debug_wallbuttons) >= 2)
			t0 = qbi::cvar_hget (G->cvarh_vr_debug_wallbuttons) >= 2.0f;
			if (QI (t0))
			{
				// dprint(sprintf("button: hand %g weapon line %v to %v, reach %.1f\n", h, lineNear, lineFar, reach));
				bi::dprint (bi::sprintf (qstr::button_hand_g_weapon_line_v, h, lineNear, lineFar, reach));
			}
			// for(b = vr_buttons; b != world; b = b.vr_button_next)
			b = G->vr_buttons.ofs ();
			for (;;)
			{
				frame.loop ();
				if (!(b != G->world.ofs ()))
					break;
				// if(!VR_Button_Pressable(b) ||
				t0 = !qc::VR_Button_Pressable (Ent (b));
				if (!QI (t0))
				{
					// !VR_SegmentMeetsBox(lineNear, lineFar, reach, b.origin + b.mins, b.origin + b.maxs))
					v0 = E (b)->origin + E (b)->mins;
					t4 = !qc::VR_SegmentMeetsBox (lineNear, lineFar, reach, v0, E (b)->origin + E (b)->maxs);
				}
				if (t0 || t4)
				{
					// continue;
					// vr_button_how = sprintf("the weapon in hand %g (all of it: %v to %v)", h, lineNear, lineFar);
				}
				else
				{
					G->vr_button_how = game::Str (bi::sprintf (qstr::the_weapon_in_hand_g_all, h, lineNear, lineFar).id ());
					// VR_Button_PressBy(p, h, b);
					qc::VR_Button_PressBy (Ent (p), h, Ent (b));
					// }
				}
				b = E (b)->vr_button_next.ofs ();
			}
			// }
		}
		h = h + 1.0f;
	}
	// };
}

// ---- the feet (footpress) ----

// The first listed button (VR_Buttons_List), the list made again if a button was spawned since.
static Ent firstButton ()
{
	QCPP_VM ();
	if (!QI (G->vr_buttons_listed))
	{
		qc::VR_Buttons_List ();
	}
	return Ent (G->vr_buttons.ofs ());
}

// Every server frame: a tracked boot (vr_slimelegs.cpp) that touches a button presses it, as a hand's touch does. Not the
// walk animation's legs (VrLegs::own).
void VR_Buttons_FeetFrame (Ent player)
{
	QCPP_VM ();
	const auto* move = qvr::server::clientMove (player.ed ());
	if (!move || player->health <= 0.0f || !(move->legs.own (0) || move->legs.own (1)))
	{
		return;
	}
	constexpr float legReach = 64.0f; // units: no boot is further out of the player's box
	const bool told = qbi::cvar_hget (G->cvarh_vr_debug_wallbuttons) >= 2.0f;
	Ent next (0);
	for (Ent b = firstButton (); b.ofs () != G->world.ofs (); b = next)
	{
		next = Ent (E (b)->vr_button_next.ofs ());
		const glm::vec3 lo = E (b)->origin + E (b)->mins;
		const glm::vec3 hi = E (b)->origin + E (b)->maxs;
		if (glm::any (glm::lessThan (hi, E (player)->absmin - legReach)) ||
		    glm::any (glm::greaterThan (lo, E (player)->absmax + legReach)) || !QI (qc::VR_Button_Pressable (b)))
		{
			continue;
		}
		for (int side = 0; side < 2; side++)
		{
			const float gap = qvr::box3d::bootGap (player.ed (), side, lo, hi);
			if (told && gap >= 0.0f)
			{
				Con_Printf ("button: %s boot %.1f units from %d\n", side ? "right" : "left", gap, NUM_FOR_EDICT (b.ed ()));
			}
			if (gap == 0.0f)
			{
				G->vr_button_how = game::Str::engine (side ? "the right boot" : "the left boot");
				qc::VR_Button_PressBy (player, -1.0f, b);
				break;
			}
		}
	}
}

// A kick's, a sweep's or a stomp's foot on its way `from`..`to`: the buttons it meets are pressed, as far as the first
// wall or prop it meets.
void VR_Buttons_FootStrike (Ent player, glm::vec3 from, glm::vec3 to)
{
	QCPP_VM ();
	constexpr float shoe = 4.0f; // units: half a shoe's width (a tracked strike's push: flatkick::pushPhysical)
	const auto met = qvr::flatkick::contact (player.ed (), from, to, shoe);
	const glm::vec3 end = met.hit ? met.point : to;
	Ent next (0);
	for (Ent b = firstButton (); b.ofs () != G->world.ofs (); b = next)
	{
		next = Ent (E (b)->vr_button_next.ofs ());
		if (QI (qc::VR_Button_Pressable (b)) &&
		    QI (qc::VR_SegmentMeetsBox (from, end, shoe, E (b)->origin + E (b)->mins, E (b)->origin + E (b)->maxs)))
		{
			G->vr_button_how = game::Str::engine ("a kick");
			qc::VR_Button_PressBy (player, -1.0f, b);
		}
	}
}

// A leg sweep: the kick key's all along its arc, a tracked one where the foot was (his boot does the rest).
void VR_Buttons_FootSweep (Ent player)
{
	QCPP_VM ();
	if (const auto leg = qvr::flatkick::physical (player.ed ()); leg.active)
	{
		qc::VR_Buttons_FootStrike (player, leg.from, leg.to);
		return;
	}
	constexpr int steps = 8;
	glm::vec3 from, to;
	for (int i = 0; i <= steps && qvr::flatlegsweep::legAt (player.ed (), float (i) / steps, from, to); i++)
	{
		qc::VR_Buttons_FootStrike (player, from, to);
	}
}

// buttons.qc:415
float VR_Button_Thrown (Ent xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Button_Thrown);
	float t0, t1;
	// if(xThing.vr_sgib || xThing.classname == "vr_smallgib")
	t0 = E (xThing)->vr_sgib;
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = QCPP_SEQ (E (xThing)->classname, qstr::vr_smallgib);
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// if((xThing.flags & (FL_CLIENT | FL_MONSTER)) || xThing.movetype == MOVETYPE_FLYMISSILE ||
	t0 = (float)((int)E (xThing)->flags & (int)40.0f);
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = E (xThing)->movetype == qk::MOVETYPE_FLYMISSILE;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// xThing.movetype == MOVETYPE_BOUNCEMISSILE || xThing.movetype == MOVETYPE_FLY)
		t1 = E (xThing)->movetype == qk::MOVETYPE_BOUNCEMISSILE;
	}
	if ((t0 || t1) || E (xThing)->movetype == qk::MOVETYPE_FLY)
	{
		// return FALSE;
		return 0.0f;
	}
	// return xThing.classname == "thrown_weapon" || xThing.vr_rigid || xThing.handtouch == VR_Carry_Handtouch;
	t1 = E (xThing)->vr_rigid;
	t0 = QCPP_SEQ (E (xThing)->classname, qstr::thrown_weapon) || t1;
	if (!QI (t0))
	{
		t1 = E (xThing)->handtouch == G->VR_Carry_Handtouch;
	}
	return t0 || t1;
}

// buttons.qc:433
float VR_Button_PressedBy (Ent self, Ent xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Button_PressedBy);
	float t1 = F (77505); // (read before written on a path: the VM's slot)
	float t2 = F (77506); // (read before written on a path: the VM's slot)
	float monster, t0;
	glm::vec3 dir;
	// if(!cvar_hget(cvarh_vr_monsters_press_buttons) || (xThing.flags & FL_CLIENT) || self.state == STATE_UP ||
	t0 = !qbi::cvar_hget (G->cvarh_vr_monsters_press_buttons);
	if (!QI (t0))
	{
		t1 = (float)((int)E (xThing)->flags & (int)qk::FL_CLIENT);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = self->state == qk::STATE_UP;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// self.state == STATE_TOP || self.state == STATE_DISABLED)
		t1 = self->state == qk::STATE_TOP;
	}
	if ((t0 || t1) || self->state == qk::STATE_DISABLED)
	{
		// return FALSE;
		return 0.0f;
	}
	// vector dir = normalize(self.movedir);
	dir = qbi::normalize (self->movedir);
	// if(dir_z >= -0.7)
	if (dir.z >= -0.699999988f)
	{
		// return FALSE; // (a wall button: a hand's, or a thing thrown at it: VR_Button_Thrown)
		return 0.0f;
	}
	// float monster = (xThing.flags & FL_MONSTER) && xThing.health > 0;
	t0 = (float)((int)E (xThing)->flags & (int)qk::FL_MONSTER);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (xThing)->health > 0.0f;
	}
	monster = t0 && t1;
	// if(!monster && (!VR_Button_Thrown(xThing) || VR_Thrown_Mass(xThing) < cvar_hget(cvarh_vr_monsters_press_buttons_mass)))
	t0 = !monster;
	if (QI (t0))
	{
		t1 = !qc::VR_Button_Thrown (xThing);
		if (!QI (t1))
		{
			t2 = qc::VR_Thrown_Mass (xThing);
			t2 = t2 < qbi::cvar_hget (G->cvarh_vr_monsters_press_buttons_mass);
		}
		t1 = t1 || t2;
	}
	if (t0 && t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!MG_ButtonCanTouch(xThing)) return FALSE;
	t0 = qc::MG_ButtonCanTouch (self, xThing);
	if (!QI (t0))
	{
		return 0.0f;
	}
	// vr_button_how = sprintf("%s on it", xThing.classname);
	G->vr_button_how = game::Str (bi::sprintf (qstr::s_on_it, E (xThing)->classname.bits ()).id ());
	// self.enemy = xThing;
	self.set (&qfields::enemy, xThing);
	// button_fire();
	qc::button_fire (self);
	// return TRUE;
	return 1.0f;
}

// buttons.qc:459
void button_touch_any ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::button_touch_any);
	const Ent self = game::self ();
	float t2 = F (80717); // (read before written on a path: the VM's slot)
	float speed;
	int who, t0;
	glm::vec3 dir;
	// if(other.classname == "player")
	if (QCPP_SEQ (E (G->other)->classname, qstr::player))
	{
		// dir = normalize(self.movedir);
		dir = qbi::normalize (self->movedir);
		// if(dir_z < -0.7)
		if (dir.z < -0.699999988f)
		{
			// vr_button_how = "stepped on";
			G->vr_button_how = qstr::stepped_on;
			// button_touch();
			qc::button_touch ();
		}
		// return;
		return;
	}
	// if(VR_Button_PressedBy(other))
	t0 = QI (qc::VR_Button_PressedBy (self, G->other) != 0.0f);
	if (t0)
	{
		// return;
		return;
	}
	// if(!cvar_hget(cvarh_vr_button_throw) || !VR_Button_Thrown(other))
	t0 = QI (!qbi::cvar_hget (G->cvarh_vr_button_throw));
	if (!t0)
	{
		t2 = !qc::VR_Button_Thrown (G->other);
	}
	if (QF (t0) || t2)
	{
		// return;
		return;
	}
	// float speed = vlen(other.velocity);
	speed = qbi::vlen (E (G->other)->velocity);
	// if(speed < cvar_hget(cvarh_vr_button_throw_speed) || self.state == STATE_UP || self.state == STATE_TOP ||
	t0 = QI (speed < qbi::cvar_hget (G->cvarh_vr_button_throw_speed));
	if (!t0)
	{
		t2 = self->state == qk::STATE_UP;
	}
	t0 = QI (QF (t0) || t2);
	if (!t0)
	{
		t2 = self->state == qk::STATE_TOP;
	}
	t0 = QI (QF (t0) || t2);
	if (!t0)
	{
		// self.state == STATE_DISABLED)
		t2 = self->state == qk::STATE_DISABLED;
	}
	if (QF (t0) || t2)
	{
		// return;
		return;
	}
	// entity who = other;
	who = G->other.ofs ();
	// if(other.owner.flags & FL_CLIENT)
	if ((float)((int)E (E (G->other)->owner)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		// who = other.owner;
		who = E (G->other)->owner.ofs ();
		// else if(other.carry_letgo.flags & FL_CLIENT)
	}
	else if ((float)((int)E (E (G->other)->carry_letgo)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		// who = other.carry_letgo;
		who = E (G->other)->carry_letgo.ofs ();
	}
	// if(!MG_ButtonCanTouch(who)) return;
	t0 = QI (qc::MG_ButtonCanTouch (self, Ent (who)));
	if (!t0)
	{
		return;
	}
	// vr_button_how = sprintf("%s thrown at it, %.0f u/s", other.classname, speed);
	G->vr_button_how = game::Str (bi::sprintf (qstr::s_thrown_at_it_0f_u, E (G->other)->classname.bits (), speed).id ());
	// self.enemy = who;
	self.set (&qfields::enemy, Ent (who));
	// button_fire();
	qc::button_fire (self);
	// };
}

// buttons.qc:504
void button_killed (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::button_killed);
	// self.enemy = damage_attacker;
	self.set (&qfields::enemy, G->damage_attacker);
	// self.health = self.max_health;
	self.set (&qfields::health, self->max_health);
	// self.takedamage = DAMAGE_NO;    // wil be reset upon return
	self.set (&qfields::takedamage, 0.0f);
	// button_fire();
	qc::button_fire (self);
	// };
}

/*QUAKED func_button (0 .5 .8) ?
When a button is touched, it moves some distance in the direction of it's angle, triggers all of it's targets, waits some time, then returns to it's original position where it can be triggered again.

"angle"        determines the opening direction
"target"    all entities with a matching targetname will be used
"speed"        override the default 40 speed
"wait"        override the default 1 second wait (-1 = never return)
"lip"        override the default 4 pixel lip remaining at end of move
"health"    if set, the button must be killed instead of touched
"sounds"
0) steam metal
1) wooden clunk
2) metallic click
3) in-out
"buttonEffect" // VR
0) normal button
N) code button
*/
// buttons.qc:531
void func_button (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_button);
	float t1 = F (80717); // (read before written on a path: the VM's slot)
	float mgExplicitMove, sc, ternary, rows, n, i, half, up, wth, t0;
	glm::vec3 dir, ang, v0, v1;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if(MG_WorldCampaign()) MG_ButtonInit();
	t0 = qc::MG_WorldCampaign () != 0.0f;
	if (QI (t0))
	{
		qc::MG_ButtonInit (self);
	}
	// if(self.buttonEffect == 3 && substring(self.targetname, 0, 11) == "vr_continue" && !cvar_hget(cvarh_vr_continue_available))
	t0 = self->buttonEffect == 3.0f;
	if (QI (t0))
	{
		t1 = QCPP_SEQ (bi::substring (self->targetname, 0.0f, 11.0f).id (), qstr::vr_continue);
	}
	if ((t0 && t1) && !qbi::cvar_hget (G->cvarh_vr_continue_available))
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// if(button_campaign_unavailable())
	const bool unavailable = qc::button_campaign_unavailable (self) != 0.0f;
	if (unavailable)
	{
		// self.worldtext = strcat(self.worldtext, "\n(unavailable)");
		// ("{off}" first: the label greyed, the hub's button its embers out: vr_msgtokens.hpp, vr_hubmark.hpp; a cut
		// label is greyed alone: hubtext)
		self.set (&qfields::worldtext,
		          self->worldtext_look != 0.0f
		              ? bi::strcat (game::Str::engine ("{off}"), self->worldtext)
		              : bi::strcat (game::Str::engine ("{off}"), self->worldtext, qstr::nl_unavailable));
	}
	// if(self.sounds == 0)
	switch (qcpp_case (self->sounds))
	{
		case 0:
			// precache_sound("buttons/airbut1.wav");
			bi::precache_sound (qstr::buttons_airbut1_wav);
			// self.noise = "buttons/airbut1.wav";
			self.set (&qfields::noise, qstr::buttons_airbut1_wav);
			// else if(self.sounds == 1)
			break;
		case 1:
			// precache_sound("buttons/switch21.wav");
			bi::precache_sound (qstr::buttons_switch21_wav);
			// self.noise = "buttons/switch21.wav";
			self.set (&qfields::noise, qstr::buttons_switch21_wav);
			// else if(self.sounds == 2)
			break;
		case 2:
			// precache_sound("buttons/switch02.wav");
			bi::precache_sound (qstr::buttons_switch02_wav);
			// self.noise = "buttons/switch02.wav";
			self.set (&qfields::noise, qstr::buttons_switch02_wav);
			// else if(self.sounds == 3)
			break;
		case 3:
			// precache_sound("buttons/switch04.wav");
			bi::precache_sound (qstr::buttons_switch04_wav);
			// self.noise = "buttons/switch04.wav";
			self.set (&qfields::noise, qstr::buttons_switch04_wav);
			break;
	}
	// float mgExplicitMove = MG_ExplicitMoveDir();
	mgExplicitMove = qc::MG_ExplicitMoveDir (self);
	// SetMovedir();
	qc::SetMovedir (self);
	// self.movetype = MOVETYPE_PUSH;
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	// self.solid = SOLID_BSP;
	self.set (&qfields::solid, qk::SOLID_BSP);
	// VR_PrecacheOwnModel();
	qc::VR_PrecacheOwnModel (self);
	// setmodel(self, self.model);
	bi::setmodel (self, self->model);
	// self.blocked = button_blocked;
	self.set (&qfields::blocked, G->button_blocked);
	// self.use = button_use;
	self.set (&qfields::use, G->button_use);
	// if(self.health)
	if (self->health != 0.0f)
	{
		// self.max_health = self.health;
		self.set (&qfields::max_health, self->health);
		// self.th_die = button_killed;
		self.set (&qfields::th_die, G->button_killed);
		// self.takedamage = DAMAGE_YES;
		self.set (&qfields::takedamage, qk::DAMAGE_YES);
		// else
		// self.touch = button_touch_any;
	}
	else
	{
		self.set (&qfields::touch, G->button_touch_any);
		// self.handtouch = button_handtouch;
		self.set (&qfields::handtouch, G->button_handtouch);
		// self.vr_wpntouch = button_wpntouch;
		self.set (&qfields::vr_wpntouch, G->button_wpntouch);
		G->vr_buttons_listed = 0.0f; // (one spawned later is pressed as the map's own are)
		// if(!self.speed)
	}
	if (!QI (self->speed))
	{
		// self.speed = 40;
		self.set (&qfields::speed, 40.0f);
	}
	// if(!self.wait)
	if (!QI (self->wait))
	{
		// self.wait = 1;
		self.set (&qfields::wait, 1.0f);
	}
	// if(!self.lip)
	if (!QI (self->lip))
	{
		// self.lip = 4;
		self.set (&qfields::lip, 4.0f);
	}
	// if(!MG_WorldCampaign() && self.items) {
	t0 = !qc::MG_WorldCampaign ();
	t1 = self->items;
	if (t0 && t1)
	{
		// self.flags = self.flags | FL_SPECIFICDAMAGE;
		t1 = QF (QCPP_ADDRESS (self, fld::flags, 177484));
		QCPP_STOREP (QI (t1), QI ((float)((int)self->flags | (int)qk::FL_SPECIFICDAMAGE)));
	}
	// self.state = STATE_BOTTOM;
	self.set (&qfields::state, qk::STATE_BOTTOM);
	// self.pos1 = self.origin;
	self.set (&qfields::pos1, self->origin);
	// if(mgExplicitMove) self.pos2 = self.pos1 + self.movedir;
	if (mgExplicitMove != 0.0f)
	{
		self.set (&qfields::pos2, self->pos1 + self->movedir);
		// else self.pos2 = self.pos1 + self.movedir*(fabs(self.movedir*self.size) - self.lip);
	}
	else
	{
		v0 = self->pos1;
		v1 = self->movedir;
		v0 = v0 + (v1 * (qbi::fabs (qdot (self->movedir, self->size)) - self->lip));
		self.set (&qfields::pos2, v0);
		// if(!VR_OtherFlags() && (self.spawnflags & START_DISABLED)) {
	}
	t0 = !qc::VR_OtherFlags ();
	if (QI (t0))
	{
		t1 = (float)((int)self->spawnflags & (int)qk::START_DISABLED);
	}
	if (t0 && t1)
	{
		// button_disable(self);
		qc::button_disable (self);
	}
	// if(self.worldtext != NULLSTR)
	if (QI (QCPP_SNE (self->worldtext, I (616))))
	{
		// vector dir = self.movedir;
		dir = self->movedir;
		// vector ang = vectoangles(dir);
		ang = bi::vectoangles (dir);
		// float sc = self.worldtext_scale != 0 ? self.worldtext_scale : 1;
		if (self->worldtext_scale != 0.0f)
		{
			ternary = self->worldtext_scale;
		}
		else
		{
			ternary = 1.0f;
		}
		sc = ternary;
		// float rows = 1;
		rows = 1.0f;
		// float n = strlen(self.worldtext);
		n = bi::strlen (self->worldtext);
		// for(float i = 0; i < n; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < n))
				break;
			// if(str2chr(self.worldtext, i) == 10) rows++;
			t0 = bi::str2chr (self->worldtext, i) == 10.0f;
			if (QI (t0))
			{
				rows = rows + 1.0f;
			}
			// }
			i = i + 1.0f;
		}
		// float half = 8 * sc * (rows * 0.5 + 1.2);
		half = (8.0f * sc) * ((rows * 0.5f) + 1.20000005f);
		// float up = 12;
		up = 12.0f;
		// if(self.size_z < 24) up = self.size_z * 0.5 + 2 + half;
		if (self->size.z < 24.0f)
		{
			up = ((self->size.z * 0.5f) + 2.0f) + half;
		}
		// self.vr_button_label_top = up + half - self.size_z * 0.5;
		t0 = (up + half) - (self->size.z * 0.5f);
		self.set (&qfields::vr_button_label_top, t0);
		// float wth = worldtext_hmake();
		wth = bi::worldtext_hmake ();
		// worldtext_hsettext(wth, self.worldtext);
		bi::worldtext_hsettext (wth, self->worldtext);
		// worldtext_hsetpos(wth, realorigin(self) + '0 0 1' * up - dir * 6.0);
		bi::worldtext_hsetpos (wth, (qc::realorigin (self) + (glm::vec3 (0.0f, 0.0f, 1.0f) * up)) - (dir * 6.0f));
		// worldtext_hsetangles(wth, ang);
		bi::worldtext_hsetangles (wth, ang);
		// worldtext_hsethalign(wth, self.worldtext_halign);
		bi::worldtext_hsethalign (wth, self->worldtext_halign);
		// if(self.worldtext_scale != 0)
		if (self->worldtext_scale != 0.0f)
		{
			// worldtext_hsetscale(wth, self.worldtext_scale);
			bi::worldtext_hsetscale (wth, self->worldtext_scale);
		}
		self.set (&qfields::vr_label, wth + 1.0f);
		if (self->worldtext_look != 0.0f) // hubtext: cut into the plate the map has for it
		{
			if (self->worldtext_at != glm::vec3 (0.0f, 0.0f, 0.0f))
			{
				bi::worldtext_hsetpos (wth, self->worldtext_at);
				self.set (&qfields::vr_button_label_top,
				          (self->worldtext_at.z + (self->worldtext_box.y * 0.5f)) - qc::realorigin (self).z -
				              (self->size.z * 0.5f));
			}
			qc::VR_Button_LabelGrey (self, unavailable);
		}
		// };
	}
}

// hubtext: button `self`'s cut label (worldtext_look) greyed out, as one that can't be used, or as it was. (A screen's: nothing.)
void VR_Button_LabelGrey (Ent self, bool grey)
{
	QCPP_VM ();
	if (self->vr_label != 0.0f && self->worldtext_look != 0.0f)
	{
		bi::worldtext_hsetlook (self->vr_label - 1.0f, self->worldtext_look, grey ? 1.0f : 0.0f, self->worldtext_box);
	}
}

// hubselect: the campaign hub button `b` chooses for the teleporter (its command starts "vr_activestartpaknameidx N";
// 100 Arena Mode), -1 for any other button.
static int buttonChoice (Ent b)
{
	constexpr const char* command = "vr_activestartpaknameidx ";
	const char* does = b->targetname.c_str ();
	const int length = Q_strlen (command);
	return b->buttonEffect == 3.0f && !Q_strncmp (does, command, length) ? Q_atoi (does + length) : -1;
}

// hubselect: the hub's chosen campaign's button stays in, glowing yellow, until another is chosen (by its button, the
// menu, a game played): then it comes out and the new one goes in. Held in its pressed state it is no button to press:
// no hand reaches for it, nothing sounds. Every server frame (StartFrame); nothing on other maps.
void VR_Buttons_ChoiceFrame ()
{
	constexpr float stateTop = 0.0f, stateBottom = 1.0f, stateUp = 2.0f;
	const int chosen = qvr::hubmark::chosenHere ();
	if (chosen < 0)
	{
		return;
	}
	QCPP_VM ();
	if (!QI (G->vr_buttons_listed))
	{
		qc::VR_Buttons_List ();
	}
	for (int n = G->vr_buttons.ofs (); n != G->world.ofs (); n = E (n)->vr_button_next.ofs ())
	{
		const Ent b = Ent (n);
		const int choice = buttonChoice (b);
		if (choice < 0)
		{
			continue;
		}
		if (choice == chosen && !QI (qc::button_campaign_unavailable (b)))
		{
			if (b->state == stateBottom && G->time < 1.5f) // the map's start, nobody in yet: in from the first look
			{
				bi::setorigin (b, b->pos2);
				b.set (&qfields::state, stateTop);
				b.set (&qfields::frame, 1.0f);
				b.set (&qfields::nextthink, 0.0f);
			}
			else if (b->state == stateBottom)
			{
				b.set (&qfields::state, stateUp);
				qc::SUB_CalcMove (b, b->pos2, b->speed, G->button_wait);
			}
			else if (b->state == stateTop && b->nextthink != 0.0f) // (pressed: button_wait would send it out again)
			{
				b.set (&qfields::nextthink, 0.0f);
			}
		}
		else if (b->state == stateTop && b->nextthink == 0.0f)
		{
			qc::button_return (b);
		}
	}
}

// buttons.qc:652
void func_particle_emitter_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_particle_emitter_think);
	// particle2(self.origin, '0 0 0', QVR_PARTICLE_PRESET_BIGSMOKE, 1);
	bi::particle2 (self->origin, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_BIGSMOKE, 1.0f);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// }
}

// buttons.qc:658
void func_particle_emitter (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_particle_emitter);
	// self.think = func_particle_emitter_think;
	self.set (&qfields::think, G->func_particle_emitter_think);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// }
}

// buttons.qc:664
void func_worldtext_banner_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_worldtext_banner_think);
	float wth, len, nPages, startIdx, endIdx, t0;
	int newText;
	// float wth = self.weapon;
	wth = self->weapon;
	// float len = self.t_length;
	len = self->t_length;
	// float nPages = self.lip;
	nPages = self->lip;
	// if(self.state == 0) // On first page
	if (self->state == 0.0f)
	{
		// startIdx = 0;
		startIdx = 0.0f;
		// endIdx = VR_WorldTextUtil_GetPageStringCharStartIdx(self, 0);
		endIdx = qc::VR_WorldTextUtil_GetPageStringCharStartIdx (self, 0.0f);
		// else if(self.state == (nPages - 1)) // On last page
	}
	else if (self->state == (nPages - 1.0f))
	{
		// startIdx = VR_WorldTextUtil_GetPageStringCharStartIdx(self, self.state - 1) + 1;
		startIdx = qc::VR_WorldTextUtil_GetPageStringCharStartIdx (self, self->state - 1.0f) + 1.0f;
		// endIdx = len;
		endIdx = len;
		// else
		// startIdx = VR_WorldTextUtil_GetPageStringCharStartIdx(self, self.state - 1) + 1;
	}
	else
	{
		startIdx = qc::VR_WorldTextUtil_GetPageStringCharStartIdx (self, self->state - 1.0f) + 1.0f;
		// endIdx = VR_WorldTextUtil_GetPageStringCharStartIdx(self, self.state);
		endIdx = qc::VR_WorldTextUtil_GetPageStringCharStartIdx (self, self->state);
		// string newText = substring(self.worldtext, startIdx, endIdx - startIdx);
	}
	newText = bi::substring (self->worldtext, startIdx, endIdx - startIdx).id ();
	// worldtext_hsettext(wth, newText);
	bi::worldtext_hsettext (wth, Str (newText));
	// self.state += 1;
	self.set (&qfields::state, self->state + 1.0f);
	// if(self.state == nPages)
	if (self->state == nPages)
	{
		// self.state = 0;
		self.set (&qfields::state, 0.0f);
	}
	// self.nextthink = time + (self.speed * (endIdx - startIdx));
	t0 = G->time + (self->speed * (endIdx - startIdx));
	self.set (&qfields::nextthink, t0);
	// }
}

// buttons.qc:702
float VR_WorldTextUtil_GetPageStringCharStartIdx (Ent xEntWorldText, float xPageIdx)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WorldTextUtil_GetPageStringCharStartIdx);
	float t0;
	// ASSERT(xPageIdx >= 0);
	if (!(xPageIdx >= 0.0f))
	{
		bi::bprint (qstr::assertion_failure_nl_vr_worldtextutil);
	}
	// ASSERT(xPageIdx < 6);
	if (!(xPageIdx < 6.0f))
	{
		bi::bprint (qstr::assertion_failure_nl_vr_worldtextutil_2);
	}
	// ASSERT(xPageIdx < xEntWorldText.lip);
	if (!(xPageIdx < E (xEntWorldText)->lip))
	{
		bi::bprint (qstr::assertion_failure_nl_vr_worldtextutil_3);
	}
	// return xEntWorldText.holsterhover[xPageIdx];
	t0 = QCPP_LOADF (xEntWorldText, game::at (G->holsterhover, xPageIdx));
	return t0;
}

// buttons.qc:712
void VR_WorldTextUtil_SetPageStringCharStartIdx (Ent xEntWorldText, float xPageIdx, float xCharStartIdx)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WorldTextUtil_SetPageStringCharStartIdx);
	// ASSERT(xPageIdx >= 0);
	if (!(xPageIdx >= 0.0f))
	{
		bi::bprint (qstr::assertion_failure_nl_vr_worldtextutil_4);
	}
	// ASSERT(xPageIdx < 6);
	if (!(xPageIdx < 6.0f))
	{
		bi::bprint (qstr::assertion_failure_nl_vr_worldtextutil_5);
	}
	// ASSERT(xPageIdx < xEntWorldText.lip);
	if (!(xPageIdx < E (xEntWorldText)->lip))
	{
		bi::bprint (qstr::assertion_failure_nl_vr_worldtextutil_6);
	}
	// xEntWorldText.holsterhover[xPageIdx] = xCharStartIdx;
	I (OFS_RETURN) = game::at (G->holsterhover, xPageIdx);
	QSETF (xEntWorldText, I (OFS_RETURN), 177700, xCharStartIdx);
	// }
}

// buttons.qc:722
float VR_WorldTextUtil_InitializePages (Ent xEntWorldText)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WorldTextUtil_InitializePages);
	float nSeps, len, i, t0;
	int s;
	// string s = xEntWorldText.worldtext;
	s = E (xEntWorldText)->worldtext.id ();
	// // button and multiple button
	// ASSERT(s != NULLSTR);
	if (!QI (QCPP_SNE (s, I (616))))
	{
		bi::bprint (qstr::assertion_failure_nl_vr_worldtextutil_7);
	}
	// float nSeps = 0;
	nSeps = 0.0f;
	// float len = xEntWorldText.t_length;
	len = E (xEntWorldText)->t_length;
	// for(float i = 0; i < len; ++i)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < len))
			break;
		// if(str2chr(s, i) == '$')
		t0 = bi::str2chr (Str (s), i) == 36.0f;
		if (QI (t0))
		{
			// VR_WorldTextUtil_SetPageStringCharStartIdx(xEntWorldText, nSeps, i);
			qc::VR_WorldTextUtil_SetPageStringCharStartIdx (xEntWorldText, nSeps, i);
			// ++nSeps;
			nSeps = nSeps + 1.0f;
		}
		// }
		i = i + 1.0f;
	}
	// return nSeps + 1;
	return nSeps + 1.0f;
}

// buttons.qc:747
void func_worldtext_banner (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_worldtext_banner);
	float t1 = F (80717); // (read before written on a path: the VM's slot)
	float wth, t0;
	// self.worldtext_halign == 2);
	t0 = self->worldtext_halign == 0.0f;
	if (!QI (t0))
	{
		//
		t1 = self->worldtext_halign == 1.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// self.movetype = MOVETYPE_NONE;
		t1 = self->worldtext_halign == 2.0f;
	}
	if (!(t0 || t1))
	{
		// setmodel(self, self.model);
		bi::bprint (qstr::assertion_failure_nl_func_worldtext);
	}
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// setmodel(self, self.model);
	bi::setmodel (self, self->model);
	// if(self.worldtext == NULLSTR)
	if (QCPP_SEQ (self->worldtext, I (616)))
	{
		// return;
		return;
	}
	// self.t_length = strlen(self.worldtext);
	self.set (&qfields::t_length, bi::strlen (self->worldtext));
	// self.state = 0; // Current page
	self.set (&qfields::state, 0.0f);
	// self.lip = VR_WorldTextUtil_InitializePages(self); // Number of pages
	self.set (&qfields::lip, qc::VR_WorldTextUtil_InitializePages (self));
	// float wth = worldtext_hmake();
	wth = bi::worldtext_hmake ();
	// self.weapon = wth;
	self.set (&qfields::weapon, wth);
	// worldtext_hsetpos(wth, realorigin(self));
	bi::worldtext_hsetpos (wth, qc::realorigin (self));
	// worldtext_hsetangles(wth, self.angles + '0 180 0');
	bi::worldtext_hsetangles (wth, self->angles + glm::vec3 (0.0f, 180.0f, 0.0f));
	// worldtext_hsethalign(wth, self.worldtext_halign);
	bi::worldtext_hsethalign (wth, self->worldtext_halign);
	// if(self.worldtext_scale != 0)
	if (self->worldtext_scale != 0.0f)
	{
		// worldtext_hsetscale(wth, self.worldtext_scale);
		bi::worldtext_hsetscale (wth, self->worldtext_scale);
	}
	if (self->worldtext_look != 0.0f) // hubtext: cut into what is behind it
	{
		bi::worldtext_hsetlook (wth, self->worldtext_look, 0.0f, self->worldtext_box);
	}
	// if(self.lip > 1)
	if (self->lip > 1.0f)
	{
		// self.think = func_worldtext_banner_think;
		self.set (&qfields::think, G->func_worldtext_banner_think);
		// self.nextthink = time + 0.05;
		self.set (&qfields::nextthink, G->time + 0.0500000007f);
		// }
		return;
	}
	// worldtext_hsettext(wth, self.worldtext);
	bi::worldtext_hsettext (wth, self->worldtext);
	// }
}

// buttons.qc:793
void func_weapon_dispenser_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_weapon_dispenser_use);
	const Ent self = game::self ();
	float t0;
	glm::vec3 v0, v1;
	// WeaponInst_New(WeaponIdToBaseClipSize(self.weapon)) /* a new one, loaded ./,
	// self.origin, randomVec(180),
	t0 = qc::WeaponInst_New (qc::WeaponIdToBaseClipSize (self->weapon)).bits ();
	// '0 0 0', LegacyThrowSpin('0 0 0', randomVec(20)),
	v0 = qc::randomVec (180.0f);
	QSETV (OFS_RETURN, qc::randomVec (20.0f));
	QSETV (OFS_RETURN, qc::LegacyThrowSpin (glm::vec3 (0.0f, 0.0f, 0.0f), QV (OFS_RETURN)));
	// WeaponIdToThrowDamage(self.weapon)
	v1 = QV (OFS_RETURN);
	F (OFS_RETURN) = qc::WeaponIdToThrowDamage (self->weapon);
	// );
	F (54559) = 0.0f;
	F (54562) = 0.0f;
	F (54605) = F (OFS_RETURN);
	QCALL (qc::CreateThrownWeapon, G->self, self->weapon, 0.0f, t0, self->origin, v0, glm::vec3 (0.0f, 0.0f, 0.0f), v1);
	// }
}

// buttons.qc:805
void func_weapon_dispenser (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_weapon_dispenser);
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// setmodel(self, self.model);
	bi::setmodel (self, self->model);
	// self.use = func_weapon_dispenser_use;
	self.set (&qfields::use, G->func_weapon_dispenser_use);
	// }
}

// buttons.qc:827
float VR_WeaponGrabbable_Lowest (Ent w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WeaponGrabbable_Lowest);
	float lo, c, ternary, ternary_77512, ternary_77513, t9;
	glm::vec3 dlo, dhi, k, v0;
	// vector dlo = drawnbounds(w, 0);
	dlo = bi::drawnbounds (w, 0.0f);
	// vector dhi = drawnbounds(w, 1);
	dhi = bi::drawnbounds (w, 1.0f);
	// makevectors('-1 0 0' * w.angles_x + '0 1 0' * w.angles_y + '0 0 1' * w.angles_z);
	v0 = glm::vec3 (-1.0f, 0.0f, 0.0f) * E (w)->angles.x;
	v0 = v0 + (glm::vec3 (0.0f, 1.0f, 0.0f) * E (w)->angles.y);
	bi::makevectors (v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * E (w)->angles.z));
	// float lo = 100000;
	lo = 100000.0f;
	// for(float c = 0; c < 8; c++)
	c = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(c < 8.0f))
			break;
		// vector k = '1 0 0' * ((c & 1) ? dhi_x : dlo_x) + '0 1 0' * ((c & 2) ? dhi_y : dlo_y) + '0 0 1' * ((c & 4) ? dhi_z : dlo_z);
		if ((float)((int)c & (int)1.0f) != 0.0f)
		{
			ternary = dhi.x;
		}
		else
		{
			ternary = dlo.x;
		}
		v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * ternary;
		if ((float)((int)c & (int)2.0f) != 0.0f)
		{
			ternary_77512 = dhi.y;
		}
		else
		{
			ternary_77512 = dlo.y;
		}
		v0 = v0 + (glm::vec3 (0.0f, 1.0f, 0.0f) * ternary_77512);
		if ((float)((int)c & (int)4.0f) != 0.0f)
		{
			ternary_77513 = dhi.z;
		}
		else
		{
			ternary_77513 = dlo.z;
		}
		k = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * ternary_77513);
		// lo = min(lo, v_forward_z * k_x - v_right_z * k_y + v_up_z * k_z);
		t9 = (G->v_forward.z * k.x) - (G->v_right.z * k.y);
		lo = qbi::min_ (lo, t9 + (G->v_up.z * k.z));
		// }
		c = c + 1.0f;
	}
	// return lo;
	return lo;
}

// buttons.qc:844
void VR_WeaponGrabbable_Clear (Ent w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WeaponGrabbable_Clear);
	float lo, lift;
	// float lo = VR_WeaponGrabbable_Lowest(w);
	lo = qc::VR_WeaponGrabbable_Lowest (w);
	// traceline(w.origin, w.origin + '0 0 1' * (lo - 8), TRUE, w);
	bi::traceline (E (w)->origin, E (w)->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * (lo - 8.0f)), 1.0f, w);
	// if(trace_fraction >= 1 || trace_startsolid)
	if ((G->trace_fraction >= 1.0f) || G->trace_startsolid)
	{
		// return;
		return;
	}
	// float lift = trace_endpos_z + 1 - (w.origin_z + lo);
	lift = (G->trace_endpos.z + 1.0f) - (E (w)->origin.z + lo);
	// if(lift > 0)
	if (lift > 0.0f)
	{
		// setorigin(w, w.origin + '0 0 1' * lift);
		bi::setorigin (w, E (w)->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * lift));
	}
	// };
}

// buttons.qc:859
Ent VR_WeaponGrabbable_Make (Ent xSpawner)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WeaponGrabbable_Make);
	float ternary_77508;
	int inst, w;
	glm::vec3 rot, ternary;
	// vector rot = (xSpawner.spawnflags & WEAPON_GRABBABLE_AS_PLACED) ? xSpawner.angles : randomVec(180);
	if ((float)((int)E (xSpawner)->spawnflags & (int)qk::WEAPON_GRABBABLE_AS_PLACED) != 0.0f)
	{
		ternary = E (xSpawner)->angles;
	}
	else
	{
		ternary = qc::randomVec (180.0f);
	}
	rot = ternary;
	// VR_ADGun_Placed(xSpawner.weapon); // AD support: an AD soldier's gun (20..27): its model and sounds (vr_ad_enemyguns.qc)
	qc::VR_ADGun_Placed (E (xSpawner)->weapon);
	// VR_ADMelee_Placed(xSpawner.weapon, xSpawner.weaponflags); // AD support: an AD melee weapon (vr_ad_melee.qc)
	qc::VR_ADMelee_Placed (E (xSpawner)->weapon, E (xSpawner)->weaponflags);
	// entity inst = WeaponInst_New(WeaponIdToBaseClipSize(xSpawner.weapon)); // a new one, loaded
	inst = qc::WeaponInst_New (qc::WeaponIdToBaseClipSize (E (xSpawner)->weapon)).ofs ();
	// inst.wi_adup = vr_grab_adup; // AD support: an upgrade's prop (the toolgun)
	Ent (inst).set (&qfields::wi_adup, G->vr_grab_adup);
	// inst.wi_dwvar = vr_grab_dwvar; // Dwell's weapons: a variant's prop (the toolgun; dw_items.qc DW_WeaponProp)
	Ent (inst).set (&qfields::wi_dwvar, G->vr_grab_dwvar);
	// if(inst.wi_dwvar) { inst.wi_adup = 0; }
	if (E (inst)->wi_dwvar != 0.0f)
	{
		Ent (inst).set (&qfields::wi_adup, 0.0f);
	}
	// inst.wi_clip = VR_ClipSizeOf(xSpawner.weapon, inst); // (the Widowmaker's: its whole tube, not the super shotgun's 2)
	Ent (inst).set (&qfields::wi_clip, qc::VR_ClipSizeOf (game::self (), E (xSpawner)->weapon, Ent (inst)));
	// WeaponIdToThrowDamage(xSpawner.weapon)
	F (OFS_RETURN) = qc::WeaponIdToThrowDamage (E (xSpawner)->weapon);
	// );
	F (54559) = 0.0f;
	F (54562) = 0.0f;
	F (54605) = F (OFS_RETURN);
	w = QCALLI (qc::CreateThrownWeapon,
	            xSpawner,
	            E (xSpawner)->weapon,
	            E (xSpawner)->weaponflags,
	            inst,
	            E (xSpawner)->origin,
	            rot,
	            glm::vec3 (0.0f, 0.0f, 0.0f),
	            glm::vec3 (0.0f, 0.0f, 0.0f));
	// vr_grab_made = w;
	G->vr_grab_made = Ent (w);
	// w.vr_grab_by_handle = (xSpawner.spawnflags & WEAPON_GRABBABLE_BY_HANDLE) ? 1 : 0;
	if ((float)((int)E (xSpawner)->spawnflags & (int)qk::WEAPON_GRABBABLE_BY_HANDLE) != 0.0f)
	{
		ternary_77508 = 1.0f;
	}
	else
	{
		ternary_77508 = 0.0f;
	}
	Ent (w).set (&qfields::vr_grab_by_handle, ternary_77508);
	// if(w)
	if (w)
	{
		// VR_WeaponGrabbable_Clear(w);
		qc::VR_WeaponGrabbable_Clear (Ent (w));
	}
	// return w;
	return Ent (w);
}

/*QUAKED func_weapon_grabbable (0 .5 .8) (-8 -8 -8) (8 8 8) AS_PLACED BY_HANDLE
A weapon lying about (Quake VR): "weapon" its id, "weaponflags" its flags. It falls from its origin and settles on its
shape. AS_PLACED: it lies as "angles" turn it (none: any way). BY_HANDLE: a hand closing anywhere on it takes it by its
handle, ready to use (never carried by one of its hotspots).
*/
// buttons.qc:892
void func_weapon_grabbable (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_weapon_grabbable);
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// if(self.model != NULLSTR) { precache_model(self.model); }
	if (QI (QCPP_SNE (self->model, I (616))))
	{
		bi::precache_model (self->model);
	}
	// self.model = NULLSTR;
	self.set (&qfields::model, game::Str (I (616)));
	// setmodel(self, NULLSTR);
	bi::setmodel (self, Str (QI (0.0f)));
	// VR_WeaponGrabbable_Make(self);
	qc::VR_WeaponGrabbable_Make (self);
	// }
}

// buttons.qc:909
void VR_WeaponClass_Spawn (Ent self, float xWid, float xFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WeaponClass_Spawn);
	float t0;
	// if(!VR_Pack_WeaponAvailable(xWid)) { remove(self); return; }
	t0 = qc::VR_Pack_WeaponAvailable (xWid);
	if (!QI (t0))
	{
		bi::remove (self);
		return;
	}
	// self.weapon = xWid;
	self.set (&qfields::weapon, xWid);
	// self.weaponflags = xFlags;
	self.set (&qfields::weaponflags, xFlags);
	// precache_model(WeaponIdToModel(xWid, xFlags)); // (the weapon's; the spawner itself draws nothing)
	bi::precache_model (Str (QI (qc::WeaponIdToModel (xWid, xFlags).bits ())));
	// func_weapon_grabbable();
	qc::func_weapon_grabbable (self);
	// };
}

/*QUAKED weapon_axe (0 .5 .8) (-8 -8 -8) (8 8 8) AS_PLACED BY_HANDLE
The axe lying ready to be picked up (Quake VR): a melee weapon. It falls from its origin and settles on the floor, a
physics object as func_weapon_grabbable's weapons (the same as one with weapon 2). In an Arcane Dimensions map AD's
own axe pickup spawns instead. AS_PLACED: it lies as "angles" turn it (none: any way).
*/
// buttons.qc:922
void weapon_axe (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::weapon_axe);
	// void() weapon_axe = { VR_WeaponClass_Spawn(WID_AXE, 0); };
	qc::VR_WeaponClass_Spawn (self, 2.0f, 0.0f);
}

/*QUAKED weapon_knight_sword (0 .5 .8) (-8 -8 -8) (8 8 8) AS_PLACED BY_HANDLE
A knight's sword lying ready to be picked up (Quake VR): a melee weapon, one hand or two. It falls from its origin and
settles on the floor (func_weapon_grabbable with weapon 13). AS_PLACED: it lies as "angles" turn it (none: any way).
*/
// buttons.qc:927
void weapon_knight_sword (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::weapon_knight_sword);
	// void() weapon_knight_sword = { VR_WeaponClass_Spawn(WID_SWORD, 0); };
	qc::VR_WeaponClass_Spawn (self, 13.0f, 0.0f);
}

/*QUAKED weapon_hknight_sword (0 .5 .8) (-8 -8 -8) (8 8 8) AS_PLACED BY_HANDLE
A death knight's sword lying ready to be picked up (Quake VR): a melee weapon, one hand or two. It falls from its
origin and settles on the floor (func_weapon_grabbable with weapon 13, weaponflags 1). AS_PLACED: it lies as "angles"
turn it (none: any way).
*/
// buttons.qc:933
void weapon_hknight_sword (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::weapon_hknight_sword);
	// void() weapon_hknight_sword = { VR_WeaponClass_Spawn(WID_SWORD, QVR_WPNFLAG_USE_SECONDARY_AMMO); };
	qc::VR_WeaponClass_Spawn (self, 13.0f, qk::QVR_WPNFLAG_USE_SECONDARY_AMMO);
}

/*QUAKED weapon_dagger (0 .5 .8) (-8 -8 -8) (8 8 8) AS_PLACED BY_HANDLE
A dagger lying ready to be picked up (Quake VR): a short one-handed blade, the knight's sword's kind (it swings, stabs,
sticks in and is thrown as a sword does). It falls from its origin and settles on the floor (func_weapon_grabbable with
weapon 13, weaponflags 3072). AS_PLACED: it lies as "angles" turn it (none: any way).
*/
// buttons.qc:939
void weapon_dagger (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::weapon_dagger);
	// void() weapon_dagger = { VR_WeaponClass_Spawn(WID_SWORD, VR_ADMelee_Flags(VR_SWORDKIND_DAGGER)); };
	// (tutfix3: the flags as the call returns them; the conversion read a stale OFS_RETURN, 0, so a dagger spawned as a
	// knight's sword and vrtutorial's dagger restock, seeing no dagger, made one every 6 seconds)
	qc::VR_WeaponClass_Spawn (self, 13.0f, qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_DAGGER));
}

/*QUAKED weapon_spear (0 .5 .8) (-8 -8 -8) (8 8 8) AS_PLACED BY_HANDLE
A spear lying ready to be picked up (Quake VR): an ash shaft with a steel head, held as a pole weapon as the Crystal Lance
is (the other hand anywhere on it); it thrusts, sticks in by its point, is thrown point first and uses no ammo. It falls
from its origin and settles on the floor (func_weapon_grabbable with weapon 13, weaponflags 3328). AS_PLACED: it lies as
"angles" turn it (none: any way).
*/
// buttons.qc:946
void weapon_spear (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::weapon_spear);
	// void() weapon_spear = { VR_WeaponClass_Spawn(WID_SWORD, VR_ADMelee_Flags(VR_SWORDKIND_SPEAR)); };
	qc::VR_WeaponClass_Spawn (self, 13.0f, qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_SPEAR)); // (tutfix3: as weapon_dagger's)
}

/*QUAKED weapon_chainsaw (0 .5 .8) (-8 -8 -8) (8 8 8) AS_PLACED BY_HANDLE
An ogre's chainsaw lying ready to be picked up (Quake VR): a melee weapon with a full tank of fuel. It falls from its
origin and settles on the floor (func_weapon_grabbable with weapon 14). AS_PLACED: it lies as "angles" turn it (none:
any way).
*/
// buttons.qc:952
void weapon_chainsaw (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::weapon_chainsaw);
	// void() weapon_chainsaw = { VR_WeaponClass_Spawn(WID_CHAINSAW, 0); };
	qc::VR_WeaponClass_Spawn (self, 14.0f, 0.0f);
}

/*QUAKED weapon_drill (0 .5 .8) (-8 -8 -8) (8 8 8) AS_PLACED BY_HANDLE
A huge two-handed step drill lying ready to be picked up (Quake VR): started with its ripcord as the chainsaw is, its
spinning bit grinds monsters and, with the destructible world on (vr_geomod), bores holes in walls. A full tank of fuel.
It falls from its origin and settles on the floor (func_weapon_grabbable with weapon 14, weaponflags 1). AS_PLACED: it
lies as "angles" turn it (none: any way).
*/
void weapon_drill (Ent self)
{
	// drillgun: the chainsaw's id with QVR_WPNFLAG_USE_SECONDARY_AMMO (VR_WEAPONS' model2: progs/v_drill.mdl)
	QCPP_VM ();
	qc::VR_WeaponClass_Spawn (self, 14.0f, qk::QVR_WPNFLAG_USE_SECONDARY_AMMO);
}

/*QUAKED weapon_gruntgun (0 .5 .8) (-8 -8 -8) (8 8 8) AS_PLACED BY_HANDLE
A grunt's burst rifle lying ready to be picked up (Quake VR): a 3-round burst, its magazine full (it takes no ammunition
of yours). It falls from its origin and settles on the floor (func_weapon_grabbable with weapon 15). AS_PLACED: it lies
as "angles" turn it (none: any way).
*/
// buttons.qc:958
void weapon_gruntgun (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::weapon_gruntgun);
	// void() weapon_gruntgun = { VR_WeaponClass_Spawn(WID_GRUNTGUN, 0); };
	qc::VR_WeaponClass_Spawn (self, 15.0f, 0.0f);
}

/*QUAKED weapon_enfrifle (0 .5 .8) (-8 -8 -8) (8 8 8) AS_PLACED BY_HANDLE
An enforcer's laser rifle lying ready to be picked up (Quake VR): its cell full (it takes no ammunition of yours). It
falls from its origin and settles on the floor (func_weapon_grabbable with weapon 16). AS_PLACED: it lies as "angles"
turn it (none: any way).
*/
// buttons.qc:964
void weapon_enfrifle (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::weapon_enfrifle);
	// void() weapon_enfrifle = { VR_WeaponClass_Spawn(WID_ENFRIFLE, 0); };
	qc::VR_WeaponClass_Spawn (self, 16.0f, 0.0f);
}

// buttons.qc:986
Str VR_EnemyDispenser_Model (float choice)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyDispenser_Model);
	// if(choice == 5)  { return "progs/knight.mdl"; }
	if (choice == 5.0f)
	{
		return qstr::progs_knight_mdl;
	}
	// else if(choice == 6)  { return "progs/hknight.mdl"; }
	if (choice == 6.0f)
	{
		return qstr::progs_hknight_mdl;
	}
	// else if(choice == 7)  { return "progs/dog.mdl"; }
	if (choice == 7.0f)
	{
		return qstr::progs_dog_mdl;
	}
	// else if(choice == 8)  { return "progs/enforcer.mdl"; }
	if (choice == 8.0f)
	{
		return qstr::progs_enforcer_mdl;
	}
	// else if(choice == 9)  { return "progs/demon.mdl"; }
	if (choice == 9.0f)
	{
		return qstr::progs_demon_mdl;
	}
	// else if(choice == 10) { return "progs/shalrath.mdl"; }
	if (choice == 10.0f)
	{
		return qstr::progs_shalrath_mdl;
	}
	// else if(choice == 11) { return "progs/tarbaby.mdl"; }
	if (choice == 11.0f)
	{
		return qstr::progs_tarbaby_mdl;
	}
	// else if(choice == 12) { return "progs/grem.mdl"; }
	if (choice == 12.0f)
	{
		return qstr::progs_grem_mdl;
	}
	// else if(choice == 13) { return "progs/scor.mdl"; }
	if (choice == 13.0f)
	{
		return qstr::progs_scor_mdl;
	}
	// else if(choice == 14) { return "progs/mummy.mdl"; }
	if (choice == 14.0f)
	{
		return qstr::progs_mummy_mdl;
	}
	// else if(choice == 15) { return "progs/sword.mdl"; }
	if (choice == 15.0f)
	{
		return qstr::progs_sword_mdl;
	}
	// else if(choice == 16) { return "progs/wrath.mdl"; }
	if (choice == 16.0f)
	{
		return qstr::progs_wrath_mdl;
	}
	// else if(choice == 17) { return "progs/s_wrath.mdl"; }
	if (choice == 17.0f)
	{
		return qstr::progs_s_wrath_mdl;
	}
	// else if(choice == 18) { return "progs/morph_eg.mdl"; }
	if (choice == 18.0f)
	{
		return qstr::progs_morph_eg_mdl;
	}
	// else if(choice == 19) { return "progs/dragon.mdl"; }
	if (choice == 19.0f)
	{
		return qstr::progs_dragon_mdl;
	}
	// else if(choice == 20) { return "progs/ogre.mdl"; } // (Honey's model only in its maps: monster_ogre_marksman)
	if (choice == 20.0f)
	{
		return qstr::progs_ogre_mdl;
	}
	// else if(choice == 30) { return "progs/zombie.mdl"; }
	if (choice == 30.0f)
	{
		return qstr::progs_zombie_mdl;
	}
	// else if(choice == 31) { return "progs/zombie.mdl"; }
	if (choice == 31.0f)
	{
		return qstr::progs_zombie_mdl;
	}
	// else if(choice == 32) { return "progs/demon.mdl"; }
	if (choice == 32.0f)
	{
		return qstr::progs_demon_mdl;
	}
	// else if(choice == 33) { return "progs/demon.mdl"; }
	if (choice == 33.0f)
	{
		return qstr::progs_demon_mdl;
	}
	// else if(choice == 34) { return "owned/mg3/progs/ogre_rocket.mdl"; } // (MG3's own: its pack's, read in place)
	if (choice == 34.0f)
	{
		return qstr::owned_mg3_progs_ogre_rocket_mdl;
	}
	// else if(choice == 35) { return "owned/mg3/progs/dog_explosive.mdl"; }
	if (choice == 35.0f)
	{
		return qstr::owned_mg3_progs_dog_explosive_mdl;
	}
	// else if(choice == 36) { return "owned/mg3/progs/rknight.mdl"; }
	if (choice == 36.0f)
	{
		return qstr::owned_mg3_progs_rknight_mdl;
	}
	// else if(choice == 40) { return "owned/mg3/progs/teleporter_eye_blink.mdl"; }
	if (choice == 40.0f)
	{
		return qstr::owned_mg3_progs_teleporter_eye_blink;
	}
	// else if(choice == 41) { return "progs/tarbaby.mdl"; }
	if (choice == 41.0f)
	{
		return qstr::progs_tarbaby_mdl;
	}
	// else if(choice == 42) { return "progs/player.mdl"; }
	if (choice == 42.0f)
	{
		return qstr::progs_player_mdl;
	}
	// else if(choice == 43) { return "owned/mg3/progs/player_hanging_animated.mdl"; }
	if (choice == 43.0f)
	{
		return qstr::owned_mg3_progs_player_hanging_animated;
	}
	// else if(choice == 44) { return "owned/mg3/progs/lavaman.mdl"; }
	if (choice == 44.0f)
	{
		return qstr::owned_mg3_progs_lavaman_mdl;
	}
	// else if(choice == 45) { return "owned/mg3/progs/shambler_blood.mdl"; }
	if (choice == 45.0f)
	{
		return qstr::owned_mg3_progs_shambler_blood_mdl;
	}
	// else if(choice == 60) { return "owned/mg3/progs/teleporter_eye.mdl"; } // (Shub: the registered game's model, her eyes MG3's)
	if (choice == 60.0f)
	{
		return qstr::owned_mg3_progs_teleporter_eye_mdl;
	}
	// else if(choice == 61) { return "progs/zombie.mdl"; }
	if (choice == 61.0f)
	{
		return qstr::progs_zombie_mdl;
	}
	// else if(choice == 62) { return "owned/mg3/progs/teleporter_eye.mdl"; }
	if (choice == 62.0f)
	{
		return qstr::owned_mg3_progs_teleporter_eye_mdl;
	}
	// else if(choice == 63) { return "owned/mg3/progs/teleporter_eye.mdl"; }
	if (choice == 63.0f)
	{
		return qstr::owned_mg3_progs_teleporter_eye_mdl;
	}
	// else if(choice == 50) { return "progs/boss.mdl"; } // (id's: MG3's spheres too, its spawn checks)
	if (choice == 50.0f)
	{
		return qstr::progs_boss_mdl;
	}
	// else if(choice == 70) { return "progs/e1/mon_kami.mdl"; }      // Dwell's (dwell/dw_monsters.qc; DWELL.md P2b)
	if (choice == 70.0f)
	{
		return qstr::progs_e1_mon_kami_mdl;
	}
	// else if(choice == 71) { return "progs/e2/mon_brute.mdl"; }
	if (choice == 71.0f)
	{
		return qstr::progs_e2_mon_brute_mdl;
	}
	// else if(choice == 72) { return "progs/e2/mon_excavator.mdl"; }
	if (choice == 72.0f)
	{
		return qstr::progs_e2_mon_excavator_mdl;
	}
	// else if(choice == 73) { return "progs/mon_d1boss.mdl"; }
	if (choice == 73.0f)
	{
		return qstr::progs_mon_d1boss_mdl;
	}
	// else if(choice >= 200 && VR_AD_DispenserModel(choice) != "") { return VR_AD_DispenserModel(choice); } // AD support: AD's monsters (vr_ad_monsters.qc)
	if (choice >= 200.0f && QCPP_SNE (qc::VR_AD_DispenserModel (choice), qstr::empty))
	{
		return qc::VR_AD_DispenserModel (choice);
	}
	// return NULLSTR;
	return Str (I (616));
}

// buttons.qc:1034
void VR_EnemyDispenser_Spawn (float choice)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyDispenser_Spawn);
	float t0;
	// if(VR_AD_DispenserSpawn(choice))
	t0 = qc::VR_AD_DispenserSpawn (choice) != 0.0f;
	if (QI (t0))
	{
		// return; // AD support: AD's monsters, from 100 (vr_ad_monsters.qc)
		return;
	}
	// if(choice == 0)  { self.classname = "monster_army";        monster_army(); }
	if (choice == 0.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_army);
		qc::monster_army ();
		// };
		return;
	}
	// else if(choice == 1)  { self.classname = "monster_ogre";        monster_ogre(); }
	if (choice == 1.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_ogre);
		qc::monster_ogre (game::self ());
		// };
		return;
	}
	// else if(choice == 2)  { self.classname = "monster_zombie";      monster_zombie(); }
	if (choice == 2.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_zombie);
		qc::monster_zombie ();
		// };
		return;
	}
	// else if(choice == 3)  { self.classname = "monster_shambler";    monster_shambler(); }
	if (choice == 3.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_shambler);
		qc::monster_shambler (game::self ());
		// };
		return;
	}
	// else if(choice == 4)  { self.classname = "monster_wizard";      monster_wizard(); }
	if (choice == 4.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_wizard);
		qc::monster_wizard (game::self ());
		// };
		return;
	}
	// else if(choice == 5)  { self.classname = "monster_knight";      monster_knight(); }
	if (choice == 5.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_knight);
		qc::monster_knight ();
		// };
		return;
	}
	// else if(choice == 6)  { self.classname = "monster_hell_knight"; monster_hell_knight(); }
	if (choice == 6.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_hell_knight);
		qc::monster_hell_knight ();
		// };
		return;
	}
	// else if(choice == 7)  { self.classname = "monster_dog";         monster_dog(); }
	if (choice == 7.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_dog);
		qc::monster_dog (game::self ());
		// };
		return;
	}
	// else if(choice == 8)  { self.classname = "monster_enforcer";    monster_enforcer(); }
	if (choice == 8.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_enforcer);
		qc::monster_enforcer ();
		// };
		return;
	}
	// else if(choice == 9)  { self.classname = "monster_demon1";      monster_demon1(); }
	if (choice == 9.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_demon1);
		qc::monster_demon1 (game::self ());
		// };
		return;
	}
	// else if(choice == 10) { self.classname = "monster_shalrath";    monster_shalrath(); }
	if (choice == 10.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_shalrath);
		qc::monster_shalrath (game::self ());
		// };
		return;
	}
	// else if(choice == 11) { self.classname = "monster_tarbaby";     monster_tarbaby(); }
	if (choice == 11.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_tarbaby);
		qc::monster_tarbaby (game::self ());
		// };
		return;
	}
	// else if(choice == 12) { self.classname = "monster_gremlin";     monster_gremlin(); }
	if (choice == 12.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_gremlin);
		qc::monster_gremlin (game::self ());
		// };
		return;
	}
	// else if(choice == 13) { self.classname = "monster_scourge";     monster_scourge(); }
	if (choice == 13.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_scourge);
		qc::monster_scourge (game::self ());
		// };
		return;
	}
	// else if(choice == 14) { self.classname = "monster_mummy";       monster_mummy(); }
	if (choice == 14.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_mummy);
		qc::monster_mummy (game::self ());
		// };
		return;
	}
	// else if(choice == 15) { self.classname = "monster_sword";       monster_sword(); }
	if (choice == 15.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_sword);
		qc::monster_sword (game::self ());
		// };
		return;
	}
	// else if(choice == 16) { self.classname = "monster_wrath";       monster_wrath(); }
	if (choice == 16.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_wrath);
		qc::monster_wrath (game::self ());
		// };
		return;
	}
	// else if(choice == 17) { self.classname = "monster_super_wrath"; monster_super_wrath(); }
	if (choice == 17.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_super_wrath);
		qc::monster_super_wrath (game::self ());
		// };
		return;
	}
	// else if(choice == 18) { self.classname = "monster_morph";       self.spawnflags = 4 /* MORPH_EGYPT ./; monster_morph(); }
	if (choice == 18.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_morph);
		game::self ().set (&qfields::spawnflags, 4.0f);
		qc::monster_morph (game::self ());
		// };
		return;
	}
	// else if(choice == 19) { self.classname = "monster_dragon";      monster_dragon(); }
	if (choice == 19.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_dragon);
		qc::monster_dragon (game::self ());
		// };
		return;
	}
	// else if(choice == 20) { self.classname = "monster_ogre_marksman"; monster_ogre_marksman(); }
	if (choice == 20.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_ogre_marksman);
		qc::monster_ogre_marksman (game::self ());
		// };
		return;
	}
	// else if(choice == 30) { self.classname = "monster_army_infected"; monster_army_infected(); }
	if (choice == 30.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_army_infected);
		qc::monster_army_infected ();
		// };
		return;
	}
	// else if(choice == 31) { self.classname = "monster_knight_infected"; monster_knight_infected(); }
	if (choice == 31.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_knight_infected);
		qc::monster_knight_infected ();
		// };
		return;
	}
	// else if(choice == 32) { self.classname = "monster_enforcer_infected"; monster_enforcer_infected(); }
	if (choice == 32.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_enforcer_infected);
		qc::monster_enforcer_infected ();
		// };
		return;
	}
	// else if(choice == 33) { self.classname = "monster_hell_knight_infected"; monster_hell_knight_infected(); }
	if (choice == 33.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_hell_knight_infected);
		qc::monster_hell_knight_infected ();
		// };
		return;
	}
	// else if(choice == 34) { self.classname = "monster_ogre_rocket"; monster_ogre_rocket(); }
	if (choice == 34.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_ogre_rocket);
		qc::monster_ogre_rocket (game::self ());
		// };
		return;
	}
	// else if(choice == 35) { self.classname = "monster_demodog"; monster_demodog(); }
	if (choice == 35.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_demodog);
		qc::monster_demodog (game::self ());
		// };
		return;
	}
	// else if(choice == 36) { self.classname = "monster_ranged_knight"; monster_ranged_knight(); }
	if (choice == 36.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_ranged_knight);
		qc::monster_ranged_knight (game::self ());
		// };
		return;
	}
	// else if(choice == 40) { self.classname = "monster_orb";         monster_orb(); }
	if (choice == 40.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_orb);
		qc::monster_orb (game::self ());
		// };
		return;
	}
	// else if(choice == 41) { self.classname = "monster_slime";       monster_slime(); }
	if (choice == 41.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_slime);
		qc::monster_slime (game::self ());
		// };
		return;
	}
	// else if(choice == 42) { self.classname = "monster_ghost";       monster_ghost(); }
	if (choice == 42.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_ghost);
		qc::monster_ghost ();
		// };
		return;
	}
	// else if(choice == 43) { self.classname = "misc_sacrifice";      misc_sacrifice(); }
	if (choice == 43.0f)
	{
		game::self ().set (&qfields::classname, qstr::misc_sacrifice);
		qc::misc_sacrifice (game::self ());
		// };
		return;
	}
	// else if(choice == 44) { self.classname = "monster_lava_man";    monster_lava_man_mg3(); }
	if (choice == 44.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_lava_man);
		qc::monster_lava_man_mg3 (game::self ());
		// };
		return;
	}
	// else if(choice == 45) { self.classname = "monster_super_shambler"; monster_super_shambler(); }
	if (choice == 45.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_super_shambler);
		qc::monster_super_shambler (game::self ());
		// };
		return;
	}
	// else if(choice == 60) { self.classname = "monster_oldone_new"; monster_oldone_new(); self.mg3_shub_free = TRUE; }
	if (choice == 60.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_oldone_new);
		qc::monster_oldone_new (game::self ());
		game::self ().set (&qfields::mg3_shub_free, 1.0f);
		// };
		return;
	}
	// else if(choice == 61) { self.classname = "monster_szombie"; monster_szombie(); }
	if (choice == 61.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_szombie);
		qc::monster_szombie (game::self ());
		// };
		return;
	}
	// else if(choice == 62) { self.classname = "monster_shub_eye"; monster_shub_eye(); }
	if (choice == 62.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_shub_eye);
		qc::monster_shub_eye (game::self ());
		// };
		return;
	}
	// else if(choice == 63) { self.classname = "monster_shub_seeker"; monster_shub_seeker(); }
	if (choice == 63.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_shub_seeker);
		qc::monster_shub_seeker (game::self ());
		// };
		return;
	}
	// else if(choice == 50) { MG3_Chthon_FromSpawner(activator); }
	if (choice == 50.0f)
	{
		qc::MG3_Chthon_FromSpawner (game::self (), G->activator);
		// };
		return;
	}
	// else if(choice == 70) { dw_monster_kamikaze(); } // Dwell's (their spawn functions set their classnames)
	if (choice == 70.0f)
	{
		qc::dw_monster_kamikaze ();
		// };
		return;
	}
	// else if(choice == 71) { dw_monster_brute(); }
	if (choice == 71.0f)
	{
		qc::dw_monster_brute ();
		// };
		return;
	}
	// else if(choice == 72) { dw_monster_excavator(); }
	if (choice == 72.0f)
	{
		qc::dw_monster_excavator ();
		// };
		return;
	}
	// else if(choice == 73) { dw_monster_d1boss(); }
	if (choice == 73.0f)
	{
		qc::dw_monster_d1boss ();
	}
	// };
}

// buttons.qc:1087
void func_enemy_dispenser_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_enemy_dispenser_use);
	float t1 = F (80717); // (read before written on a path: the VM's slot)
	float yaw, choice, t0;
	int mdl;
	glm::vec3 org;
	// vector org = self.origin;
	org = E (G->self)->origin;
	// float yaw = self.angles_y; // (its "angle": the monster faces it, as a map's monster does)
	yaw = E (G->self)->angles.y;
	// float choice = self.weapon;
	choice = E (G->self)->weapon;
	// string mdl = VR_EnemyDispenser_Model(choice);
	mdl = qc::VR_EnemyDispenser_Model (choice).id ();
	// if(mdl != NULLSTR && !fileexists(mdl)) // (its model there: the monster's own spawn checks the rest)
	t0 = QCPP_SNE (mdl, I (616));
	if (QI (t0))
	{
		t1 = !bi::fileexists (Str (mdl));
	}
	if (t0 && t1)
	{
		// if(activator.classname == "player")
		if (QCPP_SEQ (E (G->activator)->classname, qstr::player))
		{
			// if(choice >= 40 && substring(mdl, 0, 6) == "owned/")
			if (choice >= 40.0f && QCPP_SEQ (bi::substring (Str (mdl), 0.0f, 6.0f).id (), qstr::owned))
			{
				// centerprint(activator, "Needs Dawn of the Machine (from the Quake re-release)");
				qc::centerprint (G->activator, qstr::needs_dawn_of_the_machine_from);
				// return;
				return;
			}
			// else if(choice >= 30 && choice <= 33)
			if ((choice >= 30.0f) && (choice <= 33.0f))
			{
				// centerprint(activator, "Needs the full Quake (not the shareware)");
				qc::centerprint (G->activator, qstr::needs_the_full_quake_not_the);
				// return;
				return;
			}
			// else if(choice >= 30)
			if (choice >= 30.0f)
			{
				// centerprint(activator, "Needs Dawn of the Machine (from the Quake re-release)");
				qc::centerprint (G->activator, qstr::needs_dawn_of_the_machine_from);
				// return;
				return;
			}
			// else if(choice >= 14)
			if (choice >= 14.0f)
			{
				// centerprint(activator, "Needs Dissolution of Eternity (a Quake mission pack)");
				qc::centerprint (G->activator, qstr::needs_dissolution_of_eternity_a_quake);
				// return;
				return;
			}
			// else if(choice >= 12)
			if (choice >= 12.0f)
			{
				// centerprint(activator, "Needs Scourge of Armagon (a Quake mission pack)");
				qc::centerprint (G->activator, qstr::needs_scourge_of_armagon_a_quake);
				// return;
				return;
			}
			// centerprint(activator, "Needs the full Quake (not the shareware)");
			qc::centerprint (G->activator, qstr::needs_the_full_quake_not_the);
		}
		// return;
		return;
	}
	// self = spawn();
	G->self = Ent (bi::spawn ().ofs ());
	// self.spawnflags = cvar_hget(cvarh_vr_test_spawn_flags); // (0; the tests' variants: 2 a statue knight, a multi-grenade ogre)
	game::self ().set (&qfields::spawnflags, qbi::cvar_hget (G->cvarh_vr_test_spawn_flags));
	// if((self.spawnflags & 2) && (choice == 5 || choice == 6))
	t0 = (float)((int)E (G->self)->spawnflags & (int)2.0f);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (choice == 5.0f) || (choice == 6.0f);
	}
	if (t0 && t1)
	{
		// self.targetname = "vr_test_statue"; // (a statue wakes when used: woken below, as its map's trigger would)
		game::self ().set (&qfields::targetname, qstr::vr_test_statue);
	}
	// self.angles = '0 1 0' * yaw; // (before its spawn function: walkmonster_start's ideal_yaw is taken from it)
	game::self ().set (&qfields::angles, glm::vec3 (0.0f, 1.0f, 0.0f) * yaw);
	// setorigin(self, org);
	bi::setorigin (G->self, org);
	// VR_AD_DispenserBossPrepare(choice); // AD support: a scripted boss named, or its spawn drops it (no trigger)
	qc::VR_AD_DispenserBossPrepare (game::self (), choice);
	// VR_EnemyDispenser_Spawn(choice);
	qc::VR_EnemyDispenser_Spawn (choice);
	// setorigin(self, org);
	bi::setorigin (G->self, org);
	// if(self.targetname == "vr_test_statue" && self.use)
	if (QCPP_SEQ (E (G->self)->targetname, qstr::vr_test_statue) && E (G->self)->use.bits ())
	{
		// self.use(); // (Rogue's statue knight or hell knight: stone come alive)
		QCALLD (E (G->self)->use);
	}
	// VR_AD_DispenserBossWake(); // AD support: the scripted boss woken, as its map's trigger would
	qc::VR_AD_DispenserBossWake ();
	// }
}

// buttons.qc:1150
void func_enemy_dispenser (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_enemy_dispenser);
	float t0;
	int mdl;
	// if(self.weapon < 5)
	if (self->weapon < 5.0f)
	{
		// monster_army_precache();
		qc::monster_army_precache ();
		// monster_ogre_precache();
		qc::monster_ogre_precache ();
		// monster_zombie_precache();
		qc::monster_zombie_precache ();
		// monster_shambler_precache();
		qc::monster_shambler_precache ();
		// monster_wizard_precache();
		qc::monster_wizard_precache ();
		// else
		// string mdl = VR_EnemyDispenser_Model(self.weapon);
	}
	else
	{
		mdl = qc::VR_EnemyDispenser_Model (self->weapon).id ();
		// if(mdl != NULLSTR && fileexists(mdl))
		t0 = QCPP_SNE (mdl, I (616));
		if (QI (t0))
		{
			bi::fileexists (Str (mdl));
		}
		if (t0 && F (OFS_RETURN))
		{
			// precache_model(mdl);
			bi::precache_model (Str (mdl));
			// (the phantom swordsman's sword, made for its fall: with the map, not in its first dispensing, 14-20 ms)
			if (self->weapon == 15.0f)
			{
				qc::VR_ADMelee_Ensure (7.0f);
			}
		}
		// self.movetype = MOVETYPE_NONE;
	}
	self.set (&qfields::movetype, 0.0f);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// setmodel(self, self.model);
	bi::setmodel (self, self->model);
	// self.use = func_enemy_dispenser_use;
	self.set (&qfields::use, G->func_enemy_dispenser_use);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_PrecacheOwnModel ()
{
	float* const qg = qcvm->globals;
	qc::VR_PrecacheOwnModel (game::self ());
	QCPP_DONEG ();
}
void VRButtonPressHaptic ()
{
	float* const qg = qcvm->globals;
	qc::VRButtonPressHaptic (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void button_wait ()
{
	float* const qg = qcvm->globals;
	qc::button_wait ();
	QCPP_DONEG ();
}
void button_done ()
{
	float* const qg = qcvm->globals;
	qc::button_done (game::self ());
	QCPP_DONEG ();
}
void button_return ()
{
	float* const qg = qcvm->globals;
	qc::button_return (game::self ());
	QCPP_DONEG ();
}
void button_blocked ()
{
	float* const qg = qcvm->globals;
	qc::button_blocked ();
	QCPP_DONEG ();
}
void button_campaign_unavailable ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::button_campaign_unavailable (game::self ());
}
void button_campaign_unavailable_text ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::button_campaign_unavailable_text (game::self ()).id ();
}
void button_fire ()
{
	float* const qg = qcvm->globals;
	qc::button_fire (game::self ());
	QCPP_DONEG ();
}
void button_use ()
{
	float* const qg = qcvm->globals;
	qc::button_use (game::self ());
	QCPP_DONEG ();
}
void button_touch ()
{
	float* const qg = qcvm->globals;
	qc::button_touch ();
	QCPP_DONEG ();
}
void button_handtouch ()
{
	float* const qg = qcvm->globals;
	qc::button_handtouch ();
	QCPP_DONEG ();
}
void button_wpntouch ()
{
	float* const qg = qcvm->globals;
	qc::button_wpntouch ();
	QCPP_DONEG ();
}
void VR_Buttons_List ()
{
	float* const qg = qcvm->globals;
	qc::VR_Buttons_List ();
	QCPP_DONEG ();
}
void VR_Seg_Slab ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Seg_Slab (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
}
void VR_SegmentMeetsBox ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_SegmentMeetsBox (QV (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2), QV (OFS_PARM3), QV (OFS_PARM4));
}
void VR_Button_Pressable ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Button_Pressable (Ent (I (OFS_PARM0)));
}
void VR_Button_PressBy ()
{
	float* const qg = qcvm->globals;
	qc::VR_Button_PressBy (Ent (I (OFS_PARM0)), F (OFS_PARM1), Ent (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_Buttons_PropFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Buttons_PropFrame (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Buttons_WeaponFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Buttons_WeaponFrame ();
	QCPP_DONEG ();
}
void VR_Button_Thrown ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Button_Thrown (Ent (I (OFS_PARM0)));
}
void VR_Button_PressedBy ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Button_PressedBy (game::self (), Ent (I (OFS_PARM0)));
}
void button_touch_any ()
{
	float* const qg = qcvm->globals;
	qc::button_touch_any ();
	QCPP_DONEG ();
}
void button_killed ()
{
	float* const qg = qcvm->globals;
	qc::button_killed (game::self ());
	QCPP_DONEG ();
}
void func_button ()
{
	float* const qg = qcvm->globals;
	qc::func_button (game::self ());
	QCPP_DONEG ();
}
void func_particle_emitter_think ()
{
	float* const qg = qcvm->globals;
	qc::func_particle_emitter_think (game::self ());
	QCPP_DONEG ();
}
void func_particle_emitter ()
{
	float* const qg = qcvm->globals;
	qc::func_particle_emitter (game::self ());
	QCPP_DONEG ();
}
void func_worldtext_banner_think ()
{
	float* const qg = qcvm->globals;
	qc::func_worldtext_banner_think (game::self ());
	QCPP_DONEG ();
}
void VR_WorldTextUtil_GetPageStringCharStartIdx ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_WorldTextUtil_GetPageStringCharStartIdx (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_WorldTextUtil_SetPageStringCharStartIdx ()
{
	float* const qg = qcvm->globals;
	qc::VR_WorldTextUtil_SetPageStringCharStartIdx (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_WorldTextUtil_InitializePages ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_WorldTextUtil_InitializePages (Ent (I (OFS_PARM0)));
}
void func_worldtext_banner ()
{
	float* const qg = qcvm->globals;
	qc::func_worldtext_banner (game::self ());
	QCPP_DONEG ();
}
void func_weapon_dispenser_use ()
{
	float* const qg = qcvm->globals;
	qc::func_weapon_dispenser_use ();
	QCPP_DONEG ();
}
void func_weapon_dispenser ()
{
	float* const qg = qcvm->globals;
	qc::func_weapon_dispenser (game::self ());
	QCPP_DONEG ();
}
void VR_WeaponGrabbable_Lowest ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_WeaponGrabbable_Lowest (Ent (I (OFS_PARM0)));
}
void VR_WeaponGrabbable_Clear ()
{
	float* const qg = qcvm->globals;
	qc::VR_WeaponGrabbable_Clear (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_WeaponGrabbable_Make ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_WeaponGrabbable_Make (Ent (I (OFS_PARM0))).ofs ();
}
void func_weapon_grabbable ()
{
	float* const qg = qcvm->globals;
	qc::func_weapon_grabbable (game::self ());
	QCPP_DONEG ();
}
void VR_WeaponClass_Spawn ()
{
	float* const qg = qcvm->globals;
	qc::VR_WeaponClass_Spawn (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void weapon_axe ()
{
	float* const qg = qcvm->globals;
	qc::weapon_axe (game::self ());
	QCPP_DONEG ();
}
void weapon_knight_sword ()
{
	float* const qg = qcvm->globals;
	qc::weapon_knight_sword (game::self ());
	QCPP_DONEG ();
}
void weapon_hknight_sword ()
{
	float* const qg = qcvm->globals;
	qc::weapon_hknight_sword (game::self ());
	QCPP_DONEG ();
}
void weapon_dagger ()
{
	float* const qg = qcvm->globals;
	qc::weapon_dagger (game::self ());
	QCPP_DONEG ();
}
void weapon_spear ()
{
	float* const qg = qcvm->globals;
	qc::weapon_spear (game::self ());
	QCPP_DONEG ();
}
void weapon_chainsaw ()
{
	float* const qg = qcvm->globals;
	qc::weapon_chainsaw (game::self ());
	QCPP_DONEG ();
}
void weapon_drill ()
{
	float* const qg = qcvm->globals;
	qc::weapon_drill (game::self ());
	QCPP_DONEG ();
}
void weapon_gruntgun ()
{
	float* const qg = qcvm->globals;
	qc::weapon_gruntgun (game::self ());
	QCPP_DONEG ();
}
void weapon_enfrifle ()
{
	float* const qg = qcvm->globals;
	qc::weapon_enfrifle (game::self ());
	QCPP_DONEG ();
}
void VR_EnemyDispenser_Model ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_EnemyDispenser_Model (F (OFS_PARM0)).id ();
}
void VR_EnemyDispenser_Spawn ()
{
	float* const qg = qcvm->globals;
	qc::VR_EnemyDispenser_Spawn (F (OFS_PARM0));
	QCPP_DONEG ();
}
void func_enemy_dispenser_use ()
{
	float* const qg = qcvm->globals;
	qc::func_enemy_dispenser_use ();
	QCPP_DONEG ();
}
void func_enemy_dispenser ()
{
	float* const qg = qcvm->globals;
	qc::func_enemy_dispenser (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
