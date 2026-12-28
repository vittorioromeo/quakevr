// ad_items.cpp -- the game code of QuakeC's ad/ad_items.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad_items.h"
#include "decls/ad.h"
#include "decls/ad_client.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "decls/vr_run.h"
#include "gview/ad/ad_items.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int skin = 31;
constexpr int spawnflags = 89;
constexpr int origin_z = 12;
constexpr int flags = 76;
constexpr int frame = 30;
constexpr int velocity = 16;
constexpr int ad_item_flrcheck = 3249;
constexpr int velocity_z = 18;
constexpr int ad_savedeffects = 3192;
constexpr int health = 48;
constexpr int angles_y = 20;
constexpr int items = 58;
constexpr int ammo_cells = 57;
constexpr int ad_moditems = 3188;
constexpr int ad_aused = 3066;
constexpr int ad_ckeyskin1 = 3270;
constexpr int ad_ckeyskin2 = 3271;
constexpr int ad_ckeyskin3 = 3272;
constexpr int ad_ckeyskin4 = 3273;
constexpr int velocity_y = 17;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_item_coopcheck = 10494;
constexpr int ad_item_skintype = 10495;
constexpr int ad_item_thinkloop = 10496;
constexpr int ad_item_reset = 10497;
constexpr int ad_item_debugcustomdl = 10498;
constexpr int ad_item_finished = 10499;
constexpr int ad_item_respawn = 10500;
constexpr int ad_SUB_regen = 10501;
constexpr int ad_alphafade_item_respawn = 10502;
constexpr int ad_start_item_respawn = 10503;
constexpr int ad_check_item_respawn = 10504;
constexpr int ad_item_use = 10505;
constexpr int ad_item_touch = 10506;
constexpr int ad_item_restore = 10507;
constexpr int ad_item_delay = 10508;
constexpr int ad_item_on = 10509;
constexpr int ad_item_off = 10510;
constexpr int ad_item_estate_setup = 10511;
constexpr int ad_item_start = 10512;
constexpr int ad_health_pickupcondition = 10513;
constexpr int ad_T_Heal = 10514;
constexpr int ad_health_touch = 10515;
constexpr int ad_item_health = 10516;
constexpr int ad_item_healthvial = 10517;
constexpr int ad_item_healthgem = 10518;
constexpr int ad_armor_pickupcondition = 10519;
constexpr int ad_armor_touch = 10520;
constexpr int ad_item_armor_setup = 10521;
constexpr int ad_item_armor1 = 10522;
constexpr int ad_item_armor2 = 10523;
constexpr int ad_item_armorInv = 10524;
constexpr int ad_DM_RankForWeapon = 10525;
constexpr int ad_DM_Weapon = 10526;
constexpr int ad_bound_other_ammo = 10527;
constexpr int ad_weapon_touch = 10528;
constexpr int ad_weapon_start = 10529;
constexpr int ad_weapon_upgrade_axe = 10530;
constexpr int ad_weapon_upgrade_ghook = 10531;
constexpr int ad_weapon_upgrade_ssg = 10532;
constexpr int ad_weapon_upgrade_lg = 10533;
constexpr int ad_weapon_axe = 10534;
constexpr int ad_weapon_shotgun = 10535;
constexpr int ad_weapon_supershotgun = 10536;
constexpr int ad_weapon_nailgun = 10537;
constexpr int ad_weapon_supernailgun = 10538;
constexpr int ad_weapon_grenadelauncher = 10539;
constexpr int ad_weapon_rocketlauncher = 10540;
constexpr int ad_weapon_lightning = 10541;
constexpr int ad_ammo_pickupcondition = 10542;
constexpr int ad_ammo_touch = 10543;
constexpr int ad_item_ammo_setup = 10544;
constexpr int ad_item_shells = 10545;
constexpr int ad_item_spikes = 10546;
constexpr int ad_item_rockets = 10547;
constexpr int ad_item_cells = 10548;
constexpr int ad_item_plasma = 10549;
constexpr int ad_key_touchbindmsg = 10550;
constexpr int ad_key_pickupcondition = 10551;
constexpr int ad_key_touch = 10552;
constexpr int ad_key_setup = 10553;
constexpr int ad_item_key1 = 10554;
constexpr int ad_item_key2 = 10555;
constexpr int ad_item_keyx = 10556;
constexpr int ad_item_custom_touch = 10557;
constexpr int ad_item_custom = 10558;
constexpr int ad_sigil_pickupcondition = 10559;
constexpr int ad_sigil_touch = 10560;
constexpr int ad_item_sigil = 10561;
constexpr int ad_tomeofpower_touch = 10562;
constexpr int ad_item_artifact_tomeofpower = 10563;
constexpr int ad_artifact_touch = 10564;
constexpr int ad_artifact_setup = 10565;
constexpr int ad_item_artifact_envirosuit = 10566;
constexpr int ad_item_artifact_invisibility = 10567;
constexpr int ad_item_artifact_invulnerability = 10568;
constexpr int ad_item_artifact_super_damage = 10569;
constexpr int ad_item_artifact_sharp_shooter = 10570;
constexpr int ad_item_artifact_nail_piercer = 10571;
constexpr int ad_item_artifact_airtank = 10572;
constexpr int ad_item_artifact_wetsuit = 10573;
constexpr int ad_item_artifact_lavashield = 10574;
constexpr int ad_item_artifact_blastbelt = 10575;
constexpr int ad_item_artifact_jumpboots = 10576;
constexpr int ad_BackpackText = 10577;
constexpr int ad_BackpackTouch = 10578;
constexpr int ad_DropBackpack = 10579;
constexpr int ad_item_backpack_setup = 10580;
constexpr int ad_item_backpack = 10581;
constexpr int ad_item_backpack_armour = 10582;
constexpr int ad_DropHealthpack = 10583;
constexpr int ad_CacheHealthpacks = 10584;
constexpr int ad_weapon_hammer = 10585;
constexpr int ad_weapon_plasmagun = 10586;
constexpr int ad_weapon_bomb = 10587;
constexpr int ad_item_artifact_trinity = 10588;
constexpr int ad_item_artifact_cross = 10589;
constexpr int ad_SUB_Null = 9730;
constexpr int ad_model_fade = 9780;
constexpr int ad_entity_state_use = 9790;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm aegis_of_chthon {68175}; // "Aegis of Chthon"
constexpr game::StrImm air_tank {68173}; // "Air Tank"
constexpr game::StrImm airtank {68204}; // "AirTank"
constexpr game::StrImm arcane_key_1 {68148}; // "Arcane Key 1"
constexpr game::StrImm arcane_key_2 {68149}; // "Arcane Key 2"
constexpr game::StrImm arcane_key_3 {68150}; // "Arcane Key 3"
constexpr game::StrImm arcane_key_4 {68151}; // "Arcane Key 4"
constexpr game::StrImm armor_shards {68196}; // " armor shards"
constexpr game::StrImm armor_upgraded {68195}; // "armor upgraded"
constexpr game::StrImm axe {54088}; // "Axe"
constexpr game::StrImm bang {55954}; // "!"
constexpr game::StrImm battery {68137}; // "battery"
constexpr game::StrImm bf_nl {53897}; // "bf\n"
constexpr game::StrImm blast_belt {68177}; // "Blast Belt"
constexpr game::StrImm blue_armour {68103}; // "Blue Armour"
constexpr game::StrImm box_of_cells {68141}; // "box of cells"
constexpr game::StrImm box_of_nails {68131}; // "box of nails"
constexpr game::StrImm box_of_rockets {68134}; // "box of rockets"
constexpr game::StrImm box_of_shells {68128}; // "box of shells"
constexpr game::StrImm cells {54025}; // " cells"
constexpr game::StrImm comma_space {54021}; // ", "
constexpr game::StrImm custom_item {68153}; // "Custom Item"
constexpr game::StrImm dot_dot_dot_dot_dot_dot {68092}; // "...... ("
constexpr game::StrImm dot_dot_dot_dot_dot_dot_2 {68094}; // "....... "
constexpr game::StrImm double_barrelled_shotgun {54098}; // "Double-barrelled Shotgun"
constexpr game::StrImm effects_flag_active_nl {68098}; // "...... Effects flag active\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm environment_suit {68163}; // "Environment Suit"
constexpr game::StrImm envsuit {68200}; // "EnvSuit"
constexpr game::StrImm from_a_backpack_nl {68206}; // " from a backpack\n"
constexpr game::StrImm gl {68189}; // "GL"
constexpr game::StrImm gold_key {53983}; // "gold key"
constexpr game::StrImm gold_key_2 {68198}; // "Gold Key"
constexpr game::StrImm gold_keycard {53987}; // "gold keycard"
constexpr game::StrImm gold_runekey {53985}; // "gold runekey"
constexpr game::StrImm grapple_hook {68116}; // "Grapple Hook"
constexpr game::StrImm green_armour {68101}; // "Green Armour"
constexpr game::StrImm grenade_launcher {54110}; // "Grenade Launcher"
constexpr game::StrImm health_nl {53896}; // " health\n"
constexpr game::StrImm invring {68199}; // "InvRing"
constexpr game::StrImm is_empty_removing_nl {68208}; // ".......... is empty, removing\n"
constexpr game::StrImm item_backpack {68207}; // "item_backpack"
constexpr game::StrImm item_health {54263}; // "item_health"
constexpr game::StrImm items_armor1_wav {53900}; // "items/armor1.wav"
constexpr game::StrImm items_backpack_ammo_wav {68209}; // "items/backpack_ammo.wav"
constexpr game::StrImm items_backpack_armour_wav {68213}; // "items/backpack_armour.wav"
constexpr game::StrImm jump_boots {68182}; // "Jump Boots"
constexpr game::StrImm jump_boots_2 {68179}; // "Jump Boots +2"
constexpr game::StrImm jump_boots_3 {68180}; // "Jump Boots +3"
constexpr game::StrImm jump_boots_4 {68181}; // "Jump Boots +4"
constexpr game::StrImm jumpboots {68205}; // "JumpBoots"
constexpr game::StrImm keygold {67537}; // "KEYGOLD"
constexpr game::StrImm keygreen {67540}; // "KEYGREEN"
constexpr game::StrImm keypurple {67541}; // "KEYPURPLE"
constexpr game::StrImm keyred {67539}; // "KEYRED"
constexpr game::StrImm keysilver {67538}; // "KEYSILVER"
constexpr game::StrImm keywhite {67542}; // "KEYWHITE"
constexpr game::StrImm lg {68192}; // "LG"
constexpr game::StrImm maps_ad_dm5_bsp {68138}; // "maps/ad_dm5.bsp"
constexpr game::StrImm maps_end_bsp {68121}; // "maps/end.bsp"
constexpr game::StrImm misc_basekey_wav {53969}; // "misc/basekey.wav"
constexpr game::StrImm misc_medkey_wav {53967}; // "misc/medkey.wav"
constexpr game::StrImm misc_runekey_wav {53968}; // "misc/runekey.wav"
constexpr game::StrImm missing_model_nl {68147}; // "............ Missing model\n"
constexpr game::StrImm missing_spawnflag_key_number_nl {68152}; // "............ Missing spawnflag key number!\n"
constexpr game::StrImm nail_piercer {68171}; // "Nail Piercer"
constexpr game::StrImm nailgun {54102}; // "Nailgun"
constexpr game::StrImm nails {54023}; // " nails"
constexpr game::StrImm ng {68187}; // "NG"
constexpr game::StrImm nl {62831}; // ")\n"
constexpr game::StrImm nl_2 {68096}; // "\n...... "
constexpr game::StrImm nl_3 {53510}; // "\n"
constexpr game::StrImm no_rune_type_selected_nl {68154}; // "....... No Rune type selected!?!\n"
constexpr game::StrImm pentagram_of_protection {54005}; // "Pentagram of Protection"
constexpr game::StrImm piercer {68203}; // "Piercer"
constexpr game::StrImm plasma_gun {68118}; // "Plasma Gun"
constexpr game::StrImm plasmagun {68191}; // "PlasmaGun"
constexpr game::StrImm press_i_key_to_open_inventory {68142}; // "Press 'i' Key to open Inventory\nTo see what ........... ..."
constexpr game::StrImm progs_ammo_battery0_mdl {68136}; // "progs/ammo_battery0.mdl"
constexpr game::StrImm progs_ammo_battery1_mdl {68135}; // "progs/ammo_battery1.mdl"
constexpr game::StrImm progs_ammo_cells0_mdl {68140}; // "progs/ammo_cells0.mdl"
constexpr game::StrImm progs_ammo_cells1_mdl {68139}; // "progs/ammo_cells1.mdl"
constexpr game::StrImm progs_ammo_lidlarge_mdl {68125}; // "progs/ammo_lidlarge.mdl"
constexpr game::StrImm progs_ammo_lidsmall_mdl {68127}; // "progs/ammo_lidsmall.mdl"
constexpr game::StrImm progs_ammo_nails0_mdl {68130}; // "progs/ammo_nails0.mdl"
constexpr game::StrImm progs_ammo_nails1_mdl {68129}; // "progs/ammo_nails1.mdl"
constexpr game::StrImm progs_ammo_rockets0_mdl {68133}; // "progs/ammo_rockets0.mdl"
constexpr game::StrImm progs_ammo_rockets1_mdl {68132}; // "progs/ammo_rockets1.mdl"
constexpr game::StrImm progs_ammo_shells0_mdl {68126}; // "progs/ammo_shells0.mdl"
constexpr game::StrImm progs_ammo_shells1_mdl {68124}; // "progs/ammo_shells1.mdl"
constexpr game::StrImm progs_armour_mdl {68100}; // "progs/armour.mdl"
constexpr game::StrImm progs_artifact_airtank_mdl {68172}; // "progs/artifact_airtank.mdl"
constexpr game::StrImm progs_artifact_blastbelt_mdl {68176}; // "progs/artifact_blastbelt.mdl"
constexpr game::StrImm progs_artifact_envsuit_mdl {68162}; // "progs/artifact_envsuit.mdl"
constexpr game::StrImm progs_artifact_invis_mdl {68165}; // "progs/artifact_invis.mdl"
constexpr game::StrImm progs_artifact_jumpboots_mdl {68178}; // "progs/artifact_jumpboots.mdl"
constexpr game::StrImm progs_artifact_lavashield_mdl {68174}; // "progs/artifact_lavashield.mdl"
constexpr game::StrImm progs_artifact_pent_mdl {68166}; // "progs/artifact_pent.mdl"
constexpr game::StrImm progs_artifact_piercer_mdl {68170}; // "progs/artifact_piercer.mdl"
constexpr game::StrImm progs_artifact_quad_mdl {68167}; // "progs/artifact_quad.mdl"
constexpr game::StrImm progs_artifact_sharp_mdl {68168}; // "progs/artifact_sharp.mdl"
constexpr game::StrImm progs_artifact_tome_mdl {68160}; // "progs/artifact_tome.mdl"
constexpr game::StrImm progs_health_15_mdl {66916}; // "progs/health_15.mdl"
constexpr game::StrImm progs_health_15b_mdl {66917}; // "progs/health_15b.mdl"
constexpr game::StrImm progs_health_25_mdl {66918}; // "progs/health_25.mdl"
constexpr game::StrImm progs_health_25b_mdl {66919}; // "progs/health_25b.mdl"
constexpr game::StrImm progs_key_base_mdl {68144}; // "progs/key_base.mdl"
constexpr game::StrImm progs_key_medieval_mdl {68145}; // "progs/key_medieval.mdl"
constexpr game::StrImm progs_key_rune1_mdl {68155}; // "progs/key_rune1.mdl"
constexpr game::StrImm progs_key_rune2_mdl {68156}; // "progs/key_rune2.mdl"
constexpr game::StrImm progs_key_rune3_mdl {68157}; // "progs/key_rune3.mdl"
constexpr game::StrImm progs_key_rune4_mdl {68158}; // "progs/key_rune4.mdl"
constexpr game::StrImm progs_key_runic_mdl {68143}; // "progs/key_runic.mdl"
constexpr game::StrImm quad_damage {54018}; // "Quad Damage"
constexpr game::StrImm quaddam {68201}; // "QuadDam"
constexpr game::StrImm quake_axe {68119}; // "Quake Axe"
constexpr game::StrImm red_armour {68106}; // "Red Armour"
constexpr game::StrImm removing_grapple_hook_nl {68107}; // "Removing Grapple Hook!\n"
constexpr game::StrImm removing_shadow_axe_nl {68108}; // "Removing Shadow Axe!\n"
constexpr game::StrImm ring_of_shadows {54014}; // "Ring of Shadows"
constexpr game::StrImm rl {68190}; // "RL"
constexpr game::StrImm rocket_launcher {54116}; // "Rocket Launcher"
constexpr game::StrImm rockets {54024}; // " rockets"
constexpr game::StrImm sawn_off_shotgun {68120}; // "Sawn-off Shotgun"
constexpr game::StrImm sg {68184}; // "SG"
constexpr game::StrImm shadow_axe {68115}; // "Shadow Axe"
constexpr game::StrImm shadowaxe {68183}; // "ShadowAxe"
constexpr game::StrImm sharp_shooter {68169}; // "Sharp Shooter"
constexpr game::StrImm shells {54022}; // " shells"
constexpr game::StrImm shotgun {54095}; // "Shotgun"
constexpr game::StrImm shpshoot {68202}; // "ShpShoot"
constexpr game::StrImm silver_key {53971}; // "silver key"
constexpr game::StrImm silver_key_2 {68197}; // "Silver Key"
constexpr game::StrImm silver_keycard {53975}; // "silver keycard"
constexpr game::StrImm silver_runekey {53973}; // "silver runekey"
constexpr game::StrImm sng {68188}; // "SNG"
constexpr game::StrImm ssg {68186}; // "SSG"
constexpr game::StrImm stuck_at {68097}; // " stuck at ("
constexpr game::StrImm super_nailgun {54106}; // "Super Nailgun"
constexpr game::StrImm the {68194}; // "the"
constexpr game::StrImm the_rune {68159}; // "The Rune"
constexpr game::StrImm thunderbolt {54121}; // "Thunderbolt"
constexpr game::StrImm tome_of_power {68161}; // "Tome of Power"
constexpr game::StrImm unreliable_target_s_in_coop_nl {68093}; // ") unreliable target(s) in coop!\n"
constexpr game::StrImm weapon_upgrade_lg {68123}; // "weapon_upgrade_lg"
constexpr game::StrImm weapon_upgrade_ssg {68122}; // "weapon_upgrade_ssg"
constexpr game::StrImm widow_maker_shotgun {68193}; // "Widow Maker Shotgun"
constexpr game::StrImm widowmaker {68185}; // "WidowMaker"
constexpr game::StrImm widowmaker_shotgun {68117}; // "Widowmaker Shotgun"
constexpr game::StrImm with_custom_mdl {68095}; // " with Custom mdl ("
constexpr game::StrImm yellow_armour {68105}; // "Yellow Armour"
constexpr game::StrImm you_get {54020}; // "You get "
constexpr game::StrImm you_got {53995}; // "You got "
constexpr game::StrImm you_got_a_brand_new_left {68110}; // "You got a brand new left hook\n"
constexpr game::StrImm you_got_a_handful_of_shells {68111}; // "You got a handful of Shells\n"
constexpr game::StrImm you_got_another_axe_to_grind {68109}; // "You got another axe to grind\n"
constexpr game::StrImm you_got_another_burst_of_plasma {68114}; // "You got another burst of plasma\n"
constexpr game::StrImm you_got_some_aaa_batteries_nl {68113}; // "You got some AAA batteries\n"
constexpr game::StrImm you_got_the {53930}; // "You got the "
constexpr game::StrImm you_got_triple_barrel_boomstick_nl {68112}; // "You got triple barrel boomstick\n"
constexpr game::StrImm you_receive {53895}; // "You receive "
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_items.qc:79
void ad_item_coopcheck (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_coopcheck);
	if (G->coop <= 0.0f)
	{
		return;
	}
	if (self->ad_progspawnlist != 0.0f)
	{
		return;
	}
	if (QCPP_SNE (self->target, qstr::empty) || QCPP_SNE (self->ad_target2, qstr::empty))
	{
		bi::dprint (qstr::dot_dot_dot_dot_dot_dot);
		bi::dprint (self->classname);
		bi::dprint (qstr::unreliable_target_s_in_coop_nl);
	}
}

// ad/ad_items.qc:106
float ad_item_skintype (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_skintype);
	if (E (G->world)->worldtype == 0.0f && !E (ad_targ)->ad_skin_override)
	{
		return qk::ad_SKIN_MEDIEVAL;
	}
	if (E (G->world)->worldtype == 1.0f && !E (ad_targ)->ad_skin_override)
	{
		return qk::ad_SKIN_MEDIEVAL;
	}
	if (E (ad_targ)->ad_skin_override == 2.0f)
	{
		return qk::ad_SKIN_MEDIEVAL;
	}
	// else return ad_SKIN_BASE;
	return 0.0f;
}

// ad/ad_items.qc:118
void ad_item_thinkloop (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_thinkloop);
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	if (self->ad_item_expired > 0.0f && self->ad_item_expired < G->time)
	{
		bi::remove (self);
	}
	if (self->ad_item_skinanim > 0.0f)
	{
		self.set (&qfields::ad_item_skincycle, self->ad_item_skincycle + 1.0f);
		if (self->ad_item_skincycle > qk::ad_MODEL_ANIM_SPEED)
		{
			self.set (&qfields::ad_item_skincycle, 0.0f);
			self.set (&qfields::ad_item_skinanim_no, self->ad_item_skinanim_no + 1.0f);
			if (self->ad_item_skinanim_no > qk::ad_MODEL_ANIM_RANGE)
			{
				self.set (&qfields::ad_item_skinanim_no, 0.0f);
			}
		}
		self.set (&qfields::skin, self->ad_item_skinanim_no);
	}
	if (self->ad_item_flrcheck > 0.0f)
	{
		qc::ad_ent_floorcheck (self, self->ad_item_flrcheck);
		self.set (&qfields::oldorigin, self->origin);
	}
	self.set (&qfields::think, game::Fn (fnum::ad_item_thinkloop));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// ad/ad_items.qc:154
void ad_item_reset ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_reset);
	game::self ().set (&qfields::ad_attack_finished, 0.0f);
	if (!E (G->self)->ad_estate_on)
	{
		qc::ad_item_estate_setup (game::self ());
	}
	QCALLD (E (G->self)->ad_estate_on);
}

// ad/ad_items.qc:163
void ad_item_debugcustomdl (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_debugcustomdl);
	if (QI (QCPP_SNE (self->mdl, qstr::empty)))
	{
		game::dprint (qstr::dot_dot_dot_dot_dot_dot_2, self->classname, qstr::with_custom_mdl, self->mdl, qstr::nl);
		qc::ad_spawn_marker (self->origin + glm::vec3 (0.0f, 0.0f, 32.0f), qk::ad_SPNMARK_GREEN);
	}
}

// ad/ad_items.qc:174
void ad_item_finished ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_finished);
	const Ent self = game::self ();
	if (G->coop > 0.0f)
	{
		if (self->ad_classgroup == qk::ad_CG_WEAPON)
		{
			if (G->ad_coop_weapons == 0.0f && self->ad_respawn_time > 0.0f)
			{
				if (self->ad_respawn_time > qk::ad_RESPAWN_COOP)
				{
					self.set (&qfields::ad_respawn_time, qk::ad_RESPAWN_COOP);
				}
				self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_ITEM_RESPAWN));
			}
		}
		else if (self->ad_classgroup == qk::ad_CG_HEALTH)
		{
			if (G->ad_coop_health == 1.0f && self->ad_respawn_time > 0.0f)
			{
				self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_ITEM_RESPAWN));
			}
		}
		else if (self->ad_classgroup == qk::ad_CG_AMMOITEM)
		{
			if (G->ad_coop_ammoboxes == 1.0f && self->ad_respawn_time > 0.0f)
			{
				self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_ITEM_RESPAWN));
			}
		}
		else if (self->ad_classgroup == qk::ad_CG_ARTIFACT)
		{
			if (G->ad_coop_powerups == 1.0f && self->ad_respawn_time > 0.0f)
			{
				self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_ITEM_RESPAWN));
			}
		}
	}
	self.set (&qfields::ad_attack_finished, qk::ad_LARGE_TIMER);
	if (!self->ad_estate_off)
	{
		qc::ad_item_estate_setup (self);
	}
	QCALLD (self->ad_estate_off);
}

// ad/ad_items.qc:210
void ad_item_respawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_respawn);
	qc::sound (G->self, qk::CHAN_VOICE, Str (G->ad_SOUND_RESPAWN), 1.0f, qk::ATTN_NORM);
	if (qc::ad_query_configflag (qk::ad_SVR_PARTICLES) != 0.0f)
	{
		if (E (E (G->self)->ad_respawn_part)->ad_classtype == qk::ad_CT_PARTICLEEMIT)
		{
			qc::ad_misc_particle_off (game::self (), Ent (QI (E (G->self)->ad_respawn_part.bits ())));
		}
		if ((float)((int)E (G->self)->ad_respawn_style & (int)qk::ad_PARTICLE_BURST_RING) != 0.0f)
		{
			qc::ad_particle_ring (game::self (),
			                      E (G->self)->origin + E (G->self)->ad_respawn_ofs,
			                      glm::vec3 (0.0f, 0.0f, 4.0f),
			                      glm::vec3 (4.0f, 4.0f, 16.0f),
			                      qk::ad_RESPAWN_EXPRADIUS,
			                      qk::ad_RESPAWN_PARTICLES,
			                      qk::ad_RESPAWN_EXPTIME,
			                      E (G->self)->ad_respawn_style);
		}
		else if ((float)((int)E (G->self)->ad_respawn_style & (int)qk::ad_PARTICLE_BURST_CENTER) != 0.0f)
		{
			// ad_particle_explode(self.origin + self.ad_respawn_ofs, ad_RESPAWN_PARTICLES*2, ad_RESPAWN_EXPTIME, self.ad_respawn_style, self.ad_respawn_style);
			qc::ad_particle_explode (game::self (),
			                         E (G->self)->origin + E (G->self)->ad_respawn_ofs,
			                         64.0f,
			                         qk::ad_RESPAWN_EXPTIME,
			                         E (G->self)->ad_respawn_style,
			                         E (G->self)->ad_respawn_style);
		}
	}
	game::self ().set (&qfields::alpha, 1.0f);
	QCALLD (E (G->self)->ad_estate_reset);
}

// ad/ad_items.qc:233
void ad_SUB_regen ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SUB_regen);
	qc::sound (G->self, qk::CHAN_VOICE, Str (G->ad_SOUND_RESPAWN), 1.0f, qk::ATTN_NORM);
	qc::ad_item_reset ();
}

