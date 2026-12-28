// ad_chaosmode.cpp -- the game code of QuakeC's ad/ad_chaosmode.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_chaosmode.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int angles_y = 20;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_rnd_cachesounds = 9843;
constexpr int ad_rnd_playsurprise = 9844;
constexpr int ad_rnd_checkseedrange = 9845;
constexpr int ad_set_randflags = 9846;
constexpr int ad_disable_randflags = 9847;
constexpr int ad_check_randflags = 9848;
constexpr int ad_check_customflags = 9849;
constexpr int ad_clean_randflags = 9850;
constexpr int ad_read_randflags = 9851;
constexpr int ad_displaycenter_randomseed = 9852;
constexpr int ad_warning_chaosmode = 9853;
constexpr int ad_displaydebug_randflags = 9854;
constexpr int ad_displaydebug_weaponupgrades = 9855;
constexpr int ad_generate_randomseed = 9856;
constexpr int ad_setup_randomseed = 9857;
constexpr int ad_fetch_randomnumber = 9858;
constexpr int ad_rnd_generateseeds = 9859;
constexpr int ad_monster_checkrandomizer = 9860;
constexpr int ad_health_checkrandomizer = 9861;
constexpr int ad_ammo_checkrandomizer = 9862;
constexpr int ad_armour_checkrandomizer = 9863;
constexpr int ad_artifact_checkrandomizer = 9864;
constexpr int ad_rnd_dogfamily = 9865;
constexpr int ad_rnd_fishfamily = 9866;
constexpr int ad_rnd_armyfamily = 9867;
constexpr int ad_rnd_zombiefamily = 9868;
constexpr int ad_rnd_knightfamily = 9869;
constexpr int ad_rnd_enforcerfamily = 9870;
constexpr int ad_rnd_wizardfamily = 9871;
constexpr int ad_rnd_tarbabyfamily = 9872;
constexpr int ad_rnd_ogrefamily = 9873;
constexpr int ad_rnd_hknightfamily = 9874;
constexpr int ad_rnd_demonfamily = 9875;
constexpr int ad_rnd_shalrathfamily = 9876;
constexpr int ad_rnd_shamblerfamily = 9877;
constexpr int ad_rnd_bboxspawns = 9878;
constexpr int ad_rnd_familyspawns = 9879;
constexpr int ad_monster_gibrandomizer = 9880;
constexpr int ad_ammo_touchrandomizer = 9881;
constexpr int ad_health_touchrandomizer = 9882;
constexpr int ad_armour_touchrandomizer = 9883;
constexpr int ad_artifact_touchrandomizer = 9884;
constexpr int ad_rnd_upgwpnmax_shadowaxe = 9885;
constexpr int ad_rnd_upgwpnmax_widowmaker = 9886;
constexpr int ad_rnd_upgwpnmax_plasmagun = 9887;
constexpr int ad_rnd_displaydebug = 9888;
constexpr int ad_rnd_fetchrange = 9889;
constexpr int ad_rnd_validaterange = 9890;
constexpr int ad_rnd_prevnumber = 9891;
constexpr int ad_rnd_resethealth = 9892;
constexpr int ad_rnd_resetspawnflags = 9893;
constexpr int ad_rnd_resetzombieflags = 9894;
constexpr int ad_rnd_addpoison = 9895;
constexpr int ad_rnd_CheckNoQuickLoad = 9896;
constexpr int ad_rnd_CheckSaveGameReboot = 9897;
constexpr int ad_simple_bitshift = 9898;
constexpr int ad_magicshift = 9899;
constexpr int ad_srandom = 9900;
constexpr int ad_rnd_ResetRandomSeed = 9901;
constexpr int ad_item_health = 10516;
constexpr int ad_item_armor1 = 10522;
constexpr int ad_item_armor2 = 10523;
constexpr int ad_item_armorInv = 10524;
constexpr int ad_item_artifact_invulnerability = 10568;
constexpr int ad_item_artifact_super_damage = 10569;
constexpr int ad_item_backpack_armour = 10582;
constexpr int ad_monster_demon1 = 11533;
constexpr int ad_monster_dog = 11678;
constexpr int ad_monster_fish = 11703;
constexpr int ad_monster_knight = 12050;
constexpr int ad_monster_ogre = 12222;
constexpr int ad_monster_enforcer = 12379;
constexpr int ad_monster_defender = 12380;
constexpr int ad_monster_eliminator = 12381;
constexpr int ad_monster_shalrath = 12451;
constexpr int ad_monster_shambler = 12561;
constexpr int ad_monster_army = 12708;
constexpr int ad_monster_army_rocket = 12709;
constexpr int ad_monster_army_grenade = 12710;
constexpr int ad_monster_army_plasma = 12711;
constexpr int ad_monster_tarbaby = 12736;
constexpr int ad_monster_wizard = 12803;
constexpr int ad_monster_zombie = 13015;
constexpr int ad_monster_mummy = 13016;
constexpr int ad_monster_boil = 13098;
constexpr int ad_monster_centurion = 13203;
constexpr int ad_monster_dcrossbow = 13489;
constexpr int ad_monster_deflector = 13620;
constexpr int ad_monster_dfury = 13869;
constexpr int ad_monster_dguard = 14120;
constexpr int ad_monster_death_guard = 14223;
constexpr int ad_monster_dknight = 14470;
constexpr int ad_monster_death_lord = 14592;
constexpr int ad_monster_dprince = 14823;
constexpr int ad_monster_drole = 15032;
constexpr int ad_monster_dsergeant = 15280;
constexpr int ad_monster_eel = 15322;
constexpr int ad_monster_gargoyle = 15639;
constexpr int ad_monster_gaunt = 15784;
constexpr int ad_monster_golem = 16065;
constexpr int ad_monster_hogre = 16247;
constexpr int ad_monster_hogreham = 16400;
constexpr int ad_monster_hogremac = 16548;
constexpr int ad_monster_jim = 16618;
constexpr int ad_monster_minotaur = 16826;
constexpr int ad_monster_pyro = 16912;
constexpr int ad_monster_fumigator = 16913;
constexpr int ad_monster_scorpion = 17013;
constexpr int ad_monster_sentinel = 17063;
constexpr int ad_monster_skullwiz = 17204;
constexpr int ad_monster_spider = 17350;
constexpr int ad_monster_voreling = 17682;
constexpr int ad_monster_wraith = 17804;
constexpr int ad_monster_zombiek = 18098;
constexpr int ad_monster_boglord = 18873;
constexpr int ad_monster_justice = 19245;
constexpr int ad_monster_nour = 19371;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm ammo_qty_l_e_location_nl {67000}; // "Ammo        Qty L E Location\n"
constexpr game::StrImm ammo_seed {66968}; // ") Ammo Seed  ("
constexpr game::StrImm armor_seed {66970}; // ") Armor Seed ("
constexpr game::StrImm bf_nl {53897}; // "bf\n"
constexpr game::StrImm box_size {67070}; // "box size ("
constexpr game::StrImm chaos {67080}; // ".......... Chaos ("
constexpr game::StrImm chaos_mode {67076}; // ".......... Chaos Mode ("
constexpr game::StrImm chaos_mode_disabled_nl {67075}; // ".......... Chaos Mode Disabled!\n"
constexpr game::StrImm chaos_system_not_active_nl {66957}; // "Chaos System not active!\n"
constexpr game::StrImm checking_load_exceptions_nl {67074}; // ".......... Checking load exceptions!\n"
constexpr game::StrImm chlvl {66982}; // " +ChLvl"
constexpr game::StrImm current_settings_nl {66962}; // ") current settings --]\n"
constexpr game::StrImm death {66984}; // " +Death"
constexpr game::StrImm dot_dot_dot_dot_dot {66965}; // "....."
constexpr game::StrImm dot_dot_dot_dot_dot_dot {66976}; // "............"
constexpr game::StrImm dot_dot_dot_dot_dot_dot_2 {66977}; // "............."
constexpr game::StrImm dot_dot_dot_dot_dot_dot_3 {66979}; // "....................."
constexpr game::StrImm dot_dot_dot_dot_dot_dot_4 {66986}; // "........"
constexpr game::StrImm dot_dot_dot_space {67061}; // "... "
constexpr game::StrImm enabled {66987}; // "Enabled"
constexpr game::StrImm family_groups {66975}; // "Family Groups"
constexpr game::StrImm force_restart_command_nl {67079}; // ".......... Force Restart command!\n"
constexpr game::StrImm is_active_nl_nl {66960}; // ") is active!\n\n"
constexpr game::StrImm is_be_warned_nl {66959}; // ") is ......., be warned!\n"
constexpr game::StrImm item_armor1 {51088}; // "item_armor1"
constexpr game::StrImm item_armor2 {51089}; // "item_armor2"
constexpr game::StrImm item_armorinv {51090}; // "item_armorInv"
constexpr game::StrImm item_artifact_envirosuit {53999}; // "item_artifact_envirosuit"
constexpr game::StrImm item_artifact_invisibility {53998}; // "item_artifact_invisibility"
constexpr game::StrImm item_artifact_invulnerability {53997}; // "item_artifact_invulnerability"
constexpr game::StrImm item_artifact_super_damage {54001}; // "item_artifact_super_damage"
constexpr game::StrImm item_backpack_armour {67011}; // "item_backpack_armour"
constexpr game::StrImm item_cells {51087}; // "item_cells"
constexpr game::StrImm item_cells_2 {67002}; // "Item_cells   "
constexpr game::StrImm item_health {54263}; // "item_health"
constexpr game::StrImm item_plasma {51086}; // "item_plasma"
constexpr game::StrImm item_plasma_2 {67003}; // "Item_plasma  "
constexpr game::StrImm item_shells {51081}; // "item_shells"
constexpr game::StrImm item_shells_2 {67001}; // "Item_shells  "
constexpr game::StrImm large {67071}; // "LARGE)"
constexpr game::StrImm level_seed_not_changed_nl {67087}; // "............ Level Seed not changed!\n"
constexpr game::StrImm level_seed_not_changed_nl_2 {67088}; // "........... Level Seed not changed!\n"
constexpr game::StrImm level_seed_reset_nl {67085}; // "........... Level Seed reset!\n"
constexpr game::StrImm level_seed_reset_nl_2 {67086}; // "........... Level Seed reset!\n"
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm monster_army_grenade {57085}; // "monster_army_grenade"
constexpr game::StrImm monster_army_plasma {57090}; // "monster_army_plasma"
constexpr game::StrImm monster_army_rocket {57089}; // "monster_army_rocket"
constexpr game::StrImm monster_boglord {57109}; // "monster_boglord"
constexpr game::StrImm monster_boil {57110}; // "monster_boil"
constexpr game::StrImm monster_centurion {57098}; // "monster_centurion"
constexpr game::StrImm monster_dcrossbow {57078}; // "monster_dcrossbow"
constexpr game::StrImm monster_death_guard {57111}; // "monster_death_guard"
constexpr game::StrImm monster_death_lord {57112}; // "monster_death_lord"
constexpr game::StrImm monster_defender {57086}; // "monster_defender"
constexpr game::StrImm monster_deflector {57093}; // "monster_deflector"
constexpr game::StrImm monster_demon1 {53520}; // "monster_demon1"
constexpr game::StrImm monster_dfury {57100}; // "monster_dfury"
constexpr game::StrImm monster_dguard {57079}; // "monster_dguard"
constexpr game::StrImm monster_dknight {53864}; // "monster_dknight"
constexpr game::StrImm monster_dog {53519}; // "monster_dog"
constexpr game::StrImm monster_dprince {57102}; // "monster_dprince"
constexpr game::StrImm monster_drole {57104}; // "monster_drole"
constexpr game::StrImm monster_dsergeant {57101}; // "monster_dsergeant"
constexpr game::StrImm monster_eel {53522}; // "monster_eel"
constexpr game::StrImm monster_eliminator {57091}; // "monster_eliminator"
constexpr game::StrImm monster_enforcer {53646}; // "monster_enforcer"
constexpr game::StrImm monster_fish {53523}; // "monster_fish"
constexpr game::StrImm monster_fumigator {57115}; // "monster_fumigator"
constexpr game::StrImm monster_gargoyle {57096}; // "monster_gargoyle"
constexpr game::StrImm monster_gaunt {57097}; // "monster_gaunt"
constexpr game::StrImm monster_golem {53867}; // "monster_golem"
constexpr game::StrImm monster_health_itm {66988}; // "Monster Health Itm ("
constexpr game::StrImm monster_hell_knight {53638}; // "monster_hell_knight"
constexpr game::StrImm monster_hogre {57094}; // "monster_hogre"
constexpr game::StrImm monster_hogreham {57099}; // "monster_hogreham"
constexpr game::StrImm monster_hogremac {57095}; // "monster_hogremac"
constexpr game::StrImm monster_hp_reset {66985}; // "Monster HP Reset   ("
constexpr game::StrImm monster_jim {57088}; // "monster_jim"
constexpr game::StrImm monster_justice {57119}; // "monster_justice"
constexpr game::StrImm monster_knight {53524}; // "monster_knight"
constexpr game::StrImm monster_minotaur {57103}; // "monster_minotaur"
constexpr game::StrImm monster_mummy {53721}; // "monster_mummy"
constexpr game::StrImm monster_nour {57121}; // "monster_nour"
constexpr game::StrImm monster_ogre {53624}; // "monster_ogre"
constexpr game::StrImm monster_pyro {57092}; // "monster_pyro"
constexpr game::StrImm monster_scorpion {57083}; // "monster_scorpion"
constexpr game::StrImm monster_seed {66967}; // "Monster Seed ("
constexpr game::StrImm monster_sentinel {57126}; // "monster_sentinel"
constexpr game::StrImm monster_shalrath {53653}; // "monster_shalrath"
constexpr game::StrImm monster_shambler {53630}; // "monster_shambler"
constexpr game::StrImm monster_skullwiz {53868}; // "monster_skullwiz"
constexpr game::StrImm monster_spawn_type {66974}; // "Monster Spawn type ("
constexpr game::StrImm monster_spider {57080}; // "monster_spider"
constexpr game::StrImm monster_tarbaby {53521}; // "monster_tarbaby"
constexpr game::StrImm monster_voreling {57081}; // "monster_voreling"
constexpr game::StrImm monster_wizard {53633}; // "monster_wizard"
constexpr game::StrImm monster_wraith {53869}; // "monster_wraith"
constexpr game::StrImm monster_zombie {53635}; // "monster_zombie"
constexpr game::StrImm monster_zombiek {57077}; // "monster_zombiek"
constexpr game::StrImm n {56270}; // "N"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm new_seed {67008}; // "........... New Seed ("
constexpr game::StrImm newlvl {66980}; // "+NewLvl"
constexpr game::StrImm nl {66963}; // "------------------------------------------\n"
constexpr game::StrImm nl_2 {62831}; // ")\n"
constexpr game::StrImm nl_3 {66997}; // "    -- / --\n"
constexpr game::StrImm nl_4 {53510}; // "\n"
constexpr game::StrImm nl_artifct_seed {66971}; // ")\nArtifct Seed ("
constexpr game::StrImm nl_health_seed {66969}; // ")\nHealth Seed  ("
constexpr game::StrImm nl_mode {66958}; // "\n..... mode ("
constexpr game::StrImm nl_mode_2 {66961}; // "\n[-- ..... Mode ("
constexpr game::StrImm nl_nl {66973}; // ")\n\n"
constexpr game::StrImm offset {67009}; // ") Offset ("
constexpr game::StrImm origin_seed {66964}; // "Origin Seed  ("
constexpr game::StrImm plasma_gun {66999}; // "Plasma Gun  "
constexpr game::StrImm poisonous_monsters {66990}; // "Poisonous Monsters ("
constexpr game::StrImm priv_keys {66972}; // ") Priv Keys ("
constexpr game::StrImm random_seed {66955}; // "Random Seed ("
constexpr game::StrImm random_seed_not_set {66954}; // "Random Seed ( Not Set )"
constexpr game::StrImm random_seed_reset {66978}; // "Random Seed Reset  ("
constexpr game::StrImm rp {66956}; // ")"
constexpr game::StrImm save {67077}; // ") Save ("
constexpr game::StrImm saved_seed {66966}; // ") Saved Seed ("
constexpr game::StrImm scratch2 {51104}; // "scratch2"
constexpr game::StrImm scratch3 {51105}; // "scratch3"
constexpr game::StrImm seed {67081}; // ".......... Seed ("
constexpr game::StrImm shadow_axe {66993}; // "Shadow Axe  "
constexpr game::StrImm skill_4_quickload {66989}; // "Skill 4 Quickload  ("
constexpr game::StrImm small_ {67072}; // "SMALL)"
constexpr game::StrImm space {53739}; // " "
constexpr game::StrImm space_dash {67068}; // " -"
constexpr game::StrImm space_dot_dot_dot_dot_dot {66981}; // " ......"
constexpr game::StrImm space_dot_dot_dot_dot_dot_2 {66983}; // " ......"
constexpr game::StrImm space_dot_dot_dot_space {67069}; // " ... "
constexpr game::StrImm space_dot_dot_space {67064}; // " .. "
constexpr game::StrImm space_dot_dot_space_2 {67066}; // " .. "
constexpr game::StrImm space_dot_dot_space_3 {67067}; // " .. "
constexpr game::StrImm space_dot_space {67062}; // " . "
constexpr game::StrImm space_dot_space_2 {67063}; // " . "
constexpr game::StrImm space_slash_space {66996}; // " / "
constexpr game::StrImm space_space_space_space {66995}; // "    "
constexpr game::StrImm system_disabled_missing_spawn_type_nl {67010}; // "........... System disabled, missing spawn type!\n"
constexpr game::StrImm used_red_armour {67054}; // "used red armour"
constexpr game::StrImm weapon_inv_found_qty_map_qty {66992}; // "Weapon     Inv  Found Qty   Map Qty\n"
constexpr game::StrImm weapon_upgrades_nl {66991}; // ") weapon upgrades --]\n"
constexpr game::StrImm widowmaker {66998}; // "Widowmaker  "
constexpr game::StrImm wrong_nl {67078}; // ") Wrong!\n"
constexpr game::StrImm y {66994}; // "Y"
constexpr game::StrImm you_also_found_aegis_of_chthon {67058}; // "You also found Aegis of Chthon!\n"
constexpr game::StrImm you_also_found_the_blast_belt {67056}; // "You also found the Blast Belt!\n"
constexpr game::StrImm you_also_found_the_environment_suit {67053}; // "You also found the Environment Suit!\n"
constexpr game::StrImm you_also_found_the_jump_boots {67060}; // "You also found the Jump Boots!\n"
constexpr game::StrImm you_found_a_plasma_fragment_nl {67049}; // "You found a Plasma Fragment\n"
constexpr game::StrImm you_found_a_shotgun_fragment_nl {67047}; // "You found a Shotgun Fragment\n"
constexpr game::StrImm you_found_an_axe_fragment_nl {67045}; // "You found an Axe Fragment\n"
constexpr game::StrImm you_got_a_mouldy_megahealth_nl {67051}; // "You got a mouldy MegaHealth!\n"
constexpr game::StrImm you_got_the_aegis_of_chthon {67057}; // "You got the Aegis of Chthon\n"
constexpr game::StrImm you_got_the_blast_belt_nl {67055}; // "You got the Blast Belt\n"
constexpr game::StrImm you_got_the_environment_suit_nl {67052}; // "You got the Environment Suit\n"
constexpr game::StrImm you_got_the_jump_boots_nl {67059}; // "You got the Jump Boots\n"
constexpr game::StrImm you_got_the_plasma_gun_nl {67050}; // "You got the Plasma Gun!!!\n"
constexpr game::StrImm you_got_the_shadow_axe_nl {67046}; // "You got the Shadow Axe!!!\n"
constexpr game::StrImm you_got_the_widowmaker_shotgun_nl {67048}; // "You got the Widowmaker Shotgun!!!\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{