// ad/ad_items.qc:243
void ad_alphafade_item_respawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_alphafade_item_respawn);
	if (E (G->self)->waitmin > G->time)
	{
		game::self ().set (&qfields::speed, 1.0f - ((E (G->self)->waitmin - G->time) / E (G->self)->ad_respawn_time));
		game::self ().set (&qfields::alpha, 0.100000001f + ((E (G->self)->speed * 0.400000006f) * qbi::random ()));
		if (E (E (G->self)->ad_respawn_part)->ad_part_style == qk::ad_PARTICLE_STYLE_RESPAWN)
		{
			float t0 = E (G->self)->ad_respawn_part.bits ();
			Ent (QI (t0)).set (&qfields::ad_part_limit, qbi::rint (qk::ad_RESPAWN_PARTICLES * E (G->self)->speed));
		}
		game::self ().set (&qfields::think, game::Fn (fnum::ad_alphafade_item_respawn));
		game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
		return;
	}
	qc::ad_item_respawn ();
}

// ad/ad_items.qc:260
void ad_start_item_respawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_start_item_respawn);
	if (E (G->self)->waitmin > G->time)
	{
		return;
	}
	if ((E (G->self)->ad_respawn_trig == 1.0f) && (float)((int)E (G->self)->spawnflags & (int)qk::ad_ITEM_RESPAWN))
	{
		if (E (G->self)->ad_respawn_count > 0.0f)
		{
			game::self ().set (&qfields::ad_respawn_count, E (G->self)->ad_respawn_count - 1.0f);
			if (E (G->self)->ad_respawn_count == 0.0f)
			{
				game::self ().set (&qfields::spawnflags,
				                   E (G->self)->spawnflags -
				                       (float)((int)E (G->self)->spawnflags & (int)qk::ad_ITEM_RESPAWN));
			}
		}
		qc::ad_item_respawn ();
		return;
	}
	if ((G->deathmatch == 1.0f) || (float)((int)E (G->self)->spawnflags & (int)qk::ad_ITEM_RESPAWN))
	{
		bi::setmodel (G->self, E (G->self)->mdl);
		bi::setsize (G->self, E (G->self)->ad_bbmins, E (G->self)->ad_bbmaxs);
		game::self ().set (&qfields::waitmin, G->time + E (G->self)->ad_respawn_time);
		game::self ().set (&qfields::alpha, 0.100000001f);
		if (E (G->self)->ad_respawn_count > 0.0f)
		{
			game::self ().set (&qfields::ad_respawn_count, E (G->self)->ad_respawn_count - 1.0f);
			if (E (G->self)->ad_respawn_count == 0.0f)
			{
				game::self ().set (&qfields::spawnflags,
				                   E (G->self)->spawnflags -
				                       (float)((int)E (G->self)->spawnflags & (int)qk::ad_ITEM_RESPAWN));
			}
		}
		if (qc::ad_query_configflag (qk::ad_SVR_PARTICLES) != 0.0f)
		{
			if (E (G->self)->ad_part_emitter)
			{
				qc::ad_misc_particle_off (game::self (), Ent (QI (E (G->self)->ad_part_emitter.bits ())));
			}
			if (E (G->self)->ad_respawn_effect != 0.0f)
			{
				if (E (E (G->self)->ad_respawn_part)->ad_classtype == qk::ad_CT_PARTICLEEMIT)
				{
					qc::ad_misc_particle_on (Ent (QI (E (G->self)->ad_respawn_part.bits ())));
				}
				else
				{
					int t90 = qc::ad_spawn_pemitter (G->self, G->self, qk::ad_PARTICLE_STYLE_RESPAWN, qk::ad_PARTICLE_START_ON)
					              .ofs ();
					game::self ().set (&qfields::ad_respawn_part, Ent (t90));
				}
			}
		}
		qc::ad_alphafade_item_respawn ();
	}
}

// ad/ad_items.qc:309
void ad_check_item_respawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_check_item_respawn);
	if (!QI (E (G->self)->ad_respawn_trig))
	{
		qc::ad_start_item_respawn ();
	}
}

// ad/ad_items.qc:316
void ad_item_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_use);
	if (((float)((int)E (G->self)->spawnflags & (int)qk::ad_ITEM_RESPAWN)) && E (G->self)->ad_respawn_trig &&
	    (E (G->self)->ad_estate == qk::ad_ESTATE_OFF))
	{
		qc::ad_start_item_respawn ();
		return;
	}
	if ((float)((int)E (G->self)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (E (G->self)->ad_attack_finished > G->time)
	{
		return;
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ITEM_FLOATING) != 0.0f)
	{
		game::self ().set (&qfields::movetype, qk::MOVETYPE_TOSS);
		QSETF (G->self, fld::origin_z, 498086, E (G->self)->origin.z + 4.0f);
		game::self ().set (&qfields::flags, E (G->self)->flags - (float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND));
	}
}

// ad/ad_items.qc:341
void ad_item_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_touch);
	if (E (G->self)->ad_touchedvoid != 0.0f)
	{
		qc::ad_entity_hide (G->self);
		return;
	}
	if ((float)((int)E (G->self)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (!QI ((float)((int)E (G->other)->flags & (int)qk::FL_CLIENT)))
	{
		return;
	}
	if (E (G->other)->health < 1.0f)
	{
		return;
	}
	if ((float)((int)E (G->other)->flags & (int)qk::FL_NOTARGET) && (G->ad_map_notargetblock == 0.0f))
	{
		return;
	}
	if (E (G->self)->ad_attack_finished > G->time)
	{
		return;
	}
	// defined by item function
	QCALLD (E (G->self)->ad_touch2);
}

// ad/ad_items.qc:355
void ad_item_restore ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_restore);
	const Ent self = game::self ();
	if (qc::VR_AD_BackpackRestore () != 0.0f)
	{
		return;
	}
	if (self->ad_classgroup == qk::ad_CG_AMMOITEM)
	{
		if (((float)((int)self->spawnflags & (int)qk::ad_A_LID)) && self->ad_attachment.bits ())
		{
			self->ad_attachment.set (&qfields::solid, qk::SOLID_NOT);
			self->ad_attachment.set (&qfields::movetype, self->movetype);
			bi::setmodel (self->ad_attachment, self->ad_headmdl);
			bi::setsize (self->ad_attachment, self->mins, self->maxs);
			bi::setorigin (self->ad_attachment, self->origin + glm::vec3 (0.0f, 0.0f, 1.0f));
			self->ad_attachment.set (&qfields::flags,
			                         E (self->ad_attachment)->flags -
			                             (float)((int)E (self->ad_attachment)->flags & (int)qk::FL_ONGROUND));
			self->ad_attachment.set (&qfields::angles, self->angles);
			if (self->ad_frame_box <= 0.0f)
			{
				float t0 = self->ad_attachment.bits ();
				Ent (QI (t0)).set (&qfields::frame, qbi::rint (1.0f + (qbi::random () * 6.0f)));
			}
			else if (self->ad_frame_box > 7.0f)
			{
				self.set (&qfields::ad_frame_box, 1.0f);
			}
			if (self->ad_frame_box > 0.0f)
			{
				self->ad_attachment.set (&qfields::frame, self->ad_frame_box);
			}
			if (self->ad_classtype == qk::ad_CT_AMMOSHELLS)
			{
				self->ad_attachment.set (&qfields::skin, self->skin);
			}
			else
			{
				self->ad_attachment.set (&qfields::skin, 2.0f + self->skin);
			}
		}
		else if (self->ad_frame_override != 0.0f)
		{
			if (self->ad_frame_box == -1.0f)
			{
				self.set (&qfields::frame, qbi::rint (1.0f + (qbi::random () * 6.0f)));
			}
			else if (self->ad_frame_box > 7.0f)
			{
				self.set (&qfields::ad_frame_box, 1.0f);
			}
			if (self->ad_frame_box > 0.0f)
			{
				QSETF (G->self, fld::frame, 498232, self->ad_frame_box);
			}
		}
	}
	if ((self->ad_item_flrcheck > 0.0f) || (self->ad_item_skinanim > 0.0f))
	{
		self.set (&qfields::nextthink, G->time + (qbi::random () * 0.5f));
		self.set (&qfields::think, game::Fn (fnum::ad_item_thinkloop));
	}
}

// ad/ad_items.qc:404
void ad_item_delay ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_delay);
	if (E (G->self)->ad_touchedvoid != 0.0f)
	{
		qc::ad_entity_hide (G->self);
		return;
	}
	if (E (G->self)->ad_estate == qk::ad_ESTATE_DISABLE)
	{
		return;
	}
	game::self ().set (&qfields::ad_estate_use, game::Fn (fnum::ad_item_use));
	game::self ().set (&qfields::touch, game::Fn (fnum::ad_item_touch));
	game::self ().set (&qfields::ad_attack_finished, 0.0f);
	game::self ().set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	game::self ().set (&qfields::movetype, qk::MOVETYPE_NONE);
	game::self ().set (&qfields::solid, qk::SOLID_TRIGGER);
	bi::setmodel (G->self, E (G->self)->mdl);
	bi::setsize (G->self, E (G->self)->ad_bbmins, E (G->self)->ad_bbmaxs);
	bi::setorigin (G->self, E (G->self)->oldorigin);
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ITEM_FLOATING) != 0.0f)
	{
		if (E (G->self)->ad_item_flrcheck > 0.0f)
		{
			game::self ().set (&qfields::ad_item_flrcheck, 0.0f);
		}
	}
	else
	{
		game::self ().set (&qfields::movetype, qk::MOVETYPE_TOSS);
		game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		QSETF (G->self, fld::origin_z, 498299, E (G->self)->origin.z + 6.0f);
		if (!QI (bi::droptofloor ()))
		{
			bi::dprint (qstr::nl_2);
			bi::dprint (E (G->self)->classname);
			bi::dprint (qstr::stuck_at);
			bi::dprint (bi::vtos (E (G->self)->origin));
			bi::dprint (qstr::nl);
			qc::ad_spawn_marker (E (G->self)->origin, qk::ad_SPNMARK_YELLOW);
			if (bi::pointcontents (E (G->self)->origin) == qk::CONTENT_SOLID)
			{
				bi::remove (G->self);
				return;
			}
		}
	}
	if (E (G->self)->ad_item_tossvel > 0.0f)
	{
		game::self ().set (&qfields::movetype, qk::MOVETYPE_TOSS);
		game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		game::self ().set (&qfields::flags, E (G->self)->flags - (float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND));
		bi::makevectors (E (G->self)->angles);
		game::self ().set (&qfields::velocity, G->v_forward * E (G->self)->ad_item_tossvel);
		QSETF (G->self, fld::velocity_z, 498348, E (G->self)->velocity.z + E (G->self)->ad_item_tossvel);
	}
	if (E (G->self)->ad_item_flrcheck > 0.0f)
	{
		QSETF (G->self, fld::ad_item_flrcheck, 498356, qbi::fabs (E (G->self)->mins.z) + 16.0f);
	}
	if (qc::ad_query_configflag (qk::ad_SVR_PARTICLES) == qk::ad_SVR_PARTICLES)
	{
		if (!(float)((int)E (G->self)->spawnflags & (int)qk::ad_ITEM_NOEFFECTS) && (E (G->self)->ad_part_active > 0.0f))
		{
			int t91 = qc::ad_spawn_pemitter (G->self, G->self, E (G->self)->ad_part_active, qk::ad_PARTICLE_START_ON).ofs ();
			game::self ().set (&qfields::ad_part_emitter, Ent (t91));
		}
	}
	game::self ().set (&qfields::oldorigin, E (G->self)->origin);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		game::self ().set (&qfields::spawnflags, E (G->self)->spawnflags - qk::ad_ENT_STARTOFF);
		if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ITEM_RESPAWN) != 0.0f)
		{
			qc::ad_start_item_respawn ();
			return;
		}
		qc::ad_item_restore ();
		return;
	}
	qc::ad_item_restore ();
}

// ad/ad_items.qc:494
void ad_item_on ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_on);
	const Ent self = game::self ();
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	if (self->ad_savedeffects > 0.0f)
	{
		self.set (&qfields::effects, self->ad_savedeffects);
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_ENT_STARTOFF) || (self->ad_attack_finished > G->time))
	{
		self.set (&qfields::solid, qk::SOLID_NOT);
		return;
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_ITEM_FLOATING) != 0.0f)
	{
		self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	}
	else
	{
		self.set (&qfields::movetype, qk::MOVETYPE_TOSS);
	}
	self.set (&qfields::solid, qk::SOLID_TRIGGER);
	bi::setmodel (G->self, self->mdl);
	bi::setsize (G->self, self->ad_bbmins, self->ad_bbmaxs);
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	if (self->ad_part_emitter)
	{
		qc::ad_misc_particle_on (self->ad_part_emitter);
	}
	self.set (&qfields::think, game::Fn (fnum::ad_SUB_Null));
	qc::ad_item_restore ();
}

// ad/ad_items.qc:522
void ad_item_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_off);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::solid, qk::SOLID_NOT);
	bi::setmodel (self, qstr::empty);
	self.set (&qfields::effects, 0.0f);
	bi::setsize (self, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	if (!QI ((float)((int)self->spawnflags & (int)qk::ad_ITEM_FLOATING)))
	{
		bi::setorigin (self, self->oldorigin);
	}
	if (self->ad_attachment)
	{
		bi::setmodel (self->ad_attachment, qstr::empty);
		bi::setsize (self->ad_attachment, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	}
}

// ad/ad_items.qc:541
void ad_item_estate_setup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_estate_setup);
	if (self->use == game::Fn (fnum::ad_SUB_regen))
	{
		self.set (&qfields::use, game::Fn (fnum::ad_SUB_regen));
	}
	else if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	self.set (&qfields::ad_estate_on, game::Fn (fnum::ad_item_on));
	self.set (&qfields::ad_estate_off, game::Fn (fnum::ad_item_off));
	self.set (&qfields::ad_estate_use, game::Fn (fnum::ad_item_delay));
	self.set (&qfields::ad_estate_reset, game::Fn (fnum::ad_item_reset));
}

// ad/ad_items.qc:554
void ad_item_start ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_start);
	const Ent self = game::self ();
	// Save origin
	self.set (&qfields::oldorigin, self->origin);
	// Static item, no movement
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	QSETF (G->self, fld::flags, 498505, (float)((int)self->flags | (int)qk::FL_ITEM));
	if (self->effects != 0.0f)
	{
		bi::dprint (qstr::effects_flag_active_nl);
		QSETF (G->self, fld::ad_savedeffects, 498513, self->effects);
	}
	self.set (&qfields::effects, 0.0f);
	if (self->ad_respawn_time < 0.0f)
	{
		self.set (&qfields::ad_respawn_trig, 1.0f);
	}
	if ((self->ad_respawn_time > 0.0f) && (self->ad_respawn_time < 1.0f))
	{
		self.set (&qfields::ad_respawn_time, 1.0f);
	}
	if (self->ad_respawn_count < 0.0f)
	{
		self.set (&qfields::ad_respawn_count, 1.0f);
	}
	if (self->sounds == 4.0f)
	{
		self.set (&qfields::noise, game::Str (G->ad_SOUND_EMPTY));
	}
	if (self->ad_progspawnlist != 0.0f)
	{
		qc::ad_item_proglist_setup (G->self);
		return;
	}
	if (qc::ad_check_nightmare (self) == 1.0f)
	{
		return;
	}
	if (qc::ad_check_coop (self) == 1.0f)
	{
		return;
	}
	qc::ad_item_estate_setup (self);
	if ((float)((int)self->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		QCALLD (self->ad_estate_off);
		return;
	}
	self.set (&qfields::nextthink, (G->time + 0.100000001f) + (qbi::random () * 0.5f));
	self.set (&qfields::think, self->ad_estate_use);
}

// ad/ad_items.qc:606
float ad_health_pickupcondition (Ent ad_hpplayer, Ent ad_hpitem)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_health_pickupcondition);
	if (E (ad_hpplayer)->health <= 0.0f)
	{
		return 1.0f;
	}
	if (E (ad_hpitem)->ad_classtype == qk::ad_CT_HEALMEGA)
	{
		if (!(E (ad_hpplayer)->health >= E (ad_hpplayer)->ad_mega_health))
		{
			return 0.0f;
		}
		return 1.0f;
	}
	if (E (ad_hpplayer)->health >= E (ad_hpplayer)->max_health)
	{
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_items.qc:629
float ad_T_Heal (Ent ad_targ, float ad_t_healamount, float ad_ignore)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_T_Heal);
	if (E (ad_targ)->health <= 0.0f)
	{
		return 0.0f;
	}
	if (!ad_ignore && E (ad_targ)->health >= E (G->other)->max_health)
	{
		return 0.0f;
	}
	ad_t_healamount = qbi::ceil (ad_t_healamount);
	QSETF (ad_targ, fld::health, 498609, E (ad_targ)->health + ad_t_healamount);
	if (!ad_ignore && E (ad_targ)->health >= E (G->other)->max_health)
	{
		ad_targ.set (&qfields::health, E (G->other)->max_health);
	}
	if (E (ad_targ)->health > E (ad_targ)->ad_mega_health)
	{
		ad_targ.set (&qfields::health, E (ad_targ)->ad_mega_health);
	}
	return 1.0f;
}

// ad/ad_items.qc:644
void ad_health_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_health_touch);
	float t0;
	int ad_s;
	if (E (G->self)->ad_classtype == qk::ad_CT_HEALMEGA)
	{
		if (E (G->other)->health >= E (G->other)->ad_mega_health)
		{
			return;
		}
		t0 = qc::ad_T_Heal (G->other, E (G->self)->healamount, 1.0f);
		if (QI (t0))
			goto s498652;
		return;
	}
	t0 = qc::ad_T_Heal (G->other, E (G->self)->healamount, 0.0f);
	if (!QI (t0))
	{
		return;
	}
s498652:
	qc::ad_health_touchrandomizer (game::self ());
	qc::ad_ResetDebuffBurning (G->other);
	qc::ad_ResetDebuffPoisoned (G->other);
	qc::sprint (G->other, qstr::you_receive);
	ad_s = bi::ftos (E (G->self)->healamount).id ();
	qc::sprint (G->other, Str (ad_s));
	qc::sprint (G->other, qstr::health_nl);
	if (QI (QCPP_SNE (E (G->self)->noise, G->ad_SOUND_EMPTY)))
	{
		qc::sound (G->other, qk::CHAN_ITEM, Str (QI (E (G->self)->noise.bits ())), 1.0f, qk::ATTN_NORM);
	}
	qc::stuffcmd (G->other, qstr::bf_nl);
	G->ad_activator = G->other;
	qc::ad_SUB_UseTargets ();
	if (E (G->self)->ad_classtype == qk::ad_CT_HEALMEGA)
	{
		qc::ad_RotDeBuff (G->other, E (G->self)->ad_rotting_qty);
	}
	if (E (G->self)->ad_progspawnlist != 0.0f)
	{
		return;
	}
	qc::ad_item_finished ();
	qc::ad_check_item_respawn ();
}

// ad/ad_items.qc:711
void ad_item_health ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_health);
	if (qc::ad_health_checkrandomizer () == 1.0f)
	{
		return;
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::H_ROTTEN) != 0.0f)
	{
		if (qc::ad_item_skintype (G->self) == qk::ad_SKIN_MEDIEVAL)
		{
			game::self ().set (&qfields::mdl, game::Str (G->ad_MODEL_HEAL15));
			// self.ad_respawn_style = ad_PARTICLE_BURST_RED + ad_PARTICLE_BURST_RING;
			game::self ().set (&qfields::ad_respawn_style, 260.0f);
		}
		else
		{
			game::self ().set (&qfields::mdl, game::Str (G->ad_MODEL_HEAL15B));
			// self.ad_respawn_style = ad_PARTICLE_BURST_WHITE + ad_PARTICLE_BURST_RING;
			game::self ().set (&qfields::ad_respawn_style, 320.0f);
		}
		game::self ().set (&qfields::noise, game::Str (G->ad_SOUND_HEAL15));
		if (E (G->self)->healamount < 1.0f)
		{
			game::self ().set (&qfields::healamount, qk::ad_HEAL_ROT);
		}
		game::self ().set (&qfields::ad_classtype, qk::ad_CT_HEALROT);
		game::self ().set (&qfields::ad_respawn_effect, 1.0f);
		game::self ().set (&qfields::ad_respawn_ofs, glm::vec3 (0.0f, 0.0f, 16.0f));
	}
	else if ((float)((int)E (G->self)->spawnflags & (int)qk::H_MEGA) != 0.0f)
	{
		if (qc::ad_item_skintype (G->self) == qk::ad_SKIN_MEDIEVAL)
		{
			game::self ().set (&qfields::mdl, game::Str (G->ad_MODEL_HEAL100));
			// self.ad_respawn_style = ad_PARTICLE_BURST_RED + ad_PARTICLE_BURST_RING;
			game::self ().set (&qfields::ad_respawn_style, 260.0f);
		}
		else
		{
			game::self ().set (&qfields::mdl, game::Str (G->ad_MODEL_HEAL100B));
			// self.ad_respawn_style = ad_PARTICLE_BURST_WHITE + ad_PARTICLE_BURST_RING;
			game::self ().set (&qfields::ad_respawn_style, 320.0f);
			game::self ().set (&qfields::ad_item_skinanim, 1.0f);
		}
		game::self ().set (&qfields::noise, game::Str (G->ad_SOUND_HEAL100));
		if (E (G->self)->healamount < 1.0f)
		{
			game::self ().set (&qfields::healamount, qk::ad_HEAL_MEGA);
		}
		game::self ().set (&qfields::ad_classtype, qk::ad_CT_HEALMEGA);
		game::self ().set (&qfields::ad_part_active, qk::ad_PARTICLE_STYLE_MEGAH);
		game::self ().set (&qfields::ad_respawn_effect, 1.0f);
		game::self ().set (&qfields::ad_respawn_ofs, glm::vec3 (0.0f, 0.0f, 28.0f));
		game::self ().set (&qfields::ad_rotting_qty, 0.0f);
	}
	else
	{
		if (qc::ad_item_skintype (G->self) == qk::ad_SKIN_MEDIEVAL)
		{
			game::self ().set (&qfields::mdl, game::Str (G->ad_MODEL_HEAL25));
			// self.ad_respawn_style = ad_PARTICLE_BURST_RED + ad_PARTICLE_BURST_RING;
			game::self ().set (&qfields::ad_respawn_style, 260.0f);
			game::self ().set (&qfields::ad_respawn_ofs, glm::vec3 (0.0f, 0.0f, 24.0f));
		}
		else
		{
			game::self ().set (&qfields::mdl, game::Str (G->ad_MODEL_HEAL25B));
			// self.ad_respawn_style = ad_PARTICLE_BURST_WHITE + ad_PARTICLE_BURST_RING;
			game::self ().set (&qfields::ad_respawn_style, 320.0f);
			game::self ().set (&qfields::ad_respawn_ofs, glm::vec3 (0.0f, 0.0f, 16.0f));
			game::self ().set (&qfields::ad_item_skinanim, 1.0f);
		}
		game::self ().set (&qfields::noise, game::Str (G->ad_SOUND_HEAL25));
		if (E (G->self)->healamount < 1.0f)
		{
			game::self ().set (&qfields::healamount, qk::ad_HEAL_NORM);
		}
		game::self ().set (&qfields::ad_classtype, qk::ad_CT_HEALNORM);
		game::self ().set (&qfields::ad_respawn_effect, 1.0f);
	}
	bi::precache_model (E (G->self)->mdl);
	bi::precache_sound (E (G->self)->noise);
	if (qc::ad_query_configflag (qk::ad_SVR_ITEMOFFSET) == 0.0f)
	{
		game::self ().set (&qfields::oldorigin, E (G->self)->origin + glm::vec3 (16.0f, 16.0f, 0.0f));
		bi::setorigin (G->self, E (G->self)->oldorigin);
	}
	if (E (G->world)->ad_no_item_rotate && (E (G->self)->angles.y == 0.0f))
	{
		QSETF (G->self, fld::angles_y, 498820, 360.0f);
	}
	if (E (G->self)->angles.y <= 0.0f)
	{
		QSETF (G->self, fld::angles_y, 498828, qbi::rint (qbi::random () * 359.0f));
	}
	game::self ().set (&qfields::ad_touch2, game::Fn (fnum::ad_health_touch));
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_HEALTH);
	game::self ().set (&qfields::ad_bbmins, qk::ad_VEC_HEAL_MIN);
	game::self ().set (&qfields::ad_bbmaxs, qk::ad_VEC_HEAL_MAX);
	if (E (G->self)->ad_respawn_time == 0.0f)
	{
		game::self ().set (&qfields::ad_respawn_time, qk::ad_RESPAWN_HEALTH);
	}
	qc::ad_item_coopcheck (game::self ());
	qc::ad_item_start ();
}

// ad/ad_items.qc:827
void ad_item_healthvial ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_healthvial);
	const Ent self = game::self ();
	self.set (&qfields::ad_classtype, qk::ad_CT_HEALVIAL);
	self.set (&qfields::ad_respawn_effect, 1.0f);
	self.set (&qfields::ad_respawn_ofs, glm::vec3 (0.0f, 0.0f, 20.0f));
	self.set (&qfields::mdl, game::Str (G->ad_MODEL_HEAL5));
	if (self->healamount < 1.0f)
	{
		self.set (&qfields::healamount, qbi::rint (2.0f + (qbi::random () * 3.0f)));
	}
	self.set (&qfields::noise, game::Str (G->ad_SOUND_HEAL05));
	bi::precache_model (self->mdl);
	bi::precache_sound (self->noise);
	// self.ad_respawn_style = ad_PARTICLE_BURST_RED + ad_PARTICLE_BURST_CENTER;
	self.set (&qfields::ad_respawn_style, 516.0f);
	self.set (&qfields::ad_touch2, game::Fn (fnum::ad_health_touch));
	self.set (&qfields::ad_classgroup, qk::ad_CG_HEALTH);
	self.set (&qfields::ad_bbmins, glm::vec3 (-8.0f, -8.0f, 0.0f));
	self.set (&qfields::ad_bbmaxs, glm::vec3 (8.0f, 8.0f, 32.0f));
	if (self->ad_respawn_time == 0.0f)
	{
		self.set (&qfields::ad_respawn_time, qk::ad_RESPAWN_HEALTH);
	}
	qc::ad_item_coopcheck (self);
	qc::ad_item_start ();
}

// ad/ad_items.qc:853
void ad_item_healthgem ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_healthgem);
	qc::ad_item_healthvial ();
}

// ad/ad_items.qc:859
float ad_armor_pickupcondition (Ent ad_armplayer, Ent ad_armitem)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_armor_pickupcondition);
	float ad_arm1 = E (ad_armplayer)->armortype * E (ad_armplayer)->armorvalue;
	float ad_arm2 = E (ad_armitem)->armortype * E (ad_armitem)->armorvalue;
	if (ad_arm1 >= ad_arm2)
	{
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_items.qc:871
void ad_armor_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_armor_touch);
	if (qc::ad_armor_pickupcondition (G->other, G->self) != 0.0f)
	{
		return;
	}
	qc::ad_armour_touchrandomizer (game::self ());
	G->other.set (&qfields::armortype, E (G->self)->armortype);
	G->other.set (&qfields::armorvalue, E (G->self)->armorvalue);
	// other.items = other.items - (other.items & (ad_IT_ARMOR1 | ad_IT_ARMOR2 | ad_IT_ARMOR3)) + self.items;
	G->other.set (&qfields::items,
	              (E (G->other)->items - (float)((int)E (G->other)->items & (int)57344.0f)) + E (G->self)->items);
	qc::sprint (G->other, qstr::you_got_the);
	qc::sprint (G->other, Str (QI (E (G->self)->netname.bits ())));
	qc::sprint (G->other, qstr::nl_3);
	if (QI (QCPP_SNE (E (G->self)->noise, G->ad_SOUND_EMPTY)))
	{
		qc::sound (G->other, qk::CHAN_ITEM, Str (QI (E (G->self)->noise.bits ())), 1.0f, qk::ATTN_NORM);
	}
	qc::stuffcmd (G->other, qstr::bf_nl);
	G->ad_activator = G->other;
	qc::ad_SUB_UseTargets ();
	if (E (G->self)->ad_progspawnlist != 0.0f)
	{
		return;
	}
	qc::ad_item_finished ();
	qc::ad_check_item_respawn ();
}

// ad/ad_items.qc:901
void ad_item_armor_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_armor_setup);
	const Ent self = game::self ();
	self.set (&qfields::ad_classgroup, qk::ad_CG_ARMOR);
	self.set (&qfields::ad_part_active, qk::ad_PARTICLE_STYLE_ARMOR);
	self.set (&qfields::ad_touch2, game::Fn (fnum::ad_armor_touch));
	self.set (&qfields::ad_bbmins, glm::vec3 (-16.0f, -16.0f, 0.0f));
	self.set (&qfields::ad_bbmaxs, glm::vec3 (16.0f, 16.0f, 56.0f));
	if (self->ad_respawn_time == 0.0f)
	{
		self.set (&qfields::ad_respawn_time, qk::ad_RESPAWN_ARMOR);
	}
	self.set (&qfields::noise, qstr::items_armor1_wav);
	qc::ad_item_coopcheck (self);
	qc::ad_item_start ();
}

// ad/ad_items.qc:937
void ad_item_armor1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_armor1);
	if (qc::ad_armour_checkrandomizer () == 1.0f)
	{
		return;
	}
	qc::ad_item_debugcustomdl (game::self ());
	if (QCPP_SEQ (E (G->self)->mdl, qstr::empty))
	{
		game::self ().set (&qfields::mdl, qstr::progs_armour_mdl);
		game::self ().set (&qfields::skin, 0.0f);
	}
	bi::precache_model (E (G->self)->mdl);
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_ARMOR1);
	game::self ().set (&qfields::items, qk::IT_ARMOR1);
	if (QCPP_SEQ (E (G->self)->netname, qstr::empty))
	{
		game::self ().set (&qfields::netname, qstr::green_armour);
	}
	if (E (G->self)->armortype <= 0.0f)
	{
		game::self ().set (&qfields::armortype, qk::ad_ARMOR_GRN_TYPE);
	}
	if (E (G->self)->armorvalue <= 0.0f)
	{
		game::self ().set (&qfields::armorvalue, qk::ad_ARMOR_GRN_VALUE);
	}
	game::self ().set (&qfields::ad_respawn_effect, 1.0f);
	// self.ad_respawn_style = ad_PARTICLE_BURST_GREEN + ad_PARTICLE_BURST_RING;
	game::self ().set (&qfields::ad_respawn_style, 258.0f);
	game::self ().set (&qfields::ad_respawn_ofs, glm::vec3 (0.0f, 0.0f, 24.0f));
	qc::ad_item_armor_setup ();
}

// ad/ad_items.qc:981
void ad_item_armor2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_armor2);
	if (qc::ad_armour_checkrandomizer () == 1.0f)
	{
		return;
	}
	qc::ad_item_debugcustomdl (game::self ());
	if (QCPP_SEQ (E (G->self)->mdl, qstr::empty))
	{
		game::self ().set (&qfields::mdl, qstr::progs_armour_mdl);
	}
	bi::precache_model (E (G->self)->mdl);
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_ARMOR2);
	game::self ().set (&qfields::items, qk::IT_ARMOR2);
	if (E (G->self)->armortype <= 0.0f)
	{
		game::self ().set (&qfields::armortype, qk::ad_ARMOR_YEL_TYPE);
	}
	if (E (G->self)->armorvalue <= 0.0f)
	{
		game::self ().set (&qfields::armorvalue, qk::ad_ARMOR_YEL_VALUE);
	}
	game::self ().set (&qfields::ad_respawn_effect, 1.0f);
	game::self ().set (&qfields::ad_respawn_ofs, glm::vec3 (0.0f, 0.0f, 24.0f));
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ARMOR_BLUE) != 0.0f)
	{
		if (QCPP_SEQ (E (G->self)->netname, qstr::empty))
		{
			game::self ().set (&qfields::netname, qstr::blue_armour);
		}
		// self.ad_respawn_style = ad_PARTICLE_BURST_BLUE + ad_PARTICLE_BURST_RING;
		game::self ().set (&qfields::ad_respawn_style, 264.0f);
		game::self ().set (&qfields::skin, 3.0f);
	}
	else
	{
		if (QCPP_SEQ (E (G->self)->netname, qstr::empty))
		{
			game::self ().set (&qfields::netname, qstr::yellow_armour);
		}
		// self.ad_respawn_style = ad_PARTICLE_BURST_YELLOW + ad_PARTICLE_BURST_RING;
		game::self ().set (&qfields::ad_respawn_style, 257.0f);
		game::self ().set (&qfields::skin, 1.0f);
	}
	qc::ad_item_armor_setup ();
}

// ad/ad_items.qc:1035
void ad_item_armorInv ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_armorInv);
	if (qc::ad_armour_checkrandomizer () == 1.0f)
	{
		return;
	}
	qc::ad_item_debugcustomdl (game::self ());
	if (QCPP_SEQ (E (G->self)->mdl, qstr::empty))
	{
		game::self ().set (&qfields::mdl, qstr::progs_armour_mdl);
		game::self ().set (&qfields::skin, 2.0f);
	}
	bi::precache_model (E (G->self)->mdl);
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_ARMORINV);
	game::self ().set (&qfields::items, qk::IT_ARMOR3);
	if (QCPP_SEQ (E (G->self)->netname, qstr::empty))
	{
		game::self ().set (&qfields::netname, qstr::red_armour);
	}
	if (E (G->self)->armortype <= 0.0f)
	{
		game::self ().set (&qfields::armortype, qk::ad_ARMOR_RED_TYPE);
	}
	if (E (G->self)->armorvalue <= 0.0f)
	{
		game::self ().set (&qfields::armorvalue, qk::ad_ARMOR_RED_VALUE);
	}
	game::self ().set (&qfields::ad_respawn_effect, 1.0f);
	// self.ad_respawn_style = ad_PARTICLE_BURST_RED + ad_PARTICLE_BURST_RING;
	game::self ().set (&qfields::ad_respawn_style, 260.0f);
	game::self ().set (&qfields::ad_respawn_ofs, glm::vec3 (0.0f, 0.0f, 24.0f));
	qc::ad_item_armor_setup ();
}

// ad/ad_items.qc:1060
float ad_DM_RankForWeapon (float ad_w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_DM_RankForWeapon);
	if (ad_w == qk::IT_LIGHTNING)
	{
		return 1.0f;
	}
	if (ad_w == qk::IT_ROCKET_LAUNCHER)
	{
		return 2.0f;
	}
	if (ad_w == qk::IT_SUPER_NAILGUN)
	{
		return 3.0f;
	}
	if (ad_w == qk::IT_GRENADE_LAUNCHER)
	{
		return 4.0f;
	}
	if (ad_w == qk::IT_SUPER_SHOTGUN)
	{
		return 5.0f;
	}
	if (ad_w == qk::IT_NAILGUN)
	{
		return 6.0f;
	}
	// Axe
	return 7.0f;
}

// ad/ad_items.qc:1072
void ad_DM_Weapon (Ent self, float, float ad_new)
{
	const FnFrame frame (fnum::ad_DM_Weapon);
	float ad_oldrank = qc::ad_DM_RankForWeapon (self->weapon);
	float ad_newrank = qc::ad_DM_RankForWeapon (ad_new);
	if (ad_newrank < ad_oldrank)
	{
		self.set (&qfields::weapon, ad_new);
	}
}

// ad/ad_items.qc:1083
void ad_bound_other_ammo (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_bound_other_ammo);
	if (E (ad_targ)->ammo_shells > qk::ad_AMMO_MAXSHELLS)
	{
		ad_targ.set (&qfields::ammo_shells, qk::ad_AMMO_MAXSHELLS);
	}
	if (E (ad_targ)->ammo_nails > qk::ad_AMMO_MAXNAILS)
	{
		ad_targ.set (&qfields::ammo_nails, qk::ad_AMMO_MAXNAILS);
	}
	if (E (ad_targ)->ammo_rockets > qk::ad_AMMO_MAXROCKETS)
	{
		ad_targ.set (&qfields::ammo_rockets, qk::ad_AMMO_MAXROCKETS);
	}
	if (E (ad_targ)->ammo_cells > qk::ad_AMMO_MAXCELLS)
	{
		ad_targ.set (&qfields::ammo_cells, qk::ad_AMMO_MAXCELLS);
	}
}

// ad/ad_items.qc:1092
void ad_weapon_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_weapon_touch);
	float ad_pickupammo;
	if (qc::VR_AD_WeaponTouch (game::self ()) != 0.0f)
	{
		return;
	}
	// ad_pickupweapon = ad_pickupmodweapon = ad_IT_NOWEAPON;
	float ad_pickupmodweapon = 0.0f;
	float ad_pickupweapon = 0.0f;
	float ad_moditem = 0.0f;
	if (E (G->self)->ad_classtype == qk::ad_CT_UPGRADE_AXE)
	{
		if ((float)((int)E (G->other)->ad_moditems & (int)qk::ad_IT_UPGRADE_GHOOK) != 0.0f)
		{
			qc::sprint (G->other, qstr::removing_grapple_hook_nl);
			QSETF (G->other,
			       fld::ad_moditems,
			       499179,
			       E (G->other)->ad_moditems - (float)((int)E (G->other)->ad_moditems & (int)qk::ad_IT_UPGRADE_GHOOK));
		}
		ad_pickupweapon = qk::IT_AXE;
		ad_pickupmodweapon = qk::ad_IT_UPGRADE_AXE;
		if ((G->deathmatch > 0.0f) && (float)((int)E (G->other)->ad_moditems & (int)ad_pickupweapon))
		{
			return;
		}
		qc::ad_update_configflag (qk::ad_SVR_UPDAXE, 1.0f);
		ad_moditem = 1.0f;
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_UPGRADE_GHOOK)
	{
		if ((float)((int)E (G->other)->ad_moditems & (int)qk::ad_IT_UPGRADE_AXE) != 0.0f)
		{
			qc::sprint (G->other, qstr::removing_shadow_axe_nl);
			QSETF (G->other,
			       fld::ad_moditems,
			       499209,
			       E (G->other)->ad_moditems - (float)((int)E (G->other)->ad_moditems & (int)qk::ad_IT_UPGRADE_AXE));
			qc::ad_update_configflag (qk::ad_SVR_UPDAXE, 0.0f);
		}
		ad_pickupweapon = qk::IT_AXE;
		ad_pickupmodweapon = qk::ad_IT_UPGRADE_GHOOK;
		if (G->deathmatch > 0.0f && (float)((int)E (G->other)->ad_moditems & (int)ad_pickupweapon))
		{
			return;
		}
		ad_moditem = 1.0f;
		if (E (G->self)->ad_fall_dmg != 0.0f)
		{
			if (E (G->self)->ad_fall_dmg < 0.0f)
			{
				G->ad_map_falldmg = 0.0f;
			}
			else
			{
				G->ad_map_falldmg = E (G->self)->ad_fall_dmg;
			}
		}
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_AXE)
	{
		ad_pickupweapon = qk::IT_AXE;
		ad_pickupmodweapon = qk::ad_IT_NOWEAPON;
		ad_pickupammo = 0.0f;
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_SHOTGUN)
	{
		ad_pickupweapon = qk::IT_SHOTGUN;
		ad_pickupmodweapon = qk::ad_IT_NOWEAPON;
		if (G->deathmatch > 0.0f && (float)((int)E (G->other)->items & (int)ad_pickupweapon))
		{
			return;
		}
		if (G->coop > 0.0f && (float)((int)E (G->other)->items & (int)ad_pickupweapon))
		{
			// if (other.ammo_shells > ad_AMMO_MAXSHELLS*0.5) ad_pickupammo = 0;
			if (E (G->other)->ammo_shells > 100.0f)
			{
				ad_pickupammo = 0.0f;
			}
			else
			{
				ad_pickupammo = E (G->self)->aflag;
			}
		}
		else
		{
			ad_pickupammo = E (G->self)->aflag;
		}
		G->other.set (&qfields::ammo_shells, E (G->other)->ammo_shells + ad_pickupammo);
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_UPGRADE_SSG)
	{
		ad_pickupweapon = qk::IT_SUPER_SHOTGUN;
		ad_pickupmodweapon = qk::ad_IT_UPGRADE_SSG;
		if (G->deathmatch > 0.0f && (float)((int)E (G->other)->ad_moditems & (int)ad_pickupweapon))
		{
			return;
		}
		if (G->coop > 0.0f && (float)((int)E (G->other)->ad_moditems & (int)ad_pickupweapon))
		{
			// if (other.ammo_shells > ad_AMMO_MAXSHELLS*0.5) ad_pickupammo = 0;
			if (E (G->other)->ammo_shells > 100.0f)
			{
				ad_pickupammo = 0.0f;
			}
			else
			{
				ad_pickupammo = E (G->self)->aflag;
			}
		}
		else
		{
			ad_pickupammo = E (G->self)->aflag;
		}
		G->other.set (&qfields::ammo_shells, E (G->other)->ammo_shells + ad_pickupammo);
		qc::ad_update_configflag (qk::ad_SVR_UPDSSG, 1.0f);
		ad_moditem = 1.0f;
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_SUPER_SHOTGUN)
	{
		ad_pickupweapon = qk::IT_SUPER_SHOTGUN;
		ad_pickupmodweapon = qk::ad_IT_NOWEAPON;
		if (G->deathmatch > 0.0f && (float)((int)E (G->other)->items & (int)ad_pickupweapon))
		{
			return;
		}
		if (G->coop > 0.0f && (float)((int)E (G->other)->items & (int)ad_pickupweapon))
		{
			// if (other.ammo_shells > ad_AMMO_MAXSHELLS*0.5) ad_pickupammo = 0;
			if (E (G->other)->ammo_shells > 100.0f)
			{
				ad_pickupammo = 0.0f;
			}
			else
			{
				ad_pickupammo = E (G->self)->aflag;
			}
		}
		else
		{
			ad_pickupammo = E (G->self)->aflag;
		}
		G->other.set (&qfields::ammo_shells, E (G->other)->ammo_shells + ad_pickupammo);
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_NAILGUN)
	{
		ad_pickupweapon = qk::IT_NAILGUN;
		ad_pickupmodweapon = qk::ad_IT_NOWEAPON;
		if (G->deathmatch > 0.0f && (float)((int)E (G->other)->items & (int)ad_pickupweapon))
		{
			return;
		}
		if (G->coop > 0.0f && (float)((int)E (G->other)->items & (int)ad_pickupweapon))
		{
			// if (other.ammo_nails > ad_AMMO_MAXNAILS*0.5) ad_pickupammo = 0;
			if (E (G->other)->ammo_nails > 100.0f)
			{
				ad_pickupammo = 0.0f;
			}
			else
			{
				ad_pickupammo = E (G->self)->aflag;
			}
		}
		else
		{
			ad_pickupammo = E (G->self)->aflag;
		}
		G->other.set (&qfields::ammo_nails, E (G->other)->ammo_nails + ad_pickupammo);
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_SUPER_NAILGUN)
	{
		ad_pickupweapon = qk::IT_SUPER_NAILGUN;
		ad_pickupmodweapon = qk::ad_IT_NOWEAPON;
		if (G->deathmatch > 0.0f && (float)((int)E (G->other)->items & (int)ad_pickupweapon))
		{
			return;
		}
		if (G->coop > 0.0f && (float)((int)E (G->other)->items & (int)ad_pickupweapon))
		{
			// if (other.ammo_nails > ad_AMMO_MAXNAILS*0.5) ad_pickupammo = 0;
			if (E (G->other)->ammo_nails > 100.0f)
			{
				ad_pickupammo = 0.0f;
			}
			else
			{
				ad_pickupammo = E (G->self)->aflag;
			}
		}
		else
		{
			ad_pickupammo = E (G->self)->aflag;
		}
		G->other.set (&qfields::ammo_nails, E (G->other)->ammo_nails + ad_pickupammo);
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_GRENADE_LAUNCHER)
	{
		ad_pickupweapon = qk::IT_GRENADE_LAUNCHER;
		ad_pickupmodweapon = qk::ad_IT_NOWEAPON;
		if (G->deathmatch > 0.0f && (float)((int)E (G->other)->items & (int)ad_pickupweapon))
		{
			return;
		}
		if (G->coop > 0.0f && (float)((int)E (G->other)->items & (int)ad_pickupweapon))
		{
			// if (other.ammo_rockets > ad_AMMO_MAXROCKETS*0.5) ad_pickupammo = 0;
			if (E (G->other)->ammo_rockets > 50.0f)
			{
				ad_pickupammo = 0.0f;
			}
			else
			{
				ad_pickupammo = E (G->self)->aflag;
			}
		}
		else
		{
			ad_pickupammo = E (G->self)->aflag;
		}
		G->other.set (&qfields::ammo_rockets, E (G->other)->ammo_rockets + ad_pickupammo);
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_ROCKET_LAUNCHER)
	{
		ad_pickupweapon = qk::IT_ROCKET_LAUNCHER;
		ad_pickupmodweapon = qk::ad_IT_NOWEAPON;
		if (G->deathmatch > 0.0f && (float)((int)E (G->other)->items & (int)ad_pickupweapon))
		{
			return;
		}
		if (G->coop > 0.0f && (float)((int)E (G->other)->items & (int)ad_pickupweapon))
		{
			// if (other.ammo_rockets > ad_AMMO_MAXROCKETS*0.5) ad_pickupammo = 0;
			if (E (G->other)->ammo_rockets > 50.0f)
			{
				ad_pickupammo = 0.0f;
			}
			else
			{
				ad_pickupammo = E (G->self)->aflag;
			}
		}
		else
		{
			ad_pickupammo = E (G->self)->aflag;
		}
		G->other.set (&qfields::ammo_rockets, E (G->other)->ammo_rockets + ad_pickupammo);
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_UPGRADE_LG)
	{
		ad_pickupweapon = qk::IT_LIGHTNING;
		ad_pickupmodweapon = qk::ad_IT_UPGRADE_LG;
		if (G->deathmatch > 0.0f && (float)((int)E (G->other)->ad_moditems & (int)ad_pickupweapon))
		{
			return;
		}
		if (G->coop > 0.0f && (float)((int)E (G->other)->ad_moditems & (int)ad_pickupweapon))
		{
			// if (other.ammo_cells > ad_AMMO_MAXCELLS*0.5) ad_pickupammo = 0;
			if (E (G->other)->ammo_cells > 50.0f)
			{
				ad_pickupammo = 0.0f;
			}
			else
			{
				ad_pickupammo = E (G->self)->aflag;
			}
		}
		else
		{
			ad_pickupammo = E (G->self)->aflag;
		}
		G->other.set (&qfields::ammo_cells, E (G->other)->ammo_cells + ad_pickupammo);
		qc::ad_update_configflag (qk::ad_SVR_UPDLG, 1.0f);
		ad_moditem = 1.0f;
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_LIGHTNING)
	{
		ad_pickupweapon = qk::IT_LIGHTNING;
		ad_pickupmodweapon = qk::ad_IT_NOWEAPON;
		if (G->deathmatch > 0.0f && (float)((int)E (G->other)->items & (int)ad_pickupweapon))
		{
			return;
		}
		if (G->coop > 0.0f && (float)((int)E (G->other)->items & (int)ad_pickupweapon))
		{
			// if (other.ammo_cells > ad_AMMO_MAXCELLS*0.5) ad_pickupammo = 0;
			if (E (G->other)->ammo_cells > 50.0f)
			{
				ad_pickupammo = 0.0f;
			}
			else
			{
				ad_pickupammo = E (G->self)->aflag;
			}
		}
		else
		{
			ad_pickupammo = E (G->self)->aflag;
		}
		G->other.set (&qfields::ammo_cells, E (G->other)->ammo_cells + ad_pickupammo);
	}
	else
	{
		return;
	}
	QSETF (G->self, fld::ad_aused, 499532, E (G->self)->ad_aused + E (G->self)->aflag);
	if (E (G->self)->ad_classtype == qk::ad_CT_UPGRADE_AXE &&
	    (float)((int)E (G->other)->ad_moditems & (int)qk::ad_IT_UPGRADE_AXE))
	{
		qc::sprint (G->other, qstr::you_got_another_axe_to_grind);
	}
	else
	{
		if (E (G->self)->ad_classtype == qk::ad_CT_UPGRADE_GHOOK &&
		    (float)((int)E (G->other)->ad_moditems & (int)qk::ad_IT_UPGRADE_GHOOK))
		{
			qc::sprint (G->other, qstr::you_got_a_brand_new_left);
		}
		else
		{
			if (E (G->self)->ad_classtype == qk::ad_CT_SUPER_SHOTGUN &&
			    (float)((int)E (G->other)->ad_moditems & (int)qk::ad_IT_UPGRADE_SSG))
			{
				qc::sprint (G->other, qstr::you_got_a_handful_of_shells);
			}
			else
			{
				if (E (G->self)->ad_classtype == qk::ad_CT_UPGRADE_SSG &&
				    (float)((int)E (G->other)->ad_moditems & (int)qk::ad_IT_UPGRADE_SSG))
				{
					qc::sprint (G->other, qstr::you_got_triple_barrel_boomstick_nl);
				}
				else
				{
					if (E (G->self)->ad_classtype == qk::ad_CT_LIGHTNING &&
					    (float)((int)E (G->other)->ad_moditems & (int)qk::ad_IT_UPGRADE_LG))
					{
						qc::sprint (G->other, qstr::you_got_some_aaa_batteries_nl);
					}
					else
					{
						if (E (G->self)->ad_classtype == qk::ad_CT_UPGRADE_LG &&
						    (float)((int)E (G->other)->ad_moditems & (int)qk::ad_IT_UPGRADE_LG))
						{
							qc::sprint (G->other, qstr::you_got_another_burst_of_plasma);
						}
						else
						{
							qc::sprint (G->other, qstr::you_got_the);
							qc::sprint (G->other, Str (QI (E (G->self)->netname.bits ())));
							qc::sprint (G->other, qstr::nl_3);
						}
					}
				}
			}
		}
	}
	if (QI (QCPP_SNE (E (G->self)->noise, G->ad_SOUND_EMPTY)))
	{
		qc::sound (G->other, qk::CHAN_ITEM, Str (QI (E (G->self)->noise.bits ())), 1.0f, qk::ATTN_NORM);
	}
	qc::stuffcmd (G->other, qstr::bf_nl);
	qc::ad_bound_other_ammo (G->other);
	if (G->deathmatch > 0.0f)
	{
		if ((ad_moditem && (ad_pickupmodweapon == qk::ad_IT_UPGRADE_AXE)) &&
		    (float)((int)E (G->other)->ad_moditems & (int)ad_pickupweapon))
		{
			ad_pickupweapon = 0.0f;
		}
		else
		{
			if ((ad_moditem && (ad_pickupmodweapon == qk::ad_IT_UPGRADE_GHOOK)) &&
			    (float)((int)E (G->other)->ad_moditems & (int)ad_pickupweapon))
			{
				ad_pickupweapon = 0.0f;
			}
			else
			{
				if (ad_pickupweapon == qk::IT_SHOTGUN && (float)((int)E (G->other)->items & (int)ad_pickupweapon))
				{
					ad_pickupweapon = 0.0f;
				}
			}
		}
	}
	if (ad_pickupweapon != 0.0f)
	{
		G->other.set (&qfields::items, (float)((int)E (G->other)->items | (int)ad_pickupweapon));
		if (ad_moditem != 0.0f)
		{
			G->other.set (&qfields::ad_moditems, (float)((int)E (G->other)->ad_moditems | (int)ad_pickupmodweapon));
		}
		if (G->deathmatch != 0.0f)
		{
			qc::ad_DM_Weapon (game::self (), E (G->other)->weapon, ad_pickupweapon);
		}
		else
		{
			G->other.set (&qfields::weapon, ad_pickupweapon);
		}
		qc::ad_W_SetCurrentAmmo (G->other);
	}
	G->ad_activator = G->other;
	qc::ad_SUB_UseTargets ();
	if (E (G->self)->ad_progspawnlist != 0.0f)
	{
		return;
	}
	qc::ad_item_finished ();
	qc::ad_check_item_respawn ();
	if (G->coop > 0.0f)
	{
		game::self ().set (&qfields::target, qstr::empty);
		game::self ().set (&qfields::ad_target2, qstr::empty);
	}
}

// ad/ad_items.qc:1344
void ad_weapon_start ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_weapon_start);
	const Ent self = game::self ();
	self.set (&qfields::ad_classgroup, qk::ad_CG_WEAPON);
	self.set (&qfields::ad_touch2, game::Fn (fnum::ad_weapon_touch));
	self.set (&qfields::ad_bbmins, qk::ad_VEC_WPNS_MIN);
	self.set (&qfields::ad_bbmaxs, qk::ad_VEC_WPNS_MAX);
	if (self->ad_respawn_time == 0.0f)
	{
		self.set (&qfields::ad_respawn_time, qk::ad_RESPAWN_WEAPON);
	}
	self.set (&qfields::noise, game::Str (G->ad_WEAPON_PICKUP));
	self.set (&qfields::ad_aused, 0.0f);
	qc::ad_item_start ();
}