// ad/ad_chaosmode.qc:222
void ad_rnd_cachesounds ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_cachesounds);
	if (G->ad_randomcache != 0.0f)
	{
		return;
	}
	G->ad_randomcache = 1.0f;
	bi::precache_sound (Str (G->ad_RND_SURPRISEPOS));
	bi::precache_sound (Str (G->ad_RND_SURPRISENEG));
}

// ad/ad_chaosmode.qc:230
void ad_rnd_playsurprise (Ent ad_targ, Str ad_soundtype)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_playsurprise);
	if (G->ad_randomcache <= 0.0f)
	{
		return;
	}
	qc::sound (ad_targ, qk::CHAN_AUTO, ad_soundtype, 1.0f, qk::ATTN_NORM);
}

// ad/ad_chaosmode.qc:236
float ad_rnd_checkseedrange (float ad_rseed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_checkseedrange);
	float ad_ret_val;
	if (ad_rseed <= 0.0f)
	{
		ad_ret_val = 1.0f;
	}
	else if (ad_rseed > qk::ad_RND_RANGEMAX)
	{
		ad_ret_val = ad_rseed - qk::ad_RND_RANGEMAX;
	}
	else
	{
		ad_ret_val = ad_rseed;
	}
	return qbi::floor (ad_ret_val);
}

// ad/ad_chaosmode.qc:253
void ad_set_randflags (float ad_newval)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_set_randflags);
	bi::cvar_set (qstr::scratch3, Str (QI (bi::ftos (ad_newval).bits ())));
}

// ad/ad_chaosmode.qc:261
void ad_disable_randflags ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_disable_randflags);
	G->ad_randomflags = bi::cvar (qstr::scratch3);
	G->ad_randomflags = G->ad_randomflags - (float)((int)G->ad_randomflags & (int)qk::ad_RND_DISABLE);
	bi::cvar_set (qstr::scratch3, Str (QI (bi::ftos (G->ad_randomflags).bits ())));
}

// ad/ad_chaosmode.qc:272
float ad_check_randflags ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_check_randflags);
	G->ad_randomflags = bi::cvar (qstr::scratch3);
	if ((float)((int)G->ad_randomflags & (int)qk::ad_RND_FAMILYSPAWN) != 0.0f)
	{
		return 1.0f;
	}
	if ((float)((int)G->ad_randomflags & (int)qk::ad_RND_BBOXSPAWN) != 0.0f)
	{
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_chaosmode.qc:279
float ad_check_customflags (float ad_customflags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_check_customflags);
	if ((float)((int)ad_customflags & (int)qk::ad_RND_FAMILYSPAWN) != 0.0f)
	{
		return 1.0f;
	}
	if ((float)((int)ad_customflags & (int)qk::ad_RND_BBOXSPAWN) != 0.0f)
	{
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_chaosmode.qc:289
float ad_clean_randflags (float ad_cleanflags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_clean_randflags);
	float ad_ret_val = ad_cleanflags;
	ad_ret_val = ad_ret_val - (float)((int)ad_ret_val & (int)qk::ad_RND_ACTIVERESET);
	ad_ret_val = ad_ret_val - (float)((int)ad_ret_val & (int)qk::ad_RND_ACTIVECHLVL);
	ad_ret_val = ad_ret_val - (float)((int)ad_ret_val & (int)qk::ad_RND_ACTIVEDEATH);
	ad_ret_val = ad_ret_val - (float)((int)ad_ret_val & (int)qk::ad_RND_SYNCRESTART);
	return ad_ret_val;
}

// ad/ad_chaosmode.qc:304
float ad_read_randflags ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_read_randflags);
	float ad_ret_val = qc::ad_clean_randflags (bi::cvar (qstr::scratch3));
	return ad_ret_val;
}

// ad/ad_chaosmode.qc:314
void ad_displaycenter_randomseed (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_displaycenter_randomseed);
	if (!QI ((float)((int)self->flags & (int)qk::FL_CLIENT)))
	{
		return;
	}
	F (OFS_RETURN) = qc::ad_check_randflags ();
	if (F (OFS_RETURN) == 1.0f)
	{
		if (G->ad_randomorg <= 0.0f)
		{
			qc::ad_centerprint (self, qstr::random_seed_not_set);
			return;
		}
		bi::ftos (G->ad_randomorg);
		qc::ad_centerprint3 (self, qstr::random_seed, Str (QI (F (OFS_RETURN))), qstr::rp);
		return;
	}
	qc::ad_centerprint (self, qstr::chaos_system_not_active_nl);
}

// ad/ad_chaosmode.qc:325
void ad_warning_chaosmode (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_warning_chaosmode);
	if (!QI ((float)((int)self->flags & (int)qk::FL_CLIENT)))
	{
		return;
	}
	if (qc::ad_check_randflags () == 1.0f)
	{
		qc::sprint (self, qstr::nl_mode);
		qc::sprint (self, Str (QI (bi::ftos (G->ad_randomflags).bits ())));
		qc::sprint (self, qstr::is_be_warned_nl);
		qc::sprint (self, qstr::random_seed);
		qc::sprint (self, Str (QI (bi::ftos (G->ad_randomorg).bits ())));
		qc::sprint (self, qstr::is_active_nl_nl);
	}
}

// ad/ad_chaosmode.qc:341
void ad_displaydebug_randflags (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_displaydebug_randflags);
	if (!QI ((float)((int)self->flags & (int)qk::FL_CLIENT)))
	{
		return;
	}
	if (qc::ad_check_randflags () == 0.0f)
	{
		qc::ad_centerprint (self, qstr::chaos_system_not_active_nl);
		return;
	}
	qc::sprint (self, qstr::nl_mode_2);
	qc::sprint (self, Str (QI (bi::ftos (G->ad_randomflags).bits ())));
	qc::sprint (self, qstr::current_settings_nl);
	qc::sprint (self, qstr::nl);
	qc::sprint (self, qstr::origin_seed);
	if (G->ad_randomorg <= 0.0f)
	{
		qc::sprint (self, qstr::dot_dot_dot_dot_dot);
	}
	else
	{
		qc::sprint (self, Str (QI (bi::ftos (G->ad_randomorg).bits ())));
	}
	qc::sprint (self, qstr::saved_seed);
	if (bi::cvar (qstr::scratch2) <= 0.0f)
	{
		qc::sprint (self, qstr::dot_dot_dot_dot_dot);
	}
	else
	{
		qc::sprint (self, Str (QI (bi::ftos (bi::cvar (qstr::scratch2)).bits ())));
	}
	qc::sprint (self, qstr::nl_2);
	qc::sprint (self, qstr::monster_seed);
	// if (ad_randomseed[ad_RND_SEEDMONSTER] <= 0) sprint(self, "\bEmpty\b");
	if (G->ad_randomseed[0] <= 0.0f)
	{
		qc::sprint (self, qstr::dot_dot_dot_dot_dot);
		// else sprint(self, ftos(ad_randomseed[ad_RND_SEEDMONSTER]));
	}
	else
	{
		qc::sprint (self, Str (QI (bi::ftos (G->ad_randomseed[0]).bits ())));
	}
	qc::sprint (self, qstr::ammo_seed);
	// if (ad_randomseed[ad_RND_SEEDAMMO] <= 0) sprint(self, "\bEmpty\b");
	if (G->ad_randomseed[1] <= 0.0f)
	{
		qc::sprint (self, qstr::dot_dot_dot_dot_dot);
		// else sprint(self, ftos(ad_randomseed[ad_RND_SEEDAMMO]));
	}
	else
	{
		qc::sprint (self, Str (QI (bi::ftos (G->ad_randomseed[1]).bits ())));
	}
	qc::sprint (self, qstr::nl_health_seed);
	// if (ad_randomseed[ad_RND_SEEDHEALTH] <= 0) sprint(self, "\bEmpty\b");
	if (G->ad_randomseed[2] <= 0.0f)
	{
		qc::sprint (self, qstr::dot_dot_dot_dot_dot);
		// else sprint(self, ftos(ad_randomseed[ad_RND_SEEDHEALTH]));
	}
	else
	{
		qc::sprint (self, Str (QI (bi::ftos (G->ad_randomseed[2]).bits ())));
	}
	qc::sprint (self, qstr::armor_seed);
	// if (ad_randomseed[ad_RND_SEEDARMOUR] <= 0) sprint(self, "\bEmpty\b");
	if (G->ad_randomseed[3] <= 0.0f)
	{
		qc::sprint (self, qstr::dot_dot_dot_dot_dot);
		// else sprint(self, ftos(ad_randomseed[ad_RND_SEEDARMOUR]));
	}
	else
	{
		qc::sprint (self, Str (QI (bi::ftos (G->ad_randomseed[3]).bits ())));
	}
	qc::sprint (self, qstr::nl_artifct_seed);
	// if (ad_randomseed[ad_RND_SEEDARTIFACT] <= 0) sprint(self, "\bEmpty\b");
	if (G->ad_randomseed[4] <= 0.0f)
	{
		qc::sprint (self, qstr::dot_dot_dot_dot_dot);
		// else sprint(self, ftos(ad_randomseed[ad_RND_SEEDARTIFACT]));
	}
	else
	{
		qc::sprint (self, Str (QI (bi::ftos (G->ad_randomseed[4]).bits ())));
	}
	qc::sprint (self, qstr::priv_keys);
	qc::sprint (self, Str (QI (bi::ftos (G->ad_magicseed_x).bits ())));
	qc::sprint (self, qstr::space);
	qc::sprint (self, Str (QI (bi::ftos (G->ad_magicseed_y).bits ())));
	qc::sprint (self, qstr::space);
	qc::sprint (self, Str (QI (bi::ftos (G->ad_magicseed_z).bits ())));
	qc::sprint (self, qstr::nl_nl);
	qc::sprint (self, qstr::monster_spawn_type);
	if ((float)((int)G->ad_randomflags & (int)qk::ad_RND_FAMILYSPAWN) != 0.0f)
	{
		qc::sprint (self, qstr::family_groups);
	}
	else if ((float)((int)G->ad_randomflags & (int)qk::ad_RND_BBOXSPAWN) != 0.0f)
	{
		qc::sprint (self, qstr::dot_dot_dot_dot_dot_dot);
	}
	else
	{
		qc::sprint (self, qstr::dot_dot_dot_dot_dot_dot_2);
	}
	qc::sprint (self, qstr::nl_2);
	qc::sprint (self, qstr::random_seed_reset);
	if ((float)((int)G->ad_randomflags & (int)qk::ad_RND_NORESETNEWLVL) != 0.0f)
	{
		qc::sprint (self, qstr::dot_dot_dot_dot_dot_dot_3);
	}
	else
	{
		qc::sprint (self, qstr::newlvl);
		if ((float)((int)G->ad_randomflags & (int)qk::ad_RND_NORESETCHLVL) != 0.0f)
		{
			qc::sprint (self, qstr::space_dot_dot_dot_dot_dot);
		}
		else
		{
			qc::sprint (self, qstr::chlvl);
		}
		if ((float)((int)G->ad_randomflags & (int)qk::ad_RND_NORESETDEATH) != 0.0f)
		{
			qc::sprint (self, qstr::space_dot_dot_dot_dot_dot_2);
		}
		else
		{
			qc::sprint (self, qstr::death);
		}
	}
	qc::sprint (self, qstr::nl_2);
	qc::sprint (self, qstr::monster_hp_reset);
	if ((float)((int)G->ad_randomflags & (int)qk::ad_RND_NORESETHP) != 0.0f)
	{
		qc::sprint (self, qstr::dot_dot_dot_dot_dot_dot_4);
	}
	else
	{
		qc::sprint (self, qstr::enabled);
	}
	qc::sprint (self, qstr::nl_2);
	qc::sprint (self, qstr::monster_health_itm);
	if ((float)((int)G->ad_randomflags & (int)qk::ad_RND_NOHEALTHPACK) != 0.0f)
	{
		qc::sprint (self, qstr::dot_dot_dot_dot_dot_dot_4);
	}
	else
	{
		qc::sprint (self, qstr::enabled);
	}
	qc::sprint (self, qstr::nl_2);
	qc::sprint (self, qstr::skill_4_quickload);
	if ((float)((int)G->ad_randomflags & (int)qk::ad_RND_NOQUICKLOAD) != 0.0f)
	{
		qc::sprint (self, qstr::dot_dot_dot_dot_dot_dot_4);
	}
	else
	{
		qc::sprint (self, qstr::enabled);
	}
	qc::sprint (self, qstr::nl_2);
	qc::sprint (self, qstr::poisonous_monsters);
	if ((float)((int)G->ad_randomflags & (int)qk::ad_RND_NOPOISON) != 0.0f)
	{
		qc::sprint (self, qstr::dot_dot_dot_dot_dot_dot_4);
	}
	else
	{
		qc::sprint (self, qstr::enabled);
	}
	qc::sprint (self, qstr::nl_2);
	qc::sprint (self, qstr::nl);
}