// ad/ad_items.qc:1376
void ad_weapon_upgrade_axe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_weapon_upgrade_axe);
	const Ent self = game::self ();
	qc::ad_item_debugcustomdl (self);
	if (QCPP_SEQ (self->mdl, qstr::empty))
	{
		self.set (&qfields::mdl, game::Str (G->ad_MODEL_GWEAP_UPAXE));
		self.set (&qfields::skin, 4.0f);
	}
	bi::precache_model (self->mdl);
	self.set (&qfields::weapon, qk::ad_IT_UPGRADE_AXE);
	self.set (&qfields::ad_classtype, qk::ad_CT_UPGRADE_AXE);
	if (QCPP_SEQ (self->netname, qstr::empty))
	{
		self.set (&qfields::netname, qstr::shadow_axe);
	}
	if (self->ad_upgrade_axe != 0.0f)
	{
		self.set (&qfields::ad_upgrade_axe, 0.0f);
	}
	self.set (&qfields::aflag, 0.0f);
	qc::ad_weapon_start ();
}

// ad/ad_items.qc:1410
void ad_weapon_upgrade_ghook ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_weapon_upgrade_ghook);
	const Ent self = game::self ();
	qc::ad_item_debugcustomdl (self);
	if (QCPP_SEQ (self->mdl, qstr::empty))
	{
		self.set (&qfields::mdl, game::Str (G->ad_MODEL_GWEAP_GHOOK));
	}
	bi::precache_model (self->mdl);
	self.set (&qfields::weapon, qk::ad_IT_UPGRADE_GHOOK);
	self.set (&qfields::ad_classtype, qk::ad_CT_UPGRADE_GHOOK);
	if (QCPP_SEQ (self->netname, qstr::empty))
	{
		self.set (&qfields::netname, qstr::grapple_hook);
	}
	if (self->ad_upgrade_ghook != 0.0f)
	{
		self.set (&qfields::ad_upgrade_ghook, 0.0f);
	}
	if (self->ad_fall_dmg == 0.0f)
	{
		self.set (&qfields::ad_fall_dmg, -1.0f);
	}
	self.set (&qfields::aflag, 0.0f);
	qc::ad_weapon_start ();
}

// ad/ad_items.qc:1448
void ad_weapon_upgrade_ssg ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_weapon_upgrade_ssg);
	const Ent self = game::self ();
	qc::ad_item_debugcustomdl (self);
	if (QCPP_SEQ (self->mdl, qstr::empty))
	{
		self.set (&qfields::mdl, game::Str (G->ad_MODEL_GWEAP_UPSSG));
	}
	bi::precache_model (self->mdl);
	self.set (&qfields::weapon, qk::ad_IT_UPGRADE_SSG);
	self.set (&qfields::ad_classtype, qk::ad_CT_UPGRADE_SSG);
	if (QCPP_SEQ (self->netname, qstr::empty))
	{
		self.set (&qfields::netname, qstr::widowmaker_shotgun);
	}
	if (self->ad_upgrade_ssg != 0.0f)
	{
		self.set (&qfields::ad_upgrade_ssg, 0.0f);
	}
	if (self->aflag == 0.0f)
	{
		self.set (&qfields::aflag, qk::ad_AMMO_SHELLS_WPN);
	}
	else if (self->aflag < 0.0f)
	{
		self.set (&qfields::aflag, 0.0f);
	}
	qc::ad_weapon_start ();
}

// ad/ad_items.qc:1486
void ad_weapon_upgrade_lg ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_weapon_upgrade_lg);
	const Ent self = game::self ();
	qc::ad_item_debugcustomdl (self);
	if (QCPP_SEQ (self->mdl, qstr::empty))
	{
		self.set (&qfields::mdl, game::Str (G->ad_MODEL_GWEAP_UPLG));
	}
	bi::precache_model (self->mdl);
	self.set (&qfields::weapon, qk::ad_IT_UPGRADE_LG);
	self.set (&qfields::ad_classtype, qk::ad_CT_UPGRADE_LG);
	if (QCPP_SEQ (self->netname, qstr::empty))
	{
		self.set (&qfields::netname, qstr::plasma_gun);
	}
	if (self->ad_upgrade_lg != 0.0f)
	{
		self.set (&qfields::ad_upgrade_lg, 0.0f);
	}
	if (self->aflag == 0.0f)
	{
		self.set (&qfields::aflag, qk::ad_AMMO_CELLS_WPN);
	}
	else if (self->aflag < 0.0f)
	{
		self.set (&qfields::aflag, 0.0f);
	}
	qc::ad_weapon_start ();
}

// ad/ad_items.qc:1524
void ad_weapon_axe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_weapon_axe);
	const Ent self = game::self ();
	qc::ad_item_debugcustomdl (self);
	if (QCPP_SEQ (self->mdl, qstr::empty))
	{
		self.set (&qfields::mdl, game::Str (G->ad_MODEL_GWEAP_AXE));
	}
	bi::precache_model (self->mdl);
	self.set (&qfields::weapon, qk::IT_AXE);
	self.set (&qfields::ad_classtype, qk::ad_CT_AXE);
	if (QCPP_SEQ (self->netname, qstr::empty))
	{
		self.set (&qfields::netname, qstr::quake_axe);
	}
	self.set (&qfields::aflag, 0.0f);
	qc::ad_weapon_start ();
}

// ad/ad_items.qc:1559
void ad_weapon_shotgun ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_weapon_shotgun);
	const Ent self = game::self ();
	qc::ad_item_debugcustomdl (self);
	if (QCPP_SEQ (self->mdl, qstr::empty))
	{
		self.set (&qfields::mdl, game::Str (G->ad_MODEL_GWEAP_SG));
	}
	bi::precache_model (self->mdl);
	self.set (&qfields::weapon, qk::IT_SHOTGUN);
	self.set (&qfields::ad_classtype, qk::ad_CT_SHOTGUN);
	if (QCPP_SEQ (self->netname, qstr::empty))
	{
		self.set (&qfields::netname, qstr::sawn_off_shotgun);
	}
	if (self->aflag == 0.0f)
	{
		self.set (&qfields::aflag, qk::ad_AMMO_SHELLS_WPN);
	}
	else if (self->aflag < 0.0f)
	{
		self.set (&qfields::aflag, 0.0f);
	}
	qc::ad_weapon_start ();
}

// ad/ad_items.qc:1596
void ad_weapon_supershotgun ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_weapon_supershotgun);
	const Ent self = game::self ();
	if (QCPP_SEQ (E (G->world)->model, qstr::maps_end_bsp))
	{
		self.set (&qfields::classname, qstr::weapon_upgrade_ssg);
		qc::ad_weapon_upgrade_ssg ();
		return;
	}
	if (qc::ad_query_configflag (qk::ad_SVR_UPDSSG) != 0.0f)
	{
		qc::ad_weapon_upgrade_ssg ();
		return;
	}
	qc::ad_item_debugcustomdl (self);
	if (QCPP_SEQ (self->mdl, qstr::empty))
	{
		self.set (&qfields::mdl, game::Str (G->ad_MODEL_GWEAP_SSG));
	}
	bi::precache_model (self->mdl);
	// Widowmaker (pre-cache)
	bi::precache_model (Str (G->ad_MODEL_GWEAP_UPSSG));
	self.set (&qfields::weapon, qk::IT_SUPER_SHOTGUN);
	self.set (&qfields::ad_classtype, qk::ad_CT_SUPER_SHOTGUN);
	if (QCPP_SEQ (self->netname, qstr::empty))
	{
		self.set (&qfields::netname, qstr::double_barrelled_shotgun);
	}
	if (self->aflag == 0.0f)
	{
		self.set (&qfields::aflag, qk::ad_AMMO_SHELLS_WPN);
	}
	else if (self->aflag < 0.0f)
	{
		self.set (&qfields::aflag, 0.0f);
	}
	qc::ad_weapon_start ();
}

// ad/ad_items.qc:1646
void ad_weapon_nailgun ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_weapon_nailgun);
	const Ent self = game::self ();
	qc::ad_item_debugcustomdl (self);
	if (QCPP_SEQ (self->mdl, qstr::empty))
	{
		self.set (&qfields::mdl, game::Str (G->ad_MODEL_GWEAP_NG));
	}
	bi::precache_model (self->mdl);
	self.set (&qfields::weapon, qk::IT_NAILGUN);
	self.set (&qfields::ad_classtype, qk::ad_CT_NAILGUN);
	if (QCPP_SEQ (self->netname, qstr::empty))
	{
		self.set (&qfields::netname, qstr::nailgun);
	}
	if (self->aflag == 0.0f)
	{
		self.set (&qfields::aflag, qk::ad_AMMO_NAILS_WPN);
	}
	else if (self->aflag < 0.0f)
	{
		self.set (&qfields::aflag, 0.0f);
	}
	qc::ad_weapon_start ();
}

// ad/ad_items.qc:1683
void ad_weapon_supernailgun ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_weapon_supernailgun);
	const Ent self = game::self ();
	qc::ad_item_debugcustomdl (self);
	if (QCPP_SEQ (self->mdl, qstr::empty))
	{
		self.set (&qfields::mdl, game::Str (G->ad_MODEL_GWEAP_SNG));
	}
	bi::precache_model (self->mdl);
	self.set (&qfields::weapon, qk::IT_SUPER_NAILGUN);
	self.set (&qfields::ad_classtype, qk::ad_CT_SUPER_NAILGUN);
	if (QCPP_SEQ (self->netname, qstr::empty))
	{
		self.set (&qfields::netname, qstr::super_nailgun);
	}
	if (self->aflag == 0.0f)
	{
		self.set (&qfields::aflag, qk::ad_AMMO_NAILS_WPN);
	}
	else if (self->aflag < 0.0f)
	{
		self.set (&qfields::aflag, 0.0f);
	}
	qc::ad_weapon_start ();
}

// ad/ad_items.qc:1720
void ad_weapon_grenadelauncher ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_weapon_grenadelauncher);
	const Ent self = game::self ();
	qc::ad_item_debugcustomdl (self);
	if (QCPP_SEQ (self->mdl, qstr::empty))
	{
		self.set (&qfields::mdl, game::Str (G->ad_MODEL_GWEAP_GL));
	}
	bi::precache_model (self->mdl);
	self.set (&qfields::weapon, qk::IT_GRENADE_LAUNCHER);
	self.set (&qfields::ad_classtype, qk::ad_CT_GRENADE_LAUNCHER);
	if (QCPP_SEQ (self->netname, qstr::empty))
	{
		self.set (&qfields::netname, qstr::grenade_launcher);
	}
	if (self->aflag == 0.0f)
	{
		self.set (&qfields::aflag, qk::ad_AMMO_ROCKETS_WPN);
	}
	else if (self->aflag < 0.0f)
	{
		self.set (&qfields::aflag, 0.0f);
	}
	qc::ad_weapon_start ();
}

// ad/ad_items.qc:1757
void ad_weapon_rocketlauncher ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_weapon_rocketlauncher);
	const Ent self = game::self ();
	qc::ad_item_debugcustomdl (self);
	if (QCPP_SEQ (self->mdl, qstr::empty))
	{
		self.set (&qfields::mdl, game::Str (G->ad_MODEL_GWEAP_RL));
	}
	bi::precache_model (self->mdl);
	self.set (&qfields::weapon, qk::IT_ROCKET_LAUNCHER);
	self.set (&qfields::ad_classtype, qk::ad_CT_ROCKET_LAUNCHER);
	if (QCPP_SEQ (self->netname, qstr::empty))
	{
		self.set (&qfields::netname, qstr::rocket_launcher);
	}
	if (self->aflag == 0.0f)
	{
		self.set (&qfields::aflag, qk::ad_AMMO_ROCKETS_WPN);
	}
	else if (self->aflag < 0.0f)
	{
		self.set (&qfields::aflag, 0.0f);
	}
	qc::ad_weapon_start ();
}

// ad/ad_items.qc:1794
void ad_weapon_lightning ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_weapon_lightning);
	const Ent self = game::self ();
	if (QCPP_SEQ (E (G->world)->model, qstr::maps_end_bsp))
	{
		self.set (&qfields::classname, qstr::weapon_upgrade_lg);
		qc::ad_weapon_upgrade_lg ();
		return;
	}
	if (qc::ad_query_configflag (qk::ad_SVR_UPDLG) != 0.0f)
	{
		qc::ad_weapon_upgrade_lg ();
		return;
	}
	qc::ad_item_debugcustomdl (self);
	if (QCPP_SEQ (self->mdl, qstr::empty))
	{
		self.set (&qfields::mdl, game::Str (G->ad_MODEL_GWEAP_LG));
	}
	bi::precache_model (self->mdl);
	self.set (&qfields::weapon, qk::IT_LIGHTNING);
	self.set (&qfields::ad_classtype, qk::ad_CT_LIGHTNING);
	if (QCPP_SEQ (self->netname, qstr::empty))
	{
		self.set (&qfields::netname, qstr::thunderbolt);
	}
	if (self->aflag < 1.0f)
	{
		self.set (&qfields::aflag, qk::ad_AMMO_CELLS_WPN);
	}
	else if (self->aflag < 0.0f)
	{
		self.set (&qfields::aflag, 0.0f);
	}
	qc::ad_weapon_start ();
}

// ad/ad_items.qc:1824
float ad_ammo_pickupcondition (Ent ad_ammoplayer, Ent ad_ammoitem)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ammo_pickupcondition);
	if (E (ad_ammoitem)->ad_classtype == qk::ad_CT_AMMOSHELLS)
	{
		if (E (ad_ammoplayer)->ammo_shells >= qk::ad_AMMO_MAXSHELLS)
		{
			return 1.0f;
		}
		return 0.0f;
	}
	if (E (ad_ammoitem)->ad_classtype == qk::ad_CT_AMMONAILS)
	{
		if (E (ad_ammoplayer)->ammo_nails >= qk::ad_AMMO_MAXNAILS)
		{
			return 1.0f;
		}
		return 0.0f;
	}
	if (E (ad_ammoitem)->ad_classtype == qk::ad_CT_AMMOROCKETS)
	{
		if (E (ad_ammoplayer)->ammo_rockets >= qk::ad_AMMO_MAXROCKETS)
		{
			return 1.0f;
		}
		return 0.0f;
	}
	if (E (ad_ammoitem)->ad_classtype == qk::ad_CT_AMMOCELLS)
	{
		if (E (ad_ammoplayer)->ammo_cells >= qk::ad_AMMO_MAXCELLS)
		{
			return 1.0f;
		}
		return 0.0f;
	}
	return 0.0f;
}

// ad/ad_items.qc:1847
void ad_ammo_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ammo_touch);
	// QVR: Melee Only, no rounds (vr_run_meleeonly.qc)
	if (qc::VR_Run_RefusesEnt (G->self) != 0.0f)
	{
		return;
	}
	if (qc::ad_ammo_pickupcondition (G->other, G->self) != 0.0f)
	{
		return;
	}
	if (E (G->self)->ad_classtype == qk::ad_CT_AMMOSHELLS)
	{
		G->other.set (&qfields::ammo_shells, E (G->other)->ammo_shells + E (G->self)->aflag);
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_AMMONAILS)
	{
		G->other.set (&qfields::ammo_nails, E (G->other)->ammo_nails + E (G->self)->aflag);
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_AMMOROCKETS)
	{
		G->other.set (&qfields::ammo_rockets, E (G->other)->ammo_rockets + E (G->self)->aflag);
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_AMMOCELLS)
	{
		G->other.set (&qfields::ammo_cells, E (G->other)->ammo_cells + E (G->self)->aflag);
	}
	game::self ().set (&qfields::ad_aused, E (G->self)->ad_aused + E (G->self)->aflag);
	qc::ad_bound_other_ammo (G->other);
	qc::sprint (G->other, qstr::you_got_the);
	qc::sprint (G->other, Str (QI (E (G->self)->netname.bits ())));
	qc::sprint (G->other, qstr::nl_3);
	if (QI (QCPP_SNE (E (G->self)->noise, G->ad_SOUND_EMPTY)))
	{
		qc::sound (G->other, qk::CHAN_ITEM, Str (QI (E (G->self)->noise.bits ())), 1.0f, qk::ATTN_NORM);
	}
	qc::stuffcmd (G->other, qstr::bf_nl);
	qc::ad_ammo_touchrandomizer ();
	float ad_best = qc::ad_W_BestWeapon (G->other);
	if (E (G->other)->weapon == ad_best)
	{
		float t90 = qc::ad_W_BestWeapon (G->other);
		G->other.set (&qfields::weapon, t90);
		qc::ad_W_SetCurrentAmmo (G->other);
	}
	qc::ad_W_SetCurrentAmmo (G->other);
	G->ad_activator = G->other;
	qc::ad_SUB_UseTargets ();
	if (E (G->self)->ad_progspawnlist != 0.0f)
	{
		return;
	}
	qc::ad_item_finished ();
	qc::ad_check_item_respawn ();
}

// ad/ad_items.qc:1908
void ad_item_ammo_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_ammo_setup);
	const Ent self = game::self ();
	self.set (&qfields::frame, 0.0f);
	self.set (&qfields::ad_touch2, game::Fn (fnum::ad_ammo_touch));
	self.set (&qfields::ad_classgroup, qk::ad_CG_AMMOITEM);
	self.set (&qfields::ad_bbmins, qk::ad_VEC_AMMO_MIN);
	self.set (&qfields::ad_bbmaxs, qk::ad_VEC_AMMO_MAX);
	if (self->ad_respawn_time == 0.0f)
	{
		self.set (&qfields::ad_respawn_time, qk::ad_RESPAWN_AMMO);
	}
	self.set (&qfields::noise, game::Str (G->ad_AMMO_PICKUP));
	self.set (&qfields::ad_aused, 0.0f);
	if (self->ad_item_tossvel > 0.0f)
	{
		self.set (&qfields::spawnflags, self->spawnflags - (float)((int)self->spawnflags & (int)qk::ad_A_LID));
	}
	if (!QI (qc::ad_query_configflag (qk::ad_SVR_ITEMOFFSET)))
	{
		self.set (&qfields::oldorigin, self->origin + glm::vec3 (16.0f, 16.0f, 0.0f));
		bi::setorigin (G->self, self->oldorigin);
	}
	self.set (&qfields::skin, qc::ad_item_skintype (G->self));
	if (E (G->world)->ad_no_item_rotate && (self->angles.y == 0.0f))
	{
		QSETF (G->self, fld::angles_y, 500277, 360.0f);
	}
	if (self->angles.y <= 0.0f)
	{
		QSETF (G->self, fld::angles_y, 500285, qbi::rint (qbi::random () * 359.0f));
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_A_LID) != 0.0f)
	{
		self.set (&qfields::ad_attachment, bi::spawn ());
		self->ad_attachment.set (&qfields::owner, G->self);
		bi::setorigin (self->ad_attachment, self->origin);
		self->ad_attachment.set (&qfields::solid, qk::SOLID_NOT);
		self->ad_attachment.set (&qfields::movetype, qk::MOVETYPE_NONE);
	}
	qc::ad_item_coopcheck (self);
	qc::ad_item_start ();
}

// ad/ad_items.qc:1985
void ad_item_shells ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_shells);
	const Ent self = game::self ();
	if (qc::ad_ammo_checkrandomizer (self) == 1.0f)
	{
		return;
	}
	qc::ad_item_debugcustomdl (self);
	if ((float)((int)self->spawnflags & (int)qk::ad_A_LARGE) != 0.0f)
	{
		if (QCPP_SEQ (self->mdl, qstr::empty))
		{
			self.set (&qfields::mdl, qstr::progs_ammo_shells1_mdl);
		}
		if (QCPP_SEQ (self->ad_headmdl, qstr::empty))
		{
			self.set (&qfields::ad_headmdl, qstr::progs_ammo_lidlarge_mdl);
		}
		if (self->aflag < 1.0f)
		{
			self.set (&qfields::aflag, qk::ad_AMMO_SHELLS_LGR);
		}
	}
	else
	{
		if (QCPP_SEQ (self->mdl, qstr::empty))
		{
			self.set (&qfields::mdl, qstr::progs_ammo_shells0_mdl);
		}
		if (QCPP_SEQ (self->ad_headmdl, qstr::empty))
		{
			self.set (&qfields::ad_headmdl, qstr::progs_ammo_lidsmall_mdl);
		}
		if (self->aflag < 1.0f)
		{
			self.set (&qfields::aflag, qk::ad_AMMO_SHELLS_SML);
		}
	}
	bi::precache_model (self->mdl);
	bi::precache_model (self->ad_headmdl);
	self.set (&qfields::ad_classtype, qk::ad_CT_AMMOSHELLS);
	if (QCPP_SEQ (self->netname, qstr::empty))
	{
		self.set (&qfields::netname, qstr::box_of_shells);
	}
	// self.ad_respawn_style = ad_PARTICLE_BURST_YELLOW + ad_PARTICLE_BURST_RING;
	self.set (&qfields::ad_respawn_style, 257.0f);
	self.set (&qfields::ad_respawn_ofs, glm::vec3 (0.0f, 0.0f, 24.0f));
	self.set (&qfields::ad_respawn_effect, 1.0f);
	self.set (&qfields::ad_frame_override, 0.0f);
	if (self->ad_frame_box == -1.0f)
	{
		if (qbi::random () < 0.5f)
		{
			self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_A_LID));
		}
		self.set (&qfields::ad_frame_box, 0.0f);
	}
	if (self->ad_progspawnlist > 0.0f)
	{
		self.set (&qfields::spawnflags, self->spawnflags - (float)((int)self->spawnflags & (int)qk::ad_A_LID));
	}
	qc::ad_item_ammo_setup ();
}

// ad/ad_items.qc:2052
void ad_item_spikes ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_spikes);
	const Ent self = game::self ();
	if (qc::ad_ammo_checkrandomizer (self) == 1.0f)
	{
		return;
	}
	qc::ad_item_debugcustomdl (self);
	if ((float)((int)self->spawnflags & (int)qk::ad_A_LARGE) != 0.0f)
	{
		if (QCPP_SEQ (self->mdl, qstr::empty))
		{
			self.set (&qfields::mdl, qstr::progs_ammo_nails1_mdl);
		}
		if (QCPP_SEQ (self->ad_headmdl, qstr::empty))
		{
			self.set (&qfields::ad_headmdl, qstr::progs_ammo_lidlarge_mdl);
		}
		if (self->aflag < 1.0f)
		{
			self.set (&qfields::aflag, qk::ad_AMMO_NAILS_LGR);
		}
	}
	else
	{
		if (QCPP_SEQ (self->mdl, qstr::empty))
		{
			self.set (&qfields::mdl, qstr::progs_ammo_nails0_mdl);
		}
		if (QCPP_SEQ (self->ad_headmdl, qstr::empty))
		{
			self.set (&qfields::ad_headmdl, qstr::progs_ammo_lidsmall_mdl);
		}
		if (self->aflag < 1.0f)
		{
			self.set (&qfields::aflag, qk::ad_AMMO_NAILS_SML);
		}
	}
	bi::precache_model (self->mdl);
	bi::precache_model (self->ad_headmdl);
	self.set (&qfields::ad_classtype, qk::ad_CT_AMMONAILS);
	if (QCPP_SEQ (self->netname, qstr::empty))
	{
		self.set (&qfields::netname, qstr::box_of_nails);
	}
	// self.ad_respawn_style = ad_PARTICLE_BURST_WHITE + ad_PARTICLE_BURST_RING;
	self.set (&qfields::ad_respawn_style, 320.0f);
	self.set (&qfields::ad_respawn_ofs, glm::vec3 (0.0f, 0.0f, 24.0f));
	self.set (&qfields::ad_respawn_effect, 1.0f);
	self.set (&qfields::ad_frame_override, 0.0f);
	if (self->ad_frame_box == -1.0f)
	{
		if (qbi::random () < 0.5f)
		{
			self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_A_LID));
		}
		self.set (&qfields::ad_frame_box, 0.0f);
	}
	if (self->ad_progspawnlist > 0.0f)
	{
		self.set (&qfields::spawnflags, self->spawnflags - (float)((int)self->spawnflags & (int)qk::ad_A_LID));
	}
	qc::ad_item_ammo_setup ();
}

// ad/ad_items.qc:2118
void ad_item_rockets ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_rockets);
	const Ent self = game::self ();
	if (qc::ad_ammo_checkrandomizer (self) == 1.0f)
	{
		return;
	}
	qc::ad_item_debugcustomdl (self);
	if ((float)((int)self->spawnflags & (int)qk::ad_A_LARGE) != 0.0f)
	{
		if (QCPP_SEQ (self->mdl, qstr::empty))
		{
			self.set (&qfields::mdl, qstr::progs_ammo_rockets1_mdl);
		}
		if (self->aflag < 1.0f)
		{
			self.set (&qfields::aflag, qk::ad_AMMO_ROCKETS_LGR);
		}
	}
	else
	{
		if (QCPP_SEQ (self->mdl, qstr::empty))
		{
			self.set (&qfields::mdl, qstr::progs_ammo_rockets0_mdl);
		}
		if (self->aflag < 1.0f)
		{
			self.set (&qfields::aflag, qk::ad_AMMO_ROCKETS_SML);
		}
	}
	bi::precache_model (self->mdl);
	self.set (&qfields::ad_classtype, qk::ad_CT_AMMOROCKETS);
	if (QCPP_SEQ (self->netname, qstr::empty))
	{
		self.set (&qfields::netname, qstr::box_of_rockets);
	}
	self.set (&qfields::spawnflags, self->spawnflags - (float)((int)self->spawnflags & (int)qk::ad_A_LID));
	// self.ad_respawn_style = ad_PARTICLE_BURST_WHITE + ad_PARTICLE_BURST_RING;
	self.set (&qfields::ad_respawn_style, 320.0f);
	self.set (&qfields::ad_respawn_ofs, glm::vec3 (0.0f, 0.0f, 24.0f));
	self.set (&qfields::ad_respawn_effect, 1.0f);
	self.set (&qfields::ad_frame_override, 1.0f);
	qc::ad_item_ammo_setup ();
}