// ad/ad_chaosmode.qc:423
void ad_displaydebug_weaponupgrades (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_displaydebug_weaponupgrades);
	if (!QI ((float)((int)self->flags & (int)qk::FL_CLIENT)))
	{
		return;
	}
	if (qc::ad_check_randflags () == 0.0f)
	{
		qc::ad_centerprint (self, qstr::chaos_system_not_active_nl);
		return;
	}
	float ad_shellmax = 0.0f;
	float ad_shellfound = 0.0f;
	int ad_entlist = bi::find (G->world, fld::classname, qstr::item_shells).ofs ();
	while (frame.turn () && ad_entlist)
	{
		if ((float)((int)E (ad_entlist)->spawnflags & (int)qk::ad_A_LARGE) != 0.0f)
		{
			ad_shellmax = ad_shellmax + 1.0f;
			if (E (ad_entlist)->ad_estate == qk::ad_ESTATE_OFF)
			{
				ad_shellfound = ad_shellfound + 1.0f;
			}
		}
		ad_entlist = bi::find (Ent (ad_entlist), fld::classname, qstr::item_shells).ofs ();
	}
	float ad_cellmax = 0.0f;
	float ad_cellfound = 0.0f;
	ad_entlist = bi::find (G->world, fld::classname, qstr::item_cells).ofs ();
	while (frame.turn () && ad_entlist)
	{
		if ((float)((int)E (ad_entlist)->spawnflags & (int)qk::ad_A_LARGE) != 0.0f)
		{
			ad_cellmax = ad_cellmax + 1.0f;
			if (E (ad_entlist)->ad_estate == qk::ad_ESTATE_OFF)
			{
				ad_cellfound = ad_cellfound + 1.0f;
			}
		}
		ad_entlist = bi::find (Ent (ad_entlist), fld::classname, qstr::item_cells).ofs ();
	}
	ad_entlist = bi::find (G->world, fld::classname, qstr::item_plasma).ofs ();
	while (frame.turn () && ad_entlist)
	{
		if ((float)((int)E (ad_entlist)->spawnflags & (int)qk::ad_A_LARGE) != 0.0f)
		{
			ad_cellmax = ad_cellmax + 1.0f;
			if (E (ad_entlist)->ad_estate == qk::ad_ESTATE_OFF)
			{
				ad_cellfound = ad_cellfound + 1.0f;
			}
		}
		ad_entlist = bi::find (Ent (ad_entlist), fld::classname, qstr::item_cells).ofs ();
	}
	qc::sprint (self, qstr::nl_mode_2);
	qc::sprint (self, Str (QI (bi::ftos (G->ad_randomflags).bits ())));
	qc::sprint (self, qstr::weapon_upgrades_nl);
	qc::sprint (self, qstr::nl);
	qc::sprint (self, qstr::weapon_inv_found_qty_map_qty);
	qc::sprint (self, qstr::shadow_axe);
	if ((float)((int)self->ad_moditems & (int)qk::ad_IT_UPGRADE_AXE) != 0.0f)
	{
		qc::sprint (self, qstr::y);
	}
	else
	{
		qc::sprint (self, qstr::n);
	}
	qc::sprint (self, qstr::space_space_space_space);
	qc::ad_lftos (self, self->ad_randomgibs, 2.0f, 0.0f, qk::ad_BUFFER_SPRINT);
	qc::sprint (self, qstr::space_slash_space);
	float ad_wpnupg = qc::ad_rnd_upgwpnmax_shadowaxe ();
	qc::ad_lftos (self, ad_wpnupg, 2.0f, 0.0f, qk::ad_BUFFER_SPRINT);
	qc::sprint (self, qstr::nl_3);
	qc::sprint (self, qstr::widowmaker);
	if ((float)((int)self->ad_moditems & (int)qk::ad_IT_UPGRADE_SSG) != 0.0f)
	{
		qc::sprint (self, qstr::y);
	}
	else
	{
		qc::sprint (self, qstr::n);
	}
	qc::sprint (self, qstr::space_space_space_space);
	qc::ad_lftos (self, self->ad_randomshells, 2.0f, 0.0f, qk::ad_BUFFER_SPRINT);
	qc::sprint (self, qstr::space_slash_space);
	ad_wpnupg = qc::ad_rnd_upgwpnmax_widowmaker ();
	qc::ad_lftos (self, ad_wpnupg, 2.0f, 0.0f, qk::ad_BUFFER_SPRINT);
	qc::sprint (self, qstr::space_space_space_space);
	qc::ad_lftos (self, ad_shellfound, 2.0f, 0.0f, qk::ad_BUFFER_SPRINT);
	qc::sprint (self, qstr::space_slash_space);
	qc::ad_lftos (self, ad_shellmax, 2.0f, 0.0f, qk::ad_BUFFER_SPRINT);
	qc::sprint (self, qstr::nl_4);
	qc::sprint (self, qstr::plasma_gun);
	if ((float)((int)self->ad_moditems & (int)qk::ad_IT_UPGRADE_LG) != 0.0f)
	{
		qc::sprint (self, qstr::y);
	}
	else
	{
		qc::sprint (self, qstr::n);
	}
	qc::sprint (self, qstr::space_space_space_space);
	qc::ad_lftos (self, self->ad_randomcells, 2.0f, 0.0f, qk::ad_BUFFER_SPRINT);
	qc::sprint (self, qstr::space_slash_space);
	ad_wpnupg = qc::ad_rnd_upgwpnmax_plasmagun ();
	qc::ad_lftos (self, ad_wpnupg, 2.0f, 0.0f, qk::ad_BUFFER_SPRINT);
	qc::sprint (self, qstr::space_space_space_space);
	qc::ad_lftos (self, ad_cellfound, 2.0f, 0.0f, qk::ad_BUFFER_SPRINT);
	qc::sprint (self, qstr::space_slash_space);
	qc::ad_lftos (self, ad_cellmax, 2.0f, 0.0f, qk::ad_BUFFER_SPRINT);
	qc::sprint (self, qstr::nl_4);
	qc::sprint (self, qstr::nl);
	qc::sprint (self, qstr::ammo_qty_l_e_location_nl);
	ad_entlist = bi::find (G->world, fld::classname, qstr::item_shells).ofs ();
	while (frame.turn () && ad_entlist)
	{
		qc::sprint (self, qstr::item_shells_2);
		qc::ad_lftos (self, E (ad_entlist)->aflag, 2.0f, 0.0f, qk::ad_BUFFER_SPRINT);
		qc::sprint (self, qstr::space);
		if ((float)((int)E (ad_entlist)->spawnflags & (int)qk::ad_A_LARGE) != 0.0f)
		{
			qc::sprint (self, qstr::y);
		}
		else
		{
			qc::sprint (self, qstr::n);
		}
		qc::sprint (self, qstr::space);
		if (E (ad_entlist)->ad_estate == qk::ad_ESTATE_OFF)
		{
			qc::sprint (self, qstr::y);
		}
		else
		{
			qc::sprint (self, qstr::n);
		}
		qc::sprint (self, qstr::space);
		qc::sprint (self, Str (QI (bi::vtos (E (ad_entlist)->origin).bits ())));
		qc::sprint (self, qstr::nl_4);
		ad_entlist = bi::find (Ent (ad_entlist), fld::classname, qstr::item_shells).ofs ();
	}
	ad_entlist = bi::find (G->world, fld::classname, qstr::item_cells).ofs ();
	while (frame.turn () && ad_entlist)
	{
		qc::sprint (self, qstr::item_cells_2);
		qc::ad_lftos (self, E (ad_entlist)->aflag, 2.0f, 0.0f, qk::ad_BUFFER_SPRINT);
		qc::sprint (self, qstr::space);
		if ((float)((int)E (ad_entlist)->spawnflags & (int)qk::ad_A_LARGE) != 0.0f)
		{
			qc::sprint (self, qstr::y);
		}
		else
		{
			qc::sprint (self, qstr::n);
		}
		qc::sprint (self, qstr::space);
		if (E (ad_entlist)->ad_estate == qk::ad_ESTATE_OFF)
		{
			qc::sprint (self, qstr::y);
		}
		else
		{
			qc::sprint (self, qstr::n);
		}
		qc::sprint (self, qstr::space);
		qc::sprint (self, Str (QI (bi::vtos (E (ad_entlist)->origin).bits ())));
		qc::sprint (self, qstr::nl_4);
		ad_entlist = bi::find (Ent (ad_entlist), fld::classname, qstr::item_cells).ofs ();
	}
	ad_entlist = bi::find (G->world, fld::classname, qstr::item_plasma).ofs ();
	while (frame.turn () && ad_entlist)
	{
		qc::sprint (self, qstr::item_plasma_2);
		qc::ad_lftos (self, E (ad_entlist)->aflag, 2.0f, 0.0f, qk::ad_BUFFER_SPRINT);
		qc::sprint (self, qstr::space);
		if ((float)((int)E (ad_entlist)->spawnflags & (int)qk::ad_A_LARGE) != 0.0f)
		{
			qc::sprint (self, qstr::y);
		}
		else
		{
			qc::sprint (self, qstr::n);
		}
		qc::sprint (self, qstr::space);
		if (E (ad_entlist)->ad_estate == qk::ad_ESTATE_OFF)
		{
			qc::sprint (self, qstr::y);
		}
		else
		{
			qc::sprint (self, qstr::n);
		}
		qc::sprint (self, qstr::space);
		qc::sprint (self, Str (QI (bi::vtos (E (ad_entlist)->origin).bits ())));
		qc::sprint (self, qstr::nl_4);
		ad_entlist = bi::find (Ent (ad_entlist), fld::classname, qstr::item_plasma).ofs ();
	}
}

// ad/ad_chaosmode.qc:587
float ad_generate_randomseed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_generate_randomseed);
	float ad_rndcount = qbi::floor (1.0f + (qbi::random () * 3.0f));
	float ad_rndloop = ad_rndcount;
	float ad_ret_val = 0.0f;
	while (frame.turn () && (ad_rndloop > 0.0f))
	{
		ad_ret_val = qbi::floor (ad_ret_val + (qbi::random () * (qk::ad_RND_RANGEMAX / ad_rndcount)));
		ad_rndloop = ad_rndloop + -1.0f;
	}
	if (qbi::random () < 0.5f)
	{
		// ad_flip_val = ad_RND_RANGEMAX/2;
		float ad_flip_val = 4194303.5f;
		if (ad_ret_val < ad_flip_val)
		{
			ad_ret_val = ad_ret_val + ad_flip_val;
		}
		ad_ret_val = ad_ret_val - ad_flip_val;
	}
	ad_ret_val = qc::ad_rnd_checkseedrange (ad_ret_val);
	return ad_ret_val;
}

// ad/ad_chaosmode.qc:610
void ad_setup_randomseed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_setup_randomseed);
	qc::ad_rnd_cachesounds ();
	G->ad_randomflags = bi::cvar (qstr::scratch3);
	if (G->ad_randomorg <= 0.0f)
	{
		G->ad_randomorg = bi::cvar (qstr::scratch2);
		if (G->ad_randomorg <= 0.0f)
		{
			G->ad_randomorg = qc::ad_generate_randomseed ();
		}
		bi::cvar_set (qstr::scratch2, Str (QI (bi::ftos (G->ad_randomorg).bits ())));
		// ad_randomseed[ad_RND_SEEDMONSTER] = ad_rnd_checkseedrange(ad_randomorg);
		G->ad_randomseed[0] = qc::ad_rnd_checkseedrange (G->ad_randomorg);
		float ad_i = 0.0f;
		while (frame.turn () && (ad_i < qk::ad_RND_SEEDMAX))
		{
			// ad_rndoffset = (ad_RND_RANGEMAX/16)*(ad_i+1);
			float ad_rndoffset = 524287.938f * (ad_i + 1.0f);
			// if (ad_randomorg > ad_RND_RANGEMAX/2)
			if (G->ad_randomorg > 4194303.5f)
			{
				game::ref (G->ad_randomseed, ad_i) = G->ad_randomorg - ad_rndoffset;
			}
			else
			{
				game::ref (G->ad_randomseed, ad_i) = G->ad_randomorg + ad_rndoffset;
			}
			F (OFS_RETURN) = qc::ad_rnd_checkseedrange (game::at (G->ad_randomseed, ad_i));
			game::ref (G->ad_randomseed, ad_i) = F (OFS_RETURN);
			ad_i = ad_i + 1.0f;
		}
		game::dprint (qstr::new_seed, G->ad_randomorg, qstr::offset, qk::ad_RND_OFFSET, qstr::nl_2);
	}
	if (G->ad_savegamechaos == 0.0f)
	{
		G->ad_savegamechaos = G->ad_randomflags;
		G->ad_savegameseed = G->ad_randomorg;
	}
}

// ad/ad_chaosmode.qc:668
float ad_fetch_randomnumber (float ad_seedno)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fetch_randomnumber);
	float ad_ret_val = qc::ad_srandom (game::at (G->ad_randomseed, ad_seedno));
	F (OFS_RETURN) = game::at (G->ad_randomseed, ad_seedno);
	game::ref (G->ad_randomseed, ad_seedno) = F (OFS_RETURN) + qk::ad_RND_OFFSET;
	F (OFS_RETURN) = qc::ad_rnd_checkseedrange (game::at (G->ad_randomseed, ad_seedno));
	game::ref (G->ad_randomseed, ad_seedno) = F (OFS_RETURN);
	return ad_ret_val;
}

// ad/ad_chaosmode.qc:682
void ad_rnd_generateseeds (Ent self, float ad_seedno)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_generateseeds);
	self.set (&qfields::ad_randomclass, self->classname);
	self.set (&qfields::ad_randomized, qc::ad_fetch_randomnumber (ad_seedno));
	self.set (&qfields::ad_randomupg, qc::ad_fetch_randomnumber (ad_seedno));
	self.set (&qfields::ad_randompoison, qc::ad_fetch_randomnumber (ad_seedno));
}

// ad/ad_chaosmode.qc:697
float ad_monster_checkrandomizer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_checkrandomizer);
	if (qc::ad_check_randflags () == 0.0f)
	{
		return 0.0f;
	}
	if (E (G->self)->ad_randomized != 0.0f)
	{
		return 0.0f;
	}
	if (G->ad_framecount > 0.0f)
	{
		return 0.0f;
	}
	if (G->deathmatch > 0.0f)
	{
		return 0.0f;
	}
	qc::ad_setup_randomseed ();
	if ((float)((int)G->ad_randomflags & (int)qk::ad_RND_FAMILYSPAWN) != 0.0f)
	{
		qc::ad_rnd_familyspawns (game::self ());
	}
	else if ((float)((int)G->ad_randomflags & (int)qk::ad_RND_BBOXSPAWN) != 0.0f)
	{
		qc::ad_rnd_bboxspawns (game::self ());
	}
	else
	{
		qc::ad_disable_randflags ();
		bi::dprint (qstr::system_disabled_missing_spawn_type_nl);
		return 0.0f;
	}
	if ((E (G->self)->ad_randomized > 0.0f) && E (G->self)->ad_th_randfunc.bits ())
	{
		QCALLD (E (G->self)->ad_th_randfunc);
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_chaosmode.qc:735
float ad_health_checkrandomizer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_health_checkrandomizer);
	if (qc::ad_check_randflags () == 0.0f)
	{
		return 0.0f;
	}
	if (E (G->self)->ad_randomized != 0.0f)
	{
		return 0.0f;
	}
	if (G->ad_framecount > 0.0f)
	{
		return 0.0f;
	}
	if (G->deathmatch > 0.0f)
	{
		return 0.0f;
	}
	qc::ad_setup_randomseed ();
	if ((float)((int)E (G->self)->spawnflags & (int)qk::H_ROTTEN) != 0.0f)
	{
		if ((float)((int)G->ad_randomflags & (int)qk::ad_RND_NOHEALTHPACK) != 0.0f)
		{
			return 0.0f;
		}
		qc::ad_rnd_generateseeds (game::self (), qk::ad_RND_SEEDHEALTH);
		if (E (G->self)->ad_randomized < qk::ad_RND_LOW)
		{
			// Ambush
			game::self ().set (&qfields::spawnflags, 1.0f);
			game::self ().set (&qfields::origin, E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 32.0f));
			if (qc::ad_query_configflag (qk::ad_SVR_ITEMOFFSET) == 0.0f)
			{
				game::self ().set (&qfields::origin, E (G->self)->origin + glm::vec3 (16.0f, 16.0f, 0.0f));
			}
			game::self ().set (&qfields::healamount, qk::ad_HEAL_ROT);
			QSETF (G->self, fld::angles_y, 449496, qbi::floor (qbi::rint (qbi::random () * 359.0f)));
			if (E (G->self)->ad_randomupg > qk::ad_RND_LOW)
			{
				game::self ().set (&qfields::classname, qstr::monster_tarbaby);
				game::self ().set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_tarbaby));
				if (E (G->self)->ad_randomupg < qk::ad_RND_LOW)
				{
					game::self ().set (&qfields::spawnflags,
					                   (float)((int)E (G->self)->spawnflags | (int)qk::ad_MON_TARBYLESSJUMP));
				}
				qc::ad_rnd_addpoison (game::self (), 0.0f);
				if (E (G->self)->ad_poisonous != 0.0f)
				{
					game::self ().set (&qfields::ad_exactskin, qbi::floor (2.0f + (qbi::random () * 4.0f)));
				}
			}
			else
			{
				game::self ().set (&qfields::classname, qstr::monster_boil);
				game::self ().set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_boil));
			}
		}
		qc::ad_rnd_displaydebug (game::self ());
	}
	else if ((float)((int)E (G->self)->spawnflags & (int)qk::H_MEGA) != 0.0f)
	{
		game::self ().set (&qfields::noise1, game::Str (G->ad_SOUND_ARTSUIT1));
		bi::precache_sound (Str (G->ad_SOUND_ARTSUIT1));
		game::self ().set (&qfields::noise2, game::Str (G->ad_SOUND_ARTSUIT2));
		bi::precache_sound (Str (G->ad_SOUND_ARTSUIT2));
	}
	if ((E (G->self)->ad_randomized > 0.0f) && E (G->self)->ad_th_randfunc.bits ())
	{
		QCALLD (E (G->self)->ad_th_randfunc);
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_chaosmode.qc:808
float ad_ammo_checkrandomizer (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ammo_checkrandomizer);
	if (qc::ad_check_randflags () == 0.0f)
	{
		return 0.0f;
	}
	if (self->ad_randomized != 0.0f)
	{
		return 0.0f;
	}
	if (G->ad_framecount > 0.0f)
	{
		return 0.0f;
	}
	if (G->deathmatch > 0.0f)
	{
		return 0.0f;
	}
	if (G->ad_randomammo >= qk::ad_RND_MAXAMMOUP)
	{
		return 0.0f;
	}
	qc::ad_setup_randomseed ();
	if (QCPP_SEQ (self->classname, qstr::item_shells) && !(float)((int)self->spawnflags & (int)qk::ad_A_LARGE))
	{
		qc::ad_rnd_generateseeds (self, qk::ad_RND_SEEDAMMO);
		if (self->ad_randomized < qk::ad_RND_LOW)
		{
			G->ad_randomammo = G->ad_randomammo + 1.0f;
			self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_A_LARGE));
		}
		qc::ad_rnd_displaydebug (self);
		return 0.0f;
	}
	if (QCPP_SEQ (self->classname, qstr::item_cells) && !(float)((int)self->spawnflags & (int)qk::ad_A_LARGE))
	{
		qc::ad_rnd_generateseeds (self, qk::ad_RND_SEEDAMMO);
		if (self->ad_randomized < qk::ad_RND_HIGH)
		{
			G->ad_randomammo = G->ad_randomammo + 1.0f;
			self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_A_LARGE));
		}
		qc::ad_rnd_displaydebug (self);
		return 0.0f;
	}
	if (QCPP_SEQ (self->classname, qstr::item_plasma) && !(float)((int)self->spawnflags & (int)qk::ad_A_LARGE))
	{
		qc::ad_rnd_generateseeds (self, qk::ad_RND_SEEDAMMO);
		if (self->ad_randomized < qk::ad_RND_HIGH)
		{
			G->ad_randomammo = G->ad_randomammo + 1.0f;
			self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_A_LARGE));
		}
		qc::ad_rnd_displaydebug (self);
	}
	return 0.0f;
}

// ad/ad_chaosmode.qc:866
float ad_armour_checkrandomizer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_armour_checkrandomizer);
	if (qc::ad_check_randflags () == 0.0f)
	{
		return 0.0f;
	}
	if (E (G->self)->ad_randomized != 0.0f)
	{
		return 0.0f;
	}
	if (G->ad_framecount > 0.0f)
	{
		return 0.0f;
	}
	if (G->deathmatch > 0.0f)
	{
		return 0.0f;
	}
	qc::ad_setup_randomseed ();
	if (QCPP_SEQ (E (G->self)->classname, qstr::item_armor1))
	{
		qc::ad_rnd_generateseeds (game::self (), qk::ad_RND_SEEDARMOUR);
		qc::ad_rnd_resetspawnflags (game::self ());
		if (E (G->self)->ad_randomized < qk::ad_RND_LOW)
		{
			game::self ().set (&qfields::classname, qstr::item_backpack_armour);
			game::self ().set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_item_backpack_armour));
			if (qbi::random () < 0.5f)
			{
				game::self ().set (&qfields::spawnflags,
				                   (float)((int)E (G->self)->spawnflags | (int)qk::ad_BACKPACK_YELTYPE));
			}
			else
			{
				game::self ().set (&qfields::spawnflags,
				                   (float)((int)E (G->self)->spawnflags | (int)qk::ad_BACKPACK_REDTYPE));
			}
		}
		else if (E (G->self)->ad_randomized > qk::ad_RND_HIGH)
		{
			game::self ().set (&qfields::classname, qstr::item_armor2);
			game::self ().set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_item_armor2));
		}
		qc::ad_rnd_displaydebug (game::self ());
	}
	else if (QCPP_SEQ (E (G->self)->classname, qstr::item_armor2))
	{
		qc::ad_rnd_generateseeds (game::self (), qk::ad_RND_SEEDARMOUR);
		qc::ad_rnd_resetspawnflags (game::self ());
		if (E (G->self)->ad_randomized < qk::ad_RND_LOW)
		{
			game::self ().set (&qfields::classname, qstr::item_armor1);
			game::self ().set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_item_armor1));
		}
		else if (E (G->self)->ad_randomized > qk::ad_RND_HIGH)
		{
			game::self ().set (&qfields::classname, qstr::item_armorinv);
			game::self ().set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_item_armorInv));
		}
		qc::ad_rnd_displaydebug (game::self ());
	}
	else if (QCPP_SEQ (E (G->self)->classname, qstr::item_armorinv))
	{
		game::self ().set (&qfields::noise1, game::Str (G->ad_SOUND_ARTBLASTBELT1));
		bi::precache_sound (Str (G->ad_SOUND_ARTBLASTBELT1));
		game::self ().set (&qfields::noise2, game::Str (G->ad_SOUND_ARTBLASTBELT2));
		bi::precache_sound (Str (G->ad_SOUND_ARTBLASTBELT2));
		game::self ().set (&qfields::noise3, game::Str (G->ad_SOUND_ARTBLASTBELT3));
		bi::precache_sound (Str (G->ad_SOUND_ARTBLASTBELT3));
	}
	if ((E (G->self)->ad_randomized > 0.0f) && E (G->self)->ad_th_randfunc.bits ())
	{
		QCALLD (E (G->self)->ad_th_randfunc);
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_chaosmode.qc:935
float ad_artifact_checkrandomizer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_artifact_checkrandomizer);
	if (qc::ad_check_randflags () == 0.0f)
	{
		return 0.0f;
	}
	if (E (G->self)->ad_randomized != 0.0f)
	{
		return 0.0f;
	}
	if (G->ad_framecount > 0.0f)
	{
		return 0.0f;
	}
	if (G->deathmatch > 0.0f)
	{
		return 0.0f;
	}
	qc::ad_setup_randomseed ();
	if (QCPP_SEQ (E (G->self)->classname, qstr::item_artifact_invisibility))
	{
		qc::ad_rnd_generateseeds (game::self (), qk::ad_RND_SEEDARTIFACT);
		qc::ad_rnd_resetspawnflags (game::self ());
		if (E (G->self)->ad_randomized < qk::ad_RND_LOW)
		{
			game::self ().set (&qfields::classname, qstr::item_health);
			game::self ().set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_item_health));
			game::self ().set (&qfields::spawnflags, qk::H_MEGA);
			game::self ().set (&qfields::origin, E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 24.0f));
			if (qc::ad_query_configflag (qk::ad_SVR_ITEMOFFSET) == 0.0f)
			{
				game::self ().set (&qfields::origin, E (G->self)->origin + glm::vec3 (-16.0f, -16.0f, 0.0f));
			}
		}
		else if (E (G->self)->ad_randomized > qk::ad_RND_HIGH)
		{
			game::self ().set (&qfields::classname, qstr::item_artifact_super_damage);
			game::self ().set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_item_artifact_super_damage));
		}
		qc::ad_rnd_displaydebug (game::self ());
	}
	else if (QCPP_SEQ (E (G->self)->classname, qstr::item_artifact_envirosuit))
	{
		qc::ad_rnd_generateseeds (game::self (), qk::ad_RND_SEEDARTIFACT);
		qc::ad_rnd_resetspawnflags (game::self ());
		if (E (G->self)->ad_randomized < qk::ad_RND_LOW)
		{
			game::self ().set (&qfields::classname, qstr::item_health);
			game::self ().set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_item_health));
			game::self ().set (&qfields::spawnflags, qk::H_MEGA);
			game::self ().set (&qfields::origin, E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 24.0f));
			if (qc::ad_query_configflag (qk::ad_SVR_ITEMOFFSET) == 0.0f)
			{
				game::self ().set (&qfields::origin, E (G->self)->origin + glm::vec3 (-16.0f, -16.0f, 0.0f));
			}
		}
		else if (E (G->self)->ad_randomized > qk::ad_RND_HIGH)
		{
			game::self ().set (&qfields::classname, qstr::item_artifact_invulnerability);
			game::self ().set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_item_artifact_invulnerability));
		}
		else
		{
			bi::precache_sound (Str (G->ad_SOUND_ARTJUMPBOOTS1));
			bi::precache_sound (Str (G->ad_SOUND_ARTJUMPBOOTS2));
			// First jump
			bi::precache_sound (Str (G->ad_SOUND_ARTJUMPBOOTS3A));
			// Second
			bi::precache_sound (Str (G->ad_SOUND_ARTJUMPBOOTS3B));
			// No more
			bi::precache_sound (Str (G->ad_SOUND_ARTJUMPBOOTS3C));
		}
		qc::ad_rnd_displaydebug (game::self ());
	}
	else if (QCPP_SEQ (E (G->self)->classname, qstr::item_artifact_invulnerability))
	{
		bi::precache_sound (Str (G->ad_SOUND_ARTLSHIELD1));
		bi::precache_sound (Str (G->ad_SOUND_ARTLSHIELD2));
		bi::precache_sound (Str (G->ad_SOUND_ARTLSHIELD3));
	}
	else if (QCPP_SEQ (E (G->self)->classname, qstr::item_artifact_super_damage))
	{
		bi::precache_sound (Str (G->ad_SOUND_ARTBLASTBELT1));
		bi::precache_sound (Str (G->ad_SOUND_ARTBLASTBELT2));
		bi::precache_sound (Str (G->ad_SOUND_ARTBLASTBELT3));
	}
	if ((E (G->self)->ad_randomized > 0.0f) && E (G->self)->ad_th_randfunc.bits ())
	{
		QCALLD (E (G->self)->ad_th_randfunc);
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_chaosmode.qc:1034
void ad_rnd_dogfamily (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_dogfamily);
	self.set (&qfields::ad_randomindex, 0.0f);
	glm::vec3 ad_randomrange = glm::vec3 (10.0f, 30.0f, 70.0f);
	qc::ad_rnd_prevnumber (self, ad_randomrange, self->ad_randomindex);
	if (self->ad_randomized < ad_randomrange.x)
	{
		self.set (&qfields::classname, qstr::monster_scorpion);
		self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_scorpion));
		if (!(self->ad_randompoison < qk::ad_RND_MIDDLE))
		{
			return;
		}
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_MON_SCORPION_STINGER));
		return;
	}
	if (self->ad_randomized < ad_randomrange.y)
	{
		self.set (&qfields::classname, qstr::monster_voreling);
		self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_voreling));
		if (!(self->ad_randompoison < qk::ad_RND_MIDDLE))
		{
			return;
		}
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_MON_VORELING_LARGE));
		return;
	}
	if (self->ad_randomized < ad_randomrange.z)
	{
		self.set (&qfields::classname, qstr::monster_spider);
		self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_spider));
		if (!(self->ad_randompoison < qk::ad_RND_MIDDLE))
		{
			return;
		}
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_MON_SPIDER_LARGE));
		return;
	}
	self.set (&qfields::classname, qstr::monster_dog);
	self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_dog));
	qc::ad_rnd_addpoison (self, 0.0f);
}