// ad/ad_items.qc:2170
void ad_item_cells ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_cells);
	const Ent self = game::self ();
	if (qc::ad_ammo_checkrandomizer (self) == 1.0f)
	{
		return;
	}
	qc::ad_item_debugcustomdl (self);
	if ((float)((int)self->spawnflags & (int)qk::ad_A_LARGE) != 0.0f)
	{
		if (QCPP_SEQ (self->mdl, qstr::empty))
		{
			self.set (&qfields::mdl, qstr::progs_ammo_battery1_mdl);
		}
		if (self->aflag < 1.0f)
		{
			self.set (&qfields::aflag, qk::ad_AMMO_CELLS_LGR);
		}
	}
	else
	{
		if (QCPP_SEQ (self->mdl, qstr::empty))
		{
			self.set (&qfields::mdl, qstr::progs_ammo_battery0_mdl);
		}
		if (self->aflag < 1.0f)
		{
			self.set (&qfields::aflag, qk::ad_AMMO_CELLS_SML);
		}
	}
	bi::precache_model (self->mdl);
	self.set (&qfields::ad_classtype, qk::ad_CT_AMMOCELLS);
	if (QCPP_SEQ (self->netname, qstr::empty))
	{
		self.set (&qfields::netname, qstr::battery);
	}
	self.set (&qfields::spawnflags, self->spawnflags - (float)((int)self->spawnflags & (int)qk::ad_A_LID));
	// self.ad_respawn_style = ad_PARTICLE_BURST_GREEN + ad_PARTICLE_BURST_RING;
	self.set (&qfields::ad_respawn_style, 258.0f);
	self.set (&qfields::ad_respawn_ofs, glm::vec3 (0.0f, 0.0f, 24.0f));
	self.set (&qfields::ad_respawn_effect, 1.0f);
	self.set (&qfields::ad_frame_override, 0.0f);
	qc::ad_item_ammo_setup ();
}

// ad/ad_items.qc:2220
void ad_item_plasma ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_plasma);
	const Ent self = game::self ();
	if (qc::ad_ammo_checkrandomizer (self) == 1.0f)
	{
		return;
	}
	qc::ad_item_debugcustomdl (self);
	if ((float)((int)self->spawnflags & (int)qk::ad_A_LARGE) != 0.0f)
	{
		if (QCPP_SEQ (E (G->world)->model, qstr::maps_ad_dm5_bsp))
		{
			self.set (&qfields::mdl, qstr::progs_ammo_cells1_mdl);
		}
		else if (QCPP_SEQ (self->mdl, qstr::empty))
		{
			self.set (&qfields::mdl, qstr::progs_ammo_cells1_mdl);
		}
		if (self->aflag < 1.0f)
		{
			self.set (&qfields::aflag, qk::ad_AMMO_CELLS_LGR);
		}
	}
	else
	{
		if (QCPP_SEQ (E (G->world)->model, qstr::maps_ad_dm5_bsp))
		{
			self.set (&qfields::mdl, qstr::progs_ammo_cells0_mdl);
		}
		else if (QCPP_SEQ (self->mdl, qstr::empty))
		{
			self.set (&qfields::mdl, qstr::progs_ammo_cells0_mdl);
		}
		if (self->aflag < 1.0f)
		{
			self.set (&qfields::aflag, qk::ad_AMMO_CELLS_SML);
		}
	}
	bi::precache_model (self->mdl);
	self.set (&qfields::ad_classtype, qk::ad_CT_AMMOCELLS);
	if (QCPP_SEQ (self->netname, qstr::empty))
	{
		self.set (&qfields::netname, qstr::box_of_cells);
	}
	self.set (&qfields::spawnflags, self->spawnflags - (float)((int)self->spawnflags & (int)qk::ad_A_LID));
	// self.ad_respawn_style = ad_PARTICLE_BURST_BLUE + ad_PARTICLE_BURST_RING;
	self.set (&qfields::ad_respawn_style, 264.0f);
	self.set (&qfields::ad_respawn_ofs, glm::vec3 (0.0f, 0.0f, 24.0f));
	self.set (&qfields::ad_respawn_effect, 1.0f);
	self.set (&qfields::ad_frame_override, 1.0f);
	qc::ad_item_ammo_setup ();
}

// ad/ad_items.qc:2254
void ad_key_touchbindmsg (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_key_touchbindmsg);
	qc::sound (Ent (QI (self->enemy.bits ())), qk::CHAN_VOICE, Str (G->ad_SOUND_TALK), 1.0f, qk::ATTN_NORM);
	qc::ad_centerprint (Ent (QI (self->enemy.bits ())), qstr::press_i_key_to_open_inventory);
}

// ad/ad_items.qc:2261
float ad_key_pickupcondition (Ent ad_keyplayer, Ent ad_keyitem)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_key_pickupcondition);
	if (E (ad_keyitem)->ad_classtype == qk::ad_CT_CUSTOMKEY)
	{
		if ((float)((int)E (ad_keyplayer)->ad_moditems & (int)E (ad_keyitem)->ad_moditems) != 0.0f)
		{
			return 1.0f;
		}
		return 0.0f;
	}
	if ((float)((int)E (ad_keyplayer)->items & (int)E (ad_keyitem)->items) != 0.0f)
	{
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_items.qc:2275
void ad_key_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_key_touch);
	if (qc::ad_key_pickupcondition (G->other, G->self) != 0.0f)
	{
		return;
	}
	qc::sprint (G->other, qstr::you_got_the);
	qc::sprint (G->other, Str (QI (E (G->self)->netname.bits ())));
	qc::sprint (G->other, qstr::nl_3);
	if (QI (QCPP_SNE (E (G->self)->noise, G->ad_SOUND_EMPTY)))
	{
		qc::sound (G->other, qk::CHAN_ITEM, Str (QI (E (G->self)->noise.bits ())), 1.0f, qk::ATTN_NORM);
	}
	qc::stuffcmd (G->other, qstr::bf_nl);
	if (E (G->self)->ad_moditems > 0.0f)
	{
		G->other.set (&qfields::ad_moditems, (float)((int)E (G->other)->ad_moditems | (int)E (G->self)->ad_moditems));
		if ((float)((int)E (G->self)->ad_moditems & (int)qk::ad_IT_CKEY1) != 0.0f)
		{
			G->other.set (&qfields::ad_ckeyname1, E (G->self)->netname);
			QSETF (G->other, fld::ad_ckeyskin1, 500720, E (G->self)->ad_ckeyhudskin);
		}
		else if ((float)((int)E (G->self)->ad_moditems & (int)qk::ad_IT_CKEY2) != 0.0f)
		{
			G->other.set (&qfields::ad_ckeyname2, E (G->self)->netname);
			QSETF (G->other, fld::ad_ckeyskin2, 500731, E (G->self)->ad_ckeyhudskin);
		}
		else if ((float)((int)E (G->self)->ad_moditems & (int)qk::ad_IT_CKEY3) != 0.0f)
		{
			G->other.set (&qfields::ad_ckeyname3, E (G->self)->netname);
			QSETF (G->other, fld::ad_ckeyskin3, 500742, E (G->self)->ad_ckeyhudskin);
		}
		else
		{
			G->other.set (&qfields::ad_ckeyname4, E (G->self)->netname);
			QSETF (G->other, fld::ad_ckeyskin4, 500749, E (G->self)->ad_ckeyhudskin);
		}
	}
	else
	{
		QSETF (G->other, fld::items, 500755, (float)((int)E (G->other)->items | (int)E (G->self)->items));
	}
	if ((G->coop > 0.0f) && (E (G->self)->ad_respawn_time > 0.0f))
	{
		game::self ().set (&qfields::ad_respawn_time, qk::ad_RESPAWN_COOP);
		QSETF (G->self, fld::spawnflags, 500767, (float)((int)E (G->self)->spawnflags | (int)qk::ad_ITEM_RESPAWN));
	}
	G->ad_activator = G->other;
	qc::ad_SUB_UseTargets ();
	if (E (G->self)->ad_progspawnlist != 0.0f)
	{
		return;
	}
	qc::ad_item_finished ();
	qc::ad_check_item_respawn ();
	if (G->coop > 0.0f)
	{
		game::self ().set (&qfields::target, qstr::empty);
	}
	if (E (G->self)->ad_moditems > 0.0f && E (G->other)->ad_ckeyhint == 0.0f)
	{
		// Store for later
		game::self ().set (&qfields::enemy, G->other);
		if (E (G->self)->ad_ckeyhint == 1.0f)
		{
			G->other.set (&qfields::ad_ckeyhint, 1.0f);
			return;
		}
		// Only works once
		G->other.set (&qfields::ad_ckeyhint, 1.0f);
		game::self ().set (&qfields::think, game::Fn (fnum::ad_key_touchbindmsg));
		game::self ().set (&qfields::nextthink, G->time + 3.0f);
	}
}

// ad/ad_items.qc:2346
void ad_key_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_key_setup);
	const Ent self = game::self ();
	if (QCPP_SEQ (self->noise, qstr::empty))
	{
		if (self->worldtype == 1.0f)
		{
			self.set (&qfields::noise, qstr::misc_runekey_wav);
		}
		else if (self->worldtype == 2.0f)
		{
			self.set (&qfields::noise, qstr::misc_basekey_wav);
		}
		else
		{
			self.set (&qfields::noise, qstr::misc_medkey_wav);
		}
	}
	bi::precache_sound (self->noise);
	self.set (&qfields::ad_touch2, game::Fn (fnum::ad_key_touch));
	self.set (&qfields::ad_classgroup, qk::ad_CG_KEY);
	self.set (&qfields::ad_bbmins, qk::ad_VEC_KEYS_MIN);
	self.set (&qfields::ad_bbmaxs, qk::ad_VEC_KEYS_MAX);
	if (self->ad_respawn_time == 0.0f)
	{
		self.set (&qfields::ad_respawn_time, qk::ad_RESPAWN_KEY);
	}
	qc::ad_item_coopcheck (self);
	qc::ad_item_start ();
}

// ad/ad_items.qc:2387
void ad_item_key1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_key1);
	const Ent self = game::self ();
	if (!QI (self->worldtype))
	{
		self.set (&qfields::worldtype, E (G->world)->worldtype);
	}
	qc::ad_item_debugcustomdl (self);
	if (self->worldtype == 1.0f)
	{
		// progs/m_s_key.mdl
		if (QCPP_SEQ (self->mdl, qstr::empty))
		{
			self.set (&qfields::mdl, qstr::progs_key_runic_mdl);
		}
		if (QCPP_SEQ (self->netname, qstr::empty))
		{
			self.set (&qfields::netname, qstr::silver_runekey);
		}
	}
	else if (self->worldtype == 2.0f)
	{
		// progs/b_s_key.mdl
		if (QCPP_SEQ (self->mdl, qstr::empty))
		{
			self.set (&qfields::mdl, qstr::progs_key_base_mdl);
		}
		if (QCPP_SEQ (self->netname, qstr::empty))
		{
			self.set (&qfields::netname, qstr::silver_keycard);
		}
		// progs/w_s_key.mdl
	}
	else
	{
		if (QCPP_SEQ (self->mdl, qstr::empty))
		{
			self.set (&qfields::mdl, qstr::progs_key_medieval_mdl);
		}
		if (QCPP_SEQ (self->netname, qstr::empty))
		{
			self.set (&qfields::netname, qstr::silver_key);
		}
	}
	bi::precache_model (self->mdl);
	self.set (&qfields::skin, 2.0f);
	self.set (&qfields::items, qk::IT_KEY1);
	self.set (&qfields::ad_classtype, qk::ad_CT_SILVERKEY);
	self.set (&qfields::ad_part_active, qk::ad_PARTICLE_STYLE_KEYSILVER);
	// self.ad_respawn_style = ad_PARTICLE_BURST_BLUE + ad_PARTICLE_BURST_CENTER;
	self.set (&qfields::ad_respawn_style, 520.0f);
	self.set (&qfields::ad_respawn_ofs, glm::vec3 (0.0f, 0.0f, 20.0f));
	qc::ad_key_setup ();
}

// ad/ad_items.qc:2438
void ad_item_key2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_key2);
	const Ent self = game::self ();
	if (!QI (self->worldtype))
	{
		self.set (&qfields::worldtype, E (G->world)->worldtype);
	}
	qc::ad_item_debugcustomdl (self);
	if (self->worldtype == 1.0f)
	{
		// progs/m_g_key.mdl
		if (QCPP_SEQ (self->mdl, qstr::empty))
		{
			self.set (&qfields::mdl, qstr::progs_key_runic_mdl);
		}
		if (QCPP_SEQ (self->netname, qstr::empty))
		{
			self.set (&qfields::netname, qstr::gold_runekey);
		}
	}
	else if (self->worldtype == 2.0f)
	{
		// progs/b_g_key.mdl
		if (QCPP_SEQ (self->mdl, qstr::empty))
		{
			self.set (&qfields::mdl, qstr::progs_key_base_mdl);
		}
		if (QCPP_SEQ (self->netname, qstr::empty))
		{
			self.set (&qfields::netname, qstr::gold_keycard);
		}
		// progs/w_g_key.mdl
	}
	else
	{
		if (QCPP_SEQ (self->mdl, qstr::empty))
		{
			self.set (&qfields::mdl, qstr::progs_key_medieval_mdl);
		}
		if (QCPP_SEQ (self->netname, qstr::empty))
		{
			self.set (&qfields::netname, qstr::gold_key);
		}
	}
	bi::precache_model (self->mdl);
	self.set (&qfields::skin, 6.0f);
	self.set (&qfields::items, qk::IT_KEY2);
	self.set (&qfields::ad_classtype, qk::ad_CT_GOLDKEY);
	self.set (&qfields::ad_part_active, qk::ad_PARTICLE_STYLE_KEYGOLD);
	// self.ad_respawn_style = ad_PARTICLE_BURST_YELLOW + ad_PARTICLE_BURST_CENTER;
	self.set (&qfields::ad_respawn_style, 513.0f);
	self.set (&qfields::ad_respawn_ofs, glm::vec3 (0.0f, 0.0f, 20.0f));
	qc::ad_key_setup ();
}

// ad/ad_items.qc:2495
void ad_item_keyx ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_keyx);
	const Ent self = game::self ();
	if (!QI (self->worldtype))
	{
		self.set (&qfields::worldtype, E (G->world)->worldtype);
	}
	if (QCPP_SEQ (self->mdl, qstr::empty))
	{
		bi::dprint (qstr::missing_model_nl);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		bi::remove (G->self);
		return;
	}
	bi::precache_model (self->mdl);
	if (self->ad_exactskin > 0.0f)
	{
		self.set (&qfields::skin, self->ad_exactskin);
	}
	if (self->skin <= 0.0f)
	{
		self.set (&qfields::skin, 0.0f);
	}
	if (self->ad_ckeyhudskin == 0.0f)
	{
		self.set (&qfields::ad_ckeyhudskin, self->skin);
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_ITEM_CKEY1) != 0.0f)
	{
		self.set (&qfields::ad_moditems, qk::ad_IT_CKEY1);
		if (QCPP_SEQ (self->netname, qstr::empty))
		{
			self.set (&qfields::netname, qstr::arcane_key_1);
		}
		self.set (&qfields::ad_ckeyskin1, self->ad_ckeyhudskin);
	}
	else if ((float)((int)self->spawnflags & (int)qk::ad_ITEM_CKEY2) != 0.0f)
	{
		self.set (&qfields::ad_moditems, qk::ad_IT_CKEY2);
		if (QCPP_SEQ (self->netname, qstr::empty))
		{
			self.set (&qfields::netname, qstr::arcane_key_2);
		}
	}
	else if ((float)((int)self->spawnflags & (int)qk::ad_ITEM_CKEY3) != 0.0f)
	{
		self.set (&qfields::ad_moditems, qk::ad_IT_CKEY3);
		if (QCPP_SEQ (self->netname, qstr::empty))
		{
			self.set (&qfields::netname, qstr::arcane_key_3);
		}
	}
	else if ((float)((int)self->spawnflags & (int)qk::ad_ITEM_CKEY4) != 0.0f)
	{
		self.set (&qfields::ad_moditems, qk::ad_IT_CKEY4);
		if (QCPP_SEQ (self->netname, qstr::empty))
		{
			self.set (&qfields::netname, qstr::arcane_key_4);
		}
	}
	else
	{
		bi::dprint (qstr::missing_spawnflag_key_number_nl);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		bi::remove (G->self);
		return;
	}
	self.set (&qfields::ad_classtype, qk::ad_CT_CUSTOMKEY);
	// self.items = ad_IT_KEY1 | ad_IT_KEY2;
	self.set (&qfields::items, 393216.0f);
	if (QCPP_SEQ (self->ad_message2, qstr::keygold))
	{
		self.set (&qfields::ad_part_active, qk::ad_PARTICLE_STYLE_KEYGOLD);
	}
	else if (QCPP_SEQ (self->ad_message2, qstr::keysilver))
	{
		self.set (&qfields::ad_part_active, qk::ad_PARTICLE_STYLE_KEYSILVER);
	}
	else if (QCPP_SEQ (self->ad_message2, qstr::keyred))
	{
		self.set (&qfields::ad_part_active, qk::ad_PARTICLE_STYLE_KEYRED);
	}
	else if (QCPP_SEQ (self->ad_message2, qstr::keygreen))
	{
		self.set (&qfields::ad_part_active, qk::ad_PARTICLE_STYLE_KEYGREEN);
	}
	else if (QCPP_SEQ (self->ad_message2, qstr::keypurple))
	{
		self.set (&qfields::ad_part_active, qk::ad_PARTICLE_STYLE_KEYPURPLE);
	}
	else if (QCPP_SEQ (self->ad_message2, qstr::keywhite))
	{
		self.set (&qfields::ad_part_active, qk::ad_PARTICLE_STYLE_KEYWHITE);
	}
	else
	{
		self.set (&qfields::ad_part_active, 0.0f);
		// self.ad_respawn_style = ad_PARTICLE_BURST_WHITE + ad_PARTICLE_BURST_CENTER;
	}
	self.set (&qfields::ad_respawn_style, 576.0f);
	if (qvnot (self->ad_respawn_ofs))
	{
		self.set (&qfields::ad_respawn_ofs, glm::vec3 (0.0f, 0.0f, 20.0f));
	}
	self.set (&qfields::ad_message2, qstr::empty);
	qc::ad_key_setup ();
}

// ad/ad_items.qc:2589
void ad_item_custom_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_custom_touch);
	qc::sprint (G->other, qstr::you_got_the);
	qc::sprint (G->other, Str (QI (E (G->self)->netname.bits ())));
	qc::sprint (G->other, qstr::nl_3);
	if (QI (QCPP_SNE (E (G->self)->noise, G->ad_SOUND_EMPTY)))
	{
		qc::sound (G->other, qk::CHAN_ITEM, Str (QI (E (G->self)->noise.bits ())), 1.0f, qk::ATTN_NORM);
	}
	qc::stuffcmd (G->other, qstr::bf_nl);
	G->ad_activator = G->other;
	qc::ad_SUB_UseTargets ();
	if (E (G->self)->ad_progspawnlist != 0.0f)
	{
		return;
	}
	if ((E (G->self)->ad_part_style > 0.0f) && !(float)((int)E (G->self)->spawnflags & (int)qk::ad_ITEM_NOEFFECTS))
	{
		qc::ad_misc_particle_burst_use (game::self ());
	}
	if (E (G->self)->ad_bodyfadeaway == 1.0f)
	{
		game::self ().set (&qfields::touch, game::Fn (fnum::ad_SUB_Null));
		game::self ().set (&qfields::use, game::Fn (fnum::ad_SUB_Null));
		game::self ().set (&qfields::think, game::Fn (fnum::ad_model_fade));
		game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
		game::self ().set (&qfields::ltime, E (G->self)->nextthink);
		game::self ().set (&qfields::delay, 0.0f);
		game::self ().set (&qfields::wait, 0.0f);
		return;
	}
	qc::ad_item_finished ();
	qc::ad_check_item_respawn ();
}

// ad/ad_items.qc:2628
void ad_item_custom ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_custom);
	const Ent self = game::self ();
	if (QCPP_SEQ (self->mdl, qstr::empty))
	{
		self.set (&qfields::mdl, game::Str (G->ad_MODEL_BROKEN));
	}
	if (QCPP_SEQ (self->noise, qstr::empty))
	{
		self.set (&qfields::noise, game::Str (G->ad_AMMO_PICKUP));
	}
	bi::precache_model (self->mdl);
	bi::precache_sound (self->noise);
	self.set (&qfields::ad_classtype, qk::ad_CT_CUSTOMITEM);
	self.set (&qfields::ad_classgroup, qk::ad_CG_KEY);
	if (QCPP_SEQ (self->netname, qstr::empty))
	{
		self.set (&qfields::netname, qstr::custom_item);
	}
	if (self->ad_respawn_time == 0.0f)
	{
		self.set (&qfields::ad_respawn_time, qk::ad_RESPAWN_KEY);
	}
	if (self->ad_part_active == 1.0f)
	{
		qc::ad_misc_particle_burst_setup (self);
	}
	// Must clear this afterward
	self.set (&qfields::ad_part_active, 0.0f);
	if (self->angles.y <= 0.0f)
	{
		QSETF (G->self, fld::angles_y, 501205, qbi::rint (qbi::random () * 359.0f));
	}
	if (self->ad_exactskin > 0.0f)
	{
		self.set (&qfields::skin, self->ad_exactskin);
	}
	else if (self->ad_randomskin > 1.0f)
	{
		self.set (&qfields::skin, qbi::rint (qbi::random () * (self->ad_randomskin + -1.0f)));
	}
	// Double check no negatives
	if (self->skin < 0.0f)
	{
		self.set (&qfields::skin, 0.0f);
	}
	self.set (&qfields::ad_touch2, game::Fn (fnum::ad_item_custom_touch));
	if (qc::ad_CheckZeroVector (self->pos1) != 0.0f)
	{
		self.set (&qfields::ad_bbmins, qk::ad_VEC_KEYS_MIN);
	}
	else
	{
		self.set (&qfields::ad_bbmins, self->pos1);
	}
	if (qc::ad_CheckZeroVector (self->pos2) != 0.0f)
	{
		self.set (&qfields::ad_bbmaxs, qk::ad_VEC_KEYS_MAX);
	}
	else
	{
		self.set (&qfields::ad_bbmaxs, self->pos2);
	}
	qc::ad_item_start ();
}

// ad/ad_items.qc:2691
float ad_sigil_pickupcondition (Ent ad_sigilitem)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sigil_pickupcondition);
	if (qc::ad_query_configflag (E (ad_sigilitem)->ad_customkey) != 0.0f)
	{
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_items.qc:2698
void ad_sigil_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sigil_touch);
	if (qc::ad_sigil_pickupcondition (G->self) != 0.0f)
	{
		return;
	}
	qc::ad_centerprint3 (G->other, qstr::you_got, Str (QI (E (G->self)->netname.bits ())), qstr::bang);
	if (QI (QCPP_SNE (E (G->self)->noise, G->ad_SOUND_EMPTY)))
	{
		qc::sound (G->other, qk::CHAN_ITEM, Str (QI (E (G->self)->noise.bits ())), 1.0f, qk::ATTN_NORM);
	}
	qc::stuffcmd (G->other, qstr::bf_nl);
	qc::ad_update_configflag (E (G->self)->ad_customkey, 1.0f);
	if (G->ad_ext_dppart != 0.0f)
	{
		bi::particleeffectnum (Str (G->ad_DPP_SIGILPICKUP));
		bi::pointparticles (F (OFS_RETURN), E (G->self)->origin, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f);
	}
	G->ad_activator = G->other;
	qc::ad_SUB_UseTargets ();
	if (E (G->self)->ad_progspawnlist != 0.0f)
	{
		return;
	}
	qc::ad_item_finished ();
	qc::ad_check_item_respawn ();
}

// ad/ad_items.qc:2730
void ad_item_sigil ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_sigil);
	const Ent self = game::self ();
	if (!QI (self->spawnflags))
	{
		bi::dprint (qstr::no_rune_type_selected_nl);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		return;
	}
	qc::ad_item_debugcustomdl (self);
	if ((float)((int)self->spawnflags & (int)qk::ad_SVR_RUNE_KEY1) != 0.0f)
	{
		if (QCPP_SEQ (self->mdl, qstr::empty))
		{
			self.set (&qfields::mdl, qstr::progs_key_rune1_mdl);
		}
		self.set (&qfields::ad_customkey, qk::ad_SVR_RUNE_KEY1);
	}
	else if ((float)((int)self->spawnflags & (int)qk::ad_SVR_RUNE_KEY2) != 0.0f)
	{
		if (QCPP_SEQ (self->mdl, qstr::empty))
		{
			self.set (&qfields::mdl, qstr::progs_key_rune2_mdl);
		}
		self.set (&qfields::ad_customkey, qk::ad_SVR_RUNE_KEY2);
	}
	else if ((float)((int)self->spawnflags & (int)qk::ad_SVR_RUNE_KEY3) != 0.0f)
	{
		if (QCPP_SEQ (self->mdl, qstr::empty))
		{
			self.set (&qfields::mdl, qstr::progs_key_rune3_mdl);
		}
		self.set (&qfields::ad_customkey, qk::ad_SVR_RUNE_KEY3);
	}
	else if ((float)((int)self->spawnflags & (int)qk::ad_SVR_RUNE_KEY4) != 0.0f)
	{
		if (QCPP_SEQ (self->mdl, qstr::empty))
		{
			self.set (&qfields::mdl, qstr::progs_key_rune4_mdl);
		}
		self.set (&qfields::ad_customkey, qk::ad_SVR_RUNE_KEY4);
	}
	bi::precache_model (self->mdl);
	if (QCPP_SEQ (self->noise, qstr::empty))
	{
		self.set (&qfields::noise, qstr::misc_runekey_wav);
	}
	bi::precache_sound (self->noise);
	self.set (&qfields::ad_touch2, game::Fn (fnum::ad_sigil_touch));
	self.set (&qfields::ad_classtype, qk::ad_CT_RUNEKEY);
	self.set (&qfields::ad_classgroup, qk::ad_CG_RUNE);
	if (QCPP_SEQ (self->netname, qstr::empty))
	{
		self.set (&qfields::netname, qstr::the_rune);
	}
	self.set (&qfields::ad_part_active, qk::ad_PARTICLE_STYLE_SIGIL);
	self.set (&qfields::ad_bbmins, qk::ad_VEC_KEYS_MIN);
	self.set (&qfields::ad_bbmaxs, qk::ad_VEC_KEYS_MAX);
	if (self->ad_respawn_time == 0.0f)
	{
		self.set (&qfields::ad_respawn_time, qk::ad_RESPAWN_RUNE);
	}
	// self.ad_respawn_style = ad_PARTICLE_BURST_PURPLE + ad_PARTICLE_BURST_CENTER;
	self.set (&qfields::ad_respawn_style, 528.0f);
	self.set (&qfields::ad_respawn_ofs, glm::vec3 (0.0f, 0.0f, 16.0f));
	qc::ad_item_coopcheck (self);
	qc::ad_item_start ();
}

// ad/ad_items.qc:2799
void ad_tomeofpower_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_tomeofpower_touch);
	const Ent self = game::self ();
	qc::sprint (G->other, qstr::you_got_the);
	qc::sprint (G->other, self->netname);
	qc::sprint (G->other, qstr::nl_3);
	if (QI (QCPP_SNE (self->noise, G->ad_SOUND_EMPTY)))
	{
		qc::sound (G->other, qk::CHAN_ITEM, self->noise, 1.0f, qk::ATTN_NORM);
	}
	qc::stuffcmd (G->other, qstr::bf_nl);
	G->ad_activator = G->other;
	qc::ad_SUB_UseTargets ();
	if (self->ad_progspawnlist != 0.0f)
	{
		return;
	}
	qc::ad_item_finished ();
}