// ad/ad_chaosmode.qc:1068
void ad_rnd_fishfamily (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_fishfamily);
	self.set (&qfields::ad_randomindex, 1.0f);
	glm::vec3 ad_randomrange = glm::vec3 (10.0f, 20.0f, 60.0f);
	qc::ad_rnd_prevnumber (self, ad_randomrange, self->ad_randomindex);
	if (self->ad_randomized < ad_randomrange.x)
	{
		self.set (&qfields::classname, qstr::monster_tarbaby);
		self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_tarbaby));
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_MON_TARBYLESSJUMP));
		return;
	}
	if (self->ad_randomized < ad_randomrange.y)
	{
		self.set (&qfields::classname, qstr::monster_zombie);
		self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_zombie));
		qc::ad_rnd_resetzombieflags (self);
		return;
	}
	if (self->ad_randomized < ad_randomrange.z)
	{
		self.set (&qfields::classname, qstr::monster_eel);
		self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_eel));
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_MON_LIQUIDBLOCK));
		return;
	}
	self.set (&qfields::classname, qstr::monster_fish);
	self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_fish));
	qc::ad_rnd_addpoison (self, 0.0f);
}

// ad/ad_chaosmode.qc:1100
void ad_rnd_armyfamily (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_armyfamily);
	self.set (&qfields::ad_randomindex, 2.0f);
	glm::vec3 ad_randomrange = glm::vec3 (10.0f, 50.0f, 70.0f);
	qc::ad_rnd_prevnumber (self, ad_randomrange, self->ad_randomindex);
	if (self->ad_randomized < ad_randomrange.x)
	{
		self.set (&qfields::classname, qstr::monster_army_plasma);
		self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_army_plasma));
		return;
	}
	if (self->ad_randomized < ad_randomrange.y)
	{
		if (self->ad_randompoison < qk::ad_RND_MIDDLE)
		{
			self.set (&qfields::classname, qstr::monster_army_grenade);
			self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_army_grenade));
			return;
		}
		self.set (&qfields::classname, qstr::monster_jim);
		self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_jim));
		return;
	}
	if (self->ad_randomized < ad_randomrange.z)
	{
		if (self->ad_randompoison > qk::ad_RND_LOW)
		{
			self.set (&qfields::classname, qstr::monster_army_rocket);
			self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_army_rocket));
			return;
		}
		self.set (&qfields::classname, qstr::monster_jim);
		self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_jim));
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_MON_JIM_ROCKET));
		return;
	}
	self.set (&qfields::classname, qstr::monster_army);
	self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_army));
	qc::ad_rnd_addpoison (self, 0.0f);
}

// ad/ad_chaosmode.qc:1141
void ad_rnd_zombiefamily (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_zombiefamily);
	self.set (&qfields::ad_randomindex, 3.0f);
	glm::vec3 ad_randomrange = glm::vec3 (10.0f, 40.0f, 70.0f);
	qc::ad_rnd_prevnumber (self, ad_randomrange, self->ad_randomindex);
	if (self->ad_randomized < ad_randomrange.x)
	{
		self.set (&qfields::classname, qstr::monster_tarbaby);
		self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_tarbaby));
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_MON_TARBYLESSJUMP));
		self.set (&qfields::ad_poisonous, 1.0f);
		self.set (&qfields::ad_exactskin, qbi::floor (2.0f + (qbi::random () * 4.0f)));
		return;
	}
	if (self->ad_randomized < ad_randomrange.y)
	{
		self.set (&qfields::classname, qstr::monster_boil);
		self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_boil));
		return;
	}
	if (self->ad_randomized < ad_randomrange.z)
	{
		self.set (&qfields::classname, qstr::monster_zombiek);
		self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_zombiek));
		qc::ad_rnd_addpoison (self, 0.0f);
		return;
	}
	if (self->ad_randompoison < qk::ad_RND_MIDDLE)
	{
		self.set (&qfields::classname, qstr::monster_zombie);
		self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_zombie));
		qc::ad_rnd_resetzombieflags (self);
		return;
	}
	self.set (&qfields::classname, qstr::monster_mummy);
	self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_mummy));
}

// ad/ad_chaosmode.qc:1179
void ad_rnd_knightfamily (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_knightfamily);
	self.set (&qfields::ad_randomindex, 4.0f);
	glm::vec3 ad_randomrange = glm::vec3 (10.0f, 40.0f, 70.0f);
	qc::ad_rnd_prevnumber (self, ad_randomrange, self->ad_randomindex);
	if (self->ad_randomized < ad_randomrange.x)
	{
		self.set (&qfields::classname, qstr::monster_death_guard);
		self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_death_guard));
		return;
	}
	if (self->ad_randomized < ad_randomrange.y)
	{
		self.set (&qfields::classname, qstr::monster_dcrossbow);
		self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_dcrossbow));
		if (self->ad_randomupg < qk::ad_RND_LOW)
		{
			self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_MON_DCROSSSNIPER));
		}
		qc::ad_rnd_addpoison (self, 0.0f);
		return;
	}
	if (self->ad_randomized < ad_randomrange.z)
	{
		self.set (&qfields::classname, qstr::monster_dguard);
		self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_dguard));
		qc::ad_rnd_addpoison (self, 0.0f);
		return;
	}
	self.set (&qfields::classname, qstr::monster_knight);
	self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_knight));
	if (self->ad_randompoison < qk::ad_RND_LOW)
	{
		qc::ad_rnd_resetspawnflags (self);
		self.set (&qfields::spawnflags,
		          (float)((int)(float)((int)self->spawnflags | (int)qk::ad_MON_STATUE) | (int)qk::ad_MON_NOTFROZEN));
		return;
	}
	qc::ad_rnd_addpoison (self, 0.0f);
	if (!QI (self->ad_poisonous))
	{
		self.set (&qfields::ad_exactskin, -1.0f);
	}
}

// ad/ad_chaosmode.qc:1222
void ad_rnd_enforcerfamily (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_enforcerfamily);
	self.set (&qfields::ad_randomindex, 5.0f);
	glm::vec3 ad_randomrange = glm::vec3 (5.0f, 40.0f, 60.0f);
	qc::ad_rnd_prevnumber (self, ad_randomrange, self->ad_randomindex);
	if (self->ad_randomized < ad_randomrange.x)
	{
		self.set (&qfields::classname, qstr::monster_deflector);
		self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_deflector));
		if (!(self->ad_randompoison < qk::ad_RND_LOW))
		{
			return;
		}
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_MON_DEFLECTOR_PLASMA));
		return;
	}
	if (self->ad_randomized < ad_randomrange.y)
	{
		self.set (&qfields::classname, qstr::monster_eliminator);
		self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_eliminator));
		return;
	}
	if (self->ad_randomized < ad_randomrange.z)
	{
		if (self->ad_randompoison < qk::ad_RND_LOW)
		{
			self.set (&qfields::classname, qstr::monster_centurion);
			self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_centurion));
			return;
		}
		self.set (&qfields::classname, qstr::monster_defender);
		self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_defender));
		return;
	}
	if (self->ad_randompoison < qk::ad_RND_LOW)
	{
		self.set (&qfields::classname, qstr::monster_pyro);
		self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_pyro));
		return;
	}
	self.set (&qfields::classname, qstr::monster_enforcer);
	self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_enforcer));
	qc::ad_rnd_addpoison (self, 0.0f);
}

// ad/ad_chaosmode.qc:1264
void ad_rnd_wizardfamily (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_wizardfamily);
	self.set (&qfields::ad_randomindex, 6.0f);
	glm::vec3 ad_randomrange = glm::vec3 (5.0f, 40.0f, 70.0f);
	qc::ad_rnd_prevnumber (self, ad_randomrange, self->ad_randomindex);
	if (self->ad_randomized < ad_randomrange.x)
	{
		self.set (&qfields::classname, qstr::monster_wraith);
		self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_wraith));
		return;
	}
	if (self->ad_randomized < ad_randomrange.y)
	{
		self.set (&qfields::classname, qstr::monster_gargoyle);
		self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_gargoyle));
		qc::ad_rnd_addpoison (self, 0.0f);
		return;
	}
	if (self->ad_randomized < ad_randomrange.z)
	{
		self.set (&qfields::classname, qstr::monster_gaunt);
		self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_gaunt));
		qc::ad_rnd_addpoison (self, 0.0f);
		return;
	}
	self.set (&qfields::classname, qstr::monster_wizard);
	self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_wizard));
	if (self->ad_randomupg < qk::ad_RND_LOW)
	{
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_MON_WIZARD_ABOVE));
	}
	qc::ad_rnd_addpoison (self, 0.0f);
}

// ad/ad_chaosmode.qc:1296
void ad_rnd_tarbabyfamily (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_tarbabyfamily);
	self.set (&qfields::ad_randomindex, 7.0f);
	glm::vec3 ad_randomrange = glm::vec3 (10.0f, 30.0f, 50.0f);
	qc::ad_rnd_prevnumber (self, ad_randomrange, self->ad_randomindex);
	if (self->ad_randomized < ad_randomrange.x)
	{
		self.set (&qfields::classname, qstr::monster_fumigator);
		self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_fumigator));
		return;
	}
	if (self->ad_randomized < ad_randomrange.y)
	{
		self.set (&qfields::classname, qstr::monster_sentinel);
		self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_sentinel));
		qc::ad_rnd_addpoison (self, 0.0f);
		return;
	}
	if (self->ad_randomized < ad_randomrange.z)
	{
		self.set (&qfields::classname, qstr::monster_boil);
		self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_boil));
		return;
	}
	self.set (&qfields::classname, qstr::monster_tarbaby);
	self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_tarbaby));
	if (self->ad_randomupg < qk::ad_RND_LOW)
	{
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_MON_TARBYLESSJUMP));
	}
	qc::ad_rnd_addpoison (self, 0.0f);
	if (self->ad_poisonous != 0.0f)
	{
		self.set (&qfields::ad_exactskin, qbi::floor (2.0f + (qbi::random () * 4.0f)));
	}
}

// ad/ad_chaosmode.qc:1328
void ad_rnd_ogrefamily (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_ogrefamily);
	self.set (&qfields::ad_randomindex, 8.0f);
	glm::vec3 ad_randomrange = glm::vec3 (30.0f, 60.0f, 80.0f);
	qc::ad_rnd_prevnumber (self, ad_randomrange, self->ad_randomindex);
	self.set (&qfields::ad_idmins, qk::VEC_HULL2_MIN);
	self.set (&qfields::ad_idmaxs, qk::VEC_HULL2_MAX);
	if (self->ad_randomized < ad_randomrange.x)
	{
		self.set (&qfields::classname, qstr::monster_hogreham);
		self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_hogreham));
		if (!(self->ad_randompoison < qk::ad_RND_MIDDLE))
		{
			return;
		}
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_MON_HOGRE_METAL));
		return;
	}
	if (self->ad_randomized < ad_randomrange.y)
	{
		self.set (&qfields::classname, qstr::monster_hogremac);
		self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_hogremac));
		if (!(self->ad_randompoison < qk::ad_RND_MIDDLE))
		{
			return;
		}
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_MON_HOGRE_METAL));
		return;
	}
	if (self->ad_randomized < ad_randomrange.z)
	{
		self.set (&qfields::classname, qstr::monster_hogre);
		self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_hogre));
		if (!(self->ad_randompoison < qk::ad_RND_MIDDLE))
		{
			return;
		}
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_MON_HOGRE_METAL));
		return;
	}
	self.set (&qfields::classname, qstr::monster_ogre);
	self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_ogre));
	if (self->ad_randompoison < qk::ad_RND_MIDDLE)
	{
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_MON_OGRE_GREEN));
		return;
	}
	self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_MON_OGRE_NAIL));
}

// ad/ad_chaosmode.qc:1369
void ad_rnd_hknightfamily (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_hknightfamily);
	self.set (&qfields::ad_randomindex, 9.0f);
	glm::vec3 ad_randomrange = glm::vec3 (10.0f, 30.0f, 70.0f);
	qc::ad_rnd_prevnumber (self, ad_randomrange, self->ad_randomindex);
	if (self->ad_randomized < ad_randomrange.x)
	{
		self.set (&qfields::classname, qstr::monster_dprince);
		self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_dprince));
		if (!(self->ad_randompoison > qk::ad_RND_LOW))
		{
			return;
		}
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_MON_DPRINCE_FIRE));
		return;
	}
	if (self->ad_randomized < ad_randomrange.y)
	{
		self.set (&qfields::classname, qstr::monster_death_lord);
		self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_death_lord));
		return;
	}
	if (self->ad_randomized > ad_randomrange.z)
	{
		self.set (&qfields::classname, qstr::monster_dfury);
		self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_dfury));
		if (self->ad_randomupg < qk::ad_RND_LOW)
		{
			self.set (&qfields::jump_flag, -1.0f);
		}
		qc::ad_rnd_addpoison (self, 0.0f);
		return;
	}
	self.set (&qfields::classname, qstr::monster_dknight);
	self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_dknight));
	qc::ad_rnd_addpoison (self, qk::ad_RND_LOW);
	if (!self->ad_poisonous && (self->ad_randomupg > qk::ad_RND_LOW))
	{
		// Red skin
		self.set (&qfields::ad_exactskin, 1.0f);
	}
}

// ad/ad_chaosmode.qc:1404
void ad_rnd_demonfamily (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_demonfamily);
	self.set (&qfields::ad_randomindex, 10.0f);
	glm::vec3 ad_randomrange = glm::vec3 (10.0f, 30.0f, 60.0f);
	qc::ad_rnd_prevnumber (self, ad_randomrange, self->ad_randomindex);
	self.set (&qfields::ad_idmins, qk::VEC_HULL2_MIN);
	self.set (&qfields::ad_idmaxs, qk::VEC_HULL2_MAX);
	if (self->ad_randomized < ad_randomrange.x)
	{
		self.set (&qfields::classname, qstr::monster_golem);
		self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_golem));
		return;
	}
	if (self->ad_randomized < ad_randomrange.y)
	{
		self.set (&qfields::classname, qstr::monster_minotaur);
		self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_minotaur));
		return;
	}
	if (self->ad_randomized < ad_randomrange.z)
	{
		self.set (&qfields::classname, qstr::monster_drole);
		self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_drole));
		return;
	}
	self.set (&qfields::classname, qstr::monster_demon1);
	self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_demon1));
	qc::ad_rnd_addpoison (self, qk::ad_RND_LOW);
}