// ad/ad_items.qc:2819
void ad_item_artifact_tomeofpower ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_artifact_tomeofpower);
	const Ent self = game::self ();
	qc::ad_item_debugcustomdl (self);
	if (QCPP_SEQ (self->mdl, qstr::empty))
	{
		self.set (&qfields::mdl, qstr::progs_artifact_tome_mdl);
	}
	bi::precache_model (self->mdl);
	if (QCPP_SEQ (self->noise, qstr::empty))
	{
		self.set (&qfields::noise, qstr::misc_medkey_wav);
	}
	bi::precache_sound (self->noise);
	self.set (&qfields::ad_classtype, qk::ad_CT_ARTTOME);
	self.set (&qfields::ad_classgroup, qk::ad_CG_ARTIFACT);
	self.set (&qfields::ad_moditems, 0.0f);
	if (QCPP_SEQ (self->netname, qstr::empty))
	{
		self.set (&qfields::netname, qstr::tome_of_power);
	}
	self.set (&qfields::ad_touch2, game::Fn (fnum::ad_tomeofpower_touch));
	self.set (&qfields::ad_bbmins, qk::ad_VEC_POWR_MIN);
	self.set (&qfields::ad_bbmaxs, qk::ad_VEC_POWR_MAX);
	self.set (&qfields::ad_part_active, qk::ad_PARTICLE_STYLE_TOMEOFP);
	qc::ad_item_start ();
}

// ad/ad_items.qc:2847
void ad_artifact_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_artifact_touch);
	if (E (G->self)->ad_classtype == qk::ad_CT_ARTINVS)
	{
		G->other.set (&qfields::ad_invisible_time, 1.0f);
		if (E (G->self)->cnt < 0.0f)
		{
			G->other.set (&qfields::ad_invisible_finished, qk::ad_POWERUP_VANIA);
		}
		else
		{
			G->other.set (&qfields::ad_invisible_finished, G->time + E (G->self)->cnt);
		}
		G->other.set (&qfields::ad_invisible_sound, G->time + 1.0f);
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_ARTPENT)
	{
		G->other.set (&qfields::ad_invincible_time, 1.0f);
		if (E (G->self)->cnt < 0.0f)
		{
			G->other.set (&qfields::ad_invincible_finished, qk::ad_POWERUP_VANIA);
		}
		else
		{
			G->other.set (&qfields::ad_invincible_finished, G->time + E (G->self)->cnt);
		}
		qc::ad_ResetDebuffSystem (G->other);
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_ARTSUIT)
	{
		G->other.set (&qfields::ad_rad_time, 1.0f);
		if (E (G->self)->cnt < 0.0f)
		{
			G->other.set (&qfields::ad_radsuit_finished, qk::ad_POWERUP_VANIA);
		}
		else
		{
			G->other.set (&qfields::ad_radsuit_finished, G->time + E (G->self)->cnt);
		}
		qc::ad_ResetDebuffBurning (G->other);
		qc::ad_ResetDebuffPoisoned (G->other);
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_ARTQUAD)
	{
		if ((float)((int)E (G->other)->ad_moditems & (int)qk::ad_IT_ARTPIERCE) != 0.0f)
		{
			return;
		}
		if ((float)((int)E (G->other)->ad_moditems & (int)qk::ad_IT_ARTSHARP) != 0.0f)
		{
			return;
		}
		G->other.set (&qfields::super_time, 1.0f);
		if (E (G->self)->cnt < 0.0f)
		{
			G->other.set (&qfields::super_damage_finished, qk::ad_POWERUP_VANIA);
		}
		else
		{
			G->other.set (&qfields::super_damage_finished, G->time + E (G->self)->cnt);
		}
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_ARTSHARP)
	{
		if ((float)((int)E (G->other)->ad_moditems & (int)qk::ad_IT_ARTPIERCE) != 0.0f)
		{
			return;
		}
		if ((float)((int)E (G->other)->items & (int)qk::IT_QUAD) != 0.0f)
		{
			return;
		}
		G->other.set (&qfields::ad_sharpshoot_time, 1.0f);
		if (E (G->self)->cnt < 0.0f)
		{
			G->other.set (&qfields::ad_sharpshoot_finished, qk::ad_POWERUP_VANIA);
		}
		else
		{
			G->other.set (&qfields::ad_sharpshoot_finished, G->time + E (G->self)->cnt);
		}
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_ARTPIERCE)
	{
		if ((float)((int)E (G->other)->ad_moditems & (int)qk::ad_IT_ARTSHARP) != 0.0f)
		{
			return;
		}
		if ((float)((int)E (G->other)->items & (int)qk::IT_QUAD) != 0.0f)
		{
			return;
		}
		G->other.set (&qfields::ad_nailpiercer_time, 1.0f);
		if (E (G->self)->cnt < 0.0f)
		{
			G->other.set (&qfields::ad_nailpiercer_finished, qk::ad_POWERUP_VANIA);
		}
		else
		{
			G->other.set (&qfields::ad_nailpiercer_finished, G->time + E (G->self)->cnt);
		}
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_ARTAIRTANK)
	{
		G->other.set (&qfields::ad_airtank_time, 1.0f);
		if (E (G->self)->cnt < 0.0f)
		{
			G->other.set (&qfields::ad_airtank_finished, qk::ad_POWERUP_VANIA);
		}
		else
		{
			G->other.set (&qfields::ad_airtank_finished, G->time + E (G->self)->cnt);
		}
		G->other.set (&qfields::ad_airtank_sound, G->time + 2.0f);
		if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_AIRTANK_SILENT) != 0.0f)
		{
			G->other.set (&qfields::ad_airtank_silent, 1.0f);
		}
		else
		{
			G->other.set (&qfields::ad_airtank_silent, 0.0f);
		}
		G->other.set (&qfields::ad_airtank_volume, E (G->self)->volume);
		G->other.set (&qfields::ad_airtank_outwater, E (G->self)->distance);
		qc::ad_ResetDebuffPoisoned (G->other);
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_ARTLAVASHIELD)
	{
		G->other.set (&qfields::ad_lavashield_time, 1.0f);
		G->other.set (&qfields::ad_lavashield_volume, E (G->self)->volume);
		if (E (G->self)->cnt < 0.0f)
		{
			G->other.set (&qfields::ad_lavashield_finished, qk::ad_POWERUP_VANIA);
		}
		else
		{
			G->other.set (&qfields::ad_lavashield_finished, G->time + E (G->self)->cnt);
		}
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_ARTBLASTBELT)
	{
		G->other.set (&qfields::ad_blastbelt_time, 1.0f);
		G->other.set (&qfields::ad_blastbelt_volume, E (G->self)->volume);
		if (E (G->self)->cnt < 0.0f)
		{
			G->other.set (&qfields::ad_blastbelt_finished, qk::ad_POWERUP_VANIA);
		}
		else
		{
			G->other.set (&qfields::ad_blastbelt_finished, G->time + E (G->self)->cnt);
		}
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_ARTJUMPBOOTS)
	{
		G->other.set (&qfields::ad_jumpboots_time, 1.0f);
		if (E (G->self)->cnt < 0.0f)
		{
			G->other.set (&qfields::ad_jumpboots_finished, qk::ad_POWERUP_VANIA);
		}
		else
		{
			G->other.set (&qfields::ad_jumpboots_finished, G->time + E (G->self)->cnt);
		}
		G->other.set (&qfields::ad_jumpboots_airlvl, 0.0f);
		if (E (G->self)->count < 0.0f)
		{
			G->other.set (&qfields::ad_jumpboots_airmax, -1.0f);
		}
		else if (E (G->self)->count > 0.0f)
		{
			G->other.set (&qfields::ad_jumpboots_airmax, E (G->self)->count);
		}
		else
		{
			G->other.set (&qfields::ad_jumpboots_airmax, E (G->other)->ad_jumpboots_airmax + 1.0f);
		}
		if (E (G->other)->ad_jumpboots_airmax > qk::ad_ART_JUMPBOOTS_AIRMAX)
		{
			G->other.set (&qfields::ad_jumpboots_airmax, qk::ad_ART_JUMPBOOTS_AIRMAX);
		}
		if (E (G->self)->height > 0.0f)
		{
			G->other.set (&qfields::ad_jumpboots_height, E (G->self)->height);
		}
		else
		{
			G->other.set (&qfields::ad_jumpboots_height, qk::ad_ART_JUMPHEIGHT);
		}
		if (E (G->self)->distance > 0.0f)
		{
			G->other.set (&qfields::ad_jumpboots_forward, E (G->self)->distance);
		}
		else
		{
			G->other.set (&qfields::ad_jumpboots_forward, 0.0f);
		}
	}
	else
	{
		return;
	}
	qc::sprint (G->other, qstr::you_got_the);
	qc::sprint (G->other, Str (QI (E (G->self)->netname.bits ())));
	qc::sprint (G->other, qstr::nl_3);
	if (QI (QCPP_SNE (E (G->self)->noise, G->ad_SOUND_EMPTY)))
	{
		qc::sound (G->other, qk::CHAN_ITEM, Str (QI (E (G->self)->noise.bits ())), 1.0f, qk::ATTN_NORM);
	}
	qc::stuffcmd (G->other, qstr::bf_nl);
	float t0 = E (G->other)->items;
	t0 = (float)((int)t0 | (int)qc::VR_AD_ArtifactItems (G->self));
	G->other.set (&qfields::items, t0);
	G->other.set (&qfields::ad_moditems, (float)((int)E (G->other)->ad_moditems | (int)E (G->self)->ad_moditems));
	G->ad_activator = G->other;
	qc::ad_SUB_UseTargets ();
	qc::ad_artifact_touchrandomizer (game::self ());
	if (E (G->self)->ad_progspawnlist != 0.0f)
	{
		return;
	}
	qc::ad_item_finished ();
	qc::ad_check_item_respawn ();
}

// ad/ad_items.qc:2999
void ad_artifact_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_artifact_setup);
	const Ent self = game::self ();
	self.set (&qfields::ad_touch2, game::Fn (fnum::ad_artifact_touch));
	self.set (&qfields::ad_classgroup, qk::ad_CG_ARTIFACT);
	self.set (&qfields::ad_bbmins, qk::ad_VEC_POWR_MIN);
	self.set (&qfields::ad_bbmaxs, qk::ad_VEC_POWR_MAX);
	if (self->cnt < 0.0f)
	{
		self.set (&qfields::cnt, qk::ad_POWERUP_VANIA);
	}
	else if (self->cnt == 0.0f)
	{
		self.set (&qfields::cnt, qk::ad_POWERUP_TIMER);
	}
	if (self->ad_exactskin < 1.0f)
	{
		self.set (&qfields::ad_exactskin, 0.0f);
	}
	QSETF (G->self, fld::skin, 501796, self->ad_exactskin);
	if (self->ad_respawn_time == 0.0f)
	{
		if ((self->ad_classtype == qk::ad_CT_ARTPENT) || (self->ad_classtype == qk::ad_CT_ARTINVS))
		{
			self.set (&qfields::ad_respawn_time, qk::ad_RESPAWN_ARTIFACT2);
		}
		else
		{
			self.set (&qfields::ad_respawn_time, qk::ad_RESPAWN_ARTIFACT1);
		}
	}
	qc::ad_item_start ();
}

// ad/ad_items.qc:3050
void ad_item_artifact_envirosuit ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_artifact_envirosuit);
	if (qc::ad_artifact_checkrandomizer () == 1.0f)
	{
		return;
	}
	qc::ad_item_debugcustomdl (game::self ());
	if (QCPP_SEQ (E (G->self)->mdl, qstr::empty))
	{
		game::self ().set (&qfields::mdl, qstr::progs_artifact_envsuit_mdl);
	}
	bi::precache_model (E (G->self)->mdl);
	if (QCPP_SEQ (E (G->self)->noise, qstr::empty))
	{
		game::self ().set (&qfields::noise, game::Str (G->ad_SOUND_ARTSUIT1));
	}
	// not used (activation sound)
	game::self ().set (&qfields::noise2, game::Str (G->ad_SOUND_EMPTY));
	bi::precache_sound (E (G->self)->noise);
	game::self ().set (&qfields::noise1, game::Str (G->ad_SOUND_ARTSUIT2));
	bi::precache_sound (Str (G->ad_SOUND_ARTSUIT2));
	bi::precache_sound (E (G->self)->noise2);
	if (QCPP_SEQ (E (G->self)->netname, qstr::empty))
	{
		game::self ().set (&qfields::netname, qstr::environment_suit);
	}
	game::self ().set (&qfields::items, qk::IT_SUIT);
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_ARTSUIT);
	game::self ().set (&qfields::ad_part_active, qk::ad_PARTICLE_STYLE_SUIT);
	// self.ad_respawn_style = ad_PARTICLE_BURST_GREEN + ad_PARTICLE_BURST_CENTER;
	game::self ().set (&qfields::ad_respawn_style, 514.0f);
	game::self ().set (&qfields::ad_respawn_ofs, glm::vec3 (0.0f, 0.0f, 28.0f));
	qc::ad_artifact_setup ();
}

// ad/ad_items.qc:3098
void ad_item_artifact_invisibility ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_artifact_invisibility);
	if (qc::ad_artifact_checkrandomizer () == 1.0f)
	{
		return;
	}
	qc::ad_item_debugcustomdl (game::self ());
	if (QCPP_SEQ (E (G->self)->mdl, qstr::empty))
	{
		game::self ().set (&qfields::mdl, qstr::progs_artifact_invis_mdl);
	}
	bi::precache_model (E (G->self)->mdl);
	if (QCPP_SEQ (E (G->self)->noise, qstr::empty))
	{
		game::self ().set (&qfields::noise, game::Str (G->ad_SOUND_ARTINV1));
	}
	bi::precache_sound (E (G->self)->noise);
	game::self ().set (&qfields::noise1, game::Str (G->ad_SOUND_ARTINV2));
	bi::precache_sound (Str (G->ad_SOUND_ARTINV2));
	game::self ().set (&qfields::noise2, game::Str (G->ad_SOUND_ARTINV3));
	bi::precache_sound (Str (G->ad_SOUND_ARTINV3));
	if (QCPP_SEQ (E (G->self)->netname, qstr::empty))
	{
		game::self ().set (&qfields::netname, qstr::ring_of_shadows);
	}
	game::self ().set (&qfields::items, qk::IT_INVISIBILITY);
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_ARTINVS);
	game::self ().set (&qfields::ad_part_active, qk::ad_PARTICLE_STYLE_SRING);
	// self.ad_respawn_style = ad_PARTICLE_BURST_YELLOW + ad_PARTICLE_BURST_CENTER;
	game::self ().set (&qfields::ad_respawn_style, 513.0f);
	game::self ().set (&qfields::ad_respawn_ofs, glm::vec3 (0.0f, 0.0f, 6.0f));
	qc::ad_artifact_setup ();
}

// ad/ad_items.qc:3146
void ad_item_artifact_invulnerability ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_artifact_invulnerability);
	const Ent self = game::self ();
	qc::ad_item_debugcustomdl (self);
	if (QCPP_SEQ (self->mdl, qstr::empty))
	{
		self.set (&qfields::mdl, qstr::progs_artifact_pent_mdl);
	}
	bi::precache_model (self->mdl);
	if (QCPP_SEQ (self->noise, qstr::empty))
	{
		self.set (&qfields::noise, game::Str (G->ad_SOUND_ARTPENT1));
	}
	bi::precache_sound (self->noise);
	self.set (&qfields::noise1, game::Str (G->ad_SOUND_ARTPENT2));
	bi::precache_sound (Str (G->ad_SOUND_ARTPENT2));
	self.set (&qfields::noise2, game::Str (G->ad_SOUND_ARTPENT3));
	bi::precache_sound (Str (G->ad_SOUND_ARTPENT3));
	if (QCPP_SEQ (self->netname, qstr::empty))
	{
		self.set (&qfields::netname, qstr::pentagram_of_protection);
	}
	self.set (&qfields::items, qk::IT_INVULNERABILITY);
	self.set (&qfields::ad_classtype, qk::ad_CT_ARTPENT);
	self.set (&qfields::ad_part_active, qk::ad_PARTICLE_STYLE_PENT);
	// self.ad_respawn_style = ad_PARTICLE_BURST_RED + ad_PARTICLE_BURST_CENTER;
	self.set (&qfields::ad_respawn_style, 516.0f);
	self.set (&qfields::ad_respawn_ofs, glm::vec3 (0.0f, 0.0f, 16.0f));
	qc::ad_artifact_setup ();
}

// ad/ad_items.qc:3190
void ad_item_artifact_super_damage ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_artifact_super_damage);
	const Ent self = game::self ();
	qc::ad_item_debugcustomdl (self);
	if (QCPP_SEQ (self->mdl, qstr::empty))
	{
		self.set (&qfields::mdl, qstr::progs_artifact_quad_mdl);
	}
	bi::precache_model (self->mdl);
	if (QCPP_SEQ (self->noise, qstr::empty))
	{
		self.set (&qfields::noise, game::Str (G->ad_SOUND_ARTQUAD1));
	}
	bi::precache_sound (self->noise);
	self.set (&qfields::noise1, game::Str (G->ad_SOUND_ARTQUAD2));
	bi::precache_sound (Str (G->ad_SOUND_ARTQUAD2));
	self.set (&qfields::noise2, game::Str (G->ad_SOUND_ARTQUAD3));
	bi::precache_sound (Str (G->ad_SOUND_ARTQUAD3));
	if (QCPP_SEQ (self->netname, qstr::empty))
	{
		self.set (&qfields::netname, qstr::quad_damage);
	}
	self.set (&qfields::items, qk::IT_QUAD);
	self.set (&qfields::ad_classtype, qk::ad_CT_ARTQUAD);
	self.set (&qfields::ad_part_active, qk::ad_PARTICLE_STYLE_QUAD);
	// self.ad_respawn_style = ad_PARTICLE_BURST_BLUE + ad_PARTICLE_BURST_CENTER;
	self.set (&qfields::ad_respawn_style, 520.0f);
	self.set (&qfields::ad_respawn_ofs, glm::vec3 (0.0f, 0.0f, 16.0f));
	qc::ad_artifact_setup ();
}

// ad/ad_items.qc:3234
void ad_item_artifact_sharp_shooter ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_artifact_sharp_shooter);
	const Ent self = game::self ();
	qc::ad_item_debugcustomdl (self);
	if (QCPP_SEQ (self->mdl, qstr::empty))
	{
		self.set (&qfields::mdl, qstr::progs_artifact_sharp_mdl);
	}
	bi::precache_model (self->mdl);
	if (QCPP_SEQ (self->noise, qstr::empty))
	{
		self.set (&qfields::noise, game::Str (G->ad_SOUND_ARTSHARP1));
	}
	bi::precache_sound (self->noise);
	self.set (&qfields::noise1, game::Str (G->ad_SOUND_ARTSHARP2));
	bi::precache_sound (Str (G->ad_SOUND_ARTSHARP2));
	self.set (&qfields::noise2, game::Str (G->ad_SOUND_ARTSHARP3));
	bi::precache_sound (Str (G->ad_SOUND_ARTSHARP3));
	if (QCPP_SEQ (self->netname, qstr::empty))
	{
		self.set (&qfields::netname, qstr::sharp_shooter);
	}
	self.set (&qfields::items, qk::IT_QUAD);
	self.set (&qfields::ad_moditems, qk::ad_IT_ARTSHARP);
	self.set (&qfields::ad_classtype, qk::ad_CT_ARTSHARP);
	self.set (&qfields::ad_part_active, qk::ad_PARTICLE_STYLE_SHARP);
	// self.ad_respawn_style = ad_PARTICLE_BURST_PURPLE + ad_PARTICLE_BURST_CENTER;
	self.set (&qfields::ad_respawn_style, 528.0f);
	self.set (&qfields::ad_respawn_ofs, glm::vec3 (0.0f, 0.0f, 16.0f));
	qc::ad_artifact_setup ();
}

// ad/ad_items.qc:3277
void ad_item_artifact_nail_piercer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_artifact_nail_piercer);
	const Ent self = game::self ();
	qc::ad_item_debugcustomdl (self);
	if (QCPP_SEQ (self->mdl, qstr::empty))
	{
		self.set (&qfields::mdl, qstr::progs_artifact_piercer_mdl);
	}
	bi::precache_model (self->mdl);
	if (QCPP_SEQ (self->noise, qstr::empty))
	{
		self.set (&qfields::noise, game::Str (G->ad_SOUND_ARTNAILP1));
	}
	bi::precache_sound (self->noise);
	self.set (&qfields::noise1, game::Str (G->ad_SOUND_ARTNAILP2));
	bi::precache_sound (Str (G->ad_SOUND_ARTNAILP2));
	self.set (&qfields::noise2, game::Str (G->ad_SOUND_ARTNAILP3));
	bi::precache_sound (Str (G->ad_SOUND_ARTNAILP3));
	if (QCPP_SEQ (self->netname, qstr::empty))
	{
		self.set (&qfields::netname, qstr::nail_piercer);
	}
	self.set (&qfields::items, qk::IT_QUAD);
	self.set (&qfields::ad_moditems, qk::ad_IT_ARTPIERCE);
	self.set (&qfields::ad_classtype, qk::ad_CT_ARTPIERCE);
	self.set (&qfields::ad_part_active, qk::ad_PARTICLE_STYLE_PIERCE);
	// self.ad_respawn_style = ad_PARTICLE_BURST_PURPLE + ad_PARTICLE_BURST_CENTER;
	self.set (&qfields::ad_respawn_style, 528.0f);
	self.set (&qfields::ad_respawn_ofs, glm::vec3 (0.0f, 0.0f, 16.0f));
	qc::ad_artifact_setup ();
}

// ad/ad_items.qc:3325
void ad_item_artifact_airtank ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_artifact_airtank);
	const Ent self = game::self ();
	qc::ad_item_debugcustomdl (self);
	if (QCPP_SEQ (self->mdl, qstr::empty))
	{
		self.set (&qfields::mdl, qstr::progs_artifact_airtank_mdl);
	}
	bi::precache_model (self->mdl);
	if (QCPP_SEQ (self->noise, qstr::empty))
	{
		self.set (&qfields::noise, game::Str (G->ad_SOUND_ARTAIRTANK1));
	}
	bi::precache_sound (self->noise);
	self.set (&qfields::noise1, game::Str (G->ad_SOUND_ARTAIRTANK2));
	bi::precache_sound (Str (G->ad_SOUND_ARTAIRTANK2));
	self.set (&qfields::noise2, game::Str (G->ad_SOUND_ARTAIRTANK3));
	bi::precache_sound (Str (G->ad_SOUND_ARTAIRTANK3));
	self.set (&qfields::noise3, game::Str (G->ad_SOUND_ARTAIRTANK3B));
	bi::precache_sound (Str (G->ad_SOUND_ARTAIRTANK3B));
	if (QCPP_SEQ (self->netname, qstr::empty))
	{
		self.set (&qfields::netname, qstr::air_tank);
	}
	self.set (&qfields::items, 0.0f);
	self.set (&qfields::ad_moditems, qk::ad_IT_ARTAIRTANK);
	self.set (&qfields::ad_classtype, qk::ad_CT_ARTAIRTANK);
	self.set (&qfields::ad_part_active, qk::ad_PARTICLE_STYLE_AIRTANK);
	// self.ad_respawn_style = ad_PARTICLE_BURST_BLUE + ad_PARTICLE_BURST_CENTER;
	self.set (&qfields::ad_respawn_style, 520.0f);
	self.set (&qfields::ad_respawn_ofs, glm::vec3 (0.0f, 0.0f, 20.0f));
	if (self->distance < 0.0f)
	{
		self.set (&qfields::distance, 0.0f);
	}
	else
	{
		self.set (&qfields::distance, 1.0f);
	}
	if (self->cnt <= 0.0f)
	{
		self.set (&qfields::cnt, qk::ad_POWERUP_VANIA);
	}
	if (self->volume < 0.0f)
	{
		self.set (&qfields::volume, 0.0f);
	}
	else if (self->volume < 0.100000001f)
	{
		self.set (&qfields::volume, 1.0f);
	}
	qc::ad_artifact_setup ();
}

// ad/ad_items.qc:3358
void ad_item_artifact_wetsuit ()
{
	const FnFrame frame (fnum::ad_item_artifact_wetsuit);
	const Ent self = game::self ();
	self.set (&qfields::skin, 0.0f);
	self.set (&qfields::ad_exactskin, 0.0f);
	qc::ad_item_artifact_airtank ();
}

// ad/ad_items.qc:3390
void ad_item_artifact_lavashield ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_artifact_lavashield);
	const Ent self = game::self ();
	qc::ad_item_debugcustomdl (self);
	if (QCPP_SEQ (self->mdl, qstr::empty))
	{
		self.set (&qfields::mdl, qstr::progs_artifact_lavashield_mdl);
	}
	bi::precache_model (self->mdl);
	if (QCPP_SEQ (self->noise, qstr::empty))
	{
		self.set (&qfields::noise, game::Str (G->ad_SOUND_ARTLSHIELD1));
	}
	bi::precache_sound (self->noise);
	self.set (&qfields::noise1, game::Str (G->ad_SOUND_ARTLSHIELD2));
	bi::precache_sound (Str (G->ad_SOUND_ARTLSHIELD2));
	self.set (&qfields::noise2, game::Str (G->ad_SOUND_ARTLSHIELD3));
	bi::precache_sound (Str (G->ad_SOUND_ARTLSHIELD3));
	if (QCPP_SEQ (self->netname, qstr::empty))
	{
		self.set (&qfields::netname, qstr::aegis_of_chthon);
	}
	self.set (&qfields::items, 0.0f);
	self.set (&qfields::ad_moditems, qk::ad_IT_ARTLAVASHIELD);
	self.set (&qfields::ad_classtype, qk::ad_CT_ARTLAVASHIELD);
	self.set (&qfields::ad_part_active, qk::ad_PARTICLE_STYLE_LAVASHIELD);
	// self.ad_respawn_style = ad_PARTICLE_BURST_RED + ad_PARTICLE_BURST_CENTER;
	self.set (&qfields::ad_respawn_style, 516.0f);
	self.set (&qfields::ad_respawn_ofs, glm::vec3 (0.0f, 0.0f, 16.0f));
	if (self->cnt <= 0.0f)
	{
		self.set (&qfields::cnt, qk::ad_POWERUP_VANIA);
	}
	if (self->volume < 0.0f)
	{
		self.set (&qfields::volume, 0.0f);
	}
	else if (self->volume < 0.100000001f)
	{
		self.set (&qfields::volume, 1.0f);
	}
	qc::ad_artifact_setup ();
}