// ad/ad_chaosmode.qc:1435
void ad_rnd_shalrathfamily (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_shalrathfamily);
	self.set (&qfields::ad_randomindex, 11.0f);
	glm::vec3 ad_randomrange = glm::vec3 (30.0f, 70.0f, 100.0f);
	qc::ad_rnd_prevnumber (self, ad_randomrange, self->ad_randomindex);
	if (self->ad_randomized < ad_randomrange.x)
	{
		self.set (&qfields::classname, qstr::monster_skullwiz);
		self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_skullwiz));
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_MON_SKULLWIZ_GUARDIAN));
		return;
	}
	if (self->ad_randomized < ad_randomrange.y)
	{
		self.set (&qfields::classname, qstr::monster_dsergeant);
		self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_dsergeant));
		qc::ad_rnd_addpoison (self, qk::ad_RND_LOW);
		return;
	}
	self.set (&qfields::classname, qstr::monster_shalrath);
	self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_shalrath));
	qc::ad_rnd_addpoison (self, qk::ad_RND_LOW);
}

// ad/ad_chaosmode.qc:1461
void ad_rnd_shamblerfamily (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_shamblerfamily);
	self.set (&qfields::ad_randomindex, 12.0f);
	glm::vec3 ad_randomrange = glm::vec3 (30.0f, 60.0f, 70.0f);
	qc::ad_rnd_prevnumber (self, ad_randomrange, self->ad_randomindex);
	self.set (&qfields::ad_idmins, qk::VEC_HULL2_MIN);
	self.set (&qfields::ad_idmaxs, qk::VEC_HULL2_MAX);
	if (self->ad_randomized < ad_randomrange.x)
	{
		self.set (&qfields::classname, qstr::monster_boglord);
		self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_boglord));
		if (!(self->health <= 1.0f))
		{
			return;
		}
		self.set (&qfields::health, 900.0f);
		return;
	}
	if (self->ad_randomized < ad_randomrange.y)
	{
		self.set (&qfields::classname, qstr::monster_justice);
		self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_justice));
		self.set (&qfields::ad_exactskin, qbi::floor (qbi::random () * 2.0f));
		return;
	}
	if (self->ad_randomized < ad_randomrange.z)
	{
		self.set (&qfields::classname, qstr::monster_nour);
		self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_nour));
		if (self->health <= 1.0f)
		{
			self.set (&qfields::health, 800.0f);
		}
		self.set (&qfields::ad_attack_chance, 0.699999988f);
		return;
	}
	self.set (&qfields::classname, qstr::monster_shambler);
	self.set (&qfields::ad_th_randfunc, game::Fn (fnum::ad_monster_shambler));
	if (self->ad_randompoison < qk::ad_RND_LOW)
	{
		self.set (&qfields::ad_attack_sniper, 1.0f);
	}
}

// ad/ad_chaosmode.qc:1502
void ad_rnd_bboxspawns (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_bboxspawns);
	if (QCPP_SEQ (self->classname, qstr::monster_enforcer))
	{
		self.set (&qfields::ad_randombbox, qk::ad_RND_BBOX1);
		qc::ad_rnd_resethealth (self, qk::ad_HP_MONENFORCER);
		qc::ad_rnd_resetspawnflags (self);
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_zombie))
	{
		self.set (&qfields::ad_randombbox, qk::ad_RND_BBOX1);
		if ((float)((int)self->spawnflags & (int)qk::ad_MON_ZOMCRUCIFIED) != 0.0f)
		{
			return;
		}
		qc::ad_rnd_resethealth (self, qk::ad_HP_MONZOMBIE);
		qc::ad_rnd_resetzombieflags (self);
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_tarbaby))
	{
		self.set (&qfields::ad_randombbox, qk::ad_RND_BBOX1);
		qc::ad_rnd_resethealth (self, qk::ad_HP_MONTARBABY);
		qc::ad_rnd_resetspawnflags (self);
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_knight))
	{
		self.set (&qfields::ad_randombbox, qk::ad_RND_BBOX1);
		if ((float)((int)self->spawnflags & (int)qk::ad_MON_STATUE) != 0.0f)
		{
			return;
		}
		qc::ad_rnd_resethealth (self, qk::ad_HP_MONKNIGHT);
		qc::ad_rnd_resetspawnflags (self);
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_hell_knight))
	{
		self.set (&qfields::ad_randombbox, qk::ad_RND_BBOX1);
		if ((float)((int)self->spawnflags & (int)qk::ad_MON_STATUE) != 0.0f)
		{
			return;
		}
		if ((float)((int)self->spawnflags & (int)qk::ad_MON_POINT_KNIGHT) != 0.0f)
		{
			return;
		}
		qc::ad_rnd_resethealth (self, qk::ad_HP_MONHELLK);
		qc::ad_rnd_resetspawnflags (self);
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_dog))
	{
		self.set (&qfields::ad_randombbox, qk::ad_RND_BBOX2);
		qc::ad_rnd_resethealth (self, qk::ad_HP_MONDOG);
		qc::ad_rnd_resetspawnflags (self);
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_ogre))
	{
		self.set (&qfields::ad_randombbox, qk::ad_RND_BBOX2);
		qc::ad_rnd_resethealth (self, qk::ad_HP_MONOGRE);
		qc::ad_rnd_resetspawnflags (self);
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_demon1))
	{
		self.set (&qfields::ad_randombbox, qk::ad_RND_BBOX2);
		qc::ad_rnd_resethealth (self, qk::ad_HP_MONDEMON1);
		qc::ad_rnd_resetspawnflags (self);
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_shalrath))
	{
		self.set (&qfields::ad_randombbox, qk::ad_RND_BBOX2);
		qc::ad_rnd_resethealth (self, qk::ad_HP_MONSHALRATH);
		qc::ad_rnd_resetspawnflags (self);
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_shambler))
	{
		self.set (&qfields::ad_randombbox, qk::ad_RND_BBOX2);
		qc::ad_rnd_resethealth (self, qk::ad_HP_MONSHAMBLER);
		qc::ad_rnd_resetspawnflags (self);
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_wizard))
	{
		qc::ad_rnd_resethealth (self, qk::ad_HP_MONWIZARD);
		qc::ad_rnd_resetspawnflags (self);
		qc::ad_rnd_generateseeds (self, qk::ad_RND_SEEDMONSTER);
		qc::ad_rnd_wizardfamily (self);
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_fish))
	{
		qc::ad_rnd_resethealth (self, qk::ad_HP_MONFISH);
		qc::ad_rnd_resetspawnflags (self);
		qc::ad_rnd_generateseeds (self, qk::ad_RND_SEEDMONSTER);
		qc::ad_rnd_fishfamily (self);
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_army))
	{
		qc::ad_rnd_resethealth (self, qk::ad_HP_MONARMY);
		qc::ad_rnd_resetspawnflags (self);
		qc::ad_rnd_generateseeds (self, qk::ad_RND_SEEDMONSTER);
		qc::ad_rnd_armyfamily (self);
	}
	if (self->ad_randombbox == qk::ad_RND_BBOX1)
	{
		qc::ad_rnd_generateseeds (self, qk::ad_RND_SEEDMONSTER);
		if (self->ad_randomupg < 10.0f)
		{
			qc::ad_rnd_armyfamily (self);
		}
		else if (self->ad_randomupg < 30.0f)
		{
			qc::ad_rnd_enforcerfamily (self);
		}
		else if (self->ad_randomupg < 45.0f)
		{
			qc::ad_rnd_zombiefamily (self);
		}
		else if (self->ad_randomupg < 65.0f)
		{
			qc::ad_rnd_tarbabyfamily (self);
		}
		else if (self->ad_randomupg < 85.0f)
		{
			qc::ad_rnd_knightfamily (self);
		}
		else
		{
			qc::ad_rnd_hknightfamily (self);
		}
	}
	else if (self->ad_randombbox == qk::ad_RND_BBOX2)
	{
		qc::ad_rnd_generateseeds (self, qk::ad_RND_SEEDMONSTER);
		if (self->ad_randomupg < 20.0f)
		{
			qc::ad_rnd_dogfamily (self);
		}
		else if (self->ad_randomupg < 40.0f)
		{
			qc::ad_rnd_ogrefamily (self);
		}
		else if (self->ad_randomupg < 70.0f)
		{
			qc::ad_rnd_demonfamily (self);
		}
		else if (self->ad_randomupg < 85.0f)
		{
			qc::ad_rnd_shalrathfamily (self);
		}
		else
		{
			qc::ad_rnd_shamblerfamily (self);
		}
	}
	qc::ad_rnd_displaydebug (self);
	QCPP_DONE ();
	return;
}

// ad/ad_chaosmode.qc:1655
void ad_rnd_familyspawns (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_familyspawns);
	if (QCPP_SEQ (self->classname, qstr::monster_dog))
	{
		qc::ad_rnd_resethealth (self, qk::ad_HP_MONDOG);
		qc::ad_rnd_resetspawnflags (self);
		qc::ad_rnd_generateseeds (self, qk::ad_RND_SEEDMONSTER);
		qc::ad_rnd_dogfamily (self);
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_fish))
	{
		qc::ad_rnd_resethealth (self, qk::ad_HP_MONFISH);
		qc::ad_rnd_resetspawnflags (self);
		qc::ad_rnd_generateseeds (self, qk::ad_RND_SEEDMONSTER);
		qc::ad_rnd_fishfamily (self);
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_army))
	{
		qc::ad_rnd_resethealth (self, qk::ad_HP_MONARMY);
		qc::ad_rnd_resetspawnflags (self);
		qc::ad_rnd_generateseeds (self, qk::ad_RND_SEEDMONSTER);
		qc::ad_rnd_armyfamily (self);
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_zombie))
	{
		if ((float)((int)self->spawnflags & (int)qk::ad_MON_ZOMCRUCIFIED) != 0.0f)
		{
			return;
		}
		qc::ad_rnd_resethealth (self, qk::ad_HP_MONZOMBIE);
		qc::ad_rnd_resetzombieflags (self);
		qc::ad_rnd_generateseeds (self, qk::ad_RND_SEEDMONSTER);
		qc::ad_rnd_zombiefamily (self);
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_knight))
	{
		if ((float)((int)self->spawnflags & (int)qk::ad_MON_STATUE) != 0.0f)
		{
			return;
		}
		qc::ad_rnd_resethealth (self, qk::ad_HP_MONKNIGHT);
		qc::ad_rnd_resetspawnflags (self);
		qc::ad_rnd_generateseeds (self, qk::ad_RND_SEEDMONSTER);
		qc::ad_rnd_knightfamily (self);
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_enforcer))
	{
		qc::ad_rnd_resethealth (self, qk::ad_HP_MONENFORCER);
		qc::ad_rnd_resetspawnflags (self);
		qc::ad_rnd_generateseeds (self, qk::ad_RND_SEEDMONSTER);
		qc::ad_rnd_enforcerfamily (self);
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_wizard))
	{
		qc::ad_rnd_resethealth (self, qk::ad_HP_MONWIZARD);
		qc::ad_rnd_resetspawnflags (self);
		qc::ad_rnd_generateseeds (self, qk::ad_RND_SEEDMONSTER);
		qc::ad_rnd_wizardfamily (self);
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_tarbaby))
	{
		qc::ad_rnd_resethealth (self, qk::ad_HP_MONTARBABY);
		qc::ad_rnd_resetspawnflags (self);
		qc::ad_rnd_generateseeds (self, qk::ad_RND_SEEDMONSTER);
		qc::ad_rnd_tarbabyfamily (self);
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_ogre))
	{
		qc::ad_rnd_resethealth (self, qk::ad_HP_MONOGRE);
		qc::ad_rnd_resetspawnflags (self);
		qc::ad_rnd_generateseeds (self, qk::ad_RND_SEEDMONSTER);
		qc::ad_rnd_ogrefamily (self);
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_hell_knight))
	{
		if ((float)((int)self->spawnflags & (int)qk::ad_MON_STATUE) != 0.0f)
		{
			return;
		}
		if ((float)((int)self->spawnflags & (int)qk::ad_MON_POINT_KNIGHT) != 0.0f)
		{
			return;
		}
		qc::ad_rnd_resethealth (self, qk::ad_HP_MONHELLK);
		qc::ad_rnd_resetspawnflags (self);
		qc::ad_rnd_generateseeds (self, qk::ad_RND_SEEDMONSTER);
		qc::ad_rnd_hknightfamily (self);
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_demon1))
	{
		qc::ad_rnd_resethealth (self, qk::ad_HP_MONDEMON1);
		qc::ad_rnd_resetspawnflags (self);
		qc::ad_rnd_generateseeds (self, qk::ad_RND_SEEDMONSTER);
		qc::ad_rnd_demonfamily (self);
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_shalrath))
	{
		qc::ad_rnd_resethealth (self, qk::ad_HP_MONSHALRATH);
		qc::ad_rnd_resetspawnflags (self);
		qc::ad_rnd_generateseeds (self, qk::ad_RND_SEEDMONSTER);
		qc::ad_rnd_shalrathfamily (self);
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_shambler))
	{
		qc::ad_rnd_resethealth (self, qk::ad_HP_MONSHAMBLER);
		qc::ad_rnd_resetspawnflags (self);
		qc::ad_rnd_generateseeds (self, qk::ad_RND_SEEDMONSTER);
		qc::ad_rnd_shamblerfamily (self);
	}
	qc::ad_rnd_displaydebug (self);
	QCPP_DONE ();
	return;
}

// ad/ad_chaosmode.qc:1777
void ad_monster_gibrandomizer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_gibrandomizer);
	const Ent self = game::self ();
	if (qc::ad_check_randflags () == 0.0f)
	{
		return;
	}
	if (!QI ((float)((int)E (self->ad_activate)->flags & (int)qk::FL_CLIENT)))
	{
		return;
	}
	if ((float)((int)E (self->ad_activate)->ad_moditems & (int)qk::ad_IT_UPGRADE_AXE) != 0.0f)
	{
		return;
	}
	self->ad_activate.set (&qfields::ad_randomgibs, E (self->ad_activate)->ad_randomgibs + 1.0f);
	float ad_wpnupg = qc::ad_rnd_upgwpnmax_shadowaxe ();
	if (E (self->ad_activate)->ad_randomgibs < ad_wpnupg)
	{
		qc::sprint (self->ad_activate, qstr::you_found_an_axe_fragment_nl);
		return;
	}
	if (E (self->ad_activate)->ad_randomgibs == ad_wpnupg)
	{
		self->ad_activate.set (&qfields::items, (float)((int)E (self->ad_activate)->items | (int)qk::IT_AXE));
		self->ad_activate.set (&qfields::ad_moditems,
		                       (float)((int)E (self->ad_activate)->ad_moditems | (int)qk::ad_IT_UPGRADE_AXE));
		qc::ad_rnd_playsurprise (self->ad_activate, Str (G->ad_RND_SURPRISEPOS));
		qc::ad_centerprint (self->ad_activate, qstr::you_got_the_shadow_axe_nl);
		qc::stuffcmd (self->ad_activate, qstr::bf_nl);
		self->ad_activate.set (&qfields::weapon, qk::IT_AXE);
		qc::ad_W_SetCurrentAmmo (self->ad_activate);
	}
}

// ad/ad_chaosmode.qc:1811
void ad_ammo_touchrandomizer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ammo_touchrandomizer);
	const Ent self = game::self ();
	float ad_wpnupg;
	if (qc::ad_check_randflags () == 0.0f)
	{
		return;
	}
	if (!QI ((float)((int)E (G->other)->flags & (int)qk::FL_CLIENT)))
	{
		return;
	}
	if (!QI ((float)((int)self->spawnflags & (int)qk::ad_A_LARGE)))
	{
		return;
	}
	if (self->ad_classtype == qk::ad_CT_AMMOSHELLS)
	{
		if ((float)((int)E (G->other)->ad_moditems & (int)qk::ad_IT_UPGRADE_SSG) != 0.0f)
		{
			return;
		}
		G->other.set (&qfields::ad_randomshells, E (G->other)->ad_randomshells + 1.0f);
		ad_wpnupg = qc::ad_rnd_upgwpnmax_widowmaker ();
		if (E (G->other)->ad_randomshells < ad_wpnupg)
		{
			qc::sprint (G->other, qstr::you_found_a_shotgun_fragment_nl);
			return;
		}
		if (!(E (G->other)->ad_randomshells == ad_wpnupg))
		{
			return;
		}
		G->other.set (&qfields::items, (float)((int)E (G->other)->items | (int)qk::IT_SUPER_SHOTGUN));
		G->other.set (&qfields::ad_moditems, (float)((int)E (G->other)->ad_moditems | (int)qk::ad_IT_UPGRADE_SSG));
		qc::ad_rnd_playsurprise (G->other, Str (G->ad_RND_SURPRISEPOS));
		qc::ad_centerprint (G->other, qstr::you_got_the_widowmaker_shotgun_nl);
		qc::stuffcmd (G->other, qstr::bf_nl);
		G->other.set (&qfields::weapon, qk::IT_SUPER_SHOTGUN);
		qc::ad_W_SetCurrentAmmo (G->other);
		return;
	}
	if (self->ad_classtype == qk::ad_CT_AMMOCELLS)
	{
		if ((float)((int)E (G->other)->ad_moditems & (int)qk::ad_IT_UPGRADE_LG) != 0.0f)
		{
			return;
		}
		G->other.set (&qfields::ad_randomcells, E (G->other)->ad_randomcells + 1.0f);
		ad_wpnupg = qc::ad_rnd_upgwpnmax_plasmagun ();
		if (E (G->other)->ad_randomcells < ad_wpnupg)
		{
			qc::sprint (G->other, qstr::you_found_a_plasma_fragment_nl);
			return;
		}
		if (E (G->other)->ad_randomcells == ad_wpnupg)
		{
			G->other.set (&qfields::items, (float)((int)E (G->other)->items | (int)qk::IT_LIGHTNING));
			G->other.set (&qfields::ad_moditems, (float)((int)E (G->other)->ad_moditems | (int)qk::ad_IT_UPGRADE_LG));
			qc::ad_rnd_playsurprise (G->other, Str (G->ad_RND_SURPRISEPOS));
			qc::ad_centerprint (G->other, qstr::you_got_the_plasma_gun_nl);
			qc::stuffcmd (G->other, qstr::bf_nl);
			G->other.set (&qfields::weapon, qk::IT_LIGHTNING);
			qc::ad_W_SetCurrentAmmo (G->other);
		}
	}
}

// ad/ad_chaosmode.qc:1871
void ad_health_touchrandomizer (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_health_touchrandomizer);
	if (qc::ad_check_randflags () == 0.0f)
	{
		return;
	}
	if (!QI ((float)((int)E (G->other)->flags & (int)qk::FL_CLIENT)))
	{
		return;
	}
	if (self->ad_classtype == qk::ad_CT_HEALMEGA)
	{
		self.set (&qfields::ad_randomized, qbi::random ());
		if (self->ad_randomized < qk::ad_RND_NEGATIVE)
		{
			qc::sprint (G->other, qstr::you_got_a_mouldy_megahealth_nl);
			self.set (&qfields::ad_rotting_qty, 5.0f);
			qc::ad_rnd_playsurprise (G->other, Str (G->ad_RND_SURPRISENEG));
			return;
		}
		if (self->ad_randomized > qk::ad_RND_POSITIVE)
		{
			G->other.set (&qfields::ad_rad_time, 1.0f);
			G->other.set (&qfields::ad_radsuit_finished, G->time + qk::ad_POWERUP_TIMER);
			G->other.set (&qfields::items, (float)((int)E (G->other)->items | (int)qk::IT_SUIT));
			qc::sprint (G->other, qstr::you_got_the_environment_suit_nl);
			qc::stuffcmd (G->other, qstr::bf_nl);
			qc::ad_centerprint (G->other, qstr::you_also_found_the_environment_suit);
			qc::ad_rnd_playsurprise (G->other, Str (G->ad_RND_SURPRISEPOS));
		}
	}
}

// ad/ad_chaosmode.qc:1904
void ad_armour_touchrandomizer (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_armour_touchrandomizer);
	if (qc::ad_check_randflags () == 0.0f)
	{
		return;
	}
	if (!QI ((float)((int)E (G->other)->flags & (int)qk::FL_CLIENT)))
	{
		return;
	}
	if (self->ad_classtype == qk::ad_CT_ARMORINV)
	{
		self.set (&qfields::ad_randomized, qbi::random ());
		if (self->ad_randomized < qk::ad_RND_NEGATIVE)
		{
			self.set (&qfields::armorvalue, 125.0f + (qbi::random () * 50.0f));
			self.set (&qfields::netname, qstr::used_red_armour);
			qc::ad_rnd_playsurprise (G->other, Str (G->ad_RND_SURPRISENEG));
			return;
		}
		if (self->ad_randomized > qk::ad_RND_POSITIVE)
		{
			G->other.set (&qfields::ad_blastbelt_time, 1.0f);
			G->other.set (&qfields::ad_blastbelt_volume, 1.0f);
			G->other.set (&qfields::ad_blastbelt_finished, G->time + qk::ad_POWERUP_TIMER);
			G->other.set (&qfields::ad_moditems, (float)((int)E (G->other)->ad_moditems | (int)qk::ad_IT_ARTBLASTBELT));
			qc::sprint (G->other, qstr::you_got_the_blast_belt_nl);
			qc::stuffcmd (G->other, qstr::bf_nl);
			qc::ad_centerprint (G->other, qstr::you_also_found_the_blast_belt);
			qc::ad_rnd_playsurprise (G->other, Str (G->ad_RND_SURPRISEPOS));
		}
	}
}

// ad/ad_chaosmode.qc:1938
void ad_artifact_touchrandomizer (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_artifact_touchrandomizer);
	if (qc::ad_check_randflags () == 0.0f)
	{
		return;
	}
	if (!QI ((float)((int)E (G->other)->flags & (int)qk::FL_CLIENT)))
	{
		return;
	}
	if (self->ad_classtype == qk::ad_CT_ARTPENT)
	{
		self.set (&qfields::ad_randomized, qbi::random ());
		if (!(self->ad_randomized > qk::ad_RND_POSITIVE))
		{
			return;
		}
		G->other.set (&qfields::ad_lavashield_time, 1.0f);
		G->other.set (&qfields::ad_lavashield_volume, 1.0f);
		G->other.set (&qfields::ad_lavashield_finished, G->time + self->cnt);
		G->other.set (&qfields::ad_moditems, (float)((int)E (G->other)->ad_moditems | (int)qk::ad_IT_ARTLAVASHIELD));
		qc::sprint (G->other, qstr::you_got_the_aegis_of_chthon);
		qc::stuffcmd (G->other, qstr::bf_nl);
		qc::ad_centerprint (G->other, qstr::you_also_found_aegis_of_chthon);
		qc::ad_rnd_playsurprise (G->other, Str (G->ad_RND_SURPRISEPOS));
		return;
	}
	if (self->ad_classtype == qk::ad_CT_ARTQUAD)
	{
		self.set (&qfields::ad_randomized, qbi::random ());
		if (!(self->ad_randomized > qk::ad_RND_POSITIVE))
		{
			return;
		}
		G->other.set (&qfields::ad_blastbelt_time, 1.0f);
		G->other.set (&qfields::ad_blastbelt_volume, 1.0f);
		G->other.set (&qfields::ad_blastbelt_finished, G->time + self->cnt);
		G->other.set (&qfields::ad_moditems, (float)((int)E (G->other)->ad_moditems | (int)qk::ad_IT_ARTBLASTBELT));
		qc::sprint (G->other, qstr::you_got_the_blast_belt_nl);
		qc::stuffcmd (G->other, qstr::bf_nl);
		qc::ad_centerprint (G->other, qstr::you_also_found_the_blast_belt);
		qc::ad_rnd_playsurprise (G->other, Str (G->ad_RND_SURPRISEPOS));
		return;
	}
	if (self->ad_classtype == qk::ad_CT_ARTSUIT)
	{
		self.set (&qfields::ad_randomized, qbi::random ());
		if (self->ad_randomized > qk::ad_RND_POSITIVE)
		{
			G->other.set (&qfields::ad_jumpboots_time, 1.0f);
			G->other.set (&qfields::ad_jumpboots_airlvl, 0.0f);
			G->other.set (&qfields::ad_jumpboots_airmax, 1.0f);
			G->other.set (&qfields::ad_jumpboots_height, qk::ad_ART_JUMPHEIGHT);
			G->other.set (&qfields::ad_jumpboots_forward, 0.0f);
			G->other.set (&qfields::ad_jumpboots_finished, G->time + self->cnt);
			G->other.set (&qfields::ad_moditems, (float)((int)E (G->other)->ad_moditems | (int)qk::ad_IT_ARTJUMPBOOTS));
			qc::sprint (G->other, qstr::you_got_the_jump_boots_nl);
			qc::stuffcmd (G->other, qstr::bf_nl);
			qc::ad_centerprint (G->other, qstr::you_also_found_the_jump_boots);
			qc::ad_rnd_playsurprise (G->other, Str (G->ad_RND_SURPRISEPOS));
		}
	}
}

// ad/ad_chaosmode.qc:1998
float ad_rnd_upgwpnmax_shadowaxe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_upgwpnmax_shadowaxe);
	float ad_ret_val;
	if (G->ad_skill == qk::ad_SKILL_EASY)
	{
		ad_ret_val = qk::ad_RND_FRAGAXE;
		// else if (ad_skill == ad_SKILL_NORMAL) ad_ret_val = ad_RND_FRAGAXE+4;
	}
	else if (G->ad_skill == qk::ad_SKILL_NORMAL)
	{
		ad_ret_val = 9.0f;
		// else ad_ret_val = ad_RND_FRAGAXE+8;
	}
	else
	{
		ad_ret_val = 13.0f;
	}
	if (ad_ret_val < 1.0f)
	{
		ad_ret_val = 1.0f;
	}
	return ad_ret_val;
}

// ad/ad_chaosmode.qc:2011
float ad_rnd_upgwpnmax_widowmaker ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_upgwpnmax_widowmaker);
	float ad_ret_val;
	if (G->ad_skill == qk::ad_SKILL_EASY)
	{
		ad_ret_val = qk::ad_RND_FRAGSHELL;
		// else if (ad_skill == ad_SKILL_NORMAL) ad_ret_val = ad_RND_FRAGSHELL+1;
	}
	else if (G->ad_skill == qk::ad_SKILL_NORMAL)
	{
		ad_ret_val = 4.0f;
		// else ad_ret_val = ad_RND_FRAGSHELL+2;
	}
	else
	{
		ad_ret_val = 5.0f;
	}
	if (ad_ret_val < 1.0f)
	{
		ad_ret_val = 1.0f;
	}
	return ad_ret_val;
}

// ad/ad_chaosmode.qc:2024
float ad_rnd_upgwpnmax_plasmagun ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_upgwpnmax_plasmagun);
	float ad_ret_val;
	if (G->ad_skill == qk::ad_SKILL_EASY)
	{
		ad_ret_val = qk::ad_RND_FRAGCELL;
		// else if (ad_skill == ad_SKILL_NORMAL) ad_ret_val = ad_RND_FRAGCELL+1;
	}
	else if (G->ad_skill == qk::ad_SKILL_NORMAL)
	{
		ad_ret_val = 2.0f;
		// else ad_ret_val = ad_RND_FRAGCELL+2;
	}
	else
	{
		ad_ret_val = 3.0f;
	}
	if (ad_ret_val < 1.0f)
	{
		ad_ret_val = 1.0f;
	}
	return ad_ret_val;
}

// ad/ad_chaosmode.qc:2037
void ad_rnd_displaydebug (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_displaydebug);
	bi::dprint (qstr::dot_dot_dot_space);
	qc::ad_lftos (self, self->ad_randomized, 2.0f, 0.0f, qk::ad_BUFFER_DPRINT);
	bi::dprint (qstr::space_dot_space);
	qc::ad_lftos (self, self->ad_randomupg, 2.0f, 0.0f, qk::ad_BUFFER_DPRINT);
	bi::dprint (qstr::space_dot_space_2);
	qc::ad_lftos (self, self->ad_randompoison, 2.0f, 0.0f, qk::ad_BUFFER_DPRINT);
	bi::dprint (qstr::space_dot_dot_space);
	float t90 = game::at (G->ad_randomprev, self->ad_randomindex);
	qc::ad_lftos (self, t90, 2.0f, 0.0f, qk::ad_BUFFER_DPRINT);
	bi::dprint (qstr::space_dot_dot_space_2);
	bi::dprint (bi::ftos (self->ad_poisonous));
	if (self->health > 0.0f)
	{
		bi::dprint (qstr::space_dot_dot_space_3);
		bi::dprint (bi::ftos (self->health));
	}
	bi::dprint (qstr::space_dash);
	bi::dprint (self->ad_randomclass);
	bi::dprint (qstr::space_dot_dot_dot_space);
	if (QCPP_SEQ (self->classname, qstr::item_shells) || QCPP_SEQ (self->classname, qstr::item_cells) ||
	    QCPP_SEQ (self->classname, qstr::item_plasma))
	{
		bi::dprint (qstr::box_size);
		if ((float)((int)self->spawnflags & (int)qk::ad_A_LARGE) != 0.0f)
		{
			bi::dprint (qstr::large);
		}
		else
		{
			bi::dprint (qstr::small_);
		}
	}
	else
	{
		bi::dprint (self->classname);
	}
	bi::dprint (qstr::nl_4);
}

// ad/ad_chaosmode.qc:2064
float ad_rnd_fetchrange (glm::vec3 ad_rndvec, float ad_rndno)
{
	const FnFrame frame (fnum::ad_rnd_fetchrange);
	if (ad_rndno < ad_rndvec.x)
	{
		return 1.0f;
	}
	if (ad_rndno < ad_rndvec.y)
	{
		return 2.0f;
	}
	if (ad_rndno < ad_rndvec.z)
	{
		return 3.0f;
	}
	return 4.0f;
}