// ad/ad_items.qc:3442
void ad_item_artifact_blastbelt ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_artifact_blastbelt);
	const Ent self = game::self ();
	qc::ad_item_debugcustomdl (self);
	if (QCPP_SEQ (self->mdl, qstr::empty))
	{
		self.set (&qfields::mdl, qstr::progs_artifact_blastbelt_mdl);
	}
	bi::precache_model (self->mdl);
	if (QCPP_SEQ (self->noise, qstr::empty))
	{
		self.set (&qfields::noise, game::Str (G->ad_SOUND_ARTBLASTBELT1));
	}
	bi::precache_sound (self->noise);
	self.set (&qfields::noise1, game::Str (G->ad_SOUND_ARTBLASTBELT2));
	bi::precache_sound (Str (G->ad_SOUND_ARTBLASTBELT2));
	self.set (&qfields::noise2, game::Str (G->ad_SOUND_ARTBLASTBELT3));
	bi::precache_sound (Str (G->ad_SOUND_ARTBLASTBELT3));
	if (QCPP_SEQ (self->netname, qstr::empty))
	{
		self.set (&qfields::netname, qstr::blast_belt);
	}
	self.set (&qfields::items, 0.0f);
	self.set (&qfields::ad_moditems, qk::ad_IT_ARTBLASTBELT);
	self.set (&qfields::ad_classtype, qk::ad_CT_ARTBLASTBELT);
	self.set (&qfields::ad_respawn_ofs, glm::vec3 (0.0f, 0.0f, 8.0f));
	self.set (&qfields::ad_part_active, qk::ad_PARTICLE_STYLE_BLASTBELT);
	// self.ad_respawn_style = ad_PARTICLE_BURST_BLUE + ad_PARTICLE_BURST_CENTER;
	self.set (&qfields::ad_respawn_style, 520.0f);
	if (self->cnt <= 0.0f)
	{
		self.set (&qfields::cnt, qk::ad_POWERUP_VANIA);
	}
	if (self->volume < 0.0f)
	{
		self.set (&qfields::volume, 0.0f);
	}
	else if (self->volume < 0.100000001f)
	{
		self.set (&qfields::volume, 1.0f);
	}
	qc::ad_artifact_setup ();
}

// ad/ad_items.qc:3498
void ad_item_artifact_jumpboots ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_artifact_jumpboots);
	const Ent self = game::self ();
	qc::ad_item_debugcustomdl (self);
	if (QCPP_SEQ (self->mdl, qstr::empty))
	{
		self.set (&qfields::mdl, qstr::progs_artifact_jumpboots_mdl);
	}
	bi::precache_model (self->mdl);
	if (QCPP_SEQ (self->noise, qstr::empty))
	{
		self.set (&qfields::noise, game::Str (G->ad_SOUND_ARTJUMPBOOTS1));
	}
	bi::precache_sound (self->noise);
	self.set (&qfields::noise1, game::Str (G->ad_SOUND_ARTJUMPBOOTS2));
	bi::precache_sound (Str (G->ad_SOUND_ARTJUMPBOOTS2));
	// First jump
	self.set (&qfields::noise2, game::Str (G->ad_SOUND_ARTJUMPBOOTS3A));
	bi::precache_sound (Str (G->ad_SOUND_ARTJUMPBOOTS3A));
	// Second
	self.set (&qfields::noise3, game::Str (G->ad_SOUND_ARTJUMPBOOTS3B));
	bi::precache_sound (Str (G->ad_SOUND_ARTJUMPBOOTS3B));
	// No more
	self.set (&qfields::noise4, game::Str (G->ad_SOUND_ARTJUMPBOOTS3C));
	bi::precache_sound (Str (G->ad_SOUND_ARTJUMPBOOTS3C));
	self.set (&qfields::items, 0.0f);
	self.set (&qfields::ad_moditems, qk::ad_IT_ARTJUMPBOOTS);
	self.set (&qfields::ad_classtype, qk::ad_CT_ARTJUMPBOOTS);
	self.set (&qfields::ad_part_active, qk::ad_PARTICLE_STYLE_JUMPBOOTS);
	// self.ad_respawn_style = ad_PARTICLE_BURST_YELLOW + ad_PARTICLE_BURST_CENTER;
	self.set (&qfields::ad_respawn_style, 513.0f);
	self.set (&qfields::ad_respawn_ofs, glm::vec3 (0.0f, 0.0f, 10.0f));
	if ((self->count < -1.0f) || (self->count > qk::ad_ART_JUMPBOOTS_AIRMAX))
	{
		self.set (&qfields::count, 1.0f);
	}
	switch (qcpp_case (self->count))
	{
		case 2:
			self.set (&qfields::netname, qstr::jump_boots_2);
			break;
		case 3:
			self.set (&qfields::netname, qstr::jump_boots_3);
			break;
		case 4:
			self.set (&qfields::netname, qstr::jump_boots_4);
			break;
		default:
			self.set (&qfields::netname, qstr::jump_boots);
			break;
	}
	if (self->cnt <= 0.0f)
	{
		self.set (&qfields::cnt, qk::ad_POWERUP_VANIA);
	}
	if (self->volume < 0.0f)
	{
		self.set (&qfields::volume, 0.0f);
	}
	else if (self->volume < 0.100000001f)
	{
		self.set (&qfields::volume, 1.0f);
	}
	qc::ad_artifact_setup ();
}

// ad/ad_items.qc:3544
float ad_BackpackText (Ent ad_backent, Str ad_backtext1, Str ad_backtext2, float ad_backcomma)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_BackpackText);
	if (ad_backcomma > 0.0f)
	{
		qc::sprint (ad_backent, qstr::comma_space);
	}
	if (QI (QCPP_SNE (ad_backtext1, qstr::empty)))
	{
		qc::sprint (ad_backent, ad_backtext1);
	}
	if (QI (QCPP_SNE (ad_backtext2, qstr::empty)))
	{
		qc::sprint (ad_backent, ad_backtext2);
	}
	return 1.0f;
}

// ad/ad_items.qc:3553
void ad_BackpackTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_BackpackTouch);
	float ad_pickupweapon;
	int ad_s;
	// QVR: Melee Only, its rounds left in it (vr_run_meleeonly.qc)
	if (qc::VR_Run_RefusesEnt (G->self) != 0.0f)
	{
		return;
	}
	float ad_acount = 0.0f;
	qc::sprint (G->other, qstr::you_get);
	if (G->coop > 0.0f)
	{
		if ((float)((int)E (G->self)->ad_moditems & (int)qk::ad_IT_UPGRADE_AXE) &&
		    !(float)((int)E (G->other)->ad_moditems & (int)qk::ad_IT_UPGRADE_AXE))
		{
			ad_pickupweapon = qk::ad_IT_UPGRADE_AXE;
			G->other.set (&qfields::items, (float)((int)E (G->other)->items | (int)ad_pickupweapon));
			ad_acount = qc::ad_BackpackText (G->other, qstr::shadowaxe, qstr::empty, ad_acount);
			G->other.set (&qfields::ad_moditems, (float)((int)E (G->other)->ad_moditems | (int)ad_pickupweapon));
			qc::ad_update_configflag (qk::ad_SVR_UPDAXE, 1.0f);
		}
		if ((float)((int)E (G->self)->items & (int)qk::IT_SHOTGUN) &&
		    !(float)((int)E (G->other)->items & (int)qk::IT_SHOTGUN))
		{
			ad_pickupweapon = qk::IT_SHOTGUN;
			G->other.set (&qfields::items, (float)((int)E (G->other)->items | (int)ad_pickupweapon));
			ad_acount = qc::ad_BackpackText (G->other, qstr::sg, qstr::empty, ad_acount);
		}
		if ((float)((int)E (G->self)->ad_moditems & (int)qk::ad_IT_UPGRADE_SSG) &&
		    !(float)((int)E (G->other)->ad_moditems & (int)qk::ad_IT_UPGRADE_SSG))
		{
			ad_pickupweapon = qk::ad_IT_UPGRADE_SSG;
			G->other.set (&qfields::items, (float)((int)E (G->other)->items | (int)ad_pickupweapon));
			ad_acount = qc::ad_BackpackText (G->other, qstr::widowmaker, qstr::empty, ad_acount);
			G->other.set (&qfields::ad_moditems, (float)((int)E (G->other)->ad_moditems | (int)ad_pickupweapon));
			qc::ad_update_configflag (qk::ad_SVR_UPDSSG, 1.0f);
		}
		else
		{
			if ((float)((int)E (G->self)->items & (int)qk::IT_SUPER_SHOTGUN) &&
			    !(float)((int)E (G->other)->items & (int)qk::IT_SUPER_SHOTGUN))
			{
				ad_pickupweapon = qk::IT_SUPER_SHOTGUN;
				G->other.set (&qfields::items, (float)((int)E (G->other)->items | (int)ad_pickupweapon));
				ad_acount = qc::ad_BackpackText (G->other, qstr::ssg, qstr::empty, ad_acount);
			}
		}
		if ((float)((int)E (G->self)->items & (int)qk::IT_NAILGUN) &&
		    !(float)((int)E (G->other)->items & (int)qk::IT_NAILGUN))
		{
			ad_pickupweapon = qk::IT_NAILGUN;
			G->other.set (&qfields::items, (float)((int)E (G->other)->items | (int)ad_pickupweapon));
			ad_acount = qc::ad_BackpackText (G->other, qstr::ng, qstr::empty, ad_acount);
		}
		if ((float)((int)E (G->self)->items & (int)qk::IT_SUPER_NAILGUN) &&
		    !(float)((int)E (G->other)->items & (int)qk::IT_SUPER_NAILGUN))
		{
			ad_pickupweapon = qk::IT_SUPER_NAILGUN;
			G->other.set (&qfields::items, (float)((int)E (G->other)->items | (int)ad_pickupweapon));
			ad_acount = qc::ad_BackpackText (G->other, qstr::sng, qstr::empty, ad_acount);
		}
		if ((float)((int)E (G->self)->items & (int)qk::IT_GRENADE_LAUNCHER) &&
		    !(float)((int)E (G->other)->items & (int)qk::IT_GRENADE_LAUNCHER))
		{
			ad_pickupweapon = qk::IT_GRENADE_LAUNCHER;
			G->other.set (&qfields::items, (float)((int)E (G->other)->items | (int)ad_pickupweapon));
			ad_acount = qc::ad_BackpackText (G->other, qstr::gl, qstr::empty, ad_acount);
		}
		if ((float)((int)E (G->self)->items & (int)qk::IT_ROCKET_LAUNCHER) &&
		    !(float)((int)E (G->other)->items & (int)qk::IT_ROCKET_LAUNCHER))
		{
			ad_pickupweapon = qk::IT_ROCKET_LAUNCHER;
			G->other.set (&qfields::items, (float)((int)E (G->other)->items | (int)ad_pickupweapon));
			ad_acount = qc::ad_BackpackText (G->other, qstr::rl, qstr::empty, ad_acount);
		}
		if ((float)((int)E (G->self)->ad_moditems & (int)qk::ad_IT_UPGRADE_LG) &&
		    !(float)((int)E (G->other)->ad_moditems & (int)qk::ad_IT_UPGRADE_LG))
		{
			ad_pickupweapon = qk::ad_IT_UPGRADE_LG;
			G->other.set (&qfields::items, (float)((int)E (G->other)->items | (int)ad_pickupweapon));
			ad_acount = qc::ad_BackpackText (G->other, qstr::plasmagun, qstr::empty, ad_acount);
			G->other.set (&qfields::ad_moditems, (float)((int)E (G->other)->ad_moditems | (int)ad_pickupweapon));
			qc::ad_update_configflag (qk::ad_SVR_UPDLG, 1.0f);
		}
		else
		{
			if ((float)((int)E (G->self)->items & (int)qk::IT_LIGHTNING) &&
			    !(float)((int)E (G->other)->items & (int)qk::IT_LIGHTNING))
			{
				ad_pickupweapon = qk::IT_LIGHTNING;
				G->other.set (&qfields::items, (float)((int)E (G->other)->items | (int)ad_pickupweapon));
				ad_acount = qc::ad_BackpackText (G->other, qstr::lg, qstr::empty, ad_acount);
			}
		}
	}
	else
	{
		float t0 = (float)((int)E (G->self)->items & (int)qk::IT_LIGHTNING);
		float t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = (float)((int)E (G->self)->ad_moditems & (int)qk::ad_IT_UPGRADE_LG);
		}
		if (t0 && t1)
		{
			game::self ().set (&qfields::netname, qstr::plasma_gun);
		}
		else if ((float)((int)E (G->self)->items & (int)qk::IT_LIGHTNING) != 0.0f)
		{
			game::self ().set (&qfields::netname, qstr::thunderbolt);
		}
		else if ((float)((int)E (G->self)->items & (int)qk::IT_ROCKET_LAUNCHER) != 0.0f)
		{
			game::self ().set (&qfields::netname, qstr::rocket_launcher);
		}
		else if ((float)((int)E (G->self)->items & (int)qk::IT_GRENADE_LAUNCHER) != 0.0f)
		{
			game::self ().set (&qfields::netname, qstr::grenade_launcher);
		}
		else if ((float)((int)E (G->self)->items & (int)qk::IT_SUPER_NAILGUN) != 0.0f)
		{
			game::self ().set (&qfields::netname, qstr::super_nailgun);
		}
		else if ((float)((int)E (G->self)->items & (int)qk::IT_NAILGUN) != 0.0f)
		{
			game::self ().set (&qfields::netname, qstr::nailgun);
		}
		else
		{
			t0 = (float)((int)E (G->self)->items & (int)qk::IT_SUPER_SHOTGUN);
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = (float)((int)E (G->self)->ad_moditems & (int)qk::ad_IT_UPGRADE_SSG);
			}
			if (t0 && t1)
			{
				game::self ().set (&qfields::netname, qstr::widow_maker_shotgun);
			}
			else if ((float)((int)E (G->self)->items & (int)qk::IT_SUPER_SHOTGUN) != 0.0f)
			{
				game::self ().set (&qfields::netname, qstr::double_barrelled_shotgun);
			}
			else if ((float)((int)E (G->self)->items & (int)qk::IT_SHOTGUN) != 0.0f)
			{
				game::self ().set (&qfields::netname, qstr::shotgun);
			}
			else
			{
				t0 = (float)((int)E (G->self)->items & (int)qk::IT_AXE);
				t1 = t0 != 0.0f;
				if (QI (t1))
				{
					t1 = (float)((int)E (G->self)->ad_moditems & (int)qk::ad_IT_UPGRADE_AXE);
				}
				if (t0 && t1)
				{
					game::self ().set (&qfields::netname, qstr::shadow_axe);
				}
				else if ((float)((int)E (G->self)->items & (int)qk::IT_AXE) != 0.0f)
				{
					game::self ().set (&qfields::netname, qstr::axe);
				}
				else
				{
					game::self ().set (&qfields::netname, qstr::empty);
				}
			}
		}
		if (((float)((int)E (G->other)->items & (int)E (G->self)->items) == 0.0f) &&
		    QCPP_SNE (E (G->self)->netname, qstr::empty))
		{
			G->other.set (&qfields::items, (float)((int)E (G->other)->items | (int)E (G->self)->items));
			G->other.set (&qfields::ad_moditems, (float)((int)E (G->other)->ad_moditems | (int)E (G->self)->ad_moditems));
			ad_acount = qc::ad_BackpackText (G->other, qstr::the, Str (QI (E (G->self)->netname.bits ())), ad_acount);
		}
	}
	if (E (G->self)->count > 0.0f)
	{
		if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_BACKPACK_SHELLS) != 0.0f)
		{
			game::self ().set (&qfields::ammo_shells, qbi::rint (1.0f + (qbi::random () * E (G->self)->count)));
		}
		if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_BACKPACK_NAILS) != 0.0f)
		{
			game::self ().set (&qfields::ammo_nails, qbi::rint (1.0f + (qbi::random () * E (G->self)->count)));
		}
		if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_BACKPACK_ROCKETS) != 0.0f)
		{
			game::self ().set (&qfields::ammo_rockets, qbi::rint (1.0f + (qbi::random () * E (G->self)->count)));
		}
		if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_BACKPACK_CELLS) != 0.0f)
		{
			game::self ().set (&qfields::ammo_cells, qbi::rint (1.0f + (qbi::random () * E (G->self)->count)));
		}
		if (E (G->self)->armortype == 1.0f)
		{
			game::self ().set (&qfields::armorvalue, qbi::rint (1.0f + (qbi::random () * E (G->self)->count)));
		}
	}
	if (E (G->self)->ammo_shells > 0.0f)
	{
		G->other.set (&qfields::ammo_shells, E (G->other)->ammo_shells + E (G->self)->ammo_shells);
		G->other.set (&qfields::items, (float)((int)E (G->other)->items | (int)qk::IT_SHELLS));
		ad_s = bi::ftos (E (G->self)->ammo_shells).id ();
		ad_acount = qc::ad_BackpackText (G->other, Str (ad_s), qstr::shells, ad_acount);
	}
	if (E (G->self)->ammo_nails > 0.0f)
	{
		G->other.set (&qfields::ammo_nails, E (G->other)->ammo_nails + E (G->self)->ammo_nails);
		G->other.set (&qfields::items, (float)((int)E (G->other)->items | (int)qk::IT_NAILS));
		ad_s = bi::ftos (E (G->self)->ammo_nails).id ();
		ad_acount = qc::ad_BackpackText (G->other, Str (ad_s), qstr::nails, ad_acount);
	}
	if (E (G->self)->ammo_rockets > 0.0f)
	{
		G->other.set (&qfields::ammo_rockets, E (G->other)->ammo_rockets + E (G->self)->ammo_rockets);
		G->other.set (&qfields::items, (float)((int)E (G->other)->items | (int)qk::IT_ROCKETS));
		ad_s = bi::ftos (E (G->self)->ammo_rockets).id ();
		ad_acount = qc::ad_BackpackText (G->other, Str (ad_s), qstr::rockets, ad_acount);
	}
	if (E (G->self)->ammo_cells > 0.0f)
	{
		G->other.set (&qfields::ammo_cells, E (G->other)->ammo_cells + E (G->self)->ammo_cells);
		G->other.set (&qfields::items, (float)((int)E (G->other)->items | (int)qk::IT_CELLS));
		ad_s = bi::ftos (E (G->self)->ammo_cells).id ();
		ad_acount = qc::ad_BackpackText (G->other, Str (ad_s), qstr::cells, ad_acount);
	}
	if ((E (G->self)->armorvalue > 0.0f) && (G->deathmatch == 0.0f))
	{
		if ((G->coop > 0.0f) && (float)((int)E (G->self)->items & (int)qk::ad_IT_ALLARMOR))
		{
			if ((E (G->other)->armortype * E (G->other)->armorvalue) < (E (G->self)->armortype * E (G->self)->armorvalue))
			{
				G->other.set (&qfields::armortype, E (G->self)->armortype);
				G->other.set (&qfields::armorvalue, E (G->self)->armorvalue);
				G->other.set (&qfields::items,
				              E (G->other)->items - (float)((int)E (G->other)->items & (int)qk::ad_IT_ALLARMOR));
				G->other.set (&qfields::items,
				              E (G->other)->items + (float)((int)E (G->self)->items & (int)qk::ad_IT_ALLARMOR));
				ad_acount = qc::ad_BackpackText (G->other, qstr::armor_upgraded, qstr::empty, ad_acount);
			}
		}
		else
		{
			G->other.set (&qfields::armorvalue, E (G->other)->armorvalue + E (G->self)->armorvalue);
			if (E (G->self)->armortype == qk::ad_ARMOR_YEL_TYPE)
			{
				if ((float)((int)E (G->other)->items & (int)qk::IT_ARMOR1) || (E (G->other)->armortype == 0.0f))
				{
					G->other.set (&qfields::items,
					              E (G->other)->items - (float)((int)E (G->other)->items & (int)qk::IT_ARMOR1));
					G->other.set (&qfields::items, (float)((int)E (G->other)->items | (int)qk::IT_ARMOR2));
					G->other.set (&qfields::armortype, qk::ad_ARMOR_YEL_TYPE);
				}
			}
			else if (E (G->self)->armortype == qk::ad_ARMOR_RED_TYPE)
			{
				G->other.set (&qfields::items, E (G->other)->items - (float)((int)E (G->other)->items & (int)qk::IT_ARMOR1));
				G->other.set (&qfields::items, E (G->other)->items - (float)((int)E (G->other)->items & (int)qk::IT_ARMOR2));
				G->other.set (&qfields::items, (float)((int)E (G->other)->items | (int)qk::IT_ARMOR3));
				G->other.set (&qfields::armortype, qk::ad_ARMOR_RED_TYPE);
			}
			else if (E (G->other)->armortype == 0.0f)
			{
				G->other.set (&qfields::items, (float)((int)E (G->other)->items | (int)qk::IT_ARMOR1));
				G->other.set (&qfields::armortype, qk::ad_ARMOR_GRN_TYPE);
			}
			if (E (G->self)->armorvalue > 0.0f)
			{
				ad_s = bi::ftos (E (G->self)->armorvalue).id ();
				ad_acount = qc::ad_BackpackText (G->other, Str (ad_s), qstr::armor_shards, ad_acount);
			}
		}
	}
	if (G->coop > 0.0f)
	{
		if ((float)((int)E (G->self)->items & (int)qk::IT_KEY1) != 0.0f)
		{
			G->other.set (&qfields::items, (float)((int)E (G->other)->items | (int)qk::IT_KEY1));
			ad_acount = qc::ad_BackpackText (G->other, qstr::silver_key_2, qstr::empty, ad_acount);
		}
		if ((float)((int)E (G->self)->items & (int)qk::IT_KEY2) != 0.0f)
		{
			G->other.set (&qfields::items, (float)((int)E (G->other)->items | (int)qk::IT_KEY2));
			ad_acount = qc::ad_BackpackText (G->other, qstr::gold_key_2, qstr::empty, ad_acount);
		}
		if ((float)((int)E (G->self)->ad_moditems & (int)qk::ad_IT_CKEY1) != 0.0f)
		{
			G->other.set (&qfields::ad_moditems, (float)((int)E (G->other)->ad_moditems | (int)qk::ad_IT_CKEY1));
			G->other.set (&qfields::ad_ckeyname1, E (G->self)->ad_ckeyname1);
			ad_acount = qc::ad_BackpackText (G->other, Str (QI (E (G->self)->ad_ckeyname1.bits ())), qstr::empty, ad_acount);
		}
		if ((float)((int)E (G->self)->ad_moditems & (int)qk::ad_IT_CKEY2) != 0.0f)
		{
			G->other.set (&qfields::ad_moditems, (float)((int)E (G->other)->ad_moditems | (int)qk::ad_IT_CKEY2));
			G->other.set (&qfields::ad_ckeyname2, E (G->self)->ad_ckeyname2);
			ad_acount = qc::ad_BackpackText (G->other, Str (QI (E (G->self)->ad_ckeyname2.bits ())), qstr::empty, ad_acount);
		}
		if ((float)((int)E (G->self)->ad_moditems & (int)qk::ad_IT_CKEY3) != 0.0f)
		{
			G->other.set (&qfields::ad_moditems, (float)((int)E (G->other)->ad_moditems | (int)qk::ad_IT_CKEY3));
			G->other.set (&qfields::ad_ckeyname3, E (G->self)->ad_ckeyname3);
			ad_acount = qc::ad_BackpackText (G->other, Str (QI (E (G->self)->ad_ckeyname3.bits ())), qstr::empty, ad_acount);
		}
		if ((float)((int)E (G->self)->ad_moditems & (int)qk::ad_IT_CKEY4) != 0.0f)
		{
			G->other.set (&qfields::ad_moditems, (float)((int)E (G->other)->ad_moditems | (int)qk::ad_IT_CKEY4));
			G->other.set (&qfields::ad_ckeyname4, E (G->self)->ad_ckeyname4);
			ad_acount = qc::ad_BackpackText (G->other, Str (QI (E (G->self)->ad_ckeyname4.bits ())), qstr::empty, ad_acount);
		}
	}
	if (G->coop > 0.0f)
	{
		if ((float)((int)E (G->self)->items & (int)qk::IT_INVISIBILITY) != 0.0f)
		{
			G->other.set (&qfields::items, (float)((int)E (G->other)->items | (int)qk::IT_INVISIBILITY));
			ad_acount = qc::ad_BackpackText (G->other, qstr::invring, qstr::empty, ad_acount);
			G->other.set (&qfields::ad_invisible_finished, E (G->self)->ad_invisible_finished);
			G->other.set (&qfields::ad_invisible_time, E (G->self)->ad_invisible_time);
			G->other.set (&qfields::ad_invisible_sound, E (G->self)->ad_invisible_sound);
		}
		if ((float)((int)E (G->self)->items & (int)qk::IT_SUIT) != 0.0f)
		{
			G->other.set (&qfields::items, (float)((int)E (G->other)->items | (int)qk::IT_SUIT));
			ad_acount = qc::ad_BackpackText (G->other, qstr::envsuit, qstr::empty, ad_acount);
			G->other.set (&qfields::ad_radsuit_finished, E (G->self)->ad_radsuit_finished);
			G->other.set (&qfields::ad_rad_time, E (G->self)->ad_rad_time);
		}
		if ((float)((int)E (G->self)->items & (int)qk::IT_QUAD) != 0.0f)
		{
			G->other.set (&qfields::items, (float)((int)E (G->other)->items | (int)qk::IT_QUAD));
			ad_acount = qc::ad_BackpackText (G->other, qstr::quaddam, qstr::empty, ad_acount);
			G->other.set (&qfields::super_damage_finished, E (G->self)->super_damage_finished);
			G->other.set (&qfields::super_time, E (G->self)->super_time);
			G->other.set (&qfields::ad_super_sound, E (G->self)->ad_super_sound);
		}
		if ((float)((int)E (G->self)->ad_moditems & (int)qk::ad_IT_ARTSHARP) != 0.0f)
		{
			G->other.set (&qfields::ad_moditems, (float)((int)E (G->other)->ad_moditems | (int)qk::ad_IT_ARTSHARP));
			ad_acount = qc::ad_BackpackText (G->other, qstr::shpshoot, qstr::empty, ad_acount);
			G->other.set (&qfields::ad_sharpshoot_finished, E (G->self)->ad_sharpshoot_finished);
			G->other.set (&qfields::ad_sharpshoot_time, E (G->self)->ad_sharpshoot_time);
			G->other.set (&qfields::ad_sharpshooter_sound, E (G->self)->ad_sharpshooter_sound);
		}
		if ((float)((int)E (G->self)->ad_moditems & (int)qk::ad_IT_ARTPIERCE) != 0.0f)
		{
			G->other.set (&qfields::ad_moditems, (float)((int)E (G->other)->ad_moditems | (int)qk::ad_IT_ARTPIERCE));
			ad_acount = qc::ad_BackpackText (G->other, qstr::piercer, qstr::empty, ad_acount);
			G->other.set (&qfields::ad_nailpiercer_finished, E (G->self)->ad_nailpiercer_finished);
			G->other.set (&qfields::ad_nailpiercer_time, E (G->self)->ad_nailpiercer_time);
			G->other.set (&qfields::ad_nailpiercer_sound, E (G->self)->ad_nailpiercer_sound);
		}
		if ((float)((int)E (G->self)->ad_moditems & (int)qk::ad_IT_ARTAIRTANK) != 0.0f)
		{
			G->other.set (&qfields::ad_moditems, (float)((int)E (G->other)->ad_moditems | (int)qk::ad_IT_ARTAIRTANK));
			ad_acount = qc::ad_BackpackText (G->other, qstr::airtank, qstr::empty, ad_acount);
			G->other.set (&qfields::ad_airtank_finished, E (G->self)->ad_airtank_finished);
			G->other.set (&qfields::ad_airtank_time, E (G->self)->ad_airtank_time);
			G->other.set (&qfields::ad_airtank_sound, E (G->self)->ad_airtank_sound);
		}
		if ((float)((int)E (G->self)->ad_moditems & (int)qk::ad_IT_ARTJUMPBOOTS) != 0.0f)
		{
			G->other.set (&qfields::ad_moditems, (float)((int)E (G->other)->ad_moditems | (int)qk::ad_IT_ARTJUMPBOOTS));
			ad_acount = qc::ad_BackpackText (G->other, qstr::jumpboots, qstr::empty, ad_acount);
			G->other.set (&qfields::ad_jumpboots_finished, E (G->self)->ad_jumpboots_finished);
			G->other.set (&qfields::ad_jumpboots_time, E (G->self)->ad_jumpboots_time);
			G->other.set (&qfields::ad_jumpboots_airlvl, E (G->self)->ad_jumpboots_airlvl);
			G->other.set (&qfields::ad_jumpboots_airmax, E (G->self)->ad_jumpboots_airmax);
		}
	}
	qc::sprint (G->other, qstr::from_a_backpack_nl);
	if (QI (QCPP_SNE (E (G->self)->noise, G->ad_SOUND_EMPTY)))
	{
		qc::sound (G->other, qk::CHAN_ITEM, Str (QI (E (G->self)->noise.bits ())), 1.0f, qk::ATTN_NORM);
	}
	qc::stuffcmd (G->other, qstr::bf_nl);
	qc::ad_bound_other_ammo (G->other);
	if (G->deathmatch != 0.0f)
	{
		float t100 = qc::ad_W_BestWeapon (G->other);
		G->other.set (&qfields::weapon, t100);
	}
	qc::ad_W_SetCurrentAmmo (G->other);
	if (E (G->self)->ad_progspawnlist != 0.0f)
	{
		return;
	}
	if (E (G->self)->ad_classtype == qk::ad_CT_AMMOITEMPACK)
	{
		qc::ad_item_finished ();
		qc::ad_check_item_respawn ();
		return;
	}
	bi::remove (G->self);
}