// ad/ad_chaosmode.qc:2077
float ad_rnd_validaterange (float ad_rndno)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_validaterange);
	float ad_ret_val = qbi::floor (ad_rndno);
	while (frame.turn () && (ad_ret_val >= qk::ad_RND_RETMAX))
	{
		ad_ret_val = ad_ret_val - qk::ad_RND_RETMAX;
	}
	if (ad_ret_val < 1.0f)
	{
		ad_ret_val = 1.0f;
	}
	return ad_ret_val;
}

// ad/ad_chaosmode.qc:2089
void ad_rnd_prevnumber (Ent self, glm::vec3 ad_rndvec, float ad_prevind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_prevnumber);
	float ad_rndgroup = qc::ad_rnd_fetchrange (ad_rndvec, self->ad_randomized);
	float t90 = game::at (G->ad_randomprev, ad_prevind);
	if (t90 > qk::ad_RND_DUPOFFSET)
	{
		F (OFS_RETURN) = game::at (G->ad_randomprev, ad_prevind);
		game::ref (G->ad_randomprev, ad_prevind) = F (OFS_RETURN) - qk::ad_RND_DUPOFFSET;
	}
	if (game::at (G->ad_randomprev, ad_prevind) == ad_rndgroup)
	{
		self.set (&qfields::ad_randomized, self->ad_randomized + qk::ad_RND_MIDDLE);
		self.set (&qfields::ad_randomized, qc::ad_rnd_validaterange (self->ad_randomized));
		ad_rndgroup = qk::ad_RND_DUPOFFSET + qc::ad_rnd_fetchrange (ad_rndvec, self->ad_randomized);
	}
	game::ref (G->ad_randomprev, ad_prevind) = ad_rndgroup;
}

// ad/ad_chaosmode.qc:2112
void ad_rnd_resethealth (Ent self, float ad_hpvalue)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_resethealth);
	if ((float)((int)G->ad_randomflags & (int)qk::ad_RND_NORESETHP) != 0.0f)
	{
		return;
	}
	self.set (&qfields::health, ad_hpvalue);
}

// ad/ad_chaosmode.qc:2119
void ad_rnd_resetspawnflags (Ent self)
{
	const FnFrame frame (fnum::ad_rnd_resetspawnflags);
	self.set (&qfields::spawnflags, self->spawnflags - (float)((int)self->spawnflags & (int)2.0f));
	self.set (&qfields::spawnflags, self->spawnflags - (float)((int)self->spawnflags & (int)4.0f));
}

// ad/ad_chaosmode.qc:2124
void ad_rnd_resetzombieflags (Ent self)
{
	const FnFrame frame (fnum::ad_rnd_resetzombieflags);
	self.set (&qfields::spawnflags, self->spawnflags - (float)((int)self->spawnflags & (int)1.0f));
	self.set (&qfields::spawnflags, self->spawnflags - (float)((int)self->spawnflags & (int)2.0f));
	self.set (&qfields::spawnflags, self->spawnflags - (float)((int)self->spawnflags & (int)4.0f));
}

// ad/ad_chaosmode.qc:2133
void ad_rnd_addpoison (Ent self, float ad_rndperc)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_addpoison);
	if ((float)((int)G->ad_randomflags & (int)qk::ad_RND_NOPOISON) != 0.0f)
	{
		return;
	}
	if (ad_rndperc == 0.0f)
	{
		ad_rndperc = qk::ad_RND_MIDDLE;
	}
	if (self->ad_randompoison < ad_rndperc)
	{
		self.set (&qfields::ad_poisonous, 1.0f);
	}
}

// ad/ad_chaosmode.qc:2146
float ad_rnd_CheckNoQuickLoad ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_CheckNoQuickLoad);
	bi::dprint (qstr::checking_load_exceptions_nl);
	if (qc::ad_check_customflags (G->ad_savegamechaos) == 0.0f)
	{
		return 0.0f;
	}
	if (G->ad_skill < qk::ad_SKILL_EVIL)
	{
		return 0.0f;
	}
	if (!QI ((float)((int)G->ad_savegamechaos & (int)qk::ad_RND_NOQUICKLOAD)))
	{
		return 0.0f;
	}
	return 1.0f;
}

// ad/ad_chaosmode.qc:2163
float ad_rnd_CheckSaveGameReboot ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_CheckSaveGameReboot);
	if (G->deathmatch > 0.0f)
	{
		return 0.0f;
	}
	G->ad_randomflags = bi::cvar (qstr::scratch3);
	float ad_currentseed = bi::cvar (qstr::scratch2);
	float ad_cleanflags = qc::ad_clean_randflags (G->ad_randomflags);
	float ad_cleansavegame = qc::ad_clean_randflags (G->ad_savegamechaos);
	if ((ad_cleanflags == 0.0f) && (ad_cleansavegame == 0.0f))
	{
		bi::dprint (qstr::chaos_mode_disabled_nl);
		return 0.0f;
	}
	if ((ad_cleanflags == 0.0f) && (ad_cleansavegame > 0.0f))
	{
		game::dprint (qstr::chaos_mode, ad_cleanflags, qstr::save, ad_cleansavegame, qstr::wrong_nl);
		bi::cvar_set (qstr::scratch3, Str (QI (bi::ftos (ad_cleansavegame).bits ())));
		bi::cvar_set (qstr::scratch2, Str (QI (bi::ftos (G->ad_savegameseed).bits ())));
		bi::dprint (qstr::force_restart_command_nl);
		return 1.0f;
	}
	if ((ad_cleanflags > 0.0f) && (ad_cleansavegame == 0.0f))
	{
		game::dprint (qstr::chaos_mode, ad_cleanflags, qstr::save, ad_cleansavegame, qstr::wrong_nl);
		G->ad_savegamechaos = ad_cleanflags;
		G->ad_savegameseed = ad_currentseed;
		return 0.0f;
	}
	game::dprint (qstr::chaos,
	              G->ad_randomflags,
	              qstr::save,
	              G->ad_savegamechaos,
	              qstr::nl_2,
	              qstr::seed,
	              ad_currentseed,
	              qstr::save,
	              G->ad_savegameseed);
	if (ad_currentseed == G->ad_savegameseed)
	{
		bi::dprint (qstr::nl_2);
		return 0.0f;
	}
	bi::dprint (qstr::wrong_nl);
	bi::cvar_set (qstr::scratch2, Str (QI (bi::ftos (G->ad_savegameseed).bits ())));
	bi::dprint (qstr::force_restart_command_nl);
	return 1.0f;
}

// ad/ad_chaosmode.qc:2240
float ad_simple_bitshift (float ad_number, float ad_exp)
{
	const FnFrame frame (fnum::ad_simple_bitshift);
	float ad_digit = qbi::fabs (ad_exp);
	float ad_ret_val = ad_number;
	while (frame.turn () && (ad_digit > 0.0f))
	{
		if (ad_ret_val <= 0.0f)
		{
			return ad_ret_val;
		}
		if (ad_exp > 0.0f)
		{
			ad_ret_val = qbi::floor (ad_ret_val * 2.0f);
		}
		else
		{
			ad_ret_val = qbi::floor (ad_ret_val / 2.0f);
		}
		ad_digit = ad_digit - 1.0f;
	}
	return ad_ret_val;
}

// ad/ad_chaosmode.qc:2260
glm::vec3 ad_magicshift (glm::vec3 ad_seedvec, float bitshift)
{
	const FnFrame frame (fnum::ad_magicshift);
	float t0;
	if (bitshift > 0.0f)
	{
		while (frame.turn ())
		{
			t0 = bitshift;
			bitshift = t0 + -1.0f;
			if (!(t0 > 0.0f))
			{
				return ad_seedvec;
			}
			ad_seedvec.y = (float)((int)(ad_seedvec.y * 2.0f) & (int)65534.0f);
			ad_seedvec.y = (float)((int)ad_seedvec.y | (int)(float)((int)(ad_seedvec.x / 32768.0f) & (int)1.0f));
			ad_seedvec.x = (float)((int)(ad_seedvec.x * 2.0f) & (int)65534.0f);
		}
	}
	bitshift = bitshift * -1.0f;
	while (frame.turn ())
	{
		t0 = bitshift;
		bitshift = t0 + -1.0f;
		if (!(t0 > 0.0f))
			break;
		ad_seedvec.x = (float)((int)(ad_seedvec.x / 2.0f) & (int)32767.0f);
		ad_seedvec.x = (float)((int)ad_seedvec.x | (int)((float)((int)ad_seedvec.y & (int)1.0f) * 32768.0f));
		ad_seedvec.y = (float)((int)(ad_seedvec.y / 2.0f) & (int)32767.0f);
	}
	return ad_seedvec;
}

// ad/ad_chaosmode.qc:2285
float ad_srandom (float ad_seedstart)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_srandom);
	glm::vec3 ad_seedval = QV (77501); // (read before written on a path: the VM's slot)
	glm::vec3 v2, v5, v8;
	if (ad_seedstart <= 0.0f)
	{
		ad_seedstart = 1.0f;
	}
	if (ad_seedstart > qk::ad_RND_RANGEMAX)
	{
		ad_seedstart = qk::ad_RND_RANGEMAX;
	}
	ad_seedval.x = (float)((int)ad_seedstart & (int)qk::ad_RND_LOWMASK);
	if (ad_seedstart < qk::ad_RND_16BIT)
	{
		ad_seedval.y = 0.0f;
	}
	else
	{
		ad_seedval.y = qc::ad_simple_bitshift (ad_seedstart, -16.0f);
	}
	if (G->ad_magicseed_x <= 0.0f)
	{
		G->ad_magicseed_x = qk::ad_RND_MAGICA;
	}
	if (G->ad_magicseed_y <= 0.0f)
	{
		G->ad_magicseed_y = qk::ad_RND_MAGICB;
	}
	if (G->ad_magicseed_z <= 0.0f)
	{
		G->ad_magicseed_z = qk::ad_RND_MAGICC;
	}
	F (OFS_RETURN) = qbi::rint (G->ad_magicseed_x);
	QSETV (OFS_RETURN, qc::ad_magicshift (ad_seedval, F (OFS_RETURN)));
	glm::vec3 v0 = glm::vec3 (-1.0f, -1.0f, -1.0f) - QV (OFS_RETURN);
	glm::vec3 v1 = glm::vec3 (-1.0f, -1.0f, -1.0f) - ad_seedval;
	v2.x = (float)((int)(float)((int)ad_seedval.x & (int)v0.x) | (int)(float)((int)F (OFS_RETURN) & (int)v1.x));
	v2.y = (float)((int)(float)((int)ad_seedval.y & (int)v0.y) | (int)(float)((int)F (OFS_RETURN + 1) & (int)v1.y));
	v2.z = (float)((int)(float)((int)ad_seedval.z & (int)v0.z) | (int)(float)((int)F (OFS_RETURN + 2) & (int)v1.z));
	ad_seedval = v2;
	F (OFS_RETURN) = qbi::rint (G->ad_magicseed_y);
	QSETV (OFS_RETURN, qc::ad_magicshift (ad_seedval, F (OFS_RETURN)));
	glm::vec3 v3 = glm::vec3 (-1.0f, -1.0f, -1.0f) - QV (OFS_RETURN);
	glm::vec3 v4 = glm::vec3 (-1.0f, -1.0f, -1.0f) - ad_seedval;
	v5.x = (float)((int)(float)((int)ad_seedval.x & (int)v3.x) | (int)(float)((int)F (OFS_RETURN) & (int)v4.x));
	v5.y = (float)((int)(float)((int)ad_seedval.y & (int)v3.y) | (int)(float)((int)F (OFS_RETURN + 1) & (int)v4.y));
	v5.z = (float)((int)(float)((int)ad_seedval.z & (int)v3.z) | (int)(float)((int)F (OFS_RETURN + 2) & (int)v4.z));
	ad_seedval = v5;
	F (OFS_RETURN) = qbi::rint (G->ad_magicseed_z);
	QSETV (OFS_RETURN, qc::ad_magicshift (ad_seedval, F (OFS_RETURN)));
	glm::vec3 v6 = glm::vec3 (-1.0f, -1.0f, -1.0f) - QV (OFS_RETURN);
	glm::vec3 v7 = glm::vec3 (-1.0f, -1.0f, -1.0f) - ad_seedval;
	v8.x = (float)((int)(float)((int)ad_seedval.x & (int)v6.x) | (int)(float)((int)F (OFS_RETURN) & (int)v7.x));
	v8.y = (float)((int)(float)((int)ad_seedval.y & (int)v6.y) | (int)(float)((int)F (OFS_RETURN + 1) & (int)v7.y));
	v8.z = (float)((int)(float)((int)ad_seedval.z & (int)v6.z) | (int)(float)((int)F (OFS_RETURN + 2) & (int)v7.z));
	ad_seedval = v8;
	float ad_ret_val = (ad_seedval.y / qk::ad_RND_16BIT) + (ad_seedval.x / 4.2949673e+09f);
	ad_ret_val = qbi::floor (ad_ret_val * 100000.0f);
	ad_ret_val = qc::ad_rnd_validaterange (ad_ret_val);
	return ad_ret_val;
}

// ad/ad_chaosmode.qc:2325
void ad_rnd_ResetRandomSeed (Ent self, float ad_entrypoint)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_ResetRandomSeed);
	if (G->deathmatch > 0.0f)
	{
		return;
	}
	if (qc::ad_check_randflags () == 0.0f)
	{
		return;
	}
	if ((float)((int)ad_entrypoint & (int)qk::ad_RND_ACTIVERESET) != 0.0f)
	{
		bi::cvar_set (qstr::scratch2, qstr::n0);
		if ((float)((int)self->flags & (int)qk::FL_CLIENT) != 0.0f)
		{
			qc::sprint (self, qstr::level_seed_reset_nl);
			return;
		}
		bi::dprint (qstr::level_seed_reset_nl);
		return;
	}
	if ((float)((int)ad_entrypoint & (int)qk::ad_RND_NORESETCHLVL) != 0.0f)
	{
		if (!QI ((float)((int)G->ad_randomflags & (int)qk::ad_RND_NORESETCHLVL)))
		{
			bi::cvar_set (qstr::scratch2, qstr::n0);
			bi::dprint (qstr::level_seed_reset_nl_2);
			return;
		}
		bi::dprint (qstr::level_seed_not_changed_nl);
		return;
	}
	if ((float)((int)ad_entrypoint & (int)qk::ad_RND_NORESETDEATH) != 0.0f)
	{
		if (!QI ((float)((int)G->ad_randomflags & (int)qk::ad_RND_NORESETDEATH)))
		{
			bi::cvar_set (qstr::scratch2, qstr::n0);
			bi::dprint (qstr::level_seed_reset_nl_2);
			return;
		}
		bi::dprint (qstr::level_seed_not_changed_nl_2);
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_rnd_bboxspawns ()
{
	qc::ad_rnd_bboxspawns (game::self ());
}
void ad_rnd_familyspawns ()
{
	qc::ad_rnd_familyspawns (game::self ());
}
} // namespace qct