// ad/ad_items.qc:3860
void ad_DropBackpack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_DropBackpack);
	const Ent self = game::self ();
	if (self->ad_classtype != qk::ad_CT_PLAYER)
	{
		if (!QI (((self->ammo_shells + self->ammo_nails) + self->ammo_rockets) + self->ammo_cells))
		{
			// nothing in it
			return;
		}
	}
	int ad_item = bi::spawn ().ofs ();
	Ent (ad_item).set (&qfields::ad_classtype, qk::ad_CT_AMMODROPPACK);
	Ent (ad_item).set (&qfields::ad_classgroup, qk::ad_CG_AMMOITEM);
	Ent (ad_item).set (&qfields::classname, qstr::item_backpack);
	Ent (ad_item).set (&qfields::origin, self->origin - glm::vec3 (0.0f, 0.0f, 20.0f));
	Ent (ad_item).set (&qfields::noise, game::Str (G->ad_AMMO_PICKUP));
	if ((self->ad_classtype == qk::ad_CT_MONPYRO) || (self->ad_classtype == qk::ad_CT_MONFUMIGATOR))
	{
		Ent (ad_item).set (&qfields::armorvalue, qbi::floor (1.0f + (qbi::random () * self->ammo_shells)));
	}
	else
	{
		Ent (ad_item).set (&qfields::ammo_shells, self->ammo_shells);
		Ent (ad_item).set (&qfields::ammo_nails, self->ammo_nails);
		Ent (ad_item).set (&qfields::ammo_rockets, self->ammo_rockets);
		QSETF (ad_item, fld::ammo_cells, 503323, self->ammo_cells);
	}
	Ent (ad_item).set (&qfields::ad_customkey, 0.0f);
	Ent (ad_item).set (&qfields::ad_moditems, 0.0f);
	Ent (ad_item).set (&qfields::items, 0.0f);
	if (self->ad_classtype == qk::ad_CT_PLAYER)
	{
		if (G->coop > 0.0f)
		{
			Ent (ad_item).set (&qfields::items, self->items);
			Ent (ad_item).set (&qfields::ad_moditems, self->ad_moditems);
			Ent (ad_item).set (&qfields::ad_customkey, self->ad_customkey);
			Ent (ad_item).set (&qfields::armortype, self->armortype);
			Ent (ad_item).set (&qfields::armorvalue, self->armorvalue);
			if ((float)((int)self->ad_moditems & (int)qk::ad_IT_CKEY1) != 0.0f)
			{
				Ent (ad_item).set (&qfields::ad_ckeyname1, self->ad_ckeyname1);
			}
			if ((float)((int)self->ad_moditems & (int)qk::ad_IT_CKEY2) != 0.0f)
			{
				Ent (ad_item).set (&qfields::ad_ckeyname2, self->ad_ckeyname2);
			}
			if ((float)((int)self->ad_moditems & (int)qk::ad_IT_CKEY3) != 0.0f)
			{
				Ent (ad_item).set (&qfields::ad_ckeyname3, self->ad_ckeyname3);
			}
			if ((float)((int)self->ad_moditems & (int)qk::ad_IT_CKEY4) != 0.0f)
			{
				Ent (ad_item).set (&qfields::ad_ckeyname4, self->ad_ckeyname4);
			}
			if (G->ad_coop_artifacts == 1.0f)
			{
				if ((float)((int)self->items & (int)qk::IT_INVISIBILITY) != 0.0f)
				{
					Ent (ad_item).set (&qfields::ad_invisible_finished, self->ad_invisible_finished);
					Ent (ad_item).set (&qfields::ad_invisible_time, self->ad_invisible_time);
					Ent (ad_item).set (&qfields::ad_invisible_sound, self->ad_invisible_sound);
				}
				if ((float)((int)self->items & (int)qk::IT_SUIT) != 0.0f)
				{
					Ent (ad_item).set (&qfields::ad_radsuit_finished, self->ad_radsuit_finished);
					Ent (ad_item).set (&qfields::ad_rad_time, self->ad_rad_time);
				}
				if ((float)((int)self->items & (int)qk::IT_QUAD) != 0.0f)
				{
					Ent (ad_item).set (&qfields::super_damage_finished, self->super_damage_finished);
					Ent (ad_item).set (&qfields::super_time, self->super_time);
					Ent (ad_item).set (&qfields::ad_super_sound, self->ad_super_sound);
				}
				if ((float)((int)self->ad_moditems & (int)qk::ad_IT_ARTSHARP) != 0.0f)
				{
					Ent (ad_item).set (&qfields::ad_sharpshoot_finished, self->ad_sharpshoot_finished);
					Ent (ad_item).set (&qfields::ad_sharpshoot_time, self->ad_sharpshoot_time);
					Ent (ad_item).set (&qfields::ad_sharpshooter_sound, self->ad_sharpshooter_sound);
				}
				if ((float)((int)self->ad_moditems & (int)qk::ad_IT_ARTPIERCE) != 0.0f)
				{
					Ent (ad_item).set (&qfields::ad_nailpiercer_finished, self->ad_nailpiercer_finished);
					Ent (ad_item).set (&qfields::ad_nailpiercer_time, self->ad_nailpiercer_time);
					Ent (ad_item).set (&qfields::ad_nailpiercer_sound, self->ad_nailpiercer_sound);
				}
				if ((float)((int)self->ad_moditems & (int)qk::ad_IT_ARTAIRTANK) != 0.0f)
				{
					Ent (ad_item).set (&qfields::ad_airtank_finished, self->ad_airtank_finished);
					Ent (ad_item).set (&qfields::ad_airtank_time, self->ad_airtank_time);
					Ent (ad_item).set (&qfields::ad_airtank_sound, self->ad_airtank_sound);
				}
				if ((float)((int)self->ad_moditems & (int)qk::ad_IT_ARTJUMPBOOTS) != 0.0f)
				{
					Ent (ad_item).set (&qfields::ad_jumpboots_finished, self->ad_jumpboots_finished);
					Ent (ad_item).set (&qfields::ad_jumpboots_time, self->ad_jumpboots_time);
					Ent (ad_item).set (&qfields::ad_jumpboots_airlvl, self->ad_jumpboots_airlvl);
					Ent (ad_item).set (&qfields::ad_jumpboots_airmax, self->ad_jumpboots_airmax);
				}
			}
		}
		else
		{
			if (self->weapon == qk::IT_AXE && (float)((int)self->ad_moditems & (int)qk::ad_IT_UPGRADE_AXE))
			{
				Ent (ad_item).set (&qfields::ad_moditems, qk::ad_IT_UPGRADE_AXE);
			}
			else
			{
				if (self->weapon == qk::IT_SUPER_SHOTGUN && (float)((int)self->ad_moditems & (int)qk::ad_IT_UPGRADE_SSG))
				{
					Ent (ad_item).set (&qfields::ad_moditems, qk::ad_IT_UPGRADE_SSG);
				}
				else
				{
					if (self->weapon == qk::IT_LIGHTNING && (float)((int)self->ad_moditems & (int)qk::ad_IT_UPGRADE_LG))
					{
						Ent (ad_item).set (&qfields::ad_moditems, qk::ad_IT_UPGRADE_LG);
					}
				}
			}
			Ent (ad_item).set (&qfields::items, self->weapon);
		}
	}
	QSETF (ad_item, fld::velocity_z, 503505, 300.0f);
	QSETF (ad_item, fld::velocity, 503510, -100.0f + (qbi::random () * 200.0f));
	QSETF (ad_item, fld::velocity_y, 503515, -100.0f + (qbi::random () * 200.0f));
	Ent (ad_item).set (&qfields::flags, qk::FL_ITEM);
	Ent (ad_item).set (&qfields::solid, qk::SOLID_TRIGGER);
	Ent (ad_item).set (&qfields::movetype, qk::MOVETYPE_TOSS);
	bi::setmodel (Ent (ad_item), Str (G->ad_MODEL_BACKPACK));
	bi::setsize (Ent (ad_item), glm::vec3 (-16.0f, -16.0f, 0.0f), glm::vec3 (16.0f, 16.0f, 56.0f));
	Ent (ad_item).set (&qfields::touch, game::Fn (fnum::ad_item_touch));
	Ent (ad_item).set (&qfields::ad_touch2, game::Fn (fnum::ad_BackpackTouch));
	if (self->ad_classtype == qk::ad_CT_MONDEFENDER)
	{
		Ent (ad_item).set (&qfields::skin, 1.0f);
	}
	else if (self->ad_classtype == qk::ad_CT_MONARMYGRENADE)
	{
		Ent (ad_item).set (&qfields::skin, 1.0f);
	}
	else if (self->ad_classtype == qk::ad_CT_MONARMYPLASMA)
	{
		Ent (ad_item).set (&qfields::skin, 2.0f);
	}
	else if (self->ad_classtype == qk::ad_CT_MONELIMATOR)
	{
		Ent (ad_item).set (&qfields::skin, 2.0f);
	}
	else if (self->ad_classtype == qk::ad_CT_MONCENTURION)
	{
		Ent (ad_item).set (&qfields::skin, 2.0f);
	}
	else if (self->ad_classtype == qk::ad_CT_MONARMYROCKET)
	{
		Ent (ad_item).set (&qfields::skin, 3.0f);
	}
	else if (self->ad_classtype == qk::ad_CT_MONPYRO)
	{
		Ent (ad_item).set (&qfields::skin, 4.0f);
	}
	else if (self->ad_classtype == qk::ad_CT_MONFUMIGATOR)
	{
		Ent (ad_item).set (&qfields::skin, 5.0f);
	}
	else if (self->ad_classtype == qk::ad_CT_MONENFORCER)
	{
		Ent (ad_item).set (&qfields::skin, 7.0f);
	}
	if (G->coop == 0.0f)
	{
		Ent (ad_item).set (&qfields::ad_item_expired, G->time + 120.0f);
	}
	else
	{
		Ent (ad_item).set (&qfields::ad_item_expired, 0.0f);
	}
	Ent (ad_item).set (&qfields::ad_item_flrcheck, qbi::fabs (E (ad_item)->mins.z) + 16.0f);
	// Check floor
	Ent (ad_item).set (&qfields::think, game::Fn (fnum::ad_item_thinkloop));
	// Let backpack drop first
	Ent (ad_item).set (&qfields::nextthink, G->time + 0.300000012f);
	qc::VR_AD_BackpackSetup (Ent (ad_item));
}

// ad/ad_items.qc:4041
void ad_item_backpack_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_backpack_setup);
	const Ent self = game::self ();
	self.set (&qfields::netname, qstr::empty);
	self.set (&qfields::origin, self->origin + glm::vec3 (0.0f, 0.0f, 12.0f));
	self.set (&qfields::items, 0.0f);
	self.set (&qfields::weapon, 0.0f);
	self.set (&qfields::frame, 0.0f);
	self.set (&qfields::ad_frame_box, 0.0f);
	self.set (&qfields::ad_frame_override, 0.0f);
	if (self->ammo_shells < 0.0f)
	{
		self.set (&qfields::ammo_shells, 0.0f);
	}
	if (self->ammo_nails < 0.0f)
	{
		self.set (&qfields::ammo_nails, 0.0f);
	}
	if (self->ammo_rockets < 0.0f)
	{
		self.set (&qfields::ammo_rockets, 0.0f);
	}
	if (self->ammo_cells < 0.0f)
	{
		self.set (&qfields::ammo_cells, 0.0f);
	}
	if (self->armorvalue < 0.0f)
	{
		self.set (&qfields::armorvalue, 0.0f);
	}
	if ((self->ad_exactskin < 0.0f) || (self->ad_exactskin > 7.0f))
	{
		self.set (&qfields::ad_exactskin, 0.0f);
	}
	QSETF (G->self, fld::skin, 503659, self->ad_exactskin);
	if ((float)((int)self->spawnflags & (int)qk::ad_BACKPACK_SHELLS) != 0.0f)
	{
		self.set (&qfields::ammo_shells, -1.0f);
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_BACKPACK_NAILS) != 0.0f)
	{
		self.set (&qfields::ammo_nails, -1.0f);
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_BACKPACK_ROCKETS) != 0.0f)
	{
		self.set (&qfields::ammo_rockets, -1.0f);
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_BACKPACK_CELLS) != 0.0f)
	{
		self.set (&qfields::ammo_cells, -1.0f);
	}
	if (self->armortype == 1.0f)
	{
		self.set (&qfields::armorvalue, -1.0f);
	}
	if ((self->ammo_shells < 0.0f) || (self->ammo_nails < 0.0f) || (self->ammo_rockets < 0.0f) ||
	    (self->ammo_cells < 0.0f) || (self->armorvalue < 0.0f))
	{
		if (!QI (self->count))
		{
			self.set (&qfields::count, 5.0f);
		}
	}
	else
	{
		self.set (&qfields::count, 0.0f);
	}
	if ((self->ammo_shells == 0.0f) && (self->ammo_nails == 0.0f) && (self->ammo_rockets == 0.0f) &&
	    (self->ammo_cells == 0.0f) && (self->armorvalue == 0.0f))
	{
		bi::dprint (qstr::is_empty_removing_nl);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		bi::remove (G->self);
		return;
	}
	qc::ad_item_start ();
}

// ad/ad_items.qc:4092
void ad_item_backpack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_backpack);
	self.set (&qfields::mdl, game::Str (G->ad_MODEL_BACKPACK));
	bi::precache_model (self->mdl);
	if (QCPP_SEQ (self->noise, qstr::empty))
	{
		self.set (&qfields::noise, qstr::items_backpack_ammo_wav);
	}
	bi::precache_sound (self->noise);
	self.set (&qfields::flags, qk::FL_ITEM);
	if (self->ad_classtype <= 0.0f)
	{
		self.set (&qfields::ad_classtype, qk::ad_CT_AMMOITEMPACK);
	}
	self.set (&qfields::ad_classgroup, qk::ad_CG_AMMOITEM);
	self.set (&qfields::ad_bbmins, glm::vec3 (-16.0f, -16.0f, -12.0f));
	self.set (&qfields::ad_bbmaxs, glm::vec3 (16.0f, 16.0f, 32.0f));
	self.set (&qfields::ad_part_active, qk::ad_PARTICLE_STYLE_BACKPACK);
	if (self->ad_respawn_time == 0.0f)
	{
		self.set (&qfields::ad_respawn_time, qk::ad_RESPAWN_BACKPACK);
	}
	self.set (&qfields::ad_respawn_ofs, glm::vec3 (0.0f, 0.0f, 12.0f));
	self.set (&qfields::ad_touch2, game::Fn (fnum::ad_BackpackTouch));
	switch (qcpp_case (self->ad_exactskin))
	{
		case 1:
			self.set (&qfields::ad_respawn_style, qk::ad_PARTICLE_BURST_GREEN);
			break;
		case 2:
			self.set (&qfields::ad_respawn_style, qk::ad_PARTICLE_BURST_BLUE);
			break;
		case 3:
			self.set (&qfields::ad_respawn_style, qk::ad_PARTICLE_BURST_RED);
			break;
		case 4:
			self.set (&qfields::ad_respawn_style, qk::ad_PARTICLE_BURST_YELLOW);
			break;
		case 5:
			self.set (&qfields::ad_respawn_style, qk::ad_PARTICLE_BURST_GREEN);
			break;
		default:
			self.set (&qfields::ad_respawn_style, qk::ad_PARTICLE_BURST_WHITE);
			break;
	}
	self.set (&qfields::ad_respawn_style, (float)((int)self->ad_respawn_style | (int)qk::ad_PARTICLE_BURST_CENTER));
	self.set (&qfields::think, game::Fn (fnum::ad_item_backpack_setup));
	self.set (&qfields::nextthink, (G->time + 0.100000001f) + qbi::random ());
}

// ad/ad_items.qc:4126
void ad_item_backpack_armour (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_backpack_armour);
	if (QCPP_SEQ (self->noise, qstr::empty))
	{
		self.set (&qfields::noise, qstr::items_backpack_armour_wav);
	}
	bi::precache_sound (self->noise);
	self.set (&qfields::ad_classtype, qk::ad_CT_ARMORITEMPACK);
	if ((float)((int)self->spawnflags & (int)qk::ad_BACKPACK_GRNTYPE) != 0.0f)
	{
		self.set (&qfields::armortype, qk::ad_ARMOR_GRN_TYPE);
		self.set (&qfields::ad_exactskin, 1.0f);
		if (self->armorvalue < 1.0f)
		{
			self.set (&qfields::armorvalue, qk::ad_BACKARMGRN);
		}
	}
	else if ((float)((int)self->spawnflags & (int)qk::ad_BACKPACK_YELTYPE) != 0.0f)
	{
		self.set (&qfields::armortype, qk::ad_ARMOR_YEL_TYPE);
		self.set (&qfields::ad_exactskin, 4.0f);
		if (self->armorvalue < 1.0f)
		{
			self.set (&qfields::armorvalue, qk::ad_BACKARMYEL);
		}
	}
	else if ((float)((int)self->spawnflags & (int)qk::ad_BACKPACK_REDTYPE) != 0.0f)
	{
		self.set (&qfields::armortype, qk::ad_ARMOR_RED_TYPE);
		self.set (&qfields::ad_exactskin, 3.0f);
		if (self->armorvalue < 1.0f)
		{
			self.set (&qfields::armorvalue, qk::ad_BACKARMRED);
		}
	}
	else
	{
		self.set (&qfields::armortype, 0.0f);
		self.set (&qfields::ad_exactskin, 4.0f);
		if (self->armorvalue < 1.0f)
		{
			self.set (&qfields::armorvalue, qk::ad_BACKARMGRN);
		}
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_BACKPACK_SHELLS) != 0.0f)
	{
		self.set (&qfields::spawnflags, self->spawnflags - qk::ad_BACKPACK_SHELLS);
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_BACKPACK_NAILS) != 0.0f)
	{
		self.set (&qfields::spawnflags, self->spawnflags - qk::ad_BACKPACK_NAILS);
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_BACKPACK_ROCKETS) != 0.0f)
	{
		self.set (&qfields::spawnflags, self->spawnflags - qk::ad_BACKPACK_ROCKETS);
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_BACKPACK_CELLS) != 0.0f)
	{
		self.set (&qfields::spawnflags, self->spawnflags - qk::ad_BACKPACK_CELLS);
	}
	qc::ad_item_backpack (self);
}

// ad/ad_items.qc:4163
void ad_DropHealthpack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_DropHealthpack);
	if (G->ad_healthcache <= 0.0f)
	{
		return;
	}
	int ad_item = bi::spawn ().ofs ();
	Ent (ad_item).set (&qfields::ad_classgroup, qk::ad_CG_HEALTH);
	Ent (ad_item).set (&qfields::classname, qstr::item_health);
	Ent (ad_item).set (&qfields::origin, self->origin - glm::vec3 (0.0f, 0.0f, 20.0f));
	Ent (ad_item).set (&qfields::ad_skin_override, 0.0f);
	if (self->healamount == qk::ad_HEAL_NORM)
	{
		Ent (ad_item).set (&qfields::ad_classtype, qk::ad_CT_HEALNORM);
		Ent (ad_item).set (&qfields::healamount, qbi::floor (12.5f + ((qbi::random () * qk::ad_HEAL_NORM) / 2.0f)));
		Ent (ad_item).set (&qfields::noise, game::Str (G->ad_SOUND_HEAL25));
		if (qc::ad_item_skintype (Ent (ad_item)) == qk::ad_SKIN_MEDIEVAL)
		{
			Ent (ad_item).set (&qfields::mdl, qstr::progs_health_25_mdl);
		}
		else
		{
			Ent (ad_item).set (&qfields::mdl, qstr::progs_health_25b_mdl);
		}
	}
	else
	{
		Ent (ad_item).set (&qfields::ad_classtype, qk::ad_CT_HEALROT);
		Ent (ad_item).set (&qfields::healamount, qbi::floor (7.5f + ((qbi::random () * qk::ad_HEAL_ROT) / 2.0f)));
		Ent (ad_item).set (&qfields::noise, game::Str (G->ad_SOUND_HEAL15));
		if (qc::ad_item_skintype (Ent (ad_item)) == qk::ad_SKIN_MEDIEVAL)
		{
			Ent (ad_item).set (&qfields::mdl, qstr::progs_health_15_mdl);
		}
		else
		{
			Ent (ad_item).set (&qfields::mdl, qstr::progs_health_15b_mdl);
		}
	}
	QSETF (ad_item, fld::velocity_z, 503977, 300.0f);
	QSETF (ad_item, fld::velocity, 503982, -100.0f + (qbi::random () * 200.0f));
	QSETF (ad_item, fld::velocity_y, 503987, -100.0f + (qbi::random () * 200.0f));
	Ent (ad_item).set (&qfields::flags, qk::FL_ITEM);
	Ent (ad_item).set (&qfields::solid, qk::SOLID_TRIGGER);
	Ent (ad_item).set (&qfields::movetype, qk::MOVETYPE_TOSS);
	bi::setmodel (Ent (ad_item), E (ad_item)->mdl);
	Ent (ad_item).set (&qfields::ad_bbmins, qk::ad_VEC_HEAL_MIN);
	Ent (ad_item).set (&qfields::ad_bbmaxs, qk::ad_VEC_HEAL_MAX);
	bi::setsize (Ent (ad_item), E (ad_item)->ad_bbmins, E (ad_item)->ad_bbmaxs);
	Ent (ad_item).set (&qfields::touch, game::Fn (fnum::ad_item_touch));
	Ent (ad_item).set (&qfields::ad_touch2, game::Fn (fnum::ad_health_touch));
	Ent (ad_item).set (&qfields::ad_respawn_time, 0.0f);
	QSETF (ad_item, fld::angles_y, 504015, qbi::rint (qbi::random () * 359.0f));
	if (G->coop == 0.0f)
	{
		Ent (ad_item).set (&qfields::ad_item_expired, G->time + 120.0f);
	}
	else
	{
		Ent (ad_item).set (&qfields::ad_item_expired, 0.0f);
	}
	Ent (ad_item).set (&qfields::ad_item_flrcheck, qbi::fabs (E (ad_item)->mins.z) + 16.0f);
	// Check floor
	Ent (ad_item).set (&qfields::think, game::Fn (fnum::ad_item_thinkloop));
	// Let item drop first
	Ent (ad_item).set (&qfields::nextthink, G->time + 0.300000012f);
}

// ad/ad_items.qc:4239
void ad_CacheHealthpacks ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_CacheHealthpacks);
	if (G->ad_healthcache != 0.0f)
	{
		return;
	}
	G->ad_healthcache = 1.0f;
	bi::precache_model (Str (G->ad_MODEL_HEAL15));
	bi::precache_model (Str (G->ad_MODEL_HEAL15B));
	bi::precache_sound (Str (G->ad_SOUND_HEAL15));
	bi::precache_model (Str (G->ad_MODEL_HEAL25));
	bi::precache_model (Str (G->ad_MODEL_HEAL25B));
	bi::precache_sound (Str (G->ad_SOUND_HEAL25));
}

// ad/ad_items.qc:4262
void ad_weapon_hammer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_weapon_hammer);
	qc::ad_weapon_upgrade_axe ();
}

// ad/ad_items.qc:4265
void ad_weapon_plasmagun ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_weapon_plasmagun);
	qc::ad_weapon_upgrade_lg ();
}

// ad/ad_items.qc:4268
void ad_weapon_bomb (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_weapon_bomb);
	bi::remove (self);
}

// ad/ad_items.qc:4271
void ad_item_artifact_trinity ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_artifact_trinity);
	qc::ad_item_artifact_nail_piercer ();
}

// ad/ad_items.qc:4274
void ad_item_artifact_cross ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_artifact_cross);
	qc::ad_item_artifact_blastbelt ();
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
